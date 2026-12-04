// llmcpp_dual.h — Single-Switch Dual-Mode Primitives for VeriMod (Fast Sim <-> Formal ESBMC)
//
// Usage:
//   - Default build (Fast Mode): zero-copy O(nw) dirty-index Sram, compact DArr SmallTab,
//     ctzll sparse-bit LLMCPP_FOR_EACH_BIT, word-level XorFold<W>.
//   - Formal build (-DLLMCPP_FORMAL_MODE or -DLLMCPP_FORMAL_ESBMC):
//     O(1) static SMT Sram (zero depth cap), top-level scalarized StaticSlot SmallTab
//     (eliminates nested SMT store chains and struct-tuple rebuilds), constant-index
//     0..N-1 LLMCPP_FOR_EACH_BIT, and RTL bit/chunk-order XorFold<W>.
//
// Hardened against Codex adversarial audit findings:
//   - Single-layer `for` in LLMCPP_FOR_EACH_BIT (identical break/continue semantics) + bit_mask<N>().
//   - Zero-overflow XorFold<W> even for full 64-bit chunks with arbitrary carry shift.
//   - Explicit formal bounds & write-port-budget assertions in Sram and SmallTab.
//   - Copy construction deleted on SmallTab in BOTH Fast and Formal modes.
//   - Optional LLMCPP_DUAL_NS allows instantiating Fast and Formal side-by-side in one TU
//     for direct same-header formal self-equivalence verification (verify_dual_templates.cpp).

#if !defined(LLMCPP_DUAL_ALLOW_REINCLUDE)
#pragma once
#endif

#include <cassert>
#include <cstdint>
#include <cstring>
#include "llmcpp_darr.h"

#ifndef LLMCPP_DUAL_NS
#define LLMCPP_DUAL_NS llmcpp
#endif

#if defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_CLANG_SMT)
#define LLMCPP_DUAL_IS_FORMAL 1
#ifndef LLMCPP_DUAL_ASSERT
extern "C" void __ESBMC_assert(bool, const char*);
#define LLMCPP_DUAL_ASSERT(cond, msg) __ESBMC_assert((cond), (msg))
#endif
#else
#define LLMCPP_DUAL_IS_FORMAL 0
#ifndef LLMCPP_DUAL_ASSERT
#define LLMCPP_DUAL_ASSERT(cond, msg) assert((cond) && (msg))
#endif
#endif

namespace LLMCPP_DUAL_NS {

template <unsigned N>
constexpr uint64_t bit_mask() {
  static_assert(N >= 1 && N <= 64, "bit_mask<N>: N must be in [1, 64]");
  if constexpr (N == 64) return ~0ull;
  else return (1ull << N) - 1ull;
}

// ============================================================================
// 1. Sram<T, N, MaxW, Tag>: Large SRAM / RegFile (N >= 64 typical, <= MaxW writes/cycle)
//    - Fast mode: member v[N] + O(nw) dirty-index list (works with both normal seq()
//      and rtl_inplace refresh(d, q); ph_next(in, d, t, q); without whole-array copy
//      or dirty-bitmap scanning).
//    - Formal mode: static inline v[N] + static inline write buffer wb[MaxW]
//      (O(1) SMT array, zero depth cap, zero struct-tuple bloat inside Q).
//    - Tag distinguishes multiple Sram instances of identical (T, N, MaxW).
// ============================================================================
template <class T, int N, int MaxW = 2, class Tag = void>
struct Sram {
  static_assert(N >= 1 && MaxW >= 1, "Sram requires N >= 1 and MaxW >= 1");
  struct W { bool en; uint32_t addr; T val; };

#if defined(LLMCPP_CLANG_SMT)
  // Clang-SMT mode: single static backing array v[N] (native QF_ABV SMT Array) +
  // pure stack-local write buffer wb[MaxW] / nw (100% SROA-eliminated; zero static wb/bank globals).
  static inline T v[N]{};
  W wb[MaxW]{};
  uint8_t nw = 0;

  Sram() = default;
  explicit Sram(uint8_t) {}
  Sram(const Sram&) = delete;

