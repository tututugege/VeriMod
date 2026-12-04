// llmcpp_darr.h — Register-array, large-SRAM, and bitmask-iteration primitives for VeriMod.
//
//   - llmcpp::DArr<T, N>: register array / queue / CAM (N <= 64). Reads are q.a[i]; writes are
//     d.a.at(i) = v (or d.a.set(i, v) / d.a.update(i, fn)). Under LLMCPP_DEPS_PROBE / formal builds,
//     dirty bookkeeping is stripped so Clang SROA & ll2smt see pure state logic.
//   - llmcpp::Sram<T, N, MaxW, Tag>: large SRAM / RegFile (N > 64, <= MaxW writes/cycle).
//     Fast build: member v[N] + O(nw) dirty-index list; Clang-SMT: static inline v[N] (native QF_ABV
//     SMT Array, zero depth cap) + stack-local wb[MaxW].
//   - LLMCPP_FOR_EACH_BIT(idx, N, mask): sparse ctzll jump in Fast build, fixed 0..N-1 loop in formal builds.
#pragma once
#include <cassert>
#include <cstdint>
#include <cstring>

#if defined(LLMCPP_CLANG_SMT) || defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_FORMAL_MODE)
#ifndef LLMCPP_RT_ASSERT
extern "C" void __ESBMC_assert(bool, const char*);
#define LLMCPP_RT_ASSERT(cond, msg) __ESBMC_assert((cond), (msg))
#endif
#else
#ifndef LLMCPP_RT_ASSERT
#define LLMCPP_RT_ASSERT(cond, msg) assert((cond) && (msg))
#endif
#endif

namespace llmcpp {
inline thread_local bool darr_sync = false;

template <unsigned N>
constexpr uint64_t bit_mask() {
  static_assert(N >= 1 && N <= 64, "bit_mask<N>: N must be in [1, 64]");
  if constexpr (N == 64) return ~0ull;
  else return (1ull << N) - 1ull;
}

#ifdef LLMCPP_DEPS_PROBE
struct DArrSync {};
template <class T, int N> struct DArr {
  T v[N];
  T& at(int i) { return v[i]; }
#if defined(LLMCPP_CLANG_SMT)
  // SROA-friendly constant-index helpers for dynamic subscripts under Clang-SMT
  T get(int i) const {
    if constexpr (N <= 64) {
      T r{};
      #pragma clang loop unroll(full)
      for (int k = 0; k < N; ++k) if (i == k) r = v[k];
      return r;
    } else {
      return v[i];
    }
  }
  const T& operator[](int i) const { return v[i]; }
  void set(int i, const T& val) {
    if constexpr (N <= 64) {
      #pragma clang loop unroll(full)
      for (int k = 0; k < N; ++k) if (i == k) v[k] = val;
    } else {
      v[i] = val;
    }
  }
  template <class F> void update(int i, F&& fn) {
    if constexpr (N <= 64) {
      #pragma clang loop unroll(full)
      for (int k = 0; k < N; ++k) if (i == k) fn(v[k]);
    } else {
      fn(v[i]);
    }
  }
#elif defined(LLMCPP_FORMAL_ESBMC)
  // Return by value under ESBMC so q.arr[symbolic_idx] stays a pure SMT array select
  // instead of a symbolic pointer reference (which forces byte-level bvmul/bvudiv bit-blasting).
  T operator[](int i) const { return v[i]; }
  const T& get(int i) const { return v[i]; }
  void set(int i, const T& val) { at(i) = val; }
  template <class F> void update(int i, F&& fn) { fn(at(i)); }
#else
  const T& operator[](int i) const { return v[i]; }
  const T& get(int i) const { return v[i]; }
  void set(int i, const T& val) { at(i) = val; }
  template <class F> void update(int i, F&& fn) { fn(at(i)); }
#endif
  static constexpr int size() { return N; }
};
#else
struct DArrSync { DArrSync() { darr_sync = true; } ~DArrSync() { darr_sync = false; } };
template <class T, int N> struct DArr {
  static constexpr int W = (N + 63) / 64;
  T v[N];
  mutable uint64_t dirty[W];
  DArr() { std::memset((void*)v, 0, sizeof v); std::memset(dirty, 0, sizeof dirty); }
  DArr(const DArr&) = delete;   // no whole copies of state
  T& at(int i) { dirty[i >> 6] |= 1ull << (i & 63); return v[i]; }
  const T& operator[](int i) const { return v[i]; }
  const T& get(int i) const { return v[i]; }
  void set(int i, const T& val) { at(i) = val; }
  template <class F> void update(int i, F&& fn) { fn(at(i)); }
  DArr& operator=(const DArr& o) {
    if (this == &o) return *this;
    for (int w = 0; w < W; w++) {
      uint64_t m = dirty[w] | o.dirty[w];
      while (m) { const int i = w * 64 + __builtin_ctzll(m); m &= m - 1; std::memcpy((void*)&v[i], (const void*)&o.v[i], sizeof(T)); }
      if (darr_sync) { dirty[w] = 0; o.dirty[w] = 0; } else dirty[w] |= o.dirty[w];
    }
    return *this;
  }
  static constexpr int size() { return N; }
};
#endif

// Large SRAM / RegFile (N > 64, <= MaxW writes/cycle): O(nw) dirty-index sync in Fast builds,
// native QF_ABV SMT Array (static inline v[N]) under Clang-SMT.
template <class T, int N, int MaxW = 2, class Tag = void>
struct Sram {
  static_assert(N >= 1 && MaxW >= 1, "Sram requires N >= 1 and MaxW >= 1");
  struct W { bool en; uint32_t addr; T val; };

#if defined(LLMCPP_CLANG_SMT)
  static inline T v[N]{};
  W wb[MaxW]{};
  uint8_t nw = 0;

