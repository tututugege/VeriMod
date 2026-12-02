// ComplexIntegerRegisterWriteStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module ComplexIntegerRegisterWriteStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/ComplexIntegerRegisterWriteStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/ComplexIntegerRegisterWriteStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/ComplexIntegerRegisterWriteStage_io.h"
struct ComplexIntegerRegisterWriteStage {
  using In = ComplexIntegerRegisterWriteStage_In; using Out = ComplexIntegerRegisterWriteStage_Out; using Care = ComplexIntegerRegisterWriteStage_Care; using Out_S = ComplexIntegerRegisterWriteStage_Out_S;
  using In_0 = ComplexIntegerRegisterWriteStage_In_0; using Out_0 = ComplexIntegerRegisterWriteStage_Out_0;
  using In_1 = ComplexIntegerRegisterWriteStage_In_1; using Out_1 = ComplexIntegerRegisterWriteStage_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using Pipe = ComplexIntegerRegisterWriteStage_io::prev_nextStage_t;
      using PipeBits = std::decay_t<decltype(In::prev_nextStage_0)>;
      llmcpp::DArr<PipeBits, rsd_cfg::COMPLEX_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall{};
      bool update{};
      bool isDiv{};
      bool divWriteReady{};
      unsigned activeListPtr{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ComplexIntegerRegisterWriteStage: ph_0 resolves divider readiness and
    // acknowledges accepted attempts; ph_1 drives both writeback ports.
    // ph_next clocks the execution-stage payload, preserving it on stall.
    using Pipe = Q::Pipe;
    using BackEnd = ComplexIntegerRegisterWriteStage_io::ctrl_backEnd_t;
    using Dst = ComplexIntegerRegisterWriteStage_io::mulDivUnit_divPendingDst_t;
    using RegData = ComplexIntegerRegisterWriteStage_io::registerFile_complexDstRegData_t;
    using WriteData = ComplexIntegerRegisterWriteStage_io::activeList_complexWriteData_t;
    enum : uint8_t { COMPLEX_MOP_TYPE_DIV = 1 };
    enum : uint8_t { EXEC_STATE_NOT_FINISHED = 0, EXEC_STATE_SUCCESS = 1 };

    // ComplexIntegerRegisterWriteStage.sv:40 Reset clears only valid.
    LLMCPP_HELPER void clockPipeReg(const In& in, const Q& q, const Tmp& t, D& d) {
      if (in.ctrl_rst) {
        if (Pipe::valid(q.pipeReg[0])) Pipe::set_valid(d.pipeReg.at(0), 0);
      } else if (!t.stall) {
        d.pipeReg.at(0) = in.prev_nextStage_0;
      }
    }

    // ActiveListIndexTypes.sv:20 Test recovery's half-open circular range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned ptr) {
      if (!in.recovery_toRecoveryPhase) return false;
      if (in.recovery_flushAllInsns) return true;
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      return head <= tail ? head <= ptr && ptr < tail : head <= ptr || ptr < tail;
    }

    // ComplexIntegerRegisterWriteStage.sv:63 A divider completion may use a free slot.
    LLMCPP_HELPER void pipelineControl(const In_0& in, const Q::PipeBits& pipeReg,
                                       Tmp& t, Out_0& out) {
      t.stall = BackEnd::stall(in.ctrl_backEnd);
      const bool enabled = !t.stall && !BackEnd::clear(in.ctrl_backEnd);
      t.activeListPtr = Pipe::complexQueueData_activeListPtr(pipeReg);
      t.update = enabled && Pipe::valid(pipeReg) && !SelectiveFlushDetector(in, t.activeListPtr);
      t.isDiv = t.update && Pipe::complexQueueData_opType(pipeReg) == COMPLEX_MOP_TYPE_DIV;
      t.divWriteReady = enabled && !t.update;
      out.mulDivUnit_divPassedRW = t.isDiv && Pipe::divStarted(pipeReg);
      out.mulDivUnit_divWriteReady = t.divWriteReady;
    }

