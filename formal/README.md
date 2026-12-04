# VeriMod Formal Equivalence Framework (`r2m/formal/`)

Cycle-exact, bit-exact formal equivalence checking between VeriMod's generated C++ unit models (`<Unit>.h`) and their SystemVerilog RTL (`ws/rtl/*.sv`), powered by **Yosys (`yosys-slang`) + ESBMC 8.8 (Bitwuzla)** and designed for multi-core, high-memory EDA servers.

## Architecture

```
ws/rtl/*.sv ──(Yosys read_slang + ClockGate sync blackbox + flatten)──► rtl_<Unit>.h  (flat C++, zero templates)
                                                                              │
ws/<Unit>.h ──(#define LLMCPP_DEPS_PROBE: plain DArr arrays)──────────────────┼──► miter_<Unit>[_gXX].cpp
ws/gen/<Unit>_dc.h (FIRRTL DontCare) + M::care ───────────────────────────────┘          │
                                                                            ESBMC --bitwuzla (multi-core)
                                                                                         │
                                                                 summary.json / summary.md / cex/<job>_cex.txt
```

### Files & Subdirectories
- `METHODOLOGY.md` — Standalone guide to the **Single-Switch Dual-Mode (Fast Sim ↔ Formal SEC)** methodology, the 4 primitives, LLM coding contract, 5 anti-false-PASS audit rules, and XiangShan rollout.
- `dual/` — Single-switch dual-mode library & self-verification suite:
  - `dual/DUAL_MODE_PROMPT.md` — Drop-in LLM generation prompt template (4 dual-mode primitives, Fast-Mode performance guardrails, **§2.5 XiangShan-scale 2,000–8,000+ FF multi-write banking/bitplane/divider-free/COI rules**, symmetric dead-state `nondet` bisimulation, anti-false-PASS map rules, and EDA cluster compute routing).
  - `dual/audit_map.py` — Static anti-false-PASS auditor enforcing zero `#ifdef`, 100% RTL state coverage, full slice loop bounds, and symmetric dead-state `nondet_*()` injection.
  - `dual/llmcpp_dual.h` — Hardened dual-mode primitives (`Sram`, `SmallTab`, `XorFold<W>`, single-layer `LLMCPP_FOR_EACH_BIT`).
  - `dual/llmcpp_arith_dual.h` — Dual-mode arithmetic/FP UF kernels (`fp_soft.h` ↔ Ackermannized `UF_*`) + branchless/switch `boom_decode`.
  - `dual/chisel_util.h` — Dual-mode bit-utility header (`PriorityEncoder`, `OHToUInt`, `PopCount`, `lowest_set`, `for_each_set_at`) honoring both `LLMCPP_FORMAL_MODE` and `LLMCPP_FORMAL_ESBMC`.
  - `dual/rtl_inplace_dual.py` — Soundness-hardened in-place state planner recognizing `DArr`, `Sram`, and `SmallTab` (with fixed-width interval wraparound guards).
  - `dual/verify_dual_templates.cpp` — Direct same-header ESBMC self-equivalence proof (`fast_ns` vs `formal_ns`, 308/308 properties PASS with all default safety & unwinding checks enabled).
- `boom_dual_22/` — Complete **22/22 SonicBOOM v3 Single-Switch Dual-Mode Reference Showcase** (0 `#if`/`#ifdef` across all 22 unit models, `136/136` exact chip cycles, `7.09×` Verilator = `97.8%` of `orig_darr`, `22/22` units / `507/507` ESBMC slices PASS, plus Codex adversarial audit report).
- `xiangshan_rob_full/` — Complete **XiangShan (`kunminghu-v2`) Full `Rob` Single-Switch Dual-Mode Formal Proof Showcase** (127,391-line `Rob.sv`, 7,410 FFs / 18,139 bits, 303 outputs / 990 bits, 0 `#if`/`#ifdef`, 316/316 Verilator traces = 1,064,468 cycles, **117/117** ESBMC slices PASS covering 100% cold-start Cycle-0 base case + 100% unconstrained-reset inductive step + 1:1 `Rob::Q` state domain across 6,029 leaf fields, signed off by 5 rounds of Codex adversarial audits).
- `xiangshan_rob_gpt_cleanroom/` — **Clean-Room GPT-Plus Single-Shot Pilot on XiangShan `Rob`** validating `DUAL_MODE_PROMPT.md` §2.5 (no reads of prior solutions or trace contents, 1,064,152/1,064,152 cycles exact for `t ≥ 1` & 1,042,980/1,042,980 post-reset `t ≥ 68` across 316 traces, 0 `#if`/`DArr`/`__builtin`/`% 160`, 3/3 zero-edit full-symbolic ESBMC+Bitwuzla COI probes `valid_b0`/`rab_b0`/`hot_b0_c0` PASS in 21.5–25.3s each, independently re-verified by Codex).
- `rtl_bv.h` — Lightweight ESBMC/Bitwuzla bitvector runtime (`u64` / `u128` / `BV<W>`).
- `rtl_to_c.py` — Runs Yosys `read_slang` with `-DSYNTHESIS`, converts `ClockGate` into exact synchronous clock enables (no latches), lowers `$dff`/`$dffe`/`$sdff*`/`$adff*` and `$mem_v2` (native SMT arrays, optional `--sram-depth-cap`), supports `--flat-state`, exact 1-cycle backward COI pruning (`--coi-targets`, `--out-file`), and `ExtraOut` for top-level Yosys pass-through outputs absent from `units_io.json`.
- `gen_miter.py` — Generates `miter_<Unit>.cpp` (or parallel COI output-port slices `miter_<Unit>_g00.cpp`, ...) with exact port width checks, `gen/<Unit>_dc.h` care masks, `M::care`, DFT `aux_clk`/`aux_ckbp` tie-offs, and optional `assumes/<Unit>.inc`.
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

