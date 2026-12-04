// Controller model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module Controller, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/Controller_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/Controller_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/Controller_io.h"
struct Controller {
  using In = Controller_In; using Out = Controller_Out; using Care = Controller_Care; using Out_S = Controller_Out_S;
  using In_0 = Controller_In_0; using Out_0 = Controller_Out_0;
  using In_1 = Controller_In_1; using Out_1 = Controller_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Controller is combinational. Phase 0 drives dispatch and back-end
    // controls; phase 1 resolves the remaining front-end controls and emptiness.
    LLMCPP_HELPER uint8_t pipeControl(bool stall, bool clear) {
      uint8_t control = 0;
      rsd::pk::PipelineControll::set_stall(control, stall);
      rsd::pk::PipelineControll::set_clear(control, clear);
      return control;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 5 outputs:
    //   port_backEnd port_cmStage port_dsStage port_isStage port_scStage
    //   inputs that become readable at this phase (11):
    //     port_activeListEmpty port_cmStageFlushUpper port_idStageEmpty port_idStageStallUpper port_ifStageEmpty
    //     port_isStageStallUpper port_npStageSendBubbleLower port_pdStageEmpty port_rnStageEmpty
    //     port_rnStageFlushUpper port_rst
    // Controller.sv:36 Dispatch clears on reset or a commit flush.
    out.port_dsStage = pipeControl(false, in.port_rst || in.port_cmStageFlushUpper);

    // Controller.sv:139 Issue stalls propagate to the scheduler unless reset is active.
    out.port_backEnd = out.port_cmStage = pipeControl(false, in.port_rst);
    out.port_scStage = out.port_isStage =
        pipeControl(!in.port_rst && in.port_isStageStallUpper, in.port_rst);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 7 outputs:
    //   port_idStage port_ifStage port_npStage port_pdStage port_rnStage port_stallByDecodeStage
    //   port_wholePipelineEmpty
    //   inputs that become readable at this phase (3):
    //     port_ifStageSendBubbleLower port_npStageSendBubbleLowerForInterrupt port_rnStageSendBubbleLower
    // Controller.sv:36 Resolve front-end requests in downstream priority order.
    const auto run = pipeControl(false, false);
    const auto clear = pipeControl(false, true);
    const auto stall = pipeControl(true, false);
    const auto bubble = pipeControl(true, true);
    out.port_npStage = out.port_ifStage = out.port_pdStage =
        out.port_idStage = out.port_rnStage = run;
    out.port_stallByDecodeStage = false;

    if (in.port_rst) {
      out.port_npStage = out.port_ifStage = out.port_pdStage =
          out.port_idStage = out.port_rnStage = clear;
    } else if (in.port_cmStageFlushUpper) {
      out.port_ifStage = out.port_pdStage = out.port_idStage = out.port_rnStage = clear;
    } else if (in.port_rnStageSendBubbleLower) {
      out.port_npStage = out.port_ifStage = out.port_pdStage = out.port_idStage = stall;
      out.port_rnStage = bubble;
    } else if (in.port_rnStageFlushUpper) {
      out.port_ifStage = out.port_pdStage = out.port_idStage = clear;
    } else if (in.port_idStageStallUpper) {
      out.port_npStage = out.port_ifStage = out.port_pdStage = out.port_idStage = stall;
      out.port_stallByDecodeStage = true;
    } else if (in.port_ifStageSendBubbleLower) {
      out.port_npStage = out.port_ifStage = bubble;
    } else if (in.port_npStageSendBubbleLower || in.port_npStageSendBubbleLowerForInterrupt) {
      out.port_npStage = bubble;
    }

    // Controller.sv:179 The pipeline can be empty only when next-PC clears.
    out.port_wholePipelineEmpty = Controller_io::port_npStage_t::clear(out.port_npStage) &&
        in.port_ifStageEmpty && in.port_pdStageEmpty && in.port_idStageEmpty &&
        in.port_rnStageEmpty && in.port_activeListEmpty;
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
static_assert(std::is_same_v<Controller::In, Controller_In> && std::is_same_v<Controller::Out, Controller_Out> && Controller::kFrameV3, "Controller: the generated frame was changed");