  T read(uint32_t i) const {
    LLMCPP_DUAL_ASSERT(i < (uint32_t)N, "Sram::read index out of bounds");
    T res = v[i];
    if constexpr (MaxW == 1) {
      if (nw > 0 && wb[0].en && wb[0].addr == i) res = wb[0].val;
    } else {
      #pragma clang loop unroll(full)
      for (int k = 0; k < MaxW; ++k) {
        if (k < nw && wb[k].en && wb[k].addr == i) res = wb[k].val;
      }
    }
    return res;
  }
  T operator[](uint32_t i) const { return read(i); }

  void write(uint32_t i, const T& val) {
    LLMCPP_DUAL_ASSERT(i < (uint32_t)N, "Sram::write index out of bounds");
    LLMCPP_DUAL_ASSERT(nw < (uint8_t)MaxW, "Sram::write exceeded MaxW ports per cycle");
    if constexpr (MaxW == 1) {
      wb[0].en = true; wb[0].addr = i; wb[0].val = val; nw = 1;
    } else {
      #pragma clang loop unroll(full)
      for (int k = 0; k < MaxW; ++k) {
        if (k == nw) { wb[k].en = true; wb[k].addr = i; wb[k].val = val; }
      }
      ++nw;
    }
  }

  Sram& operator=(const Sram& o) {
    if (this == &o) return *this;
    // Commit o's pending write buffer (seq(): q = d) or clear write buffer (cycle(): d = q where q.nw == 0)
    if (o.nw > 0) {
      if constexpr (MaxW == 1) {
        if (o.wb[0].en) v[o.wb[0].addr] = o.wb[0].val;
      } else {
        #pragma clang loop unroll(full)
        for (int k = 0; k < MaxW; ++k) {
          if (k < o.nw && o.wb[k].en) v[o.wb[k].addr] = o.wb[k].val;
        }
      }
    }
    nw = 0;
    #pragma clang loop unroll(full)
    for (int k = 0; k < MaxW; ++k) wb[k].en = false;
    return *this;
  }
#elif LLMCPP_DUAL_IS_FORMAL
  static inline T v[N];
  static inline W wb[MaxW]{};
  static inline uint8_t nw = 0;
  static inline uint8_t s_next_bank = 0;
  uint8_t bank;

  Sram() : bank(s_next_bank++ & 1u) {
    if (bank == 1u) {
      nw = 0;
      for (int k = 0; k < MaxW; ++k) wb[k].en = false;
    }
  }
  explicit Sram(uint8_t fixed_bank) : bank(fixed_bank & 1u) {
    if (bank == 1u) {
      nw = 0;
      for (int k = 0; k < MaxW; ++k) wb[k].en = false;
    }
  }
  Sram(const Sram&) = delete;

  T read(uint32_t i) const {
    LLMCPP_DUAL_ASSERT(i < (uint32_t)N, "Sram::read index out of bounds");
    T res = v[i];
    if (bank == 1u) {
      if constexpr (MaxW == 1) {
        if (nw > 0 && wb[0].en && wb[0].addr == i) res = wb[0].val;
      } else {
        for (int k = 0; k < MaxW; ++k) {
          if (k < nw && wb[k].en && wb[k].addr == i) res = wb[k].val;
        }
      }
    }
    return res;
  }
  T operator[](uint32_t i) const { return read(i); }

  void write(uint32_t i, const T& val) {
    LLMCPP_DUAL_ASSERT(i < (uint32_t)N, "Sram::write index out of bounds");
    LLMCPP_DUAL_ASSERT(nw < (uint8_t)MaxW, "Sram::write exceeded MaxW ports per cycle");
    if constexpr (MaxW == 1) {
      wb[0].en = true; wb[0].addr = i; wb[0].val = val; nw = 1;
    } else {
      for (int k = 0; k < MaxW; ++k) {
        if (k == nw) { wb[k].en = true; wb[k].addr = i; wb[k].val = val; }
      }
      ++nw;
    }
  }

