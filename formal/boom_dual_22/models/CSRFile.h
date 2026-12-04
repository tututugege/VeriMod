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
    // Store the writable mstatus and dcsr fields in their architectural positions.
    uint64_t reg_mstatus{}, reg_dcsr{};
    unsigned reg_prv{};
    bool reg_debug{}, reg_singleStepped{}, reg_wfi{}, reg_cease{};
    uint64_t reg_dpc{}, reg_dscratch0{};
    struct PMPReg { uint32_t addr{}; uint8_t cfg{}; };
    llmcpp::DArr<PMPReg, boom_cfg::kNPMPs> reg_pmp;
    unsigned reg_mie{}, reg_mip{}, reg_mideleg{}, reg_medeleg{};
    uint64_t reg_mepc{}, reg_mcause{}, reg_mtval{}, reg_mscratch{}, reg_mtvec{};
    uint64_t reg_sepc{}, reg_scause{}, reg_stval{}, reg_sscratch{}, reg_stvec{};
    bool reg_menvcfg{}, reg_senvcfg{};
    unsigned reg_mcounteren{}, reg_scounteren{}, reg_satp_mode{}, reg_satp_ppn{};
    unsigned reg_fflags{}, reg_frm{}, reg_mcountinhibit{};
    uint64_t reg_instret{}, reg_cycle{};
    llmcpp::DArr<uint64_t, boom_cfg::kNPerfCounters> reg_hpmevent, reg_hpmcounter;
    uint64_t reg_custom_0{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    unsigned read_mip{}, pending_interrupts{};
    uint64_t rdata{}, wdata{}, cause{};
    bool singleStep{}, csr_stall{}, fp_illegal{};
    bool insn_ret{}, insn_wfi{}, insn_cease{}, insn_break{}, exception{};
    bool trapToDebug{}, delegate{}, causeIsDebugInt{}, causeIsDebugTrigger{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // CSR.scala:391 CSRFile. State publishes registered status, PMP and event selectors;
    // ph_0 reads CSRs and selects interrupts; ph_1 decodes instructions and routes traps.
    // The elaborated core has S-mode (see sstatus/satp in CSRFile.sv), but no H-mode.
    static constexpr unsigned U = 0, S = 1, H = 2, M = 3;
    static constexpr unsigned kFirstHPM = 3, kNCtr = 32, kMaxPMPs = 16;
    static constexpr unsigned kHpmWidth = 40, kPAddrBits = 32, kPgIdxBits = 12;
    static constexpr unsigned kVAddrBits = kPgIdxBits + 9 * boom_cfg::kPgLevels;
    static constexpr unsigned kEpcBits = kVAddrBits + 1;
    static constexpr unsigned kPmpAlign = 2; // PMP.lgAlign: pmpaddr is in four-byte units
    static constexpr unsigned kPmpAddrBits = kPAddrBits - kPmpAlign;
    static constexpr unsigned kPmpCfgPerCSR = 8;
    static constexpr uint64_t kInterruptMSB = 1ull << 63;
    static constexpr unsigned kDebugCause = 14;
    static constexpr unsigned kDelegableInterrupts = (1u << 9) | (1u << 5) | (1u << 1);
    static constexpr unsigned kSupportedInterrupts = kDelegableInterrupts | (1u << 11) | (1u << 7) | (1u << 3);
    static constexpr unsigned kDelegableExceptions = 0xb15d;
    static constexpr unsigned kCounterMask = chisel::low_mask(kFirstHPM + boom_cfg::kNPerfCounters);
    static constexpr uint64_t kSIE = 1ull << 1, kMIE = 1ull << 3;
    static constexpr uint64_t kSPIE = 1ull << 5, kMPIE = 1ull << 7, kSPP = 1ull << 8;
    static constexpr uint64_t kMPP = 3ull << 11, kFS = 3ull << 13, kMPRV = 1ull << 17;
    static constexpr uint64_t kSUM = 1ull << 18, kMXR = 1ull << 19;
    static constexpr uint64_t kTVM = 1ull << 20, kTW = 1ull << 21, kTSR = 1ull << 22;
    static constexpr uint64_t kSStatusMask = kMXR | kSUM | kFS | kSPP | kSPIE | kSIE;
    static constexpr uint64_t kMStatusMask = kSStatusMask | kTSR | kTW | kTVM | kMPRV | kMPP | kMPIE | kMIE;
    static constexpr uint64_t kDcsrMask = 0xb007, kDcsrCause = 7ull << 6;
    static constexpr uint64_t kMisa = 0x800000000014112dull;

    // PMP.scala: PMP.maskMatch: the low run of ones encodes the NAPOT extent.
    LLMCPP_HELPER void pmp_outputs(const Q::PMPReg& pmp, uint8_t& l, uint8_t& a,
                                   uint8_t& x, uint8_t& w, uint8_t& r,
                                   uint32_t& addr, uint32_t& mask) {
      l = chisel::bit(pmp.cfg, 7);
      a = (pmp.cfg >> 3) & 3;
      x = chisel::bit(pmp.cfg, 2);
      w = chisel::bit(pmp.cfg, 1);
      r = chisel::bit(pmp.cfg, 0);
      addr = pmp.addr;
      const uint32_t napot = ((pmp.addr << 1) | (a & 1) | ((boom_cfg::kPmpGranularity - 1) >> kPmpAlign))
                             & chisel::low_mask(kPmpAddrBits);
      mask = ((napot & ~(napot + 1)) << kPmpAlign) | chisel::low_mask(kPmpAlign);
    }

    // CSR.scala:601 Interrupt pending bits, global enables and priority.
    LLMCPP_HELPER unsigned chooseInterrupt(unsigned mask) {
      static constexpr unsigned priority[] = {11, 3, 7, 9, 1, 5};
      for (unsigned cause : priority) if (chisel::bit(mask, cause)) return cause;
      return 4;
    }
    LLMCPP_HELPER void interrupts(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
      t.read_mip = q.reg_mip | (in.io_interrupts_meip << 11) | (in.io_interrupts_seip << 9)
                   | (in.io_interrupts_mtip << 7) | (in.io_interrupts_msip << 3);
      t.pending_interrupts = t.read_mip & q.reg_mie;
      const unsigned m_interrupts = (q.reg_prv <= S || (q.reg_mstatus & kMIE))
                                  ? t.pending_interrupts & ~q.reg_mideleg : 0;
      const unsigned s_interrupts = (q.reg_prv == U || (q.reg_prv == S && (q.reg_mstatus & kSIE)))
                                  ? t.pending_interrupts & q.reg_mideleg : 0;
      out.io_interrupt = !q.reg_debug && !q.reg_cease && (q.reg_singleStepped ||
                         (!t.singleStep && (in.io_interrupts_debug || m_interrupts || s_interrupts)));
      const unsigned which = in.io_interrupts_debug ? kDebugCause : chooseInterrupt(m_interrupts ? m_interrupts : s_interrupts);
      out.io_interrupt_cause = kInterruptMSB | which;
    }

    // CSR.scala:649 Read map and CSR-specific sign extension/alignment.
    LLMCPP_HELPER uint64_t sext(uint64_t value, unsigned width) {
      return value | (chisel::bit(value, width - 1) ? ~chisel::low_mask(width) : 0);
    }
    LLMCPP_HELPER uint64_t formTVec(uint64_t value) {
      return value & ~(chisel::bit(value, 0) ? 0xfeull : 2ull);
    }
    LLMCPP_HELPER uint64_t formEPC(uint64_t value) {
      return value & (chisel::low_mask(kEpcBits) & ~(boom_cfg::kUseCompressed ? 1ull : 3ull));
    }
    LLMCPP_HELPER bool in_range(unsigned addr, unsigned first, unsigned last) {
      return addr >= first && addr <= last;
    }
    LLMCPP_HELPER uint64_t readCSR(unsigned addr, const In_0& in, const Q& q, const Tmp& t) {
      const uint64_t sd = (q.reg_mstatus & kFS) == kFS ? kInterruptMSB : 0;
      const uint64_t uxl = 2ull << 32;
      switch (addr) {
        // Minimized read/write decoding aliases 0 to fflags and 0x101–0x103 to sstatus.
        case 0x000: case 0x001: return q.reg_fflags;
        case 0x002: return q.reg_frm;
        case 0x003: return (q.reg_frm << 5) | q.reg_fflags;
        case 0x100: case 0x101: case 0x102: case 0x103: return sd | uxl | (q.reg_mstatus & kSStatusMask);
        case 0x104: return q.reg_mie & q.reg_mideleg;
        case 0x105: return sext(formTVec(q.reg_stvec), kVAddrBits);
        case 0x106: return q.reg_scounteren;
        case 0x10a: return q.reg_senvcfg;
        case 0x140: return q.reg_sscratch;
        case 0x141: return sext(q.reg_sepc, kEpcBits);
        case 0x142: return q.reg_scause;
        case 0x143: return sext(q.reg_stval, kEpcBits);
        case 0x144: return t.read_mip & q.reg_mideleg;
        case 0x180: return (uint64_t{q.reg_satp_mode} << 60) | q.reg_satp_ppn;
        case 0x300: return sd | (2ull << 34) | uxl | q.reg_mstatus;
        case 0x301: return kMisa;
        case 0x302: return q.reg_medeleg;
        case 0x303: return q.reg_mideleg;
        case 0x304: return q.reg_mie;
        case 0x305: return formTVec(q.reg_mtvec);
        case 0x306: return q.reg_mcounteren;
        case 0x30a: return q.reg_menvcfg;
        case 0x320: return q.reg_mcountinhibit;
        case 0x340: return q.reg_mscratch;
        case 0x341: return sext(q.reg_mepc, kEpcBits);
        case 0x342: return q.reg_mcause;
        case 0x343: return sext(q.reg_mtval, kEpcBits);
        case 0x344: return t.read_mip;
        case 0x3a0: case 0x3a2: {
          uint64_t cfg = 0;
          const unsigned base = (addr - 0x3a0) / 2 * kPmpCfgPerCSR;
          for (unsigned i = 0; i < kPmpCfgPerCSR && base + i < boom_cfg::kNPMPs; ++i)
            cfg |= uint64_t{q.reg_pmp[base + i].cfg} << (i * 8);
          return cfg;
        }
        case 0x7b0: return (4ull << 28) | q.reg_dcsr;
        case 0x7b1: return sext(q.reg_dpc, kEpcBits);
        case 0x7b2: return q.reg_dscratch0;
        case 0x7c1: return q.reg_custom_0;
        case 0xb00: case 0xc00: return q.reg_cycle;
        case 0xb02: case 0xc02: return q.reg_instret;
        case 0xf12: return 2;
        case 0xf14: return in.io_hartid;
        default:
          if (in_range(addr, 0x323, 0x322 + boom_cfg::kNPerfCounters)) return q.reg_hpmevent[addr - 0x323];
          if (in_range(addr, 0xb03, 0xb02 + boom_cfg::kNPerfCounters)) return q.reg_hpmcounter[addr - 0xb03];
          if (in_range(addr, 0xc03, 0xc02 + boom_cfg::kNPerfCounters)) return q.reg_hpmcounter[addr - 0xc03];
          if (in_range(addr, 0x3b0, 0x3af + boom_cfg::kNPMPs)) return q.reg_pmp[addr - 0x3b0].addr;
          return 0;
      }
    }

    // CSR.scala:877 DecodeLogic is minimized using just the supported system instructions.
    // These predicates also preserve its defined output on non-system encodings.
    LLMCPP_HELPER bool is_ret(unsigned addr) {
      return (addr & 0xc00) == 0x400 || (addr & 0xdfc) == 0x100;
    }
    LLMCPP_HELPER bool csr_exists(unsigned addr) {
      if (in_range(addr, 0x323, 0x33f) || in_range(addr, 0xb02, 0xb1f) ||
          in_range(addr, 0xc02, 0xc1f) || in_range(addr, 0x3b0, 0x3af + kMaxPMPs) ||
          in_range(addr, 0x7a0, 0x7a3) || in_range(addr, 0x7b0, 0x7b2) ||
          in_range(addr, 0x300, 0x306) || in_range(addr, 0x340, 0x344) ||
          in_range(addr, 0x140, 0x144) || in_range(addr, 0xf11, 0xf15)) return true;
      switch (addr) {
        case 0x001: case 0x002: case 0x003: case 0x100: case 0x104: case 0x105:
        case 0x106: case 0x10a: case 0x180: case 0x30a: case 0x320: case 0x3a0:
        case 0x3a2: case 0x7c1: case 0xb00: case 0xc00: return true;
        default: return false;
      }
    }
    // CSR.scala:898 Decode legality and serialization, once per decode lane.
    LLMCPP_HELPER void decode(uint32_t inst, const Q& q, const Tmp& t, uint8_t& read_illegal,
                              uint8_t& system_illegal, uint8_t& write_flush, uint8_t& write_illegal) {
      const unsigned addr = inst >> boom::CSR_ADDR_LSB;
      const bool csr_addr_legal = q.reg_prv >= ((addr >> 8) & 3);
      const bool allow_sfence = q.reg_prv > S || !(q.reg_mstatus & kTVM);
      const bool is_counter = in_range(addr, 0xc00, 0xc1f) || in_range(addr, 0xc80, 0xc9f);
      const bool allow_counter = (q.reg_prv > S || chisel::bit(q.reg_mcounteren, addr & 31)) &&
                                 (q.reg_prv >= S || chisel::bit(q.reg_scounteren, addr & 31));
      const bool debug_csr = (addr & 0xfbc) == 0x7b0;
      read_illegal = !csr_addr_legal || !csr_exists(addr) ||
                     ((addr == 0x180 || addr == 0x680) && !allow_sfence) ||
                     (is_counter && !allow_counter) || (debug_csr && !q.reg_debug) ||
                     (addr < 0x100 && t.fp_illegal);
      write_illegal = (addr >> 10) == 3;
      write_flush = !in_range(addr | 0x300, 0x340, 0x343);
      const bool ret = (addr & 0xc00) == 0x400 || ((addr & 0xdfc) == 0x100 && (inst & 1));
      const bool wfi = (addr & 0xffc) == 0x104;
      const bool sfence = (inst & 0xfe0003ff) == 0x12000073;
      system_illegal = !csr_addr_legal || (wfi && q.reg_prv <= S && (q.reg_mstatus & kTW)) ||
                       (ret && ((q.reg_prv <= S && (q.reg_mstatus & kTSR)) ||
                                ((addr & 0x480) == 0x480 && !q.reg_debug))) ||
                       (sfence && !allow_sfence);
    }

    // CSR.scala:959 Trap cause, privilege delegation and vector selection.
    LLMCPP_HELPER bool debug_return(unsigned addr) { return (addr & 0x480) == 0x480; }
    LLMCPP_HELPER uint64_t trap_vector(const In_1& in, const Q& q, Tmp& t) {
      const unsigned addr = in.io_rw_addr;
      const bool system_insn = in.io_rw_cmd == 4;
      const bool insn_call = system_insn && addr == 0;
      t.insn_break = system_insn && addr == 1;
      t.insn_ret = system_insn && is_ret(addr);
      t.insn_wfi = system_insn && (addr & 0xffc) == 0x104;
      t.insn_cease = system_insn && (addr & 0xffc) == 0x304;
      t.exception = insn_call || t.insn_break || in.io_exception;
      t.cause = insn_call ? 8 + q.reg_prv : t.insn_break ? 3 : in.io_cause;
      const bool intr = chisel::bit(t.cause, 63);
      const unsigned cause_lsbs = t.cause & 0xff;
      t.causeIsDebugInt = intr && cause_lsbs == kDebugCause;
      t.causeIsDebugTrigger = !intr && cause_lsbs == kDebugCause;
      const bool ebreak_enabled = chisel::bit(q.reg_dcsr, 12 + q.reg_prv);
      t.trapToDebug = q.reg_singleStepped || t.causeIsDebugInt || t.causeIsDebugTrigger ||
                      (t.insn_break && ebreak_enabled) || q.reg_debug;
      t.delegate = q.reg_prv <= S && chisel::bit(intr ? q.reg_mideleg : q.reg_medeleg, t.cause & 63);
      if (t.insn_ret) {
        if (!chisel::bit(addr, 9)) return q.reg_sepc;
        return debug_return(addr) ? q.reg_dpc : q.reg_mepc;
      }
      if (t.trapToDebug) return q.reg_debug && !t.insn_break ? 0x808 : 0x800;
      const uint64_t base = t.delegate ? sext(formTVec(q.reg_stvec), kVAddrBits) : formTVec(q.reg_mtvec);
      const uint64_t vector = (base & 1) && intr && cause_lsbs < 64 ? (base & ~0xffull) | (cause_lsbs << 2) : base & ~3ull;
      return vector & chisel::low_mask(kEpcBits);
    }

    // CSR.scala:1022 WFI, single step and trap/return state transitions.
    LLMCPP_HELPER unsigned legalizePrivilege(unsigned prv) { return prv == H ? U : prv; }
    LLMCPP_HELPER void take_trap(const In& in, const Q& q, const Tmp& t, D& d, uint64_t status) {
      const uint64_t epc = formEPC(in.io_pc);
      const uint64_t tval = t.insn_break ? epc : in.io_tval;
      if (t.trapToDebug) {
        if (q.reg_debug) return;
        d.reg_debug = true;
        d.reg_prv = M;
        d.reg_dpc = epc;
        const uint64_t cause = q.reg_singleStepped ? 4 : t.causeIsDebugInt ? 3 : t.causeIsDebugTrigger ? 2 : 1;
        d.reg_dcsr = (q.reg_dcsr & ~(kDcsrCause | 3ull)) | (cause << 6) | q.reg_prv;
      } else if (t.delegate) {
        d.reg_prv = S;
        d.reg_sepc = epc;
        d.reg_scause = t.cause;
        d.reg_stval = tval;
        d.reg_mstatus = (status & ~(kSPP | kSPIE | kSIE)) |
                        (q.reg_prv == S ? kSPP : 0) | ((status & kSIE) ? kSPIE : 0);
      } else {
        d.reg_prv = M;
        d.reg_mepc = epc;
        d.reg_mcause = t.cause;
        d.reg_mtval = tval;
        d.reg_mstatus = (status & ~(kMPP | kMPIE | kMIE)) |
                        (uint64_t{q.reg_prv} << 11) | ((status & kMIE) ? kMPIE : 0);
      }
    }
    // CSR.scala:1125 Return restores the saved IE and privilege stack.
    LLMCPP_HELPER void return_from_trap(unsigned addr, const Q& q, D& d, uint64_t status) {
      uint64_t next = status;
      unsigned ret_prv;
      if (!chisel::bit(addr, 9)) {
        ret_prv = (status & kSPP) ? S : U;
        next = (status & ~(kSIE | kSPP)) | kSPIE | ((status & kSPIE) ? kSIE : 0);
      } else if (debug_return(addr)) {
        ret_prv = q.reg_dcsr & 3;
        d.reg_debug = false;
      } else {
        ret_prv = (status & kMPP) >> 11;
        next = (status & ~(kMIE | kMPP)) | kMPIE | ((status & kMPIE) ? kMIE : 0);
      }
      d.reg_prv = legalizePrivilege(ret_prv);
      d.reg_mstatus = ret_prv <= S ? next & ~kMPRV : next;
    }

    // CSR.scala:585 Counter increments; CSR.scala:1303 writes override increments.
    LLMCPP_HELPER void counters(const In& in, const Q& q, const Tmp& t, D& d, unsigned write_addr) {
      if (in.reset) {
        d.reg_cycle = 0;
        d.reg_instret = 0;
      } else {
        if (write_addr == 0xb00) d.reg_cycle = t.wdata;
        else if (!t.csr_stall && !(q.reg_mcountinhibit & 1)) d.reg_cycle = q.reg_cycle + 1;
        if (write_addr == 0xb02) d.reg_instret = t.wdata;
        else if (in.io_retire && !(q.reg_mcountinhibit & 4)) d.reg_instret = q.reg_instret + in.io_retire;
      }
      const unsigned inc[] = {in.io_counters_0_inc, in.io_counters_1_inc, in.io_counters_2_inc,
                              in.io_counters_3_inc, in.io_counters_4_inc, in.io_counters_5_inc};
      for (unsigned i = 0; i < boom_cfg::kNPerfCounters; ++i) {
        if (write_addr == 0xb03 + i) d.reg_hpmcounter.at(i) = t.wdata & chisel::low_mask(kHpmWidth);
        else if (inc[i] && !chisel::bit(q.reg_mcountinhibit, kFirstHPM + i))
          d.reg_hpmcounter.at(i) = (q.reg_hpmcounter[i] + inc[i]) & chisel::low_mask(kHpmWidth);
        if (in.reset) d.reg_hpmevent.at(i) = 0;
        else if (write_addr == 0x323 + i) d.reg_hpmevent.at(i) = t.wdata & 0x3f03;
      }
    }

    // CSR.scala:1655 The pending interrupt CSR uses the stored bits, not the pin levels.
    LLMCPP_HELPER uint64_t readModifyWriteCSR(unsigned cmd, uint64_t rdata, uint64_t wdata) {
      return ((chisel::bit(cmd, 1) ? rdata : 0) | wdata) & ~((cmd & 3) == 3 ? wdata : 0);
    }
    // CSR.scala:1224 Architectural CSR writes; reserved and unimplemented bits are masked.
    LLMCPP_HELPER void writeCSR(const In& in, const Q& q, const Tmp& t, D& d, unsigned addr) {
      const uint64_t wdata = t.wdata;
      switch (addr) {
        case 0x000: case 0x001: d.reg_fflags = wdata & 31; break;
        case 0x002: d.reg_frm = wdata & 7; break;
        case 0x003: d.reg_fflags = wdata & 31; d.reg_frm = (wdata >> 5) & 7; break;
        case 0x100: case 0x101: case 0x102: case 0x103: d.reg_mstatus = (q.reg_mstatus & ~kSStatusMask) | (wdata & kSStatusMask); break;
        case 0x104: d.reg_mie = (q.reg_mie & ~q.reg_mideleg) | (wdata & q.reg_mideleg); break;
        case 0x105: d.reg_stvec = wdata & chisel::low_mask(kVAddrBits); break;
        case 0x106: d.reg_scounteren = wdata & kCounterMask; break;
        case 0x10a: d.reg_senvcfg = wdata & 1; break;
        case 0x140: d.reg_sscratch = wdata; break;
        case 0x141: d.reg_sepc = formEPC(wdata); break;
        case 0x142: d.reg_scause = wdata & (kInterruptMSB | 31); break;
        case 0x143: d.reg_stval = wdata & chisel::low_mask(kEpcBits); break;
        case 0x144: {
          const unsigned ssip = 1u << 1;
          d.reg_mip = (q.reg_mip & ~(q.reg_mideleg & ssip)) | (wdata & q.reg_mideleg & ssip);
          break;
        }
        case 0x180: {
          const unsigned mode = wdata >> 60;
          if (mode == 0 || in_range(mode, 8, 5 + boom_cfg::kPgLevels)) {
            d.reg_satp_mode = mode;
            d.reg_satp_ppn = wdata & chisel::low_mask(kPAddrBits - kPgIdxBits);
          }
          break;
        }
        case 0x300:
          d.reg_mstatus = (wdata & (kMStatusMask & ~kMPP)) | (uint64_t{legalizePrivilege((wdata >> 11) & 3)} << 11);
          break;
        case 0x302: d.reg_medeleg = wdata & kDelegableExceptions; break;
        case 0x303: d.reg_mideleg = wdata & kDelegableInterrupts; break;
        case 0x304: d.reg_mie = wdata & kSupportedInterrupts; break;
        case 0x305: d.reg_mtvec = wdata & chisel::low_mask(kPAddrBits); break;
        case 0x306: d.reg_mcounteren = wdata & kCounterMask; break;
        case 0x30a: d.reg_menvcfg = wdata & 1; break;
        case 0x320: d.reg_mcountinhibit = wdata & (kCounterMask & ~2u); break;
        case 0x340: d.reg_mscratch = wdata; break;
        case 0x341: d.reg_mepc = formEPC(wdata); break;
        case 0x342: d.reg_mcause = wdata & (kInterruptMSB | 15); break;
        case 0x343: d.reg_mtval = wdata & chisel::low_mask(kEpcBits); break;
        case 0x344: d.reg_mip = readModifyWriteCSR(in.io_rw_cmd, q.reg_mip, in.io_rw_wdata) & kDelegableInterrupts; break;
        case 0x7b0: d.reg_dcsr = (q.reg_dcsr & kDcsrCause) | (wdata & (kDcsrMask & ~3ull)) | legalizePrivilege(wdata & 3); break;
        case 0x7b1: d.reg_dpc = formEPC(wdata); break;
        case 0x7b2: d.reg_dscratch0 = wdata; break;
        case 0x7c1: d.reg_custom_0 = wdata & 8; break;
        default: break;
      }
    }
    // CSR.scala:1490 PMP configuration bytes and locked TOR predecessor rule.
    LLMCPP_HELPER void write_pmp(const In& in, const Q& q, const Tmp& t, D& d, unsigned addr) {
      if (addr == 0x3a0 || addr == 0x3a2) {
        const unsigned base = (addr - 0x3a0) / 2 * kPmpCfgPerCSR;
        for (unsigned i = 0; i < kPmpCfgPerCSR && base + i < boom_cfg::kNPMPs; ++i) {
          if (q.reg_pmp[base + i].cfg & 0x80) continue;
          unsigned cfg = (t.wdata >> (i * 8)) & (in.reset ? 7 : 0x9f);
          if (!(cfg & 1)) cfg &= ~2u;
          d.reg_pmp.at(base + i).cfg = cfg;
        }
      }
      if (in_range(addr, 0x3b0, 0x3af + boom_cfg::kNPMPs)) {
        const unsigned i = addr - 0x3b0;
        const bool locked = q.reg_pmp[i].cfg & 0x80;
        const bool next_tor_locked = i + 1 < boom_cfg::kNPMPs && (q.reg_pmp[i + 1].cfg & 0x98) == 0x88;
        if (!locked && !next_tor_locked) d.reg_pmp.at(i).addr = t.wdata & chisel::low_mask(kPmpAddrBits);
      }
      if (in.reset) for (unsigned i = 0; i < boom_cfg::kNPMPs; ++i) {
        const unsigned base = i / kPmpCfgPerCSR * kPmpCfgPerCSR;
        const bool write_cfg = addr == 0x3a0 + 2 * base / kPmpCfgPerCSR && !(q.reg_pmp[i].cfg & 0x80);
        if (!write_cfg && (q.reg_pmp[i].cfg & 0x98)) d.reg_pmp.at(i).cfg = q.reg_pmp[i].cfg & 7;
      }
    }
    // CSR.scala:405 Reset only initialized registers; other state retains its RTL update rules.
    LLMCPP_HELPER void reset_csrs(D& d) {
      d.reg_prv = M;
      d.reg_mstatus = uint64_t{M} << 11;
      d.reg_dcsr = M;
      d.reg_debug = false;
      d.reg_wfi = false;
      d.reg_cease = false;
      d.reg_mcause = 0;
      d.reg_mtvec = 0;
      d.reg_menvcfg = false;
      d.reg_senvcfg = false;
      d.reg_satp_mode = 0;
      d.reg_mcountinhibit = 0;
      d.reg_custom_0 = 0;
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
    t.singleStep = chisel::bit(q.reg_dcsr, 2) && !q.reg_debug;
    t.csr_stall = q.reg_wfi || q.reg_cease;
    t.fp_illegal = !(q.reg_mstatus & kFS);
    out.io_singleStep = t.singleStep;
    out.io_csr_stall = t.csr_stall;
    out.io_decode_0_fp_illegal = t.fp_illegal;
    out.io_decode_1_fp_illegal = t.fp_illegal;
    out.io_status_debug = q.reg_debug;
    out.io_status_prv = q.reg_prv;
    out.io_status_dprv = (q.reg_mstatus & kMPRV) && !q.reg_debug ? (q.reg_mstatus & kMPP) >> 11 : q.reg_prv;
    out.io_status_mxr = (q.reg_mstatus & kMXR) != 0;
    out.io_status_sum = (q.reg_mstatus & kSUM) != 0;
    out.io_ptbr_mode = q.reg_satp_mode;
    out.io_ptbr_ppn = q.reg_satp_ppn;
    out.io_customCSRs_0_value = q.reg_custom_0;
    out.io_fcsr_rm = q.reg_frm;
    out.io_counters_0_eventSel = q.reg_hpmevent[0];
    out.io_counters_1_eventSel = q.reg_hpmevent[1];
    out.io_counters_2_eventSel = q.reg_hpmevent[2];
    out.io_counters_3_eventSel = q.reg_hpmevent[3];
    out.io_counters_4_eventSel = q.reg_hpmevent[4];
    out.io_counters_5_eventSel = q.reg_hpmevent[5];
    pmp_outputs(q.reg_pmp[0], out.io_pmp_0_cfg_l, out.io_pmp_0_cfg_a, out.io_pmp_0_cfg_x,
                out.io_pmp_0_cfg_w, out.io_pmp_0_cfg_r, out.io_pmp_0_addr, out.io_pmp_0_mask);
    pmp_outputs(q.reg_pmp[1], out.io_pmp_1_cfg_l, out.io_pmp_1_cfg_a, out.io_pmp_1_cfg_x,
                out.io_pmp_1_cfg_w, out.io_pmp_1_cfg_r, out.io_pmp_1_addr, out.io_pmp_1_mask);
    pmp_outputs(q.reg_pmp[2], out.io_pmp_2_cfg_l, out.io_pmp_2_cfg_a, out.io_pmp_2_cfg_x,
                out.io_pmp_2_cfg_w, out.io_pmp_2_cfg_r, out.io_pmp_2_addr, out.io_pmp_2_mask);
    pmp_outputs(q.reg_pmp[3], out.io_pmp_3_cfg_l, out.io_pmp_3_cfg_a, out.io_pmp_3_cfg_x,
                out.io_pmp_3_cfg_w, out.io_pmp_3_cfg_r, out.io_pmp_3_addr, out.io_pmp_3_mask);
    pmp_outputs(q.reg_pmp[4], out.io_pmp_4_cfg_l, out.io_pmp_4_cfg_a, out.io_pmp_4_cfg_x,
                out.io_pmp_4_cfg_w, out.io_pmp_4_cfg_r, out.io_pmp_4_addr, out.io_pmp_4_mask);
    pmp_outputs(q.reg_pmp[5], out.io_pmp_5_cfg_l, out.io_pmp_5_cfg_a, out.io_pmp_5_cfg_x,
                out.io_pmp_5_cfg_w, out.io_pmp_5_cfg_r, out.io_pmp_5_addr, out.io_pmp_5_mask);
    pmp_outputs(q.reg_pmp[6], out.io_pmp_6_cfg_l, out.io_pmp_6_cfg_a, out.io_pmp_6_cfg_x,
                out.io_pmp_6_cfg_w, out.io_pmp_6_cfg_r, out.io_pmp_6_addr, out.io_pmp_6_mask);
    pmp_outputs(q.reg_pmp[7], out.io_pmp_7_cfg_l, out.io_pmp_7_cfg_a, out.io_pmp_7_cfg_x,
                out.io_pmp_7_cfg_w, out.io_pmp_7_cfg_r, out.io_pmp_7_addr, out.io_pmp_7_mask);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 3 outputs:
    //   io_interrupt io_interrupt_cause io_rw_rdata
    //   inputs that become readable at this phase (18):
    //     io_cause io_counters_0_inc io_counters_1_inc io_counters_2_inc io_counters_3_inc io_counters_4_inc
    //     io_counters_5_inc io_exception io_hartid io_interrupts_debug io_interrupts_meip io_interrupts_msip
    //     io_interrupts_mtip io_interrupts_seip io_retire io_rw_addr io_tval reset
    interrupts(in, q, t, out);
    t.rdata = readCSR(in.io_rw_addr, in, q, t);
    out.io_rw_rdata = t.rdata;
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
    decode(in.io_decode_0_inst, q, t, out.io_decode_0_read_illegal, out.io_decode_0_system_illegal,
           out.io_decode_0_write_flush, out.io_decode_0_write_illegal);
    decode(in.io_decode_1_inst, q, t, out.io_decode_1_read_illegal, out.io_decode_1_system_illegal,
           out.io_decode_1_write_flush, out.io_decode_1_write_illegal);
    out.io_evec = trap_vector(in, q, t);
    if (in.io_rw_cmd >= 5) t.wdata = readModifyWriteCSR(in.io_rw_cmd, t.rdata, in.io_rw_wdata);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const unsigned addr = in.io_rw_cmd >= 5 ? in.io_rw_addr : 0x1000;
    const bool wfi = !(t.pending_interrupts || in.io_interrupts_debug || t.exception) &&
                     (q.reg_wfi || (t.insn_wfi && !t.singleStep && !q.reg_debug));
    if (wfi != q.reg_wfi) d.reg_wfi = wfi;
    if (t.insn_cease) d.reg_cease = true;
    const bool stepped = t.singleStep && (q.reg_singleStepped || (in.io_retire & 1) || t.exception);
    if (stepped != q.reg_singleStepped) d.reg_singleStepped = stepped;
    const bool set_fs_dirty = in.io_set_fs_dirty || in.io_fcsr_flags_valid || addr <= 3;
    const uint64_t status = q.reg_mstatus | (set_fs_dirty ? kFS : 0);
    if (status != q.reg_mstatus) d.reg_mstatus = status;
    if (t.exception) take_trap(in, q, t, d, status);
    if (t.insn_ret) return_from_trap(in.io_rw_addr, q, d, status);

    if (in.io_fcsr_flags_valid) d.reg_fflags = q.reg_fflags | in.io_fcsr_flags_bits;
    if (addr != 0x1000) writeCSR(in, q, t, d, addr);
    write_pmp(in, q, t, d, addr);
    counters(in, q, t, d, addr);
    if (in.reset) reset_csrs(d);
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
