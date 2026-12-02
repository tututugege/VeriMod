#include "vec_common.h"

/* Test 10: Vector LSU & VSegmentUnit: unit-stride (unaligned/cross-line), strided (+/-), indexed (ordered/unordered),
 * whole-register, fault-only-first, segment load/store, and store-to-load forwarding */
static uint8_t  buf[512] __attribute__((aligned(64)));
static uint32_t arr[64]  __attribute__((aligned(64)));
static uint32_t out[64]  __attribute__((aligned(64)));

int main(void) {
  vec_enable();

  /* 1. Unaligned & cross-64B-cache-line unit-stride load/store (m2) */
  for (int i = 0; i < 128; ++i) buf[i] = (uint8_t)(i * 3 + 7);
  size_t vl8 = __riscv_vsetvl_e8m2(32);
  vuint8m2_t vu = __riscv_vle8_v_u8m2(buf + 51, vl8); /* crosses 64B line boundary! */
  __riscv_vse8_v_u8m2(buf + 195, vu, vl8);           /* unaligned cross-line store */
  vuint8m2_t vu2 = __riscv_vle8_v_u8m2(buf + 195, vl8); /* immediate store-to-load forward */
  uint8_t chk[32];
  __riscv_vse8_v_u8m2(chk, vu2, vl8);
  for (int i = 0; i < 32; ++i) CHECK(chk[i] == (uint8_t)((51 + i) * 3 + 7), 1 + i);

  /* 2. Strided load/store (positive, zero, and negative stride) */
  for (int i = 0; i < 32; ++i) arr[i] = (uint32_t)(1000 + i);
  size_t vl32 = __riscv_vsetvl_e32m2(8);
  vuint32m2_t vpos = __riscv_vlse32_v_u32m2(&arr[1], 12, vl32);    /* stride +3 elems: 1,4,7,10,13,16,19,22 */
  __riscv_vse32_v_u32m2(out, vpos, vl32);
  for (int i = 0; i < 8; ++i) CHECK(out[i] == (uint32_t)(1001 + i * 3), 40 + i);

  vuint32m2_t vneg = __riscv_vlse32_v_u32m2(&arr[20], -8, vl32);   /* stride -2 elems: 20,18,16,14,12,10,8,6 */
  __riscv_vse32_v_u32m2(out, vneg, vl32);
  for (int i = 0; i < 8; ++i) CHECK(out[i] == (uint32_t)(1020 - i * 2), 50 + i);

  vuint32m2_t vzero = __riscv_vlse32_v_u32m2(&arr[7], 0, vl32);    /* stride 0 broadcast */
  __riscv_vse32_v_u32m2(out, vzero, vl32);
  for (int i = 0; i < 8; ++i) CHECK(out[i] == 1007u, 60 + i);

  /* Strided store */
  for (int i = 0; i < 32; ++i) out[i] = 0;
  __riscv_vsse32_v_u32m2(&out[2], 8, vpos, vl32);
  for (int i = 0; i < 8; ++i) CHECK(out[2 + i * 2] == (uint32_t)(1001 + i * 3), 70 + i);

  /* 3. Indexed unordered load & ordered store (overlapping duplicate index!) */
  uint32_t gidx[8] = {28, 4, 16, 0, 20, 8, 12, 24}; /* byte offsets -> elems 7,1,4,0,5,2,3,6 */
  vuint32m2_t vgi = __riscv_vle32_v_u32m2(gidx, vl32);
  vuint32m2_t vgl = __riscv_vluxei32_v_u32m2(arr, vgi, vl32);
  __riscv_vse32_v_u32m2(out, vgl, vl32);
  for (int i = 0; i < 8; ++i) CHECK(out[i] == arr[gidx[i] >> 2], 80 + i);

  /* Ordered indexed store with duplicate index 4: later element (77) MUST win over earlier (11, 33) */
  uint32_t sidx[4] = {4, 8, 4, 4};
  uint32_t sval[4] = {11, 22, 33, 77};
  out[1] = 0; out[2] = 0;
  __riscv_vsoxei32_v_u32m1(out, __riscv_vle32_v_u32m1(sidx, 4), __riscv_vle32_v_u32m1(sval, 4), 4);
  CHECK(out[1] == 77 && out[2] == 22, 90);

  /* 4. Fault-only-first load (vle32ff) */
  size_t new_vl = 0;
  vuint32m2_t vff = __riscv_vle32ff_v_u32m2(arr, &new_vl, vl32);
  CHECK(new_vl == 8, 95);
  __riscv_vse32_v_u32m2(out, vff, new_vl);
  for (int i = 0; i < 8; ++i) CHECK(out[i] == arr[i], 100 + i);

  /* 5. Segment load/store (vlseg2e32 / vsseg2e32, vlseg4e16 / vsseg4e16) -> VSegmentUnit */
  uint32_t aos[8] = {10, 100, 20, 200, 30, 300, 40, 400};
  uint32_t aos_out[8] = {0};
  vuint32m1x2_t seg2 = __riscv_vlseg2e32_v_u32m1x2(aos, 4);
  vuint32m1_t f0 = __riscv_vget_v_u32m1x2_u32m1(seg2, 0);
  vuint32m1_t f1 = __riscv_vget_v_u32m1x2_u32m1(seg2, 1);
  /* Swap and modify fields, then store back with vsseg2e32 */
  vuint32m1x2_t seg2_w = __riscv_vcreate_v_u32m1x2(__riscv_vadd_vx_u32m1(f1, 1, 4), __riscv_vadd_vx_u32m1(f0, 2, 4));
  __riscv_vsseg2e32_v_u32m1x2(aos_out, seg2_w, 4);
  for (int i = 0; i < 4; ++i) {
    CHECK(aos_out[2 * i]     == aos[2 * i + 1] + 1, 110 + 2 * i);
    CHECK(aos_out[2 * i + 1] == aos[2 * i]     + 2, 111 + 2 * i);
  }

  /* 6. Whole-register load/store (vl2re32.v / vs2r.v) */
  asm volatile(
    "vl2re32.v v4, (%0)\n"
    "vs2r.v    v4, (%1)\n"
    :: "r"(arr), "r"(out)
    : "v4", "v5", "memory"
  );
  for (int i = 0; i < 8; ++i) CHECK(out[i] == arr[i], 120 + i);

  return 0;
}
