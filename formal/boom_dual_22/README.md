# SonicBOOM v3 — 22/22 Single-Switch Dual-Mode Reference Showcase

This directory archives the complete **single-source, compile-time single-switch** dual-mode SonicBOOM v3 (`BoomTile`) implementation: all **22/22 unit models** contain **zero `#if`/`#ifdef` directives** and switch between high-speed simulation and formal verification solely via `-DLLMCPP_FORMAL_MODE -DLLMCPP_DEPS_PROBE`.

## Headline Results

| Metric | Result | Notes |
|---|---|---|
| **Source Unification** | **22/22 units, 0 `#if`/`#ifdef`** | All mode-specific lowering lives in [`../dual/llmcpp_dual.h`](../dual/llmcpp_dual.h) and [`../dual/llmcpp_arith_dual.h`](../dual/llmcpp_arith_dual.h) |
| **Fast Mode — Unit Gate** | **22/22 units (`111/111` traces, 0 fail)** | Cycle-exact vs Verilator RTL traces (`check.sh`) |
| **Fast Mode — Full-Chip Gate** | **136/136 tests, 100% exact cycles** | Exact RTL completion cycle match across riscv-tests + CoreMark + Embench ([`results/chip_cycles_136.txt`](results/chip_cycles_136.txt)) |
| **Fast Mode — Simulation Speed** | **7.09× Verilator (`97.8%` of `orig_darr`)** | 25-benchmark suite, same non-PGO `-O3 -march=native` (best of 3), `384 KB` composed binary |
| **Formal Mode — Full-Chip SEC** | **22/22 units, 507/507 slices PASS** | ESBMC 8.8.0 + Bitwuzla 0.9.0 on `eda-06/07/09/10`, `36,314` remaining VCCs, zero SRAM depth cap ([`results/FINAL_SUMMARY.txt`](results/FINAL_SUMMARY.txt)) |
| **Independent Audit** | **Codex adversarial review + fixes** | Caught C1 (`BranchPredictor` TAGE `taken` broadcast) & hardening items H1–H5 / M1–M6 ([`results/codex_audit_report.md`](results/codex_audit_report.md)) |

## Directory Layout

- `models/` — All 22 single-file `.h` models (`models.txt`) + `fp_rec_inline.h`.
- `maps/` — Dual-mode 1-Cycle Inductive SEC state maps (`map_<Unit>.inc`, 19 stateful units; 3 combinational/bounded units need no map), including tightened 24 TAGE `update.taken` assertions and full slice loop bounds.
- `results/` — Verified `FINAL_SUMMARY.txt`, `chip_cycles_136.txt`, `inplace_plan.txt`, and `codex_audit_report.md`.

## Quick Reproduction

Always load the pinned toolchain first:
```bash
source /home/houruyao/LLM-RTL2Model/env.sh
```

### 1. Stage a Clean Dual-Mode Workspace (Without Touching `r2m/exp/` or `runs/`)
```bash
ROOT=/tmp/repro_boom_dual
WS="$ROOT/ws"
mkdir -p "$WS"
ln -s /home/houruyao/LLM-RTL2Model/build/boom/dump "$ROOT/dump"
# Copy the prepared BOOM workspace scaffolding (gen/*_io.h, gen/*_dc.h, fp_soft.ldflags, check.sh):
cp -a /home/houruyao/LLM-RTL2Model/runs/boom_gpt_v1/ws/* "$WS/"
chmod -R u+w "$WS"
# Overlay the current llmcpp3_rt.h + dual-mode runtime + 22 single-switch models:
cp /home/houruyao/LLM-RTL2Model/r2m/frame/llmcpp3_rt.h "$WS/"
cp /home/houruyao/LLM-RTL2Model/r2m/formal/dual/chisel_util.h "$WS/"
cp /home/houruyao/LLM-RTL2Model/r2m/formal/dual/llmcpp_dual.h "$WS/"
cp /home/houruyao/LLM-RTL2Model/r2m/formal/dual/llmcpp_arith_dual.h "$WS/"
cp /home/houruyao/LLM-RTL2Model/r2m/formal/boom_dual_22/models/*.h "$WS/"
cp /home/houruyao/LLM-RTL2Model/r2m/formal/boom_dual_22/models/models.txt "$WS/"
```

### 2. Fast Mode (Switch OFF): Unit Check + In-Place Plan + Composed Chip Binary
```bash
# Unit-level Verilator trace check on all 22 units:
bash "$WS/check.sh"

# In-place update plan recognizing Sram/SmallTab/DArr:
python3 /home/houruyao/LLM-RTL2Model/r2m/formal/dual/rtl_inplace_dual.py \
  "$WS" "$WS/inplace.json"
```

### 3. Formal Mode (Switch ON): Single-Switch ESBMC Verification
Pass `-DLLMCPP_FORMAL_MODE -DLLMCPP_DEPS_PROBE -DLLMCPP_FORMAL_ESBMC` when compiling a unit's miter against the **exact same** `$WS/<Unit>.h` headers and `maps/map_<Unit>.inc` (with `--flat-state` RTL lowering from `r2m/formal/rtl_to_c.py`).
