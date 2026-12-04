// 1-Cycle Inductive SEC State Map for BOOM BoomNonBlockingDCache_glue (exact 4x512x64b data + 64x88b tag SRAMs via O(1) SMT arrays).
#ifndef FORMAL_ASSUME
#define FORMAL_ASSUME(x) __ESBMC_assume(x)
#endif
#ifndef FORMAL_ASSERT
#define FORMAL_ASSERT(x) __ESBMC_assert((x), #x)
#endif

static inline boom::MicroOp dcache_nondet_uop() {
  boom::MicroOp u{};
  u.bp_debug_if = (nondet_uchar() & 1u);
  u.bp_xcpt_if = (nondet_uchar() & 1u);
  u.br_mask = (nondet_ushort() & 0xfffu);
  u.br_tag = (nondet_uchar() & 0xfu);
  u.bypassable = (nondet_uchar() & 1u);
  u.csr_addr = (nondet_ushort() & 0xfffu);
  u.ctrl_br_type = (nondet_uchar() & 0xfu);
  u.ctrl_csr_cmd = (nondet_uchar() & 0x7u);
  u.ctrl_fcn_dw = (nondet_uchar() & 1u);
  u.ctrl_imm_sel = (nondet_uchar() & 0x7u);
  u.ctrl_is_load = (nondet_uchar() & 1u);
  u.ctrl_is_sta = (nondet_uchar() & 1u);
  u.ctrl_is_std = (nondet_uchar() & 1u);
  u.ctrl_op1_sel = (nondet_uchar() & 0x3u);
  u.ctrl_op2_sel = (nondet_uchar() & 0x7u);
  u.ctrl_op_fcn = (nondet_uchar() & 0x1fu);
  u.debug_fsrc = (nondet_uchar() & 0x3u);
  u.debug_inst = (nondet_uint() & 0xffffffffu);
  u.debug_pc = (nondet_ullong() & 0xffffffffffull);
  u.debug_tsrc = (nondet_uchar() & 0x3u);
  u.dst_rtype = (nondet_uchar() & 0x3u);
  u.edge_inst = (nondet_uchar() & 1u);
  u.exc_cause = nondet_ullong();
  u.exception = (nondet_uchar() & 1u);
  u.flush_on_commit = (nondet_uchar() & 1u);
  u.fp_single = (nondet_uchar() & 1u);
  u.fp_val = (nondet_uchar() & 1u);
  u.frs3_en = (nondet_uchar() & 1u);
  u.ftq_idx = (nondet_uchar() & 0x1fu);
  u.fu_code = (nondet_ushort() & 0x3ffu);
  u.imm_packed = (nondet_uint() & 0xfffffu);
  u.inst = (nondet_uint() & 0xffffffffu);
  u.iq_type = (nondet_uchar() & 0x7u);
  u.is_amo = (nondet_uchar() & 1u);
  u.is_br = (nondet_uchar() & 1u);
  u.is_fence = (nondet_uchar() & 1u);
  u.is_fencei = (nondet_uchar() & 1u);
  u.is_jal = (nondet_uchar() & 1u);
  u.is_jalr = (nondet_uchar() & 1u);
  u.is_rvc = (nondet_uchar() & 1u);
  u.is_sfb = (nondet_uchar() & 1u);
  u.is_sys_pc2epc = (nondet_uchar() & 1u);
  u.is_unique = (nondet_uchar() & 1u);
  u.iw_p1_poisoned = (nondet_uchar() & 1u);
  u.iw_p2_poisoned = (nondet_uchar() & 1u);
  u.iw_state = (nondet_uchar() & 0x3u);
  u.ldq_idx = (nondet_uchar() & 0xfu);
  u.ldst = (nondet_uchar() & 0x3fu);
  u.ldst_is_rs1 = (nondet_uchar() & 1u);
  u.ldst_val = (nondet_uchar() & 1u);
  u.lrs1 = (nondet_uchar() & 0x3fu);
  u.lrs1_rtype = (nondet_uchar() & 0x3u);
  u.lrs2 = (nondet_uchar() & 0x3fu);
  u.lrs2_rtype = (nondet_uchar() & 0x3u);
  u.lrs3 = (nondet_uchar() & 0x3fu);
  u.mem_cmd = (nondet_uchar() & 0x1fu);
  u.mem_signed = (nondet_uchar() & 1u);
  u.mem_size = (nondet_uchar() & 0x3u);
  u.pc_lob = (nondet_uchar() & 0x3fu);
  u.pdst = (nondet_uchar() & 0x7fu);
  u.ppred = (nondet_uchar() & 0x1fu);
  u.ppred_busy = (nondet_uchar() & 1u);
  u.prs1 = (nondet_uchar() & 0x7fu);
  u.prs1_busy = (nondet_uchar() & 1u);
  u.prs2 = (nondet_uchar() & 0x7fu);
  u.prs2_busy = (nondet_uchar() & 1u);
  u.prs3 = (nondet_uchar() & 0x7fu);
  u.prs3_busy = (nondet_uchar() & 1u);
  u.rob_idx = (nondet_uchar() & 0x3fu);
  u.rxq_idx = (nondet_uchar() & 0x3u);
  u.stale_pdst = (nondet_uchar() & 0x7fu);
  u.stq_idx = (nondet_uchar() & 0xfu);
  u.taken = (nondet_uchar() & 1u);
  u.uopc = (nondet_uchar() & 0x7fu);
  u.uses_ldq = (nondet_uchar() & 1u);
  u.uses_stq = (nondet_uchar() & 1u);
  u.xcpt_ae_if = (nondet_uchar() & 1u);
  u.xcpt_ma_if = (nondet_uchar() & 1u);
  u.xcpt_pf_if = (nondet_uchar() & 1u);
  return u;
}

struct DCacheArr512 { uint64_t v[512]; };
struct DCacheArr64  { rtlc::u128 v[64]; };

