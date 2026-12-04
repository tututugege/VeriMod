# VeriMod Formal Equivalence Framework (`r2m/formal/`)

Cycle-exact, bit-exact formal equivalence checking between VeriMod's generated C++ unit models (`<Unit>.h`) and their SystemVerilog RTL (`ws/rtl/*.sv`), powered by **Yosys (`yosys-slang`) + Clang/LLVM (`clang_smt/ll2smt.py`) + Bitwuzla 0.11.1** by default (`--backend clang-smt`, with `--backend esbmc` retained as legacy fallback) and designed for multi-core EDA servers.

## Architecture

```
ws/rtl/*.sv ──(Yosys read_slang + ClockGate sync blackbox + flatten)──► rtl_<Unit>.h  (stack-local C++, unrolled small $mem_v2, QF_ABV large SRAM)
                                                                              │
ws/<Unit>.h ──(#define LLMCPP_DEPS_PROBE + LLMCPP_CLANG_SMT)──────────────────┼──► miter_<Unit>[_gXX].cpp
ws/gen/<Unit>_dc.h (FIRRTL DontCare) + M::care ───────────────────────────────┘          │
                                                           clang++ -O2 (-S -emit-llvm) ──► ll2smt.py ──► Bitwuzla 0.11.1 (+ vacuity check)
                                                           (or --backend esbmc fallback) │
                                                                  summary.json / summary.md / cex/<job>_cex.txt
```

