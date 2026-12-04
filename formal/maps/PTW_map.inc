// 1-Cycle Inductive SEC State Map for BOOM PTW (full exact 512-entry L2 TLB SRAM + 8-entry PTE cache).
// Proves unbounded equivalence (for all t >= 0) between PTW.h and rtl_PTW.h (exact, no depth cap).

static inline uint8_t ptw_map_plru(uint8_t m) {
  return (uint8_t)((((m >> 0) & 1u) << 6) |
                   (((m >> 2) & 1u) << 5) |
                   (((m >> 6) & 1u) << 4) |
                   (((m >> 5) & 1u) << 3) |
                   (((m >> 1) & 1u) << 2) |
                   (((m >> 4) & 1u) << 1) |
                   (((m >> 3) & 1u) << 0));
}

static inline void formal_nondet_state(PTW::Q& mq) {
  mq.state = (PTW::Q::State)(nondet_uchar() & 7u);
  mq.invalidated = (nondet_uchar() & 1u) != 0;
  mq.l2_refill = (nondet_uchar() & 1u) != 0;
  unsigned cnt = nondet_uchar() & 3u;
  if (cnt > 2u) cnt = 2u;
  mq.count = cnt;
  mq.r_req_dest = nondet_uchar() & 1u;
  mq.resp_valid = nondet_uchar() & 3u;
  mq.resp_ae_ptw = (nondet_uchar() & 1u) != 0;
  mq.resp_ae_final = (nondet_uchar() & 1u) != 0;
  mq.resp_pf = (nondet_uchar() & 1u) != 0;
  mq.resp_hr = (nondet_uchar() & 1u) != 0;
  mq.resp_hw = (nondet_uchar() & 1u) != 0;
  mq.resp_hx = (nondet_uchar() & 1u) != 0;
  mq.r_req_addr = nondet_uint() & 0x7ffffffu;
  mq.r_req_need_gpa = (nondet_uchar() & 1u) != 0;
  mq.r_pte.ppn = nondet_ullong() & 0xfffffffffffull;
  mq.r_pte.flags = nondet_uchar();
  mq.mem_resp_valid = (nondet_uchar() & 1u) != 0;
  mq.mem_resp_data = nondet_ullong();

  mq.pte_cache_valid = nondet_uchar();
  mq.pte_cache_plru = nondet_uchar() & 0x7fu;
  for (unsigned w = 0; w < 8; ++w) {
    mq.pte_cache.v[w].tag = nondet_uint();
    mq.pte_cache.v[w].ppn = nondet_uint() & 0xfffffu;
  }

  for (unsigned w = 0; w < 8; ++w) {
    mq.l2_valid.w[w] = nondet_ullong();
    mq.l2_global.w[w] = nondet_ullong();
  }
  for (unsigned b = 0; b < 8; ++b) {
    unsigned base = b * 64;
    mq.l2_tlb_ram.v[base + 0] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 1] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 2] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 3] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 4] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 5] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 6] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 7] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 8] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 9] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 10] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 11] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 12] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 13] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 14] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 15] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 16] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 17] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 18] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 19] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 20] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 21] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 22] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 23] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 24] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 25] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 26] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 27] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 28] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 29] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 30] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 31] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 32] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 33] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 34] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 35] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 36] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 37] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 38] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 39] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 40] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 41] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 42] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 43] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 44] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 45] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 46] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 47] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 48] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 49] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 50] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 51] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 52] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 53] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 54] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 55] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 56] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 57] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 58] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 59] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 60] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 61] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 62] = nondet_ullong() & 0x1fffffffffffull;
    mq.l2_tlb_ram.v[base + 63] = nondet_ullong() & 0x1fffffffffffull;
  }
  mq.s1_valid = (nondet_uchar() & 1u) != 0;
  mq.s2_valid = (nondet_uchar() & 1u) != 0;
  mq.s2_valid_vec = (nondet_uchar() & 1u) != 0;
  mq.s2_g_vec = (nondet_uchar() & 1u) != 0;
  mq.s2_rdata = nondet_ullong() & 0x1fffffffffffull;
}