### 2. Dry-Run Code Generation Only (`--prep-only`, No ESBMC)
```bash
python3 r2m/formal/run_formal.py \
  --ws <RUN_WS> \
  --out <FORMAL_OUT> \
  --tier T1_COMPLETE,T2_SMALL_FSM \
  --jobs 16 --prep-only
```

### 3. Multi-Core Formal Run on EDA Server (Tier 1 + Tier 2)
```bash
python3 r2m/formal/run_formal.py \
  --ws <RUN_WS> \
  --out <FORMAL_OUT> \
  --tier T1_COMPLETE,T2_SMALL_FSM \
  --mode bmc \
  --reset-cycles 2 \
  --jobs 32 \
  --timeout 1800 \
  --mem-limit-gb 32 \
  --solver bitwuzla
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

# Unbounded 1-Cycle Inductive SEC for large-table / CAM units (e.g. full 32-entry ITLB):
python3 r2m/formal/run_formal.py \
  --ws <RUN_WS> --out <FORMAL_OUT>_induct \
  --units ITLB --mode induct1 --reset-cycles 1 --coi-group-size 0 --prep-only
# Fan out slices across EDA cores:
#   -DFORMAL_SLICE=0                         (Phase A base case after reset)
#   -DFORMAL_SLICE=1 -DFORMAL_OUT_IDX=i      (Phase B single output port i)
#   -DFORMAL_SLICE=$((2 + k))                (Phase B state register slice k)

# Resume an interrupted server run (skips already VERIFIED slices):
python3 r2m/formal/run_formal.py \
  --ws <RUN_WS> --out <FORMAL_OUT> \
  --tier T1_COMPLETE,T2_SMALL_FSM --jobs 32 --resume
```

