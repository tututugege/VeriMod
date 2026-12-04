#!/usr/bin/env python3
"""Multi-core EDA-server formal equivalence runner for VeriMod units (Yosys + ESBMC/Bitwuzla).

Orchestrates:
  1. Unit selection via --units, --tier (T1_COMPLETE, T2_SMALL_FSM, T3_SRAM_ABSTRACT, ...), or --all.
  2. Parallel RTL-to-C lowering (rtl_to_c.py) and miter generation (gen_miter.py, with optional COI slicing).
  3. Parallel ESBMC execution across up to --jobs workers with per-job timeout & virtual-memory limits.
  4. Automatic counterexample extraction (cex/<job>.txt) and structured reports (summary.json + summary.md).

Example (EDA server, 32 cores, 32 GB/job cap, Tier 1 + Tier 2):
  python3 r2m/formal/run_formal.py \
    --ws runs/xs_full/ws \
    --out runs/xs_full/formal \
    --tier T1_COMPLETE,T2_SMALL_FSM \
    --jobs 32 --timeout 1800 --mem-limit-gb 32 --solver bitwuzla

Example (generate RTL-C + miters only, without running ESBMC):
  python3 r2m/formal/run_formal.py --ws build/xiangshan/ws --out /tmp/xs_formal --units HPTW,LoadPipe --prep-only
"""
from __future__ import annotations

import argparse
import concurrent.futures
import json
import os
import re
import resource
import shutil
import subprocess
import sys
import time
from pathlib import Path
from typing import Any, Dict, List, Optional, Tuple

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import classify_units  # noqa: E402


def parse_esbmc_result(stdout: str, stderr: str, rc: int) -> Tuple[str, str]:
    """Return (status, detail): VERIFIED | COUNTEREXAMPLE | TIMEOUT | ERROR."""
    comb = stdout + "\n" + stderr
    if "VERIFICATION SUCCESSFUL" in comb:
        m = re.search(r"Generated\s+(\d+)\s+VCC\(s\)", comb)
        if m and int(m.group(1)) == 0:
            return ("ERROR", "0 VCCs generated (vacuous proof / loop pruned)")
        return ("VERIFIED", f"ok ({m.group(1)} VCCs)" if m else "ok")
    if "VERIFICATION FAILED" in comb:
        m = re.search(r"Violated property:\s*(.*?)(?:\n\n|\Z)", comb, re.S)
        detail = m.group(1).strip().splitlines()[-1].strip() if m else "assertion failed"
        return ("COUNTEREXAMPLE", detail)
    if "ERROR:" in comb or rc != 0:
        err_lines = [l.strip() for l in comb.splitlines() if "ERROR" in l or "error:" in l]
        detail = err_lines[-1] if err_lines else f"exit code {rc}"
        return ("ERROR", detail[:240])
    return ("UNKNOWN", f"exit code {rc}")


def extract_cex(stdout: str, stderr: str) -> str:
    comb = stdout + "\n" + stderr
    idx = comb.find("Counterexample:")
    if idx >= 0:
        return comb[idx:]
    return comb[-8000:]


