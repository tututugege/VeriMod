#include "vec_common.h"

/* Test 1: vsetvli / vsetivli / vsetvl, vlmax clamping, vill, ta/tu & ma/mu preservation */
int main(void) {
  vec_enable();
  uint64_t vlenb = read_vlenb();
  CHECK(vlenb >= 16 && (vlenb & (vlenb - 1)) == 0, 1);

  /* Check vsetvl across all SEW x LMUL combinations */
  CHECK(__riscv_vsetvl_e8m1(1000)  == vlenb,     2);
  CHECK(__riscv_vsetvl_e8m2(1000)  == vlenb * 2, 3);
  CHECK(__riscv_vsetvl_e8m4(1000)  == vlenb * 4, 4);
  CHECK(__riscv_vsetvl_e8m8(1000)  == vlenb * 8, 5);
  CHECK(__riscv_vsetvl_e8mf2(1000) == vlenb / 2, 6);
  CHECK(__riscv_vsetvl_e8mf4(1000) == vlenb / 4, 7);
  CHECK(__riscv_vsetvl_e8mf8(1000) == vlenb / 8, 8);
  CHECK(__riscv_vsetvl_e16m1(1000) == vlenb / 2, 9);
  CHECK(__riscv_vsetvl_e32m1(1000) == vlenb / 4, 10);
  CHECK(__riscv_vsetvl_e64m1(1000) == vlenb / 8, 11);
  CHECK(__riscv_vsetvl_e64m4(1000) == vlenb / 2, 12);

  /* AVL = 0 -> vl = 0 */
  CHECK(__riscv_vsetvl_e32m1(0) == 0, 13);

  /* vsetivli + vsetvl keep-vl (rd=x0, rs1=x0) preserving SEW/LMUL ratio */
  uint64_t vl1 = 0, vl2 = 0, vt1 = 0, vt2 = 0;
  asm volatile(
    "vsetivli %0, 3, e32, m1, tu, mu\n"
    "csrr %1, vtype\n"
    "vsetvli zero, zero, e64, m2, ta, ma\n"
    "csrr %2, vl\n"
    "csrr %3, vtype\n"
    : "=r"(vl1), "=r"(vt1), "=r"(vl2), "=r"(vt2)
  );
  CHECK(vl1 == 3, 14);
  CHECK(vl2 == 3, 15);
  CHECK((vt1 >> 63) == 0 && (vt2 >> 63) == 0, 16);

  /* Illegal vtype (e64, mf8 -> SEW/LMUL = 512 > ELEN=64) sets vill=1 and vl=0 */
  uint64_t bad_vtype = (3UL << 3) | 5UL; /* vsew=64, vlmul=mf8 */
  uint64_t vl_ill = 99, vt_ill = 0;
  asm volatile(
    "vsetvl %0, %2, %3\n"
    "csrr %1, vtype\n"
    : "=r"(vl_ill), "=r"(vt_ill)
    : "r"(4UL), "r"(bad_vtype)
  );
  CHECK(vl_ill == 0, 17);
  CHECK((vt_ill >> 63) == 1 && (vt_ill & ((1UL << 63) - 1)) == 0, 18);

  /* Verify tu (tail undisturbed) and mu (mask undisturbed) on m1 and m2 */
  uint32_t init[8] = {0x1111, 0x2222, 0x3333, 0x4444, 0x5555, 0x6666, 0x7777, 0x8888};
  uint32_t src1[8] = {10, 20, 30, 40, 50, 60, 70, 80};
  uint32_t src2[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  uint32_t out[8]  = {0};
  uint8_t  mbits[1] = {0b00101010}; /* active: 1, 3, 5 */

  size_t vlmax2 = __riscv_vsetvl_e32m2(8);
  vuint32m2_t vd = __riscv_vle32_v_u32m2(init, vlmax2);
  vuint32m2_t va = __riscv_vle32_v_u32m2(src1, vlmax2);
  vuint32m2_t vb = __riscv_vle32_v_u32m2(src2, vlmax2);
  vbool16_t vm = __riscv_vlm_v_b16(mbits, vlmax2);

  /* Operate only on vl=5 with tu + mu: indices 1,3 update; 0,2,4 keep (mu); 5,6,7 keep (tu) */
  vuint32m2_t vr = __riscv_vadd_vv_u32m2_tumu(vm, vd, va, vb, 5);
  __riscv_vse32_v_u32m2(out, vr, vlmax2);
  CHECK(out[0] == 0x1111, 20);
  CHECK(out[1] == 22,     21);
  CHECK(out[2] == 0x3333, 22);
  CHECK(out[3] == 44,     23);
  CHECK(out[4] == 0x5555, 24);
  CHECK(out[5] == 0x6666, 25);
  CHECK(out[6] == 0x7777, 26);
  CHECK(out[7] == 0x8888, 27);

  /* Verify rapid vtype toggling with RAW/WAW chain */
  uint32_t acc = 0;
  for (int k = 1; k <= 4; ++k) {
    vuint32m1_t v32 = __riscv_vmv_v_x_u32m1((uint32_t)k, 4);
    vuint32m1_t v32b = __riscv_vadd_vx_u32m1(v32, 100u, k);
    vuint8m1_t v8 = __riscv_vreinterpret_v_u32m1_u8m1(v32b);
    vuint8m1_t v8b = __riscv_vxor_vx_u8m1(v8, 0x5Au, 16);
    vuint64m1_t v64 = __riscv_vreinterpret_v_u8m1_u64m1(v8b);
    acc ^= (uint32_t)__riscv_vmv_x_s_u64m1_u64(v64);
  }
  uint32_t exp_acc = 0;
  for (int k = 1; k <= 4; ++k) exp_acc ^= ((uint32_t)(k + 100) ^ 0x5A5A5A5Au);
  CHECK(acc == exp_acc, 28);

  return 0;
}
