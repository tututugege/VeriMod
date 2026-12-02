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
    using Pipe = MemoryRegisterReadStage_io::prev_nextStage_t;
    using PipeBits = llmcpp::BV<Pipe::W>;
    llmcpp::DArr<PipeBits, rsd_cfg::MEM_ISSUE_WIDTH> pipeReg;
    rsd_cfg::uint_for_t<rsd_cfg::MEM_ISSUE_WIDTH> valid{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    struct OperandTypes {
      uint8_t operandTypeA{}, operandTypeB{};
    };
    OperandTypes memOpInfo[rsd_cfg::MEM_ISSUE_WIDTH];
    bool stall{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // MemoryRegisterReadStage.sv: state drives register-file and bypass requests;
    // ph_0 assembles execution inputs, and ph_next latches the issue-stage inputs.
    using Pipe = Q::Pipe;
    using Next = MemoryRegisterReadStage_io::port_nextStage_t;
    using NextBits = llmcpp::BV<Next::W>;
    using PReg = MemoryRegisterReadStage_io::registerFile_memSrcRegDataA_t;
    using Control = MemoryRegisterReadStage_io::ctrl_backEnd_t;
    enum : uint8_t { OOT_REG = 0, OOT_IMM = 1, OOT_PC = 2 };

    // MemoryRegisterReadStage.sv:22 Select the operand. Memory immediates are zero here;
    // the execution stage applies the address displacement.
    LLMCPP_HELPER uint64_t SelectOperand(uint8_t opType, uint64_t regV, uint64_t pcV) {
      if (opType == OOT_REG) return regV;
      if (opType == OOT_IMM) PReg::set_data(regV, 0);
      if (opType == OOT_PC) PReg::set_data(regV, pcV);
      PReg::set_valid(regV, true);
      return regV;
    }

    // MemoryRegisterReadStage.sv:102 Export the source register numbers to both consumers.
    LLMCPP_HELPER void registerFileRequests(const Q::PipeBits& pipeReg,
                                          auto& srcA, auto& srcB,
                                          auto& bypassSrcA, auto& bypassSrcB) {
      bypassSrcA = srcA = Pipe::memQueueData_opSrc_phySrcRegNumA(pipeReg);
      bypassSrcB = srcB = Pipe::memQueueData_opSrc_phySrcRegNumB(pipeReg);
    }

    // MemoryRegisterReadStage.sv:110 Only the bypass write enable depends on lane validity.
    LLMCPP_HELPER void bypassRequests(const Q::PipeBits& pipeReg, bool valid,
                                      Tmp::OperandTypes& memOpInfo,
                                      auto& dst, auto& writeReg, auto& readRegA, auto& readRegB) {
      memOpInfo.operandTypeA = Pipe::memQueueData_memOpInfo_operandTypeA(pipeReg);
      memOpInfo.operandTypeB = Pipe::memQueueData_memOpInfo_operandTypeB(pipeReg);
      dst = Pipe::memQueueData_opDst_phyDstRegNum(pipeReg);
      writeReg = valid && Pipe::memQueueData_opDst_writeReg(pipeReg);
      readRegA = memOpInfo.operandTypeA == OOT_REG;
      readRegB = memOpInfo.operandTypeB == OOT_REG;
    }

    // ActiveListIndexTypes.sv:20 The recovery interval is [head, tail) on the ring.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned opPtr) {
      if (!in.recovery_toRecoveryPhase) return false;
      if (in.recovery_flushAllInsns) return true;
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      return head <= tail ? opPtr >= head && opPtr < tail : opPtr >= head || opPtr < tail;
    }

    // MemoryRegisterReadStage.sv:142 Build the execution packet. Replay follows the
    // latched valid bit, not the outgoing valid bit after stall, clear, reset and flush.
    LLMCPP_HELPER void executionPacket(const In_0& in, const Q::PipeBits& pipeReg,
                                       const Tmp::OperandTypes& memOpInfo,
                                       bool valid, bool blocked,
                                       uint64_t regA, uint64_t regB, uint64_t bCtrl,
                                       NextBits& nextStage) {
      nextStage = {};
      Next::set_valid(nextStage, valid && !blocked &&
        !SelectiveFlushDetector(in, Pipe::memQueueData_activeListPtr(pipeReg)));
      Next::set_memQueueData(nextStage, Pipe::memQueueData(pipeReg));
      const auto pc = Pipe::memQueueData_pc(pipeReg);
      Next::set_operandA(nextStage, SelectOperand(memOpInfo.operandTypeA, regA, pc));
      Next::set_operandB(nextStage, SelectOperand(memOpInfo.operandTypeB, regB, pc));
      Next::set_bCtrl(nextStage, bCtrl);
      Next::set_replay(nextStage, valid && Pipe::replay(pipeReg));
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
    registerFileRequests(q.pipeReg[0], out.registerFile_memSrcRegNumA_0,
                         out.registerFile_memSrcRegNumB_0, out.bypass_memPhySrcRegNumA_0,
                         out.bypass_memPhySrcRegNumB_0);
    registerFileRequests(q.pipeReg[1], out.registerFile_memSrcRegNumA_1,
                         out.registerFile_memSrcRegNumB_1, out.bypass_memPhySrcRegNumA_1,
                         out.bypass_memPhySrcRegNumB_1);
    bypassRequests(q.pipeReg[0], q.valid & (1ull << 0), t.memOpInfo[0],
                   out.bypass_memPhyDstRegNum_0, out.bypass_memWriteReg_0,
                   out.bypass_memReadRegA_0, out.bypass_memReadRegB_0);
    bypassRequests(q.pipeReg[1], q.valid & (1ull << 1), t.memOpInfo[1],
                   out.bypass_memPhyDstRegNum_1, out.bypass_memWriteReg_1,
                   out.bypass_memReadRegA_1, out.bypass_memReadRegB_1);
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
    t.stall = Control::stall(in.ctrl_backEnd);
    const bool blocked = t.stall || Control::clear(in.ctrl_backEnd) || in.port_rst;
    executionPacket(in, q.pipeReg[0], t.memOpInfo[0], q.valid & (1ull << 0), blocked,
                    in.registerFile_memSrcRegDataA_0, in.registerFile_memSrcRegDataB_0,
                    in.bypass_memCtrlOut_0, out.port_nextStage_0);
    executionPacket(in, q.pipeReg[1], t.memOpInfo[1], q.valid & (1ull << 1), blocked,
                    in.registerFile_memSrcRegDataA_1, in.registerFile_memSrcRegDataB_1,
                    in.bypass_memCtrlOut_1, out.port_nextStage_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // MemoryRegisterReadStage.sv:61 Reset clears only validity; stall holds both lanes.
    if (in.port_rst) {
      d.valid = 0;
    } else if (!t.stall) {
      d.pipeReg.at(0) = in.prev_nextStage_0;
      d.pipeReg.at(1) = in.prev_nextStage_1;
      d.valid = (Pipe::valid(in.prev_nextStage_0) << 0) |
                (Pipe::valid(in.prev_nextStage_1) << 1);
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
