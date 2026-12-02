// VeriMod SoftFloat 3 wrapper (exact IEEE-754 f32/f64 + Berkeley HardFloat rec33/rec65 helpers).
// Included automatically by llmcpp3_rt.h when present in the workspace.
// Rounding mode rm: 0=RNE, 1=RTZ, 2=RDN, 3=RUP, 4=RMM (standard RISC-V frm encoding).
// Flags returned: 5-bit RISC-V fflags (bit4=NV, bit3=DZ, bit2=OF, bit1=UF, bit0=NX).
#pragma once
#include <cstdint>

namespace llmcpp_fp {

struct Res32 { uint32_t v; uint8_t flags; };
struct Res64 { uint64_t v; uint8_t flags; };
struct ResBool { bool v; uint8_t flags; };

// Single-precision (IEEE-754 binary32)
Res32 f32_fma(uint32_t a, uint32_t b, uint32_t c, uint8_t rm);
Res32 f32_add(uint32_t a, uint32_t b, uint8_t rm);
Res32 f32_sub(uint32_t a, uint32_t b, uint8_t rm);
Res32 f32_mul(uint32_t a, uint32_t b, uint8_t rm);
Res32 f32_div(uint32_t a, uint32_t b, uint8_t rm);
Res32 f32_sqrt(uint32_t a, uint8_t rm);
Res32 f32_min(uint32_t a, uint32_t b);
Res32 f32_max(uint32_t a, uint32_t b);
ResBool f32_eq(uint32_t a, uint32_t b);
ResBool f32_lt(uint32_t a, uint32_t b);
ResBool f32_le(uint32_t a, uint32_t b);
uint16_t f32_classify(uint32_t a);

// Double-precision (IEEE-754 binary64)
Res64 f64_fma(uint64_t a, uint64_t b, uint64_t c, uint8_t rm);
Res64 f64_add(uint64_t a, uint64_t b, uint8_t rm);
Res64 f64_sub(uint64_t a, uint64_t b, uint8_t rm);
Res64 f64_mul(uint64_t a, uint64_t b, uint8_t rm);
Res64 f64_div(uint64_t a, uint64_t b, uint8_t rm);
Res64 f64_sqrt(uint64_t a, uint8_t rm);
Res64 f64_min(uint64_t a, uint64_t b);
Res64 f64_max(uint64_t a, uint64_t b);
ResBool f64_eq(uint64_t a, uint64_t b);
ResBool f64_lt(uint64_t a, uint64_t b);
ResBool f64_le(uint64_t a, uint64_t b);
uint16_t f64_classify(uint64_t a);

// Conversions (float <-> float, float <-> int)
Res64 f32_to_f64(uint32_t a);
Res32 f64_to_f32(uint64_t a, uint8_t rm);
Res32 i32_to_f32(int32_t a, uint8_t rm);
Res32 ui32_to_f32(uint32_t a, uint8_t rm);
Res32 i64_to_f32(int64_t a, uint8_t rm);
Res32 ui64_to_f32(uint64_t a, uint8_t rm);
Res64 i32_to_f64(int32_t a, uint8_t rm);
Res64 ui32_to_f64(uint32_t a, uint8_t rm);
Res64 i64_to_f64(int64_t a, uint8_t rm);
Res64 ui64_to_f64(uint64_t a, uint8_t rm);
Res64 f32_to_i32(uint32_t a, uint8_t rm);   // sign-extended 64-bit result
Res64 f32_to_ui32(uint32_t a, uint8_t rm);  // sign-extended 64-bit result
Res64 f32_to_i64(uint32_t a, uint8_t rm);
Res64 f32_to_ui64(uint32_t a, uint8_t rm);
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
