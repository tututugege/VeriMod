// VeriMod Berkeley SoftFloat 3 wrapper implementation.
#include "fp_soft.h"
#include "softfloat.h"

namespace llmcpp_fp {

static inline uint8_t to_sf_rm(uint8_t rm) {
  switch (rm & 7u) {
    case 0: return softfloat_round_near_even;
    case 1: return softfloat_round_minMag;
    case 2: return softfloat_round_min;
    case 3: return softfloat_round_max;
    case 4: return softfloat_round_near_maxMag;
    default: return softfloat_round_near_even;
  }
}

static inline void prep(uint8_t rm) {
  softfloat_detectTininess = softfloat_tininess_afterRounding;
  softfloat_roundingMode = to_sf_rm(rm);
  softfloat_exceptionFlags = 0;
}

static inline uint8_t take_flags() {
  uint8_t f = (uint8_t)(softfloat_exceptionFlags & 0x1fu);
  softfloat_exceptionFlags = 0;
  return f;
}

static inline float32_t mk32(uint32_t v) { float32_t x; x.v = v; return x; }
static inline float64_t mk64(uint64_t v) { float64_t x; x.v = v; return x; }

Res32 f32_fma(uint32_t a, uint32_t b, uint32_t c, uint8_t rm) { prep(rm); float32_t r = ::f32_mulAdd(mk32(a), mk32(b), mk32(c)); return {r.v, take_flags()}; }
Res32 f32_add(uint32_t a, uint32_t b, uint8_t rm) { prep(rm); float32_t r = ::f32_add(mk32(a), mk32(b)); return {r.v, take_flags()}; }
Res32 f32_sub(uint32_t a, uint32_t b, uint8_t rm) { prep(rm); float32_t r = ::f32_sub(mk32(a), mk32(b)); return {r.v, take_flags()}; }
Res32 f32_mul(uint32_t a, uint32_t b, uint8_t rm) { prep(rm); float32_t r = ::f32_mul(mk32(a), mk32(b)); return {r.v, take_flags()}; }
Res32 f32_div(uint32_t a, uint32_t b, uint8_t rm) { prep(rm); float32_t r = ::f32_div(mk32(a), mk32(b)); return {r.v, take_flags()}; }
Res32 f32_sqrt(uint32_t a, uint8_t rm) { prep(rm); float32_t r = ::f32_sqrt(mk32(a)); return {r.v, take_flags()}; }
Res32 f32_min(uint32_t a, uint32_t b) { prep(0); float32_t r = ::f32_min(mk32(a), mk32(b)); return {r.v, take_flags()}; }
Res32 f32_max(uint32_t a, uint32_t b) { prep(0); float32_t r = ::f32_max(mk32(a), mk32(b)); return {r.v, take_flags()}; }
ResBool f32_eq(uint32_t a, uint32_t b) { prep(0); bool r = ::f32_eq(mk32(a), mk32(b)); return {r, take_flags()}; }
ResBool f32_lt(uint32_t a, uint32_t b) { prep(0); bool r = ::f32_lt(mk32(a), mk32(b)); return {r, take_flags()}; }
ResBool f32_le(uint32_t a, uint32_t b) { prep(0); bool r = ::f32_le(mk32(a), mk32(b)); return {r, take_flags()}; }
uint16_t f32_classify(uint32_t a) { return (uint16_t)::f32_classify(mk32(a)); }

Res64 f64_fma(uint64_t a, uint64_t b, uint64_t c, uint8_t rm) { prep(rm); float64_t r = ::f64_mulAdd(mk64(a), mk64(b), mk64(c)); return {r.v, take_flags()}; }
Res64 f64_add(uint64_t a, uint64_t b, uint8_t rm) { prep(rm); float64_t r = ::f64_add(mk64(a), mk64(b)); return {r.v, take_flags()}; }
Res64 f64_sub(uint64_t a, uint64_t b, uint8_t rm) { prep(rm); float64_t r = ::f64_sub(mk64(a), mk64(b)); return {r.v, take_flags()}; }
Res64 f64_mul(uint64_t a, uint64_t b, uint8_t rm) { prep(rm); float64_t r = ::f64_mul(mk64(a), mk64(b)); return {r.v, take_flags()}; }
Res64 f64_div(uint64_t a, uint64_t b, uint8_t rm) { prep(rm); float64_t r = ::f64_div(mk64(a), mk64(b)); return {r.v, take_flags()}; }
Res64 f64_sqrt(uint64_t a, uint8_t rm) { prep(rm); float64_t r = ::f64_sqrt(mk64(a)); return {r.v, take_flags()}; }
Res64 f64_min(uint64_t a, uint64_t b) { prep(0); float64_t r = ::f64_min(mk64(a), mk64(b)); return {r.v, take_flags()}; }
Res64 f64_max(uint64_t a, uint64_t b) { prep(0); float64_t r = ::f64_max(mk64(a), mk64(b)); return {r.v, take_flags()}; }
ResBool f64_eq(uint64_t a, uint64_t b) { prep(0); bool r = ::f64_eq(mk64(a), mk64(b)); return {r, take_flags()}; }
ResBool f64_lt(uint64_t a, uint64_t b) { prep(0); bool r = ::f64_lt(mk64(a), mk64(b)); return {r, take_flags()}; }
ResBool f64_le(uint64_t a, uint64_t b) { prep(0); bool r = ::f64_le(mk64(a), mk64(b)); return {r, take_flags()}; }
uint16_t f64_classify(uint64_t a) { return (uint16_t)::f64_classify(mk64(a)); }

Res64 f32_to_f64(uint32_t a) { prep(0); float64_t r = ::f32_to_f64(mk32(a)); return {r.v, take_flags()}; }
Res32 f64_to_f32(uint64_t a, uint8_t rm) { prep(rm); float32_t r = ::f64_to_f32(mk64(a)); return {r.v, take_flags()}; }
Res32 i32_to_f32(int32_t a, uint8_t rm) { prep(rm); float32_t r = ::i32_to_f32(a); return {r.v, take_flags()}; }
Res32 ui32_to_f32(uint32_t a, uint8_t rm) { prep(rm); float32_t r = ::ui32_to_f32(a); return {r.v, take_flags()}; }
Res32 i64_to_f32(int64_t a, uint8_t rm) { prep(rm); float32_t r = ::i64_to_f32(a); return {r.v, take_flags()}; }
Res32 ui64_to_f32(uint64_t a, uint8_t rm) { prep(rm); float32_t r = ::ui64_to_f32(a); return {r.v, take_flags()}; }
Res64 i32_to_f64(int32_t a, uint8_t rm) { prep(rm); float64_t r = ::i32_to_f64(a); return {r.v, take_flags()}; }
Res64 ui32_to_f64(uint32_t a, uint8_t rm) { prep(rm); float64_t r = ::ui32_to_f64(a); return {r.v, take_flags()}; }
Res64 i64_to_f64(int64_t a, uint8_t rm) { prep(rm); float64_t r = ::i64_to_f64(a); return {r.v, take_flags()}; }
Res64 ui64_to_f64(uint64_t a, uint8_t rm) { prep(rm); float64_t r = ::ui64_to_f64(a); return {r.v, take_flags()}; }

Res64 f32_to_i32(uint32_t a, uint8_t rm) { prep(rm); int32_t r = (int32_t)::f32_to_i32(mk32(a), to_sf_rm(rm), true); return {(uint64_t)(int64_t)r, take_flags()}; }
Res64 f32_to_ui32(uint32_t a, uint8_t rm) { prep(rm); int32_t r = (int32_t)(uint32_t)::f32_to_ui32(mk32(a), to_sf_rm(rm), true); return {(uint64_t)(int64_t)r, take_flags()}; }
Res64 f32_to_i64(uint32_t a, uint8_t rm) { prep(rm); int64_t r = (int64_t)::f32_to_i64(mk32(a), to_sf_rm(rm), true); return {(uint64_t)r, take_flags()}; }
Res64 f32_to_ui64(uint32_t a, uint8_t rm) { prep(rm); uint64_t r = (uint64_t)::f32_to_ui64(mk32(a), to_sf_rm(rm), true); return {r, take_flags()}; }
Res64 f64_to_i32(uint64_t a, uint8_t rm) { prep(rm); int32_t r = (int32_t)::f64_to_i32(mk64(a), to_sf_rm(rm), true); return {(uint64_t)(int64_t)r, take_flags()}; }
Res64 f64_to_ui32(uint64_t a, uint8_t rm) { prep(rm); int32_t r = (int32_t)(uint32_t)::f64_to_ui32(mk64(a), to_sf_rm(rm), true); return {(uint64_t)(int64_t)r, take_flags()}; }
Res64 f64_to_i64(uint64_t a, uint8_t rm) { prep(rm); int64_t r = (int64_t)::f64_to_i64(mk64(a), to_sf_rm(rm), true); return {(uint64_t)r, take_flags()}; }
Res64 f64_to_ui64(uint64_t a, uint8_t rm) { prep(rm); uint64_t r = (uint64_t)::f64_to_ui64(mk64(a), to_sf_rm(rm), true); return {r, take_flags()}; }

// Berkeley HardFloat exact recoded <-> IEEE-754 converters
uint64_t f32_to_rec33(uint32_t ieee) {
  uint64_t sign = (ieee >> 31) & 1u;
  uint32_t expIn = (ieee >> 23) & 0xffu;
  uint32_t fractIn = ieee & 0x7fffffu;
  bool isZeroExp = (expIn == 0);
  bool isZeroFract = (fractIn == 0);
  if (isZeroExp && isZeroFract) return sign << 32;
  uint32_t normDist = isZeroExp ? (uint32_t)(__builtin_clz(fractIn) - 9) : 0u;
  uint32_t subnormFract = ((fractIn << normDist) << 1) & 0x7fffffu;
  uint32_t adjustedExp = (isZeroExp ? (uint32_t)(~normDist & 0x1ffu) : expIn) + (0x80u | (isZeroExp ? 2u : 1u));
  adjustedExp &= 0x1ffu;
  uint32_t expOut = adjustedExp;
  if (expIn == 0xffu) {
    expOut = isZeroFract ? 0x180u : 0x1c0u;
  }
  uint32_t fractOut = isZeroExp ? subnormFract : fractIn;
  return (sign << 32) | ((uint64_t)(expOut & 0x1ffu) << 23) | fractOut;
}

uint32_t rec33_to_f32(uint64_t rec) {
  uint32_t sign = (uint32_t)((rec >> 32) & 1u);
  uint32_t exp = (uint32_t)((rec >> 23) & 0x1ffu);
  uint32_t fract = (uint32_t)(rec & 0x7fffffu);
  uint32_t top3 = exp >> 6;
  if (top3 == 0) return sign << 31;  // zero
  if (top3 == 6) return (sign << 31) | (0xffu << 23);  // inf
  if (top3 == 7) return (sign << 31) | (0xffu << 23) | fract;  // NaN (preserves payload)
  if (exp < 0x82u) {
    uint32_t denormShift = 0x82u - exp;
    uint32_t fullSig = 0x800000u | fract;
    uint32_t f = (denormShift < 24u) ? (fullSig >> denormShift) : 0u;
    return (sign << 31) | (f & 0x7fffffu);
  }
  uint32_t ieeeExp = (exp - 0x81u) & 0xffu;
  return (sign << 31) | (ieeeExp << 23) | fract;
}

unsigned __int128 f64_to_rec65(uint64_t ieee) {
  unsigned __int128 sign = (ieee >> 63) & 1ull;
  uint32_t expIn = (uint32_t)((ieee >> 52) & 0x7ffu);
  uint64_t fractIn = ieee & 0xfffffffffffffull;
  bool isZeroExp = (expIn == 0);
  bool isZeroFract = (fractIn == 0);
  if (isZeroExp && isZeroFract) return sign << 64;
  uint32_t normDist = isZeroExp ? (uint32_t)(__builtin_clzll(fractIn) - 12) : 0u;
  uint64_t subnormFract = ((fractIn << normDist) << 1) & 0xfffffffffffffull;
  uint32_t adjustedExp = (isZeroExp ? (uint32_t)(~normDist & 0xfffu) : expIn) + (0x400u | (isZeroExp ? 2u : 1u));
  adjustedExp &= 0xfffu;
  uint32_t expOut = adjustedExp;
  if (expIn == 0x7ffu) {
    expOut = isZeroFract ? 0xc00u : 0xe00u;
  }
  uint64_t fractOut = isZeroExp ? subnormFract : fractIn;
  return (sign << 64) | ((unsigned __int128)(expOut & 0xfffu) << 52) | fractOut;
}

uint64_t rec65_to_f64(unsigned __int128 rec) {
  uint64_t sign = (uint64_t)((rec >> 64) & 1u);
  uint32_t exp = (uint32_t)((rec >> 52) & 0xfffu);
  uint64_t fract = (uint64_t)(rec & 0xfffffffffffffull);
  uint32_t top3 = exp >> 9;
  if (top3 == 0) return sign << 63;  // zero
  if (top3 == 6) return (sign << 63) | (0x7ffull << 52);  // inf
  if (top3 == 7) return (sign << 63) | (0x7ffull << 52) | fract;  // NaN
  if (exp < 0x402u) {
    uint32_t denormShift = 0x402u - exp;
    uint64_t fullSig = (1ull << 52) | fract;
    uint64_t f = (denormShift < 53u) ? (fullSig >> denormShift) : 0ull;
    return (sign << 63) | (f & 0xfffffffffffffull);
  }
  uint64_t ieeeExp = (uint64_t)((exp - 0x401u) & 0x7ffu);
  return (sign << 63) | (ieeeExp << 52) | fract;
}

}  // namespace llmcpp_fp