static inline void formal_nondet_state(BoomNonBlockingDCache_glue::Q& mq) {
  mq.s1_req.uop = dcache_nondet_uop();
  mq.s1_req.addr = nondet_ullong() & 0xffffffffffull;
  mq.s1_req.data = nondet_ullong();
  mq.s1_req.is_hella = (nondet_uchar() & 1u) != 0;

  mq.s2_req.uop = dcache_nondet_uop();
  mq.s2_req.addr = nondet_ullong() & 0xffffffffffull;
  mq.s2_req.data = nondet_ullong();
  mq.s2_req.is_hella = (nondet_uchar() & 1u) != 0;

  unsigned st1 = nondet_uchar() & 7u; FORMAL_ASSUME(st1 <= 4u);
  unsigned st2 = nondet_uchar() & 7u; FORMAL_ASSUME(st2 <= 4u);
  mq.s1_type = (BoomNonBlockingDCache_glue::Q::Type)st1;
  mq.s2_type = (BoomNonBlockingDCache_glue::Q::Type)st2;
  mq.s1_valid = (nondet_uchar() & 1u) != 0;
  mq.s2_valid = (nondet_uchar() & 1u) != 0;
  mq.s1_send_resp_or_nack = (nondet_uchar() & 1u) != 0;
  mq.s2_send_resp_or_nack = (nondet_uchar() & 1u) != 0;
  mq.s2_nack_hit = (nondet_uchar() & 1u) != 0;
  mq.s2_wb_idx_matches = (nondet_uchar() & 1u) != 0;
  mq.s1_way_en = nondet_uchar() & 0xfu;
  mq.s2_tag_match_way = nondet_uchar() & 0xfu;
  mq.s2_replaced_way = nondet_uchar() & 3u;
  mq.s3_way = nondet_uchar() & 0xfu;
  mq.lrsc_count = nondet_uchar() & 0x7fu;
  mq.lrsc_addr = nondet_ullong() & 0x3ffffffffull;

  mq.s3_req = {nondet_ullong() & 0xffffffffffull, nondet_ullong(), (nondet_uchar() & 1u) != 0};
  mq.s4_req = {nondet_ullong() & 0xffffffffffull, nondet_ullong(), (nondet_uchar() & 1u) != 0};
  mq.s5_req = {nondet_ullong() & 0xffffffffffull, nondet_ullong(), (nondet_uchar() & 1u) != 0};

  for (unsigned w = 0; w < 4u; ++w) {
    mq.s2_meta.way[w].tag = nondet_uint() & 0xfffffu;
    mq.s2_meta.way[w].coh = nondet_uchar() & 3u;
    mq.s2_data.way[w] = nondet_ullong();
  }
  unsigned mrc = nondet_uchar() & 0x7fu; FORMAL_ASSUME(mrc <= 64u);
  mq.meta_rst_cnt = mrc;
  mq.meta_ridx = nondet_uchar() & 63u;
  mq.meta_read_en = (nondet_uchar() & 1u) != 0;
  mq.data_ridx = nondet_ushort() & 511u;
  mq.data_read_en = nondet_uchar() & 0xfu;

  mq.replacer_lfsr = nondet_ushort();

  // Writeback unit
  unsigned wbs = nondet_uchar() & 7u; FORMAL_ASSUME(wbs <= 4u);
  mq.wb_state = (BoomNonBlockingDCache_glue::Q::WbState)wbs;
  mq.wb_req = {nondet_uint() & 0xfffffu, nondet_uchar() & 63u, nondet_uchar() & 7u, nondet_uchar() & 0xfu, (nondet_uchar() & 1u) != 0};
  mq.data_req_cnt = nondet_uchar() & 0xfu;
  mq.r1_data_req_cnt = nondet_uchar() & 0xfu;
  mq.r2_data_req_cnt = nondet_uchar() & 0xfu;
  mq.r1_data_req_fired = (nondet_uchar() & 1u) != 0;
  mq.r2_data_req_fired = (nondet_uchar() & 1u) != 0;
  mq.wb_acked = (nondet_uchar() & 1u) != 0;
  for (unsigned i = 0; i < 8u; ++i) mq.wb_buffer.set(i, nondet_ullong());

  // Prober unit
  unsigned ps = nondet_uchar() & 0xfu; FORMAL_ASSUME(ps <= 10u);
  mq.prober_state = (BoomNonBlockingDCache_glue::Q::ProbeState)ps;
  mq.prober_req = {nondet_uint(), nondet_uchar() & 3u, nondet_uchar() & 0xfu, nondet_uchar() & 3u};
  mq.prober_way_en = nondet_uchar() & 0xfu;
  mq.prober_old_coh = nondet_uchar() & 3u;

  // TileLink beat counters
  mq.beatsLeft = nondet_ushort() & 0x1ffu;
  mq.acquire_beats = nondet_ushort() & 0x1ffu;
  mq.c_wb = (nondet_uchar() & 1u) != 0;
  mq.c_probe = (!mq.c_wb) && ((nondet_uchar() & 1u) != 0);
  if (mq.beatsLeft) { mq.c_wb = true; mq.c_probe = false; }

  // Inductive invariant of BoomWritebackUnit pipeline & data SRAM R0_en:
  if (mq.wb_state != BoomNonBlockingDCache_glue::Q::wb_fill_buffer) {
    mq.r1_data_req_fired = false;
    mq.r2_data_req_fired = false;
  } else {
    FORMAL_ASSUME(mq.data_req_cnt <= 8u);
    if (mq.r1_data_req_fired) {
      FORMAL_ASSUME(mq.r1_data_req_cnt < mq.data_req_cnt && mq.r1_data_req_cnt < 8u);
      mq.s1_type = BoomNonBlockingDCache_glue::Q::t_wb;
      mq.s1_way_en = mq.wb_req.way_en;
      mq.data_read_en |= mq.wb_req.way_en;
    }
    if (mq.r2_data_req_fired) {
      FORMAL_ASSUME(mq.r2_data_req_cnt < mq.data_req_cnt && mq.r2_data_req_cnt < 8u);
      if (mq.r2_data_req_cnt == 7u) {
        mq.r1_data_req_fired = false;
        FORMAL_ASSUME(mq.data_req_cnt == 8u);
      }
      mq.s2_type = BoomNonBlockingDCache_glue::Q::t_wb;
      mq.s2_tag_match_way = mq.wb_req.way_en;
    }
  }
  if (mq.s1_valid && mq.s1_type == BoomNonBlockingDCache_glue::Q::t_lsu) mq.data_read_en = 0xfu;
  if (mq.s1_valid && (mq.s1_type == BoomNonBlockingDCache_glue::Q::t_replay || mq.s1_type == BoomNonBlockingDCache_glue::Q::t_wb)) {
    mq.data_read_en |= mq.s1_way_en;
  }

  // O(1) symbolic SMT arrays for all 5 SRAMs!
#ifdef FORMAL_FUZZ
  for (unsigned i = 0; i < 512u; ++i) {
    mq.data_w0.v[i] = nondet_ullong();
    mq.data_w1.v[i] = nondet_ullong();
    mq.data_w2.v[i] = nondet_ullong();
    mq.data_w3.v[i] = nondet_ullong();
  }
  for (unsigned i = 0; i < 64u; ++i) {
    mq.meta.v[i] = ((rtlc::u128)nondet_ullong() | ((rtlc::u128)(nondet_uint() & 0xffffffu) << 64));
  }
#else
  DCacheArr512 a0, a1, a2, a3;
  DCacheArr64 am;
  memcpy(mq.data_w0.v, a0.v, sizeof(mq.data_w0.v));
  memcpy(mq.data_w1.v, a1.v, sizeof(mq.data_w1.v));
  memcpy(mq.data_w2.v, a2.v, sizeof(mq.data_w2.v));
  memcpy(mq.data_w3.v, a3.v, sizeof(mq.data_w3.v));
  memcpy(mq.meta.v, am.v, sizeof(mq.meta.v));
#endif
}

