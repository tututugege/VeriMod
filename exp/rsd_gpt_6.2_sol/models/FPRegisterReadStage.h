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
    llmcpp::DArr<std::remove_cvref_t<decltype(In::prev_nextStage_0)>, rsd_cfg::FP_ISSUE_WIDTH> pipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    bool fpReadRegA{}, fpReadRegB{}, fpReadRegC{};
    bool stall{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
  // FPRegisterReadStage: state drives the register-file and bypass requests;
  // phase 0 builds the execution input, and next clocks the issue-stage latch.
  using Pipe = FPRegisterReadStage_io::prev_nextStage_t;
  using Next = FPRegisterReadStage_io::port_nextStage_t;
  using PReg = FPRegisterReadStage_io::registerFile_fpSrcRegDataA_t;
  using Control = FPRegisterReadStage_io::ctrl_backEnd_t;
  static constexpr unsigned OOT_REG = 0;
  static constexpr unsigned FP_MOP_TYPE_DIV = 2;
  static constexpr unsigned FP_MOP_TYPE_SQRT = 3;

  // FPRegisterReadStage.sv:42: synchronous reset clears only valid, even on stall.
  LLMCPP_HELPER void latchIssue(const In& in, const Q& q, const Tmp& t, D& d) {
    if (in.port_rst) {
      if (Pipe::valid(q.pipeReg[0])) Pipe::set_valid(d.pipeReg.at(0), false);
    } else if (!t.stall) {
      d.pipeReg.at(0) = in.prev_nextStage_0;
    }
  }

  // FPRegisterReadStage.sv:80: both consumers see the same source register numbers.
  LLMCPP_HELPER void driveReadRequests(const Q& q, Tmp& t, Out_S& out) {
    const auto& pipeReg = q.pipeReg[0];
    out.registerFile_fpSrcRegNumA_0 = out.bypass_fpPhySrcRegNumA_0 =
        Pipe::fpQueueData_opSrc_phySrcRegNumA(pipeReg);
    out.registerFile_fpSrcRegNumB_0 = out.bypass_fpPhySrcRegNumB_0 =
        Pipe::fpQueueData_opSrc_phySrcRegNumB(pipeReg);
    out.registerFile_fpSrcRegNumC_0 = out.bypass_fpPhySrcRegNumC_0 =
        Pipe::fpQueueData_opSrc_phySrcRegNumC(pipeReg);
    out.bypass_fpPhyDstRegNum_0 = Pipe::fpQueueData_opDst_phyDstRegNum(pipeReg);
    out.bypass_fpWriteReg = Pipe::valid(pipeReg) && Pipe::fpQueueData_opDst_writeReg(pipeReg);
    out.bypass_fpReadRegA = t.fpReadRegA = Pipe::fpQueueData_fpOpInfo_operandTypeA(pipeReg) == OOT_REG;
    out.bypass_fpReadRegB = t.fpReadRegB = Pipe::fpQueueData_fpOpInfo_operandTypeB(pipeReg) == OOT_REG;
    out.bypass_fpReadRegC = t.fpReadRegC = Pipe::fpQueueData_fpOpInfo_operandTypeC(pipeReg) == OOT_REG;
  }

  // FPRegisterReadStage.sv:103: non-register operands are always ready.
  LLMCPP_HELPER uint64_t readOperand(uint64_t operand, bool readReg) {
    if (!readReg) PReg::set_valid(operand, true);
    return operand;
  }

  // ActiveListIndexTypes.sv:20: circular recovery range, excluding its tail.
  LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned opPtr) {
    const auto head = in.recovery_flushRangeHeadPtr;
    const auto tail = in.recovery_flushRangeTailPtr;
    return in.recovery_toRecoveryPhase && (in.recovery_flushAllInsns ||
        (head <= tail ? head <= opPtr && opPtr < tail : head <= opPtr || opPtr < tail));
  }

  // FPRegisterReadStage.sv:111: build the execution-stage input and cancel
  // flushed divider reservations independently of stall, clear, and reset.
  LLMCPP_HELPER void driveNextStage(const In_0& in, const Q& q, const Tmp& t, Out_0& out) {
    const auto& pipeReg = q.pipeReg[0];
    const bool valid = Pipe::valid(pipeReg);
    const bool flush = valid && SelectiveFlushDetector(in, Pipe::fpQueueData_activeListPtr(pipeReg));
    const bool clear = Control::clear(in.ctrl_backEnd);
    const auto opType = Pipe::fpQueueData_fpOpInfo_opType(pipeReg);
    auto& nextStage = out.port_nextStage_0;
    nextStage = {};
    Next::set_valid(nextStage, valid && !(t.stall || clear || in.port_rst || flush));
    Next::set_replay(nextStage, Pipe::replay(pipeReg));
    Next::set_isFlushed(nextStage, flush && (opType == FP_MOP_TYPE_DIV || opType == FP_MOP_TYPE_SQRT));
    Next::set_operandA(nextStage, readOperand(in.registerFile_fpSrcRegDataA_0, t.fpReadRegA));
    Next::set_operandB(nextStage, readOperand(in.registerFile_fpSrcRegDataB_0, t.fpReadRegB));
    Next::set_operandC(nextStage, readOperand(in.registerFile_fpSrcRegDataC_0, t.fpReadRegC));
    Next::set_fpQueueData(nextStage, Pipe::fpQueueData(pipeReg));
    Next::set_bCtrl(nextStage, in.bypass_fpCtrlOut_0);
  }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 11 outputs:
    //   bypass_fpPhyDstRegNum_0 bypass_fpPhySrcRegNumA_0 bypass_fpPhySrcRegNumB_0 bypass_fpPhySrcRegNumC_0
    //   bypass_fpReadRegA bypass_fpReadRegB bypass_fpReadRegC bypass_fpWriteReg registerFile_fpSrcRegNumA_0
    //   registerFile_fpSrcRegNumB_0 registerFile_fpSrcRegNumC_0
    driveReadRequests(q, t, out);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 1 outputs:
    //   port_nextStage_0
    //   inputs that become readable at this phase (12):
    //     bypass_fpCtrlOut_0 bypass_rst ctrl_backEnd port_rst prev_nextStage_0 recovery_flushAllInsns
    //     recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    //     registerFile_fpSrcRegDataA_0 registerFile_fpSrcRegDataB_0 registerFile_fpSrcRegDataC_0
    t.stall = Control::stall(in.ctrl_backEnd);
    driveNextStage(in, q, t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    latchIssue(in, q, t, d);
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
