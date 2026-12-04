// InterruptController model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module InterruptController, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/InterruptController_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/InterruptController_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/InterruptController_io.h"
struct InterruptController {
  using In = InterruptController_In; using Out = InterruptController_Out; using Care = InterruptController_Care; using Out_S = InterruptController_Out_S;
  using In_0 = InterruptController_In_0; using Out_0 = InterruptController_Out_0;
  using In_1 = InterruptController_In_1; using Out_1 = InterruptController_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool reqInterrupt = false;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // InterruptController.sv: ph_0 selects the interrupt and trap address.
    // ph_1 triggers the interrupt when the pipeline and recovery manager permit it.
    static constexpr unsigned PRIVILEGE_LEVEL_M = 3;
    static constexpr unsigned PRIVILEGE_LEVEL_S = 1;
    static constexpr unsigned CSR_XTVEC_MODE_VECTORED = 1;
    using InterruptCode = rsd_cfg::uint_for_t<rsd_cfg::CSR_CAUSE_INTERRUPT_CODE_WIDTH>;

    // InterruptController.sv:35 Select the highest-priority pending interrupt.
    LLMCPP_HELPER InterruptCode SelectInterruptCode(uint32_t pending) {
        if (pending >> 16) return 31 - __builtin_clz(pending);
        if (pending & (1u << 11)) return 11; // MEI
        if (pending & (1u << 3)) return 3;   // MSI
        if (pending & (1u << 7)) return 7;   // MTI
        if (pending & (1u << 9)) return 9;   // SEI
        if (pending & (1u << 1)) return 1;   // SSI
        if (pending & (1u << 5)) return 5;   // STI
        return 0;
    }

    // MemoryMapTypes.sv:63 Preserve the address tag when the PC is narrower.
    LLMCPP_HELPER uint32_t ToPC_FromAddr(uint32_t addr) {
        constexpr auto lowMask = (uint32_t{1} << (rsd_cfg::PC_WIDTH - 1)) - 1;
        constexpr auto tagMask = uint32_t{1} << (rsd_cfg::ADDR_WIDTH - 1);
        return (addr & lowMask) | ((addr & tagMask) >> (rsd_cfg::ADDR_WIDTH - rsd_cfg::PC_WIDTH));
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 5 outputs:
    //   csrUnit_interruptCode csrUnit_interruptELP csrUnit_interruptRetAddr ctrl_npStageSendBubbleLowerForInterrupt
    //   fetchStage_interruptAddrIn
    //   inputs that become readable at this phase (6):
    //     csrUnit_csrWholeOut csrUnit_privilegeLevel csrUnit_rst csrUnit_rstStart decodeStage_elpState
    //     fetchStage_pcOut
    using Csr = InterruptController_io::csrUnit_csrWholeOut_t;
    const auto& csrReg = in.csrUnit_csrWholeOut;
    const auto privilegeLevel = in.csrUnit_privilegeLevel;
    const uint32_t pending = Csr::mie(csrReg) & Csr::mip(csrReg) & 0xffff0aaau;
    const uint32_t delegated = Csr::mideleg(csrReg);
    const uint32_t machinePending = pending & ~delegated;
    const uint32_t supervisorPending = pending & delegated;
    const bool machineEnabled = privilegeLevel < PRIVILEGE_LEVEL_M || Csr::mstatus_MIE(csrReg);
    const bool machineValid = machinePending && machineEnabled;
    const bool supervisorValid = supervisorPending &&
        (privilegeLevel < PRIVILEGE_LEVEL_S ||
         (privilegeLevel == PRIVILEGE_LEVEL_S && Csr::mstatus_SIE(csrReg)));

    const bool interruptToSmode = !machineValid && supervisorValid;
    const InterruptCode interruptCode = SelectInterruptCode(
        machineValid ? machinePending : interruptToSmode ? supervisorPending : 0u);
    t.reqInterrupt = (machineValid || supervisorValid) && machineEnabled;

    const auto base = interruptToSmode ? Csr::stvec_base(csrReg) : Csr::mtvec_base(csrReg);
    const auto mode = interruptToSmode ? Csr::stvec_mode(csrReg) : Csr::mtvec_mode(csrReg);
    const uint32_t targetBase = base + (mode == CSR_XTVEC_MODE_VECTORED ? interruptCode : 0u);
    const uint32_t targetAddr = (targetBase << 2) | rsd_cfg::CSR_XTVEC_BASE_PADDING;

    out.csrUnit_interruptCode = interruptCode;
    out.csrUnit_interruptELP = in.decodeStage_elpState;
    out.csrUnit_interruptRetAddr = in.fetchStage_pcOut;
    out.ctrl_npStageSendBubbleLowerForInterrupt = t.reqInterrupt;
    out.fetchStage_interruptAddrIn = ToPC_FromAddr(targetAddr);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 3 outputs:
    //   csrUnit_triggerInterrupt decodeStage_setELP_OnInterrupt fetchStage_interruptAddrWE
    //   inputs that become readable at this phase (2):
    //     ctrl_wholePipelineEmpty recoveryManager_unableToStartRecovery
    const bool triggerInterrupt = t.reqInterrupt && in.ctrl_wholePipelineEmpty &&
        !in.recoveryManager_unableToStartRecovery;
    out.csrUnit_triggerInterrupt = triggerInterrupt;
    out.decodeStage_setELP_OnInterrupt = triggerInterrupt;
    out.fetchStage_interruptAddrWE = triggerInterrupt;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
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
static_assert(std::is_same_v<InterruptController::In, InterruptController_In> && std::is_same_v<InterruptController::Out, InterruptController_Out> && InterruptController::kFrameV3, "InterruptController: the generated frame was changed");
