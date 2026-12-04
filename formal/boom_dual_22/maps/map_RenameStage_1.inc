// 1-Cycle Inductive SEC State Map for BOOM RenameStage_1 (FP Rename, 468 RTL regs).
// Proves unbounded equivalence (for all t >= 0) between RenameStage_1.h and rtl_RenameStage_1.h.

static inline void formal_nondet_state(RenameStage_1::Q& mq) {
  for (unsigned lane = 0; lane < 2; ++lane) {
    auto& u = mq.r_uop.v[lane];
    u.ldst = nondet_uchar() & 0x3fu;
    u.lrs1 = nondet_uchar() & 0x3fu;
    u.lrs2 = nondet_uchar() & 0x3fu;
    u.lrs3 = nondet_uchar() & 0x3fu;
    u.br_tag = nondet_uchar() & 0xfu;
    u.ldst_val = (nondet_uchar() & 1u) != 0;
    u.fp_dst = (nondet_uchar() & 1u) != 0;
    u.fp_rs1 = (nondet_uchar() & 1u) != 0;
    u.fp_rs2 = (nondet_uchar() & 1u) != 0;
    u.frs3_en = (nondet_uchar() & 1u) != 0;
    u.allocate_brtag = (nondet_uchar() & 1u) != 0;
    u.prs1 = nondet_uchar() & 0x3fu;
    u.prs2 = nondet_uchar() & 0x3fu;
    u.prs3 = nondet_uchar() & 0x3fu;
    u.stale_pdst = nondet_uchar() & 0x3fu;
  }
  for (unsigned l = 0; l < 32; ++l) mq.map_table.set(l, nondet_uchar() & 0x3fu);
  for (unsigned b = 0; b < 12; ++b) {
    RenameStage_1::Q::MapRow sn{}; for (unsigned l = 0; l < 32; ++l) sn.pdst[l] = nondet_uchar() & 0x3fu; mq.br_snapshots.set(b, sn);
    mq.br_alloc_lists.set(b, nondet_ullong());
  }
  mq.r_sel.v[0] = nondet_uchar() & 0x3fu;
  mq.r_sel.v[1] = nondet_uchar() & 0x3fu;
  mq.r_valid = nondet_uchar() & 3u;
  mq.free_list = nondet_ullong() & ~1ull;
  mq.busy_table = nondet_ullong();
}

#define RS1_FOR_32(M, B) \
  M(B,0)  M(B,1)  M(B,2)  M(B,3)  M(B,4)  M(B,5)  M(B,6)  M(B,7)  \
  M(B,8)  M(B,9)  M(B,10) M(B,11) M(B,12) M(B,13) M(B,14) M(B,15) \
  M(B,16) M(B,17) M(B,18) M(B,19) M(B,20) M(B,21) M(B,22) M(B,23) \
  M(B,24) M(B,25) M(B,26) M(B,27) M(B,28) M(B,29) M(B,30) M(B,31)

#define RS1_MAP_MT(UNUSED, L) rq.reg_maptable_map_table_##L = mq.map_table.get_c<L>();
#define RS1_MAP_SNAP(B, L)    rq.reg_maptable_br_snapshots_##B##_##L = mq.br_snapshots.get_c<B>().pdst[L];

