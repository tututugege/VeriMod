// 1-Cycle Inductive SEC State Map for BOOM BoomFrontend_glue (exact 4x512x64b ICache data + 64x80b ICache tag + 32-entry RAS + 16-entry FetchBuffer).
#ifndef FORMAL_ASSUME
#define FORMAL_ASSUME(x) __ESBMC_assume(x)
#endif
#ifndef FORMAL_ASSERT
#define FORMAL_ASSERT(x) __ESBMC_assert((x), #x)
#endif

static inline rtlc::u128 fe_nondet_u120() {
  rtlc::u128 lo = nondet_ullong();
  rtlc::u128 hi = nondet_ullong() & 0xffffffffffffffull;
  return lo | (hi << 64);
}
static inline BoomFrontend_glue::Q::GlobalHistory fe_nondet_ghist() {
  return {
    nondet_ullong(),
    (nondet_uchar() & 1u) != 0,
    (nondet_uchar() & 1u) != 0,
    (nondet_uchar() & 1u) != 0,
    nondet_uchar() & 31u
  };
}
static inline BoomFrontend_glue::Q::FbUop fe_nondet_fbuop() {
  BoomFrontend_glue::Q::FbUop u{};
  u.debug_pc = nondet_ullong() & 0xffffffffffull;
  u.inst = nondet_uint();
  u.debug_inst = nondet_uint();
  u.ftq_idx = nondet_uchar() & 31u;
  u.pc_lob = nondet_uchar() & 63u;
  u.debug_fsrc = nondet_uchar() & 3u;
  u.is_rvc = (nondet_uchar() & 1u) != 0;
  u.is_sfb = false;
  u.edge_inst = (nondet_uchar() & 1u) != 0;
  u.taken = (nondet_uchar() & 1u) != 0;
  u.xcpt_pf_if = (nondet_uchar() & 1u) != 0;
  u.xcpt_ae_if = (nondet_uchar() & 1u) != 0;
  u.bp_debug_if = false;
  u.bp_xcpt_if = false;
  return u;
}

static inline void fe_pack_f3(rtlc::BV<187>& b, const BoomFrontend_glue::Q::FrontendResp& r) {
  b = rtlc::BV<187>{};
  b.set(147, 40, r.pc);
  b.set(83, 64, r.data);
  b.set(79, 4, r.mask);
  b.set(78, 1, r.pf ? 1ull : 0ull);
  b.set(76, 1, r.ae ? 1ull : 0ull);
  b.set(12, 64, r.ghist.old_history);
  b.set(11, 1, r.ghist.current_saw_branch_not_taken ? 1ull : 0ull);
  b.set(10, 1, r.ghist.new_saw_branch_not_taken ? 1ull : 0ull);
  b.set(9, 1, r.ghist.new_saw_branch_taken ? 1ull : 0ull);
  b.set(4, 5, r.ghist.ras_idx);
  b.set(2, 2, r.fsrc);
}

static inline void fe_pack_f3_bpd(rtlc::BV<337>& b, const BoomFrontend_glue::Q::Prediction& p) {
  b = rtlc::BV<337>{};
  b.set(1, 64, (rtlc::u64)p.meta);
  b.set(65, 56, (rtlc::u64)(p.meta >> 64));
  for (unsigned i = 0; i < 4u; ++i) {
    unsigned off = 121u + 44u * i;
    b.set(off, 40, p.target[i]);
    b.set(off + 40u, 1, (p.valid >> i) & 1u);
    b.set(off + 41u, 1, (p.jal >> i) & 1u);
    b.set(off + 42u, 1, (p.br >> i) & 1u);
    b.set(off + 43u, 1, (p.taken >> i) & 1u);
  }
}

static inline void fe_pack_f4(rtlc::BV<683>& b, const BoomFrontend_glue::Q::FetchBundle& f) {
  b = rtlc::BV<683>{};
  b.set(643, 40, f.pc);
  b.set(602, 1, f.edge_inst ? 1ull : 0ull);
  b.set(474, 32, f.insts[0]);
  b.set(506, 32, f.insts[1]);
  b.set(538, 32, f.insts[2]);
  b.set(570, 32, f.insts[3]);
  b.set(346, 32, f.exp_insts[0]);
  b.set(378, 32, f.exp_insts[1]);
  b.set(410, 32, f.exp_insts[2]);
  b.set(442, 32, f.exp_insts[3]);
  b.set(342, 4, f.sfbs);
  b.set(285, 1, f.cfi_valid ? 1ull : 0ull);
  b.set(283, 2, f.cfi_idx);
  b.set(280, 3, f.cfi_type);
  b.set(279, 1, f.cfi_is_call ? 1ull : 0ull);
  b.set(278, 1, f.cfi_is_ret ? 1ull : 0ull);
  b.set(237, 40, f.ras_top);
  b.set(228, 4, f.mask);
  b.set(224, 4, f.br_mask);
  b.set(160, 64, f.ghist.old_history);
  b.set(159, 1, f.ghist.current_saw_branch_not_taken ? 1ull : 0ull);
  b.set(158, 1, f.ghist.new_saw_branch_not_taken ? 1ull : 0ull);
  b.set(157, 1, f.ghist.new_saw_branch_taken ? 1ull : 0ull);
  b.set(152, 5, f.ghist.ras_idx);
  b.set(150, 1, f.pf ? 1ull : 0ull);
  b.set(149, 1, f.ae ? 1ull : 0ull);
  b.set(4, 64, (rtlc::u64)f.meta);
  b.set(68, 56, (rtlc::u64)(f.meta >> 64));
  b.set(2, 2, f.fsrc);
}

static inline void fe_pack_btbc(rtlc::BV<281>& b, const BoomFrontend_glue::Q::BtbCorrection& c) {
  b = rtlc::BV<281>{};
  b.set(0, 64, (rtlc::u64)c.meta);
  b.set(64, 56, (rtlc::u64)(c.meta >> 64));
  b.set(160, 64, c.history);
  b.set(235, 40, c.pc);
  b.set(275, 4, c.mispredicts);
}

struct FeArr512 { uint64_t v[512]; };
struct FeArr64  { rtlc::u128 v[64]; };