### Files & Subdirectories
- `clang_smt/ll2smt.py` — **Default Clang/LLVM IR → SMT-LIB2 translator & Bitwuzla driver**: strict acyclic CFG check (zero silent under-unwinding), byte-accurate affine-strided stack-local `alloca` engine (handles padded structs, dynamic local arrays, `phi ptr` + `memcpy`/`memset` in pure `QF_BV`), per-call independent `nondet_*` constants, native SMT `QF_UFBV` uninterpreted functions (`UF_*`), native `QF_ABV` large SRAM arrays (`llmcpp::Sram<T, N>`, including struct elements & const struct/byte LUTs), path-conditioned `assume`/`assert`, automatic vacuity check, arbitrary `iN` bitwidths, adversarial `undef`/`poison` audit, and failing-assertion CEX reporting.
- `clang_smt/replay_cex.py` — **Native CEX waveform replayer & LLM repair-prompt generator**: parses Bitwuzla `nd_nondet_*` assignments from `cex/<job>_cex.txt`, compiles `miter_<Unit>.cpp` with `-DFORMAL_CEX_TRACE`, executes the concrete counterexample natively, confirms real vs spurious mismatch, and emits both a concise per-cycle `cex/<job>_cex_report.txt` (`diff_cycle`-style non-zero inputs + `ref`/`model`/`xor` diffs) and a drop-in LLM repair prompt `cex/<job>_fix_prompt.txt`. Invoked automatically by `run_formal.py` on every `COUNTEREXAMPLE`.
- `clang_smt/test_ll2smt.py` — 6-suite bidirectional differential & soundness self-test (Suites A–F: 4,128 native x86-64 differential checks across scalar ops/casts/18 intrinsics, CFG/switch, `QF_ABV` 512-entry `Sram`, negative soundness checks, and stack-local `alloca`/struct/dynamic-array/`Sram<StructT>`/const LUT checks).
- `METHODOLOGY.md` — Reference guide covering formal verification methodology, 5 anti-false-PASS audit rules, and XiangShan rollout.
- `dual/` — Optional `--uf-mul` arithmetic header (`llmcpp_arith_dual.h`), static map auditor (`audit_map.py`), and legacy ESBMC compatibility (`llmcpp_dual.h` with `SmallTab`/`XorFold`, `verify_dual_templates.cpp`, `DUAL_MODE_PROMPT.md`; `chisel_util.h` and `rtl_inplace_dual.py` are forwarding shims to `frame/` and `tools/`). **New models do not need `llmcpp_dual.h`**: `llmcpp::DArr`, `llmcpp::Sram`, and `LLMCPP_FOR_EACH_BIT` are provided directly by `frame/llmcpp_darr.h` (included via `llmcpp3_rt.h`).
- `boom_dual_22/` — Complete **22/22 SonicBOOM v3 Single-Switch Dual-Mode Reference Showcase** (0 `#if`/`#ifdef` across all 22 unit models, `136/136` exact chip cycles, `7.09×` Verilator = `97.8%` of `orig_darr`, `22/22` units / `507/507` ESBMC slices PASS, plus Codex adversarial audit report).
- `xiangshan_rob_full/` — Complete **XiangShan (`kunminghu-v2`) Full `Rob` Single-Switch Dual-Mode Formal Proof Showcase** (127,391-line `Rob.sv`, 7,410 FFs / 18,139 bits, 303 outputs / 990 bits, 0 `#if`/`#ifdef`, 316/316 Verilator traces = 1,064,468 cycles, **117/117** ESBMC slices PASS covering 100% cold-start Cycle-0 base case + 100% unconstrained-reset inductive step + 1:1 `Rob::Q` state domain across 6,029 leaf fields, signed off by 5 rounds of Codex adversarial audits).
- `xiangshan_rob_gpt_cleanroom/` — **Clean-Room GPT-Plus Single-Shot Pilot on XiangShan `Rob`** validating `DUAL_MODE_PROMPT.md` §2.5 (no reads of prior solutions or trace contents, 1,064,152/1,064,152 cycles exact for `t ≥ 1` & 1,042,980/1,042,980 post-reset `t ≥ 68` across 316 traces, 0 `#if`/`DArr`/`__builtin`/`% 160`, 3/3 zero-edit full-symbolic ESBMC+Bitwuzla COI probes `valid_b0`/`rab_b0`/`hot_b0_c0` PASS in 21.5–25.3s each, independently re-verified by Codex).
- `rtl_bv.h` — Lightweight ESBMC/Bitwuzla bitvector runtime (`u64` / `u128` / `BV<W>`).
- `rtl_to_c.py` — Runs Yosys (`read_slang -DSYNTHESIS` or pre-elaborated `unit_rtl/` via `read_verilog -sv`), maps read-only ROMs (`memory_map -rom-only`) and preserves `$mem_v2` `INIT` values, converts `ClockGate` into exact synchronous clock enables (no latches), lowers `$dff`/`$dffe`/`$sdff*`/`$adff*` and `$mem_v2` (native `QF_ABV` arrays for large SRAMs and multi-bank LVT clusters, optional `--sram-depth-cap`), supports `--flat-state`, exact 1-cycle backward COI pruning (`--coi-targets`, `--out-file`), and `ExtraOut` for top-level Yosys pass-through outputs absent from `units_io.json`.
- `gen_miter.py` — Generates `miter_<Unit>.cpp` (or parallel COI output-port slices `miter_<Unit>_g00.cpp`, ...) with exact port width checks, `gen/<Unit>_dc.h` care masks, `M::care`, multi-interface reset detection, DFT `aux_clk`/`aux_ckbp` tie-offs, optional state-aware `assumes/<Unit>.inc`, and zero-overhead `#ifdef FORMAL_CEX_TRACE` native CEX replay hooks.
- `classify_units.py` — Instantiation-aware static analyzer that classifies all units into tiers (`T1_COMPLETE`, `T2_SMALL_FSM`, `T3_SRAM_ABSTRACT`, `T4_ARITH`, `T5_T6_SIM_ONLY`) with recommended BMC depth `K`, COI slice size, and SRAM depth cap.
- `run_formal.py` — Parallel EDA-server orchestrator with `--jobs`, `--timeout`, `--mem-limit-gb`, `--solver`, `--mode bmc|k-induction|induct1`, `--prep-only`, `--resume`, automatic `ws_formal/` ESBMC-safe staging, and counterexample extraction.
- `assumes/` — Optional per-unit `<Unit>.inc` `__ESBMC_assume(...)` protocol constraints.
- `maps/` — Optional per-unit `<Unit>_map.inc` state bijections (`formal_nondet_state`, `formal_map_to_rtl`, `formal_check_state_slice`) for unbounded 1-Cycle Inductive SEC (`--mode induct1`), e.g. `ITLB_map.inc`, `NBDTLB_map.inc`.

## EDA Server Usage

