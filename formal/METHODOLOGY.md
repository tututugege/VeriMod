# Single-Switch Dual-Mode Methodology (Fast Simulation ↔ Formal SEC)

This document codifies the **single-source, compile-time single-switch** methodology proven end-to-end on all **22/22 SonicBOOM v3 units** (`7.09×` Verilator = `97.8%` of `orig_darr`, `136/136` exact chip cycles, `22/22` units / `507/507` ESBMC slices proven, **zero `#if`/`#ifdef`** inside unit models).

---

## 1. Core Idea: Separate Algorithm from Representation

Historically, fast cycle-exact C++ models (`DArr`, `ctzll` sparse loops, word-level XOR parity, jump-table decoders, SoftFloat) and SMT-friendly formal models (scalarized registers, O(1) static SMT arrays, constant-index loops, RTL-order XOR trees, Ackermannized UFs) diverged into two unverified codebases.

With **Single-Switch Dual-Mode**:
- **Every LLM-generated unit model (`<Unit>.h`) is written once** with **zero `#if`/`#ifdef`** directives.
- **Switch OFF (default)**: compiles to zero-copy, L1I-compact, native high-speed simulation (`-O3 -march=native` + `rtl_inplace_dual.py`).
- **Switch ON (`-DLLMCPP_FORMAL_MODE -DLLMCPP_DEPS_PROBE`)**: compiles the exact same `.h` files to ESBMC/Bitwuzla-optimal IR for unbounded 1-Cycle Inductive SEC.

---

## 2. The Four Dual-Mode Primitives (`dual/llmcpp_dual.h`)

| Primitive | Fast Mode (Switch OFF) | Formal Mode (Switch ON) | When to Use |
|---|---|---|---|
| **`llmcpp::Sram<T, N, MaxW, Tag>`** | Member `v[N]` + `O(nw)` `dirty_idx[MaxW]` sync (works with both `seq()` and `rtl_inplace` `refresh+ph_next`) | `static inline v[N]` + `wb[MaxW]` O(1) SMT array (zero depth cap, zero struct-tuple bloat) | Large SRAMs / RegFiles (`N >= 64`, `<= MaxW` writes/cycle) |
| **`llmcpp::SmallTab<T, N, Tag>`** | Wraps `llmcpp::DArr<T, N>` (compact code size, L1I-friendly) | `StaticSlot<Tag, T, I>` top-level scalarized `b0/b1` globals + balanced mux tree | Small queues/CAMs/tables (`N <= 64`) updated in loops |
| **`LLMCPP_FOR_EACH_BIT(idx, N, mask)`** | Single-layer `for` with `__builtin_ctzll` + `m &= m - 1` + `bit_mask<N>()` | Single-layer `for (idx = 0; idx < N; ++idx) if ((m >> idx) & 1)` + `bit_mask<N>()` | Sparse bitmask loops (`valid_mask`, `ready_mask`, `alloc_mask`, `br_mask`) — keeps full bitmask speedup AND identical `break`/`continue` semantics |
| **`llmcpp::XorFold<W>`** (`W ∈ {1,2,4,8}`) | Overflow-safe word-level XOR (`(val << shift) ^ (val >> (64 - shift))`) + `__builtin_parityll`/word fold | Exact RTL bit/chunk-order XOR stream (Bitwuzla cancels GF(2) terms structurally) | Wide GF(2) parity / tag-fold / hash trees (e.g., BTB/uBTB `alloc_way`, TAGE folded history) |

### Arithmetic & Decoder Header (`dual/llmcpp_arith_dual.h`)
- **Pure datapath kernels** (64×64 Mul, Int↔FP, FMA, Narrow, Compare, FDivSqrt): Fast Mode invokes native C++ / `fp_soft.h` (Spike SoftFloat); Formal Mode invokes shared 1-cycle Ackermannized UFs (`UF_*`) matching Yosys-blackboxed RTL submodules.
- **Wide instruction decoders** (e.g., `boom_decode`): Fast Mode uses a compact jump-table `switch(opcode)`; Formal Mode uses 100% branchless combinational logic; both unconditionally clear decoded output fields on entry.

