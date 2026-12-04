# VeriMod: generate a fast, cycle-exact, formally verified C++ model of an RTL design, unit by unit

The design is cut into units; an LLM agent writes each unit's C++ against per-cycle traces recorded from the RTL; the composed C++ design must then finish every test in exactly the RTL's cycles — and can be formally proven bit-exact against SystemVerilog RTL for all cycles $t \ge 0$ via the built-in **Clang/LLVM → SMT-LIB2 → Bitwuzla** equivalence framework (`formal/`). Everything design-specific lives in `designs/<name>/`; everything else is shared across designs.

```bash
./verimod rsd all          # inputs, setup, prep, run, gate, then compare with designs/rsd/expected.json
./verimod rsd speed        # optional: speed round on the 10 slowest units, then gate again
./verimod doctor           # check toolchain (yosys-slang, verilator, clang++, bitwuzla, zstd, riscv-gcc, python)

# Formal equivalence verification (default backend: Clang/LLVM + ll2smt.py + Bitwuzla 0.11.1):
python3 formal/run_formal.py --ws <WS> --out <OUT> --tier T1_COMPLETE,T2_SMALL_FSM --mode bmc --jobs 16
python3 formal/run_formal.py --ws <WS> --out <OUT> --units PTW,Rob --mode induct1 --maps-dir formal/boom_dual_22/maps --jobs 8
```
Steps one at a time: `./verimod <design> inputs | setup | prep | run | gate | speed` (`./verimod` alone prints the options).

## Design Status

| design | source | top | units | latest verified status |
|---|---|---|---|---|
| `rsd` | SystemVerilog (RSD v1.2.0, RV32IM+FP, packed ports) | `Main_Zynq_Wrapper` (pure C++ harness) | 59 | **59/59 first-try, 33/33 exact cycles** (24 gate + 9 bench); Kimi 2.67× → **3.43×**, GPT **~3.9×** Verilator ([exp/README.md](exp/README.md)) |
| `boom` | Chisel (SonicBOOM v3 `MediumBoomV3Config`, RV64GC) | `BoomTile` (Verilator DPI testbench) | 22 | **22/22 0-mismatch, 136/136 exact chip cycles** (111 gate + 25 bench), **7.09× Verilator** (`384 KB` binary), **full Linux 5.15.170 boot** (234.4M cycles, 364.2 kHz), and **22/22 full-chip Formal SEC** ([formal/boom_dual_22/](formal/boom_dual_22/)) |
| `xiangshan` | Chisel (XiangShan `kunminghu-v2` `3624cdc`, `DefaultConfig`, FPGA RTL) | `XSTile` (`XSTop` AXI4 + SoC MMIO/CLINT/PLIC/BootROM harness) | line-partitioned (`--fir-lines 1500 350`) | Full SoC MMIO/CLINT/PLIC/BootROM harness & official benchmarks wired; **Full 7,410-FF `Rob`** (`127k` SV lines) formally proven (**117/117** slices, 316/316 traces = 1.06M cycles, Codex signed, [formal/xiangshan_rob_full/](formal/xiangshan_rob_full/)) + clean-room GPT `Rob` pilot verified |

