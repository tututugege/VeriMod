// 1-Cycle Inductive SEC State Map for BOOM FPUExeUnit (UF-abstracted arithmetic kernels,
// 100% concrete control/decode/mux/swizzle/recoding/FDivSqrtUnit FSM/BranchKillableQueue_4(14x78)/BranchKillableQueue_5(3x78)).
#ifndef FORMAL_ASSUME
#define FORMAL_ASSUME(x) __ESBMC_assume(x)
#endif
#ifndef FORMAL_ASSERT
#define FORMAL_ASSERT(x) __ESBMC_assert((x), #x)
#endif

static inline bool fpu_in_queue(unsigned k, unsigned enq, unsigned deq, bool maybe_full) {
  if (enq == deq) return maybe_full;
  if (enq > deq) return k >= deq && k < enq;
  return k >= deq || k < enq;
}

static inline rtlc::u128 fpu_nondet_u65() {
  rtlc::u128 lo = nondet_ullong();
  rtlc::u128 hi = nondet_uchar() & 1u;
  return lo | (hi << 64);
}

static inline FPUExeUnit::Q::Uop fpu_nondet_uop() {
  FPUExeUnit::Q::Uop u{};
  u.br_mask = nondet_ushort() & 0xfffu;
  u.fu_code = nondet_ushort() & 0x3ffu;
  u.uopc = nondet_uchar() & 0x7fu;
  u.rob_idx = nondet_uchar() & 0x3fu;
  u.pdst = nondet_uchar() & 0x7fu;
  u.stq_idx = nondet_uchar() & 0xfu;
  u.dst_rtype = nondet_uchar() & 3u;
  u.is_amo = (nondet_uchar() & 1u) != 0;
  u.uses_ldq = (nondet_uchar() & 1u) != 0;
  u.uses_stq = (nondet_uchar() & 1u) != 0;
  u.fp_val = (nondet_uchar() & 1u) != 0;
  return u;
}

static inline void formal_nondet_state(FPUExeUnit::Q& mq) {
  for (unsigned i = 0; i < 4u; ++i) mq.r_uops.v[i] = fpu_nondet_uop();
  mq.r_valids = nondet_uchar() & 0xfu;

  mq.dfma.valid = nondet_uchar() & 0xfu;
  mq.sfma.valid = nondet_uchar() & 0xfu;
  mq.fp_to_int.valid = nondet_uchar() & 0xfu;
  mq.fp_to_fp.valid = nondet_uchar() & 0xfu;
  for (unsigned i = 0; i < 4u; ++i) {
    mq.dfma.bits.v[i] = {FPUExeUnit::sanitizeNaN(fpu_nondet_u65()), uint8_t(nondet_uchar() & 0x1fu)};
    mq.sfma.bits.v[i] = {rtlc::u128(nondet_ullong() & 0x1ffffffffull), uint8_t(nondet_uchar() & 0x1fu)};
    mq.fp_to_int.bits.v[i] = {rtlc::u128(nondet_ullong()), uint8_t(nondet_uchar() & 0x1fu)};
    mq.fp_to_fp.bits.v[i] = {fpu_nondet_u65(), uint8_t(nondet_uchar() & 0x1fu)};
  }
  mq.fpmu_double = nondet_uchar() & 7u;
  mq.fpmu_double_out = (nondet_uchar() & 1u) != 0;
  // Inductive: when fpmu_double_out == 0, upper bits [64:33] of fpmu_d3 are 0 (boxS only reads [32:0])
  if (!mq.fpmu_double_out) mq.fp_to_fp.bits.v[3].data &= rtlc::mask128(33);
  for (unsigned i = 0; i < 3u; ++i) {
    if (!((mq.fpmu_double >> i) & 1u)) mq.fp_to_fp.bits.v[i].data &= rtlc::mask128(33);
  }

  // FDivSqrtUnit state + inductive invariant !(r_out_val && divsqrt_cycles != 0)
  mq.r_buffer_val = (nondet_uchar() & 1u) != 0;
  mq.r_divsqrt_killed = (nondet_uchar() & 1u) != 0;
  mq.r_out_val = (nondet_uchar() & 1u) != 0;
  mq.r_buffer_uop = fpu_nondet_uop();
  mq.r_divsqrt_uop = fpu_nondet_uop();
  mq.r_out_uop = fpu_nondet_uop();
  mq.r_buffer_fin.in1 = fpu_nondet_u65();
  mq.r_buffer_fin.in2 = fpu_nondet_u65();
  mq.r_buffer_fin.rm = nondet_uchar() & 7u;
  mq.r_buffer_fin.single = (nondet_uchar() & 1u) != 0;
  mq.r_buffer_fin.div = (nondet_uchar() & 1u) != 0;
  mq.r_buffer_fin.sqrt = (nondet_uchar() & 1u) != 0;
  unsigned cyc = nondet_uchar() & 0x1fu;
  FORMAL_ASSUME(cyc <= 26u);
  if (mq.r_out_val) cyc = 0u;
  mq.divsqrt_cycles = cyc;
  mq.divsqrt_last_sqrt = (nondet_uchar() & 1u) != 0;
  mq.divsqrt_result = {FPUExeUnit::sanitizeNaN(fpu_nondet_u65()), uint8_t(nondet_uchar() & 0x1fu)};
  mq.r_out_double = {FPUExeUnit::sanitizeNaN(fpu_nondet_u65()), uint8_t(nondet_uchar() & 0x1fu)};
  mq.r_divsqrt_single = (nondet_uchar() & 1u) != 0;
  mq.r_divsqrt_rm = nondet_uchar() & 7u;

  // queue (14 entries)
  unsigned q_ep = nondet_uchar() & 0xfu;
  unsigned q_dp = nondet_uchar() & 0xfu;
  FORMAL_ASSUME(q_ep < 14u && q_dp < 14u);
  mq.queue.enq_ptr = q_ep;
  mq.queue.deq_ptr = q_dp;
  mq.queue.maybe_full = (nondet_uchar() & 1u) != 0;
  unsigned q_val = nondet_ushort() & 0x3fffu;
  for (unsigned i = 0; i < 14u; ++i) {
    FPUExeUnit::Q::Resp r{};
    r.uop = fpu_nondet_uop();
    r.data = fpu_nondet_u65();
    mq.queue.ram.set(i, r);
    if (!fpu_in_queue(i, q_ep, q_dp, mq.queue.maybe_full)) q_val &= ~(1u << i);
  }
  mq.queue.valids = uint16_t(q_val);

  // fp_sdq (3 entries)
  unsigned s_ep = nondet_uchar() & 3u;
  unsigned s_dp = nondet_uchar() & 3u;
  FORMAL_ASSUME(s_ep < 3u && s_dp < 3u);
  mq.fp_sdq.enq_ptr = s_ep;
  mq.fp_sdq.deq_ptr = s_dp;
  mq.fp_sdq.maybe_full = (nondet_uchar() & 1u) != 0;
  unsigned s_val = nondet_uchar() & 7u;
  for (unsigned i = 0; i < 3u; ++i) {
    FPUExeUnit::Q::Resp r{};
    r.uop = fpu_nondet_uop();
    r.data = rtlc::u128(nondet_ullong());
    mq.fp_sdq.ram.set(i, r);
    if (!fpu_in_queue(i, s_ep, s_dp, mq.fp_sdq.maybe_full)) s_val &= ~(1u << i);
  }
  mq.fp_sdq.valids = uint8_t(s_val);
}

static inline void formal_assume_input_for_state(const FPUExeUnit::Q& m, const FPUExeUnit_In& in) {
  // SVA FDivSqrtUnit.sv:169: !(r_buffer_val && fdiv_req)
  if (m.r_buffer_val && (in.io_req_valid != 0) && ((in.io_req_bits_uop_fu_code & 128u) != 0)) {
    FORMAL_ASSUME(false);
  }
  // SVA FPUExeUnit.sv:362: queue.io.enq.ready (not full)
  bool q_full = (m.queue.enq_ptr == m.queue.deq_ptr) && m.queue.maybe_full;
  FORMAL_ASSUME(!q_full);
  // SVA FPUExeUnit.sv:363: !(fp_sdq_enq_valid && fp_sdq_full)
  bool s_full = (m.fp_sdq.enq_ptr == m.fp_sdq.deq_ptr) && m.fp_sdq.maybe_full;
  bool s_enq = (in.io_req_valid != 0) && (in.io_req_bits_uop_uopc == 2u) &&
               ((in.io_brupdate_b1_mispredict_mask & in.io_req_bits_uop_br_mask) == 0);
  FORMAL_ASSUME(!(s_enq && s_full));
}

