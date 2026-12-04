// 1-Cycle Inductive SEC State Map for BOOM NBDTLB (8 sectored + 4 superpage + special).
// Proves unbounded equivalence (for all t >= 0) between NBDTLB.h and rtl_NBDTLB.h.

// Observable bits in NBDTLB 34-bit EntryData:
// [33:14]=ppn(20b), [13]=u, [12]=g, [11]=ae, [10]=sw, [9]=sx, [8]=sr,
// [7]=pw, [6]=px(unused in DTLB), [5]=pr, [4]=pal(amo), [3]=paa(amo), [2]=eff, [1]=c, [0]=0
static constexpr uint64_t kNBDTLBEntryObsMask =
    (0xfffffull << 14) | (1ull << 13) | (1ull << 12) | (1ull << 11) |
    (1ull << 10) | (1ull << 9) | (1ull << 8) | (1ull << 7) |
    (1ull << 5) | (1ull << 4) | (1ull << 3) | (1ull << 2) | (1ull << 1) | 1ull;

static inline uint64_t nbdtlb_pack_entry(const NBDTLB::Q::EntryData& e) {
  return ((uint64_t)(e.ppn & 0xfffffu) << 14) |
         ((uint64_t)(e.u ? 1u : 0u) << 13) |
         ((uint64_t)(e.g ? 1u : 0u) << 12) |
         ((uint64_t)(e.ae ? 1u : 0u) << 11) |
         ((uint64_t)(e.sw ? 1u : 0u) << 10) |
         ((uint64_t)(e.sx ? 1u : 0u) << 9) |
         ((uint64_t)(e.sr ? 1u : 0u) << 8) |
         ((uint64_t)(e.phys.pw ? 1u : 0u) << 7) |
         ((uint64_t)(e.phys.pr ? 1u : 0u) << 5) |
         ((uint64_t)(e.phys.amo ? 1u : 0u) << 4) |
         ((uint64_t)(e.phys.amo ? 1u : 0u) << 3) |
         ((uint64_t)(e.phys.eff ? 1u : 0u) << 2) |
         ((uint64_t)(e.phys.c ? 1u : 0u) << 1);
}

static inline NBDTLB::Q::EntryData nbdtlb_nondet_entry() {
  NBDTLB::Q::EntryData e{};
  e.ppn = nondet_uint() & 0xfffffu;
  e.u = (nondet_uchar() & 1u) != 0;
  e.g = (nondet_uchar() & 1u) != 0;
  e.ae = (nondet_uchar() & 1u) != 0;
  e.sw = (nondet_uchar() & 1u) != 0;
  e.sx = (nondet_uchar() & 1u) != 0;
  e.sr = (nondet_uchar() & 1u) != 0;
  e.phys.pr = (nondet_uchar() & 1u) != 0;
  e.phys.pw = (nondet_uchar() & 1u) != 0;
  e.phys.amo = (nondet_uchar() & 1u) != 0;
  e.phys.eff = (nondet_uchar() & 1u) != 0;
  e.phys.c = (nondet_uchar() & 1u) != 0;
  return e;
}

static inline void formal_nondet_state(NBDTLB::Q& mq) {
  mq.state = (NBDTLB::Q::State)(nondet_uchar() & 3u);
  mq.r_refill_tag = nondet_uint() & 0x7ffffffu;
  mq.r_superpage_repl_addr = nondet_uchar() & 3u;
  mq.r_sectored_repl_addr = nondet_uchar() & 1u;
  mq.r_sectored_hit_addr = nondet_uchar() & 1u;
  mq.r_sectored_hit = (nondet_uchar() & 1u) != 0;
  mq.sectored_plru = nondet_uchar() & 1u;
  mq.superpage_plru = nondet_uchar() & 7u;
  mq.sector_valid = nondet_uchar();
  mq.superpage_valid = nondet_uchar() & 0xfu;
  mq.special_valid = (nondet_uchar() & 1u) != 0;

  for (unsigned w = 0; w < 2; ++w) mq.sector_tags.v[w] = nondet_uint() & 0x7ffffffu;
  for (unsigned i = 0; i < 8; ++i) mq.sectored_entries.v[i] = nbdtlb_nondet_entry();
  for (unsigned w = 0; w < 4; ++w) {
    mq.superpage_entries.v[w].tag = nondet_uint() & 0x7ffffffu;
    mq.superpage_entries.v[w].level = nondet_uchar() & 3u;
    mq.superpage_entries.v[w].data = nbdtlb_nondet_entry();
  }
  mq.special_entry.tag = nondet_uint() & 0x7ffffffu;
  mq.special_entry.level = nondet_uchar() & 3u;
  mq.special_entry.data = nbdtlb_nondet_entry();
}