  Sram& operator=(const Sram& o) {
    if (bank == 1u && o.bank == 0u) {
      nw = 0;
      for (int k = 0; k < MaxW; ++k) wb[k].en = false;
    } else if (bank == 0u && o.bank == 1u) {
      if constexpr (MaxW == 1) {
        if (nw > 0 && wb[0].en) v[wb[0].addr] = wb[0].val;
      } else {
        for (int k = 0; k < MaxW; ++k) {
          if (k < nw && wb[k].en) v[wb[k].addr] = wb[k].val;
        }
      }
      nw = 0;
      for (int k = 0; k < MaxW; ++k) wb[k].en = false;
    }
    return *this;
  }
#else
  T v[N]{};
  uint32_t dirty_idx[MaxW]{};
  mutable uint8_t nd = 0;

  Sram() = default;
  explicit Sram(uint8_t) {}
  Sram(const Sram&) = delete;

  const T& read(uint32_t i) const {
    LLMCPP_DUAL_ASSERT(i < (uint32_t)N, "Sram::read index out of bounds");
    return v[i];
  }
  const T& operator[](uint32_t i) const { return read(i); }

  void write(uint32_t i, const T& val) {
    LLMCPP_DUAL_ASSERT(i < (uint32_t)N, "Sram::write index out of bounds");
    LLMCPP_DUAL_ASSERT(nd < (uint8_t)MaxW, "Sram::write exceeded MaxW ports per cycle");
    v[i] = val;
    if constexpr (MaxW == 1) {
      dirty_idx[0] = i;
      nd = 1;
    } else {
      dirty_idx[nd++] = i;
    }
  }

  Sram& operator=(const Sram& o) {
    if (llmcpp::darr_sync) {
      if (this == &o) return *this;
      if (o.nd > 0) {
        for (uint8_t k = 0; k < (uint8_t)MaxW && k < o.nd; ++k) {
          const uint32_t idx = o.dirty_idx[k];
          v[idx] = o.v[idx];
        }
        o.nd = 0;
      }
      if (nd > 0) {
        for (uint8_t k = 0; k < (uint8_t)MaxW && k < nd; ++k) {
          const uint32_t idx = dirty_idx[k];
          v[idx] = o.v[idx];
        }
        nd = 0;
      }
      return *this;
    }
    if (this != &o) {
      std::memcpy((void*)v, (const void*)o.v, sizeof(v));
      std::memcpy((void*)dirty_idx, (const void*)o.dirty_idx, sizeof(dirty_idx));
      nd = o.nd;
    }
    return *this;
  }
#endif

  static constexpr int size() { return N; }
};

// ============================================================================
// 2. SmallTab<T, N, Tag>: Small register table / queue / CAM (N <= 64)
//    - Fast mode: wraps llmcpp::DArr<T, N> (compact code size, L1I-friendly).
//    - Formal mode: each slot I = 0..N-1 lives in its own top-level static inline
//      double-buffered bank (b0/b1), eliminating SMT nested store chains and
//      O(N^2) struct-tuple rebuilds in ESBMC Symex.
// ============================================================================
#if !LLMCPP_DUAL_IS_FORMAL || defined(LLMCPP_CLANG_SMT)
template <class T, int N, class Tag = void>
struct SmallTab {
  static_assert(N >= 1, "SmallTab requires N >= 1");
  llmcpp::DArr<T, N> a;

