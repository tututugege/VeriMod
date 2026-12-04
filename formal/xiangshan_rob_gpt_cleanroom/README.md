# XiangShan (`kunminghu-v2`) `Rob` — Clean-Room GPT-Plus Formal-Ready Dual-Mode Pilot

This directory archives a **clean-room, single-shot LLM generation pilot** testing whether the XiangShan-scale Dual-Mode architecture rules ([`../dual/DUAL_MODE_PROMPT.md`](../dual/DUAL_MODE_PROMPT.md) §2.5) enable **Codex (GPT via ChatGPT Plus)** to synthesize a **7,410-FF XiangShan `Rob`** (`127,391`-line `Rob.sv`) directly from RTL/Scala into a zero-`#ifdef`, formal-solvable dual-mode C++ model (`Rob.h`) without reading prior solutions or Verilator trace contents.

## Headline Results

| Metric | Result | Notes |
|---|---|---|
| **Clean-Room Isolation** | **Verified (no prior-solution or trace reads)** | Sandboxed workspace with blank 401-line `Rob.h` skeleton + `Rob`'s 13 SV files + Scala source. Audit of all 88 executed commands confirms `0` accesses to `runs/xs_rob_codex_v2/` or `r2m/formal/xiangshan_rob_full/` and `0` reads of trace contents (`ls dump \| wc -l` enumerated the directory count only); Codex built its own 50,000-cycle Verilator harness inside `scratch/` (~16 min wall time) |
| **Static Formal-Ready Audit** | **0 `#if`/`#ifdef`, 0 `DArr<` (code), 0 `__builtin_*`, 0 `% 160`/`% 320`/`/ 160`** | 2,369 lines ([`Rob.h`](Rob.h)); autonomously structured `EntryBank<0..7>` / `VtBank<0..3>` multiple inheritance, `{flag << 8 \| val}` 9-bit RTL pointer encoding, per-bank 20-bit bitplanes, `Sram`/`SmallTab` split, and 21 `next*` helper definitions (incl. bank wrappers); `rtl_skel3` / `lint3` / `viewcheck3` all `0 failing`; `clang++ -DLLMCPP_FORMAL_MODE` compiles cleanly |
| **Official 316-Trace Verilator Replay** | **1,064,152 / 1,064,152 cycles (`t ≥ 1`) exact; 1,042,980 / 1,042,980 post-reset (`t ≥ 68`) exact** | Independently compiled and replayed by Codex across all 316 traces (`1,064,468` total cycles). Every trace matches 100% for all `t ≥ 1` (`reset` rises at `t = 6`, deasserts at `t = 68`). The only 9 mismatches occur at `t = 0` because GPT defaulted `allow{true}`/`allowDispatch{true}` and `deqPtrVec_1..7 = 1..7` instead of matching Verilator's `--x-initial fast` all-zero `t = 0` state (this finding was then folded into `DUAL_MODE_PROMPT.md` §2.5 rule 5) |
| **Zero-Edit ESBMC 8.8 + Bitwuzla Probes** | **3 / 3 full-symbolic single-step COI probes PASS (21.5–25.3s each)** | Tested directly against untouched [`Rob.h`](Rob.h) vs Yosys-lowered `Rob.sv` with **all 729 symbolic inputs** (unconstrained `reset ∈ {0, 1}`, 51 `*_robIdx_value < 160`) and **`--unwind 35` unwinding assertions enabled**, independently re-verified by Codex (`92/92`, `268/268`, `65/65` COI regs synced):<br>• `valid_b0` (20-bit valid mask, bank 0): **PASS** (`rc=0`, `21.46s`, `165` rem VCC; `321` rem VCC with default safety checks enabled, [`results/esbmc_valid_b0.log`](results/esbmc_valid_b0.log))<br>• `rab_b0` (`Sram<Rename, 32, 1>`, 256 FFs): **PASS** (`rc=0`, `23.00s`, `412` rem VCC; `568` rem VCC with default safety checks enabled, [`results/esbmc_rab_b0.log`](results/esbmc_rab_b0.log))<br>• `hot_b0_c0` (27 writebacks + 10 exc WBs + 5-bit `fflags` planes + `stdWritebacked` idle promotion): **PASS** (`rc=0`, `25.26s`, `185` rem VCC; `421` rem VCC with default safety checks enabled, [`results/esbmc_hot_b0_c0.log`](results/esbmc_hot_b0_c0.log)) |
| **Fast Mode Isolated Speed** | `1,251.7–1,254.3 ns/cycle` (isolated, pre-`rtl_inplace_dual.py`) | Measured via `speed.sh Rob` (best of 5, independently confirmed by Codex) |

## Key Takeaway & Scope Disclosure