#define MAP_NB_SEC(W) \
  rq.reg_sectored_entries_##W##_tag = mq.sector_tags.v[W]; \
  rq.reg_sectored_entries_##W##_data_0 = nbdtlb_pack_entry(mq.sectored_entries.v[(W)*4 + 0]); \
  rq.reg_sectored_entries_##W##_data_1 = nbdtlb_pack_entry(mq.sectored_entries.v[(W)*4 + 1]); \
  rq.reg_sectored_entries_##W##_data_2 = nbdtlb_pack_entry(mq.sectored_entries.v[(W)*4 + 2]); \
  rq.reg_sectored_entries_##W##_data_3 = nbdtlb_pack_entry(mq.sectored_entries.v[(W)*4 + 3]); \
  rq.reg_sectored_entries_##W##_valid_0 = (mq.sector_valid >> ((W)*4 + 0)) & 1u; \
  rq.reg_sectored_entries_##W##_valid_1 = (mq.sector_valid >> ((W)*4 + 1)) & 1u; \
  rq.reg_sectored_entries_##W##_valid_2 = (mq.sector_valid >> ((W)*4 + 2)) & 1u; \
  rq.reg_sectored_entries_##W##_valid_3 = (mq.sector_valid >> ((W)*4 + 3)) & 1u;

#define MAP_NB_SUP(W) \
  rq.reg_superpage_entries_##W##_tag = mq.superpage_entries.v[W].tag; \
  rq.reg_superpage_entries_##W##_level = mq.superpage_entries.v[W].level; \
  rq.reg_superpage_entries_##W##_data_0 = nbdtlb_pack_entry(mq.superpage_entries.v[W].data); \
  rq.reg_superpage_entries_##W##_valid_0 = (mq.superpage_valid >> (W)) & 1u;

static inline void formal_map_to_rtl(const NBDTLB::Q& mq, Rtl_NBDTLB::State& rq) {
  MAP_NB_SEC(0) MAP_NB_SEC(1)
  MAP_NB_SUP(0) MAP_NB_SUP(1) MAP_NB_SUP(2) MAP_NB_SUP(3)

  rq.reg_special_entry_tag = mq.special_entry.tag;
  rq.reg_special_entry_level = mq.special_entry.level;
  rq.reg_special_entry_data_0 = nbdtlb_pack_entry(mq.special_entry.data);
  rq.reg_special_entry_valid_0 = mq.special_valid ? 1u : 0u;

  rq.reg_state = (uint64_t)mq.state;
  rq.reg_state_reg = mq.sectored_plru;
  rq.reg_state_reg_1 = mq.superpage_plru;
  rq.reg_r_refill_tag = mq.r_refill_tag;
  rq.reg_r_superpage_repl_addr = mq.r_superpage_repl_addr;
  rq.reg_r_sectored_repl_addr = mq.r_sectored_repl_addr;
  rq.reg_r_sectored_hit_addr = mq.r_sectored_hit_addr;
  rq.reg_r_sectored_hit = mq.r_sectored_hit ? 1u : 0u;
}