static inline void formal_map_to_rtl(const PTW::Q& mq, Rtl_PTW::State& rq) {
  rq.reg_state = (uint64_t)mq.state;
  rq.reg_invalidated = mq.invalidated ? 1u : 0u;
  rq.reg_l2_refill = mq.l2_refill ? 1u : 0u;
  rq.reg_count = mq.count;
  rq.reg_r_req_dest = mq.r_req_dest;
  rq.reg_resp_valid_0 = (mq.resp_valid >> 0) & 1u;
  rq.reg_resp_valid_1 = (mq.resp_valid >> 1) & 1u;
  rq.reg_resp_ae_ptw = mq.resp_ae_ptw ? 1u : 0u;
  rq.reg_resp_ae_final = mq.resp_ae_final ? 1u : 0u;
  rq.reg_resp_pf = mq.resp_pf ? 1u : 0u;
  rq.reg_resp_gf = 0;
  rq.reg_stage2 = 0;
  rq.reg_resp_hr = mq.resp_hr ? 1u : 0u;
  rq.reg_resp_hw = mq.resp_hw ? 1u : 0u;
  rq.reg_resp_hx = mq.resp_hx ? 1u : 0u;
  rq.reg_r_req_addr = mq.r_req_addr;
  rq.reg_r_req_need_gpa = mq.r_req_need_gpa ? 1u : 0u;

  rq.reg_r_pte_ppn = mq.r_pte.ppn;
  rq.reg_r_pte_v = (mq.r_pte.flags >> 0) & 1u;
  rq.reg_r_pte_r = (mq.r_pte.flags >> 1) & 1u;
  rq.reg_r_pte_w = (mq.r_pte.flags >> 2) & 1u;
  rq.reg_r_pte_x = (mq.r_pte.flags >> 3) & 1u;
  rq.reg_r_pte_u = (mq.r_pte.flags >> 4) & 1u;
  rq.reg_r_pte_g = (mq.r_pte.flags >> 5) & 1u;
  rq.reg_r_pte_a = (mq.r_pte.flags >> 6) & 1u;
  rq.reg_r_pte_d = (mq.r_pte.flags >> 7) & 1u;

  rq.reg_mem_resp_valid = mq.mem_resp_valid ? 1u : 0u;
  rq.reg_mem_resp_data = mq.mem_resp_data;

  rq.reg_valid = mq.pte_cache_valid;
  rq.reg_state_reg = ptw_map_plru(mq.pte_cache_plru);
  rq.reg_tags_0 = mq.pte_cache.v[0].tag; rq.reg_data_0 = mq.pte_cache.v[0].ppn;
  rq.reg_tags_1 = mq.pte_cache.v[1].tag; rq.reg_data_1 = mq.pte_cache.v[1].ppn;
  rq.reg_tags_2 = mq.pte_cache.v[2].tag; rq.reg_data_2 = mq.pte_cache.v[2].ppn;
  rq.reg_tags_3 = mq.pte_cache.v[3].tag; rq.reg_data_3 = mq.pte_cache.v[3].ppn;
  rq.reg_tags_4 = mq.pte_cache.v[4].tag; rq.reg_data_4 = mq.pte_cache.v[4].ppn;
  rq.reg_tags_5 = mq.pte_cache.v[5].tag; rq.reg_data_5 = mq.pte_cache.v[5].ppn;
  rq.reg_tags_6 = mq.pte_cache.v[6].tag; rq.reg_data_6 = mq.pte_cache.v[6].ppn;
  rq.reg_tags_7 = mq.pte_cache.v[7].tag; rq.reg_data_7 = mq.pte_cache.v[7].ppn;

  for (unsigned w = 0; w < 8; ++w) {
    rq.reg_valid_2_0.w[w] = mq.l2_valid.w[w];
    rq.reg_g_0.w[w] = mq.l2_global.w[w];
  }
  for (unsigned b = 0; b < 8; ++b) {
    unsigned base = b * 64;
    rq.mem0[base + 0] = mq.l2_tlb_ram.v[base + 0];
    rq.mem0[base + 1] = mq.l2_tlb_ram.v[base + 1];
    rq.mem0[base + 2] = mq.l2_tlb_ram.v[base + 2];
    rq.mem0[base + 3] = mq.l2_tlb_ram.v[base + 3];
    rq.mem0[base + 4] = mq.l2_tlb_ram.v[base + 4];
    rq.mem0[base + 5] = mq.l2_tlb_ram.v[base + 5];
    rq.mem0[base + 6] = mq.l2_tlb_ram.v[base + 6];
    rq.mem0[base + 7] = mq.l2_tlb_ram.v[base + 7];
    rq.mem0[base + 8] = mq.l2_tlb_ram.v[base + 8];
    rq.mem0[base + 9] = mq.l2_tlb_ram.v[base + 9];
    rq.mem0[base + 10] = mq.l2_tlb_ram.v[base + 10];
    rq.mem0[base + 11] = mq.l2_tlb_ram.v[base + 11];
    rq.mem0[base + 12] = mq.l2_tlb_ram.v[base + 12];
    rq.mem0[base + 13] = mq.l2_tlb_ram.v[base + 13];
    rq.mem0[base + 14] = mq.l2_tlb_ram.v[base + 14];
    rq.mem0[base + 15] = mq.l2_tlb_ram.v[base + 15];
    rq.mem0[base + 16] = mq.l2_tlb_ram.v[base + 16];
    rq.mem0[base + 17] = mq.l2_tlb_ram.v[base + 17];
    rq.mem0[base + 18] = mq.l2_tlb_ram.v[base + 18];
    rq.mem0[base + 19] = mq.l2_tlb_ram.v[base + 19];
    rq.mem0[base + 20] = mq.l2_tlb_ram.v[base + 20];
    rq.mem0[base + 21] = mq.l2_tlb_ram.v[base + 21];
    rq.mem0[base + 22] = mq.l2_tlb_ram.v[base + 22];
    rq.mem0[base + 23] = mq.l2_tlb_ram.v[base + 23];
    rq.mem0[base + 24] = mq.l2_tlb_ram.v[base + 24];
    rq.mem0[base + 25] = mq.l2_tlb_ram.v[base + 25];
    rq.mem0[base + 26] = mq.l2_tlb_ram.v[base + 26];
    rq.mem0[base + 27] = mq.l2_tlb_ram.v[base + 27];
    rq.mem0[base + 28] = mq.l2_tlb_ram.v[base + 28];
    rq.mem0[base + 29] = mq.l2_tlb_ram.v[base + 29];
    rq.mem0[base + 30] = mq.l2_tlb_ram.v[base + 30];
    rq.mem0[base + 31] = mq.l2_tlb_ram.v[base + 31];
    rq.mem0[base + 32] = mq.l2_tlb_ram.v[base + 32];
    rq.mem0[base + 33] = mq.l2_tlb_ram.v[base + 33];
    rq.mem0[base + 34] = mq.l2_tlb_ram.v[base + 34];
    rq.mem0[base + 35] = mq.l2_tlb_ram.v[base + 35];
    rq.mem0[base + 36] = mq.l2_tlb_ram.v[base + 36];
    rq.mem0[base + 37] = mq.l2_tlb_ram.v[base + 37];
    rq.mem0[base + 38] = mq.l2_tlb_ram.v[base + 38];
    rq.mem0[base + 39] = mq.l2_tlb_ram.v[base + 39];
    rq.mem0[base + 40] = mq.l2_tlb_ram.v[base + 40];
    rq.mem0[base + 41] = mq.l2_tlb_ram.v[base + 41];
    rq.mem0[base + 42] = mq.l2_tlb_ram.v[base + 42];
    rq.mem0[base + 43] = mq.l2_tlb_ram.v[base + 43];
    rq.mem0[base + 44] = mq.l2_tlb_ram.v[base + 44];
    rq.mem0[base + 45] = mq.l2_tlb_ram.v[base + 45];
    rq.mem0[base + 46] = mq.l2_tlb_ram.v[base + 46];
    rq.mem0[base + 47] = mq.l2_tlb_ram.v[base + 47];
    rq.mem0[base + 48] = mq.l2_tlb_ram.v[base + 48];
    rq.mem0[base + 49] = mq.l2_tlb_ram.v[base + 49];
    rq.mem0[base + 50] = mq.l2_tlb_ram.v[base + 50];
    rq.mem0[base + 51] = mq.l2_tlb_ram.v[base + 51];
    rq.mem0[base + 52] = mq.l2_tlb_ram.v[base + 52];
    rq.mem0[base + 53] = mq.l2_tlb_ram.v[base + 53];
    rq.mem0[base + 54] = mq.l2_tlb_ram.v[base + 54];
    rq.mem0[base + 55] = mq.l2_tlb_ram.v[base + 55];
    rq.mem0[base + 56] = mq.l2_tlb_ram.v[base + 56];
    rq.mem0[base + 57] = mq.l2_tlb_ram.v[base + 57];
    rq.mem0[base + 58] = mq.l2_tlb_ram.v[base + 58];
    rq.mem0[base + 59] = mq.l2_tlb_ram.v[base + 59];
    rq.mem0[base + 60] = mq.l2_tlb_ram.v[base + 60];
    rq.mem0[base + 61] = mq.l2_tlb_ram.v[base + 61];
    rq.mem0[base + 62] = mq.l2_tlb_ram.v[base + 62];
    rq.mem0[base + 63] = mq.l2_tlb_ram.v[base + 63];
  }

  rq.reg_s1_valid = mq.s1_valid ? 1u : 0u;
  rq.reg_s2_valid = mq.s2_valid ? 1u : 0u;
  rq.reg_s2_valid_vec = mq.s2_valid_vec ? 1u : 0u;
  rq.reg_s2_g_vec_0 = mq.s2_g_vec ? 1u : 0u;
  rq.reg_r_2 = mq.s2_rdata;
  // Exact 1-cycle synchronous SRAM read invariant: when s1_valid=1, SRAM latched mem0[r_req_addr & 0x1ff]
  if (mq.s1_valid) {
    rq.reg_l2_tlb_ram_ext__RW0_ren_d0 = 1u;
    rq.reg_l2_tlb_ram_ext__RW0_rmode_d0 = 0u;
    rq.mem0_rd0 = mq.l2_tlb_ram.v[mq.r_req_addr & 0x1ffu];
  } else {
    rq.reg_l2_tlb_ram_ext__RW0_ren_d0 = nondet_uchar() & 1u;
    rq.reg_l2_tlb_ram_ext__RW0_rmode_d0 = nondet_uchar() & 1u;
    rq.mem0_rd0 = nondet_ullong() & 0x1fffffffffffull;
  }
}

