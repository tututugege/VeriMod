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
    decltype(Out_S::port_csrWholeOut) csrReg{};
    uint32_t mipReg{};
    rsd_cfg::uint_for_t<rsd_cfg::COMMIT_WIDTH_BIT_SIZE + 1> regRetireNum{};
    bool minstretWritePending{};
    uint8_t privilegeLevel{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    uint32_t rv{};
    bool csrUnitTriggerExcpt{};
    bool fpStateEnabled{};
    uint8_t trapCode{};
    uint8_t excptPrivilegeLevel{};
    uint8_t returnPrivilegeLevel{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // CSR_Unit.sv: state publishes the CSR bank, phase 0 reads/validates CSRs
    // and selects the exception recovery target, and next clocks updates.
    using Bank = CSR_Unit_io::port_csrWholeOut_t;
    using Status = rsd::pk::CSR_MSTATUS_Path;
    using Isa = rsd::pk::CSR_MISA_Path;
    using Pending = rsd::pk::CSR_MIP_Path;
    using Enable = rsd::pk::CSR_MIE_Path;
    using Deleg = rsd::pk::CSR_MIDELEG_Path;
    using Vec = rsd::pk::CSR_XTVEC_Path;

    enum : uint8_t {
      PRIVILEGE_LEVEL_U = 0, PRIVILEGE_LEVEL_S = 1, PRIVILEGE_LEVEL_M = 3,
      FP_STATE_OFF = 0, FP_STATE_DIRTY = 3, LP_NOT_EXPECTED = 0,
      ENCODED_XLEN_32 = 1, CSR_XTVEC_MODE_VECTORED = 1,
      CSR_SET = 2, CSR_CLEAR = 3
    };
    enum : uint8_t {
      EXEC_STATE_TRAP_ECALL = 4, EXEC_STATE_TRAP_EBREAK = 5,
      EXEC_STATE_TRAP_SRET = 6, EXEC_STATE_TRAP_MRET = 7,
      EXEC_STATE_FAULT_LOAD_MISALIGNED = 8, EXEC_STATE_FAULT_LOAD_VIOLATION = 9,
      EXEC_STATE_FAULT_STORE_MISALIGNED = 10, EXEC_STATE_FAULT_STORE_VIOLATION = 11,
      EXEC_STATE_FAULT_INSN_ILLEGAL = 12, EXEC_STATE_FAULT_INSN_VIOLATION = 13,
      EXEC_STATE_FAULT_INSN_MISALIGNED = 14, EXEC_STATE_FAULT_LPAD = 17
    };
    enum : uint8_t {
      CSR_CAUSE_TRAP_CODE_INSN_MISALIGNED = 0, CSR_CAUSE_TRAP_CODE_INSN_VIOLATION = 1,
      CSR_CAUSE_TRAP_CODE_INSN_ILLEGAL = 2, CSR_CAUSE_TRAP_CODE_BREAK = 3,
      CSR_CAUSE_TRAP_CODE_LOAD_MISALIGNED = 4, CSR_CAUSE_TRAP_CODE_LOAD_VIOLATION = 5,
      CSR_CAUSE_TRAP_CODE_STORE_MISALIGNED = 6, CSR_CAUSE_TRAP_CODE_STORE_VIOLATION = 7,
      CSR_CAUSE_TRAP_CODE_UCALL = 8, CSR_CAUSE_TRAP_CODE_SCALL = 9,
      CSR_CAUSE_TRAP_CODE_MCALL = 11, CSR_CAUSE_TRAP_CODE_UNKNOWN = 14,
      CSR_CAUSE_TRAP_CODE_DOUBLE_TRAP = 16, CSR_CAUSE_TRAP_CODE_SOFTWARE_CHECK = 18
    };

    // CSR_Unit.sv:44 Reset ISA: RV32 IMAF with U and S privilege.
    LLMCPP_HELPER void GetCSRResetValue(D& d) {
      d = {};
      Bank::set_misa_MXL(d.csrReg, ENCODED_XLEN_32);
      Bank::set_misa_EXTENSIONS_A(d.csrReg, 1);
      Bank::set_misa_EXTENSIONS_F(d.csrReg, 1);
      Bank::set_misa_EXTENSIONS_I(d.csrReg, 1);
      Bank::set_misa_EXTENSIONS_M(d.csrReg, 1);
      Bank::set_misa_EXTENSIONS_S(d.csrReg, 1);
      Bank::set_misa_EXTENSIONS_U(d.csrReg, 1);
      d.privilegeLevel = PRIVILEGE_LEVEL_M;
    }

    // CSR_Unit.sv:60 Validate a proposed saved privilege.
    LLMCPP_HELPER bool IsSupportedPrivilegeLevel(uint8_t level, uint32_t misa) {
      return level == PRIVILEGE_LEVEL_M ||
             (level == PRIVILEGE_LEVEL_S && Isa::EXTENSIONS_S(misa)) ||
             (level == PRIVILEGE_LEVEL_U && Isa::EXTENSIONS_U(misa));
    }

    // CSR_Unit.sv:89 Wire pending interrupt sources into the published MIP.
    LLMCPP_HELPER uint32_t MipWired(const In& in) {
      uint32_t mipWired = 0;
      Pending::set_MEIP(mipWired, sv::bits(in.plicUnit_reqExternalInterrupt, 0, 1));
      Pending::set_SEIP(mipWired, sv::bits(in.plicUnit_reqExternalInterrupt, 1, 1));
      Pending::set_MTIP(mipWired, in.port_reqTimerInterrupt);
      Pending::set_MSIP(mipWired, in.port_msip);
      return mipWired;
    }

    // CSR_UnitTypes.sv:241 Convert execution state to architectural cause.
    LLMCPP_HELPER uint8_t ToTrapCodeFromExecState(uint8_t state, uint8_t priv) {
      switch (state) {
        case EXEC_STATE_TRAP_ECALL:
          switch (priv) {
            case PRIVILEGE_LEVEL_U: return CSR_CAUSE_TRAP_CODE_UCALL;
            case PRIVILEGE_LEVEL_S: return CSR_CAUSE_TRAP_CODE_SCALL;
            case PRIVILEGE_LEVEL_M: return CSR_CAUSE_TRAP_CODE_MCALL;
            default: return CSR_CAUSE_TRAP_CODE_UNKNOWN;
          }
        case EXEC_STATE_TRAP_EBREAK: return CSR_CAUSE_TRAP_CODE_BREAK;
        case EXEC_STATE_FAULT_LOAD_MISALIGNED: return CSR_CAUSE_TRAP_CODE_LOAD_MISALIGNED;
        case EXEC_STATE_FAULT_LOAD_VIOLATION: return CSR_CAUSE_TRAP_CODE_LOAD_VIOLATION;
        case EXEC_STATE_FAULT_STORE_MISALIGNED: return CSR_CAUSE_TRAP_CODE_STORE_MISALIGNED;
        case EXEC_STATE_FAULT_STORE_VIOLATION: return CSR_CAUSE_TRAP_CODE_STORE_VIOLATION;
        case EXEC_STATE_FAULT_INSN_ILLEGAL: return CSR_CAUSE_TRAP_CODE_INSN_ILLEGAL;
        case EXEC_STATE_FAULT_INSN_VIOLATION: return CSR_CAUSE_TRAP_CODE_INSN_VIOLATION;
        case EXEC_STATE_FAULT_INSN_MISALIGNED: return CSR_CAUSE_TRAP_CODE_INSN_MISALIGNED;
        case EXEC_STATE_FAULT_LPAD: return CSR_CAUSE_TRAP_CODE_SOFTWARE_CHECK;
        default: return CSR_CAUSE_TRAP_CODE_UNKNOWN;
      }
    }

    // CSR_UnitTypes.sv:390 Landing-pad enable follows the selected privilege.
    LLMCPP_HELPER bool IsLandingPadEnabled(const Q& q, uint8_t level) {
      const auto& csrReg = q.csrReg;
      switch (level) {
        case PRIVILEGE_LEVEL_M: return Bank::mseccfg_MLPE(csrReg);
        case PRIVILEGE_LEVEL_S: return Bank::misa_EXTENSIONS_S(csrReg) && Bank::menvcfg_LPE(csrReg);
        case PRIVILEGE_LEVEL_U:
          return Bank::misa_EXTENSIONS_U(csrReg) && (Bank::misa_EXTENSIONS_S(csrReg) ?
                 Bank::senvcfg_LPE(csrReg) : Bank::menvcfg_LPE(csrReg));
        default: return false;
      }
    }

    // CSR_Unit.sv:113 Exception delegation does not depend on interrupt selection.
    LLMCPP_HELPER uint8_t TrapPrivilegeLevel(const Q& q, uint32_t deleg, uint8_t code) {
      return q.privilegeLevel != PRIVILEGE_LEVEL_M && Bank::misa_EXTENSIONS_S(q.csrReg) &&
             sv::bits(deleg, code, 1) ? PRIVILEGE_LEVEL_S : PRIVILEGE_LEVEL_M;
    }

    // CSR_UnitTypes.sv:82 SSTATUS projects these same-position MSTATUS fields.
    LLMCPP_HELPER uint32_t SupervisorStatusMask() {
      uint32_t mask = 0;
      Status::set_SPELP(mask, 1);
      Status::set_MXR(mask, 1);
      Status::set_SUM(mask, 1);
      Status::set_FS(mask, FP_STATE_DIRTY);
      Status::set_SPP(mask, 1);
      Status::set_SPIE(mask, 1);
      Status::set_SIE(mask, 1);
      return mask;
    }

    // CSR_Unit.sv:139 CSR selection and extension-dependent read views.
    LLMCPP_HELPER uint32_t ReadCSR(const Q& q, uint16_t csrNumber, bool& csrImplemented) {
      using namespace rsd_cfg;
      const auto& csrReg = q.csrReg;
      const bool supervisor = Bank::misa_EXTENSIONS_S(csrReg);
      csrImplemented = true;
      switch (csrNumber) {
        case CSR_NUM_MSTATUS: {
          uint32_t value = Bank::mstatus(csrReg);
          if (!supervisor) {
            const uint32_t nonSupervisor = value & SupervisorStatusMask();
            value ^= nonSupervisor;
            Status::set_FS(value, Status::FS(nonSupervisor));
            Status::set_TSR(value, 0);
            Status::set_TVM(value, 0);
          }
          if (!Bank::misa_EXTENSIONS_U(csrReg)) {
            Status::set_MPRV(value, 0);
            Status::set_MPP(value, PRIVILEGE_LEVEL_U);
          }
          Status::set_SD(value, Status::FS(value) == FP_STATE_DIRTY);
          return value;
        }
        case CSR_NUM_MIP: return q.mipReg;
        case CSR_NUM_MSTATUSH: return Bank::mstatush(csrReg);
        case CSR_NUM_MSECCFG: return Bank::mseccfg(csrReg);
        case CSR_NUM_MENVCFG:
        case CSR_NUM_MENVCFGH:
          csrImplemented = Bank::misa_EXTENSIONS_U(csrReg);
          return csrNumber == CSR_NUM_MENVCFG ? Bank::menvcfg(csrReg) : 0;
        case CSR_NUM_MIE: return Bank::mie(csrReg);
        case CSR_NUM_MCAUSE: return Bank::mcause(csrReg);
        case CSR_NUM_MTVEC: return Bank::mtvec(csrReg);
        case CSR_NUM_MTVAL: return Bank::mtval(csrReg);
        case CSR_NUM_MEPC: return Bank::mepc(csrReg) & ~3u;
        case CSR_NUM_MSCRATCH: return Bank::mscratch(csrReg);
        case CSR_NUM_MISA: return Bank::misa(csrReg);
        case CSR_NUM_MSECCFGH:
        case CSR_NUM_MVENDORID:
        case CSR_NUM_MARCHID:
        case CSR_NUM_MIMPID:
        case CSR_NUM_MHARTID:
        case CSR_NUM_MCOUNTEREN: return 0;
        case CSR_NUM_MCYCLE: return sv::bits(Bank::mcycle(csrReg), 0, 32);
        case CSR_NUM_MCYCLEH: return sv::bits(Bank::mcycle(csrReg), 32, 32);
        case CSR_NUM_MINSTRET: return sv::bits(Bank::minstret(csrReg), 0, 32);
        case CSR_NUM_MINSTRETH: return sv::bits(Bank::minstret(csrReg), 32, 32);
        // MHPMCOUNTER3-6 are absent with RSD_DISABLE_PERFORMANCE_COUNTER.
        case CSR_NUM_FFLAGS: return Bank::fcsr_fflags(csrReg);
        case CSR_NUM_FRM: return Bank::fcsr_frm(csrReg);
        case CSR_NUM_FCSR: return Bank::fcsr(csrReg);
        default: break;
      }
      if (supervisor) {
        switch (csrNumber) {
          case CSR_NUM_SSTATUS: {
            uint32_t value = Bank::mstatus(csrReg) & SupervisorStatusMask();
            Status::set_SD(value, Status::FS(value) == FP_STATE_DIRTY);
            return value;
          }
          case CSR_NUM_SENVCFG: return Bank::senvcfg(csrReg);
          case CSR_NUM_SIP: return Bank::mip(csrReg) & Bank::mideleg(csrReg);
          case CSR_NUM_SIE: return Bank::mie(csrReg) & Bank::mideleg(csrReg);
          case CSR_NUM_STVEC: return Bank::stvec(csrReg);
          case CSR_NUM_SSCRATCH: return Bank::sscratch(csrReg);
          case CSR_NUM_SEPC: return Bank::sepc(csrReg) & ~3u;
          case CSR_NUM_SCAUSE: return Bank::scause(csrReg);
          case CSR_NUM_STVAL: return Bank::stval(csrReg);
          case CSR_NUM_SCOUNTEREN:
          case CSR_NUM_SATP: return 0;
          case CSR_NUM_MEDELEG: return Bank::medeleg(csrReg);
          case CSR_NUM_MEDELEGH: return Bank::medelegh(csrReg);
          case CSR_NUM_MIDELEG: return Bank::mideleg(csrReg);
          default: break;
        }
      }
      csrImplemented = false;
      return 0;
    }

    // CSR_Unit.sv:235 Check architectural address permissions and special cases.
    LLMCPP_HELPER bool CSRAccessFault(const In_0& in, const Q& q, const Tmp& t, bool csrImplemented) {
      using namespace rsd_cfg;
      const auto csrNumber = in.port_csrNumber;
      if (!in.port_csrRE && !in.port_csrWE) return false;
      return !csrImplemented || q.privilegeLevel < sv::bits(csrNumber, 8, 2) ||
             (in.port_csrWE && sv::bits(csrNumber, 10, 2) == 3) ||
             (!t.fpStateEnabled && (csrNumber == CSR_NUM_FFLAGS || csrNumber == CSR_NUM_FRM ||
                                    csrNumber == CSR_NUM_FCSR)) ||
             (csrNumber == CSR_NUM_SATP && q.privilegeLevel == PRIVILEGE_LEVEL_S &&
              Bank::mstatus_TVM(q.csrReg));
    }

    // MemoryMapTypes.sv:54 Expand a compressed PC when configured.
    LLMCPP_HELPER uint32_t ToAddrFromPC(uint32_t pc) {
      using namespace rsd_cfg;
      if constexpr (PC_WIDTH == ADDR_WIDTH) return pc;
      uint32_t addr = sv::bits(pc, 0, PC_WIDTH - 1);
      sv::put(addr, ADDR_WIDTH - 1, 1, sv::bits(pc, PC_WIDTH - 1, 1));
      return addr;
    }

    // CSR_Unit.sv:263 Interrupts and exceptions share the trap-entry state update.
    LLMCPP_HELPER void EnterTrap(const Q& q, D& d, uint8_t dest, bool interrupt,
                                uint8_t code, uint32_t pc, uint32_t trapValue, uint8_t elp) {
      const auto& csrReg = q.csrReg;
      auto& csrNext = d.csrReg;
      d.privilegeLevel = dest;
      if (dest == PRIVILEGE_LEVEL_M) {
        Bank::set_mstatus_MPIE(csrNext, Bank::mstatus_MIE(csrReg));
        Bank::set_mstatus_MIE(csrNext, 0);
        Bank::set_mstatus_MPP(csrNext, q.privilegeLevel);
        Bank::set_mepc(csrNext, ToAddrFromPC(pc));
        Bank::set_mtval(csrNext, trapValue);
        Bank::set_mcause_isInterrupt(csrNext, interrupt);
        Bank::set_mcause_code(csrNext, code);
        Bank::set_mstatush_MPELP(csrNext, elp);
      } else {
        Bank::set_mstatus_SPIE(csrNext, Bank::mstatus_SIE(csrReg));
        Bank::set_mstatus_SIE(csrNext, 0);
        Bank::set_mstatus_SPP(csrNext, q.privilegeLevel == PRIVILEGE_LEVEL_S);
        Bank::set_sepc(csrNext, ToAddrFromPC(pc));
        Bank::set_stval(csrNext, trapValue);
        Bank::set_scause_isInterrupt(csrNext, interrupt);
        Bank::set_scause_code(csrNext, code);
        Bank::set_mstatus_SPELP(csrNext, elp);
      }
    }

    // CSR_Unit.sv:294 Return restores the saved interrupt enable and privilege.
    LLMCPP_HELPER void HandleException(const In& in, const Q& q, const Tmp& t, D& d) {
      const auto cause = in.port_excptCause;
      if (cause != EXEC_STATE_TRAP_MRET && cause != EXEC_STATE_TRAP_SRET) {
        const uint32_t trapValue = cause == EXEC_STATE_FAULT_LPAD ? rsd_cfg::CSR_TRAPVALUE_LANDING_PAD_FAIL :
                                   cause == EXEC_STATE_FAULT_INSN_ILLEGAL ? 0 : in.port_excptCauseDataAddr;
        EnterTrap(q, d, t.excptPrivilegeLevel, false, t.trapCode, in.port_excptCauseAddr,
                  trapValue, in.port_excptELP);
        return;
      }
      auto& csrNext = d.csrReg;
      d.privilegeLevel = t.returnPrivilegeLevel;
      if (cause == EXEC_STATE_TRAP_MRET) {
        Bank::set_mstatush_MPELP(csrNext, LP_NOT_EXPECTED);
        Bank::set_mstatus_MIE(csrNext, Bank::mstatus_MPIE(q.csrReg));
        Bank::set_mstatus_MPIE(csrNext, 1);
        Bank::set_mstatus_MPP(csrNext, PRIVILEGE_LEVEL_U);
      } else {
        Bank::set_mstatus_SPELP(csrNext, LP_NOT_EXPECTED);
        Bank::set_mstatus_SIE(csrNext, Bank::mstatus_SPIE(q.csrReg));
        Bank::set_mstatus_SPIE(csrNext, 1);
        Bank::set_mstatus_SPP(csrNext, 0);
      }
      if (t.returnPrivilegeLevel != PRIVILEGE_LEVEL_M) Bank::set_mstatus_MPRV(csrNext, 0);
    }

    // CSR_Unit.sv:367 Merge the writable status fields and reject invalid MPP.
    LLMCPP_HELPER void WriteStatus(const Q& q, D& d, uint32_t wv, bool machine) {
      const auto& csrReg = q.csrReg;
      const auto misa = Bank::misa(csrReg);
      const auto oldStatus = Bank::mstatus(csrReg);
      uint32_t mask = Isa::EXTENSIONS_S(misa) ? SupervisorStatusMask() : 0;
      if (machine) {
        Status::set_FS(mask, FP_STATE_DIRTY);
        Status::set_MIE(mask, 1);
        Status::set_MPIE(mask, 1);
        if (Isa::EXTENSIONS_S(misa)) {
          Status::set_TSR(mask, 1);
          Status::set_TVM(mask, 1);
        }
        if (Isa::EXTENSIONS_U(misa)) {
          Status::set_MPRV(mask, 1);
          Status::set_MPP(mask, PRIVILEGE_LEVEL_M);
        }
      }
      uint32_t value = (oldStatus & ~mask) | (wv & mask);
      if (!IsSupportedPrivilegeLevel(Status::MPP(value), misa))
        Status::set_MPP(value, Status::MPP(oldStatus));
      Bank::set_mstatus(d.csrReg, value);
    }

    // CSR_Unit.sv:348 Apply the selected CSR operation to its implemented fields.
    LLMCPP_HELPER void WriteCSR(const In& in, const Q& q, const Tmp& t, D& d, uint32_t& mipRegNext) {
      using namespace rsd_cfg;
      const auto& csrReg = q.csrReg;
      auto& csrNext = d.csrReg;
      const auto number = in.port_csrNumber;
      const bool supervisor = Bank::misa_EXTENSIONS_S(csrReg);
      const auto operand = in.port_csrWriteIn;
      const uint32_t wv = in.port_csrCode == CSR_SET ? t.rv | operand :
                          in.port_csrCode == CSR_CLEAR ? t.rv & ~operand : operand;
      using Value = rsd::pk::CSR_ValuePath;
      switch (number) {
        case CSR_NUM_MISA: {
          const bool user = Isa::EXTENSIONS_U(wv);
          Bank::set_misa_EXTENSIONS_U(csrNext, user);
          Bank::set_misa_EXTENSIONS_S(csrNext, user && Isa::EXTENSIONS_S(wv));
          break;
        }
        case CSR_NUM_MSTATUS:
        case CSR_NUM_SSTATUS: WriteStatus(q, d, wv, number == CSR_NUM_MSTATUS); break;
        case CSR_NUM_MSTATUSH: Bank::set_mstatush_MPELP(csrNext, Value::mstatush_MPELP(wv)); break;
        case CSR_NUM_MSECCFG: Bank::set_mseccfg_MLPE(csrNext, Value::mseccfg_MLPE(wv)); break;
        case CSR_NUM_MENVCFG: Bank::set_menvcfg_LPE(csrNext, Value::menvcfg_LPE(wv)); break;
        case CSR_NUM_MIP:
          Pending::set_CUSTOM(mipRegNext, Pending::CUSTOM(wv));
          if (supervisor) {
            Pending::set_SEIP(mipRegNext, Pending::SEIP(wv));
            Pending::set_STIP(mipRegNext, Pending::STIP(wv));
            Pending::set_SSIP(mipRegNext, Pending::SSIP(wv));
          }
          break;
        case CSR_NUM_MIE: {
          uint32_t mie = 0;
          Enable::set_CUSTOM(mie, Enable::CUSTOM(wv));
          Enable::set_MEIE(mie, Enable::MEIE(wv));
          Enable::set_SEIE(mie, Enable::SEIE(wv));
          Enable::set_MTIE(mie, Enable::MTIE(wv));
          Enable::set_STIE(mie, Enable::STIE(wv));
          Enable::set_MSIE(mie, Enable::MSIE(wv));
          Enable::set_SSIE(mie, Enable::SSIE(wv));
          Bank::set_mie(csrNext, mie);
          break;
        }
        case CSR_NUM_MTVEC:
        case CSR_NUM_STVEC: {
          auto vec = wv;
          Vec::set_mode(vec, Vec::mode(wv) == CSR_XTVEC_MODE_VECTORED);
          if (number == CSR_NUM_MTVEC) Bank::set_mtvec(csrNext, vec);
          else Bank::set_stvec(csrNext, vec);
          break;
        }
        case CSR_NUM_MCAUSE: Bank::set_mcause(csrNext, wv); break;
        case CSR_NUM_MTVAL: Bank::set_mtval(csrNext, wv); break;
        case CSR_NUM_MEPC: Bank::set_mepc(csrNext, wv & ~1u); break;
        case CSR_NUM_MSCRATCH: Bank::set_mscratch(csrNext, wv); break;
        case CSR_NUM_MCYCLE:
        case CSR_NUM_MCYCLEH: {
          auto mcycle = Bank::mcycle(csrReg);
          sv::put(mcycle, number == CSR_NUM_MCYCLEH ? 32 : 0, 32, wv);
          Bank::set_mcycle(csrNext, mcycle);
          break;
        }
        case CSR_NUM_MINSTRET:
        case CSR_NUM_MINSTRETH: {
          auto minstret = Bank::minstret(csrReg);
          sv::put(minstret, number == CSR_NUM_MINSTRETH ? 32 : 0, 32, wv);
          Bank::set_minstret(csrNext, minstret);
          d.minstretWritePending = true;
          break;
        }
        case CSR_NUM_FFLAGS:
        case CSR_NUM_FRM:
        case CSR_NUM_FCSR:
          if (number != CSR_NUM_FRM) Bank::set_fcsr_fflags(csrNext, wv);
          if (number != CSR_NUM_FFLAGS)
            Bank::set_fcsr_frm(csrNext, number == CSR_NUM_FRM ? wv : Value::fcsr_frm(wv));
          Bank::set_mstatus_FS(csrNext, FP_STATE_DIRTY);
          break;
        case CSR_NUM_SENVCFG: Bank::set_senvcfg_LPE(csrNext, Value::senvcfg_LPE(wv)); break;
        case CSR_NUM_SIP:
          if (Bank::mideleg_SSI(csrReg)) Pending::set_SSIP(mipRegNext, Pending::SSIP(wv));
          break;
        case CSR_NUM_SIE: {
          const auto mideleg = Bank::mideleg(csrReg);
          Bank::set_mie(csrNext, (Bank::mie(csrReg) & ~mideleg) | (wv & mideleg));
          break;
        }
        case CSR_NUM_SSCRATCH: Bank::set_sscratch(csrNext, wv); break;
        case CSR_NUM_SEPC: Bank::set_sepc(csrNext, wv & ~1u); break;
        case CSR_NUM_SCAUSE: Bank::set_scause(csrNext, wv); break;
        case CSR_NUM_STVAL: Bank::set_stval(csrNext, wv); break;
        case CSR_NUM_MEDELEG: {
          auto medeleg = wv;
          sv::put(medeleg, CSR_CAUSE_TRAP_CODE_DOUBLE_TRAP, 1, 0);
          sv::put(medeleg, CSR_CAUSE_TRAP_CODE_MCALL, 1, 0);
          Bank::set_medeleg(csrNext, medeleg);
          break;
        }
        case CSR_NUM_MEDELEGH: Bank::set_medelegh(csrNext, wv); break;
        case CSR_NUM_MIDELEG: {
          uint32_t mideleg = 0;
          Deleg::set_CUSTOM(mideleg, Deleg::CUSTOM(wv));
          Deleg::set_SEI(mideleg, Deleg::SEI(wv));
          Deleg::set_STI(mideleg, Deleg::STI(wv));
          Deleg::set_SSI(mideleg, Deleg::SSI(wv));
          Bank::set_mideleg(csrNext, mideleg);
          break;
        }
        default: break;
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   port_csrWholeOut port_fflags port_fpStateEnabled port_frm port_privilegeLevel port_xLPE
    const auto& csrReg = q.csrReg;
    const auto fs = Bank::mstatus_FS(csrReg);
    t.fpStateEnabled = fs != FP_STATE_OFF;
    out.port_fpStateEnabled = t.fpStateEnabled;
    out.port_fflags = Bank::fcsr_fflags(csrReg);
    out.port_frm = Bank::fcsr_frm(csrReg);
    out.port_privilegeLevel = q.privilegeLevel;
    out.port_xLPE = IsLandingPadEnabled(q, q.privilegeLevel);
    out.port_csrWholeOut = csrReg;
    Bank::set_mstatus_SD(out.port_csrWholeOut, fs == FP_STATE_DIRTY);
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
    using namespace rsd_cfg;
    const auto& csrReg = q.csrReg;
    const auto cause = in.port_excptCause;
    bool csrImplemented = false;
    t.rv = ReadCSR(q, in.port_csrNumber, csrImplemented);
    t.csrUnitTriggerExcpt = CSRAccessFault(in, q, t, csrImplemented);
    out.port_csrUnitTriggerExcpt = t.csrUnitTriggerExcpt;
    // MIP read/modify/write starts from software storage, not the wired readback.
    out.port_csrReadOut = in.port_csrNumber == CSR_NUM_MIP ? Bank::mip(csrReg) : t.rv;

    t.trapCode = ToTrapCodeFromExecState(cause, q.privilegeLevel);
    t.excptPrivilegeLevel = TrapPrivilegeLevel(q, Bank::medeleg(csrReg), t.trapCode);
    out.port_recoverELP_FromCSR = LP_NOT_EXPECTED;
    if (cause == EXEC_STATE_TRAP_MRET) {
      t.returnPrivilegeLevel = PRIVILEGE_LEVEL_M;
      if (Bank::misa_EXTENSIONS_U(csrReg)) t.returnPrivilegeLevel = Bank::mstatus_MPP(csrReg);
      out.port_excptTargetAddr = Bank::mepc(csrReg) & ~3u;
      if (IsLandingPadEnabled(q, t.returnPrivilegeLevel))
        out.port_recoverELP_FromCSR = Bank::mstatush_MPELP(csrReg);
    } else if (cause == EXEC_STATE_TRAP_SRET) {
      t.returnPrivilegeLevel = Bank::mstatus_SPP(csrReg) ? PRIVILEGE_LEVEL_S : PRIVILEGE_LEVEL_U;
      out.port_excptTargetAddr = Bank::sepc(csrReg) & ~3u;
      if (IsLandingPadEnabled(q, t.returnPrivilegeLevel))
        out.port_recoverELP_FromCSR = Bank::mstatus_SPELP(csrReg);
    } else {
      const auto vec = t.excptPrivilegeLevel == PRIVILEGE_LEVEL_M ? Bank::mtvec(csrReg) : Bank::stvec(csrReg);
      out.port_excptTargetAddr = (vec & ~3u) | CSR_XTVEC_BASE_PADDING;
    }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      GetCSRResetValue(d);
      return;
    }
    const auto& csrReg = q.csrReg;
    auto& csrNext = d.csrReg;
    d.regRetireNum = in.port_retireNum;
    auto minstretIncrement = q.regRetireNum;
    if (q.minstretWritePending && minstretIncrement != 0) {
      --minstretIncrement;
      d.minstretWritePending = false;
    }
    Bank::set_mcycle(csrNext, Bank::mcycle(csrReg) + 1);
    Bank::set_minstret(csrNext, Bank::minstret(csrReg) + minstretIncrement);

    auto mipRegNext = q.mipReg;
    if (in.port_triggerInterrupt) {
      const auto dest = TrapPrivilegeLevel(q, Bank::mideleg(csrReg), in.port_interruptCode);
      EnterTrap(q, d, dest, true, in.port_interruptCode, in.port_interruptRetAddr, 0, in.port_interruptELP);
    } else if (in.port_triggerExcpt) {
      HandleException(in, q, t, d);
    } else if (in.port_csrWE && !t.csrUnitTriggerExcpt) {
      WriteCSR(in, q, t, d, mipRegNext);
    } else if (in.port_fflagsWE) {
      Bank::set_fcsr_fflags(csrNext, in.port_fflagsData);
    }
    if (in.port_fpStateDirty && t.fpStateEnabled) Bank::set_mstatus_FS(csrNext, FP_STATE_DIRTY);

    // Publish pending writes on the same edge, combined with the wired sources.
    d.mipReg = mipRegNext;
    Bank::set_mip(csrNext, MipWired(in) | mipRegNext);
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
