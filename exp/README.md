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

## 2. XiangShan Hardest-Unit Probes (`Rob_glue` & `NewCSR`, 114 Traces / >1M Cycles)

Evaluated on XiangShan `DefaultConfig` (8-wide flagship) before migrating the XiangShan target from `kunminghu-v3` to `kunminghu-v2` (`3624cdc`) due to v3 vector-path instability.

| Probe | Model & Relay | Result (114 traces) | Wall Time | **LLM API Wait** | **Local Check/Bash** | API Latency (Mean/P50/P90) | Calls | Cache Hit | Uncached In | Output | `speed.sh` |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `Rob_glue` | Kimi `k3.1-pro` (`NEW_API`) | **114/114, 0 failing** | 1,190.2 s | 1,062.5 s (89.3%) | 127.7 s (10.7%) | 12.4 / 7.6 / 27.1 s | 86 | **98.4%** | **304.6k** | 100.9k | 3,981.5 ns/cyc |
| `NewCSR` | Kimi `k3.1-pro` (`NEW_API`) | **114/114, 0 failing** | 1,139.0 s | 1,114.1 s (97.8%) | 24.9 s (2.2%) | 14.5 / 9.3 / 28.0 s | 77 | **98.1%** | **297.2k** | 49.3k | **107.6 ns/cyc** |
| `Rob_glue` | GPT `gpt-6.2-sol` (`NEW_API`, 47 retries) | **114/114, 0 failing** *(wall hit)* | 1,843.9 s | 1,809.2 s (98.1%) | 34.7 s (1.9%) | 29.7 / 23.4 / 68.0 s | 61 | 55.9% | 3,119.7k | 31.7k | **1,146.1 ns/cyc** |
| `Rob_glue` | GPT `gpt-6.2-sol` (Packy relay, `prompt_cache_key`) | **114/114, 0 failing** (`Submitted`) | **702.9 s** | **684.8 s (97.4%)** | **18.1 s (2.6%)** | **13.2 / 6.5 / 26.2 s** | **52** | **93.7%** | **374.7k** | **25.8k** | **1,243.3 ns/cyc** |

> **Key takeaway**: Adding sticky `prompt_cache_key` + using a stable relay (Packy) cut `Rob_glue` uncached input by **88%** (`3.12M -> 375k`), raised cache hit rate from **55.9% -> 93.7%**, and sped up wall time by **2.62x** (`1,844s -> 703s`). Compared to Kimi on `Rob_glue`, GPT followed `AGENT_GUIDE.md` Rule A/B (bitmask sparse `DArr` updates) on the first try, yielding **3.2x–3.5x faster** isolated simulation speed (`1,146–1,243 ns/cycle` vs `3,982 ns/cycle`).

---

## 3. Directory Layout

- `exp/rsd_gpt_6.2_sol/` — GPT `gpt-6.2-sol` RSD run: `summary.json`, `results.jsonl`, `gate.txt`, `speed.txt`, and all 59 generated `models/*.h`
- `exp/rsd_kimi_k3.1_pro/` — Kimi `k3.1-pro` RSD run (initial + 10-unit speed round): `summary.json`, `results_initial.jsonl`, `results_speed.jsonl`, `gate_{pre,post}_speed.txt`, `speed_{pre,post}_speed.txt`, `speed_before.txt`, and all 59 post-speed `models/*.h`
- `exp/xiangshan_v3_unit_probes/` — XiangShan `Rob_glue` & `NewCSR` probe comparison (`summary.json`)
