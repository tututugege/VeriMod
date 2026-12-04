# VeriMod Experiment Archive (`exp/`)

Curated experiment results, generated C++ models, timing breakdowns (separating **LLM API response latency** from **local compile/check execution**), token/cache statistics, and Verilator speedup comparisons.

---

## 1. RSD Full-Core Runs (59 Units, RV32IM+FP Out-of-Order Superscalar, Packed Ports)

Both runs generated all **59 / 59** units from scratch with **100% first-try unit pass rate** (zero failures, zero fix rounds) on the 24-test gate dump suite, followed by zero-copy whole-core composition (`tile_view.h`) and closed-loop cycle-exact verification on **33 tests** (`24 gate` + `9 bench`, totaling >22.8M cycles) and whole-process Verilator benchmarking (`VMain_Zynq_Wrapper`, best of 3).

### 1.1 Headline Comparison

| Metric | Run 1: GPT `gpt-6.2-sol` (`rsd_gpt_6.2_sol`) | Run 2a: Kimi `k3.1-pro` Initial (`rsd_kimi_k3.1_pro`) | Run 2b: Kimi `k3.1-pro` + Speed Round (10 slowest) |
|---|---|---|---|
| **Endpoint & Mode** | Packy relay (`/v1/responses`, `medium`, sticky `prompt_cache_key`) | Direct relay (`/v1/chat/completions`, no proxy) | Direct relay (`/v1/chat/completions`, no proxy) |
| **Workers** | 8 | 4 *(first 3 units in initial 8-worker burst)* | 4 |
| **Unit Pass Rate** | **59 / 59 (59 first-try)** | **59 / 59 (59 first-try)** | **59 / 59** (10 slowest optimized) |
| **Closed-Loop Gate (33 tests)** | 29 / 33 exact *(pre-`sv_dontcare` fix; 33/33 exact verified after removing `MemoryIssueStage` bubble skip)* | **33 / 33 exact RTL cycles** (`24/24 gate` + `9/9 bench`) | **33 / 33 exact RTL cycles** (`24/24 gate` + `9/9 bench`) |
| **Wall Clock** | **18.1 min** (`1,087 s`) | 67.2 min (`4,032 s`; 4-worker segment `3,391 s`) | ~49 min (10 units) |
| **Sum of Unit Times** | `8,217 s` (7.56x parallel eff.) | `14,795 s` | `10,032 s` *(9 submitted units)* |
| **Total API Calls** | **829** (`14.1` / unit) | 880 (`14.9` / unit) | 445 (`49.4` / unit) |
| **Total Input Tokens** | `24,455,546` | `40,350,434` | `33,323,651` |
| **Cache Hit Rate** | `72.23%` (`121/829` cold/miss calls) | **`91.22%`** (`63/880` cold/miss calls) | **`96.55%`** (`15/445` cold/miss calls) |
| **Uncached Input Tokens** | `6,792,078` | **`3,543,136`** (-48% vs GPT) | `1,149,124` |
| **Total Output Tokens** | **`264,033`** (`18,436` reasoning) | `571,116` (`245,845` reasoning) | `319,507` (`174,410` reasoning) |
| **Whole-Core Speed vs Verilator** | **~3.81x – 4.19x** (`~1,050 kHz`, pre-speed) | **2.67x** geomean (`~727 kHz`, 9/9 `OK`) | **3.43x** geomean (`~935 kHz`, 9/9 `OK`, +29%) |

### 1.2 Time Breakdown (API Response Latency vs. Local Compile/Check)

Measured from per-message microsecond timestamps in every unit trajectory (`T_llm_end - T_prev_tool_end` for LLM API wait; `T_tool_end - T_llm_end` for local command execution; `total_s - agent_wall_s` for independent post-agent verification):

| Run | Total Unit-Time Sum | **LLM API Wait** | **Local Compile & Checks** (`clang++`/`check.sh`/`speed.sh`/`lint3`) | **Local File/Grep Bash** | **Runner Independent Check** | API Latency (Mean / P50 / P90) |
|---|---:|---:|---:|---:|---:|---:|
| **RSD GPT** (59 units) | `8,217 s` | **`8,042.6 s` (97.9%)** | `110.2 s` (1.3%) | `8.1 s` (0.1%) | `56.0 s` (0.7%) | **9.70s / 4.87s / 26.60s** |
| **RSD Kimi Initial** (59 units) | `14,795 s` | **`14,672.6 s` (99.2%)** | `75.2 s` (0.5%) | `7.2 s` (0.05%) | `40.0 s` (0.3%) | **16.67s / 7.76s / 40.82s** |
| **RSD Kimi Speed** (9 submitted) | `10,032 s` | **`9,429.7 s` (94.0%)** | `483.1 s` (4.8%) | `109.3 s` (1.1%) | `10.0 s` (0.1%) | **21.19s / 11.32s / 50.96s** |

> **Key takeaway**: Local compilation, unit-trace checking across 24 traces, and independent verification account for **only 0.8%–2.1%** of initial generation time (and ~6% in speed rounds with repeated `speed.sh` profiling). **94%–99.2% of wall-clock time is pure LLM API response latency**, which scales directly with endpoint throughput and concurrency.

