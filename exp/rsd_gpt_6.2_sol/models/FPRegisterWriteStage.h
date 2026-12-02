// FPRegisterWriteStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module FPRegisterWriteStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/FPRegisterWriteStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/FPRegisterWriteStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/FPRegisterWriteStage_io.h"
struct FPRegisterWriteStage {
  using In = FPRegisterWriteStage_In; using Out = FPRegisterWriteStage_Out; using Care = FPRegisterWriteStage_Care; using Out_S = FPRegisterWriteStage_Out_S;
  using In_0 = FPRegisterWriteStage_In_0; using Out_0 = FPRegisterWriteStage_Out_0;
  using In_1 = FPRegisterWriteStage_In_1; using Out_1 = FPRegisterWriteStage_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using PipeBits = std::decay_t<decltype(In::prev_nextStage_0)>;
      llmcpp::DArr<PipeBits, rsd_cfg::FP_ISSUE_WIDTH> pipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall{};
      bool update{};
      bool isDivSqrt{};
      bool writeReady{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // FPRegisterWriteStage: ph_0 reserves write ports; ph_1 writes the selected
    // result and completion; ph_next clocks pipeReg. There are no state outputs.
    using Pipe = FPRegisterWriteStage_io::prev_nextStage_t;
    using BackEnd = FPRegisterWriteStage_io::ctrl_backEnd_t;
    using WriteData = FPRegisterWriteStage_io::activeList_fpWriteData_t;
    using RegData = FPRegisterWriteStage_io::registerFile_fpDstRegData_t;
    using PendingDst = FPRegisterWriteStage_io::fpDivSqrtUnit_pendingDst_t;
    enum : uint8_t { FP_MOP_TYPE_DIV = 2, FP_MOP_TYPE_SQRT = 3 };
    enum : uint8_t { EXEC_STATE_NOT_FINISHED = 0, EXEC_STATE_SUCCESS = 1 };

    // FPRegisterWriteStage.sv:40 Synchronous reset invalidates only the lane.
    LLMCPP_HELPER void clockPipeReg(const In& in, const Q& q, const Tmp& t, D& d) {
      if (in.ctrl_rst) {
        if (Pipe::valid(q.pipeReg[0])) Pipe::set_valid(d.pipeReg.at(0), 0);
      } else if (!t.stall) {
        d.pipeReg.at(0) = in.prev_nextStage_0;
      }
    }

    // ActiveListIndexTypes.sv:20 Recovery flushes a half-open circular range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned ptr) {
      if (!in.recovery_toRecoveryPhase) return false;
      if (in.recovery_flushAllInsns) return true;
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      return head <= tail ? head <= ptr && ptr < tail : head <= ptr || ptr < tail;
    }

    // FPRegisterWriteStage.sv:63 A normal update reserves all write ports.
    LLMCPP_HELPER void reserveWritePorts(const In_0& in, const Q::PipeBits& pipeReg,
                                         Tmp& t, Out_0& out) {
      t.stall = BackEnd::stall(in.ctrl_backEnd);
      const bool enabled = !t.stall && !BackEnd::clear(in.ctrl_backEnd);
      t.update = enabled && Pipe::valid(pipeReg) &&
                 !SelectiveFlushDetector(in, Pipe::fpQueueData_activeListPtr(pipeReg));
      const auto opType = Pipe::fpQueueData_fpOpInfo_opType(pipeReg);
      t.isDivSqrt = opType == FP_MOP_TYPE_DIV || opType == FP_MOP_TYPE_SQRT;
      t.writeReady = enabled && !t.update;
      out.fpDivSqrtUnit_writeReady = t.writeReady;
      out.fpDivSqrtUnit_passedRW = t.update && t.isDivSqrt && Pipe::divSqrtStarted(pipeReg);
    }

    // FPRegisterWriteStage.sv:88 Ordinary RF payloads are ungated.
    LLMCPP_HELPER void writeRegisterFile(const Q::PipeBits& pipeReg, const Tmp& t, Out_1& out) {
      out.registerFile_fpDstRegWE = t.update && Pipe::fpQueueData_opDst_writeReg(pipeReg);
      out.registerFile_fpDstRegNum_0 = Pipe::fpQueueData_opDst_phyDstRegNum(pipeReg);
      out.registerFile_fpDstRegData_0 = Pipe::dataOut(pipeReg);
    }

