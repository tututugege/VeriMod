// CSRFile model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module CSRFile, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/CSRFile_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/CSRFile_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/CSRFile_io.h"
struct CSRFile {
  using In = CSRFile_In; using Out = CSRFile_Out; using Care = CSRFile_Care; using Out_S = CSRFile_Out_S;
  using In_0 = CSRFile_In_0; using Out_0 = CSRFile_Out_0;
  using In_1 = CSRFile_In_1; using Out_1 = CSRFile_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
    struct PmpReg {
      uint32_t addr{};
      uint8_t cfg_l{};
      uint8_t cfg_a{};
      uint8_t cfg_x{};
      uint8_t cfg_w{};
      uint8_t cfg_r{};
    };
    uint8_t cease{};
    uint8_t wfi{};
    uint8_t singleStepped{};
    uint8_t debug{};

    uint8_t mstatus_prv{};
    uint8_t mstatus_tsr{};
    uint8_t mstatus_tw{};
    uint8_t mstatus_tvm{};
    uint8_t mstatus_mxr{};
    uint8_t mstatus_sum{};
    uint8_t mstatus_mprv{};
    uint8_t mstatus_fs{};
    uint8_t mstatus_mpp{};
    uint8_t mstatus_spp{};
    uint8_t mstatus_mpie{};
    uint8_t mstatus_spie{};
    uint8_t mstatus_mie{};
    uint8_t mstatus_sie{};

    uint8_t dcsr_ebreakm{};
    uint8_t dcsr_ebreaks{};
    uint8_t dcsr_ebreaku{};
    uint8_t dcsr_cause{};
    uint8_t dcsr_step{};
    uint8_t dcsr_prv{};
    uint64_t dpc{};
    uint64_t dscratch0{};

    llmcpp::DArr<PmpReg, boom_cfg::kNPMPs> pmp{};

    uint64_t mie{};
    uint64_t mideleg{};
    uint64_t medeleg{};
    uint8_t mip_seip{};
    uint8_t mip_stip{};
    uint8_t mip_ssip{};
    uint64_t mepc{};
    uint64_t mcause{};
    uint64_t mtval{};
    uint64_t mscratch{};
    uint32_t mtvec{};

    uint8_t menvcfg_fiom{};
    uint8_t senvcfg_fiom{};
    uint32_t mcounteren{};
    uint32_t scounteren{};

    uint64_t sepc{};
    uint64_t scause{};
    uint64_t stval{};
    uint64_t sscratch{};
    uint64_t stvec{};
    uint8_t satp_mode{};
    uint64_t satp_ppn{};

    uint8_t fflags{};
    uint8_t frm{};