Always load the pinned toolchain first:
```bash
source /home/houruyao/LLM-RTL2Model/env.sh
```

### 1. Inspect Unit Classification (Fast, No Solver)
```bash
python3 r2m/formal/classify_units.py \
  --ws build/xiangshan/ws \
  --out /tmp/xs_formal_manifest.json
```

### 2. Dry-Run Code Generation Only (`--prep-only`, or `--prep-only --smt-only` for EDA Fanout)
```bash
# Generate RTL-C + miters + .smt2 files on iprc-jump (ready for zero-dependency bitwuzla fanout on eda-04..10):
python3 r2m/formal/run_formal.py \
  --ws <RUN_WS> \
  --out <FORMAL_OUT> \
  --tier T1_COMPLETE,T2_SMALL_FSM \
  --jobs 16 --prep-only --smt-only
```

### 3. Multi-Core Formal Run (Default `--backend clang-smt`, Bitwuzla 0.11.1)
```bash
python3 r2m/formal/run_formal.py \
  --ws <RUN_WS> \
  --out <FORMAL_OUT> \
  --tier T1_COMPLETE,T2_SMALL_FSM \
  --mode bmc \
  --reset-cycles 2 \
  --jobs 16 \
  --timeout 600
# Pass --backend esbmc to invoke the legacy ESBMC 8.8.0 frontend (e.g. for --mode k-induction or cross-checking).
```

### 4. Targeted Units / COI Slicing / Unbounded k-Induction
```bash
# Large combinational decoder sliced into 8-output parallel ESBMC jobs:
python3 r2m/formal/run_formal.py \
  --ws <RUN_WS> --out <FORMAL_OUT>_dec \
  --units DecodeStage_glue,DecodeUnitComp \
  --depth 3 --coi-group-size 8 --jobs 32 --timeout 1800

# Small FSM unbounded proof attempt via parallel k-induction:
python3 r2m/formal/run_formal.py \
  --ws <RUN_WS> --out <FORMAL_OUT>_kind \
  --units HPTW,StoreMisalignBuffer,AtomicsUnit \
  --mode k-induction --depth 20 --jobs 8 --timeout 3600

# Tier 3 SRAM-wrapper units with SRAM depth abstracted to 8 entries:
python3 r2m/formal/run_formal.py \
  --ws <RUN_WS> --out <FORMAL_OUT>_sram \
  --tier T3_SRAM_ABSTRACT --sram-depth-cap 8 --depth 6 --jobs 16

# Unbounded 1-Cycle Inductive SEC (automatically fans out 0 .. kFormalStateSlices+1 in parallel under default clang-smt):
python3 r2m/formal/run_formal.py \
  --ws <RUN_WS> --out <FORMAL_OUT>_induct \
  --units PTW,IssueUnitCollapsing_1,Rob --mode induct1 --reset-cycles 1 --coi-group-size 0 --sram-depth-cap 0 \
  --maps-dir r2m/formal/boom_dual_22/maps --jobs 8
# Pass --monolithic to verify an entire unit in one unsliced SMT query (e.g. IssueUnitCollapsing_1, Rob, ALUExeUnit_1).
# Pass --prep-only --smt-only to emit smt/*.smt2 locally for zero-dependency bitwuzla fanout on eda-04..10.

# Resume an interrupted run (skips already VERIFIED jobs):
python3 r2m/formal/run_formal.py \
  --ws <RUN_WS> --out <FORMAL_OUT> \
  --tier T1_COMPLETE,T2_SMALL_FSM --jobs 16 --resume
```

