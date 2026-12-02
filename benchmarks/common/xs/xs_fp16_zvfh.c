/* XiangShan functional coverage test: Scalar Zfh (FP16) + Vector Zvfh (RVV FP16) */
#include <stdint.h>
#include <stddef.h>
#include <riscv_vector.h>

static volatile uint64_t sink = 0;

#define CHECK(cond, code) do { if (!(cond)) return (code); } while (0)

static inline uint16_t f16_bits(_Float16 x) { union { _Float16 f; uint16_t u; } v = {x}; return v.u; }
static inline _Float16 u16_f16(uint16_t u) { union { uint16_t u; _Float16 f; } v = {u}; return v.f; }
static inline uint32_t f32_bits(float x) { union { float f; uint32_t u; } v = {x}; return v.u; }

int main(void) {
  /* Enable Vector unit (mstatus.VS = 0b11 at bits 10:9) */
  uint64_t vs = 3ull << 9;
  asm volatile("csrs mstatus, %0" :: "r"(vs));
  asm volatile("csrwi fcsr, 0");

  uint64_t acc = 0;

  /* 1. Scalar Zfh: flh/fsh, arithmetic, FMA, div/sqrt, min/max, sgnj, cmp, fclass, fcvt */
  static volatile uint16_t hmem[8] = {
    0x3c00u, /* +1.0 */
    0x4000u, /* +2.0 */
    0x3800u, /* +0.5 */
    0xc200u, /* -3.0 */
    0x0001u, /* +subnormal min */
    0x8000u, /* -0.0 */
    0x7c00u, /* +inf */
    0x7e00u, /* qNaN */
  };
  uint64_t cls, cmp, rint, fflags;
  uint16_t out_h[8];
  float out_s[4];
  double out_d[4];

  asm volatile(
    "flh fa0, 0(%[p])\n"     /* 1.0 */
    "flh fa1, 2(%[p])\n"     /* 2.0 */
    "flh fa2, 4(%[p])\n"     /* 0.5 */
    "flh fa3, 6(%[p])\n"     /* -3.0 */
    "flh fa4, 8(%[p])\n"     /* subnormal */
    "flh fa5, 10(%[p])\n"    /* -0.0 */
    "flh fa6, 12(%[p])\n"    /* +inf */
    "flh fa7, 14(%[p])\n"    /* qNaN */
    "fadd.h ft0, fa0, fa1\n"       /* 3.0 = 0x4200 */
    "fsh ft0, 0(%[o])\n"
    "fsub.h ft1, fa1, fa2\n"       /* 1.5 = 0x3e00 */
    "fsh ft1, 2(%[o])\n"
    "fmul.h ft2, fa1, fa3\n"       /* -6.0 = 0xc600 */
    "fsh ft2, 4(%[o])\n"
    "fmadd.h ft3, fa1, fa2, fa0\n" /* 2.0*0.5 + 1.0 = 2.0 = 0x4000 */
    "fsh ft3, 6(%[o])\n"
    "fdiv.h ft4, fa3, fa1\n"       /* -1.5 = 0xbe00 */
    "fsh ft4, 8(%[o])\n"
    "fsqrt.h ft5, ft0\n"           /* sqrt(3.0) */
    "fsh ft5, 10(%[o])\n"
    "fmin.h ft6, fa0, fa5\n"       /* -0.0 = 0x8000 */
    "fsh ft6, 12(%[o])\n"
    "fmax.h ft7, fa3, fa7\n"       /* -3.0 (numberNumber vs qNaN) = 0xc200 */
    "fsh ft7, 14(%[o])\n"
    "fclass.h %[cls], fa4\n"       /* positive subnormal = bit 5 = 0x20 */
    "flt.h %[cmp], fa3, fa0\n"     /* -3.0 < 1.0 => 1 */
    "fcvt.s.h ft0, fa1\n"
    "fsw ft0, 0(%[os])\n"
    "fcvt.d.h ft1, fa3\n"
    "fsd ft1, 0(%[od])\n"
    "fcvt.w.h %[ri], fa3, rtz\n"   /* -3 */
    "frflags %[ff]\n"
    : [cls] "=&r"(cls), [cmp] "=&r"(cmp), [ri] "=&r"(rint), [ff] "=&r"(fflags)
    : [p] "r"(hmem), [o] "r"(out_h), [os] "r"(out_s), [od] "r"(out_d)
    : "memory", "fa0", "fa1", "fa2", "fa3", "fa4", "fa5", "fa6", "fa7",
      "ft0", "ft1", "ft2", "ft3", "ft4", "ft5", "ft6", "ft7"
  );
  CHECK(out_h[0] == 0x4200u, 1);
  CHECK(out_h[1] == 0x3e00u, 2);
  CHECK(out_h[2] == 0xc600u, 3);
  CHECK(out_h[3] == 0x4000u, 4);
  CHECK(out_h[4] == 0xbe00u, 5);
  CHECK(out_h[5] == 0x3eeeu, 6); /* sqrt(3.0) in fp16 RNE = 0x3eee */
  CHECK(out_h[6] == 0x8000u, 7);
  CHECK(out_h[7] == 0xc200u, 8);
  CHECK(cls == 0x20ull, 9);
  CHECK(cmp == 1ull, 10);
  CHECK(f32_bits(out_s[0]) == 0x40000000u, 11);
  CHECK(out_d[0] == -3.0, 12);
  CHECK((int64_t)rint == -3, 13);
  CHECK((fflags & 1u) != 0u, 14); /* NX from sqrt(3.0) */
  acc ^= out_h[5] ^ fflags ^ cls;

  /* Test rounding modes (RNE, RTZ, RDN, RUP, RMM) on scalar f16 add/cvt */
  for (int rm = 0; rm < 5; ++rm) {
    uint64_t old_rm = (uint64_t)rm;
    uint16_t res_h;
    asm volatile("fsrm %0" :: "r"(old_rm));
    asm volatile(
      "flh ft0, 0(%[p])\n"
      "flh ft1, 8(%[p])\n"
      "fadd.h ft2, ft0, ft1\n"
      "fmv.x.h %[r], ft2\n"
      : [r] "=r"(res_h) : [p] "r"(hmem) : "ft0", "ft1", "ft2"
    );
    acc ^= ((uint64_t)res_h << (rm * 4));
  }
  asm volatile("csrwi fcsr, 0");

  /* 2. Vector Zvfh: FP16 vector arithmetic, FMA, div/sqrt, widening f16->f32, narrowing f32->f16, reductions */
  _Float16 va_buf[8] = {1.0f16, -2.0f16, 3.5f16, 0.25f16, 4.0f16, -0.5f16, 2.25f16, 8.0f16};
  _Float16 vb_buf[8] = {2.0f16,  1.5f16, -1.5f16, 0.75f16, 2.0f16, 4.0f16, -0.25f16, 0.5f16};
  _Float16 vc_buf[8] = {0.5f16,  0.5f16,  1.0f16, 1.0f16, 0.0f16, 1.0f16,  1.0f16, 2.0f16};
  _Float16 vout[8];
  float wout[8];
  int16_t iout[8];
  size_t vl = __riscv_vsetvl_e16m1(8);
  CHECK(vl == 8, 20);

  vfloat16m1_t va = __riscv_vle16_v_f16m1(va_buf, vl);
  vfloat16m1_t vb = __riscv_vle16_v_f16m1(vb_buf, vl);
  vfloat16m1_t vc = __riscv_vle16_v_f16m1(vc_buf, vl);

  __riscv_vse16_v_f16m1(vout, __riscv_vfadd_vv_f16m1(va, vb, vl), vl);
  CHECK(f16_bits(vout[0]) == f16_bits(3.0f16) && f16_bits(vout[2]) == f16_bits(2.0f16), 21);

  __riscv_vse16_v_f16m1(vout, __riscv_vfsub_vv_f16m1(va, vb, vl), vl);
  CHECK(f16_bits(vout[0]) == f16_bits(-1.0f16) && f16_bits(vout[4]) == f16_bits(2.0f16), 22);

  __riscv_vse16_v_f16m1(vout, __riscv_vfmacc_vv_f16m1(vc, va, vb, vl), vl);
  CHECK(f16_bits(vout[0]) == f16_bits(2.5f16) && f16_bits(vout[4]) == f16_bits(8.0f16), 23);

  __riscv_vse16_v_f16m1(vout, __riscv_vfdiv_vv_f16m1(va, vb, vl), vl);
  CHECK(f16_bits(vout[0]) == f16_bits(0.5f16) && f16_bits(vout[4]) == f16_bits(2.0f16), 24);

  vfloat16m1_t vpos = __riscv_vfabs_v_f16m1(va, vl);
  __riscv_vse16_v_f16m1(vout, __riscv_vfsqrt_v_f16m1(vpos, vl), vl);
  CHECK(f16_bits(vout[0]) == f16_bits(1.0f16) && f16_bits(vout[4]) == f16_bits(2.0f16) && f16_bits(vout[6]) == f16_bits(1.5f16), 25);

  /* Widening f16 -> f32 add, mul, macc, cvt, and narrowing f32 -> f16 */
  vfloat32m2_t wadd = __riscv_vfwadd_vv_f32m2(va, vb, vl);
  __riscv_vse32_v_f32m2(wout, wadd, vl);
  CHECK(wout[0] == 3.0f && wout[3] == 1.0f, 26);

  vfloat32m2_t wmacc = __riscv_vfwmacc_vv_f32m2(wadd, va, vb, vl);
  __riscv_vse32_v_f32m2(wout, wmacc, vl);
  CHECK(wout[0] == 5.0f && wout[4] == 14.0f, 27);

  vfloat16m1_t narr = __riscv_vfncvt_f_f_w_f16m1(wmacc, vl);
  __riscv_vse16_v_f16m1(vout, narr, vl);
  CHECK(f16_bits(vout[0]) == f16_bits(5.0f16) && f16_bits(vout[4]) == f16_bits(14.0f16), 28);

  /* f16 <-> int16 convert & mask compare & reduction */
  __riscv_vse16_v_i16m1(iout, __riscv_vfcvt_x_f_v_i16m1(va, vl), vl);
  CHECK(iout[0] == 1 && iout[1] == -2 && iout[4] == 4 && iout[7] == 8, 29);

  vbool16_t mlt = __riscv_vmflt_vv_f16m1_b16(va, vb, vl);
  __riscv_vse16_v_f16m1(vout, __riscv_vfmerge_vfm_f16m1(va, 9.0f16, mlt, vl), vl);
  CHECK(f16_bits(vout[0]) == f16_bits(9.0f16) && f16_bits(vout[2]) == f16_bits(3.5f16), 30);

  vfloat16m1_t vzero = __riscv_vfmv_s_f_f16m1(0.0f16, 1);
  vfloat16m1_t vsum = __riscv_vfredosum_vs_f16m1_f16m1(va, vzero, vl);
  _Float16 sum = __riscv_vfmv_f_s_f16m1_f16(vsum);
  CHECK(f16_bits(sum) == f16_bits(16.5f16), 31);

  for (int i = 0; i < 8; ++i) acc ^= ((uint64_t)f16_bits(vout[i]) << (i * 4));
  sink = acc;
  return (acc == 0) ? 99 : 0;
}
