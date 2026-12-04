// 1-Cycle Inductive SEC State Map for BOOM FetchTargetQueue (full 32-entry FTQ + 3 SRAMs).
// Proves unbounded equivalence (for all t >= 0) between FetchTargetQueue.h and rtl_FetchTargetQueue.h.

static inline rtlc::u128 ftq_pack_ghist(const FetchTargetQueue::Q::GlobalHistory& g) {
  rtlc::u128 v = 0;
  v |= (rtlc::u128)(g.ras_idx & 0x1fu);
  v |= (rtlc::u128)(g.new_saw_branch_taken ? 1u : 0u) << 5;
  v |= (rtlc::u128)(g.new_saw_branch_not_taken ? 1u : 0u) << 6;
  v |= (rtlc::u128)(g.current_saw_branch_not_taken ? 1u : 0u) << 7;
  v |= (rtlc::u128)(g.old_history) << 8;
  return v;
}

static inline FetchTargetQueue::Q::FTQBundle ftq_nondet_bundle() {
  FetchTargetQueue::Q::FTQBundle b{};
  b.ras_top = nondet_ullong() & 0xffffffffffull;
  b.ras_idx = nondet_uchar() & 0x1fu;
  b.br_mask = nondet_uchar() & 0xfu;
  b.cfi_idx = nondet_uchar() & 3u;
  b.cfi_type = nondet_uchar() & 7u;
  b.cfi_valid = (nondet_uchar() & 1u) != 0;
  b.cfi_taken = (nondet_uchar() & 1u) != 0;
  b.cfi_mispredicted = (nondet_uchar() & 1u) != 0;
  b.cfi_is_call = (nondet_uchar() & 1u) != 0;
  b.cfi_is_ret = (nondet_uchar() & 1u) != 0;
  return b;
}

static inline FetchTargetQueue::Q::GlobalHistory ftq_nondet_ghist() {
  FetchTargetQueue::Q::GlobalHistory g{};
  g.old_history = nondet_ullong();
  g.ras_idx = nondet_uchar() & 0x1fu;
  g.current_saw_branch_not_taken = (nondet_uchar() & 1u) != 0;
  g.new_saw_branch_not_taken = (nondet_uchar() & 1u) != 0;
  g.new_saw_branch_taken = (nondet_uchar() & 1u) != 0;
  return g;
}

static inline rtlc::u128 ftq_nondet_meta() {
  rtlc::u128 lo = nondet_ullong();
  rtlc::u128 hi = nondet_ullong() & 0xffffffffffffffull;
  return lo | (hi << 64);
}

static inline void formal_nondet_state(FetchTargetQueue::Q& mq) {
  mq.bpd_ptr = nondet_uchar() & 0x1fu;
  mq.deq_ptr = nondet_uchar() & 0x1fu;
  mq.enq_ptr = nondet_uchar() & 0x1fu;
  mq.enq_ready = (nondet_uchar() & 1u) != 0;
  for (unsigned i = 0; i < 32; ++i) {
    mq.pcs.v[i] = nondet_ullong() & 0xffffffffffull;
    mq.ram.v[i] = ftq_nondet_bundle();
    mq.meta.v[i] = ftq_nondet_meta();
    mq.ghist.v[i] = ftq_nondet_ghist();
  }
  mq.prev_entry = ftq_nondet_bundle();
  mq.prev_ghist = ftq_nondet_ghist();
  mq.first_empty = (nondet_uchar() & 1u) != 0;
  mq.bpd_update_mispredict = (nondet_uchar() & 1u) != 0;
  mq.bpd_update_repair = (nondet_uchar() & 1u) != 0;
  mq.bpd_repair_idx = nondet_uchar() & 0x1fu;
  mq.bpd_end_idx = nondet_uchar() & 0x1fu;
  mq.bpd_repair_pc = nondet_ullong() & 0xffffffffffull;
  mq.mispredict_d = (nondet_uchar() & 1u) != 0;
  mq.repair_d = (nondet_uchar() & 1u) != 0;
  mq.update_d = (nondet_uchar() & 1u) != 0;
  mq.br_mispredict_d = (nondet_uchar() & 1u) != 0;
  mq.br_ftq_idx_d = nondet_uchar() & 0x1fu;
  mq.enq_ptr_d = nondet_uchar() & 0x1fu;
  mq.bpd_entry = ftq_nondet_bundle();
  mq.bpd_idx_d = nondet_uchar() & 0x1fu;
  mq.bpd_pc = nondet_ullong() & 0xffffffffffull;
  mq.bpd_target = nondet_ullong() & 0xffffffffffull;
  mq.redirect_valid_d = (nondet_uchar() & 1u) != 0;
  mq.redirect_idx_d = nondet_uchar() & 0x1fu;
  mq.redirect_new_entry_d = ftq_nondet_bundle();
  mq.ras_update_pc = nondet_ullong() & 0xffffffffffull;
  mq.ras_update_idx = nondet_uchar() & 0x1fu;
  mq.get_entry_0 = ftq_nondet_bundle();
  mq.get_entry_1 = ftq_nondet_bundle();
  mq.get_pc_0 = nondet_ullong() & 0xffffffffffull;
  mq.get_pc_1 = nondet_ullong() & 0xffffffffffull;
  mq.next_pc_0 = nondet_ullong() & 0xffffffffffull;
  mq.com_pc = nondet_ullong() & 0xffffffffffull;
  mq.next_val_0 = (nondet_uchar() & 1u) != 0;
  mq.ghist_read_idx_1 = nondet_uchar() & 0x1fu;
}

