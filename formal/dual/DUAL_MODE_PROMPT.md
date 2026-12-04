# Dual-Mode Unit Generation Prompt Template (Fast Simulation ↔ Clang-SMT Formal SEC)

Drop-in system/task prompt rules for generating cycle-exact, bit-exact VeriMod unit models (`<Unit>.h`) and 1-Cycle Inductive SEC state maps (`formal/map_<Unit>.inc`) from scratch in a single pass — achieving **both** full native simulation speed (`~98%` of unrestricted `DArr` models) **and** first-try **Clang-SMT + Bitwuzla** formal proof with **zero `#if`/`#ifdef`** inside `<Unit>.h`.

---

## 1. Minimal Zero-`#ifdef` Structural Contract (`llmcpp_darr.h` + `llmcpp_dual.h`)

1. **Zero preprocessor conditionals & strict skeleton preservation in `<Unit>.h`**:
   - Never write `#if`, `#ifdef`, `#ifndef`, `#else`, or `#endif` in `<Unit>.h`. All Fast ↔ Formal lowering is encapsulated in `llmcpp_darr.h`, `llmcpp_dual.h`, `llmcpp_arith_dual.h`, and `chisel_util.h`.
   - Edit **ONLY inside the `>>>` and `<<<` skeleton markers**: NEVER rename or remove `using D = Q;`, `struct Tmp`, `kFrameV3`, `ph_state`, `ph_0..ph_k`, `ph_next`, `cycle()`, or `seq()` (required by `rtl_inplace_dual.py` and full-chip composition).
2. **Small mutable tables / queues / CAMs (`N <= 64`)**:
   - Use plain **`llmcpp::DArr<T, N>`** directly (no `SmallTab` / `UniqueTag` static banks required under Clang-SMT; `SmallTab<T, N, Tag>` also remains supported and lowers identically to plain `DArr`).
   - For **compile-time constant** indices, `q.tab[I]` and `d.tab.at(I) = val` work directly.
   - For **runtime dynamic** indices, read with `q.tab.get(i)` (or `q.tab[i]`) and write with **`d.tab.set(i, val)`** or zero-copy **`d.tab.update(i, [&](auto& e) { e.field = ...; })`** — avoid taking a raw mutable reference `auto& ref = d.tab.at(dyn_i);` (dynamic struct pointers prevent LLVM SROA from scalarizing `Q`).
3. **Large SRAMs / RegFiles (`N >= 64`, `<= MaxW` writes/cycle)**:
   - Use **`llmcpp::Sram<T, N, MaxW, UniqueTag>`** with a distinct empty tag struct per instance.
   - Read via `q.ram[idx]` / `q.ram.read(idx)`; write via `d.ram.write(idx, val)` (never exceed `MaxW` writes per cycle). Under Clang-SMT this lowers directly to an $O(1)$ `QF_ABV` SMT Array with zero depth cap.
4. **Compile-time bounded loops & sparse bitmask iteration**:
   - Represent per-entry 1-bit flags (`valid`, `busy`, `killed`, `rdy`, `p1`, `p2`, `exception`) as `uint16_t`/`uint32_t`/`uint64_t` bitmasks.
   - Iterate set bits exclusively with **`LLMCPP_FOR_EACH_BIT(idx, N, mask) { ... }`** (or `chisel::for_each_set`). Never write bare `while (m) { ctzll(m); m &= m-1; }`.
   - Bound tree / PLRU walks with compile-time constants (e.g., `for (unsigned lvl = 0; lvl < chisel::log2ceil(Ways); ++lvl)` instead of `while (node < Ways - 1)`), because `ll2smt.py` strictly rejects any un-unrolled loop.
5. **Wide GF(2) XOR-parity / tag-fold trees**:
   - Use **`llmcpp::XorFold<W>`** (`W ∈ {1, 2, 4, 8}`) instead of ad-hoc `__builtin_parityll` or manual shift-XOR trees so Bitwuzla cancels GF(2) terms structurally.
6. **Zero-WAR double-buffer discipline**:
   - Never copy-construct `DArr`, `Sram`, or `SmallTab`. Always read old cycle state from `q` and write next cycle state to `d` inside `ph_next(in, q, t, d)`.

---

## 2. Fast-Mode Performance Guardrails (CRITICAL — Avoid 2–3× Slowdowns!)

1. **NEVER copy large entry structs by value in hot loops**:
   - **BAD**: `const Q::SlotUop cur = q.slot_uop[i];` (copies a 100+ byte struct onto the stack on every slot every cycle).
   - **GOOD**: `const auto& cur = q.slot_uop[i];` (zero-copy `const T&` in Fast Mode; SROA-scalarized in Clang-SMT Mode).
2. **Hot/Cold SoA Split (Structure-of-Arrays) for Queues & CAMs**:
   - Keep hot per-cycle fields (`valid`/`busy`/`p1`/`p2` bitmasks, compact `prs1`/`prs2`/`br_mask` arrays) **separate** from cold 80–150 B payload structs (`SlotUop`, `RobUop`, `EntryUop`).
3. **Dirty-Minimal Writes & Idle Fast Paths**:
   - Only call `d.tab.set(i, ...)` / `d.tab.update(i, ...)` when slot `i` actually mutates.
   - Gate broadcast/CAM work on active inputs when semantically exact (`any_wakeup`, `any_br_resolve`, `any_mispred`) and iterate `LLMCPP_FOR_EACH_BIT(i, N, valid_mask)` to skip empty slots (~2× speedup).
