#!/usr/bin/env python3
"""Automated differential & soundness verification suite for r2m/formal/clang_smt/ll2smt.py.

Compiles the EXACT same LLVM IR / C++20 test kernels to:
  1. Native x86-64 executables (ground-truth hardware oracle), and
  2. SMT-LIB2 via ll2smt.py + Bitwuzla (both exact-match `unsat` AND 1-bit-flipped `sat` checks).

Covers:
  - Suite A: All scalar integer ops (add/sub/mul/udiv/sdiv/urem/srem/shl/lshr/ashr/and/or/xor),
             all 10 icmp predicates, trunc/zext/sext/select/freeze across i1/i8/i16/i32/i64/i128
             (including signed/unsigned corner cases: 0, 1, -1, INT_MIN, INT_MAX, UINT_MAX).
  - Suite B: Direct LLVM IR differential tests for every supported LLVM intrinsic
             (umin/umax/smin/smax/abs/uadd.sat/usub.sat/fshl/fshr/bswap/bitreverse/ctpop/
              cttz/ctlz/uadd.with.overflow/usub.with.overflow/sadd.with.overflow/ssub.with.overflow).
  - Suite C: CFG control flow (unnamed %0 entry PHI, multi-case & default switch, diamond/nested
             path-conditioned assume/assert).
  - Suite D: Memory & arrays (local [N x iW], global 512-entry QF_ABV SRAM with conditional
             writes & CFG memphi merges, constant lookup tables, Sram write-buffer bypass, memcpy/memset).
  - Suite E: Negative soundness & fail-fast tests (cycle rejection, 0-assert rejection, vacuity trap,
             loop-unrolled nondet independence, reachable llvm.unreachable detection, native QF_UFBV
             incl. u128 {i64,i64} ABI, adversarial undef/poison semantics, unknown call fail-fast).

Usage:
  source /home/houruyao/LLM-RTL2Model/env.sh
  python3 r2m/formal/clang_smt/test_ll2smt.py
"""
from __future__ import annotations

import json
import os
import random
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import Dict, List, Tuple

HERE = Path(__file__).resolve().parent
LL2SMT = HERE / "ll2smt.py"
CLANGXX = os.environ.get("CLANGXX", "clang++")
BITWUZLA = os.environ.get("BITWUZLA", "bitwuzla")

CLANG_SMT_FLAGS = [
    "-std=c++20", "-O2", "-S", "-emit-llvm",
    "-fno-vectorize", "-fno-slp-vectorize", "-fno-strict-aliasing",
    "-fwrapv", "-ftrivial-auto-var-init=zero",
    "-mllvm", "-inline-threshold=1000000",
    "-mllvm", "-unroll-threshold=1000000",
    "-mllvm", "-simplifycfg-sink-common=false",
    "-mllvm", "-phi-node-folding-threshold=0",
]


def run_cmd(cmd: List[str], check: bool = True) -> subprocess.CompletedProcess:
    p = subprocess.run(cmd, capture_output=True, text=True)
    if check and p.returncode != 0:
        raise AssertionError(
            f"Command failed (rc={p.returncode}): {' '.join(cmd)}\n"
            f"STDOUT:\n{p.stdout}\nSTDERR:\n{p.stderr}"
        )
    return p


def translate_and_solve(
    ll_path: Path,
    smt_path: Path,
    entry: str = "main",
    vacuity: bool = True,
    cex: bool = True,
    expect_error: str = "",
) -> Dict:
    cmd = [sys.executable, str(LL2SMT), str(ll_path), "--entry", entry, "-o", str(smt_path), "--bitwuzla", BITWUZLA]
    if vacuity:
        cmd += ["--vacuity-out", str(smt_path.with_suffix(".vac.smt2"))]
    if not expect_error:
        cmd.append("--solve")
        if cex:
            cmd.append("--cex")
    p = subprocess.run(cmd, capture_output=True, text=True)
    if expect_error:
        assert p.returncode != 0, f"Expected error containing {expect_error!r}, but ll2smt succeeded!"
        comb = p.stdout + "\n" + p.stderr
        assert expect_error in comb, f"Expected error {expect_error!r}, got:\n{comb}"
        return {"error": comb}
    if p.returncode != 0:
        raise AssertionError(f"ll2smt failed on {ll_path}:\nSTDOUT:\n{p.stdout}\nSTDERR:\n{p.stderr}")
    return json.loads(p.stdout)


