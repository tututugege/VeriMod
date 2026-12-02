// IntegerRegisterWriteStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module IntegerRegisterWriteStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/IntegerRegisterWriteStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/IntegerRegisterWriteStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/IntegerRegisterWriteStage_io.h"
struct IntegerRegisterWriteStage {
  using In = IntegerRegisterWriteStage_In; using Out = IntegerRegisterWriteStage_Out; using Care = IntegerRegisterWriteStage_Care; using Out_S = IntegerRegisterWriteStage_Out_S;
  using In_0 = IntegerRegisterWriteStage_In_0; using Out_0 = IntegerRegisterWriteStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// The valid bits are kept as a mask; pipeReg retains the packed RTL payload.
rsd_cfg::uint_for_t<rsd_cfg::INT_ISSUE_WIDTH> valid{};
llmcpp::DArr<llmcpp::BV<269>, rsd_cfg::INT_ISSUE_WIDTH> pipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// All combinational values are consumed by the lane outputs in ph_0.
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// IntegerRegisterWriteStage.sv: ph_state exposes registered writeback and replay
// payloads; ph_0 performs flush/update control, active-list completion, branch
// reporting and register-write enables; ph_next clocks the two pipeline entries.
using Pipe = IntegerRegisterWriteStage_io::prev_nextStage_t;
using Branch = IntegerRegisterWriteStage_io::ifStage_brResult_t;
using ALWrite = IntegerRegisterWriteStage_io::activeList_intWriteData_t;
using BackEnd = IntegerRegisterWriteStage_io::ctrl_backEnd_t;

// Fixed package encodings (MicroOp.sv and SchedulerTypes.sv).
enum Encoding : uint8_t {
  INT_MOP_TYPE_BR = 2, INT_MOP_TYPE_RIJ = 3,
  EXEC_STATE_NOT_FINISHED = 0, EXEC_STATE_SUCCESS = 1,
  EXEC_STATE_REFETCH_NEXT = 3, EXEC_STATE_FAULT_INSN_MISALIGNED = 14,
  EXEC_STATE_FAULT_LPAD = 17
};

// RenameLogic/ActiveListIndexTypes.sv:20-58 SelectiveFlushDetector.
LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                           uint8_t tailPtr, bool flushAllInsns,
                                           uint8_t opPtr) {
  if (!detectRange) return false;
  if (flushAllInsns) return true;
  if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
  return opPtr >= headPtr || opPtr < tailPtr;
}

// IntegerRegisterWriteStage.sv:65-149 -- combinational behavior of one lane.
LLMCPP_HELPER void writeLane(const In_0& in, const llmcpp::BV<269>& pipeReg,
                             bool valid, llmcpp::u128& alWriteData,
                             llmcpp::u128& brResult, uint8_t& intWrite,
                             uint8_t& intDstRegWE, uint8_t& intRecordEntry) {
  const bool stall = BackEnd::stall(in.ctrl_backEnd);
  const bool clear = BackEnd::clear(in.ctrl_backEnd);
  const bool regValid = Pipe::dataOut_valid(pipeReg);
  const bool flush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
      in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
      in.recovery_flushAllInsns, Pipe::intQueueData_activeListPtr(pipeReg));
  const bool update = !stall && !clear && valid && !flush;

  // Register file and replay controls.
  intDstRegWE = update && Pipe::intQueueData_opDst_writeReg(pipeReg);
  intRecordEntry = update && !regValid;
  intWrite = update;

  // Branch results: only valid is modified from the registered payload.
  brResult = Pipe::brResult(pipeReg);
  Branch::set_valid(brResult, Branch::valid(brResult) && update && regValid);

  // Active-list identity, queue recovery pointers and default next PC.
  alWriteData = 0;
  ALWrite::set_ptr(alWriteData, Pipe::intQueueData_activeListPtr(pipeReg));
  ALWrite::set_loadQueuePtr(alWriteData, Pipe::intQueueData_loadQueueRecoveryPtr(pipeReg));
  ALWrite::set_storeQueuePtr(alWriteData, Pipe::intQueueData_storeQueueRecoveryPtr(pipeReg));
  const uint32_t nextAddr = Branch::nextAddr(brResult);
  ALWrite::set_pc(alWriteData, nextAddr);
  const uint8_t opType = Pipe::intQueueData_opType(pipeReg);
  ALWrite::set_isBranch(alWriteData, opType == INT_MOP_TYPE_BR || opType == INT_MOP_TYPE_RIJ);
  ALWrite::set_elp(alWriteData, Pipe::intQueueData_elp(pipeReg));
  ALWrite::set_nextELP(alWriteData, Pipe::intQueueData_nextELP(pipeReg));

  // Execution state, including LPAD failure and refetch-on-misprediction.
  uint8_t state = EXEC_STATE_NOT_FINISHED;
  if (update && regValid) {
    if (Pipe::lplCheckFail(pipeReg)) {
      state = EXEC_STATE_FAULT_LPAD;
      ALWrite::set_pc(alWriteData, Pipe::intQueueData_pc(pipeReg));
    }
    else {
      state = Pipe::brMissPred(pipeReg) ? EXEC_STATE_REFETCH_NEXT : EXEC_STATE_SUCCESS;
    }
  }

  // A completed branch with a misaligned target faults at its source PC.
  if ((state == EXEC_STATE_REFETCH_NEXT || state == EXEC_STATE_SUCCESS) &&
      sv::bits(nextAddr, 0, rsd_cfg::INSN_ADDR_BIT_WIDTH) != 0 && Branch::valid(brResult)) {
    state = EXEC_STATE_FAULT_INSN_MISALIGNED;
    ALWrite::set_pc(alWriteData, Pipe::intQueueData_pc(pipeReg));
    ALWrite::set_dataAddr(alWriteData, nextAddr);
  }
  ALWrite::set_state(alWriteData, state);
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   registerFile_intDstRegData_0 registerFile_intDstRegData_1 registerFile_intDstRegNum_0
    //   registerFile_intDstRegNum_1 scheduler_intRecordData_0 scheduler_intRecordData_1
