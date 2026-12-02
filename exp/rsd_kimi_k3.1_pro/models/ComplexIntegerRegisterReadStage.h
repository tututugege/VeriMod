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
// ComplexIntegerRegisterReadStage.sv:30-52 -- one packed pipeline register per complex issue lane.
llmcpp::DArr<llmcpp::u128, rsd_cfg::COMPLEX_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// The stage is combinational between pipeReg and its outputs; no cross-phase values are needed.
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// Model of ComplexIntegerRegisterReadStage. ph_state drives register-file and bypass requests
// from pipeReg; ph_0 builds the execution-stage record; ph_next clocks or resets pipeReg.
enum ComplexMicroOpSubType : uint8_t {
  COMPLEX_MOP_TYPE_MUL = 0, COMPLEX_MOP_TYPE_DIV = 1
};

// RenameLogic/ActiveListIndexTypes.sv:20-58 SelectiveFlushDetector, including wrapping ranges.
LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                           uint8_t tailPtr, bool flushAllInsns,
                                           uint8_t opPtr) {
  if (!detectRange) return false;
  if (flushAllInsns) return true;
  if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
  return opPtr >= headPtr || opPtr < tailPtr;
}

// ComplexIntegerRegisterReadStage.sv:65-140 -- flush control and nextStage combinational record.
LLMCPP_HELPER void readLane(const In_0& in, const llmcpp::u128& pipeReg,
                            uint64_t srcRegDataA, uint64_t srcRegDataB,
                            uint32_t bypassCtrl, llmcpp::BV<171>& nextStage) {
  using Pipe = ComplexIntegerRegisterReadStage_io::prev_nextStage_t;
  using Next = ComplexIntegerRegisterReadStage_io::port_nextStage_t;
  using Ctrl = ComplexIntegerRegisterReadStage_io::ctrl_backEnd_t;

  const bool flush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
      in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
      in.recovery_flushAllInsns, Pipe::complexQueueData_activeListPtr(pipeReg));
  const bool nextValid = (Ctrl::stall(in.ctrl_backEnd) || Ctrl::clear(in.ctrl_backEnd) ||
                          in.port_rst || flush) ? false : Pipe::valid(pipeReg);
  const bool isDiv = Pipe::complexQueueData_opType(pipeReg) == COMPLEX_MOP_TYPE_DIV;

  nextStage = llmcpp::BV<171>{};
  Next::set_valid(nextStage, nextValid);
  Next::set_replay(nextStage, Pipe::replay(pipeReg));
  Next::set_isFlushed(nextStage, isDiv && Pipe::valid(pipeReg) && flush);
  Next::set_operandA(nextStage, srcRegDataA);
  Next::set_operandB(nextStage, srcRegDataB);
  Next::set_complexQueueData(nextStage, Pipe::complexQueueData(pipeReg));
  Next::set_bCtrl(nextStage, bypassCtrl);
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 8 outputs:
    //   bypass_complexPhyDstRegNum_0 bypass_complexPhySrcRegNumA_0 bypass_complexPhySrcRegNumB_0
    //   bypass_complexReadRegA bypass_complexReadRegB bypass_complexWriteReg registerFile_complexSrcRegNumA_0
    //   registerFile_complexSrcRegNumB_0
// ComplexIntegerRegisterReadStage.sv:69-97 -- requests are views of the registered queue data.
using Pipe = ComplexIntegerRegisterReadStage_io::prev_nextStage_t;
const auto& pipeReg = q.pipeReg[0];
const uint8_t srcRegNumA = Pipe::complexQueueData_opSrc_phySrcRegNumA(pipeReg);
const uint8_t srcRegNumB = Pipe::complexQueueData_opSrc_phySrcRegNumB(pipeReg);

out.registerFile_complexSrcRegNumA_0 = srcRegNumA;
out.registerFile_complexSrcRegNumB_0 = srcRegNumB;
out.bypass_complexPhySrcRegNumA_0 = srcRegNumA;
out.bypass_complexPhySrcRegNumB_0 = srcRegNumB;
out.bypass_complexPhyDstRegNum_0 = Pipe::complexQueueData_opDst_phyDstRegNum(pipeReg);
out.bypass_complexWriteReg = Pipe::complexQueueData_opDst_writeReg(pipeReg) && Pipe::valid(pipeReg);
// Complex integer operands are always physical-register operands in this configuration.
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
readLane(in, q.pipeReg[0], in.registerFile_complexSrcRegDataA_0,
         in.registerFile_complexSrcRegDataB_0, in.bypass_complexCtrlOut_0,
         out.port_nextStage_0);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// ComplexIntegerRegisterReadStage.sv:42-52 -- synchronous reset has priority and clears only valid.
using Pipe = ComplexIntegerRegisterReadStage_io::prev_nextStage_t;
if (in.port_rst) {
  for (unsigned i = 0; i < rsd_cfg::COMPLEX_ISSUE_WIDTH; ++i)
    Pipe::set_valid(d.pipeReg.at(i), false);
} else if (!ComplexIntegerRegisterReadStage_io::ctrl_backEnd_t::stall(in.ctrl_backEnd)) {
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
