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
      bool reqInterrupt{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // InterruptController.sv: phase 0 selects the interrupt and its target;
    // phase 1 waits for the pipeline to drain and recovery to be ready.
    using CSR = InterruptController_io::csrUnit_csrWholeOut_t;
    using CSR_CAUSE_InterruptCodePath = rsd_cfg::uint_for_t<rsd_cfg::CSR_CAUSE_INTERRUPT_CODE_WIDTH>;
    using DataPath = rsd_cfg::uint_for_t<rsd_cfg::DATA_WIDTH>;
    using PC_Path = rsd_cfg::uint_for_t<rsd_cfg::PC_WIDTH>;

    struct InterruptRequestPath {
      bool valid;
      bool toSmode;
      CSR_CAUSE_InterruptCodePath code;
    };

    static constexpr unsigned PRIVILEGE_LEVEL_M = 3;
    static constexpr unsigned PRIVILEGE_LEVEL_S = 1;
    static constexpr unsigned CSR_XTVEC_MODE_VECTORED = 1;
    static constexpr CSR_CAUSE_InterruptCodePath CSR_CAUSE_INTERRUPT_CODE_M_EXTERNAL = 11;
    static constexpr CSR_CAUSE_InterruptCodePath CSR_CAUSE_INTERRUPT_CODE_M_SOFTWARE = 3;
    static constexpr CSR_CAUSE_InterruptCodePath CSR_CAUSE_INTERRUPT_CODE_M_TIMER = 7;
    static constexpr CSR_CAUSE_InterruptCodePath CSR_CAUSE_INTERRUPT_CODE_S_EXTERNAL = 9;
    static constexpr CSR_CAUSE_InterruptCodePath CSR_CAUSE_INTERRUPT_CODE_S_SOFTWARE = 1;
    static constexpr CSR_CAUSE_InterruptCodePath CSR_CAUSE_INTERRUPT_CODE_S_TIMER = 5;
    static constexpr DataPath customInterruptMask = 0xffff0000u;

    // Privileged/InterruptController.sv:38 Encode priority within one destination.
    LLMCPP_HELPER CSR_CAUSE_InterruptCodePath SelectInterruptCode(DataPath pending) {
      if (const auto customPending = pending & customInterruptMask)
        return 63 - __builtin_clzll(customPending);

      constexpr CSR_CAUSE_InterruptCodePath priority[] = {
        CSR_CAUSE_INTERRUPT_CODE_M_EXTERNAL, CSR_CAUSE_INTERRUPT_CODE_M_SOFTWARE,
        CSR_CAUSE_INTERRUPT_CODE_M_TIMER, CSR_CAUSE_INTERRUPT_CODE_S_EXTERNAL,
        CSR_CAUSE_INTERRUPT_CODE_S_SOFTWARE, CSR_CAUSE_INTERRUPT_CODE_S_TIMER
      };
      for (const auto code : priority) {
        if (pending & (1u << code)) return code;
      }
      return 0;
    }

    // Privileged/InterruptController.sv:79 Prefer an eligible machine interrupt to any supervisor interrupt.
    LLMCPP_HELPER InterruptRequestPath SelectInterruptRequest(const In_0& in, bool machineEnabled) {
      const auto& csrReg = in.csrUnit_csrWholeOut;
      const DataPath pending = CSR::mie(csrReg) & CSR::mip(csrReg) & 0xffff0aaau;
      if (!pending) return {};

      const DataPath mideleg = CSR::mideleg(csrReg);
      const DataPath machinePending = pending & ~mideleg;
      if (machinePending && machineEnabled)
        return {true, false, SelectInterruptCode(machinePending)};

      const DataPath supervisorPending = pending & mideleg;
      const auto privilegeLevel = in.csrUnit_privilegeLevel;
      if (supervisorPending && (privilegeLevel < PRIVILEGE_LEVEL_S ||
          (privilegeLevel == PRIVILEGE_LEVEL_S && CSR::mstatus_SIE(csrReg))))
        return {true, true, SelectInterruptCode(supervisorPending)};
      return {};
    }

    // Privileged/InterruptController.sv:115 Do not interrupt an in-flight recovery.
    LLMCPP_HELPER bool TriggerInterrupt(const In_1& in, bool reqInterrupt) {
      return reqInterrupt && in.ctrl_wholePipelineEmpty && !in.recoveryManager_unableToStartRecovery;
    }

    // Privileged/InterruptController.sv:125 Form the target even when no interrupt fires.
    LLMCPP_HELPER PC_Path InterruptTargetAddr(const In_0& in, const InterruptRequestPath& interruptRequest) {
      const auto& csrReg = in.csrUnit_csrWholeOut;
      const auto interruptXtvec = interruptRequest.toSmode ? CSR::stvec(csrReg) : CSR::mtvec(csrReg);
      auto base = rsd::pk::CSR_XTVEC_Path::base(interruptXtvec);
      if (rsd::pk::CSR_XTVEC_Path::mode(interruptXtvec) == CSR_XTVEC_MODE_VECTORED)
        base += interruptRequest.code;

      rsd_cfg::uint_for_t<rsd_cfg::ADDR_WIDTH> addr = 0;
      rsd::pk::CSR_XTVEC_Path::set_base(addr, base);
      rsd::pk::CSR_XTVEC_Path::set_mode(addr, rsd_cfg::CSR_XTVEC_BASE_PADDING);
      if constexpr (rsd_cfg::PC_TAG == 0) return addr;
      return (sv::bits(addr, rsd_cfg::ADDR_WIDTH - 1, 1) << (rsd_cfg::PC_WIDTH - 1)) |
             sv::bits(addr, 0, rsd_cfg::PC_WIDTH - 1);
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
    const bool machineEnabled = in.csrUnit_privilegeLevel < PRIVILEGE_LEVEL_M ||
                                CSR::mstatus_MIE(in.csrUnit_csrWholeOut);
    const auto interruptRequest = SelectInterruptRequest(in, machineEnabled);
    t.reqInterrupt = interruptRequest.valid && machineEnabled;
    out.ctrl_npStageSendBubbleLowerForInterrupt = t.reqInterrupt;
    out.csrUnit_interruptCode = interruptRequest.code;
    out.csrUnit_interruptELP = in.decodeStage_elpState;
    out.csrUnit_interruptRetAddr = in.fetchStage_pcOut;
    out.fetchStage_interruptAddrIn = InterruptTargetAddr(in, interruptRequest);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 3 outputs:
    //   csrUnit_triggerInterrupt decodeStage_setELP_OnInterrupt fetchStage_interruptAddrWE
    //   inputs that become readable at this phase (2):
    //     ctrl_wholePipelineEmpty recoveryManager_unableToStartRecovery
    const bool triggerInterrupt = TriggerInterrupt(in, t.reqInterrupt);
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