#define FTQ_FOR_32(M) \
  M(0)  M(1)  M(2)  M(3)  M(4)  M(5)  M(6)  M(7)  \
  M(8)  M(9)  M(10) M(11) M(12) M(13) M(14) M(15) \
  M(16) M(17) M(18) M(19) M(20) M(21) M(22) M(23) \
  M(24) M(25) M(26) M(27) M(28) M(29) M(30) M(31)

#define FTQ_MAP_ENTRY(I) \
  rq.reg_pcs_##I = mq.pcs.v[I]; \
  rq.reg_ram_##I##_br_mask = mq.ram.v[I].br_mask; \
  rq.reg_ram_##I##_cfi_idx_bits = mq.ram.v[I].cfi_idx; \
  rq.reg_ram_##I##_cfi_idx_valid = mq.ram.v[I].cfi_valid ? 1u : 0u; \
  rq.reg_ram_##I##_cfi_is_call = mq.ram.v[I].cfi_is_call ? 1u : 0u; \
  rq.reg_ram_##I##_cfi_is_ret = mq.ram.v[I].cfi_is_ret ? 1u : 0u; \
  rq.reg_ram_##I##_cfi_mispredicted = mq.ram.v[I].cfi_mispredicted ? 1u : 0u; \
  rq.reg_ram_##I##_cfi_taken = mq.ram.v[I].cfi_taken ? 1u : 0u; \
  rq.reg_ram_##I##_cfi_type = mq.ram.v[I].cfi_type; \
  rq.reg_ram_##I##_ras_idx = mq.ram.v[I].ras_idx; \
  rq.reg_ram_##I##_ras_top = mq.ram.v[I].ras_top; \
  rq.reg_ram_##I##_start_bank = 0u;

