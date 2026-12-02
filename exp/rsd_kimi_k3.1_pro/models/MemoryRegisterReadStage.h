// MemoryRegisterReadStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module MemoryRegisterReadStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/MemoryRegisterReadStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/MemoryRegisterReadStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/MemoryRegisterReadStage_io.h"
struct MemoryRegisterReadStage {
  using In = MemoryRegisterReadStage_In; using Out = MemoryRegisterReadStage_Out; using Care = MemoryRegisterReadStage_Care; using Out_S = MemoryRegisterReadStage_Out_S;
  using In_0 = MemoryRegisterReadStage_In_0; using Out_0 = MemoryRegisterReadStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// MemoryRegisterReadStage.sv:49-71 -- one packed pipeline register per memory issue lane.
llmcpp::DArr<llmcpp::BV<138>, rsd_cfg::MEM_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// The stage is combinational between pipeReg and its outputs; no cross-phase values are needed.
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// Model of MemoryRegisterReadStage. ph_state drives register-file and bypass requests from pipeReg;
// ph_0 selects operands and builds both execution-stage records; ph_next clocks or resets pipeReg.
enum OpOperandType : uint8_t { OOT_REG = 0, OOT_IMM = 1, OOT_PC = 2 };

// MemoryRegisterReadStage.sv:22-34 SelectOperand -- the default also covers OOT_REG.
LLMCPP_HELPER uint32_t SelectOperand(uint8_t opType, uint32_t regV,
                                     uint32_t immV, uint32_t pcV) {
  switch (opType) {
    case OOT_IMM: return immV;
    case OOT_PC:  return pcV;
    default:      return regV;
  }
}

// RenameLogic/ActiveListIndexTypes.sv:20-58 SelectiveFlushDetector, including wrapping ranges.
LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                           uint8_t tailPtr, bool flushAllInsns,
                                           uint8_t opPtr) {
  if (!detectRange) return false;
  if (flushAllInsns) return true;
  if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
  return opPtr >= headPtr || opPtr < tailPtr;
}

// MemoryRegisterReadStage.sv:90-174 -- operand selection and the nextStage combinational record.
LLMCPP_HELPER void readLane(const In_0& in, const llmcpp::BV<138>& pipeReg,
                            uint64_t srcRegDataA, uint64_t srcRegDataB,
                            uint32_t bypassCtrl, llmcpp::BV<225>& nextStage) {
  using Pipe = MemoryRegisterReadStage_io::prev_nextStage_t;
  using PReg = MemoryRegisterReadStage_io::registerFile_memSrcRegDataA_t;
  using Next = MemoryRegisterReadStage_io::port_nextStage_t;
  using Ctrl = MemoryRegisterReadStage_io::ctrl_backEnd_t;

  const uint8_t operandTypeA = Pipe::memQueueData_memOpInfo_operandTypeA(pipeReg);
  const uint8_t operandTypeB = Pipe::memQueueData_memOpInfo_operandTypeB(pipeReg);
  const uint32_t pc = Pipe::memQueueData_pc(pipeReg);
  const uint32_t immOut = 0;

  uint64_t operandA = 0;
  uint64_t operandB = 0;
  PReg::set_data(operandA, SelectOperand(operandTypeA, PReg::data(srcRegDataA), immOut, pc));
  PReg::set_data(operandB, SelectOperand(operandTypeB, PReg::data(srcRegDataB), immOut, pc));
  PReg::set_valid(operandA, operandTypeA != OOT_REG || PReg::valid(srcRegDataA));
  PReg::set_valid(operandB, operandTypeB != OOT_REG || PReg::valid(srcRegDataB));

  const bool flush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
      in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
      in.recovery_flushAllInsns, Pipe::memQueueData_activeListPtr(pipeReg));
  const bool nextValid = (Ctrl::stall(in.ctrl_backEnd) || Ctrl::clear(in.ctrl_backEnd) ||
                          in.port_rst || flush) ? false : Pipe::valid(pipeReg);

  nextStage = llmcpp::BV<225>{};
  Next::set_valid(nextStage, nextValid);
  Next::set_memQueueData(nextStage, Pipe::memQueueData(pipeReg));
  Next::set_operandA(nextStage, operandA);
  Next::set_operandB(nextStage, operandB);
  Next::set_bCtrl(nextStage, bypassCtrl);
  Next::set_replay(nextStage, Pipe::replay(pipeReg) && Pipe::valid(pipeReg));
  Next::set_issueQueuePtr(nextStage, Pipe::issueQueuePtr(pipeReg));
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 16 outputs:
    //   bypass_memPhyDstRegNum_0 bypass_memPhyDstRegNum_1 bypass_memPhySrcRegNumA_0 bypass_memPhySrcRegNumA_1
    //   bypass_memPhySrcRegNumB_0 bypass_memPhySrcRegNumB_1 bypass_memReadRegA_0 bypass_memReadRegA_1
    //   bypass_memReadRegB_0 bypass_memReadRegB_1 bypass_memWriteReg_0 bypass_memWriteReg_1
    //   registerFile_memSrcRegNumA_0 registerFile_memSrcRegNumA_1 registerFile_memSrcRegNumB_0
    //   registerFile_memSrcRegNumB_1