(void)t;
for (int i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; ++i) {
  const auto& pipeReg = q.pipeReg[i];
  const uint64_t dataOut = Pipe::dataOut(pipeReg);
  const uint8_t regNum = Pipe::intQueueData_opDst_phyDstRegNum(pipeReg);
  const auto intQueueData = Pipe::intQueueData(pipeReg);
  if (i == 0) {
    out.registerFile_intDstRegData_0 = dataOut;
    out.registerFile_intDstRegNum_0 = regNum;
    out.scheduler_intRecordData_0 = intQueueData;
  }
  else {
    out.registerFile_intDstRegData_1 = dataOut;
    out.registerFile_intDstRegNum_1 = regNum;
    out.scheduler_intRecordData_1 = intQueueData;
  }
}
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 10 outputs:
    //   activeList_intWriteData_0 activeList_intWriteData_1 activeList_intWrite_0 activeList_intWrite_1
    //   ifStage_brResult_0 ifStage_brResult_1 registerFile_intDstRegWE_0 registerFile_intDstRegWE_1
    //   scheduler_intRecordEntry_0 scheduler_intRecordEntry_1
    //   inputs that become readable at this phase (8):
    //     ctrl_backEnd ctrl_rst prev_nextStage_0 prev_nextStage_1 recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
writeLane(in, q.pipeReg[0], q.valid & (1u << 0),
          out.activeList_intWriteData_0, out.ifStage_brResult_0,
          out.activeList_intWrite_0, out.registerFile_intDstRegWE_0,
          out.scheduler_intRecordEntry_0);
writeLane(in, q.pipeReg[1], q.valid & (1u << 1),
          out.activeList_intWriteData_1, out.ifStage_brResult_1,
          out.activeList_intWrite_1, out.registerFile_intDstRegWE_1,
          out.scheduler_intRecordEntry_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
(void)t;
if (in.ctrl_rst) {
  d.valid = 0;
}
else if (!BackEnd::stall(in.ctrl_backEnd)) {
  d.valid = (Pipe::valid(in.prev_nextStage_1) << 1) | Pipe::valid(in.prev_nextStage_0);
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
static_assert(std::is_same_v<IntegerRegisterWriteStage::In, IntegerRegisterWriteStage_In> && std::is_same_v<IntegerRegisterWriteStage::Out, IntegerRegisterWriteStage_Out> && IntegerRegisterWriteStage::kFrameV3, "IntegerRegisterWriteStage: the generated frame was changed");
