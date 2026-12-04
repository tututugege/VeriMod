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
      llmcpp::DArr<uint8_t, rsd_cfg::INT_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // IntegerIssueStage exposes registered queue pointers in ph_state, selects
    // issued or replayed operations in ph_0, and updates pipeReg in ph_next.
    using PipeReg = IntegerIssueStage_io::prev_intNextStage_t;
    using Ctrl = IntegerIssueStage_io::ctrl_isStage_t;
    using IssuedData = IntegerIssueStage_io::scheduler_intIssuedData_t;
    using NextStage = IntegerIssueStage_io::port_nextStage_t;

    // ActiveListIndexTypes.sv:20 Test the half-open circular recovery range.
    LLMCPP_HELPER bool SelectiveFlushDetector(
        const In_0& in, rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH> opPtr) {
      if (!in.recovery_toRecoveryPhase)
        return false;
      if (in.recovery_flushAllInsns)
        return true;
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      return head <= tail ? opPtr >= head && opPtr < tail
                          : opPtr >= head || opPtr < tail;
    }

    // IntegerIssueStage.sv:32 Invalidate held entries using the issued data.
    template <class IssuedT>
    LLMCPP_HELPER void updatePipeReg(const In& in, unsigned lane, uint8_t prev,
                                    const IssuedT& issuedData,
                                    const Q& q, D& d) {
      if (in.port_rst)
        d.pipeReg.set(lane, 0);
      else if (!Ctrl::stall(in.ctrl_isStage))
        d.pipeReg.set(lane, prev);
      else if (PipeReg::valid(q.pipeReg[lane]) &&
               SelectiveFlushDetector(in, IssuedData::activeListPtr(issuedData))) {
        auto held = q.pipeReg[lane];
        PipeReg::set_valid(held, false);
        d.pipeReg.set(lane, held);
      }
    }

    // IntegerIssueStage.sv:61 Select the lane payload and gate both valid outputs.
    template <class IssuedT, class NextT, class IssueOutT>
    LLMCPP_HELPER void issue(const In_0& in, const Q& q, unsigned lane,
                            const IssuedT& intIssuedData,
                            const IssuedT& intReplayData,
                            bool intReplayEntry, NextT& nextStage,
                            IssueOutT& intIssue) {
      const auto& issuedData = in.scheduler_replay ? intReplayData : intIssuedData;
      const bool valid = in.scheduler_replay
          ? intReplayEntry
          : !Ctrl::stall(in.ctrl_isStage) && PipeReg::valid(q.pipeReg[lane]);
      const bool flush = SelectiveFlushDetector(in, IssuedData::activeListPtr(issuedData));
      intIssue = !Ctrl::clear(in.ctrl_isStage) && valid && !flush;
      nextStage = {};
      NextStage::set_intQueueData(nextStage, issuedData);
      NextStage::set_valid(nextStage, intIssue && !in.port_rst);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   scheduler_intIssuePtr_0 scheduler_intIssuePtr_1
    out.scheduler_intIssuePtr_0 = PipeReg::issueQueuePtr(q.pipeReg[0]);
    out.scheduler_intIssuePtr_1 = PipeReg::issueQueuePtr(q.pipeReg[1]);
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
    issue(in, q, 0, in.scheduler_intIssuedData_0, in.scheduler_intReplayData_0,
          in.scheduler_intReplayEntry_0, out.port_nextStage_0, out.scheduler_intIssue_0);
    issue(in, q, 1, in.scheduler_intIssuedData_1, in.scheduler_intReplayData_1,
          in.scheduler_intReplayEntry_1, out.port_nextStage_1, out.scheduler_intIssue_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    updatePipeReg(in, 0, in.prev_intNextStage_0, in.scheduler_intIssuedData_0, q, d);
    updatePipeReg(in, 1, in.prev_intNextStage_1, in.scheduler_intIssuedData_1, q, d);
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
