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
    static constexpr unsigned LocalDepth = rsd_cfg::COMPLEX_EXEC_STAGE_DEPTH - 1;
    using Mask = rsd_cfg::uint_for_t<rsd_cfg::COMPLEX_EXEC_STAGE_DEPTH>;
    llmcpp::BV<ComplexIntegerExecutionStage_io::prev_nextStage_t::W> pipeReg{};
    llmcpp::DArr<llmcpp::u128, LocalDepth> localPipeReg;
    Mask valid{}, regValid{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    bool stall{}, clear{}, regValid{};
    uint64_t dataOut{};
    Q::Mask flush{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ComplexIntegerExecutionStage.sv exposes decode and replay data from state.
    // Phase 0 selects operands and forwards the multiply result. Phase 1 applies recovery.
    using Pipe = ComplexIntegerExecutionStage_io::prev_nextStage_t;
    using Queue = ComplexIntegerExecutionStage_io::scheduler_complexRecordData_t;
    using Data = ComplexIntegerExecutionStage_io::bypass_complexDstRegDataOut_t;
    using Control = ComplexIntegerExecutionStage_io::ctrl_backEnd_t;
    using Write = ComplexIntegerExecutionStage_io::port_nextStage_t;
    static constexpr unsigned COMPLEX_MOP_TYPE_DIV = 1;
    static constexpr unsigned Last = Q::LocalDepth - 1;

    // ActiveListIndexTypes.sv:20 Test membership in the circular half-open recovery range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_1& in, unsigned ptr) {
      const unsigned head = in.recovery_flushRangeHeadPtr;
      const unsigned tail = in.recovery_flushRangeTailPtr;
      return in.recovery_toRecoveryPhase && (in.recovery_flushAllInsns ||
          (head <= tail ? ptr >= head && ptr < tail : ptr >= head || ptr < tail));
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 5 outputs:
    //   bypass_complexCtrlIn_0 mulDivUnit_divCode mulDivUnit_mulCode mulDivUnit_mulGetUpper
    //   scheduler_complexRecordData_0
    out.bypass_complexCtrlIn_0 = Pipe::bCtrl(q.pipeReg);
    out.mulDivUnit_divCode = Pipe::complexQueueData_complexOpInfo_divSubInfo_divCode(q.pipeReg);
    out.mulDivUnit_mulCode = Pipe::complexQueueData_complexOpInfo_mulSubInfo_mulCode(q.pipeReg);
    out.mulDivUnit_mulGetUpper = Pipe::complexQueueData_complexOpInfo_mulSubInfo_mulGetUpper(q.pipeReg);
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
    const auto fuOpA = Pipe::bCtrl_rA_valid(q.pipeReg)
        ? in.bypass_complexSrcRegDataOutA_0 : Pipe::operandA(q.pipeReg);
    const auto fuOpB = Pipe::bCtrl_rB_valid(q.pipeReg)
        ? in.bypass_complexSrcRegDataOutB_0 : Pipe::operandB(q.pipeReg);
    t.regValid = Data::valid(fuOpA) && Data::valid(fuOpB);
    out.mulDivUnit_dataInA = Data::data(fuOpA);
    out.mulDivUnit_dataInB = Data::data(fuOpB);
    out.mulDivUnit_stall = t.stall;

    // Division results are written by MulDivUnit on an idle writeback cycle.
    t.dataOut = 0;
    if (Queue::opType(q.localPipeReg[Last]) != COMPLEX_MOP_TYPE_DIV) {
      Data::set_valid(t.dataOut, (q.regValid >> Last) & 1);
      Data::set_data(t.dataOut, in.mulDivUnit_mulDataOut);
    }
    out.bypass_complexDstRegDataOut_0 = t.dataOut;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 3 outputs:
    //   mulDivUnit_divReq port_nextStage_0 scheduler_complexRecordEntry
    //   inputs that become readable at this phase (1):
    //     recovery_flushAllInsns
    t.flush = SelectiveFlushDetector(in, Pipe::complexQueueData_activeListPtr(q.pipeReg));
    for (unsigned j = 0; j < Q::LocalDepth; ++j) {
      if (SelectiveFlushDetector(in, Queue::activeListPtr(q.localPipeReg[j]))) {
        t.flush |= Q::Mask{1} << (j + 1);
      }
    }

    const bool running = !t.stall && !t.clear;
    out.mulDivUnit_divReq = in.mulDivUnit_divReserved && running && !in.port_rst &&
        !(t.flush & 1) && Pipe::valid(q.pipeReg) && t.regValid &&
        Pipe::complexQueueData_opType(q.pipeReg) == COMPLEX_MOP_TYPE_DIV;
    out.scheduler_complexRecordEntry = running && !(t.flush & (Q::Mask{1} << 1)) &&
        (q.valid & 1) && !(q.regValid & 1);

    out.port_nextStage_0 = 0;
    Write::set_valid(out.port_nextStage_0, running && !in.port_rst &&
        !((t.flush >> (Last + 1)) & 1) && ((q.valid >> Last) & 1));
    Write::set_complexQueueData(out.port_nextStage_0, q.localPipeReg[Last]);
    Write::set_dataOut(out.port_nextStage_0, t.dataOut);
    Write::set_divStarted(out.port_nextStage_0, (q.regValid >> Last) & 1);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      Pipe::set_valid(d.pipeReg, 0);
    } else if (!t.stall) {
      d.pipeReg = in.prev_nextStage_0;
    }

    // Reset and clear invalidate local stages while retaining the queue payloads.
    if (in.port_rst || t.clear) {
      d.valid = 0;
      d.regValid = 0;
    } else if (!t.stall) {
      constexpr auto localMask = (Q::Mask{1} << Q::LocalDepth) - 1;
      d.valid = ((q.valid << 1) | Pipe::valid(q.pipeReg)) & ~t.flush & localMask;
      d.regValid = ((q.regValid << 1) | t.regValid) & localMask;
      d.localPipeReg.at(0) = Pipe::complexQueueData(q.pipeReg);
      for (unsigned j = 1; j < Q::LocalDepth; ++j) {
        d.localPipeReg.set(j, q.localPipeReg[j - 1]);
      }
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
