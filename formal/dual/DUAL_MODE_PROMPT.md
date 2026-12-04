# Dual-Mode Unit Generation Prompt Template (Fast Simulation ↔ Formal SEC)

Drop-in system/task prompt rules for generating cycle-exact, bit-exact VeriMod unit models (`<Unit>.h`) and 1-Cycle Inductive SEC state maps (`formal/map_<Unit>.inc`) from scratch in a single pass — achieving **both** full native simulation speed (`~98%` of unrestricted `DArr` models) **and** first-try ESBMC/Bitwuzla formal proof with **zero `#if`/`#ifdef`** inside `<Unit>.h`.

---

## 1. Zero-`#ifdef` Dual-Mode Structural Contract (`llmcpp_dual.h`)

1. **Zero preprocessor conditionals & strict skeleton preservation in `<Unit>.h`**:
   - Never write `#if`, `#ifdef`, `#ifndef`, `#else`, or `#endif` in `<Unit>.h`. All Fast ↔ Formal lowering is encapsulated in `llmcpp_dual.h`, `llmcpp_arith_dual.h`, and `chisel_util.h`.
   - Edit **ONLY inside the `>>>` and `<<<` skeleton markers**: NEVER rename or remove `using D = Q;`, `struct Tmp`, `kFrameV3`, `ph_state`, `ph_0..ph_k`, `ph_next`, `cycle()`, or `seq()` (required by `rtl_inplace_dual.py` and full-chip composition).
2. **Large SRAMs / RegFiles (`N >= 64`, `<= MaxW` writes/cycle)**:
   - Use `llmcpp::Sram<T, N, MaxW, UniqueTag>` with a distinct empty tag struct per instance.
   - Read via `q.ram[idx]` / `q.ram.read(idx)`; write via `d.ram.write(idx, val)` (never exceed `MaxW` writes per cycle).
3. **Small mutable tables / queues / CAMs (`N <= 64`)**:
   - Use `llmcpp::SmallTab<T, N, UniqueTag>` with a distinct tag struct per instance.
   - Use `.get_c<I>()` / `.set_c<I>()` / `.mut_c<I>()` whenever the index is compile-time constant.
4. **Sparse bitmask iteration**:
   - Represent per-entry 1-bit flags (`valid`, `busy`, `killed`, `rdy`, `p1`, `p2`, `exception`) as `uint16_t`/`uint32_t`/`uint64_t` bitmasks.
   - Iterate set bits exclusively with `LLMCPP_FOR_EACH_BIT(idx, N, mask) { ... }` (compiles to `__builtin_ctzll` sparse jumps in Fast Mode and constant-index `0..N-1` in Formal Mode, with identical `break`/`continue` and high-bit masking).
5. **Wide GF(2) XOR-parity / tag-fold trees**:
   - Use `llmcpp::XorFold<W>` (`W ∈ {1, 2, 4, 8}`) instead of ad-hoc `__builtin_parityll` or manual shift-XOR trees.
6. **Zero-WAR double-buffer discipline**:
   - Never copy-construct `Sram` or `SmallTab`. Always read old cycle state from `q` and write next cycle state to `d` inside `ph_next(in, q, t, d)`.

---

## 2. Fast-Mode Performance Guardrails (CRITICAL — Avoid 2–3× Slowdowns!)

Empirical lessons from clean-room Flash/Hydrogen generation: dual-mode templates themselves have near-zero overhead (`97.8%` full-chip speed), **but careless C++ patterns written to please Formal can slow a unit down by 2–3×**. Follow all 5 rules strictly:

1. **NEVER copy large `SmallTab` structs by value**:
   - **BAD**: `const Q::SlotUop cur = q.slot_uop[i];` (copies a 100+ byte struct onto the stack on every slot every cycle!).
   - **GOOD**: `const auto& cur = q.slot_uop[i];` (zero-copy `const T&` reference in Fast Mode; binds cleanly to the temporary `T` returned by value in Formal Mode).
2. **Hot/Cold SoA Split (Structure-of-Arrays) for Queues & CAMs**:
   - Keep hot per-cycle fields that are scanned across all entries (`valid`/`busy`/`p1`/`p2` bitmasks, `prs1`/`prs2`/`lrs1_rtype`/`lrs2_rtype`/`br_mask` compact `uint8_t`/`uint16_t` arrays or small `SmallTab`s) **separate** from cold 80–150 B payload structs (`SlotUop`, `RobUop`, `EntryUop`).
   - Wakeup, branch-kill, and CAM loops should touch **only** the hot compact arrays/bitmasks — never load cold payload cache lines for untouched/empty slots!
3. **Dirty-Minimal Writes (`d.tab.set` only on real mutation)**:
   - Never call `d.tab.set(i, cur)` unconditionally on unchanged entries — every `set()` marks the slot dirty in `DArr`/`SmallTab`, triggering unnecessary copy-back on `q = d` / `rtl_inplace` refresh!
   - Guard writes with exact change predicates (e.g. `if (in_v)` or `if (br_chg || part_chg || in.reset)`).
