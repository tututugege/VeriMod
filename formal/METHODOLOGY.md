# Single-Switch Dual-Mode Methodology (Fast Simulation ↔ Clang-SMT Formal SEC)

This document codifies VeriMod's **single-source, compile-time single-switch** methodology — generating cycle-exact, bit-exact unit models that run at full native simulation speed (`7.09×` Verilator = `97.8%` of unrestricted `DArr` on SonicBOOM v3) and compile directly to pure scalar/array SMT-LIB2 via the default **Clang/LLVM (`clang_smt/ll2smt.py`) + Bitwuzla 0.11.1** formal backend (`--backend clang-smt`).

---

## 1. Core Idea: Separate Algorithm from Representation

With **Single-Switch Dual-Mode** under **Clang-SMT** (`-DLLMCPP_CLANG_SMT -DLLMCPP_DEPS_PROBE`):
- **Every LLM-generated unit model (`<Unit>.h`) is written once** with **zero `#if`/`#ifdef`** directives.
- **Switch OFF (default)**: compiles to zero-copy, L1I-compact native simulation (`-O3 -march=native` + `rtl_inplace_dual.py`).
- **Switch ON (`-DLLMCPP_CLANG_SMT -DLLMCPP_DEPS_PROBE`)**: Clang `-O2` (with `-fno-strict-aliasing -fwrapv -ftrivial-auto-var-init=zero -mllvm -simplifycfg-sink-common=false -mllvm -phi-node-folding-threshold=0`) runs Inliner + SROA + Mem2Reg + LoopUnroll + InstCombine + DCE to produce a clean, acyclic SSA DAG + native `QF_ABV`/`QF_UFBV` SMT-LIB2 for Bitwuzla.
- **Legacy ESBMC switch (`-DLLMCPP_FORMAL_MODE -DLLMCPP_DEPS_PROBE -DLLMCPP_FORMAL_ESBMC`)** remains supported by the same headers for `--backend esbmc` fallback and historical showcase reproduction (`boom_dual_22/`, `xiangshan_rob_full/`).

### What Clang-SMT Eliminates (No Longer Needed in New Models)
Compared to the legacy ESBMC frontend, Clang-SMT removes the most intrusive engineering constraints:
- **No `SmallTab` `StaticSlot` / `StaticTree` / `UniqueTag` boilerplate**: small tables/queues ($N \le 64$) use plain local `llmcpp::DArr<T, N>` (with `get`/`set`/`update`) or `SmallTab` (which now degenerates to plain `DArr` under `LLMCPP_CLANG_SMT`), and LLVM SROA fully scalarizes them on the stack.
- **No `--flat-state` RTL globals or `stage_formal_ws` regex rewrites**: Clang 18+ natively compiles standard C++20 (`constexpr`, lambdas, references).
- **No manual `g_uf_*` Ackermannization caches**: arithmetic/FP `UF_*` kernels lower directly to SMT-LIB2 `(declare-fun ...)`.
- **No manual `PreNext` + `next_*` model-side COI splitting solely to avoid Symex OOM**: Clang `-O2` DCE automatically prunes dead logic outside the active slice's assertions.

---

## 2. The Minimal Dual-Mode Primitives (`llmcpp_darr.h`, `dual/llmcpp_dual.h`)

| Primitive | Fast Mode (Switch OFF) | Clang-SMT Mode (`-DLLMCPP_CLANG_SMT`) | When to Use |
|---|---|---|---|
| **`llmcpp::DArr<T, N>` (`get`/`set`/`update`)** *(or `SmallTab`)* | Dirty-bitmask `DArr<T, N>` (zero-copy `const T&`, in-place `update(i, fn)`) | Plain local `T v[N]` with `#pragma clang loop unroll(full)` constant-index `get`/`set`/`update` (100% SROA scalarized) | All small mutable tables, queues, and CAMs ($N \le 64$) |
| **`llmcpp::Sram<T, N, MaxW, Tag>`** | Member `v[N]` + $O(n_w)$ `dirty_idx[MaxW]` sync | Single `static inline T v[N]{}` (native `QF_ABV` SMT Array, zero depth cap) + stack-local `wb[MaxW]`/`nw` | Large SRAMs / RegFiles ($N \ge 64$, $\le \text{MaxW}$ writes/cycle) |
| **`LLMCPP_FOR_EACH_BIT(idx, N, mask)`** | Single-layer `for` with `__builtin_ctzll` + `m &= m - 1` + `bit_mask<N>()` | Constant-index `for (idx = 0; idx < N; ++idx) if ((m >> idx) & 1)` (acyclic, fully unrolled) | Sparse bitmask loops (`valid_mask`, `ready_mask`, `alloc_mask`, `br_mask`) |
| **`llmcpp::XorFold<W>`** (`W ∈ {1,2,4,8}`) | Word-level XOR + `__builtin_parityll`/word fold | Exact RTL bit/chunk-order XOR stream (Bitwuzla cancels GF(2) terms structurally) | Wide GF(2) parity / tag-fold / hash trees |

