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
      uint8_t reqInterrupt{};
      uint8_t interruptToSmode{};
      uint8_t interruptCode{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Privileged/InterruptController.sv: combinational interrupt selection. Phase 0
    // selects a destination and code and forms the target; phase 1 waits for an
    // empty pipeline and an available recovery manager before triggering it.
    using CSR = InterruptController_io::csrUnit_csrWholeOut_t;
    enum : uint8_t {
      PRIVILEGE_LEVEL_S = 1,
      PRIVILEGE_LEVEL_M = 3,
      CSR_CAUSE_INTERRUPT_CODE_S_SOFTWARE = 1,
      CSR_CAUSE_INTERRUPT_CODE_M_SOFTWARE = 3,
      CSR_CAUSE_INTERRUPT_CODE_S_TIMER = 5,
      CSR_CAUSE_INTERRUPT_CODE_M_TIMER = 7,
      CSR_CAUSE_INTERRUPT_CODE_S_EXTERNAL = 9,
      CSR_CAUSE_INTERRUPT_CODE_M_EXTERNAL = 11,
      CSR_XTVEC_MODE_VECTORED = 1
    };

    // Privileged/InterruptController.sv:38 SelectInterruptCode: custom interrupts
    // use a balanced highest-set-bit encoder; architected sources follow below.
    LLMCPP_HELPER uint8_t SelectInterruptCode(uint32_t pending) {
      uint8_t customCode = (pending & 0xff000000u) ? 8u : 0u;
      const uint8_t customHalf = (customCode & 8u) ? (pending >> 24) : (pending >> 16);
      customCode |= (customHalf & 0xf0u) ? 4u : 0u;
      const uint8_t customQuarter = (customCode & 4u) ? (customHalf >> 4) : customHalf;
      customCode |= (customQuarter & 0xcu) ? 2u : 0u;
      const uint8_t customPair = (customCode & 2u) ? (customQuarter >> 2) : customQuarter;
      customCode |= (customPair & 2u) ? 1u : 0u;

      if (pending & 0xffff0000u)
        return 0x10u | customCode;
      if (pending & (1u << CSR_CAUSE_INTERRUPT_CODE_M_EXTERNAL))
        return CSR_CAUSE_INTERRUPT_CODE_M_EXTERNAL;
      if (pending & (1u << CSR_CAUSE_INTERRUPT_CODE_M_SOFTWARE))
        return CSR_CAUSE_INTERRUPT_CODE_M_SOFTWARE;
      if (pending & (1u << CSR_CAUSE_INTERRUPT_CODE_M_TIMER))
        return CSR_CAUSE_INTERRUPT_CODE_M_TIMER;
      if (pending & (1u << CSR_CAUSE_INTERRUPT_CODE_S_EXTERNAL))
        return CSR_CAUSE_INTERRUPT_CODE_S_EXTERNAL;
      if (pending & (1u << CSR_CAUSE_INTERRUPT_CODE_S_SOFTWARE))
        return CSR_CAUSE_INTERRUPT_CODE_S_SOFTWARE;
      if (pending & (1u << CSR_CAUSE_INTERRUPT_CODE_S_TIMER))
        return CSR_CAUSE_INTERRUPT_CODE_S_TIMER;
      return 0;
    }

    // Privileged/InterruptController.sv:79-107 Mask unimplemented bits, split
    // delegated sources, select the highest-priority destination, then apply the
    // global M-mode mask to the request that stops fetch.
    LLMCPP_HELPER void interruptRequest(const In_0& in, Tmp& t) {
      const auto& csrWholeOut = in.csrUnit_csrWholeOut;
      const uint32_t pending = CSR::mie(csrWholeOut) & CSR::mip(csrWholeOut) & 0xffff0aaau;
      const uint32_t mideleg = CSR::mideleg(csrWholeOut);
      const uint32_t machinePending = pending & ~mideleg;
      const uint32_t supervisorPending = pending & mideleg;
      const bool machineValid = machinePending &&
          (in.csrUnit_privilegeLevel < PRIVILEGE_LEVEL_M || CSR::mstatus_MIE(csrWholeOut));
      const bool supervisorValid = supervisorPending &&
          (in.csrUnit_privilegeLevel < PRIVILEGE_LEVEL_S ||
           (in.csrUnit_privilegeLevel == PRIVILEGE_LEVEL_S && CSR::mstatus_SIE(csrWholeOut)));

      t.interruptToSmode = !machineValid && supervisorValid;
      t.interruptCode = machineValid ? SelectInterruptCode(machinePending) :
          supervisorValid ? SelectInterruptCode(supervisorPending) : 0;
      t.reqInterrupt = (machineValid || supervisorValid) &&
          (in.csrUnit_privilegeLevel < PRIVILEGE_LEVEL_M || CSR::mstatus_MIE(csrWholeOut));
    }

    // Privileged/InterruptController.sv:125-130 Select stvec only for an S-mode
    // destination; vectored mode adds the interrupt code to the 30-bit base.
    LLMCPP_HELPER uint32_t interruptTargetAddr(const In_0& in, const Tmp& t) {
      const auto& csrWholeOut = in.csrUnit_csrWholeOut;
      uint32_t base = t.interruptToSmode ? CSR::stvec_base(csrWholeOut) : CSR::mtvec_base(csrWholeOut);
      const uint8_t mode = t.interruptToSmode ? CSR::stvec_mode(csrWholeOut) : CSR::mtvec_mode(csrWholeOut);
      if (mode == CSR_XTVEC_MODE_VECTORED)
        base += t.interruptCode;
      return base << 2;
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
    interruptRequest(in, t);
    out.csrUnit_interruptCode = t.interruptCode;
    out.csrUnit_interruptELP = in.decodeStage_elpState;
    out.csrUnit_interruptRetAddr = in.fetchStage_pcOut;
    out.ctrl_npStageSendBubbleLowerForInterrupt = t.reqInterrupt;
    out.fetchStage_interruptAddrIn = interruptTargetAddr(in, t);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 3 outputs:
    //   csrUnit_triggerInterrupt decodeStage_setELP_OnInterrupt fetchStage_interruptAddrWE
    //   inputs that become readable at this phase (2):
    //     ctrl_wholePipelineEmpty recoveryManager_unableToStartRecovery
    // Privileged/InterruptController.sv:115-134 Trigger only after the pipeline
    // drains and any recovery-manager PC update can start safely.
    const uint8_t triggerInterrupt = in.ctrl_wholePipelineEmpty &&
        !in.recoveryManager_unableToStartRecovery && t.reqInterrupt;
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