### Notes
- **Outputs**: `<FORMAL_OUT>/summary.md`, `<FORMAL_OUT>/summary.json`, `<FORMAL_OUT>/smt/*.{ll,smt2,vac.smt2}`, `<FORMAL_OUT>/logs/*.clang_smt.log`, and on counterexamples: `<FORMAL_OUT>/cex/*_cex.txt` (raw Bitwuzla model), `<FORMAL_OUT>/cex/*_cex_report.txt` (natively replayed per-cycle waveform + exact `ref`/`model`/`xor` diffs), and `<FORMAL_OUT>/cex/*_fix_prompt.txt` (drop-in LLM repair prompt).
- **Default Backend (`--backend clang-smt`) Architecture & Soundness Guards**:
  - Compiles miters with `clang++ -std=c++20 -O2 -S -emit-llvm -fno-vectorize -fno-slp-vectorize -fno-strict-aliasing -fwrapv -ftrivial-auto-var-init=zero -mllvm -inline-threshold=1000000 -mllvm -unroll-threshold=1000000 -mllvm -simplifycfg-sink-common=false -mllvm -phi-node-folding-threshold=0`.
  - **Zero ESBMC boilerplate**: skips `stage_formal_ws` regex rewrites (`constexpr→enum`, `.at→.v`, `for_each_set_at`), eliminates `SmallTab` `StaticSlot`/`StaticTree` globals, eliminates `--flat-state` RTL globals, and eliminates manual `g_uf_*` Ackermannization caches.
  - **Native SMT-LIB2 lowering (`clang_smt/ll2smt.py`)**:
    - Rejects any CFG cycle (zero silent under-unwinding);
    - Allocates an independent SMT constant per `nondet_*` call (immune to `__COUNTER__` aliasing);
    - Lowers `UF_*` (including 128-bit `{i64, i64}` ABI returns) directly to `QF_UFBV` `(declare-fun ...)`;
    - Lowers large SRAMs (`Sram::v[N]` & `rtl_to_c.py --clang-smt` `$mem_v2 > 64`) directly to `QF_ABV` SMT Arrays while unrolling small `$mem_v2 <= 64` and `BV<W>` operations for 100% SROA scalarization;
    - Runs an automatic vacuity check (`.vac.smt2` must be `sat`) and reports `undef`/`poison` counts on every job.
  - **Measured Head-to-Head Results (Default `clang-smt` + Bitwuzla 0.11.1 vs ESBMC 8.8.0)**:
    - `IssueUnitCollapsing_1` (`slice=1` outputs): **1.60 s / 51 MiB** vs ESBMC 28.6 s / 1,080 MiB (**18× faster, 21× less RAM**); monolithic 1,125 asserts in **19.9 s / 192 MiB**;
    - `BOOM Rob` (`slice=1` outputs): **4.80 s / 65 MiB** vs ESBMC >203 s (**>40× faster**); full monolithic 3,833 asserts (1,683 FFs) in **22.9 s / 233 MiB**;
    - `BOOM PTW` (512-entry exact L2 SRAM + `BV<512>`): **8/8 slices PASS in 2.7 s wall clock** (19.7–261 MiB, `QF_ABV`, zero depth cap);
    - `BOOM ALUExeUnit_1` (monolithic, native `QF_UFBV` 7 UFs + `u128`): **8.5 s / 110 MiB** (600 asserts).
- **Tier 1 (Complete Proof)**: For combinational units and acyclic feed-forward pipelines of depth `D`, BMC with `--depth >= D+1` after `--reset-cycles 2` is a **sound and complete** proof across all input sequences.
- **Tier 4 (FP/Vector/Arith)**: Use `fp_soft.h` / `vec_soft.h` + standalone unit Verilator differential testing instead of bit-blasting multipliers/FMA/dividers in SAT/SMT (or blackbox arithmetic submodules via `--uf-modules` / `--uf-mul` to formally verify surrounding control/routing via native `QF_UFBV`).
- **Legacy ESBMC 8.8.0 Fallback (`--backend esbmc`)**: Retained for `--mode k-induction`, full memory-safety self-checks (`dual/verify_dual_templates.cpp`), and reproducing archived ESBMC proofs (`boom_dual_22/`, `xiangshan_rob_full/`). Automatically enables `stage_formal_ws` AST/regex safeguards, `--flat-state`, and `StaticSlot` `SmallTab` lowering.

## RSD Full-Chip Formal Baseline (`58/59` Units / `140` Slices Proven, Default `clang-smt`)

