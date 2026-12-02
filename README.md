# VeriMod: generate a fast, cycle-exact C++ model of an RTL design, unit by unit

The design is cut into units; an LLM agent writes each unit's C++ against per-cycle traces recorded from the RTL; the
composed C++ design must then finish every test in exactly the RTL's cycles. Everything design-specific is one folder,
`designs/<name>/`; everything else is the same for every design.

```bash
./verimod rsd all          # inputs, setup, prep, run, gate, then compare with designs/rsd/expected.json
./verimod rsd speed        # optional: speed round on the 10 slowest units, then gate again
./verimod doctor           # check toolchain (yosys-slang, verilator, clang++, zstd, riscv-gcc, python)
```
Steps one at a time: `./verimod <design> inputs | setup | prep | run | gate | speed` (`./verimod` alone prints the options).

| design | source | top | units | latest status |
|---|---|---|---|---|
| `rsd` | SystemVerilog (RSD v1.2.0, RV32IM+FP, packed ports) | `Main_Zynq_Wrapper` (pure C++ harness) | 59 | **59/59 first-try, 33/33 exact cycles** (24 gate + 9 bench); Kimi 2.67x -> **3.43x** after 1 speed round, GPT **~3.9x** pre-speed (see [exp/README.md](exp/README.md)) |
| `boom` | Chisel (SonicBOOM v3 `MediumBoomV3Config`, RV64GC) | `BoomTile` (Verilator DPI testbench) | 48 | `setup` + 111/111 0-mismatch dumps + 136/136 ref tests (`111 gate` + `25 bench`) + `prep` verified |
| `xiangshan` | Chisel (XiangShan `kunminghu-v2` `3624cdc`, `DefaultConfig`, FPGA RTL) | `XSTile` (`XSTop` AXI4 + N-Trace Verilator testbench) | line-partitioned (`--fir-lines 1500 350`) | `kunminghu-v2` (`3624cdc`) FPGA RTL elaborated & `spec.json` + `inputs.lock` updated; hardest-unit probes on `Rob_glue` & `NewCSR` verified 114/114 (see [exp/README.md](exp/README.md)) |

## Layout
- `verimod` the one command (including `verimod doctor`)
- `designs/<d>/` `spec.json`, the test bench template or C++ harness, `inputs.lock`, `expected.json`
- `benchmarks/` reproducible RV32 & RV64 `gate` + `bench` test suite (`build_all.py`, `common/`, `rv32/`, `rv64/`)
- `exp/` curated experiment archives, generated models, decomposed timing (API wait vs. local compile/check), token & cache reports ([exp/README.md](exp/README.md))
- `flow/` the steps: `setup.py`, `prep.py`, `run.sh`, `gate.sh`, `speed_tasks.py`, `spec.py`, `inputs.py`, `run_tests.py`, `speed_compare.py`, `check_units.sh`
- `tools/` RTL and header tools (netlist, line/cell-capped partition, contract, unit Verilog, assembly, recorders, shims, in-place plan, SystemVerilog AST/layout/headers/local don't-care, Chisel headers/don't-care)
- `agent/` `runner.py` (parallel agents, independent check, fix round), `sandbox.py`, `unit_agent.py` (mini-SWE-agent with Linux guard, `stdin=/dev/null`, sticky `prompt_cache_key`, `BaseException` watchdog), `workflow.md`, `requirements.txt`
- `frame/` what every unit workspace gets: checker, timer, runtime headers, SoftFloat (`fp_soft/`), skeleton tools, base guide

## Key Engineering Highlights
- **Bounded line-based partitioning (`tools/rtl_partition.py`)**: `--fir-lines CIRCUIT.fir L A` (deduplicated Scala source lines from FIRRTL locators) and `--lines RTL_DIR L A` with strict `--cap` on parent `glue` absorption and elimination of empty wrapper `glue` units.
- **2-group testing (`gate` vs `bench`)**: fast `gate` tests drive unit dumps and closed-loop cycle-exact verification; long `bench` workloads (`coremark`, `dhrystone`, Embench-IoT, `riscv-tests/benchmarks`) drive post-composition verification and fair whole-process Verilator speed comparisons (`speed_compare.py`).
- **Local combinational don't-care analysis (`tools/sv_dontcare.py`, `tools/fir_dontcare.py`)**: both SystemVerilog and Chisel don't-care analyzers stop at unit boundaries, registers, and memories so downstream modules (such as RSD `DCache`'s un-gated MSHR index comparator) never diverge on stale bubble payloads.
- **Linux & relay reliability (`agent/unit_agent.py`, `flow/prep.py`, `flow/gate.sh`)**:
  - `prep.py` normalizes absolute FIRRTL source paths into `ws/src/` and marks framework/input/RTL/source files read-only;
  - `unit_agent.py` detaches `stdin` to `/dev/null` (prevents stray `grep` hangs), passes per-unit sticky `prompt_cache_key` on `/v1/responses`, and uses a `BaseException` `SIGALRM` watchdog that cannot be swallowed by `tenacity`.
- **Compact L1I-friendly codegen (`frame/llmcpp3_rt.h`, `tools/rtl_vlasm.py`, `flow/gate.sh`)**: `LLMCPP_HELPER` uses plain `static` (no forced duplication of multi-lane helpers); `--view` strips dead `Out`/`D`/`cycle`/`seq` members and uses `static` internal-linkage `g_out_*`; `gate.sh` auto-trains Clang PGO (`VERIMOD_PGO=1`, default) on 3 short `gate` tests with `--no-always-inline` (~23% smaller `.text`, ~34–49% smaller hot loop, +7% geomean on 9950X3D and +13%–20% on 64 KB L1I Xeon 6).
- **Consistent `rtl_prep` syncreset & DFT clock-mux safety (`flow/setup.py`, `tools/rtl_vlasm.py`)**: syncreset-prepped RTL is shared across unit Verilog, glue, `refsim`, and `chip`; `junk()` skips DFT `aux_clk`/`aux_ckbp` pins.

## Environment
Model endpoint: `VERIMOD_API_BASE`, `VERIMOD_API_KEY`, `VERIMOD_MODEL` from the environment or `~/.config/verimod/env`
(outside the repository; see `env.example`); `VERIMOD_PYTHON` (default `.venv`, `pip install -r agent/requirements.txt`);
`VERIMOD_REQ_TIMEOUT` (per model call, default 300 s); `VERIMOD_NO_PROXY=1` (direct connection); `VERIMOD_CACHE_KEY=1`
(default, sticky `prompt_cache_key` for Responses API); `VERIMOD_PGO=1` (default, auto-PGO in `gate.sh` when `llvm-profdata`
is present). Upstream RTL repos live outside this repo under `../rtl/` (not committed).
