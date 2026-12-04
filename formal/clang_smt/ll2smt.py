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


def decode_llvm_cstr_bytes(raw: str) -> List[int]:
    m = re.search(r'c"((?:[^"\\]|\\.)*)"', raw)
    if not m:
        return []
    s = m.group(1)
    out: List[int] = []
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
    return out


def decode_llvm_cstr(raw: str) -> str:
    bs = bytes(decode_llvm_cstr_bytes(raw))
    return bs.rstrip(b"\x00").decode("utf-8", errors="replace") if bs else raw.strip()


# ---------------------------------------------------------------------------
# LLVM IR Module Parser
# ---------------------------------------------------------------------------

class IRModule:
    def __init__(self, text: str, entry: str) -> None:
        self.text = text
        self.entry = entry
        self.globals_str: Dict[str, str] = {}
        self.globals_const_arr: Dict[str, Tuple[int, List[int]]] = {}  # @name -> (elem_bits, [vals])
        self.globals_const_bytes: Dict[str, List[int]] = {}            # @name -> little-endian constant byte image
        self.globals_mut_arr: Dict[str, Tuple[int, int]] = {}          # @name -> (n_elems, elem_bits)
        self.globals_mut_struct_arr: Dict[str, Tuple[int, str]] = {}   # @name -> (n_elems, elem_struct_ty)
        self.globals_mut_scalar: Dict[str, Tuple[int, int]] = {}       # @name -> (elem_bits, init_val)
        self.struct_types: Dict[str, str] = {}                         # %struct.Foo -> "{ ... }" or "<{ ... }>"
        self._deferred_const_globals: List[Tuple[str, str, str]] = []  # (gname, ty, init_str) parsed after struct_types
        self._layout_cache: Dict[str, Tuple[int, int]] = {}
        self._field_cache: Dict[str, List[Tuple[int, str]]] = {}
        self.func_params: List[Tuple[str, str]] = []
        self.func_ret_ty: str = "void"
        self.blocks: List[Tuple[str, List[str]]] = []
        self._parse()

    def _parse(self) -> None:
        for line in self.text.splitlines():
            s = line.strip()
            if not s or s.startswith(";"):
                continue
            # Named struct type definitions: %"struct.Foo" = type { ... } or <{ ... }>
            m_st = re.match(r'^((?:%"[^"]+"|%[^\s=]+))\s*=\s*type\s+(.*)$', s)
            if m_st:
                self.struct_types[m_st.group(1)] = m_st.group(2).strip()
                continue
            # String constants (assertion messages + Clang byte LUTs encoded as c"\00\01...")
            m_str = re.match(r'^(@[^\s=]+)\s*=.*constant\s+\[(\d+)\s*x\s*i8\]\s*(c".*")', s)
            if m_str:
                gname, cnt_s, raw_s = m_str.group(1), int(m_str.group(2)), m_str.group(3)
                self.globals_str[gname] = decode_llvm_cstr(raw_s)
                bs = decode_llvm_cstr_bytes(raw_s)
                if len(bs) == cnt_s:
                    self.globals_const_arr[gname] = (8, bs)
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
            # Mutable global arrays (e.g., Sram<T, N>::v[N] and large Rtl::State::mem*[N])
            m_garr = re.match(
                r'^(@[^\s=]+)\s*=.*\bglobal\s+\[(\d+)\s*x\s*i(\d+)\]\s*(?:zeroinitializer|undef)\b',
                s,
            )
            if m_garr:
                self.globals_mut_arr[m_garr.group(1)] = (int(m_garr.group(2)), int(m_garr.group(3)))
                continue
            m_gsarr = re.match(
                r'^(@[^\s=]+)\s*=.*\bglobal\s+\[(\d+)\s*x\s*([^\]]+)\]\s*(?:zeroinitializer|undef)\b',
                s,
            )
            if m_gsarr:
                self.globals_mut_struct_arr[m_gsarr.group(1)] = (int(m_gsarr.group(2)), m_gsarr.group(3).strip())
                continue
            # Constant global aggregate/struct arrays (e.g., static constexpr Region kRegions[6] = {...})
            m_carr = re.match(
                r'^(@[^\s=]+)\s*=.*\bconstant\s+(\[\d+\s*x\s*[^\]]+\])\s+(.+?)(?:,\s*(?:align\s+\d+|comdat\b.*|section\b.*))*$',
                s,
            )
            if m_carr:
                self._deferred_const_globals.append((m_carr.group(1), m_carr.group(2).strip(), m_carr.group(3).strip()))
                continue
            # Constant global literal/packed structs (e.g., Clang splitting trailing-zero LUTs into <{ [8 x i8], [8 x i8] }>)
            m_cstruct = re.match(
                r'^(@[^\s=]+)\s*=.*\bconstant\s+(<\{[^}]+\}>|\{[^}]+\})\s+(.+?)(?:,\s*(?:align\s+\d+|comdat\b.*|section\b.*))*$',
                s,
            )
            if m_cstruct:
                self._deferred_const_globals.append((m_cstruct.group(1), m_cstruct.group(2).strip(), m_cstruct.group(3).strip()))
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

        # Finalize deferred constant global struct/aggregate arrays now that all struct_types are parsed
        for gname, gty, ginit in self._deferred_const_globals:
            if gname in self.globals_const_arr or gname in self.globals_str:
                continue
            bs = self.serialize_const(gty, ginit)
            if bs is not None:
                self.globals_const_bytes[gname] = bs

    def serialize_const(self, ty: str, init_s: str) -> Optional[List[int]]:
        """Serialize an LLVM constant aggregate/scalar initializer into little-endian bytes."""
        ty = ty.strip()
        init_s = init_s.strip()
        try:
            sz, _ = self.type_layout(ty)
        except Exception:
            return None
        if init_s in ("zeroinitializer", "undef", "poison"):
            return [0] * sz
        if re.fullmatch(r"i\d+", ty):
            tok = init_s
            if tok == "true":
                v = 1
            elif tok == "false":
                v = 0
            elif re.fullmatch(r"-?\d+", tok):
                v = int(tok)
            else:
                return None
            mask = (1 << (sz * 8)) - 1
            v &= mask
            return [(v >> (8 * k)) & 0xFF for k in range(sz)]
        if ty.startswith("[") and ty.endswith("]"):
            m = re.match(r"^\[\s*(\d+)\s*x\s*(.+)\]$", ty)
            if not m:
                return None
            cnt = int(m.group(1))
            ety = m.group(2).strip()
            if ety == "i8" and init_s.startswith('c"') and init_s.endswith('"'):
                bs = decode_llvm_cstr_bytes(init_s)
                if len(bs) == cnt:
                    return bs
                return None
            if not (init_s.startswith("[") and init_s.endswith("]")):
                return None
            items = split_top_level(init_s[1:-1].strip(), ",")
            if len(items) != cnt:
                return None
            out: List[int] = []
            for it in items:
                it = it.strip()
                if not it.startswith(ety):
                    return None
                sub = self.serialize_const(ety, it[len(ety):].strip())
                if sub is None:
                    return None
                out.extend(sub)
            return out
        # Struct type (named or literal)
        body = self.struct_types.get(ty, ty)
        if (body.startswith("{") and body.endswith("}")) or (body.startswith("<{") and body.endswith("}>")):
            packed = init_s.startswith("<{") and init_s.endswith("}>")
            if packed:
                inner = init_s[2:-2].strip()
            elif init_s.startswith("{") and init_s.endswith("}"):
                inner = init_s[1:-1].strip()
            else:
                return None
            fields = self.struct_field_offsets(ty)
            f_items = split_top_level(inner, ",") if inner else []
            if len(f_items) != len(fields):
                return None
            buf = [0] * sz
            for (foff, fty), fit in zip(fields, f_items):
                fit = fit.strip()
                if not fit.startswith(fty):
                    return None
                sub = self.serialize_const(fty, fit[len(fty):].strip())
                if sub is None:
                    return None
                buf[foff : foff + len(sub)] = sub
            return buf
        return None

    @staticmethod
    def _align_up(off: int, align: int) -> int:
        return (off + align - 1) // align * align if align > 1 else off

    def type_layout(self, ty: str) -> Tuple[int, int]:
        """Return (alloc_size_bytes, abi_align_bytes) for an LLVM IR type on x86_64 LP64."""
        ty = ty.strip()
        if ty in self._layout_cache:
            return self._layout_cache[ty]
        res: Tuple[int, int]
        if ty == "ptr":
            res = (8, 8)
        elif re.fullmatch(r"i(\d+)", ty):
            w = int(ty[1:])
            if w <= 8:
                res = (1, 1)
            elif w <= 16:
                res = (2, 2)
            elif w <= 32:
                res = (4, 4)
            elif w <= 64:
                res = (8, 8)
            elif w <= 128:
                res = (16, 16)
            else:
                nb = (w + 7) // 8
                res = (self._align_up(nb, 8), 8)
        elif ty.startswith("[") and ty.endswith("]"):
            m = re.match(r"^\[\s*(\d+)\s*x\s*(.+)\]$", ty)
            if not m:
                raise RuntimeError(f"Cannot parse array type: {ty!r}")
            cnt = int(m.group(1))
            es, ea = self.type_layout(m.group(2))
            res = (cnt * es, ea)
        elif (ty.startswith("<{") and ty.endswith("}>")) or (ty.startswith("{") and ty.endswith("}")):
            packed = ty.startswith("<{")
            inner = ty[2:-2].strip() if packed else ty[1:-1].strip()
            fields = split_top_level(inner, ",") if inner else []
            off = 0
            max_a = 1
            for f in fields:
                fs, fa = self.type_layout(f)
                if not packed:
                    off = self._align_up(off, fa)
                    max_a = max(max_a, fa)
                off += fs
            size = off if packed else self._align_up(off, max_a)
            res = (size, 1 if packed else max_a)
        elif ty in self.struct_types:
            res = self.type_layout(self.struct_types[ty])
        else:
            raise RuntimeError(f"Unsupported LLVM type for layout: {ty!r}")
        self._layout_cache[ty] = res
        return res

    def struct_field_offsets(self, ty: str) -> List[Tuple[int, str]]:
        """Return [(byte_offset, field_ty), ...] for a named or literal struct type."""
        ty = ty.strip()
        if ty in self._field_cache:
            return self._field_cache[ty]
        body = self.struct_types[ty] if ty in self.struct_types else ty
        if body.startswith("<{") and body.endswith("}>"):
            packed = True
            inner = body[2:-2].strip()
        elif body.startswith("{") and body.endswith("}"):
            packed = False
            inner = body[1:-1].strip()
        else:
            raise RuntimeError(f"Expected struct type for field lookup, got {ty!r}")
        fields = split_top_level(inner, ",") if inner else []
        out: List[Tuple[int, str]] = []
        off = 0
        for f in fields:
            f = f.strip()
            fs, fa = self.type_layout(f)
            if not packed:
                off = self._align_up(off, fa)
            out.append((off, f))
            off += fs
        self._field_cache[ty] = out
        return out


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
        self.mem_undef_counter = 0
        self.tmp_counter = 0
        self.nondet_names: List[str] = []
        self.needs_uf = False
        self.needs_arrays = False
        # Tracked arrays: large local `[N x iW]` (N>64) and mutable global `@name` -> (n_elems, elem_bits, init_expr)
        self.tracked_arrays: Dict[str, Tuple[int, int, str]] = {}
        # Optional element type for mutable global struct arrays (`Sram<StructT, N>`)
        self.tracked_array_elem_ty: Dict[str, str] = {}
        # Tracked mutable global scalars: `@name` -> (elem_bits, init_expr)
        self.tracked_scalars: Dict[str, Tuple[int, str]] = {}
        # Stack-local byte-accurate allocas (structs, small arrays, scalars, const global struct tables): `%a/@g -> size_bytes`
        self.local_allocas: Dict[str, int] = {}
        # Local pointer provenance: `%p/@g -> [(cond_bool, alloca_id_or_None, byte_off_int_or_affine_or_smt64)]`
        self.local_ptrs: Dict[str, List[Tuple[str, Optional[str], Any]]] = {}
        # GEP metadata (for global/large arrays): `%gep` -> (base_name, idx_smt, idx_w, byte_off_int)
        self.ptr_gep_info: Dict[str, Tuple[str, str, int, int]] = {}
        # Pointer PHI / select choices (for global/large arrays): `%p` -> [(cond_bool, sub_ptr_expr)]
        self.ptr_choices: Dict[str, List[Tuple[str, str]]] = {}
        self._all_blocks: Set[str] = set()
        self.inst_count = 0

        self.stats: Dict[str, Any] = {
            "blocks": len(mod.blocks),
            "ssa_defs": 0,
            "nondets": 0,
            "undefs": 0,
            "mem_undefs": 0,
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

    def fresh_mem_undef(self, width: int) -> str:
        """Adversarial unconstrained byte for unreachable OOB fallback or dead padding joins."""
        self.mem_undef_counter += 1
        nm = f"mundef_{self.mem_undef_counter}"
        self.decls.append(f"(declare-const {nm} (_ BitVec {width}))")
        self.stats["mem_undefs"] += 1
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
    def _parse_inline_gep(self, ptr_expr: str) -> Optional[Tuple[str, str, int, int]]:
        """Parse LLVM inline constant GEP targeting tracked_arrays or globals_const_arr:
           returns (base, elem_idx_smt, idx_w, byte_off_int).
        """
        s = ptr_expr.strip()
        if not s.startswith("getelementptr"):
            return None
        m_wrap = re.match(r"^getelementptr\s+(?:(?:inbounds|nuw|nusw)\s+)*\((.*)\)$", s)
        if not m_wrap:
            return None
        parts = split_top_level(m_wrap.group(1), ",")
        if len(parts) < 3:
            return None
        base_ty = parts[0].strip()
        m_bp = re.match(r"^ptr\s+(@[^\s,]+)$", parts[1].strip())
        if not m_bp:
            return None
        base = m_bp.group(1)
        if base not in self.tracked_arrays and base not in self.mod.globals_const_arr:
            return None
        idx_parts = parts[2:]
        # Array base type: `[N x ElemTy], ptr @base, i64 0, iM elem_idx[, field_indices...]`
        m_arr = re.match(r"^\[\s*(\d+)\s*x\s*(.+)\]$", base_ty)
        if m_arr and len(idx_parts) >= 2:
            t0 = idx_parts[0].strip().split()
            t1 = idx_parts[1].strip().split()
            if t0[-1] == "0" and re.fullmatch(r"-?\d+", t1[-1]):
                iw = parse_int_type(t1[0])
                elem_idx = int(t1[-1])
                boff = 0
                cur_ty = m_arr.group(2).strip()
                for ip in idx_parts[2:]:
                    tk = ip.strip().split()
                    if not re.fullmatch(r"-?\d+", tk[-1]):
                        return None
                    fi = int(tk[-1])
                    if cur_ty.startswith("[") and cur_ty.endswith("]"):
                        ma2 = re.match(r"^\[\s*(\d+)\s*x\s*(.+)\]$", cur_ty)
                        if not ma2:
                            return None
                        cur_ty = ma2.group(2).strip()
                        st, _ = self.mod.type_layout(cur_ty)
                        boff += fi * st
                    else:
                        foff, cur_ty = self.mod.struct_field_offsets(cur_ty)[fi]
                        boff += foff
                return (base, bv_lit(elem_idx, iw), iw, boff)
        # Byte-offset constant GEP: `(i8, ptr @base, i64 byte_off)`
        if base_ty == "i8" and len(idx_parts) == 1:
            t0 = idx_parts[0].strip().split()
            if re.fullmatch(r"-?\d+", t0[-1]) and base in self.tracked_arrays:
                byte_off = int(t0[-1])
                ne, ew, _ = self.tracked_arrays[base]
                if base in self.tracked_array_elem_ty:
                    stride, _ = self.mod.type_layout(self.tracked_array_elem_ty[base])
                else:
                    stride = 16 if ew == 128 else max(1, (ew + 7) // 8)
                elem_idx = byte_off // stride
                rem = byte_off % stride
                return (base, bv_lit(elem_idx, 64), 64, rem)
        return None

    def _parse_inline_local_gep(self, ptr_expr: str) -> Optional[List[Tuple[str, Optional[str], Any]]]:
        """Parse inline constant GEP targeting a read-only const global in local_ptrs."""
        s = ptr_expr.strip()
        if not s.startswith("getelementptr"):
            return None
        m_wrap = re.match(r"^getelementptr\s+(?:(?:inbounds|nuw|nusw)\s+)*\((.*)\)$", s)
        if not m_wrap:
            return None
        parts = split_top_level(m_wrap.group(1), ",")
        if len(parts) < 3:
            return None
        base_ty = parts[0].strip()
        m_bp = re.match(r"^ptr\s+(@[^\s,]+)$", parts[1].strip())
        if not m_bp or m_bp.group(1) not in self.local_ptrs:
            return None
        return self._gep_local_ptr(m_bp.group(1), base_ty, parts[2:], "<const-gep>", s)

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
        lmem_exit: Dict[str, Dict[str, List[Optional[str]]]] = {}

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

        for gname, (ne, elem_ty) in self.mod.globals_mut_struct_arr.items():
            if gname in body_blob:
                elem_sz, _ = self.mod.type_layout(elem_ty)
                ew = elem_sz * 8
                self.needs_arrays = True
                idx_w = max(1, (ne - 1).bit_length())
                arr0 = self.fresh_tmp(f"gsarr_{smt_ident(gname)}")
                self.defs.append(
                    f"(define-fun {arr0} () (Array (_ BitVec {idx_w}) (_ BitVec {ew})) ((as const (Array (_ BitVec {idx_w}) (_ BitVec {ew}))) {bv_lit(0, ew)}))"
                )
                self.tracked_arrays[gname] = (ne, ew, arr0)
                self.tracked_array_elem_ty[gname] = elem_ty
                init_mem[gname] = arr0

        init_lmem: Dict[str, List[Optional[str]]] = {}
        for gname, byte_list in self.mod.globals_const_bytes.items():
            if gname in body_blob:
                self.local_allocas[gname] = len(byte_list)
                init_lmem[gname] = [bv_lit(b, 8) for b in byte_list]
                self.local_ptrs[gname] = [("true", gname, 0)]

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
                cur_lmem: Dict[str, List[Optional[str]]] = dict(init_lmem)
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

                cur_lmem = {}
                for aname, sz in self.local_allocas.items():
                    avail_lm = [(p, lmem_exit[p][aname]) for p in in_ps if aname in lmem_exit.get(p, {})]
                    if len(avail_lm) == 1:
                        cur_lmem[aname] = avail_lm[0][1]
                    elif len(avail_lm) > 1:
                        first_buf = avail_lm[0][1]
                        if all(buf is first_buf for _, buf in avail_lm[1:]):
                            cur_lmem[aname] = first_buf
                        else:
                            merged: List[Optional[str]] = [None] * sz
                            for bi in range(sz):
                                b0 = first_buf[bi]
                                if all(buf[bi] == b0 for _, buf in avail_lm[1:]):
                                    merged[bi] = b0
                                else:
                                    # Check if all non-None bytes are identical and None only on unreachable/dead slots
                                    expr = avail_lm[-1][1][bi]
                                    if expr is None:
                                        expr = self.fresh_mem_undef(8)
                                    for p, buf in reversed(avail_lm[:-1]):
                                        bv = buf[bi]
                                        if bv is None:
                                            bv = self.fresh_mem_undef(8)
                                        expr = f"(ite {ec[(p, bb)]} {bv} {expr})"
                                    merged[bi] = self.define_bv(self.fresh_tmp("lmphi"), 8, expr)
                            cur_lmem[aname] = merged

            for line in block_map[bb]:
                self.inst_count += 1
                self._translate_inst(bb, pc[bb], ec, line, cur_mem, cur_sc, cur_lmem)

            mem_exit[bb] = dict(cur_mem)
            sc_exit[bb] = dict(cur_sc)
            lmem_exit[bb] = dict(cur_lmem)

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
        cur_lmem: Dict[str, List[Optional[str]]],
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
            self._handle_void_call(bb, pc_bb, line, cur_mem, cur_lmem)
            return

        # --- Store ---
        if line.startswith("store "):
            self._handle_store(line, cur_mem, cur_sc, cur_lmem)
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
                lcomb = self._combine_local_ptrs(live)
                if lcomb is not None:
                    self.local_ptrs[dst] = lcomb
                else:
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
            live = [
                (f"(= {c_smt} #b1)", m_sel_ptr.group(2).strip()),
                (f"(= {c_smt} #b0)", m_sel_ptr.group(3).strip()),
            ]
            lcomb = self._combine_local_ptrs(live)
            if lcomb is not None:
                self.local_ptrs[dst] = lcomb
            else:
                self.ptr_choices[dst] = live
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

        # 8. Local alloca (large [N x iW] N>64 -> QF_ABV SMT Array; structs / small arrays / scalars -> pure QF_BV byte buffer)
        if rhs.startswith("alloca "):
            aparts = split_top_level(rhs[len("alloca "):].strip(), ",")
            aty = aparts[0].strip()
            count = 1
            for extra in aparts[1:]:
                es = extra.strip()
                if es.startswith("align ") or es.startswith("addrspace"):
                    continue
                m_cnt = re.match(r"^i\d+\s+(\d+)$", es)
                if m_cnt:
                    count = int(m_cnt.group(1))
                else:
                    raise RuntimeError(f"Unsupported dynamic/complex alloca in {bb}: {line}")
            m_big_arr = re.fullmatch(r"\[\s*(\d+)\s*x\s*i(\d+)\s*\]", aty)
            if (
                m_big_arr
                and count == 1
                and int(m_big_arr.group(1)) > 64
                and int(m_big_arr.group(2)) >= 16
                and int(m_big_arr.group(1)) * ((int(m_big_arr.group(2)) + 7) // 8) >= 1024
            ):
                ne, ew = int(m_big_arr.group(1)), int(m_big_arr.group(2))
                self.needs_arrays = True
                idx_w = max(1, (ne - 1).bit_length())
                arr0 = self.fresh_tmp(f"arr_{smt_ident(dst)}")
                self.decls.append(f"(declare-const {arr0} (Array (_ BitVec {idx_w}) (_ BitVec {ew})))")
                self.tracked_arrays[dst] = (ne, ew, arr0)
                cur_mem[dst] = arr0
                return
            sz_one, _ = self.mod.type_layout(aty)
            sz = sz_one * count
            if sz <= 0 or sz > 65536:
                raise RuntimeError(f"Local alloca size {sz} out of supported range (1..65536) in {bb}: {line}")
            self.local_allocas[dst] = sz
            cur_lmem[dst] = [None] * sz
            self.local_ptrs[dst] = [("true", dst, 0)]
            return

        # 9. GEP (stack-local struct/array/scalar OR global/large tracked array including Sram<StructT, N>)
        if rhs.startswith("getelementptr "):
            gep_rest = re.sub(r"^getelementptr\s+(?:(?:inbounds|nuw|nusw)\s+)*", "", rhs).strip()
            gparts = split_top_level(gep_rest, ",")
            if len(gparts) >= 3:
                base_ty = gparts[0].strip()
                m_bp = re.match(r"^ptr\s+(.+)$", gparts[1].strip())
                if m_bp:
                    base_tok = m_bp.group(1).strip()
                    if base_tok in self.local_ptrs:
                        self.local_ptrs[dst] = self._gep_local_ptr(base_tok, base_ty, gparts[2:], bb, line)
                        return
                    # Inline const-gep base targeting a const global in local_ptrs
                    ig_loc = self._parse_inline_local_gep(base_tok)
                    if ig_loc is not None:
                        tmp_k = f"__ig_{self.inst_count}"
                        self.local_ptrs[tmp_k] = ig_loc
                        self.local_ptrs[dst] = self._gep_local_ptr(tmp_k, base_ty, gparts[2:], bb, line)
                        return
                    # Tracked array / Sram<T, N> GEP: direct `[N x ElemTy]` or chained field/byte offset
                    sram_res = self._gep_tracked_array(base_tok, base_ty, gparts[2:], bb, line)
                    if sram_res is not None:
                        self.ptr_gep_info[dst] = sram_res
                        return
            raise RuntimeError(f"Unsupported GEP in {bb}: {line}")

        # 10. Load
        m_load = re.match(r"^load\s+(i\d+),\s*ptr\s+(.+?)(?:,\s*align\s+\d+)?$", rhs)
        if m_load:
            w = parse_int_type(m_load.group(1))
            ptr = m_load.group(2).strip()
            if ptr in self.local_ptrs:
                expr = self._load_local_ptr(cur_lmem, ptr, w)
            else:
                ig_loc = self._parse_inline_local_gep(ptr)
                if ig_loc is not None:
                    tmp_k = f"__ig_{self.inst_count}"
                    self.local_ptrs[tmp_k] = ig_loc
                    expr = self._load_local_ptr(cur_lmem, tmp_k, w)
                else:
                    expr = self._resolve_load_ptr(ptr, w, cur_mem, cur_sc, bb, line)
            self.ssa_types[dst] = w
            self.ssa_expr[dst] = self.define_bv(dst_smt, w, expr)
            return

        raise RuntimeError(f"Unsupported LLVM IR instruction in {bb}: {line}")

    # --- Stack-local byte-accurate pointer & memory helpers (pure QF_BV) ---
    def _and_bool(self, a: str, b: str) -> str:
        if a == "true":
            return b
        if b == "true":
            return a
        if a == "false" or b == "false":
            return "false"
        if a == b:
            return a
        return self.define_bool(self.fresh_tmp("pc"), f"(and {a} {b})")

    def _combine_local_ptrs(self, items: List[Tuple[str, str]]) -> Optional[List[Tuple[str, Optional[str], Any]]]:
        """Combine [(cond_bool, ptr_tok), ...] into unified local_ptrs list if all targets are local/null/undef."""
        acc: Dict[Tuple[Optional[str], Any], List[str]] = collections.OrderedDict()
        for cond, ptok in items:
            ptok = ptok.strip()
            if ptok in ("undef", "poison", "null"):
                acc.setdefault((None, 0), []).append(cond)
            elif ptok in self.local_ptrs:
                for tcond, aid, off in self.local_ptrs[ptok]:
                    cc = self._and_bool(cond, tcond)
                    if cc != "false":
                        acc.setdefault((aid, off), []).append(cc)
            else:
                ig = self._parse_inline_local_gep(ptok)
                if ig is not None:
                    for tcond, aid, off in ig:
                        cc = self._and_bool(cond, tcond)
                        if cc != "false":
                            acc.setdefault((aid, off), []).append(cc)
                else:
                    return None
        out: List[Tuple[str, Optional[str], Any]] = []
        for (aid, off), clist in acc.items():
            if len(clist) == 1:
                c_expr = clist[0]
            elif "true" in clist:
                c_expr = "true"
            else:
                c_expr = self.define_bool(self.fresh_tmp("por"), f"(or {' '.join(clist)})")
            out.append((c_expr, aid, off))
        return out

    def _to_bv64(self, val_smt: str, iw: int) -> str:
        if iw == 64:
            return val_smt
        if iw < 64:
            return f"((_ sign_extend {64 - iw}) {val_smt})"
        return f"((_ extract 63 0) {val_smt})"

    def _off_to_bv64(self, off: Any) -> str:
        if isinstance(off, int):
            return bv_lit(off, 64)
        if isinstance(off, tuple) and off[0] == "affine":
            _, c, idx64, stride, _ = off
            term = idx64 if stride == 1 else f"(bvmul {idx64} {bv_lit(stride, 64)})"
            expr = term if c == 0 else f"(bvadd {bv_lit(c, 64)} {term})"
            return self.define_bv(self.fresh_tmp("aoff"), 64, expr)
        return off

    def _gep_local_ptr(
        self,
        base_tok: str,
        base_ty: str,
        idx_parts: List[str],
        bb: str,
        line: str,
    ) -> List[Tuple[str, Optional[str], Any]]:
        const_delta = 0
        # Each dynamic step is (idx_smt64, stride, opt_count)
        dyn_steps: List[Tuple[str, int, Optional[int]]] = []
        cur_ty = base_ty.strip()
        for i_pos, ip in enumerate(idx_parts):
            toks = ip.strip().split()
            if len(toks) < 2:
                raise RuntimeError(f"Malformed GEP index {ip!r} in {bb}: {line}")
            iw = parse_int_type(toks[0])
            idx_tok = toks[-1].strip()
            is_const = bool(re.fullmatch(r"-?\d+", idx_tok))
            if i_pos == 0:
                stride, _ = self.mod.type_layout(cur_ty)
                if is_const:
                    const_delta += int(idx_tok) * stride
                elif stride != 0:
                    v64 = self._to_bv64(self.resolve_val(idx_tok, iw), iw)
                    dyn_steps.append((v64, stride, None))
            else:
                if cur_ty.startswith("[") and cur_ty.endswith("]"):
                    m_arr = re.match(r"^\[\s*(\d+)\s*x\s*(.+)\]$", cur_ty)
                    if not m_arr:
                        raise RuntimeError(f"Cannot step array GEP {cur_ty!r} in {bb}: {line}")
                    arr_cnt = int(m_arr.group(1))
                    cur_ty = m_arr.group(2).strip()
                    stride, _ = self.mod.type_layout(cur_ty)
                    if is_const:
                        const_delta += int(idx_tok) * stride
                    elif stride != 0:
                        v64 = self._to_bv64(self.resolve_val(idx_tok, iw), iw)
                        dyn_steps.append((v64, stride, arr_cnt))
                else:
                    if not is_const:
                        raise RuntimeError(f"Non-constant struct GEP index in {bb}: {line}")
                    fidx = int(idx_tok)
                    fields = self.mod.struct_field_offsets(cur_ty)
                    if fidx < 0 or fidx >= len(fields):
                        raise RuntimeError(f"Struct GEP field {fidx} out of bounds for {cur_ty} in {bb}: {line}")
                    foff, cur_ty = fields[fidx]
                    const_delta += foff

        out: List[Tuple[str, Optional[str], Any]] = []
        for tcond, aid, off in self.local_ptrs[base_tok]:
            if aid is None:
                out.append((tcond, None, 0))
                continue
            if isinstance(off, int) and not dyn_steps:
                out.append((tcond, aid, off + const_delta))
            elif isinstance(off, tuple) and off[0] == "affine" and not dyn_steps:
                _, c, idx64, stride, cnt = off
                out.append((tcond, aid, ("affine", c + const_delta, idx64, stride, cnt)))
            elif isinstance(off, int) and len(dyn_steps) == 1 and dyn_steps[0][2] is not None and dyn_steps[0][2] <= 64:
                idx64, stride, cnt = dyn_steps[0]
                out.append((tcond, aid, ("affine", off + const_delta, idx64, stride, cnt)))
            else:
                terms: List[str] = []
                if isinstance(off, int):
                    c = off + const_delta
                    if c != 0:
                        terms.append(bv_lit(c, 64))
                else:
                    terms.append(self._off_to_bv64(off))
                    if const_delta != 0:
                        terms.append(bv_lit(const_delta, 64))
                for idx64, stride, _ in dyn_steps:
                    terms.append(idx64 if stride == 1 else f"(bvmul {idx64} {bv_lit(stride, 64)})")
                if not terms:
                    new_off: Any = 0
                elif len(terms) == 1:
                    new_off = self.define_bv(self.fresh_tmp("goff"), 64, terms[0])
                else:
                    expr = terms[0]
                    for t in terms[1:]:
                        expr = f"(bvadd {expr} {t})"
                    new_off = self.define_bv(self.fresh_tmp("goff"), 64, expr)
                out.append((tcond, aid, new_off))
        return out

    def _read_local_target_bytes(
        self,
        cur_lmem: Dict[str, List[Optional[str]]],
        aid: Optional[str],
        off: Any,
        nbytes: int,
        preserve_none: bool = False,
    ) -> List[Optional[str]]:
        if aid is None:
            return [None if preserve_none else self.fresh_undef(8) for _ in range(nbytes)]
        buf = cur_lmem[aid]
        sz = len(buf)
        res: List[Optional[str]] = []
        if isinstance(off, int):
            for k in range(nbytes):
                pos = off + k
                if 0 <= pos < sz:
                    b = buf[pos]
                    res.append(b if (b is not None or preserve_none) else self.fresh_undef(8))
                else:
                    res.append(None if preserve_none else self.fresh_undef(8))
            return res
        if isinstance(off, tuple) and off[0] == "affine":
            _, c, idx64, stride, cnt = off
            # Compact cnt-way ite over exact strided positions c + j*stride
            valid_js = [j for j in range(cnt) if 0 <= c + j * stride and c + j * stride + nbytes <= sz]
            for k in range(nbytes):
                if not valid_js:
                    res.append(None if preserve_none else self.fresh_undef(8))
                    continue
                vals_k = [buf[c + j * stride + k] for j in valid_js]
                if preserve_none and all(v is None for v in vals_k):
                    res.append(None)
                    continue
                if all(v is not None and v == vals_k[0] for v in vals_k[1:]) and vals_k[0] is not None:
                    res.append(vals_k[0])
                    continue
                expr = self.fresh_mem_undef(8)
                for j, vj in reversed(list(zip(valid_js, vals_k))):
                    bj = vj if vj is not None else self.fresh_mem_undef(8)
                    expr = f"(ite (= {idx64} {bv_lit(j, 64)}) {bj} {expr})"
                res.append(self.define_bv(self.fresh_tmp("lrda"), 8, expr))
            return res
        # General dynamic BV64 offset: build pure QF_BV ite chain over valid slots 0..sz-1
        for k in range(nbytes):
            addr = off if k == 0 else self.define_bv(self.fresh_tmp("raddr"), 64, f"(bvadd {off} {bv_lit(k, 64)})")
            expr = self.fresh_mem_undef(8)
            for j in range(sz - 1, -1, -1):
                bj = buf[j]
                if bj is None:
                    bj = self.fresh_mem_undef(8)
                expr = f"(ite (= {addr} {bv_lit(j, 64)}) {bj} {expr})"
            res.append(self.define_bv(self.fresh_tmp("lrd"), 8, expr))
        return res

    def _read_local_bytes(
        self,
        cur_lmem: Dict[str, List[Optional[str]]],
        ptr_tok: str,
        nbytes: int,
        preserve_none: bool = False,
    ) -> List[Optional[str]]:
        targets = self.local_ptrs[ptr_tok]
        if len(targets) == 1:
            _, aid, off = targets[0]
            return self._read_local_target_bytes(cur_lmem, aid, off, nbytes, preserve_none=preserve_none)
        per_t = [
            (tcond, self._read_local_target_bytes(cur_lmem, aid, off, nbytes, preserve_none=preserve_none))
            for tcond, aid, off in targets
        ]
        res: List[Optional[str]] = []
        for k in range(nbytes):
            b0 = per_t[0][1][k]
            if all(bs[k] == b0 for _, bs in per_t[1:]):
                res.append(b0)
            else:
                expr = per_t[-1][1][k]
                if expr is None:
                    expr = self.fresh_undef(8)
                for tcond, bs in reversed(per_t[:-1]):
                    bk = bs[k]
                    if bk is None:
                        bk = self.fresh_undef(8)
                    expr = f"(ite {tcond} {bk} {expr})"
                res.append(self.define_bv(self.fresh_tmp("lrdm"), 8, expr))
        return res

    def _write_local_bytes(
        self,
        cur_lmem: Dict[str, List[Optional[str]]],
        ptr_tok: str,
        vbytes: List[Optional[str]],
    ) -> None:
        targets = self.local_ptrs[ptr_tok]
        nbytes = len(vbytes)
        for tcond, aid, off in targets:
            if aid is None:
                continue
            buf = list(cur_lmem[aid])
            sz = len(buf)
            if isinstance(off, int):
                for k in range(nbytes):
                    pos = off + k
                    if 0 <= pos < sz:
                        vb = vbytes[k]
                        if tcond == "true":
                            buf[pos] = vb
                        else:
                            if vb is None and buf[pos] is None:
                                continue
                            new_b = vb if vb is not None else self.fresh_mem_undef(8)
                            old_b = buf[pos] if buf[pos] is not None else self.fresh_mem_undef(8)
                            buf[pos] = self.define_bv(self.fresh_tmp("lst"), 8, f"(ite {tcond} {new_b} {old_b})")
            elif isinstance(off, tuple) and off[0] == "affine":
                _, c, idx64, stride, cnt = off
                for j in range(cnt):
                    base_p = c + j * stride
                    if base_p < 0 or base_p + nbytes > sz:
                        continue
                    eq_c = f"(= {idx64} {bv_lit(j, 64)})"
                    hc = eq_c if tcond == "true" else f"(and {tcond} {eq_c})"
                    for k in range(nbytes):
                        pos = base_p + k
                        vb = vbytes[k]
                        if vb is None and buf[pos] is None:
                            continue
                        new_b = vb if vb is not None else self.fresh_mem_undef(8)
                        old_b = buf[pos] if buf[pos] is not None else self.fresh_mem_undef(8)
                        buf[pos] = self.define_bv(self.fresh_tmp("lsta"), 8, f"(ite {hc} {new_b} {old_b})")
            else:
                for j in range(sz):
                    cur_b = buf[j]
                    hits: List[Tuple[str, str]] = []
                    for k in range(nbytes):
                        base_idx = j - k
                        if base_idx < 0:
                            continue
                        vb = vbytes[k]
                        if vb is None:
                            vb = self.fresh_mem_undef(8)
                        eq_c = f"(= {off} {bv_lit(base_idx, 64)})"
                        hc = eq_c if tcond == "true" else f"(and {tcond} {eq_c})"
                        hits.append((hc, vb))
                    if hits:
                        expr = cur_b if cur_b is not None else self.fresh_mem_undef(8)
                        for hc, vb in reversed(hits):
                            expr = f"(ite {hc} {vb} {expr})"
                        buf[j] = self.define_bv(self.fresh_tmp("lstd"), 8, expr)
            cur_lmem[aid] = buf

    def _load_local_ptr(self, cur_lmem: Dict[str, List[Optional[str]]], ptr_tok: str, w: int) -> str:
        nbytes = (w + 7) // 8
        raw_bs = self._read_local_bytes(cur_lmem, ptr_tok, nbytes, preserve_none=False)
        bs = [b if b is not None else self.fresh_undef(8) for b in raw_bs]
        if nbytes == 1:
            expr = bs[0]
        else:
            # Little-endian concatenation: MSB is bs[nbytes-1], LSB is bs[0]
            expr = f"(concat {' '.join(reversed(bs))})"
        if w < nbytes * 8:
            expr = f"((_ extract {w - 1} 0) {expr})"
        return expr

    def _store_local_ptr(
        self,
        cur_lmem: Dict[str, List[Optional[str]]],
        ptr_tok: str,
        w: int,
        val_smt: str,
    ) -> None:
        nbytes = (w + 7) // 8
        v = val_smt
        if w < nbytes * 8:
            v = f"((_ zero_extend {nbytes * 8 - w}) {v})"
        if nbytes == 1:
            vbytes: List[Optional[str]] = [v]
        else:
            vbytes = [
                self.define_bv(self.fresh_tmp("sb"), 8, f"((_ extract {k * 8 + 7} {k * 8}) {v})")
                for k in range(nbytes)
            ]
        self._write_local_bytes(cur_lmem, ptr_tok, vbytes)

    def _adj_idx(self, idx_smt: str, iw: int, ne: int) -> str:
        idx_w = max(1, (ne - 1).bit_length())
        if iw > idx_w:
            return f"((_ extract {idx_w - 1} 0) {idx_smt})"
        if iw < idx_w:
            return f"((_ zero_extend {idx_w - iw}) {idx_smt})"
        return idx_smt

    def _resolve_tracked_ptr(self, ptr: str) -> Optional[Tuple[str, str, int, int]]:
        ptr = ptr.strip()
        if ptr in self.ptr_gep_info:
            return self.ptr_gep_info[ptr]
        ig = self._parse_inline_gep(ptr)
        if ig is not None:
            return ig
        if ptr in self.tracked_arrays:
            return (ptr, bv_lit(0, 64), 64, 0)
        return None

    def _gep_tracked_array(
        self,
        base_tok: str,
        base_ty: str,
        idx_parts: List[str],
        bb: str,
        line: str,
    ) -> Optional[Tuple[str, str, int, int]]:
        # Case 1: GEP directly into `[N x ElemTy]` of a tracked_array or globals_const_arr
        m_arr = re.match(r"^\[\s*(\d+)\s*x\s*(.+)\]$", base_ty)
        if m_arr and (base_tok in self.tracked_arrays or base_tok in self.mod.globals_const_arr) and len(idx_parts) >= 2:
            t0 = idx_parts[0].strip().split()
            t1 = idx_parts[1].strip().split()
            if t0[-1] == "0":
                iw = parse_int_type(t1[0])
                idx_smt = self.resolve_val(t1[-1], iw)
                boff = 0
                cur_ty = m_arr.group(2).strip()
                for ip in idx_parts[2:]:
                    tk = ip.strip().split()
                    if not re.fullmatch(r"-?\d+", tk[-1]):
                        return None
                    fi = int(tk[-1])
                    if cur_ty.startswith("[") and cur_ty.endswith("]"):
                        ma2 = re.match(r"^\[\s*(\d+)\s*x\s*(.+)\]$", cur_ty)
                        if not ma2:
                            return None
                        cur_ty = ma2.group(2).strip()
                        st, _ = self.mod.type_layout(cur_ty)
                        boff += fi * st
                    else:
                        foff, cur_ty = self.mod.struct_field_offsets(cur_ty)[fi]
                        boff += foff
                return (base_tok, idx_smt, iw, boff)
        # Case 2: Element-strided GEP directly on tracked_arrays base (e.g., `i64, ptr @mem, i64 %idx` or `i8, ptr @mem, i64 %off`)
        if base_tok in self.tracked_arrays and len(idx_parts) == 1:
            ne, ew, _ = self.tracked_arrays[base_tok]
            tk = idx_parts[0].strip().split()
            iw = parse_int_type(tk[0])
            idx_tok = tk[-1]
            idx_smt = self.resolve_val(idx_tok, iw)
            if base_tok in self.tracked_array_elem_ty:
                stride, _ = self.mod.type_layout(self.tracked_array_elem_ty[base_tok])
            else:
                stride = 16 if ew == 128 else max(1, (ew + 7) // 8)
            elem_sz, _ = self.mod.type_layout(base_ty)
            if elem_sz == stride:
                return (base_tok, idx_smt, iw, 0)
            if base_ty == "i8":
                if re.fullmatch(r"-?\d+", idx_tok):
                    bo = int(idx_tok)
                    return (base_tok, bv_lit(bo // stride, iw), iw, bo % stride)
                if stride & (stride - 1) == 0:
                    sh = stride.bit_length() - 1
                    elem_idx = self.define_bv(self.fresh_tmp("gidx"), iw, f"(bvlshr {idx_smt} {bv_lit(sh, iw)})")
                    return (base_tok, elem_idx, iw, 0)
        # Case 3: Chained constant field/byte offset GEP on an existing ptr_gep_info (e.g., struct field inside Sram<StructT, N>)
        prev = self._resolve_tracked_ptr(base_tok) if base_tok not in self.tracked_arrays else None
        if prev is not None:
            pbase, pidx, piw, pboff = prev
            delta = 0
            cur_ty = base_ty
            for i_pos, ip in enumerate(idx_parts):
                tk = ip.strip().split()
                if not re.fullmatch(r"-?\d+", tk[-1]):
                    return None
                fi = int(tk[-1])
                if i_pos == 0:
                    st, _ = self.mod.type_layout(cur_ty)
                    delta += fi * st
                elif cur_ty.startswith("[") and cur_ty.endswith("]"):
                    ma2 = re.match(r"^\[\s*(\d+)\s*x\s*(.+)\]$", cur_ty)
                    if not ma2:
                        return None
                    cur_ty = ma2.group(2).strip()
                    st, _ = self.mod.type_layout(cur_ty)
                    delta += fi * st
                else:
                    foff, cur_ty = self.mod.struct_field_offsets(cur_ty)[fi]
                    delta += foff
            return (pbase, pidx, piw, pboff + delta)
        return None

    def _sram_read_bits(self, cur_mem: Dict[str, str], base: str, idx_smt: str, iw: int, boff: int, w: int) -> str:
        ne, ew, _ = self.tracked_arrays[base]
        word = f"(select {cur_mem[base]} {self._adj_idx(idx_smt, iw, ne)})"
        if boff == 0 and w == ew:
            return word
        lo = boff * 8
        hi = lo + w - 1
        if hi >= ew:
            raise RuntimeError(f"Tracked array slice [{hi}:{lo}] exceeds elem width {ew} on {base}")
        return f"((_ extract {hi} {lo}) {word})"

    def _sram_write_bits(self, cur_mem: Dict[str, str], base: str, idx_smt: str, iw: int, boff: int, w: int, val_smt: str) -> None:
        ne, ew, _ = self.tracked_arrays[base]
        idx_w = max(1, (ne - 1).bit_length())
        adj = self._adj_idx(idx_smt, iw, ne)
        if boff == 0 and w == ew:
            new_word = val_smt
        else:
            lo = boff * 8
            hi = lo + w - 1
            if hi >= ew:
                raise RuntimeError(f"Tracked array store slice [{hi}:{lo}] exceeds elem width {ew} on {base}")
            old = self.define_bv(self.fresh_tmp("mold"), ew, f"(select {cur_mem[base]} {adj})")
            parts: List[str] = []
            if hi + 1 < ew:
                parts.append(f"((_ extract {ew - 1} {hi + 1}) {old})")
            parts.append(val_smt)
            if lo > 0:
                parts.append(f"((_ extract {lo - 1} 0) {old})")
            new_word = parts[0] if len(parts) == 1 else f"(concat {' '.join(parts)})"
        nxt = self.fresh_tmp("memst")
        self.defs.append(
            f"(define-fun {nxt} () (Array (_ BitVec {idx_w}) (_ BitVec {ew})) (store {cur_mem[base]} {adj} {new_word}))"
        )
        cur_mem[base] = nxt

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
            base, idx_smt, iw, boff = gep
            if base in self.mod.globals_const_arr and boff == 0:
                ew, vals = self.mod.globals_const_arr[base]
                if ew != w:
                    raise RuntimeError(f"Global const array load width mismatch: {line}")
                expr = bv_lit(vals[-1], w)
                for k in range(len(vals) - 2, -1, -1):
                    expr = f"(ite (= {idx_smt} {bv_lit(k, iw)}) {bv_lit(vals[k], w)} {expr})"
                return expr
            if base in self.tracked_arrays:
                return self._sram_read_bits(cur_mem, base, idx_smt, iw, boff, w)
        if ptr in self.tracked_arrays:
            return self._sram_read_bits(cur_mem, ptr, bv_lit(0, 64), 64, 0, w)
        if ptr in self.mod.globals_const_arr:
            ew, vals = self.mod.globals_const_arr[ptr]
            if ew == w:
                return bv_lit(vals[0], w)
        raise RuntimeError(f"Unsupported load ptr {ptr!r} in {bb}: {line}")

    def _handle_store(
        self,
        line: str,
        cur_mem: Dict[str, str],
        cur_sc: Dict[str, str],
        cur_lmem: Dict[str, List[Optional[str]]],
    ) -> None:
        m = re.match(r"^store\s+(i\d+)\s+([^,]+),\s*ptr\s+(.+?)(?:,\s*align\s+\d+)?$", line)
        if not m:
            raise RuntimeError(f"Unsupported store instruction: {line}")
        w = parse_int_type(m.group(1))
        val = self.resolve_val(m.group(2), w)
        ptr = m.group(3).strip()
        if ptr in self.local_ptrs:
            self._store_local_ptr(cur_lmem, ptr, w, val)
            return
        if ptr in self.tracked_scalars:
            ew, _ = self.tracked_scalars[ptr]
            if ew != w:
                raise RuntimeError(f"Global scalar store width mismatch: {line}")
            cur_sc[ptr] = val
            return
        gep = self._resolve_tracked_ptr(ptr)
        if gep is not None:
            base, idx_smt, iw, boff = gep
            if base in self.tracked_arrays:
                self._sram_write_bits(cur_mem, base, idx_smt, iw, boff, w, val)
                return
        raise RuntimeError(f"Unsupported store target {ptr!r}: {line}")

    def _handle_void_call(
        self,
        bb: str,
        pc_bb: str,
        line: str,
        cur_mem: Dict[str, str],
        cur_lmem: Dict[str, List[Optional[str]]],
    ) -> None:
        m = re.match(r"^(?:tail\s+|musttail\s+|notail\s+)?call\b.*?void\s+@([^\s(]+)\s*\((.*)\)(?:\s+#\d+)*$", line)
        if not m:
            raise RuntimeError(f"Unsupported void call in {bb}: {line}")
        fn, args_str = m.groups()
        if fn.startswith("llvm.lifetime.start."):
            args = self._parse_call_args(args_str)
            if len(args) >= 2 and args[1][1] in self.local_allocas and re.fullmatch(r"\d+", args[0][1]):
                aid = args[1][1]
                lsz = int(args[0][1])
                if lsz != self.local_allocas[aid]:
                    raise RuntimeError(
                        f"Layout mismatch for {aid}: computed {self.local_allocas[aid]}B vs lifetime.start {lsz}B"
                    )
                cur_lmem[aid] = [None] * lsz
            return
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
            ptr, val_tok, len_tok = args[0][1], args[1][1], args[2][1]
            if ptr in self.local_ptrs and re.fullmatch(r"\d+", len_tok):
                nlen = int(len_tok)
                v8 = self.resolve_val(val_tok, 8)
                self._write_local_bytes(cur_lmem, ptr, [v8] * nlen)
                return
            if ptr in self.tracked_arrays and val_tok == "0":
                ne, ew, _ = self.tracked_arrays[ptr]
                idx_w = max(1, (ne - 1).bit_length())
                zarr = self.fresh_tmp("memz")
                self.defs.append(
                    f"(define-fun {zarr} () (Array (_ BitVec {idx_w}) (_ BitVec {ew})) ((as const (Array (_ BitVec {idx_w}) (_ BitVec {ew}))) {bv_lit(0, ew)}))"
                )
                cur_mem[ptr] = zarr
                return
        if fn.startswith("llvm.memcpy.") or fn.startswith("llvm.memmove."):
            args = self._parse_call_args(args_str)
            dst_ptr, src_ptr, len_tok = args[0][1], args[1][1], args[2][1]
            if dst_ptr in self.local_ptrs and src_ptr in self.local_ptrs and re.fullmatch(r"\d+", len_tok):
                nlen = int(len_tok)
                src_bytes = self._read_local_bytes(cur_lmem, src_ptr, nlen, preserve_none=True)
                self._write_local_bytes(cur_lmem, dst_ptr, src_bytes)
                return
            if re.fullmatch(r"\d+", len_tok):
                nlen = int(len_tok)
                dst_tr = self._resolve_tracked_ptr(dst_ptr)
                src_tr = self._resolve_tracked_ptr(src_ptr)
                if dst_tr is not None and src_ptr in self.local_ptrs and dst_tr[0] in self.tracked_arrays:
                    # Local struct -> Sram<StructT, N> element
                    raw_bs = self._read_local_bytes(cur_lmem, src_ptr, nlen, preserve_none=False)
                    bs = [b if b is not None else self.fresh_mem_undef(8) for b in raw_bs]
                    packed = bs[0] if nlen == 1 else self.define_bv(self.fresh_tmp("mpk"), nlen * 8, f"(concat {' '.join(reversed(bs))})")
                    self._sram_write_bits(cur_mem, dst_tr[0], dst_tr[1], dst_tr[2], dst_tr[3], nlen * 8, packed)
                    return
                if src_tr is not None and dst_ptr in self.local_ptrs and src_tr[0] in self.tracked_arrays:
                    # Sram<StructT, N> element -> local struct
                    word = self.define_bv(self.fresh_tmp("mrd"), nlen * 8, self._sram_read_bits(cur_mem, src_tr[0], src_tr[1], src_tr[2], src_tr[3], nlen * 8))
                    bs = [word] if nlen == 1 else [self.define_bv(self.fresh_tmp("mb"), 8, f"((_ extract {k * 8 + 7} {k * 8}) {word})") for k in range(nlen)]
                    self._write_local_bytes(cur_lmem, dst_ptr, bs)
                    return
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
            if self.nondet_names and len(self.nondet_names) <= 65536:
                for off in range(0, len(self.nondet_names), 1024):
                    chunk = self.nondet_names[off : off + 1024]
                    out.append("(get-value (" + " ".join(chunk) + "))")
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
