Implemented the banked, dual-mode ROB model in [Rob.h](/tmp/xs_rob_gpt_cleanroom/ws/Rob.h).

- The frame, lint, and input-view checks each reported `0 failing`.
- A workspace-local Verilator replay matched all 302 outputs over 50,000 cycles. The isolated benchmark on that trace measured 1,417 ns/cycle, including input loading.
- The requested Clang formal-mode syntax check passed. An ESBMC 8.8 and Bitwuzla bank-slice smoke test passed 159 properties. Full inductive equivalence remains unverified.

The official 316-run replay and `speed.sh` benchmark remain pending because the `dump` symlink points outside the clean-room workspace. The generated frame comment contains the file’s sole `DArr<` occurrence. Preserving that comment keeps the frame check passing.