def diff_eval_ll_func(
    td: Path,
    name: str,
    ll_func: str,
    arg_widths: List[int],
    ret_width: int,
    test_vectors: List[Tuple[int, ...]],
) -> None:
    """Compile an LLVM IR function to BOTH native x86-64 and SMT-LIB2, then verify every test vector."""
    # 1. Native harness calling @target_fn
    if ret_width == 128:
        c_ret = "unsigned __int128"
    elif ret_width == 64:
        c_ret = "uint64_t"
    elif ret_width == 32:
        c_ret = "uint32_t"
    elif ret_width == 16:
        c_ret = "uint16_t"
    elif ret_width == 8:
        c_ret = "uint8_t"
    elif ret_width == 1:
        c_ret = "bool"
    else:
        raise ValueError(ret_width)

    def c_ty(w: int) -> str:
        return {1: "bool", 8: "uint8_t", 16: "uint16_t", 32: "uint32_t", 64: "uint64_t", 128: "unsigned __int128"}[w]

    ir_file = td / f"{name}.ll"
    ir_file.write_text(ll_func + "\n")

    sig_args = ", ".join(f"{c_ty(w)} a{i}" for i, w in enumerate(arg_widths))
    driver_cpp = td / f"{name}_driver.cpp"
    lines = [
        "#include <cstdint>",
        "#include <cstdio>",
        f'extern "C" {c_ret} target_fn({sig_args});',
        "static void print_u128(unsigned __int128 v) {",
        '  std::printf("%016llx%016llx\\n", (unsigned long long)(v >> 64), (unsigned long long)v);',
        "}",
        "int main() {",
    ]
    for vec in test_vectors:
        call_args = []
        for val, w in zip(vec, arg_widths):
            mask = (1 << w) - 1
            v = val & mask
            if w == 128:
                lo, hi = v & ((1 << 64) - 1), v >> 64
                call_args.append(f"(((unsigned __int128){hi}ull << 64) | (unsigned __int128){lo}ull)")
            elif w == 1:
                call_args.append("true" if v else "false")
            else:
                call_args.append(f"({c_ty(w)}){v}ull")
        lines.append(f"  print_u128((unsigned __int128)target_fn({', '.join(call_args)}));")
    lines.append("  return 0;\n}\n")
    driver_cpp.write_text("\n".join(lines))

    native_bin = td / f"{name}_native"
    run_cmd([CLANGXX, "-std=c++20", "-O1", str(ir_file), str(driver_cpp), "-o", str(native_bin)])
    nat_out = run_cmd([str(native_bin)]).stdout.strip().splitlines()
    assert len(nat_out) == len(test_vectors)
    native_results = [int(h, 16) & ((1 << ret_width) - 1) for h in nat_out]

    # 2. Wrap @target_fn in an LLVM IR miter that takes expected output as extra arg and calls @__ESBMC_assert
    ir_ret = f"i{ret_width}"
    ir_params = ", ".join(f"i{w} %p{i}" for i, w in enumerate(arg_widths))
    ir_call_args = ", ".join(f"i{w} %p{i}" for i, w in enumerate(arg_widths))
    miter_ll = td / f"{name}_miter.ll"
    # Inline @target_fn directly via Clang/opt or inline body by linking with a wrapper and opt-18 -passes=always-inline
    ll_inlined = ll_func.replace(") {", ") alwaysinline {", 1)
    wrap_ll = f"""
declare void @__ESBMC_assert(i1, ptr)
@.msg = private unnamed_addr constant [5 x i8] c"diff\\00"
{ll_inlined}

define void @check_diff({ir_params}, {ir_ret} %expected) {{
entry:
  %r = call {ir_ret} @target_fn({ir_call_args})
  %ok = icmp eq {ir_ret} %r, %expected
  call void @__ESBMC_assert(i1 %ok, ptr @.msg)
  ret void
}}
"""
    wrap_path = td / f"{name}_wrap.ll"
    wrap_path.write_text(wrap_ll)
    # Run ONLY always-inline so target_fn's exact instructions/intrinsics are NOT constant-folded or rewritten!
    opt_bin = "opt-18" if subprocess.run(["which", "opt-18"], capture_output=True).returncode == 0 else "opt"
    run_cmd([opt_bin, "-S", "-passes=always-inline", str(wrap_path), "-o", str(miter_ll)])

    # Translate once to base SMT2
    base_smt = td / f"{name}_base.smt2"
    cmd = [sys.executable, str(LL2SMT), str(miter_ll), "--entry", "check_diff", "-o", str(base_smt)]
    run_cmd(cmd)
    smt_text = base_smt.read_text()
    # Strip trailing (check-sat) / (exit) to batch all test vectors in ONE fast incremental Bitwuzla session!
    prefix = smt_text.rsplit("(check-sat)", 1)[0]

    def bv_hex_or_bin(val: int, w: int) -> str:
        v = val & ((1 << w) - 1)
        return f"#x{v:0{w // 4}x}" if w % 4 == 0 else f"#b{v:0{w}b}"

    # Extract parameter SMT symbol names (arg_p0_1, arg_p1_2, ..., arg_expected_K)
    import re
    arg_decls = re.findall(r"\(declare-const\s+(arg_\S+)\s+\(_ BitVec \d+\)\)", prefix)
    assert len(arg_decls) == len(arg_widths) + 1, f"Expected {len(arg_widths)+1} arg decls, got {arg_decls}"

    # Batch ALL vectors in a single incremental Bitwuzla invocation (push/pop):
    #   - exact match must be `unsat`
    #   - 1-bit flipped expected output must be `sat` (proves non-vacuous!)
    queries: List[str] = [prefix]
    for vec, exp in zip(test_vectors, native_results):
        # 1) Exact match -> unsat
        queries.append("(push 1)")
        for sym, val, w in zip(arg_decls[:-1], vec, arg_widths):
            queries.append(f"(assert (= {sym} {bv_hex_or_bin(val, w)}))")
        queries.append(f"(assert (= {arg_decls[-1]} {bv_hex_or_bin(exp, ret_width)}))")
        queries.append("(check-sat)")
        queries.append("(pop 1)")
        # 2) 1-bit flip -> sat
        queries.append("(push 1)")
        for sym, val, w in zip(arg_decls[:-1], vec, arg_widths):
            queries.append(f"(assert (= {sym} {bv_hex_or_bin(val, w)}))")
        queries.append(f"(assert (= {arg_decls[-1]} {bv_hex_or_bin(exp ^ 1, ret_width)}))")
        queries.append("(check-sat)")
        queries.append("(pop 1)")
    queries.append("(exit)\n")

    batch_smt = td / f"{name}_batch.smt2"
    batch_smt.write_text("\n".join(queries))
    out_lines = run_cmd([BITWUZLA, str(batch_smt)]).stdout.strip().splitlines()
    assert len(out_lines) == 2 * len(test_vectors), f"{name}: unexpected output count {len(out_lines)}"
    for idx, (vec, exp) in enumerate(zip(test_vectors, native_results)):
        r_eq = out_lines[2 * idx].strip()
        r_neq = out_lines[2 * idx + 1].strip()
        if r_eq != "unsat" or r_neq != "sat":
            raise AssertionError(
                f"MISMATCH in {name} vector#{idx} inputs={vec} native={hex(exp)}: "
                f"eq_check={r_eq} (want unsat), flip_check={r_neq} (want sat)"
            )


