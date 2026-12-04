#!/usr/bin/env python3
"""Yosys (read_slang) -> Flat Word-Level C++ RTL Emitter for ESBMC formal verification.

Usage:
  python3 rtl_to_c.py --ws WS_DIR --unit UNIT --out OUT_DIR [options]

Pipeline:
  1. Runs Yosys (yosys-slang) with SYNTHESIS defined and ClockGate blackboxed so gated clocks
     lower cleanly to exact synchronous clock enables (no latches, no spurious clock domains).
  2. Flattens the unit hierarchy (optionally blackboxing --uf-modules or capping SRAM depth
     via --sram-depth-cap) and emits a word-level JSON netlist.
  3. Emits OUT_DIR/rtl_<UNIT>.h defining `struct Rtl_<UNIT>` with:
       - `void eval(const <UNIT>_In& in, <UNIT>_Out& out)` (combinational + next-state D)
       - `void seq()` (commits D -> Q and memory writes on posedge clock)
     Matching VeriMod's `unitcheck.cpp` cycle semantics identically.
"""
from __future__ import annotations

import argparse
import collections
import fnmatch
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import Dict, List, Optional, Set, Tuple, Any

# Standard Yosys cell classifications
COMB_UNARY = {
    "$not", "$pos", "$neg",
    "$reduce_and", "$reduce_or", "$reduce_xor", "$reduce_xnor", "$reduce_bool",
    "$logic_not",
}
COMB_BINARY = {
    "$and", "$or", "$xor", "$xnor",
    "$add", "$sub", "$mul", "$div", "$mod", "$divfloor", "$modfloor",
    "$shl", "$shr", "$sshl", "$sshr", "$shift", "$shiftx",
    "$lt", "$le", "$eq", "$ne", "$eqx", "$nex", "$ge", "$gt",
    "$logic_and", "$logic_or",
}
COMB_MUX = {"$mux", "$pmux", "$bmux", "$demux", "$bwmux"}
DFF_TYPES = {
    "$dff", "$dffe", "$sdff", "$sdffe", "$sdffce",
    "$adff", "$adffe", "$aldff", "$aldffe",
    "$dffsr", "$dffsre",
}
MEM_TYPES = {"$mem_v2", "$mem"}


def parse_param_int(val: Any, default: int = 0) -> int:
    if val is None:
        return default
    if isinstance(val, int):
        return val
    s = str(val).strip()
    if not s:
        return default
    if set(s) <= {"0", "1", "x", "z", "X", "Z"}:
        return int(s.replace("x", "0").replace("X", "0").replace("z", "0").replace("Z", "0"), 2)
    try:
        return int(s, 0)
    except ValueError:
        return default


def parse_param_bits(val: Any, width: int) -> List[int]:
    """Return LSB-first list of 0/1 ints of length width."""
    if isinstance(val, int):
        return [(val >> i) & 1 for i in range(width)]
    s = str(val).strip()
    s = s.replace("x", "0").replace("X", "0").replace("z", "0").replace("Z", "0")
    if len(s) < width:
        s = ("0" * (width - len(s))) + s
    # Yosys JSON stores binary param strings MSB-first
    return [1 if ch == "1" else 0 for ch in reversed(s[-width:])]