### 1.3 RSD Kimi Whole-Core Speedup (All 9 Benchmarks, Pre-Speed vs. Post-Speed)

| Benchmark | Cycles | Verilator (`VMain_Zynq_Wrapper`) | Kimi Initial | Kimi + Speed Round | Speedup (Post-Speed) | Exact |
|---|---:|---:|---:|---:|---:|---|
| `dhrystone` | 401,175 | 1.493 s (268.7 kHz) | 0.531 s (2.82x) | **0.411 s (975.3 kHz)** | **3.63x** | `OK` |
| `emb_edn` | 2,824,383 | 10.325 s (273.5 kHz) | 3.821 s (2.68x) | **2.940 s (960.6 kHz)** | **3.51x** | `OK` |
| `emb_aha-mont64` | 4,092,873 | 14.567 s (281.0 kHz) | 5.401 s (2.70x) | **4.170 s (981.4 kHz)** | **3.49x** | `OK` |
| `emb_statemate` | 1,630,364 | 6.169 s (264.3 kHz) | 2.257 s (2.72x) | **1.769 s (921.8 kHz)** | **3.49x** | `OK` |
| `emb_crc32` | 2,664,444 | 9.928 s (268.4 kHz) | 3.803 s (2.61x) | **2.881 s (925.0 kHz)** | **3.45x** | `OK` |
| `emb_matmult-int` | 3,295,512 | 12.204 s (270.0 kHz) | 4.529 s (2.70x) | **3.550 s (928.3 kHz)** | **3.44x** | `OK` |
| `coremark` | 948,340 | 3.456 s (274.4 kHz) | 1.329 s (2.60x) | **1.042 s (910.4 kHz)** | **3.32x** | `OK` |
| `emb_primecount` | 3,987,173 | 14.194 s (280.9 kHz) | 5.423 s (2.62x) | **4.280 s (931.6 kHz)** | **3.32x** | `OK` |
| `emb_ud` | 2,987,107 | 11.182 s (267.1 kHz) | 4.301 s (2.59x) | **3.400 s (878.6 kHz)** | **3.29x** | `OK` |
| **Geomean (9 bench)** | **22.8M** | **~272 kHz** | **2.67x (~727 kHz)** | **~935 kHz** | **3.43x** | **9/9 `OK`** |

Top isolated unit speedups achieved in Kimi's 10-unit speed round (`speed.sh`):
- `BranchPredictor`: `33.3 -> 7.8 ns/cycle` (**4.3x**)
- `DecodeStage`: `92.4 -> 24.2 ns/cycle` (**3.8x**)
- `FPExecutionStage`: `93.6 -> 28.3 ns/cycle` (**3.3x**)
- `WakeupLogic`: `52.7 -> 19.7 ns/cycle` (**2.7x**)
- `BypassController`: `27.5 -> 13.5 ns/cycle` (**2.0x**)
- `DCache`: `65.3 -> 50.6 ns/cycle` (**1.3x**), `RenameStage`: `27.0 -> 22.4 ns/cycle`, `IssueQueue`: `25.5 -> 21.4 ns/cycle`, `DispatchStage`: `25.7 -> 21.6 ns/cycle`

---

### 1.4 Single-Codebase Codex CLI Run + Full-Chip Clang-SMT Formal Proof (`rsd_codex_v3_formal58`, `58/59` VERIFIED)

Generated with the unified single-codebase runtime (`0 #ifdef`, `0 llmcpp_dual.h` across all 59 units) via OpenAI Codex CLI (`gpt-6.2-sol`) in **11.6 min** (`58/59` first-try; `IntegerIssueStage` completed after Plus quota hit), then verified end-to-end with Clang-SMT + Bitwuzla 0.11.1 (`reset=2`, vacuity-checked, `undef=0`):
- **Closed-Loop Gate & Speed (`VERIMOD_PGO=0`)**: **`59/59`** unit checks (`0 failing`), **`33/33` exact RTL cycles** (`24/24 gate` + `9/9 bench`, >22.8M cycles), **`3.68×` geomean speedup** vs Verilator `VMain_Zynq_Wrapper` (peak `1,079 kHz` on `emb_aha-mont64`, `1,067 kHz` on `dhrystone`, `998 kHz` on `coremark`).
- **Full-Chip Formal Coverage**: **`58 / 59` units (`140` slices) `VERIFIED` (`undef=0`)** — 100% of non-`MulDivUnit` units (`MulDivUnit` is `T4_ARITH` 32×32 Booth multiplier/divider). 53 units required **zero protocol assumptions**; 5 units (`ActiveList`, `DestinationRAM`, `IssueQueue`, `RegisterFile`, `WakeupLogic`) used minimal `RAM.sv:536` `XOR_DistributedMultiPortRAM` distinct-write-address assumptions (`formal/assumes/*.inc`).
- **Real Functional Bugs Caught by Formal (Missed by 24/24 Traces & 33/33 Full-Chip Benchmarks)**:
  1. `CSR_Unit`: omitted `MHPMCOUNTER3..6` (`0xb03..0xb06`) reads of `perfCounter_perfCounter` → fixed & `VERIFIED` (`12.2 s`, `K=4`).
  2. `ReplayQueue`: unconditionally zeroed `elp`/`nextELP` on push despite `RSD_ENABLE_ZICFILP` being enabled → fixed & `VERIFIED` (`15/15` slices, `K=4`, 0 assumes).
