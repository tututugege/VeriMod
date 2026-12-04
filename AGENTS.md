# VeriMod (`r2m/`) Agent & Developer Guide

`r2m/` is the **single active repository** for VeriMod (`git@github.com:tututugege/VeriMod.git`), generating cycle-exact, bit-exact, fast C++ models from SystemVerilog/Chisel RTL (`rsd`, `boom`, `xiangshan`).

> When working inside `/home/houruyao/LLM-RTL2Model`, also follow the workspace-level rules in [../GEMINI.md](../GEMINI.md) and cluster handbook [../docs/SERVER.md](../docs/SERVER.md).

## 1. Environment & Quick Commands

Always load the pinned toolchain first:
```bash
source /home/houruyao/LLM-RTL2Model/env.sh
cd /home/houruyao/LLM-RTL2Model/r2m
./verimod doctor
```

Core CLI (`./verimod <design> <step>`, where `<design>` ∈ `rsd | boom | xiangshan`):
- `./verimod <d> inputs` (`--lock` to update `designs/<d>/inputs.lock`)
- `./verimod <d> setup` (netlist, partition, contract, unit RTL, dumps, refsim, chip stub)
- `./verimod <d> prep [--reuse WS]` (build agent workspace + `tasks.json` + `docs/AGENT_GUIDE.md`)
- `./verimod <d> run [--workers N]` (parallel unit agents + independent check + fix round)
- `./verimod <d> gate [--groups g1,g2|all] [--speed-groups g]` (unit checks + composed `tile_view.h` + closed-loop cycle-exact gate + speed compare)
- `./verimod <d> speed [--slowest N]` (speed optimization round on slowest units + re-gate)

## 2. Repository Map

- `designs/<d>/` — Design-specific `spec.json`, `harness.h` / `testbench.cmd`, `inputs.lock`, `expected.json`.
- `flow/` — Pipeline drivers (`setup.py`, `prep.py`, `run.sh`, `gate.sh`, `speed_tasks.py`, `speed_compare.py`).
- `frame/` — Shared runtime injected into every unit workspace (single source of truth):
  - `llmcpp3_rt.h`, `llmcpp_darr.h` (`DArr`, `Sram`, `LLMCPP_FOR_EACH_BIT`), `chisel_util.h`, `AGENT_GUIDE.base.md`, `unitcheck.cpp`, `unittime.cpp`, `check.sh`, `speed.sh`
  - `fp_soft/` — Spike-backed SoftFloat 3 (`llmcpp_fp`: `f16/f32/f64`, Zfh/Zvfh, Zfa, `rsqrte7`/`recip7`, full `i8..u64` saturating converts, `kRM_ROD`, HardFloat recoding)
  - `vec_soft/` — Header-only Spike-derived RVV 1.0 + Zvbb primitives (`llmcpp_vec`: `vxrm` rounding, `vsadd/vssub/vaadd/vasub/vsmul/vssrl/vssra/vnclip`, `vmulh*`, `vdiv*/vrem*`, `vadc/vsbc`, Zvbb)
  - `scripts/` — Workspace agent tools (`rtl_query.py`, `diff_cycle.py`, `fill_region3.py`, `rtl_skel3.py`, `lint3.py`, `viewcheck3.py`)
  - `test_chisel_util.cpp`, `test_fp_vec_soft.cpp` — Runtime self-tests
- `formal/` — Yosys (`read_slang`) + **Clang/LLVM (`clang_smt/ll2smt.py`) + Bitwuzla 0.11.1** multi-core formal equivalence framework (default `--backend clang-smt`; optional `--backend esbmc` fallback): `classify_units.py`, `rtl_to_c.py`, `gen_miter.py`, `run_formal.py`, `clang_smt/{ll2smt.py,test_ll2smt.py}`, `rtl_bv.h`, `dual/` (`audit_map.py`, `llmcpp_arith_dual.h`, plus legacy ESBMC compat `llmcpp_dual.h`/`verify_dual_templates.cpp`/`DUAL_MODE_PROMPT.md` and forwarding shims `chisel_util.h`/`rtl_inplace_dual.py`), `assumes/`, `maps/`.
- `tools/` — RTL analysis, partitioning (`rtl_partition.py`), contract (`rtl_contract.py`), zero-copy composer (`rtl_vlasm.py`), local don't-care (`fir_dontcare.py`, `sv_dontcare.py`), hardened dual-mode in-place state planner (`rtl_inplace.py`, recognizing `DArr`/`Sram`/`SmallTab`).
- `agent/` — Parallel runner (`runner.py`), unit agent (`unit_agent.py`), sandbox (`sandbox.py`), `workflow.md`.
- `exp/` — Archived benchmark results & verified models ([exp/README.md](exp/README.md)).

