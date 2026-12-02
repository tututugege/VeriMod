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
      using Pipe = FPIssueStage_io::prev_fpNextStage_t;
      llmcpp::DArr<rsd_cfg::uint_for_t<Pipe::W>, rsd_cfg::FP_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall{};
      bool flushIssued{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // FPIssueStage.sv: state exposes the registered queue pointer; phase 0
    // selects issue or replay and drives register-read and divider reservation.
    // ph_next loads the scheduled entry or selectively invalidates a held entry.
    using Pipe = Q::Pipe;
    using Issued = FPIssueStage_io::scheduler_fpIssuedData_t;
    using Next = FPIssueStage_io::port_nextStage_t;
    using Control = FPIssueStage_io::ctrl_isStage_t;
    static_assert(rsd_cfg::FP_ISSUE_WIDTH == 1, "The generated ports expose one FP issue lane");
    enum : uint8_t { FP_MOP_TYPE_DIV = 2, FP_MOP_TYPE_SQRT = 3 };

    // ActiveListIndexTypes.sv:20: recovery covers [head, tail) in the circular active list.
    template <class Inputs>
    LLMCPP_HELPER bool SelectiveFlushDetector(const Inputs& in, unsigned opPtr) {
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      return in.recovery_toRecoveryPhase && (in.recovery_flushAllInsns ||
          (head <= tail ? head <= opPtr && opPtr < tail : head <= opPtr || opPtr < tail));
    }

    // FPIssueStage.sv:32: reset, load, or hold the scheduled entry.
    LLMCPP_HELPER void updatePipeReg(const In& in, const Q& q, const Tmp& t, D& d) {
      const auto pipeReg = q.pipeReg[0];
      if (in.port_rst) {
        if (pipeReg) d.pipeReg.at(0) = 0;
      } else if (!t.stall) {
        if (pipeReg != in.prev_fpNextStage_0) d.pipeReg.at(0) = in.prev_fpNextStage_0;
      } else if (Pipe::valid(pipeReg)) {
        // A replay can issue while stalled, but recovery of the held register
        // always tests the scheduled entry, not the replay entry.
        const bool flush = in.scheduler_replay
            ? SelectiveFlushDetector(in, Issued::activeListPtr(in.scheduler_fpIssuedData_0))
            : t.flushIssued;
        if (flush) Pipe::set_valid(d.pipeReg.at(0), false);
      }
    }

    // FPIssueStage.sv:72: issue or replay, reserve divider, and forward the payload.
    LLMCPP_HELPER void issue(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
      t.stall = Control::stall(in.ctrl_isStage);
      const bool replay = in.scheduler_replay;
      const auto& issuedData = replay ? in.scheduler_fpReplayData_0 : in.scheduler_fpIssuedData_0;
      const bool valid = replay ? (in.scheduler_fpReplayEntry != 0) : !t.stall && Pipe::valid(q.pipeReg[0]);
      const auto activeListPtr = Issued::activeListPtr(issuedData);
      const bool flush = SelectiveFlushDetector(in, activeListPtr);
      t.flushIssued = !replay && flush;
      const bool fpIssue = !Control::clear(in.ctrl_isStage) && valid && !flush;
      out.scheduler_fpIssue = fpIssue;
      const auto opType = Issued::fpOpInfo_opType(issuedData);
      out.fpDivSqrtUnit_Acquire = fpIssue && (opType == FP_MOP_TYPE_DIV || opType == FP_MOP_TYPE_SQRT);
      out.fpDivSqrtUnit_acquireActiveListPtr = activeListPtr;
      out.fpDivSqrtUnit_acquireOpDst_0 = Issued::opDst(issuedData);

      auto& nextStage = out.port_nextStage_0;
      nextStage = {};
      Next::set_fpQueueData(nextStage, issuedData);
      Next::set_replay(nextStage, replay);
      Next::set_valid(nextStage, fpIssue && !in.port_rst);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   scheduler_fpDivSqrtIsIssued scheduler_fpIssuePtr
    // The RTL does not drive fpDivSqrtIsIssued; it is zero in the elaborated model.
    out.scheduler_fpDivSqrtIsIssued = 0;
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
    issue(in, q, t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    updatePipeReg(in, q, t, d);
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
