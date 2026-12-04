# Optional Per-Unit Protocol Assumptions (`<Unit>.inc`)

If a stateful FSM unit (e.g., `HPTW`, `PTW`, `AtomicsUnit`) reports a **spurious counterexample** caused by an illegal input combination that never occurs inside the full CPU (such as two mutually exclusive one-hot select bits both set to `1`), create a file named `<Unit>.inc` in this directory.

`gen_miter.py` automatically `#include`s `<Unit>.inc` inside `formal_nondet_in(in, model, force_rst, force_no_rst)` right after all nondet inputs are generated (so assumptions may reference both `in.*` and current state `model.q.*`, using `FORMAL_ASSUME(...)`).

Example (`ExampleUnit.inc`):
```cpp
// Example: enforce one-hot select on a 3-way Mux1H input
__ESBMC_assume(__builtin_popcount((unsigned)in.io_sel) <= 1);
```

Keep assumptions minimal — whenever possible, prefer fixing `<Unit>.h` to match RTL even on unusual inputs.
