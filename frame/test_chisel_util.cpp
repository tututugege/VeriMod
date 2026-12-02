// exhaustive tests of chisel_util.h against literal transcriptions of the chisel3.util definitions
#include <cstdio>
#include <vector>
#include "chisel_util.h"
using namespace chisel;
template <int N> static int test() {
  int bad = 0;
  for (u64 in = 0; in < (1ull << N); in++) {
    unsigned pe = N - 1; for (int i = N - 1; i >= 0; i--) if ((in >> i) & 1) pe = i;                 // PriorityMux chain
    u64 peoh = 0; for (int i = N - 1; i >= 0; i--) if ((in >> i) & 1) peoh = 1ull << i;              // PriorityEncoderOH
    unsigned oh = 0; for (int i = 0; i < N; i++) if ((in >> i) & 1) oh |= i;                          // OHToUInt: OR of indices
    unsigned pc = 0; for (int i = 0; i < N; i++) pc += (in >> i) & 1;
    u64 rev = 0; for (int i = 0; i < N; i++) rev = (rev << 1) | ((in >> i) & 1);
    if (PriorityEncoder<N>(in) != pe || PriorityEncoderOH<N>(in) != peoh || OHToUInt<N>(in) != oh || PopCount<N>(in) != pc || Reverse<N>(in) != rev) bad++;
    unsigned cnt = 0, last = 0; bool order = true; for_each_set(in, [&](unsigned i) { if (cnt && i <= last) order = false; last = i; cnt++; });
    if (cnt != pc || !order) bad++;
  }
  for (unsigned i = 0; i < 70; i++) if (UIntToOH<N>(i) != (i < (unsigned)N ? 1ull << i : 0)) bad++;
  std::printf("N=%d: %d failing\n", N, bad); return bad;
}
int main() { int b = test<1>() + test<3>() + test<5>() + test<8>() + test<12>() + test<16>(); std::printf("%s\n", b ? "FAIL" : "all ok"); return b != 0; }
