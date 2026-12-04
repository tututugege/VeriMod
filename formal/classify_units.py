#!/usr/bin/env python3
"""Classify all units in a VeriMod workspace by formal-verification feasibility.

Produces a JSON manifest with per-unit structural metrics (instantiation-aware FF bits,
SRAM array bits, multiplier/FP/divider presence, combinational/pipeline vs FSM traits)
and recommended verification tier, BMC depth K, and COI output-slice group size.

Usage:
  python3 classify_units.py --ws /path/to/ws [--partition /path/to/partition.json] [--out manifest.json]
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
from pathlib import Path
from typing import Any, Dict, List, Optional, Set, Tuple

SV_KEYWORDS = {
    "module", "endmodule", "wire", "reg", "input", "output", "inout", "assign",
    "always", "always_ff", "always_comb", "always_latch", "if", "else", "case",
    "casex", "casez", "endcase", "begin", "end", "for", "generate", "endgenerate",
    "localparam", "parameter", "function", "endfunction", "task", "endtask",
    "initial", "integer", "logic", "bit", "and", "or", "xor", "not", "nand",
    "nor", "xnor", "buf", "typedef", "struct", "enum", "package", "import",
}


def _scan_sv_modules(rtl_dir: Path, sv_files: Set[str]) -> Dict[str, Dict[str, Any]]:
    mod_cache: Dict[str, Dict[str, Any]] = {}
    for fn in sorted(sv_files):
        fp = rtl_dir / fn
        if not fp.exists():
            continue
        txt = fp.read_text(errors="ignore")
        clean = re.sub(r"//.*", "", txt)
        clean = re.sub(r"/\*.*?\*/", "", clean, flags=re.S)
        for m in re.finditer(r"\bmodule\s+(\w+)\b(.*?)\bendmodule\b", clean, re.S):
            mname, body = m.group(1), m.group(2)
            aff = len(re.findall(r"\balways(?:_ff)?\s*@\s*\(\s*posedge", body))
            mem_cnt, mem_bits = 0, 0
            for mm in re.finditer(r"\breg\s+(?:\[(\d+):(\d+)\]\s+)?(\w+)\s*\[(\d+):(\d+)\]", body):
                w = abs(int(mm.group(1)) - int(mm.group(2))) + 1 if mm.group(1) else 1
                d = abs(int(mm.group(4)) - int(mm.group(5))) + 1
                mem_cnt += 1
                mem_bits += w * d
            reg_cnt, reg_bits = 0, 0
            for rm in re.finditer(r"^\s*(?:reg|logic)\s+(?:\[(\d+):(\d+)\]\s+)?(\w+)\s*;", body, re.M):
                w = abs(int(rm.group(1)) - int(rm.group(2))) + 1 if rm.group(1) else 1
                reg_cnt += 1
                reg_bits += w
            subs = []
            for im in re.finditer(r"^\s*([A-Za-z_]\w*)\s+(?:#\s*\([^;]*?\)\s*)?([A-Za-z_]\w*)\s*\(", body, re.M):
                tname = im.group(1)
                if tname not in SV_KEYWORDS:
                    subs.append(tname)
            body_no_attr = re.sub(r"\(\*.*?\*\)", "", body, flags=re.S)
            muls = len(re.findall(r"(?<![*/])\*(?![*/])", body_no_attr))
            mod_cache[mname] = {
                "aff": aff, "reg_cnt": reg_cnt, "reg_bits": reg_bits,
                "mem_cnt": mem_cnt, "mem_bits": mem_bits, "muls": muls,
                "subs": subs,
            }
    return mod_cache


def classify_workspace(ws: Path, partition_json: Optional[Path] = None) -> List[Dict[str, Any]]:
    uio = json.loads((ws / "units_io.json").read_text())
    rfiles = json.loads((ws / "rtl_files.json").read_text())
    rtl_dir = ws / "rtl"

    part_map: Dict[str, Dict[str, Any]] = {}
    if partition_json is None:
        cand = ws.parent / "net" / "partition.json"
        if cand.exists():
            partition_json = cand
    if partition_json and partition_json.exists():
        for item in json.loads(partition_json.read_text()):
            un = item["type"] + ("_glue" if item["kind"] == "glue" else "")
            if un not in part_map:
                part_map[un] = item

    all_sv: Set[str] = set()
    for fs in rfiles.values():
        all_sv.update(fs)
    mod_cache = _scan_sv_modules(rtl_dir, all_sv)

    # Map filename -> module names defined in it
    file_mods: Dict[str, Set[str]] = {}
    for fn in all_sv:
        fp = rtl_dir / fn
        if fp.exists():
            txt = fp.read_text(errors="ignore")
            file_mods[fn] = set(re.findall(r"\bmodule\s+(\w+)\b", txt))

    def sum_mod(mname: str, allowed: Set[str], memo: Dict[str, Tuple[int, ...]]) -> Tuple[int, ...]:
        if mname in memo:
            return memo[mname]
        info = mod_cache.get(mname)
        if not info:
            return (0, 0, 0, 0, 0, 0, 0)
        aff, rc, rb, mc, mb, mu, inst = (
            info["aff"], info["reg_cnt"], info["reg_bits"],
            info["mem_cnt"], info["mem_bits"], info["muls"], 1,
        )
        for s in info["subs"]:
            if s in allowed:
                sa, sr, srb, sm, smb, smu, si = sum_mod(s, allowed, memo)
                aff += sa; rc += sr; rb += srb; mc += sm; mb += smb; mu += smu; inst += si
        res = (aff, rc, rb, mc, mb, mu, inst)
        memo[mname] = res
        return res

    entries: List[Dict[str, Any]] = []
    for uname, info in sorted(uio.items()):
        p = part_map.get(uname, {})
        files = rfiles.get(uname, [])
        top_mod = info["type"] + ("__glue" if info.get("kind") == "glue" else "")
        allowed: Set[str] = set()
        for fn in files:
            allowed.update(file_mods.get(fn, set()))

        aff, rcnt, rbits, mcnt, mbits, muls, subi = sum_mod(top_mod, allowed, {})
        in_ports = len(info.get("in", []))
        out_ports = len(info.get("out", []))
        in_bits = sum(int(x[1]) for x in info.get("in", []))
        out_bits = sum(int(x[1]) for x in info.get("out", []))
        cells = int(p.get("cells", 0))
        scala_lines = int(p.get("lines", 0))

        file_joined = " ".join(files)
        has_fp_mul_div = bool(
            muls > 0
            or re.search(
                r"(Float|FMA|FAlu|FCVT|FDiv|BoothEncoder|ArrayMul|SRT\d+Div|IterBlock|I8Div|VIMac|CryptoModule|BlockCipher)",
                file_joined,
            )
        )
        has_sram = bool(mbits >= 2048 or re.search(r"(SRAMTemplate|sram_array|array_\d+x\d+)", file_joined))

        # Classify into verification tier
        if out_ports == 0:
            tier = "T0_NO_OUT"
            rec_k, rec_coi, rec_sram_cap = 0, 0, 0
        elif has_fp_mul_div and not (info.get("kind") == "glue" and cells <= 500):
            tier = "T4_ARITH"
            rec_k, rec_coi, rec_sram_cap = 4, 0, 0
        elif (cells <= 500 and not has_sram) or (rbits <= 500 and not has_sram and cells <= 60000):
            # Trivial glue, pure comb/decoder (e.g. DecodeStage_glue 106b, DecodeUnitComp 290b), tiny pipeline
            tier = "T1_COMPLETE"
            rec_k = 4 if rbits <= 200 else 5
            rec_coi = 16 if (cells >= 8000 or out_ports >= 64) else 0
            rec_sram_cap = 0
        elif not has_sram and cells <= 3500 and rbits <= 5000 and re.search(r"(Pipe|StoreUnit|LoadUnit)", uname):
            # Feed-forward pipelines (LoadPipe, StoreUnit, LoadUnit, MainPipe, MainPipe_1)
            tier = "T1_COMPLETE"
            rec_k = 5
            rec_coi = 16 if (cells >= 1500 or out_ports >= 50) else 0
            rec_sram_cap = 0
        elif has_sram and cells <= 3500 and rbits <= 12000:
            # Small SRAM wrappers (DataStorage*, DuplicatedTagArray, BitmapCache, Directory*, BankedDataArray)
            tier = "T3_SRAM_ABSTRACT"
            rec_k = 6
            rec_coi = 16 if out_ports >= 50 else 0
            rec_sram_cap = 8
        elif not has_sram and cells <= 6000 and rbits <= 13000:
            # Small FSMs / rare corner-case buffers (HPTW, PTW, AtomicsUnit, MisalignBuffers, V*Split, VSegment, Bitmap, Uncache, WritebackQueue)
            tier = "T2_SMALL_FSM"
            rec_k = 12 if rbits <= 2000 else 8
            rec_coi = 16 if out_ports >= 64 else 0
            rec_sram_cap = 0
        elif has_sram and cells <= 1000 and rbits <= 2000:
            # Small RAM queue like GrantBuffer
            tier = "T2_SMALL_FSM"
            rec_k = 8
            rec_coi = 0
            rec_sram_cap = 8
        else:
            tier = "T5_T6_SIM_ONLY"
            rec_k, rec_coi, rec_sram_cap = 0, 0, 0

        entries.append({
            "unit": uname,
            "kind": info.get("kind"),
            "instances": len(info.get("instances", [])),
            "tier": tier,
            "cells": cells,
            "scala_lines": scala_lines,
            "in_ports": in_ports,
            "in_bits": in_bits,
            "out_ports": out_ports,
            "out_bits": out_bits,
            "reg_bits": rbits,
            "mem_arrays": mcnt,
            "mem_bits": mbits,
            "has_fp_mul_div": has_fp_mul_div,
            "has_sram": has_sram,
            "recommended_depth": rec_k,
            "recommended_coi_group": rec_coi,
            "recommended_sram_cap": rec_sram_cap,
        })

    entries.sort(key=lambda e: (e["tier"], e["cells"], e["reg_bits"], e["unit"]))
    return entries


def main() -> None:
    ap = argparse.ArgumentParser(description="Classify VeriMod units for formal verification")
    ap.add_argument("--ws", required=True, help="VeriMod workspace directory")
    ap.add_argument("--partition", default=None, help="Optional partition.json path")
    ap.add_argument("--out", default=None, help="Optional output manifest.json path")
    args = ap.parse_args()

    ws = Path(args.ws).resolve()
    part = Path(args.partition).resolve() if args.partition else None
    entries = classify_workspace(ws, part)

    if args.out:
        outp = Path(args.out).resolve()
        outp.parent.mkdir(parents=True, exist_ok=True)
        outp.write_text(json.dumps(entries, indent=2) + "\n")

    # Print summary table
    by_tier: Dict[str, List[Dict[str, Any]]] = {}
    for e in entries:
        by_tier.setdefault(e["tier"], []).append(e)

    print(f"Workspace: {ws} ({len(entries)} unique units)")
    for t in sorted(by_tier):
        lst = by_tier[t]
        insts = sum(x["instances"] for x in lst)
        print(f"\n=== {t} ({len(lst)} unique, {insts} instances) ===")
        print(f"  {'Unit':<26} {'I':>2} {'Cells':>7} {'RegB':>7} {'MemB':>8} {'OutP':>4} {'K':>3} {'COI':>4} {'SCap':>4}")
        for x in lst:
            print(
                f"  {x['unit']:<26} {x['instances']:>2} {x['cells']:>7} {x['reg_bits']:>7} "
                f"{x['mem_bits']:>8} {x['out_ports']:>4} {x['recommended_depth']:>3} "
                f"{x['recommended_coi_group']:>4} {x['recommended_sram_cap']:>4}"
            )


if __name__ == "__main__":
    main()