static inline void formal_map_to_rtl(const FPUExeUnit::Q& m, Rtl_FPUExeUnit::State& rq) {
  rq.clear();
  // FDivSqrtUnit
  rq.reg_FDivSqrtUnit_divsqrt_cycles = m.divsqrt_cycles;
  rq.reg_FDivSqrtUnit_divsqrt_is_sqrt = m.divsqrt_last_sqrt ? 1ull : 0ull;
  rq.reg_FDivSqrtUnit_divsqrt_res_data = m.divsqrt_result.data & rtlc::mask128(65);
  rq.reg_FDivSqrtUnit_divsqrt_res_exc = m.divsqrt_result.flags & 0x1full;
  rq.reg_FDivSqrtUnit_r_buffer_val = m.r_buffer_val ? 1ull : 0ull;
  rq.reg_FDivSqrtUnit_r_buffer_fin_div = m.r_buffer_fin.div ? 1ull : 0ull;
  rq.reg_FDivSqrtUnit_r_buffer_fin_sqrt = m.r_buffer_fin.sqrt ? 1ull : 0ull;
  rq.reg_FDivSqrtUnit_r_buffer_fin_in1 = m.r_buffer_fin.in1 & rtlc::mask128(65);
  rq.reg_FDivSqrtUnit_r_buffer_fin_in2 = m.r_buffer_fin.in2 & rtlc::mask128(65);
  rq.reg_FDivSqrtUnit_r_buffer_fin_rm = m.r_buffer_fin.rm & 7ull;
  rq.reg_FDivSqrtUnit_r_buffer_fin_typeTagIn = m.r_buffer_fin.single ? 0ull : 1ull;
  rq.reg_FDivSqrtUnit_r_buffer_req_uop_br_mask = m.r_buffer_uop.br_mask;
  rq.reg_FDivSqrtUnit_r_buffer_req_uop_dst_rtype = m.r_buffer_uop.dst_rtype;
  rq.reg_FDivSqrtUnit_r_buffer_req_uop_fp_val = m.r_buffer_uop.fp_val;
  rq.reg_FDivSqrtUnit_r_buffer_req_uop_is_amo = m.r_buffer_uop.is_amo;
  rq.reg_FDivSqrtUnit_r_buffer_req_uop_pdst = m.r_buffer_uop.pdst;
  rq.reg_FDivSqrtUnit_r_buffer_req_uop_rob_idx = m.r_buffer_uop.rob_idx;
  rq.reg_FDivSqrtUnit_r_buffer_req_uop_uses_ldq = m.r_buffer_uop.uses_ldq;
  rq.reg_FDivSqrtUnit_r_buffer_req_uop_uses_stq = m.r_buffer_uop.uses_stq;
  rq.reg_FDivSqrtUnit_r_divsqrt_val = (m.divsqrt_cycles != 0u) ? 1ull : 0ull;
  rq.reg_FDivSqrtUnit_r_divsqrt_killed = m.r_divsqrt_killed ? 1ull : 0ull;
  rq.reg_FDivSqrtUnit_r_divsqrt_fin_rm = m.r_divsqrt_rm & 7ull;
  rq.reg_FDivSqrtUnit_r_divsqrt_fin_typeTagIn = m.r_divsqrt_single ? 0ull : 1ull;
  rq.reg_FDivSqrtUnit_r_divsqrt_uop_br_mask = m.r_divsqrt_uop.br_mask;
  rq.reg_FDivSqrtUnit_r_divsqrt_uop_dst_rtype = m.r_divsqrt_uop.dst_rtype;
  rq.reg_FDivSqrtUnit_r_divsqrt_uop_fp_val = m.r_divsqrt_uop.fp_val;
  rq.reg_FDivSqrtUnit_r_divsqrt_uop_is_amo = m.r_divsqrt_uop.is_amo;
  rq.reg_FDivSqrtUnit_r_divsqrt_uop_pdst = m.r_divsqrt_uop.pdst;
  rq.reg_FDivSqrtUnit_r_divsqrt_uop_rob_idx = m.r_divsqrt_uop.rob_idx;
  rq.reg_FDivSqrtUnit_r_divsqrt_uop_uses_ldq = m.r_divsqrt_uop.uses_ldq;
  rq.reg_FDivSqrtUnit_r_divsqrt_uop_uses_stq = m.r_divsqrt_uop.uses_stq;
  rq.reg_FDivSqrtUnit_r_out_val = m.r_out_val ? 1ull : 0ull;
  rq.reg_FDivSqrtUnit_r_out_flags_double = m.r_out_double.flags & 0x1full;
  rq.reg_FDivSqrtUnit_r_out_wdata_double = m.r_out_double.data & rtlc::mask128(65);
  rq.reg_FDivSqrtUnit_r_out_uop_br_mask = m.r_out_uop.br_mask;
  rq.reg_FDivSqrtUnit_r_out_uop_dst_rtype = m.r_out_uop.dst_rtype;
  rq.reg_FDivSqrtUnit_r_out_uop_fp_val = m.r_out_uop.fp_val;
  rq.reg_FDivSqrtUnit_r_out_uop_is_amo = m.r_out_uop.is_amo;
  rq.reg_FDivSqrtUnit_r_out_uop_pdst = m.r_out_uop.pdst;
  rq.reg_FDivSqrtUnit_r_out_uop_rob_idx = m.r_out_uop.rob_idx;
  rq.reg_FDivSqrtUnit_r_out_uop_uses_ldq = m.r_out_uop.uses_ldq;
  rq.reg_FDivSqrtUnit_r_out_uop_uses_stq = m.r_out_uop.uses_stq;
  // FPUUnit.fpu
  rq.reg_FPUUnit_fpu_dfma_v = m.dfma.valid & 0xfull;
  rq.reg_FPUUnit_fpu_sfma_v = m.sfma.valid & 0xfull;
  rq.reg_FPUUnit_fpu_fpiu_v = m.fp_to_int.valid & 0xfull;
  rq.reg_FPUUnit_fpu_fpmu_v = m.fp_to_fp.valid & 0xfull;
  rq.reg_FPUUnit_fpu_dfma_d0 = m.dfma.bits.v[0].data & rtlc::mask128(65);
  rq.reg_FPUUnit_fpu_dfma_e0 = m.dfma.bits.v[0].flags & 0x1full;
  rq.reg_FPUUnit_fpu_sfma_d0 = (rtlc::u64)m.sfma.bits.v[0].data & 0x1ffffffffull;
  rq.reg_FPUUnit_fpu_sfma_e0 = m.sfma.bits.v[0].flags & 0x1full;
  rq.reg_FPUUnit_fpu_fpiu_d0 = (rtlc::u64)m.fp_to_int.bits.v[0].data;
  rq.reg_FPUUnit_fpu_fpiu_e0 = m.fp_to_int.bits.v[0].flags & 0x1full;
  rq.reg_FPUUnit_fpu_fpmu_d0 = m.fp_to_fp.bits.v[0].data & rtlc::mask128(65);
  rq.reg_FPUUnit_fpu_fpmu_e0 = m.fp_to_fp.bits.v[0].flags & 0x1full;
  rq.reg_FPUUnit_fpu_dfma_d1 = m.dfma.bits.v[1].data & rtlc::mask128(65);
  rq.reg_FPUUnit_fpu_dfma_e1 = m.dfma.bits.v[1].flags & 0x1full;
  rq.reg_FPUUnit_fpu_sfma_d1 = (rtlc::u64)m.sfma.bits.v[1].data & 0x1ffffffffull;
  rq.reg_FPUUnit_fpu_sfma_e1 = m.sfma.bits.v[1].flags & 0x1full;
  rq.reg_FPUUnit_fpu_fpiu_d1 = (rtlc::u64)m.fp_to_int.bits.v[1].data;
  rq.reg_FPUUnit_fpu_fpiu_e1 = m.fp_to_int.bits.v[1].flags & 0x1full;
  rq.reg_FPUUnit_fpu_fpmu_d1 = m.fp_to_fp.bits.v[1].data & rtlc::mask128(65);
  rq.reg_FPUUnit_fpu_fpmu_e1 = m.fp_to_fp.bits.v[1].flags & 0x1full;
  rq.reg_FPUUnit_fpu_dfma_d2 = m.dfma.bits.v[2].data & rtlc::mask128(65);
  rq.reg_FPUUnit_fpu_dfma_e2 = m.dfma.bits.v[2].flags & 0x1full;
  rq.reg_FPUUnit_fpu_sfma_d2 = (rtlc::u64)m.sfma.bits.v[2].data & 0x1ffffffffull;
  rq.reg_FPUUnit_fpu_sfma_e2 = m.sfma.bits.v[2].flags & 0x1full;
  rq.reg_FPUUnit_fpu_fpiu_d2 = (rtlc::u64)m.fp_to_int.bits.v[2].data;
  rq.reg_FPUUnit_fpu_fpiu_e2 = m.fp_to_int.bits.v[2].flags & 0x1full;
  rq.reg_FPUUnit_fpu_fpmu_d2 = m.fp_to_fp.bits.v[2].data & rtlc::mask128(65);
  rq.reg_FPUUnit_fpu_fpmu_e2 = m.fp_to_fp.bits.v[2].flags & 0x1full;
  rq.reg_FPUUnit_fpu_dfma_d3 = m.dfma.bits.v[3].data & rtlc::mask128(65);
  rq.reg_FPUUnit_fpu_dfma_e3 = m.dfma.bits.v[3].flags & 0x1full;
  rq.reg_FPUUnit_fpu_sfma_d3 = (rtlc::u64)m.sfma.bits.v[3].data & 0x1ffffffffull;
  rq.reg_FPUUnit_fpu_sfma_e3 = m.sfma.bits.v[3].flags & 0x1full;
  rq.reg_FPUUnit_fpu_fpiu_d3 = (rtlc::u64)m.fp_to_int.bits.v[3].data;
  rq.reg_FPUUnit_fpu_fpiu_e3 = m.fp_to_int.bits.v[3].flags & 0x1full;
  rq.reg_FPUUnit_fpu_fpmu_d3 = m.fp_to_fp.bits.v[3].data & rtlc::mask128(65);
  rq.reg_FPUUnit_fpu_fpmu_e3 = m.fp_to_fp.bits.v[3].flags & 0x1full;
  rq.reg_FPUUnit_fpu_fpmu_double_pipe = m.fpmu_double & 7ull;
  rq.reg_FPUUnit_fpu_fpmu_double_out = m.fpmu_double_out ? 1ull : 0ull;
  // FPUUnit.r_valids & r_uops
  rq.reg_FPUUnit_r_valids_0 = (m.r_valids >> 0) & 1ull;
  rq.reg_FPUUnit_r_uops_0_br_mask = m.r_uops.v[0].br_mask;
  rq.reg_FPUUnit_r_uops_0_dst_rtype = m.r_uops.v[0].dst_rtype;
  rq.reg_FPUUnit_r_uops_0_fp_val = m.r_uops.v[0].fp_val;
  rq.reg_FPUUnit_r_uops_0_fu_code = m.r_uops.v[0].fu_code;
  rq.reg_FPUUnit_r_uops_0_is_amo = m.r_uops.v[0].is_amo;
  rq.reg_FPUUnit_r_uops_0_pdst = m.r_uops.v[0].pdst;
  rq.reg_FPUUnit_r_uops_0_rob_idx = m.r_uops.v[0].rob_idx;
  rq.reg_FPUUnit_r_uops_0_stq_idx = m.r_uops.v[0].stq_idx;
  rq.reg_FPUUnit_r_uops_0_uopc = m.r_uops.v[0].uopc;
  rq.reg_FPUUnit_r_uops_0_uses_ldq = m.r_uops.v[0].uses_ldq;
  rq.reg_FPUUnit_r_uops_0_uses_stq = m.r_uops.v[0].uses_stq;
  rq.reg_FPUUnit_r_valids_1 = (m.r_valids >> 1) & 1ull;
  rq.reg_FPUUnit_r_uops_1_br_mask = m.r_uops.v[1].br_mask;
  rq.reg_FPUUnit_r_uops_1_dst_rtype = m.r_uops.v[1].dst_rtype;
  rq.reg_FPUUnit_r_uops_1_fp_val = m.r_uops.v[1].fp_val;
  rq.reg_FPUUnit_r_uops_1_fu_code = m.r_uops.v[1].fu_code;
  rq.reg_FPUUnit_r_uops_1_is_amo = m.r_uops.v[1].is_amo;
  rq.reg_FPUUnit_r_uops_1_pdst = m.r_uops.v[1].pdst;
  rq.reg_FPUUnit_r_uops_1_rob_idx = m.r_uops.v[1].rob_idx;
  rq.reg_FPUUnit_r_uops_1_stq_idx = m.r_uops.v[1].stq_idx;
  rq.reg_FPUUnit_r_uops_1_uopc = m.r_uops.v[1].uopc;
  rq.reg_FPUUnit_r_uops_1_uses_ldq = m.r_uops.v[1].uses_ldq;
  rq.reg_FPUUnit_r_uops_1_uses_stq = m.r_uops.v[1].uses_stq;
  rq.reg_FPUUnit_r_valids_2 = (m.r_valids >> 2) & 1ull;
  rq.reg_FPUUnit_r_uops_2_br_mask = m.r_uops.v[2].br_mask;
  rq.reg_FPUUnit_r_uops_2_dst_rtype = m.r_uops.v[2].dst_rtype;
  rq.reg_FPUUnit_r_uops_2_fp_val = m.r_uops.v[2].fp_val;
  rq.reg_FPUUnit_r_uops_2_fu_code = m.r_uops.v[2].fu_code;
  rq.reg_FPUUnit_r_uops_2_is_amo = m.r_uops.v[2].is_amo;
  rq.reg_FPUUnit_r_uops_2_pdst = m.r_uops.v[2].pdst;
  rq.reg_FPUUnit_r_uops_2_rob_idx = m.r_uops.v[2].rob_idx;
  rq.reg_FPUUnit_r_uops_2_stq_idx = m.r_uops.v[2].stq_idx;
  rq.reg_FPUUnit_r_uops_2_uopc = m.r_uops.v[2].uopc;
  rq.reg_FPUUnit_r_uops_2_uses_ldq = m.r_uops.v[2].uses_ldq;
  rq.reg_FPUUnit_r_uops_2_uses_stq = m.r_uops.v[2].uses_stq;
  rq.reg_FPUUnit_r_valids_3 = (m.r_valids >> 3) & 1ull;
  rq.reg_FPUUnit_r_uops_3_br_mask = m.r_uops.v[3].br_mask;
  rq.reg_FPUUnit_r_uops_3_dst_rtype = m.r_uops.v[3].dst_rtype;
  rq.reg_FPUUnit_r_uops_3_fp_val = m.r_uops.v[3].fp_val;
  rq.reg_FPUUnit_r_uops_3_fu_code = m.r_uops.v[3].fu_code;
  rq.reg_FPUUnit_r_uops_3_is_amo = m.r_uops.v[3].is_amo;
  rq.reg_FPUUnit_r_uops_3_pdst = m.r_uops.v[3].pdst;
  rq.reg_FPUUnit_r_uops_3_rob_idx = m.r_uops.v[3].rob_idx;
  rq.reg_FPUUnit_r_uops_3_stq_idx = m.r_uops.v[3].stq_idx;
  rq.reg_FPUUnit_r_uops_3_uopc = m.r_uops.v[3].uopc;
  rq.reg_FPUUnit_r_uops_3_uses_ldq = m.r_uops.v[3].uses_ldq;
  rq.reg_FPUUnit_r_uops_3_uses_stq = m.r_uops.v[3].uses_stq;
  // fp_sdq (3 entries, mem0[3])
  rq.reg_fp_sdq_enq_ptr_value = m.fp_sdq.enq_ptr;
  rq.reg_fp_sdq_deq_ptr_value = m.fp_sdq.deq_ptr;
  rq.reg_fp_sdq_maybe_full = m.fp_sdq.maybe_full ? 1ull : 0ull;
  rq.reg_fp_sdq_valids_0 = (m.fp_sdq.valids >> 0) & 1ull;
  rq.reg_fp_sdq_uops_0_br_mask = m.fp_sdq.ram.get_c<0>().uop.br_mask;
  rq.reg_fp_sdq_uops_0_dst_rtype = m.fp_sdq.ram.get_c<0>().uop.dst_rtype;
  rq.reg_fp_sdq_uops_0_is_amo = m.fp_sdq.ram.get_c<0>().uop.is_amo;
  rq.reg_fp_sdq_uops_0_pdst = m.fp_sdq.ram.get_c<0>().uop.pdst;
  rq.reg_fp_sdq_uops_0_rob_idx = m.fp_sdq.ram.get_c<0>().uop.rob_idx;
  rq.reg_fp_sdq_uops_0_stq_idx = m.fp_sdq.ram.get_c<0>().uop.stq_idx;
  rq.reg_fp_sdq_uops_0_uopc = m.fp_sdq.ram.get_c<0>().uop.uopc;
  rq.reg_fp_sdq_uops_0_uses_stq = m.fp_sdq.ram.get_c<0>().uop.uses_stq;
  rq.mem0[0] = (m.fp_sdq.ram.get_c<0>().data & rtlc::mask128(65)) << 13;
  rq.reg_fp_sdq_valids_1 = (m.fp_sdq.valids >> 1) & 1ull;
  rq.reg_fp_sdq_uops_1_br_mask = m.fp_sdq.ram.get_c<1>().uop.br_mask;
  rq.reg_fp_sdq_uops_1_dst_rtype = m.fp_sdq.ram.get_c<1>().uop.dst_rtype;
  rq.reg_fp_sdq_uops_1_is_amo = m.fp_sdq.ram.get_c<1>().uop.is_amo;
  rq.reg_fp_sdq_uops_1_pdst = m.fp_sdq.ram.get_c<1>().uop.pdst;
  rq.reg_fp_sdq_uops_1_rob_idx = m.fp_sdq.ram.get_c<1>().uop.rob_idx;
  rq.reg_fp_sdq_uops_1_stq_idx = m.fp_sdq.ram.get_c<1>().uop.stq_idx;
  rq.reg_fp_sdq_uops_1_uopc = m.fp_sdq.ram.get_c<1>().uop.uopc;
  rq.reg_fp_sdq_uops_1_uses_stq = m.fp_sdq.ram.get_c<1>().uop.uses_stq;
  rq.mem0[1] = (m.fp_sdq.ram.get_c<1>().data & rtlc::mask128(65)) << 13;
  rq.reg_fp_sdq_valids_2 = (m.fp_sdq.valids >> 2) & 1ull;
  rq.reg_fp_sdq_uops_2_br_mask = m.fp_sdq.ram.get_c<2>().uop.br_mask;
  rq.reg_fp_sdq_uops_2_dst_rtype = m.fp_sdq.ram.get_c<2>().uop.dst_rtype;
  rq.reg_fp_sdq_uops_2_is_amo = m.fp_sdq.ram.get_c<2>().uop.is_amo;
  rq.reg_fp_sdq_uops_2_pdst = m.fp_sdq.ram.get_c<2>().uop.pdst;
  rq.reg_fp_sdq_uops_2_rob_idx = m.fp_sdq.ram.get_c<2>().uop.rob_idx;
  rq.reg_fp_sdq_uops_2_stq_idx = m.fp_sdq.ram.get_c<2>().uop.stq_idx;
  rq.reg_fp_sdq_uops_2_uopc = m.fp_sdq.ram.get_c<2>().uop.uopc;
  rq.reg_fp_sdq_uops_2_uses_stq = m.fp_sdq.ram.get_c<2>().uop.uses_stq;
  rq.mem0[2] = (m.fp_sdq.ram.get_c<2>().data & rtlc::mask128(65)) << 13;
  rq.mem0_rd0 = rq.mem0[m.fp_sdq.deq_ptr];
  // queue (14 entries, mem1[14])
  rq.reg_queue_enq_ptr_value = m.queue.enq_ptr;
  rq.reg_queue_deq_ptr_value = m.queue.deq_ptr;
  rq.reg_queue_maybe_full = m.queue.maybe_full ? 1ull : 0ull;
  rq.reg_queue_valids_0 = (m.queue.valids >> 0) & 1ull;
  rq.reg_queue_uops_0_br_mask = m.queue.ram.get_c<0>().uop.br_mask;
  rq.reg_queue_uops_0_dst_rtype = m.queue.ram.get_c<0>().uop.dst_rtype;
  rq.reg_queue_uops_0_is_amo = m.queue.ram.get_c<0>().uop.is_amo;
  rq.reg_queue_uops_0_pdst = m.queue.ram.get_c<0>().uop.pdst;
  rq.reg_queue_uops_0_rob_idx = m.queue.ram.get_c<0>().uop.rob_idx;
  rq.reg_queue_uops_0_stq_idx = m.queue.ram.get_c<0>().uop.stq_idx;
  rq.reg_queue_uops_0_uopc = m.queue.ram.get_c<0>().uop.uopc;
  rq.reg_queue_uops_0_uses_stq = m.queue.ram.get_c<0>().uop.uses_stq;
  rq.mem1[0] = (m.queue.ram.get_c<0>().data & rtlc::mask128(65)) << 13;
  rq.reg_queue_valids_1 = (m.queue.valids >> 1) & 1ull;
  rq.reg_queue_uops_1_br_mask = m.queue.ram.get_c<1>().uop.br_mask;
  rq.reg_queue_uops_1_dst_rtype = m.queue.ram.get_c<1>().uop.dst_rtype;
  rq.reg_queue_uops_1_is_amo = m.queue.ram.get_c<1>().uop.is_amo;
  rq.reg_queue_uops_1_pdst = m.queue.ram.get_c<1>().uop.pdst;
  rq.reg_queue_uops_1_rob_idx = m.queue.ram.get_c<1>().uop.rob_idx;
  rq.reg_queue_uops_1_stq_idx = m.queue.ram.get_c<1>().uop.stq_idx;
  rq.reg_queue_uops_1_uopc = m.queue.ram.get_c<1>().uop.uopc;
  rq.reg_queue_uops_1_uses_stq = m.queue.ram.get_c<1>().uop.uses_stq;
  rq.mem1[1] = (m.queue.ram.get_c<1>().data & rtlc::mask128(65)) << 13;
  rq.reg_queue_valids_2 = (m.queue.valids >> 2) & 1ull;
  rq.reg_queue_uops_2_br_mask = m.queue.ram.get_c<2>().uop.br_mask;
  rq.reg_queue_uops_2_dst_rtype = m.queue.ram.get_c<2>().uop.dst_rtype;
  rq.reg_queue_uops_2_is_amo = m.queue.ram.get_c<2>().uop.is_amo;
  rq.reg_queue_uops_2_pdst = m.queue.ram.get_c<2>().uop.pdst;
  rq.reg_queue_uops_2_rob_idx = m.queue.ram.get_c<2>().uop.rob_idx;
  rq.reg_queue_uops_2_stq_idx = m.queue.ram.get_c<2>().uop.stq_idx;
  rq.reg_queue_uops_2_uopc = m.queue.ram.get_c<2>().uop.uopc;
  rq.reg_queue_uops_2_uses_stq = m.queue.ram.get_c<2>().uop.uses_stq;
  rq.mem1[2] = (m.queue.ram.get_c<2>().data & rtlc::mask128(65)) << 13;
  rq.reg_queue_valids_3 = (m.queue.valids >> 3) & 1ull;
  rq.reg_queue_uops_3_br_mask = m.queue.ram.get_c<3>().uop.br_mask;
  rq.reg_queue_uops_3_dst_rtype = m.queue.ram.get_c<3>().uop.dst_rtype;
  rq.reg_queue_uops_3_is_amo = m.queue.ram.get_c<3>().uop.is_amo;
  rq.reg_queue_uops_3_pdst = m.queue.ram.get_c<3>().uop.pdst;
  rq.reg_queue_uops_3_rob_idx = m.queue.ram.get_c<3>().uop.rob_idx;
  rq.reg_queue_uops_3_stq_idx = m.queue.ram.get_c<3>().uop.stq_idx;
  rq.reg_queue_uops_3_uopc = m.queue.ram.get_c<3>().uop.uopc;
  rq.reg_queue_uops_3_uses_stq = m.queue.ram.get_c<3>().uop.uses_stq;
  rq.mem1[3] = (m.queue.ram.get_c<3>().data & rtlc::mask128(65)) << 13;
  rq.reg_queue_valids_4 = (m.queue.valids >> 4) & 1ull;
  rq.reg_queue_uops_4_br_mask = m.queue.ram.get_c<4>().uop.br_mask;
  rq.reg_queue_uops_4_dst_rtype = m.queue.ram.get_c<4>().uop.dst_rtype;
  rq.reg_queue_uops_4_is_amo = m.queue.ram.get_c<4>().uop.is_amo;
  rq.reg_queue_uops_4_pdst = m.queue.ram.get_c<4>().uop.pdst;
  rq.reg_queue_uops_4_rob_idx = m.queue.ram.get_c<4>().uop.rob_idx;
  rq.reg_queue_uops_4_stq_idx = m.queue.ram.get_c<4>().uop.stq_idx;
  rq.reg_queue_uops_4_uopc = m.queue.ram.get_c<4>().uop.uopc;
  rq.reg_queue_uops_4_uses_stq = m.queue.ram.get_c<4>().uop.uses_stq;
  rq.mem1[4] = (m.queue.ram.get_c<4>().data & rtlc::mask128(65)) << 13;
  rq.reg_queue_valids_5 = (m.queue.valids >> 5) & 1ull;
  rq.reg_queue_uops_5_br_mask = m.queue.ram.get_c<5>().uop.br_mask;
  rq.reg_queue_uops_5_dst_rtype = m.queue.ram.get_c<5>().uop.dst_rtype;
  rq.reg_queue_uops_5_is_amo = m.queue.ram.get_c<5>().uop.is_amo;
  rq.reg_queue_uops_5_pdst = m.queue.ram.get_c<5>().uop.pdst;
  rq.reg_queue_uops_5_rob_idx = m.queue.ram.get_c<5>().uop.rob_idx;
  rq.reg_queue_uops_5_stq_idx = m.queue.ram.get_c<5>().uop.stq_idx;
  rq.reg_queue_uops_5_uopc = m.queue.ram.get_c<5>().uop.uopc;
  rq.reg_queue_uops_5_uses_stq = m.queue.ram.get_c<5>().uop.uses_stq;
  rq.mem1[5] = (m.queue.ram.get_c<5>().data & rtlc::mask128(65)) << 13;
  rq.reg_queue_valids_6 = (m.queue.valids >> 6) & 1ull;
  rq.reg_queue_uops_6_br_mask = m.queue.ram.get_c<6>().uop.br_mask;
  rq.reg_queue_uops_6_dst_rtype = m.queue.ram.get_c<6>().uop.dst_rtype;
  rq.reg_queue_uops_6_is_amo = m.queue.ram.get_c<6>().uop.is_amo;
  rq.reg_queue_uops_6_pdst = m.queue.ram.get_c<6>().uop.pdst;
  rq.reg_queue_uops_6_rob_idx = m.queue.ram.get_c<6>().uop.rob_idx;
  rq.reg_queue_uops_6_stq_idx = m.queue.ram.get_c<6>().uop.stq_idx;
  rq.reg_queue_uops_6_uopc = m.queue.ram.get_c<6>().uop.uopc;
  rq.reg_queue_uops_6_uses_stq = m.queue.ram.get_c<6>().uop.uses_stq;
  rq.mem1[6] = (m.queue.ram.get_c<6>().data & rtlc::mask128(65)) << 13;
  rq.reg_queue_valids_7 = (m.queue.valids >> 7) & 1ull;
  rq.reg_queue_uops_7_br_mask = m.queue.ram.get_c<7>().uop.br_mask;
  rq.reg_queue_uops_7_dst_rtype = m.queue.ram.get_c<7>().uop.dst_rtype;
  rq.reg_queue_uops_7_is_amo = m.queue.ram.get_c<7>().uop.is_amo;
  rq.reg_queue_uops_7_pdst = m.queue.ram.get_c<7>().uop.pdst;
  rq.reg_queue_uops_7_rob_idx = m.queue.ram.get_c<7>().uop.rob_idx;
  rq.reg_queue_uops_7_stq_idx = m.queue.ram.get_c<7>().uop.stq_idx;
  rq.reg_queue_uops_7_uopc = m.queue.ram.get_c<7>().uop.uopc;
  rq.reg_queue_uops_7_uses_stq = m.queue.ram.get_c<7>().uop.uses_stq;
  rq.mem1[7] = (m.queue.ram.get_c<7>().data & rtlc::mask128(65)) << 13;
  rq.reg_queue_valids_8 = (m.queue.valids >> 8) & 1ull;
  rq.reg_queue_uops_8_br_mask = m.queue.ram.get_c<8>().uop.br_mask;
  rq.reg_queue_uops_8_dst_rtype = m.queue.ram.get_c<8>().uop.dst_rtype;
  rq.reg_queue_uops_8_is_amo = m.queue.ram.get_c<8>().uop.is_amo;
  rq.reg_queue_uops_8_pdst = m.queue.ram.get_c<8>().uop.pdst;
  rq.reg_queue_uops_8_rob_idx = m.queue.ram.get_c<8>().uop.rob_idx;
  rq.reg_queue_uops_8_stq_idx = m.queue.ram.get_c<8>().uop.stq_idx;
  rq.reg_queue_uops_8_uopc = m.queue.ram.get_c<8>().uop.uopc;
  rq.reg_queue_uops_8_uses_stq = m.queue.ram.get_c<8>().uop.uses_stq;
  rq.mem1[8] = (m.queue.ram.get_c<8>().data & rtlc::mask128(65)) << 13;
  rq.reg_queue_valids_9 = (m.queue.valids >> 9) & 1ull;
  rq.reg_queue_uops_9_br_mask = m.queue.ram.get_c<9>().uop.br_mask;
  rq.reg_queue_uops_9_dst_rtype = m.queue.ram.get_c<9>().uop.dst_rtype;
  rq.reg_queue_uops_9_is_amo = m.queue.ram.get_c<9>().uop.is_amo;
  rq.reg_queue_uops_9_pdst = m.queue.ram.get_c<9>().uop.pdst;
  rq.reg_queue_uops_9_rob_idx = m.queue.ram.get_c<9>().uop.rob_idx;
  rq.reg_queue_uops_9_stq_idx = m.queue.ram.get_c<9>().uop.stq_idx;
  rq.reg_queue_uops_9_uopc = m.queue.ram.get_c<9>().uop.uopc;
  rq.reg_queue_uops_9_uses_stq = m.queue.ram.get_c<9>().uop.uses_stq;
  rq.mem1[9] = (m.queue.ram.get_c<9>().data & rtlc::mask128(65)) << 13;
  rq.reg_queue_valids_10 = (m.queue.valids >> 10) & 1ull;
  rq.reg_queue_uops_10_br_mask = m.queue.ram.get_c<10>().uop.br_mask;
  rq.reg_queue_uops_10_dst_rtype = m.queue.ram.get_c<10>().uop.dst_rtype;
  rq.reg_queue_uops_10_is_amo = m.queue.ram.get_c<10>().uop.is_amo;
  rq.reg_queue_uops_10_pdst = m.queue.ram.get_c<10>().uop.pdst;
  rq.reg_queue_uops_10_rob_idx = m.queue.ram.get_c<10>().uop.rob_idx;
  rq.reg_queue_uops_10_stq_idx = m.queue.ram.get_c<10>().uop.stq_idx;
  rq.reg_queue_uops_10_uopc = m.queue.ram.get_c<10>().uop.uopc;
  rq.reg_queue_uops_10_uses_stq = m.queue.ram.get_c<10>().uop.uses_stq;
  rq.mem1[10] = (m.queue.ram.get_c<10>().data & rtlc::mask128(65)) << 13;
  rq.reg_queue_valids_11 = (m.queue.valids >> 11) & 1ull;
  rq.reg_queue_uops_11_br_mask = m.queue.ram.get_c<11>().uop.br_mask;
  rq.reg_queue_uops_11_dst_rtype = m.queue.ram.get_c<11>().uop.dst_rtype;
  rq.reg_queue_uops_11_is_amo = m.queue.ram.get_c<11>().uop.is_amo;
  rq.reg_queue_uops_11_pdst = m.queue.ram.get_c<11>().uop.pdst;
  rq.reg_queue_uops_11_rob_idx = m.queue.ram.get_c<11>().uop.rob_idx;
  rq.reg_queue_uops_11_stq_idx = m.queue.ram.get_c<11>().uop.stq_idx;
  rq.reg_queue_uops_11_uopc = m.queue.ram.get_c<11>().uop.uopc;
  rq.reg_queue_uops_11_uses_stq = m.queue.ram.get_c<11>().uop.uses_stq;
  rq.mem1[11] = (m.queue.ram.get_c<11>().data & rtlc::mask128(65)) << 13;
  rq.reg_queue_valids_12 = (m.queue.valids >> 12) & 1ull;
  rq.reg_queue_uops_12_br_mask = m.queue.ram.get_c<12>().uop.br_mask;
  rq.reg_queue_uops_12_dst_rtype = m.queue.ram.get_c<12>().uop.dst_rtype;
  rq.reg_queue_uops_12_is_amo = m.queue.ram.get_c<12>().uop.is_amo;
  rq.reg_queue_uops_12_pdst = m.queue.ram.get_c<12>().uop.pdst;
  rq.reg_queue_uops_12_rob_idx = m.queue.ram.get_c<12>().uop.rob_idx;
  rq.reg_queue_uops_12_stq_idx = m.queue.ram.get_c<12>().uop.stq_idx;
  rq.reg_queue_uops_12_uopc = m.queue.ram.get_c<12>().uop.uopc;
  rq.reg_queue_uops_12_uses_stq = m.queue.ram.get_c<12>().uop.uses_stq;
  rq.mem1[12] = (m.queue.ram.get_c<12>().data & rtlc::mask128(65)) << 13;
  rq.reg_queue_valids_13 = (m.queue.valids >> 13) & 1ull;
  rq.reg_queue_uops_13_br_mask = m.queue.ram.get_c<13>().uop.br_mask;
  rq.reg_queue_uops_13_dst_rtype = m.queue.ram.get_c<13>().uop.dst_rtype;
  rq.reg_queue_uops_13_is_amo = m.queue.ram.get_c<13>().uop.is_amo;
  rq.reg_queue_uops_13_pdst = m.queue.ram.get_c<13>().uop.pdst;
  rq.reg_queue_uops_13_rob_idx = m.queue.ram.get_c<13>().uop.rob_idx;
  rq.reg_queue_uops_13_stq_idx = m.queue.ram.get_c<13>().uop.stq_idx;
  rq.reg_queue_uops_13_uopc = m.queue.ram.get_c<13>().uop.uopc;
  rq.reg_queue_uops_13_uses_stq = m.queue.ram.get_c<13>().uop.uses_stq;
  rq.mem1[13] = (m.queue.ram.get_c<13>().data & rtlc::mask128(65)) << 13;
  rq.mem1_rd0 = rq.mem1[m.queue.deq_ptr];
}

