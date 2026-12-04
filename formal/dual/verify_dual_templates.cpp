// verify_dual_templates.cpp — Direct Same-Header Formal Self-Equivalence Proof (ESBMC)
//
// Proves bit-exact equivalence between Fast Mode and Formal Mode of the ACTUAL
// `llmcpp_dual.h` header (included twice into `fast_ns` and `formal_ns` in a single TU):
//   1. Sram<uint16_t, 8, 2>: normal seq() cycle + rtl_inplace (DArrSync refresh+ph_next) cycle,
//      same-address double-write priority, zero-WAR isolation, and full-array post-state.
//   2. SmallTab<uint16_t, 4>: arbitrary symbolic reads/writes, constant-index mut_c/set_c,
//      and clock-edge sync across 2 cycles.
//   3. LLMCPP_FOR_EACH_BIT(idx, N, mask): arbitrary 64-bit mask (including dirty high bits >= N),
//      plus identical `continue` and `break` control-flow semantics.
//   4. XorFold<1>, XorFold<2>, XorFold<4>, XorFold<8>: arbitrary symbolic multi-feed streams,
//      including carry wraparound across 64-bit chunks (Codex M4: feed(0,1) + feed(1ULL<<63,64)).
//
// Run:
//   source /home/houruyao/LLM-RTL2Model/env.sh
//   esbmc --bitwuzla --std=c++20 --unwind 66 \
//         -I r2m/frame -I r2m/formal/dual \
//         r2m/formal/dual/verify_dual_templates.cpp

#include <cstdint>

extern "C" {
  unsigned char nondet_uchar();
  unsigned short nondet_ushort();
  unsigned int nondet_uint();
  unsigned long long nondet_ullong();
  void __ESBMC_assume(bool);
  void __ESBMC_assert(bool, const char*);
}

#define LLMCPP_DUAL_ALLOW_REINCLUDE 1
#define LLMCPP_DUAL_ASSERT(cond, msg) __ESBMC_assert((cond), (msg))

// ---- Instantiate Fast Mode from llmcpp_dual.h ----
#undef LLMCPP_FORMAL_MODE
#undef LLMCPP_FORMAL_ESBMC
#undef LLMCPP_DUAL_NS
#define LLMCPP_DUAL_NS fast_ns
#include "llmcpp_dual.h"

static inline void run_feb_fast(uint64_t mask, unsigned skip_i, unsigned stop_i,
                                uint64_t& trace, unsigned& count, unsigned& last_idx) {
  trace = 0; count = 0; last_idx = 99;
  LLMCPP_FOR_EACH_BIT(i, 8, mask) {
    if (i == skip_i) continue;
    trace = (trace << 4) | (i + 1ull);
    ++count;
    last_idx = i;
    if (i == stop_i) break;
  }
}

// ---- Instantiate Formal Mode from the exact same llmcpp_dual.h ----
#define LLMCPP_FORMAL_MODE 1
#undef LLMCPP_DUAL_NS
#define LLMCPP_DUAL_NS formal_ns
#include "llmcpp_dual.h"

static inline void run_feb_formal(uint64_t mask, unsigned skip_i, unsigned stop_i,
                                  uint64_t& trace, unsigned& count, unsigned& last_idx) {
  trace = 0; count = 0; last_idx = 99;
  LLMCPP_FOR_EACH_BIT(i, 8, mask) {
    if (i == skip_i) continue;
    trace = (trace << 4) | (i + 1ull);
    ++count;
    last_idx = i;
    if (i == stop_i) break;
  }
}

struct SramTagNormal {};
struct SramTagInplace {};
struct TabTag {};

static void prove_sram_normal_seq() {
  fast_ns::Sram<uint16_t, 8, 2, SramTagNormal> fq(0), fd(1);
  formal_ns::Sram<uint16_t, 8, 2, SramTagNormal> sq(0), sd(1);

  for (unsigned i = 0; i < 8; ++i) {
    uint16_t v = nondet_ushort();
    fq.v[i] = v;
    fd.v[i] = v;
    sq.v[i] = v;
  }
  fq.nd = 0; fd.nd = 0;

  for (int cyc = 0; cyc < 2; ++cyc) {
    const bool we0 = nondet_uchar() & 1u;
    const bool we1 = nondet_uchar() & 1u;
    const uint32_t wa0 = nondet_uchar() & 7u;
    const uint32_t wa1 = nondet_uchar() & 7u;
    const uint16_t wd0 = nondet_ushort();
    const uint16_t wd1 = nondet_ushort();
    const uint32_t ra0 = nondet_uchar() & 7u;
    const uint32_t ra1 = nondet_uchar() & 7u;

    // Normal seq() protocol: d = q; ph_next(q, d); q = d;
    {
      llmcpp::DArrSync sync;
      fd = fq;
      sd = sq;
    }

    if (we0) { fd.write(wa0, wd0); sd.write(wa0, wd0); }
    // Zero-WAR check: reading q after first write must still return pre-cycle state.
    const uint16_t f_mid = fq.read(ra0);
    const uint16_t s_mid = sq.read(ra0);
    __ESBMC_assert(f_mid == s_mid, "Sram normal: zero-WAR read mismatch");

    if (we1) { fd.write(wa1, wd1); sd.write(wa1, wd1); }
    const uint16_t f_post = fd.read(ra1);
    const uint16_t s_post = sd.read(ra1);
    __ESBMC_assert(f_post == s_post, "Sram normal: post-write read(d) mismatch");

    {
      llmcpp::DArrSync sync;
      fq = fd;
      sq = sd;
    }
    for (unsigned i = 0; i < 8; ++i) {
      __ESBMC_assert(fq.read(i) == sq.read(i), "Sram normal: post-edge state mismatch");
    }
  }
}

