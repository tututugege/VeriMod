// BypassController model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module BypassController, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/BypassController_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/BypassController_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/BypassController_io.h"
struct BypassController {
  using In = BypassController_In; using Out = BypassController_Out; using Care = BypassController_Care; using Out_S = BypassController_Out_S;
  using In_0 = BypassController_In_0; using Out_0 = BypassController_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using PRegNumPath = rsd_cfg::uint_for_t<rsd_cfg::PREG_NUM_BIT_WIDTH>;
      template <int Width>
      struct BypassCtrlStage {
        llmcpp::DArr<PRegNumPath, Width> dstRegNum;
        rsd_cfg::uint_for_t<Width> writeReg{};
      };
      BypassCtrlStage<rsd_cfg::INT_ISSUE_WIDTH> intEX, intWB;
      BypassCtrlStage<rsd_cfg::MEM_ISSUE_WIDTH> memEX, memMT, memMA, memWB;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // BypassController and BypassCtrlStage: ph_state has no outputs, ph_0 selects
    // register sources from current stages, and ph_next clocks the pipelines.
    using PRegNumPath = Q::PRegNumPath;
    using BypassSelect = rsd_cfg::uint_for_t<rsd::pk::BypassSelect::W>;
    using BypassControll = rsd_cfg::uint_for_t<rsd::pk::BypassControll::W>;

    // RegisterFile/BypassController.sv:32 Advance a stage, copying only writers.
    template <int Width>
    LLMCPP_HELPER void AdvanceStage(const Q::BypassCtrlStage<Width>& src,
                                   Q::BypassCtrlStage<Width>& dst) {
      dst.writeReg = src.writeReg;
      for (uint64_t active = src.writeReg; active; active &= active - 1) {
        const int lane = __builtin_ctzll(active);
        dst.dstRegNum.at(lane) = src.dstRegNum[lane];
      }
    }

    // RegisterFile/BypassController.sv:54 Select a producer in lane order.
    enum BypassSelectStage {
      BYPASS_STAGE_INT_EX = 0,
      BYPASS_STAGE_INT_WB = 1,
      BYPASS_STAGE_MEM_MA = 2,
      BYPASS_STAGE_MEM_WB = 3,
    };

    LLMCPP_HELPER BypassSelect SelectReg(const Q& q, PRegNumPath regNum, bool read) {
      using Select = rsd::pk::BypassSelect;
      BypassSelect ret = 0;
      Select::set_stg(ret, BYPASS_STAGE_INT_EX);
      if (!read) return ret;

      for (uint64_t active = q.intEX.writeReg | q.intWB.writeReg; active; active &= active - 1) {
        const int lane = __builtin_ctzll(active);
        const uint64_t laneBit = uint64_t{1} << lane;
        const bool ex = (q.intEX.writeReg & laneBit) && regNum == q.intEX.dstRegNum[lane];
        if (ex || ((q.intWB.writeReg & laneBit) && regNum == q.intWB.dstRegNum[lane])) {
          Select::set_valid(ret, true);
          Select::set_stg(ret, ex ? BYPASS_STAGE_INT_EX : BYPASS_STAGE_INT_WB);
          Select::set_lane_intLane(ret, lane);
          break;
        }
      }

      // Memory wins the stage selection, but leaves any integer lane intact.
      for (uint64_t active = q.memMA.writeReg | q.memWB.writeReg; active; active &= active - 1) {
        const int lane = __builtin_ctzll(active);
        const uint64_t laneBit = uint64_t{1} << lane;
        const bool ma = (q.memMA.writeReg & laneBit) && regNum == q.memMA.dstRegNum[lane];
        if (ma || ((q.memWB.writeReg & laneBit) && regNum == q.memWB.dstRegNum[lane])) {
          Select::set_valid(ret, true);
          Select::set_stg(ret, ma ? BYPASS_STAGE_MEM_MA : BYPASS_STAGE_MEM_WB);
          Select::set_lane_memLane(ret, lane);
          break;
        }
      }
      return ret;
    }

    // RegisterFile/BypassController.sv:129 Clock the internal stages and capture RR.
    template <int Width>
    LLMCPP_HELPER void CaptureRR(Q::BypassCtrlStage<Width>& dst,
                                const PRegNumPath (&dstRegNum)[Width],
                                const bool (&writeReg)[Width]) {
      dst.writeReg = 0;
      for (int lane = 0; lane < Width; ++lane) {
        if (writeReg[lane]) {
          dst.dstRegNum.at(lane) = dstRegNum[lane];
          dst.writeReg |= uint64_t{1} << lane;
        }
      }
    }

