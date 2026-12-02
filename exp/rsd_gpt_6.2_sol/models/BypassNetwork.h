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
      using PRegDataPath = rsd_cfg::uint_for_t<rsd::pk::PRegDataPath::W>;
      llmcpp::DArr<PRegDataPath, rsd_cfg::INT_ISSUE_WIDTH> intEX, intWB;
      llmcpp::DArr<PRegDataPath, rsd_cfg::MEM_ISSUE_WIDTH> memMA, memWB;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // BypassNetwork and its BypassStage children: ph_0 reads the current
    // forwarding stages, and ph_next clocks them. ph_state has no outputs.
    using PRegDataPath = Q::PRegDataPath;

    // BypassNetwork.sv:27 Clock a lane's two BypassStage instances together.
    LLMCPP_HELPER void AdvanceStages(bool clear, PRegDataPath dst,
                                     PRegDataPath first, PRegDataPath& nextFirst,
                                     PRegDataPath& nextWB) {
      nextFirst = clear ? 0 : dst;
      nextWB = clear ? 0 : first;
    }

    // BypassNetwork.sv:49 Select by stage and lane; sel.valid is not tested here.
    // Encodings from BypassTypes.sv:15.
    enum BypassSelectStage {
      BYPASS_STAGE_INT_EX = 0, BYPASS_STAGE_INT_WB = 1,
      BYPASS_STAGE_MEM_MA = 2, BYPASS_STAGE_MEM_WB = 3
    };
    LLMCPP_HELPER PRegDataPath SelectData(unsigned sel, const Q& q) {
      using BypassSelect = rsd::pk::BypassSelect;
      switch (BypassSelect::stg(sel)) {
        case BYPASS_STAGE_INT_EX: return q.intEX[BypassSelect::lane_intLane(sel)];
        case BYPASS_STAGE_INT_WB: return q.intWB[BypassSelect::lane_intLane(sel)];
        case BYPASS_STAGE_MEM_MA: return q.memMA[BypassSelect::lane_memLane(sel)];
        case BYPASS_STAGE_MEM_WB: return q.memWB[BypassSelect::lane_memLane(sel)];
        default: return 0;
      }
    }

    // BypassNetwork.sv:90 Select the common A/B operands for one consumer lane.
    LLMCPP_HELPER void SelectOperands(uint64_t ctrl, const Q& q,
                                      PRegDataPath& srcA, PRegDataPath& srcB) {
      using BypassControll = BypassNetwork_io::port_intCtrlIn_t;
      srcA = SelectData(BypassControll::rA(ctrl), q);
      srcB = SelectData(BypassControll::rB(ctrl), q);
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
    SelectOperands(in.port_intCtrlIn_0, q, out.port_intSrcRegDataOutA_0, out.port_intSrcRegDataOutB_0);
    SelectOperands(in.port_intCtrlIn_1, q, out.port_intSrcRegDataOutA_1, out.port_intSrcRegDataOutB_1);
    SelectOperands(in.port_complexCtrlIn_0, q, out.port_complexSrcRegDataOutA_0, out.port_complexSrcRegDataOutB_0);
    SelectOperands(in.port_memCtrlIn_0, q, out.port_memSrcRegDataOutA_0, out.port_memSrcRegDataOutB_0);
    SelectOperands(in.port_memCtrlIn_1, q, out.port_memSrcRegDataOutA_1, out.port_memSrcRegDataOutB_1);
    SelectOperands(in.port_fpCtrlIn_0, q, out.port_fpSrcRegDataOutA_0, out.port_fpSrcRegDataOutB_0);
    out.port_fpSrcRegDataOutC_0 = SelectData(BypassNetwork_io::port_fpCtrlIn_t::rC(in.port_fpCtrlIn_0), q);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    using PipelineControll = BypassNetwork_io::ctrl_backEnd_t;
    const bool clear = in.port_rst || PipelineControll::clear(in.ctrl_backEnd);
    if (!clear && PipelineControll::stall(in.ctrl_backEnd)) return;

    // BypassNetwork.sv:78 Only the integer and memory producers feed the stages.
    AdvanceStages(clear, in.port_intDstRegDataOut_0, q.intEX[0], d.intEX.at(0), d.intWB.at(0));
    AdvanceStages(clear, in.port_intDstRegDataOut_1, q.intEX[1], d.intEX.at(1), d.intWB.at(1));
    AdvanceStages(clear, in.port_memDstRegDataOut_0, q.memMA[0], d.memMA.at(0), d.memWB.at(0));
    AdvanceStages(clear, in.port_memDstRegDataOut_1, q.memMA[1], d.memMA.at(1), d.memWB.at(1));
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