All 58 non-`MulDivUnit` units of the hand-written SystemVerilog RSD RV32IM+FP+Zicfilp superscalar core have been formally verified against elaborated `unit_rtl` SV using the default **Clang-SMT + Bitwuzla 0.11.1** backend (`reset=2`, vacuity-checked, `undef=0`, single-codebase `0 #ifdef` models archived in [`r2m/exp/rsd_codex_v3_formal58/`](../exp/rsd_codex_v3_formal58/formal_summary.md)):
- **Fast Simulation**: `59/59` unit checks (`0 failing`), **`33/33` exact RTL cycles** (`24/24 gate` + `9/9 bench`, >22.8M cycles), **`3.68×` geomean speedup** vs Verilator `VMain_Zynq_Wrapper` (`VERIMOD_PGO=0`).
- **Formal Coverage (`58/59` VERIFIED, `140` slices)**: `53/58` units verified with **zero protocol assumptions** (`K=4`); `5/58` multi-port XOR-LVT RAM units (`ActiveList`, `DestinationRAM`, `IssueQueue`, `RegisterFile`, `WakeupLogic`) verified under minimal `RAM.sv:536` distinct-write-address assumptions (`assumes/*.inc`); `MulDivUnit` is `T4_ARITH` (32×32 Booth multiplier/divider, verified via 24/24 unit traces & 33/33 full-chip gate).
- **Real Hardware Bugs Caught (Missed by 24/24 Unit Traces & 33/33 Full-Chip Benchmarks)**:
  1. `CSR_Unit`: omitted `MHPMCOUNTER3..6` (`0xb03..0xb06`) reads of `perfCounter_perfCounter` → fixed & `VERIFIED` (`12.2 s`, `K=4`).
  2. `ReplayQueue`: unconditionally zeroed `elp`/`nextELP` on push despite `RSD_ENABLE_ZICFILP` being enabled → fixed & `VERIFIED` (`15/15` slices, `K=4`, 0 assumes).

## SonicBOOM v3 Full-Chip Formal Baseline (`22/22` Units Proven, $t = 0 \to \infty$)

All 22 units of SonicBOOM v3 have been formally verified against SystemVerilog RTL (zero SRAM depth cap, unwinding assertions enabled, every slice audited non-vacuous with `>0` VCCs), **both** on the original workspace (`runs/boom_gpt_v1/ws/`) **and** in the unified **Single-Switch Dual-Mode** showcase (`r2m/formal/boom_dual_22/`):
- **Single-Switch Dual-Mode Showcase (`r2m/formal/boom_dual_22/`)**:
  - **Zero `#if`/`#ifdef`** across all 22 unit `.h` models (`dual/llmcpp_dual.h` + `dual/llmcpp_arith_dual.h` encapsulate all mode switching).
  - **Fast Mode (switch OFF)**: `22/22` unit traces (`111/111`, 0 fail), **`136/136` full-chip exact RTL cycles**, **`7.09×` Verilator (`97.8%` of `orig_darr`)** across 25 benchmarks (`384 KB` composed binary with `dual/rtl_inplace_dual.py`).
  - **Formal Mode (switch ON)**: **`22/22` units, `507/507` slices PASS** (`36,314` remaining VCCs across `eda-06/07/09/10`).
  - **Template Self-Equivalence Proof**: `esbmc --bitwuzla --std=c++20 --unwind 66 -I r2m/frame -I r2m/formal/dual r2m/formal/dual/verify_dual_templates.cpp` (`308/308` properties PASS).
  - See [`METHODOLOGY.md`](METHODOLOGY.md) and [`boom_dual_22/README.md`](boom_dual_22/README.md) for full details and reproduction steps.