static inline void formal_nondet_state(BoomFrontend_glue::Q& _mq) {
  BoomFrontend_glue::Q mq{};
  mq.prev_reset = (nondet_uchar() & 1u) != 0;
  mq.s1_is_sfence = (nondet_uchar() & 1u) != 0;
  mq.sfence_valid = (nondet_uchar() & 1u) != 0;
  mq.sfence_rs1 = (nondet_uchar() & 1u) != 0;
  mq.sfence_rs2 = (nondet_uchar() & 1u) != 0;
  mq.sfence_addr = nondet_ullong() & 0x7fffffffffull;

  mq.s1 = {nondet_ullong() & 0xffffffffffull, fe_nondet_ghist(), (nondet_uchar() & 1u) != 0, (nondet_uchar() & 1u) != 0};
  mq.s2 = {nondet_ullong() & 0xffffffffffull, fe_nondet_ghist(), (nondet_uchar() & 1u) != 0, (nondet_uchar() & 1u) != 0};
  mq.s1_replay_resp = {nondet_uint(), (nondet_uchar() & 1u) != 0, (nondet_uchar() & 1u) != 0};
  mq.s2_tlb_resp = {nondet_uint(), (nondet_uchar() & 1u) != 0, (nondet_uchar() & 1u) != 0};
  mq.s2_tlb_miss = (nondet_uchar() & 1u) != 0;

  mq.f3 = {nondet_ullong() & 0xffffffffffull, nondet_ullong(), fe_nondet_ghist(), nondet_uchar() & 0xfu, nondet_uchar() & 3u, (nondet_uchar() & 1u) != 0, (nondet_uchar() & 1u) != 0};
  mq.f3_bpd_resp.br = nondet_uchar() & 0xfu;
  mq.f3_bpd_resp.jal = nondet_uchar() & 0xfu;
  mq.f3_bpd_resp.taken = nondet_uchar() & 0xfu;
  mq.f3_bpd_resp.valid = nondet_uchar() & 0xfu;
  for (unsigned i = 0; i < 4u; ++i) mq.f3_bpd_resp.target[i] = nondet_ullong() & 0xffffffffffull;
  mq.f3_bpd_resp.meta = fe_nondet_u120();

  mq.f4.pc = nondet_ullong() & 0xffffffffffull;
  mq.f4.ras_top = nondet_ullong() & 0xffffffffffull;
  mq.f4.ghist = fe_nondet_ghist();
  mq.f4.meta = fe_nondet_u120();
  for (unsigned i = 0; i < 4u; ++i) { mq.f4.insts[i] = nondet_uint(); mq.f4.exp_insts[i] = nondet_uint(); }
  mq.f4.mask = nondet_uchar() & 0xfu;
  mq.f4.br_mask = nondet_uchar() & 0xfu;
  mq.f4.sfbs = nondet_uchar() & 0xfu;
  mq.f4.cfi_idx = nondet_uchar() & 3u;
  mq.f4.cfi_type = nondet_uchar() & 7u;
  mq.f4.fsrc = nondet_uchar() & 3u;
  mq.f4.edge_inst = (nondet_uchar() & 1u) != 0;
  mq.f4.cfi_valid = (nondet_uchar() & 1u) != 0;
  mq.f4.cfi_is_call = (nondet_uchar() & 1u) != 0;
  mq.f4.cfi_is_ret = (nondet_uchar() & 1u) != 0;
  mq.f4.pf = (nondet_uchar() & 1u) != 0;
  mq.f4.ae = (nondet_uchar() & 1u) != 0;

  mq.f3_full = (nondet_uchar() & 1u) != 0;
  mq.f3_bpd_full = (nondet_uchar() & 1u) != 0;
  mq.f4_full = (nondet_uchar() & 1u) != 0;
  mq.prev_f3_ready = (nondet_uchar() & 1u) != 0;
  mq.f3_prev_half = nondet_ushort();
  mq.f3_prev_is_half = (nondet_uchar() & 1u) != 0;

  for (unsigned i = 0; i < 32u; ++i) BoomFrontend_glue::Q::ras[i] = nondet_ullong() & 0xffffffffffull;
  mq.ras_read_idx = nondet_uchar() & 31u;
  mq.ras_read_addr = nondet_ullong() & 0xffffffffffull;

  for (unsigned i = 0; i < 2u; ++i) {
    mq.f4_btb_corrections[i] = {nondet_ullong() & 0xffffffffffull, nondet_ullong(), fe_nondet_u120(), nondet_uchar() & 0xfu};
  }
  mq.correction_head = nondet_uchar() & 1u;
  unsigned cc = nondet_uchar() & 3u; FORMAL_ASSUME(cc <= 2u);
  mq.correction_count = cc;
  mq.correction_tail = (mq.correction_head + cc) & 1u;

  for (unsigned i = 0; i < 16u; ++i) BoomFrontend_glue::Q::fb_uop_ram[i] = fe_nondet_fbuop();
  mq.fb_initialized = true; // Inductive invariant after reset!
  mq.fb_head = (nondet_uchar() & 7u) * 2u; // Always even (8-bit one-hot in FetchBuffer.sv)!
  mq.fb_tail = nondet_uchar() & 15u;
  mq.fb_maybe_full = (nondet_uchar() & 1u) != 0;
  // Inductive: if fb_head != fb_tail, maybe_full doesn't affect occupied, keep consistent
  if (mq.fb_head == mq.fb_tail) { /* maybe_full distinguishes empty vs full */ }

  // ICache state
  for (unsigned w = 0; w < 4u; ++w) mq.icache.vb_array.w[w] = nondet_ullong();
  mq.icache.data_read_row = nondet_ushort() & 511u;
  mq.icache.repl_lfsr = nondet_ushort();
  mq.icache.refill_paddr = nondet_uint();
  mq.icache.refill_counter = nondet_ushort() & 0x1ffu;
  unsigned th = nondet_uchar() & 0xfu;
  mq.icache.s2_tag_hit = th;
  mq.icache.s2_data = th ? nondet_ullong() : 0ull;
  mq.icache.read_valid = (nondet_uchar() & 1u) != 0;
  mq.icache.s1_valid = mq.icache.read_valid; // Inductive invariant 1: both equal fetch
  mq.icache.s2_valid = (nondet_uchar() & 1u) != 0;
  if (mq.icache.s2_valid) mq.s2_tlb_miss = false; // Inductive invariant 2: d.s2_valid => !tlb_miss => !d.s2_tlb_miss
  if (mq.s1.valid && mq.s1.replay) { mq.s1_replay_resp.ae = false; mq.s1_replay_resp.pf = false; } // Inductive invariant 3
  if (mq.s2.valid && mq.s2.replay) { mq.s2_tlb_resp.ae = false; mq.s2_tlb_resp.pf = false; } // Inductive invariant 4
  mq.icache.invalidated = (nondet_uchar() & 1u) != 0;
  mq.icache.refill_valid = (nondet_uchar() & 1u) != 0;
  mq.icache.prev_refill_valid = (nondet_uchar() & 1u) != 0;

#ifdef FORMAL_FUZZ
  for (unsigned i = 0; i < 512u; ++i) {
    BoomFrontend_glue::Q::ICache::data_w0[i] = nondet_ullong();
    BoomFrontend_glue::Q::ICache::data_w1[i] = nondet_ullong();
    BoomFrontend_glue::Q::ICache::data_w2[i] = nondet_ullong();
    BoomFrontend_glue::Q::ICache::data_w3[i] = nondet_ullong();
  }
  for (unsigned i = 0; i < 64u; ++i) {
    BoomFrontend_glue::Q::ICache::tag_raw[i] = (rtlc::u128)nondet_ullong() | ((rtlc::u128)(nondet_ushort()) << 64);
  }
#else
  FeArr512 a0, a1, a2, a3;
  FeArr64 at;
  memcpy(BoomFrontend_glue::Q::ICache::data_w0, a0.v, sizeof(a0.v));
  memcpy(BoomFrontend_glue::Q::ICache::data_w1, a1.v, sizeof(a1.v));
  memcpy(BoomFrontend_glue::Q::ICache::data_w2, a2.v, sizeof(a2.v));
  memcpy(BoomFrontend_glue::Q::ICache::data_w3, a3.v, sizeof(a3.v));
  memcpy(BoomFrontend_glue::Q::ICache::tag_raw, at.v, sizeof(at.v));
#endif
  _mq = mq;
}

