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
    rsd_cfg::uint_for_t<rsd_cfg::INT_ISSUE_WIDTH> valid{};
    llmcpp::DArr<rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM_BIT_WIDTH>,
                 rsd_cfg::INT_ISSUE_WIDTH> issueQueuePtr;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    bool stall{};
    decltype(Q::valid) nextPipeRegValid{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // IntegerIssueStage.sv: ph_state exposes the latched pointers; ph_0 selects
    // issues and filters stalled entries; ph_next updates the pipeline registers.
    using Prev = IntegerIssueStage_io::prev_intNextStage_t;
    using Issued = IntegerIssueStage_io::scheduler_intIssuedData_t;
    using Next = IntegerIssueStage_io::port_nextStage_t;
    using Ctrl = IntegerIssueStage_io::ctrl_isStage_t;

    // IntegerIssueStage.sv:29 Capture the scheduler's selected slot and valid bit.
    LLMCPP_HELPER void latchPipeReg(D& d, unsigned lane, decltype(In::prev_intNextStage_0) pipeReg) {
      if (Prev::valid(pipeReg)) d.valid |= 1ull << lane;
      d.issueQueuePtr.at(lane) = Prev::issueQueuePtr(pipeReg);
    }

    // ActiveListIndexTypes.sv:20 Test the recovery range, excluding its tail.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned activeListPtr) {
      if (!in.recovery_toRecoveryPhase) return false;
      if (in.recovery_flushAllInsns) return true;
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      return head <= tail ? activeListPtr >= head && activeListPtr < tail
                          : activeListPtr >= head || activeListPtr < tail;
    }

    // IntegerIssueStage.sv:41 Recovery invalidates held entries using issued data, not replay data.
    LLMCPP_HELPER decltype(Q::valid) stalledValid(const In_0& in, const Q& q) {
      if (!in.recovery_toRecoveryPhase) return q.valid;
      if (in.recovery_flushAllInsns) return 0;
      auto valid = q.valid;
      for (uint64_t pending = valid; pending; pending &= pending - 1) {
        const auto lane = __builtin_ctzll(pending);
        const auto& issuedData = lane == 0 ? in.scheduler_intIssuedData_0 : in.scheduler_intIssuedData_1;
        if (SelectiveFlushDetector(in, Issued::activeListPtr(issuedData))) valid &= ~(1ull << lane);
      }
      return valid;
    }

    // IntegerIssueStage.sv:68 Replay bypasses stall, but both paths honor clear and recovery.
    LLMCPP_HELPER void issue(const In_0& in, bool scheduledValid, bool clear,
                            const decltype(In_0::scheduler_intIssuedData_0)& intIssuedData,
                            const decltype(In_0::scheduler_intReplayData_0)& intReplayData,
                            bool replayEntry, decltype(Out_0::scheduler_intIssue_0)& intIssue,
                            decltype(Out_0::port_nextStage_0)& nextStage) {
      const auto& issuedData = in.scheduler_replay ? intReplayData : intIssuedData;
      const bool valid = in.scheduler_replay ? replayEntry : scheduledValid;
      intIssue = valid && !clear && !SelectiveFlushDetector(in, Issued::activeListPtr(issuedData));
      const bool nextValid = intIssue && !in.port_rst;
      nextStage = {};
      Next::set_valid(nextStage, nextValid);
      // The register-read payload is don't-care while nextStage.valid is clear.
      if (nextValid) Next::set_intQueueData(nextStage, issuedData);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   scheduler_intIssuePtr_0 scheduler_intIssuePtr_1
    out.scheduler_intIssuePtr_0 = q.issueQueuePtr[0];
    out.scheduler_intIssuePtr_1 = q.issueQueuePtr[1];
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
    t.stall = Ctrl::stall(in.ctrl_isStage);
    const bool clear = Ctrl::clear(in.ctrl_isStage);
    if (t.stall && !in.port_rst) t.nextPipeRegValid = stalledValid(in, q);

    const auto scheduledValid = t.stall ? 0 : q.valid;
    issue(in, scheduledValid & (1ull << 0), clear, in.scheduler_intIssuedData_0,
          in.scheduler_intReplayData_0, in.scheduler_intReplayEntry_0,
          out.scheduler_intIssue_0, out.port_nextStage_0);
    issue(in, scheduledValid & (1ull << 1), clear, in.scheduler_intIssuedData_1,
          in.scheduler_intReplayData_1, in.scheduler_intReplayEntry_1,
          out.scheduler_intIssue_1, out.port_nextStage_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      d.valid = 0;
      for (unsigned lane = 0; lane < rsd_cfg::INT_ISSUE_WIDTH; ++lane) d.issueQueuePtr.at(lane) = 0;
    } else if (!t.stall) {
      d.valid = 0;
      latchPipeReg(d, 0, in.prev_intNextStage_0);
      latchPipeReg(d, 1, in.prev_intNextStage_1);
    } else {
      d.valid = t.nextPipeRegValid;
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
