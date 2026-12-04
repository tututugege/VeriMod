// Input contract for BOOM FPUExeUnit:
// 1. Legal FDiv uopc when FU_FDV is set (excludes Espresso don't-care holes 100, 105..111 in UOPCodeFDivDecoder.sv)
// 2. Canonical HardFloat recoded float on rs2_data (fregfile only produces valid HardFloat recodings:
//    zero => fract==0; double subnormal exp in [0x3ce..0x401]; NaN-boxed single zero => fractS==0 & subnormal expS in [0x06b..0x081]).
{
  bool fdiv_req = (in.io_req_valid != 0) && ((in.io_req_bits_uop_fu_code & 128u) != 0);
  if (fdiv_req) {
    unsigned u = in.io_req_bits_uop_uopc;
    FORMAL_ASSUME(u == 101u || u == 102u || u == 103u || u == 104u);
  }
  unsigned rs2_expD = (unsigned)((in.io_req_bits_rs2_data >> 52) & 0xfffu);
  uint64_t rs2_fracD = (uint64_t)(in.io_req_bits_rs2_data & 0xfffffffffffffull);
  if ((rs2_expD >> 9) == 0u) FORMAL_ASSUME(rs2_fracD == 0ull);
  FORMAL_ASSUME(!(rs2_expD >= 0x200u && rs2_expD < 0x3ceu));
  if ((rs2_expD >> 9) == 7u) {
    unsigned rs2_expS = (((unsigned)(in.io_req_bits_rs2_data >> 52) & 1u) << 8) | ((unsigned)(in.io_req_bits_rs2_data >> 23) & 0xffu);
    unsigned rs2_fracS = (unsigned)(in.io_req_bits_rs2_data & 0x7fffffu);
    if ((rs2_expS >> 6) == 0u) FORMAL_ASSUME(rs2_fracS == 0u);
    FORMAL_ASSUME(!(rs2_expS >= 0x040u && rs2_expS < 0x06bu));
  }
}