// MemoryRegisterReadStage.sv:94-120 -- requests are combinational views of the registered queue data.
using Pipe = MemoryRegisterReadStage_io::prev_nextStage_t;
const auto& pipeReg0 = q.pipeReg[0];
const auto& pipeReg1 = q.pipeReg[1];

out.registerFile_memSrcRegNumA_0 = Pipe::memQueueData_opSrc_phySrcRegNumA(pipeReg0);
out.registerFile_memSrcRegNumB_0 = Pipe::memQueueData_opSrc_phySrcRegNumB(pipeReg0);
out.registerFile_memSrcRegNumA_1 = Pipe::memQueueData_opSrc_phySrcRegNumA(pipeReg1);
out.registerFile_memSrcRegNumB_1 = Pipe::memQueueData_opSrc_phySrcRegNumB(pipeReg1);

out.bypass_memPhySrcRegNumA_0 = Pipe::memQueueData_opSrc_phySrcRegNumA(pipeReg0);
out.bypass_memPhySrcRegNumB_0 = Pipe::memQueueData_opSrc_phySrcRegNumB(pipeReg0);
out.bypass_memPhySrcRegNumA_1 = Pipe::memQueueData_opSrc_phySrcRegNumA(pipeReg1);
out.bypass_memPhySrcRegNumB_1 = Pipe::memQueueData_opSrc_phySrcRegNumB(pipeReg1);
out.bypass_memPhyDstRegNum_0 = Pipe::memQueueData_opDst_phyDstRegNum(pipeReg0);
out.bypass_memPhyDstRegNum_1 = Pipe::memQueueData_opDst_phyDstRegNum(pipeReg1);
out.bypass_memWriteReg_0 = Pipe::memQueueData_opDst_writeReg(pipeReg0) && Pipe::valid(pipeReg0);
out.bypass_memWriteReg_1 = Pipe::memQueueData_opDst_writeReg(pipeReg1) && Pipe::valid(pipeReg1);
out.bypass_memReadRegA_0 = Pipe::memQueueData_memOpInfo_operandTypeA(pipeReg0) == OOT_REG;
out.bypass_memReadRegB_0 = Pipe::memQueueData_memOpInfo_operandTypeB(pipeReg0) == OOT_REG;
out.bypass_memReadRegA_1 = Pipe::memQueueData_memOpInfo_operandTypeA(pipeReg1) == OOT_REG;
out.bypass_memReadRegB_1 = Pipe::memQueueData_memOpInfo_operandTypeB(pipeReg1) == OOT_REG;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   port_nextStage_0 port_nextStage_1
    //   inputs that become readable at this phase (13):
    //     bypass_memCtrlOut_0 bypass_memCtrlOut_1 bypass_rst ctrl_backEnd port_rst recovery_flushAllInsns
    //     recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    //     registerFile_memSrcRegDataA_0 registerFile_memSrcRegDataA_1 registerFile_memSrcRegDataB_0
    //     registerFile_memSrcRegDataB_1
readLane(in, q.pipeReg[0], in.registerFile_memSrcRegDataA_0, in.registerFile_memSrcRegDataB_0,
         in.bypass_memCtrlOut_0, out.port_nextStage_0);
readLane(in, q.pipeReg[1], in.registerFile_memSrcRegDataA_1, in.registerFile_memSrcRegDataB_1,
         in.bypass_memCtrlOut_1, out.port_nextStage_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// MemoryRegisterReadStage.sv:61-71 -- synchronous reset has priority and clears only valid.
using Pipe = MemoryRegisterReadStage_io::prev_nextStage_t;
if (in.port_rst) {
  for (unsigned i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i)
    Pipe::set_valid(d.pipeReg.at(i), false);
} else if (!MemoryRegisterReadStage_io::ctrl_backEnd_t::stall(in.ctrl_backEnd)) {
  d.pipeReg.at(0) = in.prev_nextStage_0;
  d.pipeReg.at(1) = in.prev_nextStage_1;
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
static_assert(std::is_same_v<MemoryRegisterReadStage::In, MemoryRegisterReadStage_In> && std::is_same_v<MemoryRegisterReadStage::Out, MemoryRegisterReadStage_Out> && MemoryRegisterReadStage::kFrameV3, "MemoryRegisterReadStage: the generated frame was changed");