# ---------------------------------------------------------------------------
# Suite A: All scalar ops, casts, icmp predicates across i1..i128
# ---------------------------------------------------------------------------

def test_suite_a_scalar_ops(td: Path) -> int:
    rng = random.Random(20261204)
    total_checks = 0

    def corners(w: int) -> List[int]:
        mask = (1 << w) - 1
        smin = 1 << (w - 1)
        smax = smin - 1
        return [0, 1, 2, mask, mask - 1, smin, smax, smin + 1]

    # 1. Binary ops across i8, i32, i64, i128
    bin_ops = ["add", "sub", "mul", "and", "or", "xor", "shl", "lshr", "ashr", "udiv", "sdiv", "urem", "srem"]
    for w in (8, 32, 64, 128):
        cvals = corners(w)
        mask = (1 << w) - 1
        smin = 1 << (w - 1)
        for op in bin_ops:
            vecs: List[Tuple[int, int]] = []
            for a in cvals[:4]:
                for b in cvals[:4]:
                    if op in ("shl", "lshr", "ashr"):
                        b2 = b % w
                    elif op in ("udiv", "urem"):
                        b2 = b if (b & mask) != 0 else 1
                    elif op in ("sdiv", "srem"):
                        b2 = b if (b & mask) != 0 else 1
                        if (a & mask) == smin and (b2 & mask) == mask:
                            b2 = 3  # avoid hardware INT_MIN / -1 trap
                    else:
                        b2 = b
                    vecs.append((a & mask, b2 & mask))
            for _ in range(16):
                a = rng.getrandbits(w)
                b = rng.getrandbits(w)
                if op in ("shl", "lshr", "ashr"):
                    b = rng.randrange(0, w)
                elif op in ("udiv", "urem", "sdiv", "srem"):
                    b = b if b != 0 else 1
                    if op in ("sdiv", "srem") and a == smin and b == mask:
                        b = 5
                vecs.append((a, b))

            ll = f"""
define i{w} @target_fn(i{w} %a, i{w} %b) {{
  %r = {op} i{w} %a, %b
  ret i{w} %r
}}
"""
            diff_eval_ll_func(td, f"bin_{op}_i{w}", ll, [w, w], w, vecs)
            total_checks += len(vecs)

    # 2. All 10 icmp predicates on i8, i64, i128
    preds = ["eq", "ne", "ugt", "uge", "ult", "ule", "sgt", "sge", "slt", "sle"]
    for w in (8, 64, 128):
        cvals = corners(w)
        vecs = [(a, b) for a in cvals[:5] for b in cvals[:5]]
        vecs += [(rng.getrandbits(w), rng.getrandbits(w)) for _ in range(15)]
        for pred in preds:
            ll = f"""
define i1 @target_fn(i{w} %a, i{w} %b) {{
  %r = icmp {pred} i{w} %a, %b
  ret i1 %r
}}
"""
            diff_eval_ll_func(td, f"icmp_{pred}_i{w}", ll, [w, w], 1, vecs)
            total_checks += len(vecs)

    # 3. Casts (trunc, zext, sext) + select + freeze
    cast_cases = [
        ("trunc_64_8", 64, 8, "trunc i64 %a to i8"),
        ("trunc_128_64", 128, 64, "trunc i128 %a to i64"),
        ("zext_8_64", 8, 64, "zext i8 %a to i64"),
        ("sext_8_64", 8, 64, "sext i8 %a to i64"),
        ("zext_1_32", 1, 32, "zext i1 %a to i32"),
        ("sext_1_32", 1, 32, "sext i1 %a to i32"),
        ("sext_64_128", 64, 128, "sext i64 %a to i128"),
        ("zext_64_128", 64, 128, "zext i64 %a to i128"),
        ("nonpow2_roundtrip", 64, 64, "trunc i64 %a to i23\n  %r2 = sext i23 %r0 to i41\n  %r = zext i41 %r2 to i64"),
    ]
    for cname, sw, dw, body in cast_cases:
        vecs = [(v,) for v in corners(sw)] + [(rng.getrandbits(sw),) for _ in range(16)]
        if "%r0" in body:
            ll = f"define i{dw} @target_fn(i{sw} %a) {{\n  %r0 = {body}\n  ret i{dw} %r\n}}\n"
        else:
            ll = f"define i{dw} @target_fn(i{sw} %a) {{\n  %r = {body}\n  ret i{dw} %r\n}}\n"
        diff_eval_ll_func(td, f"cast_{cname}", ll, [sw], dw, vecs)
        total_checks += len(vecs)

    # select + freeze
    vecs_sel = [(rng.getrandbits(1), rng.getrandbits(64), rng.getrandbits(64)) for _ in range(24)]
    ll_sel = """
define i64 @target_fn(i1 %c, i64 %a, i64 %b) {
  %f = freeze i64 %a
  %r = select i1 %c, i64 %f, i64 %b
  ret i64 %r
}
"""
    diff_eval_ll_func(td, "select_freeze_i64", ll_sel, [1, 64, 64], 64, vecs_sel)
    total_checks += len(vecs_sel)
    return total_checks


# ---------------------------------------------------------------------------
# Suite B: Direct LLVM Intrinsics differential tests
# ---------------------------------------------------------------------------