    LLMCPP_HELPER void ClockPipelines(const In& in, const Q& q, D& d) {
      using Ctrl = BypassController_io::ctrl_backEnd_t;
      if (in.port_rst || Ctrl::clear(in.ctrl_backEnd)) {
        // A disabled destination cannot reach SelectReg; its value need not be reset.
        d.intEX.writeReg = d.intWB.writeReg = 0;
        d.memEX.writeReg = d.memMT.writeReg = d.memMA.writeReg = d.memWB.writeReg = 0;
      } else if (!Ctrl::stall(in.ctrl_backEnd)) {
        AdvanceStage(q.intEX, d.intWB);
        AdvanceStage(q.memEX, d.memMT);
        AdvanceStage(q.memMT, d.memMA);
        AdvanceStage(q.memMA, d.memWB);
        CaptureRR<rsd_cfg::INT_ISSUE_WIDTH>(d.intEX,
            {in.port_intPhyDstRegNum_0, in.port_intPhyDstRegNum_1},
            {in.port_intWriteReg_0 != 0, in.port_intWriteReg_1 != 0});
        CaptureRR<rsd_cfg::MEM_ISSUE_WIDTH>(d.memEX,
            {in.port_memPhyDstRegNum_0, in.port_memPhyDstRegNum_1},
            {in.port_memWriteReg_0 != 0, in.port_memWriteReg_1 != 0});
      }
    }

    // RegisterFile/BypassController.sv:149 Pack the selects for each consumer.
    LLMCPP_HELPER BypassControll SelectOperands(const Q& q, PRegNumPath regNumA, bool readA,
                                               PRegNumPath regNumB, bool readB) {
      using Ctrl = rsd::pk::BypassControll;
      BypassControll ret = 0;
      Ctrl::set_rA(ret, SelectReg(q, regNumA, readA));
      Ctrl::set_rB(ret, SelectReg(q, regNumB, readB));
      return ret;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 6 outputs:
    //   port_complexCtrlOut_0 port_fpCtrlOut_0 port_intCtrlOut_0 port_intCtrlOut_1 port_memCtrlOut_0
    //   port_memCtrlOut_1
    //   inputs that become readable at this phase (40):
    //     ctrl_backEnd port_complexPhyDstRegNum_0 port_complexPhySrcRegNumA_0 port_complexPhySrcRegNumB_0
    //     port_complexReadRegA port_complexReadRegB port_complexWriteReg port_fpPhyDstRegNum_0
    //     port_fpPhySrcRegNumA_0 port_fpPhySrcRegNumB_0 port_fpPhySrcRegNumC_0 port_fpReadRegA port_fpReadRegB
    //     port_fpReadRegC port_fpWriteReg port_intPhyDstRegNum_0 port_intPhyDstRegNum_1 port_intPhySrcRegNumA_0
    //     port_intPhySrcRegNumA_1 port_intPhySrcRegNumB_0 port_intPhySrcRegNumB_1 port_intReadRegA_0
    //     port_intReadRegA_1 port_intReadRegB_0 port_intReadRegB_1 port_intWriteReg_0 port_intWriteReg_1
    //     port_memPhyDstRegNum_0 port_memPhyDstRegNum_1 port_memPhySrcRegNumA_0 port_memPhySrcRegNumA_1
    //     port_memPhySrcRegNumB_0 port_memPhySrcRegNumB_1 port_memReadRegA_0 port_memReadRegA_1 port_memReadRegB_0
    //     port_memReadRegB_1 port_memWriteReg_0 port_memWriteReg_1 port_rst
    out.port_intCtrlOut_0 = SelectOperands(q, in.port_intPhySrcRegNumA_0, in.port_intReadRegA_0,
                                            in.port_intPhySrcRegNumB_0, in.port_intReadRegB_0);
    out.port_intCtrlOut_1 = SelectOperands(q, in.port_intPhySrcRegNumA_1, in.port_intReadRegA_1,
                                            in.port_intPhySrcRegNumB_1, in.port_intReadRegB_1);
    out.port_complexCtrlOut_0 = SelectOperands(q, in.port_complexPhySrcRegNumA_0, in.port_complexReadRegA,
                                                in.port_complexPhySrcRegNumB_0, in.port_complexReadRegB);
    out.port_memCtrlOut_0 = SelectOperands(q, in.port_memPhySrcRegNumA_0, in.port_memReadRegA_0,
                                            in.port_memPhySrcRegNumB_0, in.port_memReadRegB_0);
    out.port_memCtrlOut_1 = SelectOperands(q, in.port_memPhySrcRegNumA_1, in.port_memReadRegA_1,
                                            in.port_memPhySrcRegNumB_1, in.port_memReadRegB_1);
    out.port_fpCtrlOut_0 = SelectOperands(q, in.port_fpPhySrcRegNumA_0, in.port_fpReadRegA,
                                           in.port_fpPhySrcRegNumB_0, in.port_fpReadRegB);
    BypassController_io::port_fpCtrlOut_t::set_rC(out.port_fpCtrlOut_0,
        SelectReg(q, in.port_fpPhySrcRegNumC_0, in.port_fpReadRegC));
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    ClockPipelines(in, q, d);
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
static_assert(std::is_same_v<BypassController::In, BypassController_In> && std::is_same_v<BypassController::Out, BypassController_Out> && BypassController::kFrameV3, "BypassController: the generated frame was changed");