    // ComplexIntegerRegisterWriteStage.sv:89 DIV attempts still write the register file.
    LLMCPP_HELPER void writePipeRegisterFile(const Q::PipeBits& pipeReg, bool update, Out_1& out) {
      out.registerFile_complexDstRegWE = update && Pipe::complexQueueData_opDst_writeReg(pipeReg);
      out.registerFile_complexDstRegNum_0 = Pipe::complexQueueData_opDst_phyDstRegNum(pipeReg);
      out.registerFile_complexDstRegData_0 = Pipe::dataOut(pipeReg);
    }

    // ComplexIntegerRegisterWriteStage.sv:99 Only non-DIV pipe entries update the list.
    LLMCPP_HELPER void writePipeActiveList(const Q::PipeBits& pipeReg, const Tmp& t, Out_1& out) {
      out.activeList_complexWrite = t.update && !t.isDiv;
      auto& alWriteData = out.activeList_complexWriteData_0;
      // No memory or branch metadata; both ELP fields are LP_NOT_EXPECTED (zero).
      alWriteData = 0;
      WriteData::set_ptr(alWriteData, t.activeListPtr);
      WriteData::set_loadQueuePtr(alWriteData, Pipe::complexQueueData_loadQueueRecoveryPtr(pipeReg));
      WriteData::set_storeQueuePtr(alWriteData, Pipe::complexQueueData_storeQueueRecoveryPtr(pipeReg));
      WriteData::set_pc(alWriteData, Pipe::complexQueueData_pc(pipeReg));
      WriteData::set_state(alWriteData, t.update && Pipe::dataOut_valid(pipeReg)
                          ? EXEC_STATE_SUCCESS : EXEC_STATE_NOT_FINISHED);
    }

    // ComplexIntegerRegisterWriteStage.sv:122 Complete both ports atomically, even for rd=x0.
    LLMCPP_HELPER void writeDivCompletion(const In_1& in, Out_1& out) {
      out.registerFile_complexDstRegWE = Dst::writeReg(in.mulDivUnit_divPendingDst_0);
      out.registerFile_complexDstRegNum_0 = Dst::phyDstRegNum(in.mulDivUnit_divPendingDst_0);
      auto& dataOut = out.registerFile_complexDstRegData_0;
      dataOut = 0;
      RegData::set_valid(dataOut, true);
      RegData::set_data(dataOut, in.mulDivUnit_divWriteData);

      out.activeList_complexWrite = true;
      auto& alWriteData = out.activeList_complexWriteData_0;
      alWriteData = 0;
      WriteData::set_ptr(alWriteData, in.mulDivUnit_divWritePtr);
      WriteData::set_state(alWriteData, EXEC_STATE_SUCCESS);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   mulDivUnit_divPassedRW mulDivUnit_divWriteReady
    //   inputs that become readable at this phase (11):
    //     ctrl_backEnd ctrl_rst mulDivUnit_divPendingDst_0 mulDivUnit_divWriteData mulDivUnit_divWritePtr
    //     mulDivUnit_dummy prev_nextStage_0 recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
    pipelineControl(in, q.pipeReg[0], t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 5 outputs:
    //   activeList_complexWrite activeList_complexWriteData_0 registerFile_complexDstRegData_0
    //   registerFile_complexDstRegNum_0 registerFile_complexDstRegWE
    //   inputs that become readable at this phase (1):
    //     mulDivUnit_divWriteValid
    if (t.divWriteReady && in.mulDivUnit_divWriteValid) {
      writeDivCompletion(in, out);
    } else {
      const auto& pipeReg = q.pipeReg[0];
      writePipeRegisterFile(pipeReg, t.update, out);
      writePipeActiveList(pipeReg, t, out);
    }
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    clockPipeReg(in, q, t, d);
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
static_assert(std::is_same_v<ComplexIntegerRegisterWriteStage::In, ComplexIntegerRegisterWriteStage_In> && std::is_same_v<ComplexIntegerRegisterWriteStage::Out, ComplexIntegerRegisterWriteStage_Out> && ComplexIntegerRegisterWriteStage::kFrameV3, "ComplexIntegerRegisterWriteStage: the generated frame was changed");
