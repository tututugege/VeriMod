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
// BypassNetwork.sv:71-76 -- each BypassStage stores one packed PRegDataPath.
llmcpp::DArr<uint64_t, rsd_cfg::INT_ISSUE_WIDTH> intEX{};
llmcpp::DArr<uint64_t, rsd_cfg::INT_ISSUE_WIDTH> intWB{};
llmcpp::DArr<uint64_t, rsd_cfg::MEM_ISSUE_WIDTH> memMA{};
llmcpp::DArr<uint64_t, rsd_cfg::MEM_ISSUE_WIDTH> memWB{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// BypassNetwork and its BypassStage children. ph_0 implements SelectData for every
// source operand; ph_next implements the two integer and two memory stage pairs.
enum BypassSelectStage : uint8_t {
  BYPASS_STAGE_INT_EX = 0,
  BYPASS_STAGE_INT_WB = 1,
  BYPASS_STAGE_MEM_MA = 2,
  BYPASS_STAGE_MEM_WB = 3
};

// BypassNetwork.sv:49-68 -- select a registered value by stage and issue lane.
// As in the RTL, sel.valid does not participate in this selection.
LLMCPP_HELPER uint64_t SelectData(const Q& q, uint8_t sel) {
  using Sel = rsd::pk::BypassSelect;
  switch (Sel::stg(sel)) {
    case BYPASS_STAGE_INT_EX:
      return q.intEX[Sel::lane_intLane(sel)];
    case BYPASS_STAGE_INT_WB:
      return q.intWB[Sel::lane_intLane(sel)];
    case BYPASS_STAGE_MEM_MA:
      return q.memMA[Sel::lane_memLane(sel)];
    case BYPASS_STAGE_MEM_WB:
      return q.memWB[Sel::lane_memLane(sel)];
    default:
      return 0;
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
using IntCtrl = BypassNetwork_io::port_intCtrlIn_t;
using ComplexCtrl = BypassNetwork_io::port_complexCtrlIn_t;
using MemCtrl = BypassNetwork_io::port_memCtrlIn_t;
using FpCtrl = BypassNetwork_io::port_fpCtrlIn_t;

// BypassNetwork.sv:92-97 -- integer source operands.
out.port_intSrcRegDataOutA_0 = SelectData(q, IntCtrl::rA(in.port_intCtrlIn_0));
out.port_intSrcRegDataOutB_0 = SelectData(q, IntCtrl::rB(in.port_intCtrlIn_0));
out.port_intSrcRegDataOutA_1 = SelectData(q, IntCtrl::rA(in.port_intCtrlIn_1));
out.port_intSrcRegDataOutB_1 = SelectData(q, IntCtrl::rB(in.port_intCtrlIn_1));

// BypassNetwork.sv:99-104 -- the separate complex pipe is present here.
out.port_complexSrcRegDataOutA_0 = SelectData(q, ComplexCtrl::rA(in.port_complexCtrlIn_0));
out.port_complexSrcRegDataOutB_0 = SelectData(q, ComplexCtrl::rB(in.port_complexCtrlIn_0));

// BypassNetwork.sv:106-111 -- memory source operands.
out.port_memSrcRegDataOutA_0 = SelectData(q, MemCtrl::rA(in.port_memCtrlIn_0));
out.port_memSrcRegDataOutB_0 = SelectData(q, MemCtrl::rB(in.port_memCtrlIn_0));
out.port_memSrcRegDataOutA_1 = SelectData(q, MemCtrl::rA(in.port_memCtrlIn_1));
out.port_memSrcRegDataOutB_1 = SelectData(q, MemCtrl::rB(in.port_memCtrlIn_1));

// BypassNetwork.sv:113-119 -- FP has a third source operand as well.
out.port_fpSrcRegDataOutA_0 = SelectData(q, FpCtrl::rA(in.port_fpCtrlIn_0));
out.port_fpSrcRegDataOutB_0 = SelectData(q, FpCtrl::rB(in.port_fpCtrlIn_0));
out.port_fpSrcRegDataOutC_0 = SelectData(q, FpCtrl::rC(in.port_fpCtrlIn_0));
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
using Ctrl = BypassNetwork_io::ctrl_backEnd_t;
const bool clear = in.port_rst || Ctrl::clear(in.ctrl_backEnd);

// BypassNetwork.sv:27-38,78-88 -- synchronous clear has priority over stall.
// A stalled stage holds its value; otherwise both stages advance together.
if (clear) {
  for (int i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; ++i) {
    d.intEX.at(i) = 0;
    d.intWB.at(i) = 0;
  }
  for (int i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i) {
    d.memMA.at(i) = 0;
    d.memWB.at(i) = 0;
  }
}
else if (!Ctrl::stall(in.ctrl_backEnd)) {
  for (int i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; ++i) {
    d.intEX.at(i) = i == 0 ? in.port_intDstRegDataOut_0 : in.port_intDstRegDataOut_1;
    d.intWB.at(i) = q.intEX[i];
  }
  for (int i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i) {
    d.memMA.at(i) = i == 0 ? in.port_memDstRegDataOut_0 : in.port_memDstRegDataOut_1;
    d.memWB.at(i) = q.memMA[i];
  }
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
