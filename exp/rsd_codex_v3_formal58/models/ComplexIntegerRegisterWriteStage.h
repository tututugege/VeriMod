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
      llmcpp::u128 pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall{}, update{}, isDiv{}, divWriteReady{};
      rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH> activeListPtr{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ComplexIntegerRegisterWriteStage has no state-only outputs. Phase 0
    // resolves the divider handshake, and phase 1 drives the shared write ports.
    using Pipe = ComplexIntegerRegisterWriteStage_io::prev_nextStage_t;
    using Control = ComplexIntegerRegisterWriteStage_io::ctrl_backEnd_t;
    using PendingDst = ComplexIntegerRegisterWriteStage_io::mulDivUnit_divPendingDst_t;
    using RegData = ComplexIntegerRegisterWriteStage_io::registerFile_complexDstRegData_t;
    using ActiveListData = ComplexIntegerRegisterWriteStage_io::activeList_complexWriteData_t;
    static constexpr unsigned COMPLEX_MOP_TYPE_DIV = 1;
    static constexpr uint8_t EXEC_STATE_NOT_FINISHED = 0;
    static constexpr uint8_t EXEC_STATE_SUCCESS = 1;

    // ActiveListIndexTypes.sv:20 Selective flush over a half-open ring range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned ptr) {
      if (!in.recovery_toRecoveryPhase) return false;
      if (in.recovery_flushAllInsns) return true;
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      return tail >= head ? ptr >= head && ptr < tail : ptr >= head || ptr < tail;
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
    // ComplexIntegerRegisterWriteStage.sv:64 Pipeline control and divider handshake.
    t.stall = Control::stall(in.ctrl_backEnd);
    const bool canWrite = !t.stall && !Control::clear(in.ctrl_backEnd);
    t.activeListPtr = Pipe::complexQueueData_activeListPtr(q.pipeReg);
    t.update = canWrite && Pipe::valid(q.pipeReg) && !SelectiveFlushDetector(in, t.activeListPtr);
    t.isDiv = Pipe::complexQueueData_opType(q.pipeReg) == COMPLEX_MOP_TYPE_DIV;
    t.divWriteReady = canWrite && !t.update;
    out.mulDivUnit_divPassedRW = t.update && t.isDiv && Pipe::divStarted(q.pipeReg);
    out.mulDivUnit_divWriteReady = t.divWriteReady;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 5 outputs:
    //   activeList_complexWrite activeList_complexWriteData_0 registerFile_complexDstRegData_0
    //   registerFile_complexDstRegNum_0 registerFile_complexDstRegWE
    //   inputs that become readable at this phase (1):
    //     mulDivUnit_divWriteValid
    // ComplexIntegerRegisterWriteStage.sv:86 Shared register-file and active-list ports.
    auto& alWriteData = out.activeList_complexWriteData_0;
    auto& dstRegData = out.registerFile_complexDstRegData_0;
    alWriteData = 0;
    if (t.divWriteReady && in.mulDivUnit_divWriteValid) {
      const auto& dst = in.mulDivUnit_divPendingDst_0;
      out.registerFile_complexDstRegWE = PendingDst::writeReg(dst);
      out.registerFile_complexDstRegNum_0 = PendingDst::phyDstRegNum(dst);
      dstRegData = 0;
      RegData::set_valid(dstRegData, true);
      RegData::set_data(dstRegData, in.mulDivUnit_divWriteData);
      ActiveListData::set_ptr(alWriteData, in.mulDivUnit_divWritePtr);
      ActiveListData::set_state(alWriteData, EXEC_STATE_SUCCESS);
      out.activeList_complexWrite = true;
    } else {
      const auto& pipeReg = q.pipeReg;
      out.registerFile_complexDstRegWE = t.update && Pipe::complexQueueData_opDst_writeReg(pipeReg);
      out.registerFile_complexDstRegNum_0 = Pipe::complexQueueData_opDst_phyDstRegNum(pipeReg);
      dstRegData = Pipe::dataOut(pipeReg);
      ActiveListData::set_ptr(alWriteData, t.activeListPtr);
      ActiveListData::set_loadQueuePtr(alWriteData, Pipe::complexQueueData_loadQueueRecoveryPtr(pipeReg));
      ActiveListData::set_storeQueuePtr(alWriteData, Pipe::complexQueueData_storeQueueRecoveryPtr(pipeReg));
      ActiveListData::set_pc(alWriteData, Pipe::complexQueueData_pc(pipeReg));
      ActiveListData::set_state(alWriteData, t.update && RegData::valid(dstRegData)
          ? EXEC_STATE_SUCCESS : EXEC_STATE_NOT_FINISHED);
      out.activeList_complexWrite = t.update && !t.isDiv;
    }
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // ComplexIntegerRegisterWriteStage.sv:38 Synchronous reset clears only valid.
    if (in.ctrl_rst) {
      Pipe::set_valid(d.pipeReg, false);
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
static_assert(std::is_same_v<ComplexIntegerRegisterWriteStage::In, ComplexIntegerRegisterWriteStage_In> && std::is_same_v<ComplexIntegerRegisterWriteStage::Out, ComplexIntegerRegisterWriteStage_Out> && ComplexIntegerRegisterWriteStage::kFrameV3, "ComplexIntegerRegisterWriteStage: the generated frame was changed");
