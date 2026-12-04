// VeriMod Spike-derived RVV 1.0 + Zvbb element-level arithmetic library (header-only, zero link deps).
// Reference semantics: Spike (riscv-isa-sim) riscv/arith.h, riscv/v_ext_macros.h, and RVV 1.0 insns.
// Included automatically via model_includes.txt when spec["vec_soft"] is true.
#pragma once
#include <cstdint>

namespace llmcpp_vec {

using i128 = __int128;
using u128 = unsigned __int128;

// RVV fixed-point rounding modes (vxrm)
inline constexpr uint8_t kVXRM_RNU = 0;  // round-to-nearest-up (+0.5)
inline constexpr uint8_t kVXRM_RNE = 1;  // round-to-nearest-even
inline constexpr uint8_t kVXRM_RDN = 2;  // round-down (truncate)
inline constexpr uint8_t kVXRM_ROD = 3;  // round-to-odd (jamming)

struct SatRes { uint64_t v; bool sat; };
struct CarryRes { uint64_t v; bool carry; };

// ---- SEW masking, extension, and 128-bit vector lane helpers (sew in {8, 16, 32, 64}) ----
inline constexpr uint64_t sew_mask(int sew) { return sew >= 64 ? ~0ull : ((1ull << sew) - 1ull); }
inline constexpr int64_t sew_smax(int sew) { return (int64_t)(sew_mask(sew) >> 1); }
inline constexpr int64_t sew_smin(int sew) { return -sew_smax(sew) - 1; }
inline constexpr uint64_t zext(uint64_t v, int sew) { return v & sew_mask(sew); }
inline constexpr int64_t sext(uint64_t v, int sew) {
  int sh = 64 - sew;
  return (int64_t)(v << sh) >> sh;
}

inline constexpr uint64_t get_elem(u128 reg, int sew, int idx) {
  return zext((uint64_t)(reg >> (idx * sew)), sew);
}
inline constexpr u128 set_elem(u128 reg, int sew, int idx, uint64_t val) {
  u128 m = (u128)sew_mask(sew) << (idx * sew);
  return (reg & ~m) | ((u128)zext(val, sew) << (idx * sew));
}
inline constexpr uint64_t get_elem(uint64_t lo, uint64_t hi, int sew, int idx) {
  int bit = idx * sew;
  return zext((bit < 64) ? (lo >> bit) : (hi >> (bit - 64)), sew);
}
inline constexpr void set_elem(uint64_t& lo, uint64_t& hi, int sew, int idx, uint64_t val) {
  int bit = idx * sew;
  uint64_t m = sew_mask(sew);
  uint64_t v = val & m;
  if (bit < 64) lo = (lo & ~(m << bit)) | (v << bit);
  else          hi = (hi & ~(m << (bit - 64))) | (v << (bit - 64));
}

// ---- Exact Spike INT_ROUNDING + right-shift by gb bits (0 <= gb <= 63) ----
inline constexpr u128 roundoff_u(u128 val, uint8_t vxrm, int gb) {
  if (gb <= 0) return val;
  u128 lsb = (u128)1 << gb;
  u128 lsb_half = lsb >> 1;
  switch (vxrm & 3u) {
    case kVXRM_RNU:
      val += lsb_half;
      break;
    case kVXRM_RNE:
      if ((val & lsb_half) && ((val & (lsb_half - 1)) || (val & lsb))) val += lsb;
      break;
    case kVXRM_RDN:
      break;
    case kVXRM_ROD:
      if (val & (lsb - 1)) val |= lsb;
      break;
  }
  return val >> gb;
}

inline constexpr i128 roundoff_s(i128 val, uint8_t vxrm, int gb) {
  if (gb <= 0) return val;
  u128 u = (u128)val;
  u128 lsb = (u128)1 << gb;
  u128 lsb_half = lsb >> 1;
  switch (vxrm & 3u) {
    case kVXRM_RNU:
      u += lsb_half;
      break;
    case kVXRM_RNE:
      if ((u & lsb_half) && ((u & (lsb_half - 1)) || (u & lsb))) u += lsb;
      break;
    case kVXRM_RDN:
      break;
    case kVXRM_ROD:
      if (u & (lsb - 1)) u |= lsb;
      break;
  }
  return ((i128)u) >> gb;
}

// ---- Saturating add / sub (vsadd, vsaddu, vssub, vssubu) ----
inline constexpr SatRes vsadd(uint64_t vs2, uint64_t vs1, int sew) {
  i128 r = (i128)sext(vs2, sew) + (i128)sext(vs1, sew);
  i128 smax = sew_smax(sew), smin = sew_smin(sew);
  if (r > smax) return {zext((uint64_t)smax, sew), true};
  if (r < smin) return {zext((uint64_t)smin, sew), true};
  return {zext((uint64_t)r, sew), false};
}

inline constexpr SatRes vsaddu(uint64_t vs2, uint64_t vs1, int sew) {
  u128 r = (u128)zext(vs2, sew) + (u128)zext(vs1, sew);
  uint64_t umax = sew_mask(sew);
  if (r > umax) return {umax, true};
  return {(uint64_t)r, false};
}

inline constexpr SatRes vssub(uint64_t vs2, uint64_t vs1, int sew) {
  i128 r = (i128)sext(vs2, sew) - (i128)sext(vs1, sew);
  i128 smax = sew_smax(sew), smin = sew_smin(sew);
  if (r > smax) return {zext((uint64_t)smax, sew), true};
  if (r < smin) return {zext((uint64_t)smin, sew), true};
  return {zext((uint64_t)r, sew), false};
}

inline constexpr SatRes vssubu(uint64_t vs2, uint64_t vs1, int sew) {
  uint64_t a = zext(vs2, sew), b = zext(vs1, sew);
  if (a < b) return {0ull, true};
  return {a - b, false};
}

// ---- Averaging add / sub (vaadd, vaaddu, vasub, vasubu) ----
inline constexpr uint64_t vaadd(uint64_t vs2, uint64_t vs1, uint8_t vxrm, int sew) {
  i128 r = roundoff_s((i128)sext(vs2, sew) + (i128)sext(vs1, sew), vxrm, 1);
  return zext((uint64_t)r, sew);
}

inline constexpr uint64_t vaaddu(uint64_t vs2, uint64_t vs1, uint8_t vxrm, int sew) {
  u128 r = roundoff_u((u128)zext(vs2, sew) + (u128)zext(vs1, sew), vxrm, 1);
  return zext((uint64_t)r, sew);
}

inline constexpr uint64_t vasub(uint64_t vs2, uint64_t vs1, uint8_t vxrm, int sew) {
  i128 r = roundoff_s((i128)sext(vs2, sew) - (i128)sext(vs1, sew), vxrm, 1);
  return zext((uint64_t)r, sew);
}

inline constexpr uint64_t vasubu(uint64_t vs2, uint64_t vs1, uint8_t vxrm, int sew) {
  i128 r = roundoff_s((i128)zext(vs2, sew) - (i128)zext(vs1, sew), vxrm, 1);
  return zext((uint64_t)r, sew);
}

// ---- Fractional multiply with rounding and saturation (vsmul) ----
inline constexpr SatRes vsmul(uint64_t vs2, uint64_t vs1, uint8_t vxrm, int sew) {
  int64_t a = sext(vs2, sew), b = sext(vs1, sew);
  int64_t smin = sew_smin(sew), smax = sew_smax(sew);
  if (a == smin && b == smin) return {zext((uint64_t)smax, sew), true};
  i128 r = roundoff_s((i128)a * (i128)b, vxrm, sew - 1);
  return {zext((uint64_t)r, sew), false};
}

// ---- Scaling shifts (vssrl, vssra) ----
inline constexpr uint64_t vssrl(uint64_t vs2, uint64_t shamt, uint8_t vxrm, int sew) {
  int sh = (int)(shamt & (uint64_t)(sew - 1));
  return zext((uint64_t)roundoff_u((u128)zext(vs2, sew), vxrm, sh), sew);
}

inline constexpr uint64_t vssra(uint64_t vs2, uint64_t shamt, uint8_t vxrm, int sew) {
  int sh = (int)(shamt & (uint64_t)(sew - 1));
  return zext((uint64_t)roundoff_s((i128)sext(vs2, sew), vxrm, sh), sew);
}

// ---- Narrowing fixed-point clip (vnclip, vnclipu): dst_sew in {8, 16, 32}, vs2_wide is 2*dst_sew bits ----
inline constexpr SatRes vnclip(uint64_t vs2_wide, uint64_t shamt, uint8_t vxrm, int dst_sew) {
  int src_sew = dst_sew * 2;
  int sh = (int)(shamt & (uint64_t)(src_sew - 1));
  i128 r = roundoff_s((i128)sext(vs2_wide, src_sew), vxrm, sh);
  i128 smax = sew_smax(dst_sew), smin = sew_smin(dst_sew);
  if (r > smax) return {zext((uint64_t)smax, dst_sew), true};
  if (r < smin) return {zext((uint64_t)smin, dst_sew), true};
  return {zext((uint64_t)r, dst_sew), false};
}

inline constexpr SatRes vnclipu(uint64_t vs2_wide, uint64_t shamt, uint8_t vxrm, int dst_sew) {
  int src_sew = dst_sew * 2;
  int sh = (int)(shamt & (uint64_t)(src_sew - 1));
  u128 r = roundoff_u((u128)zext(vs2_wide, src_sew), vxrm, sh);
  uint64_t umax = sew_mask(dst_sew);
  if (r > umax) return {umax, true};
  return {(uint64_t)r, false};
}

// ---- High multiply (vmulh, vmulhu, vmulhsu) ----
inline constexpr uint64_t vmulh(uint64_t vs2, uint64_t vs1, int sew) {
  i128 p = (i128)sext(vs2, sew) * (i128)sext(vs1, sew);
  return zext((uint64_t)(p >> sew), sew);
}

inline constexpr uint64_t vmulhu(uint64_t vs2, uint64_t vs1, int sew) {
  u128 p = (u128)zext(vs2, sew) * (u128)zext(vs1, sew);
  return zext((uint64_t)(p >> sew), sew);
}

inline constexpr uint64_t vmulhsu(uint64_t vs2_signed, uint64_t vs1_unsigned, int sew) {
  i128 p = (i128)sext(vs2_signed, sew) * (i128)(u128)zext(vs1_unsigned, sew);
  return zext((uint64_t)(p >> sew), sew);
}

// ---- RVV integer division / remainder (exact div-by-0 & INT_MIN/-1 semantics) ----
inline constexpr uint64_t vdiv(uint64_t vs2, uint64_t vs1, int sew) {
  int64_t a = sext(vs2, sew), b = sext(vs1, sew);
  if (b == 0) return sew_mask(sew);
  if (a == sew_smin(sew) && b == -1) return zext((uint64_t)a, sew);
  return zext((uint64_t)(a / b), sew);
}

inline constexpr uint64_t vdivu(uint64_t vs2, uint64_t vs1, int sew) {
  uint64_t a = zext(vs2, sew), b = zext(vs1, sew);
  if (b == 0) return sew_mask(sew);
  return zext(a / b, sew);
}

inline constexpr uint64_t vrem(uint64_t vs2, uint64_t vs1, int sew) {
  int64_t a = sext(vs2, sew), b = sext(vs1, sew);
  if (b == 0) return zext((uint64_t)a, sew);
  if (a == sew_smin(sew) && b == -1) return 0ull;
  return zext((uint64_t)(a % b), sew);
}

inline constexpr uint64_t vremu(uint64_t vs2, uint64_t vs1, int sew) {
  uint64_t a = zext(vs2, sew), b = zext(vs1, sew);
  if (b == 0) return a;
  return zext(a % b, sew);
}

// ---- Add-with-carry / Sub-with-borrow (vadc, vmadc, vsbc, vmsbc) ----
inline constexpr CarryRes vadc_carry(uint64_t vs2, uint64_t vs1, bool cin, int sew) {
  u128 s = (u128)zext(vs2, sew) + (u128)zext(vs1, sew) + (u128)(cin ? 1u : 0u);
  return {zext((uint64_t)s, sew), (bool)((s >> sew) & 1u)};
}

inline constexpr CarryRes vsbc_borrow(uint64_t vs2, uint64_t vs1, bool bin, int sew) {
  u128 a = (u128)zext(vs2, sew);
  u128 b = (u128)zext(vs1, sew) + (u128)(bin ? 1u : 0u);
  return {zext((uint64_t)(a - b), sew), a < b};
}

// ---- Zvbb / Zvbc vector bit-manipulation primitives ----
inline constexpr uint64_t vrol(uint64_t vs2, uint64_t shamt, int sew) {
  uint64_t x = zext(vs2, sew);
  int sh = (int)(shamt & (uint64_t)(sew - 1));
  if (sh == 0) return x;
  return zext((x << sh) | (x >> (sew - sh)), sew);
}

inline constexpr uint64_t vror(uint64_t vs2, uint64_t shamt, int sew) {
  uint64_t x = zext(vs2, sew);
  int sh = (int)(shamt & (uint64_t)(sew - 1));
  if (sh == 0) return x;
  return zext((x >> sh) | (x << (sew - sh)), sew);
}

inline constexpr uint64_t vclz(uint64_t vs2, int sew) {
  uint64_t x = zext(vs2, sew);
  if (x == 0) return (uint64_t)sew;
  return (uint64_t)(__builtin_clzll(x) - (64 - sew));
}

inline constexpr uint64_t vctz(uint64_t vs2, int sew) {
  uint64_t x = zext(vs2, sew);
  if (x == 0) return (uint64_t)sew;
  return (uint64_t)__builtin_ctzll(x);
}

inline constexpr uint64_t vcpop(uint64_t vs2, int sew) {
  return (uint64_t)__builtin_popcountll(zext(vs2, sew));
}

inline constexpr uint64_t vbrev8(uint64_t vs2, int sew) {
  uint64_t x = zext(vs2, sew);
  x = ((x & 0x5555555555555555ull) << 1) | ((x >> 1) & 0x5555555555555555ull);
  x = ((x & 0x3333333333333333ull) << 2) | ((x >> 2) & 0x3333333333333333ull);
  x = ((x & 0x0f0f0f0f0f0f0f0full) << 4) | ((x >> 4) & 0x0f0f0f0f0f0f0f0full);
  return zext(x, sew);
}

inline constexpr uint64_t vrev8(uint64_t vs2, int sew) {
  uint64_t x = zext(vs2, sew);
  if (sew == 8) return x;
  if (sew == 16) return ((x & 0x00ffull) << 8) | ((x >> 8) & 0x00ffull);
  if (sew == 32) return (uint64_t)__builtin_bswap32((uint32_t)x);
  return __builtin_bswap64(x);
}

inline constexpr uint64_t vbrev(uint64_t vs2, int sew) {
  return vrev8(vbrev8(vs2, sew), sew);
}

inline constexpr uint64_t vclmul(uint64_t vs2, uint64_t vs1, int sew) {
  uint64_t a = zext(vs2, sew), b = zext(vs1, sew), r = 0;
  for (int i = 0; i < sew; ++i) {
    if ((b >> i) & 1ull) r ^= (a << i);
  }
  return zext(r, sew);
}

inline constexpr uint64_t vclmulh(uint64_t vs2, uint64_t vs1, int sew) {
  uint64_t a = zext(vs2, sew), b = zext(vs1, sew), r = 0;
  for (int i = 1; i < sew; ++i) {
    if ((b >> i) & 1ull) r ^= (a >> (sew - i));
  }
  return zext(r, sew);
}

}  // namespace llmcpp_vec
