// VeriMod RTL reference (2026-12-01): the design top in Verilator inside the same harness as the C++ model (native_main.cpp).
// Generated defines: TOPCLASS (Verilator class), CLOCK_LO / CLOCK_HI (statements on `t`), HARNESS.
#include <chrono>
#include <cstdio>
#include "verilated.h"
#include TOPHEADER
#include HARNESS
double sc_time_stamp() { return 0; }
int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  static Harness h; if (!h.load(argc, argv)) return 1;
  auto* t = new TOPCLASS; long k = 0; auto t0 = std::chrono::steady_clock::now();
  for (;; k++) { h.drive(*t, k); CLOCK_LO; t->eval(); if (h.sample(*t, k)) break; CLOCK_HI; t->eval(); h.edge(); }
  double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
  h.report(); std::printf("VERIMOD_SIM_SECONDS=%.6f (%ld cycles, %.1f ns/cycle)\n", s, k, 1e9 * s / (k ? k : 1));
  t->final(); delete t; return 0;
}