def _prep_one_unit(
    unit: str,
    meta: Dict[str, Any],
    ws: Path,
    out_dir: Path,
    args: argparse.Namespace,
) -> Dict[str, Any]:
    t0 = time.monotonic()
    udir = out_dir / "gen" / unit
    udir.mkdir(parents=True, exist_ok=True)
    log_dir = out_dir / "logs"
    log_dir.mkdir(parents=True, exist_ok=True)

    if args.sram_depth_cap >= 0:
        sram_cap = args.sram_depth_cap
    elif args.backend == "clang-smt":
        # Clang-SMT lowers full-depth SRAMs natively to O(1) QF_ABV SMT Arrays;
        # never silently cap RTL SRAM depth to 8 (legacy ESBMC default) unless explicitly requested.
        sram_cap = 0
    else:
        sram_cap = int(meta.get("recommended_sram_cap", 0))
    depth = args.depth if args.depth > 0 else max(1, int(meta.get("recommended_depth", 6)))
    coi_grp = args.coi_group_size if args.coi_group_size >= 0 else int(meta.get("recommended_coi_group", 0))

    # 1. RTL -> Flat C
    rtl_cmd = [
        sys.executable, str(HERE / "rtl_to_c.py"),
        "--ws", str(ws),
        "--unit", unit,
        "--out", str(udir),
        "--yosys", args.yosys,
    ]
    if sram_cap > 0:
        rtl_cmd += ["--sram-depth-cap", str(sram_cap)]
    if args.memory_map:
        rtl_cmd.append("--memory-map")
    if args.uf_modules:
        rtl_cmd += ["--uf-modules", args.uf_modules]
    if args.uf_mul:
        rtl_cmd.append("--uf-mul")
    if args.backend == "clang-smt":
        rtl_cmd.append("--clang-smt")
    elif args.flat_state:
        rtl_cmd.append("--flat-state")
    if args.unit_rtl_dir:
        rtl_cmd += ["--unit-rtl-dir", str(Path(args.unit_rtl_dir).resolve())]
    if args.reuse_json:
        rtl_cmd.append("--reuse-json")
    for d in args.define:
        rtl_cmd += ["--define", d]

    r1 = subprocess.run(rtl_cmd, capture_output=True, text=True)
    (log_dir / f"{unit}_rtl2c.log").write_text(r1.stdout + "\n" + r1.stderr)
    if r1.returncode != 0:
        return {
            "unit": unit,
            "ok": False,
            "stage": "rtl_to_c",
            "detail": (r1.stderr or r1.stdout).strip().splitlines()[-1] if (r1.stderr or r1.stdout).strip() else f"rc={r1.returncode}",
            "wall_s": round(time.monotonic() - t0, 2),
            "miters": [],
        }

    # 2. Generate miter(s)
    miter_cmd = [
        sys.executable, str(HERE / "gen_miter.py"),
        "--ws", str(ws),
        "--unit", unit,
        "--out", str(udir),
        "--mode", args.mode,
        "--reset-cycles", str(args.reset_cycles),
        "--depth", str(depth),
        "--coi-group-size", str(coi_grp),
        "--backend", args.backend,
    ]
    if args.reset_port:
        miter_cmd += ["--reset-port", args.reset_port]
    if args.symbolic_reset:
        miter_cmd.append("--symbolic-reset")
    if args.assumes_dir:
        miter_cmd += ["--assumes-dir", args.assumes_dir]
    if args.mode == "induct1":
        # Support both `map_<Unit>.inc` (boom_dual_22 convention) and `<Unit>_map.inc` (maps/ convention)
        mpath = Path(args.maps_dir) / f"map_{unit}.inc"
        if not mpath.exists():
            mpath = Path(args.maps_dir) / f"{unit}_map.inc"
        if not mpath.exists():
            return {
                "unit": unit, "ok": False, "stage": "gen_miter",
                "detail": f"missing state map (checked map_{unit}.inc and {unit}_map.inc in {args.maps_dir})",
                "wall_s": round(time.monotonic() - t0, 2), "miters": [],
            }
        miter_cmd += ["--map-file", str(mpath)]

    r2 = subprocess.run(miter_cmd, capture_output=True, text=True)
    (log_dir / f"{unit}_miter.log").write_text(r2.stdout + "\n" + r2.stderr)
    if r2.returncode != 0:
        return {
            "unit": unit,
            "ok": False,
            "stage": "gen_miter",
            "detail": (r2.stderr or r2.stdout).strip().splitlines()[-1] if (r2.stderr or r2.stdout).strip() else f"rc={r2.returncode}",
            "wall_s": round(time.monotonic() - t0, 2),
            "miters": [],
        }

    miters = sorted(str(p) for p in udir.glob(f"miter_{unit}*.cpp"))
    return {
        "unit": unit,
        "ok": True,
        "stage": "prepped",
        "depth": depth,
        "coi_group_size": coi_grp,
        "sram_depth_cap": sram_cap,
        "wall_s": round(time.monotonic() - t0, 2),
        "miters": miters,
    }


def _rewrite_constexpr_to_enum(src: str) -> str:
    """Convert namespace/global scalar `constexpr T NAME = VAL;` into `enum : T { ... };`.

    Workaround for ESBMC 8.8.0 C++ frontend bug: ESBMC emits global initializers for
    nested-struct `static constexpr` members BEFORE namespace-scope `constexpr` variables,
    leaving derived constants like `ITLB::Q::vpnBits` or `RenameStage::Q::numPregs`
    uninitialized/nondet. Enum constants are folded by Clang into AST integer literals.
    """
    pat = re.compile(
        r"^(\s*)constexpr\s+(unsigned\s+int|int|unsigned|bool|uint(?:8|16|32|64)_t|int(?:8|16|32|64)_t|size_t)\s+(\w+)\s*=\s*([^;,{}]+);(.*)$"
    )
    out: List[str] = []
    cur_ty: Optional[str] = None
    for line in src.splitlines():
        m = pat.match(line)
        if m:
            indent, ty, name, val, rest = m.groups()
            if cur_ty != ty:
                if cur_ty is not None:
                    out.append("};")
                out.append(f"{indent}enum : {ty} {{")
                cur_ty = ty
            out.append(f"{indent}  {name} = {val.strip()},{rest}")
        else:
            if cur_ty is not None:
                out.append("};")
                cur_ty = None
            out.append(line)
    if cur_ty is not None:
        out.append("};")
    return "\n".join(out) + "\n"