def test_suite_b_intrinsics(td: Path) -> int:
    rng = random.Random(998244353)
    total_checks = 0

    def corners(w: int) -> List[int]:
        mask = (1 << w) - 1
        smin = 1 << (w - 1)
        return [0, 1, 2, mask, smin, smin - 1]

    # 2-arg intrinsics
    for fn in ("umin", "umax", "smin", "smax", "uadd.sat", "usub.sat"):
        for w in (16, 64):
            vecs = [(a, b) for a in corners(w)[:4] for b in corners(w)[:4]]
            vecs += [(rng.getrandbits(w), rng.getrandbits(w)) for _ in range(16)]
            ll = f"""
declare i{w} @llvm.{fn}.i{w}(i{w}, i{w})
define i{w} @target_fn(i{w} %a, i{w} %b) {{
  %r = call i{w} @llvm.{fn}.i{w}(i{w} %a, i{w} %b)
  ret i{w} %r
}}
"""
            diff_eval_ll_func(td, f"intr_{fn.replace('.', '_')}_i{w}", ll, [w, w], w, vecs)
            total_checks += len(vecs)

    # 3-arg funnel shifts (fshl / fshr)
    for fn in ("fshl", "fshr"):
        for w in (32, 64):
            vecs = [(rng.getrandbits(w), rng.getrandbits(w), rng.getrandbits(w)) for _ in range(24)]
            vecs += [(0x12345678, 0x9abcdef0, s) for s in (0, 1, 7, w - 1, w, w + 5)]
            ll = f"""
declare i{w} @llvm.{fn}.i{w}(i{w}, i{w}, i{w})
define i{w} @target_fn(i{w} %a, i{w} %b, i{w} %s) {{
  %r = call i{w} @llvm.{fn}.i{w}(i{w} %a, i{w} %b, i{w} %s)
  ret i{w} %r
}}
"""
            diff_eval_ll_func(td, f"intr_{fn}_i{w}", ll, [w, w, w], w, vecs)
            total_checks += len(vecs)

    # 1-arg bit intrinsics (bswap, bitreverse, ctpop)
    for fn in ("bswap", "bitreverse", "ctpop"):
        for w in (16, 64):
            vecs = [(v,) for v in corners(w)] + [(rng.getrandbits(w),) for _ in range(20)]
            ll = f"""
declare i{w} @llvm.{fn}.i{w}(i{w})
define i{w} @target_fn(i{w} %a) {{
  %r = call i{w} @llvm.{fn}.i{w}(i{w} %a)
  ret i{w} %r
}}
"""
            diff_eval_ll_func(td, f"intr_{fn}_i{w}", ll, [w], w, vecs)
            total_checks += len(vecs)

    # abs, cttz, ctlz (2nd arg i1 false = well-defined at 0 / INT_MIN)
    for fn in ("abs", "cttz", "ctlz"):
        for w in (32, 64):
            vecs = [(v,) for v in corners(w)] + [(rng.getrandbits(w),) for _ in range(20)]
            ll = f"""
declare i{w} @llvm.{fn}.i{w}(i{w}, i1 immarg)
define i{w} @target_fn(i{w} %a) {{
  %r = call i{w} @llvm.{fn}.i{w}(i{w} %a, i1 false)
  ret i{w} %r
}}
"""
            diff_eval_ll_func(td, f"intr_{fn}_i{w}", ll, [w], w, vecs)
            total_checks += len(vecs)

    # Overflow intrinsics: pack {res, ov} into i64 (lo32=res, bit32=ov)
    for fn in ("uadd.with.overflow", "usub.with.overflow", "sadd.with.overflow", "ssub.with.overflow"):
        vecs = [(a, b) for a in corners(32) for b in corners(32)]
        vecs += [(rng.getrandbits(32), rng.getrandbits(32)) for _ in range(16)]
        ll = f"""
declare {{i32, i1}} @llvm.{fn}.i32(i32, i32)
define i64 @target_fn(i32 %a, i32 %b) {{
  %t = call {{i32, i1}} @llvm.{fn}.i32(i32 %a, i32 %b)
  %v = extractvalue {{i32, i1}} %t, 0
  %ov = extractvalue {{i32, i1}} %t, 1
  %v64 = zext i32 %v to i64
  %ov64 = zext i1 %ov to i64
  %ovsh = shl i64 %ov64, 32
  %r = or i64 %v64, %ovsh
  ret i64 %r
}}
"""
        diff_eval_ll_func(td, f"intr_{fn.replace('.', '_')}_i32", ll, [32, 32], 64, vecs)
        total_checks += len(vecs)

    return total_checks


# ---------------------------------------------------------------------------
# Suite C: Control flow (unnamed %0 PHI, switch with merged cases + default,
#          path-conditioned assume/assert)
# ---------------------------------------------------------------------------