  SmallTab() = default;
  explicit SmallTab(uint8_t) {}
  SmallTab(const SmallTab&) = delete;
  SmallTab& operator=(const SmallTab& o) { a = o.a; return *this; }

#ifdef LLMCPP_CLANG_SMT
  T get(uint32_t i) const {
    LLMCPP_DUAL_ASSERT(i < (uint32_t)N, "SmallTab::get index out of bounds");
    T r{};
    #pragma clang loop unroll(full)
    for (int k = 0; k < N; ++k) if (i == (uint32_t)k) r = a.v[k];
    return r;
  }
  T operator[](uint32_t i) const { return get(i); }
  void set(uint32_t i, const T& val) {
    LLMCPP_DUAL_ASSERT(i < (uint32_t)N, "SmallTab::set index out of bounds");
    #pragma clang loop unroll(full)
    for (int k = 0; k < N; ++k) if (i == (uint32_t)k) a.v[k] = val;
  }
#else
  const T& get(uint32_t i) const {
    LLMCPP_DUAL_ASSERT(i < (uint32_t)N, "SmallTab::get index out of bounds");
    return a[i];
  }
  const T& operator[](uint32_t i) const { return get(i); }
  void set(uint32_t i, const T& val) {
    LLMCPP_DUAL_ASSERT(i < (uint32_t)N, "SmallTab::set index out of bounds");
    a.at(i) = val;
  }
#endif

  template <int I> const T& get_c() const {
    static_assert(I >= 0 && I < N, "SmallTab::get_c<I> out of bounds");
    return a[I];
  }
  template <int I> void set_c(const T& val) {
    static_assert(I >= 0 && I < N, "SmallTab::set_c<I> out of bounds");
    a.at(I) = val;
  }
  template <int I> T& mut_c() {
    static_assert(I >= 0 && I < N, "SmallTab::mut_c<I> out of bounds");
    return a.at(I);
  }

  static constexpr int size() { return N; }
};
#else
namespace detail {
template <class Tag, class T, int I>
struct StaticSlot {
  static inline T b0{};
  static inline T b1{};
};

template <class Tag, class T, int Base, int N>
struct StaticTree {
  static constexpr int L = N / 2;
  static constexpr int R = N - L;

  static inline T get0(uint32_t i) {
    return (i < (uint32_t)L) ? StaticTree<Tag, T, Base, L>::get0(i)
                             : StaticTree<Tag, T, Base + L, R>::get0(i - (uint32_t)L);
  }
  static inline T get1(uint32_t i) {
    return (i < (uint32_t)L) ? StaticTree<Tag, T, Base, L>::get1(i)
                             : StaticTree<Tag, T, Base + L, R>::get1(i - (uint32_t)L);
  }
  static inline void set0(uint32_t i, const T& v) {
    if (i < (uint32_t)L) StaticTree<Tag, T, Base, L>::set0(i, v);
    else StaticTree<Tag, T, Base + L, R>::set0(i - (uint32_t)L, v);
  }
  static inline void set1(uint32_t i, const T& v) {
    if (i < (uint32_t)L) StaticTree<Tag, T, Base, L>::set1(i, v);
    else StaticTree<Tag, T, Base + L, R>::set1(i - (uint32_t)L, v);
  }
  static inline void copy_0_to_1() {
    StaticTree<Tag, T, Base, L>::copy_0_to_1();
    StaticTree<Tag, T, Base + L, R>::copy_0_to_1();
  }
  static inline void copy_1_to_0() {
    StaticTree<Tag, T, Base, L>::copy_1_to_0();
    StaticTree<Tag, T, Base + L, R>::copy_1_to_0();
  }
  static inline void zero0() {
    StaticTree<Tag, T, Base, L>::zero0();
    StaticTree<Tag, T, Base + L, R>::zero0();
  }
  static inline void zero1() {
    StaticTree<Tag, T, Base, L>::zero1();
    StaticTree<Tag, T, Base + L, R>::zero1();
  }
};

template <class Tag, class T, int Base>
struct StaticTree<Tag, T, Base, 1> {
  static inline T get0(uint32_t) { return StaticSlot<Tag, T, Base>::b0; }
  static inline T get1(uint32_t) { return StaticSlot<Tag, T, Base>::b1; }
  static inline void set0(uint32_t, const T& v) { StaticSlot<Tag, T, Base>::b0 = v; }
  static inline void set1(uint32_t, const T& v) { StaticSlot<Tag, T, Base>::b1 = v; }
  static inline void copy_0_to_1() { StaticSlot<Tag, T, Base>::b1 = StaticSlot<Tag, T, Base>::b0; }
  static inline void copy_1_to_0() { StaticSlot<Tag, T, Base>::b0 = StaticSlot<Tag, T, Base>::b1; }
  static inline void zero0() { StaticSlot<Tag, T, Base>::b0 = T{}; }
  static inline void zero1() { StaticSlot<Tag, T, Base>::b1 = T{}; }
};
}  // namespace detail

template <class T, int N, class Tag = void>
struct SmallTab {
  static_assert(N >= 1, "SmallTab requires N >= 1");
  using Tree = detail::StaticTree<Tag, T, 0, N>;
  static inline uint8_t s_next_bank = 0;
  uint8_t bank;

