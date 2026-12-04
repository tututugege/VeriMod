# XiangShan (`kunminghu-v2`) Full `Rob` — Single-Switch Dual-Mode Formal Proof Showcase

This directory archives the complete **zero-`#ifdef`, Single-Switch Dual-Mode** rewrite and **full cold-start inductive formal equivalence proof** of the **XiangShan `kunminghu-v2` Reorder Buffer (`Rob`)** — **127,391 lines of `Rob.sv` (177,861 SV lines across 16 files), 246,464 Yosys cells, 7,410 flip-flops (18,139 state bits), 724+ inputs, and 303 top-level outputs (990 output bits)** — verified end-to-end with **ESBMC 8.8.0 + Bitwuzla 0.9.0** and signed off by **5 rounds of independent adversarial Codex red-team audits** (`PASS with Caveats`, zero unclosed gaps).

## Headline Results

| Metric | Result | Notes |
|---|---|---|
| **RTL Scale** | **7,410 FFs (18,139 bits), 303 outputs (990 bits)** | `Rob.sv` 127,391 lines (177,861 lines across 16 SV files), 246,464 Yosys cells |
| **Source Unification** | **0 `#if`/`#ifdef`, 0 `DArr<`, 0 `__builtin_*`, 0 `% 160`/`% 320`** | Single file [`Rob.h`](Rob.h) (2,554 lines), switching solely via `-DLLMCPP_FORMAL_MODE -DLLMCPP_DEPS_PROBE -DLLMCPP_FORMAL_ESBMC` |
| **Fast Mode — Verilator Traces** | **316 / 316 runs, 1,064,468 cycles, 0 failing** | Clean out-of-tree rebuild verified independently by Codex; ~0.8–1.0 μs/cycle isolated |
| **Formal Mode — Cold-Start Base Case (`t = 0 → 1`)** | **13 / 13 `init0_*` slices PASS** | Literal `Rob{}` + `Rtl_Rob::State::clear()`, `reset=1`; covers **303/303 outputs (990/990 bits)** + **7,410/7,410 FFs (18,139/18,139 bits)** (all 67 duplicate RTL register groups) + all 59 base-case `inv.*` assertions |
| **Formal Mode — Inductive Step (`t ≥ 1`, `reset ∈ {0,1}`)** | **104 / 104 slices PASS** | 87 `st_*` (**7,410/7,410 FFs, 18,139 bits**), 13 `out_*` (**303/303 outputs, 990 bits**), 3 `rst_*` (**317/317 sync-reset FFs, 870 bits**), 1 `inv_step_ptrs` (139 inductive `inv.*` assertions across all 144 `Rob::Q` members / 6,029 logical leaf fields) |
| **Wave 9 Total Scoreboard** | **117 / 117 PASS, 0 fail, 0 timeout, 0 vacuous** | `68,212` generated / `16,567` remaining non-trivial VCCs (`rem_vcc` ∈ `[1, 604]`); `--unwind 35` with unwinding assertions **enabled** (max observed iter `32 < 35`); **4.35 min** wall clock across `eda-06/09/10` (median `34.48s`, max `261.03s`) |
| **Cryptographic Hash Binding** | **256 local + 275 remote input + 234 remote output hashes, 0 mismatches** | Covers ESBMC binary, `run_shard.sh`, all `out/` & `out/gen/*`, all 117 `miter_*.cpp`, all 116 `rtl_Rob_*.h`, and all 117 `.log`/`.tsv` files ([`results/`](results/)) |
| **Independent Adversarial Audit** | **Codex `PASS with Caveats` (signed)** | 5-round audit trajectory [`codex_audit_wave5.md`](results/codex_audit_wave5.md) → [`codex_audit_wave9_pass.md`](results/codex_audit_wave9_pass.md) |

## Signed Theorem Boundary

For a single `Rob` instance starting from cold power-on zero state (`Rob{}` and `Rtl_Rob::State::clear()`, Cycle 0 `reset = 1`, subsequent cycles `reset ∈ {0, 1}`), under 2-state RTL semantics (Yosys `x → 0`, matching Verilator `--x-initial 0`) and architectural interface bounds (`< 160` on all 51 external `*_robIdx_value` input ports), `Rob.h` and `Rob.sv` are cycle-exact, bit-exact equivalent across all 7,410 FFs and all 303 outputs for all $t \ge 0$.

## Key Architectural Techniques Enabling 34.5s Median Proof Time on 7,410 FFs

1. **8-Bank Storage Split & Hot/Cold/Bitplane Separation**:
   - 160 `robEntries` split into 8 banks (`bank = slot & 7`, `row = slot >> 3 ∈ 0..19`):
     - Single-bit status & 5-bit `fflags` packed as 10 × 20-bit per-bank scalar bitplanes (`entry_valid/needFlush/mmio/vxsat/vls/ff0..4[8]`), dropping `st_stuck_cnt`/`st_csr_*` from >300s / 15.7 GB OOM to **0.5–2.1s Bitwuzla**;
     - 13 cold dispatch fields in `8 × Sram<ColdEntry, 20, 1>` (statically guaranteed $\le 1$ write/bank/cycle; exhaustively verified over 2,912 pointer/count combinations);
     - 4 hot mutable fields in `8 × SmallTab<HotEntry, 20>`.
   - 256 `rab.renameBuffer` entries in `8 × Sram<Rename, 32, 1>`; 64 `vtypeBuffer` entries in `4 × SmallTab<VType, 16>` + exact 1-cycle `SyncDataModuleTemplate` write pipeline (`vtW` + `vtWMask`) and write-to-read bypass.
