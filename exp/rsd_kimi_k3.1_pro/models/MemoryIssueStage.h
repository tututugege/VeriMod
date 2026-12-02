// MemoryIssueStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module MemoryIssueStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/MemoryIssueStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/MemoryIssueStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/MemoryIssueStage_io.h"
struct MemoryIssueStage {
  using In = MemoryIssueStage_In; using Out = MemoryIssueStage_Out; using Care = MemoryIssueStage_Care; using Out_S = MemoryIssueStage_Out_S;
  using In_0 = MemoryIssueStage_In_0; using Out_0 = MemoryIssueStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// MemoryIssueStage.sv:23-38 -- one packed IssueStageRegPath per memory issue lane.
llmcpp::DArr<uint8_t, rsd_cfg::MEM_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// Valid bits of nextPipeReg, computed with the phase-0 scheduler inputs.
uint8_t nextPipeRegValid[rsd_cfg::MEM_ISSUE_WIDTH]{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// Model of MemoryIssueStage. ph_state exposes the registered issue-queue pointers;
// ph_0 selects issue/replay data and builds nextStage; ph_next clocks pipeReg.

// RenameLogic/ActiveListIndexTypes.sv:20-58 SelectiveFlushDetector, including wrapping ranges.
LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                           uint8_t tailPtr, bool flushAllInsns,
                                           uint8_t opPtr) {
  if (!detectRange) return false;
  if (flushAllInsns) return true;
  if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
  return opPtr >= headPtr || opPtr < tailPtr;
}

// MemoryIssueStage.sv:40-59 and 74-114 -- nextPipeReg.valid and one issue lane.
LLMCPP_HELPER void issueLane(const In_0& in, uint8_t pipeReg,
    const llmcpp::BV<132>& memIssuedData,
    const llmcpp::BV<132>& memReplayData, uint8_t memReplayEntry,
    llmcpp::BV<138>& nextStage, uint8_t& memIssue,
    uint8_t& nextPipeRegValid) {
  using Pipe = MemoryIssueStage_io::prev_memNextStage_t;
  using Entry = MemoryIssueStage_io::scheduler_memIssuedData_t;
  using Next = MemoryIssueStage_io::port_nextStage_t;
  using Ctrl = MemoryIssueStage_io::ctrl_isStage_t;

  const bool stall = Ctrl::stall(in.ctrl_isStage);
  const bool clear = Ctrl::clear(in.ctrl_isStage);
  const auto& issuedData = in.scheduler_replay ? memReplayData : memIssuedData;
  const bool valid = in.scheduler_replay ? memReplayEntry
                                         : !stall && Pipe::valid(pipeReg);
  const bool flush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
      in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
      in.recovery_flushAllInsns, Entry::activeListPtr(issuedData));

  memIssue = !clear && valid && !flush;

  nextStage = llmcpp::BV<138>{};
  Next::set_valid(nextStage, !(clear || in.port_rst || flush) && valid);
  Next::set_memQueueData(nextStage, issuedData);
  Next::set_issueQueuePtr(nextStage, Pipe::issueQueuePtr(pipeReg));
  Next::set_replay(nextStage, in.scheduler_replay);

  // The stalled pipeline register uses memIssuedData even during replay.
  nextPipeRegValid = Pipe::valid(pipeReg) &&
      !SelectiveFlushDetector(in.recovery_toRecoveryPhase,
          in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
          in.recovery_flushAllInsns, Entry::activeListPtr(memIssuedData));
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   scheduler_memIssuePtr_0 scheduler_memIssuePtr_1
// MemoryIssueStage.sv:100 -- scheduler.memIssuePtr is the registered queue pointer.
using Pipe = MemoryIssueStage_io::prev_memNextStage_t;
out.scheduler_memIssuePtr_0 = Pipe::issueQueuePtr(q.pipeReg[0]);
out.scheduler_memIssuePtr_1 = Pipe::issueQueuePtr(q.pipeReg[1]);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   port_nextStage_0 port_nextStage_1 scheduler_memIssue_0 scheduler_memIssue_1
    //   inputs that become readable at this phase (14):
    //     ctrl_isStage mulDivUnit_dummy port_rst recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase scheduler_memIssuedData_0 scheduler_memIssuedData_1
    //     scheduler_memReplayData_0 scheduler_memReplayData_1 scheduler_memReplayEntry_0 scheduler_memReplayEntry_1
    //     scheduler_replay
issueLane(in, q.pipeReg[0], in.scheduler_memIssuedData_0,
          in.scheduler_memReplayData_0, in.scheduler_memReplayEntry_0,
          out.port_nextStage_0, out.scheduler_memIssue_0, t.nextPipeRegValid[0]);
issueLane(in, q.pipeReg[1], in.scheduler_memIssuedData_1,
          in.scheduler_memReplayData_1, in.scheduler_memReplayEntry_1,
          out.port_nextStage_1, out.scheduler_memIssue_1, t.nextPipeRegValid[1]);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// MemoryIssueStage.sv:25-38 -- synchronous reset, normal load, or selective flush on stall.
using Pipe = MemoryIssueStage_io::prev_memNextStage_t;
using Ctrl = MemoryIssueStage_io::ctrl_isStage_t;
if (in.port_rst) {
  for (unsigned i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i)
    d.pipeReg.at(i) = 0;
} else if (!Ctrl::stall(in.ctrl_isStage)) {
  d.pipeReg.at(0) = in.prev_memNextStage_0;
  d.pipeReg.at(1) = in.prev_memNextStage_1;
} else {
  for (unsigned i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i)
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
static_assert(std::is_same_v<MemoryIssueStage::In, MemoryIssueStage_In> && std::is_same_v<MemoryIssueStage::Out, MemoryIssueStage_Out> && MemoryIssueStage::kFrameV3, "MemoryIssueStage: the generated frame was changed");
