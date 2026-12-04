// 1-Cycle Inductive SEC State Map for BOOM ITLB (full 32-entry sectored + 4 superpage + special).
// Proves unbounded equivalence (for all t >= 0) between ITLB.h and rtl_ITLB.h.

static constexpr uint64_t kITLBEntryObsMask =
    (0xfffffull << 22) | (1ull << 21) | (1ull << 20) | (1ull << 19) |
    (1ull << 18) | (1ull << 16) | (1ull << 15) | (1ull << 13) | (1ull << 7);

static inline uint64_t itlb_pack_entry(const ITLB::Q::EntryData& e) {
  return ((uint64_t)(e.ppn & 0xfffffu) << 22) |
         ((uint64_t)(e.u ? 1u : 0u) << 21) |
         ((uint64_t)(e.g ? 1u : 0u) << 20) |
         ((uint64_t)(e.ae_ptw ? 1u : 0u) << 19) |
         ((uint64_t)(e.ae_final ? 1u : 0u) << 18) |
         ((uint64_t)(e.pf ? 1u : 0u) << 16) |
         ((uint64_t)(e.gf ? 1u : 0u) << 15) |
         ((uint64_t)(e.sx ? 1u : 0u) << 13) |
         ((uint64_t)(e.px ? 1u : 0u) << 7);
}

static inline ITLB::Q::EntryData itlb_nondet_entry() {
  ITLB::Q::EntryData e{};
  e.ppn = nondet_uint() & 0xfffffu;
  e.u = (nondet_uchar() & 1u) != 0;
  e.g = (nondet_uchar() & 1u) != 0;
  e.sx = (nondet_uchar() & 1u) != 0;
  e.px = (nondet_uchar() & 1u) != 0;
  e.ae_ptw = (nondet_uchar() & 1u) != 0;
  e.ae_final = (nondet_uchar() & 1u) != 0;
  e.pf = (nondet_uchar() & 1u) != 0;
  e.gf = (nondet_uchar() & 1u) != 0;
  return e;
}

static inline void formal_nondet_state(ITLB::Q& mq) {
  for (unsigned w = 0; w < 8; ++w) mq.sectored_tags.v[w] = nondet_uint() & 0x7ffffffu;
  for (unsigned i = 0; i < 32; ++i) mq.sectored_entries.v[i] = itlb_nondet_entry();
  for (unsigned w = 0; w < 4; ++w) {
    mq.superpage_entries.v[w].tag_vpn = nondet_uint() & 0x7ffffffu;
    mq.superpage_entries.v[w].level = nondet_uchar() & 3u;
    mq.superpage_entries.v[w].data = itlb_nondet_entry();
  }
  mq.special_entry.tag_vpn = nondet_uint() & 0x7ffffffu;
  mq.special_entry.level = nondet_uchar() & 3u;
  mq.special_entry.data = itlb_nondet_entry();

  mq.sectored_valid = nondet_uint();
  // Exact inductive invariant: sector_valid bit w == OR of 4 sector valid bits
  uint8_t sv = 0;
  for (unsigned w = 0; w < 8; ++w) {
    if ((mq.sectored_valid >> (w * 4)) & 0xfu) sv |= (uint8_t)(1u << w);
  }
  mq.sector_valid = sv;
  mq.superpage_valid = nondet_uchar() & 0xfu;
  mq.special_valid = (nondet_uchar() & 1u) != 0;
  mq.sectored_plru = nondet_uchar() & 0x7fu;
  mq.superpage_plru = nondet_uchar() & 0x7u;

  mq.state = (ITLB::Q::State)(nondet_uchar() & 3u);
  mq.r_refill_tag = nondet_uint() & 0x7ffffffu;
  mq.r_superpage_repl_addr = nondet_uchar() & 3u;
  mq.r_sectored_repl_addr = nondet_uchar() & 7u;
  mq.r_sectored_hit_valid = (nondet_uchar() & 1u) != 0;
  mq.r_need_gpa = (nondet_uchar() & 1u) != 0;
  mq.r_sectored_hit_bits = nondet_uchar() & 7u;
}

