// Unit test for Spike-backed fp_soft.h (llmcpp_fp) and vec_soft.h (llmcpp_vec).
// Build & run:
//   FP_LD=$(bash fp_soft/ldflags.sh)
//   clang++ -std=c++20 -O2 -Ifp_soft -Ivec_soft test_fp_vec_soft.cpp $FP_LD -o /tmp/test_fp_vec_soft && /tmp/test_fp_vec_soft
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <limits>
#include "fp_soft.h"
#include "vec_soft.h"

using namespace llmcpp_fp;
using namespace llmcpp_vec;

static constexpr uint8_t kNV = 16, kDZ = 8, kOF = 4, kUF = 2, kNX = 1;

static void test_fp_f16_zfa_rvv() {
  // Basic f16 ops: 1.5 (0x3e00) + 2.25 (0x4080) = 3.75 (0x4380)
  auto r16 = f16_add(0x3e00, 0x4080, kRM_RNE);
  assert(r16.v == 0x4380 && r16.flags == 0);
  r16 = f16_fma(0x3e00, 0x4000, 0x3800, kRM_RNE);  // 1.5 * 2.0 + 0.5 = 3.5 (0x4300)
  assert(r16.v == 0x4300 && r16.flags == 0);
  r16 = f16_sqrt(0x4400, kRM_RNE);  // sqrt(4.0) = 2.0 (0x4000)
  assert(r16.v == 0x4000 && r16.flags == 0);
  r16 = f16_div(0x3c00, 0x0000, kRM_RNE);  // 1.0 / +0.0 = +Inf, DZ
  assert(r16.v == 0x7c00 && r16.flags == kDZ);
  r16 = f16_mul(0x0001, 0x0001, kRM_RNE);  // min subnormal^2 -> +0.0, UF|NX
  assert(r16.v == 0x0000 && r16.flags == (kUF | kNX));

  // fmin/fmax vs Zfa fminm/fmaxm on -0.0 / +0.0 / qNaN / sNaN
  assert(f16_min(0x8000, 0x0000).v == 0x8000);
  assert(f16_max(0x8000, 0x0000).v == 0x0000);
  assert(f16_min(kCanonNaN16, 0x3c00).v == 0x3c00 && f16_min(kCanonNaN16, 0x3c00).flags == 0);
  assert(f16_minm(kCanonNaN16, 0x3c00).v == kCanonNaN16 && f16_minm(kCanonNaN16, 0x3c00).flags == 0);
  assert(f16_minm(0x7c01, 0x3c00).v == kCanonNaN16 && f16_minm(0x7c01, 0x3c00).flags == kNV);
  assert(f16_maxm(0x8000, 0x0000).v == 0x0000 && f16_maxm(0x8000, 0x0000).flags == 0);
  assert(f32_minm(0x80000000u, 0x00000000u).v == 0x80000000u);
  assert(f32_minm(kCanonNaN32, 0x3f800000u).v == kCanonNaN32 && f32_minm(kCanonNaN32, 0x3f800000u).flags == 0);
  assert(f32_maxm(0x7f800001u, 0x3f800000u).v == kCanonNaN32 && f32_maxm(0x7f800001u, 0x3f800000u).flags == kNV);
  assert(f64_minm(0x8000000000000000ull, 0ull).v == 0x8000000000000000ull);
  assert(f64_maxm(kCanonNaN64, 0x3ff0000000000000ull).v == kCanonNaN64);

  // Quiet vs signaling comparisons
  auto b = f16_lt(kCanonNaN16, 0x3c00);
  assert(!b.v && b.flags == kNV);
  b = f16_lt_quiet(kCanonNaN16, 0x3c00);
  assert(!b.v && b.flags == 0);
  b = f16_lt_quiet(0x7c01, 0x3c00);  // sNaN still signals NV
  assert(!b.v && b.flags == kNV);
  b = f32_eq_signaling(kCanonNaN32, 0x3f800000u);
  assert(!b.v && b.flags == kNV);
  b = f64_le_quiet(kCanonNaN64, 0x3ff0000000000000ull);
  assert(!b.v && b.flags == 0);

  // RVV rsqrte7 & recip7
  assert(f16_rsqrte7(0x8000).v == 0xfc00 && f16_rsqrte7(0x8000).flags == kDZ);  // -0.0 -> -Inf, DZ
  assert(f16_rsqrte7(0xbc00).v == kCanonNaN16 && f16_rsqrte7(0xbc00).flags == kNV);  // -1.0 -> qNaN, NV
  assert(f32_rsqrte7(0x3f800000u).flags == 0);  // 1.0 -> ~1.0, exact table entry
  assert(f32_recip7(0x00000000u, kRM_RNE).v == 0x7f800000u && f32_recip7(0x00000000u, kRM_RNE).flags == kDZ);
  // Very small subnormal overflows recip7 -> depends on rounding mode (RTZ -> max finite, RNE -> +Inf)
  auto rec_rne = f16_recip7(0x0001u, kRM_RNE);
  auto rec_rtz = f16_recip7(0x0001u, kRM_RTZ);
  assert(rec_rne.v == 0x7c00u && (rec_rne.flags == (kOF | kNX)));
  assert(rec_rtz.v == 0x7bffu && (rec_rtz.flags == (kOF | kNX)));

  // Zfa round / roundnx / fli
  auto rnd = f32_round(0x3fc00000u, kRM_RNE);  // 1.5 -> 2.0, exact=false => no NX
  assert(rnd.v == 0x40000000u && rnd.flags == 0);
  auto rndnx = f32_roundnx(0x3fc00000u, kRM_RNE);  // 1.5 -> 2.0, exact=true => NX
  assert(rndnx.v == 0x40000000u && rndnx.flags == kNX);
  assert(f16_fli(0) == 0xbc00u && f16_fli(16) == 0x3c00u && f16_fli(29) == 0x7c00u && f16_fli(31) == kCanonNaN16);
  assert(f32_fli(0) == 0xbf800000u && f32_fli(16) == 0x3f800000u && f32_fli(29) == 0x47800000u && f32_fli(31) == kCanonNaN32);
  assert(f64_fli(0) == 0xbff0000000000000ull && f64_fli(16) == 0x3ff0000000000000ull && f64_fli(31) == kCanonNaN64);

  // Round-to-odd (vfncvt.rod.f.f.w): 1.0 + 2^-24 (0x3ff0000000000001) -> f32 must jam LSB=1 (0x3f800001)
  auto rod32 = f64_to_f32_rod(0x3ff0000000000001ull);
  assert(rod32.v == 0x3f800001u && rod32.flags == kNX);
  auto rod16 = f32_to_f16_rod(0x3f800001u);  // 1.0 + 2^-23 -> f16 must jam LSB=1 (0x3c01)
  assert(rod16.v == 0x3c01u && rod16.flags == kNX);

  // Narrowing float -> int saturation (must set ONLY NV, clear NX when out of range!)
  auto c8 = f32_to_i8(0x43488000u, kRM_RNE);  // 200.5 -> +127, NV only (no NX!)
  assert((int8_t)c8.v == 127 && c8.flags == kNV);
  c8 = f32_to_i8(0xc3488000u, kRM_RNE);       // -200.5 -> -128, NV only
  assert((int8_t)c8.v == -128 && c8.flags == kNV);
  c8 = f32_to_i8(kCanonNaN32, kRM_RNE);       // NaN -> +127, NV
  assert((int8_t)c8.v == 127 && c8.flags == kNV);
  auto cu8 = f32_to_ui8(0x43808000u, kRM_RNE);  // 257.0 -> 255, NV only
  assert(cu8.v == 255 && cu8.flags == kNV);
  cu8 = f32_to_ui8(0xbf800000u, kRM_RNE);     // -1.0 -> 0, NV
  assert(cu8.v == 0 && cu8.flags == kNV);
  cu8 = f32_to_ui8(0xbec00000u, kRM_RTZ);     // -0.375 RTZ -> 0, NX only (in range!)
  assert(cu8.v == 0 && cu8.flags == kNX);
  cu8 = f32_to_ui8(kCanonNaN32, kRM_RNE);     // NaN -> 255, NV
  assert(cu8.v == 255 && cu8.flags == kNV);

  auto c16 = f64_to_i16(0x40f0000000000000ull, kRM_RNE);  // 65536.0 -> 32767, NV
  assert((int16_t)c16.v == 32767 && c16.flags == kNV);
  auto cu16 = f16_to_ui16(0x7c00u, kRM_RNE);  // +Inf -> 65535, NV
  assert(cu16.v == 65535 && cu16.flags == kNV);
  cu16 = f16_to_ui16(0xfc00u, kRM_RNE);       // -Inf -> 0, NV
  assert(cu16.v == 0 && cu16.flags == kNV);

  // NaN-boxing helpers
  assert(unbox_f16(box_f16(0x3c00u)) == 0x3c00u);
  assert(unbox_f16(0x0000000000003c00ull) == kCanonNaN16);
  assert(unbox_f32(box_f32(0x3f800000u)) == 0x3f800000u);
  assert(unbox_f32(0x000000003f800000ull) == kCanonNaN32);
}