def test_suite_c_control_flow(td: Path) -> None:
    cpp = td / "cfg_test.cpp"
    cpp.write_text(r"""
#include <cstdint>
extern "C" {
  unsigned char nondet_uchar();
  unsigned int nondet_uint();
  void __ESBMC_assume(bool);
  void __ESBMC_assert(bool, const char*);
}
// Helper inlined into main; direct LLVM IR switch is also tested separately below
static inline uint32_t spec_switch(uint8_t k, uint32_t x) {
  uint32_t r = 0;
  switch (k) {
    case 0:
    case 3: r = x ^ 0x1111u; break;
    case 1: r = x + 7u; break;
    case 2: r = (x << 3) | (x >> 29); break;
    case 5: r = ~x; break;
    default: r = x - 13u; break;
  }
  return r;
}
int main() {
  uint8_t k = nondet_uchar() & 7u;
  uint32_t x = nondet_uint();
  // Path-conditioned assume: only constrain x when k == 1
  if (k == 1) {
    __ESBMC_assume(x < 1000u);
  }
  uint32_t a = spec_switch(k, x);
  uint32_t b = 0;
  if (k == 0 || k == 3) b = x ^ 0x1111u;
  else if (k == 1) {
    __ESBMC_assert(x < 1000u, "path_cond_assume_holds");
    b = x + 7u;
  } else if (k == 2) b = (x << 3) | (x >> 29);
  else if (k == 5) b = ~x;
  else b = x - 13u;

#ifdef INJECT_BUG
  if (k == 3 && x == 0xdeadbeefu) b ^= 1u;
#endif
  __ESBMC_assert(a == b, "switch_equiv");
  return 0;
}
""")
    # 1. PASS
    ll_ok = td / "cfg_ok.ll"
    run_cmd([CLANGXX, *CLANG_SMT_FLAGS, str(cpp), "-o", str(ll_ok)])
    info = translate_and_solve(ll_ok, td / "cfg_ok.smt2")
    assert info["result"] == "unsat" and info["vacuity"] == "sat", f"Suite C PASS failed: {info}"

    # 2. Bug injection must catch `switch_equiv`
    ll_bug = td / "cfg_bug.ll"
    run_cmd([CLANGXX, *CLANG_SMT_FLAGS, "-DINJECT_BUG", str(cpp), "-o", str(ll_bug)])
    info_b = translate_and_solve(ll_bug, td / "cfg_bug.smt2")
    assert info_b["result"] == "sat" and "switch_equiv" in info_b.get("failed_asserts", []), f"Suite C BUG failed: {info_b}"

    # 3. Direct IR test for unnamed %0 entry block referenced by PHI
    ll_p0 = td / "unnamed_entry_phi.ll"
    ll_p0.write_text(r"""
declare i8 @nondet_uchar()
declare void @__ESBMC_assert(i1, ptr)
@.s = private unnamed_addr constant [6 x i8] c"phi0\00\00"

define i32 @main() {
  %a = call i8 @nondet_uchar()
  %c = icmp eq i8 %a, 5
  br i1 %c, label %then, label %merge
then:
  %v1 = add i8 %a, 10
  br label %merge
merge:
  %p = phi i8 [ %v1, %then ], [ 99, %0 ]
  %exp = select i1 %c, i8 15, i8 99
  %ok = icmp eq i8 %p, %exp
  call void @__ESBMC_assert(i1 %ok, ptr @.s)
  ret i32 0
}
""")
    info_p0 = translate_and_solve(ll_p0, td / "unnamed_entry_phi.smt2")
    assert info_p0["result"] == "unsat" and info_p0["vacuity"] == "sat", f"Unnamed %0 PHI failed: {info_p0}"

    # 4. Direct LLVM IR multi-case + merged-target + default `switch` differential test vs native x86-64
    rng = random.Random(4242)
    sw_vecs = [(k, rng.getrandbits(32)) for k in range(12) for _ in range(4)]
    ll_sw = r"""
define i32 @target_fn(i8 %k, i32 %x) {
  switch i8 %k, label %def [
    i8 0, label %c03
    i8 3, label %c03
    i8 1, label %c1
    i8 2, label %c2
    i8 5, label %c5
  ]
c03:
  %r03 = xor i32 %x, 4369
  br label %done
c1:
  %r1 = add i32 %x, 7
  br label %done
c2:
  %r2 = sub i32 0, %x
  br label %done
c5:
  %r5 = xor i32 %x, -1
  br label %done
def:
  %rd = sub i32 %x, 13
  br label %done
done:
  %res = phi i32 [ %r03, %c03 ], [ %r1, %c1 ], [ %r2, %c2 ], [ %r5, %c5 ], [ %rd, %def ]
  ret i32 %res
}
"""
    diff_eval_ll_func(td, "direct_ir_switch", ll_sw, [8, 32], 32, sw_vecs)


# ---------------------------------------------------------------------------
# Suite D: Memory & QF_ABV Arrays (512-entry global SRAM + conditional writes +
#          Sram write-buffer bypass + memphi merges + constant lookup table)
# ---------------------------------------------------------------------------

def test_suite_d_arrays_and_sram(td: Path) -> None:
    cpp = td / "sram_test.cpp"
    cpp.write_text(r"""
#define LLMCPP_DEPS_PROBE 1
#define LLMCPP_CLANG_SMT 1
#include <cstdint>
extern "C" {
  unsigned char nondet_uchar();
  unsigned short nondet_ushort();
  unsigned long long nondet_ullong();
  void __ESBMC_assume(bool);
  void __ESBMC_assert(bool, const char*);
}
#include "llmcpp_darr.h"

struct TagRam {};
static uint64_t ref_ram[512]{};

static const uint32_t kLut[8] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};

int main() {
  llmcpp::Sram<uint64_t, 512, 2, TagRam> q_ram{}, d_ram{};

  // Symbolic write sequence on both Sram (buffered) and ref_ram (direct)
  uint32_t a0 = nondet_ushort() & 511u;
  uint32_t a1 = nondet_ushort() & 511u;
  uint64_t v0 = nondet_ullong();
  uint64_t v1 = nondet_ullong();
  bool e0 = (nondet_uchar() & 1u) != 0;
  bool e1 = (nondet_uchar() & 1u) != 0;
  uint32_t lut_i = nondet_uchar() & 7u;

  d_ram = q_ram;
  if (e0) {
    d_ram.write(a0, v0 ^ kLut[lut_i]);
    ref_ram[a0] = v0 ^ kLut[lut_i];
  }
  if (e1) {
    d_ram.write(a1, v1);
    ref_ram[a1] = v1;
  }

  // Check read-bypass BEFORE commit (Phase B style)
  uint32_t k_pre = nondet_ushort() & 511u;
#ifdef INJECT_SRAM_BUG
  uint64_t got_pre = (k_pre == 333u && e1 && a1 == 333u) ? (d_ram.read(k_pre) ^ 1ull) : d_ram.read(k_pre);
#else
  uint64_t got_pre = d_ram.read(k_pre);
#endif
  __ESBMC_assert(got_pre == ref_ram[k_pre], "sram_bypass_pre_commit");

  // Commit (seq(): q = d) and check AFTER commit (Phase A / multi-cycle style)
  q_ram = d_ram;
  uint32_t k_post = nondet_ushort() & 511u;
  __ESBMC_assert(q_ram.read(k_post) == ref_ram[k_post], "sram_post_commit");
  return 0;
}
""")
    inc_flags = [f"-I{HERE.parent.parent / 'frame'}"]
    ll_ok = td / "sram_ok.ll"
    run_cmd([CLANGXX, *CLANG_SMT_FLAGS, *inc_flags, str(cpp), "-o", str(ll_ok)])
    info = translate_and_solve(ll_ok, td / "sram_ok.smt2")
    assert info["result"] == "unsat" and info["vacuity"] == "sat" and info["logic"] == "QF_ABV", f"Suite D PASS failed: {info}"

    ll_bug = td / "sram_bug.ll"
    run_cmd([CLANGXX, *CLANG_SMT_FLAGS, *inc_flags, "-DINJECT_SRAM_BUG", str(cpp), "-o", str(ll_bug)])
    info_b = translate_and_solve(ll_bug, td / "sram_bug.smt2")
    assert info_b["result"] == "sat" and "sram_bypass_pre_commit" in info_b.get("failed_asserts", []), f"Suite D BUG failed: {info_b}"


