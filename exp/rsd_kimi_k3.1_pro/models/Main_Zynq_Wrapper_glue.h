// Main_Zynq_Wrapper_glue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module Main_Zynq_Wrapper__glue (the module Main_Zynq_Wrapper with its child units cut out; their ports are the child__port fields), cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/Main_Zynq_Wrapper_glue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/Main_Zynq_Wrapper_glue_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/Main_Zynq_Wrapper_glue_io.h"
struct Main_Zynq_Wrapper_glue {
  using In = Main_Zynq_Wrapper_glue_In; using Out = Main_Zynq_Wrapper_glue_Out; using Care = Main_Zynq_Wrapper_glue_Care; using Out_S = Main_Zynq_Wrapper_glue_Out_S;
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
// Main_Zynq_Wrapper.sv: the synthesis configuration ties off the absent board
// interrupt and the unused debug-register output. ph_state drives those two
// constants; direct wrapper connections are composed outside this glue unit.
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   debugRegister main__externalInterruptRequest
// Main_Zynq_Wrapper.sv:67-69 and 110-112: no external interrupt device is
// connected, and the optimized debugRegister port is tied low in this build.
out.debugRegister = 0;
out.main__externalInterruptRequest = 0;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<Main_Zynq_Wrapper_glue::In, Main_Zynq_Wrapper_glue_In> && std::is_same_v<Main_Zynq_Wrapper_glue::Out, Main_Zynq_Wrapper_glue_Out> && Main_Zynq_Wrapper_glue::kFrameV3, "Main_Zynq_Wrapper_glue: the generated frame was changed");
