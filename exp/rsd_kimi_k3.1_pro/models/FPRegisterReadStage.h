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
// FPRegisterReadStage.sv:30-52 -- one packed pipeline register per FP issue lane.
llmcpp::DArr<llmcpp::u128, rsd_cfg::FP_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// This stage is combinational between pipeReg and its outputs; no cross-phase values are needed.
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// Model of FPRegisterReadStage. ph_state drives register-file and bypass requests from pipeReg;
// ph_0 reads operands and builds the execution-stage record; ph_next clocks or resets pipeReg.
enum OpOperandType : uint8_t { OOT_REG = 0 };
enum FPMicroOpSubType : uint8_t { FP_MOP_TYPE_DIV = 2, FP_MOP_TYPE_SQRT = 3 };

// RenameLogic/ActiveListIndexTypes.sv:20-58 SelectiveFlushDetector, including wrapping ranges.
LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                           uint8_t tailPtr, bool flushAllInsns,
                                           uint8_t opPtr) {
  if (!detectRange) return false;
  if (flushAllInsns) return true;
  if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
  return opPtr >= headPtr || opPtr < tailPtr;
}

// FPRegisterReadStage.sv:103-149 -- operands, flush control, and the nextStage record.
LLMCPP_HELPER void readLane(const In_0& in, const llmcpp::u128& pipeReg,
                            llmcpp::BV<FPRegisterReadStage_io::port_nextStage_t::W>& nextStage) {
  using Pipe = FPRegisterReadStage_io::prev_nextStage_t;
  using PReg = FPRegisterReadStage_io::registerFile_fpSrcRegDataA_t;
  using Next = FPRegisterReadStage_io::port_nextStage_t;
  using Ctrl = FPRegisterReadStage_io::ctrl_backEnd_t;

  const uint8_t operandTypeA = Pipe::fpQueueData_fpOpInfo_operandTypeA(pipeReg);
  const uint8_t operandTypeB = Pipe::fpQueueData_fpOpInfo_operandTypeB(pipeReg);
  const uint8_t operandTypeC = Pipe::fpQueueData_fpOpInfo_operandTypeC(pipeReg);
  uint64_t operandA = in.registerFile_fpSrcRegDataA_0;
  uint64_t operandB = in.registerFile_fpSrcRegDataB_0;
  uint64_t operandC = in.registerFile_fpSrcRegDataC_0;
  PReg::set_valid(operandA, operandTypeA != OOT_REG || PReg::valid(in.registerFile_fpSrcRegDataA_0));
  PReg::set_valid(operandB, operandTypeB != OOT_REG || PReg::valid(in.registerFile_fpSrcRegDataB_0));
  PReg::set_valid(operandC, operandTypeC != OOT_REG || PReg::valid(in.registerFile_fpSrcRegDataC_0));

  const bool flush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
      in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
      in.recovery_flushAllInsns, Pipe::fpQueueData_activeListPtr(pipeReg));
  const bool nextValid = (Ctrl::stall(in.ctrl_backEnd) || Ctrl::clear(in.ctrl_backEnd) ||
                          in.port_rst || flush) ? false : Pipe::valid(pipeReg);
  const uint8_t opType = Pipe::fpQueueData_fpOpInfo_opType(pipeReg);
  const bool isDivSqrt = opType == FP_MOP_TYPE_DIV || opType == FP_MOP_TYPE_SQRT;

  nextStage = llmcpp::BV<FPRegisterReadStage_io::port_nextStage_t::W>{};
  Next::set_valid(nextStage, nextValid);
  Next::set_replay(nextStage, Pipe::replay(pipeReg));
  Next::set_isFlushed(nextStage, isDivSqrt && Pipe::valid(pipeReg) && flush);
  Next::set_operandA(nextStage, operandA);
  Next::set_operandB(nextStage, operandB);
  Next::set_operandC(nextStage, operandC);
  Next::set_fpQueueData(nextStage, Pipe::fpQueueData(pipeReg));
  Next::set_bCtrl(nextStage, in.bypass_fpCtrlOut_0);
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 11 outputs:
    //   bypass_fpPhyDstRegNum_0 bypass_fpPhySrcRegNumA_0 bypass_fpPhySrcRegNumB_0 bypass_fpPhySrcRegNumC_0
    //   bypass_fpReadRegA bypass_fpReadRegB bypass_fpReadRegC bypass_fpWriteReg registerFile_fpSrcRegNumA_0
    //   registerFile_fpSrcRegNumB_0 registerFile_fpSrcRegNumC_0
// FPRegisterReadStage.sv:73-101 -- requests are combinational views of the registered queue data.
using Pipe = FPRegisterReadStage_io::prev_nextStage_t;
const auto& pipeReg = q.pipeReg[0];

out.registerFile_fpSrcRegNumA_0 = Pipe::fpQueueData_opSrc_phySrcRegNumA(pipeReg);
out.registerFile_fpSrcRegNumB_0 = Pipe::fpQueueData_opSrc_phySrcRegNumB(pipeReg);
out.registerFile_fpSrcRegNumC_0 = Pipe::fpQueueData_opSrc_phySrcRegNumC(pipeReg);
out.bypass_fpPhySrcRegNumA_0 = Pipe::fpQueueData_opSrc_phySrcRegNumA(pipeReg);
out.bypass_fpPhySrcRegNumB_0 = Pipe::fpQueueData_opSrc_phySrcRegNumB(pipeReg);
out.bypass_fpPhySrcRegNumC_0 = Pipe::fpQueueData_opSrc_phySrcRegNumC(pipeReg);
out.bypass_fpPhyDstRegNum_0 = Pipe::fpQueueData_opDst_phyDstRegNum(pipeReg);
out.bypass_fpWriteReg = Pipe::fpQueueData_opDst_writeReg(pipeReg) && Pipe::valid(pipeReg);
out.bypass_fpReadRegA = Pipe::fpQueueData_fpOpInfo_operandTypeA(pipeReg) == OOT_REG;
out.bypass_fpReadRegB = Pipe::fpQueueData_fpOpInfo_operandTypeB(pipeReg) == OOT_REG;
out.bypass_fpReadRegC = Pipe::fpQueueData_fpOpInfo_operandTypeC(pipeReg) == OOT_REG;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 1 outputs:
    //   port_nextStage_0
    //   inputs that become readable at this phase (12):
    //     bypass_fpCtrlOut_0 bypass_rst ctrl_backEnd port_rst prev_nextStage_0 recovery_flushAllInsns
    //     recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    //     registerFile_fpSrcRegDataA_0 registerFile_fpSrcRegDataB_0 registerFile_fpSrcRegDataC_0
readLane(in, q.pipeReg[0], out.port_nextStage_0);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// FPRegisterReadStage.sv:42-52 -- synchronous reset clears only valid; a stall holds all state.
using Pipe = FPRegisterReadStage_io::prev_nextStage_t;
if (in.port_rst) {
  for (unsigned i = 0; i < rsd_cfg::FP_ISSUE_WIDTH; ++i)
    Pipe::set_valid(d.pipeReg.at(i), false);
} else if (!FPRegisterReadStage_io::ctrl_backEnd_t::stall(in.ctrl_backEnd)) {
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