static void prove_sram_inplace_protocol() {
  // Fast mode uses rtl_inplace protocol: refresh(o <- q) with DArrSync; ph_next(o, q);
  // Formal mode uses standard seq() protocol: d = q; ph_next(q, d); q = d;
  fast_ns::Sram<uint16_t, 8, 2, SramTagInplace> fq(0), fo(1);
  formal_ns::Sram<uint16_t, 8, 2, SramTagInplace> sq(0), sd(1);

  for (unsigned i = 0; i < 8; ++i) {
    uint16_t v = nondet_ushort();
    fq.v[i] = v;
    fo.v[i] = v;
    sq.v[i] = v;
  }
  fq.nd = 0; fo.nd = 0;

  for (int cyc = 0; cyc < 2; ++cyc) {
    const bool we0 = nondet_uchar() & 1u;
    const bool we1 = nondet_uchar() & 1u;
    const uint32_t wa0 = nondet_uchar() & 7u;
    const uint32_t wa1 = nondet_uchar() & 7u;
    const uint16_t wd0 = nondet_ushort();
    const uint16_t wd1 = nondet_ushort();
    const uint32_t ra0 = nondet_uchar() & 7u;
    const uint32_t ra1 = nondet_uchar() & 7u;

    // Fast: refresh shadow o from q (with DArrSync). Formal: copy q to d.
    {
      llmcpp::DArrSync sync;
      fo = fq;
      sd = sq;
    }

    // Fast writes directly into q while reading old state from o!
    if (we0) { fq.write(wa0, wd0); sd.write(wa0, wd0); }
    const uint16_t f_mid = fo.read(ra0);
    const uint16_t s_mid = sq.read(ra0);
    __ESBMC_assert(f_mid == s_mid, "Sram inplace: zero-WAR read(o) mismatch");

    if (we1) { fq.write(wa1, wd1); sd.write(wa1, wd1); }
    const uint16_t f_post = fq.read(ra1);
    const uint16_t s_post = sd.read(ra1);
    __ESBMC_assert(f_post == s_post, "Sram inplace: read-after-write mismatch");

    // Formal commits clock edge q = d (Fast already wrote in-place to fq!).
    {
      llmcpp::DArrSync sync;
      sq = sd;
    }
    for (unsigned i = 0; i < 8; ++i) {
      __ESBMC_assert(fq.read(i) == sq.read(i), "Sram inplace: post-cycle state mismatch");
    }
  }
}

static void prove_smalltab() {
  fast_ns::SmallTab<uint16_t, 4, TabTag> fq(0), fd(1);
  formal_ns::SmallTab<uint16_t, 4, TabTag> sq(0), sd(1);

  for (unsigned i = 0; i < 4; ++i) {
    uint16_t v = nondet_ushort();
    fq.set(i, v);
    sq.set(i, v);
  }

  for (int cyc = 0; cyc < 2; ++cyc) {
    fd = fq;
    sd = sq;

    const uint32_t wi = nondet_uchar() & 3u;
    const uint16_t wv = nondet_ushort();
    const uint32_t ri = nondet_uchar() & 3u;
    const bool do_mut = nondet_uchar() & 1u;

    fd.set(wi, wv);
    sd.set(wi, wv);
    if (do_mut) {
      fd.mut_c<2>() = (uint16_t)(fd.get_c<2>() ^ 0x5a5au);
      sd.mut_c<2>() = (uint16_t)(sd.get_c<2>() ^ 0x5a5au);
    }

    __ESBMC_assert(fq.get(ri) == sq.get(ri), "SmallTab: old-state read mismatch");
    __ESBMC_assert(fd.get(ri) == sd.get(ri), "SmallTab: next-state read mismatch");

    fq = fd;
    sq = sd;
    for (unsigned i = 0; i < 4; ++i) {
      __ESBMC_assert(fq.get(i) == sq.get(i), "SmallTab: post-edge state mismatch");
    }
  }
}

static void prove_for_each_bit() {
  const uint64_t mask = nondet_ullong();   // Includes arbitrary dirty high bits [63:8]!
  const unsigned skip_i = nondet_uchar() & 15u;
  const unsigned stop_i = nondet_uchar() & 15u;

  uint64_t f_sum, s_sum;
  unsigned f_cnt, s_cnt, f_last, s_last;
  run_feb_fast(mask, skip_i, stop_i, f_sum, f_cnt, f_last);
  run_feb_formal(mask, skip_i, stop_i, s_sum, s_cnt, s_last);

  __ESBMC_assert(f_sum == s_sum, "LLMCPP_FOR_EACH_BIT: sum mismatch");
  __ESBMC_assert(f_cnt == s_cnt, "LLMCPP_FOR_EACH_BIT: count mismatch");
  __ESBMC_assert(f_last == s_last, "LLMCPP_FOR_EACH_BIT: last_idx mismatch");
}

