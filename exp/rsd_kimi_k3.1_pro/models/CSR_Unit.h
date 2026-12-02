// CSR_Unit model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module CSR_Unit, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/CSR_Unit_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/CSR_Unit_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/CSR_Unit_io.h"
struct CSR_Unit {
  using In = CSR_Unit_In; using Out = CSR_Unit_Out; using Care = CSR_Unit_Care; using Out_S = CSR_Unit_Out_S;
  using In_0 = CSR_Unit_In_0; using Out_0 = CSR_Unit_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      llmcpp::BV<832> csrReg{};       // architectural CSR body, including effective MIP
      uint32_t mipReg{};              // software-writable pending bits
      uint8_t regRetireNum{};
      uint8_t minstretWritePending{};
      uint8_t privilegeLevel{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint32_t rv{};
      uint32_t mepc{};
      uint32_t sepc{};
      uint32_t trapValue{};
      uint32_t mipWired{};
      uint8_t csrImplemented{};
      uint8_t excptPrivilegeLevel{};
      uint8_t returnPrivilegeLevel{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // CSR_Unit and CSR_UnitTypes: phase state publishes registered CSRs; phase 0 reads CSRs
    // and selects recovery targets; ph_next applies counters, traps, returns and CSR writes.
    using CSR = CSR_Unit_io::port_csrWholeOut_t;
    using MSTATUS = rsd::pk::CSR_MSTATUS_Path;
    using MSTATUSH = rsd::pk::CSR_MSTATUSH_Path;
    using SSTATUS = rsd::pk::CSR_SSTATUS_Path;
    using MISA = rsd::pk::CSR_MISA_Path;
    using MIP = rsd::pk::CSR_MIP_Path;
    using MIE = rsd::pk::CSR_MIE_Path;
    using MIDELEG = rsd::pk::CSR_MIDELEG_Path;
    using XTVEC = rsd::pk::CSR_XTVEC_Path;
    using MSECCFG = rsd::pk::CSR_MSECCFG_Path;
    using ENVCFG = rsd::pk::CSR_ENVCFG_Path;
    using FCSR = rsd::pk::CSR_FCSR_Path;
    enum : uint8_t {
      PRIVILEGE_LEVEL_U = 0, PRIVILEGE_LEVEL_S = 1, PRIVILEGE_LEVEL_M = 3,
      FP_STATE_OFF = 0, FP_STATE_DIRTY = 3, LP_NOT_EXPECTED = 0,
      EXEC_STATE_TRAP_ECALL = 4, EXEC_STATE_TRAP_EBREAK = 5,
      EXEC_STATE_TRAP_SRET = 6, EXEC_STATE_TRAP_MRET = 7,
      EXEC_STATE_FAULT_LOAD_MISALIGNED = 8, EXEC_STATE_FAULT_LOAD_VIOLATION = 9,
      EXEC_STATE_FAULT_STORE_MISALIGNED = 10, EXEC_STATE_FAULT_STORE_VIOLATION = 11,
      EXEC_STATE_FAULT_INSN_ILLEGAL = 12, EXEC_STATE_FAULT_INSN_VIOLATION = 13,
      EXEC_STATE_FAULT_INSN_MISALIGNED = 14, EXEC_STATE_FAULT_LPAD = 17,
      CSR_WRITE = 1, CSR_SET = 2, CSR_CLEAR = 3
    };

    // Privileged/CSR_Unit.sv:44 architectural reset value (FP pipe enabled).
    LLMCPP_HELPER inline llmcpp::BV<832> GetCSRResetValue() {
      llmcpp::BV<832> value{};
      CSR::set_misa_MXL(value, 1); // ENCODED_XLEN_32
      CSR::set_misa_EXTENSIONS_I(value, 1);
      CSR::set_misa_EXTENSIONS_M(value, 1);
      CSR::set_misa_EXTENSIONS_A(value, 1);
      CSR::set_misa_EXTENSIONS_F(value, 1);
      CSR::set_misa_EXTENSIONS_U(value, 1);
      CSR::set_misa_EXTENSIONS_S(value, 1);
      return value;
    }

    // Privileged/CSR_Unit.sv:60 supported privilege levels for WARL MPP.
    LLMCPP_HELPER inline bool IsSupportedPrivilegeLevel(uint8_t level, uint32_t misa) {
      return level == PRIVILEGE_LEVEL_M ||
             (MISA::EXTENSIONS_S(misa) && level == PRIVILEGE_LEVEL_S) ||
             (MISA::EXTENSIONS_U(misa) && level == PRIVILEGE_LEVEL_U);
    }

    // Privileged/CSR_UnitTypes.sv:109 supervisor previous privilege conversions.
    LLMCPP_HELPER inline uint8_t ToPrivilegeLevelFromSPP(uint8_t spp) {
      return spp ? PRIVILEGE_LEVEL_S : PRIVILEGE_LEVEL_U;
    }
    LLMCPP_HELPER inline uint8_t ToSPP_FromPrivilegeLevel(uint8_t level) {
      return level == PRIVILEGE_LEVEL_S;
    }

    // Privileged/CSR_UnitTypes.sv:241 map an execution state to its trap cause.
    LLMCPP_HELPER inline uint8_t ToTrapCodeFromExecState(uint8_t state, uint8_t priv) {
      switch (state) {
        case EXEC_STATE_TRAP_ECALL:
          return priv == PRIVILEGE_LEVEL_U ? 8 : priv == PRIVILEGE_LEVEL_S ? 9 :
                 priv == PRIVILEGE_LEVEL_M ? 11 : 14;
        case EXEC_STATE_TRAP_EBREAK: return 3;
        case EXEC_STATE_FAULT_LOAD_MISALIGNED: return 4;
        case EXEC_STATE_FAULT_LOAD_VIOLATION: return 5;
        case EXEC_STATE_FAULT_STORE_MISALIGNED: return 6;
        case EXEC_STATE_FAULT_STORE_VIOLATION: return 7;
        case EXEC_STATE_FAULT_INSN_ILLEGAL: return 2;
        case EXEC_STATE_FAULT_INSN_VIOLATION: return 1;
        case EXEC_STATE_FAULT_INSN_MISALIGNED: return 0;
        case EXEC_STATE_FAULT_LPAD: return 18;
        default: return 14;
      }
    }

    // Privileged/CSR_UnitTypes.sv:390 Zicfilp is enabled in this configuration.
    LLMCPP_HELPER inline bool IsLandingPadEnabled(const Q& q, uint8_t level) {
      switch (level) {
        case PRIVILEGE_LEVEL_M: return CSR::mseccfg_MLPE(q.csrReg);
        case PRIVILEGE_LEVEL_S:
          return CSR::misa_EXTENSIONS_S(q.csrReg) && CSR::menvcfg_LPE(q.csrReg);
        case PRIVILEGE_LEVEL_U:
          return CSR::misa_EXTENSIONS_U(q.csrReg) &&
                 (CSR::misa_EXTENSIONS_S(q.csrReg) ? CSR::senvcfg_LPE(q.csrReg) : CSR::menvcfg_LPE(q.csrReg));
        default: return false;
      }
    }

    // Privileged/CSR_UnitTypes.sv:82 construct the supervisor status view.
    LLMCPP_HELPER inline uint32_t ToSstatusFromMstatus(uint32_t mstatus) {
      uint32_t value = 0;
      SSTATUS::set_SD(value, MSTATUS::FS(mstatus) == FP_STATE_DIRTY);
      SSTATUS::set_FS(value, MSTATUS::FS(mstatus));
      SSTATUS::set_SPELP(value, MSTATUS::SPELP(mstatus));
      SSTATUS::set_MXR(value, MSTATUS::MXR(mstatus));
      SSTATUS::set_SUM(value, MSTATUS::SUM(mstatus));
      SSTATUS::set_SPP(value, MSTATUS::SPP(mstatus));
      SSTATUS::set_SPIE(value, MSTATUS::SPIE(mstatus));
      SSTATUS::set_SIE(value, MSTATUS::SIE(mstatus));
      return value;
    }

    // Privileged/CSR_UnitTypes.sv:96 merge an SSTATUS write into MSTATUS.
    LLMCPP_HELPER inline uint32_t ToMstatusFromSstatus(uint32_t sstatus, uint32_t currentMstatus) {
      uint32_t value = currentMstatus;
      MSTATUS::set_FS(value, SSTATUS::FS(sstatus));
      MSTATUS::set_SPELP(value, SSTATUS::SPELP(sstatus));
      MSTATUS::set_MXR(value, SSTATUS::MXR(sstatus));
      MSTATUS::set_SUM(value, SSTATUS::SUM(sstatus));
      MSTATUS::set_SPP(value, SSTATUS::SPP(sstatus));
      MSTATUS::set_SPIE(value, SSTATUS::SPIE(sstatus));
      MSTATUS::set_SIE(value, SSTATUS::SIE(sstatus));
      return value;
    }

    // Privileged/CSR_Unit.sv:89 external and timer requests wired into MIP.
    LLMCPP_HELPER inline uint32_t MakeMIPWired(const In_0& in) {
      uint32_t value = 0;
      MIP::set_MEIP(value, in.plicUnit_reqExternalInterrupt & 1);
      MIP::set_MTIP(value, in.port_reqTimerInterrupt);
      MIP::set_MSIP(value, in.port_msip);
      MIP::set_SEIP(value, (in.plicUnit_reqExternalInterrupt >> 1) & 1);
      return value;
    }

    // Privileged/CSR_Unit.sv:139 read one implemented CSR; MIP initially reads
    // mipReg because read/modify/write uses that value before wired bits are merged.
    LLMCPP_HELPER inline uint32_t ReadCSR(const In_0& in, const Q& q, uint8_t& csrImplemented) {
      uint32_t rv = 0;
      csrImplemented = 1;
      switch (in.port_csrNumber) {
        case rsd_cfg::CSR_NUM_MSTATUS: {
          uint32_t value = CSR::mstatus(q.csrReg);
          MSTATUS::set_SD(value, CSR::mstatus_FS(q.csrReg) == FP_STATE_DIRTY);
          if (!CSR::misa_EXTENSIONS_S(q.csrReg)) {
            MSTATUS::set_TSR(value, 0); MSTATUS::set_TVM(value, 0);
            MSTATUS::set_MXR(value, 0); MSTATUS::set_SUM(value, 0);
            MSTATUS::set_SPP(value, 0); MSTATUS::set_SPIE(value, 0);
            MSTATUS::set_SIE(value, 0); MSTATUS::set_SPELP(value, LP_NOT_EXPECTED);
          }
          if (!CSR::misa_EXTENSIONS_U(q.csrReg)) {
            MSTATUS::set_MPRV(value, 0); MSTATUS::set_MPP(value, PRIVILEGE_LEVEL_U);
          }
          return value;
        }
        case rsd_cfg::CSR_NUM_MIP: return q.mipReg;
        case rsd_cfg::CSR_NUM_MSTATUSH: return CSR::mstatush(q.csrReg);
        case rsd_cfg::CSR_NUM_MSECCFG: return CSR::mseccfg(q.csrReg);
        case rsd_cfg::CSR_NUM_MSECCFGH: return 0;
        case rsd_cfg::CSR_NUM_MENVCFG:
        case rsd_cfg::CSR_NUM_MENVCFGH:
          csrImplemented = CSR::misa_EXTENSIONS_U(q.csrReg);
          return in.port_csrNumber == rsd_cfg::CSR_NUM_MENVCFG ? CSR::menvcfg(q.csrReg) : 0;
        case rsd_cfg::CSR_NUM_MIE: return CSR::mie(q.csrReg);
        case rsd_cfg::CSR_NUM_MCAUSE: return CSR::mcause(q.csrReg);
        case rsd_cfg::CSR_NUM_MTVEC: return CSR::mtvec(q.csrReg);
        case rsd_cfg::CSR_NUM_MTVAL: return CSR::mtval(q.csrReg);
        case rsd_cfg::CSR_NUM_MEPC: return CSR::mepc(q.csrReg) & ~3u;
        case rsd_cfg::CSR_NUM_MSCRATCH: return CSR::mscratch(q.csrReg);
        case rsd_cfg::CSR_NUM_MISA: return CSR::misa(q.csrReg);
        case rsd_cfg::CSR_NUM_MVENDORID:
        case rsd_cfg::CSR_NUM_MARCHID:
        case rsd_cfg::CSR_NUM_MIMPID:
        case rsd_cfg::CSR_NUM_MHARTID:
        case rsd_cfg::CSR_NUM_MCOUNTEREN: return 0;
        case rsd_cfg::CSR_NUM_MCYCLE: return CSR::mcycle(q.csrReg);
        case rsd_cfg::CSR_NUM_MCYCLEH: return CSR::mcycle(q.csrReg) >> 32;
        case rsd_cfg::CSR_NUM_MINSTRET: return CSR::minstret(q.csrReg);
        case rsd_cfg::CSR_NUM_MINSTRETH: return CSR::minstret(q.csrReg) >> 32;
        case rsd_cfg::CSR_NUM_FFLAGS: return CSR::fcsr_fflags(q.csrReg);
        case rsd_cfg::CSR_NUM_FRM: return CSR::fcsr_frm(q.csrReg);
        case rsd_cfg::CSR_NUM_FCSR: return CSR::fcsr(q.csrReg);
        default:
          if (CSR::misa_EXTENSIONS_S(q.csrReg)) {
            switch (in.port_csrNumber) {
              case rsd_cfg::CSR_NUM_SSTATUS: return ToSstatusFromMstatus(CSR::mstatus(q.csrReg));
              case rsd_cfg::CSR_NUM_SENVCFG: return CSR::senvcfg(q.csrReg);
              case rsd_cfg::CSR_NUM_SIP: return CSR::mip(q.csrReg) & CSR::mideleg(q.csrReg);
              case rsd_cfg::CSR_NUM_SIE: return CSR::mie(q.csrReg) & CSR::mideleg(q.csrReg);
              case rsd_cfg::CSR_NUM_STVEC: return CSR::stvec(q.csrReg);
              case rsd_cfg::CSR_NUM_SSCRATCH: return CSR::sscratch(q.csrReg);
              case rsd_cfg::CSR_NUM_SEPC: return CSR::sepc(q.csrReg) & ~3u;
              case rsd_cfg::CSR_NUM_SCAUSE: return CSR::scause(q.csrReg);
              case rsd_cfg::CSR_NUM_STVAL: return CSR::stval(q.csrReg);
              case rsd_cfg::CSR_NUM_SCOUNTEREN:
              case rsd_cfg::CSR_NUM_SATP: return 0;
              case rsd_cfg::CSR_NUM_MEDELEG: return CSR::medeleg(q.csrReg);
              case rsd_cfg::CSR_NUM_MEDELEGH: return CSR::medelegh(q.csrReg);
              case rsd_cfg::CSR_NUM_MIDELEG: return CSR::mideleg(q.csrReg);
              default: break;
            }
          }
          csrImplemented = 0;
          return rv;
      }
    }

    LLMCPP_HELPER inline bool IsFCSRNumber(uint16_t number) {
      return number == rsd_cfg::CSR_NUM_FFLAGS || number == rsd_cfg::CSR_NUM_FRM ||
             number == rsd_cfg::CSR_NUM_FCSR;
    }

    // Privileged/CSR_Unit.sv:222 existence, privilege, read-only, FS and TVM checks.
    LLMCPP_HELPER inline bool CSRUnitTriggerExcpt(const In_0& in, const Q& q, const Tmp& t) {
      return (in.port_csrRE || in.port_csrWE) &&
        (!t.csrImplemented || q.privilegeLevel < ((in.port_csrNumber >> 8) & 3) ||
         (in.port_csrWE && ((in.port_csrNumber >> 10) & 3) == 3) ||
         (CSR::mstatus_FS(q.csrReg) == FP_STATE_OFF && IsFCSRNumber(in.port_csrNumber)) ||
         (q.privilegeLevel == PRIVILEGE_LEVEL_S && CSR::mstatus_TVM(q.csrReg) &&
          in.port_csrNumber == rsd_cfg::CSR_NUM_SATP));
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   port_csrWholeOut port_fflags port_fpStateEnabled port_frm port_privilegeLevel port_xLPE
    out.port_csrWholeOut = q.csrReg;
    CSR::set_mstatus_SD(out.port_csrWholeOut, CSR::mstatus_FS(q.csrReg) == FP_STATE_DIRTY);
    out.port_fflags = CSR::fcsr_fflags(q.csrReg);
    out.port_frm = CSR::fcsr_frm(q.csrReg);
    out.port_fpStateEnabled = CSR::mstatus_FS(q.csrReg) != FP_STATE_OFF;
    out.port_privilegeLevel = q.privilegeLevel;
    out.port_xLPE = IsLandingPadEnabled(q, q.privilegeLevel);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   port_csrReadOut port_csrUnitTriggerExcpt port_excptTargetAddr port_recoverELP_FromCSR
    //   inputs that become readable at this phase (19):
    //     perfCounter_perfCounter plicUnit_reqExternalInterrupt port_csrCode port_csrNumber port_csrRE port_csrWE
    //     port_csrWriteIn port_excptCause port_excptCauseAddr port_excptCauseDataAddr port_excptELP
    //     port_interruptCode port_interruptELP port_interruptRetAddr port_msip port_reqTimerInterrupt port_rst
    //     port_rstStart port_triggerExcpt
    // Privileged/CSR_Unit.sv:98 values used by reads, recovery and the next-state block.
    t.mipWired = MakeMIPWired(in);
    t.mepc = CSR::mepc(q.csrReg) & ~3u;
    t.sepc = CSR::sepc(q.csrReg) & ~3u;
    t.trapValue = in.port_excptCause == EXEC_STATE_FAULT_LPAD ? rsd_cfg::CSR_TRAPVALUE_LANDING_PAD_FAIL :
                  in.port_excptCause == EXEC_STATE_FAULT_INSN_ILLEGAL ? 0 : in.port_excptCauseDataAddr;
    t.returnPrivilegeLevel = in.port_excptCause == EXEC_STATE_TRAP_MRET ?
      (CSR::misa_EXTENSIONS_U(q.csrReg) ? CSR::mstatus_MPP(q.csrReg) : PRIVILEGE_LEVEL_M) :
      ToPrivilegeLevelFromSPP(CSR::mstatus_SPP(q.csrReg));
    t.excptPrivilegeLevel = (q.privilegeLevel == PRIVILEGE_LEVEL_M || !CSR::misa_EXTENSIONS_S(q.csrReg) ||
      !((CSR::medeleg(q.csrReg) >> ToTrapCodeFromExecState(in.port_excptCause, q.privilegeLevel)) & 1)) ?
      PRIVILEGE_LEVEL_M : PRIVILEGE_LEVEL_S;
    t.rv = ReadCSR(in, q, t.csrImplemented);

    out.port_recoverELP_FromCSR = LP_NOT_EXPECTED;
    if (IsLandingPadEnabled(q, t.returnPrivilegeLevel)) {
      if (in.port_excptCause == EXEC_STATE_TRAP_MRET)
        out.port_recoverELP_FromCSR = CSR::mstatush_MPELP(q.csrReg);
      else if (in.port_excptCause == EXEC_STATE_TRAP_SRET)
        out.port_recoverELP_FromCSR = CSR::mstatus_SPELP(q.csrReg);
    }
    out.port_csrUnitTriggerExcpt = CSRUnitTriggerExcpt(in, q, t);
    out.port_csrReadOut = in.port_csrNumber == rsd_cfg::CSR_NUM_MIP ? CSR::mip(q.csrReg) : t.rv;
    out.port_excptTargetAddr = 0;
    if (in.port_excptCause == EXEC_STATE_TRAP_MRET)
      out.port_excptTargetAddr = t.mepc;
    else if (in.port_excptCause == EXEC_STATE_TRAP_SRET)
      out.port_excptTargetAddr = t.sepc;
    else if (t.excptPrivilegeLevel == PRIVILEGE_LEVEL_M)
      out.port_excptTargetAddr = CSR::mtvec_base(q.csrReg) << 2;
    else if (t.excptPrivilegeLevel == PRIVILEGE_LEVEL_S)
      out.port_excptTargetAddr = CSR::stvec_base(q.csrReg) << 2;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // Privileged/CSR_Unit.sv:69 synchronous reset has priority over every update.
    if (in.port_rst) {
      d.csrReg = GetCSRResetValue();
      d.mipReg = 0;
      d.regRetireNum = 0;
      d.minstretWritePending = 0;
      d.privilegeLevel = PRIVILEGE_LEVEL_M;
      return;
    }

    llmcpp::BV<832> csrNext = q.csrReg;
    uint32_t mipRegNext = q.mipReg;
    uint8_t privilegeLevelNext = q.privilegeLevel;
    uint8_t minstretWritePendingNext = q.minstretWritePending;

    // Privileged/CSR_Unit.sv:231 serialize MINSTRET writes with retirement.
    uint8_t minstretIncrement = q.regRetireNum;
    if (q.minstretWritePending && q.regRetireNum != 0) {
      minstretIncrement = q.regRetireNum - 1;
      minstretWritePendingNext = 0;
    }
    CSR::set_mcycle(csrNext, CSR::mcycle(q.csrReg) + 1);
    CSR::set_minstret(csrNext, CSR::minstret(q.csrReg) + minstretIncrement);

    uint32_t wv = 0;
    if (in.port_triggerInterrupt) {
      // Privileged/CSR_Unit.sv:264 interrupt entry and delegation.
      privilegeLevelNext = (q.privilegeLevel == PRIVILEGE_LEVEL_M || !CSR::misa_EXTENSIONS_S(q.csrReg) ||
        !((CSR::mideleg(q.csrReg) >> in.port_interruptCode) & 1)) ? PRIVILEGE_LEVEL_M : PRIVILEGE_LEVEL_S;
      if (privilegeLevelNext == PRIVILEGE_LEVEL_M) {
        CSR::set_mstatus_MPIE(csrNext, CSR::mstatus_MIE(q.csrReg));
        CSR::set_mstatus_MIE(csrNext, 0);
        CSR::set_mstatus_MPP(csrNext, q.privilegeLevel);
        CSR::set_mepc(csrNext, in.port_interruptRetAddr);
        CSR::set_mtval(csrNext, 0);
        CSR::set_mcause_isInterrupt(csrNext, 1);
        CSR::set_mcause_code_interruptCode(csrNext, in.port_interruptCode);
        CSR::set_mstatush_MPELP(csrNext, in.port_interruptELP);
      }
      else {
        CSR::set_mstatus_SPIE(csrNext, CSR::mstatus_SIE(q.csrReg));
        CSR::set_mstatus_SIE(csrNext, 0);
        CSR::set_mstatus_SPP(csrNext, ToSPP_FromPrivilegeLevel(q.privilegeLevel));
        CSR::set_sepc(csrNext, in.port_interruptRetAddr);
        CSR::set_stval(csrNext, 0);
        CSR::set_scause_isInterrupt(csrNext, 1);
        CSR::set_scause_code_interruptCode(csrNext, in.port_interruptCode);
        CSR::set_mstatus_SPELP(csrNext, in.port_interruptELP);
      }
    }
    else if (in.port_triggerExcpt) {
      // Privileged/CSR_Unit.sv:294 returns restore interrupt state and privilege.
      if (in.port_excptCause == EXEC_STATE_TRAP_MRET) {
        privilegeLevelNext = CSR::misa_EXTENSIONS_U(q.csrReg) ? CSR::mstatus_MPP(q.csrReg) : PRIVILEGE_LEVEL_M;
        CSR::set_mstatush_MPELP(csrNext, LP_NOT_EXPECTED);
        CSR::set_mstatus_MIE(csrNext, CSR::mstatus_MPIE(q.csrReg));
        CSR::set_mstatus_MPIE(csrNext, 1);
        CSR::set_mstatus_MPP(csrNext, PRIVILEGE_LEVEL_U);
        if (privilegeLevelNext != PRIVILEGE_LEVEL_M) CSR::set_mstatus_MPRV(csrNext, 0);
      }
      else if (in.port_excptCause == EXEC_STATE_TRAP_SRET) {
        privilegeLevelNext = ToPrivilegeLevelFromSPP(CSR::mstatus_SPP(q.csrReg));
        CSR::set_mstatus_SPELP(csrNext, LP_NOT_EXPECTED);
        CSR::set_mstatus_SIE(csrNext, CSR::mstatus_SPIE(q.csrReg));
        CSR::set_mstatus_SPIE(csrNext, 1);
        CSR::set_mstatus_SPP(csrNext, ToSPP_FromPrivilegeLevel(PRIVILEGE_LEVEL_U));
        if (privilegeLevelNext != PRIVILEGE_LEVEL_M) CSR::set_mstatus_MPRV(csrNext, 0);
      }
      else {
        // Privileged/CSR_Unit.sv:320 synchronous exception entry.
        privilegeLevelNext = t.excptPrivilegeLevel;
        if (privilegeLevelNext == PRIVILEGE_LEVEL_M) {
          CSR::set_mstatus_MPIE(csrNext, CSR::mstatus_MIE(q.csrReg));
          CSR::set_mstatus_MIE(csrNext, 0);
          CSR::set_mstatus_MPP(csrNext, q.privilegeLevel);
          CSR::set_mepc(csrNext, in.port_excptCauseAddr);
          CSR::set_mtval(csrNext, t.trapValue);
          CSR::set_mcause_isInterrupt(csrNext, 0);
          CSR::set_mcause_code_trapCode(csrNext, ToTrapCodeFromExecState(in.port_excptCause, q.privilegeLevel));
          CSR::set_mstatush_MPELP(csrNext, in.port_excptELP);
        }
        else {
          CSR::set_mstatus_SPIE(csrNext, CSR::mstatus_SIE(q.csrReg));
          CSR::set_mstatus_SIE(csrNext, 0);
          CSR::set_mstatus_SPP(csrNext, ToSPP_FromPrivilegeLevel(q.privilegeLevel));
          CSR::set_sepc(csrNext, in.port_excptCauseAddr);
          CSR::set_stval(csrNext, t.trapValue);
          CSR::set_scause_isInterrupt(csrNext, 0);
          CSR::set_scause_code_trapCode(csrNext, ToTrapCodeFromExecState(in.port_excptCause, q.privilegeLevel));
          CSR::set_mstatus_SPELP(csrNext, in.port_excptELP);
        }
      }
    }
    else if (in.port_csrWE && !CSRUnitTriggerExcpt(in, q, t)) {
      // Privileged/CSR_Unit.sv:345 form the write value from the pre-write read value.
      switch (in.port_csrCode) {
        case CSR_WRITE: wv = in.port_csrWriteIn; break;
        case CSR_SET: wv = t.rv | in.port_csrWriteIn; break;
        case CSR_CLEAR: wv = t.rv & ~in.port_csrWriteIn; break;
        default: wv = in.port_csrWriteIn; break;
      }

      // Privileged/CSR_Unit.sv:355 explicit writes override counter increments.
      switch (in.port_csrNumber) {
        case rsd_cfg::CSR_NUM_MISA: {
          uint8_t supervisor = MISA::EXTENSIONS_S(wv);
          const uint8_t user = MISA::EXTENSIONS_U(wv);
          if (supervisor && !user) supervisor = 0;
          CSR::set_misa_EXTENSIONS_S(csrNext, supervisor);
          CSR::set_misa_EXTENSIONS_U(csrNext, user);
          break;
        }
        case rsd_cfg::CSR_NUM_MSTATUS:
        case rsd_cfg::CSR_NUM_SSTATUS:
          if (in.port_csrNumber == rsd_cfg::CSR_NUM_MSTATUS) {
            if (CSR::misa_EXTENSIONS_S(q.csrReg)) {
              CSR::set_mstatus_TSR(csrNext, MSTATUS::TSR(wv));
              CSR::set_mstatus_TVM(csrNext, MSTATUS::TVM(wv));
              CSR::set_mstatus_MXR(csrNext, MSTATUS::MXR(wv));
              CSR::set_mstatus_SUM(csrNext, MSTATUS::SUM(wv));
              CSR::set_mstatus_SPP(csrNext, MSTATUS::SPP(wv));
              CSR::set_mstatus_SPIE(csrNext, MSTATUS::SPIE(wv));
              CSR::set_mstatus_SIE(csrNext, MSTATUS::SIE(wv));
              CSR::set_mstatus_SPELP(csrNext, MSTATUS::SPELP(wv));
            }
            if (CSR::misa_EXTENSIONS_U(q.csrReg)) {
              CSR::set_mstatus_MPRV(csrNext, MSTATUS::MPRV(wv));
              CSR::set_mstatus_MPP(csrNext, MSTATUS::MPP(wv));
            }
            CSR::set_mstatus_MPIE(csrNext, MSTATUS::MPIE(wv));
            CSR::set_mstatus_MIE(csrNext, MSTATUS::MIE(wv));
            CSR::set_mstatus_FS(csrNext, MSTATUS::FS(wv));
          }
          else if (CSR::misa_EXTENSIONS_S(q.csrReg)) {
            CSR::set_mstatus(csrNext, ToMstatusFromSstatus(wv, CSR::mstatus(q.csrReg)));
          }
          if (!IsSupportedPrivilegeLevel(CSR::mstatus_MPP(csrNext), CSR::misa(csrNext)))
            CSR::set_mstatus_MPP(csrNext, CSR::mstatus_MPP(q.csrReg));
          break;
        case rsd_cfg::CSR_NUM_MSTATUSH:
          CSR::set_mstatush_MPELP(csrNext, MSTATUSH::MPELP(wv)); break;
        case rsd_cfg::CSR_NUM_MSECCFG:
          CSR::set_mseccfg_MLPE(csrNext, MSECCFG::MLPE(wv)); break;
        case rsd_cfg::CSR_NUM_MENVCFG:
          CSR::set_menvcfg_LPE(csrNext, ENVCFG::LPE(wv)); break;
        case rsd_cfg::CSR_NUM_MIP:
          MIP::set_CUSTOM(mipRegNext, MIP::CUSTOM(wv));
          if (CSR::misa_EXTENSIONS_S(q.csrReg)) {
            MIP::set_SEIP(mipRegNext, MIP::SEIP(wv));
            MIP::set_STIP(mipRegNext, MIP::STIP(wv));
            MIP::set_SSIP(mipRegNext, MIP::SSIP(wv));
          }
          break;
        case rsd_cfg::CSR_NUM_MIE:
          CSR::set_mie_CUSTOM(csrNext, MIE::CUSTOM(wv));
          CSR::set_mie_MEIE(csrNext, MIE::MEIE(wv));
          CSR::set_mie_SEIE(csrNext, MIE::SEIE(wv));
          CSR::set_mie_MTIE(csrNext, MIE::MTIE(wv));
          CSR::set_mie_STIE(csrNext, MIE::STIE(wv));
          CSR::set_mie_MSIE(csrNext, MIE::MSIE(wv));
          CSR::set_mie_SSIE(csrNext, MIE::SSIE(wv));
          break;
        case rsd_cfg::CSR_NUM_MCAUSE: CSR::set_mcause(csrNext, wv); break;
        case rsd_cfg::CSR_NUM_MTVEC:
          CSR::set_mtvec_base(csrNext, XTVEC::base(wv));
          CSR::set_mtvec_mode(csrNext, XTVEC::mode(wv) == 1 ? 1 : 0);
          break;
        case rsd_cfg::CSR_NUM_MTVAL: CSR::set_mtval(csrNext, wv); break;
        case rsd_cfg::CSR_NUM_MEPC: CSR::set_mepc(csrNext, wv & ~1u); break;
        case rsd_cfg::CSR_NUM_MSCRATCH: CSR::set_mscratch(csrNext, wv); break;
        case rsd_cfg::CSR_NUM_MCYCLE:
          CSR::set_mcycle(csrNext, (CSR::mcycle(q.csrReg) & 0xffffffff00000000ull) | wv); break;
        case rsd_cfg::CSR_NUM_MCYCLEH:
          CSR::set_mcycle(csrNext, (uint64_t{wv} << 32) | (CSR::mcycle(q.csrReg) & 0xffffffffu)); break;
        case rsd_cfg::CSR_NUM_MINSTRET:
          CSR::set_minstret(csrNext, (CSR::minstret(q.csrReg) & 0xffffffff00000000ull) | wv);
          minstretWritePendingNext = 1;
          break;
        case rsd_cfg::CSR_NUM_MINSTRETH:
          CSR::set_minstret(csrNext, (uint64_t{wv} << 32) | (CSR::minstret(q.csrReg) & 0xffffffffu));
          minstretWritePendingNext = 1;
          break;
        case rsd_cfg::CSR_NUM_FFLAGS:
          CSR::set_fcsr_fflags(csrNext, wv);
          CSR::set_mstatus_FS(csrNext, FP_STATE_DIRTY);
          break;
        case rsd_cfg::CSR_NUM_FRM:
          CSR::set_fcsr_frm(csrNext, wv);
          CSR::set_mstatus_FS(csrNext, FP_STATE_DIRTY);
          break;
        case rsd_cfg::CSR_NUM_FCSR:
          CSR::set_fcsr_frm(csrNext, FCSR::frm(wv));
          CSR::set_fcsr_fflags(csrNext, FCSR::fflags(wv));
          CSR::set_mstatus_FS(csrNext, FP_STATE_DIRTY);
          break;
        default:
          if (CSR::misa_EXTENSIONS_S(q.csrReg)) {
            switch (in.port_csrNumber) {
              case rsd_cfg::CSR_NUM_SENVCFG: CSR::set_senvcfg_LPE(csrNext, ENVCFG::LPE(wv)); break;
              case rsd_cfg::CSR_NUM_SIP:
                if (CSR::mideleg_SSI(q.csrReg)) MIP::set_SSIP(mipRegNext, MIP::SSIP(wv));
                break;
              case rsd_cfg::CSR_NUM_SIE:
                CSR::set_mie(csrNext, (CSR::mie(q.csrReg) & ~CSR::mideleg(q.csrReg)) |
                                      (wv & CSR::mideleg(q.csrReg)));
                break;
              case rsd_cfg::CSR_NUM_STVEC:
                CSR::set_stvec_base(csrNext, XTVEC::base(wv));
                CSR::set_stvec_mode(csrNext, XTVEC::mode(wv) == 1 ? 1 : 0);
                break;
              case rsd_cfg::CSR_NUM_SSCRATCH: CSR::set_sscratch(csrNext, wv); break;
              case rsd_cfg::CSR_NUM_SEPC: CSR::set_sepc(csrNext, wv & ~1u); break;
              case rsd_cfg::CSR_NUM_SCAUSE: CSR::set_scause(csrNext, wv); break;
              case rsd_cfg::CSR_NUM_STVAL: CSR::set_stval(csrNext, wv); break;
              case rsd_cfg::CSR_NUM_MEDELEG:
                CSR::set_medeleg(csrNext, wv & ~(1u << 16) & ~(1u << 11));
                break;
              case rsd_cfg::CSR_NUM_MEDELEGH: CSR::set_medelegh(csrNext, wv); break;
              case rsd_cfg::CSR_NUM_MIDELEG:
                CSR::set_mideleg_CUSTOM(csrNext, MIDELEG::CUSTOM(wv));
                CSR::set_mideleg_SEI(csrNext, MIDELEG::SEI(wv));
                CSR::set_mideleg_STI(csrNext, MIDELEG::STI(wv));
                CSR::set_mideleg_SSI(csrNext, MIDELEG::SSI(wv));
                break;
              default: wv = 0; break;
            }
          }
          break;
      }
    }
    else if (in.port_fflagsWE) {
      // Privileged/CSR_Unit.sv:496 FP units update flags only when no CSR/trap write wins.
      CSR::set_fcsr_fflags(csrNext, in.port_fflagsData);
    }

    // Privileged/CSR_Unit.sv:501 committed FP state dirties MSTATUS; SD is derived only.
    if (in.port_fpStateDirty && CSR::mstatus_FS(q.csrReg) != FP_STATE_OFF)
      CSR::set_mstatus_FS(csrNext, FP_STATE_DIRTY);
    CSR::set_mstatus_SD(csrNext, 0);
    CSR::set_mip(csrNext, t.mipWired | mipRegNext);

    d.csrReg = csrNext;
    d.mipReg = mipRegNext;
    d.privilegeLevel = privilegeLevelNext;
    d.regRetireNum = in.port_retireNum;
    d.minstretWritePending = minstretWritePendingNext;
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<CSR_Unit::In, CSR_Unit_In> && std::is_same_v<CSR_Unit::Out, CSR_Unit_Out> && CSR_Unit::kFrameV3, "CSR_Unit: the generated frame was changed");