- Full per-unit table, models, gate, and speed logs: [`exp/rsd_codex_v3_formal58/formal_summary.md`](rsd_codex_v3_formal58/formal_summary.md).

---

## 2. BOOM v3 Full-Core Run (`boom_gpt_6.2_sol`, 22 Units, RV64GC Out-of-Order Superscalar)

Full generation of `MediumBoomV3Config` (`BoomTile`, **119,512 cells**, 2-wide out-of-order RV64GC superscalar core with TAGE+Loop BPD, non-blocking DCache/MSHR, LSU, PTW, ITLB/DTLB, and SoftFloat FPU) using **bounded `--fir-lines` partitioning** (`--fir-lines {circuit} 850 250 --cap 850 --whole FPUExeUnit`), which reduced the default cell-budget partition from **77 instances / 49 classes / 133 phase groups / 11,813 boundary output ports** down to **22 clean architectural units / 34 phase groups (-74%) / 3,813 boundary output ports (-68%)**.

### 2.1 Headline Metrics

| Metric | BOOM v3 GPT `gpt-6.2-sol` (`boom_gpt_6.2_sol`) |
|---|---|
| **Endpoint & Mode** | Packy relay (`https://slb-v1.api.fan/v1`, `/v1/responses`, `reasoning=medium`, sticky `prompt_cache_key`) |
| **Workers** | 8 |
| **Unit Pass Rate (111 gate traces)** | **22 / 22 (22 first-try, 0 failures, 0 fix rounds)** |
| **Closed-Loop Gate (136 tests, >26M cycles)** | Raw zero-touch: **135 / 136 exact** (`111/111 gate` + `24/25 bench`, `136/136 PASSED`) -> Post 1-line fix: **136 / 136 (100% exact RTL cycles)** |
| **Wall Clock** | **15.3 min** (`920 s`: `18:55:13 -> 19:10:33`) |
| **Sum of Unit Times** | `6,418 s` (**6.98x** parallel efficiency on 8 workers) |
| **Time Breakdown (Unit Sum)** | **LLM API Wait: `6,351.1 s` (99.0%)** · Local Compile/Check: `48.6 s` (0.8%) · Local Bash: `4.2 s` (0.1%) · Runner Independent Check: `14.0 s` (0.2%) |
| **API Latency (Mean / P50 / P90 / Max)** | `15.34 s` / `6.05 s` / `52.03 s` / `191.97 s` |
| **Total API Calls** | **414** (`18.8` / unit, only `25/414` cold calls) |
| **Total Input Tokens** | `26,942,418` (**87.24% cache hit**, `23,504,128` cached, **`3,438,290` uncached**) |
| **Total Output Tokens** | **`238,564`** (`14,737` reasoning) |
| **Generated Code Size** | `12,575` lines across 22 `*.h` models · `tile_view.h`: `4,309` lines · `.text`: **`253.8 KB`** (`g++` No-PGO) vs Verilator **`2,030.4 KB`** (**8.0x smaller**) |
| **Fair Whole-Core Speed (Both `g++ -O3 -march=native`, NO PGO)** | **7.33x** geomean (all 25 benchmarks) · **7.92x** geomean (20 long benchmarks ≥100k cycles, up to **9.02x**) |
| **Symmetric Both-PGO Speed (7-bench ablation, GCC PGO vs GCC PGO)** | **6.85x** geomean (`6.12x – 7.50x`; Verilator gains `1.23x` from PGO vs VeriMod `1.03x`) |

### 2.2 Generation Timeline & Per-Unit Token/Latency Breakdown (8 Workers, `18:55:13 -> 19:10:33`)

Sorted chronologically by worker start time (`+0s` = `18:55:13`, `+920s` = `19:10:33`):

