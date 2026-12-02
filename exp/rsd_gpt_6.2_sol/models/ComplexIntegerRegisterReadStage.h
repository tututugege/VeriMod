// ComplexIntegerRegisterReadStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module ComplexIntegerRegisterReadStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/ComplexIntegerRegisterReadStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/ComplexIntegerRegisterReadStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/ComplexIntegerRegisterReadStage_io.h"
struct ComplexIntegerRegisterReadStage {
  using In = ComplexIntegerRegisterReadStage_In; using Out = ComplexIntegerRegisterReadStage_Out; using Care = ComplexIntegerRegisterReadStage_Care; using Out_S = ComplexIntegerRegisterReadStage_Out_S;
  using In_0 = ComplexIntegerRegisterReadStage_In_0; using Out_0 = ComplexIntegerRegisterReadStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using Pipe = ComplexIntegerRegisterReadStage_io::prev_nextStage_t;
      using PipeBits = std::decay_t<decltype(In::prev_nextStage_0)>;
      llmcpp::DArr<PipeBits, rsd_cfg::COMPLEX_ISSUE_WIDTH> pipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ComplexIntegerRegisterReadStage.sv: state drives register-file and bypass requests;
    // ph_0 builds the execution-stage packet and ph_next updates the issue-stage latch.
    using Pipe = Q::Pipe;
    using PipeBits = Q::PipeBits;
    using Control = ComplexIntegerRegisterReadStage_io::ctrl_backEnd_t;
    using Next = ComplexIntegerRegisterReadStage_io::port_nextStage_t;
    static constexpr unsigned COMPLEX_MOP_TYPE_DIV = 1;

    // ComplexIntegerRegisterReadStage.sv:42 Update the latch; reset only clears valid.
    LLMCPP_HELPER void updatePipeReg(const In& in, const Q& q, const Tmp& t, D& d) {
      if (in.port_rst) {
        if (Pipe::valid(q.pipeReg[0])) Pipe::set_valid(d.pipeReg.at(0), false);
      } else if (!t.stall) {
        d.pipeReg.at(0) = in.prev_nextStage_0;
      }
    }

    // ComplexIntegerRegisterReadStage.sv:76 Register-file addresses also feed bypass.
    LLMCPP_HELPER void driveRegisterRequests(const PipeBits& pipeReg, Out_S& out) {
      out.registerFile_complexSrcRegNumA_0 = Pipe::complexQueueData_opSrc_phySrcRegNumA(pipeReg);
      out.registerFile_complexSrcRegNumB_0 = Pipe::complexQueueData_opSrc_phySrcRegNumB(pipeReg);
      out.bypass_complexPhySrcRegNumA_0 = out.registerFile_complexSrcRegNumA_0;
      out.bypass_complexPhySrcRegNumB_0 = out.registerFile_complexSrcRegNumB_0;
      out.bypass_complexPhyDstRegNum_0 = Pipe::complexQueueData_opDst_phyDstRegNum(pipeReg);
      out.bypass_complexWriteReg = Pipe::valid(pipeReg) && Pipe::complexQueueData_opDst_writeReg(pipeReg);
      out.bypass_complexReadRegA = 1;
      out.bypass_complexReadRegB = 1;
    }

    // ActiveListIndexTypes.sv:20 Test the half-open range on the circular active list.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned opPtr) {
      if (!in.recovery_toRecoveryPhase) return false;
      if (in.recovery_flushAllInsns) return true;
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      return tail >= head ? head <= opPtr && opPtr < tail : head <= opPtr || opPtr < tail;
    }

    // ComplexIntegerRegisterReadStage.sv:100 Forward operands and report canceled divides.
    LLMCPP_HELPER void makeNextStage(const In_0& in, const PipeBits& pipeReg, bool stall, Out_0& out) {
      const bool valid = Pipe::valid(pipeReg);
      const bool flush = valid && SelectiveFlushDetector(in, Pipe::complexQueueData_activeListPtr(pipeReg));
      auto& nextStage = out.port_nextStage_0;
      nextStage = {};
      Next::set_valid(nextStage, valid && !(stall || Control::clear(in.ctrl_backEnd) || in.port_rst || flush));
      Next::set_replay(nextStage, Pipe::replay(pipeReg));
      Next::set_isFlushed(nextStage, flush && Pipe::complexQueueData_opType(pipeReg) == COMPLEX_MOP_TYPE_DIV);
      Next::set_operandA(nextStage, in.registerFile_complexSrcRegDataA_0);
      Next::set_operandB(nextStage, in.registerFile_complexSrcRegDataB_0);
      Next::set_complexQueueData(nextStage, Pipe::complexQueueData(pipeReg));
      Next::set_bCtrl(nextStage, in.bypass_complexCtrlOut_0);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 8 outputs:
    //   bypass_complexPhyDstRegNum_0 bypass_complexPhySrcRegNumA_0 bypass_complexPhySrcRegNumB_0
    //   bypass_complexReadRegA bypass_complexReadRegB bypass_complexWriteReg registerFile_complexSrcRegNumA_0
    //   registerFile_complexSrcRegNumB_0
    driveRegisterRequests(q.pipeReg[0], out);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 1 outputs:
    //   port_nextStage_0
    //   inputs that become readable at this phase (11):
    //     bypass_complexCtrlOut_0 bypass_rst ctrl_backEnd port_rst prev_nextStage_0 recovery_flushAllInsns
    //     recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    //     registerFile_complexSrcRegDataA_0 registerFile_complexSrcRegDataB_0
    t.stall = Control::stall(in.ctrl_backEnd);
    makeNextStage(in, q.pipeReg[0], t.stall, out);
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
static_assert(std::is_same_v<ComplexIntegerRegisterReadStage::In, ComplexIntegerRegisterReadStage_In> && std::is_same_v<ComplexIntegerRegisterReadStage::Out, ComplexIntegerRegisterReadStage_Out> && ComplexIntegerRegisterReadStage::kFrameV3, "ComplexIntegerRegisterReadStage: the generated frame was changed");