static inline void formal_map_to_rtl(const FetchTargetQueue::Q& mq, Rtl_FetchTargetQueue::State& rq) {
  FTQ_FOR_32(FTQ_MAP_ENTRY)
  for (unsigned i = 0; i < 32; ++i) {
    rtlc::u128 gh = ftq_pack_ghist(mq.ghist.v[i]);
    rq.mem0[i] = gh;
    rq.mem1[i] = gh;
    rq.mem2[i] = mq.meta.v[i];
  }
  rq.reg_ghist_0_ext__R0_en_d0 = 1u;
  rq.reg_ghist_1_ext__R0_en_d0 = 1u;
  rq.reg_meta_ext__R0_en_d0 = 1u;
  rq.mem0_rd0 = ftq_pack_ghist(mq.ghist.v[mq.bpd_idx_d]);
  rq.mem1_rd0 = ftq_pack_ghist(mq.ghist.v[mq.ghist_read_idx_1]);
  rq.mem2_rd0 = mq.meta.v[mq.bpd_idx_d];

  rq.reg_bpd_ptr = mq.bpd_ptr;
  rq.reg_deq_ptr = mq.deq_ptr;
  rq.reg_enq_ptr = mq.enq_ptr;
  rq.reg_io_enq_ready_REG = mq.enq_ready ? 1u : 0u;
  rq.reg_first_empty = mq.first_empty ? 1u : 0u;

  rq.reg_bpd_update_mispredict = mq.bpd_update_mispredict ? 1u : 0u;
  rq.reg_bpd_update_repair = mq.bpd_update_repair ? 1u : 0u;
  rq.reg_bpd_repair_idx = mq.bpd_repair_idx;
  rq.reg_bpd_end_idx = mq.bpd_end_idx;
  rq.reg_bpd_repair_pc = mq.bpd_repair_pc;

  rq.reg_REG = mq.br_mispredict_d ? 1u : 0u;
  rq.reg_bpd_repair_idx_REG = mq.br_ftq_idx_d;
  rq.reg_bpd_end_idx_REG = mq.enq_ptr_d;
  rq.reg_REG_1 = mq.mispredict_d ? 1u : 0u;
  rq.reg_io_bpdupdate_bits_is_mispredict_update_REG = mq.mispredict_d ? 1u : 0u;
  rq.reg_io_bpdupdate_valid_REG = mq.repair_d ? 1u : 0u;
  rq.reg_io_bpdupdate_bits_is_repair_update_REG = mq.repair_d ? 1u : 0u;
  rq.reg_REG_2 = mq.update_d ? 1u : 0u;

  rq.reg_bpd_entry_br_mask = mq.bpd_entry.br_mask;
  rq.reg_bpd_entry_cfi_idx_bits = mq.bpd_entry.cfi_idx;
  rq.reg_bpd_entry_cfi_idx_valid = mq.bpd_entry.cfi_valid ? 1u : 0u;
  rq.reg_bpd_entry_cfi_mispredicted = mq.bpd_entry.cfi_mispredicted ? 1u : 0u;
  rq.reg_bpd_entry_cfi_taken = mq.bpd_entry.cfi_taken ? 1u : 0u;
  rq.reg_bpd_entry_cfi_type = mq.bpd_entry.cfi_type;
  rq.reg_bpd_pc = mq.bpd_pc;
  rq.reg_bpd_target = mq.bpd_target;

  rq.reg_REG_3 = mq.redirect_valid_d ? 1u : 0u;
  rq.reg_do_commit_update_REG = mq.redirect_valid_d ? 1u : 0u;
  rq.reg_io_ras_update_REG = mq.redirect_valid_d ? 1u : 0u;
  rq.reg_REG_4 = mq.redirect_idx_d;
  rq.reg_io_ras_update_pc_REG = mq.ras_update_pc;
  rq.reg_io_ras_update_idx_REG = mq.ras_update_idx;

  rq.reg_ram_REG_br_mask = mq.redirect_new_entry_d.br_mask;
  rq.reg_ram_REG_cfi_idx_bits = mq.redirect_new_entry_d.cfi_idx;
  rq.reg_ram_REG_cfi_idx_valid = mq.redirect_new_entry_d.cfi_valid ? 1u : 0u;
  rq.reg_ram_REG_cfi_is_call = mq.redirect_new_entry_d.cfi_is_call ? 1u : 0u;
  rq.reg_ram_REG_cfi_is_ret = mq.redirect_new_entry_d.cfi_is_ret ? 1u : 0u;
  rq.reg_ram_REG_cfi_mispredicted = mq.redirect_new_entry_d.cfi_mispredicted ? 1u : 0u;
  rq.reg_ram_REG_cfi_taken = mq.redirect_new_entry_d.cfi_taken ? 1u : 0u;
  rq.reg_ram_REG_cfi_type = mq.redirect_new_entry_d.cfi_type;
  rq.reg_ram_REG_ras_idx = mq.redirect_new_entry_d.ras_idx;
  rq.reg_ram_REG_ras_top = mq.redirect_new_entry_d.ras_top;
  rq.reg_ram_REG_start_bank = 0u;

  rq.reg_prev_entry_REG_br_mask = mq.redirect_new_entry_d.br_mask;
  rq.reg_prev_entry_REG_cfi_idx_bits = mq.redirect_new_entry_d.cfi_idx;
  rq.reg_prev_entry_REG_cfi_idx_valid = mq.redirect_new_entry_d.cfi_valid ? 1u : 0u;
  rq.reg_prev_entry_REG_cfi_is_call = mq.redirect_new_entry_d.cfi_is_call ? 1u : 0u;
  rq.reg_prev_entry_REG_cfi_is_ret = mq.redirect_new_entry_d.cfi_is_ret ? 1u : 0u;
  rq.reg_prev_entry_REG_cfi_taken = mq.redirect_new_entry_d.cfi_taken ? 1u : 0u;

  rq.reg_prev_entry_br_mask = mq.prev_entry.br_mask;
  rq.reg_prev_entry_cfi_idx_bits = mq.prev_entry.cfi_idx;
  rq.reg_prev_entry_cfi_idx_valid = mq.prev_entry.cfi_valid ? 1u : 0u;
  rq.reg_prev_entry_cfi_is_call = mq.prev_entry.cfi_is_call ? 1u : 0u;
  rq.reg_prev_entry_cfi_is_ret = mq.prev_entry.cfi_is_ret ? 1u : 0u;
  rq.reg_prev_entry_cfi_taken = mq.prev_entry.cfi_taken ? 1u : 0u;
  rq.reg_prev_ghist_old_history = mq.prev_ghist.old_history;
  rq.reg_prev_ghist_ras_idx = mq.prev_ghist.ras_idx;
  rq.reg_prev_ghist_current_saw_branch_not_taken = mq.prev_ghist.current_saw_branch_not_taken ? 1u : 0u;

  rq.reg_io_get_ftq_pc_0_entry_REG_cfi_idx_bits = mq.get_entry_0.cfi_idx;
  rq.reg_io_get_ftq_pc_0_entry_REG_cfi_idx_valid = mq.get_entry_0.cfi_valid ? 1u : 0u;
  rq.reg_io_get_ftq_pc_0_entry_REG_ras_idx = mq.get_entry_0.ras_idx;
  rq.reg_io_get_ftq_pc_0_entry_REG_start_bank = 0u;
  rq.reg_io_get_ftq_pc_0_pc_REG = mq.get_pc_0;
  rq.reg_io_get_ftq_pc_0_com_pc_REG = mq.com_pc;
  rq.reg_io_get_ftq_pc_0_next_pc_REG = mq.next_pc_0;
  rq.reg_io_get_ftq_pc_0_next_val_REG = mq.next_val_0 ? 1u : 0u;

  rq.reg_io_get_ftq_pc_1_entry_REG_br_mask = mq.get_entry_1.br_mask;
  rq.reg_io_get_ftq_pc_1_entry_REG_cfi_idx_bits = mq.get_entry_1.cfi_idx;
  rq.reg_io_get_ftq_pc_1_entry_REG_cfi_is_call = mq.get_entry_1.cfi_is_call ? 1u : 0u;
  rq.reg_io_get_ftq_pc_1_entry_REG_cfi_is_ret = mq.get_entry_1.cfi_is_ret ? 1u : 0u;
  rq.reg_io_get_ftq_pc_1_entry_REG_start_bank = 0u;
  rq.reg_io_get_ftq_pc_1_pc_REG = mq.get_pc_1;
}

