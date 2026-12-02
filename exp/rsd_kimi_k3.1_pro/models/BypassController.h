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
      // BypassController.sv:17 one byte per lane: zero means !writeReg;
      // otherwise the byte is dstRegNum + 1 (the unused number is not stored).
      static constexpr int kOperandWidth = rsd_cfg::PREG_NUM_BIT_WIDTH + 1;
      using IntStage = rsd_cfg::uint_for_t<rsd_cfg::INT_ISSUE_WIDTH * kOperandWidth>;
      using MemStage = rsd_cfg::uint_for_t<rsd_cfg::MEM_ISSUE_WIDTH * kOperandWidth>;
      IntStage intEX{};
      IntStage intWB{};
      MemStage memEX{};
      MemStage memMT{};
      MemStage memMA{};
      MemStage memWB{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // BypassController.sv:24 BypassCtrlStage pipeline registers and SelectReg feed
    // the phase-0 controls; ph_next advances or synchronously clears the stages.
    // BypassController.sv:54 SelectReg chooses the newest matching producer in
    // each loop, with the memory loops intentionally able to replace an int hit.
    LLMCPP_HELPER uint8_t SelectReg(
        uint8_t regNum, bool read, Q::IntStage intEX, Q::IntStage intWB,
        Q::MemStage memMA, Q::MemStage memWB) {
      uint8_t ret = 0;
      using Select = rsd::pk::BypassSelect;
      Select::set_valid(ret, false);
      Select::set_stg(ret, 0);  // BYPASS_STAGE_INT_EX
      Select::set_lane_intLane(ret, 0);
      Select::set_lane_memLane(ret, 0);
      Select::set_lane_complexLane(ret, 0);
      Select::set_lane_fpLane(ret, 0);
      if (!read)
        return ret;
      const uint8_t selectRegNum = regNum + 1;

      if (intEX | intWB) {
        for (int i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; ++i) {
          const int lsb = i * Q::kOperandWidth;
          if (selectRegNum == sv::bits(intEX, lsb, Q::kOperandWidth)) {
            Select::set_valid(ret, true);
            Select::set_stg(ret, 0);  // BYPASS_STAGE_INT_EX
            Select::set_lane_intLane(ret, i);
            break;
          }
          if (selectRegNum == sv::bits(intWB, lsb, Q::kOperandWidth)) {
            Select::set_valid(ret, true);
            Select::set_stg(ret, 1);  // BYPASS_STAGE_INT_WB
            Select::set_lane_intLane(ret, i);
            break;
          }
        }
      }

      if (memMA | memWB) {
        for (int i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i) {
          const int lsb = i * Q::kOperandWidth;
          if (selectRegNum == sv::bits(memMA, lsb, Q::kOperandWidth)) {
            Select::set_valid(ret, true);
            Select::set_stg(ret, 2);  // BYPASS_STAGE_MEM_MA
            Select::set_lane_memLane(ret, i);
            break;
          }
          if (selectRegNum == sv::bits(memWB, lsb, Q::kOperandWidth)) {
            Select::set_valid(ret, true);
            Select::set_stg(ret, 3);  // BYPASS_STAGE_MEM_WB
            Select::set_lane_memLane(ret, i);
            break;
          }
        }
      }
      return ret;
    }

    // BypassController.sv:152 assemble BypassControll from its packed selectors.
    LLMCPP_HELPER uint32_t BypassCtrl(uint8_t rA, uint8_t rB, uint8_t rC = 0) {
      uint32_t ret = 0;
      rsd::pk::BypassControll::set_rA(ret, rA);
      rsd::pk::BypassControll::set_rB(ret, rB);
      rsd::pk::BypassControll::set_rC(ret, rC);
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
    const Q::IntStage intEX = q.intEX;
    const Q::IntStage intWB = q.intWB;
    const Q::MemStage memMA = q.memMA;
    const Q::MemStage memWB = q.memWB;

    // With no visible writeReg, every SelectReg result is its zero default.
    if ((intEX | intWB | memMA | memWB) == 0) {
      out.port_intCtrlOut_0 = 0;
      out.port_intCtrlOut_1 = 0;
      out.port_complexCtrlOut_0 = 0;
      out.port_memCtrlOut_0 = 0;
      out.port_memCtrlOut_1 = 0;
      out.port_fpCtrlOut_0 = 0;
    } else {
      out.port_intCtrlOut_0 = BypassCtrl(
          SelectReg(in.port_intPhySrcRegNumA_0, in.port_intReadRegA_0, intEX, intWB, memMA, memWB),
          SelectReg(in.port_intPhySrcRegNumB_0, in.port_intReadRegB_0, intEX, intWB, memMA, memWB));
      out.port_intCtrlOut_1 = BypassCtrl(
          SelectReg(in.port_intPhySrcRegNumA_1, in.port_intReadRegA_1, intEX, intWB, memMA, memWB),
          SelectReg(in.port_intPhySrcRegNumB_1, in.port_intReadRegB_1, intEX, intWB, memMA, memWB));

      out.port_complexCtrlOut_0 = BypassCtrl(
          SelectReg(in.port_complexPhySrcRegNumA_0, in.port_complexReadRegA, intEX, intWB, memMA, memWB),
          SelectReg(in.port_complexPhySrcRegNumB_0, in.port_complexReadRegB, intEX, intWB, memMA, memWB));

      out.port_memCtrlOut_0 = BypassCtrl(
          SelectReg(in.port_memPhySrcRegNumA_0, in.port_memReadRegA_0, intEX, intWB, memMA, memWB),
          SelectReg(in.port_memPhySrcRegNumB_0, in.port_memReadRegB_0, intEX, intWB, memMA, memWB));
      out.port_memCtrlOut_1 = BypassCtrl(
          SelectReg(in.port_memPhySrcRegNumA_1, in.port_memReadRegA_1, intEX, intWB, memMA, memWB),
          SelectReg(in.port_memPhySrcRegNumB_1, in.port_memReadRegB_1, intEX, intWB, memMA, memWB));

      out.port_fpCtrlOut_0 = BypassCtrl(
          SelectReg(in.port_fpPhySrcRegNumA_0, in.port_fpReadRegA, intEX, intWB, memMA, memWB),
          SelectReg(in.port_fpPhySrcRegNumB_0, in.port_fpReadRegB, intEX, intWB, memMA, memWB),
          SelectReg(in.port_fpPhySrcRegNumC_0, in.port_fpReadRegC, intEX, intWB, memMA, memWB));
    }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    using Ctrl = rsd::pk::PipelineControll;
    const bool clear = in.port_rst || Ctrl::clear(in.ctrl_backEnd);
    if (Ctrl::stall(in.ctrl_backEnd) && !clear)
      return;

    if (clear) {
      d.intEX = 0;
      d.intWB = 0;
      d.memEX = 0;
      d.memMT = 0;
      d.memMA = 0;
      d.memWB = 0;
      return;
    }

    d.intEX = 0;
    for (int i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; ++i) {
      const int lsb = i * Q::kOperandWidth;
      const uint8_t dstRegNum =
          i == 0 ? in.port_intPhyDstRegNum_0 : in.port_intPhyDstRegNum_1;
      const bool writeReg = i == 0 ? in.port_intWriteReg_0 : in.port_intWriteReg_1;
      sv::put(d.intEX, lsb, Q::kOperandWidth, writeReg ? dstRegNum + 1 : 0);
    }
    d.intWB = q.intEX;

    d.memEX = 0;
    for (int i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i) {
      const int lsb = i * Q::kOperandWidth;
      const uint8_t dstRegNum =
          i == 0 ? in.port_memPhyDstRegNum_0 : in.port_memPhyDstRegNum_1;
      const bool writeReg = i == 0 ? in.port_memWriteReg_0 : in.port_memWriteReg_1;
      sv::put(d.memEX, lsb, Q::kOperandWidth, writeReg ? dstRegNum + 1 : 0);
    }
    d.memMT = q.memEX;
    d.memMA = q.memMT;
    d.memWB = q.memMA;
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
