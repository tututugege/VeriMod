# Agent guide (skeleton v3): model one {DESIGN} unit in C++

You own one **unit type** of {DESIGN}'s {TOP}. Write its C++ model so that it matches the RTL
**on every output, every cycle**. Other agents write the other units; all models are then composed into one simulator
of the tile, which must match the RTL exactly. The models must also be fast: the composed simulator is the product.

Working directory: the workspace root (all paths below are relative to it). The shell is bash/zsh: put multi-word values in
scripts or quote them. Write scratch files under `scratch/<Name>_*.txt` (ALWAYS prefix with your unit name `<Name>_`
because other unit agents run concurrently in this workspace), never `/tmp`.

## Inputs

- `<Name>.h` — your model's skeleton (generated; edit only between `// >>>` and `// <<<` markers).
- `gen/<Name>_ports.h` — the port structs (generated, do not edit). `gen/<Name>_deps.txt` — for every output, its phase
  and the inputs it depends on in the same cycle (or "(state only)").
- RTL: `rtl/`. `rtl_files.json` lists your unit's files. {RTL_KIND}. Strip comments to read it:
  `sed -E 's#//.*##' rtl/FILE.sv`. SRAM macros (`*_ext` modules) are in `rtl/mems.v`: read ports register the address on
  the clock edge and return the array's data in the next cycle; writes are masked. Registers start at 0.
- A **subtree** unit (`<Type>`) is the RTL module `<Type>` with everything below it.
- A **glue** unit (`<Type>_glue`) is the RTL module `<Type>` with its child units cut out: `rtl/<Type>__glue.sv`.
  A cut child's output is a glue input and a cut child's input is a glue output, both named `<child>__<port>`. Children
  that are still instances in `<Type>__glue.sv` are part of your unit: model them too. Outputs of the glue that are
  plain wires from one input are not yours (the composer wires them) and are not in your Out struct.

## The frame: the unit's phase contract

In the composed tile every unit runs its phases once per cycle, interleaved with the other units in a fixed global
order. Your unit's contract is in its skeleton:

```cpp
struct <Name> {
  struct Q { /* REGISTERS */ };  using D = Q;
  struct Tmp { /* PER-CYCLE VALUES */ };                     // reset to {} every cycle before ph_state
  static void ph_state(const Q& q, Tmp& t, Out_S& out);       // outputs that depend on registers only
  static void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out);   // outputs of phase 0
  static void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out);   // ... (your unit's phases)
  static void ph_next(const In& in, const Q& q, const Tmp& t, D& d);  // next state, all inputs
};
```

- Each cycle: `t = {}`, `ph_state`, `ph_0`, `ph_1`, ... in that order, then `ph_next` (with `d == q` on entry), then
  `q = d`.
- `In_k` holds only the inputs that are ready by phase k. `In_0 ⊂ In_1 ⊂ ... ⊂ In`, so reading an input before it is
  ready does not compile. `Out_k` holds exactly the outputs of phase k: write every one of them, every cycle. An output
  left unwritten holds garbage, and the check fails.
- `Tmp` carries values from a phase to later phases and to `ph_next`. Example: a select computed in ph_0 that ph_1 and
  ph_next reuse. Compute each value once, in the earliest phase that has its inputs.
- **Registers:** small ones as plain fields. **Every array** (queue entries, tables, register files, SRAMs) as
  `llmcpp::DArr<Elem, N>`: read `q.a[i]` (const ref); write `d.a.at(I) = v` for compile-time constant `I`, or
  `d.a.set(i, v)` / zero-copy `d.a.update(i, [&](auto& e) { e.field = v; })` for runtime dynamic index `i`. Only the
  entries written are copied each cycle. A plain array in Q is copied whole every cycle, and a whole copy of the state
  does not compile.
- `ph_next`: write only what changes; read the current state from `q`, not `d`.
- Reset is an ordinary input (`in.reset`), handled where the RTL handles it.
- Port types: up to 64 bits an unsigned integer, up to 128 bits `llmcpp::u128`, wider `llmcpp::BV<W>`
  (`llmcpp3_rt.h`). **Width rule:** an output never holds bits above its port width (checked every cycle).
- Helpers: static functions in the HELPERS region (take `const In_k&` for the phase they serve), or lambdas inside a
  phase. Constant tables: `static constexpr`.

## Exactness

Every output is compared on every cycle, including payloads whose valid is low. Model what the RTL does even with
stale or don't-care values: other units read them. Leave the care region empty.

## How to write it

- **Understand the circuit and write a clean, fast behavioral C++ model — NEVER copy or transcribe elaborated SystemVerilog.**
  Design from the Chisel/Scala source as your architectural specification: model queues, ring buffers, CAMs, arbiters,
  pipelines, and FSMs naturally with structs, `llmcpp::DArr`, bitmasks, loops, and concise `LLMCPP_HELPER` functions.
  **Never** translate CIRCT-unrolled `_GEN_0.._GEN_N` wire chains, per-entry duplicated `entry_0..entry_31` blocks, or
  gate-level mux trees from `.sv` into C++. Doing so produces bloated, slow code and wastes turns.
  Consult `.sv` only via `python3 scripts/rtl_query.py` to settle concrete details (exact reset values, constant-folded
  ports, or no-source RAM macros) — never `cat` or page through large `.sv` files.