#define CHK_NB_SEC(W) \
  __ESBMC_assert(rq.reg_sectored_entries_##W##_tag == mq.sector_tags.v[W], "NBDTLB.st.sec_tag_" #W); \
  __ESBMC_assert((rq.reg_sectored_entries_##W##_data_0 & kNBDTLBEntryObsMask) == nbdtlb_pack_entry(mq.sectored_entries.v[(W)*4 + 0]), "NBDTLB.st.sec_d0_" #W); \
  __ESBMC_assert((rq.reg_sectored_entries_##W##_data_1 & kNBDTLBEntryObsMask) == nbdtlb_pack_entry(mq.sectored_entries.v[(W)*4 + 1]), "NBDTLB.st.sec_d1_" #W); \
  __ESBMC_assert((rq.reg_sectored_entries_##W##_data_2 & kNBDTLBEntryObsMask) == nbdtlb_pack_entry(mq.sectored_entries.v[(W)*4 + 2]), "NBDTLB.st.sec_d2_" #W); \
  __ESBMC_assert((rq.reg_sectored_entries_##W##_data_3 & kNBDTLBEntryObsMask) == nbdtlb_pack_entry(mq.sectored_entries.v[(W)*4 + 3]), "NBDTLB.st.sec_d3_" #W); \
  __ESBMC_assert(rq.reg_sectored_entries_##W##_valid_0 == ((mq.sector_valid >> ((W)*4 + 0)) & 1u), "NBDTLB.st.sec_v0_" #W); \
  __ESBMC_assert(rq.reg_sectored_entries_##W##_valid_1 == ((mq.sector_valid >> ((W)*4 + 1)) & 1u), "NBDTLB.st.sec_v1_" #W); \
  __ESBMC_assert(rq.reg_sectored_entries_##W##_valid_2 == ((mq.sector_valid >> ((W)*4 + 2)) & 1u), "NBDTLB.st.sec_v2_" #W); \
  __ESBMC_assert(rq.reg_sectored_entries_##W##_valid_3 == ((mq.sector_valid >> ((W)*4 + 3)) & 1u), "NBDTLB.st.sec_v3_" #W);

#define CHK_NB_SUP(W) \
  __ESBMC_assert(rq.reg_superpage_entries_##W##_tag == mq.superpage_entries.v[W].tag, "NBDTLB.st.sup_tag_" #W); \
  __ESBMC_assert(rq.reg_superpage_entries_##W##_level == mq.superpage_entries.v[W].level, "NBDTLB.st.sup_lvl_" #W); \
  __ESBMC_assert((rq.reg_superpage_entries_##W##_data_0 & kNBDTLBEntryObsMask) == nbdtlb_pack_entry(mq.superpage_entries.v[W].data), "NBDTLB.st.sup_d_" #W); \
  __ESBMC_assert(rq.reg_superpage_entries_##W##_valid_0 == ((mq.superpage_valid >> (W)) & 1u), "NBDTLB.st.sup_v_" #W);

static constexpr int kFormalStateSlices = 8;

static inline void formal_check_state_slice(const NBDTLB::Q& mq, const Rtl_NBDTLB::State& rq, int slice) {
  switch (slice) {
    case 0: CHK_NB_SEC(0) break;
    case 1: CHK_NB_SEC(1) break;
    case 2: CHK_NB_SUP(0) break;
    case 3: CHK_NB_SUP(1) break;
    case 4: CHK_NB_SUP(2) break;
    case 5: CHK_NB_SUP(3) break;
    case 6:
      __ESBMC_assert(rq.reg_special_entry_tag == mq.special_entry.tag, "NBDTLB.st.sp_tag");
      __ESBMC_assert(rq.reg_special_entry_level == mq.special_entry.level, "NBDTLB.st.sp_lvl");
      __ESBMC_assert((rq.reg_special_entry_data_0 & kNBDTLBEntryObsMask) == nbdtlb_pack_entry(mq.special_entry.data), "NBDTLB.st.sp_d");
      __ESBMC_assert(rq.reg_special_entry_valid_0 == (mq.special_valid ? 1u : 0u), "NBDTLB.st.sp_v");
      break;
    case 7:
      __ESBMC_assert(rq.reg_state == (uint64_t)mq.state, "NBDTLB.st.state");
      __ESBMC_assert(rq.reg_state_reg == mq.sectored_plru, "NBDTLB.st.sec_plru");
      __ESBMC_assert(rq.reg_state_reg_1 == mq.superpage_plru, "NBDTLB.st.sup_plru");
      __ESBMC_assert(rq.reg_r_refill_tag == mq.r_refill_tag, "NBDTLB.st.r_refill_tag");
      __ESBMC_assert(rq.reg_r_superpage_repl_addr == mq.r_superpage_repl_addr, "NBDTLB.st.r_sup_repl");
      __ESBMC_assert(rq.reg_r_sectored_repl_addr == mq.r_sectored_repl_addr, "NBDTLB.st.r_sec_repl");
      __ESBMC_assert(rq.reg_r_sectored_hit_addr == mq.r_sectored_hit_addr, "NBDTLB.st.r_sec_ha");
      __ESBMC_assert(rq.reg_r_sectored_hit == (mq.r_sectored_hit ? 1u : 0u), "NBDTLB.st.r_sec_h");
      break;
    default: break;
  }
}

static inline void formal_check_state_equiv(const NBDTLB::Q& mq, const Rtl_NBDTLB::State& rq) {
  for (int s = 0; s < kFormalStateSlices; ++s) formal_check_state_slice(mq, rq, s);
}

#undef MAP_NB_SEC
#undef MAP_NB_SUP
#undef CHK_NB_SEC
#undef CHK_NB_SUP