static inline void formal_map_to_rtl(const BoomFrontend_glue::Q& m, Rtl_BoomFrontend_glue::State& rq) {
  rq.clear();
  rq.reg_REG = m.prev_reset ? 1ull : 0ull;
  rq.reg_f3_maybe_full = m.f3_full ? 1ull : 0ull;
  fe_pack_f3(rq.reg_f3_ram, m.f3);
  rq.reg_f3_bpd_resp_maybe_full = m.f3_bpd_full ? 1ull : 0ull;
  fe_pack_f3_bpd(rq.reg_f3_bpd_resp_ram, m.f3_bpd_resp);
  rq.reg_f3_bpd_resp_io_enq_valid_REG = m.prev_f3_ready ? 1ull : 0ull;
  rq.reg_f3_prev_half = m.f3_prev_half;
  rq.reg_f3_prev_is_half = m.f3_prev_is_half ? 1ull : 0ull;
  rq.reg_f4_maybe_full = m.f4_full ? 1ull : 0ull;
  fe_pack_f4(rq.reg_f4_ram, m.f4);

  rq.reg_f4_btb_corrections_deq_ptr_value = m.correction_head & 1u;
  rq.reg_f4_btb_corrections_enq_ptr_value = m.correction_tail & 1u;
  rq.reg_f4_btb_corrections_maybe_full = (m.correction_count == 2u) ? 1ull : (m.correction_count == 0u) ? 0ull : (nondet_uchar() & 1ull);
  fe_pack_btbc(rq.mem0[0], m.f4_btb_corrections[0]);
  fe_pack_btbc(rq.mem0[1], m.f4_btb_corrections[1]);
  fe_pack_btbc(rq.mem0_rd0, m.f4_btb_corrections[m.correction_head & 1u]);

  rq.reg_fb_head = 1ull << ((m.fb_head >> 1) & 7u);
  rq.reg_fb_tail = 1ull << (m.fb_tail & 15u);
  rq.reg_fb_maybe_full = m.fb_maybe_full ? 1ull : 0ull;

  rq.reg_fb_fb_uop_ram_0_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[0].bp_debug_if;
  rq.reg_fb_fb_uop_ram_0_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[0].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_0_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[0].debug_fsrc;
  rq.reg_fb_fb_uop_ram_0_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[0].debug_inst;
  rq.reg_fb_fb_uop_ram_0_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[0].debug_pc;
  rq.reg_fb_fb_uop_ram_0_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[0].edge_inst;
  rq.reg_fb_fb_uop_ram_0_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[0].ftq_idx;
  rq.reg_fb_fb_uop_ram_0_inst = BoomFrontend_glue::Q::fb_uop_ram[0].inst;
  rq.reg_fb_fb_uop_ram_0_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[0].is_rvc;
  rq.reg_fb_fb_uop_ram_0_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[0].is_sfb;
  rq.reg_fb_fb_uop_ram_0_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[0].pc_lob;
  rq.reg_fb_fb_uop_ram_0_taken = BoomFrontend_glue::Q::fb_uop_ram[0].taken;
  rq.reg_fb_fb_uop_ram_0_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[0].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_0_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[0].xcpt_pf_if;
  rq.reg_fb_fb_uop_ram_1_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[1].bp_debug_if;
  rq.reg_fb_fb_uop_ram_1_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[1].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_1_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[1].debug_fsrc;
  rq.reg_fb_fb_uop_ram_1_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[1].debug_inst;
  rq.reg_fb_fb_uop_ram_1_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[1].debug_pc;
  rq.reg_fb_fb_uop_ram_1_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[1].edge_inst;
  rq.reg_fb_fb_uop_ram_1_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[1].ftq_idx;
  rq.reg_fb_fb_uop_ram_1_inst = BoomFrontend_glue::Q::fb_uop_ram[1].inst;
  rq.reg_fb_fb_uop_ram_1_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[1].is_rvc;
  rq.reg_fb_fb_uop_ram_1_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[1].is_sfb;
  rq.reg_fb_fb_uop_ram_1_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[1].pc_lob;
  rq.reg_fb_fb_uop_ram_1_taken = BoomFrontend_glue::Q::fb_uop_ram[1].taken;
  rq.reg_fb_fb_uop_ram_1_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[1].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_1_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[1].xcpt_pf_if;
  rq.reg_fb_fb_uop_ram_2_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[2].bp_debug_if;
  rq.reg_fb_fb_uop_ram_2_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[2].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_2_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[2].debug_fsrc;
  rq.reg_fb_fb_uop_ram_2_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[2].debug_inst;
  rq.reg_fb_fb_uop_ram_2_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[2].debug_pc;
  rq.reg_fb_fb_uop_ram_2_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[2].edge_inst;
  rq.reg_fb_fb_uop_ram_2_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[2].ftq_idx;
  rq.reg_fb_fb_uop_ram_2_inst = BoomFrontend_glue::Q::fb_uop_ram[2].inst;
  rq.reg_fb_fb_uop_ram_2_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[2].is_rvc;
  rq.reg_fb_fb_uop_ram_2_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[2].is_sfb;
  rq.reg_fb_fb_uop_ram_2_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[2].pc_lob;
  rq.reg_fb_fb_uop_ram_2_taken = BoomFrontend_glue::Q::fb_uop_ram[2].taken;
  rq.reg_fb_fb_uop_ram_2_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[2].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_2_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[2].xcpt_pf_if;
  rq.reg_fb_fb_uop_ram_3_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[3].bp_debug_if;
  rq.reg_fb_fb_uop_ram_3_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[3].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_3_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[3].debug_fsrc;
  rq.reg_fb_fb_uop_ram_3_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[3].debug_inst;
  rq.reg_fb_fb_uop_ram_3_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[3].debug_pc;
  rq.reg_fb_fb_uop_ram_3_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[3].edge_inst;
  rq.reg_fb_fb_uop_ram_3_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[3].ftq_idx;
  rq.reg_fb_fb_uop_ram_3_inst = BoomFrontend_glue::Q::fb_uop_ram[3].inst;
  rq.reg_fb_fb_uop_ram_3_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[3].is_rvc;
  rq.reg_fb_fb_uop_ram_3_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[3].is_sfb;
  rq.reg_fb_fb_uop_ram_3_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[3].pc_lob;
  rq.reg_fb_fb_uop_ram_3_taken = BoomFrontend_glue::Q::fb_uop_ram[3].taken;
  rq.reg_fb_fb_uop_ram_3_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[3].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_3_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[3].xcpt_pf_if;
  rq.reg_fb_fb_uop_ram_4_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[4].bp_debug_if;
  rq.reg_fb_fb_uop_ram_4_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[4].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_4_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[4].debug_fsrc;
  rq.reg_fb_fb_uop_ram_4_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[4].debug_inst;
  rq.reg_fb_fb_uop_ram_4_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[4].debug_pc;
  rq.reg_fb_fb_uop_ram_4_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[4].edge_inst;
  rq.reg_fb_fb_uop_ram_4_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[4].ftq_idx;
  rq.reg_fb_fb_uop_ram_4_inst = BoomFrontend_glue::Q::fb_uop_ram[4].inst;
  rq.reg_fb_fb_uop_ram_4_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[4].is_rvc;
  rq.reg_fb_fb_uop_ram_4_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[4].is_sfb;
  rq.reg_fb_fb_uop_ram_4_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[4].pc_lob;
  rq.reg_fb_fb_uop_ram_4_taken = BoomFrontend_glue::Q::fb_uop_ram[4].taken;
  rq.reg_fb_fb_uop_ram_4_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[4].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_4_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[4].xcpt_pf_if;
  rq.reg_fb_fb_uop_ram_5_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[5].bp_debug_if;
  rq.reg_fb_fb_uop_ram_5_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[5].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_5_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[5].debug_fsrc;
  rq.reg_fb_fb_uop_ram_5_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[5].debug_inst;
  rq.reg_fb_fb_uop_ram_5_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[5].debug_pc;
  rq.reg_fb_fb_uop_ram_5_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[5].edge_inst;
  rq.reg_fb_fb_uop_ram_5_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[5].ftq_idx;
  rq.reg_fb_fb_uop_ram_5_inst = BoomFrontend_glue::Q::fb_uop_ram[5].inst;
  rq.reg_fb_fb_uop_ram_5_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[5].is_rvc;
  rq.reg_fb_fb_uop_ram_5_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[5].is_sfb;
  rq.reg_fb_fb_uop_ram_5_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[5].pc_lob;
  rq.reg_fb_fb_uop_ram_5_taken = BoomFrontend_glue::Q::fb_uop_ram[5].taken;
  rq.reg_fb_fb_uop_ram_5_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[5].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_5_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[5].xcpt_pf_if;
  rq.reg_fb_fb_uop_ram_6_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[6].bp_debug_if;
  rq.reg_fb_fb_uop_ram_6_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[6].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_6_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[6].debug_fsrc;
  rq.reg_fb_fb_uop_ram_6_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[6].debug_inst;
  rq.reg_fb_fb_uop_ram_6_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[6].debug_pc;
  rq.reg_fb_fb_uop_ram_6_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[6].edge_inst;
  rq.reg_fb_fb_uop_ram_6_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[6].ftq_idx;
  rq.reg_fb_fb_uop_ram_6_inst = BoomFrontend_glue::Q::fb_uop_ram[6].inst;
  rq.reg_fb_fb_uop_ram_6_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[6].is_rvc;
  rq.reg_fb_fb_uop_ram_6_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[6].is_sfb;
  rq.reg_fb_fb_uop_ram_6_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[6].pc_lob;
  rq.reg_fb_fb_uop_ram_6_taken = BoomFrontend_glue::Q::fb_uop_ram[6].taken;
  rq.reg_fb_fb_uop_ram_6_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[6].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_6_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[6].xcpt_pf_if;
  rq.reg_fb_fb_uop_ram_7_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[7].bp_debug_if;
  rq.reg_fb_fb_uop_ram_7_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[7].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_7_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[7].debug_fsrc;
  rq.reg_fb_fb_uop_ram_7_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[7].debug_inst;
  rq.reg_fb_fb_uop_ram_7_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[7].debug_pc;
  rq.reg_fb_fb_uop_ram_7_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[7].edge_inst;
  rq.reg_fb_fb_uop_ram_7_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[7].ftq_idx;
  rq.reg_fb_fb_uop_ram_7_inst = BoomFrontend_glue::Q::fb_uop_ram[7].inst;
  rq.reg_fb_fb_uop_ram_7_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[7].is_rvc;
  rq.reg_fb_fb_uop_ram_7_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[7].is_sfb;
  rq.reg_fb_fb_uop_ram_7_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[7].pc_lob;
  rq.reg_fb_fb_uop_ram_7_taken = BoomFrontend_glue::Q::fb_uop_ram[7].taken;
  rq.reg_fb_fb_uop_ram_7_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[7].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_7_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[7].xcpt_pf_if;
  rq.reg_fb_fb_uop_ram_8_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[8].bp_debug_if;
  rq.reg_fb_fb_uop_ram_8_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[8].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_8_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[8].debug_fsrc;
  rq.reg_fb_fb_uop_ram_8_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[8].debug_inst;
  rq.reg_fb_fb_uop_ram_8_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[8].debug_pc;
  rq.reg_fb_fb_uop_ram_8_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[8].edge_inst;
  rq.reg_fb_fb_uop_ram_8_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[8].ftq_idx;
  rq.reg_fb_fb_uop_ram_8_inst = BoomFrontend_glue::Q::fb_uop_ram[8].inst;
  rq.reg_fb_fb_uop_ram_8_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[8].is_rvc;
  rq.reg_fb_fb_uop_ram_8_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[8].is_sfb;
  rq.reg_fb_fb_uop_ram_8_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[8].pc_lob;
  rq.reg_fb_fb_uop_ram_8_taken = BoomFrontend_glue::Q::fb_uop_ram[8].taken;
  rq.reg_fb_fb_uop_ram_8_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[8].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_8_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[8].xcpt_pf_if;
  rq.reg_fb_fb_uop_ram_9_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[9].bp_debug_if;
  rq.reg_fb_fb_uop_ram_9_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[9].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_9_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[9].debug_fsrc;
  rq.reg_fb_fb_uop_ram_9_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[9].debug_inst;
  rq.reg_fb_fb_uop_ram_9_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[9].debug_pc;
  rq.reg_fb_fb_uop_ram_9_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[9].edge_inst;
  rq.reg_fb_fb_uop_ram_9_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[9].ftq_idx;
  rq.reg_fb_fb_uop_ram_9_inst = BoomFrontend_glue::Q::fb_uop_ram[9].inst;
  rq.reg_fb_fb_uop_ram_9_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[9].is_rvc;
  rq.reg_fb_fb_uop_ram_9_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[9].is_sfb;
  rq.reg_fb_fb_uop_ram_9_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[9].pc_lob;
  rq.reg_fb_fb_uop_ram_9_taken = BoomFrontend_glue::Q::fb_uop_ram[9].taken;
  rq.reg_fb_fb_uop_ram_9_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[9].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_9_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[9].xcpt_pf_if;
  rq.reg_fb_fb_uop_ram_10_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[10].bp_debug_if;
  rq.reg_fb_fb_uop_ram_10_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[10].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_10_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[10].debug_fsrc;
  rq.reg_fb_fb_uop_ram_10_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[10].debug_inst;
  rq.reg_fb_fb_uop_ram_10_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[10].debug_pc;
  rq.reg_fb_fb_uop_ram_10_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[10].edge_inst;
  rq.reg_fb_fb_uop_ram_10_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[10].ftq_idx;
  rq.reg_fb_fb_uop_ram_10_inst = BoomFrontend_glue::Q::fb_uop_ram[10].inst;
  rq.reg_fb_fb_uop_ram_10_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[10].is_rvc;
  rq.reg_fb_fb_uop_ram_10_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[10].is_sfb;
  rq.reg_fb_fb_uop_ram_10_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[10].pc_lob;
  rq.reg_fb_fb_uop_ram_10_taken = BoomFrontend_glue::Q::fb_uop_ram[10].taken;
  rq.reg_fb_fb_uop_ram_10_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[10].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_10_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[10].xcpt_pf_if;
  rq.reg_fb_fb_uop_ram_11_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[11].bp_debug_if;
  rq.reg_fb_fb_uop_ram_11_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[11].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_11_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[11].debug_fsrc;
  rq.reg_fb_fb_uop_ram_11_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[11].debug_inst;
  rq.reg_fb_fb_uop_ram_11_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[11].debug_pc;
  rq.reg_fb_fb_uop_ram_11_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[11].edge_inst;
  rq.reg_fb_fb_uop_ram_11_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[11].ftq_idx;
  rq.reg_fb_fb_uop_ram_11_inst = BoomFrontend_glue::Q::fb_uop_ram[11].inst;
  rq.reg_fb_fb_uop_ram_11_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[11].is_rvc;
  rq.reg_fb_fb_uop_ram_11_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[11].is_sfb;
  rq.reg_fb_fb_uop_ram_11_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[11].pc_lob;
  rq.reg_fb_fb_uop_ram_11_taken = BoomFrontend_glue::Q::fb_uop_ram[11].taken;
  rq.reg_fb_fb_uop_ram_11_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[11].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_11_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[11].xcpt_pf_if;
  rq.reg_fb_fb_uop_ram_12_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[12].bp_debug_if;
  rq.reg_fb_fb_uop_ram_12_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[12].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_12_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[12].debug_fsrc;
  rq.reg_fb_fb_uop_ram_12_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[12].debug_inst;
  rq.reg_fb_fb_uop_ram_12_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[12].debug_pc;
  rq.reg_fb_fb_uop_ram_12_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[12].edge_inst;
  rq.reg_fb_fb_uop_ram_12_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[12].ftq_idx;
  rq.reg_fb_fb_uop_ram_12_inst = BoomFrontend_glue::Q::fb_uop_ram[12].inst;
  rq.reg_fb_fb_uop_ram_12_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[12].is_rvc;
  rq.reg_fb_fb_uop_ram_12_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[12].is_sfb;
  rq.reg_fb_fb_uop_ram_12_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[12].pc_lob;
  rq.reg_fb_fb_uop_ram_12_taken = BoomFrontend_glue::Q::fb_uop_ram[12].taken;
  rq.reg_fb_fb_uop_ram_12_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[12].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_12_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[12].xcpt_pf_if;
  rq.reg_fb_fb_uop_ram_13_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[13].bp_debug_if;
  rq.reg_fb_fb_uop_ram_13_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[13].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_13_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[13].debug_fsrc;
  rq.reg_fb_fb_uop_ram_13_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[13].debug_inst;
  rq.reg_fb_fb_uop_ram_13_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[13].debug_pc;
  rq.reg_fb_fb_uop_ram_13_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[13].edge_inst;
  rq.reg_fb_fb_uop_ram_13_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[13].ftq_idx;
  rq.reg_fb_fb_uop_ram_13_inst = BoomFrontend_glue::Q::fb_uop_ram[13].inst;
  rq.reg_fb_fb_uop_ram_13_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[13].is_rvc;
  rq.reg_fb_fb_uop_ram_13_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[13].is_sfb;
  rq.reg_fb_fb_uop_ram_13_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[13].pc_lob;
  rq.reg_fb_fb_uop_ram_13_taken = BoomFrontend_glue::Q::fb_uop_ram[13].taken;
  rq.reg_fb_fb_uop_ram_13_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[13].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_13_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[13].xcpt_pf_if;
  rq.reg_fb_fb_uop_ram_14_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[14].bp_debug_if;
  rq.reg_fb_fb_uop_ram_14_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[14].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_14_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[14].debug_fsrc;
  rq.reg_fb_fb_uop_ram_14_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[14].debug_inst;
  rq.reg_fb_fb_uop_ram_14_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[14].debug_pc;
  rq.reg_fb_fb_uop_ram_14_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[14].edge_inst;
  rq.reg_fb_fb_uop_ram_14_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[14].ftq_idx;
  rq.reg_fb_fb_uop_ram_14_inst = BoomFrontend_glue::Q::fb_uop_ram[14].inst;
  rq.reg_fb_fb_uop_ram_14_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[14].is_rvc;
  rq.reg_fb_fb_uop_ram_14_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[14].is_sfb;
  rq.reg_fb_fb_uop_ram_14_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[14].pc_lob;
  rq.reg_fb_fb_uop_ram_14_taken = BoomFrontend_glue::Q::fb_uop_ram[14].taken;
  rq.reg_fb_fb_uop_ram_14_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[14].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_14_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[14].xcpt_pf_if;
  rq.reg_fb_fb_uop_ram_15_bp_debug_if = BoomFrontend_glue::Q::fb_uop_ram[15].bp_debug_if;
  rq.reg_fb_fb_uop_ram_15_bp_xcpt_if = BoomFrontend_glue::Q::fb_uop_ram[15].bp_xcpt_if;
  rq.reg_fb_fb_uop_ram_15_debug_fsrc = BoomFrontend_glue::Q::fb_uop_ram[15].debug_fsrc;
  rq.reg_fb_fb_uop_ram_15_debug_inst = BoomFrontend_glue::Q::fb_uop_ram[15].debug_inst;
  rq.reg_fb_fb_uop_ram_15_debug_pc = BoomFrontend_glue::Q::fb_uop_ram[15].debug_pc;
  rq.reg_fb_fb_uop_ram_15_edge_inst = BoomFrontend_glue::Q::fb_uop_ram[15].edge_inst;
  rq.reg_fb_fb_uop_ram_15_ftq_idx = BoomFrontend_glue::Q::fb_uop_ram[15].ftq_idx;
  rq.reg_fb_fb_uop_ram_15_inst = BoomFrontend_glue::Q::fb_uop_ram[15].inst;
  rq.reg_fb_fb_uop_ram_15_is_rvc = BoomFrontend_glue::Q::fb_uop_ram[15].is_rvc;
  rq.reg_fb_fb_uop_ram_15_is_sfb = BoomFrontend_glue::Q::fb_uop_ram[15].is_sfb;
  rq.reg_fb_fb_uop_ram_15_pc_lob = BoomFrontend_glue::Q::fb_uop_ram[15].pc_lob;
  rq.reg_fb_fb_uop_ram_15_taken = BoomFrontend_glue::Q::fb_uop_ram[15].taken;
  rq.reg_fb_fb_uop_ram_15_xcpt_ae_if = BoomFrontend_glue::Q::fb_uop_ram[15].xcpt_ae_if;
  rq.reg_fb_fb_uop_ram_15_xcpt_pf_if = BoomFrontend_glue::Q::fb_uop_ram[15].xcpt_pf_if;
  rq.reg_icache_dataArrayWay_0_ext__RW0_raddr_d0 = m.icache.data_read_row & 511u;
  rq.reg_icache_dataArrayWay_1_ext__RW0_raddr_d0 = m.icache.data_read_row & 511u;
  rq.reg_icache_dataArrayWay_2_ext__RW0_raddr_d0 = m.icache.data_read_row & 511u;
  rq.reg_icache_dataArrayWay_3_ext__RW0_raddr_d0 = m.icache.data_read_row & 511u;
  rq.reg_icache_invalidated = m.icache.invalidated ? 1ull : 0ull;
  rq.reg_icache_r_counter = m.icache.refill_counter & 0x1ffu;
  rq.reg_icache_refill_paddr = m.icache.refill_paddr;
  rq.reg_icache_refill_valid = m.icache.refill_valid ? 1ull : 0ull;
  rq.reg_icache_s1_valid = m.icache.s1_valid ? 1ull : 0ull;
  rq.reg_icache_s2_valid = m.icache.s2_valid ? 1ull : 0ull;
  rq.reg_icache_s2_miss_REG = m.icache.prev_refill_valid ? 1ull : 0ull;
  if (m.icache.s2_valid) {
    rq.reg_icache_s2_hit = (m.icache.s2_tag_hit != 0u) ? 1ull : 0ull;
    rq.reg_icache_s2_tag_hit_0 = (m.icache.s2_tag_hit >> 0) & 1u;
    rq.reg_icache_s2_tag_hit_1 = (m.icache.s2_tag_hit >> 1) & 1u;
    rq.reg_icache_s2_tag_hit_2 = (m.icache.s2_tag_hit >> 2) & 1u;
    rq.reg_icache_s2_tag_hit_3 = (m.icache.s2_tag_hit >> 3) & 1u;
    // Distribute s2_data into first hitting way's mem_rd0 so OR across hitting ways == m.icache.s2_data
    rq.mem1_rd0 = (m.icache.s2_tag_hit & 1u) ? m.icache.s2_data : 0ull;
    rq.mem2_rd0 = (!(m.icache.s2_tag_hit & 1u) && (m.icache.s2_tag_hit & 2u)) ? m.icache.s2_data : 0ull;
    rq.mem3_rd0 = (!(m.icache.s2_tag_hit & 3u) && (m.icache.s2_tag_hit & 4u)) ? m.icache.s2_data : 0ull;
    rq.mem4_rd0 = (!(m.icache.s2_tag_hit & 7u) && (m.icache.s2_tag_hit & 8u)) ? m.icache.s2_data : 0ull;
  } else {
    rq.reg_icache_s2_hit = nondet_uchar() & 1u;
    rq.reg_icache_s2_tag_hit_0 = nondet_uchar() & 1u;
    rq.reg_icache_s2_tag_hit_1 = nondet_uchar() & 1u;
    rq.reg_icache_s2_tag_hit_2 = nondet_uchar() & 1u;
    rq.reg_icache_s2_tag_hit_3 = nondet_uchar() & 1u;
    rq.mem1_rd0 = nondet_ullong();
    rq.mem2_rd0 = nondet_ullong();
    rq.mem3_rd0 = nondet_ullong();
    rq.mem4_rd0 = nondet_ullong();
  }
  rq.reg_icache_tag_array_ext__RW0_ren_d0 = m.icache.read_valid ? 1ull : 0ull;
  rq.reg_icache_tag_array_ext__RW0_rmode_d0 = 0ull;
  rq.mem5_rd0 = BoomFrontend_glue::Q::ICache::tag_raw[(m.icache.data_read_row >> 3) & 63u];
  for (unsigned w = 0; w < 4u; ++w) rq.reg_icache_vb_array.w[w] = m.icache.vb_array.w[w];
  memcpy(rq.mem1, BoomFrontend_glue::Q::ICache::data_w0, sizeof(rq.mem1));
  memcpy(rq.mem2, BoomFrontend_glue::Q::ICache::data_w1, sizeof(rq.mem2));
  memcpy(rq.mem3, BoomFrontend_glue::Q::ICache::data_w2, sizeof(rq.mem3));
  memcpy(rq.mem4, BoomFrontend_glue::Q::ICache::data_w3, sizeof(rq.mem4));
  memcpy(rq.mem5, BoomFrontend_glue::Q::ICache::tag_raw, sizeof(rq.mem5));
  rq.reg_icache_repl_way_prng_state_0 = (m.icache.repl_lfsr >> 0) & 1ull;
  rq.reg_icache_repl_way_prng_state_1 = (m.icache.repl_lfsr >> 1) & 1ull;
  rq.reg_icache_repl_way_prng_state_2 = (m.icache.repl_lfsr >> 2) & 1ull;
  rq.reg_icache_repl_way_prng_state_3 = (m.icache.repl_lfsr >> 3) & 1ull;
  rq.reg_icache_repl_way_prng_state_4 = (m.icache.repl_lfsr >> 4) & 1ull;
  rq.reg_icache_repl_way_prng_state_5 = (m.icache.repl_lfsr >> 5) & 1ull;
  rq.reg_icache_repl_way_prng_state_6 = (m.icache.repl_lfsr >> 6) & 1ull;
  rq.reg_icache_repl_way_prng_state_7 = (m.icache.repl_lfsr >> 7) & 1ull;
  rq.reg_icache_repl_way_prng_state_8 = (m.icache.repl_lfsr >> 8) & 1ull;
  rq.reg_icache_repl_way_prng_state_9 = (m.icache.repl_lfsr >> 9) & 1ull;
  rq.reg_icache_repl_way_prng_state_10 = (m.icache.repl_lfsr >> 10) & 1ull;
  rq.reg_icache_repl_way_prng_state_11 = (m.icache.repl_lfsr >> 11) & 1ull;
  rq.reg_icache_repl_way_prng_state_12 = (m.icache.repl_lfsr >> 12) & 1ull;
  rq.reg_icache_repl_way_prng_state_13 = (m.icache.repl_lfsr >> 13) & 1ull;
  rq.reg_icache_repl_way_prng_state_14 = (m.icache.repl_lfsr >> 14) & 1ull;
  rq.reg_icache_repl_way_prng_state_15 = (m.icache.repl_lfsr >> 15) & 1ull;
  rq.reg_ras_io_read_addr_REG = 1ull;
  rq.reg_ras_io_read_addr_REG_1 = m.ras_read_addr & 0xffffffffffull;
  rq.reg_ras_io_read_addr_REG_2 = m.ras_read_addr & 0xffffffffffull;
  rq.reg_ras_read_idx = m.ras_read_idx & 31u;
  rq.reg_ras_ras_0 = BoomFrontend_glue::Q::ras[0] & 0xffffffffffull;
  rq.reg_ras_ras_1 = BoomFrontend_glue::Q::ras[1] & 0xffffffffffull;
  rq.reg_ras_ras_2 = BoomFrontend_glue::Q::ras[2] & 0xffffffffffull;
  rq.reg_ras_ras_3 = BoomFrontend_glue::Q::ras[3] & 0xffffffffffull;
  rq.reg_ras_ras_4 = BoomFrontend_glue::Q::ras[4] & 0xffffffffffull;
  rq.reg_ras_ras_5 = BoomFrontend_glue::Q::ras[5] & 0xffffffffffull;
  rq.reg_ras_ras_6 = BoomFrontend_glue::Q::ras[6] & 0xffffffffffull;
  rq.reg_ras_ras_7 = BoomFrontend_glue::Q::ras[7] & 0xffffffffffull;
  rq.reg_ras_ras_8 = BoomFrontend_glue::Q::ras[8] & 0xffffffffffull;
  rq.reg_ras_ras_9 = BoomFrontend_glue::Q::ras[9] & 0xffffffffffull;
  rq.reg_ras_ras_10 = BoomFrontend_glue::Q::ras[10] & 0xffffffffffull;
  rq.reg_ras_ras_11 = BoomFrontend_glue::Q::ras[11] & 0xffffffffffull;
  rq.reg_ras_ras_12 = BoomFrontend_glue::Q::ras[12] & 0xffffffffffull;
  rq.reg_ras_ras_13 = BoomFrontend_glue::Q::ras[13] & 0xffffffffffull;
  rq.reg_ras_ras_14 = BoomFrontend_glue::Q::ras[14] & 0xffffffffffull;
  rq.reg_ras_ras_15 = BoomFrontend_glue::Q::ras[15] & 0xffffffffffull;
  rq.reg_ras_ras_16 = BoomFrontend_glue::Q::ras[16] & 0xffffffffffull;
  rq.reg_ras_ras_17 = BoomFrontend_glue::Q::ras[17] & 0xffffffffffull;
  rq.reg_ras_ras_18 = BoomFrontend_glue::Q::ras[18] & 0xffffffffffull;
  rq.reg_ras_ras_19 = BoomFrontend_glue::Q::ras[19] & 0xffffffffffull;
  rq.reg_ras_ras_20 = BoomFrontend_glue::Q::ras[20] & 0xffffffffffull;
  rq.reg_ras_ras_21 = BoomFrontend_glue::Q::ras[21] & 0xffffffffffull;
  rq.reg_ras_ras_22 = BoomFrontend_glue::Q::ras[22] & 0xffffffffffull;
  rq.reg_ras_ras_23 = BoomFrontend_glue::Q::ras[23] & 0xffffffffffull;
  rq.reg_ras_ras_24 = BoomFrontend_glue::Q::ras[24] & 0xffffffffffull;
  rq.reg_ras_ras_25 = BoomFrontend_glue::Q::ras[25] & 0xffffffffffull;
  rq.reg_ras_ras_26 = BoomFrontend_glue::Q::ras[26] & 0xffffffffffull;
  rq.reg_ras_ras_27 = BoomFrontend_glue::Q::ras[27] & 0xffffffffffull;
  rq.reg_ras_ras_28 = BoomFrontend_glue::Q::ras[28] & 0xffffffffffull;
  rq.reg_ras_ras_29 = BoomFrontend_glue::Q::ras[29] & 0xffffffffffull;
  rq.reg_ras_ras_30 = BoomFrontend_glue::Q::ras[30] & 0xffffffffffull;
  rq.reg_ras_ras_31 = BoomFrontend_glue::Q::ras[31] & 0xffffffffffull;
  rq.reg_s1_ghist_current_saw_branch_not_taken = m.s1.ghist.current_saw_branch_not_taken ? 1ull : 0ull;
  rq.reg_s1_ghist_new_saw_branch_not_taken = m.s1.ghist.new_saw_branch_not_taken ? 1ull : 0ull;
  rq.reg_s1_ghist_new_saw_branch_taken = m.s1.ghist.new_saw_branch_taken ? 1ull : 0ull;
  rq.reg_s1_ghist_old_history = m.s1.ghist.old_history;
  rq.reg_s1_ghist_ras_idx = m.s1.ghist.ras_idx & 31u;
  rq.reg_s1_is_replay = m.s1.replay ? 1ull : 0ull;
  rq.reg_s1_is_sfence = m.s1_is_sfence ? 1ull : 0ull;
  rq.reg_s1_ppc_REG = m.s1_replay_resp.paddr;
  rq.reg_s1_tlb_resp_REG_ae_inst = m.s1_replay_resp.ae ? 1ull : 0ull;
  rq.reg_s1_tlb_resp_REG_gf_inst = 0ull;
  rq.reg_s1_tlb_resp_REG_pf_inst = m.s1_replay_resp.pf ? 1ull : 0ull;
  rq.reg_s1_tsrc = 0ull;
  rq.reg_s1_valid = m.s1.valid ? 1ull : 0ull;
  rq.reg_s1_vpc = m.s1.pc & 0xffffffffffull;

  rq.reg_s2_ghist_current_saw_branch_not_taken = m.s2.ghist.current_saw_branch_not_taken ? 1ull : 0ull;
  rq.reg_s2_ghist_new_saw_branch_not_taken = m.s2.ghist.new_saw_branch_not_taken ? 1ull : 0ull;
  rq.reg_s2_ghist_new_saw_branch_taken = m.s2.ghist.new_saw_branch_taken ? 1ull : 0ull;
  rq.reg_s2_ghist_old_history = m.s2.ghist.old_history;
  rq.reg_s2_ghist_ras_idx = m.s2.ghist.ras_idx & 31u;
  rq.reg_s2_is_replay_REG = m.s2.replay ? 1ull : 0ull;
  rq.reg_s2_ppc = m.s2_tlb_resp.paddr;
  rq.reg_s2_tlb_miss = m.s2_tlb_miss ? 1ull : 0ull;
  rq.reg_s2_tlb_resp_ae_inst = m.s2_tlb_resp.ae ? 1ull : 0ull;
  rq.reg_s2_tlb_resp_gf_inst = 0ull;
  rq.reg_s2_tlb_resp_pf_inst = m.s2_tlb_resp.pf ? 1ull : 0ull;
  rq.reg_s2_tsrc = 0ull;
  rq.reg_s2_valid = m.s2.valid ? 1ull : 0ull;
  rq.reg_s2_vpc = m.s2.pc & 0xffffffffffull;

  rq.reg_tlb_io_sfence_REG_bits_addr = m.sfence_addr & 0x7fffffffffull;
  rq.reg_tlb_io_sfence_REG_bits_rs1 = m.sfence_rs1 ? 1ull : 0ull;
  rq.reg_tlb_io_sfence_REG_bits_rs2 = m.sfence_rs2 ? 1ull : 0ull;
  rq.reg_tlb_io_sfence_REG_valid = m.sfence_valid ? 1ull : 0ull;
}