#define RS1_MAP_UOP(LANE, SFX) \
  rq.reg_r_uop##SFX##ldst = mq.r_uop.v[LANE].ldst; \
  rq.reg_r_uop##SFX##lrs1 = mq.r_uop.v[LANE].lrs1; \
  rq.reg_r_uop##SFX##lrs2 = mq.r_uop.v[LANE].lrs2; \
  rq.reg_r_uop##SFX##lrs3 = mq.r_uop.v[LANE].lrs3; \
  rq.reg_r_uop##SFX##br_tag = mq.r_uop.v[LANE].br_tag; \
  rq.reg_r_uop##SFX##ldst_val = mq.r_uop.v[LANE].ldst_val ? 1u : 0u; \
  rq.reg_r_uop##SFX##dst_rtype = mq.r_uop.v[LANE].fp_dst ? 1u : 0u; \
  rq.reg_r_uop##SFX##lrs1_rtype = mq.r_uop.v[LANE].fp_rs1 ? 1u : 0u; \
  rq.reg_r_uop##SFX##lrs2_rtype = mq.r_uop.v[LANE].fp_rs2 ? 1u : 0u; \
  rq.reg_r_uop##SFX##frs3_en = mq.r_uop.v[LANE].frs3_en ? 1u : 0u; \
  rq.reg_r_uop##SFX##is_br = mq.r_uop.v[LANE].allocate_brtag ? 1u : 0u; \
  rq.reg_r_uop##SFX##is_sfb = 0u; \
  rq.reg_r_uop##SFX##is_jalr = 0u; \
  rq.reg_r_uop##SFX##prs1 = mq.r_uop.v[LANE].prs1; \
  rq.reg_r_uop##SFX##prs2 = mq.r_uop.v[LANE].prs2; \
  rq.reg_r_uop##SFX##prs3 = mq.r_uop.v[LANE].prs3; \
  rq.reg_r_uop##SFX##stale_pdst = mq.r_uop.v[LANE].stale_pdst;

static inline void formal_map_to_rtl(const RenameStage_1::Q& mq, Rtl_RenameStage_1::State& rq) {
  RS1_MAP_UOP(0, _)
  RS1_MAP_UOP(1, _1_)
  RS1_FOR_32(RS1_MAP_MT, 0)
  RS1_FOR_32(RS1_MAP_SNAP, 0)  RS1_FOR_32(RS1_MAP_SNAP, 1)  RS1_FOR_32(RS1_MAP_SNAP, 2)
  RS1_FOR_32(RS1_MAP_SNAP, 3)  RS1_FOR_32(RS1_MAP_SNAP, 4)  RS1_FOR_32(RS1_MAP_SNAP, 5)
  RS1_FOR_32(RS1_MAP_SNAP, 6)  RS1_FOR_32(RS1_MAP_SNAP, 7)  RS1_FOR_32(RS1_MAP_SNAP, 8)
  RS1_FOR_32(RS1_MAP_SNAP, 9)  RS1_FOR_32(RS1_MAP_SNAP, 10) RS1_FOR_32(RS1_MAP_SNAP, 11)

  rq.reg_freelist_br_alloc_lists_0  = mq.br_alloc_lists.get_c<0>();
  rq.reg_freelist_br_alloc_lists_1  = mq.br_alloc_lists.get_c<1>();
  rq.reg_freelist_br_alloc_lists_2  = mq.br_alloc_lists.get_c<2>();
  rq.reg_freelist_br_alloc_lists_3  = mq.br_alloc_lists.get_c<3>();
  rq.reg_freelist_br_alloc_lists_4  = mq.br_alloc_lists.get_c<4>();
  rq.reg_freelist_br_alloc_lists_5  = mq.br_alloc_lists.get_c<5>();
  rq.reg_freelist_br_alloc_lists_6  = mq.br_alloc_lists.get_c<6>();
  rq.reg_freelist_br_alloc_lists_7  = mq.br_alloc_lists.get_c<7>();
  rq.reg_freelist_br_alloc_lists_8  = mq.br_alloc_lists.get_c<8>();
  rq.reg_freelist_br_alloc_lists_9  = mq.br_alloc_lists.get_c<9>();
  rq.reg_freelist_br_alloc_lists_10 = mq.br_alloc_lists.get_c<10>();
  rq.reg_freelist_br_alloc_lists_11 = mq.br_alloc_lists.get_c<11>();

  rq.reg_freelist_r_sel = mq.r_sel.v[0];
  rq.reg_freelist_r_sel_1 = mq.r_sel.v[1];
  rq.reg_freelist_r_valid = (mq.r_valid >> 0) & 1u;
  rq.reg_freelist_r_valid_1 = (mq.r_valid >> 1) & 1u;
  rq.reg_freelist_free_list = mq.free_list;
  rq.reg_busytable_busy_table = mq.busy_table;
}

