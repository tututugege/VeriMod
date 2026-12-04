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
      llmcpp::BV<CSR_Unit_io::port_csrWholeOut_t::W> csrReg{};
      uint32_t mipReg{};
      uint8_t privilegeLevel{};
      uint8_t regRetireNum{};
      bool minstretWritePending{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint32_t rv{};
      uint8_t trapCode{};
      uint8_t excptPrivilegeLevel{};
      uint8_t returnPrivilegeLevel{};
      bool csrUnitTriggerExcpt{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Privileged/CSR_Unit.sv. ph_state publishes registered CSRs and execution
    // state. ph_0 handles CSR reads, access checks, and exception recovery.
    // ph_next clocks CSR writes, traps, interrupt pending bits, and counters.
    using Body = CSR_Unit_io::port_csrWholeOut_t;
    using Status = rsd::pk::CSR_MSTATUS_Path;
    using Isa = rsd::pk::CSR_MISA_Path;
    using Pending = rsd::pk::CSR_MIP_Path;

    enum CsrNumber : uint16_t {
      FFLAGS = 0x001, FRM = 0x002, FCSR = 0x003,
      SSTATUS = 0x100, SIE = 0x104, STVEC = 0x105, SCOUNTEREN = 0x106,
      SENVCFG = 0x10a, SSCRATCH = 0x140, SEPC = 0x141, SCAUSE = 0x142,
      STVAL = 0x143, SIP = 0x144, SATP = 0x180,
      MSTATUS = 0x300, MISA = 0x301, MEDELEG = 0x302, MIDELEG = 0x303,
      MIE = 0x304, MTVEC = 0x305, MCOUNTEREN = 0x306, MENVCFG = 0x30a,
      MSTATUSH = 0x310, MEDELEGH = 0x312, MENVCFGH = 0x31a,
      MSCRATCH = 0x340, MEPC = 0x341, MCAUSE = 0x342, MTVAL = 0x343,
      MIP = 0x344, MSECCFG = 0x747, MSECCFGH = 0x757,
      MCYCLE = 0xb00, MINSTRET = 0xb02,
      MHPMCOUNTER3 = 0xb03, MHPMCOUNTER4 = 0xb04, MHPMCOUNTER5 = 0xb05, MHPMCOUNTER6 = 0xb06,
      MCYCLEH = 0xb80, MINSTRETH = 0xb82,
      MVENDORID = 0xf11, MARCHID = 0xf12, MIMPID = 0xf13, MHARTID = 0xf14
    };

    enum ExecutionState : uint8_t {
      Ecall = 4, Ebreak, Sret, Mret,
      LoadMisaligned, LoadViolation, StoreMisaligned, StoreViolation,
      InsnIllegal, InsnViolation, InsnMisaligned, LandingPadFault = 17
    };

    static constexpr uint8_t User = 0, Supervisor = 1, Machine = 3;
    static constexpr uint8_t FpOff = 0, FpDirty = 3;
    static constexpr uint8_t CsrSet = 2, CsrClear = 3;
    static constexpr uint8_t MachineEcallCode = 11, DoubleTrapCode = 16;
    static constexpr uint32_t AlignMask = 3u;
    static constexpr uint32_t FsMask = 3u << 13;
    static constexpr uint32_t SharedSupervisorStatus =
        (1u << 23) | (1u << 19) | (1u << 18) | (1u << 8) | (1u << 5) | (1u << 1);
    static constexpr uint32_t SupervisorStatus = SharedSupervisorStatus | (1u << 22) | (1u << 20);
    static constexpr uint32_t UserStatus = (1u << 17) | (3u << 11);
    static constexpr uint32_t MachineStatus = FsMask | (1u << 7) | (1u << 3);
    static constexpr uint32_t SupervisorInterrupts = (1u << 9) | (1u << 5) | (1u << 1);
    static constexpr uint32_t MachineInterrupts = (1u << 11) | (1u << 7) | (1u << 3);
    static constexpr uint32_t CustomInterrupts = 0xffff0000u;

    // Privileged/CSR_Unit.sv:36 Reset ISA and privilege.
    LLMCPP_HELPER void reset(D& d) {
      d.csrReg = {};
      Body::set_misa_MXL(d.csrReg, 1);
      Body::set_misa_EXTENSIONS_I(d.csrReg, 1);
      Body::set_misa_EXTENSIONS_M(d.csrReg, 1);
      Body::set_misa_EXTENSIONS_A(d.csrReg, 1);
      Body::set_misa_EXTENSIONS_F(d.csrReg, 1);
      Body::set_misa_EXTENSIONS_U(d.csrReg, 1);
      Body::set_misa_EXTENSIONS_S(d.csrReg, 1);
      d.mipReg = 0;
      d.regRetireNum = 0;
      d.minstretWritePending = false;
      d.privilegeLevel = Machine;
    }

    // Privileged/CSR_Unit.sv:91 External and software pending sources.
    LLMCPP_HELPER uint32_t mipWired(const In& in) {
      uint32_t wired = 0;
      Pending::set_MEIP(wired, in.plicUnit_reqExternalInterrupt & 1);
      Pending::set_SEIP(wired, in.plicUnit_reqExternalInterrupt >> 1);
      Pending::set_MTIP(wired, in.port_reqTimerInterrupt);
      Pending::set_MSIP(wired, in.port_msip);
      return wired;
    }

    // Privileged/CSR_UnitTypes.sv:241 Exception encoding used for delegation.
    LLMCPP_HELPER uint8_t trapCodeFromExecState(uint8_t state, uint8_t privilege) {
      switch (state) {
        case Ecall:
          switch (privilege) {
            case User: return 8;
            case Supervisor: return 9;
            case Machine: return MachineEcallCode;
            default: return 14;
          }
        case Ebreak: return 3;
        case LoadMisaligned: return 4;
        case LoadViolation: return 5;
        case StoreMisaligned: return 6;
        case StoreViolation: return 7;
        case InsnIllegal: return 2;
        case InsnViolation: return 1;
        case InsnMisaligned: return 0;
        case LandingPadFault: return 18;
        default: return 14;
      }
    }

    // Privileged/CSR_UnitTypes.sv:390 Landing-pad enable by privilege.
    LLMCPP_HELPER bool isLandingPadEnabled(const Q& q, uint8_t privilege) {
      const auto& csr = q.csrReg;
      const bool supervisor = Body::misa_EXTENSIONS_S(csr);
      switch (privilege) {
        case Machine: return Body::mseccfg_MLPE(csr);
        case Supervisor: return supervisor && Body::menvcfg_LPE(csr);
        case User:
          return Body::misa_EXTENSIONS_U(csr) &&
              (supervisor ? Body::senvcfg_LPE(csr) : Body::menvcfg_LPE(csr));
        default: return false;
      }
    }

    // Privileged/CSR_Unit.sv:130 Select the trap handler's privilege.
    LLMCPP_HELPER uint8_t trapPrivilege(const Q& q, uint32_t delegation, uint8_t code) {
      return q.privilegeLevel != Machine && Body::misa_EXTENSIONS_S(q.csrReg) &&
          (delegation & (1u << code)) ? Supervisor : Machine;
    }

    // Privileged/CSR_Unit.sv:140 CSR views and implementation checks.
    LLMCPP_HELPER uint32_t readCSR(uint16_t number, const Q& q, const In_0& in, bool& implemented) {
      const auto& csr = q.csrReg;
      const bool supervisor = Body::misa_EXTENSIONS_S(csr);
      const bool user = Body::misa_EXTENSIONS_U(csr);
      implemented = true;
      switch (number) {
        case MSTATUS: {
          uint32_t value = Body::mstatus(csr);
          Status::set_SD(value, Status::FS(value) == FpDirty);
          if (!supervisor) value &= ~SupervisorStatus;
          if (!user) value &= ~UserStatus;
          return value;
        }
        case MIP: return q.mipReg;
        case MSTATUSH: return Body::mstatush(csr);
        case MSECCFG: return Body::mseccfg(csr);
        case MENVCFG:
        case MENVCFGH:
          implemented = user;
          return number == MENVCFG ? Body::menvcfg(csr) : 0;
        case MIE: return Body::mie(csr);
        case MCAUSE: return Body::mcause(csr);
        case MTVEC: return Body::mtvec(csr);
        case MTVAL: return Body::mtval(csr);
        case MEPC: return Body::mepc(csr) & ~AlignMask;
        case MSCRATCH: return Body::mscratch(csr);
        case MISA: return Body::misa(csr);
        case MSECCFGH: case MVENDORID: case MARCHID: case MIMPID: case MHARTID:
        case MCOUNTEREN: return 0;
        case MCYCLE: return Body::mcycle(csr);
        case MCYCLEH: return Body::mcycle(csr) >> 32;
        case MINSTRET: return Body::minstret(csr);
        case MINSTRETH: return Body::minstret(csr) >> 32;
        case MHPMCOUNTER3: return rsd::pk::PerfCounterPath::numLoadMiss(in.perfCounter_perfCounter);
        case MHPMCOUNTER4: return rsd::pk::PerfCounterPath::numStoreMiss(in.perfCounter_perfCounter);
        case MHPMCOUNTER5: return rsd::pk::PerfCounterPath::numIC_Miss(in.perfCounter_perfCounter);
        case MHPMCOUNTER6: return rsd::pk::PerfCounterPath::numBranchPredMiss(in.perfCounter_perfCounter);
        case FFLAGS: return Body::fcsr_fflags(csr);
        case FRM: return Body::fcsr_frm(csr);
        case FCSR: return Body::fcsr(csr);
        default: break;
      }
      if (supervisor) {
        switch (number) {
          case SSTATUS: {
            uint32_t value = Body::mstatus(csr) & (SharedSupervisorStatus | FsMask);
            Status::set_SD(value, Status::FS(value) == FpDirty);
            return value;
          }
          case SENVCFG: return Body::senvcfg(csr);
          case SIP: return Body::mip(csr) & Body::mideleg(csr);
          case SIE: return Body::mie(csr) & Body::mideleg(csr);
          case STVEC: return Body::stvec(csr);
          case SSCRATCH: return Body::sscratch(csr);
          case SEPC: return Body::sepc(csr) & ~AlignMask;
          case SCAUSE: return Body::scause(csr);
          case STVAL: return Body::stval(csr);
          case SCOUNTEREN: case SATP: return 0;
          case MEDELEG: return Body::medeleg(csr);
          case MEDELEGH: return Body::medelegh(csr);
          case MIDELEG: return Body::mideleg(csr);
          default: break;
        }
      }
      implemented = false;
      return 0;
    }

    // Privileged/CSR_Unit.sv:268 Trap entry and xRET update the status stack.
    LLMCPP_HELPER uint32_t addrFromPC(uint32_t pc) {
      constexpr unsigned tag = rsd_cfg::PC_TAG;
      constexpr uint32_t top = 1u << (rsd_cfg::PC_WIDTH - 1);
      return ((pc & top) << tag) | (pc & (top - 1));
    }

    LLMCPP_HELPER void enterTrap(const Q& q, D& d, uint8_t privilege, bool interrupt,
                                uint8_t code, uint32_t pc, uint32_t value, uint8_t elp) {
      const auto& csr = q.csrReg;
      auto& next = d.csrReg;
      d.privilegeLevel = privilege;
      if (privilege == Machine) {
        Body::set_mstatus_MPIE(next, Body::mstatus_MIE(csr));
        Body::set_mstatus_MIE(next, 0);
        Body::set_mstatus_MPP(next, q.privilegeLevel);
        Body::set_mepc(next, addrFromPC(pc));
        Body::set_mtval(next, value);
        Body::set_mcause_isInterrupt(next, interrupt);
        Body::set_mcause_code(next, code);
        Body::set_mstatush_MPELP(next, elp);
      } else {
        Body::set_mstatus_SPIE(next, Body::mstatus_SIE(csr));
        Body::set_mstatus_SIE(next, 0);
        Body::set_mstatus_SPP(next, q.privilegeLevel == Supervisor);
        Body::set_sepc(next, addrFromPC(pc));
        Body::set_stval(next, value);
        Body::set_scause_isInterrupt(next, interrupt);
        Body::set_scause_code(next, code);
        Body::set_mstatus_SPELP(next, elp);
      }
    }

    LLMCPP_HELPER void returnFromTrap(const Q& q, D& d, uint8_t privilege, bool mret) {
      const auto& csr = q.csrReg;
      auto& next = d.csrReg;
      d.privilegeLevel = privilege;
      if (mret) {
        Body::set_mstatush_MPELP(next, 0);
        Body::set_mstatus_MIE(next, Body::mstatus_MPIE(csr));
        Body::set_mstatus_MPIE(next, 1);
        Body::set_mstatus_MPP(next, User);
      } else {
        Body::set_mstatus_SPELP(next, 0);
        Body::set_mstatus_SIE(next, Body::mstatus_SPIE(csr));
        Body::set_mstatus_SPIE(next, 1);
        Body::set_mstatus_SPP(next, 0);
      }
      if (privilege != Machine) Body::set_mstatus_MPRV(next, 0);
    }

    // Privileged/CSR_Unit.sv:347 CSR write masks and aliases.
    LLMCPP_HELPER uint32_t replaceBits(uint32_t old, uint32_t value, uint32_t mask) {
      return (old & ~mask) | (value & mask);
    }

    LLMCPP_HELPER void writeCSR(uint16_t number, uint32_t value, const Q& q, D& d) {
      const auto& csr = q.csrReg;
      auto& next = d.csrReg;
      const bool supervisor = Body::misa_EXTENSIONS_S(csr);
      const bool user = Body::misa_EXTENSIONS_U(csr);

      switch (number) {
        case MISA:
          Body::set_misa_EXTENSIONS_U(next, Isa::EXTENSIONS_U(value));
          Body::set_misa_EXTENSIONS_S(next, Isa::EXTENSIONS_S(value) && Isa::EXTENSIONS_U(value));
          break;
        case MSTATUS:
        case SSTATUS: {
          const uint32_t mask = number == MSTATUS
              ? MachineStatus | (supervisor ? SupervisorStatus : 0) | (user ? UserStatus : 0)
              : SharedSupervisorStatus | FsMask;
          uint32_t status = replaceBits(Body::mstatus(csr), value, mask);
          const auto mpp = Status::MPP(status);
          if (!(mpp == Machine || (mpp == Supervisor && supervisor) || (mpp == User && user)))
            Status::set_MPP(status, Body::mstatus_MPP(csr));
          Body::set_mstatus(next, status);
          break;
        }
        case MSTATUSH: Body::set_mstatush_MPELP(next, rsd::pk::CSR_MSTATUSH_Path::MPELP(value)); break;
        case MSECCFG: Body::set_mseccfg_MLPE(next, rsd::pk::CSR_MSECCFG_Path::MLPE(value)); break;
        case MENVCFG: Body::set_menvcfg_LPE(next, rsd::pk::CSR_ENVCFG_Path::LPE(value)); break;
        case SENVCFG: Body::set_senvcfg_LPE(next, rsd::pk::CSR_ENVCFG_Path::LPE(value)); break;
        case MIP:
          d.mipReg = replaceBits(q.mipReg, value, CustomInterrupts | (supervisor ? SupervisorInterrupts : 0));
          break;
        case SIP:
          if (Body::mideleg_SSI(csr)) Pending::set_SSIP(d.mipReg, Pending::SSIP(value));
          break;
        case MIE: Body::set_mie(next, value & (CustomInterrupts | MachineInterrupts | SupervisorInterrupts)); break;
        case SIE: Body::set_mie(next, replaceBits(Body::mie(csr), value, Body::mideleg(csr))); break;
        case MCAUSE: Body::set_mcause(next, value); break;
        case SCAUSE: Body::set_scause(next, value); break;
        case MTVEC: Body::set_mtvec(next, (value & ~AlignMask) | ((value & AlignMask) == 1)); break;
        case STVEC: Body::set_stvec(next, (value & ~AlignMask) | ((value & AlignMask) == 1)); break;
        case MTVAL: Body::set_mtval(next, value); break;
        case STVAL: Body::set_stval(next, value); break;
        case MEPC: Body::set_mepc(next, value & ~1u); break;
        case SEPC: Body::set_sepc(next, value & ~1u); break;
        case MSCRATCH: Body::set_mscratch(next, value); break;
        case SSCRATCH: Body::set_sscratch(next, value); break;
        case MCYCLE: Body::set_mcycle(next, (Body::mcycle(csr) & 0xffffffff00000000ull) | value); break;
        case MCYCLEH: Body::set_mcycle(next, (uint64_t{value} << 32) | (Body::mcycle(csr) & 0xffffffffu)); break;
        case MINSTRET:
          Body::set_minstret(next, (Body::minstret(csr) & 0xffffffff00000000ull) | value);
          d.minstretWritePending = true;
          break;
        case MINSTRETH:
          Body::set_minstret(next, (uint64_t{value} << 32) | (Body::minstret(csr) & 0xffffffffu));
          d.minstretWritePending = true;
          break;
        case FFLAGS:
          Body::set_fcsr_fflags(next, value & ((1u << CSR_Unit_io::port_fflags_t::W) - 1));
          Body::set_mstatus_FS(next, FpDirty);
          break;
        case FRM:
          Body::set_fcsr_frm(next, value & 7u);
          Body::set_mstatus_FS(next, FpDirty);
          break;
        case FCSR:
          Body::set_fcsr(next, value & 0xffu);
          Body::set_mstatus_FS(next, FpDirty);
          break;
        case MEDELEG: Body::set_medeleg(next, value & ~((1u << DoubleTrapCode) | (1u << MachineEcallCode))); break;
        case MEDELEGH: Body::set_medelegh(next, value); break;
        case MIDELEG: Body::set_mideleg(next, value & (CustomInterrupts | SupervisorInterrupts)); break;
        default: break;
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   port_csrWholeOut port_fflags port_fpStateEnabled port_frm port_privilegeLevel port_xLPE
    out.port_csrWholeOut = q.csrReg;
    const auto fs = Body::mstatus_FS(q.csrReg);
    Body::set_mstatus_SD(out.port_csrWholeOut, fs == FpDirty);
    out.port_fflags = Body::fcsr_fflags(q.csrReg);
    out.port_frm = Body::fcsr_frm(q.csrReg);
    out.port_fpStateEnabled = fs != FpOff;
    out.port_privilegeLevel = q.privilegeLevel;
    out.port_xLPE = isLandingPadEnabled(q, q.privilegeLevel);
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
    const auto& csr = q.csrReg;
    const auto number = in.port_csrNumber;
    bool implemented;
    t.rv = readCSR(number, q, in, implemented);
    out.port_csrReadOut = number == MIP ? Body::mip(csr) : t.rv;

    const bool fpCSR = number == FFLAGS || number == FRM || number == FCSR;
    t.csrUnitTriggerExcpt = (in.port_csrRE || in.port_csrWE) &&
        (!implemented || q.privilegeLevel < ((number >> 8) & 3) ||
         (in.port_csrWE && (number >> 10) == 3) ||
         (fpCSR && Body::mstatus_FS(csr) == FpOff) ||
         (number == SATP && q.privilegeLevel == Supervisor && Body::mstatus_TVM(csr)));
    out.port_csrUnitTriggerExcpt = t.csrUnitTriggerExcpt;

    const auto cause = in.port_excptCause;
    t.trapCode = trapCodeFromExecState(cause, q.privilegeLevel);
    t.excptPrivilegeLevel = trapPrivilege(q, Body::medeleg(csr), t.trapCode);
    out.port_recoverELP_FromCSR = 0;
    if (cause == Mret) {
      t.returnPrivilegeLevel = Body::misa_EXTENSIONS_U(csr) ? Body::mstatus_MPP(csr) : Machine;
      out.port_excptTargetAddr = Body::mepc(csr) & ~AlignMask;
      if (isLandingPadEnabled(q, t.returnPrivilegeLevel))
        out.port_recoverELP_FromCSR = Body::mstatush_MPELP(csr);
    } else if (cause == Sret) {
      t.returnPrivilegeLevel = Body::mstatus_SPP(csr) ? Supervisor : User;
      out.port_excptTargetAddr = Body::sepc(csr) & ~AlignMask;
      if (isLandingPadEnabled(q, t.returnPrivilegeLevel))
        out.port_recoverELP_FromCSR = Body::mstatus_SPELP(csr);
    } else {
      out.port_excptTargetAddr = (t.excptPrivilegeLevel == Machine
          ? Body::mtvec(csr) : Body::stvec(csr)) & ~AlignMask;
    }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      reset(d);
      return;
    }

    const auto& csr = q.csrReg;
    const bool retireWriter = q.minstretWritePending && q.regRetireNum != 0;
    d.regRetireNum = in.port_retireNum;
    d.minstretWritePending = q.minstretWritePending && !retireWriter;
    Body::set_mcycle(d.csrReg, Body::mcycle(csr) + 1);
    Body::set_minstret(d.csrReg, Body::minstret(csr) + q.regRetireNum - retireWriter);

    if (in.port_triggerInterrupt) {
      const auto privilege = trapPrivilege(q, Body::mideleg(csr), in.port_interruptCode);
      enterTrap(q, d, privilege, true, in.port_interruptCode,
                in.port_interruptRetAddr, 0, in.port_interruptELP);
    } else if (in.port_triggerExcpt) {
      const auto cause = in.port_excptCause;
      if (cause == Mret || cause == Sret) {
        returnFromTrap(q, d, t.returnPrivilegeLevel, cause == Mret);
      } else {
        const uint32_t trapValue = cause == LandingPadFault ? 2u :
            cause == InsnIllegal ? 0u : in.port_excptCauseDataAddr;
        enterTrap(q, d, t.excptPrivilegeLevel, false, t.trapCode,
                  in.port_excptCauseAddr, trapValue, in.port_excptELP);
      }
    } else if (in.port_csrWE && !t.csrUnitTriggerExcpt) {
      uint32_t value = in.port_csrWriteIn;
      if (in.port_csrCode == CsrSet) value |= t.rv;
      if (in.port_csrCode == CsrClear) value = t.rv & ~value;
      writeCSR(in.port_csrNumber, value, q, d);
    } else if (in.port_fflagsWE) {
      Body::set_fcsr_fflags(d.csrReg, in.port_fflagsData);
    }

    if (in.port_fpStateDirty && Body::mstatus_FS(csr) != FpOff)
      Body::set_mstatus_FS(d.csrReg, FpDirty);
    // Publish software pending bits on the edge that stores the write.
    Body::set_mip(d.csrReg, mipWired(in) | d.mipReg);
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