# ---------------------------------------------------------------------------
# Suite E: Negative soundness, fail-fast, UF u128 ABI, undef adversarial checks
# ---------------------------------------------------------------------------

def test_suite_e_soundness(td: Path) -> None:
    # 1. Cycle rejection (un-unrolled data-dependent loop)
    ll_cyc = td / "cycle.ll"
    ll_cyc.write_text(r"""
declare i32 @nondet_uint()
declare void @__ESBMC_assert(i1, ptr)
@.m = private unnamed_addr constant [2 x i8] c"x\00"
define i32 @main() {
entry:
  %n = call i32 @nondet_uint()
  br label %loop
loop:
  %i = phi i32 [ 0, %entry ], [ %i1, %loop ]
  %i1 = add i32 %i, 1
  %done = icmp eq i32 %i1, %n
  br i1 %done, label %exit, label %loop
exit:
  call void @__ESBMC_assert(i1 true, ptr @.m)
  ret i32 0
}
""")
    translate_and_solve(ll_cyc, td / "cycle.smt2", expect_error="CFG has a cycle")

    # 2. Zero assertions -> refuse vacuous proof
    ll_noassert = td / "noassert.ll"
    ll_noassert.write_text("define i32 @main() {\n  ret i32 0\n}\n")
    translate_and_solve(ll_noassert, td / "noassert.smt2", expect_error="0 assertions")

    # 3. Unknown external call -> fail-fast
    ll_unk = td / "unkcall.ll"
    ll_unk.write_text(r"""
declare i64 @mystery_external_fn(i64)
declare void @__ESBMC_assert(i1, ptr)
@.m = private unnamed_addr constant [2 x i8] c"x\00"
define i32 @main() {
  %r = call i64 @mystery_external_fn(i64 42)
  %ok = icmp eq i64 %r, 42
  call void @__ESBMC_assert(i1 %ok, ptr @.m)
  ret i32 0
}
""")
    translate_and_solve(ll_unk, td / "unkcall.smt2", expect_error="Unsupported value-returning call @mystery_external_fn")

    # 4. Contradictory assume -> caught as VACUOUS(unsat)
    ll_vac = td / "vac.ll"
    ll_vac.write_text(r"""
declare i8 @nondet_uchar()
declare void @__ESBMC_assume(i1)
declare void @__ESBMC_assert(i1, ptr)
@.m = private unnamed_addr constant [2 x i8] c"x\00"
define i32 @main() {
  %x = call i8 @nondet_uchar()
  %c1 = icmp eq i8 %x, 1
  %c2 = icmp eq i8 %x, 2
  call void @__ESBMC_assume(i1 %c1)
  call void @__ESBMC_assume(i1 %c2)
  call void @__ESBMC_assert(i1 false, ptr @.m)
  ret i32 0
}
""")
    info_v = translate_and_solve(ll_vac, td / "vac.smt2")
    assert info_v["result"] == "VACUOUS(unsat)", f"Expected VACUOUS(unsat), got {info_v}"

    # 5. Reachable `unreachable` instruction -> caught as sat failure
    ll_unr = td / "unr.ll"
    ll_unr.write_text(r"""
declare i8 @nondet_uchar()
declare void @__ESBMC_assert(i1, ptr)
@.m = private unnamed_addr constant [3 x i8] c"ok\00"
define i32 @main() {
  %x = call i8 @nondet_uchar()
  %bad = icmp eq i8 %x, 77
  br i1 %bad, label %boom, label %good
boom:
  unreachable
good:
  call void @__ESBMC_assert(i1 true, ptr @.m)
  ret i32 0
}
""")
    info_u = translate_and_solve(ll_unr, td / "unr.smt2")
    assert info_u["result"] == "sat" and any("llvm.unreachable@boom" in f for f in info_u.get("failed_asserts", [])), info_u

    # 6. Loop-unrolled nondet calls must stay independent (no __COUNTER__ aliasing!)
    cpp_nd = td / "nondet_indep.cpp"
    cpp_nd.write_text(r"""
#include <cstdint>
extern "C" {
  unsigned long long nondet_ullong();
  void __ESBMC_assert(bool, const char*);
}
static inline uint64_t helper() { return nondet_ullong(); }
int main() {
  uint64_t arr[4];
  for (int i = 0; i < 4; ++i) arr[i] = helper();
  __ESBMC_assert(arr[0] == arr[3], "must_not_alias");
  return 0;
}
""")
    ll_nd = td / "nondet_indep.ll"
    run_cmd([CLANGXX, *CLANG_SMT_FLAGS, str(cpp_nd), "-o", str(ll_nd)])
    info_nd = translate_and_solve(ll_nd, td / "nondet_indep.smt2")
    assert info_nd["nondets"] == 4 and info_nd["result"] == "sat", f"nondet independence failed: {info_nd}"

    # 7. Native QF_UFBV including x86_64 u128 {i64, i64} ABI
    cpp_uf = td / "uf_u128.cpp"
    cpp_uf.write_text(r"""
#include <cstdint>
extern "C" {
  unsigned long long nondet_ullong();
  unsigned __int128 UF_pair128(unsigned long long a, unsigned long long b);
  void __ESBMC_assert(bool, const char*);
}
int main() {
  uint64_t a = nondet_ullong(), b = nondet_ullong();
  unsigned __int128 r1 = UF_pair128(a ^ b, a + 1);
  unsigned __int128 r2 = UF_pair128(b ^ a, 1 + a);
#ifdef UF_DIFF
  unsigned __int128 r3 = UF_pair128(a ^ b, a + 2);
  __ESBMC_assert(r1 == r3, "uf_distinct_args");
#else
  __ESBMC_assert(r1 == r2, "uf_congruence_128");
#endif
  return 0;
}
""")
    ll_uf1 = td / "uf1.ll"
    run_cmd([CLANGXX, *CLANG_SMT_FLAGS, str(cpp_uf), "-o", str(ll_uf1)])
    i_uf1 = translate_and_solve(ll_uf1, td / "uf1.smt2")
    assert i_uf1["logic"] == "QF_UFBV" and i_uf1["result"] == "unsat" and i_uf1["vacuity"] == "sat", i_uf1

    ll_uf2 = td / "uf2.ll"
    run_cmd([CLANGXX, *CLANG_SMT_FLAGS, "-DUF_DIFF", str(cpp_uf), "-o", str(ll_uf2)])
    i_uf2 = translate_and_solve(ll_uf2, td / "uf2.smt2")
    assert i_uf2["result"] == "sat" and "uf_distinct_args" in i_uf2.get("failed_asserts", []), i_uf2

    # 8. Adversarial undef/poison semantics: asserting property on undef MUST be sat & counted
    ll_und = td / "undef.ll"
    ll_und.write_text(r"""
declare void @__ESBMC_assert(i1, ptr)
@.m = private unnamed_addr constant [6 x i8] c"undef\00"
define i32 @main() {
  %x = add i32 undef, 1
  %ok = icmp eq i32 %x, 1
  call void @__ESBMC_assert(i1 %ok, ptr @.m)
  ret i32 0
}
""")
    i_und = translate_and_solve(ll_und, td / "undef.smt2")
    assert i_und["undefs"] == 1 and i_und["result"] == "sat", f"Adversarial undef failed: {i_und}"


