// FPRegisterWriteStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module FPRegisterWriteStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/FPRegisterWriteStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/FPRegisterWriteStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/FPRegisterWriteStage_io.h"
struct FPRegisterWriteStage {
  using In = FPRegisterWriteStage_In; using Out = FPRegisterWriteStage_Out; using Care = FPRegisterWriteStage_Care; using Out_S = FPRegisterWriteStage_Out_S;
  using In_0 = FPRegisterWriteStage_In_0; using Out_0 = FPRegisterWriteStage_Out_0;
  using In_1 = FPRegisterWriteStage_In_1; using Out_1 = FPRegisterWriteStage_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// FPRegisterWriteStage.sv:29-49 -- packed pipeline payload and its resettable valid bits.
rsd_cfg::uint_for_t<rsd_cfg::FP_ISSUE_WIDTH> valid{};
llmcpp::DArr<llmcpp::BV<132>, rsd_cfg::FP_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// Phase 0 resolves lane control once for both output phases.
bool regValid{}, isDivSqrt{}, update{}, writeReady{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// FPRegisterWriteStage.sv: phase 0 resolves flush/update and the divide/square-root
// handshake; phase 1 builds the ordinary or divide/square-root writeback atomically.
using Pipe = FPRegisterWriteStage_io::prev_nextStage_t;
using RegData = FPRegisterWriteStage_io::registerFile_fpDstRegData_t;
using ALWriteData = FPRegisterWriteStage_io::activeList_fpWriteData_t;
using PendingDst = FPRegisterWriteStage_io::fpDivSqrtUnit_pendingDst_t;
using BackEnd = FPRegisterWriteStage_io::ctrl_backEnd_t;

enum Encoding : uint8_t {
  FP_MOP_TYPE_DIV = 2, FP_MOP_TYPE_SQRT = 3,
  EXEC_STATE_NOT_FINISHED = 0, EXEC_STATE_SUCCESS = 1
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

// FPRegisterWriteStage.sv:61-84 -- pipeline control and FP divide/square-root handoff.
LLMCPP_HELPER void controlLane(const In_0& in, const llmcpp::BV<132>& pipeReg,
                               bool valid, Tmp& t, Out_0& out) {
  const bool stall = BackEnd::stall(in.ctrl_backEnd);
  const bool clear = BackEnd::clear(in.ctrl_backEnd);
  const bool flush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
      in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
      in.recovery_flushAllInsns, Pipe::fpQueueData_activeListPtr(pipeReg));
  const uint8_t opType = Pipe::fpQueueData_fpOpInfo_opType(pipeReg);

  t.regValid = Pipe::dataOut_valid(pipeReg);
  t.update = !stall && !clear && valid && !flush;
  t.isDivSqrt = opType == FP_MOP_TYPE_DIV || opType == FP_MOP_TYPE_SQRT;
  t.writeReady = !stall && !clear && !t.update;
  out.fpDivSqrtUnit_writeReady = t.writeReady;
  out.fpDivSqrtUnit_passedRW = t.update && t.isDivSqrt && Pipe::divSqrtStarted(pipeReg);
}

// FPRegisterWriteStage.sv:87-133 -- register file, active list, flags and writeback override.
LLMCPP_HELPER void writeLane(const In_1& in, const llmcpp::BV<132>& pipeReg,
                             const Tmp& t, Out_1& out) {
  out.registerFile_fpDstRegWE =
      t.update && Pipe::fpQueueData_opDst_writeReg(pipeReg);
  out.registerFile_fpDstRegNum_0 = Pipe::fpQueueData_opDst_phyDstRegNum(pipeReg);
  out.registerFile_fpDstRegData_0 = Pipe::dataOut(pipeReg);

  // Zero supplies dataAddr, isBranch, isStore and both LP_NOT_EXPECTED fields.
  llmcpp::u128 alWriteData = 0;
  ALWriteData::set_ptr(alWriteData, Pipe::fpQueueData_activeListPtr(pipeReg));
  ALWriteData::set_loadQueuePtr(alWriteData, Pipe::fpQueueData_loadQueueRecoveryPtr(pipeReg));
  ALWriteData::set_storeQueuePtr(alWriteData, Pipe::fpQueueData_storeQueueRecoveryPtr(pipeReg));
  ALWriteData::set_pc(alWriteData, Pipe::fpQueueData_pc(pipeReg));
  ALWriteData::set_state(alWriteData,
      t.update && t.regValid ? EXEC_STATE_SUCCESS : EXEC_STATE_NOT_FINISHED);

  out.activeList_fpWrite = t.update && !t.isDivSqrt;
  out.activeList_fpFFlagsData_0 = Pipe::fflagsOut(pipeReg);

  if (in.fpDivSqrtUnit_writeValid && t.writeReady) {
    out.registerFile_fpDstRegWE = PendingDst::writeReg(in.fpDivSqrtUnit_pendingDst_0);
    out.registerFile_fpDstRegNum_0 = PendingDst::phyDstRegNum(in.fpDivSqrtUnit_pendingDst_0);
    RegData::set_valid(out.registerFile_fpDstRegData_0, true);
    RegData::set_data(out.registerFile_fpDstRegData_0, in.fpDivSqrtUnit_DataOut);
    alWriteData = 0;
    ALWriteData::set_ptr(alWriteData, in.fpDivSqrtUnit_writePtr);
    ALWriteData::set_state(alWriteData, EXEC_STATE_SUCCESS);
    out.activeList_fpWrite = true;
    out.activeList_fpFFlagsData_0 = in.fpDivSqrtUnit_FFlagsOut_0;
  }
  out.activeList_fpWriteData_0 = alWriteData;
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
(void)q;
(void)t;
(void)out;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   fpDivSqrtUnit_passedRW fpDivSqrtUnit_writeReady
    //   inputs that become readable at this phase (11):
    //     ctrl_backEnd ctrl_rst fpDivSqrtUnit_DataOut fpDivSqrtUnit_FFlagsOut_0 fpDivSqrtUnit_pendingDst_0
    //     fpDivSqrtUnit_writePtr prev_nextStage_0 recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
controlLane(in, q.pipeReg[0], (q.valid & 1u) != 0, t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 6 outputs:
    //   activeList_fpFFlagsData_0 activeList_fpWrite activeList_fpWriteData_0 registerFile_fpDstRegData_0
    //   registerFile_fpDstRegNum_0 registerFile_fpDstRegWE
    //   inputs that become readable at this phase (1):
    //     fpDivSqrtUnit_writeValid
writeLane(in, q.pipeReg[0], t, out);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// FPRegisterWriteStage.sv:40-49 -- reset clears valid only; stall holds the pipeline.
(void)t;
if (in.ctrl_rst) {
  d.valid = 0;
}
else if (!BackEnd::stall(in.ctrl_backEnd)) {
  d.valid = Pipe::valid(in.prev_nextStage_0);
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
static_assert(std::is_same_v<FPRegisterWriteStage::In, FPRegisterWriteStage_In> && std::is_same_v<FPRegisterWriteStage::Out, FPRegisterWriteStage_Out> && FPRegisterWriteStage::kFrameV3, "FPRegisterWriteStage: the generated frame was changed");