static void test_vec_fixed_point_and_int() {
  // vsadd / vssub / vsaddu / vssubu across SEWs
  auto s = vsadd(120, 20, 8);
  assert(s.v == 127 && s.sat);
  s = vsadd((uint8_t)-100, (uint8_t)-50, 8);
  assert(s.v == (uint8_t)-128 && s.sat);
  s = vsadd(10, 20, 8);
  assert(s.v == 30 && !s.sat);
  s = vsaddu(200, 100, 8);
  assert(s.v == 255 && s.sat);
  s = vssubu(10, 20, 8);
  assert(s.v == 0 && s.sat);
  s = vssub((uint64_t)std::numeric_limits<int64_t>::min(), 1, 64);
  assert(s.v == (uint64_t)std::numeric_limits<int64_t>::min() && s.sat);

  // vaadd / vasub / vaaddu / vasubu all 4 vxrm modes
  // (3 + 4) = 7 = 0b111, gb=1: RNU->4, RNE->4 (3 is odd -> rounds up to 4), RDN->3, ROD->3 (bit1 is 1 already!)
  assert(vaadd(3, 4, kVXRM_RNU, 8) == 4);
  assert(vaadd(3, 4, kVXRM_RNE, 8) == 4);
  assert(vaadd(3, 4, kVXRM_RDN, 8) == 3);
  assert(vaadd(3, 4, kVXRM_ROD, 8) == 3);
  // (2 + 3) = 5 = 0b101, gb=1: RNU->3, RNE->2 (2 is even!), RDN->2, ROD->3 (bit1=0 & bit0=1 -> jam to 3)
  assert(vaadd(2, 3, kVXRM_RNU, 8) == 3);
  assert(vaadd(2, 3, kVXRM_RNE, 8) == 2);
  assert(vaadd(2, 3, kVXRM_RDN, 8) == 2);
  assert(vaadd(2, 3, kVXRM_ROD, 8) == 3);
  // vasubu(0, 1, sew=8): diff = -1 -> RDN: -1 (0xff), RNU: 0 (0x00)
  assert(vasubu(0, 1, kVXRM_RDN, 8) == 0xffu);
  assert(vasubu(0, 1, kVXRM_RNU, 8) == 0x00u);
  // vaaddu(255, 255, sew=8): sum = 510 -> 255
  assert(vaaddu(255, 255, kVXRM_RDN, 8) == 255u);

  // vsmul: INT_MIN * INT_MIN saturates to INT_MAX
  s = vsmul(0x80u, 0x80u, kVXRM_RNE, 8);
  assert(s.v == 0x7fu && s.sat);
  s = vsmul(0x8000000000000000ull, 0x8000000000000000ull, kVXRM_RNU, 64);
  assert(s.v == 0x7fffffffffffffffull && s.sat);
  // (-64) * (-64) = 4096 >> 7 = 32 (exact, no sat)
  s = vsmul((uint8_t)-64, (uint8_t)-64, kVXRM_RNE, 8);
  assert(s.v == 32 && !s.sat);

  // vssrl / vssra including shamt=0
  assert(vssrl(0xab, 0, kVXRM_RNU, 8) == 0xab);
  assert(vssra((uint8_t)-5, 1, kVXRM_RNU, 8) == (uint8_t)-2);  // -5 + 1 = -4 >> 1 = -2
  assert(vssra((uint8_t)-5, 1, kVXRM_RDN, 8) == (uint8_t)-3);  // -5 >> 1 = -3
  assert(vssra((uint8_t)-5, 1, kVXRM_RNE, 8) == (uint8_t)-2);  // -2.5 -> -2 (even)

  // vnclip / vnclipu
  s = vnclip(0x0100, 0, kVXRM_RDN, 8);  // 256 -> 127, sat
  assert(s.v == 127 && s.sat);
  s = vnclip((uint16_t)-200, 0, kVXRM_RDN, 8);  // -200 -> -128, sat
  assert(s.v == (uint8_t)-128 && s.sat);
  s = vnclipu(0x01ff, 1, kVXRM_RNU, 8);  // (511+1)>>1 = 256 -> 255, sat!
  assert(s.v == 255 && s.sat);
  s = vnclipu(0x01ff, 1, kVXRM_RDN, 8);  // 511>>1 = 255, no sat!
  assert(s.v == 255 && !s.sat);

  // vmulh / vmulhu / vmulhsu
  assert(vmulh(0x80, 0x80, 8) == 0x40);  // (-128)*(-128)=16384 >> 8 = 64
  assert(vmulhu(0xff, 0xff, 8) == 0xfe);  // 255*255=65025 >> 8 = 254
  assert(vmulhsu(0x8000000000000000ull, 0xffffffffffffffffull, 64) == 0x8000000000000000ull);

  // vdiv / vdivu / vrem / vremu edge cases
  assert(vdiv(5, 0, 8) == 0xff);
  assert(vdiv(0x80, 0xff, 8) == 0x80);   // -128 / -1 = -128
  assert(vrem(0x80, 0xff, 8) == 0);      // -128 % -1 = 0
  assert(vrem(5, 0, 8) == 5);
  assert(vdivu(5, 0, 16) == 0xffff);
  assert(vremu(5, 0, 16) == 5);
  assert(vdiv(0x8000000000000000ull, 0xffffffffffffffffull, 64) == 0x8000000000000000ull);

  // vadc_carry / vsbc_borrow
  auto c = vadc_carry(0xff, 0x00, true, 8);
  assert(c.v == 0x00 && c.carry);
  c = vsbc_borrow(0x00, 0x00, true, 8);
  assert(c.v == 0xff && c.carry);

  // Zvbb bitmanip + lane helpers
  assert(vrol(0x81, 1, 8) == 0x03);
  assert(vror(0x81, 1, 8) == 0xc0);
  assert(vclz(0, 16) == 16 && vclz(0x0080, 16) == 8);
  assert(vctz(0, 32) == 32 && vctz(0x0080, 32) == 7);
  assert(vcpop(0xa5, 8) == 4);
  assert(vbrev8(0x81, 8) == 0x81 && vbrev8(0x0f, 8) == 0xf0);
  assert(vrev8(0x1234, 16) == 0x3412);
  assert(vbrev(0x8001, 16) == 0x8001 && vbrev(0x0001, 16) == 0x8000);
  assert(vclmul(0x03, 0x03, 8) == 0x05);
  assert(vclmulh(0x80, 0x02, 8) == 0x01);

  u128 vreg = 0;
  vreg = set_elem(vreg, 16, 5, 0xbeef);
  assert(get_elem(vreg, 16, 5) == 0xbeef);
}

int main() {
  test_fp_f16_zfa_rvv();
  test_vec_fixed_point_and_int();
  std::printf("test_fp_vec_soft: ALL PASSED\n");
  return 0;
}
