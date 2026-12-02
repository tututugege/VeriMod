#include "vec_common.h"

/* Test 7: Vector permutation (VPerm): vslideup/down, vslide1up/down, vrgather, vrgatherei16, vcompress */
int main(void) {
  vec_enable();

  uint32_t src[8] = {10, 20, 30, 40, 50, 60, 70, 80};
  uint32_t dst[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  uint32_t out[8];
  size_t vl = __riscv_vsetvl_e32m2(8);
  vuint32m2_t vs = __riscv_vle32_v_u32m2(src, vl);
  vuint32m2_t vd = __riscv_vle32_v_u32m2(dst, vl);

  /* vslideup by 3 (elements 0..2 preserved from vd) */
  __riscv_vse32_v_u32m2(out, __riscv_vslideup_vx_u32m2(vd, vs, 3, vl), vl);
  uint32_t exp_up[8] = {1, 2, 3, 10, 20, 30, 40, 50};
  for (int i = 0; i < 8; ++i) CHECK(out[i] == exp_up[i], 1 + i);

  /* vslidedown by 3 (elements 5..7 become 0) */
  __riscv_vse32_v_u32m2(out, __riscv_vslidedown_vx_u32m2(vs, 3, vl), vl);
  uint32_t exp_dn[8] = {40, 50, 60, 70, 80, 0, 0, 0};
  for (int i = 0; i < 8; ++i) CHECK(out[i] == exp_dn[i], 10 + i);

  /* vslide1up / vslide1down */
  __riscv_vse32_v_u32m2(out, __riscv_vslide1up_vx_u32m2(vs, 999, vl), vl);
  CHECK(out[0] == 999 && out[1] == 10 && out[7] == 70, 20);
  __riscv_vse32_v_u32m2(out, __riscv_vslide1down_vx_u32m2(vs, 888, vl), vl);
  CHECK(out[0] == 20 && out[6] == 80 && out[7] == 888, 21);

  /* vrgather.vv including out-of-range indices >= vlmax -> 0 */
  uint32_t idx[8] = {7, 0, 3, 8, 2, 100, 5, 1};
  __riscv_vse32_v_u32m2(out, __riscv_vrgather_vv_u32m2(vs, __riscv_vle32_v_u32m2(idx, vl), vl), vl);
  uint32_t exp_g[8] = {80, 10, 40, 0, 30, 0, 60, 20};
  for (int i = 0; i < 8; ++i) CHECK(out[i] == exp_g[i], 30 + i);

  /* vrgatherei16.vv on e32m2 with e16m1 indices */
  uint16_t idx16[8] = {6, 5, 4, 3, 2, 1, 0, 99};
  __riscv_vse32_v_u32m2(out, __riscv_vrgatherei16_vv_u32m2(vs, __riscv_vle16_v_u16m1(idx16, vl), vl), vl);
  uint32_t exp_g16[8] = {70, 60, 50, 40, 30, 20, 10, 0};
  for (int i = 0; i < 8; ++i) CHECK(out[i] == exp_g16[i], 40 + i);

  /* vcompress.vm with tu (tail elements preserve vd) */
  uint8_t mb[1] = {0b10101001}; /* select indices 0, 3, 5, 7 -> 10, 40, 60, 80 */
  vbool16_t vm = __riscv_vlm_v_b16(mb, vl);
  __riscv_vse32_v_u32m2(out, __riscv_vcompress_vm_u32m2_tu(vd, vs, vm, vl), vl);
  uint32_t exp_c[8] = {10, 40, 60, 80, 5, 6, 7, 8};
  for (int i = 0; i < 8; ++i) CHECK(out[i] == exp_c[i], 50 + i);

  return 0;
}
