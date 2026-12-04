// FPRegisterReadStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module FPRegisterReadStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/FPRegisterReadStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/FPRegisterReadStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/FPRegisterReadStage_io.h"
struct FPRegisterReadStage {
  using In = FPRegisterReadStage_In; using Out = FPRegisterReadStage_Out; using Care = FPRegisterReadStage_Care; using Out_S = FPRegisterReadStage_Out_S;
  using In_0 = FPRegisterReadStage_In_0; using Out_0 = FPRegisterReadStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      llmcpp::DArr<llmcpp::u128, rsd_cfg::FP_ISSUE_WIDTH> pipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool readRegA{}, readRegB{}, readRegC{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // FPRegisterReadStage exposes register addresses in ph_state and builds the
    // execution packet in ph_0. ph_next clocks the issue packet into pipeReg.
    using Pipe = FPRegisterReadStage_io::prev_nextStage_t;
    using NextStage = FPRegisterReadStage_io::port_nextStage_t;
    using Control = FPRegisterReadStage_io::ctrl_backEnd_t;
    using Operand = FPRegisterReadStage_io::registerFile_fpSrcRegDataA_t;
    static constexpr unsigned OOT_REG = 0, FP_MOP_TYPE_DIV = 2, FP_MOP_TYPE_SQRT = 3;

    // ActiveListIndexTypes.sv:20 Selective recovery over a circular range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned opPtr) {
      const unsigned head = in.recovery_flushRangeHeadPtr;
      const unsigned tail = in.recovery_flushRangeTailPtr;
      return in.recovery_toRecoveryPhase &&
             (in.recovery_flushAllInsns ||
              (tail >= head ? opPtr >= head && opPtr < tail : opPtr >= head || opPtr < tail));
    }

    // FPRegisterReadStage.sv:106 Operand data retains its payload.
    LLMCPP_HELPER uint64_t readOperand(uint64_t data, bool readReg) {
      Operand::set_valid(data, !readReg || Operand::valid(data));
      return data;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 11 outputs:
    //   bypass_fpPhyDstRegNum_0 bypass_fpPhySrcRegNumA_0 bypass_fpPhySrcRegNumB_0 bypass_fpPhySrcRegNumC_0
    //   bypass_fpReadRegA bypass_fpReadRegB bypass_fpReadRegC bypass_fpWriteReg registerFile_fpSrcRegNumA_0
    //   registerFile_fpSrcRegNumB_0 registerFile_fpSrcRegNumC_0
    const auto& pipeReg = q.pipeReg[0];
    out.registerFile_fpSrcRegNumA_0 = Pipe::fpQueueData_opSrc_phySrcRegNumA(pipeReg);
    out.registerFile_fpSrcRegNumB_0 = Pipe::fpQueueData_opSrc_phySrcRegNumB(pipeReg);
    out.registerFile_fpSrcRegNumC_0 = Pipe::fpQueueData_opSrc_phySrcRegNumC(pipeReg);

    out.bypass_fpPhySrcRegNumA_0 = out.registerFile_fpSrcRegNumA_0;
    out.bypass_fpPhySrcRegNumB_0 = out.registerFile_fpSrcRegNumB_0;
    out.bypass_fpPhySrcRegNumC_0 = out.registerFile_fpSrcRegNumC_0;
    out.bypass_fpPhyDstRegNum_0 = Pipe::fpQueueData_opDst_phyDstRegNum(pipeReg);
    out.bypass_fpWriteReg = Pipe::valid(pipeReg) && Pipe::fpQueueData_opDst_writeReg(pipeReg);

    t.readRegA = Pipe::fpQueueData_fpOpInfo_operandTypeA(pipeReg) == OOT_REG;
    t.readRegB = Pipe::fpQueueData_fpOpInfo_operandTypeB(pipeReg) == OOT_REG;
    t.readRegC = Pipe::fpQueueData_fpOpInfo_operandTypeC(pipeReg) == OOT_REG;
    out.bypass_fpReadRegA = t.readRegA;
    out.bypass_fpReadRegB = t.readRegB;
    out.bypass_fpReadRegC = t.readRegC;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 1 outputs:
    //   port_nextStage_0
    //   inputs that become readable at this phase (12):
    //     bypass_fpCtrlOut_0 bypass_rst ctrl_backEnd port_rst prev_nextStage_0 recovery_flushAllInsns
    //     recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    //     registerFile_fpSrcRegDataA_0 registerFile_fpSrcRegDataB_0 registerFile_fpSrcRegDataC_0
    const auto& pipeReg = q.pipeReg[0];
    const bool valid = Pipe::valid(pipeReg);
    const bool flush = SelectiveFlushDetector(in, Pipe::fpQueueData_activeListPtr(pipeReg));
    const bool stall = Control::stall(in.ctrl_backEnd);
    const bool clear = Control::clear(in.ctrl_backEnd);
    const auto opType = Pipe::fpQueueData_fpOpInfo_opType(pipeReg);
    const bool usesDivider = opType == FP_MOP_TYPE_DIV || opType == FP_MOP_TYPE_SQRT;

    auto& nextStage = out.port_nextStage_0;
    nextStage = {};
    NextStage::set_valid(nextStage, valid && !(stall || clear || in.port_rst || flush));
    NextStage::set_replay(nextStage, Pipe::replay(pipeReg));
    NextStage::set_isFlushed(nextStage, valid && flush && usesDivider);
    NextStage::set_fpQueueData(nextStage, Pipe::fpQueueData(pipeReg));
    NextStage::set_operandA(nextStage, readOperand(in.registerFile_fpSrcRegDataA_0, t.readRegA));
    NextStage::set_operandB(nextStage, readOperand(in.registerFile_fpSrcRegDataB_0, t.readRegB));
    NextStage::set_operandC(nextStage, readOperand(in.registerFile_fpSrcRegDataC_0, t.readRegC));
    NextStage::set_bCtrl(nextStage, in.bypass_fpCtrlOut_0);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      // Synchronous reset clears valid and retains the rest of the packet.
      auto pipeReg = q.pipeReg[0];
      Pipe::set_valid(pipeReg, false);
      d.pipeReg.at(0) = pipeReg;
    } else if (!Control::stall(in.ctrl_backEnd)) {
      d.pipeReg.at(0) = in.prev_nextStage_0;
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
static_assert(std::is_same_v<FPRegisterReadStage::In, FPRegisterReadStage_In> && std::is_same_v<FPRegisterReadStage::Out, FPRegisterReadStage_Out> && FPRegisterReadStage::kFrameV3, "FPRegisterReadStage: the generated frame was changed");
