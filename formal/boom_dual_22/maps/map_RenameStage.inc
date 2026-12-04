// 1-Cycle Inductive SEC State Map for BOOM RenameStage (Int Rename, 542 RTL regs).
// Proves unbounded equivalence (for all t >= 0) between RenameStage.h and rtl_RenameStage.h.

static inline llmcpp::u128 rs_nondet_u80() {
  return ((llmcpp::u128)nondet_ullong()) | (((llmcpp::u128)(nondet_ushort())) << 64);
}

static inline boom::MicroOp rs_nondet_uop() {
  boom::MicroOp u{};
  u.bp_debug_if = nondet_uchar() & 0x1u;
  u.bp_xcpt_if = nondet_uchar() & 0x1u;
  u.br_mask = nondet_ushort() & 0xfffu;
  u.br_tag = nondet_uchar() & 0xfu;
  u.bypassable = nondet_uchar() & 0x1u;
  u.ctrl_fcn_dw = 0;
  u.ctrl_is_load = 0;
  u.ctrl_is_sta = 0;
  u.ctrl_is_std = 0;
  u.debug_fsrc = nondet_uchar() & 0x3u;
  u.debug_inst = nondet_uint();
  u.debug_pc = nondet_ullong() & 0xffffffffffull;
  u.dst_rtype = nondet_uchar() & 0x3u;
  u.edge_inst = nondet_uchar() & 0x1u;
  u.exc_cause = nondet_ullong();
  u.exception = nondet_uchar() & 0x1u;
  u.flush_on_commit = nondet_uchar() & 0x1u;
  u.fp_single = nondet_uchar() & 0x1u;
  u.fp_val = nondet_uchar() & 0x1u;
  u.frs3_en = nondet_uchar() & 0x1u;
  u.ftq_idx = nondet_uchar() & 0x1fu;
  u.fu_code = nondet_ushort() & 0x3ffu;
  u.imm_packed = nondet_uint() & 0xfffffu;
  u.inst = nondet_uint();
  u.iq_type = nondet_uchar() & 0x7u;
  u.is_amo = nondet_uchar() & 0x1u;
  u.is_br = nondet_uchar() & 0x1u;
  u.is_fence = nondet_uchar() & 0x1u;
  u.is_fencei = nondet_uchar() & 0x1u;
  u.is_jal = nondet_uchar() & 0x1u;
  u.is_jalr = nondet_uchar() & 0x1u;
  u.is_rvc = nondet_uchar() & 0x1u;
  u.is_sfb = nondet_uchar() & 0x1u;
  u.is_sys_pc2epc = nondet_uchar() & 0x1u;
  u.is_unique = nondet_uchar() & 0x1u;
  u.iw_p1_poisoned = 0;
  u.iw_p2_poisoned = 0;
  u.ldst = nondet_uchar() & 0x3fu;
  u.ldst_is_rs1 = 0;
  u.ldst_val = nondet_uchar() & 0x1u;
  u.lrs1 = nondet_uchar() & 0x3fu;
  u.lrs1_rtype = nondet_uchar() & 0x3u;
  u.lrs2 = nondet_uchar() & 0x3fu;
  u.lrs2_rtype = nondet_uchar() & 0x3u;
  u.lrs3 = nondet_uchar() & 0x3fu;
  u.mem_cmd = nondet_uchar() & 0x1fu;
  u.mem_signed = nondet_uchar() & 0x1u;
  u.mem_size = nondet_uchar() & 0x3u;
  u.pc_lob = nondet_uchar() & 0x3fu;
  u.prs1 = nondet_uchar() & 0x7fu;
  u.prs2 = nondet_uchar() & 0x7fu;
  u.stale_pdst = nondet_uchar() & 0x7fu;
  u.taken = nondet_uchar() & 0x1u;
  u.uopc = nondet_uchar() & 0x7fu;
  u.uses_ldq = nondet_uchar() & 0x1u;
  u.uses_stq = nondet_uchar() & 0x1u;
  u.xcpt_ae_if = nondet_uchar() & 0x1u;
  u.xcpt_ma_if = 0;
  u.xcpt_pf_if = nondet_uchar() & 0x1u;
  return u;
}

static inline void formal_nondet_state(RenameStage::Q& _mq_ref) {
  RenameStage::Q mq{};
  mq.r_valid = nondet_uchar() & 3u;
  mq.r_uop.v[0] = rs_nondet_uop();
  mq.r_uop.v[1] = rs_nondet_uop();
  mq.map_table.set_c<0>(0);
  for (unsigned l = 1; l < 32; ++l) mq.map_table.set(l, nondet_uchar() & 0x7fu);
  for (unsigned b = 0; b < 12; ++b) {
    RenameStage::Q::MapRow sn{}; sn.pdst[0] = 0;
    for (unsigned l = 1; l < 32; ++l) sn.pdst[l] = nondet_uchar() & 0x7fu;
    mq.br_snapshots.set(b, sn);
    mq.br_alloc_lists.set(b, rs_nondet_u80());
  }
  mq.free_list = rs_nondet_u80() & ~(llmcpp::u128{1});
  mq.alloc_valid = nondet_uchar() & 3u;
  mq.r_sel.v[0] = nondet_uchar() & 0x7fu;
  mq.r_sel.v[1] = nondet_uchar() & 0x7fu;
  mq.busy_table = rs_nondet_u80();
  _mq_ref = mq;
}