// 6 slices for BoomFrontend_glue state check:
//   s==0: s1/s2/sfence/f3/f3_bpd/f4 control & payloads + f4_btb_corrections
//   s==1: RAS (32 entries + read_idx + read_addr)
//   s==2: FetchBuffer control + entries 0..7
//   s==3: FetchBuffer entries 8..15
//   s==4: ICache control + vb_array + tag_hit/s2_data + lfsr
//   s==5: ICache SRAMs (4x512 data + 64x80 tag via symbolic index k!)
static inline void formal_check_state_slice(const BoomFrontend_glue::Q& m, const Rtl_BoomFrontend_glue::State& rq, int s) {
  if (s == 0) {
    FORMAL_ASSERT(rq.reg_REG == (m.prev_reset ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s1_valid == (m.s1.valid ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s1_vpc == (m.s1.pc & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_s1_is_replay == (m.s1.replay ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s1_is_sfence == (m.s1_is_sfence ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s1_ghist_old_history == m.s1.ghist.old_history);
    FORMAL_ASSERT(rq.reg_s1_ghist_current_saw_branch_not_taken == (m.s1.ghist.current_saw_branch_not_taken ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s1_ghist_new_saw_branch_not_taken == (m.s1.ghist.new_saw_branch_not_taken ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s1_ghist_new_saw_branch_taken == (m.s1.ghist.new_saw_branch_taken ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s1_ghist_ras_idx == (m.s1.ghist.ras_idx & 31u));
    FORMAL_ASSERT(rq.reg_s1_ppc_REG == m.s1_replay_resp.paddr);
    FORMAL_ASSERT(rq.reg_s1_tlb_resp_REG_ae_inst == (m.s1_replay_resp.ae ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s1_tlb_resp_REG_pf_inst == (m.s1_replay_resp.pf ? 1ull : 0ull));

    FORMAL_ASSERT(rq.reg_s2_valid == (m.s2.valid ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s2_vpc == (m.s2.pc & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_s2_is_replay_REG == (m.s2.replay ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s2_ghist_old_history == m.s2.ghist.old_history);
    FORMAL_ASSERT(rq.reg_s2_ghist_current_saw_branch_not_taken == (m.s2.ghist.current_saw_branch_not_taken ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s2_ghist_new_saw_branch_not_taken == (m.s2.ghist.new_saw_branch_not_taken ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s2_ghist_new_saw_branch_taken == (m.s2.ghist.new_saw_branch_taken ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s2_ghist_ras_idx == (m.s2.ghist.ras_idx & 31u));
    FORMAL_ASSERT(rq.reg_s2_ppc == m.s2_tlb_resp.paddr);
    FORMAL_ASSERT(rq.reg_s2_tlb_miss == (m.s2_tlb_miss ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s2_tlb_resp_ae_inst == (m.s2_tlb_resp.ae ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_s2_tlb_resp_pf_inst == (m.s2_tlb_resp.pf ? 1ull : 0ull));

    FORMAL_ASSERT(rq.reg_tlb_io_sfence_REG_valid == (m.sfence_valid ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_tlb_io_sfence_REG_bits_addr == (m.sfence_addr & 0x7fffffffffull));
    FORMAL_ASSERT(rq.reg_tlb_io_sfence_REG_bits_rs1 == (m.sfence_rs1 ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_tlb_io_sfence_REG_bits_rs2 == (m.sfence_rs2 ? 1ull : 0ull));

    FORMAL_ASSERT(rq.reg_f3_maybe_full == (m.f3_full ? 1ull : 0ull));
    if (m.f3_full) {
      FORMAL_ASSERT(rq.reg_f3_ram.get(147, 40) == (m.f3.pc & 0xffffffffffull));
      FORMAL_ASSERT(rq.reg_f3_ram.get(83, 64) == m.f3.data);
      FORMAL_ASSERT(rq.reg_f3_ram.get(79, 4) == (m.f3.mask & 0xfu));
      FORMAL_ASSERT(rq.reg_f3_ram.get(78, 1) == (m.f3.pf ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_f3_ram.get(76, 1) == (m.f3.ae ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_f3_ram.get(12, 64) == m.f3.ghist.old_history);
      FORMAL_ASSERT(rq.reg_f3_ram.get(11, 1) == (m.f3.ghist.current_saw_branch_not_taken ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_f3_ram.get(10, 1) == (m.f3.ghist.new_saw_branch_not_taken ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_f3_ram.get(9, 1) == (m.f3.ghist.new_saw_branch_taken ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_f3_ram.get(4, 5) == (m.f3.ghist.ras_idx & 31u));
      FORMAL_ASSERT(rq.reg_f3_ram.get(2, 2) == (m.f3.fsrc & 3u));
    }
    FORMAL_ASSERT(rq.reg_f3_bpd_resp_maybe_full == (m.f3_bpd_full ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_f3_bpd_resp_io_enq_valid_REG == (m.prev_f3_ready ? 1ull : 0ull));
    if (m.f3_bpd_full) {
      FORMAL_ASSERT(rq.reg_f3_bpd_resp_ram.get(1, 64) == (rtlc::u64)m.f3_bpd_resp.meta);
      FORMAL_ASSERT(rq.reg_f3_bpd_resp_ram.get(65, 56) == ((rtlc::u64)(m.f3_bpd_resp.meta >> 64) & 0xffffffffffffffull));
      for (unsigned i = 0; i < 4u; ++i) {
        unsigned off = 121u + 44u * i;
        FORMAL_ASSERT(rq.reg_f3_bpd_resp_ram.get(off, 40) == (m.f3_bpd_resp.target[i] & 0xffffffffffull));
        FORMAL_ASSERT(rq.reg_f3_bpd_resp_ram.get(off + 40u, 1) == ((m.f3_bpd_resp.valid >> i) & 1u));
        FORMAL_ASSERT(rq.reg_f3_bpd_resp_ram.get(off + 43u, 1) == ((m.f3_bpd_resp.taken >> i) & 1u));
      }
    }
    FORMAL_ASSERT(rq.reg_f3_prev_half == m.f3_prev_half);
    FORMAL_ASSERT(rq.reg_f3_prev_is_half == (m.f3_prev_is_half ? 1ull : 0ull));
  } else if (s == 6) {
    FORMAL_ASSERT(rq.reg_f4_maybe_full == (m.f4_full ? 1ull : 0ull));
    if (m.f4_full) {
      FORMAL_ASSERT(rq.reg_f4_ram.get(643, 40) == (m.f4.pc & 0xffffffffffull));
      FORMAL_ASSERT(rq.reg_f4_ram.get(602, 1) == (m.f4.edge_inst ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_f4_ram.get(342, 4) == (m.f4.sfbs & 0xfu));
      FORMAL_ASSERT(rq.reg_f4_ram.get(285, 1) == (m.f4.cfi_valid ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_f4_ram.get(283, 2) == (m.f4.cfi_idx & 3u));
      FORMAL_ASSERT(rq.reg_f4_ram.get(280, 3) == (m.f4.cfi_type & 7u));
      FORMAL_ASSERT(rq.reg_f4_ram.get(279, 1) == (m.f4.cfi_is_call ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_f4_ram.get(278, 1) == (m.f4.cfi_is_ret ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_f4_ram.get(237, 40) == (m.f4.ras_top & 0xffffffffffull));
      FORMAL_ASSERT(rq.reg_f4_ram.get(228, 4) == (m.f4.mask & 0xfu));
      FORMAL_ASSERT(rq.reg_f4_ram.get(224, 4) == (m.f4.br_mask & 0xfu));
      FORMAL_ASSERT(rq.reg_f4_ram.get(160, 64) == m.f4.ghist.old_history);
      FORMAL_ASSERT(rq.reg_f4_ram.get(159, 1) == (m.f4.ghist.current_saw_branch_not_taken ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_f4_ram.get(158, 1) == (m.f4.ghist.new_saw_branch_not_taken ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_f4_ram.get(157, 1) == (m.f4.ghist.new_saw_branch_taken ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_f4_ram.get(152, 5) == (m.f4.ghist.ras_idx & 31u));
      FORMAL_ASSERT(rq.reg_f4_ram.get(150, 1) == (m.f4.pf ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_f4_ram.get(149, 1) == (m.f4.ae ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_f4_ram.get(4, 64) == (rtlc::u64)m.f4.meta);
      FORMAL_ASSERT(rq.reg_f4_ram.get(68, 56) == ((rtlc::u64)(m.f4.meta >> 64) & 0xffffffffffffffull));
      FORMAL_ASSERT(rq.reg_f4_ram.get(2, 2) == (m.f4.fsrc & 3u));
    }
  } else if (s == 7) {
    if (m.f4_full) {
      FORMAL_ASSERT(rq.reg_f4_ram.get(474, 32) == m.f4.insts[0]);
      FORMAL_ASSERT(rq.reg_f4_ram.get(506, 32) == m.f4.insts[1]);
      FORMAL_ASSERT(rq.reg_f4_ram.get(346, 32) == m.f4.exp_insts[0]);
      FORMAL_ASSERT(rq.reg_f4_ram.get(378, 32) == m.f4.exp_insts[1]);
    }
  } else if (s == 8) {
    if (m.f4_full) {
      FORMAL_ASSERT(rq.reg_f4_ram.get(538, 32) == m.f4.insts[2]);
      FORMAL_ASSERT(rq.reg_f4_ram.get(570, 32) == m.f4.insts[3]);
      FORMAL_ASSERT(rq.reg_f4_ram.get(410, 32) == m.f4.exp_insts[2]);
      FORMAL_ASSERT(rq.reg_f4_ram.get(442, 32) == m.f4.exp_insts[3]);
    }
  } else if (s == 9) {
    FORMAL_ASSERT(m.correction_count <= 2u && m.correction_tail == ((m.correction_head + m.correction_count) & 1u));
    FORMAL_ASSERT(rq.reg_f4_btb_corrections_deq_ptr_value == (m.correction_head & 1u));
    FORMAL_ASSERT(rq.reg_f4_btb_corrections_enq_ptr_value == (m.correction_tail & 1u));
    if (m.correction_count == 0u) FORMAL_ASSERT(rq.reg_f4_btb_corrections_maybe_full == 0ull);
    if (m.correction_count == 2u) FORMAL_ASSERT(rq.reg_f4_btb_corrections_maybe_full == 1ull);
  } else if (s == 10) {
    if (m.correction_count > 0u) {
      const auto& c0 = m.f4_btb_corrections[m.correction_head & 1u];
      FORMAL_ASSERT(rq.mem0_rd0.get(0, 64) == (rtlc::u64)c0.meta);
      FORMAL_ASSERT(rq.mem0_rd0.get(64, 56) == ((rtlc::u64)(c0.meta >> 64) & 0xffffffffffffffull));
      FORMAL_ASSERT(rq.mem0_rd0.get(160, 64) == c0.history);
      FORMAL_ASSERT(rq.mem0_rd0.get(235, 40) == (c0.pc & 0xffffffffffull));
      FORMAL_ASSERT(rq.mem0_rd0.get(275, 4) == (c0.mispredicts & 0xfu));
    }
  } else if (s == 11) {
    if (m.correction_count == 2u) {
      unsigned i1 = (m.correction_head ^ 1u) & 1u;
      const auto& c1 = m.f4_btb_corrections[i1];
      FORMAL_ASSERT(rq.mem0[i1].get(0, 64) == (rtlc::u64)c1.meta);
      FORMAL_ASSERT(rq.mem0[i1].get(64, 56) == ((rtlc::u64)(c1.meta >> 64) & 0xffffffffffffffull));
      FORMAL_ASSERT(rq.mem0[i1].get(160, 64) == c1.history);
      FORMAL_ASSERT(rq.mem0[i1].get(235, 40) == (c1.pc & 0xffffffffffull));
      FORMAL_ASSERT(rq.mem0[i1].get(275, 4) == (c1.mispredicts & 0xfu));
    }
  } else if (s == 1) {
    FORMAL_ASSERT(rq.reg_ras_read_idx == (m.ras_read_idx & 31u));
    rtlc::u64 rtl_ra = rq.reg_ras_io_read_addr_REG ? rq.reg_ras_io_read_addr_REG_1 : rq.reg_ras_io_read_addr_REG_2;
    FORMAL_ASSERT(rtl_ra == (m.ras_read_addr & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_0 == (BoomFrontend_glue::Q::ras[0] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_1 == (BoomFrontend_glue::Q::ras[1] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_2 == (BoomFrontend_glue::Q::ras[2] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_3 == (BoomFrontend_glue::Q::ras[3] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_4 == (BoomFrontend_glue::Q::ras[4] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_5 == (BoomFrontend_glue::Q::ras[5] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_6 == (BoomFrontend_glue::Q::ras[6] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_7 == (BoomFrontend_glue::Q::ras[7] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_8 == (BoomFrontend_glue::Q::ras[8] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_9 == (BoomFrontend_glue::Q::ras[9] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_10 == (BoomFrontend_glue::Q::ras[10] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_11 == (BoomFrontend_glue::Q::ras[11] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_12 == (BoomFrontend_glue::Q::ras[12] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_13 == (BoomFrontend_glue::Q::ras[13] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_14 == (BoomFrontend_glue::Q::ras[14] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_15 == (BoomFrontend_glue::Q::ras[15] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_16 == (BoomFrontend_glue::Q::ras[16] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_17 == (BoomFrontend_glue::Q::ras[17] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_18 == (BoomFrontend_glue::Q::ras[18] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_19 == (BoomFrontend_glue::Q::ras[19] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_20 == (BoomFrontend_glue::Q::ras[20] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_21 == (BoomFrontend_glue::Q::ras[21] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_22 == (BoomFrontend_glue::Q::ras[22] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_23 == (BoomFrontend_glue::Q::ras[23] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_24 == (BoomFrontend_glue::Q::ras[24] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_25 == (BoomFrontend_glue::Q::ras[25] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_26 == (BoomFrontend_glue::Q::ras[26] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_27 == (BoomFrontend_glue::Q::ras[27] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_28 == (BoomFrontend_glue::Q::ras[28] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_29 == (BoomFrontend_glue::Q::ras[29] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_30 == (BoomFrontend_glue::Q::ras[30] & 0xffffffffffull));
    FORMAL_ASSERT(rq.reg_ras_ras_31 == (BoomFrontend_glue::Q::ras[31] & 0xffffffffffull));
  } else if (s == 2) {
    FORMAL_ASSERT(m.fb_initialized && ((m.fb_head & 1u) == 0u));
    FORMAL_ASSERT(rq.reg_fb_head == (1ull << ((m.fb_head >> 1) & 7u)));
    FORMAL_ASSERT(rq.reg_fb_tail == (1ull << (m.fb_tail & 15u)));
    FORMAL_ASSERT(rq.reg_fb_maybe_full == (m.fb_maybe_full ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_0_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[0].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_0_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[0].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_0_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[0].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_0_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[0].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_0_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[0].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_0_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[0].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_0_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[0].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_0_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[0].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_0_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[0].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_0_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[0].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_0_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[0].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_0_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[0].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_0_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[0].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_0_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[0].xcpt_pf_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_1_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[1].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_1_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[1].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_1_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[1].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_1_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[1].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_1_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[1].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_1_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[1].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_1_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[1].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_1_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[1].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_1_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[1].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_1_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[1].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_1_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[1].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_1_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[1].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_1_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[1].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_1_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[1].xcpt_pf_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_2_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[2].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_2_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[2].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_2_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[2].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_2_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[2].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_2_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[2].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_2_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[2].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_2_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[2].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_2_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[2].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_2_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[2].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_2_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[2].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_2_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[2].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_2_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[2].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_2_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[2].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_2_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[2].xcpt_pf_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_3_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[3].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_3_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[3].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_3_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[3].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_3_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[3].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_3_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[3].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_3_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[3].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_3_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[3].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_3_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[3].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_3_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[3].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_3_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[3].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_3_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[3].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_3_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[3].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_3_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[3].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_3_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[3].xcpt_pf_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_4_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[4].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_4_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[4].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_4_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[4].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_4_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[4].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_4_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[4].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_4_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[4].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_4_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[4].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_4_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[4].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_4_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[4].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_4_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[4].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_4_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[4].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_4_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[4].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_4_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[4].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_4_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[4].xcpt_pf_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_5_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[5].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_5_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[5].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_5_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[5].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_5_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[5].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_5_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[5].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_5_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[5].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_5_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[5].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_5_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[5].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_5_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[5].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_5_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[5].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_5_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[5].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_5_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[5].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_5_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[5].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_5_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[5].xcpt_pf_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_6_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[6].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_6_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[6].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_6_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[6].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_6_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[6].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_6_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[6].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_6_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[6].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_6_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[6].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_6_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[6].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_6_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[6].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_6_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[6].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_6_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[6].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_6_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[6].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_6_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[6].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_6_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[6].xcpt_pf_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_7_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[7].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_7_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[7].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_7_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[7].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_7_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[7].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_7_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[7].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_7_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[7].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_7_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[7].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_7_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[7].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_7_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[7].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_7_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[7].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_7_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[7].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_7_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[7].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_7_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[7].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_7_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[7].xcpt_pf_if);
  } else if (s == 3) {
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_8_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[8].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_8_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[8].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_8_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[8].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_8_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[8].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_8_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[8].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_8_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[8].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_8_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[8].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_8_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[8].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_8_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[8].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_8_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[8].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_8_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[8].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_8_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[8].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_8_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[8].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_8_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[8].xcpt_pf_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_9_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[9].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_9_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[9].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_9_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[9].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_9_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[9].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_9_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[9].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_9_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[9].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_9_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[9].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_9_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[9].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_9_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[9].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_9_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[9].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_9_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[9].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_9_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[9].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_9_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[9].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_9_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[9].xcpt_pf_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_10_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[10].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_10_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[10].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_10_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[10].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_10_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[10].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_10_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[10].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_10_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[10].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_10_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[10].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_10_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[10].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_10_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[10].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_10_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[10].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_10_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[10].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_10_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[10].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_10_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[10].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_10_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[10].xcpt_pf_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_11_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[11].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_11_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[11].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_11_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[11].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_11_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[11].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_11_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[11].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_11_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[11].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_11_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[11].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_11_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[11].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_11_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[11].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_11_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[11].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_11_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[11].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_11_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[11].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_11_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[11].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_11_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[11].xcpt_pf_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_12_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[12].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_12_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[12].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_12_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[12].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_12_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[12].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_12_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[12].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_12_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[12].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_12_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[12].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_12_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[12].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_12_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[12].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_12_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[12].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_12_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[12].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_12_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[12].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_12_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[12].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_12_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[12].xcpt_pf_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_13_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[13].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_13_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[13].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_13_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[13].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_13_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[13].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_13_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[13].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_13_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[13].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_13_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[13].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_13_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[13].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_13_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[13].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_13_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[13].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_13_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[13].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_13_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[13].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_13_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[13].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_13_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[13].xcpt_pf_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_14_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[14].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_14_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[14].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_14_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[14].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_14_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[14].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_14_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[14].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_14_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[14].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_14_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[14].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_14_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[14].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_14_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[14].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_14_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[14].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_14_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[14].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_14_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[14].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_14_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[14].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_14_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[14].xcpt_pf_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_15_bp_debug_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[15].bp_debug_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_15_bp_xcpt_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[15].bp_xcpt_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_15_debug_fsrc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[15].debug_fsrc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_15_debug_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[15].debug_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_15_debug_pc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[15].debug_pc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_15_edge_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[15].edge_inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_15_ftq_idx == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[15].ftq_idx);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_15_inst == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[15].inst);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_15_is_rvc == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[15].is_rvc);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_15_is_sfb == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[15].is_sfb);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_15_pc_lob == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[15].pc_lob);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_15_taken == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[15].taken);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_15_xcpt_ae_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[15].xcpt_ae_if);
    FORMAL_ASSERT(rq.reg_fb_fb_uop_ram_15_xcpt_pf_if == (rtlc::u64)BoomFrontend_glue::Q::fb_uop_ram[15].xcpt_pf_if);
  } else if (s == 4) {
    FORMAL_ASSERT(rq.reg_icache_invalidated == (m.icache.invalidated ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_icache_r_counter == (m.icache.refill_counter & 0x1ffu));
    FORMAL_ASSERT(rq.reg_icache_refill_paddr == m.icache.refill_paddr);
    FORMAL_ASSERT(rq.reg_icache_refill_valid == (m.icache.refill_valid ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_icache_s1_valid == (m.icache.s1_valid ? 1ull : 0ull));
    FORMAL_ASSERT(m.icache.s1_valid == m.icache.read_valid);
    FORMAL_ASSERT(!(m.icache.s2_valid && m.s2_tlb_miss));
    FORMAL_ASSERT(!(m.s1.valid && m.s1.replay && (m.s1_replay_resp.ae || m.s1_replay_resp.pf)));
    FORMAL_ASSERT(!(m.s2.valid && m.s2.replay && (m.s2_tlb_resp.ae || m.s2_tlb_resp.pf)));
    FORMAL_ASSERT(rq.reg_icache_s2_valid == (m.icache.s2_valid ? 1ull : 0ull));
    FORMAL_ASSERT(rq.reg_icache_s2_miss_REG == (m.icache.prev_refill_valid ? 1ull : 0ull));
    if (m.icache.s2_valid) {
      FORMAL_ASSERT(rq.reg_icache_s2_hit == (m.icache.s2_tag_hit != 0u ? 1ull : 0ull));
      FORMAL_ASSERT(rq.reg_icache_s2_tag_hit_0 == ((m.icache.s2_tag_hit >> 0) & 1u));
      FORMAL_ASSERT(rq.reg_icache_s2_tag_hit_1 == ((m.icache.s2_tag_hit >> 1) & 1u));
      FORMAL_ASSERT(rq.reg_icache_s2_tag_hit_2 == ((m.icache.s2_tag_hit >> 2) & 1u));
      FORMAL_ASSERT(rq.reg_icache_s2_tag_hit_3 == ((m.icache.s2_tag_hit >> 3) & 1u));
      rtlc::u64 rtl_s2d = (rq.reg_icache_s2_tag_hit_0 ? rq.mem1_rd0 : 0ull) |
                          (rq.reg_icache_s2_tag_hit_1 ? rq.mem2_rd0 : 0ull) |
                          (rq.reg_icache_s2_tag_hit_2 ? rq.mem3_rd0 : 0ull) |
                          (rq.reg_icache_s2_tag_hit_3 ? rq.mem4_rd0 : 0ull);
      FORMAL_ASSERT(rtl_s2d == m.icache.s2_data);
    }
    for (unsigned w = 0; w < 4u; ++w) FORMAL_ASSERT(rq.reg_icache_vb_array.w[w] == m.icache.vb_array.w[w]);
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_0 == ((m.icache.repl_lfsr >> 0) & 1ull));
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_1 == ((m.icache.repl_lfsr >> 1) & 1ull));
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_2 == ((m.icache.repl_lfsr >> 2) & 1ull));
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_3 == ((m.icache.repl_lfsr >> 3) & 1ull));
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_4 == ((m.icache.repl_lfsr >> 4) & 1ull));
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_5 == ((m.icache.repl_lfsr >> 5) & 1ull));
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_6 == ((m.icache.repl_lfsr >> 6) & 1ull));
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_7 == ((m.icache.repl_lfsr >> 7) & 1ull));
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_8 == ((m.icache.repl_lfsr >> 8) & 1ull));
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_9 == ((m.icache.repl_lfsr >> 9) & 1ull));
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_10 == ((m.icache.repl_lfsr >> 10) & 1ull));
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_11 == ((m.icache.repl_lfsr >> 11) & 1ull));
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_12 == ((m.icache.repl_lfsr >> 12) & 1ull));
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_13 == ((m.icache.repl_lfsr >> 13) & 1ull));
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_14 == ((m.icache.repl_lfsr >> 14) & 1ull));
    FORMAL_ASSERT(rq.reg_icache_repl_way_prng_state_15 == ((m.icache.repl_lfsr >> 15) & 1ull));
  } else if (s == 5) {
    FORMAL_ASSERT(((rq.reg_icache_tag_array_ext__RW0_ren_d0 & ~rq.reg_icache_tag_array_ext__RW0_rmode_d0) & 1u) == (m.icache.read_valid ? 1ull : 0ull));
    if (m.icache.read_valid) {
      FORMAL_ASSERT(rq.reg_icache_dataArrayWay_0_ext__RW0_raddr_d0 == (m.icache.data_read_row & 511u));
      FORMAL_ASSERT(rq.reg_icache_dataArrayWay_1_ext__RW0_raddr_d0 == (m.icache.data_read_row & 511u));
      FORMAL_ASSERT(rq.reg_icache_dataArrayWay_2_ext__RW0_raddr_d0 == (m.icache.data_read_row & 511u));
      FORMAL_ASSERT(rq.reg_icache_dataArrayWay_3_ext__RW0_raddr_d0 == (m.icache.data_read_row & 511u));
      FORMAL_ASSERT((rq.mem5_rd0 & rtlc::mask128(80)) == (BoomFrontend_glue::Q::ICache::tag_raw[(m.icache.data_read_row >> 3) & 63u] & rtlc::mask128(80)));
    }
    unsigned _k = nondet_ushort() & 511u;
    FORMAL_ASSERT(rq.mem1[_k] == BoomFrontend_glue::Q::ICache::data_w0[_k]);
    FORMAL_ASSERT(rq.mem2[_k] == BoomFrontend_glue::Q::ICache::data_w1[_k]);
    FORMAL_ASSERT(rq.mem3[_k] == BoomFrontend_glue::Q::ICache::data_w2[_k]);
    FORMAL_ASSERT(rq.mem4[_k] == BoomFrontend_glue::Q::ICache::data_w3[_k]);
    unsigned _t = nondet_uchar() & 63u;
    FORMAL_ASSERT((rq.mem5[_t] & rtlc::mask128(80)) == (BoomFrontend_glue::Q::ICache::tag_raw[_t] & rtlc::mask128(80)));
  }
}

static inline void formal_check_state_equiv(const BoomFrontend_glue::Q& m, const Rtl_BoomFrontend_glue::State& rq) {
  for (int s = 0; s < 12; ++s) formal_check_state_slice(m, rq, s);
}

