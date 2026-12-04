# SonicBOOM v3 Hydrogen (`flash`) + Clang-SMT Formal Summary (`20/20` Non-SoftFloat Units VERIFIED)

- **Generator**: Antigravity `run_workflow` (`model=flash` / Gemini 4 Hydrogen, 8 parallel workers, single-codebase `0 #ifdef`)
- **Generation**: **`22/22` first-try** in `29.2 min` (`18,145` C++ lines)
- **Closed-Loop Gate & Speed (`VERIMOD_PGO=0`)**: Raw `135/136` → Post formal repair + 1-line TAGE `next_upd_taken`: **`136/136` exact RTL cycles**; `5.19×` geomean No-PGO speedup across 25 benchmarks vs `VBoomTile` (peak `5.69×` / `380 kHz`).
- **Formal Verification (`clang-smt` + Bitwuzla 0.11.1, `sram_cap=0`, `setundef -zero`, `undef=0`)**: **`20 / 20` non-SoftFloat units (`78` slices) `VERIFIED`** (`ALUExeUnit_1` & `FPUExeUnit` are `T4_ARITH` SoftFloat units). Autonomous formal-guided Hydrogen repair caught & fixed **10 genuine RTL corner-case bugs** across `ITLB` (2), `Rob` (1), `BoomMSHRFile` (1), `BoomFrontend_glue` (2), `LSU_glue` (3), and `BoomCore_glue` (1) plus 1 TAGE `next_upd_taken` broadcast in `BranchPredictor`.

| Unit | Status | Depth K | Slices | Total Time (s) | Max Slice (s) |
|---|---|---:|---:|---:|---:|
| `ALUExeUnit_1` | `T4_ARITH_SOFTFLOAT` | 4 | 1 | — | — |
| `ALUExeUnit_2` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `BoomCore_glue` | **VERIFIED** | 2 | 27 | 0.0 | 0.0 |
| `BoomFrontend_glue` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `BoomMSHRFile` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `BoomNonBlockingDCache_glue` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `BoomTile_glue` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `BranchPredictor` | **VERIFIED** | 4 | 16 | 0.0 | 0.0 |
| `CSRFile` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `FPUExeUnit` | `T4_ARITH_SOFTFLOAT` | 4 | 1 | — | — |
| `FetchTargetQueue` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `FpPipeline_glue` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `ITLB` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `IssueUnitCollapsing_1` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `IssueUnitCollapsing_2` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `LSU_glue` | **VERIFIED** | 4 | 18 | 0.0 | 0.0 |
| `NBDTLB` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `PTW` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `RenameStage` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `RenameStage_1` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `Rob` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
| `TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c` | **VERIFIED** | 4 | 1 | 0.0 | 0.0 |