4. **Idle / Zero-Mask Fast Paths & Valid-Only Iteration**:
   - Gate expensive broadcast/CAM work on active inputs when semantically exact (`any_wakeup`, `any_br_resolve`, `any_mispred`).
   - For sparse queues/CAMs (`IssueUnit`, `Rob`, `LSU`), iterating `LLMCPP_FOR_EACH_BIT(i, N, valid_mask)` instead of dense `for (0..N-1)` skips wakeup/branch-squash on empty slots (~2× speedup).
   - **Soundness rule when skipping dead fields on invalid slots** (Symmetric Bisimulation): whenever `formal_check_state_slice` guards a register with `if (valid_i) FORMAL_ASSERT(...)`, `formal_map_to_rtl` **MUST** initialize the RTL register to an **independent `nondet` garbage value** when `!valid_i` (NEVER `rq.reg = m.reg` unconditionally!):
     ```cpp
     // Premise (formal_map_to_rtl): agree on valid slots; inject independent nondet garbage on invalid slots!
     rq.reg_slots_i_p1 = valid_i ? m_p1_i : (nondet_uchar() & 1u);

     // Conclusion (formal_check_state_slice): assert equality on valid slots only
     if (next_valid_i) FORMAL_ASSERT(m_next_p1_i == rq.reg_slots_i_p1, "slot.p1");
     ```
     This closes the inductive relation $R(m_t, r_t) \implies \text{Out}(m_t) = \text{Out}(r_t) \land R(m_{t+1}, r_{t+1})$: ESBMC automatically **proves** the skipped field is truly dead in RTL (if RTL ever reads it on any corner path, the injected `nondet` garbage immediately triggers a counterexample — eliminating C1-style false PASSes!).
5. **Compile-Time Bounded Loops & Small Scalar `Q` Footprint**:
   - Bound small loops with compile-time constants (e.g., `for (int lvl = 0; lvl < 3; ++lvl)` for 8-way PLRU instead of `while (node > 1) node /= 2`) so ESBMC unwinds in 3 iterations instead of hitting `--unwind 64`.
   - Keep `Q`'s non-`Sram`/`SmallTab` scalar bytes minimal and verify via `rtl_inplace_dual.py` (target minimal `refresh_bytes`).

---

## 2.5. XiangShan-Scale Large Multi-Write Units (`2,000–8,000+` FFs: ROB, RAB, LSQ, IssueQueue)

Validated via a clean-room GPT-Plus pilot on XiangShan `kunminghu-v2` `Rob` (`127,391`-line `Rob.sv`, `7,410` FFs, `303` outputs): following these 5 additional rules produces a zero-`#ifdef` model on the first pass that matches **1,064,152 / 1,064,152** cycles (`t ≥ 1`, and **1,042,980 / 1,042,980** post-reset cycles `t ≥ 68`) across 316 Verilator runs and passes 3 representative full-symbolic (729 inputs, unconstrained `reset`) ESBMC+Bitwuzla COI probes (`valid_b0`, `rab_b0`, `hot_b0_c0`) in **21.5–25.3s** each with zero edits:

1. **Hardware-Faithful Bank Split + Bitplane SoA**:
   - NEVER flatten a multi-write banked RTL structure into one monolithic 160- or 256-entry array (causes `W`-deep nested SMT array stores).
   - Mirror the RTL's physical banking (`bank = slot & (B-1)`, `row = slot >> log2(B)`):
     - Pack per-entry 1-bit flags (`valid`, `needFlush`, `mmio`, `vxsat`, `vls`) and narrow multi-bit status (`fflags[5]`) into per-bank `uint32_t [NumBanks]` scalar bitplanes so redirect/reset/commit masks compile to O(1) bit ops.
     - Split dispatch-only cold payload into `NumBanks × llmcpp::Sram<Cold, Depth, 1, Tag<B>>` (`MaxW = 1` whenever contiguous enqueue width `< NumBanks`).
     - Keep mutable hot fields (`uops`, `realDestSize`, `itype`, `stdDone`) in `NumBanks × llmcpp::SmallTab<Hot, Depth, Tag<B>>`.
2. **Zero Non-Power-of-Two Integer `%` or `/` (NO `% 160`, `% 320`, `/ 160`)**:
   - Never use integer `%`/`/` for non-power-of-2 ring buffers; implement `index`, `advance`, `distance` using branchless compare-subtract (`(sum >= Cap) ? (sum - Cap) : sum`) or RTL `{flag << 8 | val}` encoding — eliminates `bvurem` hardware dividers in Bitwuzla and speeds up Fast Mode.
