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
        uint32_t addr{};   // 30 bits (paddrBits - 2)
        uint8_t cfg_l{};   // 1 bit, reset 0
        uint8_t cfg_a{};   // 2 bits, reset 0
        uint8_t cfg_x{};   // 1 bit
        uint8_t cfg_w{};   // 1 bit
        uint8_t cfg_r{};   // 1 bit
      };
      // MStatus (CSR.scala:291) — hypervisor fields (v/mpv/gva) stay 0 when !usingHypervisor
      uint8_t reg_mstatus_prv{};    // 2 bits, reset M(3)
      uint8_t reg_mstatus_tsr{};    // 1 bit, reset 0
      uint8_t reg_mstatus_tw{};     // 1 bit, reset 0
      uint8_t reg_mstatus_tvm{};    // 1 bit, reset 0
      uint8_t reg_mstatus_mxr{};    // 1 bit, reset 0
      uint8_t reg_mstatus_sum{};    // 1 bit, reset 0
      uint8_t reg_mstatus_mprv{};   // 1 bit, reset 0
      uint8_t reg_mstatus_fs{};     // 2 bits, reset 0
      uint8_t reg_mstatus_mpp{};    // 2 bits, reset M(3)
      uint8_t reg_mstatus_spp{};    // 1 bit, reset 0
      uint8_t reg_mstatus_mpie{};   // 1 bit, reset 0
      uint8_t reg_mstatus_spie{};   // 1 bit, reset 0
      uint8_t reg_mstatus_mie{};    // 1 bit, reset 0
      uint8_t reg_mstatus_sie{};    // 1 bit, reset 0
      // Debug CSRs (CSR.scala:298, 355)
      uint8_t reg_dcsr_ebreakm{};   // 1 bit, reset 0
      uint8_t reg_dcsr_ebreaks{};   // 1 bit, reset 0
      uint8_t reg_dcsr_ebreaku{};   // 1 bit, reset 0
      uint8_t reg_dcsr_cause{};     // 3 bits, reset 0
      uint8_t reg_dcsr_step{};      // 1 bit, reset 0
      uint8_t reg_dcsr_prv{};       // 2 bits, reset M(3)
      uint8_t reg_debug{};          // 1 bit, reset 0
      uint64_t reg_dpc{};           // 40 bits, unreset
      uint64_t reg_dscratch0{};     // 64 bits, unreset
      uint8_t reg_singleStepped{};  // 1 bit, unreset
      // PMP entries (CSR.scala:366)
      llmcpp::DArr<PmpReg, boom_cfg::kNPMPs> reg_pmp;
      // Machine trap & interrupt CSRs (CSR.scala:368)
      uint16_t reg_mie{};           // bits [11:1] (0x0AAA), unreset
      uint16_t reg_mideleg{};       // masked to delegable_interrupts (0x0222), unreset
      uint16_t reg_medeleg{};       // masked to delegable_exceptions (0xB15D), unreset
      uint8_t reg_mip_seip{};       // 1 bit, unreset
      uint8_t reg_mip_stip{};       // 1 bit, unreset
      uint8_t reg_mip_ssip{};       // 1 bit, unreset
      uint64_t reg_mepc{};          // 40 bits, unreset
      uint64_t reg_mcause{};        // 64 bits, reset 0
      uint64_t reg_mtval{};         // 40 bits, unreset
      uint64_t reg_mscratch{};      // 64 bits, unreset
      uint32_t reg_mtvec{};         // 32 bits, reset 0
      // Envcfg & counter enables (CSR.scala:396)
      uint8_t reg_menvcfg_fiom{};   // 1 bit, reset 0
      uint8_t reg_senvcfg_fiom{};   // 1 bit, reset 0
      uint16_t reg_mcounteren{};    // masked to delegable_counters (9 bits), unreset
      uint16_t reg_scounteren{};    // masked to delegable_counters (9 bits), unreset
      // Supervisor trap & VM CSRs (CSR.scala:429)
      uint64_t reg_sepc{};          // 40 bits, unreset
      uint64_t reg_scause{};        // 64 bits, unreset
      uint64_t reg_stval{};         // 40 bits, unreset
      uint64_t reg_sscratch{};      // 64 bits, unreset
      uint64_t reg_stvec{};         // 39 bits, unreset
      uint8_t reg_satp_mode{};      // 4 bits, reset 0
      uint64_t reg_satp_ppn{};      // 44 bits (20 LSBs writable), unreset
      // WFI / Cease / FP CSRs (CSR.scala:435)
      uint8_t reg_wfi{};            // 1 bit, reset 0
      uint8_t io_status_cease_r{};  // 1 bit, reset 0
      uint8_t reg_fflags{};         // 5 bits, unreset
      uint8_t reg_frm{};            // 3 bits, unreset
      // Basic & HPM counters + custom CSR 0x7C1 (CSR.scala:449, 646)
      uint16_t reg_mcountinhibit{}; // 9 bits, reset 0
      uint64_t reg_instret{};       // 64 bits (WideCounter), reset 0
      uint64_t reg_cycle{};         // 64 bits (WideCounter), reset 0
      llmcpp::DArr<uint64_t, boom_cfg::kNPerfCounters> reg_hpmevent;    // 64 bits, reset 0
      llmcpp::DArr<uint64_t, boom_cfg::kNPerfCounters> reg_hpmcounter;  // 40 bits (WideCounter), unreset
      uint64_t reg_custom_0{};      // 64 bits (mask 0x8), reset 0
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint8_t singleStep{};
      uint8_t csr_stall{};
      uint16_t read_mip{};
      uint16_t pending_interrupts{};
      uint8_t csr_id{};
      uint64_t rdata{};
      uint8_t insn_call{};
      uint8_t insn_break{};
      uint8_t insn_ret{};
      uint8_t insn_cease{};
      uint8_t insn_wfi{};
      uint8_t exception{};
      uint8_t trapToDebug{};
      uint8_t delegate{};
      uint8_t causeIsDebugInt{};
      uint8_t causeIsDebugTrigger{};
      uint64_t cause{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models freechips.rocketchip.rocket.CSRFile (generators/rocket-chip/src/main/scala/rocket/CSR.scala)
    // for MediumBoomV3Config (RV64IMAFDCSU, Sv39 VM, Debug, 8 PMPs, 6 HPM counters, custom CSR 0x7C1).
    // - ph_state: status/ptbr/pmp/fcsr_rm/counters_eventSel/customCSRs/fp_illegal outputs from q
    // - ph_0:     interrupt arbitration (io_interrupt, io_interrupt_cause) and CSR read mux (io_rw_rdata)
    // - ph_1:     CSR decode checks (io_decode_0/1_*) and trap/return target vector (io_evec)
    // - ph_next:  reset, traps, xRET, CSR writes, counter increments, WFI/cease/singleStep updates

    // Architectural & configuration constants (CSR.scala:147-220, 303-353, 492-510)
    static constexpr uint8_t kPrvU = 0, kPrvS = 1, kPrvH = 2, kPrvM = 3;
    static constexpr uint8_t kCsrI = 4, kCsrW = 5, kCsrS = 6, kCsrC = 7;
    static constexpr int kFirstHpm = 3;
    static constexpr int kHpmWidth = 40;
    static constexpr int kVaddrBitsExt = 40;
    static constexpr int kVaddrBits = 39;
    static constexpr int kPaddrBits = 32;
    static constexpr int kPpnBits = kPaddrBits - 12;  // 20
    static constexpr uint64_t kVaddrExtMask = chisel::low_mask(kVaddrBitsExt);
    static constexpr uint64_t kVaddrMask = chisel::low_mask(kVaddrBits);
    static constexpr uint64_t kHpmMask = chisel::low_mask(kHpmWidth);
    static constexpr uint64_t kPpnMask = chisel::low_mask(kPpnBits);
    static constexpr uint16_t kSupportedInt = 0x0AAAu;   // MEI, SEI, MTI, STI, MSI, SSI
    static constexpr uint16_t kDelegableInt = 0x0222u;   // SEI, STI, SSI
    static constexpr uint16_t kDelegableExc = 0xB15Du;   // delegable_base_exceptions
    static constexpr uint16_t kDelegableCtrs = (1u << (kFirstHpm + boom_cfg::kNPerfCounters)) - 1u;
    static constexpr uint64_t kMisaVal = 0x800000000014112DULL;  // RV64IMAFDCSU
    static constexpr uint64_t kHpmEventMask = 0x3F03ULL;
    static constexpr uint64_t kCustom0Mask = 0x8ULL;
    static constexpr uint64_t kDebugEntry = 0x800ULL;
    static constexpr uint64_t kDebugException = 0x808ULL;

    // Disjoint decoded CSR IDs matching DecodeLogic(io_rw_addr) with don't-care minimization (CSR.scala:692)
    enum CsrId : uint8_t {
      kCsrNone = 0,
      kFflags, kFrm, kFcsr,
      kSstatus, kSie, kStvec, kScounteren, kSenvcfg,
      kSscratch, kSepc, kScause, kStval, kSip, kSatp,
      kMstatus, kMisa, kMedeleg, kMideleg, kMie, kMtvec, kMcounteren, kMenvcfg,
      kMcountinhibit,
      kMscratch, kMepc, kMcause, kMtval, kMip,
      kPmpcfg0,
      kDcsr, kDpc, kDscratch0, kCustom0,
      kMcycle, kMinstret, kCycle, kInstret,
      kMarchid, kMhartid,
      kMhpmevent0,
      kMhpmcounter0 = kMhpmevent0 + boom_cfg::kNPerfCounters,
      kHpmcounter0 = kMhpmcounter0 + boom_cfg::kNPerfCounters,
      kPmpaddr0 = kHpmcounter0 + boom_cfg::kNPerfCounters
    };

    // CSR.scala:692 decoded_addr — exact disjoint ranges after DecodeLogic don't-care minimization
    LLMCPP_HELPER uint8_t decode_rw_addr(uint16_t a) {
      if ((a & 0xFFEu) == 0x000u) return kFflags;
      if (a == 0x002u) return kFrm;
      if (a == 0x003u) return kFcsr;
      if ((a & 0xFFCu) == 0x100u) return kSstatus;
      if (a == 0x104u) return kSie;
      if (a == 0x105u) return kStvec;
      if ((a & 0xFFEu) == 0x106u) return kScounteren;
      if ((a & 0xFF8u) == 0x108u) return kSenvcfg;
      if (a == 0x140u) return kSscratch;
      if (a == 0x141u) return kSepc;
      if (a == 0x142u) return kScause;
      if (a == 0x143u) return kStval;
      if ((a & 0xFFCu) == 0x144u) return kSip;
      if ((a & 0xF80u) == 0x180u) return kSatp;
      if (a == 0x300u) return kMstatus;
      if (a == 0x301u) return kMisa;
      if (a == 0x302u) return kMedeleg;
      if (a == 0x303u) return kMideleg;
      if (a == 0x304u) return kMie;
      if (a == 0x305u) return kMtvec;
      if ((a & 0xFFEu) == 0x306u) return kMcounteren;
      if ((a & 0xFF8u) == 0x308u) return kMenvcfg;
      if ((a & 0xFFEu) == 0x320u) return kMcountinhibit;
      if ((a & 0xFFEu) == 0x322u) return kMhpmevent0;
      if (a >= 0x324u && a < (0x323u + boom_cfg::kNPerfCounters)) return kMhpmevent0 + (a - 0x323u);
      if (a == 0x340u) return kMscratch;
      if (a == 0x341u) return kMepc;
      if (a == 0x342u) return kMcause;
      if (a == 0x343u) return kMtval;
      if ((a & 0xFFCu) == 0x344u) return kMip;
      if ((a & 0xFFEu) == 0x3A0u) return kPmpcfg0;
      if (a >= 0x3B0u && a < (0x3B0u + boom_cfg::kNPMPs)) return kPmpaddr0 + (a - 0x3B0u);
      if (a == 0x7B0u) return kDcsr;
      if (a == 0x7B1u) return kDpc;
      if ((a & 0xFFEu) == 0x7B2u) return kDscratch0;
      if ((a & 0xFC0u) == 0x7C0u) return kCustom0;
      if ((a & 0xFFEu) == 0xB00u) return kMcycle;
      if (a == 0xB02u) return kMinstret;
      if (a >= 0xB03u && a < (0xB03u + boom_cfg::kNPerfCounters)) return kMhpmcounter0 + (a - 0xB03u);
      if ((a & 0xFFEu) == 0xC00u) return kCycle;
      if (a == 0xC02u) return kInstret;
      if (a >= 0xC03u && a < (0xC03u + boom_cfg::kNPerfCounters)) return kHpmcounter0 + (a - 0xC03u);
      if (a == 0xF12u) return kMarchid;
      if (a == 0xF14u) return kMhartid;
      return kCsrNone;
    }

    // CSR.scala:766 csr_exists — exact set of keys in read_mapping
    LLMCPP_HELPER bool csr_exists(uint16_t a) {
      if (a >= 0x001u && a <= 0x003u) return true;
      if (a == 0x100u || (a >= 0x104u && a <= 0x106u) || a == 0x10Au) return true;
      if ((a >= 0x140u && a <= 0x144u) || a == 0x180u) return true;
      if ((a >= 0x300u && a <= 0x306u) || a == 0x30Au) return true;
      if (a == 0x320u || (a >= 0x323u && a <= 0x33Fu)) return true;
      if (a >= 0x340u && a <= 0x344u) return true;
      if (a == 0x3A0u || a == 0x3A2u || (a >= 0x3B0u && a <= 0x3BFu)) return true;
      if ((a >= 0x7A0u && a <= 0x7A3u) || (a >= 0x7B0u && a <= 0x7B2u) || a == 0x7C1u) return true;
      if (a == 0xB00u || (a >= 0xB02u && a <= 0xB1Fu)) return true;
      if (a == 0xC00u || (a >= 0xC02u && a <= 0xC1Fu)) return true;
      if (a >= 0xF11u && a <= 0xF15u) return true;
      return false;
    }

    // Unsigned sign-extension from width W to 64 bits (no signed shifts or casts)
    LLMCPP_HELPER uint64_t sext(uint64_t v, int w) {
      return chisel::bit(v, w - 1) ? (v | ~chisel::low_mask(w)) : (v & chisel::low_mask(w));
    }

    // CSR.scala:1441 readModifyWriteCSR
    LLMCPP_HELPER uint64_t rmw_csr(uint8_t cmd, uint64_t rdata, uint64_t wdata) {
      const uint64_t s = ((cmd & 2u) ? rdata : 0ULL) | wdata;
      const uint64_t c = ((cmd & 3u) == 3u) ? wdata : 0ULL;
      return s & ~c;
    }

    // CSR.scala:1445 legalizePrivilege (usingSupervisor = true)
    LLMCPP_HELPER uint8_t legalize_prv(uint8_t prv) {
      return (prv == kPrvH) ? kPrvU : prv;
    }

    // CSR.scala:1463 formTVec (mtvecBaseAlign = 2, mtvecInterruptAlign = 6)
    LLMCPP_HELPER uint64_t form_tvec(uint64_t v) {
      return v & ~((v & 1ULL) ? 0xFEULL : 0x2ULL);
    }

    // PMP.scala: computeMask for pmpGranularity == 4 (log2 == PMP.lgAlign)
    LLMCPP_HELPER uint32_t pmp_mask(const Q::PmpReg& e) {
      const uint32_t g = ((e.addr & 0x1FFFFFFFu) << 1) | (e.cfg_a & 1u);
      return ((g & ~(g + 1u)) << 2) | 3u;
    }

    // CSR.scala:511, 597 MStatus / SStatus / DCSR bit packing
    LLMCPP_HELPER uint64_t pack_mstatus(const Q& q) {
      const uint64_t sd = (q.reg_mstatus_fs == 3u) ? 1ULL : 0ULL;
      return (sd << 63)
          | (2ULL << 34) | (2ULL << 32)  // sxl=2, uxl=2 (RV64)
          | (uint64_t{q.reg_mstatus_tsr} << 22)
          | (uint64_t{q.reg_mstatus_tw} << 21)
          | (uint64_t{q.reg_mstatus_tvm} << 20)
          | (uint64_t{q.reg_mstatus_mxr} << 19)
          | (uint64_t{q.reg_mstatus_sum} << 18)
          | (uint64_t{q.reg_mstatus_mprv} << 17)
          | (uint64_t{q.reg_mstatus_fs} << 13)
          | (uint64_t{q.reg_mstatus_mpp} << 11)
          | (uint64_t{q.reg_mstatus_spp} << 8)
          | (uint64_t{q.reg_mstatus_mpie} << 7)
          | (uint64_t{q.reg_mstatus_spie} << 5)
          | (uint64_t{q.reg_mstatus_mie} << 3)
          | (uint64_t{q.reg_mstatus_sie} << 1);
    }

    LLMCPP_HELPER uint64_t pack_sstatus(const Q& q) {
      const uint64_t sd = (q.reg_mstatus_fs == 3u) ? 1ULL : 0ULL;
      return (sd << 63)
          | (2ULL << 32)  // uxl=2 (RV64)
          | (uint64_t{q.reg_mstatus_mxr} << 19)
          | (uint64_t{q.reg_mstatus_sum} << 18)
          | (uint64_t{q.reg_mstatus_fs} << 13)
          | (uint64_t{q.reg_mstatus_spp} << 8)
          | (uint64_t{q.reg_mstatus_spie} << 5)
          | (uint64_t{q.reg_mstatus_sie} << 1);
    }

    LLMCPP_HELPER uint64_t pack_dcsr(const Q& q) {
      return 0x40000000ULL  // xdebugver=1
          | (uint64_t{q.reg_dcsr_ebreakm} << 15)
          | (uint64_t{q.reg_dcsr_ebreaks} << 13)
          | (uint64_t{q.reg_dcsr_ebreaku} << 12)
          | (uint64_t{q.reg_dcsr_cause} << 6)
          | (uint64_t{q.reg_dcsr_step} << 2)
          | uint64_t{q.reg_dcsr_prv};
    }

    LLMCPP_HELPER uint64_t pack_pmpcfg0(const Q& q) {
      uint64_t v = 0;
      for (int i = 0; i < boom_cfg::kNPMPs; ++i) {
        const auto& e = q.reg_pmp[i];
        const uint64_t cfg = (uint64_t{e.cfg_l} << 7) | (uint64_t{e.cfg_a} << 3)
                           | (uint64_t{e.cfg_x} << 2) | (uint64_t{e.cfg_w} << 1) | uint64_t{e.cfg_r};
        v |= cfg << (8 * i);
      }
      return v;
    }

    // CSR.scala:1430 chooseInterrupt — standard RISC-V priority order, default 4
    LLMCPP_HELPER uint8_t choose_interrupt(bool debug_int, uint16_t m_int, uint16_t s_int) {
      if (debug_int) return 14u;
      static constexpr uint8_t kPrio[16] = {15, 14, 13, 12, 11, 3, 7, 9, 1, 5, 10, 2, 6, 8, 0, 4};
      if (m_int) {
        for (int i = 0; i < 16; ++i) if (chisel::bit(m_int, kPrio[i])) return kPrio[i];
      }
      if (s_int) {
        for (int i = 0; i < 15; ++i) if (chisel::bit(s_int, kPrio[i])) return kPrio[i];
      }
      return 4u;  // PriorityMux last-entry default
    }

    // CSR.scala:737 io.decode(i) combinational illegal/flush check
    LLMCPP_HELPER void eval_decode(const Q& q, uint32_t inst,
                                   uint8_t& read_illegal, uint8_t& write_illegal,
                                   uint8_t& write_flush, uint8_t& system_illegal) {
      const uint16_t addr = (inst >> 20) & 0xFFFu;
      const uint8_t prv = q.reg_mstatus_prv;
      const bool allow_wfi = (prv >= 2u) || !q.reg_mstatus_tw;
      const bool allow_sfence_vma = (prv >= 2u) || !q.reg_mstatus_tvm;
      const bool allow_sret = (prv >= 2u) || !q.reg_mstatus_tsr;

      const uint8_t ctr_idx = addr & 0x1Fu;
      const bool is_counter = (addr >= 0xC00u && addr < 0xC20u) || (addr >= 0xC80u && addr < 0xCA0u);
      const bool m_ctr_ok = (prv >= 2u) || ((uint32_t{q.reg_mcounteren} >> ctr_idx) & 1u);
      const bool s_ctr_ok = (prv >= 1u) || ((uint32_t{q.reg_scounteren} >> ctr_idx) & 1u);
      const bool allow_counter = m_ctr_ok && s_ctr_ok;

      const bool csr_addr_legal = prv >= ((addr >> 8) & 3u);
      const bool exists = csr_exists(addr);
      const bool is_debug_csr = (addr & 0xFF0u) == 0x7B0u;
      const bool is_fp_csr = (addr & 0xF00u) == 0x000u;
      const bool fp_illegal = (q.reg_mstatus_fs == 0u);

      read_illegal = (!csr_addr_legal
          || !exists
          || ((addr == 0x180u || addr == 0x680u) && !allow_sfence_vma)
          || (is_counter && !allow_counter)
          || (is_debug_csr && !q.reg_debug)
          || (is_fp_csr && fp_illegal)) ? 1u : 0u;

      write_illegal = ((addr & 0xC00u) == 0xC00u) ? 1u : 0u;

      const uint16_t addr_m = addr | 0x300u;
      write_flush = !(addr_m >= 0x340u && addr_m <= 0x343u) ? 1u : 0u;

      // Minimized DecodeLogic(inst, decode_table) terms (CSR.scala:743)
      const bool is_wfi = (addr & 0xFFCu) == 0x104u;
      const bool is_ret = (((inst & 1u) != 0u) && ((addr & 0xDFCu) == 0x100u)) || ((addr & 0xC00u) == 0x400u);
      const bool is_sfence = (inst & 0xFE0003FFu) == 0x12000073u;
      system_illegal = (!csr_addr_legal
          || (is_wfi && !allow_wfi)
          || (is_ret && !allow_sret)
          || (is_ret && chisel::bit(addr, 10) && chisel::bit(addr, 7) && !q.reg_debug)
          || (is_sfence && !allow_sfence_vma)) ? 1u : 0u;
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
    t.singleStep = (q.reg_dcsr_step && !q.reg_debug) ? 1u : 0u;
    t.csr_stall = (q.reg_wfi || q.io_status_cease_r) ? 1u : 0u;

    out.io_counters_0_eventSel = q.reg_hpmevent[0];
    out.io_counters_1_eventSel = q.reg_hpmevent[1];
    out.io_counters_2_eventSel = q.reg_hpmevent[2];
    out.io_counters_3_eventSel = q.reg_hpmevent[3];
    out.io_counters_4_eventSel = q.reg_hpmevent[4];
    out.io_counters_5_eventSel = q.reg_hpmevent[5];
    out.io_csr_stall = t.csr_stall;
    out.io_customCSRs_0_value = q.reg_custom_0;
    const uint8_t fp_ill = (q.reg_mstatus_fs == 0u) ? 1u : 0u;
    out.io_decode_0_fp_illegal = fp_ill;
    out.io_decode_1_fp_illegal = fp_ill;
    out.io_fcsr_rm = q.reg_frm;

    auto emit_pmp = [&](int idx, uint32_t& addr, uint8_t& cfg_a, uint8_t& cfg_l,
                        uint8_t& cfg_r, uint8_t& cfg_w, uint8_t& cfg_x, uint32_t& mask) {
      const auto& e = q.reg_pmp[idx];
      addr = e.addr;
      cfg_a = e.cfg_a;
      cfg_l = e.cfg_l;
      cfg_r = e.cfg_r;
      cfg_w = e.cfg_w;
      cfg_x = e.cfg_x;
      mask = pmp_mask(e);
    };
    emit_pmp(0, out.io_pmp_0_addr, out.io_pmp_0_cfg_a, out.io_pmp_0_cfg_l, out.io_pmp_0_cfg_r, out.io_pmp_0_cfg_w, out.io_pmp_0_cfg_x, out.io_pmp_0_mask);
    emit_pmp(1, out.io_pmp_1_addr, out.io_pmp_1_cfg_a, out.io_pmp_1_cfg_l, out.io_pmp_1_cfg_r, out.io_pmp_1_cfg_w, out.io_pmp_1_cfg_x, out.io_pmp_1_mask);
    emit_pmp(2, out.io_pmp_2_addr, out.io_pmp_2_cfg_a, out.io_pmp_2_cfg_l, out.io_pmp_2_cfg_r, out.io_pmp_2_cfg_w, out.io_pmp_2_cfg_x, out.io_pmp_2_mask);
    emit_pmp(3, out.io_pmp_3_addr, out.io_pmp_3_cfg_a, out.io_pmp_3_cfg_l, out.io_pmp_3_cfg_r, out.io_pmp_3_cfg_w, out.io_pmp_3_cfg_x, out.io_pmp_3_mask);
    emit_pmp(4, out.io_pmp_4_addr, out.io_pmp_4_cfg_a, out.io_pmp_4_cfg_l, out.io_pmp_4_cfg_r, out.io_pmp_4_cfg_w, out.io_pmp_4_cfg_x, out.io_pmp_4_mask);
    emit_pmp(5, out.io_pmp_5_addr, out.io_pmp_5_cfg_a, out.io_pmp_5_cfg_l, out.io_pmp_5_cfg_r, out.io_pmp_5_cfg_w, out.io_pmp_5_cfg_x, out.io_pmp_5_mask);
    emit_pmp(6, out.io_pmp_6_addr, out.io_pmp_6_cfg_a, out.io_pmp_6_cfg_l, out.io_pmp_6_cfg_r, out.io_pmp_6_cfg_w, out.io_pmp_6_cfg_x, out.io_pmp_6_mask);
    emit_pmp(7, out.io_pmp_7_addr, out.io_pmp_7_cfg_a, out.io_pmp_7_cfg_l, out.io_pmp_7_cfg_r, out.io_pmp_7_cfg_w, out.io_pmp_7_cfg_x, out.io_pmp_7_mask);

    out.io_ptbr_mode = q.reg_satp_mode;
    out.io_ptbr_ppn = q.reg_satp_ppn;
    out.io_singleStep = t.singleStep;
    out.io_status_debug = q.reg_debug;
    out.io_status_dprv = (q.reg_mstatus_mprv && !q.reg_debug) ? q.reg_mstatus_mpp : q.reg_mstatus_prv;
    out.io_status_mxr = q.reg_mstatus_mxr;
    out.io_status_prv = q.reg_mstatus_prv;
    out.io_status_sum = q.reg_mstatus_sum;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 3 outputs:
    //   io_interrupt io_interrupt_cause io_rw_rdata
    //   inputs that become readable at this phase (18):
    //     io_cause io_counters_0_inc io_counters_1_inc io_counters_2_inc io_counters_3_inc io_counters_4_inc
    //     io_counters_5_inc io_exception io_hartid io_interrupts_debug io_interrupts_meip io_interrupts_msip
    //     io_interrupts_mtip io_interrupts_seip io_retire io_rw_addr io_tval reset
    // Interrupt pending & arbitration (CSR.scala:459-485)
    const uint16_t read_mip = ((uint32_t{in.io_interrupts_meip} << 11)
                            | ((uint32_t{q.reg_mip_seip} | uint32_t{in.io_interrupts_seip}) << 9)
                            | (uint32_t{in.io_interrupts_mtip} << 7)
                            | (uint32_t{q.reg_mip_stip} << 5)
                            | (uint32_t{in.io_interrupts_msip} << 3)
                            | (uint32_t{q.reg_mip_ssip} << 1)) & kSupportedInt;
    const uint16_t pending = q.reg_mie & read_mip;
    t.read_mip = read_mip;
    t.pending_interrupts = pending;

    const uint16_t m_int = ((q.reg_mstatus_prv <= kPrvS) || q.reg_mstatus_mie) ? (pending & ~q.reg_mideleg) : 0u;
    const uint16_t s_int = ((q.reg_mstatus_prv == kPrvU) || (q.reg_mstatus_prv == kPrvS && q.reg_mstatus_sie))
                         ? (pending & q.reg_mideleg) : 0u;
    const bool any_int = in.io_interrupts_debug || (m_int != 0u) || (s_int != 0u);
    const uint8_t which_int = choose_interrupt(in.io_interrupts_debug != 0u, m_int, s_int);

    out.io_interrupt = (((any_int && !t.singleStep) || q.reg_singleStepped) && !(q.reg_debug || q.io_status_cease_r)) ? 1u : 0u;
    out.io_interrupt_cause = (1ULL << 63) | uint64_t{which_int};

    // CSR read mux (CSR.scala:515-692, 1185)
    const uint8_t cid = decode_rw_addr(in.io_rw_addr);
    t.csr_id = cid;
    uint64_t rdata = 0;
    if (cid >= kMhpmevent0 && cid < kMhpmevent0 + boom_cfg::kNPerfCounters) {
      rdata = q.reg_hpmevent[cid - kMhpmevent0];
    } else if (cid >= kMhpmcounter0 && cid < kMhpmcounter0 + boom_cfg::kNPerfCounters) {
      rdata = q.reg_hpmcounter[cid - kMhpmcounter0];
    } else if (cid >= kHpmcounter0 && cid < kHpmcounter0 + boom_cfg::kNPerfCounters) {
      rdata = q.reg_hpmcounter[cid - kHpmcounter0];
    } else if (cid >= kPmpaddr0 && cid < kPmpaddr0 + boom_cfg::kNPMPs) {
      rdata = q.reg_pmp[cid - kPmpaddr0].addr;
    } else {
      switch (cid) {
        case kFflags:        rdata = q.reg_fflags; break;
        case kFrm:           rdata = q.reg_frm; break;
        case kFcsr:          rdata = (uint64_t{q.reg_frm} << 5) | q.reg_fflags; break;
        case kSstatus:       rdata = pack_sstatus(q); break;
        case kSie:           rdata = q.reg_mie & q.reg_mideleg; break;
        case kStvec:         rdata = sext(form_tvec(q.reg_stvec), kVaddrBits); break;
        case kScounteren:    rdata = q.reg_scounteren; break;
        case kSenvcfg:       rdata = q.reg_senvcfg_fiom; break;
        case kSscratch:      rdata = q.reg_sscratch; break;
        case kSepc:          rdata = sext(q.reg_sepc & ~1ULL, kVaddrBitsExt); break;
        case kScause:        rdata = q.reg_scause; break;
        case kStval:         rdata = sext(q.reg_stval, kVaddrBitsExt); break;
        case kSip:           rdata = read_mip & q.reg_mideleg; break;
        case kSatp:          rdata = (uint64_t{q.reg_satp_mode} << 60) | q.reg_satp_ppn; break;
        case kMstatus:       rdata = pack_mstatus(q); break;
        case kMisa:          rdata = kMisaVal; break;
        case kMedeleg:       rdata = q.reg_medeleg; break;
        case kMideleg:       rdata = q.reg_mideleg; break;
        case kMie:           rdata = q.reg_mie; break;
        case kMtvec:         rdata = form_tvec(q.reg_mtvec); break;
        case kMcounteren:    rdata = q.reg_mcounteren; break;
        case kMenvcfg:       rdata = q.reg_menvcfg_fiom; break;
        case kMcountinhibit: rdata = q.reg_mcountinhibit; break;
        case kMscratch:      rdata = q.reg_mscratch; break;
        case kMepc:          rdata = sext(q.reg_mepc & ~1ULL, kVaddrBitsExt); break;
        case kMcause:        rdata = q.reg_mcause; break;
        case kMtval:         rdata = sext(q.reg_mtval, kVaddrBitsExt); break;
        case kMip:           rdata = read_mip; break;
        case kPmpcfg0:       rdata = pack_pmpcfg0(q); break;
        case kDcsr:          rdata = pack_dcsr(q); break;
        case kDpc:           rdata = sext(q.reg_dpc & ~1ULL, kVaddrBitsExt); break;
        case kDscratch0:     rdata = q.reg_dscratch0; break;
        case kCustom0:       rdata = q.reg_custom_0; break;
        case kMcycle:        rdata = q.reg_cycle; break;
        case kMinstret:      rdata = q.reg_instret; break;
        case kCycle:         rdata = q.reg_cycle; break;
        case kInstret:       rdata = q.reg_instret; break;
        case kMarchid:       rdata = 2ULL; break;
        case kMhartid:       rdata = in.io_hartid; break;
        default:             rdata = 0ULL; break;
      }
    }
    t.rdata = rdata;
    out.io_rw_rdata = rdata;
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
    // Decode-stage CSR legality checks (CSR.scala:737)
    eval_decode(q, in.io_decode_0_inst,
                out.io_decode_0_read_illegal, out.io_decode_0_write_illegal,
                out.io_decode_0_write_flush, out.io_decode_0_system_illegal);
    eval_decode(q, in.io_decode_1_inst,
                out.io_decode_1_read_illegal, out.io_decode_1_write_illegal,
                out.io_decode_1_write_flush, out.io_decode_1_system_illegal);

    // System instruction decode (CSR.scala:717-735)
    const bool sys = (in.io_rw_cmd == kCsrI);
    const uint16_t a = in.io_rw_addr;
    const bool insn_call = sys && (a == 0x000u);
    const bool insn_break = sys && (a == 0x001u);
    const bool insn_ret = sys && (((a & 0xDFCu) == 0x100u) || ((a & 0xC00u) == 0x400u));
    const bool insn_cease = sys && ((a & 0xFFCu) == 0x304u);
    const bool insn_wfi = sys && ((a & 0xFFCu) == 0x104u);

    t.insn_call = insn_call ? 1u : 0u;
    t.insn_break = insn_break ? 1u : 0u;
    t.insn_ret = insn_ret ? 1u : 0u;
    t.insn_cease = insn_cease ? 1u : 0u;
    t.insn_wfi = insn_wfi ? 1u : 0u;

    // Trap cause, delegation & target vector (CSR.scala:798-843, 1022)
    const uint64_t cause = insn_call ? uint64_t{8u + q.reg_mstatus_prv}
                         : insn_break ? 3ULL
                         : in.io_cause;
    const bool cause_int = chisel::bit(cause, 63);
    const uint8_t cause_lsbs = cause & 0xFFu;
    const uint8_t cause_deleg_idx = cause & 0x3Fu;
    const bool cause_dbg_int = cause_int && (cause_lsbs == 14u);
    const bool cause_dbg_trig = !cause_int && (cause_lsbs == 14u);
    const uint8_t ebreak_mask = (q.reg_dcsr_ebreakm << 3) | (q.reg_dcsr_ebreaks << 1) | q.reg_dcsr_ebreaku;
    const bool cause_dbg_break = !cause_int && insn_break && chisel::bit(ebreak_mask, q.reg_mstatus_prv);
    const bool trap_to_debug = q.reg_singleStepped || cause_dbg_int || cause_dbg_trig || cause_dbg_break || q.reg_debug;
    const uint64_t deleg_mask = cause_int ? uint64_t{q.reg_mideleg} : uint64_t{q.reg_medeleg};
    const bool deleg = (q.reg_mstatus_prv <= kPrvS) && chisel::bit(deleg_mask, cause_deleg_idx);

    t.exception = (insn_call || insn_break || in.io_exception) ? 1u : 0u;
    t.trapToDebug = trap_to_debug ? 1u : 0u;
    t.delegate = deleg ? 1u : 0u;
    t.causeIsDebugInt = cause_dbg_int ? 1u : 0u;
    t.causeIsDebugTrigger = cause_dbg_trig ? 1u : 0u;
    t.cause = cause;

    uint64_t evec = 0;
    if (insn_ret) {
      if (!chisel::bit(a, 9)) {
        evec = q.reg_sepc & ~1ULL;
      } else if (chisel::bit(a, 10) && chisel::bit(a, 7)) {
        evec = q.reg_dpc & ~1ULL;
      } else {
        evec = q.reg_mepc & ~1ULL;
      }
    } else if (trap_to_debug) {
      evec = (q.reg_debug && !insn_break) ? kDebugException : kDebugEntry;
    } else {
      const uint64_t stvec_ext = (uint64_t{chisel::bit(q.reg_stvec, kVaddrBits - 1)} << (kVaddrBitsExt - 1))
                               | form_tvec(q.reg_stvec);
      const uint64_t base = deleg ? stvec_ext : form_tvec(q.reg_mtvec);
      const bool do_vec = (base & 1ULL) && cause_int && ((cause_lsbs >> 6) == 0u);
      evec = do_vec ? ((base & 0xFFFFFFFF00ULL) | ((cause & 0x3FULL) << 2)) : (base & ~3ULL);
    }
    out.io_evec = evec & kVaddrExtMask;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool csr_wen = (in.io_rw_cmd == kCsrW || in.io_rw_cmd == kCsrS || in.io_rw_cmd == kCsrC);
    const uint64_t wdata = rmw_csr(in.io_rw_cmd, t.rdata, in.io_rw_wdata);
    const uint8_t cid = t.csr_id;
    const uint16_t a = in.io_rw_addr;
    const uint64_t epc = in.io_pc & (kVaddrExtMask & ~1ULL);
    const uint64_t tval = t.insn_break ? epc : in.io_tval;
    const bool dbg_trap = t.exception && t.trapToDebug && !q.reg_debug;
    const bool s_trap = t.exception && !t.trapToDebug && t.delegate;
    const bool m_trap = t.exception && !t.trapToDebug && !t.delegate;
    const bool set_fs_dirty = in.io_set_fs_dirty || in.io_fcsr_flags_valid
                            || (csr_wen && (cid == kFflags || cid == kFrm || cid == kFcsr));

    // ---- Block 1: Resettable registers (RegInit / when(reset)) ----
    if (in.reset) {
      d.reg_mstatus_prv = kPrvM;
      d.reg_mstatus_tsr = 0;
      d.reg_mstatus_tw = 0;
      d.reg_mstatus_tvm = 0;
      d.reg_mstatus_mxr = 0;
      d.reg_mstatus_sum = 0;
      d.reg_mstatus_mprv = 0;
      d.reg_mstatus_fs = 0;
      d.reg_mstatus_mpp = kPrvM;
      d.reg_mstatus_spp = 0;
      d.reg_mstatus_mpie = 0;
      d.reg_mstatus_spie = 0;
      d.reg_mstatus_mie = 0;
      d.reg_mstatus_sie = 0;
      d.reg_dcsr_ebreakm = 0;
      d.reg_dcsr_ebreaks = 0;
      d.reg_dcsr_ebreaku = 0;
      d.reg_dcsr_cause = 0;
      d.reg_dcsr_step = 0;
      d.reg_dcsr_prv = kPrvM;
      d.reg_debug = 0;
      for (int i = 0; i < boom_cfg::kNPMPs; ++i) {
        if (q.reg_pmp[i].cfg_l || q.reg_pmp[i].cfg_a) {
          d.reg_pmp.at(i).cfg_l = 0;
          d.reg_pmp.at(i).cfg_a = 0;
        }
      }
      d.reg_mcause = 0;
      d.reg_mtvec = 0;
      d.reg_menvcfg_fiom = 0;
      d.reg_senvcfg_fiom = 0;
      d.reg_satp_mode = 0;
      d.reg_mcountinhibit = 0;
      d.reg_instret = 0;
      d.reg_cycle = 0;
      for (int i = 0; i < boom_cfg::kNPerfCounters; ++i) {
        if (q.reg_hpmevent[i]) d.reg_hpmevent.at(i) = 0;
      }
      d.reg_custom_0 = 0;
      d.reg_wfi = 0;
      d.io_status_cease_r = 0;
    } else {
      // Privilege, traps & xRET (CSR.scala:1038-1152)
      uint8_t new_prv = q.reg_mstatus_prv;
      if (dbg_trap) {
        d.reg_debug = 1;
        d.reg_dcsr_cause = q.reg_singleStepped ? 4u : (t.causeIsDebugInt ? 3u : (t.causeIsDebugTrigger ? 2u : 1u));
        d.reg_dcsr_prv = q.reg_mstatus_prv;
        new_prv = kPrvM;
      } else if (s_trap) {
        d.reg_mstatus_spie = q.reg_mstatus_sie;
        d.reg_mstatus_spp = q.reg_mstatus_prv & 1u;
        d.reg_mstatus_sie = 0;
        new_prv = kPrvS;
      } else if (m_trap) {
        d.reg_mcause = t.cause;
        d.reg_mstatus_mpie = q.reg_mstatus_mie;
        d.reg_mstatus_mpp = q.reg_mstatus_prv;
        d.reg_mstatus_mie = 0;
        new_prv = kPrvM;
      }

      if (t.insn_ret) {
        uint8_t ret_prv = 0;
        if (!chisel::bit(a, 9)) {
          d.reg_mstatus_sie = q.reg_mstatus_spie;
          d.reg_mstatus_spie = 1;
          d.reg_mstatus_spp = kPrvU;
          ret_prv = q.reg_mstatus_spp;
        } else if (chisel::bit(a, 10) && chisel::bit(a, 7)) {
          ret_prv = q.reg_dcsr_prv;
          d.reg_debug = 0;
        } else {
          d.reg_mstatus_mie = q.reg_mstatus_mpie;
          d.reg_mstatus_mpie = 1;
          d.reg_mstatus_mpp = kPrvU;
          ret_prv = q.reg_mstatus_mpp;
        }
        new_prv = ret_prv;
        if (ret_prv <= kPrvS) d.reg_mstatus_mprv = 0;
      }
      d.reg_mstatus_prv = legalize_prv(new_prv);

      // WFI & Cease (CSR.scala:1025, 1157)
      const bool wfi_wake = (t.pending_interrupts != 0u) || in.io_interrupts_debug || t.exception;
      const bool wfi_set = t.insn_wfi && !t.singleStep && !q.reg_debug;
      d.reg_wfi = (!wfi_wake && (wfi_set || q.reg_wfi)) ? 1u : 0u;
      if (t.insn_cease) d.io_status_cease_r = 1;

      // FS dirty marking (CSR.scala:1203)
      if (set_fs_dirty) d.reg_mstatus_fs = 3u;

      // Basic counters (CSR.scala:451)
      if (csr_wen && cid == kMcycle) {
        d.reg_cycle = wdata;
      } else if (!chisel::bit(q.reg_mcountinhibit, 0) && !t.csr_stall) {
        d.reg_cycle = q.reg_cycle + 1ULL;
      }
      if (csr_wen && cid == kMinstret) {
        d.reg_instret = wdata;
      } else if (!chisel::bit(q.reg_mcountinhibit, 2) && in.io_retire) {
        d.reg_instret = q.reg_instret + in.io_retire;
      }

      // CSR writes to resettable registers (CSR.scala:1224)
      if (csr_wen) {
        if (cid == kMstatus) {
          d.reg_mstatus_mie = chisel::bit(wdata, 3) ? 1u : 0u;
          d.reg_mstatus_mpie = chisel::bit(wdata, 7) ? 1u : 0u;
          d.reg_mstatus_mprv = chisel::bit(wdata, 17) ? 1u : 0u;
          d.reg_mstatus_mpp = legalize_prv((wdata >> 11) & 3u);
          d.reg_mstatus_spp = chisel::bit(wdata, 8) ? 1u : 0u;
          d.reg_mstatus_spie = chisel::bit(wdata, 5) ? 1u : 0u;
          d.reg_mstatus_sie = chisel::bit(wdata, 1) ? 1u : 0u;
          d.reg_mstatus_tw = chisel::bit(wdata, 21) ? 1u : 0u;
          d.reg_mstatus_tsr = chisel::bit(wdata, 22) ? 1u : 0u;
          d.reg_mstatus_mxr = chisel::bit(wdata, 19) ? 1u : 0u;
          d.reg_mstatus_sum = chisel::bit(wdata, 18) ? 1u : 0u;
          d.reg_mstatus_tvm = chisel::bit(wdata, 20) ? 1u : 0u;
          d.reg_mstatus_fs = (wdata >> 13) & 3u;
        } else if (cid == kSstatus) {
          d.reg_mstatus_sie = chisel::bit(wdata, 1) ? 1u : 0u;
          d.reg_mstatus_spie = chisel::bit(wdata, 5) ? 1u : 0u;
          d.reg_mstatus_spp = chisel::bit(wdata, 8) ? 1u : 0u;
          d.reg_mstatus_fs = (wdata >> 13) & 3u;
          d.reg_mstatus_mxr = chisel::bit(wdata, 19) ? 1u : 0u;
          d.reg_mstatus_sum = chisel::bit(wdata, 18) ? 1u : 0u;
        } else if (cid == kDcsr) {
          d.reg_dcsr_step = chisel::bit(wdata, 2) ? 1u : 0u;
          d.reg_dcsr_ebreakm = chisel::bit(wdata, 15) ? 1u : 0u;
          d.reg_dcsr_ebreaks = chisel::bit(wdata, 13) ? 1u : 0u;
          d.reg_dcsr_ebreaku = chisel::bit(wdata, 12) ? 1u : 0u;
          d.reg_dcsr_prv = legalize_prv(wdata & 3u);
        } else if (cid == kMcause) {
          d.reg_mcause = wdata & 0x800000000000000FULL;
        } else if (cid == kMtvec) {
          d.reg_mtvec = wdata & 0xFFFFFFFFu;
        } else if (cid == kMenvcfg) {
          d.reg_menvcfg_fiom = wdata & 1u;
        } else if (cid == kSenvcfg) {
          d.reg_senvcfg_fiom = wdata & 1u;
        } else if (cid == kSatp) {
          const uint8_t mode = (wdata >> 60) & 0xFu;
          if (mode == 0u || mode == 8u) d.reg_satp_mode = mode & 8u;
        } else if (cid == kMcountinhibit) {
          d.reg_mcountinhibit = wdata & 0x1FDu;
        } else if (cid >= kMhpmevent0 && cid < kMhpmevent0 + boom_cfg::kNPerfCounters) {
          d.reg_hpmevent.at(cid - kMhpmevent0) = wdata & kHpmEventMask;
        } else if (cid == kCustom0) {
          d.reg_custom_0 = (wdata & kCustom0Mask) | (q.reg_custom_0 & ~kCustom0Mask);
        } else if (cid == kPmpcfg0) {
          for (int i = 0; i < boom_cfg::kNPMPs; ++i) {
            if (!q.reg_pmp[i].cfg_l) {
              const uint8_t b = (wdata >> (8 * i)) & 0xFFu;
              d.reg_pmp.at(i).cfg_l = (b >> 7) & 1u;
              d.reg_pmp.at(i).cfg_a = (b >> 3) & 3u;
            }
          }
        }
      }
    }

    // ---- Block 2: Unreset registers (updated even while reset == 1) ----
    d.reg_singleStepped = (t.singleStep && ((in.io_retire & 1u) || t.exception || q.reg_singleStepped)) ? 1u : 0u;

    // Trap-written unreset registers (CSR write overrides trap if simultaneous)
    if (csr_wen && cid == kDpc) {
      d.reg_dpc = wdata & (kVaddrExtMask & ~1ULL);
    } else if (dbg_trap) {
      d.reg_dpc = epc;
    }
    if (csr_wen && cid == kMepc) {
      d.reg_mepc = wdata & (kVaddrExtMask & ~1ULL);
    } else if (m_trap) {
      d.reg_mepc = epc;
    }
    if (csr_wen && cid == kMtval) {
      d.reg_mtval = wdata & kVaddrExtMask;
    } else if (m_trap) {
      d.reg_mtval = tval;
    }
    if (csr_wen && cid == kSepc) {
      d.reg_sepc = wdata & (kVaddrExtMask & ~1ULL);
    } else if (s_trap) {
      d.reg_sepc = epc;
    }
    if (csr_wen && cid == kScause) {
      d.reg_scause = wdata & 0x800000000000001FULL;
    } else if (s_trap) {
      d.reg_scause = t.cause;
    }
    if (csr_wen && cid == kStval) {
      d.reg_stval = wdata & kVaddrExtMask;
    } else if (s_trap) {
      d.reg_stval = tval;
    }

    // FP flags (CSR write overrides fcsr_flags.valid)
    if (csr_wen && (cid == kFflags || cid == kFcsr)) {
      d.reg_fflags = wdata & 0x1Fu;
    } else if (in.io_fcsr_flags_valid) {
      d.reg_fflags = q.reg_fflags | in.io_fcsr_flags_bits;
    }

    // Remaining CSR writes to unreset registers
    if (csr_wen) {
      if (cid == kDscratch0) {
        d.reg_dscratch0 = wdata;
      } else if (cid == kFrm) {
        d.reg_frm = wdata & 7u;
      } else if (cid == kFcsr) {
        d.reg_frm = (wdata >> 5) & 7u;
      } else if (cid == kMie) {
        d.reg_mie = wdata & kSupportedInt;
      } else if (cid == kSie) {
        d.reg_mie = (q.reg_mie & ~q.reg_mideleg) | (wdata & q.reg_mideleg);
      } else if (cid == kMideleg) {
        d.reg_mideleg = wdata & kDelegableInt;
      } else if (cid == kMedeleg) {
        d.reg_medeleg = wdata & kDelegableExc;
      } else if (cid == kMip) {
        const uint16_t cur_mip = (uint16_t{q.reg_mip_seip} << 9)
                               | (uint16_t{q.reg_mip_stip} << 5)
                               | (uint16_t{q.reg_mip_ssip} << 1);
        const uint16_t nm = rmw_csr(in.io_rw_cmd, cur_mip, in.io_rw_wdata & 0x3FFu) & 0x3FFu;
        d.reg_mip_seip = chisel::bit(nm, 9) ? 1u : 0u;
        d.reg_mip_stip = chisel::bit(nm, 5) ? 1u : 0u;
        d.reg_mip_ssip = chisel::bit(nm, 1) ? 1u : 0u;
      } else if (cid == kSip) {
        if (chisel::bit(q.reg_mideleg, 1)) d.reg_mip_ssip = chisel::bit(wdata, 1) ? 1u : 0u;
      } else if (cid == kMscratch) {
        d.reg_mscratch = wdata;
      } else if (cid == kMcounteren) {
        d.reg_mcounteren = wdata & kDelegableCtrs;
      } else if (cid == kScounteren) {
        d.reg_scounteren = wdata & kDelegableCtrs;
      } else if (cid == kSscratch) {
        d.reg_sscratch = wdata;
      } else if (cid == kStvec) {
        d.reg_stvec = wdata & kVaddrMask;
      } else if (cid == kSatp) {
        const uint8_t mode = (wdata >> 60) & 0xFu;
        if (mode == 0u || mode == 8u) d.reg_satp_ppn = wdata & kPpnMask;
      } else if (cid == kPmpcfg0) {
        for (int i = 0; i < boom_cfg::kNPMPs; ++i) {
          if (!q.reg_pmp[i].cfg_l) {
            const uint8_t b = (wdata >> (8 * i)) & 0xFFu;
            const uint8_t r = b & 1u;
            d.reg_pmp.at(i).cfg_x = (b >> 2) & 1u;
            d.reg_pmp.at(i).cfg_w = ((b >> 1) & 1u) & r;
            d.reg_pmp.at(i).cfg_r = r;
          }
        }
      } else if (cid >= kPmpaddr0 && cid < kPmpaddr0 + boom_cfg::kNPMPs) {
        const int i = cid - kPmpaddr0;
        const int next_i = (i + 1 < boom_cfg::kNPMPs) ? (i + 1) : (boom_cfg::kNPMPs - 1);
        const bool locked = q.reg_pmp[i].cfg_l || (q.reg_pmp[next_i].cfg_l && q.reg_pmp[next_i].cfg_a == 1u);
        if (!locked) d.reg_pmp.at(i).addr = wdata & 0x3FFFFFFFu;
      }
    }

    // HPM counters (unreset WideCounters, CSR.scala:455)
    const uint8_t hpm_inc[boom_cfg::kNPerfCounters] = {
      in.io_counters_0_inc, in.io_counters_1_inc, in.io_counters_2_inc,
      in.io_counters_3_inc, in.io_counters_4_inc, in.io_counters_5_inc
    };
    for (int i = 0; i < boom_cfg::kNPerfCounters; ++i) {
      if (csr_wen && cid == kMhpmcounter0 + i) {
        d.reg_hpmcounter.at(i) = wdata & kHpmMask;
      } else if (!chisel::bit(q.reg_mcountinhibit, kFirstHpm + i) && hpm_inc[i]) {
        d.reg_hpmcounter.at(i) = (q.reg_hpmcounter[i] + hpm_inc[i]) & kHpmMask;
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