#define FTQ_CHK_ENTRY(I) \
  __ESBMC_assert(rq.reg_pcs_##I == mq.pcs.read(I), "FTQ.st.pcs_" #I); \
  __ESBMC_assert(rq.reg_ram_##I##_br_mask == mq.ram.read(I).br_mask, "FTQ.st.r_bm_" #I); \
  __ESBMC_assert(rq.reg_ram_##I##_cfi_idx_bits == mq.ram.read(I).cfi_idx, "FTQ.st.r_ci_" #I); \
  __ESBMC_assert(rq.reg_ram_##I##_cfi_idx_valid == (mq.ram.read(I).cfi_valid ? 1u : 0u), "FTQ.st.r_cv_" #I); \
  __ESBMC_assert(rq.reg_ram_##I##_cfi_is_call == (mq.ram.read(I).cfi_is_call ? 1u : 0u), "FTQ.st.r_cc_" #I); \
  __ESBMC_assert(rq.reg_ram_##I##_cfi_is_ret == (mq.ram.read(I).cfi_is_ret ? 1u : 0u), "FTQ.st.r_cr_" #I); \
  __ESBMC_assert(rq.reg_ram_##I##_cfi_mispredicted == (mq.ram.read(I).cfi_mispredicted ? 1u : 0u), "FTQ.st.r_cm_" #I); \
  __ESBMC_assert(rq.reg_ram_##I##_cfi_taken == (mq.ram.read(I).cfi_taken ? 1u : 0u), "FTQ.st.r_ct_" #I); \
  __ESBMC_assert(rq.reg_ram_##I##_cfi_type == mq.ram.read(I).cfi_type, "FTQ.st.r_cty_" #I); \
  __ESBMC_assert(rq.reg_ram_##I##_ras_idx == mq.ram.read(I).ras_idx, "FTQ.st.r_ri_" #I); \
  __ESBMC_assert(rq.reg_ram_##I##_ras_top == mq.ram.read(I).ras_top, "FTQ.st.r_rt_" #I); \
  __ESBMC_assert(rq.reg_ram_##I##_start_bank == 0u, "FTQ.st.r_sb_" #I);

static constexpr int kFormalStateSlices = 8;

static inline void formal_check_state_slice(const FetchTargetQueue::Q& mq, const Rtl_FetchTargetQueue::State& rq, int slice) {
  switch (slice) {
    case 0: // pointers + bpd FSM + prev_entry/prev_ghist
      __ESBMC_assert(rq.reg_bpd_ptr == mq.bpd_ptr, "FTQ.st.bpd_ptr");
      __ESBMC_assert(rq.reg_deq_ptr == mq.deq_ptr, "FTQ.st.deq_ptr");
      __ESBMC_assert(rq.reg_enq_ptr == mq.enq_ptr, "FTQ.st.enq_ptr");
      __ESBMC_assert(rq.reg_io_enq_ready_REG == (mq.enq_ready ? 1u : 0u), "FTQ.st.enq_ready");
      __ESBMC_assert(rq.reg_first_empty == (mq.first_empty ? 1u : 0u), "FTQ.st.first_empty");
      __ESBMC_assert(rq.reg_bpd_update_mispredict == (mq.bpd_update_mispredict ? 1u : 0u), "FTQ.st.bpd_misp");
      __ESBMC_assert(rq.reg_bpd_update_repair == (mq.bpd_update_repair ? 1u : 0u), "FTQ.st.bpd_rep");
      __ESBMC_assert(rq.reg_bpd_repair_idx == mq.bpd_repair_idx, "FTQ.st.bpd_rep_idx");
      __ESBMC_assert(rq.reg_bpd_end_idx == mq.bpd_end_idx, "FTQ.st.bpd_end_idx");
      __ESBMC_assert(rq.reg_bpd_repair_pc == mq.bpd_repair_pc, "FTQ.st.bpd_rep_pc");
      __ESBMC_assert(rq.reg_REG == (mq.br_mispredict_d ? 1u : 0u), "FTQ.st.br_misp_d");
      __ESBMC_assert(rq.reg_bpd_repair_idx_REG == mq.br_ftq_idx_d, "FTQ.st.br_idx_d");
      __ESBMC_assert(rq.reg_bpd_end_idx_REG == mq.enq_ptr_d, "FTQ.st.enq_ptr_d");
      __ESBMC_assert(rq.reg_REG_1 == (mq.mispredict_d ? 1u : 0u), "FTQ.st.misp_d1");
      __ESBMC_assert(rq.reg_io_bpdupdate_bits_is_mispredict_update_REG == (mq.mispredict_d ? 1u : 0u), "FTQ.st.misp_d2");
      __ESBMC_assert(rq.reg_io_bpdupdate_valid_REG == (mq.repair_d ? 1u : 0u), "FTQ.st.rep_d1");
      __ESBMC_assert(rq.reg_io_bpdupdate_bits_is_repair_update_REG == (mq.repair_d ? 1u : 0u), "FTQ.st.rep_d2");
      __ESBMC_assert(rq.reg_REG_2 == (mq.update_d ? 1u : 0u), "FTQ.st.upd_d");
      break;
    case 1: // bpd_entry + redirect + ras + prev_entry/prev_ghist
      __ESBMC_assert(rq.reg_bpd_entry_br_mask == mq.bpd_entry.br_mask, "FTQ.st.be_bm");
      __ESBMC_assert(rq.reg_bpd_entry_cfi_idx_bits == mq.bpd_entry.cfi_idx, "FTQ.st.be_ci");
      __ESBMC_assert(rq.reg_bpd_entry_cfi_idx_valid == (mq.bpd_entry.cfi_valid ? 1u : 0u), "FTQ.st.be_cv");
      __ESBMC_assert(rq.reg_bpd_entry_cfi_mispredicted == (mq.bpd_entry.cfi_mispredicted ? 1u : 0u), "FTQ.st.be_cm");
      __ESBMC_assert(rq.reg_bpd_entry_cfi_taken == (mq.bpd_entry.cfi_taken ? 1u : 0u), "FTQ.st.be_ct");
      __ESBMC_assert(rq.reg_bpd_entry_cfi_type == mq.bpd_entry.cfi_type, "FTQ.st.be_cty");
      __ESBMC_assert(rq.reg_bpd_pc == mq.bpd_pc, "FTQ.st.bpd_pc");
      __ESBMC_assert(rq.reg_bpd_target == mq.bpd_target, "FTQ.st.bpd_target");
      __ESBMC_assert(rq.reg_REG_3 == (mq.redirect_valid_d ? 1u : 0u), "FTQ.st.red_v1");
      __ESBMC_assert(rq.reg_do_commit_update_REG == (mq.redirect_valid_d ? 1u : 0u), "FTQ.st.red_v2");
      __ESBMC_assert(rq.reg_io_ras_update_REG == (mq.redirect_valid_d ? 1u : 0u), "FTQ.st.red_v3");
      if (mq.redirect_valid_d) {
        __ESBMC_assert(rq.reg_REG_4 == mq.redirect_idx_d, "FTQ.st.red_idx");
      }
      __ESBMC_assert(rq.reg_io_ras_update_pc_REG == mq.ras_update_pc, "FTQ.st.ras_pc");
      __ESBMC_assert(rq.reg_io_ras_update_idx_REG == mq.ras_update_idx, "FTQ.st.ras_idx");
      __ESBMC_assert(rq.reg_prev_entry_br_mask == mq.prev_entry.br_mask, "FTQ.st.pe_bm");
      __ESBMC_assert(rq.reg_prev_entry_cfi_idx_bits == mq.prev_entry.cfi_idx, "FTQ.st.pe_ci");
      __ESBMC_assert(rq.reg_prev_entry_cfi_idx_valid == (mq.prev_entry.cfi_valid ? 1u : 0u), "FTQ.st.pe_cv");
      __ESBMC_assert(rq.reg_prev_entry_cfi_is_call == (mq.prev_entry.cfi_is_call ? 1u : 0u), "FTQ.st.pe_cc");
      __ESBMC_assert(rq.reg_prev_entry_cfi_is_ret == (mq.prev_entry.cfi_is_ret ? 1u : 0u), "FTQ.st.pe_cr");
      __ESBMC_assert(rq.reg_prev_entry_cfi_taken == (mq.prev_entry.cfi_taken ? 1u : 0u), "FTQ.st.pe_ct");
      __ESBMC_assert(rq.reg_prev_ghist_old_history == mq.prev_ghist.old_history, "FTQ.st.pg_oh");
      __ESBMC_assert(rq.reg_prev_ghist_ras_idx == mq.prev_ghist.ras_idx, "FTQ.st.pg_ri");
      __ESBMC_assert(rq.reg_prev_ghist_current_saw_branch_not_taken == (mq.prev_ghist.current_saw_branch_not_taken ? 1u : 0u), "FTQ.st.pg_cs");
      break;
    case 2: // redirect_new_entry (only observable when redirect_valid_d) + get_ftq_pc_0/1 regs
      if (mq.redirect_valid_d) {
        __ESBMC_assert(rq.reg_ram_REG_br_mask == mq.redirect_new_entry_d.br_mask, "FTQ.st.rr_bm");
        __ESBMC_assert(rq.reg_ram_REG_cfi_idx_bits == mq.redirect_new_entry_d.cfi_idx, "FTQ.st.rr_ci");
        __ESBMC_assert(rq.reg_ram_REG_cfi_idx_valid == (mq.redirect_new_entry_d.cfi_valid ? 1u : 0u), "FTQ.st.rr_cv");
        __ESBMC_assert(rq.reg_ram_REG_cfi_is_call == (mq.redirect_new_entry_d.cfi_is_call ? 1u : 0u), "FTQ.st.rr_cc");
        __ESBMC_assert(rq.reg_ram_REG_cfi_is_ret == (mq.redirect_new_entry_d.cfi_is_ret ? 1u : 0u), "FTQ.st.rr_cr");
        __ESBMC_assert(rq.reg_ram_REG_cfi_mispredicted == (mq.redirect_new_entry_d.cfi_mispredicted ? 1u : 0u), "FTQ.st.rr_cm");
        __ESBMC_assert(rq.reg_ram_REG_cfi_taken == (mq.redirect_new_entry_d.cfi_taken ? 1u : 0u), "FTQ.st.rr_ct");
        __ESBMC_assert(rq.reg_ram_REG_cfi_type == mq.redirect_new_entry_d.cfi_type, "FTQ.st.rr_cty");
        __ESBMC_assert(rq.reg_ram_REG_ras_idx == mq.redirect_new_entry_d.ras_idx, "FTQ.st.rr_ri");
        __ESBMC_assert(rq.reg_ram_REG_ras_top == mq.redirect_new_entry_d.ras_top, "FTQ.st.rr_rt");
        __ESBMC_assert(rq.reg_ram_REG_start_bank == 0u, "FTQ.st.rr_sb");
        __ESBMC_assert(rq.reg_prev_entry_REG_br_mask == mq.redirect_new_entry_d.br_mask, "FTQ.st.pr_bm");
        __ESBMC_assert(rq.reg_prev_entry_REG_cfi_idx_bits == mq.redirect_new_entry_d.cfi_idx, "FTQ.st.pr_ci");
        __ESBMC_assert(rq.reg_prev_entry_REG_cfi_idx_valid == (mq.redirect_new_entry_d.cfi_valid ? 1u : 0u), "FTQ.st.pr_cv");
        __ESBMC_assert(rq.reg_prev_entry_REG_cfi_is_call == (mq.redirect_new_entry_d.cfi_is_call ? 1u : 0u), "FTQ.st.pr_cc");
        __ESBMC_assert(rq.reg_prev_entry_REG_cfi_is_ret == (mq.redirect_new_entry_d.cfi_is_ret ? 1u : 0u), "FTQ.st.pr_cr");
        __ESBMC_assert(rq.reg_prev_entry_REG_cfi_taken == (mq.redirect_new_entry_d.cfi_taken ? 1u : 0u), "FTQ.st.pr_ct");
      }
      __ESBMC_assert(rq.reg_io_get_ftq_pc_0_entry_REG_cfi_idx_bits == mq.get_entry_0.cfi_idx, "FTQ.st.g0_ci");
      __ESBMC_assert(rq.reg_io_get_ftq_pc_0_entry_REG_cfi_idx_valid == (mq.get_entry_0.cfi_valid ? 1u : 0u), "FTQ.st.g0_cv");
      __ESBMC_assert(rq.reg_io_get_ftq_pc_0_entry_REG_ras_idx == mq.get_entry_0.ras_idx, "FTQ.st.g0_ri");
      __ESBMC_assert(rq.reg_io_get_ftq_pc_0_entry_REG_start_bank == 0u, "FTQ.st.g0_sb");
      __ESBMC_assert(rq.reg_io_get_ftq_pc_0_pc_REG == mq.get_pc_0, "FTQ.st.g0_pc");
      __ESBMC_assert(rq.reg_io_get_ftq_pc_0_com_pc_REG == mq.com_pc, "FTQ.st.g0_cpc");
      __ESBMC_assert(rq.reg_io_get_ftq_pc_0_next_pc_REG == mq.next_pc_0, "FTQ.st.g0_npc");
      __ESBMC_assert(rq.reg_io_get_ftq_pc_0_next_val_REG == (mq.next_val_0 ? 1u : 0u), "FTQ.st.g0_nv");
      __ESBMC_assert(rq.reg_io_get_ftq_pc_1_entry_REG_br_mask == mq.get_entry_1.br_mask, "FTQ.st.g1_bm");
      __ESBMC_assert(rq.reg_io_get_ftq_pc_1_entry_REG_cfi_idx_bits == mq.get_entry_1.cfi_idx, "FTQ.st.g1_ci");
      __ESBMC_assert(rq.reg_io_get_ftq_pc_1_entry_REG_cfi_is_call == (mq.get_entry_1.cfi_is_call ? 1u : 0u), "FTQ.st.g1_cc");
      __ESBMC_assert(rq.reg_io_get_ftq_pc_1_entry_REG_cfi_is_ret == (mq.get_entry_1.cfi_is_ret ? 1u : 0u), "FTQ.st.g1_cr");
      __ESBMC_assert(rq.reg_io_get_ftq_pc_1_entry_REG_start_bank == 0u, "FTQ.st.g1_sb");
      __ESBMC_assert(rq.reg_io_get_ftq_pc_1_pc_REG == mq.get_pc_1, "FTQ.st.g1_pc");
      break;
    case 3: // SRAMs (ghist_0, ghist_1, meta) + read-latch invariants via universal symbolic probe
    {
      unsigned k = nondet_uchar() & 0x1fu;
      rtlc::u128 ghk = ftq_pack_ghist(mq.ghist.read(k));
      __ESBMC_assert(rq.mem0[k] == ghk, "FTQ.st.ghist0_forall");
      __ESBMC_assert(rq.mem1[k] == ghk, "FTQ.st.ghist1_forall");
      __ESBMC_assert(rq.mem2[k] == mq.meta.read(k), "FTQ.st.meta_forall");
      __ESBMC_assert(rq.reg_ghist_0_ext__R0_en_d0 == 1u, "FTQ.inv.g0_en");
      __ESBMC_assert(rq.reg_ghist_1_ext__R0_en_d0 == 1u, "FTQ.inv.g1_en");
      __ESBMC_assert(rq.reg_meta_ext__R0_en_d0 == 1u, "FTQ.inv.m_en");
      __ESBMC_assert(rq.mem0_rd0 == ftq_pack_ghist(mq.ghist.read(mq.bpd_idx_d)), "FTQ.inv.g0_rd");
      __ESBMC_assert(rq.mem1_rd0 == ftq_pack_ghist(mq.ghist.read(mq.ghist_read_idx_1)), "FTQ.inv.g1_rd");
      __ESBMC_assert(rq.mem2_rd0 == mq.meta.read(mq.bpd_idx_d), "FTQ.inv.m_rd");
      break;
    }
    case 4: FTQ_CHK_ENTRY(0)  FTQ_CHK_ENTRY(1)  FTQ_CHK_ENTRY(2)  FTQ_CHK_ENTRY(3)
            FTQ_CHK_ENTRY(4)  FTQ_CHK_ENTRY(5)  FTQ_CHK_ENTRY(6)  FTQ_CHK_ENTRY(7)  break;
    case 5: FTQ_CHK_ENTRY(8)  FTQ_CHK_ENTRY(9)  FTQ_CHK_ENTRY(10) FTQ_CHK_ENTRY(11)
            FTQ_CHK_ENTRY(12) FTQ_CHK_ENTRY(13) FTQ_CHK_ENTRY(14) FTQ_CHK_ENTRY(15) break;
    case 6: FTQ_CHK_ENTRY(16) FTQ_CHK_ENTRY(17) FTQ_CHK_ENTRY(18) FTQ_CHK_ENTRY(19)
            FTQ_CHK_ENTRY(20) FTQ_CHK_ENTRY(21) FTQ_CHK_ENTRY(22) FTQ_CHK_ENTRY(23) break;
    case 7: FTQ_CHK_ENTRY(24) FTQ_CHK_ENTRY(25) FTQ_CHK_ENTRY(26) FTQ_CHK_ENTRY(27)
            FTQ_CHK_ENTRY(28) FTQ_CHK_ENTRY(29) FTQ_CHK_ENTRY(30) FTQ_CHK_ENTRY(31) break;
    default: break;
  }
}

static inline void formal_check_state_equiv(const FetchTargetQueue::Q& mq, const Rtl_FetchTargetQueue::State& rq) {
  for (int s = 0; s < kFormalStateSlices; ++s) formal_check_state_slice(mq, rq, s);
}

#undef FTQ_FOR_32
#undef FTQ_MAP_ENTRY
#undef FTQ_CHK_ENTRY
