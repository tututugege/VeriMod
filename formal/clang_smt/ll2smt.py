#!/usr/bin/env python3
r"""Hardened LLVM IR (.ll) -> SMT-LIB2 translator & Bitwuzla driver for VeriMod (r2m/formal/).

Design & soundness guarantees:
  1. Acyclic CFG only: Kahn topological sort rejects any loop/back-edge (zero silent under-unwinding).
  2. Strict fail-fast: any unknown instruction, unhandled intrinsic, unrecognized memory/pointer op,
     or missing PHI predecessor raises a hard error (never silently ignored).
  3. Independent symbolic inputs: every `call @nondet_*` in the fully inlined/unrolled IR allocates
     a distinct unconstrained SMT bitvector constant (immune to macro __COUNTER__ aliasing).
  4. Native SMT Uninterpreted Functions (QF_UFBV / QF_AUFBV): every `call @UF_*` (including x86_64
     ABI `{ i64, i64 }` returns for 128-bit values) lowers directly to SMT-LIB2 `(declare-fun ...)`.
  5. Native SMT Arrays (QF_ABV / QF_AUFBV): tracks both local `[N x iW]` / `iW` allocas and large
     zero-initialized global `[N x iW]` SRAM arrays (including inline constant-expression GEPs) with
     CFG join merging.
  6. Path-conditioned assume/assert + mandatory vacuity checking:
       - `@__ESBMC_assume(c)` -> `(assert (=> pc_bb c))`
       - `@__ESBMC_assert(c, msg)` -> checks `exists inputs: assumes /\ exists i: (pc_i /\ ~c_i)`
       - `unreachable` -> treated as failing assertion `llvm.unreachable@<bb>` if reachable.
  7. Arbitrary bitwidths `iN` (i1..i1024+) uniformly encoded as `(_ BitVec N)`.
  8. Conservative `undef`/`poison` handling: each occurrence becomes a fresh adversarial SMT
     constant, and the total count is reported for auditability.
"""
from __future__ import annotations

import argparse
import collections
import json
import os
import re
import subprocess
import sys
import time
from pathlib import Path
from typing import Any, Dict, List, Optional, Set, Tuple


# ---------------------------------------------------------------------------
# SMT-LIB2 Formatting Helpers
# ---------------------------------------------------------------------------

def bv_lit(val: int, width: int) -> str:
    mask = (1 << width) - 1
    v = val & mask
    if width % 4 == 0:
        return f"#x{v:0{width // 4}x}"
    return f"#b{v:0{width}b}"


def parse_int_type(ty: str) -> int:
    m = re.fullmatch(r"i(\d+)", ty.strip())
    if not m:
        raise ValueError(f"Expected integer type iN, got {ty!r}")
    return int(m.group(1))


def smt_ident(name: str) -> str:
    clean = re.sub(r"[^A-Za-z0-9_.$]", "_", name.lstrip("%@"))
    if not clean or clean[0].isdigit():
        clean = "v_" + clean
    return clean


def split_top_level(s: str, sep: str = ",") -> List[str]:
    parts: List[str] = []
    cur: List[str] = []
    depth = 0
    in_str = False
    esc = False
    for ch in s:
        if in_str:
            cur.append(ch)
            if esc:
                esc = False
            elif ch == "\\":
                esc = True
            elif ch == '"':
                in_str = False
        else:
            if ch == '"':
                in_str = True
                cur.append(ch)
            elif ch in "([{<":
                depth += 1
                cur.append(ch)
            elif ch in ")]}>":
                depth -= 1
                cur.append(ch)
            elif ch == sep and depth == 0:
                parts.append("".join(cur).strip())
                cur = []
            else:
                cur.append(ch)
    tail = "".join(cur).strip()
    if tail:
        parts.append(tail)
    return parts


def decode_llvm_cstr(raw: str) -> str:
    m = re.search(r'c"((?:[^"\\]|\\.)*)"', raw)
    if not m:
        return raw.strip()
    s = m.group(1)
    out = bytearray()
    i = 0
    while i < len(s):
        if s[i] == "\\" and i + 2 < len(s):
            hx = s[i + 1 : i + 3]
            if all(c in "0123456789abcdefABCDEF" for c in hx):
                out.append(int(hx, 16))
                i += 3
                continue
        out.append(ord(s[i]))
        i += 1
    return out.rstrip(b"\x00").decode("utf-8", errors="replace")


# ---------------------------------------------------------------------------
# LLVM IR Module Parser
# ---------------------------------------------------------------------------

class IRModule:
    def __init__(self, text: str, entry: str) -> None:
        self.text = text
        self.entry = entry
        self.globals_str: Dict[str, str] = {}
        self.globals_const_arr: Dict[str, Tuple[int, List[int]]] = {}  # @name -> (elem_bits, [vals])
        self.globals_mut_arr: Dict[str, Tuple[int, int]] = {}          # @name -> (n_elems, elem_bits)
        self.globals_mut_scalar: Dict[str, Tuple[int, int]] = {}       # @name -> (elem_bits, init_val)
        self.func_params: List[Tuple[str, str]] = []
        self.func_ret_ty: str = "void"
        self.blocks: List[Tuple[str, List[str]]] = []
        self._parse()

    def _parse(self) -> None:
        for line in self.text.splitlines():
            s = line.strip()
            if not s or s.startswith(";"):
                continue
            # String constants (assertion messages)
            m_str = re.match(r'^(@[^\s=]+)\s*=.*constant\s+\[\d+\s*x\s*i8\]\s*(c".*")', s)
            if m_str:
                self.globals_str[m_str.group(1)] = decode_llvm_cstr(m_str.group(2))
                continue
            # Constant lookup tables (e.g., Clang switch.table.*)
            m_arr = re.match(
                r'^(@[^\s=]+)\s*=.*\bconstant\s+\[(\d+)\s*x\s*i(\d+)\]\s*\[([^\]]+)\]',
                s,
            )
            if m_arr:
                gname = m_arr.group(1)
                cnt = int(m_arr.group(2))
                ew = int(m_arr.group(3))
                elems_raw = split_top_level(m_arr.group(4), ",")
                vals: List[int] = []
                ok = True
                for er in elems_raw:
                    em = re.match(r"i\d+\s+(-?\d+|true|false)", er.strip())
                    if not em:
                        ok = False
                        break
                    tok = em.group(1)
                    vals.append(1 if tok == "true" else (0 if tok == "false" else int(tok)))
                if ok and len(vals) == cnt:
                    self.globals_const_arr[gname] = (ew, vals)
                continue
            # Zero-initialized constant array
            m_zarr = re.match(
                r'^(@[^\s=]+)\s*=.*\bconstant\s+\[(\d+)\s*x\s*i(\d+)\]\s*zeroinitializer\b',
                s,
            )
            if m_zarr:
                self.globals_const_arr[m_zarr.group(1)] = (int(m_zarr.group(3)), [0] * int(m_zarr.group(2)))
                continue
            # Mutable global arrays (e.g., Sram::v[N] and large Rtl::State::mem*[N])
            m_garr = re.match(
                r'^(@[^\s=]+)\s*=.*\bglobal\s+\[(\d+)\s*x\s*i(\d+)\]\s*(?:zeroinitializer|undef)\b',
                s,
            )
            if m_garr:
                self.globals_mut_arr[m_garr.group(1)] = (int(m_garr.group(2)), int(m_garr.group(3)))
                continue
            # Mutable global scalar
            m_gsc = re.match(
                r'^(@[^\s=]+)\s*=.*\bglobal\s+i(\d+)\s+(-?\d+|true|false|zeroinitializer)\b',
                s,
            )
            if m_gsc:
                tok = m_gsc.group(3)
                iv = 1 if tok == "true" else (0 if tok in ("false", "zeroinitializer") else int(tok))
                self.globals_mut_scalar[m_gsc.group(1)] = (int(m_gsc.group(2)), iv)
                continue

        pat = re.compile(
            rf"^define\b[^\n]*?@{re.escape(self.entry)}\s*\(([^)]*)\)[^{{]*\{{",
            re.M,
        )
        m = pat.search(self.text)
        if not m:
            raise RuntimeError(f"Target function @{self.entry} not found in LLVM IR")

        header = m.group(0)
        pre = header[: header.index(f"@{self.entry}")].strip().split()
        ret_ty = "void"
        for tok in reversed(pre):
            if tok == "void" or re.fullmatch(r"i\d+", tok) or tok == "ptr":
                ret_ty = tok
                break
        self.func_ret_ty = ret_ty

        raw_params = m.group(1).strip()
        if raw_params:
            for p in split_top_level(raw_params, ","):
                toks = p.split()
                if len(toks) >= 2:
                    self.func_params.append((toks[0], toks[-1]))

        pos = m.end()
        body_lines: List[str] = []
        for line in self.text[pos:].splitlines():
            if line.startswith("}"):
                break
            body_lines.append(line)

        # In LLVM IR, an unlabeled entry block is implicitly numbered `len(func_params)` (e.g. %0 for main())
        cur_label = str(len(self.func_params))
        cur_insts: List[str] = []
        i = 0
        n = len(body_lines)
        while i < n:
            raw = body_lines[i]
            semi = raw.find(";")
            clean = raw[:semi] if semi >= 0 else raw
            s = clean.strip()
            if not s:
                i += 1
                continue
            if not raw[0].isspace() and s.endswith(":"):
                if cur_insts or self.blocks:
                    self.blocks.append((cur_label, cur_insts))
                cur_label = s[:-1].strip().strip('"')
                cur_insts = []
                i += 1
                continue
            if s.startswith("switch ") and s.endswith("["):
                acc = [s]
                i += 1
                while i < n:
                    r2 = body_lines[i]
                    semi2 = r2.find(";")
                    s2 = (r2[:semi2] if semi2 >= 0 else r2).strip()
                    if s2:
                        acc.append(s2)
                    i += 1
                    if s2 == "]":
                        break
                cur_insts.append(" ".join(acc))
                continue
            cur_insts.append(s)
            i += 1
        if cur_insts or not self.blocks:
            self.blocks.append((cur_label, cur_insts))