2. **Symmetric Model-Side COI Modularity (`PreNext` + Disjoint `next_*` Helpers)**:
   - `ph_next(in, q, t, d)` reads immutable `const Q& q` and dispatches 19 disjoint `next_*` helpers with zero cross-helper RAW hazards.
   - Each formal COI slice invokes only the exact disjoint helper(s) driving its target registers, cutting Symex peak memory from 16 GB OOM to ~2.8 GB.
3. **Zero Hardware Dividers & Bank-Templated Event Masks**:
   - All `% 160` / `% 320` operations replaced with branchless compare-subtract (`index`, `advance`, `distance`, `wrapRob`).
   - Bank-templated `buildBankEventMask<B>` + `LLMCPP_FOR_EACH_BIT` eliminates dynamic-index SMT array write chains (>150× speedup on `st_entries_hot_*`).
4. **Exact Cold-Start State Relation**:
   - Two 1-bit flags (`walkInit`, `walkingInit`) capture the exact pre-first-redirect zero state of the 14 unreset `walkPtrVec_{1..7}_value` / `walkingPtrVec_{1..7}_value` FFs.
   - `dom(sym_init_rob_q) == {q | Inv(q)}` verified bit-for-bit across all 144 `Rob::Q` members (6,029 logical leaf fields).

## 10 Real Latent Hardware Corner-Case Bugs Caught by Formal Verification

Even though the baseline `Rob.h` passed **316 / 316** Verilator traces (`1,064,468` cycles, `0 failing`), ESBMC + Codex caught **10 genuine corner-case discrepancies**:
1. **`io_toVecExcpMod_logicPhyRegMap_0..5_bits_preg`**: RTL truncates to 7 bits (`& 0x7f`); baseline output 8 bits.
2. **`after(a, b)` circular pointer full wrap-around**: baseline returned `false` when `flag(a) != flag(b) && index(a) == index(b)`; Chisel `CircularQueuePtr.>` returns `true`.
3. **`hasWaitForward` clear condition**: baseline cleared only on commit; `Rob.sv` also clears when `walkingState && walkMask != 0`.
4. **`robEntries_*_stdWritebacked` idle promotion**: `Rob.sv` promotes `stdWritebacked <= 1` whenever `valid && needFlush`, even on event-free cycles.
5. **`robDeqGroup_*_dirtyFs` accumulation**: `Rob.sv` ORs `wflags` directly into `robDeqGroup.dirtyFs`, so `csr_dirty_fs` reads only `dirtyFs`.
6. **`SnapshotGenerator` flush/enq priority & `newEnqPtrQualified`**: strict `if (snapFlush & snapValid) ... else if (doEnq)` priority and raw `io_enq_req_0` / first valid `spec` latching.
7. **`ExceptionGen` tie-breaking + default `trigger=15`, `RenameBuffer` `vecLoadExcp_valid`, `mmio0..3` write-enable, and `RAB`/`VTypeBuffer` counter wrap**: binary tree tie-breaks toward right child; groups 0 & 3 hardwire `trigger = 4'hF`; `vecLoadExcp_valid` holds on `redirect && useSnap`.
8. **Unreset `rab.walk` / `vt.walk` on `reset = 1`** (caught when enabling unconstrained symbolic `reset`).
9. **Unreset `walkPtrVec_{1..7}` / `walkingPtrVec_{1..7}` before first redirect** (caught by Codex cold-start audit).
10. **`wb0[0/3].trigger` hardwired `4'hF` in `nextExcpS1Cur` & 7-bit `enqException.ftq`** (caught by Codex domain audit).

## Directory Layout

- [`Rob.h`](Rob.h) — Final zero-`#ifdef` Single-Switch Dual-Mode XiangShan `Rob` model.
- [`scripts/gen_dual_rob.py`](scripts/gen_dual_rob.py) — Generator for `Rob.h`.
- [`scripts/gen_slices_xs_rob.py`](scripts/gen_slices_xs_rob.py) — Generator & coverage auditor for all 117 COI + Cycle-0 base-case + inductive invariant slices.
- [`scripts/run_shard.sh`](scripts/run_shard.sh) — EDA cluster shard runner (`--unwind 35`, unwinding assertions enabled, input & output SHA-256 manifests).
- [`results/wave9_summary.tsv`](results/wave9_summary.tsv) — Full 117/117 PASS scoreboard.
- [`results/wave9_local_manifest.sha256`](results/wave9_local_manifest.sha256) & `results/manifest_eda-*.sha256` — Cryptographic input & output hash manifests.
- [`results/codex_audit_wave5.md`](results/codex_audit_wave5.md) .. [`results/codex_audit_wave9_pass.md`](results/codex_audit_wave9_pass.md) — Complete 5-round independent Codex red-team audit trail ending in signed `PASS with Caveats`.
