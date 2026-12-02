#include "vec_common.h"

/* Test 6: Mask logicals, mask ops (vcpop/vfirst/vmsbf/vmsif/vmsof/viota/vid), reductions (VIPU) */
int main(void) {
  vec_enable();

  /* Mask logicals + vcpop / vfirst / vmsbf / vmsif / vmsof / viota / vid */
  uint8_t ma_b[2] = {0b10110100, 0b00000101}; /* 16 bits */
  uint8_t mb_b[2] = {0b01100110, 0b00000011};
  size_t vl = __riscv_vsetvl_e8m1(16);
  vbool8_t ma = __riscv_vlm_v_b8(ma_b, vl);
  vbool8_t mb = __riscv_vlm_v_b8(mb_b, vl);

  vbool8_t mand = __riscv_vmand_mm_b8(ma, mb, vl);
  vbool8_t mxor = __riscv_vmxor_mm_b8(ma, mb, vl);
  uint8_t o_and[2] = {0}, o_xor[2] = {0};
  __riscv_vsm_v_b8(o_and, mand, vl);
  __riscv_vsm_v_b8(o_xor, mxor, vl);
  CHECK(o_and[0] == (ma_b[0] & mb_b[0]) && o_and[1] == (ma_b[1] & mb_b[1]), 1);
  CHECK(o_xor[0] == (ma_b[0] ^ mb_b[0]) && o_xor[1] == (ma_b[1] ^ mb_b[1]), 2);

  /* ma = 0b0000_0101_1011_0100 -> set bits: 2,4,5,7,8,10 -> pop=6, first=2 */
  CHECK(__riscv_vcpop_m_b8(ma, vl) == 6, 3);
  CHECK(__riscv_vfirst_m_b8(ma, vl) == 2, 4);
  /* empty mask -> vfirst returns -1 */
  vbool8_t mzero = __riscv_vmclr_m_b8(vl);
  CHECK(__riscv_vfirst_m_b8(mzero, vl) == -1, 5);

  /* vmsbf / vmsif / vmsof on ma (first set bit = 2) */
  uint8_t b_sbf[2] = {0}, b_sif[2] = {0}, b_sof[2] = {0};
  __riscv_vsm_v_b8(b_sbf, __riscv_vmsbf_m_b8(ma, vl), vl);
  __riscv_vsm_v_b8(b_sif, __riscv_vmsif_m_b8(ma, vl), vl);
  __riscv_vsm_v_b8(b_sof, __riscv_vmsof_m_b8(ma, vl), vl);
  CHECK(b_sbf[0] == 0b00000011 && b_sbf[1] == 0, 6);
  CHECK(b_sif[0] == 0b00000111 && b_sif[1] == 0, 7);
  CHECK(b_sof[0] == 0b00000100 && b_sof[1] == 0, 8);

  /* viota.m + vid.v */
  uint8_t iota_o[16], id_o[16];
  __riscv_vse8_v_u8m1(iota_o, __riscv_viota_m_u8m1(ma, vl), vl);
  __riscv_vse8_v_u8m1(id_o, __riscv_vid_v_u8m1(vl), vl);
  uint8_t running = 0;
  for (int i = 0; i < 16; ++i) {
    CHECK(id_o[i] == (uint8_t)i, 10 + i);
    CHECK(iota_o[i] == running, 30 + i);
    if ((ma_b[i >> 3] >> (i & 7)) & 1) running++;
  }

  /* Integer reductions (vredsum/min/max/and/or/xor + vwredsum) on e32m2 */
  int32_t data[8] = {10, -20, 35, -40, 50, 12, -3, 7};
  size_t vl32 = __riscv_vsetvl_e32m2(8);
  vint32m2_t vd = __riscv_vle32_v_i32m2(data, vl32);
  vint32m1_t vinit = __riscv_vmv_s_x_i32m1(100, 1);

  int32_t rsum = __riscv_vmv_x_s_i32m1_i32(__riscv_vredsum_vs_i32m2_i32m1(vd, vinit, vl32));
  int32_t rmin = __riscv_vmv_x_s_i32m1_i32(__riscv_vredmin_vs_i32m2_i32m1(vd, vinit, vl32));
  int32_t rmax = __riscv_vmv_x_s_i32m1_i32(__riscv_vredmax_vs_i32m2_i32m1(vd, __riscv_vmv_s_x_i32m1(-100, 1), vl32));
  int32_t rxor = __riscv_vmv_x_s_i32m1_i32(__riscv_vredxor_vs_i32m2_i32m1(vd, __riscv_vmv_s_x_i32m1(0, 1), vl32));
  CHECK(rsum == 151, 50);
  CHECK(rmin == -40, 51);
  CHECK(rmax == 50,  52);
  int32_t ex = 0; for (int i = 0; i < 8; ++i) ex ^= data[i];
  CHECK(rxor == ex,  53);

  /* Masked widening reduction (vwredsum e32m2 -> e64m1) */
  uint8_t m32[1] = {0b01010101}; /* indices 0,2,4,6 -> 10+35+50-3 = 92 */
  vbool16_t vm32 = __riscv_vlm_v_b16(m32, vl32);
  vint64m1_t vwinit = __riscv_vmv_s_x_i64m1(1000LL, 1);
  int64_t wrsum = __riscv_vmv_x_s_i64m1_i64(__riscv_vwredsum_vs_i32m2_i64m1_m(vm32, vd, vwinit, vl32));
  CHECK(wrsum == 1092LL, 54);

  return 0;
}
