// VeriMod pure C++ run (2026-12-01): the composed C++ design (tile_view.h) inside the design's harness (HARNESS, a C++ header:
// struct Harness { load(argc, argv); drive(in, k); sample(out, k) -> stop; edge(); report(); }). No Verilator.
#include <chrono>
#include <cstdio>
#include "tile_view.h"
#include HARNESS
int main(int argc, char** argv) {
  static Harness h; if (!h.load(argc, argv)) return 1;
  static Tile t; long k = 0; auto t0 = std::chrono::steady_clock::now();
  for (;; k++) { h.drive(t.in, k); t.comb(); if (h.sample(t.out, k)) break; t.tick(); h.edge(); }
  double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
  h.report(); std::printf("VERIMOD_SIM_SECONDS=%.6f (%ld cycles, %.1f ns/cycle)\n", s, k, 1e9 * s / (k ? k : 1)); return 0;
}
