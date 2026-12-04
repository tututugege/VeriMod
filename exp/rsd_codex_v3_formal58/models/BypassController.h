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
      using PRegNumPath = rsd_cfg::uint_for_t<BypassController_io::port_intPhyDstRegNum_t::W>;
      struct BypassCtrlOperand {
          PRegNumPath dstRegNum{};
          bool writeReg{};
      };
      llmcpp::DArr<BypassCtrlOperand, rsd_cfg::INT_ISSUE_WIDTH> intEX, intWB;
      llmcpp::DArr<BypassCtrlOperand, rsd_cfg::MEM_ISSUE_WIDTH> memEX, memMT, memMA, memWB;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // BypassController selects sources in ph_0. ph_next clocks the BypassCtrlStage registers.
    enum BypassStage {
        BYPASS_STAGE_INT_EX = 0, BYPASS_STAGE_INT_WB = 1,
        BYPASS_STAGE_MEM_MA = 2, BYPASS_STAGE_MEM_WB = 3
    };
    using PackedSelect = rsd_cfg::uint_for_t<rsd::pk::BypassSelect::W>;
    using PackedControl = rsd_cfg::uint_for_t<BypassController_io::port_intCtrlOut_t::W>;

    // RegisterFile/BypassController.sv:53 Select a producer for one source operand.
    LLMCPP_HELPER PackedSelect SelectReg(const Q& q, Q::PRegNumPath regNum, bool read) {
        PackedSelect ret = 0;
        if (!read) return ret;

        using Select = rsd::pk::BypassSelect;
        for (unsigned i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; ++i) {
            const bool ex = q.intEX[i].writeReg && q.intEX[i].dstRegNum == regNum;
            const bool wb = q.intWB[i].writeReg && q.intWB[i].dstRegNum == regNum;
            if (ex || wb) {
                Select::set_valid(ret, true);
                Select::set_stg(ret, ex ? BYPASS_STAGE_INT_EX : BYPASS_STAGE_INT_WB);
                Select::set_lane_intLane(ret, i);
                break;
            }
        }
        // A memory hit overrides the stage and keeps the integer lane field.
        for (unsigned i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i) {
            const bool ma = q.memMA[i].writeReg && q.memMA[i].dstRegNum == regNum;
            const bool wb = q.memWB[i].writeReg && q.memWB[i].dstRegNum == regNum;
            if (ma || wb) {
                Select::set_valid(ret, true);
                Select::set_stg(ret, ma ? BYPASS_STAGE_MEM_MA : BYPASS_STAGE_MEM_WB);
                Select::set_lane_memLane(ret, i);
                break;
            }
        }
        return ret;
    }

    // RegisterFile/BypassController.sv:143 Pack the source selections for one consumer.
    LLMCPP_HELPER PackedControl SelectOperands(const Q& q, Q::PRegNumPath srcA, bool readA,
                                               Q::PRegNumPath srcB, bool readB,
                                               Q::PRegNumPath srcC = 0, bool readC = false) {
        using Control = BypassController_io::port_intCtrlOut_t;
        PackedControl ret = 0;
        Control::set_rA(ret, SelectReg(q, srcA, readA));
        Control::set_rB(ret, SelectReg(q, srcB, readB));
        Control::set_rC(ret, SelectReg(q, srcC, readC));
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
                                         in.port_fpPhySrcRegNumB_0, in.port_fpReadRegB,
                                         in.port_fpPhySrcRegNumC_0, in.port_fpReadRegC);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // RegisterFile/BypassController.sv:27 Reset and clear take priority over stall.
    using BackEnd = BypassController_io::ctrl_backEnd_t;
    const bool clear = in.port_rst || BackEnd::clear(in.ctrl_backEnd);
    if (!clear && BackEnd::stall(in.ctrl_backEnd)) return;

    using Operand = Q::BypassCtrlOperand;
    const Operand intRR[] = {
        {in.port_intPhyDstRegNum_0, in.port_intWriteReg_0 != 0},
        {in.port_intPhyDstRegNum_1, in.port_intWriteReg_1 != 0},
    };
    const Operand memRR[] = {
        {in.port_memPhyDstRegNum_0, in.port_memWriteReg_0 != 0},
        {in.port_memPhyDstRegNum_1, in.port_memWriteReg_1 != 0},
    };
    for (unsigned i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; ++i) {
        d.intEX.set(i, clear ? Operand{} : intRR[i]);
        d.intWB.set(i, clear ? Operand{} : q.intEX[i]);
    }
    for (unsigned i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i) {
        d.memEX.set(i, clear ? Operand{} : memRR[i]);
        d.memMT.set(i, clear ? Operand{} : q.memEX[i]);
        d.memMA.set(i, clear ? Operand{} : q.memMT[i]);
        d.memWB.set(i, clear ? Operand{} : q.memMA[i]);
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
static_assert(std::is_same_v<BypassController::In, BypassController_In> && std::is_same_v<BypassController::Out, BypassController_Out> && BypassController::kFrameV3, "BypassController: the generated frame was changed");