3. **Zero Dynamic-Index Event Array Writes**:
   - Never write `bankDirty[wb[i].idx & 7] |= ...` inside writeback loops (builds 27–41 deep SMT array store chains).
   - Compute per-bank scalar dirty masks via compile-time bank-templated helpers (`template <int B>`) and iterate active rows with `LLMCPP_FOR_EACH_BIT`.
4. **Symmetric Model-Side COI Modularity (`PreNext` + Disjoint `next_*` Helpers)**:
   - Factor `ph_next(in, q, t, d)` into one read-only `computePre(in, q, t, req)` returning `PreNext` followed by strictly **write-disjoint** `static inline void next_*` submodule/per-bank helpers (`nextPtrsCtrl`, `nextEntryValidBank<B>`, `nextEntryColdBank<B>`, chunkable `nextEntryHotChunk<B, R0, R1>`, `nextRabBufBank<B>`, `nextDeqGroupLane<B>`, etc.) with zero cross-helper RAW hazards.
   - `ph_next` simply composes them; formal COI slices call only the helper(s) driving their target registers, keeping Symex RSS under ~3 GB instead of 16+ GB OOM.
5. **Cold Power-On Zero-State Compatibility (`t = 0` before reset, added from pilot findings)**:
   - Verilator traces recorded with `--x-initial fast` (see `designs/xiangshan/testbench.cmd`) start at all-zero FF state at `t = 0` BEFORE reset is asserted (`reset` first rises at `t = 6` and deasserts at `t = 68` on XiangShan dumps).
   - Never default-initialize active-high reset-to-1 flags (`allow{true}`) or non-zero derived vectors (`deqPtrVec_1..7 = 1..7`) without gating Cycle-0 outputs (e.g., `bool initialized{}` set `true` on the first clock edge), and track any unreset pointer-vector initialization (e.g., `walkInit`/`walkingInit`) so the state relation holds from `t = 0` onward.

---

## 3. Formal State Map & Anti-False-PASS Rules (`formal/map_<Unit>.inc`)

1. **Inspect `formal/rtl_<Unit>.h` (`struct State`) BEFORE coding `<Unit>.h`**:
   - Align `Q` register semantics (including exact reset vs non-reset registers!) with RTL from the start so 1-Cycle Inductive SEC passes with **zero or minimal assumptions**.
2. **Generate large maps programmatically**:
   - For units with `>100` RTL registers (queues, ROB, MSHR, BPU), write a small Python script `formal/gen_map.py` to emit `formal/map_<Unit>.inc` cleanly across balanced slices (`1`–`4` entries per slice) using `.get_c<I>()` / `.mut_c<I>()`.
3. **Single-port / multi-port SRAM verification**:
   - For `Sram<T, N, MaxW, Tag>`, initialize and check via symbolic index `k = nondet_ushort() & (N - 1)` (zero depth cap!). If a unit reads `R` distinct SRAM addresses simultaneously in one cycle, initialize `R` independent symbolic indices `k_0 .. k_{R-1}`.
4. **Strict Anti-False-PASS Gate (`r2m/formal/dual/audit_map.py` MUST exit 0)**:
   - Every `reg_*` and `mem_*` field in `Rtl_<Unit>::State` MUST be mapped in `formal_map_to_rtl` AND checked via `FORMAL_ASSERT(...)` in `formal_check_state_slice`.
   - **Symmetric dead-state rule**: any `if (cond) FORMAL_ASSERT(...)` on a register in `formal_check_state_slice` MUST be paired with independent `nondet_*()` injection on `!cond` for that exact register in `formal_map_to_rtl` (asymmetric `rq = m` premise + gated `if (cond) assert` conclusion is **FORBIDDEN**!).
   - **FORBIDDEN**: ad-hoc `__ESBMC_assume` on inputs (only RTL-proven hardware contracts, audited separately).
   - `formal_check_state_equiv` MUST cover every slice `0 .. N_SLICES - 1`.
   - Every ESBMC slice MUST report `VERIFICATION SUCCESSFUL`, unwinding assertions enabled, and `remaining VCC > 0`.

---

## 4. Verification Compute Routing (`iprc-jump` vs `eda-04..10`)

- **Local dev host (`iprc-jump`, 16C / 60 GiB RAM)**:
  - Run LLM generation, Fast Mode `check.sh` + `rtl_inplace_dual.py`, `--prep-only` miter generation, and quick single-slice sanity checks (`ulimit -v 16777216`, max 2 parallel ESBMC jobs).
- **EDA compute cluster (`eda-04..10` via `login-inband` & `/nfs_global/S/houruyao/`)**:
  - **All full-unit / multi-unit / full-chip ESBMC slice sweeps** (BOOM 22/22 or XiangShan) MUST fan out across idle EDA nodes using `xargs -P 96` and the static `esbmc` binary on NFS (eliminates local RAM pressure and completes 500+ BOOM slices in ~10 minutes wall time).