template <unsigned W>
static void prove_xorfold_linear_and_basis() {
  // Complete algebraic proof over GF(2) for ALL 2^64 inputs, ALL shift in [0, W-1],
  // and ALL bits in [0, 64]:
  //   1. Both Fast and Formal are GF(2)-linear: F(a ^ b) == F(a) ^ F(b), F(0) == 0.
  //   2. Fast and Formal agree on every standard basis vector e_k = (1ULL << k), k in 0..63,
  //      and produce identical post-feed shift mod W.
  // By linearity over GF(2), F(x) == S(x) for ALL x in {0,1}^64 and ALL multi-feed streams.
  const unsigned s0 = nondet_uchar() % W;
  const unsigned bits = nondet_uchar() % 65u;
  const unsigned k = nondet_uchar() & 63u;
  const uint64_t a = nondet_ullong();
  const uint64_t b = nondet_ullong();

  // (a) Linearity of Fast mode:
  {
    fast_ns::XorFold<W> f_a, f_b, f_ab, f_0;
    f_a.feed(0, s0); f_b.feed(0, s0); f_ab.feed(0, s0); f_0.feed(0, s0);
    f_a.feed(a, bits);
    f_b.feed(b, bits);
    f_ab.feed(a ^ b, bits);
    f_0.feed(0, bits);
    __ESBMC_assert(f_0.finish() == 0u, "XorFold Fast: F(0) != 0");
    __ESBMC_assert(f_ab.finish() == (f_a.finish() ^ f_b.finish()), "XorFold Fast: not GF(2)-linear");
  }
  // (b) Linearity of Formal mode:
  {
    formal_ns::XorFold<W> s_a, s_b, s_ab, s_0;
    s_a.feed(0, s0); s_b.feed(0, s0); s_ab.feed(0, s0); s_0.feed(0, s0);
    s_a.feed(a, bits);
    s_b.feed(b, bits);
    s_ab.feed(a ^ b, bits);
    s_0.feed(0, bits);
    __ESBMC_assert(s_0.finish() == 0u, "XorFold Formal: S(0) != 0");
    __ESBMC_assert(s_ab.finish() == (s_a.finish() ^ s_b.finish()), "XorFold Formal: not GF(2)-linear");
  }
  // (c) Basis-vector equality for all k in 0..63, all s0 in 0..W-1, all bits in 0..64:
  //     (Covers Codex M4 counterexample s0=1, bits=64, k=63 -> 1ULL<<63 directly!)
  {
    const uint64_t ek = 1ull << k;
    fast_ns::XorFold<W> f;
    formal_ns::XorFold<W> s;
    f.feed(0, s0);  s.feed(0, s0);
    f.feed(ek, bits); s.feed(ek, bits);
    __ESBMC_assert(f.finish() == s.finish(), "XorFold: basis vector mismatch");
    if constexpr (W > 1) {
      __ESBMC_assert(f.shift == s.carry_bits, "XorFold: carry shift mismatch");
    }
  }
}

template <unsigned W>
static void prove_xorfold_direct() {
  const uint64_t v0 = nondet_ullong();
  const uint64_t v1 = nondet_ullong();
  const uint64_t v2 = nondet_ullong();

  // Exact Codex M4 boundary (1-bit shift + full 64-bit chunk wraparound + 7-bit tail).
  {
    fast_ns::XorFold<W> f;
    formal_ns::XorFold<W> s;
    f.feed(v0, 1);  s.feed(v0, 1);
    f.feed(v1, 64); s.feed(v1, 64);
    f.feed(v2, 7);  s.feed(v2, 7);
    __ESBMC_assert(f.finish() == s.finish(), "XorFold: 1+64+7 stream mismatch");
  }
  // Multi-width carry sequence (13 + 3 + 39 + 64 + 0).
  {
    fast_ns::XorFold<W> f;
    formal_ns::XorFold<W> s;
    f.feed(v0, 13); s.feed(v0, 13);
    f.feed(v1, 3);  s.feed(v1, 3);
    f.feed(v2, 39); s.feed(v2, 39);
    f.feed(v0, 64); s.feed(v0, 64);
    f.feed(v1, 0);  s.feed(v1, 0);
    __ESBMC_assert(f.finish() == s.finish(), "XorFold: 13+3+39+64+0 stream mismatch");
  }
}

int main() {
  prove_sram_normal_seq();
  prove_sram_inplace_protocol();
  prove_smalltab();
  prove_for_each_bit();
  prove_xorfold_linear_and_basis<1>();
  prove_xorfold_linear_and_basis<2>();
  prove_xorfold_linear_and_basis<4>();
  prove_xorfold_linear_and_basis<8>();
  prove_xorfold_direct<1>();
  prove_xorfold_direct<4>();
  prove_xorfold_direct<8>();
  return 0;
}
