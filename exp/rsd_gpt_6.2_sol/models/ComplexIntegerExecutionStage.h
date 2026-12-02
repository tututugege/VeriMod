// ComplexIntegerExecutionStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module ComplexIntegerExecutionStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/ComplexIntegerExecutionStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/ComplexIntegerExecutionStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/ComplexIntegerExecutionStage_io.h"
struct ComplexIntegerExecutionStage {
  using In = ComplexIntegerExecutionStage_In; using Out = ComplexIntegerExecutionStage_Out; using Care = ComplexIntegerExecutionStage_Care; using Out_S = ComplexIntegerExecutionStage_Out_S;
  using In_0 = ComplexIntegerExecutionStage_In_0; using Out_0 = ComplexIntegerExecutionStage_Out_0;
  using In_1 = ComplexIntegerExecutionStage_In_1; using Out_1 = ComplexIntegerExecutionStage_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
    static constexpr int localDepth = rsd_cfg::COMPLEX_EXEC_STAGE_DEPTH - 1;
    using LocalFlags = rsd_cfg::uint_for_t<localDepth>;
    llmcpp::BV<rsd::pk::ComplexIntegerExecutionStageRegPath::W> pipeReg{};
    llmcpp::DArr<decltype(Out_S::scheduler_complexRecordData_0), localDepth> localPipeReg;
    LocalFlags valid{};
    LocalFlags regValid{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    bool stall{};
    bool clear{};
    bool regValid{};
    bool flushInput{};
    Q::LocalFlags survivingLocal{};
    decltype(Out_0::bypass_complexDstRegDataOut_0) dataOut{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
  // ComplexIntegerExecutionStage: state exposes decode and replay metadata;
  // ph_0 selects operands and the bypass result; ph_1 applies recovery gating.
  using RR = ComplexIntegerExecutionStage_io::prev_nextStage_t;
  using RW = ComplexIntegerExecutionStage_io::port_nextStage_t;
  using IQ = ComplexIntegerExecutionStage_io::scheduler_complexRecordData_t;
  using PReg = ComplexIntegerExecutionStage_io::bypass_complexDstRegDataOut_t;
  using Control = ComplexIntegerExecutionStage_io::ctrl_backEnd_t;
  static_assert(rsd_cfg::COMPLEX_ISSUE_WIDTH == 1);
  static constexpr unsigned COMPLEX_MOP_TYPE_DIV = 1;
  static constexpr auto lastLocal = 1ull << (Q::localDepth - 1);
  static constexpr auto localMask = (lastLocal - 1) | lastLocal;

  // ComplexIntegerExecutionStage.sv:135: MulDivUnit decode and reserved DIV launch.
  LLMCPP_HELPER void decodeMulDiv(const Q& q, Out_S& out) {
    out.mulDivUnit_divCode = RR::complexQueueData_complexOpInfo_divSubInfo_divCode(q.pipeReg);
    out.mulDivUnit_mulCode = RR::complexQueueData_complexOpInfo_mulSubInfo_mulCode(q.pipeReg);
    out.mulDivUnit_mulGetUpper = RR::complexQueueData_complexOpInfo_mulSubInfo_mulGetUpper(q.pipeReg);
  }

  LLMCPP_HELPER bool divReq(const In_1& in, const Q& q, const Tmp& t) {
    return in.mulDivUnit_divReserved && !in.port_rst && !t.stall && !t.clear &&
           !t.flushInput && RR::valid(q.pipeReg) && t.regValid &&
           RR::complexQueueData_opType(q.pipeReg) == COMPLEX_MOP_TYPE_DIV;
  }

  // ComplexIntegerExecutionStage.sv:185: selective recovery for each pipeline stage.
  LLMCPP_HELPER bool SelectiveFlushDetector(const In_1& in, unsigned ptr) {
    const auto head = in.recovery_flushRangeHeadPtr;
    const auto tail = in.recovery_flushRangeTailPtr;
    return tail >= head ? ptr >= head && ptr < tail : ptr >= head || ptr < tail;
  }

  LLMCPP_HELPER void detectFlush(const In_1& in, const Q& q, Tmp& t) {
    t.survivingLocal = q.valid;
    if (!in.recovery_toRecoveryPhase) return;
    if (in.recovery_flushAllInsns) {
      t.flushInput = true;
      t.survivingLocal = 0;
      return;
    }
    t.flushInput = RR::valid(q.pipeReg) &&
                   SelectiveFlushDetector(in, RR::complexQueueData_activeListPtr(q.pipeReg));
    for (uint64_t pending = q.valid; pending; pending &= pending - 1) {
      const int stage = __builtin_ctzll(pending);
      if (SelectiveFlushDetector(in, IQ::activeListPtr(q.localPipeReg[stage]))) {
        t.survivingLocal &= ~(1ull << stage);
      }
    }
  }

  // ComplexIntegerExecutionStage.sv:205: resolve bypass operands and detect replay.
  LLMCPP_HELPER void selectOperands(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    const auto fuOpA = RR::bCtrl_rA_valid(q.pipeReg) ? in.bypass_complexSrcRegDataOutA_0
                                                    : RR::operandA(q.pipeReg);
    const auto fuOpB = RR::bCtrl_rB_valid(q.pipeReg) ? in.bypass_complexSrcRegDataOutB_0
                                                    : RR::operandB(q.pipeReg);
    out.mulDivUnit_dataInA = PReg::data(fuOpA);
    out.mulDivUnit_dataInB = PReg::data(fuOpB);
    t.regValid = PReg::valid(fuOpA) && PReg::valid(fuOpB);
  }

  // ComplexIntegerExecutionStage.sv:223: DIV completes in MulDivUnit, not on this bypass.
  LLMCPP_HELPER void selectResult(const In_0& in, const Q& q, Tmp& t) {
    t.dataOut = 0;
    if (IQ::opType(q.localPipeReg[Q::localDepth - 1]) != COMPLEX_MOP_TYPE_DIV) {
      PReg::set_valid(t.dataOut, (q.regValid & lastLocal) != 0);
      PReg::set_data(t.dataOut, in.mulDivUnit_mulDataOut);
    }
  }

  // ComplexIntegerExecutionStage.sv:247: replay from EX1 only for missing operands.
  LLMCPP_HELPER bool complexRecordEntry(const Q& q, const Tmp& t) {
    return !t.stall && !t.clear && (t.survivingLocal & 1) && !(q.regValid & 1);
  }

  // ComplexIntegerExecutionStage.sv:268: advance metadata independently of operand validity.
  LLMCPP_HELPER void advanceLocalPipeReg(const Q& q, const Tmp& t, D& d) {
    const bool inputValid = RR::valid(q.pipeReg) && !t.flushInput;
    d.valid = ((t.survivingLocal << 1) | inputValid) & localMask;
    d.regValid = ((q.regValid << 1) | t.regValid) & localMask;
    // Replay metadata is observable even when its record-valid output is low.
    d.localPipeReg.at(0) = RR::complexQueueData(q.pipeReg);
    for (int stage = 1; stage < Q::localDepth; ++stage) {
      d.localPipeReg.at(stage) = q.localPipeReg[stage - 1];
    }
  }

  // ComplexIntegerExecutionStage.sv:297: write-stage result and DIV-start marker.
  LLMCPP_HELPER void nextStage(const In_1& in, const Q& q, const Tmp& t, Out_1& out) {
    auto& result = out.port_nextStage_0;
    result = 0;
    RW::set_valid(result, !t.stall && !t.clear && !in.port_rst && (t.survivingLocal & lastLocal));
    RW::set_complexQueueData(result, q.localPipeReg[Q::localDepth - 1]);
    RW::set_dataOut(result, t.dataOut);
    RW::set_divStarted(result, (q.regValid & lastLocal) != 0);
  }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 5 outputs:
    //   bypass_complexCtrlIn_0 mulDivUnit_divCode mulDivUnit_mulCode mulDivUnit_mulGetUpper
    //   scheduler_complexRecordData_0
    decodeMulDiv(q, out);
    out.bypass_complexCtrlIn_0 = RR::bCtrl(q.pipeReg);
    out.scheduler_complexRecordData_0 = q.localPipeReg[0];
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   bypass_complexDstRegDataOut_0 mulDivUnit_dataInA mulDivUnit_dataInB mulDivUnit_stall
    //   inputs that become readable at this phase (10):
    //     bypass_complexSrcRegDataOutA_0 bypass_complexSrcRegDataOutB_0 ctrl_backEnd mulDivUnit_divReserved
    //     mulDivUnit_mulDataOut port_rst recovery_flushRangeHeadPtr recovery_flushRangeTailPtr
    //     recovery_toRecoveryPhase scheduler_divIsIssued
    t.stall = Control::stall(in.ctrl_backEnd);
    t.clear = Control::clear(in.ctrl_backEnd);
    selectOperands(in, q, t, out);
    selectResult(in, q, t);
    out.mulDivUnit_stall = t.stall;
    out.bypass_complexDstRegDataOut_0 = t.dataOut;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 3 outputs:
    //   mulDivUnit_divReq port_nextStage_0 scheduler_complexRecordEntry
    //   inputs that become readable at this phase (1):
    //     recovery_flushAllInsns
    detectFlush(in, q, t);
    out.mulDivUnit_divReq = divReq(in, q, t);
    out.scheduler_complexRecordEntry = complexRecordEntry(q, t);
    nextStage(in, q, t, out);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // ComplexIntegerExecutionStage.sv:72: reset/clear clear flags but retain metadata.
    if (in.port_rst || t.clear) {
      d.valid = 0;
      d.regValid = 0;
    } else if (!t.stall) {
      advanceLocalPipeReg(q, t, d);
    }

    // ComplexIntegerExecutionStage.sv:102: clear does not stop the boundary register.
    if (in.port_rst) {
      RR::set_valid(d.pipeReg, 0);
    } else if (!t.stall) {
      d.pipeReg = in.prev_nextStage_0;
    }
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    ph_1(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<ComplexIntegerExecutionStage::In, ComplexIntegerExecutionStage_In> && std::is_same_v<ComplexIntegerExecutionStage::Out, ComplexIntegerExecutionStage_Out> && ComplexIntegerExecutionStage::kFrameV3, "ComplexIntegerExecutionStage: the generated frame was changed");