def _rewrite_darr_direct(src: str) -> str:
    """Rewrite `.at(expr)` and `.<darr_field>[expr]` to direct `.v[expr]` in staged formal headers.

    Avoids ESBMC taking symbolic pointers (`T&` / `this->v[i]`) inside `DArr::at` and
    `DArr::operator[]`, which otherwise triggers byte-level `bvmul`/`bvudiv` struct bit-blasting.
    """
    # 1. Replace balanced `.at(expr)` with `.v[expr]`
    out: List[str] = []
    i, n = 0, len(src)
    while i < n:
        if src[i : i + 4] == ".at(":
            depth = 1
            j = i + 4
            while j < n and depth > 0:
                if src[j] == "(":
                    depth += 1
                elif src[j] == ")":
                    depth -= 1
                j += 1
            out.append(f".v[{_rewrite_darr_direct(src[i + 4 : j - 1])}]")
            i = j
        else:
            out.append(src[i])
            i += 1
    res = "".join(out)
    # 2. Replace `.<darr_name>[` with `.<darr_name>.v[`
    names = set()
    for m in re.finditer(r"llmcpp::DArr<[^;]+?>\s+([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)\s*;", res):
        for nm in m.group(1).split(","):
            names.add(nm.strip())
    for nm in names:
        res = re.sub(rf"\.{nm}\s*\[", f".{nm}.v[", res)
    # 3. Strip semantically identical DArr dirty-bit guards `if (v != q.arr.v[i]) d.arr.v[i] = v;`
    #    which are pure simulation optimizations that create 2^N conditional array-ITE chains in ESBMC.
    res = re.sub(
        r"if\s*\(\s*([A-Za-z_]\w*)\s*!=\s*q\.([A-Za-z_]\w*)\.v\[([^\]]+)\]\s*\)\s*d\.\2\.v\[\3\]\s*=\s*\1\s*;",
        r"d.\2.v[\3] = \1;",
        res,
    )
    return res


def stage_formal_ws(ws: Path, out_dir: Path, backend: str = "clang-smt") -> Path:
    """Create a self-contained header staging dir under out_dir/ws_formal."""
    ws_formal = out_dir / "ws_formal"
    gen_dst = ws_formal / "gen"
    gen_dst.mkdir(parents=True, exist_ok=True)
    inc_dst = out_dir / "inc"
    inc_dst.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(HERE / "rtl_bv.h", inc_dst / "rtl_bv.h")

    # Prefer the repo's canonical frame headers (plus legacy formal/dual compat headers if referenced)
    frame_dir = HERE.parent / "frame"
    dual_dir = HERE / "dual"
    frame_overrides = {
        "chisel_util.h",
        "llmcpp3_rt.h",
        "llmcpp_darr.h",
        "llmcpp_dual.h",
        "llmcpp_arith_dual.h",
    }
    for fname in ("chisel_util.h", "llmcpp3_rt.h", "llmcpp_darr.h"):
        if (frame_dir / fname).exists():
            shutil.copyfile(frame_dir / fname, inc_dst / fname)
    for fname in ("llmcpp_dual.h", "llmcpp_arith_dual.h"):
        if (dual_dir / fname).exists():
            shutil.copyfile(dual_dir / fname, inc_dst / fname)

    for h in ws.glob("*.h"):
        if h.name in frame_overrides:
            continue
        dst = ws_formal / h.name
        if backend == "clang-smt":
            # Native Clang 18+ handles standard C++20 cleanly: zero regex hacks needed!
            shutil.copyfile(h, dst)
        else:
            if h.name.endswith("_cfg.h") or h.name.endswith("_consts.h"):
                dst.write_text(_rewrite_constexpr_to_enum(h.read_text()))
            else:
                txt = h.read_text()
                if "chisel::for_each_set(" in txt:
                    txt = txt.replace("chisel::for_each_set(", "chisel::for_each_set_at<__LINE__>(")
                if "llmcpp::DArr<" in txt:
                    txt = _rewrite_darr_direct(txt)
                dst.write_text(txt)

    gen_src = ws / "gen"
    if gen_src.is_dir():
        for h in gen_src.glob("*.h"):
            shutil.copyfile(h, gen_dst / h.name)

    for sub in ("fp_soft", "vec_soft"):
        sdir = frame_dir / sub
        if sdir.is_dir():
            for h in sdir.glob("*.h"):
                shutil.copyfile(h, inc_dst / h.name)

    return ws_formal


def _detect_induct_slices(udir: Path, unit: str) -> Optional[int]:
    """Return total FORMAL_SLICE count (2 + kFormalStateSlices) if map defines kFormalStateSlices."""
    for cand in (udir / f"map_{unit}.inc", udir / f"{unit}_map.inc"):
        if cand.exists():
            txt = cand.read_text()
            m = re.search(r"kFormalStateSlices\s*=\s*(\d+)", txt)
            if m:
                return 2 + int(m.group(1))
    return None


