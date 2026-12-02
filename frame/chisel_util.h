// chisel_util.h -- chisel3.util functions with their exact hardware semantics, plus named bit helpers. Design-independent:
// shared by every model of every Chisel design (a design's own util library builds on it, e.g. boom_util.h).
// Tested exhaustively against literal transcriptions of the Chisel definitions (test_chisel_util.cpp).
#pragma once
#include <cstdint>
namespace chisel {
using u64 = uint64_t;
constexpr u64 low_mask(int n) { return n >= 64 ? ~0ull : (1ull << n) - 1; }            // n ones
constexpr int log2ceil(int n) { int w = 0; while ((1 << w) < n) w++; return w; }       // chisel3.util.log2Ceil
constexpr int log2up(int n) { return n <= 1 ? 1 : log2ceil(n); }                       // chisel3.util.log2Up

// PriorityEncoder over N bits: index of the lowest set bit; all zero -> N-1 (PriorityMux's default)
template <int N> constexpr unsigned PriorityEncoder(u64 in) {
  in &= low_mask(N); return in ? (unsigned)__builtin_ctzll(in) : N - 1;
}
// PriorityEncoderOH over N bits: the lowest set bit as a one-hot; all zero -> 0
template <int N> constexpr u64 PriorityEncoderOH(u64 in) { in &= low_mask(N); return in & (~in + 1); }
// OHToUInt over N bits: OR of the indices of all set bits (exact for one-hot inputs, as in hardware)
template <int N> constexpr unsigned OHToUInt(u64 in) {
  in &= low_mask(N); unsigned r = 0; for (; in; in &= in - 1) r |= (unsigned)__builtin_ctzll(in); return r;
}
// UIntToOH(i, N): one-hot of i, truncated to N bits
template <int N> constexpr u64 UIntToOH(unsigned i) { return i < 64 ? (1ull << i) & low_mask(N) : 0; }
// PopCount over N bits
template <int N> constexpr unsigned PopCount(u64 in) { return (unsigned)__builtin_popcountll(in & low_mask(N)); }
// Reverse over N bits
template <int N> constexpr u64 Reverse(u64 in) {
  u64 r = 0; for (int i = 0; i < N; i++) r |= ((in >> i) & 1) << (N - 1 - i); return r;
}
// Fill(n, bit): n copies of a 1-bit value
constexpr u64 Fill(int n, bool b) { return b ? low_mask(n) : 0; }

// named bit helpers: loops over entries stay fast and say what they do
constexpr bool bit(u64 v, unsigned i) { return (v >> i) & 1; }
constexpr u64 onehot(unsigned i) { return 1ull << i; }
constexpr unsigned lowest_set(u64 v) { return (unsigned)__builtin_ctzll(v); }            // v != 0
template <class F> [[gnu::always_inline, gnu::flatten]] inline void for_each_set(u64 v, F&& f) {   // f(i) per set bit, lowest first (inlined)
  for (; v; v &= v - 1) f((unsigned)__builtin_ctzll(v));
}
}  // namespace chisel
