// 1-Cycle Inductive SEC State Map for BOOM CSRFile (128 RTL state registers).
// Proves unbounded equivalence (for all t >= 0) between CSRFile.h and rtl_CSRFile.h.

static inline void formal_nondet_state(CSRFile::Q& mq) {
  // mstatus: only architectural writable bits in kMStatusMask, with MPP != H (2)
  uint64_t ms = nondet_ullong() & CSRFile::kMStatusMask;
  if (((ms >> 11) & 3ull) == 2ull) ms &= ~(3ull << 11);
  mq.reg_mstatus = ms;

  // dcsr: only kDcsrMask | kDcsrCause, with dcsr.prv != H (2)
  uint64_t dc = nondet_ullong() & (CSRFile::kDcsrMask | CSRFile::kDcsrCause);
  if ((dc & 3ull) == 2ull) dc &= ~3ull;
  mq.reg_dcsr = dc;

  unsigned prv = nondet_uchar() & 3u;
  if (prv == 2u) prv = 0u;
  mq.reg_prv = prv;

  mq.reg_debug = (nondet_uchar() & 1u) != 0;
  mq.reg_singleStepped = (nondet_uchar() & 1u) != 0;
  mq.reg_wfi = (nondet_uchar() & 1u) != 0;
  mq.reg_cease = (nondet_uchar() & 1u) != 0;

  mq.reg_dpc = (nondet_ullong() & 0xffffffffffull) & ~1ull;
  mq.reg_dscratch0 = nondet_ullong();

  for (unsigned i = 0; i < 8; ++i) {
    mq.reg_pmp.v[i].addr = nondet_uint() & 0x3fffffffu;
    uint8_t cfg = nondet_uchar() & 0x9fu;
    if (!(cfg & 1u)) cfg &= (uint8_t)~2u;
    mq.reg_pmp.v[i].cfg = cfg;
  }

  mq.reg_mie = nondet_uint() & CSRFile::kSupportedInterrupts;
  mq.reg_mip = nondet_uint() & CSRFile::kDelegableInterrupts;
  mq.reg_mideleg = nondet_uint() & CSRFile::kDelegableInterrupts;
  mq.reg_medeleg = nondet_uint() & CSRFile::kDelegableExceptions;

  mq.reg_mepc = (nondet_ullong() & 0xffffffffffull) & ~1ull;
  mq.reg_mcause = nondet_ullong() & (CSRFile::kInterruptMSB | 63ull);
  mq.reg_mtval = nondet_ullong() & 0xffffffffffull;
  mq.reg_mscratch = nondet_ullong();
  mq.reg_mtvec = nondet_ullong() & 0xffffffffull;

  mq.reg_sepc = (nondet_ullong() & 0xffffffffffull) & ~1ull;
  mq.reg_scause = nondet_ullong() & (CSRFile::kInterruptMSB | 63ull);
  mq.reg_stval = nondet_ullong() & 0xffffffffffull;
  mq.reg_sscratch = nondet_ullong();
  mq.reg_stvec = nondet_ullong() & 0x7fffffffffull;

  mq.reg_menvcfg = (nondet_uchar() & 1u) != 0;
  mq.reg_senvcfg = (nondet_uchar() & 1u) != 0;
  mq.reg_mcounteren = nondet_uint() & CSRFile::kCounterMask;
  mq.reg_scounteren = nondet_uint() & CSRFile::kCounterMask;
  mq.reg_satp_mode = (nondet_uchar() & 1u) ? 8u : 0u;
  mq.reg_satp_ppn = nondet_uint() & 0xfffffu;

  mq.reg_fflags = nondet_uchar() & 31u;
  mq.reg_frm = nondet_uchar() & 7u;
  mq.reg_mcountinhibit = nondet_uint() & (CSRFile::kCounterMask & ~2u);

  mq.reg_instret = nondet_ullong();
  mq.reg_cycle = nondet_ullong();
  for (unsigned i = 0; i < 6; ++i) {
    mq.reg_hpmevent.v[i] = nondet_ullong() & 0x3f03ull;
    mq.reg_hpmcounter.v[i] = nondet_ullong() & 0xffffffffffull;
  }
  mq.reg_custom_0 = (nondet_uchar() & 1u) ? 8ull : 0ull;
}

