#!/usr/bin/env python3
"""Native C++ Counterexample Replayer & LLM Repair-Prompt Generator for Clang-SMT.

Given a Bitwuzla counterexample (`*_cex.txt`) produced by `ll2smt.py` and its miter
(`miter_<Unit>.cpp`), this script:
  1. Extracts the ordered symbolic `nondet_*` assignments from the Bitwuzla model.
  2. Compiles `miter_<Unit>.cpp` natively with `clang++ -std=c++20 -O0 -DFORMAL_CEX_TRACE`
     feeding those exact input values in call order.
  3. Produces a concise, diff_cycle-style cycle-by-cycle waveform showing all active inputs
     per cycle and the exact first failing cycle's `ref` vs `model` output mismatches.
  4. Confirms bit-exact native reproduction (guarding against any spurious solver/translator CEX).
  5. Optionally emits a drop-in LLM repair prompt (`--prompt-out`) ready to feed back to an agent.
"""
from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import List, Tuple


def parse_bitwuzla_nondets(cex_text: str) -> List[Tuple[int, str, int]]:
    """Extract ordered [(seq_idx, nondet_type, uint64_val), ...] from Bitwuzla model output."""
    vals: List[Tuple[int, str, int]] = []
    for m in re.finditer(
        r"\((nd_nondet_([a-z]+)_(\d+))\s+(#x[0-9a-fA-F]+|#b[01]+)\)",
        cex_text,
    ):
        _, ty, idx_s, lit = m.groups()
        v = int(lit[2:], 16) if lit.startswith("#x") else int(lit[2:], 2)
        vals.append((int(idx_s), ty, v))
    vals.sort(key=lambda x: x[0])
    return vals


def build_fix_prompt(unit: str, ws_dir: str, report: str, formal_cmd: str = "") -> str:
    lines = [
        f"Formal equivalence verification (Clang-SMT + Bitwuzla) found a bit-exact counterexample on `{unit}`",
        "that was NOT covered by the Verilator simulation traces.",
        "",
        "The counterexample was natively replayed against the exact Yosys-elaborated RTL and confirmed:",
        "",
        "```text",
        report.strip(),
        "```",
        "",
        "## Your task",
        f"1. Inspect `{unit}.h` and the RTL source (use `python3 scripts/rtl_query.py {unit} sig <signal>` or check the SV source) to find why `{unit}.h` diverges from RTL on the exact input sequence above.",
        f"2. Fix `{unit}.h` cleanly (do NOT relax care rules or add `#ifdef` hacks; fix the real behavioral discrepancy).",
        "3. Re-run all 4 required workspace checks until every one reports `0 failing`:",
        f"   - `bash check.sh {unit}`",
        f"   - `python3 scripts/rtl_skel3.py units_io.json deps.json . --check {unit}`",
        f"   - `python3 scripts/lint3.py {unit}`",
        f"   - `python3 scripts/viewcheck3.py {unit}`",
    ]
    if formal_cmd:
        lines.append(f"4. Re-verify formal equivalence until `VERIFIED`: `{formal_cmd}`")
    if ws_dir:
        lines.insert(1, f"Workspace: `{ws_dir}`")
    return "\n".join(lines) + "\n"