#define MAP_SEC_WAY(W) \
  rq.reg_sectored_entries_0_##W##_tag_vpn = mq.sectored_tags.v[W]; \
  rq.reg_sectored_entries_0_##W##_tag_v = 0; \
  rq.reg_sectored_entries_0_##W##_data_0 = itlb_pack_entry(mq.sectored_entries.v[(W)*4 + 0]); \
  rq.reg_sectored_entries_0_##W##_data_1 = itlb_pack_entry(mq.sectored_entries.v[(W)*4 + 1]); \
  rq.reg_sectored_entries_0_##W##_data_2 = itlb_pack_entry(mq.sectored_entries.v[(W)*4 + 2]); \
  rq.reg_sectored_entries_0_##W##_data_3 = itlb_pack_entry(mq.sectored_entries.v[(W)*4 + 3]); \
  rq.reg_sectored_entries_0_##W##_valid_0 = (mq.sectored_valid >> ((W)*4 + 0)) & 1u; \
  rq.reg_sectored_entries_0_##W##_valid_1 = (mq.sectored_valid >> ((W)*4 + 1)) & 1u; \
  rq.reg_sectored_entries_0_##W##_valid_2 = (mq.sectored_valid >> ((W)*4 + 2)) & 1u; \
  rq.reg_sectored_entries_0_##W##_valid_3 = (mq.sectored_valid >> ((W)*4 + 3)) & 1u;

#define MAP_SUP_WAY(W) \
  rq.reg_superpage_entries_##W##_tag_vpn = mq.superpage_entries.v[W].tag_vpn; \
  rq.reg_superpage_entries_##W##_tag_v = 0; \
  rq.reg_superpage_entries_##W##_level = mq.superpage_entries.v[W].level; \
  rq.reg_superpage_entries_##W##_data_0 = itlb_pack_entry(mq.superpage_entries.v[W].data); \
  rq.reg_superpage_entries_##W##_valid_0 = (mq.superpage_valid >> (W)) & 1u;

// Exact bit-order bijections between ITLB.h heap-order PLRU (node 0=root)
// and Chisel PseudoLRU RTL (MSB=root, left-subtree low, right-subtree high).
static inline uint8_t itlb_map_sec_plru(uint8_t m) {
  return (uint8_t)((((m >> 0) & 1u) << 6) |
                   (((m >> 2) & 1u) << 5) |
                   (((m >> 6) & 1u) << 4) |
                   (((m >> 5) & 1u) << 3) |
                   (((m >> 1) & 1u) << 2) |
                   (((m >> 4) & 1u) << 1) |
                   (((m >> 3) & 1u) << 0));
}

static inline uint8_t itlb_map_sup_plru(uint8_t m) {
  return (uint8_t)((((m >> 0) & 1u) << 2) |
                   (((m >> 2) & 1u) << 1) |
                   (((m >> 1) & 1u) << 0));
}

