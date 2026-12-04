// chisel_util.h -- chisel3.util functions with their exact hardware semantics, plus named bit helpers. Design-independent:
// shared by every model of every Chisel design (a design's own util library builds on it, e.g. boom_util.h).
// Tested exhaustively against literal transcriptions of the Chisel definitions (test_chisel_util.cpp).
#pragma once
#include <cstdint>
namespace chisel {
using u64 = uint64_t;
constexpr u64 low_mask(int n) { return n >= 64 ? ~0ull : (1ull << n) - 1; }            // n ones
constexpr int log2ceil(int n) {                                                          // chisel3.util.log2Ceil (loop-free for ESBMC symex)
  if (n <= 1) return 0;
  unsigned x = (unsigned)(n - 1);
  int r = 0;
  if (x >= (1u << 16)) { x >>= 16; r += 16; }
  if (x >= (1u << 8))  { x >>= 8;  r += 8;  }
  if (x >= (1u << 4))  { x >>= 4;  r += 4;  }
  if (x >= (1u << 2))  { x >>= 2;  r += 2;  }
  if (x >= (1u << 1))  { x >>= 1;  r += 1;  }
  return r + 1;
}
constexpr int log2up(int n) { return n <= 1 ? 1 : log2ceil(n); }                       // chisel3.util.log2Up

// PriorityEncoder over N bits: index of the lowest set bit; all zero -> N-1 (PriorityMux's default)
template <int N> constexpr unsigned PriorityEncoder(u64 in) {
#if defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_CLANG_SMT)
  unsigned r = (unsigned)(N - 1);
  for (int i = N - 1; i >= 0; --i) if ((in >> i) & 1ull) r = (unsigned)i;
  return r;
#else
  in &= low_mask(N); return in ? (unsigned)__builtin_ctzll(in) : N - 1;
#endif
}
// PriorityEncoderOH over N bits: the lowest set bit as a one-hot; all zero -> 0
template <int N> constexpr u64 PriorityEncoderOH(u64 in) { in &= low_mask(N); return in & (~in + 1); }
// OHToUInt over N bits: OR of the indices of all set bits (exact for one-hot inputs, as in hardware)
template <int N> constexpr unsigned OHToUInt(u64 in) {
#if defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_CLANG_SMT)
  unsigned r = 0;
  for (unsigned i = 0; i < (unsigned)N; ++i) if ((in >> i) & 1ull) r |= i;
  return r;
#else
  in &= low_mask(N); unsigned r = 0; for (; in; in &= in - 1) r |= (unsigned)__builtin_ctzll(in); return r;
#endif
}
// UIntToOH(i, N): one-hot of i, truncated to N bits
template <int N> constexpr u64 UIntToOH(unsigned i) { return i < 64 ? (1ull << i) & low_mask(N) : 0; }
// PopCount over N bits
template <int N> constexpr unsigned PopCount(u64 in) {
#if defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_CLANG_SMT)
  u64 x0 = in & low_mask(N);
  u64 x = x0 - ((x0 >> 1) & 0x5555555555555555ull);
  x = (x & 0x3333333333333333ull) + ((x >> 2) & 0x3333333333333333ull);
  x = (x + (x >> 4)) & 0x0f0f0f0f0f0f0f0full;
  x = x + (x >> 8);
  x = x + (x >> 16);
  x = x + (x >> 32);
  u64 p = x0; p ^= p >> 32; p ^= p >> 16; p ^= p >> 8; p ^= p >> 4; p ^= p >> 2; p ^= p >> 1;
  return (unsigned)(((x & 0x7eull) | (p & 1ull)));
#else
  return (unsigned)__builtin_popcountll(in & low_mask(N));
#endif
}
// Reverse over N bits
template <int N> constexpr u64 Reverse(u64 in) {
  u64 r = 0; for (int i = 0; i < N; i++) r |= ((in >> i) & 1) << (N - 1 - i); return r;
}
// Fill(n, bit): n copies of a 1-bit value
constexpr u64 Fill(int n, bool b) { return b ? low_mask(n) : 0; }

// named bit helpers: loops over entries stay fast and say what they do
constexpr bool bit(u64 v, unsigned i) { return (v >> i) & 1; }
constexpr u64 onehot(unsigned i) { return 1ull << i; }
constexpr unsigned lowest_set(u64 v) {                                                   // v != 0
#if defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_CLANG_SMT)
  unsigned r = 0;
  if ((v & 0xffffffffull) == 0) { v >>= 32; r += 32; }
  if ((v & 0xffffull) == 0)     { v >>= 16; r += 16; }
  if ((v & 0xffull) == 0)       { v >>= 8;  r += 8;  }
  if ((v & 0xfull) == 0)        { v >>= 4;  r += 4;  }
  if ((v & 0x3ull) == 0)        { v >>= 2;  r += 2;  }
  if ((v & 0x1ull) == 0)        { r += 1; }
  return r;
#else
  return (unsigned)__builtin_ctzll(v);
#endif
}
#if defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_CLANG_SMT)
// Line-tagged variant avoids an ESBMC 8.8.0 C++ frontend bug where two lambdas in the
// same function share the same Clang USR suffix (@Sa) and overwrite each other's
// template instantiation when invoked via for_each_set with the same mask type T.
template <int Line, class T, class F> inline void for_each_set_at(T v, F&& f) {
  constexpr unsigned W = (unsigned)(sizeof(T) * 8);
  const u64 uv = (u64)v;
#ifdef __clang__
  #pragma clang loop unroll(full)
#endif
  for (unsigned i = 0; i < W; ++i) if ((uv >> i) & 1ull) f(i);
}
template <class T, class F> inline void for_each_set(T v, F&& f) {
  constexpr unsigned W = (unsigned)(sizeof(T) * 8);
  const u64 uv = (u64)v;
#ifdef __clang__
  #pragma clang loop unroll(full)
#endif
  for (unsigned i = 0; i < W; ++i) if ((uv >> i) & 1ull) f(i);
}
#else
template <class F> [[gnu::always_inline, gnu::flatten]] inline void for_each_set(u64 v, F&& f) {   // f(i) per set bit, lowest first (inlined)
  for (; v; v &= v - 1) f((unsigned)__builtin_ctzll(v));
}
#endif
#if !defined(LLMCPP_FORMAL_ESBMC) && !defined(LLMCPP_FORMAL_MODE) && !defined(LLMCPP_CLANG_SMT)
template <int Tag, class F> [[gnu::always_inline, gnu::flatten]] inline void for_each_set_at(u64 v, F&& f) { for_each_set(v, f); }
#endif
}  // namespace chisel
