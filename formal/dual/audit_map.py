#!/usr/bin/env python3
"""audit_map.py <Unit> <model.h> <rtl_Unit.h> <map_Unit.inc>

Static anti-false-PASS auditor for Single-Switch Dual-Mode models & 1-Cycle Inductive SEC maps:
  1. Verifies <Unit>.h contains ZERO #if/#ifdef/#ifndef/#elif/#else/#endif directives.
  2. Extracts every reg_*/mem_* state field from Rtl_<Unit>::State (brace-balanced) and verifies
     100% coverage in both formal_map_to_rtl() and formal_check_state_slice().
  3. Verifies formal_check_state_equiv() invokes every defined slice 0..max_slice.
  4. Enforces Symmetric Dead-State Bisimulation: any register guarded by a conditional
     `if (...) FORMAL_ASSERT(...)` in formal_check_state_slice() MUST inject independent
     `nondet_*()` on the false branch in formal_map_to_rtl() (preventing Codex C1-style
     asymmetric premise/conclusion false PASSes).
"""
import re
import sys
from pathlib import Path


def extract_brace_block(text: str, start_brace_end: int) -> str:
    idx, depth = start_brace_end, 1
    while idx < len(text) and depth > 0:
        if text[idx] == "{":
            depth += 1
        elif text[idx] == "}":
            depth -= 1
        idx += 1
    return text[start_brace_end : idx - 1]


def extract_fn(text: str, name: str) -> str:
    m = re.search(rf"\b{name}\s*\([^)]*\)\s*\{{", text)
    if not m:
        return ""
    return extract_brace_block(text, m.end())


def strip_comments(s: str) -> str:
    s = re.sub(r"/\*.*?\*/", "", s, flags=re.S)
    return re.sub(r"//.*", "", s)


def main() -> int:
    if len(sys.argv) != 5:
        print("usage: audit_map.py <Unit> <model.h> <rtl_Unit.h> <map_Unit.inc>", file=sys.stderr)
        return 2
    unit, model_p, rtl_p, map_p = sys.argv[1], Path(sys.argv[2]), Path(sys.argv[3]), Path(sys.argv[4])
    model_txt = model_p.read_text()
    rtl_txt = rtl_p.read_text()
    map_txt = map_p.read_text()

    errs = []
    # 1. Zero #if/#ifdef in <Unit>.h
    conds = re.findall(r"^\s*#\s*(?:if|ifdef|ifndef|elif|else|endif)\b.*", model_txt, re.M)
    if conds:
        errs.append(f"{model_p.name} has {len(conds)} #if/#ifdef directives (MUST be 0): {conds[:3]}")

    # 2. Extract all RTL state fields (reg_* and mem_*) from struct State
    m_st = re.search(r"\bstruct\s+State\s*\{", rtl_txt)
    if not m_st:
        print(f"ERROR: struct State not found in {rtl_p}", file=sys.stderr)
        return 2
    state_code = strip_comments(extract_brace_block(rtl_txt, m_st.end()))
    regs = list(dict.fromkeys(re.findall(r"\b((?:reg|mem)_[A-Za-z0-9_]+)\b", state_code)))

    map_fn = strip_comments(extract_fn(map_txt, "formal_map_to_rtl"))
    chk_fn = strip_comments(extract_fn(map_txt, "formal_check_state_slice"))
    eqv_fn = strip_comments(extract_fn(map_txt, "formal_check_state_equiv"))

    missing_map = [r for r in regs if not re.search(rf"\brq\.{re.escape(r)}\b", map_fn)]
    missing_chk = [r for r in regs if not re.search(rf"\brq\.{re.escape(r)}\b", chk_fn)]
    if missing_map:
        errs.append(f"{len(missing_map)}/{len(regs)} RTL regs missing from formal_map_to_rtl: {missing_map[:8]}")
    if missing_chk:
        errs.append(f"{len(missing_chk)}/{len(regs)} RTL regs missing from formal_check_state_slice: {missing_chk[:8]}")

    # 3. Slice coverage in formal_check_state_equiv
    slices = [int(x) for x in re.findall(r"\bif\s*\(\s*s\s*==\s*(\d+)\s*\)", chk_fn)]
    max_s = max(slices) if slices else 0
    m_loop = re.search(r"for\s*\(\s*int\s+\w+\s*=\s*0\s*;\s*\w+\s*<\s*(\d+)", eqv_fn)
    if slices:
        if m_loop:
            if int(m_loop.group(1)) < max_s + 1:
                errs.append(f"formal_check_state_equiv loop bound {m_loop.group(1)} < max_slice+1 ({max_s + 1})")
        else:
            for s in range(max_s + 1):
                if f"formal_check_state_slice(m, rq, {s})" not in eqv_fn:
                    errs.append(f"formal_check_state_equiv missing call for slice {s}")

    # 4. Symmetric dead-state check: any gated FORMAL_ASSERT in chk_fn must have nondet_* on that reg in map_fn
    gated_lines = re.findall(r"if\s*\((?!\s*s\s*==)[^)]*\)\s*(?:\{[^}]*\}|[^\n;]*FORMAL_ASSERT[^\n;]*;)", chk_fn)
    asym_regs = []
    for block in gated_lines:
        if "FORMAL_ASSERT" not in block:
            continue
        for r in re.findall(r"\brq\.((?:reg|mem)_[A-Za-z0-9_]+)\b", block):
            # Look for the assignment line(s) to rq.<r> in formal_map_to_rtl
            assigns = re.findall(rf"rq\.{re.escape(r)}[^;\n]*;", map_fn)
            if not any("nondet_" in a for a in assigns):
                asym_regs.append(r)
    asym_regs = list(dict.fromkeys(asym_regs))
    if asym_regs:
        errs.append(
            f"{len(asym_regs)} conditionally asserted RTL regs lack symmetric nondet_*() injection "
            f"in formal_map_to_rtl (potential C1 false-PASS loophole): {asym_regs[:8]}"
        )

    assumes = re.findall(r"\b(?:__ESBMC_assume|FORMAL_ASSUME)\b", strip_comments(map_txt))
    print(f"[{unit}] RTL fields={len(regs)} | slices={max_s + 1} | assumes={len(assumes)} | errors={len(errs)}")
    for e in errs:
        print("  FAIL:", e)
    return 1 if errs else 0


if __name__ == "__main__":
    raise SystemExit(main())
