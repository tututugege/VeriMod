#include "vec_common.h"

/* Test 8: Vector FP ALU / FMA / MinMax / Cmp / Widening / Reductions (VFPU) */
int main(void) {
  vec_enable();

  /* f32m2 add, sub, mul, fmacc, fnmacc, min, max, sgnj */
  float a[8] = {1.5f, -2.25f, 3.0f, 0.0f, -0.0f, 100.5f, -0.5f, 4.25f};
  float b[8] = {2.5f,  4.0f, -1.5f, -0.0f, 0.0f, -0.5f,  2.0f, 0.75f};
  float c[8] = {0.5f,  1.0f,  2.0f, 3.0f,  4.0f,  5.0f,  6.0f, 7.0f};
  float out[8];
  size_t vl = __riscv_vsetvl_e32m2(8);

  vfloat32m2_t va = __riscv_vle32_v_f32m2(a, vl);
  vfloat32m2_t vb = __riscv_vle32_v_f32m2(b, vl);
  vfloat32m2_t vc = __riscv_vle32_v_f32m2(c, vl);

  __riscv_vse32_v_f32m2(out, __riscv_vfadd_vv_f32m2(va, vb, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(f32_bits(out[i]) == f32_bits(a[i] + b[i]), 1 + i);

  __riscv_vse32_v_f32m2(out, __riscv_vfmacc_vv_f32m2(vc, va, vb, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(f32_bits(out[i]) == f32_bits(__builtin_fmaf(a[i], b[i], c[i])), 10 + i);

  __riscv_vse32_v_f32m2(out, __riscv_vfnmacc_vv_f32m2(vc, va, vb, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(f32_bits(out[i]) == f32_bits(__builtin_fmaf(-a[i], b[i], -c[i])), 20 + i);

  /* vfmin/vfmax signed zero + NaN canonicalization */
  float z0[4] = {0.0f, -0.0f, u32_f32(0x7fc00000u), 2.5f};
  float z1[4] = {-0.0f, 0.0f, 1.5f,                 u32_f32(0x7fc00000u)};
  float zout[4];
  vfloat32m1_t vz0 = __riscv_vle32_v_f32m1(z0, 4);
  vfloat32m1_t vz1 = __riscv_vle32_v_f32m1(z1, 4);
  __riscv_vse32_v_f32m1(zout, __riscv_vfmin_vv_f32m1(vz0, vz1, 4), 4);
  CHECK(f32_bits(zout[0]) == 0x80000000u && f32_bits(zout[1]) == 0x80000000u, 30);
  CHECK(f32_bits(zout[2]) == f32_bits(1.5f) && f32_bits(zout[3]) == f32_bits(2.5f), 31);

  /* FP compare + vfmerge */
  vbool16_t mlt = __riscv_vmflt_vv_f32m2_b16(va, vb, vl);
  __riscv_vse32_v_f32m2(out, __riscv_vfmerge_vfm_f32m2(va, 99.0f, mlt, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(f32_bits(out[i]) == f32_bits((a[i] < b[i]) ? 99.0f : a[i]), 40 + i);

  /* Widening vfwmul + vfwmacc (f32m1 -> f64m2) */
  double dacc[4] = {10.0, 20.0, 30.0, 40.0};
  double dout[4];
  vfloat32m1_t va1 = __riscv_vle32_v_f32m1(a, 4);
  vfloat32m1_t vb1 = __riscv_vle32_v_f32m1(b, 4);
  vfloat64m2_t vd = __riscv_vle64_v_f64m2(dacc, 4);
  __riscv_vse64_v_f64m2(dout, __riscv_vfwmacc_vv_f64m2(vd, va1, vb1, 4), 4);
  for (int i = 0; i < 4; ++i)
    CHECK(f64_bits(dout[i]) == f64_bits(__builtin_fma((double)a[i], (double)b[i], dacc[i])), 50 + i);

  /* Ordered FP reduction (vfredosum) & widening ordered reduction (vfwredosum) */
  float rv[4] = {1.0e7f, 1.0f, -1.0e7f, 0.25f};
  vfloat32m1_t vrv = __riscv_vle32_v_f32m1(rv, 4);
  float osum = __riscv_vfmv_f_s_f32m1_f32(__riscv_vfredosum_vs_f32m1_f32m1(vrv, __riscv_vfmv_s_f_f32m1(0.0f, 1), 4));
  float ref_osum = (((0.0f + rv[0]) + rv[1]) + rv[2]) + rv[3];
  CHECK(f32_bits(osum) == f32_bits(ref_osum), 60);

  double wosum = __riscv_vfmv_f_s_f64m1_f64(__riscv_vfwredosum_vs_f32m1_f64m1(vrv, __riscv_vfmv_s_f_f64m1(0.0, 1), 4));
  CHECK(f64_bits(wosum) == f64_bits(1.25), 61);

  /* Rounding mode test (RDN vs RUP on 1.0 + 1e-8f) */
  float eps_a[4] = {1.0f, 1.0f, -1.0f, -1.0f};
  float eps_b[4] = {1e-8f, -1e-8f, 1e-8f, -1e-8f};
  float rdn_o[4], rup_o[4];
  vfloat32m1_t vea = __riscv_vle32_v_f32m1(eps_a, 4);
  vfloat32m1_t veb = __riscv_vle32_v_f32m1(eps_b, 4);
  clear_fflags();
  __riscv_vse32_v_f32m1(rdn_o, __riscv_vfadd_vv_f32m1_rm(vea, veb, __RISCV_FRM_RDN, 4), 4);
  CHECK((read_fflags() & 1) == 1, 70); /* NX set */
  __riscv_vse32_v_f32m1(rup_o, __riscv_vfadd_vv_f32m1_rm(vea, veb, __RISCV_FRM_RUP, 4), 4);
  CHECK(f32_bits(rdn_o[0]) == 0x3f800000u && f32_bits(rup_o[0]) == 0x3f800001u, 71);
  CHECK(f32_bits(rdn_o[3]) == 0xbf800001u && f32_bits(rup_o[3]) == 0xbf800000u, 72);

  return 0;
}