## 2.5. Script Catalog (By Pipeline Stage)

| Stage | Primary Entrypoint(s) | Key Supporting Scripts |
|---|---|---|
| **0. Toolchain & Inputs** | `./verimod doctor`, `./verimod <d> inputs` | `flow/inputs.py`, `flow/spec.py`, `benchmarks/build_all.py`, `benchmarks/build_xs_official.py` |
| **1. Setup (RTL → Contract & Dumps)** | `./verimod <d> setup` | `flow/setup.py`, `tools/rtl_netlist.sh`, `tools/rtl_netlist_sv.py`, `tools/rtl_partition.py`, `tools/rtl_contract.py`, `tools/rtl_cut_out.py`, `tools/rtl_glue_sv.py`, `tools/rtl_syncreset.py`, `tools/rtl_iorec.py`, `tools/rtl_dpishim.py`, `tools/rtl_clocks.py`, `tools/rtl_falseloops.py`, `tools/rtl_split_ports.py`, `tools/sv_*.py` |
| **2. Prep (Workspace & Prompts)** | `./verimod <d> prep` | `flow/prep.py`, `tools/design_lib.py`, `tools/sv_design_lib.py`, `tools/fir_dontcare.py`, `tools/sv_dontcare.py`, `frame/scripts/rtl_skel3.py`, `frame/scripts/rtl_query.py`, `frame/AGENT_GUIDE.base.md` |
| **3. Agent Run (Unit Generation)** | `./verimod <d> run` | `flow/run.sh`, `agent/runner.py`, `agent/unit_agent.py`, `agent/sandbox.py`, `agent/workflow.md`, `frame/scripts/{rtl_query.py,diff_cycle.py,fill_region3.py,lint3.py,viewcheck3.py}` |
| **4. Gate & Speed (Compose & Bench)** | `./verimod <d> gate`, `./verimod <d> speed` | `flow/gate.sh`, `flow/check_units.sh`, `flow/run_tests.py`, `flow/speed_tasks.py`, `flow/speed_compare.py`, `tools/rtl_inplace.py`, `tools/rtl_vlasm.py` |
| **5. Formal Equivalence (Default Clang-SMT)** | `formal/run_formal.py` | `formal/classify_units.py`, `formal/rtl_to_c.py`, `formal/gen_miter.py`, `formal/clang_smt/ll2smt.py`, `formal/dual/audit_map.py` |
| **6. Self-Tests (Regression Gates)** | `formal/clang_smt/test_ll2smt.py` | `frame/test_chisel_util.cpp`, `frame/test_fp_vec_soft.cpp`, `formal/dual/verify_dual_templates.cpp` |

## 3. Coding & Verification Red Lines

1. **Zero-copy & Skeleton-v3 contract**: Every unit model `<Unit>.h` must pass all four checks (`check.sh`, `rtl_skel3.py --check`, `lint3.py`, `viewcheck3.py`) with `0 failing`.
2. **Use authoritative arithmetic libraries**: In FP/Vector units (`spec["fp_soft"]`, `spec["vec_soft"]`), always call `llmcpp_fp::*` and `llmcpp_vec::*` instead of hand-writing mantissa/rounding/saturation bit logic.
3. **Never relax don't-care beyond local combinational boundaries**: `fir_dontcare.py` / `sv_dontcare.py` must stop at unit boundaries, registers, and memories.
4. **Fair speed benchmarking**: Default `VERIMOD_PGO=0` for apples-to-apples No-PGO vs Verilator comparisons; when reporting PGO, compare symmetric Both-PGO trained on identical benchmarks.
5. **No unrequested commits/pushes**: Do not run `git commit` or `git push` unless explicitly requested by the user.
6. **Heavy XiangShan runs belong on `eda-04..10`**: Never run heavy full-chip XiangShan Verilator sweeps or massive multi-core formal sweeps on `iprc-jump` (60 GiB RAM). For formal verification, medium units run cleanly on `iprc-jump` with default `--backend clang-smt` (~20–260 MiB/job); for large XiangShan sweeps, run `--prep-only --smt-only` locally to emit `smt/*.smt2` and fan out standalone `bitwuzla` across `eda-04..10`.
