#include "vec_common.h"

/* Test 2: Vector integer ALU (VIAluFix): add/sub/logic/shift/minmax/widen/narrow/ext/carry/cmp/merge */
int main(void) {
  vec_enable();

  /* e32m2 basic ALU + shifts + minmax */
  int32_t a32[8] = {10, -25, 0x7ffffff0, -0x7ffffff0, 0, 123456, -98765, 42};
  int32_t b32[8] = {3,   17, 15,         -15,         7, 654321,  12345, -42};
  uint32_t sh[8] = {1, 2, 3, 4, 0, 5, 7, 31};
  int32_t out32[8];
  size_t vl = __riscv_vsetvl_e32m2(8);
  vint32m2_t va = __riscv_vle32_v_i32m2(a32, vl);
  vint32m2_t vb = __riscv_vle32_v_i32m2(b32, vl);
  vuint32m2_t vsh = __riscv_vle32_v_u32m2(sh, vl);

  __riscv_vse32_v_i32m2(out32, __riscv_vadd_vv_i32m2(va, vb, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(out32[i] == a32[i] + b32[i], 1 + i);

  __riscv_vse32_v_i32m2(out32, __riscv_vsub_vv_i32m2(va, vb, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(out32[i] == a32[i] - b32[i], 10 + i);

  __riscv_vse32_v_i32m2(out32, __riscv_vrsub_vx_i32m2(va, 100, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(out32[i] == 100 - a32[i], 20 + i);

  __riscv_vse32_v_i32m2(out32, __riscv_vsra_vv_i32m2(va, vsh, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(out32[i] == (a32[i] >> (sh[i] & 31)), 30 + i);

  __riscv_vse32_v_i32m2(out32, __riscv_vmin_vv_i32m2(va, vb, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(out32[i] == (a32[i] < b32[i] ? a32[i] : b32[i]), 40 + i);

  __riscv_vse32_v_i32m2(out32, __riscv_vmax_vv_i32m2(va, vb, vl), vl);
  for (int i = 0; i < 8; ++i) CHECK(out32[i] == (a32[i] > b32[i] ? a32[i] : b32[i]), 50 + i);

  /* Bitwise + compare + vmerge */
  vbool16_t mlt = __riscv_vmslt_vv_i32m2_b16(va, vb, vl);
  vint32m2_t vmrg = __riscv_vmerge_vvm_i32m2(va, vb, mlt, vl);
  __riscv_vse32_v_i32m2(out32, vmrg, vl);
  for (int i = 0; i < 8; ++i) CHECK(out32[i] == (a32[i] < b32[i] ? b32[i] : a32[i]), 60 + i);

  /* Widening add/sub + narrowing shift (e16m1 -> e32m2 -> e16m1) */
  int16_t a16[8] = {1000, -2000, 30000, -30000, 123, -456, 32767, -32768};
  int16_t b16[8] = {2000, -3000, 10000, -10000, 777,  456, 1,     -1};
  int32_t w32[8];
  int16_t n16[8];
  size_t vl16 = __riscv_vsetvl_e16m1(8);
  vint16m1_t va16 = __riscv_vle16_v_i16m1(a16, vl16);
  vint16m1_t vb16 = __riscv_vle16_v_i16m1(b16, vl16);
  vint32m2_t vw = __riscv_vwadd_vv_i32m2(va16, vb16, vl16);
  __riscv_vse32_v_i32m2(w32, vw, vl16);
  for (int i = 0; i < 8; ++i) CHECK(w32[i] == (int32_t)a16[i] + (int32_t)b16[i], 70 + i);

  vint16m1_t vn = __riscv_vnsra_wx_i16m1(vw, 2, vl16);
  __riscv_vse16_v_i16m1(n16, vn, vl16);
  for (int i = 0; i < 8; ++i) CHECK(n16[i] == (int16_t)(w32[i] >> 2), 80 + i);

  /* Sign/zero extension (e8mf2 -> e32m2) */
  int8_t s8[8] = {-1, -128, 0, 127, 42, -42, 1, -2};
  vint8mf2_t vs8 = __riscv_vle8_v_i8mf2(s8, vl16);
  vint32m2_t vse = __riscv_vsext_vf4_i32m2(vs8, vl16);
  __riscv_vse32_v_i32m2(w32, vse, vl16);
  for (int i = 0; i < 8; ++i) CHECK(w32[i] == (int32_t)s8[i], 90 + i);

  /* Carry-in add & carry-out (vadc / vmadc) on e64m1 */
  uint64_t u64a[2] = {0xffffffffffffffffULL, 0x0000000000000005ULL};
  uint64_t u64b[2] = {0x0000000000000001ULL, 0xfffffffffffffffbULL};
  uint64_t u64o[2];
  uint8_t cin[1] = {0b10}; /* carry-in=1 for elem 1 only */
  size_t vl64 = __riscv_vsetvl_e64m1(2);
  vuint64m1_t vu0 = __riscv_vle64_v_u64m1(u64a, vl64);
  vuint64m1_t vu1 = __riscv_vle64_v_u64m1(u64b, vl64);
  vbool64_t vc = __riscv_vlm_v_b64(cin, vl64);
  vuint64m1_t vs = __riscv_vadc_vvm_u64m1(vu0, vu1, vc, vl64);
  vbool64_t vco = __riscv_vmadc_vvm_u64m1_b64(vu0, vu1, vc, vl64);
  __riscv_vse64_v_u64m1(u64o, vs, vl64);
  uint8_t cout[1] = {0};
  __riscv_vsm_v_b64(cout, vco, vl64);
  CHECK(u64o[0] == 0ULL && u64o[1] == 1ULL, 100);
  CHECK((cout[0] & 3) == 0b11, 101);

  return 0;
}