def replay_cex(
    miter_path: Path,
    cex_path: Path,
    inc_dir: Path,
    ws_formal: Path,
    gen_dir: Path,
    clang_bin: str = "clang++",
    formal_slice: int | None = None,
) -> Tuple[bool, str, int]:
    """Compile and execute native CEX replay. Returns (confirmed, report_text, fail_cycle)."""
    cex_text = cex_path.read_text(errors="replace")
    vals = parse_bitwuzla_nondets(cex_text)
    if not vals:
        return (False, "ERROR: No nd_nondet_* assignments found in Bitwuzla CEX file.\n", -1)

    vals_init = ", ".join(f"{v}ULL" for _, _, v in vals)
    harness = f"""
#include <cstdio>
#include <cstdint>
#include <cstdlib>
static const uint64_t g_cex_vals[] = {{ {vals_init} }};
static size_t g_cex_idx = 0;
extern "C" {{
  unsigned char nondet_uchar(void) {{
    return (unsigned char)(g_cex_idx < {len(vals)} ? g_cex_vals[g_cex_idx++] : 0ULL);
  }}
  unsigned short nondet_ushort(void) {{
    return (unsigned short)(g_cex_idx < {len(vals)} ? g_cex_vals[g_cex_idx++] : 0ULL);
  }}
  unsigned int nondet_uint(void) {{
    return (unsigned int)(g_cex_idx < {len(vals)} ? g_cex_vals[g_cex_idx++] : 0ULL);
  }}
  unsigned long long nondet_ullong(void) {{
    return (unsigned long long)(g_cex_idx < {len(vals)} ? g_cex_vals[g_cex_idx++] : 0ULL);
  }}
  void __ESBMC_assume(bool c) {{
    if (!c) {{
      std::printf("ASSUME_VIOLATED during native replay (after %zu nondets)\\n", g_cex_idx);
      std::exit(2);
    }}
  }}
  void __ESBMC_assert(bool c, const char* msg) {{
    static int _aidx = 0;
    if (!c) {{
      std::printf("  [assert#%d FAIL] %s\\n", _aidx, msg);
    }}
    ++_aidx;
  }}
}}
#define FORMAL_CEX_TRACE 1
#include "{miter_path.resolve()}"
"""
    with tempfile.TemporaryDirectory(prefix="verimod_cex_") as td:
        src = Path(td) / "replay.cpp"
        exe = Path(td) / "replay"
        src.write_text(harness)
        cmd = [
            clang_bin,
            "-std=c++20",
            "-O0",
            f"-I{inc_dir.resolve()}",
            f"-I{ws_formal.resolve()}",
            f"-I{gen_dir.resolve()}",
        ]
        if formal_slice is not None:
            cmd.append(f"-DFORMAL_SLICE={formal_slice}")
        cmd += [str(src), "-o", str(exe)]
        rc1 = subprocess.run(cmd, capture_output=True, text=True)
        if rc1.returncode != 0:
            return (False, f"ERROR: Native replay compile failed:\n{rc1.stderr[-2000:]}\n", -1)

        rc2 = subprocess.run([str(exe)], capture_output=True, text=True, timeout=60)
        out = rc2.stdout + (("\n--- STDERR ---\n" + rc2.stderr) if rc2.stderr.strip() else "")
        m_conf = re.search(r"REPLAY_CONFIRMED:\s*(\d+)\s+mismatch\(es\)\s+at\s+cycle\s+(\d+)", out)
        if m_conf:
            return (True, out, int(m_conf.group(2)))
        if "[assert#" in out:
            return (True, out, -1)
        return (
            False,
            f"SPURIOUS_CEX: Native C++ replay exited rc={rc2.returncode} with 0 assertion failures!\n\n{out}",
            -1,
        )


def main() -> int:
    ap = argparse.ArgumentParser(description="Replay a Bitwuzla CEX natively to emit a readable waveform report")
    ap.add_argument("--miter", required=True, type=Path)
    ap.add_argument("--cex", required=True, type=Path)
    ap.add_argument("--inc", required=True, type=Path)
    ap.add_argument("--ws", required=True, type=Path)
    ap.add_argument("--gen", required=True, type=Path)
    ap.add_argument("--unit", default="")
    ap.add_argument("--orig-ws", default="")
    ap.add_argument("--formal-cmd", default="")
    ap.add_argument("--formal-slice", type=int, default=None)
    ap.add_argument("--clang", default=os.environ.get("CLANGXX", "clang++"))
    ap.add_argument("-o", "--out", type=Path, default=None)
    ap.add_argument("--prompt-out", type=Path, default=None)
    args = ap.parse_args()

    confirmed, report, fail_cyc = replay_cex(
        miter_path=args.miter,
        cex_path=args.cex,
        inc_dir=args.inc,
        ws_formal=args.ws,
        gen_dir=args.gen,
        clang_bin=args.clang,
        formal_slice=args.formal_slice,
    )
    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(report)
    else:
        print(report, end="")

    if args.prompt_out and confirmed:
        unit = args.unit or args.miter.stem.removeprefix("miter_").split("_g")[0]
        args.prompt_out.parent.mkdir(parents=True, exist_ok=True)
        args.prompt_out.write_text(build_fix_prompt(unit, args.orig_ws, report, args.formal_cmd))

    return 0 if confirmed else 1


if __name__ == "__main__":
    sys.exit(main())
