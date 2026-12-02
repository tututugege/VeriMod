// IntegerRegisterReadStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module IntegerRegisterReadStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/IntegerRegisterReadStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/IntegerRegisterReadStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/IntegerRegisterReadStage_io.h"
struct IntegerRegisterReadStage {
  using In = IntegerRegisterReadStage_In; using Out = IntegerRegisterReadStage_Out; using Care = IntegerRegisterReadStage_Care; using Out_S = IntegerRegisterReadStage_Out_S;
  using In_0 = IntegerRegisterReadStage_In_0; using Out_0 = IntegerRegisterReadStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// IntegerRegisterReadStage.sv:73-97 -- one packed pipeline register per issue lane.
llmcpp::DArr<llmcpp::BV<153>, rsd_cfg::INT_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// The stage is combinational between pipeReg and its outputs; no cross-phase values are needed.
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// Model of IntegerRegisterReadStage. ph_state drives register-file and bypass requests from pipeReg;
// ph_0 reads operands and builds both execution-stage records; ph_next clocks or resets pipeReg.
enum OpOperandType : uint8_t { OOT_REG = 0, OOT_IMM = 1, OOT_PC = 2 };
enum RISCV_ImmType : uint8_t { RISCV_IMM_U = 3 };

// IntegerRegisterReadStage.sv:23-43 RISCV_OpImm -- sign-extend I-type or place a U-type immediate.
LLMCPP_HELPER uint32_t RISCV_OpImm(uint32_t intOperandImm) {
  using ShiftIn = rsd::pk::RISCV_IntOperandImmShift;
  const uint32_t imm = ShiftIn::imm(intOperandImm);
  if (ShiftIn::immType(intOperandImm) == RISCV_IMM_U) return imm << 12;
  return (imm & 0x00080000u) ? (imm | 0xfff00000u) : imm;
}

// IntegerRegisterReadStage.sv:46-61 SelectOperandIntReg -- the default also covers OOT_REG.
LLMCPP_HELPER uint32_t SelectOperandIntReg(uint8_t opType, uint32_t regV,
                                           uint32_t immV, uint32_t pcV) {
  switch (opType) {
    case OOT_IMM: return immV;
    case OOT_PC:  return pcV;
    default:      return regV;
  }
}

// Config/MemoryMapTypes.sv:54-69 ToAddrFromPC, including narrow-PC configurations.
LLMCPP_HELPER uint32_t ToAddrFromPC(uint32_t pc) {
  if constexpr (rsd_cfg::PC_WIDTH == rsd_cfg::ADDR_WIDTH) return pc;
  else {
    const uint32_t lowMask = (uint32_t{1} << (rsd_cfg::PC_WIDTH - 1)) - 1;
    const uint32_t high = (pc >> (rsd_cfg::PC_WIDTH - 1)) & 1;
    return (high << (rsd_cfg::ADDR_WIDTH - 1)) | (pc & lowMask);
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

// IntegerRegisterReadStage.sv:112-192 -- operand selection and the nextStage combinational record.
LLMCPP_HELPER void readLane(const In_0& in, const llmcpp::BV<153>& pipeReg,
                            uint64_t srcRegDataA, uint64_t srcRegDataB,
                            uint32_t bypassCtrl, llmcpp::BV<240>& nextStage) {
  using Pipe = IntegerRegisterReadStage_io::prev_nextStage_t;
  using PReg = IntegerRegisterReadStage_io::registerFile_intSrcRegDataA_t;
  using Next = IntegerRegisterReadStage_io::port_nextStage_t;
  using Ctrl = IntegerRegisterReadStage_io::ctrl_backEnd_t;

  const uint8_t operandTypeA = Pipe::intQueueData_intOpInfo_intSubInfo_operandTypeA(pipeReg);
  const uint8_t operandTypeB = Pipe::intQueueData_intOpInfo_intSubInfo_operandTypeB(pipeReg);
  const uint32_t pc = ToAddrFromPC(Pipe::intQueueData_pc(pipeReg));
  const uint32_t immOut = RISCV_OpImm(Pipe::intQueueData_intOpInfo_intSubInfo_shiftIn(pipeReg));

  uint64_t operandA = 0;
  uint64_t operandB = 0;
  PReg::set_data(operandA, SelectOperandIntReg(operandTypeA, PReg::data(srcRegDataA), immOut, pc));
  PReg::set_data(operandB, SelectOperandIntReg(operandTypeB, PReg::data(srcRegDataB), immOut, pc));
  PReg::set_valid(operandA, operandTypeA != OOT_REG || PReg::valid(srcRegDataA));
  PReg::set_valid(operandB, operandTypeB != OOT_REG || PReg::valid(srcRegDataB));

  const bool flush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
      in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
      in.recovery_flushAllInsns, Pipe::intQueueData_activeListPtr(pipeReg));
  const bool nextValid = (Ctrl::stall(in.ctrl_backEnd) || Ctrl::clear(in.ctrl_backEnd) ||
                          in.port_rst || flush) ? false : Pipe::valid(pipeReg);

  nextStage = llmcpp::BV<240>{};
  Next::set_valid(nextStage, nextValid);
  Next::set_operandA(nextStage, operandA);
  Next::set_operandB(nextStage, operandB);
  Next::set_intQueueData(nextStage, Pipe::intQueueData(pipeReg));
  Next::set_bCtrl(nextStage, bypassCtrl);
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 16 outputs:
    //   bypass_intPhyDstRegNum_0 bypass_intPhyDstRegNum_1 bypass_intPhySrcRegNumA_0 bypass_intPhySrcRegNumA_1
    //   bypass_intPhySrcRegNumB_0 bypass_intPhySrcRegNumB_1 bypass_intReadRegA_0 bypass_intReadRegA_1
    //   bypass_intReadRegB_0 bypass_intReadRegB_1 bypass_intWriteReg_0 bypass_intWriteReg_1
    //   registerFile_intSrcRegNumA_0 registerFile_intSrcRegNumA_1 registerFile_intSrcRegNumB_0
    //   registerFile_intSrcRegNumB_1
// IntegerRegisterReadStage.sv:112-143 -- requests are combinational views of the registered queue data.
using Pipe = IntegerRegisterReadStage_io::prev_nextStage_t;
const auto& pipeReg0 = q.pipeReg[0];
const auto& pipeReg1 = q.pipeReg[1];

out.registerFile_intSrcRegNumA_0 = Pipe::intQueueData_opSrc_phySrcRegNumA(pipeReg0);
out.registerFile_intSrcRegNumB_0 = Pipe::intQueueData_opSrc_phySrcRegNumB(pipeReg0);
out.registerFile_intSrcRegNumA_1 = Pipe::intQueueData_opSrc_phySrcRegNumA(pipeReg1);
out.registerFile_intSrcRegNumB_1 = Pipe::intQueueData_opSrc_phySrcRegNumB(pipeReg1);

out.bypass_intPhySrcRegNumA_0 = Pipe::intQueueData_opSrc_phySrcRegNumA(pipeReg0);
out.bypass_intPhySrcRegNumB_0 = Pipe::intQueueData_opSrc_phySrcRegNumB(pipeReg0);
out.bypass_intPhySrcRegNumA_1 = Pipe::intQueueData_opSrc_phySrcRegNumA(pipeReg1);
out.bypass_intPhySrcRegNumB_1 = Pipe::intQueueData_opSrc_phySrcRegNumB(pipeReg1);
out.bypass_intPhyDstRegNum_0 = Pipe::intQueueData_opDst_phyDstRegNum(pipeReg0);
out.bypass_intPhyDstRegNum_1 = Pipe::intQueueData_opDst_phyDstRegNum(pipeReg1);
out.bypass_intWriteReg_0 = Pipe::intQueueData_opDst_writeReg(pipeReg0) && Pipe::valid(pipeReg0);
out.bypass_intWriteReg_1 = Pipe::intQueueData_opDst_writeReg(pipeReg1) && Pipe::valid(pipeReg1);
out.bypass_intReadRegA_0 = Pipe::intQueueData_intOpInfo_intSubInfo_operandTypeA(pipeReg0) == OOT_REG;
out.bypass_intReadRegB_0 = Pipe::intQueueData_intOpInfo_intSubInfo_operandTypeB(pipeReg0) == OOT_REG;
out.bypass_intReadRegA_1 = Pipe::intQueueData_intOpInfo_intSubInfo_operandTypeA(pipeReg1) == OOT_REG;
out.bypass_intReadRegB_1 = Pipe::intQueueData_intOpInfo_intSubInfo_operandTypeB(pipeReg1) == OOT_REG;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   port_nextStage_0 port_nextStage_1
    //   inputs that become readable at this phase (13):
    //     bypass_intCtrlOut_0 bypass_intCtrlOut_1 bypass_rst ctrl_backEnd port_rst recovery_flushAllInsns
    //     recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    //     registerFile_intSrcRegDataA_0 registerFile_intSrcRegDataA_1 registerFile_intSrcRegDataB_0
    //     registerFile_intSrcRegDataB_1
readLane(in, q.pipeReg[0], in.registerFile_intSrcRegDataA_0, in.registerFile_intSrcRegDataB_0,
         in.bypass_intCtrlOut_0, out.port_nextStage_0);
readLane(in, q.pipeReg[1], in.registerFile_intSrcRegDataA_1, in.registerFile_intSrcRegDataB_1,
         in.bypass_intCtrlOut_1, out.port_nextStage_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// IntegerRegisterReadStage.sv:85-97 -- synchronous reset has priority and clears only valid.
using Pipe = IntegerRegisterReadStage_io::prev_nextStage_t;
if (in.port_rst) {
  for (unsigned i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; ++i)
    Pipe::set_valid(d.pipeReg.at(i), false);
} else if (!IntegerRegisterReadStage_io::ctrl_backEnd_t::stall(in.ctrl_backEnd)) {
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
static_assert(std::is_same_v<IntegerRegisterReadStage::In, IntegerRegisterReadStage_In> && std::is_same_v<IntegerRegisterReadStage::Out, IntegerRegisterReadStage_Out> && IntegerRegisterReadStage::kFrameV3, "IntegerRegisterReadStage: the generated frame was changed");