1. **Modeling-Layer Formal Solvability Validated**: Using the XiangShan-scale structural rules in [`DUAL_MODE_PROMPT.md`](../dual/DUAL_MODE_PROMPT.md) §2.5 (rules 1–4; rule 5 was added afterwards based on the `t = 0` replay finding), GPT autonomously generated a banked, divider-free, COI-modular `Rob.h` whose three representative single-step COI state-transition probes (`valid_b0`, `rab_b0`, `hot_b0_c0`) pass ESBMC 8.8 + Bitwuzla in **21.5–25.3s** with zero edits — independently getting subtle RTL logic such as `stdWritebacked` idle promotion (`valid && needFlush`) right on the first try.
2. **Scope Disclosure**: Unlike [`../xiangshan_rob_full/`](../xiangshan_rob_full/) (which is a complete 117/117-slice, 7,410/7,410-FF, 303/303-output cold-start inductive proof signed off by Codex), this pilot verifies **3 representative single-step COI probes** plus full 316-trace replay (`t ≥ 1`) to validate zero-shot formal-ready code synthesis.

## Reproducibility (Commands & SHA-256)

1. **Lower the 3 COI RTL headers** (with `DelayReg.sv`, `DummyDPICWrapper_InstrCommit.sv`, `DummyDPICWrapper_TrapEvent.sv`, `DiffExtInstrCommit.v`, `DiffExtTrapEvent.v` in `ws/rtl/` and `ws/rtl_files.json`):
   ```bash
   source /home/houruyao/LLM-RTL2Model/env.sh
   python3 r2m/formal/rtl_to_c.py --ws "$WS" --unit Rob --out "$OUT" --flat-state \
     --coi-targets "$(python3 -c 'print(",".join(f"reg:reg_robEntries_{8*r}_valid" for r in range(20)))')" \
     --out-file "$OUT/rtl_Rob_valid_b0.h"
   python3 r2m/formal/rtl_to_c.py --ws "$WS" --unit Rob --out "$OUT" --reuse-json --flat-state \
     --coi-targets "$(python3 -c 'print(",".join(f"reg:reg_rab_renameBuffer_{8*r}_info_{f}" for r in range(32) for f in ["ldest","pdest","rfWen","fpWen","vecWen","v0Wen","vlWen","isMove"]))')" \
     --out-file "$OUT/rtl_Rob_rab_b0.h"
   python3 r2m/formal/rtl_to_c.py --ws "$WS" --unit Rob --out "$OUT" --reuse-json --flat-state \
     --coi-targets "$(python3 -c 'print(",".join(f"reg:reg_robEntries_{8*r}_{f}" for r in range(5) for f in ["uopNum","realDestSize","traceBlockInPipe_itype","stdWritebacked","needFlush","mmio","vxsat","fflags"]))')" \
     --out-file "$OUT/rtl_Rob_hot_b0_c0.h"
   ```
2. **Run ESBMC 8.8.0 + Bitwuzla** (archived logs use `--no-pointer-check --no-bounds-check --no-div-by-zero-check --no-align-check --unwind 35` with unwinding assertions enabled; all 3 also pass with all default safety checks enabled):
   ```bash
   for nm in valid_b0 rab_b0 hot_b0_c0; do
     esbmc --std c++20 -DLLMCPP_FORMAL_MODE -DLLMCPP_FORMAL_ESBMC -I "$OUT" \
       --bitwuzla --no-pointer-check --no-bounds-check --no-div-by-zero-check --no-align-check \
       --unwind 35 "$OUT/miter_${nm}.cpp"
   done
   ```
3. **Artifact hashes**: see [`results/manifest.sha256`](results/manifest.sha256).

## Directory Layout

- [`Rob.h`](Rob.h) — Untouched clean-room GPT-generated dual-mode `Rob.h` (2,369 lines).
- [`results/task_addendum.txt`](results/task_addendum.txt) — Exact 6-rule dual-mode prompt addendum used in the clean-room run.
- [`results/codex_generation_summary.md`](results/codex_generation_summary.md) — Codex's completion report from the clean-room sandbox.
- [`results/codex_audit_report.md`](results/codex_audit_report.md) — Independent Codex audit report verifying static rules, 316-trace replay, and re-running all 3 ESBMC probes.
- [`results/probe_miters/`](results/probe_miters/) — Real RTL-to-C miters (`miter_valid_b0.cpp`, `miter_rab_b0.cpp`, `miter_hot_b0_c0.cpp`, `probe_common.h`).
- [`results/esbmc_*.log`](results/) — Raw ESBMC 8.8.0 + Bitwuzla 0.9.0 logs (`rc=0`, `VERIFICATION SUCCESSFUL`, `--unwind 35` unwinding assertions enabled).
- [`results/manifest.sha256`](results/manifest.sha256) — SHA-256 hashes of `Rob.h`, probe miters, and ESBMC logs.
