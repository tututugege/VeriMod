// MemoryRegisterReadStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module MemoryRegisterReadStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/MemoryRegisterReadStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/MemoryRegisterReadStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/MemoryRegisterReadStage_io.h"
struct MemoryRegisterReadStage {
  using In = MemoryRegisterReadStage_In; using Out = MemoryRegisterReadStage_Out; using Care = MemoryRegisterReadStage_Care; using Out_S = MemoryRegisterReadStage_Out_S;
  using In_0 = MemoryRegisterReadStage_In_0; using Out_0 = MemoryRegisterReadStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      llmcpp::DArr<std::remove_cvref_t<decltype(In::prev_nextStage_0)>, rsd_cfg::MEM_ISSUE_WIDTH> pipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // MemoryRegisterReadStage.sv: state drives register addresses and bypass requests.
    // Phase 0 selects operands and applies pipeline control to the execution input.
    using Pipe = MemoryRegisterReadStage_io::prev_nextStage_t;
    using Next = MemoryRegisterReadStage_io::port_nextStage_t;
    using Operand = MemoryRegisterReadStage_io::registerFile_memSrcRegDataA_t;
    using Control = MemoryRegisterReadStage_io::ctrl_backEnd_t;
    enum { OOT_REG = 0, OOT_IMM = 1, OOT_PC = 2 };

    // MemoryRegisterReadStage.sv:23 Select the data and validity of one operand.
    LLMCPP_HELPER uint64_t SelectOperand(unsigned opType, uint64_t regV, uint32_t pc) {
      if (opType == OOT_REG) return regV;

      uint64_t operand = 0;
      Operand::set_valid(operand, true);
      Operand::set_data(operand, opType == OOT_IMM ? 0 :
                                  opType == OOT_PC ? pc : Operand::data(regV));
      return operand;
    }