# ---------------------------------------------------------------------------
# Suite F: Stack-local byte-accurate allocas (structs with padding, dynamic
#          local arrays, phi ptr + memcpy, affine strided struct-array GEPs)
# ---------------------------------------------------------------------------

def test_suite_f_local_allocas(td: Path) -> None:
    cpp = td / "local_alloca_test.cpp"
    cpp.write_text(r"""
#include <cstdint>
#include <cstring>
extern "C" {
  unsigned char nondet_uchar();
  unsigned int nondet_uint();
  unsigned long long nondet_ullong();
  void __ESBMC_assert(bool, const char*);
}
struct Sub {
  uint64_t a;
  uint32_t b;
  uint8_t c;
  // 3 bytes padding
};
struct Entry {
  uint64_t tag;
  uint8_t flags[3];
  // 5 bytes padding
  Sub sub;
  uint64_t words[4];
};
static inline const Entry& get_entry(const Entry (&arr)[6], unsigned idx) {
  return arr[idx < 6 ? idx : 0];
}
int main() {
  Entry arr[6]{};
  uint8_t next[6]{};
  uint8_t added[12]{};

  unsigned i0 = nondet_uchar() % 6;
  unsigned i1 = nondet_uchar() % 6;
  unsigned st = nondet_uchar() % 12;
  uint64_t v0 = nondet_ullong();
  uint32_t v1 = nondet_uint();
  bool sel = (nondet_uchar() & 1u) != 0;

  // Dynamic writes into local struct array & plain local C arrays
  arr[i0].tag = v0;
  arr[i0].sub.a = v0 ^ 0x55aaULL;
  arr[i0].sub.b = v1;
  arr[i0].sub.c = static_cast<uint8_t>(st);
  arr[i0].words[2] = v0 + 1;

  next[i0] = static_cast<uint8_t>(st);
  added[next[i0]] |= static_cast<uint8_t>(1u << i0);

  // Reference via const-ref helper + struct ternary (triggers phi ptr + memcpy)
  const Entry& e0 = get_entry(arr, i0);
  const Entry& e1 = get_entry(arr, i1);
  Sub chosen = sel ? e0.sub : e1.sub;

  // Scalar reference calculation
  uint64_t exp_a = sel ? (v0 ^ 0x55aaULL) : (i1 == i0 ? (v0 ^ 0x55aaULL) : 0ULL);
  uint32_t exp_b = sel ? v1 : (i1 == i0 ? v1 : 0u);
  uint8_t exp_c = sel ? static_cast<uint8_t>(st) : (i1 == i0 ? static_cast<uint8_t>(st) : 0u);
#ifdef INJECT_LOCAL_BUG
  if (sel && i0 == 4 && (v1 & 0xffu) == 0x7au) exp_b ^= 1u;
#endif
  __ESBMC_assert(chosen.a == exp_a, "local_struct_a");
  __ESBMC_assert(chosen.b == exp_b, "local_struct_b");
  __ESBMC_assert(chosen.c == exp_c, "local_struct_c");
  __ESBMC_assert(e0.words[2] == v0 + 1, "local_struct_words");
  __ESBMC_assert(added[st] == static_cast<uint8_t>(1u << i0), "local_dyn_arr");
  return 0;
}
""")
    ll_ok = td / "local_ok.ll"
    run_cmd([CLANGXX, *CLANG_SMT_FLAGS, "-Werror=return-stack-address", str(cpp), "-o", str(ll_ok)])
    info = translate_and_solve(ll_ok, td / "local_ok.smt2")
    assert info["result"] == "unsat" and info["vacuity"] == "sat" and info["logic"] == "QF_BV", f"Suite F PASS failed: {info}"

    ll_bug = td / "local_bug.ll"
    run_cmd([CLANGXX, *CLANG_SMT_FLAGS, "-Werror=return-stack-address", "-DINJECT_LOCAL_BUG", str(cpp), "-o", str(ll_bug)])
    info_b = translate_and_solve(ll_bug, td / "local_bug.smt2")
    assert info_b["result"] == "sat" and "local_struct_b" in info_b.get("failed_asserts", []), f"Suite F BUG failed: {info_b}"

    # Also test Sram<StructT, 256> (QF_ABV struct array), const global struct array, and c-string byte LUT
    cpp2 = td / "struct_sram_const_test.cpp"
    cpp2.write_text(r"""
#define LLMCPP_DEPS_PROBE 1
#define LLMCPP_CLANG_SMT 1
#include <cstdint>
extern "C" {
  unsigned char nondet_uchar();
  unsigned int nondet_uint();
  void __ESBMC_assert(bool, const char*);
}
#include "llmcpp_darr.h"

struct BtbTag {};
struct BtbEntry {
  uint32_t target;
  uint16_t tag;
  uint8_t valid;
  uint8_t is_br;
};
struct Region {
  uint32_t base;
  uint32_t limit;
  uint8_t cacheable;
  uint8_t io;
};
static const Region kRegions[4] = {
  {0x0000u, 0x0fffu, 0, 0},
  {0x1000u, 0x7fffu, 1, 0},
  {0x8000u, 0xbfffu, 0, 1},
  {0xc000u, 0xffffu, 1, 1},
};
static const uint8_t kBranchLut[8] = {0, 1, 0, 1, 2, 3, 2, 3};

int main() {
  llmcpp::Sram<BtbEntry, 256, 1, BtbTag> q_btb{}, d_btb{};
  uint32_t idx = nondet_uchar();
  uint32_t target = nondet_uint();
  uint16_t tag = (uint16_t)(target >> 16);
  uint8_t sel = nondet_uchar() & 3u;
  uint8_t fn3 = nondet_uchar() & 7u;

  d_btb = q_btb;
  BtbEntry w{};
  w.target = target ^ kRegions[sel].base;
  w.tag = tag;
  w.valid = kRegions[sel].cacheable;
  w.is_br = kBranchLut[fn3];
  d_btb.write(idx, w);
  q_btb = d_btb;

  BtbEntry r = q_btb.read(idx);
  uint8_t exp_br = (fn3 < 4u) ? (fn3 & 1u) : (2u + (fn3 & 1u));
#ifdef INJECT_SSRAM_BUG
  if (idx == 42u && sel == 2u) r.tag ^= 1u;
#endif
  __ESBMC_assert(r.target == (target ^ kRegions[sel].base), "ssram_target");
  __ESBMC_assert(r.tag == tag, "ssram_tag");
  __ESBMC_assert(r.valid == (sel & 1u), "const_struct_region");
  __ESBMC_assert(r.is_br == exp_br, "const_byte_lut");
  return 0;
}
""")
    inc_flags = [f"-I{HERE.parent.parent / 'frame'}"]
    ll2_ok = td / "ssram_ok.ll"
    run_cmd([CLANGXX, *CLANG_SMT_FLAGS, "-Werror=return-stack-address", *inc_flags, str(cpp2), "-o", str(ll2_ok)])
    i2 = translate_and_solve(ll2_ok, td / "ssram_ok.smt2")
    assert i2["result"] == "unsat" and i2["vacuity"] == "sat" and i2["logic"] == "QF_ABV", f"Struct Sram PASS failed: {i2}"

    ll2_bug = td / "ssram_bug.ll"
    run_cmd([CLANGXX, *CLANG_SMT_FLAGS, "-Werror=return-stack-address", *inc_flags, "-DINJECT_SSRAM_BUG", str(cpp2), "-o", str(ll2_bug)])
    i2b = translate_and_solve(ll2_bug, td / "ssram_bug.smt2")
    assert i2b["result"] == "sat" and "ssram_tag" in i2b.get("failed_asserts", []), f"Struct Sram BUG failed: {i2b}"