    uint16_t mcountinhibit{};
    uint64_t cycle{};
    uint64_t instret{};
    llmcpp::DArr<uint64_t, boom_cfg::kNPerfCounters> hpmevent{};
    llmcpp::DArr<uint64_t, boom_cfg::kNPerfCounters> hpmcounter{};
    uint64_t custom_0{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    uint8_t csr_stall{};
    uint8_t fp_illegal{};
    uint8_t singleStep{};
    uint16_t read_mip{};
    uint16_t pending_interrupts{};
    uint64_t read_mideleg{};
    uint64_t rw_rdata{};
    uint8_t system_insn{};
    uint8_t insn_call{};
    uint8_t insn_break{};
    uint8_t insn_ret{};
    uint8_t exception{};
    uint64_t cause{};
    uint8_t causeIsDebugInt{};
    uint8_t causeIsDebugTrigger{};
    uint8_t trapToDebug{};
    uint8_t delegate{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Modeled class: freechips.rocketchip.rocket.CSRFile (CSR.scala, PMP.scala).
    // ph_state: counter eventSel, csr_stall, customCSRs, fp_illegal, fcsr_rm, pmp, ptbr, singleStep, status.
    // ph_0: interrupt, interrupt_cause, rw_rdata.
    // ph_1: decode_{0,1}_{read_illegal,write_illegal,write_flush,system_illegal}, evec.
    // ph_next: register resets and updates for traps, xret, CSR writes, counters, fflags, singleStepped, wfi/cease.
    static constexpr uint8_t PRV_U = 0;
    static constexpr uint8_t PRV_S = 1;
    static constexpr uint8_t PRV_H = 2;
    static constexpr uint8_t PRV_M = 3;

    static constexpr uint8_t CSR_CMD_S_MASK = 2;
    static constexpr uint8_t CSR_CMD_I = 4;
    static constexpr uint8_t CSR_CMD_W = 5;
    static constexpr uint8_t CSR_CMD_S = 6;
    static constexpr uint8_t CSR_CMD_C = 7;

    static constexpr uint64_t kMisaVal = 0x800000000014112DULL;
    static constexpr uint64_t kDelegableIntMask = 0x222ULL;
    static constexpr uint64_t kSupportedIntMask = 0xAAAULL;
    static constexpr uint64_t kDelegableExcMask = 0xB15DULL;
    static constexpr uint64_t kEventSelMask = 0x3F03ULL;
    static constexpr uint64_t kCustom0Mask = 0x8ULL;
    static constexpr uint64_t kAddr40Mask = 0xFFFFFFFFFFULL;
    static constexpr uint64_t kEpc40Mask = 0xFFFFFFFFFEULL;
    static constexpr uint32_t kPmpAddrMask = 0x3FFFFFFFU;
    static constexpr uint64_t kDebugEntry = 0x800ULL;
    static constexpr uint64_t kDebugException = 0x808ULL;
    static constexpr unsigned kMtvecIntAlign = chisel::log2ceil(64);
    static constexpr unsigned kMtvecBaseAlign = 2;

    LLMCPP_HELPER uint64_t sext64(uint64_t val, unsigned width) {
      const uint64_t sign_bit = 1ULL << (width - 1);
      const uint64_t mask = (sign_bit << 1) - 1;
      return (val & sign_bit) ? (val | ~mask) : (val & mask);
    }

    LLMCPP_HELPER uint64_t form_tvec(uint64_t x, unsigned width) {
      const uint64_t mask = (1ULL << width) - 1;
      const uint64_t v = x & mask;
      const uint64_t clr = (v & 1ULL) ? ((((1ULL << kMtvecIntAlign) - 1) << kMtvecBaseAlign) | 2ULL) : 2ULL;
      return v & ~clr;
    }

    LLMCPP_HELPER uint64_t rmw_csr(uint8_t cmd, uint64_t rdata, uint64_t wdata) {
      const uint64_t base = ((cmd & CSR_CMD_S_MASK) ? rdata : 0ULL) | wdata;
      const uint64_t clr = ((cmd & 3U) == 3U) ? wdata : 0ULL;
      return base & ~clr;
    }

    LLMCPP_HELPER uint8_t legalize_priv(uint8_t priv) {
      return (priv == PRV_H) ? PRV_U : priv;
    }

    LLMCPP_HELPER bool csr_exists(uint16_t addr) {
      if (addr >= 0x001 && addr <= 0x003) return true;
      if (addr == 0x100 || addr == 0x104 || addr == 0x105 || addr == 0x106 || addr == 0x10A) return true;
      if (addr >= 0x140 && addr <= 0x144) return true;
      if (addr == 0x180) return true;
      if ((addr >= 0x300 && addr <= 0x306) || addr == 0x30A || addr == 0x320) return true;
      if (addr >= 0x323 && addr <= 0x33F) return true;
      if (addr >= 0x340 && addr <= 0x344) return true;
      if (addr == 0x3A0 || addr == 0x3A2) return true;
      if (addr >= 0x3B0 && addr <= 0x3BF) return true;
      if (addr >= 0x7A0 && addr <= 0x7A3) return true;
      if (addr >= 0x7B0 && addr <= 0x7B2) return true;
      if (addr == 0x7C1) return true;
      if (addr == 0xB00 || (addr >= 0xB02 && addr <= 0xB1F)) return true;
      if (addr == 0xC00 || (addr >= 0xC02 && addr <= 0xC1F)) return true;
      if (addr >= 0xF11 && addr <= 0xF15) return true;
      return false;
    }

    // CSR.scala:760-795 decode logic for CSR illegal checks
    LLMCPP_HELPER void decode_csr(uint32_t inst, const Q& q, bool fp_illegal,
                                  uint8_t& read_illegal, uint8_t& write_illegal,
                                  uint8_t& write_flush, uint8_t& system_illegal) {
      const uint16_t addr = (inst >> 20) & 0xFFFU;
      const uint8_t priv_req = (addr >> 8) & 3U;
      const bool csr_addr_legal = q.mstatus_prv >= priv_req;
      const bool allow_sfence_vma = (q.mstatus_prv >= 2) || !q.mstatus_tvm;
      const bool allow_wfi = (q.mstatus_prv >= 2) || !q.mstatus_tw;
      const bool allow_sret = (q.mstatus_prv >= 2) || !q.mstatus_tsr;
      const bool is_counter = (addr >= 0xC00 && addr < 0xC20) || (addr >= 0xC80 && addr < 0xCA0);
      const unsigned cnt_idx = addr & 0x1FU;
      const bool allow_counter = ((q.mstatus_prv >= 2) || (((q.mcounteren & 0x1FFU) >> cnt_idx) & 1U)) &&
                                 ((q.mstatus_prv >= 1) || (((q.scounteren & 0x1FFU) >> cnt_idx) & 1U));
      const bool is_debug_csr = (addr & 0xFF0U) == 0x7B0U;
      const bool is_fp_csr = (addr >> 8) == 0U;

      read_illegal = !csr_addr_legal || !csr_exists(addr) ||
                     ((addr == 0x180 || addr == 0x680) && !allow_sfence_vma) ||
                     (is_counter && !allow_counter) ||
                     (is_debug_csr && !q.debug) ||
                     (is_fp_csr && fp_illegal);
      write_illegal = ((addr >> 10) & 3U) == 3U;
      const uint16_t addr_m = addr | 0x300U;
      write_flush = !(addr_m >= 0x340U && addr_m <= 0x343U);

      const bool is_wfi = (inst & 0xFFC00000U) == 0x10400000U;
      const bool is_ret = ((inst & 0xDFC00001U) == 0x10000001U) || ((inst & 0xC0000000U) == 0x40000000U);
      const bool is_sfence = (inst & 0xFE0003FFU) == 0x12000073U;
      system_illegal = !csr_addr_legal ||
                       (is_wfi && !allow_wfi) ||
                       (is_ret && !allow_sret) ||
                       (is_ret && ((inst >> 30) & 1U) && ((inst >> 27) & 1U) && !q.debug) ||
                       (is_sfence && !allow_sfence_vma);
    }

    // CSR.scala:1097-1105 chooseInterrupt priority order
    LLMCPP_HELPER void choose_interrupt(uint16_t d_int, uint16_t m_int, uint16_t s_int,
                                        bool& any_int, uint8_t& which_int) {
      static constexpr uint8_t kPrio[16] = {15, 14, 13, 12, 11, 3, 7, 9, 1, 5, 10, 2, 6, 8, 0, 4};
      any_int = false;
      which_int = 4;
      if ((d_int >> 14) & 1U) {
        any_int = true;
        which_int = 14;
        return;
      }
      for (int i = 0; i < 16; ++i) {
        if ((m_int >> kPrio[i]) & 1U) {
          any_int = true;
          which_int = kPrio[i];
          return;
        }
      }
      for (int i = 0; i < 16; ++i) {
        if ((s_int >> kPrio[i]) & 1U) {
          any_int = true;
          which_int = kPrio[i];
          return;
        }
      }
    }

    // CSR.scala:580-725 read_mapping with DecodeLogic don't-care minimization
    LLMCPP_HELPER uint64_t read_csr(const Q& q, const Tmp& t, uint16_t addr, uint8_t hartid) {
      if ((addr & 0xFFEU) == 0x000U) return q.fflags;
      if (addr == 0x002U) return q.frm;
      if (addr == 0x003U) return ((uint64_t)q.frm << 5) | q.fflags;
      if ((addr & 0xFFCU) == 0x100U) {
        return (((uint64_t)(q.mstatus_fs == 3)) << 63) | (2ULL << 32) |
               ((uint64_t)q.mstatus_mxr << 19) | ((uint64_t)q.mstatus_sum << 18) |
               ((uint64_t)q.mstatus_fs << 13) | ((uint64_t)q.mstatus_spp << 8) |
               ((uint64_t)q.mstatus_spie << 5) | ((uint64_t)q.mstatus_sie << 1);
      }
      if (addr == 0x104U) return q.mie & t.read_mideleg;
      if (addr == 0x105U) return sext64(form_tvec(q.stvec, 39), 39);
      if ((addr & 0xFFEU) == 0x106U) return q.scounteren & 0x1FFU;
      if ((addr & 0xFF8U) == 0x108U) return q.senvcfg_fiom;
      if (addr == 0x140U) return q.sscratch;
      if (addr == 0x141U) return sext64(q.sepc & kEpc40Mask, 40);
      if (addr == 0x142U) return q.scause;
      if (addr == 0x143U) return sext64(q.stval, 40);
      if ((addr & 0xFFCU) == 0x144U) return t.read_mip & t.read_mideleg;
      if ((addr & 0xF80U) == 0x180U) return ((uint64_t)q.satp_mode << 60) | q.satp_ppn;
      if (addr == 0x300U) {
        return (((uint64_t)(q.mstatus_fs == 3)) << 63) | (0xAULL << 32) |
               ((uint64_t)q.mstatus_tsr << 22) | ((uint64_t)q.mstatus_tw << 21) |
               ((uint64_t)q.mstatus_tvm << 20) | ((uint64_t)q.mstatus_mxr << 19) |
               ((uint64_t)q.mstatus_sum << 18) | ((uint64_t)q.mstatus_mprv << 17) |
               ((uint64_t)q.mstatus_fs << 13) | ((uint64_t)q.mstatus_mpp << 11) |
               ((uint64_t)q.mstatus_spp << 8) | ((uint64_t)q.mstatus_mpie << 7) |
               ((uint64_t)q.mstatus_spie << 5) | ((uint64_t)q.mstatus_mie << 3) |
               ((uint64_t)q.mstatus_sie << 1);
      }
      if (addr == 0x301U) return kMisaVal;
      if (addr == 0x302U) return q.medeleg & kDelegableExcMask;
      if (addr == 0x303U) return t.read_mideleg;
      if (addr == 0x304U) return q.mie;
      if (addr == 0x305U) return form_tvec(q.mtvec, 32);
      if ((addr & 0xFFEU) == 0x306U) return q.mcounteren & 0x1FFU;
      if ((addr & 0xFF8U) == 0x308U) return q.menvcfg_fiom;
      if ((addr & 0xFFEU) == 0x320U) return q.mcountinhibit;
      if ((addr & 0xFFEU) == 0x322U) return q.hpmevent[0];
      if (addr >= 0x324U && addr <= 0x328U) return q.hpmevent[addr - 0x323U];
      if (addr == 0x340U) return q.mscratch;
      if (addr == 0x341U) return sext64(q.mepc & kEpc40Mask, 40);
      if (addr == 0x342U) return q.mcause;
      if (addr == 0x343U) return sext64(q.mtval, 40);
      if ((addr & 0xFFCU) == 0x344U) return t.read_mip;
      if ((addr & 0xFFEU) == 0x3A0U) {
        uint64_t cfg = 0;
        for (int i = 0; i < boom_cfg::kNPMPs; ++i) {
          const auto& p = q.pmp[i];
          const uint64_t b = ((uint64_t)p.cfg_l << 7) | ((uint64_t)p.cfg_a << 3) |
                             ((uint64_t)p.cfg_x << 2) | ((uint64_t)p.cfg_w << 1) | p.cfg_r;
          cfg |= (b << (8 * i));
        }
        return cfg;
      }
      if (addr >= 0x3B0U && addr <= 0x3B7U) return q.pmp[addr - 0x3B0U].addr;
      if (addr == 0x7B0U) {
        return 0x40000000ULL |
               ((uint64_t)q.dcsr_ebreakm << 15) | ((uint64_t)q.dcsr_ebreaks << 13) |
               ((uint64_t)q.dcsr_ebreaku << 12) | ((uint64_t)q.dcsr_cause << 6) |
               ((uint64_t)q.dcsr_step << 2) | q.dcsr_prv;
      }
      if (addr == 0x7B1U) return sext64(q.dpc & kEpc40Mask, 40);
      if ((addr & 0xFFEU) == 0x7B2U) return q.dscratch0;
      if ((addr & 0xFC0U) == 0x7C0U) return q.custom_0;
      if ((addr & 0xFFEU) == 0xB00U) return q.cycle;
      if (addr == 0xB02U) return q.instret;
      if (addr >= 0xB03U && addr <= 0xB08U) return q.hpmcounter[addr - 0xB03U];
      if ((addr & 0xFFEU) == 0xC00U) return q.cycle;
      if (addr == 0xC02U) return q.instret;
      if (addr >= 0xC03U && addr <= 0xC08U) return q.hpmcounter[addr - 0xC03U];
      if (addr == 0xF12U) return 2ULL;
      if (addr == 0xF14U) return hartid;
      return 0ULL;
    }

    // PMP.scala:56-59 computeMask
    LLMCPP_HELPER uint32_t pmp_compute_mask(uint32_t addr, uint8_t cfg_a) {
      const uint32_t base = ((addr & 0x1FFFFFFFU) << 1) | (cfg_a & 1U);
      return ((base & ~(base + 1U) & kPmpAddrMask) << 2) | 3U;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 75 outputs:
    //   io_counters_0_eventSel io_counters_1_eventSel io_counters_2_eventSel io_counters_3_eventSel
    //   io_counters_4_eventSel io_counters_5_eventSel io_csr_stall io_customCSRs_0_value io_decode_0_fp_illegal
    //   io_decode_1_fp_illegal io_fcsr_rm io_pmp_0_addr io_pmp_0_cfg_a io_pmp_0_cfg_l io_pmp_0_cfg_r io_pmp_0_cfg_w
    //   io_pmp_0_cfg_x io_pmp_0_mask io_pmp_1_addr io_pmp_1_cfg_a io_pmp_1_cfg_l io_pmp_1_cfg_r io_pmp_1_cfg_w
    //   io_pmp_1_cfg_x io_pmp_1_mask io_pmp_2_addr io_pmp_2_cfg_a io_pmp_2_cfg_l io_pmp_2_cfg_r io_pmp_2_cfg_w
    //   io_pmp_2_cfg_x io_pmp_2_mask io_pmp_3_addr io_pmp_3_cfg_a io_pmp_3_cfg_l io_pmp_3_cfg_r io_pmp_3_cfg_w
    //   io_pmp_3_cfg_x io_pmp_3_mask io_pmp_4_addr io_pmp_4_cfg_a io_pmp_4_cfg_l io_pmp_4_cfg_r io_pmp_4_cfg_w
    //   io_pmp_4_cfg_x io_pmp_4_mask io_pmp_5_addr io_pmp_5_cfg_a io_pmp_5_cfg_l io_pmp_5_cfg_r io_pmp_5_cfg_w
    //   io_pmp_5_cfg_x io_pmp_5_mask io_pmp_6_addr io_pmp_6_cfg_a io_pmp_6_cfg_l io_pmp_6_cfg_r io_pmp_6_cfg_w
    //   io_pmp_6_cfg_x io_pmp_6_mask io_pmp_7_addr io_pmp_7_cfg_a io_pmp_7_cfg_l io_pmp_7_cfg_r io_pmp_7_cfg_w
    //   io_pmp_7_cfg_x io_pmp_7_mask io_ptbr_mode io_ptbr_ppn io_singleStep io_status_debug io_status_dprv
    //   io_status_mxr io_status_prv io_status_sum
    out.io_counters_0_eventSel = q.hpmevent[0];
    out.io_counters_1_eventSel = q.hpmevent[1];
    out.io_counters_2_eventSel = q.hpmevent[2];
    out.io_counters_3_eventSel = q.hpmevent[3];
    out.io_counters_4_eventSel = q.hpmevent[4];
    out.io_counters_5_eventSel = q.hpmevent[5];

    t.csr_stall = q.wfi || q.cease;
    out.io_csr_stall = t.csr_stall;
    out.io_customCSRs_0_value = q.custom_0;

    t.fp_illegal = (q.mstatus_fs == 0);
    out.io_decode_0_fp_illegal = t.fp_illegal;
    out.io_decode_1_fp_illegal = t.fp_illegal;
    out.io_fcsr_rm = q.frm;

    auto set_pmp_out = [](const Q::PmpReg& p, uint32_t& addr, uint8_t& a, uint8_t& l,
                          uint8_t& r, uint8_t& w, uint8_t& x, uint32_t& mask) {
      addr = p.addr;
      a = p.cfg_a;
      l = p.cfg_l;
      r = p.cfg_r;
      w = p.cfg_w;
      x = p.cfg_x;
      mask = pmp_compute_mask(p.addr, p.cfg_a);
    };
    set_pmp_out(q.pmp[0], out.io_pmp_0_addr, out.io_pmp_0_cfg_a, out.io_pmp_0_cfg_l, out.io_pmp_0_cfg_r, out.io_pmp_0_cfg_w, out.io_pmp_0_cfg_x, out.io_pmp_0_mask);
    set_pmp_out(q.pmp[1], out.io_pmp_1_addr, out.io_pmp_1_cfg_a, out.io_pmp_1_cfg_l, out.io_pmp_1_cfg_r, out.io_pmp_1_cfg_w, out.io_pmp_1_cfg_x, out.io_pmp_1_mask);
    set_pmp_out(q.pmp[2], out.io_pmp_2_addr, out.io_pmp_2_cfg_a, out.io_pmp_2_cfg_l, out.io_pmp_2_cfg_r, out.io_pmp_2_cfg_w, out.io_pmp_2_cfg_x, out.io_pmp_2_mask);
    set_pmp_out(q.pmp[3], out.io_pmp_3_addr, out.io_pmp_3_cfg_a, out.io_pmp_3_cfg_l, out.io_pmp_3_cfg_r, out.io_pmp_3_cfg_w, out.io_pmp_3_cfg_x, out.io_pmp_3_mask);
    set_pmp_out(q.pmp[4], out.io_pmp_4_addr, out.io_pmp_4_cfg_a, out.io_pmp_4_cfg_l, out.io_pmp_4_cfg_r, out.io_pmp_4_cfg_w, out.io_pmp_4_cfg_x, out.io_pmp_4_mask);
    set_pmp_out(q.pmp[5], out.io_pmp_5_addr, out.io_pmp_5_cfg_a, out.io_pmp_5_cfg_l, out.io_pmp_5_cfg_r, out.io_pmp_5_cfg_w, out.io_pmp_5_cfg_x, out.io_pmp_5_mask);
    set_pmp_out(q.pmp[6], out.io_pmp_6_addr, out.io_pmp_6_cfg_a, out.io_pmp_6_cfg_l, out.io_pmp_6_cfg_r, out.io_pmp_6_cfg_w, out.io_pmp_6_cfg_x, out.io_pmp_6_mask);
    set_pmp_out(q.pmp[7], out.io_pmp_7_addr, out.io_pmp_7_cfg_a, out.io_pmp_7_cfg_l, out.io_pmp_7_cfg_r, out.io_pmp_7_cfg_w, out.io_pmp_7_cfg_x, out.io_pmp_7_mask);

    out.io_ptbr_mode = q.satp_mode;
    out.io_ptbr_ppn = q.satp_ppn;

    t.singleStep = q.dcsr_step && !q.debug;
    out.io_singleStep = t.singleStep;
    out.io_status_debug = q.debug;
    out.io_status_dprv = (q.mstatus_mprv && !q.debug) ? q.mstatus_mpp : q.mstatus_prv;
    out.io_status_mxr = q.mstatus_mxr;
    out.io_status_prv = q.mstatus_prv;
    out.io_status_sum = q.mstatus_sum;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 3 outputs:
    //   io_interrupt io_interrupt_cause io_rw_rdata
    //   inputs that become readable at this phase (18):
    //     io_cause io_counters_0_inc io_counters_1_inc io_counters_2_inc io_counters_3_inc io_counters_4_inc
    //     io_counters_5_inc io_exception io_hartid io_interrupts_debug io_interrupts_meip io_interrupts_msip
    //     io_interrupts_mtip io_interrupts_seip io_retire io_rw_addr io_tval reset
    t.read_mip = ((uint16_t)in.io_interrupts_meip << 11) |
                 ((uint16_t)(q.mip_seip || in.io_interrupts_seip) << 9) |
                 ((uint16_t)in.io_interrupts_mtip << 7) |
                 ((uint16_t)q.mip_stip << 5) |
                 ((uint16_t)in.io_interrupts_msip << 3) |
                 ((uint16_t)q.mip_ssip << 1);
    t.pending_interrupts = t.read_mip & (uint16_t)(q.mie & 0xFFFFULL);
    t.read_mideleg = q.mideleg & kDelegableIntMask;

    const uint16_t m_int = (q.mstatus_prv <= PRV_S || q.mstatus_mie)
                               ? (uint16_t)(t.pending_interrupts & ~t.read_mideleg)
                               : 0;
    const uint16_t s_int = (q.mstatus_prv < PRV_S || (q.mstatus_prv == PRV_S && q.mstatus_sie))
                               ? (uint16_t)(t.pending_interrupts & t.read_mideleg)
                               : 0;
    const uint16_t d_int = in.io_interrupts_debug ? (1U << 14) : 0;

    bool any_int = false;
    uint8_t which_int = 4;
    choose_interrupt(d_int, m_int, s_int, any_int, which_int);

    out.io_interrupt = ((any_int && !t.singleStep) || q.singleStepped) && !(q.debug || q.cease);
    out.io_interrupt_cause = (1ULL << 63) + which_int;

    t.rw_rdata = read_csr(q, t, in.io_rw_addr, in.io_hartid);
    out.io_rw_rdata = t.rw_rdata;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 9 outputs:
    //   io_decode_0_read_illegal io_decode_0_system_illegal io_decode_0_write_flush io_decode_0_write_illegal
    //   io_decode_1_read_illegal io_decode_1_system_illegal io_decode_1_write_flush io_decode_1_write_illegal
    //   io_evec
    //   inputs that become readable at this phase (8):
    //     io_decode_0_inst io_decode_1_inst io_fcsr_flags_bits io_fcsr_flags_valid io_pc io_rw_cmd io_rw_wdata
    //     io_set_fs_dirty
    decode_csr(in.io_decode_0_inst, q, t.fp_illegal,
               out.io_decode_0_read_illegal, out.io_decode_0_write_illegal,
               out.io_decode_0_write_flush, out.io_decode_0_system_illegal);
    decode_csr(in.io_decode_1_inst, q, t.fp_illegal,
               out.io_decode_1_read_illegal, out.io_decode_1_write_illegal,
               out.io_decode_1_write_flush, out.io_decode_1_system_illegal);

    t.system_insn = (in.io_rw_cmd == CSR_CMD_I);
    t.insn_call = t.system_insn && (in.io_rw_addr == 0x000U);
    t.insn_break = t.system_insn && (in.io_rw_addr == 0x001U);
    t.insn_ret = t.system_insn && (((in.io_rw_addr & 0xDFCU) == 0x100U) || ((in.io_rw_addr & 0xC00U) == 0x400U));
    t.exception = t.insn_call || t.insn_break || in.io_exception;

    t.cause = t.insn_call ? (8ULL + q.mstatus_prv) : (t.insn_break ? 3ULL : in.io_cause);
    const bool cause_msb = ((t.cause >> 63) & 1ULL) != 0;
    const uint8_t cause_lsbs = (uint8_t)(t.cause & 0xFFULL);
    t.causeIsDebugInt = cause_msb && (cause_lsbs == 14U);
    t.causeIsDebugTrigger = !cause_msb && (cause_lsbs == 14U);
    const uint8_t ebreak_mask = ((q.dcsr_ebreakm << 3) | (q.dcsr_ebreaks << 1) | q.dcsr_ebreaku);
    const bool causeIsDebugBreak = !cause_msb && t.insn_break && (((ebreak_mask >> q.mstatus_prv) & 1U) != 0);
    t.trapToDebug = q.singleStepped || t.causeIsDebugInt || t.causeIsDebugTrigger || causeIsDebugBreak || q.debug;

    const uint64_t deleg_src = cause_msb ? t.read_mideleg : (q.medeleg & kDelegableExcMask);
    t.delegate = (q.mstatus_prv <= PRV_S) && (((deleg_src >> (t.cause & 0x3FULL)) & 1ULL) != 0);

    if (t.insn_ret) {
      if (in.io_rw_addr & 0x200U) {
        if ((in.io_rw_addr & 0x400U) && (in.io_rw_addr & 0x80U)) {
          out.io_evec = q.dpc & kEpc40Mask;
        } else {
          out.io_evec = q.mepc & kEpc40Mask;
        }
      } else {
        out.io_evec = q.sepc & kEpc40Mask;
      }
    } else if (t.trapToDebug) {
      out.io_evec = q.debug ? (t.insn_break ? kDebugEntry : kDebugException) : kDebugEntry;
    } else {
      const uint64_t base = (t.delegate ? sext64(form_tvec(q.stvec, 39), 39) : form_tvec(q.mtvec, 32)) & kAddr40Mask;
      const bool do_vector = (base & 1ULL) && cause_msb && ((cause_lsbs >> kMtvecIntAlign) == 0U);
      out.io_evec = do_vector ? ((base & ~0xFFULL) | ((t.cause & 0x3FULL) << 2)) : (base & ~3ULL);
    }
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const uint16_t addr = in.io_rw_addr;
    const bool csr_wen = (in.io_rw_cmd == CSR_CMD_W || in.io_rw_cmd == CSR_CMD_S || in.io_rw_cmd == CSR_CMD_C);
    const uint64_t wdata = rmw_csr(in.io_rw_cmd, t.rw_rdata, in.io_rw_wdata);
    const uint64_t epc = in.io_pc & kEpc40Mask;
    const uint64_t tval = t.insn_break ? epc : in.io_tval;
    const bool set_fs_dirty = in.io_set_fs_dirty || in.io_fcsr_flags_valid ||
                              (csr_wen && ((addr & 0xFFEU) == 0x000U || addr == 0x002U || addr == 0x003U));
    const bool enter_debug = t.exception && t.trapToDebug && !q.debug;
    const bool trap_s = t.exception && !t.trapToDebug && t.delegate;
    const bool trap_m = t.exception && !t.trapToDebug && !t.delegate;
    const bool is_sret = t.insn_ret && !(addr & 0x200U);
    const bool is_dret = t.insn_ret && (addr & 0x200U) && (addr & 0x400U) && (addr & 0x80U);
    const bool is_mret = t.insn_ret && (addr & 0x200U) && !is_dret;

    if (in.reset) {
      d.mstatus_prv = PRV_M;
      d.mstatus_tsr = 0;
      d.mstatus_tw = 0;
      d.mstatus_tvm = 0;
      d.mstatus_mxr = 0;
      d.mstatus_sum = 0;
      d.mstatus_mprv = 0;
      d.mstatus_fs = 0;
      d.mstatus_mpp = PRV_M;
      d.mstatus_spp = 0;
      d.mstatus_mpie = 0;
      d.mstatus_spie = 0;
      d.mstatus_mie = 0;
      d.mstatus_sie = 0;
      d.dcsr_ebreakm = 0;
      d.dcsr_ebreaks = 0;
      d.dcsr_ebreaku = 0;
      d.dcsr_cause = 0;
      d.dcsr_step = 0;
      d.dcsr_prv = PRV_M;
      d.debug = 0;
      for (int i = 0; i < boom_cfg::kNPMPs; ++i) {
        d.pmp.at(i).cfg_l = 0;
        d.pmp.at(i).cfg_a = 0;
      }
      d.mcause = 0;
      d.mtvec = 0;
      d.menvcfg_fiom = 0;
      d.senvcfg_fiom = 0;
      d.satp_mode = 0;
      d.mcountinhibit = 0;
      d.cycle = 0;
      d.instret = 0;
      for (int i = 0; i < boom_cfg::kNPerfCounters; ++i) d.hpmevent.at(i) = 0;
      d.custom_0 = 0;
      d.cease = 0;
      d.wfi = 0;
    } else {
      // privilege and mstatus
      uint8_t ret_prv = q.mstatus_mpp;
      if (is_sret) ret_prv = q.mstatus_spp;
      else if (is_dret) ret_prv = q.dcsr_prv;

      uint8_t new_prv = q.mstatus_prv;
      if (t.insn_ret) new_prv = ret_prv;
      else if (enter_debug) new_prv = PRV_M;
      else if (trap_s) new_prv = PRV_S;
      else if (trap_m) new_prv = PRV_M;
      d.mstatus_prv = legalize_priv(new_prv);

      const bool wr_mstatus = csr_wen && (addr == 0x300U);
      const bool wr_sstatus = csr_wen && ((addr & 0xFFCU) == 0x100U);

      if (wr_mstatus) {
        d.mstatus_tsr = (wdata >> 22) & 1U;
        d.mstatus_tw = (wdata >> 21) & 1U;
        d.mstatus_tvm = (wdata >> 20) & 1U;
        d.mstatus_mpp = legalize_priv((wdata >> 11) & 3U);
        d.mstatus_mprv = (wdata >> 17) & 1U;
        d.mstatus_mpie = (wdata >> 7) & 1U;
        d.mstatus_mie = (wdata >> 3) & 1U;
      } else {
        if (t.insn_ret && ret_prv <= PRV_S) d.mstatus_mprv = 0;
        if (is_mret) {
          d.mstatus_mie = q.mstatus_mpie;
          d.mstatus_mpie = 1;
          d.mstatus_mpp = PRV_U;
        } else if (trap_m) {
          d.mstatus_mpie = q.mstatus_mie;
          d.mstatus_mpp = q.mstatus_prv;
          d.mstatus_mie = 0;
        }
      }

      if (wr_sstatus || wr_mstatus) {
        d.mstatus_mxr = (wdata >> 19) & 1U;
        d.mstatus_sum = (wdata >> 18) & 1U;
        d.mstatus_fs = (wdata >> 13) & 3U;
        d.mstatus_spp = (wdata >> 8) & 1U;
        d.mstatus_spie = (wdata >> 5) & 1U;
        d.mstatus_sie = (wdata >> 1) & 1U;
      } else {
        if (set_fs_dirty) d.mstatus_fs = 3;
        if (is_sret) {
          d.mstatus_sie = q.mstatus_spie;
          d.mstatus_spie = 1;
          d.mstatus_spp = PRV_U;
        } else if (trap_s) {
          d.mstatus_spie = q.mstatus_sie;
          d.mstatus_spp = q.mstatus_prv & 1U;
          d.mstatus_sie = 0;
        }
      }

      // debug state
      if (csr_wen && addr == 0x7B0U) {
        d.dcsr_ebreakm = (wdata >> 15) & 1U;
        d.dcsr_ebreaks = (wdata >> 13) & 1U;
        d.dcsr_ebreaku = (wdata >> 12) & 1U;
        d.dcsr_step = (wdata >> 2) & 1U;
        d.dcsr_prv = legalize_priv(wdata & 3U);
      } else if (enter_debug) {
        d.dcsr_prv = q.mstatus_prv;
      }
      if (enter_debug) {
        d.dcsr_cause = q.singleStepped ? 4 : (t.causeIsDebugInt ? 3 : (t.causeIsDebugTrigger ? 2 : 1));
      }
      if (is_dret) d.debug = 0;
      else if (enter_debug) d.debug = 1;

      // pmp cfg l/a
      if (csr_wen && ((addr & 0xFFEU) == 0x3A0U)) {
        for (int i = 0; i < boom_cfg::kNPMPs; ++i) {
          if (!q.pmp[i].cfg_l) {
            const uint8_t cfg = (wdata >> (8 * i)) & 0xFFU;
            d.pmp.at(i).cfg_l = (cfg >> 7) & 1U;
            d.pmp.at(i).cfg_a = (cfg >> 3) & 3U;
          }
        }
      }

      // mcause, mtvec, envcfg, satp_mode
      if (csr_wen && addr == 0x342U) d.mcause = wdata & 0x800000000000000FULL;
      else if (trap_m) d.mcause = t.cause;
      if (csr_wen && addr == 0x305U) d.mtvec = (uint32_t)wdata;
      if (csr_wen && ((addr & 0xFF8U) == 0x308U)) d.menvcfg_fiom = wdata & 1U;
      if (csr_wen && ((addr & 0xFF8U) == 0x108U)) d.senvcfg_fiom = wdata & 1U;
      if (csr_wen && ((addr & 0xF80U) == 0x180U)) {
        const uint8_t mode = (wdata >> 60) & 0xFU;
        if (mode == 0 || mode == 8) d.satp_mode = mode;
      }

      // counters and custom_0
      if (csr_wen && ((addr & 0xFFEU) == 0x320U)) d.mcountinhibit = wdata & 0x1FDU;
      if (csr_wen && ((addr & 0xFFEU) == 0xB00U)) d.cycle = wdata;
      else if (!(q.mcountinhibit & 1U) && !t.csr_stall) d.cycle = q.cycle + 1ULL;
      if (csr_wen && addr == 0xB02U) d.instret = wdata;
      else if (!(q.mcountinhibit & 4U)) d.instret = q.instret + in.io_retire;
      if (csr_wen) {
        if ((addr & 0xFFEU) == 0x322U) d.hpmevent.at(0) = wdata & kEventSelMask;
        for (int i = 1; i < boom_cfg::kNPerfCounters; ++i) {
          if (addr == (uint16_t)(0x323U + i)) d.hpmevent.at(i) = wdata & kEventSelMask;
        }
        if ((addr & 0xFC0U) == 0x7C0U) {
          d.custom_0 = (wdata & kCustom0Mask) | (q.custom_0 & ~kCustom0Mask);
        }
      }

      // wfi and cease
      const bool insn_wfi = t.system_insn && ((addr & 0xFFCU) == 0x104U);
      const bool insn_cease = t.system_insn && ((addr & 0xFFCU) == 0x304U);
      const bool wfi_wake = (t.pending_interrupts != 0) || in.io_interrupts_debug || t.exception;
      d.wfi = !wfi_wake && ((insn_wfi && !t.singleStep && !q.debug) || q.wfi);
      d.cease = insn_cease || q.cease;
    }

    // Unreset registers (updated regardless of reset)
    d.singleStepped = t.singleStep && ((in.io_retire & 1U) || t.exception || q.singleStepped);

    if (csr_wen && addr == 0x7B1U) d.dpc = wdata & kEpc40Mask;
    else if (enter_debug) d.dpc = epc;
    if (csr_wen && ((addr & 0xFFEU) == 0x7B2U)) d.dscratch0 = wdata;

    for (int i = 0; i < boom_cfg::kNPMPs; ++i) {
      if (csr_wen && ((addr & 0xFFEU) == 0x3A0U) && !q.pmp[i].cfg_l) {
        const uint8_t cfg = (wdata >> (8 * i)) & 0xFFU;
        const uint8_t r = cfg & 1U;
        d.pmp.at(i).cfg_x = (cfg >> 2) & 1U;
        d.pmp.at(i).cfg_w = ((cfg >> 1) & 1U) & r;
        d.pmp.at(i).cfg_r = r;
      }
      const int next_i = (i == boom_cfg::kNPMPs - 1) ? (boom_cfg::kNPMPs - 1) : (i + 1);
      const bool next_tor_locked = q.pmp[next_i].cfg_l && (q.pmp[next_i].cfg_a == 1);
      if (csr_wen && addr == (uint16_t)(0x3B0U + i) && !q.pmp[i].cfg_l && !next_tor_locked) {
        d.pmp.at(i).addr = wdata & kPmpAddrMask;
      }
    }

    if (csr_wen) {
      if (addr == 0x104U) {
        d.mie = (q.mie & ~t.read_mideleg) | (wdata & t.read_mideleg);
      } else if (addr == 0x304U) {
        d.mie = wdata & kSupportedIntMask;
      }
      if ((addr & 0xFFCU) == 0x144U) {
        if (q.mideleg & 2ULL) d.mip_ssip = (wdata >> 1) & 1U;
      } else if ((addr & 0xFFCU) == 0x344U) {
        const uint64_t q_mip = ((uint64_t)q.mip_seip << 9) | ((uint64_t)q.mip_stip << 5) | ((uint64_t)q.mip_ssip << 1);
        const uint64_t new_mip = rmw_csr(in.io_rw_cmd, q_mip, in.io_rw_wdata);
        d.mip_ssip = (new_mip >> 1) & 1U;
        d.mip_stip = (new_mip >> 5) & 1U;
        d.mip_seip = (new_mip >> 9) & 1U;
      }
      if (addr == 0x303U) d.mideleg = wdata;
      if (addr == 0x302U) d.medeleg = wdata;
      if (addr == 0x340U) d.mscratch = wdata;
      if ((addr & 0xFFEU) == 0x306U) d.mcounteren = (uint32_t)wdata;
      if ((addr & 0xFFEU) == 0x106U) d.scounteren = (uint32_t)wdata;
      if (addr == 0x140U) d.sscratch = wdata;
      if (addr == 0x105U) d.stvec = wdata & 0x7FFFFFFFFFULL;
      if ((addr & 0xF80U) == 0x180U) {
        const uint8_t mode = (wdata >> 60) & 0xFU;
        if (mode == 0 || mode == 8) d.satp_ppn = wdata & 0xFFFFFULL;
      }
      if (addr == 0x003U) d.frm = (wdata >> 5) & 7U;
      else if (addr == 0x002U) d.frm = wdata & 7U;
    }

    if (csr_wen && addr == 0x341U) d.mepc = wdata & kEpc40Mask;
    else if (trap_m) d.mepc = epc;
    if (csr_wen && addr == 0x343U) d.mtval = wdata & kAddr40Mask;
    else if (trap_m) d.mtval = tval;

    if (csr_wen && addr == 0x141U) d.sepc = wdata & kEpc40Mask;
    else if (trap_s) d.sepc = epc;
    if (csr_wen && addr == 0x142U) d.scause = wdata & 0x800000000000001FULL;
    else if (trap_s) d.scause = t.cause;
    if (csr_wen && addr == 0x143U) d.stval = wdata & kAddr40Mask;
    else if (trap_s) d.stval = tval;

    if (csr_wen && ((addr & 0xFFEU) == 0x000U || addr == 0x003U)) {
      d.fflags = wdata & 0x1FU;
    } else if (in.io_fcsr_flags_valid) {
      d.fflags = q.fflags | in.io_fcsr_flags_bits;
    }

    const uint8_t cnt_inc[boom_cfg::kNPerfCounters] = {
        in.io_counters_0_inc, in.io_counters_1_inc, in.io_counters_2_inc,
        in.io_counters_3_inc, in.io_counters_4_inc, in.io_counters_5_inc};
    for (int i = 0; i < boom_cfg::kNPerfCounters; ++i) {
      if (csr_wen && addr == (uint16_t)(0xB03U + i)) {
        d.hpmcounter.at(i) = wdata & kAddr40Mask;
      } else if (!(q.mcountinhibit & (8U << i))) {
        d.hpmcounter.at(i) = (q.hpmcounter[i] + cnt_inc[i]) & kAddr40Mask;
      }
    }
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    ph_1(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<CSRFile::In, CSRFile_In> && std::is_same_v<CSRFile::Out, CSRFile_Out> && CSRFile::kFrameV3, "CSRFile: the generated frame was changed");
