// Minimal ESBMC/Bitwuzla-friendly bitvector runtime for Yosys-to-Flat-C RTL models (r2m/formal/rtl_to_c.py).
// Uses native uint64_t (W<=64), unsigned __int128 (65<=W<=128), and word-array RtlBV<W> (W>128).
#pragma once
#include <cstdint>
#include "llmcpp3_rt.h"

namespace rtlc {

using u64 = uint64_t;
using i64 = int64_t;
using u128 = unsigned __int128;
using i128 = __int128;

inline constexpr u64 mask64(int w) { return w >= 64 ? ~0ull : (w <= 0 ? 0ull : ((1ull << w) - 1ull)); }
inline constexpr u128 mask128(int w) { return w >= 128 ? ~(u128)0 : (w <= 0 ? (u128)0 : (((u128)1 << w) - 1)); }

inline constexpr i64 sext64(u64 v, int w) {
  if (w <= 0) return 0;
  if (w >= 64) return (i64)v;
  int sh = 64 - w;
  return (i64)(v << sh) >> sh;
}
inline constexpr i128 sext128(u128 v, int w) {
  if (w <= 0) return 0;
  if (w >= 128) return (i128)v;
  int sh = 128 - w;
  return (i128)(v << sh) >> sh;
}

// Safe shifts (no C++ UB when sh >= width)
inline constexpr u64 shl64(u64 a, u64 b, int yw) { return (b >= 64) ? 0ull : ((a << b) & mask64(yw)); }
inline constexpr u64 shr64(u64 a, u64 b, int yw) { return (b >= 64) ? 0ull : ((a >> b) & mask64(yw)); }
inline constexpr u64 sshr64(u64 a, int aw, u64 b, int yw) {
  i64 sa = sext64(a, aw);
  if (b >= 64) return (sa < 0) ? mask64(yw) : 0ull;
  return ((u64)(sa >> b)) & mask64(yw);
}
// Yosys $shift / $shiftx: if B_SIGNED and b<0 -> shift left by -b; else shift right by b
inline constexpr u64 yshift64(u64 a, int aw, bool a_signed, u64 b, int bw, bool b_signed, int yw) {
  u64 ua = a_signed ? (u64)sext64(a, aw) : (a & mask64(aw));
  if (b_signed) {
    i64 sb = sext64(b, bw);
    if (sb < 0) {
      u64 sh = (u64)(-sb);
      return (sh >= 64) ? 0ull : ((ua << sh) & mask64(yw));
    }
    u64 sh = (u64)sb;
    if (sh >= 64) return (a_signed && sext64(a, aw) < 0) ? mask64(yw) : 0ull;
    return (a_signed ? (u64)(sext64(a, aw) >> sh) : (ua >> sh)) & mask64(yw);
  }
  if (b >= 64) return (a_signed && sext64(a, aw) < 0) ? mask64(yw) : 0ull;
  return (a_signed ? (u64)(sext64(a, aw) >> b) : (ua >> b)) & mask64(yw);
}

inline constexpr u128 shl128(u128 a, u64 b, int yw) { return (b >= 128) ? (u128)0 : ((a << b) & mask128(yw)); }
inline constexpr u128 shr128(u128 a, u64 b, int yw) { return (b >= 128) ? (u128)0 : ((a >> b) & mask128(yw)); }
inline constexpr u128 sshr128(u128 a, int aw, u64 b, int yw) {
  i128 sa = sext128(a, aw);
  if (b >= 128) return (sa < 0) ? mask128(yw) : (u128)0;
  return ((u128)(sa >> b)) & mask128(yw);
}
inline constexpr u128 yshift128(u128 a, int aw, bool a_signed, u64 b, int bw, bool b_signed, int yw) {
  u128 ua = a_signed ? (u128)sext128(a, aw) : (a & mask128(aw));
  if (b_signed) {
    i64 sb = sext64(b, bw);
    if (sb < 0) {
      u64 sh = (u64)(-sb);
      return (sh >= 128) ? (u128)0 : ((ua << sh) & mask128(yw));
    }
    u64 sh = (u64)sb;
    if (sh >= 128) return (a_signed && sext128(a, aw) < 0) ? mask128(yw) : (u128)0;
    return (a_signed ? (u128)(sext128(a, aw) >> sh) : (ua >> sh)) & mask128(yw);
  }
  if (b >= 128) return (a_signed && sext128(a, aw) < 0) ? mask128(yw) : (u128)0;
  return (a_signed ? (u128)(sext128(a, aw) >> b) : (ua >> b)) & mask128(yw);
}

// Safe Yosys integer div/mod (avoid UB on div-by-0 or INT_MIN/-1)
inline constexpr u64 udiv64(u64 a, u64 b, int yw) { return b == 0 ? mask64(yw) : ((a / b) & mask64(yw)); }
inline constexpr u64 umod64(u64 a, u64 b, int yw) { return b == 0 ? (a & mask64(yw)) : ((a % b) & mask64(yw)); }
inline constexpr u64 sdiv64(u64 a, int aw, u64 b, int bw, int yw) {
  i64 sa = sext64(a, aw), sb = sext64(b, bw);
  if (sb == 0) return mask64(yw);
  if (sa == INT64_MIN && sb == -1) return ((u64)sa) & mask64(yw);
  return ((u64)(sa / sb)) & mask64(yw);
}
inline constexpr u64 smod64(u64 a, int aw, u64 b, int bw, int yw) {
  i64 sa = sext64(a, aw), sb = sext64(b, bw);
  if (sb == 0) return ((u64)sa) & mask64(yw);
  if (sa == INT64_MIN && sb == -1) return 0ull;
  return ((u64)(sa % sb)) & mask64(yw);
}

inline constexpr bool parity64(u64 v) {
  v ^= v >> 32; v ^= v >> 16; v ^= v >> 8; v ^= v >> 4; v ^= v >> 2; v ^= v >> 1;
  return (v & 1ull) != 0;
}
inline constexpr bool parity128(u128 v) { return parity64((u64)v ^ (u64)(v >> 64)); }

// Fixed-width multi-word bitvector for nets > 128 bits (matches llmcpp::BV<W> layout)
template <int W> struct BV {
  static constexpr int NW = (W + 63) / 64;
  u64 w[NW] = {};

  static inline constexpr u64 top_mask() { return (W % 64 == 0) ? ~0ull : ((1ull << (W % 64)) - 1ull); }
  inline void trim() { w[NW - 1] &= top_mask(); }
  inline u64 get(int off, int n) const {
    if (n <= 0) return 0ull;
    int k = off >> 6, s = off & 63;
#ifdef LLMCPP_CLANG_SMT
    u64 wk = 0, wk1 = 0;
    #pragma clang loop unroll(full)
    for (int j = 0; j < NW; ++j) {
      if (j == k) wk = w[j];
      if (j == k + 1) wk1 = w[j];
    }
    u64 v = wk >> s;
    if (s && s + n > 64) v |= wk1 << (64 - s);
    return v & mask64(n);
#else
    u64 v = (k < NW) ? (w[k] >> s) : 0ull;
    if (s && s + n > 64 && k + 1 < NW) v |= w[k + 1] << (64 - s);
    return v & mask64(n);
#endif
  }
  inline void set(int off, int n, u64 v) {
    if (n <= 0) return;
    u64 m = mask64(n); v &= m;
    int k = off >> 6, s = off & 63;
#ifdef LLMCPP_CLANG_SMT
    u64 ml = m << s, vl = v << s;
    bool hi = (s && s + n > 64 && k + 1 < NW);
    int r = hi ? (64 - s) : 0;
    u64 mh = hi ? (m >> r) : 0ull, vh = hi ? (v >> r) : 0ull;
    #pragma clang loop unroll(full)
    for (int j = 0; j < NW; ++j) {
      if (j == k) w[j] = (w[j] & ~ml) | vl;
      if (hi && j == k + 1) w[j] = (w[j] & ~mh) | vh;
    }
#else
    if (k < NW) w[k] = (w[k] & ~(m << s)) | (v << s);
    if (s && s + n > 64 && k + 1 < NW) {
      int r = 64 - s;
      w[k + 1] = (w[k + 1] & ~(m >> r)) | (v >> r);
    }
#endif
  }
  inline bool eq(const BV<W>& o) const {
    for (int i = 0; i < NW; ++i) if (w[i] != o.w[i]) return false;
    return true;
  }
  inline bool reduce_or() const {
    u64 acc = 0;
    for (int i = 0; i < NW; ++i) acc |= w[i];
    return acc != 0;
  }
  inline bool reduce_and() const {
    for (int i = 0; i < NW - 1; ++i) if (w[i] != ~0ull) return false;
    return w[NW - 1] == top_mask();
  }
  inline bool reduce_xor() const {
    u64 acc = 0;
    for (int i = 0; i < NW; ++i) acc ^= w[i];
    return parity64(acc);
  }
  inline llmcpp::BV<W> to_llmcpp() const {
    llmcpp::BV<W> r{};
    for (int i = 0; i < NW; ++i) r.w[i] = w[i];
    return r;
  }
  static inline BV<W> from_llmcpp(const llmcpp::BV<W>& x) {
    BV<W> r{};
    for (int i = 0; i < NW; ++i) r.w[i] = x.w[i];
    return r;
  }
};

#if defined(LLMCPP_FORMAL_ESBMC) && !defined(LLMCPP_CLANG_SMT)
// Pass BV<W> by value under ESBMC so calling bv_and/bv_or/bv_shr on a State field
// never takes &State (avoiding ESBMC address-taken byte-level pointer bit-blasting).
#define RTLC_BV_ARG(W) BV<W>
#else
#define RTLC_BV_ARG(W) const BV<W>&
#endif

template <int W> inline BV<W> bv_not(RTLC_BV_ARG(W) a) {
  BV<W> r{};
  for (int i = 0; i < BV<W>::NW; ++i) r.w[i] = ~a.w[i];
  r.trim();
  return r;
}
template <int W> inline BV<W> bv_and(RTLC_BV_ARG(W) a, RTLC_BV_ARG(W) b) {
  BV<W> r{};
  for (int i = 0; i < BV<W>::NW; ++i) r.w[i] = a.w[i] & b.w[i];
  r.trim();
  return r;
}
template <int W> inline BV<W> bv_or(RTLC_BV_ARG(W) a, RTLC_BV_ARG(W) b) {
  BV<W> r{};
  for (int i = 0; i < BV<W>::NW; ++i) r.w[i] = a.w[i] | b.w[i];
  r.trim();
  return r;
}
template <int W> inline BV<W> bv_xor(RTLC_BV_ARG(W) a, RTLC_BV_ARG(W) b) {
  BV<W> r{};
  for (int i = 0; i < BV<W>::NW; ++i) r.w[i] = a.w[i] ^ b.w[i];
  r.trim();
  return r;
}
template <int W> inline BV<W> bv_xnor(RTLC_BV_ARG(W) a, RTLC_BV_ARG(W) b) {
  BV<W> r{};
  for (int i = 0; i < BV<W>::NW; ++i) r.w[i] = ~(a.w[i] ^ b.w[i]);
  r.trim();
  return r;
}
template <int W> inline BV<W> bv_mux(bool s, RTLC_BV_ARG(W) b, RTLC_BV_ARG(W) a) {
  BV<W> r{};
  for (int i = 0; i < BV<W>::NW; ++i) r.w[i] = s ? b.w[i] : a.w[i];
  return r;
}
template <int W> inline BV<W> bv_add(RTLC_BV_ARG(W) a, RTLC_BV_ARG(W) b) {
  BV<W> r{};
  u128 carry = 0;
  for (int i = 0; i < BV<W>::NW; ++i) {
    u128 s = (u128)a.w[i] + (u128)b.w[i] + carry;
    r.w[i] = (u64)s;
    carry = s >> 64;
  }
  r.trim();
  return r;
}
template <int W> inline BV<W> bv_sub(RTLC_BV_ARG(W) a, RTLC_BV_ARG(W) b) {
  BV<W> r{};
  u128 borrow = 0;
  for (int i = 0; i < BV<W>::NW; ++i) {
    u128 ai = a.w[i], bi = (u128)b.w[i] + borrow;
    r.w[i] = (u64)(ai - bi);
    borrow = (ai < bi) ? 1 : 0;
  }
  r.trim();
  return r;
}
template <int W> inline u64 bv_word(RTLC_BV_ARG(W) a, int idx) {
#ifdef LLMCPP_CLANG_SMT
  u64 res = 0;
  #pragma clang loop unroll(full)
  for (int j = 0; j < BV<W>::NW; ++j) if (j == idx) res = a.w[j];
  return res;
#else
  return (idx >= 0 && idx < BV<W>::NW) ? a.w[idx] : 0ull;
#endif
}
template <int W> inline BV<W> bv_shl(RTLC_BV_ARG(W) a, u64 sh) {
  BV<W> r{};
  if (sh >= (u64)W) return r;
  int ws = (int)(sh >> 6), bs = (int)(sh & 63);
#ifdef LLMCPP_CLANG_SMT
  #pragma clang loop unroll(full)
#endif
  for (int i = BV<W>::NW - 1; i >= 0; --i) {
    if (i < ws) continue;
    u64 v = bv_word<W>(a, i - ws) << bs;
    if (bs && i - ws - 1 >= 0) v |= bv_word<W>(a, i - ws - 1) >> (64 - bs);
    r.w[i] = v;
  }
  r.trim();
  return r;
}
template <int W> inline BV<W> bv_shr(RTLC_BV_ARG(W) a, u64 sh) {
  BV<W> r{};
  if (sh >= (u64)W) return r;
  int ws = (int)(sh >> 6), bs = (int)(sh & 63);
#ifdef LLMCPP_CLANG_SMT
  #pragma clang loop unroll(full)
#endif
  for (int i = 0; i < BV<W>::NW; ++i) {
    if (i + ws >= BV<W>::NW) continue;
    u64 v = bv_word<W>(a, i + ws) >> bs;
    if (bs && i + ws + 1 < BV<W>::NW) v |= bv_word<W>(a, i + ws + 1) << (64 - bs);
    r.w[i] = v;
  }
  r.trim();
  return r;
}
#undef RTLC_BV_ARG

}  // namespace rtlc