#define RS_FOR_31(M, B) \
  M(B,1)  M(B,2)  M(B,3)  M(B,4)  M(B,5)  M(B,6)  M(B,7)  M(B,8)  \
  M(B,9)  M(B,10) M(B,11) M(B,12) M(B,13) M(B,14) M(B,15) M(B,16) \
  M(B,17) M(B,18) M(B,19) M(B,20) M(B,21) M(B,22) M(B,23) M(B,24) \
  M(B,25) M(B,26) M(B,27) M(B,28) M(B,29) M(B,30) M(B,31)

#define RS_MAP_MT(U, L) rq.reg_maptable_map_table_##L = mq.map_table.get_c<L>();
#define RS_MAP_SN(B, L) rq.reg_maptable_br_snapshots_##B##_##L = mq.br_snapshots.get_c<B>().pdst[L];

static inline void formal_map_to_rtl(RenameStage::Q mq, Rtl_RenameStage::State& rq_ref) {
  Rtl_RenameStage::State rq{};
  rq.reg_r_valid = (mq.r_valid >> 0) & 1u;
  rq.reg_r_valid_1 = (mq.r_valid >> 1) & 1u;
  rq.reg_r_uop_bp_debug_if = mq.r_uop.v[0].bp_debug_if;
  rq.reg_r_uop_bp_xcpt_if = mq.r_uop.v[0].bp_xcpt_if;
  rq.reg_r_uop_br_mask = mq.r_uop.v[0].br_mask;
  rq.reg_r_uop_br_tag = mq.r_uop.v[0].br_tag;
  rq.reg_r_uop_bypassable = mq.r_uop.v[0].bypassable;
  rq.reg_r_uop_ctrl_fcn_dw = mq.r_uop.v[0].ctrl_fcn_dw;
  rq.reg_r_uop_ctrl_is_load = mq.r_uop.v[0].ctrl_is_load;
  rq.reg_r_uop_ctrl_is_sta = mq.r_uop.v[0].ctrl_is_sta;
  rq.reg_r_uop_ctrl_is_std = mq.r_uop.v[0].ctrl_is_std;
  rq.reg_r_uop_debug_fsrc = mq.r_uop.v[0].debug_fsrc;
  rq.reg_r_uop_debug_inst = mq.r_uop.v[0].debug_inst;
  rq.reg_r_uop_debug_pc = mq.r_uop.v[0].debug_pc;
  rq.reg_r_uop_dst_rtype = mq.r_uop.v[0].dst_rtype;
  rq.reg_r_uop_edge_inst = mq.r_uop.v[0].edge_inst;
  rq.reg_r_uop_exc_cause = mq.r_uop.v[0].exc_cause;
  rq.reg_r_uop_exception = mq.r_uop.v[0].exception;
  rq.reg_r_uop_flush_on_commit = mq.r_uop.v[0].flush_on_commit;
  rq.reg_r_uop_fp_single = mq.r_uop.v[0].fp_single;
  rq.reg_r_uop_fp_val = mq.r_uop.v[0].fp_val;
  rq.reg_r_uop_frs3_en = mq.r_uop.v[0].frs3_en;
  rq.reg_r_uop_ftq_idx = mq.r_uop.v[0].ftq_idx;
  rq.reg_r_uop_fu_code = mq.r_uop.v[0].fu_code;
  rq.reg_r_uop_imm_packed = mq.r_uop.v[0].imm_packed;
  rq.reg_r_uop_inst = mq.r_uop.v[0].inst;
  rq.reg_r_uop_iq_type = mq.r_uop.v[0].iq_type;
  rq.reg_r_uop_is_amo = mq.r_uop.v[0].is_amo;
  rq.reg_r_uop_is_br = mq.r_uop.v[0].is_br;
  rq.reg_r_uop_is_fence = mq.r_uop.v[0].is_fence;
  rq.reg_r_uop_is_fencei = mq.r_uop.v[0].is_fencei;
  rq.reg_r_uop_is_jal = mq.r_uop.v[0].is_jal;
  rq.reg_r_uop_is_jalr = mq.r_uop.v[0].is_jalr;
  rq.reg_r_uop_is_rvc = mq.r_uop.v[0].is_rvc;
  rq.reg_r_uop_is_sfb = mq.r_uop.v[0].is_sfb;
  rq.reg_r_uop_is_sys_pc2epc = mq.r_uop.v[0].is_sys_pc2epc;
  rq.reg_r_uop_is_unique = mq.r_uop.v[0].is_unique;
  rq.reg_r_uop_iw_p1_poisoned = mq.r_uop.v[0].iw_p1_poisoned;
  rq.reg_r_uop_iw_p2_poisoned = mq.r_uop.v[0].iw_p2_poisoned;
  rq.reg_r_uop_ldst = mq.r_uop.v[0].ldst;
  rq.reg_r_uop_ldst_is_rs1 = mq.r_uop.v[0].ldst_is_rs1;
  rq.reg_r_uop_ldst_val = mq.r_uop.v[0].ldst_val;
  rq.reg_r_uop_lrs1 = mq.r_uop.v[0].lrs1;
  rq.reg_r_uop_lrs1_rtype = mq.r_uop.v[0].lrs1_rtype;
  rq.reg_r_uop_lrs2 = mq.r_uop.v[0].lrs2;
  rq.reg_r_uop_lrs2_rtype = mq.r_uop.v[0].lrs2_rtype;
  rq.reg_r_uop_lrs3 = mq.r_uop.v[0].lrs3;
  rq.reg_r_uop_mem_cmd = mq.r_uop.v[0].mem_cmd;
  rq.reg_r_uop_mem_signed = mq.r_uop.v[0].mem_signed;
  rq.reg_r_uop_mem_size = mq.r_uop.v[0].mem_size;
  rq.reg_r_uop_pc_lob = mq.r_uop.v[0].pc_lob;
  rq.reg_r_uop_prs1 = mq.r_uop.v[0].prs1;
  rq.reg_r_uop_prs2 = mq.r_uop.v[0].prs2;
  rq.reg_r_uop_stale_pdst = mq.r_uop.v[0].stale_pdst;
  rq.reg_r_uop_taken = mq.r_uop.v[0].taken;
  rq.reg_r_uop_uopc = mq.r_uop.v[0].uopc;
  rq.reg_r_uop_uses_ldq = mq.r_uop.v[0].uses_ldq;
  rq.reg_r_uop_uses_stq = mq.r_uop.v[0].uses_stq;
  rq.reg_r_uop_xcpt_ae_if = mq.r_uop.v[0].xcpt_ae_if;
  rq.reg_r_uop_xcpt_ma_if = mq.r_uop.v[0].xcpt_ma_if;
  rq.reg_r_uop_xcpt_pf_if = mq.r_uop.v[0].xcpt_pf_if;
  rq.reg_r_uop_1_bp_debug_if = mq.r_uop.v[1].bp_debug_if;
  rq.reg_r_uop_1_bp_xcpt_if = mq.r_uop.v[1].bp_xcpt_if;
  rq.reg_r_uop_1_br_mask = mq.r_uop.v[1].br_mask;
  rq.reg_r_uop_1_br_tag = mq.r_uop.v[1].br_tag;
  rq.reg_r_uop_1_bypassable = mq.r_uop.v[1].bypassable;
  rq.reg_r_uop_1_ctrl_fcn_dw = mq.r_uop.v[1].ctrl_fcn_dw;
  rq.reg_r_uop_1_ctrl_is_load = mq.r_uop.v[1].ctrl_is_load;
  rq.reg_r_uop_1_ctrl_is_sta = mq.r_uop.v[1].ctrl_is_sta;
  rq.reg_r_uop_1_ctrl_is_std = mq.r_uop.v[1].ctrl_is_std;
  rq.reg_r_uop_1_debug_fsrc = mq.r_uop.v[1].debug_fsrc;
  rq.reg_r_uop_1_debug_inst = mq.r_uop.v[1].debug_inst;
  rq.reg_r_uop_1_debug_pc = mq.r_uop.v[1].debug_pc;
  rq.reg_r_uop_1_dst_rtype = mq.r_uop.v[1].dst_rtype;
  rq.reg_r_uop_1_edge_inst = mq.r_uop.v[1].edge_inst;
  rq.reg_r_uop_1_exc_cause = mq.r_uop.v[1].exc_cause;
  rq.reg_r_uop_1_exception = mq.r_uop.v[1].exception;
  rq.reg_r_uop_1_flush_on_commit = mq.r_uop.v[1].flush_on_commit;
  rq.reg_r_uop_1_fp_single = mq.r_uop.v[1].fp_single;
  rq.reg_r_uop_1_fp_val = mq.r_uop.v[1].fp_val;
  rq.reg_r_uop_1_frs3_en = mq.r_uop.v[1].frs3_en;
  rq.reg_r_uop_1_ftq_idx = mq.r_uop.v[1].ftq_idx;
  rq.reg_r_uop_1_fu_code = mq.r_uop.v[1].fu_code;
  rq.reg_r_uop_1_imm_packed = mq.r_uop.v[1].imm_packed;
  rq.reg_r_uop_1_inst = mq.r_uop.v[1].inst;
  rq.reg_r_uop_1_iq_type = mq.r_uop.v[1].iq_type;
  rq.reg_r_uop_1_is_amo = mq.r_uop.v[1].is_amo;
  rq.reg_r_uop_1_is_br = mq.r_uop.v[1].is_br;
  rq.reg_r_uop_1_is_fence = mq.r_uop.v[1].is_fence;
  rq.reg_r_uop_1_is_fencei = mq.r_uop.v[1].is_fencei;
  rq.reg_r_uop_1_is_jal = mq.r_uop.v[1].is_jal;
  rq.reg_r_uop_1_is_jalr = mq.r_uop.v[1].is_jalr;
  rq.reg_r_uop_1_is_rvc = mq.r_uop.v[1].is_rvc;
  rq.reg_r_uop_1_is_sfb = mq.r_uop.v[1].is_sfb;
  rq.reg_r_uop_1_is_sys_pc2epc = mq.r_uop.v[1].is_sys_pc2epc;
  rq.reg_r_uop_1_is_unique = mq.r_uop.v[1].is_unique;
  rq.reg_r_uop_1_iw_p1_poisoned = mq.r_uop.v[1].iw_p1_poisoned;
  rq.reg_r_uop_1_iw_p2_poisoned = mq.r_uop.v[1].iw_p2_poisoned;
  rq.reg_r_uop_1_ldst = mq.r_uop.v[1].ldst;
  rq.reg_r_uop_1_ldst_is_rs1 = mq.r_uop.v[1].ldst_is_rs1;
  rq.reg_r_uop_1_ldst_val = mq.r_uop.v[1].ldst_val;
  rq.reg_r_uop_1_lrs1 = mq.r_uop.v[1].lrs1;
  rq.reg_r_uop_1_lrs1_rtype = mq.r_uop.v[1].lrs1_rtype;
  rq.reg_r_uop_1_lrs2 = mq.r_uop.v[1].lrs2;
  rq.reg_r_uop_1_lrs2_rtype = mq.r_uop.v[1].lrs2_rtype;
  rq.reg_r_uop_1_lrs3 = mq.r_uop.v[1].lrs3;
  rq.reg_r_uop_1_mem_cmd = mq.r_uop.v[1].mem_cmd;
  rq.reg_r_uop_1_mem_signed = mq.r_uop.v[1].mem_signed;
  rq.reg_r_uop_1_mem_size = mq.r_uop.v[1].mem_size;
  rq.reg_r_uop_1_pc_lob = mq.r_uop.v[1].pc_lob;
  rq.reg_r_uop_1_prs1 = mq.r_uop.v[1].prs1;
  rq.reg_r_uop_1_prs2 = mq.r_uop.v[1].prs2;
  rq.reg_r_uop_1_stale_pdst = mq.r_uop.v[1].stale_pdst;
  rq.reg_r_uop_1_taken = mq.r_uop.v[1].taken;
  rq.reg_r_uop_1_uopc = mq.r_uop.v[1].uopc;
  rq.reg_r_uop_1_uses_ldq = mq.r_uop.v[1].uses_ldq;
  rq.reg_r_uop_1_uses_stq = mq.r_uop.v[1].uses_stq;
  rq.reg_r_uop_1_xcpt_ae_if = mq.r_uop.v[1].xcpt_ae_if;
  rq.reg_r_uop_1_xcpt_ma_if = mq.r_uop.v[1].xcpt_ma_if;
  rq.reg_r_uop_1_xcpt_pf_if = mq.r_uop.v[1].xcpt_pf_if;
  rq.reg_maptable_map_table_0 = 0;
  RS_FOR_31(RS_MAP_MT, 0)
  RS_FOR_31(RS_MAP_SN, 0)
  RS_FOR_31(RS_MAP_SN, 1)
  RS_FOR_31(RS_MAP_SN, 2)
  RS_FOR_31(RS_MAP_SN, 3)
  RS_FOR_31(RS_MAP_SN, 4)
  RS_FOR_31(RS_MAP_SN, 5)
  RS_FOR_31(RS_MAP_SN, 6)
  RS_FOR_31(RS_MAP_SN, 7)
  RS_FOR_31(RS_MAP_SN, 8)
  RS_FOR_31(RS_MAP_SN, 9)
  RS_FOR_31(RS_MAP_SN, 10)
  RS_FOR_31(RS_MAP_SN, 11)
  rq.reg_freelist_br_alloc_lists_0 = mq.br_alloc_lists.get_c<0>();
  rq.reg_freelist_br_alloc_lists_1 = mq.br_alloc_lists.get_c<1>();
  rq.reg_freelist_br_alloc_lists_2 = mq.br_alloc_lists.get_c<2>();
  rq.reg_freelist_br_alloc_lists_3 = mq.br_alloc_lists.get_c<3>();
  rq.reg_freelist_br_alloc_lists_4 = mq.br_alloc_lists.get_c<4>();
  rq.reg_freelist_br_alloc_lists_5 = mq.br_alloc_lists.get_c<5>();
  rq.reg_freelist_br_alloc_lists_6 = mq.br_alloc_lists.get_c<6>();
  rq.reg_freelist_br_alloc_lists_7 = mq.br_alloc_lists.get_c<7>();
  rq.reg_freelist_br_alloc_lists_8 = mq.br_alloc_lists.get_c<8>();
  rq.reg_freelist_br_alloc_lists_9 = mq.br_alloc_lists.get_c<9>();
  rq.reg_freelist_br_alloc_lists_10 = mq.br_alloc_lists.get_c<10>();
  rq.reg_freelist_br_alloc_lists_11 = mq.br_alloc_lists.get_c<11>();
  rq.reg_freelist_free_list = mq.free_list;
  rq.reg_freelist_r_valid = (mq.alloc_valid >> 0) & 1u;
  rq.reg_freelist_r_valid_1 = (mq.alloc_valid >> 1) & 1u;
  rq.reg_freelist_r_sel = mq.r_sel.v[0];
  rq.reg_freelist_r_sel_1 = mq.r_sel.v[1];
  rq.reg_busytable_busy_table = mq.busy_table;
  rq_ref = rq;
}

