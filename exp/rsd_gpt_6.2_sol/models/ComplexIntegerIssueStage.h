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
      using Pipe = ComplexIntegerIssueStage_io::prev_complexNextStage_t;
      using PipeBits = rsd_cfg::uint_for_t<Pipe::W>;
      llmcpp::DArr<PipeBits, rsd_cfg::COMPLEX_ISSUE_WIDTH> pipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall{};
      bool flushHeldIssue{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ComplexIntegerIssueStage.sv: state exposes the held queue index, ph_0
    // forwards issue or replay data, and ph_next updates the issue latch.
    using Pipe = Q::Pipe;
    using Control = ComplexIntegerIssueStage_io::ctrl_isStage_t;
    using Issued = ComplexIntegerIssueStage_io::scheduler_complexIssuedData_t;
    using Next = ComplexIntegerIssueStage_io::port_nextStage_t;
    static constexpr unsigned COMPLEX_MOP_TYPE_DIV = 1;

    // ComplexIntegerIssueStage.sv:32 Reset, advance, or invalidate a stalled entry.
    LLMCPP_HELPER void updatePipeReg(const In& in, const Q& q, const Tmp& t, D& d) {
      const auto& pipeReg = q.pipeReg[0];
      if (in.port_rst) {
        if (pipeReg) d.pipeReg.at(0) = 0;
      } else if (!t.stall) {
        if (pipeReg != in.prev_complexNextStage_0) d.pipeReg.at(0) = in.prev_complexNextStage_0;
      } else if (t.flushHeldIssue) {
        Pipe::set_valid(d.pipeReg.at(0), false);
      }
    }

    // ActiveListIndexTypes.sv:20 Test the half-open recovery range on the circular list.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned activeListPtr) {
      if (!in.recovery_toRecoveryPhase) return false;
      if (in.recovery_flushAllInsns) return true;
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      return head <= tail ? head <= activeListPtr && activeListPtr < tail
                          : (head <= activeListPtr && tail < activeListPtr) ||
                            (activeListPtr < head && activeListPtr < tail);
    }

    // ComplexIntegerIssueStage.sv:44 A stalled latch tracks the normal issue,
    // even when replay supplies a different operation to the next stage.
    LLMCPP_HELPER bool flushHeldIssue(const In_0& in, bool pipeValid, bool stall, bool flush) {
      if (!stall || !pipeValid || !in.recovery_toRecoveryPhase) return false;
      return in.scheduler_replay
        ? SelectiveFlushDetector(in, Issued::activeListPtr(in.scheduler_complexIssuedData_0))
        : flush;
    }

    // ComplexIntegerIssueStage.sv:72 Select the operation and drive issue and divider requests.
    LLMCPP_HELPER void issue(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
      t.stall = Control::stall(in.ctrl_isStage);
      const bool pipeValid = Pipe::valid(q.pipeReg[0]);
      const bool replay = in.scheduler_replay;
      const auto& issuedData = replay ? in.scheduler_complexReplayData_0 : in.scheduler_complexIssuedData_0;
      const bool valid = replay ? in.scheduler_complexReplayEntry : !t.stall && pipeValid;
      const auto activeListPtr = Issued::activeListPtr(issuedData);
      const bool flush = SelectiveFlushDetector(in, activeListPtr);
      t.flushHeldIssue = flushHeldIssue(in, pipeValid, t.stall, flush);

      const bool complexIssue = !Control::clear(in.ctrl_isStage) && valid && !flush;
      out.scheduler_complexIssue = complexIssue;
      out.mulDivUnit_divAcquire = complexIssue && Issued::opType(issuedData) == COMPLEX_MOP_TYPE_DIV;
      out.mulDivUnit_acquireActiveListPtr = activeListPtr;
      out.mulDivUnit_acquireOpDst_0 = Issued::opDst(issuedData);

      auto& nextStage = out.port_nextStage_0;
      nextStage = {};
      Next::set_complexQueueData(nextStage, issuedData);
      Next::set_replay(nextStage, replay);
      Next::set_valid(nextStage, complexIssue && !in.port_rst);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   scheduler_complexIssuePtr scheduler_divIsIssued
    out.scheduler_complexIssuePtr = Pipe::issueQueuePtr(q.pipeReg[0]);
    // This interface member is undriven by the RTL in this configuration.
    out.scheduler_divIsIssued = 0;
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
static_assert(std::is_same_v<ComplexIntegerIssueStage::In, ComplexIntegerIssueStage_In> && std::is_same_v<ComplexIntegerIssueStage::Out, ComplexIntegerIssueStage_Out> && ComplexIntegerIssueStage::kFrameV3, "ComplexIntegerIssueStage: the generated frame was changed");