### In-Place Compiler Support (`dual/rtl_inplace_dual.py`)
- Recognizes `DArr`, `Sram`, and `SmallTab` fields in `Q` so large SRAMs are synced via `O(nw)` `DArrSync` instead of whole-array `memcpy`.
- Enforces bit-width-aware wraparound checks in LLVM IR interval analysis (`irange`/`gep`): any fixed-width `trunc`/`add`/`sub`/`mul`/`shl` that can wrap or flip sign conservatively widens to `None`.
- Excludes `Sram` metadata (`dirty_idx`, `nd`) alongside `DArr` metadata (`dirty`, `sum`) in `dirty_words()`.

### Direct Same-Header Self-Equivalence Proof (`dual/verify_dual_templates.cpp`)
`llmcpp_dual.h` supports `LLMCPP_DUAL_ALLOW_REINCLUDE` + `LLMCPP_DUAL_NS`, allowing one translation unit to instantiate Fast Mode (`fast_ns`) and Formal Mode (`formal_ns`) side-by-side from the **exact same header** and prove bit-exact equivalence in ESBMC with **all default safety checks and unwinding assertions enabled** (`308/308` properties passed in ~26s, including `Sram` normal & `rtl_inplace` protocols, `SmallTab`, `LLMCPP_FOR_EACH_BIT` with `break`/`continue`/dirty high bits, and complete GF(2) linearity + impulse-basis + direct proofs for `XorFold<1,2,4,8>`).

---

## 3. LLM Prompt Rules (Zero-`#ifdef` Dual-Mode Contract)

For the full drop-in prompt template (including Fast-Mode performance guardrails learned from clean-room Hydrogen/Flash generation), see [`dual/DUAL_MODE_PROMPT.md`](dual/DUAL_MODE_PROMPT.md). Key rules when instructing an LLM agent to generate or port `<Unit>.h`:

1. **Zero `#if`/`#ifdef` in `<Unit>.h`**: Never branch on `LLMCPP_FORMAL_MODE` in unit models; put all mode differences inside `llmcpp_dual.h` / `llmcpp_arith_dual.h`.
2. **Bitmasks are strongly encouraged**: Represent per-entry flags (`valid`, `busy`, `killed`, `rdy`) as `uint64_t` bitmasks and iterate set bits exclusively with `LLMCPP_FOR_EACH_BIT(i, N, mask)` (never raw `while (m) { ctzll(m); m &= m-1; }` or nested `for_each_set` lambdas).
3. **Every large SRAM/RegFile (`N >= 64`) uses `Sram<T, N, MaxW, UniqueTag>`** with a distinct empty `struct Tag {};` per instance; keep writes per cycle `<= MaxW` (checked by `LLMCPP_DUAL_ASSERT`).
4. **Every small mutable table (`N <= 64`) uses `SmallTab<T, N, UniqueTag>`** with a distinct `Tag` per instance; use `.get_c<I>()` / `.mut_c<I>()` when the index is compile-time constant.
5. **Fast-Mode Performance Guardrails (CRITICAL)**:
   - **Never copy large `SmallTab` structs by value**: always bind reads as `const auto& cur = q.tab[i];` (zero-copy reference in Fast Mode; binds cleanly in Formal Mode).
   - **Hot/Cold SoA split**: keep hot per-cycle fields (`prs1`/`prs2`/`br_mask` + bitmasks) separate from cold 100B+ payload structs (`SlotUop`/`RobUop`).
   - **Dirty-minimal writes & idle fast-paths**: only call `d.tab.set(i, ...)` when slot `i` actually mutates, and short-circuit broadcast wakeup/resolve scans when no wakeup/resolve signal is active (100% semantically identical to RTL, zero `assume`s needed).
   - **Compile-time bounded loops**: keep small loops bounded by compile-time constants (e.g. 3-level PLRU) to avoid unnecessary ESBMC unwinding.