def bits_to_u64_words(bits: List[int]) -> List[int]:
    nw = max(1, (len(bits) + 63) // 64)
    words = [0] * nw
    for i, b in enumerate(bits):
        if b:
            words[i >> 6] |= 1 << (i & 63)
    return words


def c_type(width: int) -> str:
    if width <= 64:
        return "rtlc::u64"
    if width <= 128:
        return "rtlc::u128"
    return f"rtlc::BV<{width}>"


def lit_u64(v: int) -> str:
    return f"0x{v & 0xffffffffffffffff:x}ull"


def lit_u128(v: int) -> str:
    lo = v & 0xffffffffffffffff
    hi = (v >> 64) & 0xffffffffffffffff
    if hi == 0:
        return f"((rtlc::u128){lit_u64(lo)})"
    return f"((((rtlc::u128){lit_u64(hi)}) << 64) | (rtlc::u128){lit_u64(lo)})"


def run_yosys_json(
    ws: Path,
    unit: str,
    top_mod: str,
    sv_files: List[str],
    out_json: Path,
    out_log: Path,
    uf_modules: List[str],
    memory_map: bool,
    yosys_bin: str,
    defines: List[str],
    pre_elab_sv: Optional[Path] = None,
) -> None:
    rtl_dir = ws / "rtl"
    # Build stub SV for ClockGate (exact synchronous clock-enable blackbox) and optional UF modules
    with tempfile.TemporaryDirectory(prefix=f"verimod_f_{unit}_") as td:
        tdp = Path(td)
        ys_lines = []
        use_slang = pre_elab_sv is None
        if pre_elab_sv is not None:
            # Already-elaborated flat Verilog/SV (e.g. RSD unit_rtl or Yosys-emitted __glue.sv)
            ys_lines.append(f"read_verilog -sv {pre_elab_sv}")
        else:
            stub_sv = tdp / "_formal_stubs.sv"
            stubs = [
                "(* blackbox *) module ClockGate (input wire TE, input wire E, input wire CK, output wire Q); endmodule",
                "module plusarg_reader #(parameter FORMAT=\"\", parameter integer DEFAULT=0, parameter integer WIDTH=1) (output [WIDTH-1:0] out); assign out = DEFAULT[WIDTH-1:0]; endmodule",
            ]
            # Filter out ClockGate.sv so our blackbox stub wins cleanly
            real_svs = []
            for fn in sv_files:
                if fn == "ClockGate.sv":
                    continue
                p = rtl_dir / fn
                if p.exists():
                    real_svs.append(str(p))
            stub_sv.write_text("\n".join(stubs) + "\n")

            slang_args = [
                "read_slang",
                "--top", top_mod,
                "-DSYNTHESIS",
                "--ignore-assertions",
                "--allow-use-before-declare",
            ]
            for d in defines:
                slang_args.append(f"-D{d}")
            for um in uf_modules:
                slang_args.extend(["--blackboxed-module", um])
            slang_args.append(str(stub_sv))
            slang_args.extend(real_svs)
            ys_lines.append(" ".join(slang_args))
        ys_lines.append(f"hierarchy -check -top {top_mod}")
        for um in uf_modules:
            ys_lines.append(f"blackbox {um}")
        ys_lines.append("flatten")
        ys_lines.append("proc")
        # Concretize Verilog 'x' constants to 0 (matching Verilator 2-state simulation semantics,
        # e.g. Chisel SRAM `assign R0_data = _R0_en_d0 ? Memory[_R0_addr_d0] : 8'bx`) BEFORE opt_expr
        # can optimize away the read-enable mux.
        ys_lines.append("setundef -zero")
        ys_lines.append("opt_expr")
        ys_lines.append("opt_clean")
        # Map read-only ROMs (e.g. proc_rom LUTs) to combinational logic before
        # memory_dff so their INIT values are preserved and adjacent pipeline
        # registers are never absorbed into ROM read ports.
        ys_lines.append("memory_collect")
        ys_lines.append("memory_map -rom-only")
        ys_lines.append("memory_dff")
        ys_lines.append("memory_collect")
        if memory_map:
            ys_lines.append("memory_map")
        ys_lines.append("opt_expr")
        ys_lines.append("opt_clean")
        ys_lines.append(f"write_json {out_json}")

        ys_path = tdp / "run.ys"
        ys_path.write_text("\n".join(ys_lines) + "\n")

        # Detect whether slang plugin needs explicit -m slang
        cmd = [yosys_bin]
        if use_slang:
            ys_slang = os.environ.get("YOSYS_SLANG")
            if ys_slang:
                cmd += ["-m", ys_slang]
            else:
                probe = subprocess.run([yosys_bin, "-q", "-p", "help read_slang"], capture_output=True)
                if probe.returncode != 0:
                    cmd += ["-m", "slang"]
        cmd += ["-s", str(ys_path)]

        res = subprocess.run(cmd, capture_output=True, text=True)
        out_log.write_text(res.stdout + "\n" + res.stderr)
        if res.returncode != 0:
            raise RuntimeError(f"Yosys failed for {unit} (see {out_log}):\n{res.stderr[-1500:]}")


class NetlistEmitter:
    """Emit flat word-level C++ header from a flattened Yosys JSON module."""

    def __init__(
        self,
        unit: str,
        mod: Dict[str, Any],
        unit_io: Dict[str, Any],
        sram_depth_cap: int = 0,
        uf_modules: Optional[Set[str]] = None,
        uf_mul: bool = False,
        flat_state: bool = False,
        clang_smt: bool = False,
        coi_targets: Optional[List[str]] = None,
    ):
        self.unit = unit
        self.mod = mod
        self.unit_io = unit_io
        self.sram_depth_cap = sram_depth_cap
        self.uf_modules = uf_modules or set()
        self.uf_mul = uf_mul
        self.flat_state = flat_state
        self.clang_smt = clang_smt
        self.coi_targets = coi_targets or []
        self.ports: Dict[str, Dict[str, Any]] = mod.get("ports", {})
        self.cells: Dict[str, Dict[str, Any]] = mod.get("cells", {})

        # Bit ID -> driver expression (var_name, bit_offset)
        # We give every cell output port / module input port / DFF Q / Mem RD a C++ variable!
        self.bit_src: Dict[int, Tuple[str, int, int]] = {}  # bit_id -> (expr_var, bit_idx, var_width)
        self.clock_gate_en: Dict[int, List[Tuple[List[Any], List[Any]]]] = {}  # Q_bit -> list of (TE_bits, E_bits)
        self.cell_var: Dict[Tuple[str, str], Tuple[str, int]] = {}  # (cell_name, port) -> (var_name, width)
        self.used_names: Set[str] = set()

    def _fresh(self, prefix: str) -> str:
        base = re.sub(r"[^A-Za-z0-9_]", "_", prefix)
        if not base or base[0].isdigit():
            base = "n_" + base
        name = base
        k = 0
        while name in self.used_names:
            k += 1
            name = f"{base}_{k}"
        self.used_names.add(name)
        return name

    def _register_bits(self, bits: List[Any], var: str, width: int) -> None:
        for i, b in enumerate(bits):
            if isinstance(b, int):
                self.bit_src[b] = (var, i, width)

    def _read_bits_expr(self, bits: List[Any], lines: List[str], hint: str = "s") -> Tuple[str, int]:
        """Return (c_expr_or_var, width) holding the exact value of `bits` (LSB-first)."""
        w = len(bits)
        if w == 0:
            return ("0ull", 0)

        # Fast path 1: all constant
        if all(not isinstance(b, int) for b in bits):
            if w <= 64:
                val = 0
                for i, b in enumerate(bits):
                    if b == "1":
                        val |= 1 << i
                return (lit_u64(val), w)
            if w <= 128:
                val = 0
                for i, b in enumerate(bits):
                    if b == "1":
                        val |= 1 << i
                return (lit_u128(val), w)
            vname = self._fresh(hint)
            lines.append(f"  rtlc::BV<{w}> {vname}{{}};")
            words = bits_to_u64_words([1 if b == "1" else 0 for b in bits])
            for wi, wv in enumerate(words):
                if wv:
                    lines.append(f"  {vname}.w[{wi}] = {lit_u64(wv)};")
            return (vname, w)

        # Fast path 2: contiguous slice of a single source variable
        first = bits[0]
        if isinstance(first, int) and first in self.bit_src:
            src_var, src_off, src_w = self.bit_src[first]
            contig = True
            for i in range(1, w):
                b = bits[i]
                if not (isinstance(b, int) and b in self.bit_src):
                    contig = False
                    break
                sv, so, _ = self.bit_src[b]
                if sv != src_var or so != src_off + i:
                    contig = False
                    break
            if contig:
                if src_off == 0 and w == src_w:
                    return (src_var, w)
                if w <= 64:
                    if src_w <= 64:
                        expr = f"(({src_var} >> {src_off}) & {lit_u64((1 << w) - 1)})" if src_off else f"({src_var} & {lit_u64((1 << w) - 1)})"
                        return (expr, w)
                    if src_w <= 128:
                        expr = f"((rtlc::u64)({src_var} >> {src_off}) & {lit_u64((1 << w) - 1)})" if src_off else f"((rtlc::u64){src_var} & {lit_u64((1 << w) - 1)})"
                        return (expr, w)
                    return (f"{src_var}.get({src_off}, {w})", w)

        # General path: group into contiguous runs for compact bit assembly
        runs: List[Tuple[int, int, Optional[str], int, int, int]] = []
        # Each run: (dst_off, run_len, src_var_or_None, src_off, src_w, const_val_if_None)
        i = 0
        while i < w:
            b = bits[i]
            if not isinstance(b, int):
                j = i
                cval = 0
                while j < w and not isinstance(bits[j], int) and (j - i) < 64:
                    if bits[j] == "1":
                        cval |= 1 << (j - i)
                    j += 1
                if cval != 0:
                    runs.append((i, j - i, None, 0, 0, cval))
                i = j
            elif b not in self.bit_src:
                # Undriven wire (e.g. tied-off / unconnected): treat as 0
                i += 1
            else:
                sv, so, sw = self.bit_src[b]
                j = i + 1
                while j < w and (j - i) < 64:
                    bj = bits[j]
                    if isinstance(bj, int) and bj in self.bit_src:
                        sv2, so2, _ = self.bit_src[bj]
                        if sv2 == sv and so2 == so + (j - i):
                            j += 1
                            continue
                    break
                runs.append((i, j - i, sv, so, sw, 0))
                i = j

        vname = self._fresh(hint)
        if w <= 64:
            if not runs:
                return ("0ull", w)
            parts = []
            for dst_off, rlen, sv, so, sw, cval in runs:
                if sv is None:
                    term = lit_u64(cval << dst_off)
                else:
                    rmask = (1 << rlen) - 1
                    if sw <= 64:
                        chunk = f"(({sv} >> {so}) & {lit_u64(rmask)})" if so else f"({sv} & {lit_u64(rmask)})"
                    elif sw <= 128:
                        chunk = f"((rtlc::u64)({sv} >> {so}) & {lit_u64(rmask)})" if so else f"((rtlc::u64){sv} & {lit_u64(rmask)})"
                    else:
                        chunk = f"{sv}.get({so}, {rlen})"
                    term = f"({chunk} << {dst_off})" if dst_off else chunk
                parts.append(term)
            if len(parts) == 1:
                return (parts[0], w)
            lines.append(f"  rtlc::u64 {vname} = {' | '.join(parts)};")
            return (vname, w)

        if w <= 128:
            lines.append(f"  rtlc::u128 {vname} = 0;")
            for dst_off, rlen, sv, so, sw, cval in runs:
                if sv is None:
                    lines.append(f"  {vname} |= ((rtlc::u128){lit_u64(cval)}) << {dst_off};")
                else:
                    rmask = (1 << rlen) - 1
                    if sw <= 64:
                        chunk = f"(({sv} >> {so}) & {lit_u64(rmask)})" if so else f"({sv} & {lit_u64(rmask)})"
                    elif sw <= 128:
                        chunk = f"((rtlc::u64)({sv} >> {so}) & {lit_u64(rmask)})" if so else f"((rtlc::u64){sv} & {lit_u64(rmask)})"
                    else:
                        chunk = f"{sv}.get({so}, {rlen})"
                    lines.append(f"  {vname} |= ((rtlc::u128){chunk}) << {dst_off};")
            return (vname, w)

        # W > 128: rtlc::BV<W>
        lines.append(f"  rtlc::BV<{w}> {vname}{{}};")
        for dst_off, rlen, sv, so, sw, cval in runs:
            if sv is None:
                lines.append(f"  {vname}.set({dst_off}, {rlen}, {lit_u64(cval)});")
            else:
                rmask = (1 << rlen) - 1
                if sw <= 64:
                    chunk = f"(({sv} >> {so}) & {lit_u64(rmask)})" if so else f"({sv} & {lit_u64(rmask)})"
                elif sw <= 128:
                    chunk = f"((rtlc::u64)({sv} >> {so}) & {lit_u64(rmask)})" if so else f"((rtlc::u64){sv} & {lit_u64(rmask)})"
                else:
                    chunk = f"{sv}.get({so}, {rlen})"
                lines.append(f"  {vname}.set({dst_off}, {rlen}, {chunk});")
        return (vname, w)

    def _coerce_w(self, expr: str, sw: int, dw: int, signed: bool, lines: List[str]) -> str:
        """Coerce expression of width sw to target width dw (dw <= 64 or dw <= 128 or BV<dw>)."""
        if dw <= 64:
            if sw > 64:
                base = f"((rtlc::u64){expr})" if sw <= 128 else f"{expr}.get(0, {dw})"
                return f"({base} & {lit_u64((1 << dw) - 1)})" if dw < 64 else base
            if signed and sw < dw:
                return f"(((rtlc::u64)rtlc::sext64({expr}, {sw})) & {lit_u64((1 << dw) - 1)})"
            return f"({expr} & {lit_u64((1 << dw) - 1)})" if dw < sw else expr
        if dw <= 128:
            if sw <= 64:
                if signed:
                    return f"(((rtlc::u128)(rtlc::i128)rtlc::sext64({expr}, {sw})) & rtlc::mask128({dw}))"
                return f"((rtlc::u128){expr})"
            if sw <= 128:
                if signed and sw < dw:
                    return f"(((rtlc::u128)rtlc::sext128({expr}, {sw})) & rtlc::mask128({dw}))"
                return f"({expr} & rtlc::mask128({dw}))" if dw < sw else expr
            v = self._fresh("c128")
            lines.append(f"  rtlc::u128 {v} = ((rtlc::u128){expr}.get(0, 64)) | (((rtlc::u128){expr}.get(64, {dw - 64})) << 64);")
            return v
        # dw > 128 -> BV<dw>
        if sw == dw:
            return expr
        v = self._fresh("cbv")
        lines.append(f"  rtlc::BV<{dw}> {v}{{}};")
        if sw <= 64:
            lines.append(f"  {v}.set(0, {min(sw, dw)}, {expr});")
        elif sw <= 128:
            lines.append(f"  {v}.set(0, 64, (rtlc::u64){expr});")
            lines.append(f"  {v}.set(64, {min(sw - 64, dw - 64)}, (rtlc::u64)({expr} >> 64));")
        else:
            nw = min((sw + 63) // 64, (dw + 63) // 64)
            lines.append(f"  for (int _i = 0; _i < {nw}; ++_i) {v}.w[_i] = {expr}.w[_i];")
            lines.append(f"  {v}.trim();")
        if signed and sw < dw:
            # Sign-extend bit (sw-1) up to (dw-1)
            sign_expr = (
                f"(({expr} >> {sw - 1}) & 1ull)" if sw <= 64 else
                (f"((rtlc::u64)({expr} >> {sw - 1}) & 1ull)" if sw <= 128 else f"{expr}.get({sw - 1}, 1)")
            )
            lines.append(f"  if ({sign_expr}) {{")
            off = sw
            while off < dw:
                step = min(64, dw - off)
                lines.append(f"    {v}.set({off}, {step}, {lit_u64((1 << step) - 1)});")
                off += step
            lines.append("  }")
        return v

    def _emit_comb_cell(self, cname: str, cell: Dict[str, Any], lines: List[str]) -> None:
        ctype = cell["type"]
        conns = cell["connections"]
        params = cell.get("parameters", {})
        ybits = conns.get("Y", [])
        yw = len(ybits)
        yvar = self._fresh("w_" + cname)
        self.cell_var[(cname, "Y")] = (yvar, yw)
        self._register_bits(ybits, yvar, yw)

        a_signed = parse_param_int(params.get("A_SIGNED"), 0) != 0
        b_signed = parse_param_int(params.get("B_SIGNED"), 0) != 0

        if ctype in COMB_UNARY:
            a_expr, aw = self._read_bits_expr(conns["A"], lines, "a")
            if ctype == "$not":
                if yw <= 64:
                    a_c = self._coerce_w(a_expr, aw, yw, a_signed, lines)
                    lines.append(f"  rtlc::u64 {yvar} = (~{a_c}) & {lit_u64((1 << yw) - 1)};")
                elif yw <= 128:
                    a_c = self._coerce_w(a_expr, aw, yw, a_signed, lines)
                    lines.append(f"  rtlc::u128 {yvar} = (~{a_c}) & rtlc::mask128({yw});")
                else:
                    a_c = self._coerce_w(a_expr, aw, yw, a_signed, lines)
                    lines.append(f"  rtlc::BV<{yw}> {yvar} = rtlc::bv_not({a_c});")
            elif ctype == "$pos":
                a_c = self._coerce_w(a_expr, aw, yw, a_signed, lines)
                lines.append(f"  {c_type(yw)} {yvar} = {a_c};")
            elif ctype == "$neg":
                if yw <= 64:
                    a_c = self._coerce_w(a_expr, aw, yw, a_signed, lines)
                    lines.append(f"  rtlc::u64 {yvar} = (0ull - {a_c}) & {lit_u64((1 << yw) - 1)};")
                elif yw <= 128:
                    a_c = self._coerce_w(a_expr, aw, yw, a_signed, lines)
                    lines.append(f"  rtlc::u128 {yvar} = ((rtlc::u128)0 - {a_c}) & rtlc::mask128({yw});")
                else:
                    a_c = self._coerce_w(a_expr, aw, yw, a_signed, lines)
                    lines.append(f"  rtlc::BV<{yw}> {yvar} = rtlc::bv_sub(rtlc::BV<{yw}>{{}}, {a_c});")
            elif ctype == "$reduce_and":
                if aw <= 64:
                    lines.append(f"  rtlc::u64 {yvar} = ({a_expr} == {lit_u64((1 << aw) - 1)}) ? 1ull : 0ull;")
                elif aw <= 128:
                    lines.append(f"  rtlc::u64 {yvar} = ({a_expr} == rtlc::mask128({aw})) ? 1ull : 0ull;")
                else:
                    lines.append(f"  rtlc::u64 {yvar} = {a_expr}.reduce_and() ? 1ull : 0ull;")
            elif ctype in ("$reduce_or", "$reduce_bool"):
                if aw <= 128:
                    lines.append(f"  rtlc::u64 {yvar} = ({a_expr} != 0) ? 1ull : 0ull;")
                else:
                    lines.append(f"  rtlc::u64 {yvar} = {a_expr}.reduce_or() ? 1ull : 0ull;")
            elif ctype == "$logic_not":
                if aw <= 128:
                    lines.append(f"  rtlc::u64 {yvar} = ({a_expr} == 0) ? 1ull : 0ull;")
                else:
                    lines.append(f"  rtlc::u64 {yvar} = (!{a_expr}.reduce_or()) ? 1ull : 0ull;")
            elif ctype in ("$reduce_xor", "$reduce_xnor"):
                inv = "!" if ctype == "$reduce_xnor" else ""
                if aw <= 64:
                    lines.append(f"  rtlc::u64 {yvar} = ({inv}rtlc::parity64({a_expr})) ? 1ull : 0ull;")
                elif aw <= 128:
                    lines.append(f"  rtlc::u64 {yvar} = ({inv}rtlc::parity128({a_expr})) ? 1ull : 0ull;")
                else:
                    lines.append(f"  rtlc::u64 {yvar} = ({inv}{a_expr}.reduce_xor()) ? 1ull : 0ull;")
            return

        if ctype == "$mux":
            a_expr, aw = self._read_bits_expr(conns["A"], lines, "ma")
            b_expr, bw = self._read_bits_expr(conns["B"], lines, "mb")
            s_expr, _ = self._read_bits_expr(conns["S"], lines, "ms")
            if yw <= 128:
                lines.append(f"  {c_type(yw)} {yvar} = ({s_expr} != 0) ? {b_expr} : {a_expr};")
            else:
                lines.append(f"  rtlc::BV<{yw}> {yvar} = rtlc::bv_mux({s_expr} != 0, {b_expr}, {a_expr});")
            return

        if ctype == "$bwmux":
            a_expr, aw = self._read_bits_expr(conns["A"], lines, "ba")
            b_expr, bw = self._read_bits_expr(conns["B"], lines, "bb")
            s_expr, sw = self._read_bits_expr(conns["S"], lines, "bs")
            if yw <= 64:
                lines.append(f"  rtlc::u64 {yvar} = (({b_expr} & {s_expr}) | ({a_expr} & ~{s_expr})) & {lit_u64((1 << yw) - 1)};")
            elif yw <= 128:
                lines.append(f"  rtlc::u128 {yvar} = (({b_expr} & {s_expr}) | ({a_expr} & ~{s_expr})) & rtlc::mask128({yw});")
            else:
                lines.append(f"  rtlc::BV<{yw}> {yvar} = rtlc::bv_or(rtlc::bv_and({b_expr}, {s_expr}), rtlc::bv_and({a_expr}, rtlc::bv_not({s_expr})));")
            return

        if ctype == "$pmux":
            # Branchless priority mux chain (avoids ESBMC CFG branch/merge blowup).
            a_expr, _ = self._read_bits_expr(conns["A"], lines, "pa")
            s_bits = conns["S"]
            b_bits = conns["B"]
            n_sel = len(s_bits)
            lines.append(f"  {c_type(yw)} {yvar} = {a_expr};")
            for k in range(n_sel):
                sk_expr, _ = self._read_bits_expr([s_bits[k]], lines, f"ps{k}")
                bk_expr, _ = self._read_bits_expr(b_bits[k * yw : (k + 1) * yw], lines, f"pb{k}")
                if yw <= 128:
                    lines.append(f"  {yvar} = ({sk_expr} != 0) ? ({bk_expr}) : {yvar};")
                else:
                    lines.append(f"  {yvar} = rtlc::bv_mux({sk_expr} != 0, {bk_expr}, {yvar});")
            return

        if ctype == "$bmux":
            # Balanced binary mux tree (zero CFG branches, O(log N) ITE depth, folds identical leaves).
            s_expr, sw = self._read_bits_expr(conns["S"], lines, "bms")
            a_bits = conns["A"]
            n_ways = 1 << sw
            cur = []
            for k in range(n_ways):
                ak_expr, _ = self._read_bits_expr(a_bits[k * yw : (k + 1) * yw], lines, f"bma{k}")
                cur.append(ak_expr)
            for lvl in range(sw):
                bit_cond = f"((({s_expr}) >> {lvl}) & 1ull)"
                nxt = []
                for j in range(0, len(cur), 2):
                    lo, hi = cur[j], cur[j + 1]
                    if lo == hi:
                        nxt.append(lo)
                    else:
                        tv = yvar if (lvl == sw - 1 and len(cur) == 2) else self._fresh(f"bm{lvl}_{j >> 1}")
                        if yw <= 128:
                            lines.append(f"  {c_type(yw)} {tv} = ({bit_cond} != 0) ? ({hi}) : ({lo});")
                        else:
                            lines.append(f"  {c_type(yw)} {tv} = rtlc::bv_mux({bit_cond} != 0, {hi}, {lo});")
                        nxt.append(tv)
                cur = nxt
            if not cur:
                lines.append(f"  {c_type(yw)} {yvar}{{}};")
            elif cur[0] != yvar:
                lines.append(f"  {c_type(yw)} {yvar} = {cur[0]};")
            return

        if ctype == "$demux":
            a_expr, aw = self._read_bits_expr(conns["A"], lines, "da")
            s_expr, sw = self._read_bits_expr(conns["S"], lines, "ds")
            lines.append(f"  {c_type(yw)} {yvar}{{}};")
            for k in range(1 << sw):
                off = k * aw
                if yw <= 64:
                    lines.append(f"  {yvar} = ({s_expr} == {k}ull) ? (({a_expr} << {off}) & {lit_u64((1 << yw) - 1)}) : {yvar};")
                elif yw <= 128:
                    lines.append(f"  {yvar} = ({s_expr} == {k}ull) ? ((((rtlc::u128){a_expr}) << {off}) & rtlc::mask128({yw})) : {yvar};")
                else:
                    if aw <= 64:
                        lines.append(f"  if ({s_expr} == {k}ull) {yvar}.set({off}, {aw}, {a_expr});")
                    else:
                        lines.append(f"  if ({s_expr} == {k}ull) {{ /* wide demux */ {yvar} = rtlc::bv_shl({self._coerce_w(a_expr, aw, yw, False, lines)}, {off}); }}")
            return

        if ctype in COMB_BINARY:
            a_expr, aw = self._read_bits_expr(conns["A"], lines, "a")
            b_expr, bw = self._read_bits_expr(conns["B"], lines, "b")

            # Logical binary ops
            if ctype in ("$logic_and", "$logic_or"):
                az = f"({a_expr} != 0)" if aw <= 128 else f"{a_expr}.reduce_or()"
                bz = f"({b_expr} != 0)" if bw <= 128 else f"{b_expr}.reduce_or()"
                op = "&&" if ctype == "$logic_and" else "||"
                lines.append(f"  rtlc::u64 {yvar} = ({az} {op} {bz}) ? 1ull : 0ull;")
                return

            # Equality & relational comparisons
            if ctype in ("$eq", "$ne", "$eqx", "$nex", "$lt", "$le", "$gt", "$ge"):
                cw = max(aw, bw)
                is_eq = ctype in ("$eq", "$ne", "$eqx", "$nex")
                signed_cmp = a_signed and b_signed
                ac = self._coerce_w(a_expr, aw, cw, signed_cmp, lines)
                bc = self._coerce_w(b_expr, bw, cw, signed_cmp, lines)
                if cw <= 64:
                    if signed_cmp and not is_eq:
                        lhs, rhs = f"rtlc::sext64({ac}, {cw})", f"rtlc::sext64({bc}, {cw})"
                    else:
                        lhs, rhs = ac, bc
                    op_map = {"$eq": "==", "$eqx": "==", "$ne": "!=", "$nex": "!=", "$lt": "<", "$le": "<=", "$gt": ">", "$ge": ">="}
                    lines.append(f"  rtlc::u64 {yvar} = ({lhs} {op_map[ctype]} {rhs}) ? 1ull : 0ull;")
                elif cw <= 128:
                    if signed_cmp and not is_eq:
                        lhs, rhs = f"rtlc::sext128({ac}, {cw})", f"rtlc::sext128({bc}, {cw})"
                    else:
                        lhs, rhs = ac, bc
                    op_map = {"$eq": "==", "$eqx": "==", "$ne": "!=", "$nex": "!=", "$lt": "<", "$le": "<=", "$gt": ">", "$ge": ">="}
                    lines.append(f"  rtlc::u64 {yvar} = ({lhs} {op_map[ctype]} {rhs}) ? 1ull : 0ull;")
                else:
                    if ctype in ("$eq", "$eqx"):
                        lines.append(f"  rtlc::u64 {yvar} = {ac}.eq({bc}) ? 1ull : 0ull;")
                    elif ctype in ("$ne", "$nex"):
                        lines.append(f"  rtlc::u64 {yvar} = (!{ac}.eq({bc})) ? 1ull : 0ull;")
                    else:
                        # Wide unsigned/signed relational comparison
                        lines.append(f"  int {yvar}_c = 0;")
                        nw = (cw + 63) // 64
                        if signed_cmp:
                            lines.append(f"  {{ bool _sa = {ac}.get({cw - 1}, 1) != 0, _sb = {bc}.get({cw - 1}, 1) != 0;")
                            lines.append(f"    if (_sa != _sb) {yvar}_c = _sa ? -1 : 1; }}")
                        lines.append(f"  for (int _i = {nw - 1}; _i >= 0 && {yvar}_c == 0; --_i) {{")
                        lines.append(f"    if ({ac}.w[_i] < {bc}.w[_i]) {yvar}_c = -1;")
                        lines.append(f"    else if ({ac}.w[_i] > {bc}.w[_i]) {yvar}_c = 1;")
                        lines.append("  }")
                        op_map = {"$lt": "< 0", "$le": "<= 0", "$gt": "> 0", "$ge": ">= 0"}
                        lines.append(f"  rtlc::u64 {yvar} = ({yvar}_c {op_map[ctype]}) ? 1ull : 0ull;")
                return

            # Bitwise ops
            if ctype in ("$and", "$or", "$xor", "$xnor"):
                ac = self._coerce_w(a_expr, aw, yw, a_signed, lines)
                bc = self._coerce_w(b_expr, bw, yw, b_signed, lines)
                if yw <= 64:
                    if ctype == "$xnor":
                        lines.append(f"  rtlc::u64 {yvar} = (~({ac} ^ {bc})) & {lit_u64((1 << yw) - 1)};")
                    else:
                        op = {"$and": "&", "$or": "|", "$xor": "^"}[ctype]
                        lines.append(f"  rtlc::u64 {yvar} = ({ac} {op} {bc}) & {lit_u64((1 << yw) - 1)};")
                elif yw <= 128:
                    if ctype == "$xnor":
                        lines.append(f"  rtlc::u128 {yvar} = (~({ac} ^ {bc})) & rtlc::mask128({yw});")
                    else:
                        op = {"$and": "&", "$or": "|", "$xor": "^"}[ctype]
                        lines.append(f"  rtlc::u128 {yvar} = ({ac} {op} {bc}) & rtlc::mask128({yw});")
                else:
                    fn = {"$and": "bv_and", "$or": "bv_or", "$xor": "bv_xor", "$xnor": "bv_xnor"}[ctype]
                    lines.append(f"  rtlc::BV<{yw}> {yvar} = rtlc::{fn}({ac}, {bc});")
                return

            # Shifts
            if ctype in ("$shl", "$sshl", "$shr", "$sshr", "$shift", "$shiftx"):
                sh_b = self._coerce_w(b_expr, bw, min(bw, 64), False, lines)
                if yw <= 64 and aw <= 64:
                    if ctype in ("$shl", "$sshl"):
                        ac = self._coerce_w(a_expr, aw, yw, a_signed, lines)
                        lines.append(f"  rtlc::u64 {yvar} = rtlc::shl64({ac}, {sh_b}, {yw});")
                    elif ctype == "$shr":
                        lines.append(f"  rtlc::u64 {yvar} = rtlc::shr64({a_expr}, {sh_b}, {yw});")
                    elif ctype == "$sshr":
                        if a_signed:
                            lines.append(f"  rtlc::u64 {yvar} = rtlc::sshr64({a_expr}, {aw}, {sh_b}, {yw});")
                        else:
                            lines.append(f"  rtlc::u64 {yvar} = rtlc::shr64({a_expr}, {sh_b}, {yw});")
                    else:  # $shift / $shiftx
                        lines.append(f"  rtlc::u64 {yvar} = rtlc::yshift64({a_expr}, {aw}, {'true' if a_signed else 'false'}, {sh_b}, {min(bw, 64)}, {'true' if b_signed else 'false'}, {yw});")
                elif yw <= 128 and aw <= 128:
                    ac = self._coerce_w(a_expr, aw, 128, a_signed, lines)
                    if ctype in ("$shl", "$sshl"):
                        lines.append(f"  {c_type(yw)} {yvar} = ({c_type(yw)})rtlc::shl128({ac}, {sh_b}, {yw});")
                    elif ctype == "$shr":
                        a128 = self._coerce_w(a_expr, aw, 128, False, lines)
                        lines.append(f"  {c_type(yw)} {yvar} = ({c_type(yw)})rtlc::shr128({a128}, {sh_b}, {yw});")
                    elif ctype == "$sshr":
                        a128 = self._coerce_w(a_expr, aw, 128, a_signed, lines)
                        lines.append(f"  {c_type(yw)} {yvar} = ({c_type(yw)})(rtlc::{'sshr128' if a_signed else 'shr128'}({a128}, {f'{aw}, ' if a_signed else ''}{sh_b}, {yw}));")
                    else:
                        a128 = self._coerce_w(a_expr, aw, 128, False, lines)
                        lines.append(f"  {c_type(yw)} {yvar} = ({c_type(yw)})rtlc::yshift128({a128}, {aw}, {'true' if a_signed else 'false'}, {sh_b}, {min(bw, 64)}, {'true' if b_signed else 'false'}, {yw});")
                else:
                    ww = max(aw, yw)
                    abv = self._coerce_w(a_expr, aw, ww, a_signed, lines)
                    if ctype in ("$shl", "$sshl"):
                        tmp = self._fresh("bsh")
                        lines.append(f"  rtlc::BV<{ww}> {tmp} = rtlc::bv_shl({abv}, {sh_b});")
                        lines.append(f"  {c_type(yw)} {yvar} = {self._coerce_w(tmp, ww, yw, False, lines)};")
                    else:
                        tmp = self._fresh("bsh")
                        if ctype in ("$shift", "$shiftx") and b_signed:
                            lines.append(f"  rtlc::i64 {tmp}_sb = rtlc::sext64({sh_b}, {min(bw, 64)});")
                            lines.append(f"  rtlc::BV<{ww}> {tmp} = ({tmp}_sb < 0) ? rtlc::bv_shl({abv}, (rtlc::u64)(-{tmp}_sb)) : rtlc::bv_shr({abv}, (rtlc::u64){tmp}_sb);")
                        else:
                            lines.append(f"  rtlc::BV<{ww}> {tmp} = rtlc::bv_shr({abv}, {sh_b});")
                        lines.append(f"  {c_type(yw)} {yvar} = {self._coerce_w(tmp, ww, yw, False, lines)};")
                return

            # Arithmetic ops: $add, $sub, $mul, $div, $mod
            if ctype in ("$add", "$sub", "$mul"):
                if ctype == "$mul" and self.uf_mul and yw <= 128:
                    ac = self._coerce_w(a_expr, aw, min(max(yw, 64), 128), a_signed, lines)
                    bc = self._coerce_w(b_expr, bw, min(max(yw, 64), 128), b_signed, lines)
                    if yw <= 64:
                        lines.append(f"  rtlc::u64 {yvar} = ((rtlc::u64)UF_umul64((rtlc::u64)({ac}), (rtlc::u64)({bc}))) & {lit_u64((1 << yw) - 1)};")
                    else:
                        a128 = self._fresh("mul_a")
                        b128 = self._fresh("mul_b")
                        lines.append(f"  rtlc::u128 {a128} = {ac}; rtlc::u128 {b128} = {bc};")
                        lines.append(f"  rtlc::u64 {a128}_lo = (rtlc::u64){a128}, {a128}_hi = (rtlc::u64)({a128} >> 64);")
                        lines.append(f"  rtlc::u64 {b128}_lo = (rtlc::u64){b128}, {b128}_hi = (rtlc::u64)({b128} >> 64);")
                        lines.append(f"  rtlc::u64 {a128}_ca = ({a128}_hi == 0ull) ? 0ull : (({a128}_hi == ~0ull) ? (rtlc::u64)(-{b128}_lo) : ({a128}_hi * {b128}_lo));")
                        lines.append(f"  rtlc::u64 {b128}_cb = ({b128}_hi == 0ull) ? 0ull : (({b128}_hi == ~0ull) ? (rtlc::u64)(-{a128}_lo) : ({a128}_lo * {b128}_hi));")
                        lines.append(f"  rtlc::u128 {yvar} = (UF_umul64({a128}_lo, {b128}_lo) + (((rtlc::u128)({a128}_ca + {b128}_cb)) << 64)) & rtlc::mask128({yw});")
                    return
                if yw <= 64:
                    ac = self._coerce_w(a_expr, aw, yw, a_signed, lines)
                    bc = self._coerce_w(b_expr, bw, yw, b_signed, lines)
                    op = {"$add": "+", "$sub": "-", "$mul": "*"}[ctype]
                    lines.append(f"  rtlc::u64 {yvar} = ({ac} {op} {bc}) & {lit_u64((1 << yw) - 1)};")
                elif yw <= 128:
                    ac = self._coerce_w(a_expr, aw, yw, a_signed, lines)
                    bc = self._coerce_w(b_expr, bw, yw, b_signed, lines)
                    op = {"$add": "+", "$sub": "-", "$mul": "*"}[ctype]
                    lines.append(f"  rtlc::u128 {yvar} = ({ac} {op} {bc}) & rtlc::mask128({yw});")
                else:
                    ac = self._coerce_w(a_expr, aw, yw, a_signed, lines)
                    bc = self._coerce_w(b_expr, bw, yw, b_signed, lines)
                    if ctype == "$add":
                        lines.append(f"  rtlc::BV<{yw}> {yvar} = rtlc::bv_add({ac}, {bc});")
                    elif ctype == "$sub":
                        lines.append(f"  rtlc::BV<{yw}> {yvar} = rtlc::bv_sub({ac}, {bc});")
                    else:
                        raise NotImplementedError(f"Wide >128b $mul in {self.unit} cell {cname} (use --uf-modules)")
                return

            if ctype in ("$div", "$mod", "$divfloor", "$modfloor"):
                if yw <= 64 and aw <= 64 and bw <= 64:
                    if a_signed or b_signed:
                        fn = "sdiv64" if ctype in ("$div", "$divfloor") else "smod64"
                        lines.append(f"  rtlc::u64 {yvar} = rtlc::{fn}({a_expr}, {aw}, {b_expr}, {bw}, {yw});")
                    else:
                        fn = "udiv64" if ctype in ("$div", "$divfloor") else "umod64"
                        lines.append(f"  rtlc::u64 {yvar} = rtlc::{fn}({a_expr}, {b_expr}, {yw});")
                    return
                raise NotImplementedError(f"Wide >64b {ctype} in {self.unit} cell {cname} (use --uf-modules)")

        raise NotImplementedError(f"Unsupported Yosys cell type {ctype} ({cname}) in {self.unit}")

    def emit(self) -> str:
        # Step 1: Identify inputs, outputs, DFFs, memories, ClockGates, UF blackboxes, comb cells
        in_ports_io = {x[0]: int(x[1]) for x in self.unit_io.get("in", [])}
        out_ports_io = {x[0]: int(x[1]) for x in self.unit_io.get("out", [])}
        extra_out_ports = {
            pname: len(pinfo["bits"])
            for pname, pinfo in sorted(self.ports.items())
            if pinfo["direction"] == "output" and pname not in out_ports_io
        }

        # Register module input ports (mapped from `<Unit>_In` or 0 for clock/aux)
        in_setup_lines: List[str] = []
        for pname, pinfo in sorted(self.ports.items()):
            if pinfo["direction"] != "input":
                continue
            bits = pinfo["bits"]
            pw = len(bits)
            if pname in in_ports_io:
                vname = self._fresh("in_" + pname)
                if pw <= 64:
                    in_setup_lines.append(f"  rtlc::u64 {vname} = ((rtlc::u64)in.{pname}) & {lit_u64((1 << pw) - 1)};")
                elif pw <= 128:
                    in_setup_lines.append(f"  rtlc::u128 {vname} = ((rtlc::u128)in.{pname}) & rtlc::mask128({pw});")
                else:
                    in_setup_lines.append(f"  rtlc::BV<{pw}> {vname} = rtlc::BV<{pw}>::from_llmcpp(in.{pname});")
                self._register_bits(bits, vname, pw)
            else:
                # Clock or excluded DFT pin: tie to 0 for combinational reads
                vname = self._fresh("tie0_" + pname)
                if pw <= 64:
                    in_setup_lines.append(f"  rtlc::u64 {vname} = 0ull;")
                elif pw <= 128:
                    in_setup_lines.append(f"  rtlc::u128 {vname} = 0;")
                else:
                    in_setup_lines.append(f"  rtlc::BV<{pw}> {vname}{{}};")
                self._register_bits(bits, vname, pw)

        # Collect ClockGate cells so we can propagate gated clock enables to DFFs & memories
        cg_cells: Dict[str, Dict[str, Any]] = {}
        dff_cells: List[Tuple[str, Dict[str, Any]]] = []
        mem_cells: List[Tuple[str, Dict[str, Any]]] = []
        comb_cells: List[Tuple[str, Dict[str, Any]]] = []
        uf_cells: List[Tuple[str, Dict[str, Any]]] = []

        for cname, cell in sorted(self.cells.items()):
            ct = cell["type"]
            if ct == "ClockGate":
                cg_cells[cname] = cell
            elif ct in DFF_TYPES:
                dff_cells.append((cname, cell))
            elif ct in MEM_TYPES:
                mem_cells.append((cname, cell))
            elif ct in self.uf_modules:
                uf_cells.append((cname, cell))
            elif ct in COMB_UNARY or ct in COMB_BINARY or ct in COMB_MUX:
                comb_cells.append((cname, cell))
            elif ct in ("$print", "$check", "$assert", "$assume", "$cover", "$live", "$fair", "$scopeinfo", "$meminit", "$meminit_v2"):
                continue  # Ignore simulation/SVA/hierarchy metadata cells inside RTL
            else:
                # Unknown blackbox cell: treat as uninterpreted or raise
                raise RuntimeError(
                    f"Unhandled cell type '{ct}' (instance '{cname}') in {self.unit}. "
                    f"Add '{ct}' to --uf-modules if it should be blackboxed."
                )

        # Build ClockGate Q_bit -> chain of (TE_bits, E_bits)
        cg_by_q: Dict[int, Dict[str, Any]] = {}
        for cname, cell in cg_cells.items():
            qbits = cell["connections"].get("Q", [])
            if qbits and isinstance(qbits[0], int):
                cg_by_q[qbits[0]] = cell

        def clock_enables_for(clk_bits: List[Any]) -> List[Tuple[List[Any], List[Any]]]:
            ens: List[Tuple[List[Any], List[Any]]] = []
            seen: Set[int] = set()
            cur = clk_bits[0] if clk_bits else None
            while isinstance(cur, int) and cur in cg_by_q and cur not in seen:
                seen.add(cur)
                cg = cg_by_q[cur]
                ens.append((cg["connections"].get("TE", []), cg["connections"].get("E", [])))
                ck = cg["connections"].get("CK", [])
                cur = ck[0] if ck else None
            return ens

        # Step 2: Declare state fields (Q / D) for all DFFs and memories, and register their Q/RD bits
        q_fields: List[str] = []
        dff_meta: List[Tuple[str, Dict[str, Any], str, int]] = []
        for idx, (cname, cell) in enumerate(dff_cells):
            qbits = cell["connections"]["Q"]
            qw = len(qbits)
            # Derive readable, deterministic field name from Yosys cell name (e.g. $driver$state -> reg_state)
            clean_c = re.sub(r"^\$driver\$", "", cname)
            clean_c = re.sub(r"^\$procdff\$\d+", f"r{idx}", clean_c)
            clean_c = re.sub(r"[^A-Za-z0-9_]", "_", clean_c).strip("_")
            fname = self._fresh(f"reg_{clean_c}" if clean_c else f"r{idx}")
            q_fields.append(f"    {c_type(qw)} {fname}{{}};  // {cname} ({qw}b)")
            self._register_bits(qbits, f"q.{fname}", qw)
            dff_meta.append((cname, cell, fname, qw))

        mem_meta: List[Tuple[str, Dict[str, Any], str, int, int, int, int]] = []
        mem_rd_async_cells: List[Tuple[str, Dict[str, Any], str, int, int, int, int]] = []
        total_mem_entries = sum(
            min(parse_param_int(c.get("parameters", {}).get("SIZE"), 1), self.sram_depth_cap)
            if self.sram_depth_cap > 0 else parse_param_int(c.get("parameters", {}).get("SIZE"), 1)
            for _, c in mem_cells
        )
        def _use_static_mem(eff_sz: int, w: int) -> bool:
            if not (self.clang_smt and not self.flat_state):
                return False
            if eff_sz > 64:
                return True
            if eff_sz >= 8 and eff_sz * w >= 4096:
                return True
            if eff_sz >= 8 and total_mem_entries > 128 and not (eff_sz <= 16 and w < 16):
                return True
            return False

        for idx, (cname, cell) in enumerate(mem_cells):
            p = cell.get("parameters", {})
            width = parse_param_int(p.get("WIDTH"), 1)
            size = parse_param_int(p.get("SIZE"), 1)
            abits = parse_param_int(p.get("ABITS"), 1)
            eff_size = min(size, self.sram_depth_cap) if self.sram_depth_cap > 0 else size
            mname = self._fresh(f"mem{idx}")
            init_str = str(p.get("INIT", ""))
            init_lit = "{}"
            if "1" in init_str and width <= 128:
                # Yosys $mem_v2 INIT is MSB-first: entry k is [len-(k+1)*W : len-k*W].
                total_bits = size * width
                padded = init_str.rjust(total_bits, "0")[-total_bits:]
                vals: List[str] = []
                for k in range(eff_size):
                    lo = total_bits - (k + 1) * width
                    hi = total_bits - k * width
                    bits_k = padded[lo:hi].replace("x", "0").replace("z", "0").replace("X", "0").replace("Z", "0")
                    v_k = int(bits_k, 2)
                    if width <= 64:
                        vals.append(f"0x{v_k:x}ull")
                    else:
                        hi64 = (v_k >> 64) & ((1 << 64) - 1)
                        lo64 = v_k & ((1 << 64) - 1)
                        vals.append(f"(((rtlc::u128)0x{hi64:x}ull << 64) | 0x{lo64:x}ull)")
                init_lit = "{" + ", ".join(vals) + "}"
            if _use_static_mem(eff_size, width):
                # Keep large SRAMs (>64 entries) or multi-bank LVT RAM clusters (>128 total entries)
                # as static inline global arrays so Clang SROA stays fast and ll2smt.py lowers
                # mem* directly to O(1) QF_ABV SMT Arrays (zero depth cap, zero unroll blowup).
                q_fields.append(f"    static inline {c_type(width)} {mname}[{eff_size}]{init_lit};  // {cname} ({eff_size}x{width}b, orig={size})")
            else:
                q_fields.append(f"    {c_type(width)} {mname}[{eff_size}]{init_lit};  // {cname} ({eff_size}x{width}b, orig={size})")

            rd_ports = parse_param_int(p.get("RD_PORTS"), 0)
            rd_clk_en = parse_param_bits(p.get("RD_CLK_ENABLE", "0"), rd_ports)
            rd_data = cell["connections"].get("RD_DATA", [])
            has_sync_rd = False
            for rp in range(rd_ports):
                rbits = rd_data[rp * width : (rp + 1) * width]
                if rd_clk_en[rp]:
                    # Sync read port: latched output register
                    has_sync_rd = True
                    rreg = self._fresh(f"{mname}_rd{rp}")
                    q_fields.append(f"    {c_type(width)} {rreg}{{}};")
                    self._register_bits(rbits, f"q.{rreg}", width)
                    mem_meta.append((cname, cell, mname, width, eff_size, abits, rp))
                else:
                    # Async combinational read port
                    rvar = self._fresh(f"{mname}_ard{rp}")
                    self._register_bits(rbits, rvar, width)
                    mem_rd_async_cells.append((cname, cell, mname, width, eff_size, abits, rp))
            if not has_sync_rd:
                mem_meta.append((cname, cell, mname, width, eff_size, abits, -1))

        # Step 3: Build dependency graph and topologically sort combinational cells (+ async mem reads + UF cells)
        # Map each driven bit -> comb node index
        bit_to_node: Dict[int, int] = {}
        nodes: List[Tuple[str, Any]] = []  # ("comb", (cname, cell)) | ("amem", meta) | ("uf", (cname, cell))

        for item in comb_cells:
            nid = len(nodes)
            nodes.append(("comb", item))
            for b in item[1]["connections"].get("Y", []):
                if isinstance(b, int):
                    bit_to_node[b] = nid

        for meta in mem_rd_async_cells:
            nid = len(nodes)
            nodes.append(("amem", meta))
            cname, cell, mname, width, eff_size, abits, rp = meta
            rbits = cell["connections"]["RD_DATA"][rp * width : (rp + 1) * width]
            for b in rbits:
                if isinstance(b, int):
                    bit_to_node[b] = nid

        for item in uf_cells:
            nid = len(nodes)
            nodes.append(("uf", item))
            pdirs = item[1].get("port_directions", {})
            for pn, pbits in item[1]["connections"].items():
                if pdirs.get(pn) == "output":
                    for b in pbits:
                        if isinstance(b, int):
                            bit_to_node[b] = nid

        indeg = [0] * len(nodes)
        adj: List[List[int]] = [[] for _ in range(len(nodes))]
        for nid, (kind, payload) in enumerate(nodes):
            in_bits: List[Any] = []
            if kind == "comb":
                conns = payload[1]["connections"]
                for pn, pbits in conns.items():
                    if pn != "Y":
                        in_bits.extend(pbits)
            elif kind == "amem":
                cname, cell, mname, width, eff_size, abits, rp = payload
                in_bits.extend(cell["connections"]["RD_ADDR"][rp * abits : (rp + 1) * abits])
            elif kind == "uf":
                pdirs = payload[1].get("port_directions", {})
                for pn, pbits in payload[1]["connections"].items():
                    if pdirs.get(pn) != "output":
                        in_bits.extend(pbits)
            deps: Set[int] = set()
            for b in in_bits:
                if isinstance(b, int) and b in bit_to_node:
                    src = bit_to_node[b]
                    if src != nid:
                        deps.add(src)
            indeg[nid] = len(deps)
            for s in deps:
                adj[s].append(nid)

        dq = collections.deque(i for i, d in enumerate(indeg) if d == 0)
        topo: List[int] = []
        while dq:
            u = dq.popleft()
            topo.append(u)
            for v in adj[u]:
                indeg[v] -= 1
                if indeg[v] == 0:
                    dq.append(v)

        if len(topo) != len(nodes):
            rem = [nodes[i][1][0] for i in range(len(nodes)) if indeg[i] > 0][:10]
            raise RuntimeError(f"Combinational loop detected in {self.unit} among cells: {rem}")

        # Optional exact 1-cycle backward COI pruning (--coi-targets "out:<glob>,reg:<glob>")
        # Keeps State declarations intact for map compatibility, while emitting ONLY the combinational
        # cells, outputs, and next-state DFF/mem updates in the exact backward cone of the selected targets.
        active_nids: Optional[Set[int]] = None
        active_out_ports = out_ports_io
        active_extra_out_ports = extra_out_ports
        active_dff_meta = dff_meta
        active_mem_meta = mem_meta
        if self.coi_targets:
            out_pats = [t[4:] for t in self.coi_targets if t.startswith("out:")]
            reg_pats = [t[4:] for t in self.coi_targets if t.startswith("reg:")]
            active_out_ports = {
                p: w for p, w in out_ports_io.items()
                if any(fnmatch.fnmatch(p, pat) for pat in out_pats)
            }
            active_extra_out_ports = {
                p: w for p, w in extra_out_ports.items()
                if any(fnmatch.fnmatch(p, pat) for pat in out_pats)
            }
            active_dff_meta = [
                dm for dm in dff_meta
                if any(fnmatch.fnmatch(dm[2], pat) for pat in reg_pats)
            ]
            active_mem_meta = [
                mm for mm in mem_meta
                if any(fnmatch.fnmatch(mm[2], pat) for pat in reg_pats)
            ]
            seed_bits: List[Any] = []
            for pname in list(active_out_ports) + list(active_extra_out_ports):
                if pname in self.ports:
                    seed_bits.extend(self.ports[pname]["bits"])
            for _, cell, _, _ in active_dff_meta:
                conns = cell["connections"]
                for pn in ("D", "EN", "SRST", "ARST", "ALOAD", "AD"):
                    seed_bits.extend(conns.get(pn, []))
                for te_b, e_b in clock_enables_for(conns.get("CLK", [])):
                    seed_bits.extend(te_b)
                    seed_bits.extend(e_b)
            for _, cell, _, width, _, abits, rp in active_mem_meta:
                conns = cell["connections"]
                for pn in ("WR_ADDR", "WR_DATA", "WR_EN", "RD_ADDR", "RD_EN"):
                    seed_bits.extend(conns.get(pn, []))
                for clk_pn in ("WR_CLK", "RD_CLK"):
                    for cb in conns.get(clk_pn, []):
                        for te_b, e_b in clock_enables_for([cb]):
                            seed_bits.extend(te_b)
                            seed_bits.extend(e_b)
            active_nids = set()
            seen_bits: Set[int] = set()
            bq: collections.deque = collections.deque()
            for b in seed_bits:
                if isinstance(b, int) and b not in seen_bits:
                    seen_bits.add(b)
                    bq.append(b)
            while bq:
                b = bq.popleft()
                nid = bit_to_node.get(b)
                if nid is None or nid in active_nids:
                    continue
                active_nids.add(nid)
                kind, payload = nodes[nid]
                in_b: List[Any] = []
                if kind == "comb":
                    for pn, pbits in payload[1]["connections"].items():
                        if pn != "Y":
                            in_b.extend(pbits)
                elif kind == "amem":
                    _, mcell, _, _, _, mabits, mrp = payload
                    in_b.extend(mcell["connections"]["RD_ADDR"][mrp * mabits : (mrp + 1) * mabits])
                elif kind == "uf":
                    pdirs = payload[1].get("port_directions", {})
                    for pn, pbits in payload[1]["connections"].items():
                        if pdirs.get(pn) != "output":
                            in_b.extend(pbits)
                for ib in in_b:
                    if isinstance(ib, int) and ib not in seen_bits:
                        seen_bits.add(ib)
                        bq.append(ib)
            # Prune unused in_setup_lines to only input variables referenced by seen_bits
            needed_in_vars = {self.bit_src[b][0] for b in seen_bits if b in self.bit_src}
            in_setup_lines = [
                ln for ln in in_setup_lines
                if any(f" {vn} " in ln or f" {vn}=" in ln or f" {vn}{{" in ln for vn in needed_in_vars)
            ]

        # Step 4: Emit combinational evaluation code
        eval_lines: List[str] = list(in_setup_lines)
        for nid in topo:
            if active_nids is not None and nid not in active_nids:
                continue
            kind, payload = nodes[nid]
            if kind == "comb":
                self._emit_comb_cell(payload[0], payload[1], eval_lines)
            elif kind == "amem":
                cname, cell, mname, width, eff_size, abits, rp = payload
                addr_bits = cell["connections"]["RD_ADDR"][rp * abits : (rp + 1) * abits]
                addr_e, _ = self._read_bits_expr(addr_bits, eval_lines, f"{mname}_ra{rp}")
                rbits = cell["connections"]["RD_DATA"][rp * width : (rp + 1) * width]
                # Find the variable name registered for rbits
                rvar = self.bit_src[rbits[0]][0] if (rbits and isinstance(rbits[0], int) and rbits[0] in self.bit_src) else self._fresh("ard")
                idx_e = f"(({addr_e}) % {eff_size}ull)" if self.sram_depth_cap > 0 else f"((({addr_e}) < {eff_size}ull) ? ({addr_e}) : 0ull)"
                if self.clang_smt and not self.flat_state and not _use_static_mem(eff_size, width):
                    ra_v = self._fresh(f"{mname}_aidx")
                    eval_lines.append(f"  rtlc::u64 {ra_v} = {idx_e};")
                    eval_lines.append(f"  {c_type(width)} {rvar}{{}};")
                    eval_lines.append(f"  #pragma clang loop unroll(full)")
                    eval_lines.append(f"  for (rtlc::u64 _k = 0; _k < {eff_size}ull; ++_k) if ({ra_v} == _k) {rvar} = q.{mname}[_k];")
                else:
                    eval_lines.append(f"  {c_type(width)} {rvar} = q.{mname}[{idx_e}];")
            elif kind == "uf":
                cname, cell = payload
                ct = cell["type"]
                pdirs = cell.get("port_directions", {})
                # Emit deterministic uninterpreted function stub calls (user/harness defines UF_<Mod>_<out>)
                in_args = []
                for pn in sorted(cell["connections"].keys()):
                    if pdirs.get(pn) != "output":
                        ae, _ = self._read_bits_expr(cell["connections"][pn], eval_lines, f"uf_{pn}")
                        in_args.append(ae)
                for pn in sorted(cell["connections"].keys()):
                    if pdirs.get(pn) == "output":
                        obits = cell["connections"][pn]
                        ow = len(obits)
                        ovar = self._fresh(f"uf_{cname}_{pn}")
                        self._register_bits(obits, ovar, ow)
                        eval_lines.append(f"  {c_type(ow)} {ovar} = UF_{ct}_{pn}({', '.join(in_args)});")

        # Step 5: Write module outputs to `<Unit>_Out& out`
        out_lines: List[str] = []
        for pname, pw in sorted(active_out_ports.items()):
            if pname not in self.ports:
                continue
            obits = self.ports[pname]["bits"]
            oexpr, _ = self._read_bits_expr(obits, out_lines, "o_" + pname)
            if pw <= 8:
                out_lines.append(f"  out.{pname} = (uint8_t)({oexpr});")
            elif pw <= 16:
                out_lines.append(f"  out.{pname} = (uint16_t)({oexpr});")
            elif pw <= 32:
                out_lines.append(f"  out.{pname} = (uint32_t)({oexpr});")
            elif pw <= 64:
                out_lines.append(f"  out.{pname} = (uint64_t)({oexpr});")
            elif pw <= 128:
                out_lines.append(f"  out.{pname} = (llmcpp::u128)({oexpr});")
            else:
                out_lines.append(f"  out.{pname} = ({oexpr}).to_llmcpp();")
        extra_out_decls: List[str] = []
        for pname, pw in sorted(extra_out_ports.items()):
            if pw <= 8:
                extra_out_decls.append(f"    uint8_t {pname}{{}};")
            elif pw <= 16:
                extra_out_decls.append(f"    uint16_t {pname}{{}};")
            elif pw <= 32:
                extra_out_decls.append(f"    uint32_t {pname}{{}};")
            elif pw <= 64:
                extra_out_decls.append(f"    uint64_t {pname}{{}};")
            elif pw <= 128:
                extra_out_decls.append(f"    rtlc::u128 {pname}{{}};")
            else:
                extra_out_decls.append(f"    rtlc::BV<{pw}> {pname}{{}};")
        for pname, pw in sorted(active_extra_out_ports.items()):
            if pname not in self.ports:
                continue
            obits = self.ports[pname]["bits"]
            oexpr, _ = self._read_bits_expr(obits, out_lines, "eo_" + pname)
            if pw <= 8:
                out_lines.append(f"  extra_out.{pname} = (uint8_t)({oexpr});")
            elif pw <= 16:
                out_lines.append(f"  extra_out.{pname} = (uint16_t)({oexpr});")
            elif pw <= 32:
                out_lines.append(f"  extra_out.{pname} = (uint32_t)({oexpr});")
            elif pw <= 64:
                out_lines.append(f"  extra_out.{pname} = (uint64_t)({oexpr});")
            elif pw <= 128:
                out_lines.append(f"  extra_out.{pname} = (rtlc::u128)({oexpr});")
            else:
                out_lines.append(f"  extra_out.{pname} = ({oexpr});")

        # Step 6: Compute next-state D into local temporaries (while q is still untouched),
        # then commit directly into q.* (ZERO whole-struct/whole-RAM `d = q; q = d;` copies!).
        next_calc_lines: List[str] = []
        next_commit_lines: List[str] = []
        for cname, cell, fname, qw in active_dff_meta:
            ct = cell["type"]
            conns = cell["connections"]
            params = cell.get("parameters", {})
            d_expr, _ = self._read_bits_expr(conns["D"], next_calc_lines, f"d_{fname}")
            nd_var = self._fresh(f"nd_{fname}")
            next_calc_lines.append(f"    {c_type(qw)} {nd_var} = q.{fname};")

            # Build ClockGate enable guard if DFF is behind ClockGate(s)
            cg_ens = clock_enables_for(conns.get("CLK", []))
            cg_conds: List[str] = []
            for te_b, e_b in cg_ens:
                te_e, _ = self._read_bits_expr(te_b, next_calc_lines, "cg_te")
                e_e, _ = self._read_bits_expr(e_b, next_calc_lines, "cg_e")
                cg_conds.append(f"(({te_e} != 0) || ({e_e} != 0))")
            cg_guard = " && ".join(cg_conds) if cg_conds else ""

            # Build DFF internal enable & sync/async reset logic
            en_cond = ""
            if "EN" in conns:
                en_e, _ = self._read_bits_expr(conns["EN"], next_calc_lines, f"en_{fname}")
                en_pol = parse_param_int(params.get("EN_POLARITY"), 1)
                en_cond = f"({en_e} != 0)" if en_pol else f"({en_e} == 0)"

            rst_cond = ""
            rst_val_expr = ""
            rst_over_en = True
            if ct in ("$sdff", "$sdffe", "$sdffce"):
                sr_e, _ = self._read_bits_expr(conns["SRST"], next_calc_lines, f"sr_{fname}")
                sr_pol = parse_param_int(params.get("SRST_POLARITY"), 1)
                rst_cond = f"({sr_e} != 0)" if sr_pol else f"({sr_e} == 0)"
                rv_bits = parse_param_bits(params.get("SRST_VALUE", "0"), qw)
                rst_val_expr, _ = self._read_bits_expr(["1" if b else "0" for b in rv_bits], next_calc_lines, f"rv_{fname}")
                rst_over_en = (ct != "$sdffce")
            elif ct in ("$adff", "$adffe"):
                ar_e, _ = self._read_bits_expr(conns["ARST"], next_calc_lines, f"ar_{fname}")
                ar_pol = parse_param_int(params.get("ARST_POLARITY"), 1)
                rst_cond = f"({ar_e} != 0)" if ar_pol else f"({ar_e} == 0)"
                rv_bits = parse_param_bits(params.get("ARST_VALUE", "0"), qw)
                rst_val_expr, _ = self._read_bits_expr(["1" if b else "0" for b in rv_bits], next_calc_lines, f"rv_{fname}")
                rst_over_en = True
            elif ct in ("$aldff", "$aldffe"):
                al_e, _ = self._read_bits_expr(conns["ALOAD"], next_calc_lines, f"al_{fname}")
                al_pol = parse_param_int(params.get("ALOAD_POLARITY"), 1)
                rst_cond = f"({al_e} != 0)" if al_pol else f"({al_e} == 0)"
                rst_val_expr, _ = self._read_bits_expr(conns["AD"], next_calc_lines, f"ad_{fname}")
                rst_over_en = True

            def _mux(cond: str, t_e: str, f_e: str) -> str:
                if qw <= 128:
                    return f"(({cond}) ? ({t_e}) : ({f_e}))"
                return f"rtlc::bv_mux(({cond}), {t_e}, {f_e})"

            if rst_cond and en_cond:
                if rst_over_en:
                    rhs = _mux(rst_cond, rst_val_expr, _mux(en_cond, d_expr, nd_var))
                else:
                    rhs = _mux(en_cond, _mux(rst_cond, rst_val_expr, d_expr), nd_var)
            elif rst_cond:
                rhs = _mux(rst_cond, rst_val_expr, d_expr)
            elif en_cond:
                rhs = _mux(en_cond, d_expr, nd_var)
            else:
                rhs = d_expr

            if cg_guard:
                rhs = _mux(cg_guard, rhs, nd_var)
            next_calc_lines.append(f"    {nd_var} = {rhs};")
            next_commit_lines.append(f"    q.{fname} = {nd_var};")

        # Memory write ports & synchronous read ports (single indexed SMT array store, NO full-array copies!)
        # Order: 1) compute non-transparent sync reads from old q.mem into local temps,
        #        2) apply writes directly to q.mem[idx],
        #        3) compute transparent sync reads from updated q.mem into local temps,
        #        4) commit sync-read registers.
        mem_pre_rd: List[str] = []
        mem_wr_lines: List[str] = []
        mem_post_rd: List[str] = []
        seen_mem_wr: Set[str] = set()
        for cname, cell, mname, width, eff_size, abits, rp in active_mem_meta:
            p = cell.get("parameters", {})
            conns = cell["connections"]
            wr_ports = parse_param_int(p.get("WR_PORTS"), 0)

            if cname not in seen_mem_wr:
                seen_mem_wr.add(cname)
                wr_en_all = conns.get("WR_EN", [])
                wr_addr_all = conns.get("WR_ADDR", [])
                wr_data_all = conns.get("WR_DATA", [])
                wr_clk_all = conns.get("WR_CLK", [])
                for wp in range(wr_ports):
                    waddr_e, _ = self._read_bits_expr(wr_addr_all[wp * abits : (wp + 1) * abits], next_calc_lines, f"{mname}_wa{wp}")
                    wdata_e, _ = self._read_bits_expr(wr_data_all[wp * width : (wp + 1) * width], next_calc_lines, f"{mname}_wd{wp}")
                    wen_e, _ = self._read_bits_expr(wr_en_all[wp * width : (wp + 1) * width], next_calc_lines, f"{mname}_we{wp}")
                    cg_ens = clock_enables_for([wr_clk_all[wp]] if wp < len(wr_clk_all) else [])
                    cg_guard = " && ".join(
                        f"(({self._read_bits_expr(te_b, next_calc_lines, 'mcg_te')[0]} != 0) || ({self._read_bits_expr(e_b, next_calc_lines, 'mcg_e')[0]} != 0))"
                        for te_b, e_b in cg_ens
                    )
                    idx_e = f"(({waddr_e}) % {eff_size}ull)" if self.sram_depth_cap > 0 else f"((({waddr_e}) < {eff_size}ull) ? ({waddr_e}) : 0ull)"
                    if self.clang_smt and not self.flat_state and not _use_static_mem(eff_size, width):
                        wa_v = self._fresh(f"{mname}_widx")
                        if width <= 128:
                            upd = (
                                f"if ({wen_e} != 0) {{ rtlc::u64 {wa_v} = {idx_e};\n"
                                f"#pragma clang loop unroll(full)\n"
                                f"      for (rtlc::u64 _k = 0; _k < {eff_size}ull; ++_k) "
                                f"if ({wa_v} == _k) q.{mname}[_k] = (q.{mname}[_k] & ~{wen_e}) | ({wdata_e} & {wen_e}); }}"
                            )
                        else:
                            upd = (
                                f"if ({wen_e}.reduce_or()) {{ rtlc::u64 {wa_v} = {idx_e};\n"
                                f"#pragma clang loop unroll(full)\n"
                                f"      for (rtlc::u64 _k = 0; _k < {eff_size}ull; ++_k) "
                                f"if ({wa_v} == _k) q.{mname}[_k] = rtlc::bv_or(rtlc::bv_and(q.{mname}[_k], rtlc::bv_not({wen_e})), rtlc::bv_and({wdata_e}, {wen_e})); }}"
                            )
                    elif width <= 128:
                        upd = f"if ({wen_e} != 0) q.{mname}[{idx_e}] = (q.{mname}[{idx_e}] & ~{wen_e}) | ({wdata_e} & {wen_e});"
                    else:
                        upd = f"if ({wen_e}.reduce_or()) q.{mname}[{idx_e}] = rtlc::bv_or(rtlc::bv_and(q.{mname}[{idx_e}], rtlc::bv_not({wen_e})), rtlc::bv_and({wdata_e}, {wen_e}));"
                    if cg_guard:
                        mem_wr_lines.append(f"    if ({cg_guard}) {{ {upd} }}")
                    else:
                        mem_wr_lines.append(f"    {upd}")

            if rp >= 0:
                rbits = conns["RD_DATA"][rp * width : (rp + 1) * width]
                rreg_full = self.bit_src[rbits[0]][0]
                rreg = rreg_full.split(".", 1)[1]
                raddr_e, _ = self._read_bits_expr(conns["RD_ADDR"][rp * abits : (rp + 1) * abits], next_calc_lines, f"{mname}_ra{rp}")
                ren_e, _ = self._read_bits_expr([conns["RD_EN"][rp]], next_calc_lines, f"{mname}_re{rp}")
                rd_clk_all = conns.get("RD_CLK", [])
                cg_ens = clock_enables_for([rd_clk_all[rp]] if rp < len(rd_clk_all) else [])
                cg_guard = " && ".join(
                    f"(({self._read_bits_expr(te_b, next_calc_lines, 'rcg_te')[0]} != 0) || ({self._read_bits_expr(e_b, next_calc_lines, 'rcg_e')[0]} != 0))"
                    for te_b, e_b in cg_ens
                )
                idx_e = f"(({raddr_e}) % {eff_size}ull)" if self.sram_depth_cap > 0 else f"((({raddr_e}) < {eff_size}ull) ? ({raddr_e}) : 0ull)"
                tmask = parse_param_bits(p.get("RD_TRANSPARENCY_MASK", "0"), max(1, wr_ports * (rp + 1)))
                use_post = any(tmask[rp * wr_ports + wp] for wp in range(wr_ports)) if wr_ports > 0 else False
                nd_r = self._fresh(f"nd_{rreg}")
                upd = f"{c_type(width)} {nd_r} = q.{rreg}; "
                rcond = f"({cg_guard}) && ({ren_e} != 0)" if cg_guard else f"{ren_e} != 0"
                if self.clang_smt and not self.flat_state and not _use_static_mem(eff_size, width):
                    ra_v = self._fresh(f"{mname}_ridx")
                    upd += (
                        f"if ({rcond}) {{ rtlc::u64 {ra_v} = {idx_e}; {c_type(width)} _rv{{}};\n"
                        f"#pragma clang loop unroll(full)\n"
                        f"      for (rtlc::u64 _k = 0; _k < {eff_size}ull; ++_k) if ({ra_v} == _k) _rv = q.{mname}[_k]; "
                        f"{nd_r} = _rv; }}"
                    )
                else:
                    upd += f"if ({rcond}) {nd_r} = q.{mname}[{idx_e}];"
                (mem_post_rd if use_post else mem_pre_rd).append(f"    {upd}")
                next_commit_lines.append(f"    q.{rreg} = {nd_r};")

        is_comb = (len(dff_cells) == 0 and len(mem_cells) == 0)
        # In --flat-state mode, every register/memory in State is a `static inline` global scalar/array.
        # ESBMC Symex treats each register as an O(1) SSA variable instead of an O(N^2) N-field struct (>1000x faster!).
        state_decls: List[str] = []
        if not is_comb and self.flat_state:
            _q_pat = re.compile(r"(?<![A-Za-z0-9_>])q\.")
            eval_lines = [_q_pat.sub("State::", ln) for ln in eval_lines]
            out_lines = [_q_pat.sub("State::", ln) for ln in out_lines]
            next_calc_lines = [_q_pat.sub("State::", ln) for ln in next_calc_lines]
            mem_pre_rd = [_q_pat.sub("State::", ln) for ln in mem_pre_rd]
            mem_wr_lines = [_q_pat.sub("State::", ln) for ln in mem_wr_lines]
            mem_post_rd = [_q_pat.sub("State::", ln) for ln in mem_post_rd]
            commit_block = [_q_pat.sub("State::", ln) for ln in next_commit_lines]
            seq_block = ["    if (do_seq) {", *next_calc_lines, *mem_pre_rd, *mem_wr_lines, *mem_post_rd, *commit_block, "    }"]
            ql_init = []
            clear_lines: List[str] = []
            for qf in q_fields:
                stripped = qf.lstrip()
                state_decls.append("    static inline " + stripped)
                m_arr = re.match(r"(\S+)\s+(\w+)\[(\d+)\]", stripped)
                if m_arr:
                    ty, nm, sz = m_arr.group(1), m_arr.group(2), m_arr.group(3)
                    clear_lines.append(f"      for (unsigned _i = 0; _i < {sz}; ++_i) {nm}[_i] = {ty}{{}};")
                else:
                    m_sc = re.match(r"(\S+)\s+(\w+)\{\};", stripped)
                    if m_sc:
                        clear_lines.append(f"      {m_sc.group(2)} = {m_sc.group(1)}{{}};")
            state_decls.append("    static inline void clear() {")
            state_decls.extend(clear_lines)
            state_decls.append("    }")
        elif not is_comb:
            _q_pat = re.compile(r"(?<![A-Za-z0-9_>])q\.")
            eval_lines = [_q_pat.sub("ql.", ln) for ln in eval_lines]
            out_lines = [_q_pat.sub("ql.", ln) for ln in out_lines]
            next_calc_lines = [_q_pat.sub("ql.", ln) for ln in next_calc_lines]
            mem_pre_rd = [_q_pat.sub("ql.", ln) for ln in mem_pre_rd]
            mem_wr_lines = [_q_pat.sub("ql.", ln) for ln in mem_wr_lines]
            mem_post_rd = [_q_pat.sub("ql.", ln) for ln in mem_post_rd]
            if len(mem_cells) == 0:
                # Aggregate commit avoids O(N^2) ESBMC with_expr chains on large State structs
                nd_map: Dict[str, str] = {}
                for ln in next_commit_lines:
                    m_c = re.match(r"^\s*q\.(\w+)\s*=\s*(\w+);$", ln)
                    if m_c:
                        nd_map[m_c.group(1)] = m_c.group(2)
                state_field_names = []
                for qf in q_fields:
                    m_f = re.search(r"\b(reg_\w+)\b", qf)
                    if m_f:
                        state_field_names.append(m_f.group(1))
                if len(state_field_names) == len(q_fields) and all(fn in nd_map for fn in state_field_names):
                    commit_block = [
                        "    this->q = State{",
                        *[f"      {nd_map[fn]}," for fn in state_field_names],
                        "    };",
                    ]
                else:
                    commit_block = [_q_pat.sub("ql.", ln) for ln in next_commit_lines] + ["    this->q = ql;"]
            else:
                commit_block = [_q_pat.sub("ql.", ln) for ln in next_commit_lines] + ["    this->q = ql;"]
            seq_block = ["    if (do_seq) {", *next_calc_lines, *mem_pre_rd, *mem_wr_lines, *mem_post_rd, *commit_block, "    }"]
            ql_init = ["    State ql = this->q;"]
            state_decls = q_fields
        else:
            seq_block = ["    (void)do_seq;"]
            ql_init = []
            state_decls = q_fields

        header = [
            f"// Auto-generated flat RTL reference model for {self.unit} (r2m/formal/rtl_to_c.py)",
            "#pragma once",
            '#include "rtl_bv.h"',
            f'#include "gen/{self.unit}_ports.h"',
            "",
            f"struct Rtl_{self.unit} {{",
            f"  static constexpr bool kIsComb = {'true' if is_comb else 'false'};",
            "  struct State {",
            *(state_decls if state_decls else ["    uint8_t _empty{};"]),
            "  };",
            "  State q{};",
            *(
                ["  struct ExtraOut {", *extra_out_decls, "  };", "  ExtraOut extra_out{};"]
                if extra_out_decls
                else []
            ),
            "",
            f"  void eval_and_step(const {self.unit}_In& in, {self.unit}_Out& out, bool do_seq) {{",
            *ql_init,
            *eval_lines,
            *out_lines,
            *seq_block,
            "  }",
            "};",
            "",
        ]
        return "\n".join(header)


def main() -> None:
    ap = argparse.ArgumentParser(description="Emit ESBMC-friendly flat C++ RTL model via Yosys JSON")
    ap.add_argument("--ws", required=True, help="VeriMod workspace directory (contains units_io.json, rtl_files.json, rtl/)")
    ap.add_argument("--unit", required=True, help="Unit name (key in units_io.json)")
    ap.add_argument("--out", required=True, help="Output directory for rtl_<unit>.h and yosys JSON/log")
    ap.add_argument("--yosys", default=os.environ.get("YOSYS", "yosys"), help="Yosys binary path")
    ap.add_argument("--sram-depth-cap", type=int, default=0, help="Cap $mem_v2 depth to N entries (0=exact)")
    ap.add_argument("--memory-map", action="store_true", help="Run Yosys memory_map (flatten memories to FFs)")
    ap.add_argument("--uf-modules", default="", help="Comma-separated submodule names to blackbox as uninterpreted functions")
    ap.add_argument("--uf-mul", action="store_true", help="Replace <=128b $mul cells with deterministic UF_umul64(a_lo, b_lo) + sign-ext cross terms")
    ap.add_argument("--flat-state", action="store_true", help="Emit State fields as static inline globals for O(1) ESBMC Symex (>1000x faster on large State)")
    ap.add_argument("--clang-smt", action="store_true", help="Emit Clang-SMT/SROA-friendly State (unrolled small $mem_v2 <=64, static inline large SRAMs >64)")
    ap.add_argument("--coi-targets", default="", help="Comma-separated 1-cycle COI slice targets: out:<glob>,reg:<glob> (dramatically shrinks giant RTL headers for ESBMC)")
    ap.add_argument("--out-file", default="", help="Optional custom output header path (default: <out>/rtl_<unit>.h)")
    ap.add_argument("--define", action="append", default=[], help="Extra -D macro(s) for read_slang")
    ap.add_argument("--unit-rtl-dir", default="", help="Optional elaborated unit_rtl/ dir containing unit_modules.json (for SV designs with unit_rtl=netlist such as RSD)")
    ap.add_argument("--reuse-json", action="store_true", help="Reuse existing <out>/<unit>.yosys.json if present")
    args = ap.parse_args()

    ws = Path(args.ws).resolve()
    out_dir = Path(args.out).resolve()
    out_dir.mkdir(parents=True, exist_ok=True)

    units_io = json.loads((ws / "units_io.json").read_text())
    rtl_files = json.loads((ws / "rtl_files.json").read_text())
    if args.unit not in units_io:
        sys.exit(f"Unit {args.unit!r} not found in {ws / 'units_io.json'}")

    uinfo = units_io[args.unit]
    top_mod = uinfo["type"] + ("__glue" if uinfo.get("kind") == "glue" else "")
    sv_files = rtl_files[args.unit]
    uf_mods = [m.strip() for m in args.uf_modules.split(",") if m.strip()]

    # Auto-detect pre-elaborated netlist unit RTL (e.g. RSD unit_rtl/unit_modules.json + Yosys __glue.sv)
    pre_elab_sv: Optional[Path] = None
    unit_rtl_dir: Optional[Path] = None
    for cand in ([Path(args.unit_rtl_dir).resolve()] if args.unit_rtl_dir else []) + [ws / "unit_rtl", ws.parent / "unit_rtl"]:
        if (cand / "unit_modules.json").exists():
            unit_rtl_dir = cand
            break
    if unit_rtl_dir is not None:
        if uinfo.get("kind") == "glue":
            f0 = ws / "rtl" / sv_files[0]
            if f0.exists() and f0.name.endswith("__glue.sv"):
                pre_elab_sv = f0
                top_mod = f0.stem
        else:
            umod_map = json.loads((unit_rtl_dir / "unit_modules.json").read_text())
            insts = uinfo.get("instances") or []
            if insts and insts[0] in umod_map:
                mname = umod_map[insts[0]]
                cand_sv = unit_rtl_dir / f"{mname}.sv"
                if cand_sv.exists():
                    pre_elab_sv = cand_sv
                    top_mod = mname

    json_path = out_dir / f"{args.unit}.yosys.json"
    log_path = out_dir / f"{args.unit}.yosys.log"
    if not (args.reuse_json and json_path.exists()):
        run_yosys_json(
            ws=ws,
            unit=args.unit,
            top_mod=top_mod,
            sv_files=sv_files,
            out_json=json_path,
            out_log=log_path,
            uf_modules=uf_mods,
            memory_map=args.memory_map,
            yosys_bin=args.yosys,
            defines=args.define,
            pre_elab_sv=pre_elab_sv,
        )

    net = json.loads(json_path.read_text())
    mods = net.get("modules", {})
    if top_mod not in mods:
        # Fallback: pick module with attribute top==1
        tops = [m for m, d in mods.items() if parse_param_int(d.get("attributes", {}).get("top"), 0) == 1]
        if not tops:
            sys.exit(f"Top module {top_mod!r} not found in {json_path}")
        top_mod = tops[0]

    coi_targets = [t.strip() for t in args.coi_targets.split(",") if t.strip()]
    emitter = NetlistEmitter(
        unit=args.unit,
        mod=mods[top_mod],
        unit_io=uinfo,
        sram_depth_cap=args.sram_depth_cap,
        uf_modules=set(uf_mods),
        uf_mul=args.uf_mul,
        flat_state=args.flat_state,
        clang_smt=args.clang_smt,
        coi_targets=coi_targets,
    )
    code = emitter.emit()
    hdr_path = Path(args.out_file).resolve() if args.out_file else (out_dir / f"rtl_{args.unit}.h")
    hdr_path.write_text(code)
    print(f"rtl_to_c: wrote {hdr_path} ({len(code.splitlines())} lines)")


if __name__ == "__main__":
    main()
