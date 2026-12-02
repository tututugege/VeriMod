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
      // ComplexIntegerExecutionStage.sv:41-110 -- boundary and local control pipelines.
      enum ComplexMicroOpSubType : uint8_t {
        COMPLEX_MOP_TYPE_MUL = 0, COMPLEX_MOP_TYPE_DIV = 1
      };
      struct LocalPipeReg {
        llmcpp::u128 complexQueueData{};
        bool valid{}, regValid{};
      };
      llmcpp::BV<171> pipeReg{};
      llmcpp::DArr<LocalPipeReg, rsd_cfg::COMPLEX_EXEC_STAGE_DEPTH - 1> localPipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint64_t fuOpA{}, fuOpB{}, dataOut{};
      uint8_t flush{};
      bool stall{}, clear{}, regValid{}, isDiv{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ComplexIntegerExecutionStage.sv models the complex issue lane's control pipeline;
    // arithmetic itself is in the separate MulDivUnit. ph_state decodes registered controls,
    // ph_0 selects operands/results, ph_1 resolves flush/replay, and ph_next clocks pipeReg.

    // RenameLogic/ActiveListIndexTypes.sv:20 SelectiveFlushDetector.
    LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                               uint8_t tailPtr, bool flushAllInsns,
                                               uint8_t opPtr) {
      if (!detectRange) return false;
      if (flushAllInsns) return true;
      if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
      return opPtr >= headPtr || opPtr < tailPtr;
    }

    // ComplexIntegerExecutionStage.sv:175-204 -- flush for boundary/local stage j.
    LLMCPP_HELPER bool PipelineFlush(const In_1& in, const Q& q, int stage) {
      using Prev = ComplexIntegerExecutionStage_io::prev_nextStage_t;
      const uint8_t ptr = stage == 0 ?
        Prev::complexQueueData_activeListPtr(q.pipeReg) :
        rsd::pk::ComplexIssueQueueEntry::activeListPtr(q.localPipeReg[stage - 1].complexQueueData);
      return SelectiveFlushDetector(in.recovery_toRecoveryPhase,
        in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
        in.recovery_flushAllInsns, ptr);
    }

    // ComplexIntegerExecutionStage.sv:222-234 -- final-stage result and division suppression.
    LLMCPP_HELPER uint64_t DataOut(const Q& q, uint32_t mulDataOut) {
      using PReg = ComplexIntegerExecutionStage_io::bypass_complexDstRegDataOut_t;
      const auto& last = q.localPipeReg[rsd_cfg::COMPLEX_EXEC_STAGE_DEPTH - 2];
      if (rsd::pk::ComplexIssueQueueEntry::opType(last.complexQueueData) ==
          Q::COMPLEX_MOP_TYPE_DIV) return 0;
      uint64_t dataOut = 0;
      PReg::set_valid(dataOut, last.regValid);
      PReg::set_data(dataOut, mulDataOut);
      return dataOut;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 5 outputs:
    //   bypass_complexCtrlIn_0 mulDivUnit_divCode mulDivUnit_mulCode mulDivUnit_mulGetUpper
    //   scheduler_complexRecordData_0
    using Prev = ComplexIntegerExecutionStage_io::prev_nextStage_t;
    out.bypass_complexCtrlIn_0 = Prev::bCtrl(q.pipeReg);
    out.mulDivUnit_divCode = Prev::complexQueueData_complexOpInfo_divSubInfo_divCode(q.pipeReg);
    out.mulDivUnit_mulCode = Prev::complexQueueData_complexOpInfo_mulSubInfo_mulCode(q.pipeReg);
    out.mulDivUnit_mulGetUpper = Prev::complexQueueData_complexOpInfo_mulSubInfo_mulGetUpper(q.pipeReg);
    out.scheduler_complexRecordData_0 = q.localPipeReg[0].complexQueueData;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   bypass_complexDstRegDataOut_0 mulDivUnit_dataInA mulDivUnit_dataInB mulDivUnit_stall
    //   inputs that become readable at this phase (10):
    //     bypass_complexSrcRegDataOutA_0 bypass_complexSrcRegDataOutB_0 ctrl_backEnd mulDivUnit_divReserved
    //     mulDivUnit_mulDataOut port_rst recovery_flushRangeHeadPtr recovery_flushRangeTailPtr
    //     recovery_toRecoveryPhase scheduler_divIsIssued
    using Prev = ComplexIntegerExecutionStage_io::prev_nextStage_t;
    using PReg = ComplexIntegerExecutionStage_io::bypass_complexSrcRegDataOutA_t;
    using Ctrl = ComplexIntegerExecutionStage_io::ctrl_backEnd_t;

    // ComplexIntegerExecutionStage.sv:135-170 and 175-220 -- operands and execution controls.
    t.stall = Ctrl::stall(in.ctrl_backEnd);
    t.clear = Ctrl::clear(in.ctrl_backEnd);
    t.fuOpA = Prev::bCtrl_rA_valid(q.pipeReg) ? in.bypass_complexSrcRegDataOutA_0 : Prev::operandA(q.pipeReg);
    t.fuOpB = Prev::bCtrl_rB_valid(q.pipeReg) ? in.bypass_complexSrcRegDataOutB_0 : Prev::operandB(q.pipeReg);
    t.regValid = PReg::valid(t.fuOpA) && PReg::valid(t.fuOpB);
    t.isDiv = Prev::complexQueueData_opType(q.pipeReg) == Q::COMPLEX_MOP_TYPE_DIV;

    out.mulDivUnit_dataInA = PReg::data(t.fuOpA);
    out.mulDivUnit_dataInB = PReg::data(t.fuOpB);
    out.mulDivUnit_stall = t.stall;
    t.dataOut = DataOut(q, in.mulDivUnit_mulDataOut);
    out.bypass_complexDstRegDataOut_0 = t.dataOut;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 3 outputs:
    //   mulDivUnit_divReq port_nextStage_0 scheduler_complexRecordEntry
    //   inputs that become readable at this phase (1):
    //     recovery_flushAllInsns
    using Prev = ComplexIntegerExecutionStage_io::prev_nextStage_t;
    using Next = ComplexIntegerExecutionStage_io::port_nextStage_t;

    t.flush = 0;
    for (int j = 0; j < rsd_cfg::COMPLEX_EXEC_STAGE_DEPTH; ++j)
      if (PipelineFlush(in, q, j)) t.flush |= 1u << j;

    // ComplexIntegerExecutionStage.sv:163-170 -- start only a reserved, valid division.
    out.mulDivUnit_divReq = in.mulDivUnit_divReserved && !in.port_rst && !t.stall && !t.clear &&
      !(t.flush & 1) && Prev::valid(q.pipeReg) && t.isDiv && t.regValid;

    // ComplexIntegerExecutionStage.sv:247-257 -- replay missing operands after EX1.
    out.scheduler_complexRecordEntry = !t.stall && !t.clear && !(t.flush & 2) &&
      q.localPipeReg[0].valid && !q.localPipeReg[0].regValid;

    // ComplexIntegerExecutionStage.sv:291-309 -- write-stage payload and valid suppression.
    const auto& last = q.localPipeReg[rsd_cfg::COMPLEX_EXEC_STAGE_DEPTH - 2];
    out.port_nextStage_0 = {};
    Next::set_complexQueueData(out.port_nextStage_0, last.complexQueueData);
    Next::set_dataOut(out.port_nextStage_0, t.dataOut);
    Next::set_valid(out.port_nextStage_0, !(t.stall || t.clear || in.port_rst ||
      (t.flush & (1u << (rsd_cfg::COMPLEX_EXEC_STAGE_DEPTH - 1)))) && last.valid);
    Next::set_divStarted(out.port_nextStage_0, last.regValid);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    using Prev = ComplexIntegerExecutionStage_io::prev_nextStage_t;

    // ComplexIntegerExecutionStage.sv:72-85 and 268-289 -- reset/clear only valid flags;
    // otherwise the local pipeline advances whenever the back end is not stalled.
    if (in.port_rst || t.clear) {
      for (int j = 0; j < rsd_cfg::COMPLEX_EXEC_STAGE_DEPTH - 1; ++j) {
        d.localPipeReg.at(j).valid = false;
        d.localPipeReg.at(j).regValid = false;
      }
    }
    else if (!t.stall) {
      d.localPipeReg.at(0).valid = (t.flush & 1) ? false : Prev::valid(q.pipeReg);
      d.localPipeReg.at(0).regValid = t.regValid;
      d.localPipeReg.at(0).complexQueueData = Prev::complexQueueData(q.pipeReg);
      for (int j = 1; j < rsd_cfg::COMPLEX_EXEC_STAGE_DEPTH - 1; ++j) {
        d.localPipeReg.at(j).valid = (t.flush & (1u << j)) ? false : q.localPipeReg[j - 1].valid;
        d.localPipeReg.at(j).regValid = q.localPipeReg[j - 1].regValid;
        d.localPipeReg.at(j).complexQueueData = q.localPipeReg[j - 1].complexQueueData;
      }
    }

    // ComplexIntegerExecutionStage.sv:102-111 -- boundary reset affects only valid.
    if (in.port_rst) Prev::set_valid(d.pipeReg, false);
    else if (!t.stall) d.pipeReg = in.prev_nextStage_0;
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
