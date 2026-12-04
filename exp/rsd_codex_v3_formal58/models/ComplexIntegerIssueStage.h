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
      using PipeWord = rsd_cfg::uint_for_t<ComplexIntegerIssueStage_io::prev_complexNextStage_t::W>;
      llmcpp::DArr<PipeWord, rsd_cfg::COMPLEX_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall{};
      bool flush{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ComplexIntegerIssueStage.sv: state exposes the latched queue pointer, phase 0
    // selects and forwards an operation, and ph_next updates the issue latch.
    using Pipe = ComplexIntegerIssueStage_io::prev_complexNextStage_t;
    using Entry = ComplexIntegerIssueStage_io::scheduler_complexIssuedData_t;
    using Next = ComplexIntegerIssueStage_io::port_nextStage_t;
    using Control = ComplexIntegerIssueStage_io::ctrl_isStage_t;
    static constexpr unsigned COMPLEX_MOP_TYPE_DIV = 1;

    // ActiveListIndexTypes.sv:20 tests the half-open range of flushed pointers.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned ptr) {
      if (!in.recovery_toRecoveryPhase) return false;
      if (in.recovery_flushAllInsns) return true;
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      if (tail >= head) return ptr >= head && ptr < tail;
      return ptr >= head || ptr < tail;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   scheduler_complexIssuePtr scheduler_divIsIssued
    out.scheduler_complexIssuePtr = Pipe::issueQueuePtr(q.pipeReg[0]);
    // The RTL leaves this interface member undriven.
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
    // ComplexIntegerIssueStage.sv:68 selects the operation and drives issue.
    t.stall = Control::stall(in.ctrl_isStage);
    const bool clear = Control::clear(in.ctrl_isStage);
    const bool replay = in.scheduler_replay;
    const auto& issuedData = replay ? in.scheduler_complexReplayData_0
                                    : in.scheduler_complexIssuedData_0;
    const bool valid = replay ? in.scheduler_complexReplayEntry
                              : !t.stall && Pipe::valid(q.pipeReg[0]);
    const auto activeListPtr = Entry::activeListPtr(issuedData);
    t.flush = SelectiveFlushDetector(in, activeListPtr);

    out.scheduler_complexIssue = !clear && valid && !t.flush;
    out.mulDivUnit_divAcquire = out.scheduler_complexIssue &&
                                Entry::opType(issuedData) == COMPLEX_MOP_TYPE_DIV;
    out.mulDivUnit_acquireActiveListPtr = activeListPtr;
    out.mulDivUnit_acquireOpDst_0 = Entry::opDst(issuedData);

    out.port_nextStage_0 = {};
    Next::set_complexQueueData(out.port_nextStage_0, issuedData);
    Next::set_replay(out.port_nextStage_0, replay);
    Next::set_valid(out.port_nextStage_0, out.scheduler_complexIssue && !in.port_rst);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // ComplexIntegerIssueStage.sv:33 updates the scheduled entry.
    if (in.port_rst) {
      d.pipeReg.at(0) = 0;
    } else if (!t.stall) {
      d.pipeReg.at(0) = in.prev_complexNextStage_0;
    } else if (Pipe::valid(q.pipeReg[0])) {
      // Recovery checks the held scheduled entry even when a replay is selected.
      const bool flush = in.scheduler_replay
          ? SelectiveFlushDetector(in, Entry::activeListPtr(in.scheduler_complexIssuedData_0))
          : t.flush;
      if (flush) Pipe::set_valid(d.pipeReg.at(0), 0);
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