### Notes
- **Outputs**: `<FORMAL_OUT>/summary.md`, `<FORMAL_OUT>/summary.json`, `<FORMAL_OUT>/logs/*.esbmc.log`, and `<FORMAL_OUT>/cex/*_cex.txt` (when a mismatch counterexample is found).
- **Tier 1 (Complete Proof)**: For combinational units and acyclic feed-forward pipelines of depth `D`, BMC with `--depth >= D+1` after `--reset-cycles 2` is a **sound and complete** proof across all input sequences.
- **Tier 4 (FP/Vector/Arith)**: Use `fp_soft.h` / `vec_soft.h` + standalone unit Verilator differential testing instead of bit-blasting multipliers/FMA/dividers in SAT/SMT (or blackbox arithmetic submodules via `--uf-modules` to formally verify only surrounding control/routing).
- **ESBMC 8.8.0 Frontend & Performance Safeguards (Automatic in `stage_formal_ws` / `rtl_to_c.py`)**:
  - `*_cfg.h` / `*_consts.h` scalar `constexpr` rewritten to compile-time `enum` (avoids ESBMC's static-init ordering bug where nested `struct Q` `static constexpr` members evaluate before namespace `constexpr` globals).
  - `chisel::for_each_set(` rewritten to `chisel::for_each_set_at<__LINE__>(` (avoids ESBMC's Clang USR `@Sa` collision between multiple lambdas in the same function).
  - Loop-free `chisel_util.h` bit helpers (`log2ceil`, `lowest_set`, `PriorityEncoder`, `OHToUInt`, `PopCount` with XOR-fold parity LSB matching `rtlc::parity64`).
  - Zero-pointer-alias lowering: `stage_formal_ws` rewrites `.at(i)` and `.<DArr>[i]` to direct `.v[i]`, `llmcpp3_rt.h` uses constant-index loops for `BV::bit/get/set`, `rtl_bv.h` passes `BV<W>` by value under `LLMCPP_FORMAL_ESBMC`, and `rtl_to_c.py` emits branchless balanced-tree `$bmux`, branchless `$pmux`/FF updates, local `State ql = this->q;`, and aggregate commits (`this->q = State{...}`) — eliminating ESBMC's `bvmul`/`bvudiv` pointer-dereference bit-blasting and $O(N^2)$ `with_expr` chains on 450+ register units.
  - **Large-Unit Scaling Techniques (Proven across 22/22 SonicBOOM v3 units, up to 3,073 FFs and 24 exact SRAMs)**:
    - **`--flat-state`**: emits every RTL register and `$mem_v2` array in `State` as `static inline` globals (O(1) SSA variables in ESBMC Symex, >1000x faster on 1,000–3,000 FF units).
    - **`static inline` `In`/`Out` Port Flattening**: converts wide-IO `<Unit>_In*`/`<Unit>_Out*` fields (up to 700+ inputs / 857+ outputs, e.g. `BoomCore_glue`, `LSU_glue`) to `static inline` + a separate `<Unit>_Out_Rtl` struct, reducing Symex from $O(N^2)$ struct-tuple rebuilds to $O(N)$ (<45s).
    - **Hybrid Memory Representation (O(1) SMT Arrays vs Full Scalarization)**:
      - Large SRAMs (`>=64` entries, 1 write/cycle, e.g. 4×512×64b ICache/DCache, 24 BTB/BIM/TAGE SRAMs up to 2048 entries, 80×64b / 64×65b RegFiles) stay as `static inline` C++ arrays checked via a single symbolic index `k` (exact, zero depth cap).
      - Small register queues updated inside loops (`<=64` entries, e.g. `BoomMSHRFile` 32×79b RPQ, `BranchPredictor` 64-entry LOOP table, `LSU_glue` 16-entry LDQ/STQ) are fully scalarized into individual `static inline` globals, eliminating nested SMT array `store(store(...))` chains (>400x–10,000x Bitwuzla speedup).
    - **GF(2) XOR-Fold Alignment**: matching RTL's bit/chunk XOR associativity order for wide parity/hash trees (e.g. BTB 270-bit & uBTB 2,368-bit `alloc_way`) lets Bitwuzla cancel identical sub-terms structurally instead of hitting CDCL exponential blowup.
    - **Datapath Abstraction (`--uf-mul` / Ackermannized UFs)**: replaces multipliers, dividers, and pure FP arithmetic kernels (`ALUExeUnit_1`, `FPUExeUnit`) with deterministic uninterpreted functions so surrounding control, pipelines, queues, and FSMs are proven exact in seconds.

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

## XiangShan (`kunminghu-v2`) Full `Rob` Formal Showcase (`117/117` Slices Proven, $t = 0 \to \infty$)

The complete XiangShan `kunminghu-v2` Reorder Buffer (`Rob`: 127,391 lines of `Rob.sv` / 177,861 total SV lines, 246,464 Yosys cells, **7,410 FFs / 18,139 state bits**, **303 top-level outputs / 990 output bits**) has been rewritten into a single zero-`#ifdef` dual-mode header (`r2m/formal/xiangshan_rob_full/Rob.h`) and formally proven end-to-end from cold power-on zero state (`t = 0`, `reset = 1`) for all $t \ge 0$ (`reset ∈ {0, 1}`, 2-state semantics `x → 0`, 51 external `*_robIdx_value < 160` interface bounds):
- **Fast Mode**: **316/316** Verilator traces (`1,064,468` cycles, `0 failing`), ~0.8–1.0 μs/cycle isolated.
- **Formal Mode**: **117/117** ESBMC 8.8.0 + Bitwuzla 0.9.0 slices PASS in **4.35 min** wall clock across `eda-06/09/10` (`68,212` generated / `16,567` remaining VCCs, `--unwind 35` with unwinding assertions enabled, max iter `32 < 35`), covering 100% of all 7,410 FFs & 303 outputs at both Cycle 0 (`13 init0_*`) and Cycle $t \ge 1$ (`87 st_*` + `13 out_*` + `3 rst_*` + `1 inv_step_ptrs`), plus 1:1 `Rob::Q` state domain closure across 144 members (6,029 logical leaf fields).
- **Independent Audit**: Signed off as `PASS with Caveats` after 5 rounds of adversarial Codex audits with full input/output SHA-256 binding (`256` local + `275` remote input + `234` remote output hashes, 0 mismatches), catching **10 genuine hardware corner-case bugs** missed by 316/316 simulation traces. See [`xiangshan_rob_full/README.md`](xiangshan_rob_full/README.md).