static inline void formal_map_to_rtl(const ITLB::Q& mq, Rtl_ITLB::State& rq) {
  MAP_SEC_WAY(0) MAP_SEC_WAY(1) MAP_SEC_WAY(2) MAP_SEC_WAY(3)
  MAP_SEC_WAY(4) MAP_SEC_WAY(5) MAP_SEC_WAY(6) MAP_SEC_WAY(7)
  MAP_SUP_WAY(0) MAP_SUP_WAY(1) MAP_SUP_WAY(2) MAP_SUP_WAY(3)

  rq.reg_special_entry_tag_vpn = mq.special_entry.tag_vpn;
  rq.reg_special_entry_level = mq.special_entry.level;
  rq.reg_special_entry_data_0 = itlb_pack_entry(mq.special_entry.data);
  rq.reg_special_entry_valid_0 = mq.special_valid ? 1u : 0u;

  rq.reg_state = (uint64_t)mq.state;
  rq.reg_state_vec_0 = itlb_map_sec_plru(mq.sectored_plru);
  rq.reg_state_reg_1 = itlb_map_sup_plru(mq.superpage_plru);
  rq.reg_r_refill_tag = mq.r_refill_tag;
  rq.reg_r_superpage_repl_addr = mq.r_superpage_repl_addr;
  rq.reg_r_sectored_repl_addr = mq.r_sectored_repl_addr;
  rq.reg_r_sectored_hit_valid = mq.r_sectored_hit_valid ? 1u : 0u;
  rq.reg_r_need_gpa = mq.r_need_gpa ? 1u : 0u;
  rq.reg_r_sectored_hit_bits = mq.r_sectored_hit_bits;
}