def _run_clang_smt_job(
    unit: str,
    miter_path: Path,
    depth: int,
    ws_formal: Path,
    out_dir: Path,
    args: argparse.Namespace,
    formal_slice: Optional[int] = None,
    smt_only: bool = False,
) -> Dict[str, Any]:
    base_name = miter_path.stem.replace("miter_", "", 1)
    job_name = f"{base_name}_s{formal_slice:02d}" if formal_slice is not None else base_name
    log_path = out_dir / "logs" / f"{job_name}.clang_smt.log"
    smt_dir = out_dir / "smt"
    smt_dir.mkdir(parents=True, exist_ok=True)
    cex_dir = out_dir / "cex"
    udir = miter_path.parent
    ll_path = smt_dir / f"{job_name}.ll"
    smt_path = smt_dir / f"{job_name}.smt2"
    vac_path = smt_dir / f"{job_name}.vac.smt2"
    cex_path = cex_dir / f"{job_name}_cex.txt"

    clang_cmd = [
        args.clang,
        "-std=c++20",
        f"-{args.opt_level}",
        "-S",
        "-emit-llvm",
        "-Werror=return-stack-address",
        "-fno-vectorize",
        "-fno-slp-vectorize",
        "-fno-strict-aliasing",
        "-fwrapv",
        "-ftrivial-auto-var-init=zero",
        "-mllvm", "-inline-threshold=1000000",
        "-mllvm", "-inline-cold-callsite-threshold=1000000",
        "-mllvm", "-unroll-threshold=1000000",
        "-mllvm", "-simplifycfg-sink-common=false",
        "-mllvm", "-phi-node-folding-threshold=0",
        "-I", str(out_dir / "inc"),
        "-I", str(ws_formal),
        "-I", str(udir),
    ]
    if formal_slice is not None:
        clang_cmd.append(f"-DFORMAL_SLICE={formal_slice}")
    if args.extra_clang_args:
        clang_cmd.extend(args.extra_clang_args.split())
    clang_cmd += [str(miter_path), "-o", str(ll_path)]

    t0 = time.monotonic()
    try:
        rc1 = subprocess.run(
            clang_cmd,
            capture_output=True,
            text=True,
            timeout=args.timeout if args.timeout > 0 else None,
        )
        t_clang = round(time.monotonic() - t0, 2)
        if rc1.returncode != 0:
            wall = round(time.monotonic() - t0, 2)
            log_path.write_text(f"$ {' '.join(clang_cmd)}\n\n{rc1.stdout}\n--- STDERR ---\n{rc1.stderr}\n")
            err_lines = [l.strip() for l in rc1.stderr.splitlines() if "error:" in l]
            det = err_lines[0][:240] if err_lines else f"clang exit {rc1.returncode}"
            return {
                "job": job_name, "unit": unit, "miter": str(miter_path),
                "mode": args.mode, "depth": depth, "solver": f"clang+{args.solver}",
                "status": "ERROR", "detail": f"clang: {det}", "wall_s": wall,
                "log": str(log_path), "cex": "",
            }

        ll2smt_cmd = [
            sys.executable, str(HERE / "clang_smt" / "ll2smt.py"),
            str(ll_path),
            "-o", str(smt_path),
            "--bitwuzla", args.bitwuzla,
            "--timeout", str(args.timeout if args.timeout > 0 else 3600),
        ]
        if not args.no_vacuity:
            ll2smt_cmd += ["--vacuity-out", str(vac_path)]
        if not smt_only:
            ll2smt_cmd += ["--solve", "--cex", "--cex-out", str(cex_path)]

        rc2 = subprocess.run(
            ll2smt_cmd,
            capture_output=True,
            text=True,
            timeout=(args.timeout + 60) if args.timeout > 0 else None,
        )
        wall = round(time.monotonic() - t0, 2)
        log_path.write_text(
            f"$ {' '.join(clang_cmd)}  ({t_clang}s)\n"
            f"$ {' '.join(ll2smt_cmd)}\n\n{rc2.stdout}\n--- STDERR ---\n{rc2.stderr}\n"
        )
        if rc2.returncode != 0:
            err_lines = [l.strip() for l in (rc2.stderr + "\n" + rc2.stdout).splitlines() if l.strip()]
            det = err_lines[-1][:240] if err_lines else f"ll2smt exit {rc2.returncode}"
            return {
                "job": job_name, "unit": unit, "miter": str(miter_path),
                "mode": args.mode, "depth": depth, "solver": f"clang+{args.solver}",
                "status": "ERROR", "detail": f"ll2smt: {det}", "wall_s": wall,
                "log": str(log_path), "cex": "",
            }

        info = json.loads(rc2.stdout)
        if smt_only:
            return {
                "job": job_name, "unit": unit, "miter": str(miter_path),
                "mode": args.mode, "depth": depth, "solver": f"clang+{args.solver}",
                "status": "PREPPED",
                "detail": f"{info['logic']} asserts={info['asserts']} undef={info['undefs']} smt={smt_path.name}",
                "wall_s": wall, "log": str(log_path), "cex": "",
            }

        res = info.get("result", "error")
        if res == "unsat":
            status = "VERIFIED"
            detail = (
                f"ok ({info['asserts']} asserts, {info['logic']}, "
                f"clang={t_clang}s solve={info.get('solve_s', 0)}s "
                f"rss={info.get('peak_rss_mb', 0)}MiB undef={info.get('undefs', 0)})"
            )
            cex_file = ""
        elif res == "sat":
            status = "COUNTEREXAMPLE"
            failed = info.get("failed_asserts", [])
            base_det = ", ".join(failed[:3]) if failed else "assertion failed"
            cex_file = str(cex_path) if cex_path.exists() else ""
            if cex_path.exists():
                rep_path = cex_dir / f"{job_name}_cex_report.txt"
                prm_path = cex_dir / f"{job_name}_fix_prompt.txt"
                rcmd = [
                    sys.executable, str(HERE / "clang_smt" / "replay_cex.py"),
                    "--miter", str(miter_path),
                    "--cex", str(cex_path),
                    "--inc", str(out_dir / "inc"),
                    "--ws", str(ws_formal),
                    "--gen", str(udir),
                    "--unit", unit,
                    "--orig-ws", str(Path(args.ws).resolve()),
                    "--clang", args.clang,
                    "-o", str(rep_path),
                    "--prompt-out", str(prm_path),
                ]
                if formal_slice is not None:
                    rcmd += ["--formal-slice", str(formal_slice)]
                r_rep = subprocess.run(rcmd, capture_output=True, text=True, timeout=60)
                if r_rep.returncode == 0 and rep_path.exists():
                    m_c = re.search(r"REPLAY_CONFIRMED:.*at cycle (\d+)", rep_path.read_text(errors="replace"))
                    tag = f"confirmed cyc={m_c.group(1)}" if m_c else "confirmed"
                    base_det = f"{base_det} [{tag}; report={rep_path.name}]"
                    cex_file = str(rep_path)
                else:
                    base_det = f"{base_det} [UNCONFIRMED_NATIVE_REPLAY]"
            detail = base_det[:240]
        else:
            status = "ERROR"
            detail = f"solver result={res}"
            cex_file = ""

        return {
            "job": job_name, "unit": unit, "miter": str(miter_path),
            "mode": args.mode, "depth": depth, "solver": f"clang+{args.solver}",
            "status": status, "detail": detail, "wall_s": wall,
            "peak_rss_mb": info.get("peak_rss_mb", 0.0),
            "asserts": info.get("asserts", 0),
            "undefs": info.get("undefs", 0),
            "log": str(log_path), "cex": cex_file,
        }
    except subprocess.TimeoutExpired:
        wall = round(time.monotonic() - t0, 2)
        return {
            "job": job_name, "unit": unit, "miter": str(miter_path),
            "mode": args.mode, "depth": depth, "solver": f"clang+{args.solver}",
            "status": "TIMEOUT", "detail": f"timeout after {args.timeout}s",
            "wall_s": wall, "log": str(log_path), "cex": "",
        }