#define MAP_PMP(I) \
  rq.reg_reg_pmp_##I##_addr = mq.reg_pmp.v[I].addr; \
  rq.reg_reg_pmp_##I##_cfg_l = (mq.reg_pmp.v[I].cfg >> 7) & 1u; \
  rq.reg_reg_pmp_##I##_cfg_a = (mq.reg_pmp.v[I].cfg >> 3) & 3u; \
  rq.reg_reg_pmp_##I##_cfg_x = (mq.reg_pmp.v[I].cfg >> 2) & 1u; \
  rq.reg_reg_pmp_##I##_cfg_w = (mq.reg_pmp.v[I].cfg >> 1) & 1u; \
  rq.reg_reg_pmp_##I##_cfg_r = (mq.reg_pmp.v[I].cfg >> 0) & 1u;

static inline void formal_map_to_rtl(const CSRFile::Q& mq, Rtl_CSRFile::State& rq) {
  rq.reg_io_status_cease_r = mq.reg_cease ? 1u : 0u;
  rq.reg_reg_wfi = mq.reg_wfi ? 1u : 0u;
  rq.reg_reg_debug = mq.reg_debug ? 1u : 0u;
  rq.reg_reg_singleStepped = mq.reg_singleStepped ? 1u : 0u;

  rq.reg_reg_mstatus_prv = mq.reg_prv;
  rq.reg_reg_mstatus_sie = (mq.reg_mstatus >> 1) & 1u;
  rq.reg_reg_mstatus_mie = (mq.reg_mstatus >> 3) & 1u;
  rq.reg_reg_mstatus_spie = (mq.reg_mstatus >> 5) & 1u;
  rq.reg_reg_mstatus_mpie = (mq.reg_mstatus >> 7) & 1u;
  rq.reg_reg_mstatus_spp = (mq.reg_mstatus >> 8) & 1u;
  rq.reg_reg_mstatus_mpp = (mq.reg_mstatus >> 11) & 3u;
  rq.reg_reg_mstatus_fs = (mq.reg_mstatus >> 13) & 3u;
  rq.reg_reg_mstatus_mprv = (mq.reg_mstatus >> 17) & 1u;
  rq.reg_reg_mstatus_sum = (mq.reg_mstatus >> 18) & 1u;
  rq.reg_reg_mstatus_mxr = (mq.reg_mstatus >> 19) & 1u;
  rq.reg_reg_mstatus_tvm = (mq.reg_mstatus >> 20) & 1u;
  rq.reg_reg_mstatus_tw = (mq.reg_mstatus >> 21) & 1u;
  rq.reg_reg_mstatus_tsr = (mq.reg_mstatus >> 22) & 1u;
  rq.reg_reg_mstatus_v = 0;
  rq.reg_reg_mstatus_mpv = 0;
  rq.reg_reg_mstatus_gva = 0;

  rq.reg_reg_dcsr_prv = mq.reg_dcsr & 3u;
  rq.reg_reg_dcsr_step = (mq.reg_dcsr >> 2) & 1u;
  rq.reg_reg_dcsr_v = 0;
  rq.reg_reg_dcsr_cause = (mq.reg_dcsr >> 6) & 7u;
  rq.reg_reg_dcsr_ebreaku = (mq.reg_dcsr >> 12) & 1u;
  rq.reg_reg_dcsr_ebreaks = (mq.reg_dcsr >> 13) & 1u;
  rq.reg_reg_dcsr_ebreakm = (mq.reg_dcsr >> 15) & 1u;

  rq.reg_reg_dpc = mq.reg_dpc;
  rq.reg_reg_dscratch0 = mq.reg_dscratch0;

  rq.reg_reg_mepc = mq.reg_mepc;
  rq.reg_reg_mcause = mq.reg_mcause;
  rq.reg_reg_mtval = mq.reg_mtval;
  rq.reg_reg_mscratch = mq.reg_mscratch;
  rq.reg_reg_mtvec = mq.reg_mtvec;

  rq.reg_reg_sepc = mq.reg_sepc;
  rq.reg_reg_scause = mq.reg_scause;
  rq.reg_reg_stval = mq.reg_stval;
  rq.reg_reg_sscratch = mq.reg_sscratch;
  rq.reg_reg_stvec = mq.reg_stvec;

  // Unobservable non-H-mode shadow regs (never read when reg_mstatus_v == 0)
  rq.reg_reg_vsepc = 0;
  rq.reg_reg_vsstatus_spp = 0;

  rq.reg_reg_mie = mq.reg_mie;
  rq.reg_reg_mip_ssip = (mq.reg_mip >> 1) & 1u;
  rq.reg_reg_mip_stip = (mq.reg_mip >> 5) & 1u;
  rq.reg_reg_mip_seip = (mq.reg_mip >> 9) & 1u;
  rq.reg_reg_mideleg = mq.reg_mideleg;
  rq.reg_reg_medeleg = mq.reg_medeleg;

  rq.reg_reg_menvcfg_fiom = mq.reg_menvcfg ? 1u : 0u;
  rq.reg_reg_senvcfg_fiom = mq.reg_senvcfg ? 1u : 0u;
  rq.reg_reg_mcounteren = mq.reg_mcounteren;
  rq.reg_reg_scounteren = mq.reg_scounteren;
  rq.reg_reg_satp_mode = mq.reg_satp_mode;
  rq.reg_reg_satp_ppn = mq.reg_satp_ppn;

  rq.reg_reg_fflags = mq.reg_fflags;
  rq.reg_reg_frm = mq.reg_frm;
  rq.reg_reg_mcountinhibit = mq.reg_mcountinhibit;
  rq.reg_reg_custom_0 = mq.reg_custom_0;

  rq.reg_small_0 = mq.reg_instret & 0x3full;
  rq.reg_large_0 = (mq.reg_instret >> 6) & 0x3ffffffffffffffull;
  rq.reg_small_1 = mq.reg_cycle & 0x3full;
  rq.reg_large_1 = (mq.reg_cycle >> 6) & 0x3ffffffffffffffull;

  rq.reg_reg_hpmevent_0 = mq.reg_hpmevent.v[0];
  rq.reg_reg_hpmevent_1 = mq.reg_hpmevent.v[1];
  rq.reg_reg_hpmevent_2 = mq.reg_hpmevent.v[2];
  rq.reg_reg_hpmevent_3 = mq.reg_hpmevent.v[3];
  rq.reg_reg_hpmevent_4 = mq.reg_hpmevent.v[4];
  rq.reg_reg_hpmevent_5 = mq.reg_hpmevent.v[5];

  rq.reg_small_2 = mq.reg_hpmcounter.v[0] & 0x3full;
  rq.reg_large_2 = (mq.reg_hpmcounter.v[0] >> 6) & 0x3ffffffffull;
  rq.reg_small_3 = mq.reg_hpmcounter.v[1] & 0x3full;
  rq.reg_large_3 = (mq.reg_hpmcounter.v[1] >> 6) & 0x3ffffffffull;
  rq.reg_small_4 = mq.reg_hpmcounter.v[2] & 0x3full;
  rq.reg_large_4 = (mq.reg_hpmcounter.v[2] >> 6) & 0x3ffffffffull;
  rq.reg_small_5 = mq.reg_hpmcounter.v[3] & 0x3full;
  rq.reg_large_5 = (mq.reg_hpmcounter.v[3] >> 6) & 0x3ffffffffull;
  rq.reg_small_6 = mq.reg_hpmcounter.v[4] & 0x3full;
  rq.reg_large_6 = (mq.reg_hpmcounter.v[4] >> 6) & 0x3ffffffffull;
  rq.reg_small_7 = mq.reg_hpmcounter.v[5] & 0x3full;
  rq.reg_large_7 = (mq.reg_hpmcounter.v[5] >> 6) & 0x3ffffffffull;

  MAP_PMP(0) MAP_PMP(1) MAP_PMP(2) MAP_PMP(3)
  MAP_PMP(4) MAP_PMP(5) MAP_PMP(6) MAP_PMP(7)
}