| Unit | Window (`+s`) | Wall | API Wait | Local Chk | Calls | Input Tokens | Cache Hit | Uncached | Output (Reason) | C++ Lines | 1st Try |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `IssueUnitCollapsing_2` | `+0s..+153s` | 153s | 150.7s | 1.1s | 14 | 554,059 | 80.3% | 109,131 | 5,388 (450) | 336 | OK |
| `Rob` | `+0s..+194s` | 194s | 192.0s | 0.9s | 15 | 572,871 | 80.5% | 111,815 | 7,803 (380) | 438 | OK |
| `FpPipeline_glue` | `+0s..+288s` | 288s | 284.6s | 2.2s | 24 | 1,598,058 | 86.4% | 216,682 | 11,054 (1,723) | 447 | OK |
| `BoomMSHRFile` | `+0s..+312s` | 311s | 309.5s | 1.3s | 19 | 1,113,354 | 85.7% | 158,730 | 12,711 (453) | 719 | OK |
| `BranchPredictor` | `+0s..+323s` | 323s | 321.7s | 1.1s | 18 | 920,568 | 84.3% | 144,632 | 13,780 (293) | 794 | OK |
| `LSU_glue` | `+0s..+429s` | 428s | 425.2s | 1.6s | 17 | 1,198,210 | 86.4% | 163,458 | 18,212 (408) | 982 | OK |
| `FPUExeUnit` | `+0s..+550s` | 549s | 544.1s | 4.7s | 40 | 4,302,546 | 92.4% | 325,074 | 20,473 (3,493) | 631 | OK |
| `BoomCore_glue` | `+0s..+674s` | 674s | 651.0s | 17.9s | 36 | 4,515,114 | 93.0% | 317,994 | 27,324 (880) | 1,994 | OK |
| `IssueUnitCollapsing_1` | `+153s..+316s` | 163s | 161.9s | 1.0s | 15 | 605,094 | 80.9% | 115,622 | 5,896 (427) | 304 | OK |
| `BoomFrontend_glue` | `+194s..+787s` | 593s | 589.6s | 2.3s | 18 | 1,615,275 | 88.7% | 182,955 | 17,413 (386) | 812 | OK |
| `BoomTile_glue` | `+288s..+342s` | 53s | 51.9s | 1.0s | 10 | 275,516 | 72.8% | 74,812 | 1,425 (9) | 439 | OK |
| `ALUExeUnit_1` | `+312s..+629s` | 318s | 315.4s | 1.4s | 23 | 1,868,996 | 89.5% | 196,548 | 12,584 (1,299) | 501 | OK |
| `RenameStage` | `+316s..+504s` | 187s | 185.6s | 1.3s | 15 | 540,049 | 79.2% | 112,529 | 6,977 (412) | 421 | OK |
| `BoomNonBlockingDCache_glue` | `+323s..+620s` | 297s | 294.5s | 1.4s | 15 | 857,094 | 81.5% | 158,470 | 12,415 (316) | 738 | OK |
| `RenameStage_1` | `+342s..+716s` | 374s | 372.9s | 0.9s | 18 | 626,985 | 79.5% | 128,553 | 7,066 (473) | 331 | OK |
| `FetchTargetQueue` | `+429s..+592s` | 163s | 161.7s | 1.2s | 18 | 673,248 | 81.9% | 122,080 | 5,944 (167) | 329 | OK |
| `TLXbar_MasterXbar_...` | `+504s..+601s` | 98s | 96.2s | 0.6s | 11 | 451,519 | 78.5% | 97,215 | 3,268 (384) | 181 | OK |
| `ITLB` | `+550s..+800s` | 250s | 248.6s | 1.2s | 19 | 1,072,967 | 86.7% | 142,663 | 9,103 (671) | 389 | OK |
| `NBDTLB` | `+592s..+821s` | 229s | 227.6s | 1.2s | 18 | 775,334 | 83.0% | 131,750 | 9,125 (836) | 427 | OK |
| `CSRFile` | `+601s..+920s` | 319s | 315.4s | 2.4s | 23 | 1,423,952 | 87.2% | 182,096 | 12,498 (454) | 535 | OK |
| `PTW` | `+620s..+845s` | 225s | 224.0s | 0.9s | 14 | 681,103 | 81.9% | 123,535 | 8,661 (353) | 448 | OK |
| `ALUExeUnit_2` | `+629s..+858s` | 229s | 226.9s | 1.0s | 14 | 700,506 | 82.6% | 121,946 | 9,444 (470) | 379 | OK |
| **Total (22 units)** | **920s wall** | **6418s** | **6351.1s (99.0%)** | **48.6s (0.8%)** | **414** | **26,942,418** | **87.24%** | **3,438,290** | **238,564 (14,737)** | **12,575** | **22/22** |

### 2.3 Root-Cause Record of the Single Unseen-Benchmark Discrepancy (`emb_aha-mont64`)

- **Raw zero-touch closed-loop gate**: **136 / 136 `PASSED`**, **135 / 136 exact RTL cycles** (`111/111 gate` + `24/25 bench`). Only `emb_aha-mont64` finished early by 0.96% (`1,318,425` vs RTL `1,331,225` cycles).
- **Isolated localization**: Replaying all 1,331,226 cycles of `emb_aha-mont64` across all 22 units showed **21 / 22 units had 0 mismatches**. Only `BranchPredictor` diverged at cycle `14,345` by 1 bit (`io_resp_f3_meta_0` bit 56, `alt_differs[3]`), causing `io_resp_f3_preds_3_taken` to diverge at cycle `14,362`.
- **Root cause (Chisel `DontCare` leak into TAGE `wrbypass`)**: In BOOM's `tage.scala:248`, `s1_update_taken := DontCare` is only assigned when `provider == table`, while `TageTable`'s `wrbypass` writes all 4 lanes unconditionally on any mask hit. FIRRTL lowered `s1_update_taken` (`TageBranchPredictorBank.sv:751`) to unconditionally broadcast `cfi_idx_valid && cfi_idx == lane && cfi_taken` to all 6 TAGE tables. GPT's `BranchPredictor.h:495` already broadcast `old_ctrs` to all 6 tables for `wrbypass`, but left `wr.taken = 0` on non-provider tables, decrementing lane 3's cached `wrbypass` counter when another lane updated the same row in table 1.
- **Fix & verification**: Adding 1 line (`wr.taken = (up.cfi_valid && up.taken) ? chisel::onehot(up.cfi_idx) : 0;` — archived in `exp/boom_gpt_6.2_sol/BranchPredictor_dontcare_fix.patch`) eliminated all mismatches across all 1,331,226 cycles of `emb_aha-mont64` (`0 failing`) and brought closed-loop verification to **136 / 136 (100% exact RTL cycles)**.