def _run_esbmc_job(
    unit: str,
    miter_path: Path,
    depth: int,
    ws_formal: Path,
    out_dir: Path,
    args: argparse.Namespace,
) -> Dict[str, Any]:
    job_name = miter_path.stem.replace("miter_", "", 1)
    log_path = out_dir / "logs" / f"{job_name}.esbmc.log"
    cex_dir = out_dir / "cex"
    udir = miter_path.parent

    cmd = [
        args.esbmc,
        str(miter_path),
        "--bitwuzla" if args.solver == "bitwuzla" else f"--{args.solver}",
        "--quiet",
        "--std", "c++20",
        "--no-bounds-check",
        "--no-pointer-check",
        "--no-div-by-zero-check",
        "--no-align-check",
        "-I", str(out_dir / "inc"),
        "-I", str(ws_formal),
        "-I", str(udir),
    ]
    if args.mode in ("bmc", "induct1"):
        # Outer cycles are explicitly unrolled in miter_*.cpp; keep unwinding assertions ON
        # with generous inner-loop cap so ESBMC never vacuously prunes model loops.
        cmd += ["--unwind", "256"]
    else:
        cmd += ["--k-induction", "--k-induction-parallel", "--max-k-step", str(depth)]

    if args.extra_esbmc_args:
        cmd.extend(args.extra_esbmc_args.split())

    def _preexec() -> None:
        if args.mem_limit_gb > 0:
            lim = int(args.mem_limit_gb * 1024 * 1024 * 1024)
            resource.setrlimit(resource.RLIMIT_AS, (lim, lim))

    t0 = time.monotonic()
    try:
        res = subprocess.run(
            cmd,
            capture_output=True,
            text=True,
            timeout=args.timeout if args.timeout > 0 else None,
            preexec_fn=_preexec if args.mem_limit_gb > 0 else None,
        )
        wall = round(time.monotonic() - t0, 2)
        log_path.write_text(f"$ {' '.join(cmd)}\n\n{res.stdout}\n--- STDERR ---\n{res.stderr}\n")
        status, detail = parse_esbmc_result(res.stdout, res.stderr, res.returncode)
        cex_file = ""
        if status == "COUNTEREXAMPLE":
            cex_dir.mkdir(parents=True, exist_ok=True)
            cf = cex_dir / f"{job_name}_cex.txt"
            cf.write_text(extract_cex(res.stdout, res.stderr))
            cex_file = str(cf)
        return {
            "job": job_name,
            "unit": unit,
            "miter": str(miter_path),
            "mode": args.mode,
            "depth": depth,
            "solver": args.solver,
            "status": status,
            "detail": detail,
            "wall_s": wall,
            "log": str(log_path),
            "cex": cex_file,
        }
    except subprocess.TimeoutExpired as e:
        wall = round(time.monotonic() - t0, 2)
        out_s = (e.stdout.decode(errors="ignore") if isinstance(e.stdout, bytes) else (e.stdout or ""))
        err_s = (e.stderr.decode(errors="ignore") if isinstance(e.stderr, bytes) else (e.stderr or ""))
        log_path.write_text(f"$ {' '.join(cmd)}\n\n[TIMEOUT after {wall}s]\n{out_s}\n--- STDERR ---\n{err_s}\n")
        return {
            "job": job_name,
            "unit": unit,
            "miter": str(miter_path),
            "mode": args.mode,
            "depth": depth,
            "solver": args.solver,
            "status": "TIMEOUT",
            "detail": f"timeout after {args.timeout}s",
            "wall_s": wall,
            "log": str(log_path),
            "cex": "",
        }


