// ComplexIntegerIssueStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module ComplexIntegerIssueStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/ComplexIntegerIssueStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/ComplexIntegerIssueStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/ComplexIntegerIssueStage_io.h"
struct ComplexIntegerIssueStage {
  using In = ComplexIntegerIssueStage_In; using Out = ComplexIntegerIssueStage_Out; using Care = ComplexIntegerIssueStage_Care; using Out_S = ComplexIntegerIssueStage_Out_S;
  using In_0 = ComplexIntegerIssueStage_In_0; using Out_0 = ComplexIntegerIssueStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// ComplexIntegerIssueStage.sv:29-42 -- one packed IssueStageRegPath per issue lane.
llmcpp::DArr<uint8_t, rsd_cfg::COMPLEX_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// The issue lane is combinational; ph_next recomputes its distinct recovery flush.
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// ComplexIntegerIssueStage: ph_state exposes registered issue-queue state, ph_0 selects
// issue/replay data and builds the register-read record, and ph_next clocks pipeReg.
enum ComplexMicroOpSubType : uint8_t {
  COMPLEX_MOP_TYPE_MUL = 0, COMPLEX_MOP_TYPE_DIV = 1
};

// RenameLogic/ActiveListIndexTypes.sv:20-58 -- selective flush, including wrapping ranges.
LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                           uint8_t tailPtr, bool flushAllInsns,
                                           uint8_t opPtr) {
  if (!detectRange) return false;
  if (flushAllInsns) return true;
  if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
  return opPtr >= headPtr || opPtr < tailPtr;
}

// ComplexIntegerIssueStage.sv:72-124 -- select issued data and drive one issue lane.
LLMCPP_HELPER void issueLane(const In_0& in, uint8_t pipeReg, Out_0& out) {
  using Pipe = ComplexIntegerIssueStage_io::prev_complexNextStage_t;
  using Data = ComplexIntegerIssueStage_io::scheduler_complexIssuedData_t;
  using Next = ComplexIntegerIssueStage_io::port_nextStage_t;
  using Ctrl = ComplexIntegerIssueStage_io::ctrl_isStage_t;

  const llmcpp::u128 issuedData = in.scheduler_replay ?
      in.scheduler_complexReplayData_0 : in.scheduler_complexIssuedData_0;
  const bool stall = Ctrl::stall(in.ctrl_isStage);
  const bool clear = Ctrl::clear(in.ctrl_isStage);
  const bool valid = in.scheduler_replay ? in.scheduler_complexReplayEntry :
                                           !stall && Pipe::valid(pipeReg);
  const uint8_t activeListPtr = Data::activeListPtr(issuedData);
  const bool flush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
      in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
      in.recovery_flushAllInsns, activeListPtr);
  const bool issue = !clear && valid && !flush;

  out.scheduler_complexIssue = issue;
  out.mulDivUnit_divAcquire = issue && Data::opType(issuedData) == COMPLEX_MOP_TYPE_DIV;
  out.mulDivUnit_acquireActiveListPtr = activeListPtr;
  out.mulDivUnit_acquireOpDst_0 = Data::opDst(issuedData);

  out.port_nextStage_0 = llmcpp::u128{};
  Next::set_valid(out.port_nextStage_0,
                  (clear || in.port_rst || flush) ? false : valid);
  Next::set_complexQueueData(out.port_nextStage_0, issuedData);
  Next::set_replay(out.port_nextStage_0, in.scheduler_replay);
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   scheduler_complexIssuePtr scheduler_divIsIssued
// ComplexIntegerIssueStage.sv:90-102 -- the pointer is a direct view of pipeReg.
out.scheduler_complexIssuePtr =
    ComplexIntegerIssueStage_io::prev_complexNextStage_t::issueQueuePtr(q.pipeReg[0]);
// This SchedulerIF member has no driver in ComplexIntegerIssueStage.
out.scheduler_divIsIssued = false;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 5 outputs:
    //   mulDivUnit_acquireActiveListPtr mulDivUnit_acquireOpDst_0 mulDivUnit_divAcquire port_nextStage_0
    //   scheduler_complexIssue
    //   inputs that become readable at this phase (11):
    //     ctrl_isStage mulDivUnit_dummy port_rst recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase scheduler_complexIssuedData_0
    //     scheduler_complexReplayData_0 scheduler_complexReplayEntry scheduler_replay
// ComplexIntegerIssueStage.sv:72-124 -- this configuration has one complex issue lane.
issueLane(in, q.pipeReg[0], out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// ComplexIntegerIssueStage.sv:32-60 -- reset, load, or selectively clear a stalled entry.
using Pipe = ComplexIntegerIssueStage_io::prev_complexNextStage_t;
using Data = ComplexIntegerIssueStage_io::scheduler_complexIssuedData_t;
using Ctrl = ComplexIntegerIssueStage_io::ctrl_isStage_t;
if (in.port_rst) {
  for (unsigned i = 0; i < rsd_cfg::COMPLEX_ISSUE_WIDTH; ++i)
    d.pipeReg.at(i) = uint8_t{};
} else if (!Ctrl::stall(in.ctrl_isStage)) {
  d.pipeReg.at(0) = in.prev_complexNextStage_0;
} else if (in.recovery_toRecoveryPhase) {
  const bool flush = SelectiveFlushDetector(true,
      in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
      in.recovery_flushAllInsns, Data::activeListPtr(in.scheduler_complexIssuedData_0));
  Pipe::set_valid(d.pipeReg.at(0), Pipe::valid(q.pipeReg[0]) && !flush);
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
static_assert(std::is_same_v<ComplexIntegerIssueStage::In, ComplexIntegerIssueStage_In> && std::is_same_v<ComplexIntegerIssueStage::Out, ComplexIntegerIssueStage_Out> && ComplexIntegerIssueStage::kFrameV3, "ComplexIntegerIssueStage: the generated frame was changed");
