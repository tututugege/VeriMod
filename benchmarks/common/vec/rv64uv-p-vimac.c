#include "vec_common.h"

/* Test 4: Vector integer multiply & MAC (VIMacU): vmul/vmulh/vmacc/vnmsac/vmadd/vnmsub/vwmul/vwmacc */
int main(void) {
  vec_enable();

  /* e32m2 vmul, vmulh, vmulhu, vmulhsu */
  int32_t a[8] = {0x40000000, -0x40000000, 12345, -54321, 0x7fffffff, -0x80000000, 0, -1};
  int32_t b[8] = {0x40000000,  0x40000000, 67890,  98765, 0x7fffffff, -0x80000000, 99, -1};
  int32_t c[8] = {10, 20, 30, 40, 50, 60, 70, 80};
  int32_t out[8];
  uint32_t uout[8];
  size_t vl = __riscv_vsetvl_e32m2(8);

  vint32m2_t va = __riscv_vle32_v_i32m2(a, vl);
  vint32m2_t vb = __riscv_vle32_v_i32m2(b, vl);
  vint32m2_t vc = __riscv_vle32_v_i32m2(c, vl);

  __riscv_vse32_v_i32m2(out, __riscv_vmul_vv_i32m2(va, vb, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(out[i] == (int32_t)((int64_t)a[i] * (int64_t)b[i]), 1 + i);

  __riscv_vse32_v_i32m2(out, __riscv_vmulh_vv_i32m2(va, vb, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(out[i] == (int32_t)(((int64_t)a[i] * (int64_t)b[i]) >> 32), 10 + i);

  __riscv_vse32_v_u32m2(uout, __riscv_vmulhu_vv_u32m2(__riscv_vreinterpret_v_i32m2_u32m2(va),
                                                     __riscv_vreinterpret_v_i32m2_u32m2(vb), vl), vl);
  for (int i = 0; i < 8; ++i)
    CHECK(uout[i] == (uint32_t)(((uint64_t)(uint32_t)a[i] * (uint64_t)(uint32_t)b[i]) >> 32), 20 + i);

  __riscv_vse32_v_i32m2(out, __riscv_vmulhsu_vv_i32m2(va, __riscv_vreinterpret_v_i32m2_u32m2(vb), vl), vl);
  for (int i = 0; i < 8; ++i)
    CHECK(out[i] == (int32_t)(((int64_t)a[i] * (int64_t)(uint64_t)(uint32_t)b[i]) >> 32), 30 + i);

  /* vmacc / vnmsac / vmadd / vnmsub */
  __riscv_vse32_v_i32m2(out, __riscv_vmacc_vv_i32m2(vc, va, vb, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(out[i] == c[i] + (int32_t)((int64_t)a[i] * b[i]), 40 + i);

  __riscv_vse32_v_i32m2(out, __riscv_vnmsac_vv_i32m2(vc, va, vb, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(out[i] == c[i] - (int32_t)((int64_t)a[i] * b[i]), 50 + i);

  __riscv_vse32_v_i32m2(out, __riscv_vmadd_vv_i32m2(vc, va, vb, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(out[i] == (int32_t)((int64_t)c[i] * a[i]) + b[i], 60 + i);

  __riscv_vse32_v_i32m2(out, __riscv_vnmsub_vv_i32m2(vc, va, vb, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(out[i] == b[i] - (int32_t)((int64_t)c[i] * a[i]), 70 + i);

  /* Widening mul & widening MAC (e16m1 -> e32m2) + masked tumu */
  int16_t s16a[8] = {1000, -2000, 30000, -32768, 7, -9, 1234, -4321};
  int16_t s16b[8] = {2000,  3000, -1000, -32768, 8, -6, 5678,  8765};
  int32_t acc32[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  int32_t wout[8];
  uint8_t mb[1] = {0b10100101};
  vint16m1_t v16a = __riscv_vle16_v_i16m1(s16a, vl);
  vint16m1_t v16b = __riscv_vle16_v_i16m1(s16b, vl);
  vint32m2_t vacc = __riscv_vle32_v_i32m2(acc32, vl);
  vbool16_t vm = __riscv_vlm_v_b16(mb, vl);

  vint32m2_t vwm = __riscv_vwmacc_vv_i32m2_tumu(vm, vacc, v16a, v16b, 6);
  __riscv_vse32_v_i32m2(wout, vwm, vl);
  for (int i = 0; i < 8; ++i) {
    int32_t exp = (i < 6 && ((mb[0] >> i) & 1)) ? (acc32[i] + (int32_t)s16a[i] * (int32_t)s16b[i]) : acc32[i];
    CHECK(wout[i] == exp, 80 + i);
  }

  /* e64m1 64-bit mul */
  int64_t a64[2] = {0x123456789abcdef0LL, -0x0fedcba987654321LL};
  int64_t b64[2] = {0x0000000100000003LL,  0x0000000200000005LL};
  int64_t o64[2];
  __riscv_vse64_v_i64m1(o64, __riscv_vmul_vv_i64m1(__riscv_vle64_v_i64m1(a64, 2), __riscv_vle64_v_i64m1(b64, 2), 2), 2);
  CHECK(o64[0] == (int64_t)((__int128)a64[0] * b64[0]), 90);
  CHECK(o64[1] == (int64_t)((__int128)a64[1] * b64[1]), 91);

  return 0;
}