6. **Every wide XOR-parity / XOR-fold tree uses `XorFold<W>`** rather than ad-hoc `__builtin_parityll` or manual tree shifts.
7. **Never copy-construct `Sram` or `SmallTab`** (deleted in both modes); pass by `const&` / `&` and rely on `Q`/`D` double-buffer assignment.
8. **Always read old state from `q` and write next state to `d`** (`ph_next(in, q, t, d)`), preserving zero-WAR semantics required by `rtl_inplace_dual.py`.

---

## 4. Five Anti-False-PASS Formal Verification Rules

Derived directly from the independent adversarial Codex audit ([`boom_dual_22/results/codex_audit_report.md`](boom_dual_22/results/codex_audit_report.md)):

1. **Never asymmetrically mask RTL state checks (Symmetric Dead-State Bisimulation)**: In `map_<Unit>.inc`, you may only gate a next-state check with `if (valid_i) FORMAL_ASSERT(...)` (e.g., to skip updating dead fields on empty queue slots for ~2× Fast-Mode speed) **if and only if** `formal_map_to_rtl` initializes that RTL register to an **independent `nondet_*()` garbage value** whenever `!valid_i`. Never set `rq = m` unconditionally in `formal_map_to_rtl` while gating the check with `if (...)` in `formal_check_state_slice` — that breaks induction and hides live-state bugs (such as Codex C1's TAGE `update.taken` broadcast bug). With symmetric `nondet` injection, ESBMC itself proves the skipped field is truly dead!
2. **Audit every slice for non-vacuity and full loop coverage**: Every ESBMC slice must report `>0` remaining VCCs (unless provably constant-tied), unwinding assertions must remain enabled, and `formal_check_state_equiv` must cover all `0..N_slices-1` slices.
3. **Close Phase B inductive invariants**: Any state assumption placed in `formal_nondet_state` (e.g., `head < N`, one-hot/mutual exclusion, unused-bit zeroing) must either be proven preserved across `t -> t+1` in Phase B or documented as an explicit environmental assumption.
4. **Never over-constrain legal inputs in `assumes/<Unit>.inc`**: Check that assumptions do not exclude reachable architectural events (for example, `addr != 0` in CSR/exception paths can silently exclude `ECALL`/`EBREAK`).
5. **Pair UF-abstracted formal proofs with standalone datapath differential verification**: When multipliers, dividers, or FP/Vector units are abstracted via `UF_*` in `llmcpp_arith_dual.h`, verify the concrete Fast Mode kernels (`fp_soft.h`, `vec_soft.h`) separately with exhaustive/boundary/random Verilator differential tests (including any Fast-only auxiliary state such as `FDivSqrt` special-case registers).

---

## 5. Rollout Guide for XiangShan (`kunminghu-v2`)

1. Start new XiangShan LLM unit generation directly on `llmcpp_dual.h` (zero porting overhead).
2. Classify units via `r2m/formal/classify_units.py`:
   - `T1_COMPLETE` & `T2_SMALL_FSM` → full BMC / k-induction / 1-Cycle Inductive SEC on `eda-04..10`.
   - `T3_SRAM_ABSTRACT` → use `Sram<T, N, MaxW, Tag>` (zero depth cap via single symbolic probe `k`!) when `MaxW <= 4`, or `--sram-depth-cap 8` otherwise.
   - `T4_ARITH` → route all FP/Vector datapath through `fp_soft.h` / `vec_soft.h` wrapped behind dual-mode UF hooks + standalone Verilator boundary/random differential tests.
   - `T5/T6` large OoO queues (`Rob`, `LoadQueue`, `StoreQueue`, `Scheduler*`) → `SmallTab` + `LLMCPP_FOR_EACH_BIT` + 1-Cycle Inductive SEC sliced across `eda-06..10`.