  Sram() = default;
  explicit Sram(uint8_t) {}
  Sram(const Sram&) = delete;

  __attribute__((always_inline)) T read(uint32_t i) const {
    LLMCPP_RT_ASSERT(i < (uint32_t)N, "Sram::read index out of bounds");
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
  __attribute__((always_inline)) T operator[](uint32_t i) const { return read(i); }

  __attribute__((always_inline)) void write(uint32_t i, const T& val) {
    LLMCPP_RT_ASSERT(i < (uint32_t)N, "Sram::write index out of bounds");
    LLMCPP_RT_ASSERT(nw < (uint8_t)MaxW, "Sram::write exceeded MaxW ports per cycle");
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

  __attribute__((always_inline)) Sram& operator=(const Sram& o) {
    if (this == &o) return *this;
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
#elif defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_FORMAL_MODE)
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

  __attribute__((always_inline)) T read(uint32_t i) const {
    LLMCPP_RT_ASSERT(i < (uint32_t)N, "Sram::read index out of bounds");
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
  __attribute__((always_inline)) T operator[](uint32_t i) const { return read(i); }

  __attribute__((always_inline)) void write(uint32_t i, const T& val) {
    LLMCPP_RT_ASSERT(i < (uint32_t)N, "Sram::write index out of bounds");
    LLMCPP_RT_ASSERT(nw < (uint8_t)MaxW, "Sram::write exceeded MaxW ports per cycle");
    if constexpr (MaxW == 1) {
      wb[0].en = true; wb[0].addr = i; wb[0].val = val; nw = 1;
    } else {
      for (int k = 0; k < MaxW; ++k) {
        if (k == nw) { wb[k].en = true; wb[k].addr = i; wb[k].val = val; }
      }
      ++nw;
    }
  }

  __attribute__((always_inline)) Sram& operator=(const Sram& o) {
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
    LLMCPP_RT_ASSERT(i < (uint32_t)N, "Sram::read index out of bounds");
    return v[i];
  }
  const T& operator[](uint32_t i) const { return read(i); }

  void write(uint32_t i, const T& val) {
    LLMCPP_RT_ASSERT(i < (uint32_t)N, "Sram::write index out of bounds");
    v[i] = val;
    if constexpr (MaxW == 1) {
      dirty_idx[0] = i;
      nd = 1;
    } else if (nd < (uint8_t)MaxW) {
      dirty_idx[nd++] = i;
    } else {
      // Safe under in-place ph_next (where operator= is never called) and falls
      // back to full sync if operator= is ever invoked after >MaxW writes.
      nd = 255;
    }
  }

  __attribute__((always_inline)) Sram& operator=(const Sram& o) {
    if (llmcpp::darr_sync) {
      if (this == &o) return *this;
      if (o.nd == 255 || nd == 255) {
        std::memcpy((void*)v, (const void*)o.v, sizeof(v));
        o.nd = 0;
        nd = 0;
        return *this;
      }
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

}  // namespace llmcpp

// Single-layer bitmask iteration: sparse ctzll jump in Fast builds, bounded 0..N-1 loop in formal builds.
#if defined(LLMCPP_CLANG_SMT) || defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_FORMAL_MODE)
#define LLMCPP_FOR_EACH_BIT(idx_var, N, mask_expr)                                           \
  for (uint64_t _feb_m_##idx_var = ((uint64_t)(mask_expr)) & llmcpp::bit_mask<(N)>(),        \
                idx_var = 0;                                                                 \
       idx_var < (unsigned)(N); ++idx_var)                                                   \
    if ((_feb_m_##idx_var >> idx_var) & 1ull)
#else
#define LLMCPP_FOR_EACH_BIT(idx_var, N, mask_expr)                                           \
  for (uint64_t _feb_m_##idx_var = ((uint64_t)(mask_expr)) & llmcpp::bit_mask<(N)>(),        \
                idx_var = _feb_m_##idx_var ? (unsigned)__builtin_ctzll(_feb_m_##idx_var) : 0u; \
       _feb_m_##idx_var;                                                                     \
       _feb_m_##idx_var &= (_feb_m_##idx_var - 1),                                           \
       idx_var = _feb_m_##idx_var ? (unsigned)__builtin_ctzll(_feb_m_##idx_var) : 0u)
#endif
