// VeriMod Spike-backed Berkeley SoftFloat 3 wrapper implementation.
// Reference semantics: Spike (riscv-isa-sim) softfloat + riscv/fp_arith.h + Zfa insns.
#include "fp_soft.h"
#include "softfloat.h"
#include <limits>
#include <type_traits>

namespace llmcpp_fp {

static inline uint8_t to_sf_rm(uint8_t rm) {
  switch (rm & 7u) {
    case 0: return softfloat_round_near_even;
    case 1: return softfloat_round_minMag;
    case 2: return softfloat_round_min;
    case 3: return softfloat_round_max;
    case 4: return softfloat_round_near_maxMag;
    case 6: return softfloat_round_odd;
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

static inline float16_t mk16(uint16_t v) { float16_t x; x.v = v; return x; }
static inline float32_t mk32(uint32_t v) { float32_t x; x.v = v; return x; }
static inline float64_t mk64(uint64_t v) { float64_t x; x.v = v; return x; }

// Spike riscv/fp_arith.h exact narrow saturating float->int helper (i8/u8/i16/u16)
template <typename I, typename F>
static inline I sf_float_to_int_narrow(F a, uint8_t rm) {
  prep(rm);
  uint8_t sf_rm = to_sf_rm(rm);
  if constexpr (std::is_signed_v<I>) {
    int64_t res = 0;
    if constexpr (std::is_same_v<F, float16_t>) res = ::f16_to_i64(a, sf_rm, true);
    else if constexpr (std::is_same_v<F, float32_t>) res = ::f32_to_i64(a, sf_rm, true);
    else res = ::f64_to_i64(a, sf_rm, true);
    if (res > (int64_t)std::numeric_limits<I>::max()) {
      softfloat_exceptionFlags = softfloat_flag_invalid;
      return std::numeric_limits<I>::max();
    }
    if (res < (int64_t)std::numeric_limits<I>::min()) {
      softfloat_exceptionFlags = softfloat_flag_invalid;
      return std::numeric_limits<I>::min();
    }
    return (I)res;
  } else {
    uint64_t res = 0;
    if constexpr (std::is_same_v<F, float16_t>) res = ::f16_to_ui64(a, sf_rm, true);
    else if constexpr (std::is_same_v<F, float32_t>) res = ::f32_to_ui64(a, sf_rm, true);
    else res = ::f64_to_ui64(a, sf_rm, true);
    if (res > (uint64_t)std::numeric_limits<I>::max()) {
      softfloat_exceptionFlags = softfloat_flag_invalid;
      return std::numeric_limits<I>::max();
    }
    return (I)res;
  }
}

// ---- Half-precision (f16) ----
Res16 f16_fma(uint16_t a, uint16_t b, uint16_t c, uint8_t rm) { prep(rm); float16_t r = ::f16_mulAdd(mk16(a), mk16(b), mk16(c)); return {r.v, take_flags()}; }
Res16 f16_add(uint16_t a, uint16_t b, uint8_t rm) { prep(rm); float16_t r = ::f16_add(mk16(a), mk16(b)); return {r.v, take_flags()}; }
Res16 f16_sub(uint16_t a, uint16_t b, uint8_t rm) { prep(rm); float16_t r = ::f16_sub(mk16(a), mk16(b)); return {r.v, take_flags()}; }
Res16 f16_mul(uint16_t a, uint16_t b, uint8_t rm) { prep(rm); float16_t r = ::f16_mul(mk16(a), mk16(b)); return {r.v, take_flags()}; }
Res16 f16_div(uint16_t a, uint16_t b, uint8_t rm) { prep(rm); float16_t r = ::f16_div(mk16(a), mk16(b)); return {r.v, take_flags()}; }
Res16 f16_sqrt(uint16_t a, uint8_t rm) { prep(rm); float16_t r = ::f16_sqrt(mk16(a)); return {r.v, take_flags()}; }
Res16 f16_min(uint16_t a, uint16_t b) { prep(0); float16_t r = ::f16_min(mk16(a), mk16(b)); return {r.v, take_flags()}; }
Res16 f16_max(uint16_t a, uint16_t b) { prep(0); float16_t r = ::f16_max(mk16(a), mk16(b)); return {r.v, take_flags()}; }
Res16 f16_minm(uint16_t a, uint16_t b) {
  prep(0);
  float16_t fa = mk16(a), fb = mk16(b);
  bool less = ::f16_lt_quiet(fa, fb) || (::f16_eq(fb, fa) && (a & 0x8000u));
  uint16_t r = (is_nan16(a) || is_nan16(b)) ? kCanonNaN16 : (less ? a : b);
  return {r, take_flags()};
}
Res16 f16_maxm(uint16_t a, uint16_t b) {
  prep(0);
  float16_t fa = mk16(a), fb = mk16(b);
  bool greater = ::f16_lt_quiet(fb, fa) || (::f16_eq(fb, fa) && (b & 0x8000u));
  uint16_t r = (is_nan16(a) || is_nan16(b)) ? kCanonNaN16 : (greater ? a : b);
  return {r, take_flags()};
}
ResBool f16_eq(uint16_t a, uint16_t b) { prep(0); bool r = ::f16_eq(mk16(a), mk16(b)); return {r, take_flags()}; }
ResBool f16_eq_signaling(uint16_t a, uint16_t b) { prep(0); bool r = ::f16_eq_signaling(mk16(a), mk16(b)); return {r, take_flags()}; }
ResBool f16_lt(uint16_t a, uint16_t b) { prep(0); bool r = ::f16_lt(mk16(a), mk16(b)); return {r, take_flags()}; }
ResBool f16_lt_quiet(uint16_t a, uint16_t b) { prep(0); bool r = ::f16_lt_quiet(mk16(a), mk16(b)); return {r, take_flags()}; }
ResBool f16_le(uint16_t a, uint16_t b) { prep(0); bool r = ::f16_le(mk16(a), mk16(b)); return {r, take_flags()}; }
ResBool f16_le_quiet(uint16_t a, uint16_t b) { prep(0); bool r = ::f16_le_quiet(mk16(a), mk16(b)); return {r, take_flags()}; }
uint16_t f16_classify(uint16_t a) { return (uint16_t)::f16_classify(mk16(a)); }
Res16 f16_rsqrte7(uint16_t a) { prep(0); float16_t r = ::f16_rsqrte7(mk16(a)); return {r.v, take_flags()}; }
Res16 f16_recip7(uint16_t a, uint8_t rm) { prep(rm); float16_t r = ::f16_recip7(mk16(a)); return {r.v, take_flags()}; }
Res16 f16_round(uint16_t a, uint8_t rm) { prep(rm); float16_t r = ::f16_roundToInt(mk16(a), to_sf_rm(rm), false); return {r.v, take_flags()}; }
Res16 f16_roundnx(uint16_t a, uint8_t rm) { prep(rm); float16_t r = ::f16_roundToInt(mk16(a), to_sf_rm(rm), true); return {r.v, take_flags()}; }
uint16_t f16_fli(uint8_t idx) {
  static constexpr uint16_t kTbl[32] = {
    0xbc00u, 0x0400u, 0x0100u, 0x0200u, 0x1c00u, 0x2000u, 0x2c00u, 0x3000u,
    0x3400u, 0x3500u, 0x3600u, 0x3700u, 0x3800u, 0x3900u, 0x3a00u, 0x3b00u,
    0x3c00u, 0x3d00u, 0x3e00u, 0x3f00u, 0x4000u, 0x4100u, 0x4200u, 0x4400u,
    0x4800u, 0x4c00u, 0x5800u, 0x5c00u, 0x7800u, 0x7c00u, 0x7c00u, kCanonNaN16
  };
  return kTbl[idx & 31u];
}

// ---- Single-precision (f32) ----
Res32 f32_fma(uint32_t a, uint32_t b, uint32_t c, uint8_t rm) { prep(rm); float32_t r = ::f32_mulAdd(mk32(a), mk32(b), mk32(c)); return {r.v, take_flags()}; }
Res32 f32_add(uint32_t a, uint32_t b, uint8_t rm) { prep(rm); float32_t r = ::f32_add(mk32(a), mk32(b)); return {r.v, take_flags()}; }
Res32 f32_sub(uint32_t a, uint32_t b, uint8_t rm) { prep(rm); float32_t r = ::f32_sub(mk32(a), mk32(b)); return {r.v, take_flags()}; }
Res32 f32_mul(uint32_t a, uint32_t b, uint8_t rm) { prep(rm); float32_t r = ::f32_mul(mk32(a), mk32(b)); return {r.v, take_flags()}; }
Res32 f32_div(uint32_t a, uint32_t b, uint8_t rm) { prep(rm); float32_t r = ::f32_div(mk32(a), mk32(b)); return {r.v, take_flags()}; }
Res32 f32_sqrt(uint32_t a, uint8_t rm) { prep(rm); float32_t r = ::f32_sqrt(mk32(a)); return {r.v, take_flags()}; }
Res32 f32_min(uint32_t a, uint32_t b) { prep(0); float32_t r = ::f32_min(mk32(a), mk32(b)); return {r.v, take_flags()}; }
Res32 f32_max(uint32_t a, uint32_t b) { prep(0); float32_t r = ::f32_max(mk32(a), mk32(b)); return {r.v, take_flags()}; }
Res32 f32_minm(uint32_t a, uint32_t b) {
  prep(0);
  float32_t fa = mk32(a), fb = mk32(b);
  bool less = ::f32_lt_quiet(fa, fb) || (::f32_eq(fb, fa) && (a & 0x80000000u));
  uint32_t r = (is_nan32(a) || is_nan32(b)) ? kCanonNaN32 : (less ? a : b);
  return {r, take_flags()};
}
Res32 f32_maxm(uint32_t a, uint32_t b) {
  prep(0);
  float32_t fa = mk32(a), fb = mk32(b);
  bool greater = ::f32_lt_quiet(fb, fa) || (::f32_eq(fb, fa) && (b & 0x80000000u));
  uint32_t r = (is_nan32(a) || is_nan32(b)) ? kCanonNaN32 : (greater ? a : b);
  return {r, take_flags()};
}
ResBool f32_eq(uint32_t a, uint32_t b) { prep(0); bool r = ::f32_eq(mk32(a), mk32(b)); return {r, take_flags()}; }
ResBool f32_eq_signaling(uint32_t a, uint32_t b) { prep(0); bool r = ::f32_eq_signaling(mk32(a), mk32(b)); return {r, take_flags()}; }
ResBool f32_lt(uint32_t a, uint32_t b) { prep(0); bool r = ::f32_lt(mk32(a), mk32(b)); return {r, take_flags()}; }
ResBool f32_lt_quiet(uint32_t a, uint32_t b) { prep(0); bool r = ::f32_lt_quiet(mk32(a), mk32(b)); return {r, take_flags()}; }
ResBool f32_le(uint32_t a, uint32_t b) { prep(0); bool r = ::f32_le(mk32(a), mk32(b)); return {r, take_flags()}; }
ResBool f32_le_quiet(uint32_t a, uint32_t b) { prep(0); bool r = ::f32_le_quiet(mk32(a), mk32(b)); return {r, take_flags()}; }
uint16_t f32_classify(uint32_t a) { return (uint16_t)::f32_classify(mk32(a)); }
Res32 f32_rsqrte7(uint32_t a) { prep(0); float32_t r = ::f32_rsqrte7(mk32(a)); return {r.v, take_flags()}; }
Res32 f32_recip7(uint32_t a, uint8_t rm) { prep(rm); float32_t r = ::f32_recip7(mk32(a)); return {r.v, take_flags()}; }
Res32 f32_round(uint32_t a, uint8_t rm) { prep(rm); float32_t r = ::f32_roundToInt(mk32(a), to_sf_rm(rm), false); return {r.v, take_flags()}; }
Res32 f32_roundnx(uint32_t a, uint8_t rm) { prep(rm); float32_t r = ::f32_roundToInt(mk32(a), to_sf_rm(rm), true); return {r.v, take_flags()}; }
uint32_t f32_fli(uint8_t idx) {
  static constexpr uint32_t kTbl[32] = {
    0xbf800000u, 0x00800000u, 0x37800000u, 0x38000000u, 0x3b800000u, 0x3c000000u, 0x3d800000u, 0x3e000000u,
    0x3e800000u, 0x3ea00000u, 0x3ec00000u, 0x3ee00000u, 0x3f000000u, 0x3f200000u, 0x3f400000u, 0x3f600000u,
    0x3f800000u, 0x3fa00000u, 0x3fc00000u, 0x3fe00000u, 0x40000000u, 0x40200000u, 0x40400000u, 0x40800000u,
    0x41000000u, 0x41800000u, 0x43000000u, 0x43800000u, 0x47000000u, 0x47800000u, 0x7f800000u, kCanonNaN32
  };
  return kTbl[idx & 31u];
}

// ---- Double-precision (f64) ----
Res64 f64_fma(uint64_t a, uint64_t b, uint64_t c, uint8_t rm) { prep(rm); float64_t r = ::f64_mulAdd(mk64(a), mk64(b), mk64(c)); return {r.v, take_flags()}; }
Res64 f64_add(uint64_t a, uint64_t b, uint8_t rm) { prep(rm); float64_t r = ::f64_add(mk64(a), mk64(b)); return {r.v, take_flags()}; }
Res64 f64_sub(uint64_t a, uint64_t b, uint8_t rm) { prep(rm); float64_t r = ::f64_sub(mk64(a), mk64(b)); return {r.v, take_flags()}; }
Res64 f64_mul(uint64_t a, uint64_t b, uint8_t rm) { prep(rm); float64_t r = ::f64_mul(mk64(a), mk64(b)); return {r.v, take_flags()}; }
Res64 f64_div(uint64_t a, uint64_t b, uint8_t rm) { prep(rm); float64_t r = ::f64_div(mk64(a), mk64(b)); return {r.v, take_flags()}; }
Res64 f64_sqrt(uint64_t a, uint8_t rm) { prep(rm); float64_t r = ::f64_sqrt(mk64(a)); return {r.v, take_flags()}; }
Res64 f64_min(uint64_t a, uint64_t b) { prep(0); float64_t r = ::f64_min(mk64(a), mk64(b)); return {r.v, take_flags()}; }
Res64 f64_max(uint64_t a, uint64_t b) { prep(0); float64_t r = ::f64_max(mk64(a), mk64(b)); return {r.v, take_flags()}; }
Res64 f64_minm(uint64_t a, uint64_t b) {
  prep(0);
  float64_t fa = mk64(a), fb = mk64(b);
  bool less = ::f64_lt_quiet(fa, fb) || (::f64_eq(fb, fa) && (a & 0x8000000000000000ull));
  uint64_t r = (is_nan64(a) || is_nan64(b)) ? kCanonNaN64 : (less ? a : b);
  return {r, take_flags()};
}
Res64 f64_maxm(uint64_t a, uint64_t b) {
  prep(0);
  float64_t fa = mk64(a), fb = mk64(b);
  bool greater = ::f64_lt_quiet(fb, fa) || (::f64_eq(fb, fa) && (b & 0x8000000000000000ull));
  uint64_t r = (is_nan64(a) || is_nan64(b)) ? kCanonNaN64 : (greater ? a : b);
  return {r, take_flags()};
}
ResBool f64_eq(uint64_t a, uint64_t b) { prep(0); bool r = ::f64_eq(mk64(a), mk64(b)); return {r, take_flags()}; }
ResBool f64_eq_signaling(uint64_t a, uint64_t b) { prep(0); bool r = ::f64_eq_signaling(mk64(a), mk64(b)); return {r, take_flags()}; }
ResBool f64_lt(uint64_t a, uint64_t b) { prep(0); bool r = ::f64_lt(mk64(a), mk64(b)); return {r, take_flags()}; }
ResBool f64_lt_quiet(uint64_t a, uint64_t b) { prep(0); bool r = ::f64_lt_quiet(mk64(a), mk64(b)); return {r, take_flags()}; }
ResBool f64_le(uint64_t a, uint64_t b) { prep(0); bool r = ::f64_le(mk64(a), mk64(b)); return {r, take_flags()}; }
ResBool f64_le_quiet(uint64_t a, uint64_t b) { prep(0); bool r = ::f64_le_quiet(mk64(a), mk64(b)); return {r, take_flags()}; }
uint16_t f64_classify(uint64_t a) { return (uint16_t)::f64_classify(mk64(a)); }
Res64 f64_rsqrte7(uint64_t a) { prep(0); float64_t r = ::f64_rsqrte7(mk64(a)); return {r.v, take_flags()}; }
Res64 f64_recip7(uint64_t a, uint8_t rm) { prep(rm); float64_t r = ::f64_recip7(mk64(a)); return {r.v, take_flags()}; }
Res64 f64_round(uint64_t a, uint8_t rm) { prep(rm); float64_t r = ::f64_roundToInt(mk64(a), to_sf_rm(rm), false); return {r.v, take_flags()}; }
Res64 f64_roundnx(uint64_t a, uint8_t rm) { prep(rm); float64_t r = ::f64_roundToInt(mk64(a), to_sf_rm(rm), true); return {r.v, take_flags()}; }
uint64_t f64_fli(uint8_t idx) {
  static constexpr uint64_t kTbl[32] = {
    0xbff0000000000000ull, 0x0010000000000000ull, 0x3ef0000000000000ull, 0x3f00000000000000ull,
    0x3f70000000000000ull, 0x3f80000000000000ull, 0x3fb0000000000000ull, 0x3fc0000000000000ull,
    0x3fd0000000000000ull, 0x3fd4000000000000ull, 0x3fd8000000000000ull, 0x3fdc000000000000ull,
    0x3fe0000000000000ull, 0x3fe4000000000000ull, 0x3fe8000000000000ull, 0x3fec000000000000ull,
    0x3ff0000000000000ull, 0x3ff4000000000000ull, 0x3ff8000000000000ull, 0x3ffc000000000000ull,
    0x4000000000000000ull, 0x4004000000000000ull, 0x4008000000000000ull, 0x4010000000000000ull,
    0x4020000000000000ull, 0x4030000000000000ull, 0x4060000000000000ull, 0x4070000000000000ull,
    0x40e0000000000000ull, 0x40f0000000000000ull, 0x7ff0000000000000ull, kCanonNaN64
  };
  return kTbl[idx & 31u];
}

// ---- Float <-> Float conversions ----
Res32 f16_to_f32(uint16_t a) { prep(0); float32_t r = ::f16_to_f32(mk16(a)); return {r.v, take_flags()}; }
Res64 f16_to_f64(uint16_t a) { prep(0); float64_t r = ::f16_to_f64(mk16(a)); return {r.v, take_flags()}; }
Res16 f32_to_f16(uint32_t a, uint8_t rm) { prep(rm); float16_t r = ::f32_to_f16(mk32(a)); return {r.v, take_flags()}; }
Res16 f32_to_f16_rod(uint32_t a) { return f32_to_f16(a, kRM_ROD); }
Res64 f32_to_f64(uint32_t a) { prep(0); float64_t r = ::f32_to_f64(mk32(a)); return {r.v, take_flags()}; }
Res16 f64_to_f16(uint64_t a, uint8_t rm) { prep(rm); float16_t r = ::f64_to_f16(mk64(a)); return {r.v, take_flags()}; }
Res32 f64_to_f32(uint64_t a, uint8_t rm) { prep(rm); float32_t r = ::f64_to_f32(mk64(a)); return {r.v, take_flags()}; }
Res32 f64_to_f32_rod(uint64_t a) { return f64_to_f32(a, kRM_ROD); }

// ---- Int -> Float conversions ----
Res16 i8_to_f16(int8_t a, uint8_t rm) { prep(rm); float16_t r = ::i32_to_f16((int32_t)a); return {r.v, take_flags()}; }
Res16 ui8_to_f16(uint8_t a, uint8_t rm) { prep(rm); float16_t r = ::ui32_to_f16((uint32_t)a); return {r.v, take_flags()}; }
Res16 i16_to_f16(int16_t a, uint8_t rm) { prep(rm); float16_t r = ::i32_to_f16((int32_t)a); return {r.v, take_flags()}; }
Res16 ui16_to_f16(uint16_t a, uint8_t rm) { prep(rm); float16_t r = ::ui32_to_f16((uint32_t)a); return {r.v, take_flags()}; }
Res16 i32_to_f16(int32_t a, uint8_t rm) { prep(rm); float16_t r = ::i32_to_f16(a); return {r.v, take_flags()}; }
Res16 ui32_to_f16(uint32_t a, uint8_t rm) { prep(rm); float16_t r = ::ui32_to_f16(a); return {r.v, take_flags()}; }
Res16 i64_to_f16(int64_t a, uint8_t rm) { prep(rm); float16_t r = ::i64_to_f16(a); return {r.v, take_flags()}; }
Res16 ui64_to_f16(uint64_t a, uint8_t rm) { prep(rm); float16_t r = ::ui64_to_f16(a); return {r.v, take_flags()}; }

Res32 i8_to_f32(int8_t a, uint8_t rm) { prep(rm); float32_t r = ::i32_to_f32((int32_t)a); return {r.v, take_flags()}; }
Res32 ui8_to_f32(uint8_t a, uint8_t rm) { prep(rm); float32_t r = ::ui32_to_f32((uint32_t)a); return {r.v, take_flags()}; }
Res32 i16_to_f32(int16_t a, uint8_t rm) { prep(rm); float32_t r = ::i32_to_f32((int32_t)a); return {r.v, take_flags()}; }
Res32 ui16_to_f32(uint16_t a, uint8_t rm) { prep(rm); float32_t r = ::ui32_to_f32((uint32_t)a); return {r.v, take_flags()}; }
Res32 i32_to_f32(int32_t a, uint8_t rm) { prep(rm); float32_t r = ::i32_to_f32(a); return {r.v, take_flags()}; }
Res32 ui32_to_f32(uint32_t a, uint8_t rm) { prep(rm); float32_t r = ::ui32_to_f32(a); return {r.v, take_flags()}; }
Res32 i64_to_f32(int64_t a, uint8_t rm) { prep(rm); float32_t r = ::i64_to_f32(a); return {r.v, take_flags()}; }
Res32 ui64_to_f32(uint64_t a, uint8_t rm) { prep(rm); float32_t r = ::ui64_to_f32(a); return {r.v, take_flags()}; }

Res64 i8_to_f64(int8_t a, uint8_t rm) { prep(rm); float64_t r = ::i32_to_f64((int32_t)a); return {r.v, take_flags()}; }
Res64 ui8_to_f64(uint8_t a, uint8_t rm) { prep(rm); float64_t r = ::ui32_to_f64((uint32_t)a); return {r.v, take_flags()}; }
Res64 i16_to_f64(int16_t a, uint8_t rm) { prep(rm); float64_t r = ::i32_to_f64((int32_t)a); return {r.v, take_flags()}; }
Res64 ui16_to_f64(uint16_t a, uint8_t rm) { prep(rm); float64_t r = ::ui32_to_f64((uint32_t)a); return {r.v, take_flags()}; }
Res64 i32_to_f64(int32_t a, uint8_t rm) { prep(rm); float64_t r = ::i32_to_f64(a); return {r.v, take_flags()}; }
Res64 ui32_to_f64(uint32_t a, uint8_t rm) { prep(rm); float64_t r = ::ui32_to_f64(a); return {r.v, take_flags()}; }
Res64 i64_to_f64(int64_t a, uint8_t rm) { prep(rm); float64_t r = ::i64_to_f64(a); return {r.v, take_flags()}; }
Res64 ui64_to_f64(uint64_t a, uint8_t rm) { prep(rm); float64_t r = ::ui64_to_f64(a); return {r.v, take_flags()}; }

// ---- Float -> Int conversions ----
Res8  f16_to_i8(uint16_t a, uint8_t rm) { int8_t r = sf_float_to_int_narrow<int8_t>(mk16(a), rm); return {(uint8_t)r, take_flags()}; }
Res8  f16_to_ui8(uint16_t a, uint8_t rm) { uint8_t r = sf_float_to_int_narrow<uint8_t>(mk16(a), rm); return {r, take_flags()}; }
Res16 f16_to_i16(uint16_t a, uint8_t rm) { int16_t r = sf_float_to_int_narrow<int16_t>(mk16(a), rm); return {(uint16_t)r, take_flags()}; }
Res16 f16_to_ui16(uint16_t a, uint8_t rm) { uint16_t r = sf_float_to_int_narrow<uint16_t>(mk16(a), rm); return {r, take_flags()}; }
Res64 f16_to_i32(uint16_t a, uint8_t rm) { prep(rm); int32_t r = (int32_t)::f16_to_i32(mk16(a), to_sf_rm(rm), true); return {(uint64_t)(int64_t)r, take_flags()}; }
Res64 f16_to_ui32(uint16_t a, uint8_t rm) { prep(rm); int32_t r = (int32_t)(uint32_t)::f16_to_ui32(mk16(a), to_sf_rm(rm), true); return {(uint64_t)(int64_t)r, take_flags()}; }
Res64 f16_to_i64(uint16_t a, uint8_t rm) { prep(rm); int64_t r = (int64_t)::f16_to_i64(mk16(a), to_sf_rm(rm), true); return {(uint64_t)r, take_flags()}; }
Res64 f16_to_ui64(uint16_t a, uint8_t rm) { prep(rm); uint64_t r = (uint64_t)::f16_to_ui64(mk16(a), to_sf_rm(rm), true); return {r, take_flags()}; }

Res8  f32_to_i8(uint32_t a, uint8_t rm) { int8_t r = sf_float_to_int_narrow<int8_t>(mk32(a), rm); return {(uint8_t)r, take_flags()}; }
Res8  f32_to_ui8(uint32_t a, uint8_t rm) { uint8_t r = sf_float_to_int_narrow<uint8_t>(mk32(a), rm); return {r, take_flags()}; }
Res16 f32_to_i16(uint32_t a, uint8_t rm) { int16_t r = sf_float_to_int_narrow<int16_t>(mk32(a), rm); return {(uint16_t)r, take_flags()}; }
Res16 f32_to_ui16(uint32_t a, uint8_t rm) { uint16_t r = sf_float_to_int_narrow<uint16_t>(mk32(a), rm); return {r, take_flags()}; }
Res64 f32_to_i32(uint32_t a, uint8_t rm) { prep(rm); int32_t r = (int32_t)::f32_to_i32(mk32(a), to_sf_rm(rm), true); return {(uint64_t)(int64_t)r, take_flags()}; }
Res64 f32_to_ui32(uint32_t a, uint8_t rm) { prep(rm); int32_t r = (int32_t)(uint32_t)::f32_to_ui32(mk32(a), to_sf_rm(rm), true); return {(uint64_t)(int64_t)r, take_flags()}; }
Res64 f32_to_i64(uint32_t a, uint8_t rm) { prep(rm); int64_t r = (int64_t)::f32_to_i64(mk32(a), to_sf_rm(rm), true); return {(uint64_t)r, take_flags()}; }
Res64 f32_to_ui64(uint32_t a, uint8_t rm) { prep(rm); uint64_t r = (uint64_t)::f32_to_ui64(mk32(a), to_sf_rm(rm), true); return {r, take_flags()}; }

Res8  f64_to_i8(uint64_t a, uint8_t rm) { int8_t r = sf_float_to_int_narrow<int8_t>(mk64(a), rm); return {(uint8_t)r, take_flags()}; }
Res8  f64_to_ui8(uint64_t a, uint8_t rm) { uint8_t r = sf_float_to_int_narrow<uint8_t>(mk64(a), rm); return {r, take_flags()}; }
Res16 f64_to_i16(uint64_t a, uint8_t rm) { int16_t r = sf_float_to_int_narrow<int16_t>(mk64(a), rm); return {(uint16_t)r, take_flags()}; }
Res16 f64_to_ui16(uint64_t a, uint8_t rm) { uint16_t r = sf_float_to_int_narrow<uint16_t>(mk64(a), rm); return {r, take_flags()}; }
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
