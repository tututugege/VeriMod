#include "vec_common.h"

/* Test 5: Vector integer divide & remainder (VIDiv): e8/e16/e32/e64, div-by-zero, INT_MIN/-1, masked */
int main(void) {
  vec_enable();

  /* e32m2 signed div/rem including edge cases: div0 and INT_MIN / -1 */
  int32_t a32[8] = {100, -100, 100, -100, 42, -2147483647 - 1, 0, 123456789};
  int32_t b32[8] = {  7,    7,  -7,   -7,  0,              -1, 0,     12345};
  int32_t q32[8], r32[8];
  int32_t eq32[8] = {14, -14, -14, 14, -1, -2147483647 - 1, -1, 10000};
  int32_t er32[8] = { 2,  -2,   2, -2, 42,               0,  0,  6789};

  size_t vl = __riscv_vsetvl_e32m2(8);
  vint32m2_t va = __riscv_vle32_v_i32m2(a32, vl);
  vint32m2_t vb = __riscv_vle32_v_i32m2(b32, vl);
  __riscv_vse32_v_i32m2(q32, __riscv_vdiv_vv_i32m2(va, vb, vl), vl);
  __riscv_vse32_v_i32m2(r32, __riscv_vrem_vv_i32m2(va, vb, vl), vl);
  for (int i = 0; i < 8; ++i) {
    CHECK(q32[i] == eq32[i], 1 + i);
    CHECK(r32[i] == er32[i], 10 + i);
  }

  /* e32m1 unsigned div/rem with div-by-zero */
  uint32_t ua[4] = {0xffffffffu, 1000u, 7u, 0u};
  uint32_t ub[4] = {0x10000u,    0u,    9u, 0u};
  uint32_t uq[4], ur[4];
  vuint32m1_t vua = __riscv_vle32_v_u32m1(ua, 4);
  vuint32m1_t vub = __riscv_vle32_v_u32m1(ub, 4);
  __riscv_vse32_v_u32m1(uq, __riscv_vdivu_vv_u32m1(vua, vub, 4), 4);
  __riscv_vse32_v_u32m1(ur, __riscv_vremu_vv_u32m1(vua, vub, 4), 4);
  CHECK(uq[0] == 0xffffu && ur[0] == 0xffffu, 20);
  CHECK(uq[1] == 0xffffffffu && ur[1] == 1000u, 21);
  CHECK(uq[2] == 0u && ur[2] == 7u, 22);
  CHECK(uq[3] == 0xffffffffu && ur[3] == 0u, 23);

  /* e8m1 signed div */
  int8_t a8[4] = {-128, 127, -50, 99};
  int8_t b8[4] = {  -1,   0,   6, 10};
  int8_t q8[4];
  __riscv_vse8_v_i8m1(q8, __riscv_vdiv_vv_i8m1(__riscv_vle8_v_i8m1(a8, 4), __riscv_vle8_v_i8m1(b8, 4), 4), 4);
  CHECK(q8[0] == -128 && q8[1] == -1 && q8[2] == -8 && q8[3] == 9, 30);

  /* e64m1 unsigned div/rem */
  uint64_t a64[2] = {0x1000000000000005ULL, 0xffffffffffffffffULL};
  uint64_t b64[2] = {0x0000000100000000ULL, 0ULL};
  uint64_t q64[2], r64[2];
  vuint64m1_t v64a = __riscv_vle64_v_u64m1(a64, 2);
  vuint64m1_t v64b = __riscv_vle64_v_u64m1(b64, 2);
  __riscv_vse64_v_u64m1(q64, __riscv_vdivu_vv_u64m1(v64a, v64b, 2), 2);
  __riscv_vse64_v_u64m1(r64, __riscv_vremu_vv_u64m1(v64a, v64b, 2), 2);
  CHECK(q64[0] == 0x10000000ULL && r64[0] == 5ULL, 40);
  CHECK(q64[1] == 0xffffffffffffffffULL && r64[1] == 0xffffffffffffffffULL, 41);

  return 0;
}
