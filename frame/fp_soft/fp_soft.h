// VeriMod Spike-backed SoftFloat 3 wrapper (exact IEEE-754 f16/f32/f64, Zfh/Zvfh, Zfa, RVV est7,
// full int<->float conversions, and Berkeley HardFloat rec33/rec65 helpers).
// Included automatically via model_includes.txt when spec["fp_soft"] is true.
// Rounding mode rm: 0=RNE, 1=RTZ, 2=RDN, 3=RUP, 4=RMM, 6=ROD (vfncvt.rod.f.f.w).
// Flags returned: 5-bit RISC-V fflags (bit4=NV, bit3=DZ, bit2=OF, bit1=UF, bit0=NX).
#pragma once
#include <cstdint>

namespace llmcpp_fp {

struct Res8 { uint8_t v; uint8_t flags; };
struct Res16 { uint16_t v; uint8_t flags; };
struct Res32 { uint32_t v; uint8_t flags; };
struct Res64 { uint64_t v; uint8_t flags; };
struct ResBool { bool v; uint8_t flags; };

// RISC-V rounding mode encodings (+ SoftFloat ROD=6 for vfncvt.rod.f.f.w)
inline constexpr uint8_t kRM_RNE = 0;
inline constexpr uint8_t kRM_RTZ = 1;
inline constexpr uint8_t kRM_RDN = 2;
inline constexpr uint8_t kRM_RUP = 3;
inline constexpr uint8_t kRM_RMM = 4;
inline constexpr uint8_t kRM_ROD = 6;

// RISC-V canonical quiet NaNs & NaN-boxing helpers
inline constexpr uint16_t kCanonNaN16 = 0x7e00u;
inline constexpr uint32_t kCanonNaN32 = 0x7fc00000u;
inline constexpr uint64_t kCanonNaN64 = 0x7ff8000000000000ull;

inline constexpr bool is_nan16(uint16_t v) { return (v & 0x7fffu) > 0x7c00u; }
inline constexpr bool is_nan32(uint32_t v) { return (v & 0x7fffffffu) > 0x7f800000u; }
inline constexpr bool is_nan64(uint64_t v) { return (v & 0x7fffffffffffffffull) > 0x7ff0000000000000ull; }
inline constexpr bool is_snan16(uint16_t v) { return ((v & 0x7e00u) == 0x7c00u) && ((v & 0x01ffu) != 0); }
inline constexpr bool is_snan32(uint32_t v) { return ((v & 0x7fc00000u) == 0x7f800000u) && ((v & 0x003fffffu) != 0); }
inline constexpr bool is_snan64(uint64_t v) { return ((v & 0x7ff8000000000000ull) == 0x7ff0000000000000ull) && ((v & 0x0007ffffffffffffull) != 0); }

inline constexpr uint16_t unbox_f16(uint64_t r) { return ((r >> 16) == 0xffffffffffffull) ? (uint16_t)r : kCanonNaN16; }
inline constexpr uint32_t unbox_f32(uint64_t r) { return ((r >> 32) == 0xffffffffull) ? (uint32_t)r : kCanonNaN32; }
inline constexpr uint64_t box_f16(uint16_t v) { return 0xffffffffffff0000ull | (uint64_t)v; }
inline constexpr uint64_t box_f32(uint32_t v) { return 0xffffffff00000000ull | (uint64_t)v; }

// Half-precision (IEEE-754 binary16, Zfh / Zvfh)
Res16 f16_fma(uint16_t a, uint16_t b, uint16_t c, uint8_t rm);
Res16 f16_add(uint16_t a, uint16_t b, uint8_t rm);
Res16 f16_sub(uint16_t a, uint16_t b, uint8_t rm);
Res16 f16_mul(uint16_t a, uint16_t b, uint8_t rm);
Res16 f16_div(uint16_t a, uint16_t b, uint8_t rm);
Res16 f16_sqrt(uint16_t a, uint8_t rm);
Res16 f16_min(uint16_t a, uint16_t b);
Res16 f16_max(uint16_t a, uint16_t b);
Res16 f16_minm(uint16_t a, uint16_t b);       // Zfa fminm.h (NaN-propagating)
Res16 f16_maxm(uint16_t a, uint16_t b);       // Zfa fmaxm.h (NaN-propagating)
ResBool f16_eq(uint16_t a, uint16_t b);
ResBool f16_eq_signaling(uint16_t a, uint16_t b);
ResBool f16_lt(uint16_t a, uint16_t b);
ResBool f16_lt_quiet(uint16_t a, uint16_t b);
ResBool f16_le(uint16_t a, uint16_t b);
ResBool f16_le_quiet(uint16_t a, uint16_t b);
uint16_t f16_classify(uint16_t a);
Res16 f16_rsqrte7(uint16_t a);                // RVV vfrsqrt7.v
Res16 f16_recip7(uint16_t a, uint8_t rm);     // RVV vfrec7.v
Res16 f16_round(uint16_t a, uint8_t rm);      // Zfa fround.h (exact=false)
Res16 f16_roundnx(uint16_t a, uint8_t rm);    // Zfa froundnx.h (exact=true)
uint16_t f16_fli(uint8_t idx);                // Zfa fli.h (idx & 31)

// Single-precision (IEEE-754 binary32)
Res32 f32_fma(uint32_t a, uint32_t b, uint32_t c, uint8_t rm);
Res32 f32_add(uint32_t a, uint32_t b, uint8_t rm);
Res32 f32_sub(uint32_t a, uint32_t b, uint8_t rm);
Res32 f32_mul(uint32_t a, uint32_t b, uint8_t rm);
Res32 f32_div(uint32_t a, uint32_t b, uint8_t rm);
Res32 f32_sqrt(uint32_t a, uint8_t rm);
Res32 f32_min(uint32_t a, uint32_t b);
Res32 f32_max(uint32_t a, uint32_t b);
Res32 f32_minm(uint32_t a, uint32_t b);       // Zfa fminm.s
Res32 f32_maxm(uint32_t a, uint32_t b);       // Zfa fmaxm.s
ResBool f32_eq(uint32_t a, uint32_t b);
ResBool f32_eq_signaling(uint32_t a, uint32_t b);
ResBool f32_lt(uint32_t a, uint32_t b);
ResBool f32_lt_quiet(uint32_t a, uint32_t b);
ResBool f32_le(uint32_t a, uint32_t b);
ResBool f32_le_quiet(uint32_t a, uint32_t b);
uint16_t f32_classify(uint32_t a);
Res32 f32_rsqrte7(uint32_t a);                // RVV vfrsqrt7.v
Res32 f32_recip7(uint32_t a, uint8_t rm);     // RVV vfrec7.v
Res32 f32_round(uint32_t a, uint8_t rm);      // Zfa fround.s
Res32 f32_roundnx(uint32_t a, uint8_t rm);    // Zfa froundnx.s
uint32_t f32_fli(uint8_t idx);                // Zfa fli.s (idx & 31)

// Double-precision (IEEE-754 binary64)
Res64 f64_fma(uint64_t a, uint64_t b, uint64_t c, uint8_t rm);
Res64 f64_add(uint64_t a, uint64_t b, uint8_t rm);
Res64 f64_sub(uint64_t a, uint64_t b, uint8_t rm);
Res64 f64_mul(uint64_t a, uint64_t b, uint8_t rm);
Res64 f64_div(uint64_t a, uint64_t b, uint8_t rm);
Res64 f64_sqrt(uint64_t a, uint8_t rm);
Res64 f64_min(uint64_t a, uint64_t b);
Res64 f64_max(uint64_t a, uint64_t b);
Res64 f64_minm(uint64_t a, uint64_t b);       // Zfa fminm.d
Res64 f64_maxm(uint64_t a, uint64_t b);       // Zfa fmaxm.d
ResBool f64_eq(uint64_t a, uint64_t b);
ResBool f64_eq_signaling(uint64_t a, uint64_t b);
ResBool f64_lt(uint64_t a, uint64_t b);
ResBool f64_lt_quiet(uint64_t a, uint64_t b);
ResBool f64_le(uint64_t a, uint64_t b);
ResBool f64_le_quiet(uint64_t a, uint64_t b);
uint16_t f64_classify(uint64_t a);
Res64 f64_rsqrte7(uint64_t a);                // RVV vfrsqrt7.v
Res64 f64_recip7(uint64_t a, uint8_t rm);     // RVV vfrec7.v
Res64 f64_round(uint64_t a, uint8_t rm);      // Zfa fround.d
Res64 f64_roundnx(uint64_t a, uint8_t rm);    // Zfa froundnx.d
uint64_t f64_fli(uint8_t idx);                // Zfa fli.d (idx & 31)

// Float <-> Float conversions (pass rm=kRM_ROD for vfncvt.rod.f.f.w)
Res32 f16_to_f32(uint16_t a);
Res64 f16_to_f64(uint16_t a);
Res16 f32_to_f16(uint32_t a, uint8_t rm);
Res16 f32_to_f16_rod(uint32_t a);
Res64 f32_to_f64(uint32_t a);
Res16 f64_to_f16(uint64_t a, uint8_t rm);
Res32 f64_to_f32(uint64_t a, uint8_t rm);
Res32 f64_to_f32_rod(uint64_t a);

// Integer -> Float conversions (8/16/32/64-bit signed & unsigned -> f16/f32/f64)
Res16 i8_to_f16(int8_t a, uint8_t rm);
Res16 ui8_to_f16(uint8_t a, uint8_t rm);
Res16 i16_to_f16(int16_t a, uint8_t rm);
Res16 ui16_to_f16(uint16_t a, uint8_t rm);
Res16 i32_to_f16(int32_t a, uint8_t rm);
Res16 ui32_to_f16(uint32_t a, uint8_t rm);
Res16 i64_to_f16(int64_t a, uint8_t rm);
Res16 ui64_to_f16(uint64_t a, uint8_t rm);

Res32 i8_to_f32(int8_t a, uint8_t rm);
Res32 ui8_to_f32(uint8_t a, uint8_t rm);
Res32 i16_to_f32(int16_t a, uint8_t rm);
Res32 ui16_to_f32(uint16_t a, uint8_t rm);
Res32 i32_to_f32(int32_t a, uint8_t rm);
Res32 ui32_to_f32(uint32_t a, uint8_t rm);
Res32 i64_to_f32(int64_t a, uint8_t rm);
Res32 ui64_to_f32(uint64_t a, uint8_t rm);

Res64 i8_to_f64(int8_t a, uint8_t rm);
Res64 ui8_to_f64(uint8_t a, uint8_t rm);
Res64 i16_to_f64(int16_t a, uint8_t rm);
Res64 ui16_to_f64(uint16_t a, uint8_t rm);
Res64 i32_to_f64(int32_t a, uint8_t rm);
Res64 ui32_to_f64(uint32_t a, uint8_t rm);
Res64 i64_to_f64(int64_t a, uint8_t rm);
Res64 ui64_to_f64(uint64_t a, uint8_t rm);

// Float -> Integer conversions (exact RISC-V saturation + fflags)
Res8  f16_to_i8(uint16_t a, uint8_t rm);
Res8  f16_to_ui8(uint16_t a, uint8_t rm);
Res16 f16_to_i16(uint16_t a, uint8_t rm);
Res16 f16_to_ui16(uint16_t a, uint8_t rm);
Res64 f16_to_i32(uint16_t a, uint8_t rm);   // sign-extended 64-bit result
Res64 f16_to_ui32(uint16_t a, uint8_t rm);  // sign-extended 64-bit result
Res64 f16_to_i64(uint16_t a, uint8_t rm);
Res64 f16_to_ui64(uint16_t a, uint8_t rm);

Res8  f32_to_i8(uint32_t a, uint8_t rm);
Res8  f32_to_ui8(uint32_t a, uint8_t rm);
Res16 f32_to_i16(uint32_t a, uint8_t rm);
Res16 f32_to_ui16(uint32_t a, uint8_t rm);
Res64 f32_to_i32(uint32_t a, uint8_t rm);   // sign-extended 64-bit result
Res64 f32_to_ui32(uint32_t a, uint8_t rm);  // sign-extended 64-bit result
Res64 f32_to_i64(uint32_t a, uint8_t rm);
Res64 f32_to_ui64(uint32_t a, uint8_t rm);

Res8  f64_to_i8(uint64_t a, uint8_t rm);
Res8  f64_to_ui8(uint64_t a, uint8_t rm);
Res16 f64_to_i16(uint64_t a, uint8_t rm);
Res16 f64_to_ui16(uint64_t a, uint8_t rm);
Res64 f64_to_i32(uint64_t a, uint8_t rm);   // sign-extended 64-bit result
Res64 f64_to_ui32(uint64_t a, uint8_t rm);  // sign-extended 64-bit result
Res64 f64_to_i64(uint64_t a, uint8_t rm);
Res64 f64_to_ui64(uint64_t a, uint8_t rm);

// Berkeley HardFloat recoded <-> IEEE-754 converters (exact match to hardfloat recFNFromFN / fNFromRecFN)
uint64_t f32_to_rec33(uint32_t ieee);
uint32_t rec33_to_f32(uint64_t rec);
unsigned __int128 f64_to_rec65(uint64_t ieee);
uint64_t rec65_to_f64(unsigned __int128 rec);

}  // namespace llmcpp_fp