def main() -> int:
    with tempfile.TemporaryDirectory(prefix="test_ll2smt_") as tmp:
        td = Path(tmp)
        n_a = test_suite_a_scalar_ops(td)
        print(f"[PASS] Suite A (scalar ops + icmp + casts + i1..i128): {n_a} bidirectional differential checks")

        n_b = test_suite_b_intrinsics(td)
        print(f"[PASS] Suite B (all 18 LLVM intrinsics):               {n_b} bidirectional differential checks")

        test_suite_c_control_flow(td)
        print("[PASS] Suite C (CFG: unnamed %0 PHI, merged switch + default, path-cond assume/assert)")

        test_suite_d_arrays_and_sram(td)
        print("[PASS] Suite D (QF_ABV 512-entry Sram bypass/commit, memphi, constant LUT, bug catch)")

        test_suite_e_soundness(td)
        print("[PASS] Suite E (Soundness & fail-fast: cycle, 0-assert, unknown call, vacuity, unreachable, nondet indep, QF_UFBV u128, undef)")

        test_suite_f_local_allocas(td)
        print("[PASS] Suite F (Stack-local allocas: padded structs, dynamic local arrays, phi ptr + memcpy, affine strided GEPs)")

    print("ALL ll2smt.py DIFFERENTIAL & SOUNDNESS TESTS PASSED!")
    return 0


if __name__ == "__main__":
    sys.exit(main())