static constexpr int kFormalStateSlices = 8;

static inline void formal_check_state_slice(const PTW::Q& mq, const Rtl_PTW::State& rq, int slice) {
  switch (slice) {
    case 0: // FSM + req + resp control
      __ESBMC_assert(rq.reg_state == (uint64_t)mq.state, "PTW.st.state");
      __ESBMC_assert(rq.reg_invalidated == (mq.invalidated ? 1u : 0u), "PTW.st.invalidated");
      __ESBMC_assert(rq.reg_l2_refill == (mq.l2_refill ? 1u : 0u), "PTW.st.l2_refill");
      __ESBMC_assert(rq.reg_count == mq.count && mq.count <= 2u, "PTW.st.count");
      __ESBMC_assert(rq.reg_r_req_dest == mq.r_req_dest && mq.r_req_dest <= 1u, "PTW.st.r_req_dest");
      __ESBMC_assert(rq.reg_resp_valid_0 == ((mq.resp_valid >> 0) & 1u), "PTW.st.resp_v0");
      __ESBMC_assert(rq.reg_resp_valid_1 == ((mq.resp_valid >> 1) & 1u), "PTW.st.resp_v1");
      __ESBMC_assert(rq.reg_resp_ae_ptw == (mq.resp_ae_ptw ? 1u : 0u), "PTW.st.resp_ae_ptw");
      __ESBMC_assert(rq.reg_resp_ae_final == (mq.resp_ae_final ? 1u : 0u), "PTW.st.resp_ae_final");
      __ESBMC_assert(rq.reg_resp_pf == (mq.resp_pf ? 1u : 0u), "PTW.st.resp_pf");
      __ESBMC_assert(rq.reg_resp_gf == 0, "PTW.inv.resp_gf");
      __ESBMC_assert(rq.reg_stage2 == 0, "PTW.inv.stage2");
      __ESBMC_assert(rq.reg_resp_hr == (mq.resp_hr ? 1u : 0u), "PTW.st.resp_hr");
      __ESBMC_assert(rq.reg_resp_hw == (mq.resp_hw ? 1u : 0u), "PTW.st.resp_hw");
      __ESBMC_assert(rq.reg_resp_hx == (mq.resp_hx ? 1u : 0u), "PTW.st.resp_hx");
      __ESBMC_assert(rq.reg_r_req_addr == mq.r_req_addr, "PTW.st.r_req_addr");
      __ESBMC_assert(rq.reg_r_req_need_gpa == (mq.r_req_need_gpa ? 1u : 0u), "PTW.st.r_req_need_gpa");
      break;
    case 1: // r_pte + mem_resp
      __ESBMC_assert(rq.reg_r_pte_ppn == mq.r_pte.ppn, "PTW.st.pte_ppn");
      __ESBMC_assert(rq.reg_r_pte_v == ((mq.r_pte.flags >> 0) & 1u), "PTW.st.pte_v");
      __ESBMC_assert(rq.reg_r_pte_r == ((mq.r_pte.flags >> 1) & 1u), "PTW.st.pte_r");
      __ESBMC_assert(rq.reg_r_pte_w == ((mq.r_pte.flags >> 2) & 1u), "PTW.st.pte_w");
      __ESBMC_assert(rq.reg_r_pte_x == ((mq.r_pte.flags >> 3) & 1u), "PTW.st.pte_x");
      __ESBMC_assert(rq.reg_r_pte_u == ((mq.r_pte.flags >> 4) & 1u), "PTW.st.pte_u");
      __ESBMC_assert(rq.reg_r_pte_g == ((mq.r_pte.flags >> 5) & 1u), "PTW.st.pte_g");
      __ESBMC_assert(rq.reg_r_pte_a == ((mq.r_pte.flags >> 6) & 1u), "PTW.st.pte_a");
      __ESBMC_assert(rq.reg_r_pte_d == ((mq.r_pte.flags >> 7) & 1u), "PTW.st.pte_d");
      __ESBMC_assert(rq.reg_mem_resp_valid == (mq.mem_resp_valid ? 1u : 0u), "PTW.st.mem_resp_v");
      __ESBMC_assert(rq.reg_mem_resp_data == mq.mem_resp_data, "PTW.st.mem_resp_d");
      break;
    case 2: // PTE cache (8 ways + PLRU)
      __ESBMC_assert(rq.reg_valid == mq.pte_cache_valid, "PTW.st.pc_valid");
      __ESBMC_assert(rq.reg_state_reg == ptw_map_plru(mq.pte_cache_plru), "PTW.st.pc_plru");
      __ESBMC_assert(rq.reg_tags_0 == mq.pte_cache.v[0].tag && rq.reg_data_0 == mq.pte_cache.v[0].ppn, "PTW.st.pc0");
      __ESBMC_assert(rq.reg_tags_1 == mq.pte_cache.v[1].tag && rq.reg_data_1 == mq.pte_cache.v[1].ppn, "PTW.st.pc1");
      __ESBMC_assert(rq.reg_tags_2 == mq.pte_cache.v[2].tag && rq.reg_data_2 == mq.pte_cache.v[2].ppn, "PTW.st.pc2");
      __ESBMC_assert(rq.reg_tags_3 == mq.pte_cache.v[3].tag && rq.reg_data_3 == mq.pte_cache.v[3].ppn, "PTW.st.pc3");
      __ESBMC_assert(rq.reg_tags_4 == mq.pte_cache.v[4].tag && rq.reg_data_4 == mq.pte_cache.v[4].ppn, "PTW.st.pc4");
      __ESBMC_assert(rq.reg_tags_5 == mq.pte_cache.v[5].tag && rq.reg_data_5 == mq.pte_cache.v[5].ppn, "PTW.st.pc5");
      __ESBMC_assert(rq.reg_tags_6 == mq.pte_cache.v[6].tag && rq.reg_data_6 == mq.pte_cache.v[6].ppn, "PTW.st.pc6");
      __ESBMC_assert(rq.reg_tags_7 == mq.pte_cache.v[7].tag && rq.reg_data_7 == mq.pte_cache.v[7].ppn, "PTW.st.pc7");
      break;
    case 3: // L2 pipeline regs + SRAM read latch invariant
      __ESBMC_assert(rq.reg_s1_valid == (mq.s1_valid ? 1u : 0u), "PTW.st.s1_valid");
      __ESBMC_assert(rq.reg_s2_valid == (mq.s2_valid ? 1u : 0u), "PTW.st.s2_valid");
      __ESBMC_assert(rq.reg_s2_valid_vec == (mq.s2_valid_vec ? 1u : 0u), "PTW.st.s2_valid_vec");
      __ESBMC_assert(rq.reg_s2_g_vec_0 == (mq.s2_g_vec ? 1u : 0u), "PTW.st.s2_g_vec");
      __ESBMC_assert(rq.reg_r_2 == mq.s2_rdata, "PTW.st.s2_rdata");
      if (mq.s1_valid) {
        __ESBMC_assert(rq.reg_l2_tlb_ram_ext__RW0_ren_d0 == 1u, "PTW.inv.sram_ren");
        __ESBMC_assert(rq.reg_l2_tlb_ram_ext__RW0_rmode_d0 == 0u, "PTW.inv.sram_rmode");
        __ESBMC_assert(rq.mem0_rd0 == mq.l2_tlb_ram.v[mq.r_req_addr & 0x1ffu], "PTW.inv.sram_rd0");
      }
      break;
    case 4: // L2 valid + global 512b bitmaps
      for (unsigned w = 0; w < 8; ++w) {
        __ESBMC_assert(rq.reg_valid_2_0.w[w] == mq.l2_valid.w[w], "PTW.st.l2_valid");
        __ESBMC_assert(rq.reg_g_0.w[w] == mq.l2_global.w[w], "PTW.st.l2_global");
      }
      break;
    case 5: { // Written L2 SRAM slot data bits [43:0] (k == r_req_addr & 0x1ff)
      unsigned k = mq.r_req_addr & 0x1ffu;
      __ESBMC_assert((rq.mem0[k] & 0xfffffffffffull) == (mq.l2_tlb_ram.v[k] & 0xfffffffffffull), "PTW.st.l2_ram_wr_data");
      break;
    }
    case 6: { // Written L2 SRAM slot parity bit [44] (k == r_req_addr & 0x1ff)
      unsigned k = mq.r_req_addr & 0x1ffu;
      __ESBMC_assert(((rq.mem0[k] >> 44) & 1ull) == ((mq.l2_tlb_ram.v[k] >> 44) & 1ull), "PTW.st.l2_ram_wr_parity");
      break;
    }
    case 7: { // Universal symbolic check over all 511 untouched L2 SRAM entries (k != write_idx)
      unsigned k = nondet_uint() & 0x1ffu;
      __ESBMC_assume(k != (mq.r_req_addr & 0x1ffu));
      __ESBMC_assert(rq.mem0[k] == mq.l2_tlb_ram.v[k], "PTW.st.l2_ram_untouched");
      break;
    }
    default: break;
  }
}

static inline void formal_check_state_equiv(const PTW::Q& mq, const Rtl_PTW::State& rq) {
  for (int s = 0; s < kFormalStateSlices; ++s) formal_check_state_slice(mq, rq, s);
}