#define CHK_PMP(I) \
  __ESBMC_assert(rq.reg_reg_pmp_##I##_addr == mq.reg_pmp.v[I].addr, "CSR.st.pmp_addr_" #I); \
  __ESBMC_assert(rq.reg_reg_pmp_##I##_cfg_l == ((mq.reg_pmp.v[I].cfg >> 7) & 1u), "CSR.st.pmp_l_" #I); \
  __ESBMC_assert(rq.reg_reg_pmp_##I##_cfg_a == ((mq.reg_pmp.v[I].cfg >> 3) & 3u), "CSR.st.pmp_a_" #I); \
  __ESBMC_assert(rq.reg_reg_pmp_##I##_cfg_x == ((mq.reg_pmp.v[I].cfg >> 2) & 1u), "CSR.st.pmp_x_" #I); \
  __ESBMC_assert(rq.reg_reg_pmp_##I##_cfg_w == ((mq.reg_pmp.v[I].cfg >> 1) & 1u), "CSR.st.pmp_w_" #I); \
  __ESBMC_assert(rq.reg_reg_pmp_##I##_cfg_r == ((mq.reg_pmp.v[I].cfg >> 0) & 1u), "CSR.st.pmp_r_" #I); \
  __ESBMC_assert((mq.reg_pmp.v[I].cfg & ~0x9fu) == 0, "CSR.inv.pmp_cfg_" #I); \
  __ESBMC_assert((mq.reg_pmp.v[I].cfg & 1u) || !(mq.reg_pmp.v[I].cfg & 2u), "CSR.inv.pmp_rw_" #I);

static constexpr int kFormalStateSlices = 14;

static inline void formal_check_state_slice(const CSRFile::Q& mq, const Rtl_CSRFile::State& rq, int slice) {
  switch (slice) {
    case 0: // status + prv + debug + wfi/cease
      __ESBMC_assert((mq.reg_mstatus & ~CSRFile::kMStatusMask) == 0, "CSR.inv.mstatus");
      __ESBMC_assert(((mq.reg_mstatus >> 11) & 3ull) != 2ull, "CSR.inv.mpp");
      __ESBMC_assert(mq.reg_prv != 2u && mq.reg_prv <= 3u, "CSR.inv.prv");
      __ESBMC_assert(rq.reg_io_status_cease_r == (mq.reg_cease ? 1u : 0u), "CSR.st.cease");
      __ESBMC_assert(rq.reg_reg_wfi == (mq.reg_wfi ? 1u : 0u), "CSR.st.wfi");
      __ESBMC_assert(rq.reg_reg_debug == (mq.reg_debug ? 1u : 0u), "CSR.st.debug");
      __ESBMC_assert(rq.reg_reg_singleStepped == (mq.reg_singleStepped ? 1u : 0u), "CSR.st.singleStepped");
      __ESBMC_assert(rq.reg_reg_mstatus_prv == mq.reg_prv, "CSR.st.prv");
      __ESBMC_assert(rq.reg_reg_mstatus_sie == ((mq.reg_mstatus >> 1) & 1u), "CSR.st.sie");
      __ESBMC_assert(rq.reg_reg_mstatus_mie == ((mq.reg_mstatus >> 3) & 1u), "CSR.st.mie");
      __ESBMC_assert(rq.reg_reg_mstatus_spie == ((mq.reg_mstatus >> 5) & 1u), "CSR.st.spie");
      __ESBMC_assert(rq.reg_reg_mstatus_mpie == ((mq.reg_mstatus >> 7) & 1u), "CSR.st.mpie");
      __ESBMC_assert(rq.reg_reg_mstatus_spp == ((mq.reg_mstatus >> 8) & 1u), "CSR.st.spp");
      __ESBMC_assert(rq.reg_reg_mstatus_mpp == ((mq.reg_mstatus >> 11) & 3u), "CSR.st.mpp");
      __ESBMC_assert(rq.reg_reg_mstatus_fs == ((mq.reg_mstatus >> 13) & 3u), "CSR.st.fs");
      __ESBMC_assert(rq.reg_reg_mstatus_mprv == ((mq.reg_mstatus >> 17) & 1u), "CSR.st.mprv");
      __ESBMC_assert(rq.reg_reg_mstatus_sum == ((mq.reg_mstatus >> 18) & 1u), "CSR.st.sum");
      __ESBMC_assert(rq.reg_reg_mstatus_mxr == ((mq.reg_mstatus >> 19) & 1u), "CSR.st.mxr");
      __ESBMC_assert(rq.reg_reg_mstatus_tvm == ((mq.reg_mstatus >> 20) & 1u), "CSR.st.tvm");
      __ESBMC_assert(rq.reg_reg_mstatus_tw == ((mq.reg_mstatus >> 21) & 1u), "CSR.st.tw");
      __ESBMC_assert(rq.reg_reg_mstatus_tsr == ((mq.reg_mstatus >> 22) & 1u), "CSR.st.tsr");
      __ESBMC_assert(rq.reg_reg_mstatus_v == 0, "CSR.inv.v");
      __ESBMC_assert(rq.reg_reg_mstatus_mpv == 0, "CSR.inv.mpv");
      __ESBMC_assert(rq.reg_reg_mstatus_gva == 0, "CSR.inv.gva");
      break;
    case 1: // dcsr + dpc + dscratch
      __ESBMC_assert((mq.reg_dcsr & ~(CSRFile::kDcsrMask | CSRFile::kDcsrCause)) == 0, "CSR.inv.dcsr");
      __ESBMC_assert((mq.reg_dcsr & 3ull) != 2ull, "CSR.inv.dcsr_prv");
      __ESBMC_assert(rq.reg_reg_dcsr_prv == (mq.reg_dcsr & 3u), "CSR.st.dcsr_prv");
      __ESBMC_assert(rq.reg_reg_dcsr_step == ((mq.reg_dcsr >> 2) & 1u), "CSR.st.dcsr_step");
      __ESBMC_assert(rq.reg_reg_dcsr_v == 0, "CSR.inv.dcsr_v");
      __ESBMC_assert(rq.reg_reg_dcsr_cause == ((mq.reg_dcsr >> 6) & 7u), "CSR.st.dcsr_cause");
      __ESBMC_assert(rq.reg_reg_dcsr_ebreaku == ((mq.reg_dcsr >> 12) & 1u), "CSR.st.dcsr_ebreaku");
      __ESBMC_assert(rq.reg_reg_dcsr_ebreaks == ((mq.reg_dcsr >> 13) & 1u), "CSR.st.dcsr_ebreaks");
      __ESBMC_assert(rq.reg_reg_dcsr_ebreakm == ((mq.reg_dcsr >> 15) & 1u), "CSR.st.dcsr_ebreakm");
      __ESBMC_assert(rq.reg_reg_dpc == mq.reg_dpc && (mq.reg_dpc & 1ull) == 0, "CSR.st.dpc");
      __ESBMC_assert(rq.reg_reg_dscratch0 == mq.reg_dscratch0, "CSR.st.dscratch0");
      break;
    case 2: // M-mode trap regs
      __ESBMC_assert(rq.reg_reg_mepc == mq.reg_mepc && (mq.reg_mepc & 1ull) == 0, "CSR.st.mepc");
      __ESBMC_assert(rq.reg_reg_mcause == mq.reg_mcause, "CSR.st.mcause");
      __ESBMC_assert(rq.reg_reg_mtval == mq.reg_mtval, "CSR.st.mtval");
      __ESBMC_assert(rq.reg_reg_mscratch == mq.reg_mscratch, "CSR.st.mscratch");
      __ESBMC_assert(rq.reg_reg_mtvec == mq.reg_mtvec, "CSR.st.mtvec");
      break;
    case 3: // S-mode trap regs
      __ESBMC_assert(rq.reg_reg_sepc == mq.reg_sepc && (mq.reg_sepc & 1ull) == 0, "CSR.st.sepc");
      __ESBMC_assert(rq.reg_reg_scause == mq.reg_scause, "CSR.st.scause");
      __ESBMC_assert(rq.reg_reg_stval == mq.reg_stval, "CSR.st.stval");
      __ESBMC_assert(rq.reg_reg_sscratch == mq.reg_sscratch, "CSR.st.sscratch");
      __ESBMC_assert(rq.reg_reg_stvec == mq.reg_stvec, "CSR.st.stvec");
      break;
    case 4: // irq, deleg, envcfg, counteren, satp, fcsr, custom
      __ESBMC_assert(rq.reg_reg_mie == mq.reg_mie && (mq.reg_mie & ~CSRFile::kSupportedInterrupts) == 0, "CSR.st.mie");
      __ESBMC_assert((mq.reg_mip & ~CSRFile::kDelegableInterrupts) == 0, "CSR.inv.mip");
      __ESBMC_assert(rq.reg_reg_mip_ssip == ((mq.reg_mip >> 1) & 1u), "CSR.st.mip_ssip");
      __ESBMC_assert(rq.reg_reg_mip_stip == ((mq.reg_mip >> 5) & 1u), "CSR.st.mip_stip");
      __ESBMC_assert(rq.reg_reg_mip_seip == ((mq.reg_mip >> 9) & 1u), "CSR.st.mip_seip");
      __ESBMC_assert((rq.reg_reg_mideleg & CSRFile::kDelegableInterrupts) == mq.reg_mideleg && (mq.reg_mideleg & ~CSRFile::kDelegableInterrupts) == 0, "CSR.st.mideleg");
      __ESBMC_assert((rq.reg_reg_medeleg & CSRFile::kDelegableExceptions) == mq.reg_medeleg && (mq.reg_medeleg & ~CSRFile::kDelegableExceptions) == 0, "CSR.st.medeleg");
      __ESBMC_assert(rq.reg_reg_menvcfg_fiom == (mq.reg_menvcfg ? 1u : 0u), "CSR.st.menvcfg");
      __ESBMC_assert(rq.reg_reg_senvcfg_fiom == (mq.reg_senvcfg ? 1u : 0u), "CSR.st.senvcfg");
      __ESBMC_assert((rq.reg_reg_mcounteren & CSRFile::kCounterMask) == mq.reg_mcounteren && (mq.reg_mcounteren & ~CSRFile::kCounterMask) == 0, "CSR.st.mcounteren");
      __ESBMC_assert((rq.reg_reg_scounteren & CSRFile::kCounterMask) == mq.reg_scounteren && (mq.reg_scounteren & ~CSRFile::kCounterMask) == 0, "CSR.st.scounteren");
      __ESBMC_assert(rq.reg_reg_satp_mode == mq.reg_satp_mode && (mq.reg_satp_mode == 0 || mq.reg_satp_mode == 8), "CSR.st.satp_mode");
      __ESBMC_assert(rq.reg_reg_satp_ppn == mq.reg_satp_ppn && (mq.reg_satp_ppn & ~0xfffffu) == 0, "CSR.st.satp_ppn");
      __ESBMC_assert(rq.reg_reg_fflags == mq.reg_fflags && mq.reg_fflags <= 31u, "CSR.st.fflags");
      __ESBMC_assert(rq.reg_reg_frm == mq.reg_frm && mq.reg_frm <= 7u, "CSR.st.frm");
      __ESBMC_assert(rq.reg_reg_mcountinhibit == mq.reg_mcountinhibit && (mq.reg_mcountinhibit & ~(CSRFile::kCounterMask & ~2u)) == 0, "CSR.st.mcountinhibit");
      __ESBMC_assert(rq.reg_reg_custom_0 == mq.reg_custom_0 && (mq.reg_custom_0 & ~8ull) == 0, "CSR.st.custom_0");
      break;
    case 5: // instret + cycle + hpmevent
      __ESBMC_assert(((rq.reg_large_0 << 6) | rq.reg_small_0) == mq.reg_instret, "CSR.st.instret");
      __ESBMC_assert(((rq.reg_large_1 << 6) | rq.reg_small_1) == mq.reg_cycle, "CSR.st.cycle");
      __ESBMC_assert(rq.reg_reg_hpmevent_0 == mq.reg_hpmevent.v[0] && (mq.reg_hpmevent.v[0] & ~0x3f03ull) == 0, "CSR.st.hpmev0");
      __ESBMC_assert(rq.reg_reg_hpmevent_1 == mq.reg_hpmevent.v[1] && (mq.reg_hpmevent.v[1] & ~0x3f03ull) == 0, "CSR.st.hpmev1");
      __ESBMC_assert(rq.reg_reg_hpmevent_2 == mq.reg_hpmevent.v[2] && (mq.reg_hpmevent.v[2] & ~0x3f03ull) == 0, "CSR.st.hpmev2");
      __ESBMC_assert(rq.reg_reg_hpmevent_3 == mq.reg_hpmevent.v[3] && (mq.reg_hpmevent.v[3] & ~0x3f03ull) == 0, "CSR.st.hpmev3");
      __ESBMC_assert(rq.reg_reg_hpmevent_4 == mq.reg_hpmevent.v[4] && (mq.reg_hpmevent.v[4] & ~0x3f03ull) == 0, "CSR.st.hpmev4");
      __ESBMC_assert(rq.reg_reg_hpmevent_5 == mq.reg_hpmevent.v[5] && (mq.reg_hpmevent.v[5] & ~0x3f03ull) == 0, "CSR.st.hpmev5");
      break;
    case 6: // hpmcounter 0..5
      __ESBMC_assert(((rq.reg_large_2 << 6) | rq.reg_small_2) == mq.reg_hpmcounter.v[0], "CSR.st.hpm0");
      __ESBMC_assert(((rq.reg_large_3 << 6) | rq.reg_small_3) == mq.reg_hpmcounter.v[1], "CSR.st.hpm1");
      __ESBMC_assert(((rq.reg_large_4 << 6) | rq.reg_small_4) == mq.reg_hpmcounter.v[2], "CSR.st.hpm2");
      __ESBMC_assert(((rq.reg_large_5 << 6) | rq.reg_small_5) == mq.reg_hpmcounter.v[3], "CSR.st.hpm3");
      __ESBMC_assert(((rq.reg_large_6 << 6) | rq.reg_small_6) == mq.reg_hpmcounter.v[4], "CSR.st.hpm4");
      __ESBMC_assert(((rq.reg_large_7 << 6) | rq.reg_small_7) == mq.reg_hpmcounter.v[5], "CSR.st.hpm5");
      break;
    case 7:  CHK_PMP(0) break;
    case 8:  CHK_PMP(1) break;
    case 9:  CHK_PMP(2) break;
    case 10: CHK_PMP(3) break;
    case 11: CHK_PMP(4) break;
    case 12: CHK_PMP(5) break;
    case 13: CHK_PMP(6) CHK_PMP(7) break;
    default: break;
  }
}

static inline void formal_check_state_equiv(const CSRFile::Q& mq, const Rtl_CSRFile::State& rq) {
  for (int s = 0; s < kFormalStateSlices; ++s) formal_check_state_slice(mq, rq, s);
}

#undef MAP_PMP
#undef CHK_PMP