    // ActiveListIndexTypes.sv:20 Check the half-open recovery range, including wraparound.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned ptr) {
      const unsigned head = in.recovery_flushRangeHeadPtr;
      const unsigned tail = in.recovery_flushRangeTailPtr;
      const bool inRange = head <= tail ? ptr >= head && ptr < tail : ptr >= head || ptr < tail;
      return in.recovery_toRecoveryPhase && (in.recovery_flushAllInsns || inRange);
    }

    // MemoryRegisterReadStage.sv:94 Drive each lane's register-file and bypass ports.
    LLMCPP_HELPER void ReadRequests(const auto& pipeReg, auto& regA, auto& regB,
                                   auto& bypassA, auto& bypassB, auto& dst,
                                   auto& readA, auto& readB, auto& writeReg) {
      regA = bypassA = Pipe::memQueueData_opSrc_phySrcRegNumA(pipeReg);
      regB = bypassB = Pipe::memQueueData_opSrc_phySrcRegNumB(pipeReg);
      dst = Pipe::memQueueData_opDst_phyDstRegNum(pipeReg);
      readA = Pipe::memQueueData_memOpInfo_operandTypeA(pipeReg) == OOT_REG;
      readB = Pipe::memQueueData_memOpInfo_operandTypeB(pipeReg) == OOT_REG;
      writeReg = Pipe::memQueueData_opDst_writeReg(pipeReg) && Pipe::valid(pipeReg);
    }

    // MemoryRegisterReadStage.sv:118 Pack the execution input for one lane.
    LLMCPP_HELPER void ExecutionInput(const In_0& in, bool bubble, const auto& pipeReg,
                                      uint64_t regA, uint64_t regB, uint32_t bCtrl,
                                      auto& nextStage) {
      const auto pc = Pipe::memQueueData_pc(pipeReg);
      const bool valid = Pipe::valid(pipeReg);
      const bool flush = SelectiveFlushDetector(in, Pipe::memQueueData_activeListPtr(pipeReg));
      nextStage = {};
      Next::set_valid(nextStage, valid && !bubble && !flush);
      Next::set_memQueueData(nextStage, Pipe::memQueueData(pipeReg));
      Next::set_operandA(nextStage, SelectOperand(Pipe::memQueueData_memOpInfo_operandTypeA(pipeReg), regA, pc));
      Next::set_operandB(nextStage, SelectOperand(Pipe::memQueueData_memOpInfo_operandTypeB(pipeReg), regB, pc));
      Next::set_bCtrl(nextStage, bCtrl);
      Next::set_replay(nextStage, Pipe::replay(pipeReg) && valid);
      Next::set_issueQueuePtr(nextStage, Pipe::issueQueuePtr(pipeReg));
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 16 outputs:
    //   bypass_memPhyDstRegNum_0 bypass_memPhyDstRegNum_1 bypass_memPhySrcRegNumA_0 bypass_memPhySrcRegNumA_1
    //   bypass_memPhySrcRegNumB_0 bypass_memPhySrcRegNumB_1 bypass_memReadRegA_0 bypass_memReadRegA_1
    //   bypass_memReadRegB_0 bypass_memReadRegB_1 bypass_memWriteReg_0 bypass_memWriteReg_1
    //   registerFile_memSrcRegNumA_0 registerFile_memSrcRegNumA_1 registerFile_memSrcRegNumB_0
    //   registerFile_memSrcRegNumB_1
    ReadRequests(q.pipeReg[0], out.registerFile_memSrcRegNumA_0, out.registerFile_memSrcRegNumB_0,
                 out.bypass_memPhySrcRegNumA_0, out.bypass_memPhySrcRegNumB_0,
                 out.bypass_memPhyDstRegNum_0, out.bypass_memReadRegA_0,
                 out.bypass_memReadRegB_0, out.bypass_memWriteReg_0);
    ReadRequests(q.pipeReg[1], out.registerFile_memSrcRegNumA_1, out.registerFile_memSrcRegNumB_1,
                 out.bypass_memPhySrcRegNumA_1, out.bypass_memPhySrcRegNumB_1,
                 out.bypass_memPhyDstRegNum_1, out.bypass_memReadRegA_1,
                 out.bypass_memReadRegB_1, out.bypass_memWriteReg_1);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   port_nextStage_0 port_nextStage_1
    //   inputs that become readable at this phase (13):
    //     bypass_memCtrlOut_0 bypass_memCtrlOut_1 bypass_rst ctrl_backEnd port_rst recovery_flushAllInsns
    //     recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    //     registerFile_memSrcRegDataA_0 registerFile_memSrcRegDataA_1 registerFile_memSrcRegDataB_0
    //     registerFile_memSrcRegDataB_1
    const bool bubble = in.port_rst || Control::stall(in.ctrl_backEnd) || Control::clear(in.ctrl_backEnd);
    ExecutionInput(in, bubble, q.pipeReg[0], in.registerFile_memSrcRegDataA_0,
                   in.registerFile_memSrcRegDataB_0, in.bypass_memCtrlOut_0, out.port_nextStage_0);
    ExecutionInput(in, bubble, q.pipeReg[1], in.registerFile_memSrcRegDataA_1,
                   in.registerFile_memSrcRegDataB_1, in.bypass_memCtrlOut_1, out.port_nextStage_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      // Synchronous reset clears validity and preserves the stored payload.
      for (unsigned i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i) {
        if (Pipe::valid(q.pipeReg[i])) {
          d.pipeReg.update(i, [](auto& lane) { Pipe::set_valid(lane, false); });
        }
      }
    } else if (!Control::stall(in.ctrl_backEnd)) {
      d.pipeReg.at(0) = in.prev_nextStage_0;
      d.pipeReg.at(1) = in.prev_nextStage_1;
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
static_assert(std::is_same_v<MemoryRegisterReadStage::In, MemoryRegisterReadStage_In> && std::is_same_v<MemoryRegisterReadStage::Out, MemoryRegisterReadStage_Out> && MemoryRegisterReadStage::kFrameV3, "MemoryRegisterReadStage: the generated frame was changed");