### 2.4 Fair Whole-Core Speed Comparison vs. Verilator `VBoomTile` (No-PGO & Symmetric PGO)

All benchmarks measured on AMD Ryzen 9 9950X3D (32 KB L1I), best of 3 runs, on the **136/136 cycle-exact** model (zero speed-optimization rounds). **Primary fair baseline**: both Verilator `VBoomTile` and VeriMod C++ compiled with identical `g++ -O3 -std=c++20 -march=native` (**no PGO** on either side).

| Benchmark | Cycles | Verilator (`g++` No-PGO) | VeriMod (`g++` No-PGO) | Fair Speedup (No-PGO) | Exact |
|---|---:|---:|---:|---:|---|
| `mm` | 260,121 | 4.070 s (63.9 kHz) | **0.451 s (576.4 kHz)** | **9.02x** | `OK` |
| `emb_nettle-aes` | 2,390,041 | 35.677 s (67.0 kHz) | **4.137 s (577.8 kHz)** | **8.62x** | `OK` |
| `emb_edn` | 1,856,537 | 29.745 s (62.4 kHz) | **3.460 s (536.5 kHz)** | **8.60x** | `OK` |
| `emb_crc32` | 2,803,737 | 43.115 s (65.0 kHz) | **5.032 s (557.1 kHz)** | **8.57x** | `OK` |
| `emb_wikisort` | 606,745 | 9.630 s (63.0 kHz) | **1.149 s (528.0 kHz)** | **8.38x** | `OK` |
| `emb_matmult-int` | 2,473,497 | 37.890 s (65.3 kHz) | **4.555 s (543.1 kHz)** | **8.32x** | `OK` |
| `emb_huffbench` | 2,246,681 | 35.380 s (63.5 kHz) | **4.253 s (528.2 kHz)** | **8.32x** | `OK` |
| `emb_st` | 137,753 | 2.166 s (63.6 kHz) | **0.261 s (527.8 kHz)** | **8.30x** | `OK` |
| `emb_cubic` | 1,679,385 | 26.029 s (64.5 kHz) | **3.136 s (535.5 kHz)** | **8.30x** | `OK` |
| `emb_nettle-sha256` | 2,178,073 | 33.297 s (65.4 kHz) | **4.016 s (542.4 kHz)** | **8.29x** | `OK` |
| `emb_ud` | 2,361,369 | 36.909 s (64.0 kHz) | **4.560 s (517.8 kHz)** | **8.09x** | `OK` |
| `emb_statemate` | 1,188,889 | 18.741 s (63.4 kHz) | **2.337 s (508.6 kHz)** | **8.02x** | `OK` |
| `rsort` | 230,937 | 3.756 s (61.5 kHz) | **0.472 s (489.1 kHz)** | **7.96x** | `OK` |
| `emb_aha-mont64` | 1,331,225 | 19.388 s (68.7 kHz) | **2.456 s (542.1 kHz)** | **7.89x** | `OK` |
| `emb_primecount` | 2,053,657 | 31.223 s (65.8 kHz) | **4.005 s (512.8 kHz)** | **7.80x** | `OK` |
| `emb_nbody` | 558,105 | 8.657 s (64.5 kHz) | **1.123 s (497.2 kHz)** | **7.71x** | `OK` |
| `coremark` | 456,217 | 7.125 s (64.0 kHz) | **0.926 s (492.9 kHz)** | **7.70x** | `OK` |
| `qsort` | 284,697 | 4.272 s (66.6 kHz) | **0.556 s (512.2 kHz)** | **7.69x** | `OK` |
| `dhrystone` | 118,297 | 1.937 s (61.1 kHz) | **0.272 s (434.5 kHz)** | **7.11x** | `OK` |
| `spmv` | 59,417 | 0.997 s (59.6 kHz) | **0.146 s (405.7 kHz)** | **6.81x** | `OK` |
| `multiply` | 28,697 | 0.433 s (66.3 kHz) | **0.064 s (447.4 kHz)** | **6.75x** | `OK` |
| `median` | 15,385 | 0.262 s (58.7 kHz) | **0.046 s (334.4 kHz)** | **5.69x** | `OK` |
| `emb_minver` | 537,625 | 8.671 s (62.0 kHz) | **1.816 s (296.1 kHz)** | **4.78x** | `OK` |
| `towers` | 7,705 | 0.145 s (53.1 kHz) | **0.032 s (241.1 kHz)** | **4.54x** | `OK` |
| `vvadd` | 5,145 | 0.098 s (52.5 kHz) | **0.025 s (203.0 kHz)** | **3.87x** | `OK` |
| **Geomean (20 long ≥100k)** | **25.8M** | **~64 kHz** | **~510 kHz** | **7.92x** | **20/20 `OK`** |
| **Geomean (all 25)** | **25.9M** | — | — | **7.33x** | **25/25 `OK`** |

#### Symmetric PGO Ablation (7 Representative Benchmarks, `-Werror=missing-profile` on Both GCC-PGO Builds)