def write_summary(out_dir: Path, prep_results: List[Dict[str, Any]], esbmc_results: List[Dict[str, Any]], args: argparse.Namespace) -> None:
    summary = {
        "ws": str(Path(args.ws).resolve()),
        "mode": args.mode,
        "solver": args.solver,
        "prep_only": args.prep_only,
        "prep": prep_results,
        "jobs": esbmc_results,
    }
    (out_dir / "summary.json").write_text(json.dumps(summary, indent=2) + "\n")

    # Aggregate per-unit status across COI slices
    by_unit: Dict[str, List[Dict[str, Any]]] = {}
    for j in esbmc_results:
        by_unit.setdefault(j["unit"], []).append(j)

    md = [
        f"# Formal Equivalence Summary (`{args.backend}`, `{args.mode}`, solver=`{args.solver}`)",
        "",
        f"- Workspace: `{Path(args.ws).resolve()}`",
        f"- Units prepped: `{sum(1 for p in prep_results if p['ok'])}/{len(prep_results)}`",
    ]
    if esbmc_results:
        n_ok = sum(1 for j in esbmc_results if j["status"] == "VERIFIED")
        n_cex = sum(1 for j in esbmc_results if j["status"] == "COUNTEREXAMPLE")
        n_to = sum(1 for j in esbmc_results if j["status"] == "TIMEOUT")
        n_err = sum(1 for j in esbmc_results if j["status"] not in ("VERIFIED", "COUNTEREXAMPLE", "TIMEOUT"))
        md.append(f"- Formal jobs: `{len(esbmc_results)}` (`VERIFIED={n_ok}`, `COUNTEREXAMPLE={n_cex}`, `TIMEOUT={n_to}`, `ERROR={n_err}`)")
        md += [
            "",
            "| Unit | Slices | Status | Depth K | Total Time (s) | Detail |",
            "|---|---:|---|---:|---:|---|",
        ]
        for u in sorted(by_unit):
            js = by_unit[u]
            sts = {j["status"] for j in js}
            if sts == {"VERIFIED"}:
                ust = "VERIFIED"
            elif "COUNTEREXAMPLE" in sts:
                ust = "COUNTEREXAMPLE"
            elif "ERROR" in sts:
                ust = "ERROR"
            elif "TIMEOUT" in sts:
                ust = "TIMEOUT"
            else:
                ust = "/".join(sorted(sts))
            tot_t = round(sum(j["wall_s"] for j in js), 2)
            det = next((j["detail"] for j in js if j["status"] != "VERIFIED"), "ok")
            md.append(f"| `{u}` | {len(js)} | **{ust}** | {js[0]['depth']} | {tot_t} | `{det}` |")

    (out_dir / "summary.md").write_text("\n".join(md) + "\n")