static inline void formal_map_to_rtl(const BoomNonBlockingDCache_glue::Q& m, Rtl_BoomNonBlockingDCache_glue::State& rq) {
  rq.clear();
  rq.reg_beatsLeft = m.beatsLeft;
  rq.reg_io_lsu_perf_release_counter = m.beatsLeft;
  rq.reg_io_lsu_perf_acquire_counter = m.acquire_beats;
  rq.reg_state_0 = m.c_wb ? 1ull : 0ull;
  rq.reg_state_1 = m.c_probe ? 1ull : 0ull;

  rq.reg_data_array_0_0_ext__R0_addr_d0 = m.data_ridx & 511u;
  rq.reg_data_array_1_0_ext__R0_addr_d0 = m.data_ridx & 511u;
  rq.reg_data_array_2_0_ext__R0_addr_d0 = m.data_ridx & 511u;
  rq.reg_data_array_3_0_ext__R0_addr_d0 = m.data_ridx & 511u;
  rq.mem0_rd0 = m.s2_data.way[0];
  rq.mem1_rd0 = m.s2_data.way[1];
  rq.mem2_rd0 = m.s2_data.way[2];
  rq.mem3_rd0 = m.s2_data.way[3];

  rq.reg_meta_0_rst_cnt = m.meta_rst_cnt;
  rq.reg_meta_0_tag_array_ext__RW0_ren_d0 = m.meta_read_en ? 1ull : 0ull;
  rq.reg_meta_0_tag_array_ext__RW0_rmode_d0 = 0ull;
  rq.mem4_rd0 = m.meta.v[m.meta_ridx & 63u];

  memcpy(rq.mem0, m.data_w0.v, sizeof(rq.mem0));
  memcpy(rq.mem1, m.data_w1.v, sizeof(rq.mem1));
  memcpy(rq.mem2, m.data_w2.v, sizeof(rq.mem2));
  memcpy(rq.mem3, m.data_w3.v, sizeof(rq.mem3));
  memcpy(rq.mem4, m.meta.v, sizeof(rq.mem4));

  rq.reg_lfsr_prng_state_0 = (m.replacer_lfsr >> 0) & 1ull;
  rq.reg_lfsr_prng_state_1 = (m.replacer_lfsr >> 1) & 1ull;
  rq.reg_lfsr_prng_state_2 = (m.replacer_lfsr >> 2) & 1ull;
  rq.reg_lfsr_prng_state_3 = (m.replacer_lfsr >> 3) & 1ull;
  rq.reg_lfsr_prng_state_4 = (m.replacer_lfsr >> 4) & 1ull;
  rq.reg_lfsr_prng_state_5 = (m.replacer_lfsr >> 5) & 1ull;
  rq.reg_lfsr_prng_state_6 = (m.replacer_lfsr >> 6) & 1ull;
  rq.reg_lfsr_prng_state_7 = (m.replacer_lfsr >> 7) & 1ull;
  rq.reg_lfsr_prng_state_8 = (m.replacer_lfsr >> 8) & 1ull;
  rq.reg_lfsr_prng_state_9 = (m.replacer_lfsr >> 9) & 1ull;
  rq.reg_lfsr_prng_state_10 = (m.replacer_lfsr >> 10) & 1ull;
  rq.reg_lfsr_prng_state_11 = (m.replacer_lfsr >> 11) & 1ull;
  rq.reg_lfsr_prng_state_12 = (m.replacer_lfsr >> 12) & 1ull;
  rq.reg_lfsr_prng_state_13 = (m.replacer_lfsr >> 13) & 1ull;
  rq.reg_lfsr_prng_state_14 = (m.replacer_lfsr >> 14) & 1ull;
  rq.reg_lfsr_prng_state_15 = (m.replacer_lfsr >> 15) & 1ull;
  rq.reg_lrsc_addr = m.lrsc_addr & 0x3ffffffffull;
  rq.reg_lrsc_count = m.lrsc_count & 0x7full;

  rq.reg_mshrs_io_meta_resp_bits_REG_0_coh_state = m.s2_meta.way[0].coh & 3u;
  rq.reg_mshrs_io_meta_resp_bits_REG_1_coh_state = m.s2_meta.way[1].coh & 3u;
  rq.reg_mshrs_io_meta_resp_bits_REG_2_coh_state = m.s2_meta.way[2].coh & 3u;
  rq.reg_mshrs_io_meta_resp_bits_REG_3_coh_state = m.s2_meta.way[3].coh & 3u;
  rq.reg_s2_hit_state_REG_state   = m.s2_meta.way[0].coh & 3u;
  rq.reg_s2_hit_state_REG_1_state = m.s2_meta.way[1].coh & 3u;
  rq.reg_s2_hit_state_REG_2_state = m.s2_meta.way[2].coh & 3u;
  rq.reg_s2_hit_state_REG_3_state = m.s2_meta.way[3].coh & 3u;
  rq.reg_s2_repl_meta_REG_coh_state   = m.s2_meta.way[0].coh & 3u;
  rq.reg_s2_repl_meta_REG_tag         = m.s2_meta.way[0].tag & 0xfffffu;
  rq.reg_s2_repl_meta_REG_1_coh_state = m.s2_meta.way[1].coh & 3u;
  rq.reg_s2_repl_meta_REG_1_tag       = m.s2_meta.way[1].tag & 0xfffffu;
  rq.reg_s2_repl_meta_REG_2_coh_state = m.s2_meta.way[2].coh & 3u;
  rq.reg_s2_repl_meta_REG_2_tag       = m.s2_meta.way[2].tag & 0xfffffu;
  rq.reg_s2_repl_meta_REG_3_coh_state = m.s2_meta.way[3].coh & 3u;
  rq.reg_s2_repl_meta_REG_3_tag       = m.s2_meta.way[3].tag & 0xfffffu;

  rq.reg_prober_old_coh_state = m.prober_old_coh & 3u;
  rq.reg_prober_req_address = m.prober_req.address;
  rq.reg_prober_req_param = m.prober_req.param & 3u;
  rq.reg_prober_req_size = m.prober_req.size & 0xfu;
  rq.reg_prober_req_source = m.prober_req.source & 3u;
  rq.reg_prober_state = (unsigned)m.prober_state & 0xfu;
  rq.reg_prober_way_en = m.prober_way_en & 0xfu;

  rq.reg_s1_mshr_meta_read_way_en = m.s1_way_en & 0xfu;
  rq.reg_s1_replay_way_en = m.s1_way_en & 0xfu;
  rq.reg_s1_wb_way_en = m.s1_way_en & 0xfu;
  rq.reg_s1_req_0_addr = m.s1_req.addr & 0xffffffffffull;
  rq.reg_s1_req_0_data = m.s1_req.data;
  rq.reg_s1_req_0_is_hella = m.s1_req.is_hella ? 1ull : 0ull;
  rq.reg_s1_send_resp_or_nack_0 = m.s1_send_resp_or_nack ? 1ull : 0ull;
  rq.reg_s1_type = (unsigned)m.s1_type & 7u;
  rq.reg_s1_valid_REG = m.s1_valid ? 1ull : 0ull;
  rq.reg_s1_req_0_uop_bp_debug_if = m.s1_req.uop.bp_debug_if;
  rq.reg_s1_req_0_uop_bp_xcpt_if = m.s1_req.uop.bp_xcpt_if;
  rq.reg_s1_req_0_uop_br_mask = m.s1_req.uop.br_mask;
  rq.reg_s1_req_0_uop_br_tag = m.s1_req.uop.br_tag;
  rq.reg_s1_req_0_uop_bypassable = m.s1_req.uop.bypassable;
  rq.reg_s1_req_0_uop_csr_addr = m.s1_req.uop.csr_addr;
  rq.reg_s1_req_0_uop_ctrl_br_type = m.s1_req.uop.ctrl_br_type;
  rq.reg_s1_req_0_uop_ctrl_csr_cmd = m.s1_req.uop.ctrl_csr_cmd;
  rq.reg_s1_req_0_uop_ctrl_fcn_dw = m.s1_req.uop.ctrl_fcn_dw;
  rq.reg_s1_req_0_uop_ctrl_imm_sel = m.s1_req.uop.ctrl_imm_sel;
  rq.reg_s1_req_0_uop_ctrl_is_load = m.s1_req.uop.ctrl_is_load;
  rq.reg_s1_req_0_uop_ctrl_is_sta = m.s1_req.uop.ctrl_is_sta;
  rq.reg_s1_req_0_uop_ctrl_is_std = m.s1_req.uop.ctrl_is_std;
  rq.reg_s1_req_0_uop_ctrl_op1_sel = m.s1_req.uop.ctrl_op1_sel;
  rq.reg_s1_req_0_uop_ctrl_op2_sel = m.s1_req.uop.ctrl_op2_sel;
  rq.reg_s1_req_0_uop_ctrl_op_fcn = m.s1_req.uop.ctrl_op_fcn;
  rq.reg_s1_req_0_uop_debug_fsrc = m.s1_req.uop.debug_fsrc;
  rq.reg_s1_req_0_uop_debug_inst = m.s1_req.uop.debug_inst;
  rq.reg_s1_req_0_uop_debug_pc = m.s1_req.uop.debug_pc;
  rq.reg_s1_req_0_uop_debug_tsrc = m.s1_req.uop.debug_tsrc;
  rq.reg_s1_req_0_uop_dst_rtype = m.s1_req.uop.dst_rtype;
  rq.reg_s1_req_0_uop_edge_inst = m.s1_req.uop.edge_inst;
  rq.reg_s1_req_0_uop_exc_cause = m.s1_req.uop.exc_cause;
  rq.reg_s1_req_0_uop_exception = m.s1_req.uop.exception;
  rq.reg_s1_req_0_uop_flush_on_commit = m.s1_req.uop.flush_on_commit;
  rq.reg_s1_req_0_uop_fp_single = m.s1_req.uop.fp_single;
  rq.reg_s1_req_0_uop_fp_val = m.s1_req.uop.fp_val;
  rq.reg_s1_req_0_uop_frs3_en = m.s1_req.uop.frs3_en;
  rq.reg_s1_req_0_uop_ftq_idx = m.s1_req.uop.ftq_idx;
  rq.reg_s1_req_0_uop_fu_code = m.s1_req.uop.fu_code;
  rq.reg_s1_req_0_uop_imm_packed = m.s1_req.uop.imm_packed;
  rq.reg_s1_req_0_uop_inst = m.s1_req.uop.inst;
  rq.reg_s1_req_0_uop_iq_type = m.s1_req.uop.iq_type;
  rq.reg_s1_req_0_uop_is_amo = m.s1_req.uop.is_amo;
  rq.reg_s1_req_0_uop_is_br = m.s1_req.uop.is_br;
  rq.reg_s1_req_0_uop_is_fence = m.s1_req.uop.is_fence;
  rq.reg_s1_req_0_uop_is_fencei = m.s1_req.uop.is_fencei;
  rq.reg_s1_req_0_uop_is_jal = m.s1_req.uop.is_jal;
  rq.reg_s1_req_0_uop_is_jalr = m.s1_req.uop.is_jalr;
  rq.reg_s1_req_0_uop_is_rvc = m.s1_req.uop.is_rvc;
  rq.reg_s1_req_0_uop_is_sfb = m.s1_req.uop.is_sfb;
  rq.reg_s1_req_0_uop_is_sys_pc2epc = m.s1_req.uop.is_sys_pc2epc;
  rq.reg_s1_req_0_uop_is_unique = m.s1_req.uop.is_unique;
  rq.reg_s1_req_0_uop_iw_p1_poisoned = m.s1_req.uop.iw_p1_poisoned;
  rq.reg_s1_req_0_uop_iw_p2_poisoned = m.s1_req.uop.iw_p2_poisoned;
  rq.reg_s1_req_0_uop_iw_state = m.s1_req.uop.iw_state;
  rq.reg_s1_req_0_uop_ldq_idx = m.s1_req.uop.ldq_idx;
  rq.reg_s1_req_0_uop_ldst = m.s1_req.uop.ldst;
  rq.reg_s1_req_0_uop_ldst_is_rs1 = m.s1_req.uop.ldst_is_rs1;
  rq.reg_s1_req_0_uop_ldst_val = m.s1_req.uop.ldst_val;
  rq.reg_s1_req_0_uop_lrs1 = m.s1_req.uop.lrs1;
  rq.reg_s1_req_0_uop_lrs1_rtype = m.s1_req.uop.lrs1_rtype;
  rq.reg_s1_req_0_uop_lrs2 = m.s1_req.uop.lrs2;
  rq.reg_s1_req_0_uop_lrs2_rtype = m.s1_req.uop.lrs2_rtype;
  rq.reg_s1_req_0_uop_lrs3 = m.s1_req.uop.lrs3;
  rq.reg_s1_req_0_uop_mem_cmd = m.s1_req.uop.mem_cmd;
  rq.reg_s1_req_0_uop_mem_signed = m.s1_req.uop.mem_signed;
  rq.reg_s1_req_0_uop_mem_size = m.s1_req.uop.mem_size;
  rq.reg_s1_req_0_uop_pc_lob = m.s1_req.uop.pc_lob;
  rq.reg_s1_req_0_uop_pdst = m.s1_req.uop.pdst;
  rq.reg_s1_req_0_uop_ppred = m.s1_req.uop.ppred;
  rq.reg_s1_req_0_uop_ppred_busy = m.s1_req.uop.ppred_busy;
  rq.reg_s1_req_0_uop_prs1 = m.s1_req.uop.prs1;
  rq.reg_s1_req_0_uop_prs1_busy = m.s1_req.uop.prs1_busy;
  rq.reg_s1_req_0_uop_prs2 = m.s1_req.uop.prs2;
  rq.reg_s1_req_0_uop_prs2_busy = m.s1_req.uop.prs2_busy;
  rq.reg_s1_req_0_uop_prs3 = m.s1_req.uop.prs3;
  rq.reg_s1_req_0_uop_prs3_busy = m.s1_req.uop.prs3_busy;
  rq.reg_s1_req_0_uop_rob_idx = m.s1_req.uop.rob_idx;
  rq.reg_s1_req_0_uop_rxq_idx = m.s1_req.uop.rxq_idx;
  rq.reg_s1_req_0_uop_stale_pdst = m.s1_req.uop.stale_pdst;
  rq.reg_s1_req_0_uop_stq_idx = m.s1_req.uop.stq_idx;
  rq.reg_s1_req_0_uop_taken = m.s1_req.uop.taken;
  rq.reg_s1_req_0_uop_uopc = m.s1_req.uop.uopc;
  rq.reg_s1_req_0_uop_uses_ldq = m.s1_req.uop.uses_ldq;
  rq.reg_s1_req_0_uop_uses_stq = m.s1_req.uop.uses_stq;
  rq.reg_s1_req_0_uop_xcpt_ae_if = m.s1_req.uop.xcpt_ae_if;
  rq.reg_s1_req_0_uop_xcpt_ma_if = m.s1_req.uop.xcpt_ma_if;
  rq.reg_s1_req_0_uop_xcpt_pf_if = m.s1_req.uop.xcpt_pf_if;
  rq.reg_s2_req_0_addr = m.s2_req.addr & 0xffffffffffull;
  rq.reg_s2_req_0_data = m.s2_req.data;
  rq.reg_s2_req_0_is_hella = m.s2_req.is_hella ? 1ull : 0ull;
  rq.reg_s2_nack_hit_0 = m.s2_nack_hit ? 1ull : 0ull;
  rq.reg_s2_lr_REG = m.s2_nack_hit ? 1ull : 0ull;
  rq.reg_s2_sc_REG = m.s2_nack_hit ? 1ull : 0ull;
  rq.reg_s2_replaced_way_en_REG = m.s2_replaced_way & 3u;
  rq.reg_s2_send_nack_REG = m.s2_send_resp_or_nack ? 1ull : 0ull;
  rq.reg_s2_send_resp_REG = m.s2_send_resp_or_nack ? 1ull : 0ull;
  rq.reg_s2_tag_match_way_0 = m.s2_tag_match_way & 0xfu;
  rq.reg_s2_type = (unsigned)m.s2_type & 7u;
  rq.reg_s2_valid_REG = m.s2_valid ? 1ull : 0ull;
  rq.reg_s2_wb_idx_matches_0 = m.s2_wb_idx_matches ? 1ull : 0ull;
  rq.reg_s2_req_0_uop_bp_debug_if = m.s2_req.uop.bp_debug_if;
  rq.reg_s2_req_0_uop_bp_xcpt_if = m.s2_req.uop.bp_xcpt_if;
  rq.reg_s2_req_0_uop_br_mask = m.s2_req.uop.br_mask;
  rq.reg_s2_req_0_uop_br_tag = m.s2_req.uop.br_tag;
  rq.reg_s2_req_0_uop_bypassable = m.s2_req.uop.bypassable;
  rq.reg_s2_req_0_uop_csr_addr = m.s2_req.uop.csr_addr;
  rq.reg_s2_req_0_uop_ctrl_br_type = m.s2_req.uop.ctrl_br_type;
  rq.reg_s2_req_0_uop_ctrl_csr_cmd = m.s2_req.uop.ctrl_csr_cmd;
  rq.reg_s2_req_0_uop_ctrl_fcn_dw = m.s2_req.uop.ctrl_fcn_dw;
  rq.reg_s2_req_0_uop_ctrl_imm_sel = m.s2_req.uop.ctrl_imm_sel;
  rq.reg_s2_req_0_uop_ctrl_is_load = m.s2_req.uop.ctrl_is_load;
  rq.reg_s2_req_0_uop_ctrl_is_sta = m.s2_req.uop.ctrl_is_sta;
  rq.reg_s2_req_0_uop_ctrl_is_std = m.s2_req.uop.ctrl_is_std;
  rq.reg_s2_req_0_uop_ctrl_op1_sel = m.s2_req.uop.ctrl_op1_sel;
  rq.reg_s2_req_0_uop_ctrl_op2_sel = m.s2_req.uop.ctrl_op2_sel;
  rq.reg_s2_req_0_uop_ctrl_op_fcn = m.s2_req.uop.ctrl_op_fcn;
  rq.reg_s2_req_0_uop_debug_fsrc = m.s2_req.uop.debug_fsrc;
  rq.reg_s2_req_0_uop_debug_inst = m.s2_req.uop.debug_inst;
  rq.reg_s2_req_0_uop_debug_pc = m.s2_req.uop.debug_pc;
  rq.reg_s2_req_0_uop_debug_tsrc = m.s2_req.uop.debug_tsrc;
  rq.reg_s2_req_0_uop_dst_rtype = m.s2_req.uop.dst_rtype;
  rq.reg_s2_req_0_uop_edge_inst = m.s2_req.uop.edge_inst;
  rq.reg_s2_req_0_uop_exc_cause = m.s2_req.uop.exc_cause;
  rq.reg_s2_req_0_uop_exception = m.s2_req.uop.exception;
  rq.reg_s2_req_0_uop_flush_on_commit = m.s2_req.uop.flush_on_commit;
  rq.reg_s2_req_0_uop_fp_single = m.s2_req.uop.fp_single;
  rq.reg_s2_req_0_uop_fp_val = m.s2_req.uop.fp_val;
  rq.reg_s2_req_0_uop_frs3_en = m.s2_req.uop.frs3_en;
  rq.reg_s2_req_0_uop_ftq_idx = m.s2_req.uop.ftq_idx;
  rq.reg_s2_req_0_uop_fu_code = m.s2_req.uop.fu_code;
  rq.reg_s2_req_0_uop_imm_packed = m.s2_req.uop.imm_packed;
  rq.reg_s2_req_0_uop_inst = m.s2_req.uop.inst;
  rq.reg_s2_req_0_uop_iq_type = m.s2_req.uop.iq_type;
  rq.reg_s2_req_0_uop_is_amo = m.s2_req.uop.is_amo;
  rq.reg_s2_req_0_uop_is_br = m.s2_req.uop.is_br;
  rq.reg_s2_req_0_uop_is_fence = m.s2_req.uop.is_fence;
  rq.reg_s2_req_0_uop_is_fencei = m.s2_req.uop.is_fencei;
  rq.reg_s2_req_0_uop_is_jal = m.s2_req.uop.is_jal;
  rq.reg_s2_req_0_uop_is_jalr = m.s2_req.uop.is_jalr;
  rq.reg_s2_req_0_uop_is_rvc = m.s2_req.uop.is_rvc;
  rq.reg_s2_req_0_uop_is_sfb = m.s2_req.uop.is_sfb;
  rq.reg_s2_req_0_uop_is_sys_pc2epc = m.s2_req.uop.is_sys_pc2epc;
  rq.reg_s2_req_0_uop_is_unique = m.s2_req.uop.is_unique;
  rq.reg_s2_req_0_uop_iw_p1_poisoned = m.s2_req.uop.iw_p1_poisoned;
  rq.reg_s2_req_0_uop_iw_p2_poisoned = m.s2_req.uop.iw_p2_poisoned;
  rq.reg_s2_req_0_uop_iw_state = m.s2_req.uop.iw_state;
  rq.reg_s2_req_0_uop_ldq_idx = m.s2_req.uop.ldq_idx;
  rq.reg_s2_req_0_uop_ldst = m.s2_req.uop.ldst;
  rq.reg_s2_req_0_uop_ldst_is_rs1 = m.s2_req.uop.ldst_is_rs1;
  rq.reg_s2_req_0_uop_ldst_val = m.s2_req.uop.ldst_val;
  rq.reg_s2_req_0_uop_lrs1 = m.s2_req.uop.lrs1;
  rq.reg_s2_req_0_uop_lrs1_rtype = m.s2_req.uop.lrs1_rtype;
  rq.reg_s2_req_0_uop_lrs2 = m.s2_req.uop.lrs2;
  rq.reg_s2_req_0_uop_lrs2_rtype = m.s2_req.uop.lrs2_rtype;
  rq.reg_s2_req_0_uop_lrs3 = m.s2_req.uop.lrs3;
  rq.reg_s2_req_0_uop_mem_cmd = m.s2_req.uop.mem_cmd;
  rq.reg_s2_req_0_uop_mem_signed = m.s2_req.uop.mem_signed;
  rq.reg_s2_req_0_uop_mem_size = m.s2_req.uop.mem_size;
  rq.reg_s2_req_0_uop_pc_lob = m.s2_req.uop.pc_lob;
  rq.reg_s2_req_0_uop_pdst = m.s2_req.uop.pdst;
  rq.reg_s2_req_0_uop_ppred = m.s2_req.uop.ppred;
  rq.reg_s2_req_0_uop_ppred_busy = m.s2_req.uop.ppred_busy;
  rq.reg_s2_req_0_uop_prs1 = m.s2_req.uop.prs1;
  rq.reg_s2_req_0_uop_prs1_busy = m.s2_req.uop.prs1_busy;
  rq.reg_s2_req_0_uop_prs2 = m.s2_req.uop.prs2;
  rq.reg_s2_req_0_uop_prs2_busy = m.s2_req.uop.prs2_busy;
  rq.reg_s2_req_0_uop_prs3 = m.s2_req.uop.prs3;
  rq.reg_s2_req_0_uop_prs3_busy = m.s2_req.uop.prs3_busy;
  rq.reg_s2_req_0_uop_rob_idx = m.s2_req.uop.rob_idx;
  rq.reg_s2_req_0_uop_rxq_idx = m.s2_req.uop.rxq_idx;
  rq.reg_s2_req_0_uop_stale_pdst = m.s2_req.uop.stale_pdst;
  rq.reg_s2_req_0_uop_stq_idx = m.s2_req.uop.stq_idx;
  rq.reg_s2_req_0_uop_taken = m.s2_req.uop.taken;
  rq.reg_s2_req_0_uop_uopc = m.s2_req.uop.uopc;
  rq.reg_s2_req_0_uop_uses_ldq = m.s2_req.uop.uses_ldq;
  rq.reg_s2_req_0_uop_uses_stq = m.s2_req.uop.uses_stq;
  rq.reg_s2_req_0_uop_xcpt_ae_if = m.s2_req.uop.xcpt_ae_if;
  rq.reg_s2_req_0_uop_xcpt_ma_if = m.s2_req.uop.xcpt_ma_if;
  rq.reg_s2_req_0_uop_xcpt_pf_if = m.s2_req.uop.xcpt_pf_if;
  rq.reg_s3_req_addr = m.s3_req.addr & 0xffffffffffull;
  rq.reg_s3_req_data = m.s3_req.data;
  rq.reg_s3_valid = m.s3_req.valid ? 1ull : 0ull;
  rq.reg_s3_way = m.s3_way & 0xfu;
  rq.reg_s4_req_addr = m.s4_req.addr & 0xffffffffffull;
  rq.reg_s4_req_data = m.s4_req.data;
  rq.reg_s4_valid = m.s4_req.valid ? 1ull : 0ull;
  rq.reg_s5_req_addr = m.s5_req.addr & 0xffffffffffull;
  rq.reg_s5_req_data = m.s5_req.data;
  rq.reg_s5_valid = m.s5_req.valid ? 1ull : 0ull;

  rq.reg_wb_acked = m.wb_acked ? 1ull : 0ull;
  rq.reg_wb_data_req_cnt = m.data_req_cnt & 0xfu;
  rq.reg_wb_r1_data_req_cnt = m.r1_data_req_cnt & 0xfu;
  rq.reg_wb_r1_data_req_fired = m.r1_data_req_fired ? 1ull : 0ull;
  rq.reg_wb_r2_data_req_cnt = m.r2_data_req_cnt & 0xfu;
  rq.reg_wb_r2_data_req_fired = m.r2_data_req_fired ? 1ull : 0ull;
  rq.reg_wb_req_idx = m.wb_req.idx & 63u;
  rq.reg_wb_req_param = m.wb_req.param & 7u;
  rq.reg_wb_req_tag = m.wb_req.tag & 0xfffffu;
  rq.reg_wb_req_voluntary = m.wb_req.voluntary ? 1ull : 0ull;
  rq.reg_wb_req_way_en = m.wb_req.way_en & 0xfu;
  rq.reg_wb_state = (unsigned)m.wb_state & 7u;
  for (unsigned i = 0; i < 8u; ++i) {
    if (i == 0) rq.reg_wb_wb_buffer_0 = m.wb_buffer.get_c<0>();
    if (i == 1) rq.reg_wb_wb_buffer_1 = m.wb_buffer.get_c<1>();
    if (i == 2) rq.reg_wb_wb_buffer_2 = m.wb_buffer.get_c<2>();
    if (i == 3) rq.reg_wb_wb_buffer_3 = m.wb_buffer.get_c<3>();
    if (i == 4) rq.reg_wb_wb_buffer_4 = m.wb_buffer.get_c<4>();
    if (i == 5) rq.reg_wb_wb_buffer_5 = m.wb_buffer.get_c<5>();
    if (i == 6) rq.reg_wb_wb_buffer_6 = m.wb_buffer.get_c<6>();
    if (i == 7) rq.reg_wb_wb_buffer_7 = m.wb_buffer.get_c<7>();
  }
}