## Layout
- `verimod` — single CLI entry point (including `verimod doctor`)
- `designs/<d>/` — `spec.json`, testbench template or C++ harness (including XiangShan SoC MMIO/CLINT/PLIC/BootROM), `inputs.lock`, `expected.json`
- `benchmarks/` — reproducible RV32 & RV64 `gate` + `bench` test suites (`build_all.py`, `common/`, `rv32/`, `rv64/`, XiangShan official workloads)
- `formal/` — **Yosys (`read_slang`) + Clang/LLVM (`clang_smt/ll2smt.py`) + Bitwuzla** formal equivalence framework ([formal/README.md](formal/README.md), [formal/METHODOLOGY.md](formal/METHODOLOGY.md), [formal/dual/DUAL_MODE_PROMPT.md](formal/dual/DUAL_MODE_PROMPT.md), `boom_dual_22/`, `xiangshan_rob_full/`, `xiangshan_rob_gpt_cleanroom/`)
- `exp/` — curated experiment archives, generated models, decomposed timing (API wait vs. local compile/check), token & cache reports ([exp/README.md](exp/README.md))
- `flow/` — pipeline drivers: `setup.py`, `prep.py`, `run.sh`, `gate.sh`, `speed_tasks.py`, `spec.py`, `inputs.py`, `run_tests.py`, `speed_compare.py`, `check_units.sh`
- `tools/` — RTL and header tools (netlist, line/cell-capped partition, contract, unit Verilog, zero-copy composer `rtl_vlasm.py`, in-place planner `rtl_inplace.py`, recorders, shims, SV/FIRRTL local don't-care)
- `agent/` — parallel `runner.py`, `sandbox.py`, `unit_agent.py` (mini-SWE-agent with Linux guard, `stdin=/dev/null`, sticky `prompt_cache_key`, `BaseException` watchdog), `workflow.md`
- `frame/` — shared unit runtime: `llmcpp3_rt.h`, `llmcpp_darr.h`, `chisel_util.h`, `unitcheck.cpp`, `unittime.cpp`, Spike SoftFloat 3 (`fp_soft/`), RVV 1.0 + Zvbb fixed-point/vector library (`vec_soft/`), skeleton & lint tools

## Formal Equivalence Verification (`formal/`, Default: Clang-SMT + Bitwuzla)

VeriMod uses **Clang/LLVM `-O2` + `formal/clang_smt/ll2smt.py` + Bitwuzla 0.11.1** as its default formal verification backend (`--backend clang-smt`, with `--backend esbmc` kept as an optional legacy fallback for `--mode k-induction` and cross-checking):

- **10–40×+ faster and 20–100× lower memory than ESBMC**: Clang's Inliner + SROA + Mem2Reg + LoopUnroll + InstCombine + DCE eliminate structs, copies, and dead COI before SMT translation, keeping peak solver RSS to **12–260 MiB** (e.g., BOOM 64-entry `Rob` monolithic 3,833 asserts in **22.9 s / 233 MiB**; `IssueUnitCollapsing_1` 14/14 slices in **2.95 s** solve time / **51.8 MiB**; 512-entry exact-SRAM `PTW` 8/8 slices in **2.7 s** wall clock; `ALUExeUnit_1` monolithic native `QF_UFBV` in **8.5 s / 110 MiB**).
- **Single-codebase C++20 models (no dual-mode boilerplate)**:
  - Small tables/queues use plain `llmcpp::DArr<T, N>` (plus `LLMCPP_FOR_EACH_BIT` for bitmasks) directly from `frame/llmcpp_darr.h` (included by `llmcpp3_rt.h`), with a byte-accurate affine-strided stack-local `alloca` engine in `ll2smt.py` — zero `#ifdef`, zero `SmallTab`/`StaticSlot`/`StaticTree`, zero `--flat-state`, zero regex rewrites.
  - Large SRAMs ($N > 64$) use `llmcpp::Sram<T, N, MaxW, Tag>` (also in `frame/llmcpp_darr.h`) to lower directly to `QF_ABV` SMT Arrays with zero depth cap.
  - Arithmetic/FP blackboxes (`--uf-mul` / `--uf-modules`) lower directly to native SMT-LIB2 `QF_UFBV` `(declare-fun ...)` with zero manual Ackermannization caches.
- **Hardened soundness guarantees**: strict acyclic CFG enforcement (zero silent under-unwinding), independent per-call `nondet_*` symbols, path-conditioned `assume`/`assert`, mandatory vacuity checking (`assume` satisfiability), adversarial `undef`/`poison` auditing, and readable failing-assertion CEX extraction.
- **Zero-dependency cluster fanout**: run `--prep-only --smt-only` locally to emit `smt/*.smt2` files, then fan out pure `bitwuzla` jobs across multi-node compute clusters (`eda-04..10`).

## Key Engineering Highlights
- **Bounded line-based partitioning (`tools/rtl_partition.py`)**: `--fir-lines CIRCUIT.fir L A` (deduplicated Scala source lines from FIRRTL locators) and `--lines RTL_DIR L A` with strict `--cap` on parent `glue` absorption and elimination of empty wrapper `glue` units.
- **Authoritative FP & RVV arithmetic libraries (`frame/fp_soft/`, `frame/vec_soft/`)**: Spike-backed SoftFloat 3 (`f16/f32/f64`, Zfh/Zvfh, Zfa, `rsqrte7`/`recip7`, `kRM_ROD`, HardFloat recoding) and header-only RVV 1.0 + Zvbb fixed-point/saturation/`vxrm`/mul/div primitives.
- **2-group testing (`gate` vs `bench`)**: fast `gate` tests drive unit dumps and closed-loop cycle-exact verification; long `bench` workloads (`coremark`, `dhrystone`, Embench-IoT, `riscv-tests/benchmarks`, Linux boot) drive post-composition verification and fair whole-process Verilator speed comparisons (`speed_compare.py`).
- **Local combinational don't-care analysis (`tools/sv_dontcare.py`, `tools/fir_dontcare.py`)**: both SystemVerilog and Chisel don't-care analyzers stop at unit boundaries, registers, and memories so downstream modules never diverge on stale bubble payloads.
- **Compact L1I-friendly codegen & in-place state updates (`frame/llmcpp3_rt.h`, `tools/rtl_vlasm.py`, `tools/rtl_inplace.py`, `flow/gate.sh`)**: `LLMCPP_HELPER` plain `static`, `--view` dead-member stripping, zero-WAR in-place state planning (`DArr`/`Sram`/`SmallTab`), and optional Clang PGO (`VERIMOD_PGO=1`).
- **Consistent `rtl_prep` syncreset & DFT clock-mux safety (`flow/setup.py`, `tools/rtl_vlasm.py`)**: syncreset-prepped RTL is shared across unit Verilog, glue, `refsim`, and `chip`; `junk()` skips DFT `aux_clk`/`aux_ckbp` pins.

## Environment
Model endpoint: `VERIMOD_API_BASE`, `VERIMOD_API_KEY`, `VERIMOD_MODEL` from the environment or `~/.config/verimod/env`
(outside the repository; see `env.example`); `VERIMOD_PYTHON` (default `.venv`, `pip install -r agent/requirements.txt`);
`VERIMOD_REQ_TIMEOUT` (per model call, default 300 s); `VERIMOD_NO_PROXY=1` (direct connection); `VERIMOD_CACHE_KEY=1`
(default, sticky `prompt_cache_key` for Responses API); `VERIMOD_PGO=1` (default, auto-PGO in `gate.sh` when `llvm-profdata`
is present); `BITWUZLA` / `CLANGXX` for `formal/run_formal.py`. Upstream RTL repos live outside this repo under `../rtl/` (not committed).
