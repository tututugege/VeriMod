// BoomCore_glue input contract:
// 1. Physical register indices for iregfile reads/writes are in valid range [0, 79].
// 2. Integer RF write ports (ll, alu0, alu1) do not write the same pdst in the same cycle.
FORMAL_ASSUME(in.mem_issue_unit__io_iss_uops_0_prs1 < 80u);
FORMAL_ASSUME(in.mem_issue_unit__io_iss_uops_0_prs2 < 80u);
FORMAL_ASSUME(in.int_issue_unit__io_iss_uops_0_prs1 < 80u);
FORMAL_ASSUME(in.int_issue_unit__io_iss_uops_0_prs2 < 80u);
FORMAL_ASSUME(in.int_issue_unit__io_iss_uops_1_prs1 < 80u);
FORMAL_ASSUME(in.int_issue_unit__io_iss_uops_1_prs2 < 80u);
{
  bool ll_v = (in.io_lsu_exe_0_iresp_valid != 0) || (in.FpPipeline__io_to_int_valid != 0);
  unsigned ll_rt = in.io_lsu_exe_0_iresp_valid ? in.io_lsu_exe_0_iresp_bits_uop_dst_rtype : in.FpPipeline__io_to_int_bits_uop_dst_rtype;
  unsigned ll_p  = in.io_lsu_exe_0_iresp_valid ? in.io_lsu_exe_0_iresp_bits_uop_pdst : in.FpPipeline__io_to_int_bits_uop_pdst;
  bool wp0 = ll_v && ll_rt == 0u;
  bool wp1 = (in.alu_exe_unit__io_iresp_valid != 0) && (in.alu_exe_unit__io_iresp_bits_uop_dst_rtype == 0u);
  bool wp2 = (in.alu_exe_unit_1__io_iresp_valid != 0) && (in.alu_exe_unit_1__io_iresp_bits_uop_dst_rtype == 0u);
  unsigned p1 = in.alu_exe_unit__io_iresp_bits_uop_pdst;
  unsigned p2 = in.alu_exe_unit_1__io_iresp_bits_uop_pdst;
  if (wp0) FORMAL_ASSUME(ll_p < 80u);
  if (wp1) FORMAL_ASSUME(p1 < 80u);
  if (wp2) FORMAL_ASSUME(p2 < 80u);
  if (wp0 && wp1) FORMAL_ASSUME(ll_p != p1);
  if (wp0 && wp2) FORMAL_ASSUME(ll_p != p2);
  if (wp1 && wp2) FORMAL_ASSUME(p1 != p2);
}

// 3. Issue-queue uopc contract: each issue lane receives only uopcs legally dispatched to that IQ.
//    (RTL RegisterReadDecode uses Espresso don't-care minimization on unreachable uopcs.)
{
  auto is_mem_uopc = [](unsigned u) {
    return u == 0u || u == 1u || u == 2u || u == 3u || u == 67u || u == 107u;
  };
  auto is_int0_uopc = [](unsigned u) {
    return (u <= 29u) || (u >= 37u && u <= 39u) || (u >= 43u && u <= 64u) ||
           u == 68u || u == 69u || u == 76u || u == 77u;
  };
  auto is_int1_uopc = [](unsigned u) {
    return (u <= 35u) || (u >= 43u && u <= 64u) || u == 105u || u == 106u;
  };
  FORMAL_ASSUME(is_mem_uopc(in.mem_issue_unit__io_iss_uops_0_uopc));
  FORMAL_ASSUME(is_int0_uopc(in.int_issue_unit__io_iss_uops_0_uopc));
  FORMAL_ASSUME(is_int1_uopc(in.int_issue_unit__io_iss_uops_1_uopc));
}
