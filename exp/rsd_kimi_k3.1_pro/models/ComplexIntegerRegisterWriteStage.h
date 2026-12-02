// ComplexIntegerRegisterWriteStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module ComplexIntegerRegisterWriteStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/ComplexIntegerRegisterWriteStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/ComplexIntegerRegisterWriteStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/ComplexIntegerRegisterWriteStage_io.h"
struct ComplexIntegerRegisterWriteStage {
  using In = ComplexIntegerRegisterWriteStage_In; using Out = ComplexIntegerRegisterWriteStage_Out; using Care = ComplexIntegerRegisterWriteStage_Care; using Out_S = ComplexIntegerRegisterWriteStage_Out_S;
  using In_0 = ComplexIntegerRegisterWriteStage_In_0; using Out_0 = ComplexIntegerRegisterWriteStage_Out_0;
  using In_1 = ComplexIntegerRegisterWriteStage_In_1; using Out_1 = ComplexIntegerRegisterWriteStage_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// ComplexIntegerRegisterWriteStage.sv:29-50 -- packed pipeline registers.
enum ComplexMicroOpSubType : uint8_t {
  COMPLEX_MOP_TYPE_MUL = 0, COMPLEX_MOP_TYPE_DIV = 1
};
enum ExecutionState : uint8_t {
  EXEC_STATE_NOT_FINISHED = 0, EXEC_STATE_SUCCESS = 1
};
llmcpp::DArr<llmcpp::u128, rsd_cfg::COMPLEX_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// Pipeline control and per-lane qualification shared by ph_0, ph_1 and ph_next.
bool stall{}, clear{}, divWriteReady{};
bool update[rsd_cfg::COMPLEX_ISSUE_WIDTH]{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// ComplexIntegerRegisterWriteStage.sv models the complex writeback lane.
// ph_0 resolves recovery and divider flow control; ph_1 drives the shared
// register-file/active-list ports; ph_next implements the pipeline register.
using Pipe = ComplexIntegerRegisterWriteStage_io::prev_nextStage_t;
using ALWriteData = ComplexIntegerRegisterWriteStage_io::activeList_complexWriteData_t;
using Ctrl = ComplexIntegerRegisterWriteStage_io::ctrl_backEnd_t;
using DivDst = ComplexIntegerRegisterWriteStage_io::mulDivUnit_divPendingDst_t;
using RegData = ComplexIntegerRegisterWriteStage_io::registerFile_complexDstRegData_t;

// RenameLogic/ActiveListIndexTypes.sv:20-58 SelectiveFlushDetector.
LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                           uint8_t tailPtr, bool flushAllInsns,
                                           uint8_t opPtr) {
  if (!detectRange) return false;
  if (flushAllInsns) return true;
  if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
  return opPtr >= headPtr || opPtr < tailPtr;
}

// ComplexIntegerRegisterWriteStage.sv:99-118 -- normal active-list record.
// Zero initialization supplies dataAddr, isBranch, isStore, elp and nextELP;
// EXEC_STATE_NOT_FINISHED is also the zero encoding.
LLMCPP_HELPER llmcpp::u128 MakeActiveListWriteData(const llmcpp::u128& pipeReg,
                                                    bool update) {
  llmcpp::u128 alWriteData = 0;
  ALWriteData::set_ptr(alWriteData, Pipe::complexQueueData_activeListPtr(pipeReg));
  ALWriteData::set_loadQueuePtr(alWriteData, Pipe::complexQueueData_loadQueueRecoveryPtr(pipeReg));
  ALWriteData::set_storeQueuePtr(alWriteData, Pipe::complexQueueData_storeQueueRecoveryPtr(pipeReg));
  ALWriteData::set_pc(alWriteData, Pipe::complexQueueData_pc(pipeReg));
  ALWriteData::set_state(alWriteData,
      update && Pipe::dataOut_valid(pipeReg) ? Q::EXEC_STATE_SUCCESS :
                                               Q::EXEC_STATE_NOT_FINISHED);
  return alWriteData;
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   mulDivUnit_divPassedRW mulDivUnit_divWriteReady
    //   inputs that become readable at this phase (11):
    //     ctrl_backEnd ctrl_rst mulDivUnit_divPendingDst_0 mulDivUnit_divWriteData mulDivUnit_divWritePtr
    //     mulDivUnit_dummy prev_nextStage_0 recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
// ComplexIntegerRegisterWriteStage.sv:63-85 -- flush, update and divider flow control.
t.stall = Ctrl::stall(in.ctrl_backEnd);
t.clear = Ctrl::clear(in.ctrl_backEnd);
for (unsigned i = 0; i < rsd_cfg::COMPLEX_ISSUE_WIDTH; ++i) {
  const auto& pipeReg = q.pipeReg[i];
  const bool flush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
      in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
      in.recovery_flushAllInsns, Pipe::complexQueueData_activeListPtr(pipeReg));
  const bool isDiv = Pipe::complexQueueData_opType(pipeReg) == Q::COMPLEX_MOP_TYPE_DIV;
  t.update[i] = !t.stall && !t.clear && Pipe::valid(pipeReg) && !flush;

  // This configuration has one complex lane and therefore scalar divider ports.
  if (i == 0) {
    out.mulDivUnit_divPassedRW = t.update[i] && isDiv && Pipe::divStarted(pipeReg);
    t.divWriteReady = !t.stall && !t.clear && !t.update[i];
    out.mulDivUnit_divWriteReady = t.divWriteReady;
  }
}
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 5 outputs:
    //   activeList_complexWrite activeList_complexWriteData_0 registerFile_complexDstRegData_0
    //   registerFile_complexDstRegNum_0 registerFile_complexDstRegWE
    //   inputs that become readable at this phase (1):
    //     mulDivUnit_divWriteValid
// ComplexIntegerRegisterWriteStage.sv:88-133 -- normal writeback followed by
// the atomic divider-completion override of both shared ports.
const auto& pipeReg = q.pipeReg[0];
out.registerFile_complexDstRegWE = t.update[0] && Pipe::complexQueueData_opDst_writeReg(pipeReg);
out.registerFile_complexDstRegNum_0 = Pipe::complexQueueData_opDst_phyDstRegNum(pipeReg);
out.registerFile_complexDstRegData_0 = Pipe::dataOut(pipeReg);
out.activeList_complexWrite = t.update[0] &&
    Pipe::complexQueueData_opType(pipeReg) != Q::COMPLEX_MOP_TYPE_DIV;
out.activeList_complexWriteData_0 = MakeActiveListWriteData(pipeReg, t.update[0]);

if (in.mulDivUnit_divWriteValid && t.divWriteReady) {
  out.registerFile_complexDstRegWE = DivDst::writeReg(in.mulDivUnit_divPendingDst_0);
  out.registerFile_complexDstRegNum_0 = DivDst::phyDstRegNum(in.mulDivUnit_divPendingDst_0);
  uint64_t divRegData = 0;
  RegData::set_valid(divRegData, true);
  RegData::set_data(divRegData, in.mulDivUnit_divWriteData);
  out.registerFile_complexDstRegData_0 = divRegData;

  llmcpp::u128 alWriteData = 0;
  ALWriteData::set_ptr(alWriteData, in.mulDivUnit_divWritePtr);
  ALWriteData::set_state(alWriteData, Q::EXEC_STATE_SUCCESS);
  out.activeList_complexWriteData_0 = alWriteData;
  out.activeList_complexWrite = true;
}
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// ComplexIntegerRegisterWriteStage.sv:40-50 -- synchronous reset clears only
// valid; a stalled pipeline retains every bit, otherwise it captures prev.
if (in.ctrl_rst) {
  for (unsigned i = 0; i < rsd_cfg::COMPLEX_ISSUE_WIDTH; ++i)
    Pipe::set_valid(d.pipeReg.at(i), false);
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
    ph_1(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<ComplexIntegerRegisterWriteStage::In, ComplexIntegerRegisterWriteStage_In> && std::is_same_v<ComplexIntegerRegisterWriteStage::Out, ComplexIntegerRegisterWriteStage_Out> && ComplexIntegerRegisterWriteStage::kFrameV3, "ComplexIntegerRegisterWriteStage: the generated frame was changed");
