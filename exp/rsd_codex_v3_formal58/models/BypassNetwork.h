// BypassNetwork model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module BypassNetwork, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/BypassNetwork_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/BypassNetwork_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/BypassNetwork_io.h"
struct BypassNetwork {
  using In = BypassNetwork_In; using Out = BypassNetwork_Out; using Care = BypassNetwork_Care; using Out_S = BypassNetwork_Out_S;
  using In_0 = BypassNetwork_In_0; using Out_0 = BypassNetwork_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      llmcpp::DArr<uint64_t, rsd_cfg::INT_ISSUE_WIDTH> intEX, intWB;
      llmcpp::DArr<uint64_t, rsd_cfg::MEM_ISSUE_WIDTH> memMA, memWB;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // BypassNetwork selects registered operands in ph_0. BypassStage advances them in ph_next.
    // RegisterFile/BypassNetwork.sv:41 SelectData uses the stage and lane regardless of select.valid.
    LLMCPP_HELPER uint64_t SelectData(const Q& q, uint8_t sel) {
      using Select = rsd::pk::BypassSelect;
      constexpr auto BYPASS_STAGE_INT_EX = 0;
      constexpr auto BYPASS_STAGE_INT_WB = 1;
      constexpr auto BYPASS_STAGE_MEM_MA = 2;
      constexpr auto BYPASS_STAGE_MEM_WB = 3;
      switch (Select::stg(sel)) {
        case BYPASS_STAGE_INT_EX: return q.intEX[Select::lane_intLane(sel)];
        case BYPASS_STAGE_INT_WB: return q.intWB[Select::lane_intLane(sel)];
        case BYPASS_STAGE_MEM_MA: return q.memMA[Select::lane_memLane(sel)];
        case BYPASS_STAGE_MEM_WB: return q.memWB[Select::lane_memLane(sel)];
        default: return 0;
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 13 outputs:
    //   port_complexSrcRegDataOutA_0 port_complexSrcRegDataOutB_0 port_fpSrcRegDataOutA_0 port_fpSrcRegDataOutB_0
    //   port_fpSrcRegDataOutC_0 port_intSrcRegDataOutA_0 port_intSrcRegDataOutA_1 port_intSrcRegDataOutB_0
    //   port_intSrcRegDataOutB_1 port_memSrcRegDataOutA_0 port_memSrcRegDataOutA_1 port_memSrcRegDataOutB_0
    //   port_memSrcRegDataOutB_1
    //   inputs that become readable at this phase (10):
    //     ctrl_backEnd port_complexCtrlIn_0 port_fpCtrlIn_0 port_fpDstRegDataOut_0 port_intCtrlIn_0 port_intCtrlIn_1
    //     port_memCtrlIn_0 port_memCtrlIn_1 port_memDstRegDataOut_1 port_rst
    using Ctrl = BypassNetwork_io::port_intCtrlIn_t;
    out.port_intSrcRegDataOutA_0 = SelectData(q, Ctrl::rA(in.port_intCtrlIn_0));
    out.port_intSrcRegDataOutB_0 = SelectData(q, Ctrl::rB(in.port_intCtrlIn_0));
    out.port_intSrcRegDataOutA_1 = SelectData(q, Ctrl::rA(in.port_intCtrlIn_1));
    out.port_intSrcRegDataOutB_1 = SelectData(q, Ctrl::rB(in.port_intCtrlIn_1));

    out.port_complexSrcRegDataOutA_0 = SelectData(q, Ctrl::rA(in.port_complexCtrlIn_0));
    out.port_complexSrcRegDataOutB_0 = SelectData(q, Ctrl::rB(in.port_complexCtrlIn_0));

    out.port_memSrcRegDataOutA_0 = SelectData(q, Ctrl::rA(in.port_memCtrlIn_0));
    out.port_memSrcRegDataOutB_0 = SelectData(q, Ctrl::rB(in.port_memCtrlIn_0));
    out.port_memSrcRegDataOutA_1 = SelectData(q, Ctrl::rA(in.port_memCtrlIn_1));
    out.port_memSrcRegDataOutB_1 = SelectData(q, Ctrl::rB(in.port_memCtrlIn_1));

    out.port_fpSrcRegDataOutA_0 = SelectData(q, Ctrl::rA(in.port_fpCtrlIn_0));
    out.port_fpSrcRegDataOutB_0 = SelectData(q, Ctrl::rB(in.port_fpCtrlIn_0));
    out.port_fpSrcRegDataOutC_0 = SelectData(q, Ctrl::rC(in.port_fpCtrlIn_0));
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    using Ctrl = BypassNetwork_io::ctrl_backEnd_t;
    const bool clear = in.port_rst || Ctrl::clear(in.ctrl_backEnd);
    if (!clear && Ctrl::stall(in.ctrl_backEnd)) {
      return;
    }

    const uint64_t intDst[rsd_cfg::INT_ISSUE_WIDTH] = {
      in.port_intDstRegDataOut_0, in.port_intDstRegDataOut_1
    };
    const uint64_t memDst[rsd_cfg::MEM_ISSUE_WIDTH] = {
      in.port_memDstRegDataOut_0, in.port_memDstRegDataOut_1
    };
    for (int i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; ++i) {
      d.intEX.set(i, clear ? 0 : intDst[i]);
      d.intWB.set(i, clear ? 0 : q.intEX[i]);
    }
    for (int i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i) {
      d.memMA.set(i, clear ? 0 : memDst[i]);
      d.memWB.set(i, clear ? 0 : q.memMA[i]);
    }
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
static_assert(std::is_same_v<BypassNetwork::In, BypassNetwork_In> && std::is_same_v<BypassNetwork::Out, BypassNetwork_Out> && BypassNetwork::kFrameV3, "BypassNetwork: the generated frame was changed");
