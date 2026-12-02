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
    // Split pipeReg into its per-lane pointers and a valid mask.
    rsd_cfg::uint_for_t<rsd_cfg::MEM_ISSUE_WIDTH> valid{};
    llmcpp::DArr<rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM_BIT_WIDTH>,
                 rsd_cfg::MEM_ISSUE_WIDTH> issueQueuePtr;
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
    // MemoryIssueStage.sv: state exposes the latched pointers, ph_0 selects and
    // filters issues, and ph_next latches the schedule or retains stalled entries.
    using Prev = MemoryIssueStage_io::prev_memNextStage_t;
    using Issued = MemoryIssueStage_io::scheduler_memIssuedData_t;
    using Next = MemoryIssueStage_io::port_nextStage_t;
    using Ctrl = MemoryIssueStage_io::ctrl_isStage_t;

    // MemoryIssueStage.sv:30 Latch the scheduling result on an unstalled edge.
    LLMCPP_HELPER void latchPipeReg(D& d, unsigned lane, decltype(In::prev_memNextStage_0) pipeReg) {
      if (Prev::valid(pipeReg)) d.valid |= 1ull << lane;
      d.issueQueuePtr.at(lane) = Prev::issueQueuePtr(pipeReg);
    }

    // ActiveListIndexTypes.sv:20 Test the half-open (possibly wrapped) flush range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned activeListPtr) {
      if (!in.recovery_toRecoveryPhase) return false;
      if (in.recovery_flushAllInsns) return true;
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      return head <= tail ? head <= activeListPtr && activeListPtr < tail
                          : head <= activeListPtr || activeListPtr < tail;
    }

    // MemoryIssueStage.sv:42 Recovery kills stalled entries using scheduled, not replayed, data.
    LLMCPP_HELPER decltype(Q::valid) stalledValid(const In_0& in, const Q& q) {
      auto valid = q.valid;
      if (!in.recovery_toRecoveryPhase) return valid;
      if (in.recovery_flushAllInsns) return 0;
      for (uint64_t pending = valid; pending; pending &= pending - 1) {
        const auto lane = __builtin_ctzll(pending);
        const auto& issuedData = lane == 0 ? in.scheduler_memIssuedData_0 : in.scheduler_memIssuedData_1;
        if (SelectiveFlushDetector(in, Issued::activeListPtr(issuedData))) valid &= ~(1ull << lane);
      }
      return valid;
    }

    // MemoryIssueStage.sv:73 Select an issue, notify the scheduler, and forward to register read.
    LLMCPP_HELPER void issue(const In_0& in, const Q& q, bool stalled, bool clear, unsigned lane,
                            const decltype(In_0::scheduler_memIssuedData_0)& memIssuedData,
                            const decltype(In_0::scheduler_memReplayData_0)& memReplayData,
                            bool memReplayEntry, decltype(Out_0::scheduler_memIssue_0)& memIssue,
                            decltype(Out_0::port_nextStage_0)& nextStage) {
      const bool replay = in.scheduler_replay;
      const bool valid = replay ? memReplayEntry : !stalled && ((q.valid >> lane) & 1);
      const auto& issuedData = replay ? memReplayData : memIssuedData;
      memIssue = !clear && valid && !SelectiveFlushDetector(in, Issued::activeListPtr(issuedData));
      const bool nextValid = memIssue && !in.port_rst;
      nextStage = {};
      Next::set_valid(nextStage, nextValid);
      // The entire register-read payload is don't-care while nextStage.valid is clear.
      if (nextValid) {
        Next::set_replay(nextStage, replay);
        Next::set_issueQueuePtr(nextStage, q.issueQueuePtr[lane]);
        Next::set_memQueueData(nextStage, issuedData);
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   scheduler_memIssuePtr_0 scheduler_memIssuePtr_1
    out.scheduler_memIssuePtr_0 = q.issueQueuePtr[0];
    out.scheduler_memIssuePtr_1 = q.issueQueuePtr[1];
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
    t.stall = Ctrl::stall(in.ctrl_isStage);
    const bool clear = Ctrl::clear(in.ctrl_isStage);
    if (t.stall && !in.port_rst) t.nextPipeRegValid = stalledValid(in, q);

    issue(in, q, t.stall, clear, 0, in.scheduler_memIssuedData_0, in.scheduler_memReplayData_0,
          in.scheduler_memReplayEntry_0, out.scheduler_memIssue_0, out.port_nextStage_0);
    issue(in, q, t.stall, clear, 1, in.scheduler_memIssuedData_1, in.scheduler_memReplayData_1,
          in.scheduler_memReplayEntry_1, out.scheduler_memIssue_1, out.port_nextStage_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      d.valid = 0;
      for (unsigned lane = 0; lane < rsd_cfg::MEM_ISSUE_WIDTH; ++lane) d.issueQueuePtr.at(lane) = 0;
    } else if (!t.stall) {
      d.valid = 0;
      latchPipeReg(d, 0, in.prev_memNextStage_0);
      latchPipeReg(d, 1, in.prev_memNextStage_1);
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
static_assert(std::is_same_v<MemoryIssueStage::In, MemoryIssueStage_In> && std::is_same_v<MemoryIssueStage::Out, MemoryIssueStage_Out> && MemoryIssueStage::kFrameV3, "MemoryIssueStage: the generated frame was changed");
