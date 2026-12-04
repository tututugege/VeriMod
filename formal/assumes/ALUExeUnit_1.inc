// Architectural input assumptions for BOOM ALUExeUnit_1.
// Derived directly from RTL SVA assertion in IntToFPUnit.sv:479:
//   assert(!(io_req_valid && !fp_ctrl.fromint)) ("Only support fromInt micro-ops.")
if (in.io_req_valid && (in.io_req_bits_uop_fu_code & 256u)) {
  unsigned u = in.io_req_bits_uop_uopc & 0x7fu;
  FORMAL_ASSUME(u == 68u || u == 69u || u == 76u || u == 77u);
}