  SmallTab() : bank(s_next_bank++ & 1u) {
    if (bank == 0) Tree::zero0(); else Tree::zero1();
  }
  explicit SmallTab(uint8_t fixed_bank) : bank(fixed_bank & 1u) {
    if (bank == 0) Tree::zero0(); else Tree::zero1();
  }
  SmallTab(const SmallTab&) = delete;
  SmallTab& operator=(const SmallTab& o) {
    if (bank == 1 && o.bank == 0) Tree::copy_0_to_1();
    else if (bank == 0 && o.bank == 1) Tree::copy_1_to_0();
    return *this;
  }

  T get(uint32_t i) const {
    LLMCPP_DUAL_ASSERT(i < (uint32_t)N, "SmallTab::get index out of bounds");
    return (bank == 0) ? Tree::get0(i) : Tree::get1(i);
  }
  T operator[](uint32_t i) const { return get(i); }
  void set(uint32_t i, const T& val) {
    LLMCPP_DUAL_ASSERT(i < (uint32_t)N, "SmallTab::set index out of bounds");
    if (bank == 0) Tree::set0(i, val);
    else Tree::set1(i, val);
  }

  template <int I> const T& get_c() const {
    static_assert(I >= 0 && I < N, "SmallTab::get_c<I> out of bounds");
    return (bank == 0) ? detail::StaticSlot<Tag, T, I>::b0 : detail::StaticSlot<Tag, T, I>::b1;
  }
  template <int I> void set_c(const T& val) {
    static_assert(I >= 0 && I < N, "SmallTab::set_c<I> out of bounds");
    if (bank == 0) detail::StaticSlot<Tag, T, I>::b0 = val;
    else detail::StaticSlot<Tag, T, I>::b1 = val;
  }
  template <int I> T& mut_c() {
    static_assert(I >= 0 && I < N, "SmallTab::mut_c<I> out of bounds");
    return (bank == 0) ? detail::StaticSlot<Tag, T, I>::b0 : detail::StaticSlot<Tag, T, I>::b1;
  }

  static constexpr int size() { return N; }
};
#endif

// ============================================================================
// 3. XorFold<W>: GF(2) XOR-fold stream (e.g. W=1 parity, W=4 4-bit fold)
//    - Fast mode: word-level XOR + __builtin_parityll / word fold (overflow-safe
//      even when bits + shift > 64!).
//    - Formal mode: exact RTL bit/chunk-order stream so Bitwuzla cancels GF(2) terms.
// ============================================================================
template <unsigned W>
struct XorFold {
  static_assert(W >= 1 && W <= 8 && (64u % W == 0u), "XorFold<W> supports W in {1, 2, 4, 8}");
  static constexpr uint64_t kMask = (1ull << W) - 1ull;

#if !LLMCPP_DUAL_IS_FORMAL
  uint64_t acc = 0;
  unsigned shift = 0;

  void feed(uint64_t val, unsigned bits) {
    LLMCPP_DUAL_ASSERT(bits <= 64u, "XorFold::feed bits must be <= 64");
    if (bits == 0u) return;
    val &= (bits == 64u) ? ~0ull : ((1ull << bits) - 1ull);
    if constexpr (W == 1) {
      acc ^= val;
    } else {
      // Safe for arbitrary bits <= 64 and any shift in [0, W-1]:
      // Since 64 % W == 0, bit (64 - shift) wraps cleanly to position 0 mod W!
      if (shift == 0u) {
        acc ^= val;
      } else {
        acc ^= (val << shift) ^ (val >> (64u - shift));
      }
      shift = (shift + bits) % W;
    }
  }

