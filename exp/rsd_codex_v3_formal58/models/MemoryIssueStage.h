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
      using Pipe = MemoryIssueStage_io::prev_memNextStage_t;
      llmcpp::DArr<rsd_cfg::uint_for_t<Pipe::W>, rsd_cfg::MEM_ISSUE_WIDTH> pipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall;
      bool flushIssued[rsd_cfg::MEM_ISSUE_WIDTH];
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // MemoryIssueStage.sv exposes stored queue pointers in ph_state, selects
    // issued or replayed entries in ph_0, and updates the pipeline in ph_next.
    using Pipe = Q::Pipe;
    using Entry = MemoryIssueStage_io::scheduler_memIssuedData_t;
    using Next = MemoryIssueStage_io::port_nextStage_t;
    using Ctrl = MemoryIssueStage_io::ctrl_isStage_t;

    // ActiveListIndexTypes.sv:20 Test the half-open recovery range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned ptr) {
      const unsigned head = in.recovery_flushRangeHeadPtr;
      const unsigned tail = in.recovery_flushRangeTailPtr;
      const bool inRange = head <= tail ? ptr >= head && ptr < tail : ptr >= head || ptr < tail;
      return in.recovery_toRecoveryPhase && (in.recovery_flushAllInsns || inRange);
    }

    // MemoryIssueStage.sv:76 Select the entry and drive both issue outputs.
    LLMCPP_HELPER void IssueLane(const In_0& in, bool stall, auto pipeReg,
                                const auto& issued, const auto& replay, bool replayEntry,
                                bool& flushIssued, auto& memIssue, auto& nextStage) {
      const auto& issuedData = in.scheduler_replay ? replay : issued;
      const bool valid = in.scheduler_replay ? replayEntry : !stall && Pipe::valid(pipeReg);
      const bool flush = SelectiveFlushDetector(in, Entry::activeListPtr(issuedData));
      // A stalled pipeline retains the scheduled entry even during replay.
      flushIssued = in.scheduler_replay && stall
                    ? SelectiveFlushDetector(in, Entry::activeListPtr(issued)) : flush;
      memIssue = !Ctrl::clear(in.ctrl_isStage) && valid && !flush;
      nextStage = {};
      Next::set_valid(nextStage, memIssue && !in.port_rst);
      Next::set_memQueueData(nextStage, issuedData);
      Next::set_replay(nextStage, in.scheduler_replay);
      Next::set_issueQueuePtr(nextStage, Pipe::issueQueuePtr(pipeReg));
    }

    // MemoryIssueStage.sv:31 Reset or load the lane, or clear its valid bit on a stalled flush.
    template <unsigned Lane>
    LLMCPP_HELPER void UpdateLane(bool reset, bool stall, bool flushIssued,
                                  auto prev, const Q& q, D& d) {
      if (reset) {
        d.pipeReg.at(Lane) = 0;
      } else if (!stall) {
        d.pipeReg.at(Lane) = prev;
      } else if (flushIssued && Pipe::valid(q.pipeReg[Lane])) {
        Pipe::set_valid(d.pipeReg.at(Lane), false);
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   scheduler_memIssuePtr_0 scheduler_memIssuePtr_1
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
    t.stall = Ctrl::stall(in.ctrl_isStage);
    IssueLane(in, t.stall, q.pipeReg[0], in.scheduler_memIssuedData_0,
              in.scheduler_memReplayData_0, in.scheduler_memReplayEntry_0,
              t.flushIssued[0], out.scheduler_memIssue_0, out.port_nextStage_0);
    IssueLane(in, t.stall, q.pipeReg[1], in.scheduler_memIssuedData_1,
              in.scheduler_memReplayData_1, in.scheduler_memReplayEntry_1,
              t.flushIssued[1], out.scheduler_memIssue_1, out.port_nextStage_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    UpdateLane<0>(in.port_rst, t.stall, t.flushIssued[0], in.prev_memNextStage_0, q, d);
    UpdateLane<1>(in.port_rst, t.stall, t.flushIssued[1], in.prev_memNextStage_1, q, d);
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