#define RS_CHK_MT(U, L) __ESBMC_assert(rq.reg_maptable_map_table_##L == mq.map_table.get_c<L>(), "RS.st.mt_" #L);
#define RS_CHK_SN(B, L) __ESBMC_assert(rq.reg_maptable_br_snapshots_##B##_##L == mq.br_snapshots.get_c<B>().pdst[L], "RS.st.sn_" #B "_" #L);

static constexpr int kFormalStateSlices = 16;

static inline void formal_check_state_slice(RenameStage::Q mq, Rtl_RenameStage::State rq, int slice) {
  switch (slice) {
    case 0: // r_valid, freelist scalars, busy_table, u0
      __ESBMC_assert(rq.reg_r_valid == ((mq.r_valid >> 0) & 1u), "RS.st.r_val0");
      __ESBMC_assert(rq.reg_r_valid_1 == ((mq.r_valid >> 1) & 1u), "RS.st.r_val1");
      __ESBMC_assert(rq.reg_freelist_r_valid == ((mq.alloc_valid >> 0) & 1u), "RS.st.av0");
      __ESBMC_assert(rq.reg_freelist_r_valid_1 == ((mq.alloc_valid >> 1) & 1u), "RS.st.av1");
      __ESBMC_assert(rq.reg_freelist_r_sel == mq.r_sel.v[0], "RS.st.rsel0");
      __ESBMC_assert(rq.reg_freelist_r_sel_1 == mq.r_sel.v[1], "RS.st.rsel1");
      __ESBMC_assert(rq.reg_freelist_free_list == mq.free_list && (mq.free_list & 1u) == 0, "RS.st.fl");
      __ESBMC_assert(rq.reg_busytable_busy_table == mq.busy_table, "RS.st.bt");
      __ESBMC_assert(rq.reg_r_uop_bp_debug_if == mq.r_uop.v[0].bp_debug_if, "RS.st.u0_bp_debug_if");
      __ESBMC_assert(rq.reg_r_uop_bp_xcpt_if == mq.r_uop.v[0].bp_xcpt_if, "RS.st.u0_bp_xcpt_if");
      __ESBMC_assert(rq.reg_r_uop_br_mask == mq.r_uop.v[0].br_mask, "RS.st.u0_br_mask");
      __ESBMC_assert(rq.reg_r_uop_br_tag == mq.r_uop.v[0].br_tag, "RS.st.u0_br_tag");
      __ESBMC_assert(rq.reg_r_uop_bypassable == mq.r_uop.v[0].bypassable, "RS.st.u0_bypassable");
      __ESBMC_assert(rq.reg_r_uop_ctrl_fcn_dw == mq.r_uop.v[0].ctrl_fcn_dw, "RS.st.u0_ctrl_fcn_dw");
      __ESBMC_assert(rq.reg_r_uop_ctrl_is_load == mq.r_uop.v[0].ctrl_is_load, "RS.st.u0_ctrl_is_load");
      __ESBMC_assert(rq.reg_r_uop_ctrl_is_sta == mq.r_uop.v[0].ctrl_is_sta, "RS.st.u0_ctrl_is_sta");
      __ESBMC_assert(rq.reg_r_uop_ctrl_is_std == mq.r_uop.v[0].ctrl_is_std, "RS.st.u0_ctrl_is_std");
      __ESBMC_assert(rq.reg_r_uop_debug_fsrc == mq.r_uop.v[0].debug_fsrc, "RS.st.u0_debug_fsrc");
      __ESBMC_assert(rq.reg_r_uop_debug_inst == mq.r_uop.v[0].debug_inst, "RS.st.u0_debug_inst");
      __ESBMC_assert(rq.reg_r_uop_debug_pc == mq.r_uop.v[0].debug_pc, "RS.st.u0_debug_pc");
      __ESBMC_assert(rq.reg_r_uop_dst_rtype == mq.r_uop.v[0].dst_rtype, "RS.st.u0_dst_rtype");
      __ESBMC_assert(rq.reg_r_uop_edge_inst == mq.r_uop.v[0].edge_inst, "RS.st.u0_edge_inst");
      __ESBMC_assert(rq.reg_r_uop_exc_cause == mq.r_uop.v[0].exc_cause, "RS.st.u0_exc_cause");
      __ESBMC_assert(rq.reg_r_uop_exception == mq.r_uop.v[0].exception, "RS.st.u0_exception");
      __ESBMC_assert(rq.reg_r_uop_flush_on_commit == mq.r_uop.v[0].flush_on_commit, "RS.st.u0_flush_on_commit");
      __ESBMC_assert(rq.reg_r_uop_fp_single == mq.r_uop.v[0].fp_single, "RS.st.u0_fp_single");
      __ESBMC_assert(rq.reg_r_uop_fp_val == mq.r_uop.v[0].fp_val, "RS.st.u0_fp_val");
      __ESBMC_assert(rq.reg_r_uop_frs3_en == mq.r_uop.v[0].frs3_en, "RS.st.u0_frs3_en");
      __ESBMC_assert(rq.reg_r_uop_ftq_idx == mq.r_uop.v[0].ftq_idx, "RS.st.u0_ftq_idx");
      __ESBMC_assert(rq.reg_r_uop_fu_code == mq.r_uop.v[0].fu_code, "RS.st.u0_fu_code");
      __ESBMC_assert(rq.reg_r_uop_imm_packed == mq.r_uop.v[0].imm_packed, "RS.st.u0_imm_packed");
      __ESBMC_assert(rq.reg_r_uop_inst == mq.r_uop.v[0].inst, "RS.st.u0_inst");
      __ESBMC_assert(rq.reg_r_uop_iq_type == mq.r_uop.v[0].iq_type, "RS.st.u0_iq_type");
      __ESBMC_assert(rq.reg_r_uop_is_amo == mq.r_uop.v[0].is_amo, "RS.st.u0_is_amo");
      __ESBMC_assert(rq.reg_r_uop_is_br == mq.r_uop.v[0].is_br, "RS.st.u0_is_br");
      __ESBMC_assert(rq.reg_r_uop_is_fence == mq.r_uop.v[0].is_fence, "RS.st.u0_is_fence");
      __ESBMC_assert(rq.reg_r_uop_is_fencei == mq.r_uop.v[0].is_fencei, "RS.st.u0_is_fencei");
      __ESBMC_assert(rq.reg_r_uop_is_jal == mq.r_uop.v[0].is_jal, "RS.st.u0_is_jal");
      __ESBMC_assert(rq.reg_r_uop_is_jalr == mq.r_uop.v[0].is_jalr, "RS.st.u0_is_jalr");
      __ESBMC_assert(rq.reg_r_uop_is_rvc == mq.r_uop.v[0].is_rvc, "RS.st.u0_is_rvc");
      __ESBMC_assert(rq.reg_r_uop_is_sfb == mq.r_uop.v[0].is_sfb, "RS.st.u0_is_sfb");
      __ESBMC_assert(rq.reg_r_uop_is_sys_pc2epc == mq.r_uop.v[0].is_sys_pc2epc, "RS.st.u0_is_sys_pc2epc");
      __ESBMC_assert(rq.reg_r_uop_is_unique == mq.r_uop.v[0].is_unique, "RS.st.u0_is_unique");
      __ESBMC_assert(rq.reg_r_uop_iw_p1_poisoned == mq.r_uop.v[0].iw_p1_poisoned, "RS.st.u0_iw_p1_poisoned");
      __ESBMC_assert(rq.reg_r_uop_iw_p2_poisoned == mq.r_uop.v[0].iw_p2_poisoned, "RS.st.u0_iw_p2_poisoned");
      __ESBMC_assert(rq.reg_r_uop_ldst == mq.r_uop.v[0].ldst, "RS.st.u0_ldst");
      __ESBMC_assert(rq.reg_r_uop_ldst_is_rs1 == mq.r_uop.v[0].ldst_is_rs1, "RS.st.u0_ldst_is_rs1");
      __ESBMC_assert(rq.reg_r_uop_ldst_val == mq.r_uop.v[0].ldst_val, "RS.st.u0_ldst_val");
      __ESBMC_assert(rq.reg_r_uop_lrs1 == mq.r_uop.v[0].lrs1, "RS.st.u0_lrs1");
      __ESBMC_assert(rq.reg_r_uop_lrs1_rtype == mq.r_uop.v[0].lrs1_rtype, "RS.st.u0_lrs1_rtype");
      __ESBMC_assert(rq.reg_r_uop_lrs2 == mq.r_uop.v[0].lrs2, "RS.st.u0_lrs2");
      __ESBMC_assert(rq.reg_r_uop_lrs2_rtype == mq.r_uop.v[0].lrs2_rtype, "RS.st.u0_lrs2_rtype");
      __ESBMC_assert(rq.reg_r_uop_lrs3 == mq.r_uop.v[0].lrs3, "RS.st.u0_lrs3");
      __ESBMC_assert(rq.reg_r_uop_mem_cmd == mq.r_uop.v[0].mem_cmd, "RS.st.u0_mem_cmd");
      __ESBMC_assert(rq.reg_r_uop_mem_signed == mq.r_uop.v[0].mem_signed, "RS.st.u0_mem_signed");
      __ESBMC_assert(rq.reg_r_uop_mem_size == mq.r_uop.v[0].mem_size, "RS.st.u0_mem_size");
      __ESBMC_assert(rq.reg_r_uop_pc_lob == mq.r_uop.v[0].pc_lob, "RS.st.u0_pc_lob");
      __ESBMC_assert(rq.reg_r_uop_prs1 == mq.r_uop.v[0].prs1, "RS.st.u0_prs1");
      __ESBMC_assert(rq.reg_r_uop_prs2 == mq.r_uop.v[0].prs2, "RS.st.u0_prs2");
      __ESBMC_assert(rq.reg_r_uop_stale_pdst == mq.r_uop.v[0].stale_pdst, "RS.st.u0_stale_pdst");
      __ESBMC_assert(rq.reg_r_uop_taken == mq.r_uop.v[0].taken, "RS.st.u0_taken");
      __ESBMC_assert(rq.reg_r_uop_uopc == mq.r_uop.v[0].uopc, "RS.st.u0_uopc");
      __ESBMC_assert(rq.reg_r_uop_uses_ldq == mq.r_uop.v[0].uses_ldq, "RS.st.u0_uses_ldq");
      __ESBMC_assert(rq.reg_r_uop_uses_stq == mq.r_uop.v[0].uses_stq, "RS.st.u0_uses_stq");
      __ESBMC_assert(rq.reg_r_uop_xcpt_ae_if == mq.r_uop.v[0].xcpt_ae_if, "RS.st.u0_xcpt_ae_if");
      __ESBMC_assert(rq.reg_r_uop_xcpt_ma_if == mq.r_uop.v[0].xcpt_ma_if, "RS.st.u0_xcpt_ma_if");
      __ESBMC_assert(rq.reg_r_uop_xcpt_pf_if == mq.r_uop.v[0].xcpt_pf_if, "RS.st.u0_xcpt_pf_if");
      break;
    case 1: // u1
      __ESBMC_assert(rq.reg_r_uop_1_bp_debug_if == mq.r_uop.v[1].bp_debug_if, "RS.st.u1_bp_debug_if");
      __ESBMC_assert(rq.reg_r_uop_1_bp_xcpt_if == mq.r_uop.v[1].bp_xcpt_if, "RS.st.u1_bp_xcpt_if");
      __ESBMC_assert(rq.reg_r_uop_1_br_mask == mq.r_uop.v[1].br_mask, "RS.st.u1_br_mask");
      __ESBMC_assert(rq.reg_r_uop_1_br_tag == mq.r_uop.v[1].br_tag, "RS.st.u1_br_tag");
      __ESBMC_assert(rq.reg_r_uop_1_bypassable == mq.r_uop.v[1].bypassable, "RS.st.u1_bypassable");
      __ESBMC_assert(rq.reg_r_uop_1_ctrl_fcn_dw == mq.r_uop.v[1].ctrl_fcn_dw, "RS.st.u1_ctrl_fcn_dw");
      __ESBMC_assert(rq.reg_r_uop_1_ctrl_is_load == mq.r_uop.v[1].ctrl_is_load, "RS.st.u1_ctrl_is_load");
      __ESBMC_assert(rq.reg_r_uop_1_ctrl_is_sta == mq.r_uop.v[1].ctrl_is_sta, "RS.st.u1_ctrl_is_sta");
      __ESBMC_assert(rq.reg_r_uop_1_ctrl_is_std == mq.r_uop.v[1].ctrl_is_std, "RS.st.u1_ctrl_is_std");
      __ESBMC_assert(rq.reg_r_uop_1_debug_fsrc == mq.r_uop.v[1].debug_fsrc, "RS.st.u1_debug_fsrc");
      __ESBMC_assert(rq.reg_r_uop_1_debug_inst == mq.r_uop.v[1].debug_inst, "RS.st.u1_debug_inst");
      __ESBMC_assert(rq.reg_r_uop_1_debug_pc == mq.r_uop.v[1].debug_pc, "RS.st.u1_debug_pc");
      __ESBMC_assert(rq.reg_r_uop_1_dst_rtype == mq.r_uop.v[1].dst_rtype, "RS.st.u1_dst_rtype");
      __ESBMC_assert(rq.reg_r_uop_1_edge_inst == mq.r_uop.v[1].edge_inst, "RS.st.u1_edge_inst");
      __ESBMC_assert(rq.reg_r_uop_1_exc_cause == mq.r_uop.v[1].exc_cause, "RS.st.u1_exc_cause");
      __ESBMC_assert(rq.reg_r_uop_1_exception == mq.r_uop.v[1].exception, "RS.st.u1_exception");
      __ESBMC_assert(rq.reg_r_uop_1_flush_on_commit == mq.r_uop.v[1].flush_on_commit, "RS.st.u1_flush_on_commit");
      __ESBMC_assert(rq.reg_r_uop_1_fp_single == mq.r_uop.v[1].fp_single, "RS.st.u1_fp_single");
      __ESBMC_assert(rq.reg_r_uop_1_fp_val == mq.r_uop.v[1].fp_val, "RS.st.u1_fp_val");
      __ESBMC_assert(rq.reg_r_uop_1_frs3_en == mq.r_uop.v[1].frs3_en, "RS.st.u1_frs3_en");
      __ESBMC_assert(rq.reg_r_uop_1_ftq_idx == mq.r_uop.v[1].ftq_idx, "RS.st.u1_ftq_idx");
      __ESBMC_assert(rq.reg_r_uop_1_fu_code == mq.r_uop.v[1].fu_code, "RS.st.u1_fu_code");
      __ESBMC_assert(rq.reg_r_uop_1_imm_packed == mq.r_uop.v[1].imm_packed, "RS.st.u1_imm_packed");
      __ESBMC_assert(rq.reg_r_uop_1_inst == mq.r_uop.v[1].inst, "RS.st.u1_inst");
      __ESBMC_assert(rq.reg_r_uop_1_iq_type == mq.r_uop.v[1].iq_type, "RS.st.u1_iq_type");
      __ESBMC_assert(rq.reg_r_uop_1_is_amo == mq.r_uop.v[1].is_amo, "RS.st.u1_is_amo");
      __ESBMC_assert(rq.reg_r_uop_1_is_br == mq.r_uop.v[1].is_br, "RS.st.u1_is_br");
      __ESBMC_assert(rq.reg_r_uop_1_is_fence == mq.r_uop.v[1].is_fence, "RS.st.u1_is_fence");
      __ESBMC_assert(rq.reg_r_uop_1_is_fencei == mq.r_uop.v[1].is_fencei, "RS.st.u1_is_fencei");
      __ESBMC_assert(rq.reg_r_uop_1_is_jal == mq.r_uop.v[1].is_jal, "RS.st.u1_is_jal");
      __ESBMC_assert(rq.reg_r_uop_1_is_jalr == mq.r_uop.v[1].is_jalr, "RS.st.u1_is_jalr");
      __ESBMC_assert(rq.reg_r_uop_1_is_rvc == mq.r_uop.v[1].is_rvc, "RS.st.u1_is_rvc");
      __ESBMC_assert(rq.reg_r_uop_1_is_sfb == mq.r_uop.v[1].is_sfb, "RS.st.u1_is_sfb");
      __ESBMC_assert(rq.reg_r_uop_1_is_sys_pc2epc == mq.r_uop.v[1].is_sys_pc2epc, "RS.st.u1_is_sys_pc2epc");
      __ESBMC_assert(rq.reg_r_uop_1_is_unique == mq.r_uop.v[1].is_unique, "RS.st.u1_is_unique");
      __ESBMC_assert(rq.reg_r_uop_1_iw_p1_poisoned == mq.r_uop.v[1].iw_p1_poisoned, "RS.st.u1_iw_p1_poisoned");
      __ESBMC_assert(rq.reg_r_uop_1_iw_p2_poisoned == mq.r_uop.v[1].iw_p2_poisoned, "RS.st.u1_iw_p2_poisoned");
      __ESBMC_assert(rq.reg_r_uop_1_ldst == mq.r_uop.v[1].ldst, "RS.st.u1_ldst");
      __ESBMC_assert(rq.reg_r_uop_1_ldst_is_rs1 == mq.r_uop.v[1].ldst_is_rs1, "RS.st.u1_ldst_is_rs1");
      __ESBMC_assert(rq.reg_r_uop_1_ldst_val == mq.r_uop.v[1].ldst_val, "RS.st.u1_ldst_val");
      __ESBMC_assert(rq.reg_r_uop_1_lrs1 == mq.r_uop.v[1].lrs1, "RS.st.u1_lrs1");
      __ESBMC_assert(rq.reg_r_uop_1_lrs1_rtype == mq.r_uop.v[1].lrs1_rtype, "RS.st.u1_lrs1_rtype");
      __ESBMC_assert(rq.reg_r_uop_1_lrs2 == mq.r_uop.v[1].lrs2, "RS.st.u1_lrs2");
      __ESBMC_assert(rq.reg_r_uop_1_lrs2_rtype == mq.r_uop.v[1].lrs2_rtype, "RS.st.u1_lrs2_rtype");
      __ESBMC_assert(rq.reg_r_uop_1_lrs3 == mq.r_uop.v[1].lrs3, "RS.st.u1_lrs3");
      __ESBMC_assert(rq.reg_r_uop_1_mem_cmd == mq.r_uop.v[1].mem_cmd, "RS.st.u1_mem_cmd");
      __ESBMC_assert(rq.reg_r_uop_1_mem_signed == mq.r_uop.v[1].mem_signed, "RS.st.u1_mem_signed");
      __ESBMC_assert(rq.reg_r_uop_1_mem_size == mq.r_uop.v[1].mem_size, "RS.st.u1_mem_size");
      __ESBMC_assert(rq.reg_r_uop_1_pc_lob == mq.r_uop.v[1].pc_lob, "RS.st.u1_pc_lob");
      __ESBMC_assert(rq.reg_r_uop_1_prs1 == mq.r_uop.v[1].prs1, "RS.st.u1_prs1");
      __ESBMC_assert(rq.reg_r_uop_1_prs2 == mq.r_uop.v[1].prs2, "RS.st.u1_prs2");
      __ESBMC_assert(rq.reg_r_uop_1_stale_pdst == mq.r_uop.v[1].stale_pdst, "RS.st.u1_stale_pdst");
      __ESBMC_assert(rq.reg_r_uop_1_taken == mq.r_uop.v[1].taken, "RS.st.u1_taken");
      __ESBMC_assert(rq.reg_r_uop_1_uopc == mq.r_uop.v[1].uopc, "RS.st.u1_uopc");
      __ESBMC_assert(rq.reg_r_uop_1_uses_ldq == mq.r_uop.v[1].uses_ldq, "RS.st.u1_uses_ldq");
      __ESBMC_assert(rq.reg_r_uop_1_uses_stq == mq.r_uop.v[1].uses_stq, "RS.st.u1_uses_stq");
      __ESBMC_assert(rq.reg_r_uop_1_xcpt_ae_if == mq.r_uop.v[1].xcpt_ae_if, "RS.st.u1_xcpt_ae_if");
      __ESBMC_assert(rq.reg_r_uop_1_xcpt_ma_if == mq.r_uop.v[1].xcpt_ma_if, "RS.st.u1_xcpt_ma_if");
      __ESBMC_assert(rq.reg_r_uop_1_xcpt_pf_if == mq.r_uop.v[1].xcpt_pf_if, "RS.st.u1_xcpt_pf_if");
      break;
    case 2: // br_alloc_lists[0..11]
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_0 == mq.br_alloc_lists.get_c<0>(), "RS.st.bal0");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_1 == mq.br_alloc_lists.get_c<1>(), "RS.st.bal1");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_2 == mq.br_alloc_lists.get_c<2>(), "RS.st.bal2");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_3 == mq.br_alloc_lists.get_c<3>(), "RS.st.bal3");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_4 == mq.br_alloc_lists.get_c<4>(), "RS.st.bal4");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_5 == mq.br_alloc_lists.get_c<5>(), "RS.st.bal5");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_6 == mq.br_alloc_lists.get_c<6>(), "RS.st.bal6");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_7 == mq.br_alloc_lists.get_c<7>(), "RS.st.bal7");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_8 == mq.br_alloc_lists.get_c<8>(), "RS.st.bal8");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_9 == mq.br_alloc_lists.get_c<9>(), "RS.st.bal9");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_10 == mq.br_alloc_lists.get_c<10>(), "RS.st.bal10");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_11 == mq.br_alloc_lists.get_c<11>(), "RS.st.bal11");
      break;
    case 3: // map_table[0..31]
      __ESBMC_assert(rq.reg_maptable_map_table_0 == 0 && mq.map_table.get_c<0>() == 0, "RS.st.mt_0");
      RS_FOR_31(RS_CHK_MT, 0)
      break;
    case 4: RS_FOR_31(RS_CHK_SN, 0) break;
    case 5: RS_FOR_31(RS_CHK_SN, 1) break;
    case 6: RS_FOR_31(RS_CHK_SN, 2) break;
    case 7: RS_FOR_31(RS_CHK_SN, 3) break;
    case 8: RS_FOR_31(RS_CHK_SN, 4) break;
    case 9: RS_FOR_31(RS_CHK_SN, 5) break;
    case 10: RS_FOR_31(RS_CHK_SN, 6) break;
    case 11: RS_FOR_31(RS_CHK_SN, 7) break;
    case 12: RS_FOR_31(RS_CHK_SN, 8) break;
    case 13: RS_FOR_31(RS_CHK_SN, 9) break;
    case 14: RS_FOR_31(RS_CHK_SN, 10) break;
    case 15: RS_FOR_31(RS_CHK_SN, 11) break;
    default: break;
  }
}

static inline void formal_check_state_equiv(RenameStage::Q mq, Rtl_RenameStage::State rq) {
  for (int s = 0; s < kFormalStateSlices; ++s) formal_check_state_slice(mq, rq, s);
}

#undef RS_FOR_31
#undef RS_MAP_MT
#undef RS_MAP_SN
#undef RS_CHK_MT
#undef RS_CHK_SN