def main() -> None:
    ap = argparse.ArgumentParser(description="Multi-core formal equivalence verification runner (Yosys + ESBMC)")
    ap.add_argument("--ws", required=True, help="VeriMod workspace directory (with generated <Unit>.h models)")
    ap.add_argument("--out", required=True, help="Output directory for generated RTL-C, miters, logs, CEX, summaries")
    ap.add_argument("--units", default="", help="Comma-separated unit names to verify")
    ap.add_argument("--tier", default="", help="Comma-separated tiers from classify_units (e.g. T1_COMPLETE,T2_SMALL_FSM)")
    ap.add_argument("--all", action="store_true", help="Select all non-empty units in the workspace")
    ap.add_argument("--manifest", default="", help="Optional pre-generated manifest.json (else auto-classified)")
    ap.add_argument("--partition", default=None, help="Optional partition.json for auto-classification")
    ap.add_argument("--backend", choices=["clang-smt", "esbmc"], default="clang-smt", help="Formal verification frontend backend (default: clang-smt)")
    ap.add_argument("--mode", choices=["bmc", "k-induction", "induct1"], default="bmc")
    ap.add_argument("--monolithic", action="store_true", help="Do not split induct1 by kFormalStateSlices (run whole unit in one job)")
    ap.add_argument("--depth", type=int, default=0, help="Override BMC depth K (0 = auto per-unit from manifest)")
    ap.add_argument("--reset-cycles", type=int, default=2, help="Cycles to hold reset before checking outputs")
    ap.add_argument("--reset-port", default=None, help="Override reset port name (prefix '!' for active-low)")
    ap.add_argument("--symbolic-reset", action="store_true", help="Allow symbolic reset after initial reset cycles")
    ap.add_argument("--coi-group-size", type=int, default=-1, help="Output ports per slice (-1 = auto from manifest, 0 = whole unit)")
    ap.add_argument("--sram-depth-cap", type=int, default=-1, help="Cap $mem_v2 depth (-1 = auto from manifest, 0 = exact)")
    ap.add_argument("--memory-map", action="store_true", help="Flatten memories to FFs via Yosys memory_map")
    ap.add_argument("--uf-modules", default="", help="Comma-separated RTL submodules to blackbox as UF")
    ap.add_argument("--uf-mul", action="store_true", help="Replace <=128b $mul cells with UF_umul64")
    ap.add_argument("--flat-state", action="store_true", help="(ESBMC backend only) Emit State fields as static inline globals")
    ap.add_argument("--assumes-dir", default=str(HERE / "assumes"), help="Directory containing optional <Unit>.inc __ESBMC_assume files")
    ap.add_argument("--maps-dir", default=str(HERE / "maps"), help="Directory containing map_<Unit>.inc / <Unit>_map.inc state maps for --mode induct1")
    ap.add_argument("--define", action="append", default=[], help="Extra -D macro for Yosys read_slang")
    ap.add_argument("--unit-rtl-dir", default="", help="Optional elaborated unit_rtl/ dir with unit_modules.json (for SV designs like RSD)")
    ap.add_argument("--reuse-json", action="store_true", help="Reuse existing Yosys JSON files if present")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 4) // 2), help="Parallel worker count")
    ap.add_argument("--timeout", type=int, default=1800, help="Per-job timeout in seconds (0 = unlimited)")
    ap.add_argument("--mem-limit-gb", type=float, default=0.0, help="Per-ESBMC-job RLIMIT_AS in GB (0 = unlimited)")
    ap.add_argument("--solver", choices=["bitwuzla", "z3", "boolector", "cvc5", "yices"], default="bitwuzla")
    ap.add_argument("--yosys", default=os.environ.get("YOSYS", "yosys"))
    ap.add_argument("--clang", default=os.environ.get("CLANGXX", "clang++"))
    ap.add_argument("--opt-level", default="O2", help="Clang optimization level for clang-smt backend (default: O2)")
    ap.add_argument("--bitwuzla", default=os.environ.get("BITWUZLA", "bitwuzla"))
    ap.add_argument("--no-vacuity", action="store_true", help="Skip vacuity check in clang-smt backend")
    ap.add_argument("--extra-clang-args", default="", help="Extra flags passed verbatim to clang++ in clang-smt backend")
    ap.add_argument("--esbmc", default=os.environ.get("ESBMC", "esbmc"))
    ap.add_argument("--extra-esbmc-args", default="", help="Extra flags passed verbatim to esbmc")
    ap.add_argument("--prep-only", action="store_true", help="Only generate RTL-C + miters (and .smt2 in clang-smt with --smt-only); do not run solver")
    ap.add_argument("--smt-only", action="store_true", help="(clang-smt) Also emit .ll/.smt2 files during --prep-only for EDA cluster fanout")
    ap.add_argument("--resume", action="store_true", help="Skip jobs already marked VERIFIED in summary.json")
    args = ap.parse_args()

    ws = Path(args.ws).resolve()
    out_dir = Path(args.out).resolve()
    out_dir.mkdir(parents=True, exist_ok=True)

    # Load or compute manifest
    if args.manifest:
        manifest = json.loads(Path(args.manifest).read_text())
    else:
        part = Path(args.partition).resolve() if args.partition else None
        manifest = classify_units.classify_workspace(ws, part)
        (out_dir / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    meta_map = {e["unit"]: e for e in manifest}

    selected: List[str] = []
    if args.units:
        selected = [u.strip() for u in args.units.split(",") if u.strip()]
    elif args.tier:
        tiers = {t.strip() for t in args.tier.split(",") if t.strip()}
        selected = [e["unit"] for e in manifest if e["tier"] in tiers]
    elif args.all:
        selected = [e["unit"] for e in manifest if e["out_ports"] > 0]
    else:
        sys.exit("Specify one of --units, --tier, or --all")

    missing = [u for u in selected if u not in meta_map]
    if missing:
        sys.exit(f"Unknown unit(s) for workspace {ws}: {', '.join(missing)}")

    if args.backend == "clang-smt" and args.mode == "k-induction":
        sys.exit("k-induction requires --backend esbmc (use --mode induct1 or --mode bmc with --backend clang-smt)")

    print(f"formal: {len(selected)} unit(s) selected, backend={args.backend}, jobs={args.jobs}, mode={args.mode}, solver={args.solver}, prep_only={args.prep_only}")
    ws_formal = stage_formal_ws(ws, out_dir, backend=args.backend)

    # Phase 1: Parallel RTL-to-C + miter generation
    prep_results: List[Dict[str, Any]] = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=min(args.jobs, max(1, len(selected)))) as ex:
        futs = {ex.submit(_prep_one_unit, u, meta_map[u], ws, out_dir, args): u for u in selected}
        for fut in concurrent.futures.as_completed(futs):
            res = fut.result()
            prep_results.append(res)
            tag = "OK" if res["ok"] else f"FAIL({res['stage']}: {res['detail']})"
            print(f"  [prep] {res['unit']:<26} {tag} ({len(res['miters'])} miters, {res['wall_s']}s)")

    prep_results.sort(key=lambda r: r["unit"])
    if args.prep_only and not (args.backend == "clang-smt" and args.smt_only):
        write_summary(out_dir, prep_results, [], args)
        print(f"formal: prep-only complete -> {out_dir / 'summary.json'}")
        return

    # Resume support: keep already-VERIFIED jobs
    prev_verified: Dict[str, Dict[str, Any]] = {}
    if args.resume and (out_dir / "summary.json").exists():
        prev = json.loads((out_dir / "summary.json").read_text())
        for j in prev.get("jobs", []):
            if j.get("status") == "VERIFIED":
                prev_verified[j["job"]] = j

    # Phase 2: Parallel formal jobs across all units, COI slices, and induct1 state slices
    tasks: List[Tuple[str, Path, int, Optional[int]]] = []
    job_results: List[Dict[str, Any]] = []
    for p in prep_results:
        if not p["ok"]:
            continue
        nslices = (
            _detect_induct_slices(out_dir / "gen" / p["unit"], p["unit"])
            if (args.mode == "induct1" and not args.monolithic)
            else None
        )
        for mp in p["miters"]:
            mpath = Path(mp)
            base_name = mpath.stem.replace("miter_", "", 1)
            slice_list: List[Optional[int]] = list(range(nslices)) if nslices is not None else [None]
            for sl in slice_list:
                jname = f"{base_name}_s{sl:02d}" if sl is not None else base_name
                if jname in prev_verified:
                    job_results.append(prev_verified[jname])
                else:
                    tasks.append((p["unit"], mpath, int(p["depth"]), sl))

    label = "clang-smt" if args.backend == "clang-smt" else "esbmc"
    print(f"formal: launching {len(tasks)} {label} job(s) ({len(job_results)} resumed as VERIFIED)...")
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as ex:
        if args.backend == "clang-smt":
            futs = {
                ex.submit(_run_clang_smt_job, u, mp, k, ws_formal, out_dir, args, sl, args.smt_only): (u, mp, sl)
                for u, mp, k, sl in tasks
            }
        else:
            def _esbmc_wrap(u: str, mp: Path, k: int, sl: Optional[int]) -> Dict[str, Any]:
                if sl is not None:
                    a2 = argparse.Namespace(**vars(args))
                    a2.extra_esbmc_args = f"{args.extra_esbmc_args} -DFORMAL_SLICE={sl}".strip()
                    r = _run_esbmc_job(u, mp, k, ws_formal, out_dir, a2)
                    r["job"] = f"{r['job']}_s{sl:02d}"
                    return r
                return _run_esbmc_job(u, mp, k, ws_formal, out_dir, args)
            futs = {ex.submit(_esbmc_wrap, u, mp, k, sl): (u, mp, sl) for u, mp, k, sl in tasks}

        for fut in concurrent.futures.as_completed(futs):
            j = fut.result()
            job_results.append(j)
            print(f"  [{label}] {j['job']:<32} {j['status']:<14} {j['wall_s']:>7.1f}s  {j['detail']}")
            write_summary(out_dir, prep_results, sorted(job_results, key=lambda x: x["job"]), args)

    job_results.sort(key=lambda x: x["job"])
    write_summary(out_dir, prep_results, job_results, args)
    print(f"formal: done -> {out_dir / 'summary.md'}")


if __name__ == "__main__":
    main()
