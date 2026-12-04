// llmcpp::DArr<T, N> (2026-11-24): a register array (queue, table, SRAM) that the frame copies cheaply. Reads are
// q.a[i] (const, no bookkeeping); writes are d.a.at(i) = v (marks entry i). The frame's two sync points -- d = q before
// ph_next and q = d in seq(), each inside an llmcpp::DArrSync scope -- copy only the marked entries and clear the marks,
// so a cycle costs O(entries written), not O(array size). Copy construction is deleted: a model cannot take a whole copy
// of its state (Q next = q) by accident. Under LLMCPP_DEPS_PROBE (the composer's dependency probes) it is a plain array,
// so the optimizer sees only the model's logic.
// Measured (GPT tile, 2026-11-24): whole-array copies were 75% of the time; ICache/BTB/BIM/PTW as DArr: -21..24%.
#pragma once
#include <cstdint>
#include <cstring>
namespace llmcpp {
inline thread_local bool darr_sync = false;
#ifdef LLMCPP_DEPS_PROBE
struct DArrSync {};
template <class T, int N> struct DArr {
  T v[N];
  T& at(int i) { return v[i]; }
#if defined(LLMCPP_FORMAL_ESBMC) && !defined(LLMCPP_CLANG_SMT)
  // Return by value under ESBMC so q.arr[symbolic_idx] stays a pure SMT array select
  // instead of a symbolic pointer reference (which forces byte-level bvmul/bvudiv bit-blasting).
  T operator[](int i) const { return v[i]; }
#else
  const T& operator[](int i) const { return v[i]; }
#endif
#ifdef LLMCPP_CLANG_SMT
  // SROA-friendly constant-index helpers for dynamic subscripts under Clang-SMT (zero StaticSlot/SmallTab needed)
  T get(int i) const {
    T r{};
    #pragma clang loop unroll(full)
    for (int k = 0; k < N; ++k) if (i == k) r = v[k];
    return r;
  }
  void set(int i, const T& val) {
    #pragma clang loop unroll(full)
    for (int k = 0; k < N; ++k) if (i == k) v[k] = val;
  }
  template <class F> void update(int i, F&& fn) {
    #pragma clang loop unroll(full)
    for (int k = 0; k < N; ++k) if (i == k) fn(v[k]);
  }
#else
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
}  // namespace llmcpp