#define RS1_CHK_MT(UNUSED, L) \
  __ESBMC_assert(rq.reg_maptable_map_table_##L == mq.map_table.get_c<L>(), "RS1.st.mt_" #L);
#define RS1_CHK_SNAP(B, L) \
  __ESBMC_assert(rq.reg_maptable_br_snapshots_##B##_##L == mq.br_snapshots.get_c<B>().pdst[L], "RS1.st.sn_" #B "_" #L);

#define RS1_CHK_UOP(LANE, SFX) \
  __ESBMC_assert(rq.reg_r_uop##SFX##ldst == mq.r_uop.v[LANE].ldst, "RS1.st.u" #LANE "_ldst"); \
  __ESBMC_assert(rq.reg_r_uop##SFX##lrs1 == mq.r_uop.v[LANE].lrs1, "RS1.st.u" #LANE "_lrs1"); \
  __ESBMC_assert(rq.reg_r_uop##SFX##lrs2 == mq.r_uop.v[LANE].lrs2, "RS1.st.u" #LANE "_lrs2"); \
  __ESBMC_assert(rq.reg_r_uop##SFX##lrs3 == mq.r_uop.v[LANE].lrs3, "RS1.st.u" #LANE "_lrs3"); \
  __ESBMC_assert(rq.reg_r_uop##SFX##br_tag == mq.r_uop.v[LANE].br_tag, "RS1.st.u" #LANE "_br_tag"); \
  __ESBMC_assert(rq.reg_r_uop##SFX##ldst_val == (mq.r_uop.v[LANE].ldst_val ? 1u : 0u), "RS1.st.u" #LANE "_ldst_val"); \
  __ESBMC_assert((rq.reg_r_uop##SFX##dst_rtype == 1u) == mq.r_uop.v[LANE].fp_dst, "RS1.st.u" #LANE "_fp_dst"); \
  __ESBMC_assert((rq.reg_r_uop##SFX##lrs1_rtype == 1u) == mq.r_uop.v[LANE].fp_rs1, "RS1.st.u" #LANE "_fp_rs1"); \
  __ESBMC_assert((rq.reg_r_uop##SFX##lrs2_rtype == 1u) == mq.r_uop.v[LANE].fp_rs2, "RS1.st.u" #LANE "_fp_rs2"); \
  __ESBMC_assert(rq.reg_r_uop##SFX##frs3_en == (mq.r_uop.v[LANE].frs3_en ? 1u : 0u), "RS1.st.u" #LANE "_frs3_en"); \
  __ESBMC_assert((((rq.reg_r_uop##SFX##is_br != 0) && (rq.reg_r_uop##SFX##is_sfb == 0)) || (rq.reg_r_uop##SFX##is_jalr != 0)) == mq.r_uop.v[LANE].allocate_brtag, "RS1.st.u" #LANE "_alloc_br"); \
  __ESBMC_assert(rq.reg_r_uop##SFX##prs1 == mq.r_uop.v[LANE].prs1, "RS1.st.u" #LANE "_prs1"); \
  __ESBMC_assert(rq.reg_r_uop##SFX##prs2 == mq.r_uop.v[LANE].prs2, "RS1.st.u" #LANE "_prs2"); \
  __ESBMC_assert(rq.reg_r_uop##SFX##prs3 == mq.r_uop.v[LANE].prs3, "RS1.st.u" #LANE "_prs3"); \
  __ESBMC_assert(rq.reg_r_uop##SFX##stale_pdst == mq.r_uop.v[LANE].stale_pdst, "RS1.st.u" #LANE "_stale_pdst");

static constexpr int kFormalStateSlices = 15;

static inline void formal_check_state_slice(const RenameStage_1::Q& mq, const Rtl_RenameStage_1::State& rq, int slice) {
  switch (slice) {
    case 0:
      RS1_CHK_UOP(0, _)
      RS1_CHK_UOP(1, _1_)
      __ESBMC_assert(rq.reg_freelist_r_sel == mq.r_sel.v[0], "RS1.st.r_sel0");
      __ESBMC_assert(rq.reg_freelist_r_sel_1 == mq.r_sel.v[1], "RS1.st.r_sel1");
      __ESBMC_assert(rq.reg_freelist_r_valid == ((mq.r_valid >> 0) & 1u), "RS1.st.r_val0");
      __ESBMC_assert(rq.reg_freelist_r_valid_1 == ((mq.r_valid >> 1) & 1u), "RS1.st.r_val1");
      __ESBMC_assert(rq.reg_freelist_free_list == mq.free_list && (mq.free_list & 1ull) == 0, "RS1.st.free_list");
      __ESBMC_assert(rq.reg_busytable_busy_table == mq.busy_table, "RS1.st.busy_table");
      break;
    case 1:
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_0  == mq.br_alloc_lists.get_c<0>(),  "RS1.st.bal0");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_1  == mq.br_alloc_lists.get_c<1>(),  "RS1.st.bal1");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_2  == mq.br_alloc_lists.get_c<2>(),  "RS1.st.bal2");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_3  == mq.br_alloc_lists.get_c<3>(),  "RS1.st.bal3");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_4  == mq.br_alloc_lists.get_c<4>(),  "RS1.st.bal4");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_5  == mq.br_alloc_lists.get_c<5>(),  "RS1.st.bal5");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_6  == mq.br_alloc_lists.get_c<6>(),  "RS1.st.bal6");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_7  == mq.br_alloc_lists.get_c<7>(),  "RS1.st.bal7");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_8  == mq.br_alloc_lists.get_c<8>(),  "RS1.st.bal8");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_9  == mq.br_alloc_lists.get_c<9>(),  "RS1.st.bal9");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_10 == mq.br_alloc_lists.get_c<10>(), "RS1.st.bal10");
      __ESBMC_assert(rq.reg_freelist_br_alloc_lists_11 == mq.br_alloc_lists.get_c<11>(), "RS1.st.bal11");
      break;
    case 2:  RS1_FOR_32(RS1_CHK_MT, 0) break;
    case 3:  RS1_FOR_32(RS1_CHK_SNAP, 0) break;
    case 4:  RS1_FOR_32(RS1_CHK_SNAP, 1) break;
    case 5:  RS1_FOR_32(RS1_CHK_SNAP, 2) break;
    case 6:  RS1_FOR_32(RS1_CHK_SNAP, 3) break;
    case 7:  RS1_FOR_32(RS1_CHK_SNAP, 4) break;
    case 8:  RS1_FOR_32(RS1_CHK_SNAP, 5) break;
    case 9:  RS1_FOR_32(RS1_CHK_SNAP, 6) break;
    case 10: RS1_FOR_32(RS1_CHK_SNAP, 7) break;
    case 11: RS1_FOR_32(RS1_CHK_SNAP, 8) break;
    case 12: RS1_FOR_32(RS1_CHK_SNAP, 9) break;
    case 13: RS1_FOR_32(RS1_CHK_SNAP, 10) break;
    case 14: RS1_FOR_32(RS1_CHK_SNAP, 11) break;
    default: break;
  }
}

static inline void formal_check_state_equiv(const RenameStage_1::Q& mq, const Rtl_RenameStage_1::State& rq) {
  for (int s = 0; s < kFormalStateSlices; ++s) formal_check_state_slice(mq, rq, s);
}

#undef RS1_FOR_32
#undef RS1_MAP_MT
#undef RS1_MAP_SNAP
#undef RS1_MAP_UOP
#undef RS1_CHK_MT
#undef RS1_CHK_SNAP
#undef RS1_CHK_UOP
