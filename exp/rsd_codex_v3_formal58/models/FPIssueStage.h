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
      llmcpp::DArr<rsd_cfg::uint_for_t<FPIssueStage_io::prev_fpNextStage_t::W>,
                   rsd_cfg::FP_ISSUE_WIDTH> pipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall;
      bool flush;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // FPIssueStage exposes the latched queue pointer in ph_state and selects
    // the outgoing issue packet in ph_0. ph_next updates the pipeline latch.
    using Pipe = FPIssueStage_io::prev_fpNextStage_t;
    using Control = FPIssueStage_io::ctrl_isStage_t;
    using Entry = FPIssueStage_io::scheduler_fpIssuedData_t;
    using NextStage = FPIssueStage_io::port_nextStage_t;
    static constexpr unsigned FP_MOP_TYPE_DIV = 2, FP_MOP_TYPE_SQRT = 3;

    // ActiveListIndexTypes.sv:20 Selective recovery over a circular range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned ptr) {
      const unsigned head = in.recovery_flushRangeHeadPtr;
      const unsigned tail = in.recovery_flushRangeTailPtr;
      return in.recovery_toRecoveryPhase &&
             (in.recovery_flushAllInsns ||
              (head <= tail ? head <= ptr && ptr < tail : head <= ptr || ptr < tail));
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   scheduler_fpDivSqrtIsIssued scheduler_fpIssuePtr
    out.scheduler_fpDivSqrtIsIssued = 0;  // Undriven in the configured RTL.
    out.scheduler_fpIssuePtr = Pipe::issueQueuePtr(q.pipeReg[0]);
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
    t.stall = Control::stall(in.ctrl_isStage);
    const bool replay = in.scheduler_replay;
    const auto& issuedData = replay ? in.scheduler_fpReplayData_0 : in.scheduler_fpIssuedData_0;
    const bool valid = replay ? in.scheduler_fpReplayEntry : !t.stall && Pipe::valid(q.pipeReg[0]);
    const auto activeListPtr = Entry::activeListPtr(issuedData);
    t.flush = SelectiveFlushDetector(in, activeListPtr);

    const bool issue = !Control::clear(in.ctrl_isStage) && valid && !t.flush;
    const auto opType = Entry::fpOpInfo_opType(issuedData);
    out.scheduler_fpIssue = issue;
    out.fpDivSqrtUnit_Acquire = issue && (opType == FP_MOP_TYPE_DIV || opType == FP_MOP_TYPE_SQRT);
    out.fpDivSqrtUnit_acquireActiveListPtr = activeListPtr;
    out.fpDivSqrtUnit_acquireOpDst_0 = Entry::opDst(issuedData);

    out.port_nextStage_0 = issuedData;
    NextStage::set_replay(out.port_nextStage_0, replay);
    NextStage::set_valid(out.port_nextStage_0, issue && !in.port_rst);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      d.pipeReg.at(0) = 0;
    } else if (!t.stall) {
      d.pipeReg.at(0) = in.prev_fpNextStage_0;
    } else if (Pipe::valid(q.pipeReg[0]) && in.recovery_toRecoveryPhase) {
      // Recovery checks the queued operation even when the output is replaying.
      const bool flush = in.scheduler_replay
          ? SelectiveFlushDetector(in, Entry::activeListPtr(in.scheduler_fpIssuedData_0))
          : t.flush;
      if (flush) Pipe::set_valid(d.pipeReg.at(0), false);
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
