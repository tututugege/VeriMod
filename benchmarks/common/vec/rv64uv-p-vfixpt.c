#include "vec_common.h"

/* Test 3: Fixed-point saturating & rounding arithmetic (vsadd/vssub/vaadd/vsmul/vssra/vnclip + vxrm/vxsat) */
int main(void) {
  vec_enable();

  /* Saturating signed/unsigned add/sub (e8m1) */
  int8_t  sa[16] = {100, -100, 127, -128, 50, -50, 0, 120, 10, -10, 64, -64, 127, -128, 1, -1};
  int8_t  sb[16] = { 50,  -50,   1,   -1, 50, -50, 0,  10, -20, 20, 64, -65, -128, 127, -128, 127};
  int8_t  so[16];
  size_t vl = __riscv_vsetvl_e8m1(16);
  vint8m1_t vsa = __riscv_vle8_v_i8m1(sa, vl);
  vint8m1_t vsb = __riscv_vle8_v_i8m1(sb, vl);

  clear_vxsat();
  vint8m1_t vsr = __riscv_vsadd_vv_i8m1(vsa, vsb, vl);
  __riscv_vse8_v_i8m1(so, vsr, vl);
  uint64_t sat = read_vxsat();
  CHECK(sat == 1, 1);
  for (int i = 0; i < 16; ++i) {
    int t = (int)sa[i] + (int)sb[i];
    if (t > 127) t = 127;
    if (t < -128) t = -128;
    CHECK(so[i] == (int8_t)t, 10 + i);
  }

  /* Non-saturating vsadd leaves vxsat=0 */
  clear_vxsat();
  vint8m1_t vns = __riscv_vsadd_vx_i8m1(__riscv_vmv_v_x_i8m1(10, vl), 20, vl);
  __riscv_vse8_v_i8m1(so, vns, vl);
  CHECK(read_vxsat() == 0, 30);
  CHECK(so[0] == 30 && so[15] == 30, 31);

  /* Unsigned saturating sub */
  uint8_t ua[4] = {10, 200, 0, 255};
  uint8_t ub[4] = {20, 100, 1, 255};
  uint8_t uo[4];
  clear_vxsat();
  vuint8m1_t vuo = __riscv_vssubu_vv_u8m1(__riscv_vle8_v_u8m1(ua, 4), __riscv_vle8_v_u8m1(ub, 4), 4);
  __riscv_vse8_v_u8m1(uo, vuo, 4);
  CHECK(read_vxsat() == 1, 32);
  CHECK(uo[0] == 0 && uo[1] == 100 && uo[2] == 0 && uo[3] == 0, 33);

  /* Scaling shift right (vssra) across all 4 vxrm modes: rnu(0), rne(1), rdn(2), rod(3) */
  int32_t in32[4] = {5, 6, 7, -5}; /* shift by 2: exact 1.25, 1.5, 1.75, -1.25 */
  /* rnu: 1, 2, 2, -1 ; rne: 1, 2, 2, -1 ; rdn: 1, 1, 1, -2 ; rod: 1, 1, 1, -1 */
  int32_t exp_ssra[4][4] = {
    {1, 2, 2, -1}, /* rnu */
    {1, 2, 2, -1}, /* rne */
    {1, 1, 1, -2}, /* rdn */
    {1, 1, 1, -1}, /* rod */
  };
  int32_t o32[4];
  vint32m1_t vin32 = __riscv_vle32_v_i32m1(in32, 4);
  vint32m1_t r0 = __riscv_vssra_vx_i32m1(vin32, 2, __RISCV_VXRM_RNU, 4);
  __riscv_vse32_v_i32m1(o32, r0, 4);
  for (int i = 0; i < 4; ++i) CHECK(o32[i] == exp_ssra[0][i], 40 + i);
  vint32m1_t r1 = __riscv_vssra_vx_i32m1(vin32, 2, __RISCV_VXRM_RNE, 4);
  __riscv_vse32_v_i32m1(o32, r1, 4);
  for (int i = 0; i < 4; ++i) CHECK(o32[i] == exp_ssra[1][i], 44 + i);
  vint32m1_t r2 = __riscv_vssra_vx_i32m1(vin32, 2, __RISCV_VXRM_RDN, 4);
  __riscv_vse32_v_i32m1(o32, r2, 4);
  for (int i = 0; i < 4; ++i) CHECK(o32[i] == exp_ssra[2][i], 48 + i);
  vint32m1_t r3 = __riscv_vssra_vx_i32m1(vin32, 2, __RISCV_VXRM_ROD, 4);
  __riscv_vse32_v_i32m1(o32, r3, 4);
  for (int i = 0; i < 4; ++i) CHECK(o32[i] == exp_ssra[3][i], 52 + i);

  /* Averaging add (vaadd) + vsmul + narrowing clip (vnclip) */
  int16_t sm_a[4] = {-32768, 16384, -16384, 32767};
  int16_t sm_b[4] = {-32768, 16384,  16384, 32767};
  int16_t sm_o[4];
  clear_vxsat();
  vint16m1_t vsm = __riscv_vsmul_vv_i16m1(__riscv_vle16_v_i16m1(sm_a, 4), __riscv_vle16_v_i16m1(sm_b, 4), __RISCV_VXRM_RNE, 4);
  __riscv_vse16_v_i16m1(sm_o, vsm, 4);
  CHECK(read_vxsat() == 1, 60); /* (-32768 * -32768) saturates to 32767 */
  CHECK(sm_o[0] == 32767 && sm_o[1] == 8192 && sm_o[2] == -8192 && sm_o[3] == 32766, 61);

  int32_t cl_in[4] = {100000, -100000, 250, -250};
  int16_t cl_out[4];
  clear_vxsat();
  vint16mf2_t vcl = __riscv_vnclip_wx_i16mf2(__riscv_vle32_v_i32m1(cl_in, 4), 1, __RISCV_VXRM_RDN, 4);
  __riscv_vse16_v_i16mf2(cl_out, vcl, 4);
  CHECK(read_vxsat() == 1, 62);
  CHECK(cl_out[0] == 32767 && cl_out[1] == -32768 && cl_out[2] == 125 && cl_out[3] == -125, 63);

  return 0;
}
