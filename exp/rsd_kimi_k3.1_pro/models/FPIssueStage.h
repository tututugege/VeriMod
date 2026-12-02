// FPIssueStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module FPIssueStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/FPIssueStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/FPIssueStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/FPIssueStage_io.h"
struct FPIssueStage {
  using In = FPIssueStage_In; using Out = FPIssueStage_Out; using Care = FPIssueStage_Care; using Out_S = FPIssueStage_Out_S;
  using In_0 = FPIssueStage_In_0; using Out_0 = FPIssueStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// FPIssueStage.sv:29-41 -- one packed IssueStageRegPath per FP issue lane.
llmcpp::DArr<uint8_t, rsd_cfg::FP_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// FPIssueStage.sv:44-61 -- valid bit retained or selectively flushed on a stall.
uint8_t nextPipeRegValid{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// Model of FPIssueStage. ph_state exposes registered scheduler state; ph_0
// selects issue/replay data and builds the register-read path; ph_next clocks pipeReg.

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

// FPIssueStage.sv:44-61 -- nextPipeReg uses issuedData even while replaying.
LLMCPP_HELPER uint8_t nextPipeRegValid(const In_0& in, uint8_t pipeReg) {
  using Pipe = FPIssueStage_io::prev_fpNextStage_t;
  using Entry = FPIssueStage_io::scheduler_fpIssuedData_t;
  return Pipe::valid(pipeReg) &&
      !SelectiveFlushDetector(in.recovery_toRecoveryPhase,
          in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
          in.recovery_flushAllInsns, Entry::activeListPtr(in.scheduler_fpIssuedData_0));
}

// FPIssueStage.sv:72-122 -- select an operation, issue it, and build nextStage.
LLMCPP_HELPER void issueLane(const In_0& in, uint8_t pipeReg,
    llmcpp::u128& nextStage, uint8_t& fpIssue, uint8_t& acquire,
    uint8_t& acquireActiveListPtr, uint8_t& acquireOpDst) {
  using Pipe = FPIssueStage_io::prev_fpNextStage_t;
  using Entry = FPIssueStage_io::scheduler_fpIssuedData_t;
  using Next = FPIssueStage_io::port_nextStage_t;
  using Ctrl = FPIssueStage_io::ctrl_isStage_t;

  const bool stall = Ctrl::stall(in.ctrl_isStage);
  const bool clear = Ctrl::clear(in.ctrl_isStage);
  const auto& issuedData = in.scheduler_replay ? in.scheduler_fpReplayData_0
                                               : in.scheduler_fpIssuedData_0;
  const bool valid = in.scheduler_replay ? in.scheduler_fpReplayEntry
                                         : !stall && Pipe::valid(pipeReg);
  const bool flush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
      in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
      in.recovery_flushAllInsns, Entry::activeListPtr(issuedData));
  const uint8_t opType = Entry::fpOpInfo_opType(issuedData);

  fpIssue = !clear && valid && !flush;
  acquire = fpIssue && (opType == FP_MOP_TYPE_DIV || opType == FP_MOP_TYPE_SQRT);
  acquireActiveListPtr = Entry::activeListPtr(issuedData);
  acquireOpDst = Entry::opDst(issuedData);

  nextStage = llmcpp::u128{};
  Next::set_valid(nextStage, !(clear || in.port_rst || flush) && valid);
  Next::set_fpQueueData(nextStage, issuedData);
  Next::set_replay(nextStage, in.scheduler_replay);
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   scheduler_fpDivSqrtIsIssued scheduler_fpIssuePtr
// FPIssueStage.sv:90,102 -- fpIssuePtr is the registered issue-queue pointer.
using Pipe = FPIssueStage_io::prev_fpNextStage_t;
out.scheduler_fpIssuePtr = Pipe::issueQueuePtr(q.pipeReg[0]);
// This SchedulerIF member has no driver in FPIssueStage; Verilator keeps it zero.
out.scheduler_fpDivSqrtIsIssued = 0;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 5 outputs:
    //   fpDivSqrtUnit_Acquire fpDivSqrtUnit_acquireActiveListPtr fpDivSqrtUnit_acquireOpDst_0 port_nextStage_0
    //   scheduler_fpIssue
    //   inputs that become readable at this phase (10):
    //     ctrl_isStage port_rst recovery_flushAllInsns recovery_flushRangeHeadPtr recovery_flushRangeTailPtr
    //     recovery_toRecoveryPhase scheduler_fpIssuedData_0 scheduler_fpReplayData_0 scheduler_fpReplayEntry
    //     scheduler_replay
issueLane(in, q.pipeReg[0], out.port_nextStage_0, out.scheduler_fpIssue,
          out.fpDivSqrtUnit_Acquire, out.fpDivSqrtUnit_acquireActiveListPtr,
          out.fpDivSqrtUnit_acquireOpDst_0);
t.nextPipeRegValid = nextPipeRegValid(in, q.pipeReg[0]);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// FPIssueStage.sv:32-41 -- synchronous reset, normal load, or selective flush on stall.
using Pipe = FPIssueStage_io::prev_fpNextStage_t;
using Ctrl = FPIssueStage_io::ctrl_isStage_t;
if (in.port_rst) {
  for (unsigned i = 0; i < rsd_cfg::FP_ISSUE_WIDTH; ++i)
    d.pipeReg.at(i) = 0;
} else if (!Ctrl::stall(in.ctrl_isStage)) {
  d.pipeReg.at(0) = in.prev_fpNextStage_0;
} else {
  Pipe::set_valid(d.pipeReg.at(0), t.nextPipeRegValid);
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
static_assert(std::is_same_v<FPIssueStage::In, FPIssueStage_In> && std::is_same_v<FPIssueStage::Out, FPIssueStage_Out> && FPIssueStage::kFrameV3, "FPIssueStage: the generated frame was changed");