static inline void formal_check_state_slice(const FPUExeUnit::Q& m, const Rtl_FPUExeUnit::State& rq, int s) {
  if (s == 0) {
    FORMAL_ASSERT(rq.reg_FPUUnit_r_valids_0 == ((m.r_valids >> 0) & 1u));
    if ((m.r_valids >> 0) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_0_br_mask == (rtlc::u64)m.r_uops.v[0].br_mask);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_0_dst_rtype == (rtlc::u64)m.r_uops.v[0].dst_rtype);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_0_fp_val == (rtlc::u64)m.r_uops.v[0].fp_val);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_0_fu_code == (rtlc::u64)m.r_uops.v[0].fu_code);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_0_is_amo == (rtlc::u64)m.r_uops.v[0].is_amo);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_0_pdst == (rtlc::u64)m.r_uops.v[0].pdst);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_0_rob_idx == (rtlc::u64)m.r_uops.v[0].rob_idx);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_0_stq_idx == (rtlc::u64)m.r_uops.v[0].stq_idx);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_0_uopc == (rtlc::u64)m.r_uops.v[0].uopc);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_0_uses_ldq == (rtlc::u64)m.r_uops.v[0].uses_ldq);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_0_uses_stq == (rtlc::u64)m.r_uops.v[0].uses_stq);
    }
    FORMAL_ASSERT(rq.reg_FPUUnit_r_valids_1 == ((m.r_valids >> 1) & 1u));
    if ((m.r_valids >> 1) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_1_br_mask == (rtlc::u64)m.r_uops.v[1].br_mask);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_1_dst_rtype == (rtlc::u64)m.r_uops.v[1].dst_rtype);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_1_fp_val == (rtlc::u64)m.r_uops.v[1].fp_val);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_1_fu_code == (rtlc::u64)m.r_uops.v[1].fu_code);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_1_is_amo == (rtlc::u64)m.r_uops.v[1].is_amo);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_1_pdst == (rtlc::u64)m.r_uops.v[1].pdst);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_1_rob_idx == (rtlc::u64)m.r_uops.v[1].rob_idx);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_1_stq_idx == (rtlc::u64)m.r_uops.v[1].stq_idx);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_1_uopc == (rtlc::u64)m.r_uops.v[1].uopc);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_1_uses_ldq == (rtlc::u64)m.r_uops.v[1].uses_ldq);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_1_uses_stq == (rtlc::u64)m.r_uops.v[1].uses_stq);
    }
    FORMAL_ASSERT(rq.reg_FPUUnit_r_valids_2 == ((m.r_valids >> 2) & 1u));
    if ((m.r_valids >> 2) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_2_br_mask == (rtlc::u64)m.r_uops.v[2].br_mask);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_2_dst_rtype == (rtlc::u64)m.r_uops.v[2].dst_rtype);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_2_fp_val == (rtlc::u64)m.r_uops.v[2].fp_val);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_2_fu_code == (rtlc::u64)m.r_uops.v[2].fu_code);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_2_is_amo == (rtlc::u64)m.r_uops.v[2].is_amo);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_2_pdst == (rtlc::u64)m.r_uops.v[2].pdst);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_2_rob_idx == (rtlc::u64)m.r_uops.v[2].rob_idx);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_2_stq_idx == (rtlc::u64)m.r_uops.v[2].stq_idx);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_2_uopc == (rtlc::u64)m.r_uops.v[2].uopc);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_2_uses_ldq == (rtlc::u64)m.r_uops.v[2].uses_ldq);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_2_uses_stq == (rtlc::u64)m.r_uops.v[2].uses_stq);
    }
    FORMAL_ASSERT(rq.reg_FPUUnit_r_valids_3 == ((m.r_valids >> 3) & 1u));
    if ((m.r_valids >> 3) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_3_br_mask == (rtlc::u64)m.r_uops.v[3].br_mask);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_3_dst_rtype == (rtlc::u64)m.r_uops.v[3].dst_rtype);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_3_fp_val == (rtlc::u64)m.r_uops.v[3].fp_val);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_3_fu_code == (rtlc::u64)m.r_uops.v[3].fu_code);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_3_is_amo == (rtlc::u64)m.r_uops.v[3].is_amo);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_3_pdst == (rtlc::u64)m.r_uops.v[3].pdst);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_3_rob_idx == (rtlc::u64)m.r_uops.v[3].rob_idx);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_3_stq_idx == (rtlc::u64)m.r_uops.v[3].stq_idx);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_3_uopc == (rtlc::u64)m.r_uops.v[3].uopc);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_3_uses_ldq == (rtlc::u64)m.r_uops.v[3].uses_ldq);
      FORMAL_ASSERT(rq.reg_FPUUnit_r_uops_3_uses_stq == (rtlc::u64)m.r_uops.v[3].uses_stq);
    }
  } else if (s == 1) {
    FORMAL_ASSERT(rq.reg_FPUUnit_fpu_dfma_v == (m.dfma.valid & 0xfu));
    FORMAL_ASSERT(rq.reg_FPUUnit_fpu_sfma_v == (m.sfma.valid & 0xfu));
    FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpiu_v == (m.fp_to_int.valid & 0xfu));
    FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpmu_v == (m.fp_to_fp.valid & 0xfu));
    if ((m.dfma.valid >> 0) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_dfma_d0 == (m.dfma.bits.v[0].data & rtlc::mask128(65)));
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_dfma_e0 == (rtlc::u64)(m.dfma.bits.v[0].flags & 0x1fu));
    }
    if ((m.sfma.valid >> 0) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_sfma_d0 == ((rtlc::u64)m.sfma.bits.v[0].data & 0x1ffffffffull));
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_sfma_e0 == (rtlc::u64)(m.sfma.bits.v[0].flags & 0x1fu));
    }
    if ((m.fp_to_int.valid >> 0) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpiu_d0 == (rtlc::u64)m.fp_to_int.bits.v[0].data);
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpiu_e0 == (rtlc::u64)(m.fp_to_int.bits.v[0].flags & 0x1fu));
    }
    if ((m.fp_to_fp.valid >> 0) & 1u) {
      FORMAL_ASSERT(((rq.reg_FPUUnit_fpu_fpmu_double_pipe >> 0) & 1u) == ((m.fpmu_double >> 0) & 1u));
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpmu_d0 == (m.fp_to_fp.bits.v[0].data & rtlc::mask128(65)));
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpmu_e0 == (rtlc::u64)(m.fp_to_fp.bits.v[0].flags & 0x1fu));
    }
    if ((m.dfma.valid >> 1) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_dfma_d1 == (m.dfma.bits.v[1].data & rtlc::mask128(65)));
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_dfma_e1 == (rtlc::u64)(m.dfma.bits.v[1].flags & 0x1fu));
    }
    if ((m.sfma.valid >> 1) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_sfma_d1 == ((rtlc::u64)m.sfma.bits.v[1].data & 0x1ffffffffull));
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_sfma_e1 == (rtlc::u64)(m.sfma.bits.v[1].flags & 0x1fu));
    }
    if ((m.fp_to_int.valid >> 1) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpiu_d1 == (rtlc::u64)m.fp_to_int.bits.v[1].data);
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpiu_e1 == (rtlc::u64)(m.fp_to_int.bits.v[1].flags & 0x1fu));
    }
    if ((m.fp_to_fp.valid >> 1) & 1u) {
      FORMAL_ASSERT(((rq.reg_FPUUnit_fpu_fpmu_double_pipe >> 1) & 1u) == ((m.fpmu_double >> 1) & 1u));
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpmu_d1 == (m.fp_to_fp.bits.v[1].data & rtlc::mask128(65)));
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpmu_e1 == (rtlc::u64)(m.fp_to_fp.bits.v[1].flags & 0x1fu));
    }
    if ((m.dfma.valid >> 2) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_dfma_d2 == (m.dfma.bits.v[2].data & rtlc::mask128(65)));
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_dfma_e2 == (rtlc::u64)(m.dfma.bits.v[2].flags & 0x1fu));
    }
    if ((m.sfma.valid >> 2) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_sfma_d2 == ((rtlc::u64)m.sfma.bits.v[2].data & 0x1ffffffffull));
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_sfma_e2 == (rtlc::u64)(m.sfma.bits.v[2].flags & 0x1fu));
    }
    if ((m.fp_to_int.valid >> 2) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpiu_d2 == (rtlc::u64)m.fp_to_int.bits.v[2].data);
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpiu_e2 == (rtlc::u64)(m.fp_to_int.bits.v[2].flags & 0x1fu));
    }
    if ((m.fp_to_fp.valid >> 2) & 1u) {
      FORMAL_ASSERT(((rq.reg_FPUUnit_fpu_fpmu_double_pipe >> 2) & 1u) == ((m.fpmu_double >> 2) & 1u));
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpmu_d2 == (m.fp_to_fp.bits.v[2].data & rtlc::mask128(65)));
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpmu_e2 == (rtlc::u64)(m.fp_to_fp.bits.v[2].flags & 0x1fu));
    }
    if ((m.dfma.valid >> 3) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_dfma_d3 == (m.dfma.bits.v[3].data & rtlc::mask128(65)));
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_dfma_e3 == (rtlc::u64)(m.dfma.bits.v[3].flags & 0x1fu));
    }
    if ((m.sfma.valid >> 3) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_sfma_d3 == ((rtlc::u64)m.sfma.bits.v[3].data & 0x1ffffffffull));
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_sfma_e3 == (rtlc::u64)(m.sfma.bits.v[3].flags & 0x1fu));
    }
    if ((m.fp_to_int.valid >> 3) & 1u) {
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpiu_d3 == (rtlc::u64)m.fp_to_int.bits.v[3].data);
      FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpiu_e3 == (rtlc::u64)(m.fp_to_int.bits.v[3].flags & 0x1fu));
    }
    FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpmu_double_out == (m.fpmu_double_out ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpmu_d3 == (m.fp_to_fp.bits.v[3].data & rtlc::mask128(65)));
    FORMAL_ASSERT(rq.reg_FPUUnit_fpu_fpmu_e3 == (rtlc::u64)(m.fp_to_fp.bits.v[3].flags & 0x1fu));
  } else if (s == 2) {
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_divsqrt_cycles == m.divsqrt_cycles);
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_divsqrt_val == (m.divsqrt_cycles != 0u ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_buffer_val == (m.r_buffer_val ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_out_val == (m.r_out_val ? 1ull : 0ull));
    FORMAL_ASSERT(!(m.r_out_val && m.divsqrt_cycles != 0u));
    if (m.r_buffer_val) {
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_buffer_fin_div == (m.r_buffer_fin.div ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_buffer_fin_sqrt == (m.r_buffer_fin.sqrt ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_buffer_fin_in1 == (m.r_buffer_fin.in1 & rtlc::mask128(65)));
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_buffer_fin_in2 == (m.r_buffer_fin.in2 & rtlc::mask128(65)));
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_buffer_fin_rm == (m.r_buffer_fin.rm & 7ull));
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_buffer_fin_typeTagIn == (m.r_buffer_fin.single ? 0ull : 1ull));
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_buffer_req_uop_br_mask == (rtlc::u64)m.r_buffer_uop.br_mask);
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_buffer_req_uop_dst_rtype == (rtlc::u64)m.r_buffer_uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_buffer_req_uop_fp_val == (rtlc::u64)m.r_buffer_uop.fp_val);
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_buffer_req_uop_is_amo == (rtlc::u64)m.r_buffer_uop.is_amo);
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_buffer_req_uop_pdst == (rtlc::u64)m.r_buffer_uop.pdst);
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_buffer_req_uop_rob_idx == (rtlc::u64)m.r_buffer_uop.rob_idx);
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_buffer_req_uop_uses_ldq == (rtlc::u64)m.r_buffer_uop.uses_ldq);
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_buffer_req_uop_uses_stq == (rtlc::u64)m.r_buffer_uop.uses_stq);
    }
    if (m.divsqrt_cycles != 0u) {
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_divsqrt_is_sqrt == (m.divsqrt_last_sqrt ? 1ull : 0ull));
      FORMAL_ASSERT(FPUExeUnit::sanitizeNaN(rq.reg_FDivSqrtUnit_divsqrt_res_data) == (m.divsqrt_result.data & rtlc::mask128(65)));
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_divsqrt_res_exc == (m.divsqrt_result.flags & 0x1full));
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_divsqrt_killed == (m.r_divsqrt_killed ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_divsqrt_fin_rm == (m.r_divsqrt_rm & 7ull));
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_divsqrt_fin_typeTagIn == (m.r_divsqrt_single ? 0ull : 1ull));
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_divsqrt_uop_br_mask == (rtlc::u64)m.r_divsqrt_uop.br_mask);
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_divsqrt_uop_dst_rtype == (rtlc::u64)m.r_divsqrt_uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_divsqrt_uop_fp_val == (rtlc::u64)m.r_divsqrt_uop.fp_val);
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_divsqrt_uop_is_amo == (rtlc::u64)m.r_divsqrt_uop.is_amo);
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_divsqrt_uop_pdst == (rtlc::u64)m.r_divsqrt_uop.pdst);
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_divsqrt_uop_rob_idx == (rtlc::u64)m.r_divsqrt_uop.rob_idx);
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_divsqrt_uop_uses_ldq == (rtlc::u64)m.r_divsqrt_uop.uses_ldq);
      FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_divsqrt_uop_uses_stq == (rtlc::u64)m.r_divsqrt_uop.uses_stq);
    }
    // r_out_double & r_divsqrt_single/rm are ALWAYS checked when r_out_val OR unconditionally because divResult() runs even when !r_out_val!
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_divsqrt_fin_rm == (m.r_divsqrt_rm & 7ull));
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_divsqrt_fin_typeTagIn == (m.r_divsqrt_single ? 0ull : 1ull));
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_out_flags_double == (m.r_out_double.flags & 0x1full));
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_out_wdata_double == (m.r_out_double.data & rtlc::mask128(65)));
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_out_uop_br_mask == (rtlc::u64)m.r_out_uop.br_mask);
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_out_uop_dst_rtype == (rtlc::u64)m.r_out_uop.dst_rtype);
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_out_uop_fp_val == (rtlc::u64)m.r_out_uop.fp_val);
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_out_uop_is_amo == (rtlc::u64)m.r_out_uop.is_amo);
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_out_uop_pdst == (rtlc::u64)m.r_out_uop.pdst);
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_out_uop_rob_idx == (rtlc::u64)m.r_out_uop.rob_idx);
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_out_uop_uses_ldq == (rtlc::u64)m.r_out_uop.uses_ldq);
    FORMAL_ASSERT(rq.reg_FDivSqrtUnit_r_out_uop_uses_stq == (rtlc::u64)m.r_out_uop.uses_stq);
  } else if (s == 3) {
    FORMAL_ASSERT(rq.reg_fp_sdq_enq_ptr_value == m.fp_sdq.enq_ptr && m.fp_sdq.enq_ptr < 3u);
    FORMAL_ASSERT(rq.reg_fp_sdq_deq_ptr_value == m.fp_sdq.deq_ptr && m.fp_sdq.deq_ptr < 3u);
    FORMAL_ASSERT(rq.reg_fp_sdq_maybe_full == (m.fp_sdq.maybe_full ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_fp_sdq_valids_0 == ((m.fp_sdq.valids >> 0) & 1u));
    if (!fpu_in_queue(0u, m.fp_sdq.enq_ptr, m.fp_sdq.deq_ptr, m.fp_sdq.maybe_full)) FORMAL_ASSERT(((m.fp_sdq.valids >> 0) & 1u) == 0u);
    if ((m.fp_sdq.valids >> 0) & 1u) {
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_0_br_mask == (rtlc::u64)m.fp_sdq.ram.get_c<0>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_0_dst_rtype == (rtlc::u64)m.fp_sdq.ram.get_c<0>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_0_is_amo == (rtlc::u64)m.fp_sdq.ram.get_c<0>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_0_pdst == (rtlc::u64)m.fp_sdq.ram.get_c<0>().uop.pdst);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_0_rob_idx == (rtlc::u64)m.fp_sdq.ram.get_c<0>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_0_stq_idx == (rtlc::u64)m.fp_sdq.ram.get_c<0>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_0_uopc == (rtlc::u64)m.fp_sdq.ram.get_c<0>().uop.uopc);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_0_uses_stq == (rtlc::u64)m.fp_sdq.ram.get_c<0>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem0[0] >> 13) & rtlc::mask128(65)) == (m.fp_sdq.ram.get_c<0>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem0[0] >> 12) & 1u) == 0u);
    }
    FORMAL_ASSERT(rq.reg_fp_sdq_valids_1 == ((m.fp_sdq.valids >> 1) & 1u));
    if (!fpu_in_queue(1u, m.fp_sdq.enq_ptr, m.fp_sdq.deq_ptr, m.fp_sdq.maybe_full)) FORMAL_ASSERT(((m.fp_sdq.valids >> 1) & 1u) == 0u);
    if ((m.fp_sdq.valids >> 1) & 1u) {
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_1_br_mask == (rtlc::u64)m.fp_sdq.ram.get_c<1>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_1_dst_rtype == (rtlc::u64)m.fp_sdq.ram.get_c<1>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_1_is_amo == (rtlc::u64)m.fp_sdq.ram.get_c<1>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_1_pdst == (rtlc::u64)m.fp_sdq.ram.get_c<1>().uop.pdst);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_1_rob_idx == (rtlc::u64)m.fp_sdq.ram.get_c<1>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_1_stq_idx == (rtlc::u64)m.fp_sdq.ram.get_c<1>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_1_uopc == (rtlc::u64)m.fp_sdq.ram.get_c<1>().uop.uopc);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_1_uses_stq == (rtlc::u64)m.fp_sdq.ram.get_c<1>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem0[1] >> 13) & rtlc::mask128(65)) == (m.fp_sdq.ram.get_c<1>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem0[1] >> 12) & 1u) == 0u);
    }
    FORMAL_ASSERT(rq.reg_fp_sdq_valids_2 == ((m.fp_sdq.valids >> 2) & 1u));
    if (!fpu_in_queue(2u, m.fp_sdq.enq_ptr, m.fp_sdq.deq_ptr, m.fp_sdq.maybe_full)) FORMAL_ASSERT(((m.fp_sdq.valids >> 2) & 1u) == 0u);
    if ((m.fp_sdq.valids >> 2) & 1u) {
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_2_br_mask == (rtlc::u64)m.fp_sdq.ram.get_c<2>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_2_dst_rtype == (rtlc::u64)m.fp_sdq.ram.get_c<2>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_2_is_amo == (rtlc::u64)m.fp_sdq.ram.get_c<2>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_2_pdst == (rtlc::u64)m.fp_sdq.ram.get_c<2>().uop.pdst);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_2_rob_idx == (rtlc::u64)m.fp_sdq.ram.get_c<2>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_2_stq_idx == (rtlc::u64)m.fp_sdq.ram.get_c<2>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_2_uopc == (rtlc::u64)m.fp_sdq.ram.get_c<2>().uop.uopc);
      FORMAL_ASSERT(rq.reg_fp_sdq_uops_2_uses_stq == (rtlc::u64)m.fp_sdq.ram.get_c<2>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem0[2] >> 13) & rtlc::mask128(65)) == (m.fp_sdq.ram.get_c<2>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem0[2] >> 12) & 1u) == 0u);
    }
    if ((m.fp_sdq.valids >> m.fp_sdq.deq_ptr) & 1u) {
      FORMAL_ASSERT(((rq.mem0_rd0 >> 13) & rtlc::mask128(65)) == (m.fp_sdq.ram.get(m.fp_sdq.deq_ptr).data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem0_rd0 >> 12) & 1u) == 0u);
    }
  } else if (s == 4) {
    FORMAL_ASSERT(rq.reg_queue_enq_ptr_value == m.queue.enq_ptr && m.queue.enq_ptr < 14u);
    FORMAL_ASSERT(rq.reg_queue_deq_ptr_value == m.queue.deq_ptr && m.queue.deq_ptr < 14u);
    FORMAL_ASSERT(rq.reg_queue_maybe_full == (m.queue.maybe_full ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_queue_valids_0 == ((m.queue.valids >> 0) & 1u));
    if (!fpu_in_queue(0u, m.queue.enq_ptr, m.queue.deq_ptr, m.queue.maybe_full)) FORMAL_ASSERT(((m.queue.valids >> 0) & 1u) == 0u);
    if ((m.queue.valids >> 0) & 1u) {
      FORMAL_ASSERT(rq.reg_queue_uops_0_br_mask == (rtlc::u64)m.queue.ram.get_c<0>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_queue_uops_0_dst_rtype == (rtlc::u64)m.queue.ram.get_c<0>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_queue_uops_0_is_amo == (rtlc::u64)m.queue.ram.get_c<0>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_queue_uops_0_pdst == (rtlc::u64)m.queue.ram.get_c<0>().uop.pdst);
      FORMAL_ASSERT(rq.reg_queue_uops_0_rob_idx == (rtlc::u64)m.queue.ram.get_c<0>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_0_stq_idx == (rtlc::u64)m.queue.ram.get_c<0>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_0_uopc == (rtlc::u64)m.queue.ram.get_c<0>().uop.uopc);
      FORMAL_ASSERT(rq.reg_queue_uops_0_uses_stq == (rtlc::u64)m.queue.ram.get_c<0>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem1[0] >> 13) & rtlc::mask128(65)) == (m.queue.ram.get_c<0>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem1[0] >> 12) & 1u) == 0u);
    }
    FORMAL_ASSERT(rq.reg_queue_valids_1 == ((m.queue.valids >> 1) & 1u));
    if (!fpu_in_queue(1u, m.queue.enq_ptr, m.queue.deq_ptr, m.queue.maybe_full)) FORMAL_ASSERT(((m.queue.valids >> 1) & 1u) == 0u);
    if ((m.queue.valids >> 1) & 1u) {
      FORMAL_ASSERT(rq.reg_queue_uops_1_br_mask == (rtlc::u64)m.queue.ram.get_c<1>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_queue_uops_1_dst_rtype == (rtlc::u64)m.queue.ram.get_c<1>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_queue_uops_1_is_amo == (rtlc::u64)m.queue.ram.get_c<1>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_queue_uops_1_pdst == (rtlc::u64)m.queue.ram.get_c<1>().uop.pdst);
      FORMAL_ASSERT(rq.reg_queue_uops_1_rob_idx == (rtlc::u64)m.queue.ram.get_c<1>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_1_stq_idx == (rtlc::u64)m.queue.ram.get_c<1>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_1_uopc == (rtlc::u64)m.queue.ram.get_c<1>().uop.uopc);
      FORMAL_ASSERT(rq.reg_queue_uops_1_uses_stq == (rtlc::u64)m.queue.ram.get_c<1>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem1[1] >> 13) & rtlc::mask128(65)) == (m.queue.ram.get_c<1>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem1[1] >> 12) & 1u) == 0u);
    }
    FORMAL_ASSERT(rq.reg_queue_valids_2 == ((m.queue.valids >> 2) & 1u));
    if (!fpu_in_queue(2u, m.queue.enq_ptr, m.queue.deq_ptr, m.queue.maybe_full)) FORMAL_ASSERT(((m.queue.valids >> 2) & 1u) == 0u);
    if ((m.queue.valids >> 2) & 1u) {
      FORMAL_ASSERT(rq.reg_queue_uops_2_br_mask == (rtlc::u64)m.queue.ram.get_c<2>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_queue_uops_2_dst_rtype == (rtlc::u64)m.queue.ram.get_c<2>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_queue_uops_2_is_amo == (rtlc::u64)m.queue.ram.get_c<2>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_queue_uops_2_pdst == (rtlc::u64)m.queue.ram.get_c<2>().uop.pdst);
      FORMAL_ASSERT(rq.reg_queue_uops_2_rob_idx == (rtlc::u64)m.queue.ram.get_c<2>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_2_stq_idx == (rtlc::u64)m.queue.ram.get_c<2>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_2_uopc == (rtlc::u64)m.queue.ram.get_c<2>().uop.uopc);
      FORMAL_ASSERT(rq.reg_queue_uops_2_uses_stq == (rtlc::u64)m.queue.ram.get_c<2>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem1[2] >> 13) & rtlc::mask128(65)) == (m.queue.ram.get_c<2>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem1[2] >> 12) & 1u) == 0u);
    }
    FORMAL_ASSERT(rq.reg_queue_valids_3 == ((m.queue.valids >> 3) & 1u));
    if (!fpu_in_queue(3u, m.queue.enq_ptr, m.queue.deq_ptr, m.queue.maybe_full)) FORMAL_ASSERT(((m.queue.valids >> 3) & 1u) == 0u);
    if ((m.queue.valids >> 3) & 1u) {
      FORMAL_ASSERT(rq.reg_queue_uops_3_br_mask == (rtlc::u64)m.queue.ram.get_c<3>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_queue_uops_3_dst_rtype == (rtlc::u64)m.queue.ram.get_c<3>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_queue_uops_3_is_amo == (rtlc::u64)m.queue.ram.get_c<3>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_queue_uops_3_pdst == (rtlc::u64)m.queue.ram.get_c<3>().uop.pdst);
      FORMAL_ASSERT(rq.reg_queue_uops_3_rob_idx == (rtlc::u64)m.queue.ram.get_c<3>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_3_stq_idx == (rtlc::u64)m.queue.ram.get_c<3>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_3_uopc == (rtlc::u64)m.queue.ram.get_c<3>().uop.uopc);
      FORMAL_ASSERT(rq.reg_queue_uops_3_uses_stq == (rtlc::u64)m.queue.ram.get_c<3>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem1[3] >> 13) & rtlc::mask128(65)) == (m.queue.ram.get_c<3>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem1[3] >> 12) & 1u) == 0u);
    }
    FORMAL_ASSERT(rq.reg_queue_valids_4 == ((m.queue.valids >> 4) & 1u));
    if (!fpu_in_queue(4u, m.queue.enq_ptr, m.queue.deq_ptr, m.queue.maybe_full)) FORMAL_ASSERT(((m.queue.valids >> 4) & 1u) == 0u);
    if ((m.queue.valids >> 4) & 1u) {
      FORMAL_ASSERT(rq.reg_queue_uops_4_br_mask == (rtlc::u64)m.queue.ram.get_c<4>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_queue_uops_4_dst_rtype == (rtlc::u64)m.queue.ram.get_c<4>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_queue_uops_4_is_amo == (rtlc::u64)m.queue.ram.get_c<4>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_queue_uops_4_pdst == (rtlc::u64)m.queue.ram.get_c<4>().uop.pdst);
      FORMAL_ASSERT(rq.reg_queue_uops_4_rob_idx == (rtlc::u64)m.queue.ram.get_c<4>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_4_stq_idx == (rtlc::u64)m.queue.ram.get_c<4>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_4_uopc == (rtlc::u64)m.queue.ram.get_c<4>().uop.uopc);
      FORMAL_ASSERT(rq.reg_queue_uops_4_uses_stq == (rtlc::u64)m.queue.ram.get_c<4>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem1[4] >> 13) & rtlc::mask128(65)) == (m.queue.ram.get_c<4>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem1[4] >> 12) & 1u) == 0u);
    }
    FORMAL_ASSERT(rq.reg_queue_valids_5 == ((m.queue.valids >> 5) & 1u));
    if (!fpu_in_queue(5u, m.queue.enq_ptr, m.queue.deq_ptr, m.queue.maybe_full)) FORMAL_ASSERT(((m.queue.valids >> 5) & 1u) == 0u);
    if ((m.queue.valids >> 5) & 1u) {
      FORMAL_ASSERT(rq.reg_queue_uops_5_br_mask == (rtlc::u64)m.queue.ram.get_c<5>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_queue_uops_5_dst_rtype == (rtlc::u64)m.queue.ram.get_c<5>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_queue_uops_5_is_amo == (rtlc::u64)m.queue.ram.get_c<5>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_queue_uops_5_pdst == (rtlc::u64)m.queue.ram.get_c<5>().uop.pdst);
      FORMAL_ASSERT(rq.reg_queue_uops_5_rob_idx == (rtlc::u64)m.queue.ram.get_c<5>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_5_stq_idx == (rtlc::u64)m.queue.ram.get_c<5>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_5_uopc == (rtlc::u64)m.queue.ram.get_c<5>().uop.uopc);
      FORMAL_ASSERT(rq.reg_queue_uops_5_uses_stq == (rtlc::u64)m.queue.ram.get_c<5>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem1[5] >> 13) & rtlc::mask128(65)) == (m.queue.ram.get_c<5>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem1[5] >> 12) & 1u) == 0u);
    }
    FORMAL_ASSERT(rq.reg_queue_valids_6 == ((m.queue.valids >> 6) & 1u));
    if (!fpu_in_queue(6u, m.queue.enq_ptr, m.queue.deq_ptr, m.queue.maybe_full)) FORMAL_ASSERT(((m.queue.valids >> 6) & 1u) == 0u);
    if ((m.queue.valids >> 6) & 1u) {
      FORMAL_ASSERT(rq.reg_queue_uops_6_br_mask == (rtlc::u64)m.queue.ram.get_c<6>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_queue_uops_6_dst_rtype == (rtlc::u64)m.queue.ram.get_c<6>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_queue_uops_6_is_amo == (rtlc::u64)m.queue.ram.get_c<6>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_queue_uops_6_pdst == (rtlc::u64)m.queue.ram.get_c<6>().uop.pdst);
      FORMAL_ASSERT(rq.reg_queue_uops_6_rob_idx == (rtlc::u64)m.queue.ram.get_c<6>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_6_stq_idx == (rtlc::u64)m.queue.ram.get_c<6>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_6_uopc == (rtlc::u64)m.queue.ram.get_c<6>().uop.uopc);
      FORMAL_ASSERT(rq.reg_queue_uops_6_uses_stq == (rtlc::u64)m.queue.ram.get_c<6>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem1[6] >> 13) & rtlc::mask128(65)) == (m.queue.ram.get_c<6>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem1[6] >> 12) & 1u) == 0u);
    }
    if ((m.queue.valids >> m.queue.deq_ptr) & 1u) {
      FORMAL_ASSERT(((rq.mem1_rd0 >> 13) & rtlc::mask128(65)) == (m.queue.ram.get(m.queue.deq_ptr).data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem1_rd0 >> 12) & 1u) == 0u);
    }
  } else if (s == 5) {
    FORMAL_ASSERT(rq.reg_queue_valids_7 == ((m.queue.valids >> 7) & 1u));
    if (!fpu_in_queue(7u, m.queue.enq_ptr, m.queue.deq_ptr, m.queue.maybe_full)) FORMAL_ASSERT(((m.queue.valids >> 7) & 1u) == 0u);
    if ((m.queue.valids >> 7) & 1u) {
      FORMAL_ASSERT(rq.reg_queue_uops_7_br_mask == (rtlc::u64)m.queue.ram.get_c<7>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_queue_uops_7_dst_rtype == (rtlc::u64)m.queue.ram.get_c<7>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_queue_uops_7_is_amo == (rtlc::u64)m.queue.ram.get_c<7>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_queue_uops_7_pdst == (rtlc::u64)m.queue.ram.get_c<7>().uop.pdst);
      FORMAL_ASSERT(rq.reg_queue_uops_7_rob_idx == (rtlc::u64)m.queue.ram.get_c<7>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_7_stq_idx == (rtlc::u64)m.queue.ram.get_c<7>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_7_uopc == (rtlc::u64)m.queue.ram.get_c<7>().uop.uopc);
      FORMAL_ASSERT(rq.reg_queue_uops_7_uses_stq == (rtlc::u64)m.queue.ram.get_c<7>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem1[7] >> 13) & rtlc::mask128(65)) == (m.queue.ram.get_c<7>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem1[7] >> 12) & 1u) == 0u);
    }
    FORMAL_ASSERT(rq.reg_queue_valids_8 == ((m.queue.valids >> 8) & 1u));
    if (!fpu_in_queue(8u, m.queue.enq_ptr, m.queue.deq_ptr, m.queue.maybe_full)) FORMAL_ASSERT(((m.queue.valids >> 8) & 1u) == 0u);
    if ((m.queue.valids >> 8) & 1u) {
      FORMAL_ASSERT(rq.reg_queue_uops_8_br_mask == (rtlc::u64)m.queue.ram.get_c<8>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_queue_uops_8_dst_rtype == (rtlc::u64)m.queue.ram.get_c<8>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_queue_uops_8_is_amo == (rtlc::u64)m.queue.ram.get_c<8>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_queue_uops_8_pdst == (rtlc::u64)m.queue.ram.get_c<8>().uop.pdst);
      FORMAL_ASSERT(rq.reg_queue_uops_8_rob_idx == (rtlc::u64)m.queue.ram.get_c<8>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_8_stq_idx == (rtlc::u64)m.queue.ram.get_c<8>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_8_uopc == (rtlc::u64)m.queue.ram.get_c<8>().uop.uopc);
      FORMAL_ASSERT(rq.reg_queue_uops_8_uses_stq == (rtlc::u64)m.queue.ram.get_c<8>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem1[8] >> 13) & rtlc::mask128(65)) == (m.queue.ram.get_c<8>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem1[8] >> 12) & 1u) == 0u);
    }
    FORMAL_ASSERT(rq.reg_queue_valids_9 == ((m.queue.valids >> 9) & 1u));
    if (!fpu_in_queue(9u, m.queue.enq_ptr, m.queue.deq_ptr, m.queue.maybe_full)) FORMAL_ASSERT(((m.queue.valids >> 9) & 1u) == 0u);
    if ((m.queue.valids >> 9) & 1u) {
      FORMAL_ASSERT(rq.reg_queue_uops_9_br_mask == (rtlc::u64)m.queue.ram.get_c<9>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_queue_uops_9_dst_rtype == (rtlc::u64)m.queue.ram.get_c<9>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_queue_uops_9_is_amo == (rtlc::u64)m.queue.ram.get_c<9>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_queue_uops_9_pdst == (rtlc::u64)m.queue.ram.get_c<9>().uop.pdst);
      FORMAL_ASSERT(rq.reg_queue_uops_9_rob_idx == (rtlc::u64)m.queue.ram.get_c<9>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_9_stq_idx == (rtlc::u64)m.queue.ram.get_c<9>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_9_uopc == (rtlc::u64)m.queue.ram.get_c<9>().uop.uopc);
      FORMAL_ASSERT(rq.reg_queue_uops_9_uses_stq == (rtlc::u64)m.queue.ram.get_c<9>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem1[9] >> 13) & rtlc::mask128(65)) == (m.queue.ram.get_c<9>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem1[9] >> 12) & 1u) == 0u);
    }
    FORMAL_ASSERT(rq.reg_queue_valids_10 == ((m.queue.valids >> 10) & 1u));
    if (!fpu_in_queue(10u, m.queue.enq_ptr, m.queue.deq_ptr, m.queue.maybe_full)) FORMAL_ASSERT(((m.queue.valids >> 10) & 1u) == 0u);
    if ((m.queue.valids >> 10) & 1u) {
      FORMAL_ASSERT(rq.reg_queue_uops_10_br_mask == (rtlc::u64)m.queue.ram.get_c<10>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_queue_uops_10_dst_rtype == (rtlc::u64)m.queue.ram.get_c<10>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_queue_uops_10_is_amo == (rtlc::u64)m.queue.ram.get_c<10>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_queue_uops_10_pdst == (rtlc::u64)m.queue.ram.get_c<10>().uop.pdst);
      FORMAL_ASSERT(rq.reg_queue_uops_10_rob_idx == (rtlc::u64)m.queue.ram.get_c<10>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_10_stq_idx == (rtlc::u64)m.queue.ram.get_c<10>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_10_uopc == (rtlc::u64)m.queue.ram.get_c<10>().uop.uopc);
      FORMAL_ASSERT(rq.reg_queue_uops_10_uses_stq == (rtlc::u64)m.queue.ram.get_c<10>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem1[10] >> 13) & rtlc::mask128(65)) == (m.queue.ram.get_c<10>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem1[10] >> 12) & 1u) == 0u);
    }
    FORMAL_ASSERT(rq.reg_queue_valids_11 == ((m.queue.valids >> 11) & 1u));
    if (!fpu_in_queue(11u, m.queue.enq_ptr, m.queue.deq_ptr, m.queue.maybe_full)) FORMAL_ASSERT(((m.queue.valids >> 11) & 1u) == 0u);
    if ((m.queue.valids >> 11) & 1u) {
      FORMAL_ASSERT(rq.reg_queue_uops_11_br_mask == (rtlc::u64)m.queue.ram.get_c<11>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_queue_uops_11_dst_rtype == (rtlc::u64)m.queue.ram.get_c<11>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_queue_uops_11_is_amo == (rtlc::u64)m.queue.ram.get_c<11>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_queue_uops_11_pdst == (rtlc::u64)m.queue.ram.get_c<11>().uop.pdst);
      FORMAL_ASSERT(rq.reg_queue_uops_11_rob_idx == (rtlc::u64)m.queue.ram.get_c<11>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_11_stq_idx == (rtlc::u64)m.queue.ram.get_c<11>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_11_uopc == (rtlc::u64)m.queue.ram.get_c<11>().uop.uopc);
      FORMAL_ASSERT(rq.reg_queue_uops_11_uses_stq == (rtlc::u64)m.queue.ram.get_c<11>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem1[11] >> 13) & rtlc::mask128(65)) == (m.queue.ram.get_c<11>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem1[11] >> 12) & 1u) == 0u);
    }
    FORMAL_ASSERT(rq.reg_queue_valids_12 == ((m.queue.valids >> 12) & 1u));
    if (!fpu_in_queue(12u, m.queue.enq_ptr, m.queue.deq_ptr, m.queue.maybe_full)) FORMAL_ASSERT(((m.queue.valids >> 12) & 1u) == 0u);
    if ((m.queue.valids >> 12) & 1u) {
      FORMAL_ASSERT(rq.reg_queue_uops_12_br_mask == (rtlc::u64)m.queue.ram.get_c<12>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_queue_uops_12_dst_rtype == (rtlc::u64)m.queue.ram.get_c<12>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_queue_uops_12_is_amo == (rtlc::u64)m.queue.ram.get_c<12>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_queue_uops_12_pdst == (rtlc::u64)m.queue.ram.get_c<12>().uop.pdst);
      FORMAL_ASSERT(rq.reg_queue_uops_12_rob_idx == (rtlc::u64)m.queue.ram.get_c<12>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_12_stq_idx == (rtlc::u64)m.queue.ram.get_c<12>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_12_uopc == (rtlc::u64)m.queue.ram.get_c<12>().uop.uopc);
      FORMAL_ASSERT(rq.reg_queue_uops_12_uses_stq == (rtlc::u64)m.queue.ram.get_c<12>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem1[12] >> 13) & rtlc::mask128(65)) == (m.queue.ram.get_c<12>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem1[12] >> 12) & 1u) == 0u);
    }
    FORMAL_ASSERT(rq.reg_queue_valids_13 == ((m.queue.valids >> 13) & 1u));
    if (!fpu_in_queue(13u, m.queue.enq_ptr, m.queue.deq_ptr, m.queue.maybe_full)) FORMAL_ASSERT(((m.queue.valids >> 13) & 1u) == 0u);
    if ((m.queue.valids >> 13) & 1u) {
      FORMAL_ASSERT(rq.reg_queue_uops_13_br_mask == (rtlc::u64)m.queue.ram.get_c<13>().uop.br_mask);
      FORMAL_ASSERT(rq.reg_queue_uops_13_dst_rtype == (rtlc::u64)m.queue.ram.get_c<13>().uop.dst_rtype);
      FORMAL_ASSERT(rq.reg_queue_uops_13_is_amo == (rtlc::u64)m.queue.ram.get_c<13>().uop.is_amo);
      FORMAL_ASSERT(rq.reg_queue_uops_13_pdst == (rtlc::u64)m.queue.ram.get_c<13>().uop.pdst);
      FORMAL_ASSERT(rq.reg_queue_uops_13_rob_idx == (rtlc::u64)m.queue.ram.get_c<13>().uop.rob_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_13_stq_idx == (rtlc::u64)m.queue.ram.get_c<13>().uop.stq_idx);
      FORMAL_ASSERT(rq.reg_queue_uops_13_uopc == (rtlc::u64)m.queue.ram.get_c<13>().uop.uopc);
      FORMAL_ASSERT(rq.reg_queue_uops_13_uses_stq == (rtlc::u64)m.queue.ram.get_c<13>().uop.uses_stq);
      FORMAL_ASSERT(((rq.mem1[13] >> 13) & rtlc::mask128(65)) == (m.queue.ram.get_c<13>().data & rtlc::mask128(65)));
      FORMAL_ASSERT(((rq.mem1[13] >> 12) & 1u) == 0u);
    }
  }
}

static inline void formal_check_state_equiv(const FPUExeUnit::Q& m, const Rtl_FPUExeUnit::State& rq) {
  for (int s = 0; s < 6; ++s) formal_check_state_slice(m, rq, s);
}