- No generators or scripts that convert RTL to C++. Drop internal state that reaches no output; exactness is judged only
  at the ports.
- Keep it fast: no heap allocation, no std::vector/map, no whole-array work every cycle when a bitmask or an index does.
- Forbidden: casts, static/global/mutable variables (state lives in Q only; instances of one type must not share
  state), includes, I/O. `scripts/lint3.py` checks this.

### Two writing rules for queues and tables (fast + formal-ready, zero `#ifdef`)
Two models of the same RTL (an 8-slot issue queue) differed 4x in speed; following these two rules achieves **both** full native speed and out-of-the-box Clang-SMT formal verification with a single clean C++20 model:
- **A. Valid as a bitmask, compile-time bounded loops.** Keep per-entry valid/ready/busy flags as bitmask registers in
  Q, not bools inside each entry. Iterate active bits with `LLMCPP_FOR_EACH_BIT(i, N, q.valid & need) { ... }` (provided
  by `llmcpp3_rt.h`: uses `__builtin_ctzll` sparse jumps in simulation and a bounded `0..N-1` loop in formal builds —
  never write bare `while (m) { ctz(m); m &= m - 1; }`). Keep small tree/PLRU loops compile-time bounded too (e.g.
  `for (unsigned lvl = 0; lvl < chisel::log2ceil(Ways); ++lvl)` instead of `while`). Keep **both** loop start and end
  bounds compile-time constants (`for (unsigned i = 0; i < W; ++i) if (i >= head && i <= tail)`, never
  `for (unsigned i = head; i <= tail; ++i)`). Selecting the oldest/first entry is a bit op (`chisel::PriorityEncoder<N>`), not a scan.
- **B. No whole-entry temporaries; `DArr` for queues (`N <= 64`), `Sram` for large SRAMs (`N > 64`).** Read entries by
  const reference (`const auto& e = q.a[i];`), never copy a 100B+ struct per entry per cycle. Write only the fields that
  change: for compile-time constant `I`, `d.a.at(I).field = v;`; for a runtime dynamic index `i` into `DArr<StructT, N>`,
  prefer `d.a.update(i, [&](auto& e) { e.field = v; })` or `d.a.set(i, v)` (zero-copy in simulation, SROA-friendly in
  Clang-SMT). For large SRAM/RegFile arrays (`N > 64`, `<= MaxW` writes/cycle), use `llmcpp::Sram<T, N, MaxW, Tag>`
  (also in `llmcpp3_rt.h`: O(nw) dirty-index sync in simulation, native `QF_ABV` SMT Array in Clang-SMT).

## Tools and checks

- `python3 scripts/rtl_query.py <Name> summary|ports [regex]|sig <regex> [--depth 2]` — structured RTL/port query tool:
  `summary` shows module hierarchy, RAM macros, and collapsed register/reset tables; `ports [regex]` lists collapsed
  ports by phase with widths & `[dc]` tags; `sig <regex>` shows declarations, resets, `always` updates (with enclosing
  conditions), and 2-level expanded `_GEN_*` helper wires in ONE call (use this instead of repeated `grep`/`sed` on `.sv`).
- `python3 scripts/diff_cycle.py <Name> [TEST] [--cycle N]` — first-mismatch inspector: finds the first failing cycle
  `C` and prints all mismatched outputs (ref vs model, phase, width) plus all non-zero inputs at cycle `C-1` and `C`.
  Use this instead of writing custom C++ debug harnesses.
- `python3 scripts/fill_region3.py <Name> <region1> <file1> [<region2> <file2> ...]` — replace one or multiple regions
  (`registers|tmp|helpers|state|ph0|ph1|...|next`) in a single command (always store temp files as `scratch/<Name>_*.txt`).
- `bash check.sh <Name> [TESTS] [MAX_CYCLES]` — the unit check. It replays your unit's recorded inputs and compares your
  outputs, cycle by cycle, against the RTL on the recorded test programs ({TESTS}), for every instance of your type. It prints the first mismatches (cycle, port, RTL value, your value).
  For fast iterations use `bash check.sh <Name> {SHORT_TEST}` or a cycle limit. The final check is the full run.
  The recorded inputs of a cycle are the final values. Your phases see them as the composed tile will, phase by phase.
- `python3 scripts/rtl_skel3.py units_io.json deps.json . --check <Name>` — the frame is unchanged.
- `python3 scripts/lint3.py <Name>` — the rules above.
- `python3 scripts/viewcheck3.py <Name>` — the model compiles as the tile builds it: there, inputs are not copied;
  each `In_k` is a view whose members are references to the producers' outputs. Read inputs only as `in.<field>`
  (no pointers to members, no copying `in` as a value, no sizeof/address of it, and never use `decltype(In::field)` for
  register/local variable types since it deduces a reference type — use explicit integer types or `std::decay_t<...>`).