Both `VBoomTile` PGO and `VeriMod` PGO trained on the exact same 3 benchmarks (`coremark`, `dhrystone`, `emb_aha-mont64`):

| Benchmark | `V_noPGO` (`2,030 KB`) | `V_gPGO` (`2,101 KB`) | Verilator PGO Gain | `VeriMod g++` No-PGO (`254 KB`) | **Fair Both No-PGO (`g++`)** | `VeriMod g++` PGO (`275 KB`) | **Fair Both GCC-PGO** | `VeriMod clang` No-PGO (`220 KB`) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| `coremark` | 7.125s | 5.999s | 1.19x | 0.926s | **7.70x** | 0.911s | **6.58x** | 0.928s (7.68x) |
| `dhrystone` | 1.937s | 1.653s | 1.17x | 0.272s | **7.11x** | 0.270s | **6.12x** | 0.264s (7.34x) |
| `emb_aha-mont64` | 19.388s | 15.636s | 1.24x | 2.456s | **7.89x** | 2.366s | **6.61x** | 2.467s (7.86x) |
| `emb_crc32` | 43.115s | 35.791s | 1.20x | 5.032s | **8.57x** | 4.772s | **7.50x** | 5.445s (7.92x) |
| `emb_edn` | 29.745s | 22.663s | 1.31x | 3.460s | **8.60x** | 3.369s | **6.73x** | 3.546s (8.39x) |
| `emb_nettle-aes` | 35.677s | 28.346s | 1.26x | 4.137s | **8.62x** | 4.009s | **7.07x** | 4.326s (8.25x) |
| `mm` | 4.070s | 3.307s | 1.23x | 0.451s | **9.02x** | 0.442s | **7.48x** | 0.472s (8.63x) |
| **Geomean (7)** | `1.00x` | — | **1.23x** | — | **8.19x** | — | **6.85x** | **8.00x** |

> **Key takeaway**: Because Verilator's `.text` is **8x larger** (`2.03 MB` vs `254 KB`), Verilator gains `+23%` from PGO while compact VeriMod code only gains `+3%`. Defaulting `VERIMOD_PGO=0` in `flow/gate.sh` ensures clean, apples-to-apples **No-PGO vs. No-PGO** reporting (`7.33x` all-25 / `7.92x` long-20 geomean on BOOM), while symmetric Both-PGO still delivers **`6.85x`**.

### 2.5 Out-of-Distribution Full Linux 5.15.170 Boot Verification (`OpenSBI v1.2 + Linux 5.15.170 + BusyBox`)