    // FPRegisterWriteStage.sv:97 Ordinary completion carries recovery context.
    LLMCPP_HELPER void writeActiveList(const Q::PipeBits& pipeReg, const Tmp& t, Out_1& out) {
      // FP writeback has no memory address, branch/store marker, or expected landing pad.
      auto& alWriteData = out.activeList_fpWriteData_0;
      alWriteData = 0;
      WriteData::set_ptr(alWriteData, Pipe::fpQueueData_activeListPtr(pipeReg));
      WriteData::set_loadQueuePtr(alWriteData, Pipe::fpQueueData_loadQueueRecoveryPtr(pipeReg));
      WriteData::set_storeQueuePtr(alWriteData, Pipe::fpQueueData_storeQueueRecoveryPtr(pipeReg));
      WriteData::set_pc(alWriteData, Pipe::fpQueueData_pc(pipeReg));
      WriteData::set_state(alWriteData, t.update && Pipe::dataOut_valid(pipeReg)
                                       ? EXEC_STATE_SUCCESS : EXEC_STATE_NOT_FINISHED);
      out.activeList_fpWrite = t.update && !t.isDivSqrt;
      out.activeList_fpFFlagsData_0 = Pipe::fflagsOut(pipeReg);
    }

    // FPRegisterWriteStage.sv:120 A pending div/sqrt result uses all three ports together.
    LLMCPP_HELPER void writeDivSqrt(const In_1& in, Out_1& out) {
      out.registerFile_fpDstRegWE = PendingDst::writeReg(in.fpDivSqrtUnit_pendingDst_0);
      out.registerFile_fpDstRegNum_0 = PendingDst::phyDstRegNum(in.fpDivSqrtUnit_pendingDst_0);
      auto& fpDstRegData = out.registerFile_fpDstRegData_0;
      fpDstRegData = 0;
      RegData::set_valid(fpDstRegData, 1);
      RegData::set_data(fpDstRegData, in.fpDivSqrtUnit_DataOut);
      auto& alWriteData = out.activeList_fpWriteData_0;
      alWriteData = 0;
      WriteData::set_ptr(alWriteData, in.fpDivSqrtUnit_writePtr);
      WriteData::set_state(alWriteData, EXEC_STATE_SUCCESS);
      out.activeList_fpWrite = true;
      out.activeList_fpFFlagsData_0 = in.fpDivSqrtUnit_FFlagsOut_0;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   fpDivSqrtUnit_passedRW fpDivSqrtUnit_writeReady
    //   inputs that become readable at this phase (11):
    //     ctrl_backEnd ctrl_rst fpDivSqrtUnit_DataOut fpDivSqrtUnit_FFlagsOut_0 fpDivSqrtUnit_pendingDst_0
    //     fpDivSqrtUnit_writePtr prev_nextStage_0 recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
    reserveWritePorts(in, q.pipeReg[0], t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 6 outputs:
    //   activeList_fpFFlagsData_0 activeList_fpWrite activeList_fpWriteData_0 registerFile_fpDstRegData_0
    //   registerFile_fpDstRegNum_0 registerFile_fpDstRegWE
    //   inputs that become readable at this phase (1):
    //     fpDivSqrtUnit_writeValid
    if (t.writeReady && in.fpDivSqrtUnit_writeValid) {
      writeDivSqrt(in, out);
    } else {
      const auto& pipeReg = q.pipeReg[0];
      writeRegisterFile(pipeReg, t, out);
      writeActiveList(pipeReg, t, out);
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
static_assert(std::is_same_v<FPRegisterWriteStage::In, FPRegisterWriteStage_In> && std::is_same_v<FPRegisterWriteStage::Out, FPRegisterWriteStage_Out> && FPRegisterWriteStage::kFrameV3, "FPRegisterWriteStage: the generated frame was changed");