#define CHK_SEC_WAY(W) \
  __ESBMC_assert(rq.reg_sectored_entries_0_##W##_tag_v == 0, "ITLB.st.sec_tag_v_" #W); \
  __ESBMC_assert(rq.reg_sectored_entries_0_##W##_tag_vpn == mq.sectored_tags.v[W], "ITLB.st.sec_tag_" #W); \
  __ESBMC_assert((rq.reg_sectored_entries_0_##W##_data_0 & kITLBEntryObsMask) == itlb_pack_entry(mq.sectored_entries.v[(W)*4 + 0]), "ITLB.st.sec_d0_" #W); \
  __ESBMC_assert((rq.reg_sectored_entries_0_##W##_data_1 & kITLBEntryObsMask) == itlb_pack_entry(mq.sectored_entries.v[(W)*4 + 1]), "ITLB.st.sec_d1_" #W); \
  __ESBMC_assert((rq.reg_sectored_entries_0_##W##_data_2 & kITLBEntryObsMask) == itlb_pack_entry(mq.sectored_entries.v[(W)*4 + 2]), "ITLB.st.sec_d2_" #W); \
  __ESBMC_assert((rq.reg_sectored_entries_0_##W##_data_3 & kITLBEntryObsMask) == itlb_pack_entry(mq.sectored_entries.v[(W)*4 + 3]), "ITLB.st.sec_d3_" #W); \
  __ESBMC_assert(rq.reg_sectored_entries_0_##W##_valid_0 == ((mq.sectored_valid >> ((W)*4 + 0)) & 1u), "ITLB.st.sec_v0_" #W); \
  __ESBMC_assert(rq.reg_sectored_entries_0_##W##_valid_1 == ((mq.sectored_valid >> ((W)*4 + 1)) & 1u), "ITLB.st.sec_v1_" #W); \
  __ESBMC_assert(rq.reg_sectored_entries_0_##W##_valid_2 == ((mq.sectored_valid >> ((W)*4 + 2)) & 1u), "ITLB.st.sec_v2_" #W); \
  __ESBMC_assert(rq.reg_sectored_entries_0_##W##_valid_3 == ((mq.sectored_valid >> ((W)*4 + 3)) & 1u), "ITLB.st.sec_v3_" #W);

#define CHK_SUP_WAY(W) \
  __ESBMC_assert(rq.reg_superpage_entries_##W##_tag_v == 0, "ITLB.st.sup_tag_v_" #W); \
  __ESBMC_assert(rq.reg_superpage_entries_##W##_tag_vpn == mq.superpage_entries.v[W].tag_vpn, "ITLB.st.sup_tag_" #W); \
  __ESBMC_assert(rq.reg_superpage_entries_##W##_level == mq.superpage_entries.v[W].level, "ITLB.st.sup_lvl_" #W); \
  __ESBMC_assert((rq.reg_superpage_entries_##W##_data_0 & kITLBEntryObsMask) == itlb_pack_entry(mq.superpage_entries.v[W].data), "ITLB.st.sup_d_" #W); \
  __ESBMC_assert(rq.reg_superpage_entries_##W##_valid_0 == ((mq.superpage_valid >> (W)) & 1u), "ITLB.st.sup_v_" #W);

static constexpr int kFormalStateSlices = 22;

static inline void formal_check_state_slice(const ITLB::Q& mq, const Rtl_ITLB::State& rq, int slice) {
  switch (slice) {
    case 0: CHK_SEC_WAY(0) break;
    case 1: CHK_SEC_WAY(1) break;
    case 2: CHK_SEC_WAY(2) break;
    case 3: CHK_SEC_WAY(3) break;
    case 4: CHK_SEC_WAY(4) break;
    case 5: CHK_SEC_WAY(5) break;
    case 6: CHK_SEC_WAY(6) break;
    case 7: CHK_SEC_WAY(7) break;
    case 8: CHK_SUP_WAY(0) break;
    case 9: CHK_SUP_WAY(1) break;
    case 10: CHK_SUP_WAY(2) break;
    case 11: CHK_SUP_WAY(3) break;
    case 12: {
      __ESBMC_assert(rq.reg_special_entry_tag_vpn == mq.special_entry.tag_vpn, "ITLB.st.sp_tag");
      __ESBMC_assert(rq.reg_special_entry_level == mq.special_entry.level, "ITLB.st.sp_lvl");
      __ESBMC_assert((rq.reg_special_entry_data_0 & kITLBEntryObsMask) == itlb_pack_entry(mq.special_entry.data), "ITLB.st.sp_d");
      __ESBMC_assert(rq.reg_special_entry_valid_0 == (mq.special_valid ? 1u : 0u), "ITLB.st.sp_v");
      uint8_t sv = 0;
      for (unsigned w = 0; w < 8; ++w) {
        if ((mq.sectored_valid >> (w * 4)) & 0xfu) sv |= (uint8_t)(1u << w);
      }
      __ESBMC_assert(mq.sector_valid == sv, "ITLB.inv.sector_valid");
      break;
    }
    case 13: __ESBMC_assert(rq.reg_state == (uint64_t)mq.state, "ITLB.st.state"); break;
    case 14: __ESBMC_assert(rq.reg_state_vec_0 == itlb_map_sec_plru(mq.sectored_plru), "ITLB.st.sec_plru"); break;
    case 15: __ESBMC_assert(rq.reg_state_reg_1 == itlb_map_sup_plru(mq.superpage_plru), "ITLB.st.sup_plru"); break;
    case 16: __ESBMC_assert(rq.reg_r_refill_tag == mq.r_refill_tag, "ITLB.st.r_refill_tag"); break;
    case 17: __ESBMC_assert(rq.reg_r_superpage_repl_addr == mq.r_superpage_repl_addr, "ITLB.st.r_sup_repl"); break;
    case 18: __ESBMC_assert(rq.reg_r_sectored_repl_addr == mq.r_sectored_repl_addr, "ITLB.st.r_sec_repl"); break;
    case 19: __ESBMC_assert(rq.reg_r_sectored_hit_valid == (mq.r_sectored_hit_valid ? 1u : 0u), "ITLB.st.r_sec_hv"); break;
    case 20: __ESBMC_assert(rq.reg_r_need_gpa == (mq.r_need_gpa ? 1u : 0u), "ITLB.st.r_need_gpa"); break;
    case 21: __ESBMC_assert(rq.reg_r_sectored_hit_bits == mq.r_sectored_hit_bits, "ITLB.st.r_sec_hb"); break;
    default: break;
  }
}

static inline void formal_check_state_equiv(const ITLB::Q& mq, const Rtl_ITLB::State& rq) {
  for (int s = 0; s < kFormalStateSlices; ++s) formal_check_state_slice(mq, rq, s);
}

#undef MAP_SEC_WAY
#undef MAP_SUP_WAY
#undef CHK_SEC_WAY
#undef CHK_SUP_WAY