- **Combinational / Bounded-Depth Complete (`3/22`)**: `TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c`, `ALUExeUnit_2` (K=4), `BoomTile_glue`.
- **1-Cycle Inductive SEC — Exact Control & Datapath (`17/22`)**: `ITLB`, `NBDTLB`, `CSRFile`, `PTW` (512-entry L2 SRAM), `RenameStage`, `RenameStage_1`, `FetchTargetQueue` (3 SRAMs), `IssueUnitCollapsing_1`, `IssueUnitCollapsing_2`, `Rob` (64 entries, 1,683 FFs), `FpPipeline_glue` (64×65b FP RF), `BoomNonBlockingDCache_glue` (5 SRAMs), `BoomFrontend_glue` (6 SRAMs), `BoomCore_glue` (80×64b Int RF, 857 outputs), `BranchPredictor` (24 exact SRAMs, 1,206 FFs), `BoomMSHRFile` (5 exact SRAMs, 2,654 FFs), `LSU_glue` (3,073 FFs, 143 outputs).
- **1-Cycle Inductive SEC — UF-Abstracted Arithmetic + Exact Control (`2/22`)**: `ALUExeUnit_1` (Mul/Div UF), `FPUExeUnit` (FP kernels UF + exact FDivSqrt FSM/queues).
- **Real LLM Model Discrepancies Caught (`14` distinct findings across 8 units)**: `NBDTLB` (2 PMA bugs), `CSRFile` (3 bugs), `PTW` (2 bugs), `Rob` (1 `br_mask` hold bug), `FPUExeUnit` (1 `divOperand` NaN bug), `BoomNonBlockingDCache_glue` (1 `prober_fire` alignment mask bug), `BoomCore_glue` (1 `uopSFENCE` `ctrl_op_fcn` bug), `BoomMSHRFile` (1 unaligned `load_data` vs RTL `LoadGen`), `LSU_glue` (1 unaligned `forwarded_data` vs RTL `LoadGen` + `mem.busy.valid` missing `stq.br_mask & kill` guard), `BranchPredictor` (1 TAGE `update.taken` broadcast bug caught by Codex audit + tightened formal assert).
- **Single-Codebase Hydrogen (`flash`) + Default `clang-smt` Closed-Loop Formal Repair (`20/20` Non-SoftFloat Units / `78` Slices VERIFIED)**: Full 22-unit BOOM v3 generated from scratch (`22/22` 1st-try, `0 #ifdef`, `29.2 min`) and autonomously repaired via `replay_cex.py` `*_fix_prompt.txt` loops (`sram_cap=0`, Yosys `setundef -zero`, `undef=0`), catching & fixing **10 genuine RTL bugs** (`ITLB` ×2, `Rob` ×1, `BoomMSHRFile` ×1, `BoomFrontend_glue` ×2, `LSU_glue` ×3, `BoomCore_glue` ×1) plus 1 TAGE `next_upd_taken` fix → **`136/136` exact RTL cycles** ([`exp/boom_agy_gemini_4_hydrogen_formal20/formal_summary.md`](../exp/boom_agy_gemini_4_hydrogen_formal20/formal_summary.md)).

## XiangShan (`kunminghu-v2`) Full `Rob` Formal Showcase (`117/117` Slices Proven, $t = 0 \to \infty$)

The complete XiangShan `kunminghu-v2` Reorder Buffer (`Rob`: 127,391 lines of `Rob.sv` / 177,861 total SV lines, 246,464 Yosys cells, **7,410 FFs / 18,139 state bits**, **303 top-level outputs / 990 output bits**) has been rewritten into a single zero-`#ifdef` dual-mode header (`r2m/formal/xiangshan_rob_full/Rob.h`) and formally proven end-to-end from cold power-on zero state (`t = 0`, `reset = 1`) for all $t \ge 0$ (`reset ∈ {0, 1}`, 2-state semantics `x → 0`, 51 external `*_robIdx_value < 160` interface bounds):
- **Fast Mode**: **316/316** Verilator traces (`1,064,468` cycles, `0 failing`), ~0.8–1.0 μs/cycle isolated.
- **Formal Mode**: **117/117** ESBMC 8.8.0 + Bitwuzla 0.9.0 slices PASS in **4.35 min** wall clock across `eda-06/09/10` (`68,212` generated / `16,567` remaining VCCs, `--unwind 35` with unwinding assertions enabled, max iter `32 < 35`), covering 100% of all 7,410 FFs & 303 outputs at both Cycle 0 (`13 init0_*`) and Cycle $t \ge 1$ (`87 st_*` + `13 out_*` + `3 rst_*` + `1 inv_step_ptrs`), plus 1:1 `Rob::Q` state domain closure across 144 members (6,029 logical leaf fields).
- **Independent Audit**: Signed off as `PASS with Caveats` after 5 rounds of adversarial Codex audits with full input/output SHA-256 binding (`256` local + `275` remote input + `234` remote output hashes, 0 mismatches), catching **10 genuine hardware corner-case bugs** missed by 316/316 simulation traces. See [`xiangshan_rob_full/README.md`](xiangshan_rob_full/README.md).