To test deep out-of-distribution generalization beyond bare-metal ISA/benchmark traces, the unmodified `boom_gpt_6.2_sol` composed tile (`gate_fixed`, **zero Linux-specific edits**) was booted with a full RV64GC Linux stack using a standalone pure-C++ TileLink-C SoC harness (`exp/boom_gpt_6.2_sol/linux_boot/linux_harness.h`, `boom.dts`: 256 MB DRAM @ `0x80000000`, BootROM @ `0x10000`, CLINT `riscv,clint0` @ `0x02000000`, NS16550A UART @ `0x10020000` matching `BoomTile`'s hardware PMA).

> **Zero-shot OOD stress**: BOOM's 111-test unit/gate dump suite contained **zero Sv39 virtual-memory (`rv64*-v-*`) tests** and **zero CLINT timer/IPI interrupt tests**. All M/S/U privilege transitions, 8-region PMP enforcement, Sv39 3-level page-table walks (`PTW` / `ITLB` / `NBDTLB`), CLINT timer interrupts, initramfs unpacking, and multi-process glibc/BusyBox user space worked on the first attempt purely from RTL modeling.

| Metric | Value |
|---|---|
| **Software Stack** | OpenSBI v1.2 (`fw_jump.bin`, 163 KB) + Linux `5.15.170` (`Image`, 1.97 MB, `rv64imafdc`, Sv39) + Buildroot `2024.02.9` glibc/BusyBox initramfs (`rootfs.cpio`, 5.30 MB) |
| **Compiler** | `clang++ -O3 -std=c++20 -march=native -mllvm -inline-threshold=1000` (No-PGO) |
| **`Freeing initrd memory` (5.3 MB unpacked)** | ~85M cycles |
| **Enter User Space (`Run /init as init process`)** | ~92M cycles |
| **Reach `rv64 login:` (after `seedrng`, `syslogd`, `klogd`, `sysctl`, `rcS`)** | **`209,491,982` cycles** (~575 s / 9.6 min) |
| **Auto-Login `root` -> Interactive `# ` Shell** | **`219,094,116` cycles** (~601 s / 10.0 min) |
| **Complete Shell Smoke Suite (`uname -a`, `/proc/cpuinfo`, `free -m`, `ls /`)** | **`234,051,694` cycles** |
| **Total Simulated Cycles / Wall Time / Speed** | **`234,351,695` cycles** in **`643.42 s`** (**`364.2 kHz`**, `2,745.5 ns/cycle`; Verilator `VBoomTile` @ ~64 kHz would take ~61 min) |
| **Status** | **PASS (`0` panics, `0` crashes)** — full serial transcript archived in `exp/boom_gpt_6.2_sol/linux_boot/boot_log.txt` |

Key excerpt from the verified serial console output (`exp/boom_gpt_6.2_sol/linux_boot/boot_log.txt`):

```text
rv64 login: root
login[55]: root login on 'ttyS0'
# uname -a; cat /proc/cpuinfo; free -m; ls /; echo BOOM_LINUX""_BOOT_SUCCESS
Linux rv64 5.15.170 #1 Sat Nov 14 10:32:37 CST 2026 riscv64 GNU/Linux
processor	: 0
hart		: 0
isa		: rv64imafdc
mmu		: sv39
uarch		: ucb-bar,boom0

              total        used        free      shared  buff/cache   available
Mem:            248           5         237           0           7         234
Swap:             0           0           0
bin      init     linuxrc  opt      run      tmp
dev      lib      media    proc     sbin     usr
etc      lib64    mnt      root     sys      var
BOOM_LINUX_BOOT_SUCCESS
```

### 2.6 BOOM v3 Three-Way Agent/Model Comparison (`Antigravity + Gemini 4 Neon` Zero-Touch `136/136` + Linux Boot)

Full 22-unit BOOM v3 generation was also evaluated on **Antigravity (`run_workflow`, 8 parallel `Gemini 4 Neon` workers, Ultra quota / \$0 paid API)** (`exp/boom_agy_gemini_4_neon/`) and **Official Codex CLI `0.173.0`** (4 Plus + 4 Packy hybrid workers).

| Metric | `boom_gpt_6.2_sol` (`mini-SWE` + GPT 6.2-sol, Packy) | `boom_codex_v2` (Codex CLI `0.173.0`, 4 Plus + 4 Packy) | **`boom_agy_gemini_4_neon` (Antigravity + Gemini 4 Neon, 8x Ultra)** |
|---|---|---|---|
| **Unit First-Try Pass Rate** | 22 / 22 (100%) | 22 / 22 (100%) | **22 / 22 (100%, 0 fix rounds)** |
| **Closed-Loop Functional Pass (136 tests)** | 136 / 136 PASS | 136 / 136 PASS | **136 / 136 PASS** |
| **Closed-Loop Zero-Touch Exact RTL Cycles** | 135 / 136 *(136/136 after 1-line fix)* | 129 / 136 *(7 bench drift)* | **136 / 136 (100% zero-touch exact!)** |
| **Fair No-PGO Speedup (Long 20 vs `VBoomTile`)** | **7.92x** (`g++` + inplace) | 7.33x (`clang` + inplace) | **7.66x** (`clang` + inplace, `7.24x–8.11x`, peak `518.5 kHz`; `7.38x` w/o inplace) |
| **Native Binary Size (`.text` / `.bss`)** | 283 KB / 282 KB | 275 KB / 383 KB | 330 KB / **192 KB** (smallest Tile state) |
| **Generated C++ Lines** | 12,575 | 12,330 | 17,278 |
| **Wall Clock (8 workers)** | **15.3 min** | 40.7 min *(Packy relay bottleneck)* | **26.4 min** (`1,584 s`, `7.04x` parallel eff.) |
| **Paid API Cost** | 3.44M in / 238.6k out | 1.39M in / 75.6k out *(Plus handled 17/22)* | **\$0 (Antigravity Ultra quota)** |
| **Zero-Touch Full Linux 5.15.170 Boot** | **PASS** *(234.4M cyc, `643.4 s` / `364.2 kHz`)* | Blocked on CLINT PMA + Sv39 | **PASS (0 human edits!)** *(234.8M cyc, **`498.2 s` / `471.2 kHz`**, +29% faster!)* |

> **Key engineering takeaways**:
> 1. **`boom_agy_gemini_4_neon` is the first zero-touch `136/136` exact BOOM model AND zero-touch Linux 5.15.170 booter** — zero lines edited across all 22 generated headers, reaching `rv64 login:` at cycle `209,811,487` (+0.15% vs `boom_gpt_6.2_sol`'s `209,491,982`), logging in as `root`, and running `uname -a`, `/proc/cpuinfo`, `free -m`, and `ls /` in **8.3 min (`471.2 kHz`)** (archive: `exp/boom_agy_gemini_4_neon/linux_boot/boot_log.txt`).
> 2. **Framework fix triggered by Gemini's C++ style**: Gemini declared `llmcpp::DArr<BtbMetaRow, kBtbSets> btb_meta[2]` (C arrays of `DArr`) in `BranchPredictor::Q`, exposing a bug in `tools/rtl_inplace.py` that misclassified `DArr<...>[N]` as scalar `DArr`. Fixing `rtl_inplace.py` to keep top-level array bounds for GEP soundness while expanding per-element `DArrSync` enabled full `inplace` optimization with **136/136 exact RTL cycles** and lifted long-20 No-PGO speedup from `7.38x -> 7.66x`.

---

## 3. XiangShan Hardest-Unit Probes (`Rob_glue` & `NewCSR`, 114 Traces / >1M Cycles)

Evaluated on XiangShan `DefaultConfig` (8-wide flagship) before migrating the XiangShan target from `kunminghu-v3` to `kunminghu-v2` (`3624cdc`) due to v3 vector-path instability.

| Probe | Model & Relay | Result (114 traces) | Wall Time | **LLM API Wait** | **Local Check/Bash** | API Latency (Mean/P50/P90) | Calls | Cache Hit | Uncached In | Output | `speed.sh` |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `Rob_glue` | Kimi `k3.1-pro` (`NEW_API`) | **114/114, 0 failing** | 1,190.2 s | 1,062.5 s (89.3%) | 127.7 s (10.7%) | 12.4 / 7.6 / 27.1 s | 86 | **98.4%** | **304.6k** | 100.9k | 3,981.5 ns/cyc |
| `NewCSR` | Kimi `k3.1-pro` (`NEW_API`) | **114/114, 0 failing** | 1,139.0 s | 1,114.1 s (97.8%) | 24.9 s (2.2%) | 14.5 / 9.3 / 28.0 s | 77 | **98.1%** | **297.2k** | 49.3k | **107.6 ns/cyc** |
| `Rob_glue` | GPT `gpt-6.2-sol` (`NEW_API`, 47 retries) | **114/114, 0 failing** *(wall hit)* | 1,843.9 s | 1,809.2 s (98.1%) | 34.7 s (1.9%) | 29.7 / 23.4 / 68.0 s | 61 | 55.9% | 3,119.7k | 31.7k | **1,146.1 ns/cyc** |
| `Rob_glue` | GPT `gpt-6.2-sol` (Packy relay, `prompt_cache_key`) | **114/114, 0 failing** (`Submitted`) | **702.9 s** | **684.8 s (97.4%)** | **18.1 s (2.6%)** | **13.2 / 6.5 / 26.2 s** | **52** | **93.7%** | **374.7k** | **25.8k** | **1,243.3 ns/cyc** |

> **Key takeaway**: Adding sticky `prompt_cache_key` + using a stable relay (Packy) cut `Rob_glue` uncached input by **88%** (`3.12M -> 375k`), raised cache hit rate from **55.9% -> 93.7%**, and sped up wall time by **2.62x** (`1,844s -> 703s`). Compared to Kimi on `Rob_glue`, GPT followed `AGENT_GUIDE.md` Rule A/B (bitmask sparse `DArr` updates) on the first try, yielding **3.2x–3.5x faster** isolated simulation speed (`1,146–1,243 ns/cycle` vs `3,982 ns/cycle`).

---

## 4. Directory Layout

- `exp/rsd_codex_v3_formal58/` — Single-codebase (`0 #ifdef`) Codex CLI RSD run + **`58/59` (`140` slices) Clang-SMT formal proof**: `formal_summary.{md,json}`, `results.jsonl`, `gate.txt` (`33/33 PASS`), `speed.txt` (`3.68x` No-PGO), and all 59 verified `models/*.h`
- `exp/rsd_gpt_6.2_sol/` — GPT `gpt-6.2-sol` RSD run: `summary.json`, `results.jsonl`, `gate.txt`, `speed.txt`, and all 59 generated `models/*.h`
- `exp/rsd_kimi_k3.1_pro/` — Kimi `k3.1-pro` RSD run (initial + 10-unit speed round): `summary.json`, `results_initial.jsonl`, `results_speed.jsonl`, `gate_{pre,post}_speed.txt`, `speed_{pre,post}_speed.txt`, `speed_before.txt`, and all 59 post-speed `models/*.h`
- `exp/boom_gpt_6.2_sol/` — GPT `gpt-6.2-sol` BOOM v3 run (22-unit `--fir-lines` partition): `summary.json`, `progress.txt`, `results.jsonl`, `gate_raw.txt` (`135/136`), `gate_fixed.txt` (`136/136`), `BranchPredictor_dontcare_fix.patch`, `speed_fair_nopgo.txt`, `speed_sym_pgo.txt`, all 22 verified `models/*.h`, and `linux_boot/` (full Linux 5.15.170 boot `boot_log.txt`, `linux_harness.h`, `boom.dts`, `summary.json`)
- `exp/boom_agy_gemini_4_hydrogen_formal20/` — Antigravity + Gemini 4 Hydrogen (`model=flash`) 8-parallel BOOM v3 run + **formal-guided auto-repair (`20/20` non-SoftFloat units / `78` slices Clang-SMT `VERIFIED`, `undef=0`, `136/136` exact RTL cycles)**: `formal_summary.{md,json}`, `formal_repair_results.json`, `results.jsonl`, `progress.txt`, `gate_{raw,fixed}.txt`, `speed_raw.txt` (`5.19x` No-PGO), `chip_cycles_post_formal.txt`, and all 22 `models/*.h`
- `exp/boom_agy_gemini_4_neon/` — Antigravity + Gemini 4 Neon 8-parallel BOOM v3 run (**zero-touch `136/136` exact** + **zero-touch Linux 5.15.170 boot at `471.2 kHz`**): `summary.json`, `progress.txt`, `results.jsonl`, `gate_no_inplace.txt`, `speed_no_inplace.txt`, `inplace_plan.json`, all 22 unmodified `models/*.h`, and `linux_boot/` (`boot_log.txt`, `summary.json`)
- `exp/xiangshan_v3_unit_probes/` — XiangShan `Rob_glue` & `NewCSR` probe comparison (`summary.json`)
