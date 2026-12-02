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
      bool clearFrontEnd{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Controller.sv: combinational only. Phase 0 drives dispatch and back-end
    // controls; phase 1 resolves the remaining front-end controls and emptiness.
    LLMCPP_HELPER uint8_t packControl(bool stall, bool clear) {
      uint8_t packed{};
      rsd::PipelineControll{stall, clear}.put(packed);
      return packed;
    }

    // Controller.sv:36 Reset and commit flush both clear dispatch, regardless
    // of the front-end requests that arrive in phase 1.
    LLMCPP_HELPER void dispatchControl(const In_0& in, Tmp& t, Out_0& out) {
      t.clearFrontEnd = in.port_rst || in.port_cmStageFlushUpper;
      out.port_dsStage = packControl(false, t.clearFrontEnd);
    }

    // Controller.sv:36 Front-end requests are ordered from commit to next PC.
    LLMCPP_HELPER void frontEndControl(const In_1& in, const Tmp& t, Out_1& out) {
      const auto run = packControl(false, false);
      const auto clear = packControl(false, true);
      const auto stall = packControl(true, false);
      const auto bubble = packControl(true, true);

      out.port_npStage = out.port_ifStage = out.port_idStage = out.port_rnStage = run;
      out.port_stallByDecodeStage = false;
      if (t.clearFrontEnd) {
        out.port_ifStage = out.port_idStage = clear;
        // A commit flush leaves the next PC running for the redirect.
        out.port_npStage = in.port_rst ? clear : run;
        out.port_rnStage = clear;
      } else if (in.port_rnStageSendBubbleLower) {
        out.port_npStage = out.port_ifStage = out.port_idStage = stall;
        out.port_rnStage = bubble;
      } else if (in.port_rnStageFlushUpper) {
        out.port_ifStage = out.port_idStage = clear;
      } else if (in.port_idStageStallUpper) {
        out.port_npStage = out.port_ifStage = out.port_idStage = stall;
        out.port_stallByDecodeStage = true;
      } else {
        const bool fetchBubble = in.port_ifStageSendBubbleLower;
        out.port_ifStage = fetchBubble ? bubble : run;
        out.port_npStage = (fetchBubble || in.port_npStageSendBubbleLower ||
                            in.port_npStageSendBubbleLowerForInterrupt) ? bubble : run;
      }
      out.port_pdStage = out.port_idStage;
    }

    // Controller.sv:139 An issue stall holds scheduler and issue only.
    LLMCPP_HELPER void backEndControl(const In_0& in, Out_0& out) {
      const bool reset = in.port_rst;
      out.port_backEnd = out.port_cmStage = packControl(false, reset);
      out.port_scStage = out.port_isStage = packControl(!reset && in.port_isStageStallUpper, reset);
    }

    // Controller.sv:179 Fetch can introduce a live instruction unless NP clears.
    LLMCPP_HELPER bool wholePipelineEmpty(const In_1& in, uint8_t npStage) {
      return Controller_io::port_npStage_t::clear(npStage) &&
             in.port_ifStageEmpty && in.port_pdStageEmpty && in.port_idStageEmpty &&
             in.port_rnStageEmpty && in.port_activeListEmpty;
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
    dispatchControl(in, t, out);
    backEndControl(in, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 7 outputs:
    //   port_idStage port_ifStage port_npStage port_pdStage port_rnStage port_stallByDecodeStage
    //   port_wholePipelineEmpty
    //   inputs that become readable at this phase (3):
    //     port_ifStageSendBubbleLower port_npStageSendBubbleLowerForInterrupt port_rnStageSendBubbleLower
    frontEndControl(in, t, out);
    out.port_wholePipelineEmpty = wholePipelineEmpty(in, out.port_npStage);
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