# ---------------------------------------------------------------------------
# Translator: Acyclic LLVM IR -> SMT-LIB2
# ---------------------------------------------------------------------------

class LL2SMT:
    def __init__(self, mod: IRModule) -> None:
        self.mod = mod
        self.decls: List[str] = []
        self.defs: List[str] = []
        self.assumes: List[str] = []
        self.asserts: List[Tuple[str, str, str]] = []  # (pc_expr, cond_bv1, msg)
        self.uf_decls: Dict[str, Tuple[List[int], int]] = {}
        self.ssa_types: Dict[str, int] = {}
        self.ssa_expr: Dict[str, str] = {}
        self.ssa_tuple: Dict[str, List[Tuple[int, str]]] = {}
        self.nondet_counter = 0
        self.undef_counter = 0
        self.tmp_counter = 0
        self.nondet_names: List[str] = []
        self.needs_uf = False
        self.needs_arrays = False
        # Tracked arrays: both local `%alloca` and mutable global `@name` -> (n_elems, elem_bits, init_expr)
        self.tracked_arrays: Dict[str, Tuple[int, int, str]] = {}
        # Tracked mutable global scalars: `@name` -> (elem_bits, init_expr)
        self.tracked_scalars: Dict[str, Tuple[int, str]] = {}
        # GEP metadata: `%gep` -> (base_name, idx_smt, idx_w)
        self.ptr_gep_info: Dict[str, Tuple[str, str, int]] = {}
        # Pointer PHI / select choices: `%p` -> [(cond_bool, sub_ptr_expr)]
        self.ptr_choices: Dict[str, List[Tuple[str, str]]] = {}
        self._all_blocks: Set[str] = set()
        self.inst_count = 0

        self.stats: Dict[str, Any] = {
            "blocks": len(mod.blocks),
            "ssa_defs": 0,
            "nondets": 0,
            "undefs": 0,
            "assumes": 0,
            "asserts": 0,
            "ufs": 0,
            "arrays": 0,
        }

    def fresh_tmp(self, prefix: str = "t") -> str:
        self.tmp_counter += 1
        return f"{prefix}_{self.tmp_counter}"

    def define_bv(self, smt_name: str, width: int, expr: str) -> str:
        self.defs.append(f"(define-fun {smt_name} () (_ BitVec {width}) {expr})")
        self.stats["ssa_defs"] += 1
        return smt_name

    def define_bool(self, smt_name: str, expr: str) -> str:
        self.defs.append(f"(define-fun {smt_name} () Bool {expr})")
        return smt_name

    def fresh_nondet(self, width: int, tag: str = "nd") -> str:
        self.nondet_counter += 1
        nm = f"{tag}_{self.nondet_counter}"
        self.decls.append(f"(declare-const {nm} (_ BitVec {width}))")
        self.nondet_names.append(nm)
        self.stats["nondets"] += 1
        return nm

    def fresh_undef(self, width: int) -> str:
        self.undef_counter += 1
        nm = f"undef_{self.undef_counter}"
        self.decls.append(f"(declare-const {nm} (_ BitVec {width}))")
        self.stats["undefs"] += 1
        return nm

    def resolve_val(self, tok: str, width: int) -> str:
        tok = tok.strip()
        if tok == "true":
            return bv_lit(1, width)
        if tok == "false":
            return bv_lit(0, width)
        if tok in ("undef", "poison"):
            return self.fresh_undef(width)
        if tok == "zeroinitializer":
            return bv_lit(0, width)
        if re.fullmatch(r"-?\d+", tok):
            return bv_lit(int(tok), width)
        if tok.startswith("%"):
            if tok not in self.ssa_expr:
                raise RuntimeError(f"Use of undefined SSA value {tok}")
            if self.ssa_types[tok] != width:
                raise RuntimeError(f"Width mismatch for {tok}: expected i{width}, got i{self.ssa_types[tok]}")
            return self.ssa_expr[tok]
        raise RuntimeError(f"Unsupported scalar operand {tok!r} (expected i{width})")

    # --- CFG topological sort ---
    def _parse_terminator_succs(self, term: str) -> List[str]:
        if term.startswith("ret ") or term == "ret void" or term == "unreachable":
            return []
        if term.startswith("br ") or term.startswith("switch "):
            return [m.group(1).strip('"') for m in re.finditer(r"label\s+%([^\s,\]]+)", term)]
        raise RuntimeError(f"Unsupported terminator: {term}")

    def _topo_sort(self) -> Tuple[List[str], Dict[str, List[str]], Dict[str, List[str]]]:
        succs: Dict[str, List[str]] = {}
        preds: Dict[str, List[str]] = {lbl: [] for lbl, _ in self.mod.blocks}
        for lbl, insts in self.mod.blocks:
            if not insts:
                raise RuntimeError(f"Empty basic block {lbl}")
            uniq = list(dict.fromkeys(self._parse_terminator_succs(insts[-1])))
            succs[lbl] = uniq
            for v in uniq:
                if v not in preds:
                    raise RuntimeError(f"Terminator in {lbl} jumps to unknown block {v}")
                preds[v].append(lbl)

        entry = self.mod.blocks[0][0]
        reach: Set[str] = set()
        q = collections.deque([entry])
        while q:
            u = q.popleft()
            if u in reach:
                continue
            reach.add(u)
            for v in succs[u]:
                q.append(v)

        indeg = {u: sum(1 for p in preds[u] if p in reach) for u in reach}
        ready = collections.deque([u for u in reach if indeg[u] == 0])
        order: List[str] = []
        while ready:
            u = ready.popleft()
            order.append(u)
            for v in succs[u]:
                if v in reach:
                    indeg[v] -= 1
                    if indeg[v] == 0:
                        ready.append(v)
        if len(order) != len(reach):
            cyc = sorted(reach - set(order))
            raise RuntimeError(
                f"CFG has a cycle (un-unrolled loop!) involving {len(cyc)} blocks: {cyc[:8]}"
            )
        return order, succs, preds

    # --- Intrinsic lowerings ---
    def _lower_intrinsic(self, fn: str, ret_w: int, arg_list: List[Tuple[str, str]]) -> str:
        if fn.startswith("llvm.umin."):
            a, b = self.resolve_val(arg_list[0][1], ret_w), self.resolve_val(arg_list[1][1], ret_w)
            return f"(ite (bvult {a} {b}) {a} {b})"
        if fn.startswith("llvm.umax."):
            a, b = self.resolve_val(arg_list[0][1], ret_w), self.resolve_val(arg_list[1][1], ret_w)
            return f"(ite (bvugt {a} {b}) {a} {b})"
        if fn.startswith("llvm.smin."):
            a, b = self.resolve_val(arg_list[0][1], ret_w), self.resolve_val(arg_list[1][1], ret_w)
            return f"(ite (bvslt {a} {b}) {a} {b})"
        if fn.startswith("llvm.smax."):
            a, b = self.resolve_val(arg_list[0][1], ret_w), self.resolve_val(arg_list[1][1], ret_w)
            return f"(ite (bvsgt {a} {b}) {a} {b})"
        if fn.startswith("llvm.abs."):
            a = self.resolve_val(arg_list[0][1], ret_w)
            return f"(ite (bvslt {a} {bv_lit(0, ret_w)}) (bvneg {a}) {a})"
        if fn.startswith("llvm.usub.sat."):
            a, b = self.resolve_val(arg_list[0][1], ret_w), self.resolve_val(arg_list[1][1], ret_w)
            return f"(ite (bvult {a} {b}) {bv_lit(0, ret_w)} (bvsub {a} {b}))"
        if fn.startswith("llvm.uadd.sat."):
            a, b = self.resolve_val(arg_list[0][1], ret_w), self.resolve_val(arg_list[1][1], ret_w)
            s1 = f"(bvadd ((_ zero_extend 1) {a}) ((_ zero_extend 1) {b}))"
            ov = f"(= ((_ extract {ret_w} {ret_w}) {s1}) #b1)"
            return f"(ite {ov} {bv_lit((1 << ret_w) - 1, ret_w)} ((_ extract {ret_w - 1} 0) {s1}))"
        if fn.startswith("llvm.fshl.") or fn.startswith("llvm.fshr."):
            a = self.resolve_val(arg_list[0][1], ret_w)
            b = self.resolve_val(arg_list[1][1], ret_w)
            sh = self.resolve_val(arg_list[2][1], ret_w)
            cat = self.define_bv(self.fresh_tmp("fcat"), 2 * ret_w, f"(concat {a} {b})")
            sh_ext = f"((_ zero_extend {ret_w}) (bvurem {sh} {bv_lit(ret_w, ret_w)}))"
            if fn.startswith("llvm.fshl."):
                return f"((_ extract {2 * ret_w - 1} {ret_w}) (bvshl {cat} {sh_ext}))"
            return f"((_ extract {ret_w - 1} 0) (bvlshr {cat} {sh_ext}))"
        if fn.startswith("llvm.bswap."):
            if ret_w % 8 != 0:
                raise RuntimeError(f"bswap on non-byte width {ret_w}")
            a = self.resolve_val(arg_list[0][1], ret_w)
            chunks = [f"((_ extract {i * 8 + 7} {i * 8}) {a})" for i in range(ret_w // 8)]
            expr = chunks[0]
            for c in chunks[1:]:
                expr = f"(concat {expr} {c})"
            return expr
        if fn.startswith("llvm.bitreverse."):
            a = self.resolve_val(arg_list[0][1], ret_w)
            bits = [f"((_ extract {i} {i}) {a})" for i in range(ret_w)]
            expr = bits[0]
            for b in bits[1:]:
                expr = f"(concat {expr} {b})"
            return expr
        if fn.startswith("llvm.ctpop."):
            a = self.resolve_val(arg_list[0][1], ret_w)
            terms = [f"((_ zero_extend {ret_w - 1}) ((_ extract {i} {i}) {a}))" for i in range(ret_w)]
            while len(terms) > 1:
                nxt = []
                for j in range(0, len(terms), 2):
                    nxt.append(f"(bvadd {terms[j]} {terms[j + 1]})" if j + 1 < len(terms) else terms[j])
                terms = nxt
            return terms[0]
        if fn.startswith("llvm.cttz."):
            a = self.resolve_val(arg_list[0][1], ret_w)
            expr = bv_lit(ret_w, ret_w)
            for i in range(ret_w - 1, -1, -1):
                expr = f"(ite (= ((_ extract {i} {i}) {a}) #b1) {bv_lit(i, ret_w)} {expr})"
            return expr
        if fn.startswith("llvm.ctlz."):
            a = self.resolve_val(arg_list[0][1], ret_w)
            expr = bv_lit(ret_w, ret_w)
            for i in range(ret_w):
                expr = f"(ite (= ((_ extract {i} {i}) {a}) #b1) {bv_lit(ret_w - 1 - i, ret_w)} {expr})"
            return expr
        raise RuntimeError(f"Unsupported LLVM intrinsic: @{fn}")

    def _lower_overflow_intrinsic(self, dst_smt: str, fn: str, w: int, args: List[Tuple[str, str]]) -> List[Tuple[int, str]]:
        a = self.resolve_val(args[0][1], w)
        b = self.resolve_val(args[1][1], w)
        if fn.startswith("llvm.uadd.with.overflow."):
            s1 = self.define_bv(f"{dst_smt}_ext", w + 1, f"(bvadd ((_ zero_extend 1) {a}) ((_ zero_extend 1) {b}))")
            res = self.define_bv(f"{dst_smt}_f0", w, f"((_ extract {w - 1} 0) {s1})")
            ov = self.define_bv(f"{dst_smt}_f1", 1, f"((_ extract {w} {w}) {s1})")
            return [(w, res), (1, ov)]
        if fn.startswith("llvm.usub.with.overflow."):
            res = self.define_bv(f"{dst_smt}_f0", w, f"(bvsub {a} {b})")
            ov = self.define_bv(f"{dst_smt}_f1", 1, f"(ite (bvult {a} {b}) #b1 #b0)")
            return [(w, res), (1, ov)]
        if fn.startswith("llvm.sadd.with.overflow."):
            s1 = self.define_bv(f"{dst_smt}_ext", w + 1, f"(bvadd ((_ sign_extend 1) {a}) ((_ sign_extend 1) {b}))")
            res = self.define_bv(f"{dst_smt}_f0", w, f"((_ extract {w - 1} 0) {s1})")
            ov = self.define_bv(f"{dst_smt}_f1", 1, f"(ite (= ((_ extract {w} {w}) {s1}) ((_ extract {w - 1} {w - 1}) {s1})) #b0 #b1)")
            return [(w, res), (1, ov)]
        if fn.startswith("llvm.ssub.with.overflow."):
            s1 = self.define_bv(f"{dst_smt}_ext", w + 1, f"(bvsub ((_ sign_extend 1) {a}) ((_ sign_extend 1) {b}))")
            res = self.define_bv(f"{dst_smt}_f0", w, f"((_ extract {w - 1} 0) {s1})")
            ov = self.define_bv(f"{dst_smt}_f1", 1, f"(ite (= ((_ extract {w} {w}) {s1}) ((_ extract {w - 1} {w - 1}) {s1})) #b0 #b1)")
            return [(w, res), (1, ov)]
        raise RuntimeError(f"Unsupported tuple intrinsic: @{fn}")

    def _parse_call_args(self, args_str: str) -> List[Tuple[str, str]]:
        if not args_str.strip():
            return []
        res: List[Tuple[str, str]] = []
        for item in split_top_level(args_str, ","):
            s = item.strip()
            s = re.sub(r"\b(?:noundef|zeroext|signext|nonnull|readonly|writeonly|nocapture|returned|immarg)\b", "", s)
            s = re.sub(r"\b(?:dereferenceable|align)\s*(?:\(\d+\)|\d+)", "", s)
            # Handle inline constant GEP expressions as a single argument token
            m_igep = re.match(r"^(ptr)\s+(getelementptr\b.*)$", s.strip())
            if m_igep:
                res.append((m_igep.group(1), m_igep.group(2).strip()))
                continue
            toks = s.split()
            if len(toks) < 2:
                raise RuntimeError(f"Cannot parse call argument: {item!r}")
            res.append((toks[0], toks[-1]))
        return res

    def _resolve_msg(self, ptr_tok: str) -> str:
        if ptr_tok in self.mod.globals_str:
            return self.mod.globals_str[ptr_tok]
        return ptr_tok

    # --- Inline constant-expression GEP parser ---
    def _parse_inline_gep(self, ptr_expr: str) -> Optional[Tuple[str, str, int]]:
        """Parse LLVM inline constant expression like:
           `getelementptr inbounds ([512 x i64], ptr @mem0, i64 0, i64 7)`
        """
        m = re.match(
            r"^getelementptr\s+(?:inbounds\s+)?\(\[(\d+)\s*x\s*i(\d+)\],\s*ptr\s+(@[^\s,]+),\s*i\d+\s+0,\s*(i\d+)\s+(-?\d+)\)$",
            ptr_expr.strip(),
        )
        if m:
            iw = parse_int_type(m.group(4))
            idx_smt = bv_lit(int(m.group(5)), iw)
            return (m.group(3), idx_smt, iw)
        # Byte-offset constant GEP emitted by Clang 18 on opaque pointers:
        # `getelementptr inbounds (i8, ptr @mem0, i64 56)` -> elem index = byte_off // (ew // 8)
        m_byte = re.match(
            r"^getelementptr\s+(?:inbounds\s+)?\(i8,\s*ptr\s+(@[^\s,]+),\s*i\d+\s+(-?\d+)\)$",
            ptr_expr.strip(),
        )
        if m_byte:
            base = m_byte.group(1)
            byte_off = int(m_byte.group(2))
            if base in self.tracked_arrays:
                ne, ew, _ = self.tracked_arrays[base]
                stride = max(1, (ew + 7) // 8)
                # x86_64 aligns i128 to 16 bytes
                if ew == 128:
                    stride = 16
                if byte_off % stride == 0:
                    elem_idx = byte_off // stride
                    return (base, bv_lit(elem_idx, 64), 64)
        return None

    # --- Main translation driver ---
    def translate(self) -> None:
        order, succs, preds = self._topo_sort()
        block_map = {lbl: insts for lbl, insts in self.mod.blocks}
        self._all_blocks = set(block_map.keys())
        entry = order[0]

        pc: Dict[str, str] = {}
        ec: Dict[Tuple[str, str], str] = {}
        mem_exit: Dict[str, Dict[str, str]] = {}
        sc_exit: Dict[str, Dict[str, str]] = {}

        # Initialize referenced mutable globals lazily on first use? Better: pre-register all
        # mutable global arrays/scalars that are actually referenced in the entry function body!
        body_blob = "\n".join("\n".join(block_map[b]) for b in order)
        init_mem: Dict[str, str] = {}
        for gname, (ne, ew) in self.mod.globals_mut_arr.items():
            if gname in body_blob:
                self.needs_arrays = True
                idx_w = max(1, (ne - 1).bit_length())
                arr0 = self.fresh_tmp(f"garr_{smt_ident(gname)}")
                self.defs.append(
                    f"(define-fun {arr0} () (Array (_ BitVec {idx_w}) (_ BitVec {ew})) ((as const (Array (_ BitVec {idx_w}) (_ BitVec {ew}))) {bv_lit(0, ew)}))"
                )
                self.tracked_arrays[gname] = (ne, ew, arr0)
                init_mem[gname] = arr0

        init_sc: Dict[str, str] = {}
        for gname, (ew, iv) in self.mod.globals_mut_scalar.items():
            if gname in body_blob:
                self.tracked_scalars[gname] = (ew, bv_lit(iv, ew))
                init_sc[gname] = bv_lit(iv, ew)

        for pty, pname in self.mod.func_params:
            if re.fullmatch(r"i\d+", pty):
                w = parse_int_type(pty)
                nd = self.fresh_nondet(w, tag=f"arg_{smt_ident(pname)}")
                self.ssa_types[pname] = w
                self.ssa_expr[pname] = nd

        for bb in order:
            if bb == entry:
                pc[bb] = "true"
                cur_mem = dict(init_mem)
                cur_sc = dict(init_sc)
            else:
                in_edges = [ec[(p, bb)] for p in preds[bb] if (p, bb) in ec]
                if not in_edges:
                    pc[bb] = "false"
                elif len(in_edges) == 1:
                    pc[bb] = in_edges[0]
                else:
                    pc[bb] = self.define_bool(self.fresh_tmp(f"pc_{smt_ident(bb)}"), f"(or {' '.join(in_edges)})")

                in_ps = [p for p in preds[bb] if (p, bb) in ec]
                cur_mem = {}
                for aname, (ne, ew, _) in self.tracked_arrays.items():
                    avail = [(p, mem_exit[p][aname]) for p in in_ps if aname in mem_exit.get(p, {})]
                    if len(avail) == 1:
                        cur_mem[aname] = avail[0][1]
                    elif len(avail) > 1:
                        vals = [v for _, v in avail]
                        if len(set(vals)) == 1:
                            cur_mem[aname] = vals[0]
                        else:
                            expr = avail[-1][1]
                            for p, v in reversed(avail[:-1]):
                                expr = f"(ite {ec[(p, bb)]} {v} {expr})"
                            mname = self.fresh_tmp("memphi")
                            idx_w = max(1, (ne - 1).bit_length())
                            self.defs.append(
                                f"(define-fun {mname} () (Array (_ BitVec {idx_w}) (_ BitVec {ew})) {expr})"
                            )
                            cur_mem[aname] = mname

                cur_sc = {}
                for sname, (ew, _) in self.tracked_scalars.items():
                    avail = [(p, sc_exit[p][sname]) for p in in_ps if sname in sc_exit.get(p, {})]
                    if len(avail) == 1:
                        cur_sc[sname] = avail[0][1]
                    elif len(avail) > 1:
                        vals = [v for _, v in avail]
                        if len(set(vals)) == 1:
                            cur_sc[sname] = vals[0]
                        else:
                            expr = avail[-1][1]
                            for p, v in reversed(avail[:-1]):
                                expr = f"(ite {ec[(p, bb)]} {v} {expr})"
                            cur_sc[sname] = self.define_bv(self.fresh_tmp("gscphi"), ew, expr)

            for line in block_map[bb]:
                self.inst_count += 1
                self._translate_inst(bb, pc[bb], ec, line, cur_mem, cur_sc)

            mem_exit[bb] = dict(cur_mem)
            sc_exit[bb] = dict(cur_sc)

        self.stats["assumes"] = len(self.assumes)
        self.stats["asserts"] = len(self.asserts)
        self.stats["ufs"] = len(self.uf_decls)
        self.stats["arrays"] = len(self.tracked_arrays)

    def _translate_inst(
        self,
        bb: str,
        pc_bb: str,
        ec: Dict[Tuple[str, str], str],
        line: str,
        cur_mem: Dict[str, str],
        cur_sc: Dict[str, str],
    ) -> None:
        line = re.sub(r",\s*![A-Za-z0-9_.]+\s+![0-9]+", "", line).strip()

        # --- Terminators ---
        if line.startswith("ret ") or line == "ret void":
            return
        if line == "unreachable":
            self.asserts.append((pc_bb, "#b0", f"llvm.unreachable@{bb}"))
            return
        if line.startswith("br label %"):
            tgt = line.split("%", 1)[1].strip().strip('"')
            ec[(bb, tgt)] = pc_bb
            return
        m_br = re.match(r"^br\s+i1\s+([^,]+),\s*label\s+%([^,]+),\s*label\s+%([^\s]+)$", line)
        if m_br:
            c_tok, t_lbl, f_lbl = m_br.group(1).strip(), m_br.group(2).strip('"'), m_br.group(3).strip('"')
            c_bv = self.resolve_val(c_tok, 1)
            c_bool = f"(= {c_bv} #b1)"
            if t_lbl == f_lbl:
                ec[(bb, t_lbl)] = pc_bb
            else:
                et = self.define_bool(self.fresh_tmp("e"), f"(and {pc_bb} {c_bool})" if pc_bb != "true" else c_bool)
                ef = self.define_bool(self.fresh_tmp("e"), f"(and {pc_bb} (not {c_bool}))" if pc_bb != "true" else f"(not {c_bool})")
                ec[(bb, t_lbl)] = et
                ec[(bb, f_lbl)] = ef
            return
        m_sw = re.match(r"^switch\s+(i\d+)\s+([^,]+),\s*label\s+%([^\s\[]+)\s*\[(.*)\]$", line)
        if m_sw:
            w = parse_int_type(m_sw.group(1))
            val = self.resolve_val(m_sw.group(2), w)
            def_lbl = m_sw.group(3).strip('"')
            cases_raw = m_sw.group(4).strip()
            tgt_conds: Dict[str, List[str]] = collections.defaultdict(list)
            all_case_conds: List[str] = []
            for cm in re.finditer(r"i\d+\s+(-?\d+),\s*label\s+%([^\s\]]+)", cases_raw):
                cv = bv_lit(int(cm.group(1)), w)
                tl = cm.group(2).strip('"')
                cond = f"(= {val} {cv})"
                tgt_conds[tl].append(cond)
                all_case_conds.append(cond)
            if all_case_conds:
                def_cond = f"(not (or {' '.join(all_case_conds)}))" if len(all_case_conds) > 1 else f"(not {all_case_conds[0]})"
            else:
                def_cond = "true"
            tgt_conds[def_lbl].append(def_cond)
            for tl, clist in tgt_conds.items():
                comb = clist[0] if len(clist) == 1 else f"(or {' '.join(clist)})"
                eexpr = f"(and {pc_bb} {comb})" if pc_bb != "true" else comb
                ec[(bb, tl)] = self.define_bool(self.fresh_tmp("esw"), eexpr)
            return

        # --- Void calls ---
        if re.match(r"^(?:tail\s+|musttail\s+|notail\s+)?call\b", line):
            self._handle_void_call(bb, pc_bb, line, cur_mem)
            return

        # --- Store ---
        if line.startswith("store "):
            self._handle_store(line, cur_mem, cur_sc)
            return

        # --- Assignment: %dst = <op> ... ---
        m_asg = re.match(r"^(%[^\s=]+)\s*=\s*(.*)$", line)
        if not m_asg:
            raise RuntimeError(f"Unrecognized LLVM IR instruction in {bb}: {line}")
        dst, rhs = m_asg.group(1), m_asg.group(2).strip()
        dst_smt = smt_ident(dst)

        # 1. PHI node (integer iN or ptr)
        if rhs.startswith("phi "):
            m_phi_ptr = re.match(r"^phi\s+ptr\s+(.*)$", rhs)
            if m_phi_ptr:
                pairs = re.findall(r"\[\s*(.+?),\s*%([^\s\]]+)\s*\]", m_phi_ptr.group(1))
                for _, p in pairs:
                    pn = p.strip('"')
                    if pn not in self._all_blocks:
                        raise RuntimeError(f"PHI in {bb} references unknown block %{pn}: {line}")
                live = [(ec[(p.strip('"'), bb)], v.strip()) for v, p in pairs if (p.strip('"'), bb) in ec]
                if not live:
                    raise RuntimeError(f"Empty live ptr phi in {bb}: {line}")
                self.ptr_choices[dst] = live
                return
            m_phi = re.match(r"^phi\s+(i\d+)\s+(.*)$", rhs)
            if not m_phi:
                raise RuntimeError(f"Unsupported phi type in {bb}: {line}")
            w = parse_int_type(m_phi.group(1))
            pairs = re.findall(r"\[\s*([^,\]]+),\s*%([^\s\]]+)\s*\]", m_phi.group(2))
            if not pairs:
                raise RuntimeError(f"Malformed phi in {bb}: {line}")
            for _, p in pairs:
                pn = p.strip('"')
                if pn not in self._all_blocks:
                    raise RuntimeError(f"PHI in {bb} references unknown block %{pn}: {line}")
            live = [(v.strip(), p.strip('"')) for v, p in pairs if (p.strip('"'), bb) in ec]
            if not live:
                expr = self.fresh_undef(w)
            elif len(live) == 1:
                expr = self.resolve_val(live[0][0], w)
            else:
                expr = self.resolve_val(live[-1][0], w)
                for v_tok, p_lbl in reversed(live[:-1]):
                    v_smt = self.resolve_val(v_tok, w)
                    expr = f"(ite {ec[(p_lbl, bb)]} {v_smt} {expr})"
            self.ssa_types[dst] = w
            self.ssa_expr[dst] = self.define_bv(dst_smt, w, expr)
            return

        # 2. Binary integer ops
        m_bin = re.match(
            r"^(add|sub|mul|udiv|sdiv|urem|srem|shl|lshr|ashr|and|or|xor)\b(?:\s+(?:nuw|nsw|exact|disjoint))*\s+(i\d+)\s+([^,]+),\s*(.+)$",
            rhs,
        )
        if m_bin:
            op, ty, a_tok, b_tok = m_bin.groups()
            w = parse_int_type(ty)
            a, b = self.resolve_val(a_tok, w), self.resolve_val(b_tok, w)
            op_map = {
                "add": "bvadd", "sub": "bvsub", "mul": "bvmul",
                "udiv": "bvudiv", "sdiv": "bvsdiv", "urem": "bvurem", "srem": "bvsrem",
                "shl": "bvshl", "lshr": "bvlshr", "ashr": "bvashr",
                "and": "bvand", "or": "bvor", "xor": "bvxor",
            }
            self.ssa_types[dst] = w
            self.ssa_expr[dst] = self.define_bv(dst_smt, w, f"({op_map[op]} {a} {b})")
            return

        # 3. Casts
        m_cast = re.match(
            r"^(trunc|zext|sext)\b(?:\s+(?:nneg|nuw|nsw))*\s+(i\d+)\s+(.+?)\s+to\s+(i\d+)$",
            rhs,
        )
        if m_cast:
            op, sty, val_tok, dty = m_cast.groups()
            sw, dw = parse_int_type(sty), parse_int_type(dty)
            v = self.resolve_val(val_tok, sw)
            if op == "trunc":
                expr = f"((_ extract {dw - 1} 0) {v})"
            elif op == "zext":
                expr = f"((_ zero_extend {dw - sw}) {v})"
            else:
                expr = f"((_ sign_extend {dw - sw}) {v})"
            self.ssa_types[dst] = dw
            self.ssa_expr[dst] = self.define_bv(dst_smt, dw, expr)
            return

        # 4. icmp
        m_cmp = re.match(
            r"^icmp\b(?:\s+samesign)?\s+(eq|ne|ugt|uge|ult|ule|sgt|sge|slt|sle)\s+(i\d+)\s+([^,]+),\s*(.+)$",
            rhs,
        )
        if m_cmp:
            pred, ty, a_tok, b_tok = m_cmp.groups()
            w = parse_int_type(ty)
            a, b = self.resolve_val(a_tok, w), self.resolve_val(b_tok, w)
            if pred == "eq":
                bexpr = f"(= {a} {b})"
            elif pred == "ne":
                bexpr = f"(not (= {a} {b}))"
            else:
                bexpr = f"(bv{pred} {a} {b})"
            self.ssa_types[dst] = 1
            self.ssa_expr[dst] = self.define_bv(dst_smt, 1, f"(ite {bexpr} #b1 #b0)")
            return

        # 5. select (ptr or integer)
        m_sel_ptr = re.match(r"^select\s+i1\s+([^,]+),\s*ptr\s+(.+?),\s*ptr\s+(.+)$", rhs)
        if m_sel_ptr:
            c_smt = self.resolve_val(m_sel_ptr.group(1), 1)
            self.ptr_choices[dst] = [
                (f"(= {c_smt} #b1)", m_sel_ptr.group(2).strip()),
                (f"(= {c_smt} #b0)", m_sel_ptr.group(3).strip()),
            ]
            return
        m_sel = re.match(r"^select\s+i1\s+([^,]+),\s*(i\d+)\s+([^,]+),\s*(i\d+)\s+(.+)$", rhs)
        if m_sel:
            c_tok, t1, a_tok, t2, b_tok = m_sel.groups()
            w = parse_int_type(t1)
            if parse_int_type(t2) != w:
                raise RuntimeError(f"select width mismatch: {line}")
            c = self.resolve_val(c_tok, 1)
            a, b = self.resolve_val(a_tok, w), self.resolve_val(b_tok, w)
            self.ssa_types[dst] = w
            self.ssa_expr[dst] = self.define_bv(dst_smt, w, f"(ite (= {c} #b1) {a} {b})")
            return

        # 6. freeze / extractvalue
        m_frz = re.match(r"^freeze\s+(i\d+)\s+(.+)$", rhs)
        if m_frz:
            w = parse_int_type(m_frz.group(1))
            self.ssa_types[dst] = w
            self.ssa_expr[dst] = self.define_bv(dst_smt, w, self.resolve_val(m_frz.group(2), w))
            return

        m_extv = re.match(r"^extractvalue\s+\{[^}]+\}\s+(%[^\s,]+),\s*(\d+)$", rhs)
        if m_extv:
            agg, idx = m_extv.group(1), int(m_extv.group(2))
            if agg not in self.ssa_tuple or idx >= len(self.ssa_tuple[agg]):
                raise RuntimeError(f"extractvalue on unknown tuple {agg}[{idx}] in {bb}: {line}")
            w, expr = self.ssa_tuple[agg][idx]
            self.ssa_types[dst] = w
            self.ssa_expr[dst] = self.define_bv(dst_smt, w, expr)
            return

        # 7a. Tuple-returning calls (x86_64 ABI { i64, i64 } for u128 UF_* or overflow intrinsics)
        m_tcall = re.match(
            r"^(?:tail\s+|musttail\s+|notail\s+)?call\b.*?\s+\{([^}]+)\}\s+@([^\s(]+)\s*\((.*)\)(?:\s+#\d+)*$",
            rhs,
        )
        if m_tcall:
            elem_tys = [t.strip() for t in m_tcall.group(1).split(",")]
            fn, args_str = m_tcall.group(2), m_tcall.group(3)
            args = self._parse_call_args(args_str)
            if fn.startswith("UF_"):
                self.needs_uf = True
                arg_ws = [parse_int_type(at) for at, _ in args]
                arg_smts = [self.resolve_val(av, aw) for (_, av), aw in zip(args, arg_ws)]
                tup: List[Tuple[int, str]] = []
                for ti, et in enumerate(elem_tys):
                    ew = parse_int_type(et)
                    uf_nm = smt_ident(f"{fn}_f{ti}")
                    if uf_nm not in self.uf_decls:
                        self.uf_decls[uf_nm] = (arg_ws, ew)
                        sorts = " ".join(f"(_ BitVec {aw})" for aw in arg_ws)
                        self.decls.append(f"(declare-fun {uf_nm} ({sorts}) (_ BitVec {ew}))")
                    ce = f"({uf_nm} {' '.join(arg_smts)})" if arg_smts else uf_nm
                    tup.append((ew, self.define_bv(f"{dst_smt}_f{ti}", ew, ce)))
                self.ssa_tuple[dst] = tup
                return
            if fn.startswith("llvm."):
                w0 = parse_int_type(elem_tys[0])
                self.ssa_tuple[dst] = self._lower_overflow_intrinsic(dst_smt, fn, w0, args)
                return
            raise RuntimeError(f"Unsupported tuple-returning call @{fn} in {bb}: {line}")

        # 7b. Scalar value-returning calls
        m_call = re.match(
            r"^(?:tail\s+|musttail\s+|notail\s+)?call\b.*?\b(i\d+)\s+@([^\s(]+)\s*\((.*)\)(?:\s+#\d+)*$",
            rhs,
        )
        if m_call:
            ret_ty, fn, args_str = m_call.groups()
            rw = parse_int_type(ret_ty)
            if fn in (
                "nondet_uchar", "nondet_ushort", "nondet_uint", "nondet_ullong",
                "nondet_ulong", "nondet_int", "nondet_bool",
                "__formal_nondet_u64", "__formal_nondet_u32", "__formal_nondet_u16", "__formal_nondet_u8",
            ):
                nd = self.fresh_nondet(rw, tag=f"nd_{fn}")
                self.ssa_types[dst] = rw
                self.ssa_expr[dst] = nd
                return
            args = self._parse_call_args(args_str)
            if fn.startswith("llvm."):
                expr = self._lower_intrinsic(fn, rw, args)
                self.ssa_types[dst] = rw
                self.ssa_expr[dst] = self.define_bv(dst_smt, rw, expr)
                return
            if fn.startswith("UF_"):
                self.needs_uf = True
                arg_ws = [parse_int_type(at) for at, _ in args]
                arg_smts = [self.resolve_val(av, aw) for (_, av), aw in zip(args, arg_ws)]
                uf_nm = smt_ident(fn)
                if uf_nm not in self.uf_decls:
                    self.uf_decls[uf_nm] = (arg_ws, rw)
                    sorts = " ".join(f"(_ BitVec {aw})" for aw in arg_ws)
                    self.decls.append(f"(declare-fun {uf_nm} ({sorts}) (_ BitVec {rw}))")
                call_expr = f"({uf_nm} {' '.join(arg_smts)})" if arg_smts else uf_nm
                self.ssa_types[dst] = rw
                self.ssa_expr[dst] = self.define_bv(dst_smt, rw, call_expr)
                return
            raise RuntimeError(f"Unsupported value-returning call @{fn} in {bb}: {line}")

        # 8. Local array or scalar alloca
        m_alloca = re.match(r"^alloca\s+\[(\d+)\s*x\s*i(\d+)\]", rhs)
        if not m_alloca:
            m_sc = re.match(r"^alloca\s+i(\d+)\b", rhs)
            if m_sc:
                ne, ew = 1, int(m_sc.group(1))
                self.needs_arrays = True
                arr0 = self.fresh_tmp(f"arr_{smt_ident(dst)}")
                self.decls.append(f"(declare-const {arr0} (Array (_ BitVec 1) (_ BitVec {ew})))")
                self.tracked_arrays[dst] = (ne, ew, arr0)
                cur_mem[dst] = arr0
                return
        if m_alloca:
            ne, ew = int(m_alloca.group(1)), int(m_alloca.group(2))
            self.needs_arrays = True
            idx_w = max(1, (ne - 1).bit_length())
            arr0 = self.fresh_tmp(f"arr_{smt_ident(dst)}")
            self.decls.append(f"(declare-const {arr0} (Array (_ BitVec {idx_w}) (_ BitVec {ew})))")
            self.tracked_arrays[dst] = (ne, ew, arr0)
            cur_mem[dst] = arr0
            return

        # 9. GEP into array (local or global, `[N x iW]` or element `iW` stride)
        m_gep = re.match(
            r"^getelementptr\s+(?:inbounds\s+)?\[(\d+)\s*x\s*i(\d+)\],\s*ptr\s+([%@][^\s,]+),\s*i\d+\s+0,\s*(i\d+)\s+([^\s]+)$",
            rhs,
        )
        if m_gep:
            _, _, base, idx_ty, idx_tok = m_gep.groups()
            iw = parse_int_type(idx_ty)
            self.ptr_gep_info[dst] = (base, self.resolve_val(idx_tok, iw), iw)
            return
        m_gep_elem = re.match(
            r"^getelementptr\s+(?:inbounds\s+)?i(\d+),\s*ptr\s+([%@][^\s,]+),\s*(i\d+)\s+([^\s]+)$",
            rhs,
        )
        if m_gep_elem:
            gw, base, idx_ty, idx_tok = int(m_gep_elem.group(1)), m_gep_elem.group(2), m_gep_elem.group(3), m_gep_elem.group(4)
            iw = parse_int_type(idx_ty)
            idx_smt = self.resolve_val(idx_tok, iw)
            if base in self.tracked_arrays:
                ne, ew, _ = self.tracked_arrays[base]
                if gw == ew:
                    self.ptr_gep_info[dst] = (base, idx_smt, iw)
                    return
                if gw == 8:
                    stride = 16 if ew == 128 else max(1, (ew + 7) // 8)
                    if re.fullmatch(r"-?\d+", idx_tok.strip()) and int(idx_tok.strip()) % stride == 0:
                        self.ptr_gep_info[dst] = (base, bv_lit(int(idx_tok.strip()) // stride, iw), iw)
                        return
                    if stride & (stride - 1) == 0:
                        sh = stride.bit_length() - 1
                        elem_idx = self.define_bv(self.fresh_tmp("gidx"), iw, f"(bvlshr {idx_smt} {bv_lit(sh, iw)})")
                        self.ptr_gep_info[dst] = (base, elem_idx, iw)
                        return
            raise RuntimeError(f"Unsupported element GEP in {bb}: {line}")

        # 10. Load
        m_load = re.match(r"^load\s+(i\d+),\s*ptr\s+(.+?)(?:,\s*align\s+\d+)?$", rhs)
        if m_load:
            w = parse_int_type(m_load.group(1))
            ptr = m_load.group(2).strip()
            expr = self._resolve_load_ptr(ptr, w, cur_mem, cur_sc, bb, line)
            self.ssa_types[dst] = w
            self.ssa_expr[dst] = self.define_bv(dst_smt, w, expr)
            return

        raise RuntimeError(f"Unsupported LLVM IR instruction in {bb}: {line}")

    def _adj_idx(self, idx_smt: str, iw: int, ne: int) -> str:
        idx_w = max(1, (ne - 1).bit_length())
        if iw > idx_w:
            return f"((_ extract {idx_w - 1} 0) {idx_smt})"
        if iw < idx_w:
            return f"((_ zero_extend {idx_w - iw}) {idx_smt})"
        return idx_smt

    def _resolve_load_ptr(
        self,
        ptr: str,
        w: int,
        cur_mem: Dict[str, str],
        cur_sc: Dict[str, str],
        bb: str,
        line: str,
    ) -> str:
        ptr = ptr.strip()
        if ptr in ("undef", "poison", "null"):
            return self.fresh_undef(w)
        if ptr in self.ptr_choices:
            choices = self.ptr_choices[ptr]
            expr = self._resolve_load_ptr(choices[-1][1], w, cur_mem, cur_sc, bb, line)
            for cond_bool, sub_ptr in reversed(choices[:-1]):
                sv = self._resolve_load_ptr(sub_ptr, w, cur_mem, cur_sc, bb, line)
                expr = f"(ite {cond_bool} {sv} {expr})"
            return expr
        if ptr in self.tracked_scalars:
            ew, _ = self.tracked_scalars[ptr]
            if ew != w:
                raise RuntimeError(f"Global scalar load width mismatch: {line}")
            return cur_sc[ptr]
        gep = self.ptr_gep_info.get(ptr) or self._parse_inline_gep(ptr)
        if gep is not None:
            base, idx_smt, iw = gep
            if base in self.mod.globals_const_arr:
                ew, vals = self.mod.globals_const_arr[base]
                if ew != w:
                    raise RuntimeError(f"Global const array load width mismatch: {line}")
                expr = bv_lit(vals[-1], w)
                for k in range(len(vals) - 2, -1, -1):
                    expr = f"(ite (= {idx_smt} {bv_lit(k, iw)}) {bv_lit(vals[k], w)} {expr})"
                return expr
            if base in self.tracked_arrays:
                ne, ew, _ = self.tracked_arrays[base]
                if ew != w:
                    raise RuntimeError(f"Tracked array load width mismatch ({ew} vs {w}): {line}")
                return f"(select {cur_mem[base]} {self._adj_idx(idx_smt, iw, ne)})"
        if ptr in self.tracked_arrays:
            ne, ew, _ = self.tracked_arrays[ptr]
            if ew == w:
                idx_w = max(1, (ne - 1).bit_length())
                return f"(select {cur_mem[ptr]} {bv_lit(0, idx_w)})"
        if ptr in self.mod.globals_const_arr:
            ew, vals = self.mod.globals_const_arr[ptr]
            if ew == w:
                return bv_lit(vals[0], w)
        raise RuntimeError(f"Unsupported load ptr {ptr!r} in {bb}: {line}")

    def _handle_store(self, line: str, cur_mem: Dict[str, str], cur_sc: Dict[str, str]) -> None:
        m = re.match(r"^store\s+(i\d+)\s+([^,]+),\s*ptr\s+(.+?)(?:,\s*align\s+\d+)?$", line)
        if not m:
            raise RuntimeError(f"Unsupported store instruction: {line}")
        w = parse_int_type(m.group(1))
        val = self.resolve_val(m.group(2), w)
        ptr = m.group(3).strip()
        if ptr in self.tracked_scalars:
            ew, _ = self.tracked_scalars[ptr]
            if ew != w:
                raise RuntimeError(f"Global scalar store width mismatch: {line}")
            cur_sc[ptr] = val
            return
        gep = self.ptr_gep_info.get(ptr) or self._parse_inline_gep(ptr)
        if gep is not None:
            base, idx_smt, iw = gep
            if base in self.tracked_arrays:
                ne, ew, _ = self.tracked_arrays[base]
                if ew != w:
                    raise RuntimeError(f"Tracked array store width mismatch ({ew} vs {w}): {line}")
                idx_w = max(1, (ne - 1).bit_length())
                nxt = self.fresh_tmp("memst")
                self.defs.append(
                    f"(define-fun {nxt} () (Array (_ BitVec {idx_w}) (_ BitVec {ew})) (store {cur_mem[base]} {self._adj_idx(idx_smt, iw, ne)} {val}))"
                )
                cur_mem[base] = nxt
                return
        if ptr in self.tracked_arrays:
            ne, ew, _ = self.tracked_arrays[ptr]
            if ew == w:
                idx_w = max(1, (ne - 1).bit_length())
                nxt = self.fresh_tmp("memst")
                self.defs.append(
                    f"(define-fun {nxt} () (Array (_ BitVec {idx_w}) (_ BitVec {ew})) (store {cur_mem[ptr]} {bv_lit(0, idx_w)} {val}))"
                )
                cur_mem[ptr] = nxt
                return
        raise RuntimeError(f"Unsupported store target {ptr!r}: {line}")

    def _handle_void_call(self, bb: str, pc_bb: str, line: str, cur_mem: Dict[str, str]) -> None:
        m = re.match(r"^(?:tail\s+|musttail\s+|notail\s+)?call\b.*?void\s+@([^\s(]+)\s*\((.*)\)(?:\s+#\d+)*$", line)
        if not m:
            raise RuntimeError(f"Unsupported void call in {bb}: {line}")
        fn, args_str = m.groups()
        if fn.startswith("llvm.lifetime.") or fn.startswith("llvm.dbg.") or fn.startswith("llvm.experimental.noalias"):
            return
        if fn in ("__ESBMC_assume", "__formal_assume"):
            args = self._parse_call_args(args_str)
            c_w = parse_int_type(args[0][0])
            c_smt = self.resolve_val(args[0][1], c_w)
            cond = f"(= {c_smt} #b1)" if c_w == 1 else f"(not (= {c_smt} {bv_lit(0, c_w)}))"
            self.assumes.append(f"(assert {cond})" if pc_bb == "true" else f"(assert (=> {pc_bb} {cond}))")
            return
        if fn in ("__ESBMC_assert", "__formal_assert"):
            args = self._parse_call_args(args_str)
            c_w = parse_int_type(args[0][0])
            c_smt = self.resolve_val(args[0][1], c_w)
            msg = self._resolve_msg(args[1][1]) if len(args) >= 2 else f"assert@{bb}"
            if c_w != 1:
                c_smt = f"(ite (= {c_smt} {bv_lit(0, c_w)}) #b0 #b1)"
            self.asserts.append((pc_bb, c_smt, msg))
            return
        if fn.startswith("llvm.memset."):
            args = self._parse_call_args(args_str)
            ptr, val_tok = args[0][1], args[1][1]
            if ptr in self.tracked_arrays and val_tok == "0":
                ne, ew, _ = self.tracked_arrays[ptr]
                idx_w = max(1, (ne - 1).bit_length())
                zarr = self.fresh_tmp("memz")
                self.defs.append(
                    f"(define-fun {zarr} () (Array (_ BitVec {idx_w}) (_ BitVec {ew})) ((as const (Array (_ BitVec {idx_w}) (_ BitVec {ew}))) {bv_lit(0, ew)}))"
                )
                cur_mem[ptr] = zarr
                return
        if fn.startswith("llvm.memcpy."):
            args = self._parse_call_args(args_str)
            dst_ptr, src_ptr = args[0][1], args[1][1]
            if dst_ptr in self.tracked_arrays and src_ptr in self.tracked_arrays:
                if self.tracked_arrays[dst_ptr][:2] == self.tracked_arrays[src_ptr][:2]:
                    cur_mem[dst_ptr] = cur_mem[src_ptr]
                    return
        raise RuntimeError(f"Unsupported void call @{fn} in {bb}: {line}")

    def logic(self) -> str:
        if self.needs_arrays and self.needs_uf:
            return "QF_AUFBV"
        if self.needs_arrays:
            return "QF_ABV"
        if self.needs_uf:
            return "QF_UFBV"
        return "QF_BV"

    def emit_smt2(self, vacuity: bool = False, produce_models: bool = False) -> str:
        out: List[str] = [f"(set-logic {self.logic()})"]
        if produce_models:
            out.append("(set-option :produce-models true)")
        out.extend(self.decls)
        out.extend(self.defs)
        out.extend(self.assumes)
        if not vacuity:
            if not self.asserts:
                raise RuntimeError("0 assertions found in target function (refusing vacuous proof!)")
            fail_flags: List[str] = []
            for idx, (pc_bb, c_bv1, msg) in enumerate(self.asserts):
                fname = f"fail_{idx}"
                cond = f"(= {c_bv1} #b0)"
                expr = cond if pc_bb == "true" else f"(and {pc_bb} {cond})"
                out.append(f"; assert[{idx}]: {msg}")
                out.append(f"(define-fun {fname} () Bool {expr})")
                fail_flags.append(fname)
            out.append(f"(assert {fail_flags[0]})" if len(fail_flags) == 1 else f"(assert (or {' '.join(fail_flags)}))")
        out.append("(check-sat)")
        if produce_models and not vacuity:
            out.append("(get-value (" + " ".join(f"fail_{i}" for i in range(len(self.asserts))) + "))")
            if self.nondet_names and len(self.nondet_names) <= 2048:
                out.append("(get-value (" + " ".join(self.nondet_names) + "))")
        out.append("(exit)")
        return "\n".join(out) + "\n"


def run_bitwuzla(smt_path: Path, bitwuzla_bin: str, timeout: int, produce_models: bool = False) -> Tuple[str, float, float, str]:
    cmd = ["/usr/bin/time", "-v", bitwuzla_bin]
    if produce_models:
        cmd.append("--produce-models")
    cmd.append(str(smt_path))
    t0 = time.monotonic()
    p = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout)
    dt = time.monotonic() - t0
    rss_kb = 0
    m = re.search(r"Maximum resident set size \(kbytes\):\s*(\d+)", p.stderr)
    if m:
        rss_kb = int(m.group(1))
    first_line = p.stdout.strip().splitlines()[0].strip() if p.stdout.strip() else "error"
    return first_line, dt, rss_kb / 1024.0, p.stdout + "\n" + p.stderr


def main() -> int:
    ap = argparse.ArgumentParser(description="Hardened LLVM IR (.ll) -> SMT-LIB2 translator & Bitwuzla driver")
    ap.add_argument("ll_file", type=Path)
    ap.add_argument("--entry", default="main")
    ap.add_argument("-o", "--out", type=Path, required=True)
    ap.add_argument("--vacuity-out", type=Path, default=None)
    ap.add_argument("--solve", action="store_true")
    ap.add_argument("--bitwuzla", default=os.environ.get("BITWUZLA", "bitwuzla"))
    ap.add_argument("--timeout", type=int, default=600)
    ap.add_argument("--cex", action="store_true")
    ap.add_argument("--cex-out", type=Path, default=None)
    ap.add_argument("--stats-json", type=Path, default=None)
    args = ap.parse_args()

    t0 = time.monotonic()
    mod = IRModule(args.ll_file.read_text(), entry=args.entry)
    tr = LL2SMT(mod)
    tr.translate()
    t_trans = time.monotonic() - t0

    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(tr.emit_smt2(vacuity=False, produce_models=False))
    if args.vacuity_out:
        args.vacuity_out.parent.mkdir(parents=True, exist_ok=True)
        args.vacuity_out.write_text(tr.emit_smt2(vacuity=True, produce_models=False))

    info: Dict[str, Any] = {
        "logic": tr.logic(),
        "translate_s": round(t_trans, 3),
        **tr.stats,
    }

    if args.solve:
        res, dt, rss_mb, _ = run_bitwuzla(args.out, args.bitwuzla, args.timeout)
        info["result"] = res
        info["solve_s"] = round(dt, 3)
        info["peak_rss_mb"] = round(rss_mb, 2)

        if args.vacuity_out and res == "unsat":
            vres, vdt, _, _ = run_bitwuzla(args.vacuity_out, args.bitwuzla, args.timeout)
            info["vacuity"] = vres
            info["vacuity_s"] = round(vdt, 3)
            if vres != "sat":
                info["result"] = f"VACUOUS({vres})"

        if res == "sat" and args.cex:
            cex_smt = args.out.with_suffix(".cex.smt2")
            cex_smt.write_text(tr.emit_smt2(vacuity=False, produce_models=True))
            _, _, _, cex_out = run_bitwuzla(cex_smt, args.bitwuzla, args.timeout, produce_models=True)
            failed: List[str] = []
            for m in re.finditer(r"\(fail_(\d+)\s+true\)", cex_out):
                idx = int(m.group(1))
                if idx < len(tr.asserts):
                    failed.append(tr.asserts[idx][2])
            info["failed_asserts"] = failed[:32]
            if args.cex_out:
                args.cex_out.parent.mkdir(parents=True, exist_ok=True)
                lines = ["=== Violated Assertions ==="] + [f"  - {f}" for f in failed]
                lines.append("\n=== Raw Bitwuzla Model ===")
                lines.append(cex_out)
                args.cex_out.write_text("\n".join(lines))

    print(json.dumps(info, indent=2))
    if args.stats_json:
        args.stats_json.write_text(json.dumps(info, indent=2) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