  unsigned finish() const {
    if constexpr (W == 1) {
      return (unsigned)__builtin_parityll(acc);
    } else {
      uint64_t x = acc;
      if constexpr (W == 4) {
        x ^= x >> 32; x ^= x >> 16; x ^= x >> 8; x ^= x >> 4;
        return (unsigned)(x & 0xfu);
      } else if constexpr (W == 2) {
        x ^= x >> 32; x ^= x >> 16; x ^= x >> 8; x ^= x >> 4; x ^= x >> 2;
        return (unsigned)(x & 0x3u);
      } else { // W == 8
        x ^= x >> 32; x ^= x >> 16; x ^= x >> 8;
        return (unsigned)(x & 0xffu);
      }
    }
  }
#else
  unsigned acc = 0, carry = 0, carry_bits = 0;

  void feed(uint64_t val, unsigned bits) {
    LLMCPP_DUAL_ASSERT(bits <= 64u, "XorFold::feed bits must be <= 64");
    if (bits == 0u) return;
    if constexpr (W == 1) {
      for (unsigned k = 0; k < bits; ++k) acc ^= (unsigned)((val >> k) & 1ull);
    } else {
      uint64_t v = (bits == 64u) ? val : (val & ((1ull << bits) - 1ull));
      unsigned rem = bits;
      if (carry_bits > 0u) {
        const unsigned need = W - carry_bits;
        if (rem >= need) {
          const unsigned chunk = carry | (unsigned)((v & ((1ull << need) - 1ull)) << carry_bits);
          acc ^= (chunk & (unsigned)kMask);
          v >>= need; rem -= need; carry = 0u; carry_bits = 0u;
        } else {
          carry |= (unsigned)(v << carry_bits);
          carry_bits += rem;
          return;
        }
      }
      while (rem >= W) {
        acc ^= (unsigned)(v & kMask);
        v >>= W; rem -= W;
      }
      carry = (unsigned)v;
      carry_bits = rem;
    }
  }

  unsigned finish() const {
    if constexpr (W == 1) return acc & 1u;
    return (acc ^ (carry_bits > 0u ? (carry & (unsigned)kMask) : 0u)) & (unsigned)kMask;
  }
#endif
};

}  // namespace LLMCPP_DUAL_NS

// ============================================================================
// 4. LLMCPP_FOR_EACH_BIT(idx, N, mask): Single-layer bitmask iteration macro
//    - Fast mode: single `for` loop with ctzll sparse jump (`m &= m - 1`) + bit_mask<N>().
//    - Formal mode: single `for` loop with constant index 0..N-1 + bit_mask<N>().
//    - 100% identical semantics for break, continue, nesting, and dirty high bits >= N.
// ============================================================================
#undef LLMCPP_FOR_EACH_BIT
#if !LLMCPP_DUAL_IS_FORMAL
#define LLMCPP_FOR_EACH_BIT(idx_var, N, mask_expr)                                          \
  for (uint64_t _feb_m_##idx_var = ((uint64_t)(mask_expr)) & LLMCPP_DUAL_NS::bit_mask<(N)>(), \
                idx_var = _feb_m_##idx_var ? (unsigned)__builtin_ctzll(_feb_m_##idx_var) : 0u; \
       _feb_m_##idx_var;                                                                    \
       _feb_m_##idx_var &= (_feb_m_##idx_var - 1),                                          \
       idx_var = _feb_m_##idx_var ? (unsigned)__builtin_ctzll(_feb_m_##idx_var) : 0u)
#else
#define LLMCPP_FOR_EACH_BIT(idx_var, N, mask_expr)                                          \
  for (uint64_t _feb_m_##idx_var = ((uint64_t)(mask_expr)) & LLMCPP_DUAL_NS::bit_mask<(N)>(), \
                idx_var = 0;                                                                \
       idx_var < (unsigned)(N); ++idx_var)                                                  \
    if ((_feb_m_##idx_var >> idx_var) & 1ull)
#endif