4. **Symmetric Dead-State Bisimulation (Soundness Rule)**:
   - Whenever `formal_check_state_slice` guards a register with `if (valid_i) FORMAL_ASSERT(...)`, `formal_map_to_rtl` **MUST** initialize that RTL register to an **independent `nondet` garbage value** when `!valid_i` (NEVER `rq.reg = m.reg` unconditionally!):
     ```cpp
     // Premise (formal_map_to_rtl): agree on valid slots; inject independent nondet garbage on invalid slots!
     rq.reg_slots_i_p1 = valid_i ? m_p1_i : (nondet_uchar() & 1u);

     // Conclusion (formal_check_state_slice): assert equality on valid slots only
     if (next_valid_i) FORMAL_ASSERT(m_next_p1_i == rq.reg_slots_i_p1);
     ```
   - This lets Bitwuzla automatically prove the skipped field is truly dead in RTL.

---

## 2.5. XiangShan-Scale Large Multi-Write Units (`2,000–8,000+` FFs: ROB, RAB, LSQ, IssueQueue)

1. **Hardware-Faithful Bank Split + Bitplane SoA**:
   - Do not flatten a multi-write banked RTL structure into one monolithic 160- or 256-entry array (causes $W$-deep nested SMT array stores).
   - Mirror the RTL's physical banking (`bank = slot & (B-1)`, `row = slot >> log2(B)`):
     - Pack per-entry 1-bit flags (`valid`, `needFlush`, `mmio`, `vxsat`, `vls`) and narrow status (`fflags[5]`) into per-bank `uint32_t [NumBanks]` scalar bitplanes.
     - Put dispatch-only cold payloads in `NumBanks × llmcpp::Sram<Cold, Depth, 1, Tag<B>>` (`MaxW = 1`).
     - Put mutable hot fields in `NumBanks × llmcpp::DArr<Hot, Depth>` (using `get`/`set`/`update`).
2. **Zero Non-Power-of-Two Integer `%` or `/` (NO `% 160`, `% 320`, `/ 160`)**:
   - Implement ring-buffer `index`/`advance`/`distance` via branchless compare-subtract (`(sum >= Cap) ? (sum - Cap) : sum`) or RTL `{flag << 8 | val}` encoding — eliminates `bvurem` hardware dividers in Bitwuzla and speeds up Fast Mode.
3. **Zero Dynamic-Index Event Array Writes**:
   - Avoid `bankDirty[wb[i].idx & 7] |= ...` inside writeback loops; compute per-bank scalar dirty masks via compile-time bank-templated helpers (`template <int B>`) and iterate active rows with `LLMCPP_FOR_EACH_BIT`.
4. **Automatic Model-Side COI Pruning under Clang-SMT**:
   - Unlike legacy ESBMC, you **do not** need to artificially split `ph_next` into dozens of manual write-disjoint `next_*` COI helpers solely to fit in Symex RAM — Clang `-O2` DCE automatically retains only the exact backward cone of the active slice's assertions. Keep `ph_next` clean and readable!
5. **Cold Power-On Zero-State Compatibility (`t = 0` before reset)**:
   - Verilator traces recorded with `--x-initial fast` start at all-zero FF state at `t = 0` before `reset` rises. Never default-initialize active-high reset-to-1 flags (`allow{true}`) or non-zero pointer vectors without handling Cycle-0 cold-start behavior.

---

## 3. Formal State Map & Anti-False-PASS Rules (`formal/map_<Unit>.inc`)

1. **Inspect `formal/rtl_<Unit>.h` (`struct State`) BEFORE coding `<Unit>.h`**: align exact reset vs non-reset register semantics from the start.
2. **Generate large maps programmatically**: for units with `>100` RTL registers, emit `formal/map_<Unit>.inc` via a small script defining `kFormalStateSlices` (which `run_formal.py` automatically detects and fans out across cores).
3. **Single-port / multi-port SRAM verification**: for `Sram<T, N, MaxW, Tag>`, check universal equivalence with a symbolic index `unsigned k = nondet_uint() & (N - 1); FORMAL_ASSERT(rq.mem0[k] == mq.ram.read(k));` (exact `QF_ABV`, zero depth cap).
4. **Strict Anti-False-PASS Gate (`r2m/formal/dual/audit_map.py` MUST exit 0)**:
   - Every `reg_*` and `mem_*` field in `Rtl_<Unit>::State` MUST be mapped in `formal_map_to_rtl` AND checked via `FORMAL_ASSERT(...)` in `formal_check_state_slice`.
   - Symmetric dead-state rule enforced; no ad-hoc input `assume`s (only RTL-proven contracts).
   - Every Clang-SMT slice MUST report `VERIFIED` (`unsat`), `vacuity=sat`, `undef=0`, and zero CFG cycles.

---

## 4. Verification Compute Routing (`iprc-jump` vs `eda-04..10`)

- **Local dev host (`iprc-jump`, 16C / 60 GiB RAM)**:
  - Run LLM generation, Fast Mode `check.sh` + `rtl_inplace_dual.py`, and **default `--backend clang-smt` verification** for small/medium/BOOM-scale units (typical peak RSS is only **20–260 MiB/job**, so 8–16 parallel jobs run effortlessly locally).
- **EDA compute cluster (`eda-04..10` via `login-inband` & `/nfs_global/S/houruyao/`)**:
  - For **full XiangShan multi-unit / hundred-slice formal sweeps**: run `run_formal.py --prep-only --smt-only` on `iprc-jump` to emit `smt/*.smt2`, rsync `smt/` and `tools/bitwuzla` to `/nfs_global/S/houruyao/r2m/`, and fan out standalone `bitwuzla` via `xargs -P 128` across idle EDA nodes (zero Python/Clang dependency on `eda`, ~100–500 MiB/job).
