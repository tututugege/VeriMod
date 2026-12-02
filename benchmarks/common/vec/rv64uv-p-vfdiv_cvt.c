#include "vec_common.h"

/* Test 9: Vector FP div, sqrt, rec7/rsqrt7, and all vfcvt / vfwcvt / vfncvt conversions */
int main(void) {
  vec_enable();

  /* f32m1 vfdiv & vfsqrt including edge cases (div0, sqrt(-1), sqrt(-0.0)) */
  float num[4] = {15.0f, -9.0f, 1.0f, 0.0f};
  float den[4] = { 4.0f,  2.0f, 0.0f, 0.0f};
  float qo[4];
  vfloat32m1_t vn = __riscv_vle32_v_f32m1(num, 4);
  vfloat32m1_t vd = __riscv_vle32_v_f32m1(den, 4);
  clear_fflags();
  __riscv_vse32_v_f32m1(qo, __riscv_vfdiv_vv_f32m1(vn, vd, 4), 4);
  uint64_t flg = read_fflags();
  CHECK((flg & 0x18) == 0x18, 1); /* NV (0/0) + DZ (1/0) */
  CHECK(f32_bits(qo[0]) == f32_bits(3.75f), 2);
  CHECK(f32_bits(qo[1]) == f32_bits(-4.5f), 3);
  CHECK(f32_bits(qo[2]) == 0x7f800000u, 4);     /* +inf */
  CHECK(f32_bits(qo[3]) == 0x7fc00000u, 5);     /* canonical qNaN */

  float sqin[4] = {16.0f, 2.25f, -0.0f, -4.0f};
  float sqo[4];
  clear_fflags();
  __riscv_vse32_v_f32m1(sqo, __riscv_vfsqrt_v_f32m1(__riscv_vle32_v_f32m1(sqin, 4), 4), 4);
  CHECK((read_fflags() & 0x10) == 0x10, 6); /* NV on sqrt(-4) */
  CHECK(f32_bits(sqo[0]) == f32_bits(4.0f), 7);
  CHECK(f32_bits(sqo[1]) == f32_bits(1.5f), 8);
  CHECK(f32_bits(sqo[2]) == 0x80000000u, 9);    /* sqrt(-0.0) = -0.0 */
  CHECK(f32_bits(sqo[3]) == 0x7fc00000u, 10);   /* canonical qNaN */

  /* f64m1 vfdiv & vfsqrt */
  double dnum[2] = {25.0, 2.0};
  double dden[2] = { 4.0, 0.5};
  double dq[2], dsq[2];
  __riscv_vse64_v_f64m1(dq, __riscv_vfdiv_vv_f64m1(__riscv_vle64_v_f64m1(dnum, 2), __riscv_vle64_v_f64m1(dden, 2), 2), 2);
  __riscv_vse64_v_f64m1(dsq, __riscv_vfsqrt_v_f64m1(__riscv_vle64_v_f64m1(dnum, 2), 2), 2);
  CHECK(f64_bits(dq[0]) == f64_bits(6.25) && f64_bits(dq[1]) == f64_bits(4.0), 11);
  CHECK(f64_bits(dsq[0]) == f64_bits(5.0) && f64_bits(dsq[1]) == f64_bits(__builtin_sqrt(2.0)), 12);

  /* vfrec7 & vfrsqrt7 on exact powers of 2: RVV 1.0 LUT entry 0 -> sig=0x7f (1.9921875 * 2^-1) */
  float p2[4] = {1.0f, 4.0f, 16.0f, 0.25f};
  float r7[4], rs7[4];
  vfloat32m1_t vp2 = __riscv_vle32_v_f32m1(p2, 4);
  __riscv_vse32_v_f32m1(r7, __riscv_vfrec7_v_f32m1(vp2, 4), 4);
  __riscv_vse32_v_f32m1(rs7, __riscv_vfrsqrt7_v_f32m1(vp2, 4), 4);
  CHECK(f32_bits(r7[0]) == 0x3f7f0000u && f32_bits(r7[1]) == 0x3e7f0000u && f32_bits(r7[3]) == 0x407f0000u, 15);
  CHECK(f32_bits(rs7[0]) == 0x3f7f0000u && f32_bits(rs7[1]) == 0x3eff0000u && f32_bits(rs7[2]) == 0x3e7f0000u && f32_bits(rs7[3]) == 0x3fff0000u, 16);

  /* Conversions: vfcvt (i32<->f32, rtz), vfwcvt (i16->f32, f32->f64), vfncvt (f64->f32, f64->i32, rod) */
  float cf[4] = {1.9f, -1.9f, 2.5f, -2.5f};
  int32_t ci_rne[4], ci_rtz[4];
  vfloat32m1_t vcf = __riscv_vle32_v_f32m1(cf, 4);
  __riscv_vse32_v_i32m1(ci_rne, __riscv_vfcvt_x_f_v_i32m1_rm(vcf, __RISCV_FRM_RNE, 4), 4);
  __riscv_vse32_v_i32m1(ci_rtz, __riscv_vfcvt_rtz_x_f_v_i32m1(vcf, 4), 4);
  CHECK(ci_rne[0] == 2 && ci_rne[1] == -2 && ci_rne[2] == 2 && ci_rne[3] == -2, 20);
  CHECK(ci_rtz[0] == 1 && ci_rtz[1] == -1 && ci_rtz[2] == 2 && ci_rtz[3] == -2, 21);

  int16_t s16[4] = {-32768, 0, 1234, 32767};
  float wf32[4];
  double wf64[4];
  float nf32[4];
  vfloat32m1_t vw32 = __riscv_vfwcvt_f_x_v_f32m1(__riscv_vle16_v_i16mf2(s16, 4), 4);
  __riscv_vse32_v_f32m1(wf32, vw32, 4);
  vfloat64m2_t vw64 = __riscv_vfwcvt_f_f_v_f64m2(vw32, 4);
  __riscv_vse64_v_f64m2(wf64, vw64, 4);
  __riscv_vse32_v_f32m1(nf32, __riscv_vfncvt_f_f_w_f32m1(vw64, 4), 4);
  for (int i = 0; i < 4; ++i) {
    CHECK(f32_bits(wf32[i]) == f32_bits((float)s16[i]), 30 + i);
    CHECK(f64_bits(wf64[i]) == f64_bits((double)s16[i]), 34 + i);
    CHECK(f32_bits(nf32[i]) == f32_bits((float)s16[i]), 38 + i);
  }

  /* vfncvt.rod.f.f.w: round-to-odd preserves sticky inexact bit */
  double rod_in[2] = {1.0 + 1e-12, 1.0};
  float rod_out[2];
  __riscv_vse32_v_f32mf2(rod_out, __riscv_vfncvt_rod_f_f_w_f32mf2(__riscv_vle64_v_f64m1(rod_in, 2), 2), 2);
  CHECK(f32_bits(rod_out[0]) == 0x3f800001u && f32_bits(rod_out[1]) == 0x3f800000u, 45);

  return 0;
}