### Arithmetic & Decoder Header (`dual/llmcpp_arith_dual.h`)
- **Pure datapath kernels** (64×64 Mul, Int↔FP, FMA, Narrow, Compare, FDivSqrt): Fast Mode invokes native C++ / `fp_soft.h` / `vec_soft.h`; Clang-SMT Mode invokes native SMT-LIB2 `QF_UFBV` `extern "C" UF_native_*` declarations matching Yosys-blackboxed RTL submodules (`--uf-mul` / `--uf-modules`).
- **Wide instruction decoders** (e.g., `boom_decode`): Fast Mode uses a compact jump-table `switch(opcode)`; Formal Mode uses branchless combinational logic; both unconditionally clear decoded output fields on entry.

### In-Place Compiler Support (`dual/rtl_inplace_dual.py`)
- Recognizes `DArr`, `Sram`, and `SmallTab` fields in `Q` so large SRAMs are synced via $O(n_w)$ `DArrSync` instead of whole-array `memcpy`, and enforces bit-width-aware wraparound guards in LLVM IR interval analysis.

---

## 3. Core Coding Contract (Only What Truly Matters)

See [`dual/DUAL_MODE_PROMPT.md`](dual/DUAL_MODE_PROMPT.md) for the drop-in LLM prompt. The essential rules under Clang-SMT:

1. **Zero `#if`/`#ifdef` in `<Unit>.h`**: Keep all mode lowering inside `llmcpp_darr.h` / `llmcpp_dual.h` / `llmcpp_arith_dual.h` / `chisel_util.h`.
2. **Use compile-time bounded loops everywhere**:
   - Iterate sparse bitmasks with `LLMCPP_FOR_EACH_BIT(i, N, mask)` (or `chisel::for_each_set`); never write bare `while (m) { ctzll(m); m &= m-1; }`.
   - Bound tree/PLRU walks with compile-time depth (e.g., `for (unsigned lvl = 0; lvl < chisel::log2ceil(Ways); ++lvl)` instead of `while (node < Ways - 1)`), since `ll2smt.py` strictly rejects any un-unrolled CFG cycle.
3. **Avoid taking dynamic-index mutable references `T&` into struct arrays**:
   - For dynamic writes to `DArr<StructT, N>`, use `d.arr.set(i, val)` or zero-copy `d.arr.update(i, [&](auto& e) { e.field = ...; })` instead of `auto& ref = d.arr.at(dyn_i); ref.field = ...;` so Clang SROA scalarizes the entire `struct Q`.
4. **Use `Sram<T, N, MaxW, Tag>` for large memories ($N \ge 64$)** so they stay native `QF_ABV` SMT Arrays without depth caps.
5. **Solver-friendly datapaths**: avoid non-power-of-two integer `%`/`/` (use compare-subtract for ring buffers), match RTL banking for multi-write structures, and use `XorFold<W>` for wide GF(2) parity/hash trees.
6. **Fast-Mode performance guardrails**: bind struct reads by `const auto&` (avoid copying 100B+ structs), keep Hot/Cold SoA split, write dirty-minimally, and preserve zero-WAR (`q` read-only, `d` write-only).

---

## 4. Five Anti-False-PASS Formal Verification Rules

1. **Symmetric Dead-State Bisimulation**: Only gate a next-state check with `if (valid_i) FORMAL_ASSERT(...)` if `formal_map_to_rtl` injects an **independent `nondet_*()` garbage value** whenever `!valid_i`. Never set `rq = m` unconditionally in the premise while gating the assertion in the conclusion.
2. **Non-Vacuity, Acyclicity, and `undef` Audit**: Every `clang-smt` slice runs an automatic vacuity check (`.vac.smt2` must return `sat`), rejects any un-unrolled loop (`CFG has a cycle`), rejects 0-assertion functions, turns `llvm.unreachable` into a failing assertion, and reports the `undef`/`poison` count (target `0`).
3. **Close Phase B Inductive Invariants**: Any state invariant assumed in `formal_nondet_state` must be proven preserved across $t \to t+1$ (or explicitly documented as an environmental contract).
4. **Never Over-Constrain Legal Inputs in `assumes/<Unit>.inc`**: Keep only RTL-proven SVA/architectural interface contracts, audited separately.
5. **Pair UF-Abstracted Proofs with Datapath Differential Testing & ASan/UBSan**: Verify `fp_soft.h` / `vec_soft.h` kernels with exhaustive/boundary/random Verilator tests, and rely on native ASan/UBSan simulation traces (plus `verify_dual_templates.cpp`) as the C++ memory-safety & UB backstop for Clang `-O2`.

---

## 5. Rollout Guide for XiangShan (`kunminghu-v2`)

1. Classify units via `r2m/formal/classify_units.py`:
   - `T1_COMPLETE` & `T2_SMALL_FSM` → `--backend clang-smt` BMC / `induct1` directly on `iprc-jump` or fanned out on `eda-04..10`.
   - `T3_SRAM_ABSTRACT` → `Sram<T, N, MaxW, Tag>` (exact `QF_ABV` SMT Array, zero depth cap) or `--sram-depth-cap 8`.
   - `T4_ARITH` → route FP/Vector datapath through `fp_soft.h` / `vec_soft.h` behind native `QF_UFBV` hooks + standalone Verilator differential tests.
   - `T5/T6` large OoO queues (`Rob`, `LoadQueue`, `StoreQueue`, `IssueQueue*`) → plain `DArr` (`set`/`update`) + `Sram` + `LLMCPP_FOR_EACH_BIT` + 1-Cycle Inductive SEC (`--prep-only --smt-only` on `iprc-jump`, pure `bitwuzla` fanout on `eda-04..10`).
