// ComplexIntegerRegisterReadStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module ComplexIntegerRegisterReadStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/ComplexIntegerRegisterReadStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/ComplexIntegerRegisterReadStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/ComplexIntegerRegisterReadStage_io.h"
struct ComplexIntegerRegisterReadStage {
  using In = ComplexIntegerRegisterReadStage_In; using Out = ComplexIntegerRegisterReadStage_Out; using Care = ComplexIntegerRegisterReadStage_Care; using Out_S = ComplexIntegerRegisterReadStage_Out_S;
  using In_0 = ComplexIntegerRegisterReadStage_In_0; using Out_0 = ComplexIntegerRegisterReadStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      llmcpp::DArr<llmcpp::u128, rsd_cfg::COMPLEX_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ComplexIntegerRegisterReadStage.sv: state drives register addresses and bypass requests,
    // phase 0 assembles the execution packet, and next updates the issue packet latch.
    using Pipe = ComplexIntegerRegisterReadStage_io::prev_nextStage_t;
    using Next = ComplexIntegerRegisterReadStage_io::port_nextStage_t;
    using Control = ComplexIntegerRegisterReadStage_io::ctrl_backEnd_t;
    static constexpr unsigned COMPLEX_MOP_TYPE_DIV = 1;

    // ActiveListIndexTypes.sv:20 SelectiveFlushDetector
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned opPtr) {
      if (!in.recovery_toRecoveryPhase) return false;
      if (in.recovery_flushAllInsns) return true;

      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      if (tail >= head) return opPtr >= head && opPtr < tail;
      return opPtr >= head || opPtr < tail;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 8 outputs:
    //   bypass_complexPhyDstRegNum_0 bypass_complexPhySrcRegNumA_0 bypass_complexPhySrcRegNumB_0
    //   bypass_complexReadRegA bypass_complexReadRegB bypass_complexWriteReg registerFile_complexSrcRegNumA_0
    //   registerFile_complexSrcRegNumB_0
    const auto& pipeReg = q.pipeReg[0];
    const auto srcA = Pipe::complexQueueData_opSrc_phySrcRegNumA(pipeReg);
    const auto srcB = Pipe::complexQueueData_opSrc_phySrcRegNumB(pipeReg);
    out.registerFile_complexSrcRegNumA_0 = srcA;
    out.registerFile_complexSrcRegNumB_0 = srcB;
    out.bypass_complexPhySrcRegNumA_0 = srcA;
    out.bypass_complexPhySrcRegNumB_0 = srcB;
    out.bypass_complexPhyDstRegNum_0 = Pipe::complexQueueData_opDst_phyDstRegNum(pipeReg);
    out.bypass_complexWriteReg = Pipe::valid(pipeReg) &&
                                 Pipe::complexQueueData_opDst_writeReg(pipeReg);
    out.bypass_complexReadRegA = true;
    out.bypass_complexReadRegB = true;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 1 outputs:
    //   port_nextStage_0
    //   inputs that become readable at this phase (11):
    //     bypass_complexCtrlOut_0 bypass_rst ctrl_backEnd port_rst prev_nextStage_0 recovery_flushAllInsns
    //     recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    //     registerFile_complexSrcRegDataA_0 registerFile_complexSrcRegDataB_0
    const auto& pipeReg = q.pipeReg[0];
    t.stall = Control::stall(in.ctrl_backEnd);
    const bool clear = Control::clear(in.ctrl_backEnd);
    const bool flush = SelectiveFlushDetector(in, Pipe::complexQueueData_activeListPtr(pipeReg));
    const bool valid = Pipe::valid(pipeReg);
    const bool isDiv = Pipe::complexQueueData_opType(pipeReg) == COMPLEX_MOP_TYPE_DIV;

    auto& nextStage = out.port_nextStage_0;
    nextStage = {};
    Next::set_valid(nextStage, valid && !(t.stall || clear || in.port_rst || flush));
    Next::set_replay(nextStage, Pipe::replay(pipeReg));
    Next::set_isFlushed(nextStage, isDiv && valid && flush);
    Next::set_complexQueueData(nextStage, Pipe::complexQueueData(pipeReg));
    Next::set_operandA(nextStage, in.registerFile_complexSrcRegDataA_0);
    Next::set_operandB(nextStage, in.registerFile_complexSrcRegDataB_0);
    Next::set_bCtrl(nextStage, in.bypass_complexCtrlOut_0);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      // Synchronous reset clears valid and preserves the rest of the packet.
      if (Pipe::valid(q.pipeReg[0])) Pipe::set_valid(d.pipeReg.at(0), false);
    } else if (!t.stall) {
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
static_assert(std::is_same_v<ComplexIntegerRegisterReadStage::In, ComplexIntegerRegisterReadStage_In> && std::is_same_v<ComplexIntegerRegisterReadStage::Out, ComplexIntegerRegisterReadStage_Out> && ComplexIntegerRegisterReadStage::kFrameV3, "ComplexIntegerRegisterReadStage: the generated frame was changed");