// 6 slices for state check:
//   s==0: control/wb/prober/tl/lrsc/lfsr/s3..s5
//   s==1: s1_req (all uop fields) + s1_type/valid/way_en
//   s==2: s2_req (all uop fields) + s2_type/valid/meta/tag_match/nack
//   s==3: mem0..3[k] (all 4 ways x 512 entries via symbolic index k!) + data_ridx + mem0..3_rd0
//   s==4: mem4[k] (64x88b tag array via symbolic index k!) + meta_rst_cnt + meta_read_en + mem4_rd0
static inline void formal_check_state_slice(const BoomNonBlockingDCache_glue::Q& m, const Rtl_BoomNonBlockingDCache_glue::State& rq, int s) {
  if (s == 0) {
    FORMAL_ASSERT(rq.reg_beatsLeft == m.beatsLeft);
    FORMAL_ASSERT(rq.reg_io_lsu_perf_release_counter == m.beatsLeft);
    FORMAL_ASSERT(rq.reg_io_lsu_perf_acquire_counter == m.acquire_beats);
    FORMAL_ASSERT(rq.reg_state_0 == (m.c_wb ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_state_1 == (m.c_probe ? 1ull : 0ull));
    FORMAL_ASSERT(!(m.c_wb && m.c_probe));
    FORMAL_ASSERT(!(m.beatsLeft != 0u && !m.c_wb));
    FORMAL_ASSERT(rq.reg_lrsc_addr == (m.lrsc_addr & 0x3ffffffffull));
    FORMAL_ASSERT(rq.reg_lrsc_count == (m.lrsc_count & 0x7full));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_0 == ((m.replacer_lfsr >> 0) & 1ull));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_1 == ((m.replacer_lfsr >> 1) & 1ull));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_2 == ((m.replacer_lfsr >> 2) & 1ull));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_3 == ((m.replacer_lfsr >> 3) & 1ull));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_4 == ((m.replacer_lfsr >> 4) & 1ull));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_5 == ((m.replacer_lfsr >> 5) & 1ull));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_6 == ((m.replacer_lfsr >> 6) & 1ull));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_7 == ((m.replacer_lfsr >> 7) & 1ull));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_8 == ((m.replacer_lfsr >> 8) & 1ull));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_9 == ((m.replacer_lfsr >> 9) & 1ull));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_10 == ((m.replacer_lfsr >> 10) & 1ull));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_11 == ((m.replacer_lfsr >> 11) & 1ull));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_12 == ((m.replacer_lfsr >> 12) & 1ull));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_13 == ((m.replacer_lfsr >> 13) & 1ull));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_14 == ((m.replacer_lfsr >> 14) & 1ull));
    FORMAL_ASSERT(rq.reg_lfsr_prng_state_15 == ((m.replacer_lfsr >> 15) & 1ull));
    FORMAL_ASSERT(rq.reg_prober_old_coh_state == (m.prober_old_coh & 3u));
    FORMAL_ASSERT(rq.reg_prober_req_address == m.prober_req.address);
    FORMAL_ASSERT(rq.reg_prober_req_param == (m.prober_req.param & 3u));
    FORMAL_ASSERT(rq.reg_prober_req_size == (m.prober_req.size & 0xfu));
    FORMAL_ASSERT(rq.reg_prober_req_source == (m.prober_req.source & 3u));
    FORMAL_ASSERT(rq.reg_prober_state == ((unsigned)m.prober_state & 0xfu));
    FORMAL_ASSERT(rq.reg_prober_way_en == (m.prober_way_en & 0xfu));
    FORMAL_ASSERT(rq.reg_wb_acked == (m.wb_acked ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_wb_data_req_cnt == (m.data_req_cnt & 0xfu));
    FORMAL_ASSERT(rq.reg_wb_r1_data_req_cnt == (m.r1_data_req_cnt & 0xfu));
    FORMAL_ASSERT(rq.reg_wb_r1_data_req_fired == (m.r1_data_req_fired ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_wb_r2_data_req_cnt == (m.r2_data_req_cnt & 0xfu));
    FORMAL_ASSERT(rq.reg_wb_r2_data_req_fired == (m.r2_data_req_fired ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_wb_req_idx == (m.wb_req.idx & 63u));
    FORMAL_ASSERT(rq.reg_wb_req_param == (m.wb_req.param & 7u));
    FORMAL_ASSERT(rq.reg_wb_req_tag == (m.wb_req.tag & 0xfffffu));
    FORMAL_ASSERT(rq.reg_wb_req_voluntary == (m.wb_req.voluntary ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_wb_req_way_en == (m.wb_req.way_en & 0xfu));
    FORMAL_ASSERT(rq.reg_wb_state == ((unsigned)m.wb_state & 7u));
    if (m.wb_state != BoomNonBlockingDCache_glue::Q::wb_fill_buffer) {
      FORMAL_ASSERT(!m.r1_data_req_fired && !m.r2_data_req_fired);
    } else {
      FORMAL_ASSERT(m.data_req_cnt <= 8u);
      if (m.r1_data_req_fired) {
        FORMAL_ASSERT(m.r1_data_req_cnt < m.data_req_cnt && m.r1_data_req_cnt < 8u);
        FORMAL_ASSERT(m.s1_type == BoomNonBlockingDCache_glue::Q::t_wb && m.s1_way_en == m.wb_req.way_en);
      }
      if (m.r2_data_req_fired) {
        FORMAL_ASSERT(m.r2_data_req_cnt < m.data_req_cnt && m.r2_data_req_cnt < 8u);
        if (m.r2_data_req_cnt == 7u) FORMAL_ASSERT(!m.r1_data_req_fired && m.data_req_cnt == 8u);
        FORMAL_ASSERT(m.s2_type == BoomNonBlockingDCache_glue::Q::t_wb && m.s2_tag_match_way == m.wb_req.way_en);
      }
    }
    FORMAL_ASSERT(rq.reg_wb_wb_buffer_0 == m.wb_buffer.get_c<0>());
    FORMAL_ASSERT(rq.reg_wb_wb_buffer_1 == m.wb_buffer.get_c<1>());
    FORMAL_ASSERT(rq.reg_wb_wb_buffer_2 == m.wb_buffer.get_c<2>());
    FORMAL_ASSERT(rq.reg_wb_wb_buffer_3 == m.wb_buffer.get_c<3>());
    FORMAL_ASSERT(rq.reg_wb_wb_buffer_4 == m.wb_buffer.get_c<4>());
    FORMAL_ASSERT(rq.reg_wb_wb_buffer_5 == m.wb_buffer.get_c<5>());
    FORMAL_ASSERT(rq.reg_wb_wb_buffer_6 == m.wb_buffer.get_c<6>());
    FORMAL_ASSERT(rq.reg_wb_wb_buffer_7 == m.wb_buffer.get_c<7>());
    FORMAL_ASSERT(rq.reg_s3_valid == (m.s3_req.valid ? 1ull : 0ull));
    if (m.s3_req.valid) {
      FORMAL_ASSERT(rq.reg_s3_req_addr == (m.s3_req.addr & 0xffffffffffull));
      FORMAL_ASSERT(rq.reg_s3_req_data == m.s3_req.data);
      FORMAL_ASSERT(rq.reg_s3_way == (m.s3_way & 0xfu));
    }
    FORMAL_ASSERT(rq.reg_s4_valid == (m.s4_req.valid ? 1ull : 0ull));
    if (m.s4_req.valid) {
      FORMAL_ASSERT(rq.reg_s4_req_addr == (m.s4_req.addr & 0xffffffffffull));
      FORMAL_ASSERT(rq.reg_s4_req_data == m.s4_req.data);
    }
    FORMAL_ASSERT(rq.reg_s5_valid == (m.s5_req.valid ? 1ull : 0ull));
    if (m.s5_req.valid) {
      FORMAL_ASSERT(rq.reg_s5_req_addr == (m.s5_req.addr & 0xffffffffffull));
      FORMAL_ASSERT(rq.reg_s5_req_data == m.s5_req.data);
    }
  } else if (s == 1) {
    FORMAL_ASSERT(rq.reg_s1_valid_REG == (m.s1_valid ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s1_type == ((unsigned)m.s1_type & 7u));
    FORMAL_ASSERT(rq.reg_s1_send_resp_or_nack_0 == (m.s1_send_resp_or_nack ? 1ull : 0ull));
    if (m.s1_type == BoomNonBlockingDCache_glue::Q::t_wb) FORMAL_ASSERT(rq.reg_s1_wb_way_en == (m.s1_way_en & 0xfu));
    if (m.s1_type == BoomNonBlockingDCache_glue::Q::t_mshr_meta_read) FORMAL_ASSERT(rq.reg_s1_mshr_meta_read_way_en == (m.s1_way_en & 0xfu));
    if (m.s1_type == BoomNonBlockingDCache_glue::Q::t_replay) FORMAL_ASSERT(rq.reg_s1_replay_way_en == (m.s1_way_en & 0xfu));
    FORMAL_ASSERT(rq.reg_s1_req_0_addr == (m.s1_req.addr & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_s1_req_0_data == m.s1_req.data);
    FORMAL_ASSERT(rq.reg_s1_req_0_is_hella == (m.s1_req.is_hella ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_bp_debug_if == (rtlc::u64)m.s1_req.uop.bp_debug_if);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_bp_xcpt_if == (rtlc::u64)m.s1_req.uop.bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_br_mask == (rtlc::u64)m.s1_req.uop.br_mask);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_br_tag == (rtlc::u64)m.s1_req.uop.br_tag);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_bypassable == (rtlc::u64)m.s1_req.uop.bypassable);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_csr_addr == (rtlc::u64)m.s1_req.uop.csr_addr);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ctrl_br_type == (rtlc::u64)m.s1_req.uop.ctrl_br_type);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ctrl_csr_cmd == (rtlc::u64)m.s1_req.uop.ctrl_csr_cmd);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ctrl_fcn_dw == (rtlc::u64)m.s1_req.uop.ctrl_fcn_dw);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ctrl_imm_sel == (rtlc::u64)m.s1_req.uop.ctrl_imm_sel);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ctrl_is_load == (rtlc::u64)m.s1_req.uop.ctrl_is_load);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ctrl_is_sta == (rtlc::u64)m.s1_req.uop.ctrl_is_sta);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ctrl_is_std == (rtlc::u64)m.s1_req.uop.ctrl_is_std);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ctrl_op1_sel == (rtlc::u64)m.s1_req.uop.ctrl_op1_sel);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ctrl_op2_sel == (rtlc::u64)m.s1_req.uop.ctrl_op2_sel);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ctrl_op_fcn == (rtlc::u64)m.s1_req.uop.ctrl_op_fcn);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_debug_fsrc == (rtlc::u64)m.s1_req.uop.debug_fsrc);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_debug_inst == (rtlc::u64)m.s1_req.uop.debug_inst);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_debug_pc == (rtlc::u64)m.s1_req.uop.debug_pc);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_debug_tsrc == (rtlc::u64)m.s1_req.uop.debug_tsrc);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_dst_rtype == (rtlc::u64)m.s1_req.uop.dst_rtype);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_edge_inst == (rtlc::u64)m.s1_req.uop.edge_inst);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_exc_cause == (rtlc::u64)m.s1_req.uop.exc_cause);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_exception == (rtlc::u64)m.s1_req.uop.exception);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_flush_on_commit == (rtlc::u64)m.s1_req.uop.flush_on_commit);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_fp_single == (rtlc::u64)m.s1_req.uop.fp_single);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_fp_val == (rtlc::u64)m.s1_req.uop.fp_val);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_frs3_en == (rtlc::u64)m.s1_req.uop.frs3_en);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ftq_idx == (rtlc::u64)m.s1_req.uop.ftq_idx);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_fu_code == (rtlc::u64)m.s1_req.uop.fu_code);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_imm_packed == (rtlc::u64)m.s1_req.uop.imm_packed);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_inst == (rtlc::u64)m.s1_req.uop.inst);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_iq_type == (rtlc::u64)m.s1_req.uop.iq_type);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_is_amo == (rtlc::u64)m.s1_req.uop.is_amo);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_is_br == (rtlc::u64)m.s1_req.uop.is_br);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_is_fence == (rtlc::u64)m.s1_req.uop.is_fence);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_is_fencei == (rtlc::u64)m.s1_req.uop.is_fencei);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_is_jal == (rtlc::u64)m.s1_req.uop.is_jal);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_is_jalr == (rtlc::u64)m.s1_req.uop.is_jalr);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_is_rvc == (rtlc::u64)m.s1_req.uop.is_rvc);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_is_sfb == (rtlc::u64)m.s1_req.uop.is_sfb);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_is_sys_pc2epc == (rtlc::u64)m.s1_req.uop.is_sys_pc2epc);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_is_unique == (rtlc::u64)m.s1_req.uop.is_unique);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_iw_p1_poisoned == (rtlc::u64)m.s1_req.uop.iw_p1_poisoned);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_iw_p2_poisoned == (rtlc::u64)m.s1_req.uop.iw_p2_poisoned);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_iw_state == (rtlc::u64)m.s1_req.uop.iw_state);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ldq_idx == (rtlc::u64)m.s1_req.uop.ldq_idx);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ldst == (rtlc::u64)m.s1_req.uop.ldst);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ldst_is_rs1 == (rtlc::u64)m.s1_req.uop.ldst_is_rs1);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ldst_val == (rtlc::u64)m.s1_req.uop.ldst_val);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_lrs1 == (rtlc::u64)m.s1_req.uop.lrs1);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_lrs1_rtype == (rtlc::u64)m.s1_req.uop.lrs1_rtype);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_lrs2 == (rtlc::u64)m.s1_req.uop.lrs2);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_lrs2_rtype == (rtlc::u64)m.s1_req.uop.lrs2_rtype);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_lrs3 == (rtlc::u64)m.s1_req.uop.lrs3);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_mem_cmd == (rtlc::u64)m.s1_req.uop.mem_cmd);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_mem_signed == (rtlc::u64)m.s1_req.uop.mem_signed);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_mem_size == (rtlc::u64)m.s1_req.uop.mem_size);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_pc_lob == (rtlc::u64)m.s1_req.uop.pc_lob);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_pdst == (rtlc::u64)m.s1_req.uop.pdst);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ppred == (rtlc::u64)m.s1_req.uop.ppred);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_ppred_busy == (rtlc::u64)m.s1_req.uop.ppred_busy);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_prs1 == (rtlc::u64)m.s1_req.uop.prs1);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_prs1_busy == (rtlc::u64)m.s1_req.uop.prs1_busy);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_prs2 == (rtlc::u64)m.s1_req.uop.prs2);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_prs2_busy == (rtlc::u64)m.s1_req.uop.prs2_busy);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_prs3 == (rtlc::u64)m.s1_req.uop.prs3);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_prs3_busy == (rtlc::u64)m.s1_req.uop.prs3_busy);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_rob_idx == (rtlc::u64)m.s1_req.uop.rob_idx);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_rxq_idx == (rtlc::u64)m.s1_req.uop.rxq_idx);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_stale_pdst == (rtlc::u64)m.s1_req.uop.stale_pdst);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_stq_idx == (rtlc::u64)m.s1_req.uop.stq_idx);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_taken == (rtlc::u64)m.s1_req.uop.taken);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_uopc == (rtlc::u64)m.s1_req.uop.uopc);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_uses_ldq == (rtlc::u64)m.s1_req.uop.uses_ldq);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_uses_stq == (rtlc::u64)m.s1_req.uop.uses_stq);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_xcpt_ae_if == (rtlc::u64)m.s1_req.uop.xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_xcpt_ma_if == (rtlc::u64)m.s1_req.uop.xcpt_ma_if);
    FORMAL_ASSERT(rq.reg_s1_req_0_uop_xcpt_pf_if == (rtlc::u64)m.s1_req.uop.xcpt_pf_if);
    if (m.s1_valid && m.s1_type == BoomNonBlockingDCache_glue::Q::t_lsu) FORMAL_ASSERT(m.data_read_en == 0xfu);
    if (m.s1_valid && (m.s1_type == BoomNonBlockingDCache_glue::Q::t_replay || m.s1_type == BoomNonBlockingDCache_glue::Q::t_wb)) FORMAL_ASSERT((m.data_read_en & m.s1_way_en) == m.s1_way_en);
    if (m.wb_state == BoomNonBlockingDCache_glue::Q::wb_fill_buffer && m.r1_data_req_fired) FORMAL_ASSERT((m.data_read_en & m.wb_req.way_en) == m.wb_req.way_en);
  } else if (s == 2) {
    FORMAL_ASSERT(rq.reg_s2_valid_REG == (m.s2_valid ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s2_type == ((unsigned)m.s2_type & 7u));
    FORMAL_ASSERT(rq.reg_s2_send_nack_REG == (m.s2_send_resp_or_nack ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s2_send_resp_REG == (m.s2_send_resp_or_nack ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s2_nack_hit_0 == (m.s2_nack_hit ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s2_lr_REG == (m.s2_nack_hit ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s2_sc_REG == (m.s2_nack_hit ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s2_wb_idx_matches_0 == (m.s2_wb_idx_matches ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s2_tag_match_way_0 == (m.s2_tag_match_way & 0xfu));
    FORMAL_ASSERT(rq.reg_s2_replaced_way_en_REG == (m.s2_replaced_way & 3u));
    FORMAL_ASSERT(rq.reg_mshrs_io_meta_resp_bits_REG_0_coh_state == (m.s2_meta.way[0].coh & 3u));
    FORMAL_ASSERT(rq.reg_mshrs_io_meta_resp_bits_REG_1_coh_state == (m.s2_meta.way[1].coh & 3u));
    FORMAL_ASSERT(rq.reg_mshrs_io_meta_resp_bits_REG_2_coh_state == (m.s2_meta.way[2].coh & 3u));
    FORMAL_ASSERT(rq.reg_mshrs_io_meta_resp_bits_REG_3_coh_state == (m.s2_meta.way[3].coh & 3u));
    FORMAL_ASSERT(rq.reg_s2_hit_state_REG_state   == (m.s2_meta.way[0].coh & 3u));
    FORMAL_ASSERT(rq.reg_s2_hit_state_REG_1_state == (m.s2_meta.way[1].coh & 3u));
    FORMAL_ASSERT(rq.reg_s2_hit_state_REG_2_state == (m.s2_meta.way[2].coh & 3u));
    FORMAL_ASSERT(rq.reg_s2_hit_state_REG_3_state == (m.s2_meta.way[3].coh & 3u));
    FORMAL_ASSERT(rq.reg_s2_repl_meta_REG_coh_state   == (m.s2_meta.way[0].coh & 3u));
    FORMAL_ASSERT(rq.reg_s2_repl_meta_REG_tag         == (m.s2_meta.way[0].tag & 0xfffffu));
    FORMAL_ASSERT(rq.reg_s2_repl_meta_REG_1_coh_state == (m.s2_meta.way[1].coh & 3u));
    FORMAL_ASSERT(rq.reg_s2_repl_meta_REG_1_tag       == (m.s2_meta.way[1].tag & 0xfffffu));
    FORMAL_ASSERT(rq.reg_s2_repl_meta_REG_2_coh_state == (m.s2_meta.way[2].coh & 3u));
    FORMAL_ASSERT(rq.reg_s2_repl_meta_REG_2_tag       == (m.s2_meta.way[2].tag & 0xfffffu));
    FORMAL_ASSERT(rq.reg_s2_repl_meta_REG_3_coh_state == (m.s2_meta.way[3].coh & 3u));
    FORMAL_ASSERT(rq.reg_s2_repl_meta_REG_3_tag       == (m.s2_meta.way[3].tag & 0xfffffu));
    FORMAL_ASSERT(rq.reg_s2_req_0_addr == (m.s2_req.addr & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_s2_req_0_data == m.s2_req.data);
    FORMAL_ASSERT(rq.reg_s2_req_0_is_hella == (m.s2_req.is_hella ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_bp_debug_if == (rtlc::u64)m.s2_req.uop.bp_debug_if);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_bp_xcpt_if == (rtlc::u64)m.s2_req.uop.bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_br_mask == (rtlc::u64)m.s2_req.uop.br_mask);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_br_tag == (rtlc::u64)m.s2_req.uop.br_tag);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_bypassable == (rtlc::u64)m.s2_req.uop.bypassable);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_csr_addr == (rtlc::u64)m.s2_req.uop.csr_addr);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ctrl_br_type == (rtlc::u64)m.s2_req.uop.ctrl_br_type);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ctrl_csr_cmd == (rtlc::u64)m.s2_req.uop.ctrl_csr_cmd);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ctrl_fcn_dw == (rtlc::u64)m.s2_req.uop.ctrl_fcn_dw);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ctrl_imm_sel == (rtlc::u64)m.s2_req.uop.ctrl_imm_sel);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ctrl_is_load == (rtlc::u64)m.s2_req.uop.ctrl_is_load);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ctrl_is_sta == (rtlc::u64)m.s2_req.uop.ctrl_is_sta);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ctrl_is_std == (rtlc::u64)m.s2_req.uop.ctrl_is_std);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ctrl_op1_sel == (rtlc::u64)m.s2_req.uop.ctrl_op1_sel);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ctrl_op2_sel == (rtlc::u64)m.s2_req.uop.ctrl_op2_sel);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ctrl_op_fcn == (rtlc::u64)m.s2_req.uop.ctrl_op_fcn);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_debug_fsrc == (rtlc::u64)m.s2_req.uop.debug_fsrc);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_debug_inst == (rtlc::u64)m.s2_req.uop.debug_inst);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_debug_pc == (rtlc::u64)m.s2_req.uop.debug_pc);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_debug_tsrc == (rtlc::u64)m.s2_req.uop.debug_tsrc);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_dst_rtype == (rtlc::u64)m.s2_req.uop.dst_rtype);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_edge_inst == (rtlc::u64)m.s2_req.uop.edge_inst);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_exc_cause == (rtlc::u64)m.s2_req.uop.exc_cause);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_exception == (rtlc::u64)m.s2_req.uop.exception);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_flush_on_commit == (rtlc::u64)m.s2_req.uop.flush_on_commit);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_fp_single == (rtlc::u64)m.s2_req.uop.fp_single);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_fp_val == (rtlc::u64)m.s2_req.uop.fp_val);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_frs3_en == (rtlc::u64)m.s2_req.uop.frs3_en);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ftq_idx == (rtlc::u64)m.s2_req.uop.ftq_idx);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_fu_code == (rtlc::u64)m.s2_req.uop.fu_code);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_imm_packed == (rtlc::u64)m.s2_req.uop.imm_packed);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_inst == (rtlc::u64)m.s2_req.uop.inst);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_iq_type == (rtlc::u64)m.s2_req.uop.iq_type);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_is_amo == (rtlc::u64)m.s2_req.uop.is_amo);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_is_br == (rtlc::u64)m.s2_req.uop.is_br);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_is_fence == (rtlc::u64)m.s2_req.uop.is_fence);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_is_fencei == (rtlc::u64)m.s2_req.uop.is_fencei);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_is_jal == (rtlc::u64)m.s2_req.uop.is_jal);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_is_jalr == (rtlc::u64)m.s2_req.uop.is_jalr);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_is_rvc == (rtlc::u64)m.s2_req.uop.is_rvc);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_is_sfb == (rtlc::u64)m.s2_req.uop.is_sfb);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_is_sys_pc2epc == (rtlc::u64)m.s2_req.uop.is_sys_pc2epc);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_is_unique == (rtlc::u64)m.s2_req.uop.is_unique);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_iw_p1_poisoned == (rtlc::u64)m.s2_req.uop.iw_p1_poisoned);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_iw_p2_poisoned == (rtlc::u64)m.s2_req.uop.iw_p2_poisoned);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_iw_state == (rtlc::u64)m.s2_req.uop.iw_state);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ldq_idx == (rtlc::u64)m.s2_req.uop.ldq_idx);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ldst == (rtlc::u64)m.s2_req.uop.ldst);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ldst_is_rs1 == (rtlc::u64)m.s2_req.uop.ldst_is_rs1);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ldst_val == (rtlc::u64)m.s2_req.uop.ldst_val);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_lrs1 == (rtlc::u64)m.s2_req.uop.lrs1);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_lrs1_rtype == (rtlc::u64)m.s2_req.uop.lrs1_rtype);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_lrs2 == (rtlc::u64)m.s2_req.uop.lrs2);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_lrs2_rtype == (rtlc::u64)m.s2_req.uop.lrs2_rtype);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_lrs3 == (rtlc::u64)m.s2_req.uop.lrs3);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_mem_cmd == (rtlc::u64)m.s2_req.uop.mem_cmd);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_mem_signed == (rtlc::u64)m.s2_req.uop.mem_signed);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_mem_size == (rtlc::u64)m.s2_req.uop.mem_size);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_pc_lob == (rtlc::u64)m.s2_req.uop.pc_lob);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_pdst == (rtlc::u64)m.s2_req.uop.pdst);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ppred == (rtlc::u64)m.s2_req.uop.ppred);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_ppred_busy == (rtlc::u64)m.s2_req.uop.ppred_busy);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_prs1 == (rtlc::u64)m.s2_req.uop.prs1);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_prs1_busy == (rtlc::u64)m.s2_req.uop.prs1_busy);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_prs2 == (rtlc::u64)m.s2_req.uop.prs2);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_prs2_busy == (rtlc::u64)m.s2_req.uop.prs2_busy);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_prs3 == (rtlc::u64)m.s2_req.uop.prs3);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_prs3_busy == (rtlc::u64)m.s2_req.uop.prs3_busy);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_rob_idx == (rtlc::u64)m.s2_req.uop.rob_idx);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_rxq_idx == (rtlc::u64)m.s2_req.uop.rxq_idx);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_stale_pdst == (rtlc::u64)m.s2_req.uop.stale_pdst);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_stq_idx == (rtlc::u64)m.s2_req.uop.stq_idx);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_taken == (rtlc::u64)m.s2_req.uop.taken);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_uopc == (rtlc::u64)m.s2_req.uop.uopc);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_uses_ldq == (rtlc::u64)m.s2_req.uop.uses_ldq);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_uses_stq == (rtlc::u64)m.s2_req.uop.uses_stq);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_xcpt_ae_if == (rtlc::u64)m.s2_req.uop.xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_xcpt_ma_if == (rtlc::u64)m.s2_req.uop.xcpt_ma_if);
    FORMAL_ASSERT(rq.reg_s2_req_0_uop_xcpt_pf_if == (rtlc::u64)m.s2_req.uop.xcpt_pf_if);
  } else if (s == 3) {
    FORMAL_ASSERT(rq.reg_data_array_0_0_ext__R0_addr_d0 == (m.data_ridx & 511u));
    FORMAL_ASSERT(rq.reg_data_array_1_0_ext__R0_addr_d0 == (m.data_ridx & 511u));
    FORMAL_ASSERT(rq.reg_data_array_2_0_ext__R0_addr_d0 == (m.data_ridx & 511u));
    FORMAL_ASSERT(rq.reg_data_array_3_0_ext__R0_addr_d0 == (m.data_ridx & 511u));
    unsigned _k = nondet_ushort() & 511u;
    FORMAL_ASSERT(rq.mem0[_k] == m.data_w0.read(_k));
    FORMAL_ASSERT(rq.mem1[_k] == m.data_w1.read(_k));
    FORMAL_ASSERT(rq.mem2[_k] == m.data_w2.read(_k));
    FORMAL_ASSERT(rq.mem3[_k] == m.data_w3.read(_k));
    // Check mem0..3_rd0 whenever valid data read occurred
    bool s2_check_all = m.s2_valid && m.s2_type == BoomNonBlockingDCache_glue::Q::t_lsu;
    bool s2_check_way = (m.s2_valid && (m.s2_type == BoomNonBlockingDCache_glue::Q::t_replay || m.s2_type == BoomNonBlockingDCache_glue::Q::t_wb)) || (m.wb_state == BoomNonBlockingDCache_glue::Q::wb_fill_buffer && m.r2_data_req_fired);
    if (s2_check_all || (s2_check_way && (m.s2_tag_match_way & 1u))) FORMAL_ASSERT(rq.mem0_rd0 == m.s2_data.way[0]);
    if (s2_check_all || (s2_check_way && (m.s2_tag_match_way & 2u))) FORMAL_ASSERT(rq.mem1_rd0 == m.s2_data.way[1]);
    if (s2_check_all || (s2_check_way && (m.s2_tag_match_way & 4u))) FORMAL_ASSERT(rq.mem2_rd0 == m.s2_data.way[2]);
    if (s2_check_all || (s2_check_way && (m.s2_tag_match_way & 8u))) FORMAL_ASSERT(rq.mem3_rd0 == m.s2_data.way[3]);
  } else if (s == 4) {
    FORMAL_ASSERT(rq.reg_meta_0_rst_cnt == m.meta_rst_cnt && m.meta_rst_cnt <= 64u);
    FORMAL_ASSERT(((rq.reg_meta_0_tag_array_ext__RW0_ren_d0 & ~rq.reg_meta_0_tag_array_ext__RW0_rmode_d0) & 1u) == (m.meta_read_en ? 1ull : 0ull));
    if (m.meta_read_en) {
      FORMAL_ASSERT((rq.mem4_rd0 & rtlc::mask128(88)) == (m.meta.read(m.meta_ridx & 63u) & rtlc::mask128(88)));
    }
    unsigned _m = nondet_uchar() & 63u;
    FORMAL_ASSERT((rq.mem4[_m] & rtlc::mask128(88)) == (m.meta.read(_m) & rtlc::mask128(88)));
  }
}

static inline void formal_check_state_equiv(const BoomNonBlockingDCache_glue::Q& m, const Rtl_BoomNonBlockingDCache_glue::State& rq) {
  for (int s = 0; s < 5; ++s) formal_check_state_slice(m, rq, s);
}

