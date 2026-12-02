// IntegerIssueStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module IntegerIssueStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/IntegerIssueStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/IntegerIssueStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/IntegerIssueStage_io.h"
struct IntegerIssueStage {
  using In = IntegerIssueStage_In; using Out = IntegerIssueStage_Out; using Care = IntegerIssueStage_Care; using Out_S = IntegerIssueStage_Out_S;
  using In_0 = IntegerIssueStage_In_0; using Out_0 = IntegerIssueStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// IntegerIssueStage.sv:26-39 -- one packed IssueStageRegPath per integer issue lane.
llmcpp::DArr<uint8_t, rsd_cfg::INT_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// IntegerIssueStage.sv:41-58 -- valid bits retained or selectively flushed on a stall.
uint8_t nextPipeRegValid[rsd_cfg::INT_ISSUE_WIDTH]{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// Model of IntegerIssueStage. ph_state exposes the registered issue-queue pointers;
// ph_0 selects issue/replay data and builds nextStage; ph_next clocks pipeReg.

// RenameLogic/ActiveListIndexTypes.sv:20-58 -- selective flush, including wrapping ranges.
LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                           uint8_t tailPtr, bool flushAllInsns,
                                           uint8_t opPtr) {
  if (!detectRange) return false;
  if (flushAllInsns) return true;
  if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
  return opPtr >= headPtr || opPtr < tailPtr;
}

// IntegerIssueStage.sv:41-58 and 68-111 -- one issue lane and its stalled valid bit.
LLMCPP_HELPER void issueLane(const In_0& in, uint8_t pipeReg,
    const llmcpp::BV<152>& intIssuedData,
    const llmcpp::BV<152>& intReplayData, uint8_t intReplayEntry,
    llmcpp::BV<153>& nextStage, uint8_t& intIssue,
    uint8_t& nextPipeRegValid) {
  using Pipe = IntegerIssueStage_io::prev_intNextStage_t;
  using Entry = IntegerIssueStage_io::scheduler_intIssuedData_t;
  using Next = IntegerIssueStage_io::port_nextStage_t;
  using Ctrl = IntegerIssueStage_io::ctrl_isStage_t;

  const bool stall = Ctrl::stall(in.ctrl_isStage);
  const bool clear = Ctrl::clear(in.ctrl_isStage);
  const auto& issuedData = in.scheduler_replay ? intReplayData : intIssuedData;
  const bool valid = in.scheduler_replay ? intReplayEntry
                                         : !stall && Pipe::valid(pipeReg);
  const bool flush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
      in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
      in.recovery_flushAllInsns, Entry::activeListPtr(issuedData));

  intIssue = !clear && valid && !flush;

  nextStage = llmcpp::BV<153>{};
  Next::set_valid(nextStage, !(clear || in.port_rst || flush) && valid);
  Next::set_intQueueData(nextStage, issuedData);

  // The stalled pipeline register uses intIssuedData even during replay.
  nextPipeRegValid = Pipe::valid(pipeReg) &&
      !SelectiveFlushDetector(in.recovery_toRecoveryPhase,
          in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
          in.recovery_flushAllInsns, Entry::activeListPtr(intIssuedData));
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   scheduler_intIssuePtr_0 scheduler_intIssuePtr_1
// IntegerIssueStage.sv:86,98 -- scheduler.intIssuePtr is the registered queue pointer.
using Pipe = IntegerIssueStage_io::prev_intNextStage_t;
out.scheduler_intIssuePtr_0 = Pipe::issueQueuePtr(q.pipeReg[0]);
out.scheduler_intIssuePtr_1 = Pipe::issueQueuePtr(q.pipeReg[1]);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   port_nextStage_0 port_nextStage_1 scheduler_intIssue_0 scheduler_intIssue_1
    //   inputs that become readable at this phase (14):
    //     ctrl_isStage ctrl_isStageStallUpper port_rst recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase scheduler_intIssuedData_0 scheduler_intIssuedData_1
    //     scheduler_intReplayData_0 scheduler_intReplayData_1 scheduler_intReplayEntry_0 scheduler_intReplayEntry_1
    //     scheduler_replay
issueLane(in, q.pipeReg[0], in.scheduler_intIssuedData_0,
          in.scheduler_intReplayData_0, in.scheduler_intReplayEntry_0,
          out.port_nextStage_0, out.scheduler_intIssue_0, t.nextPipeRegValid[0]);
issueLane(in, q.pipeReg[1], in.scheduler_intIssuedData_1,
          in.scheduler_intReplayData_1, in.scheduler_intReplayEntry_1,
          out.port_nextStage_1, out.scheduler_intIssue_1, t.nextPipeRegValid[1]);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// IntegerIssueStage.sv:29-58 -- synchronous reset, normal load, or selective flush on stall.
using Pipe = IntegerIssueStage_io::prev_intNextStage_t;
using Ctrl = IntegerIssueStage_io::ctrl_isStage_t;
if (in.port_rst) {
  for (unsigned i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; ++i)
    d.pipeReg.at(i) = 0;
} else if (!Ctrl::stall(in.ctrl_isStage)) {
  d.pipeReg.at(0) = in.prev_intNextStage_0;
  d.pipeReg.at(1) = in.prev_intNextStage_1;
} else if (in.recovery_toRecoveryPhase) {
  for (unsigned i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; ++i)
    Pipe::set_valid(d.pipeReg.at(i), t.nextPipeRegValid[i]);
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
static_assert(std::is_same_v<IntegerIssueStage::In, IntegerIssueStage_In> && std::is_same_v<IntegerIssueStage::Out, IntegerIssueStage_Out> && IntegerIssueStage::kFrameV3, "IntegerIssueStage: the generated frame was changed");
