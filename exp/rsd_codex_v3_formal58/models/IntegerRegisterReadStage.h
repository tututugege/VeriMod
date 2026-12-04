// IntegerRegisterReadStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module IntegerRegisterReadStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/IntegerRegisterReadStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/IntegerRegisterReadStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/IntegerRegisterReadStage_io.h"
struct IntegerRegisterReadStage {
  using In = IntegerRegisterReadStage_In; using Out = IntegerRegisterReadStage_Out; using Care = IntegerRegisterReadStage_Care; using Out_S = IntegerRegisterReadStage_Out_S;
  using In_0 = IntegerRegisterReadStage_In_0; using Out_0 = IntegerRegisterReadStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using PipeReg = llmcpp::BV<IntegerRegisterReadStage_io::prev_nextStage_t::W>;
      llmcpp::DArr<PipeReg, rsd_cfg::INT_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // IntegerRegisterReadStage drives register and bypass requests in ph_state,
    // assembles execution operands in ph_0, and latches issue data in ph_next.
    using Prev = IntegerRegisterReadStage_io::prev_nextStage_t;
    using Next = IntegerRegisterReadStage_io::port_nextStage_t;
    using Ctrl = IntegerRegisterReadStage_io::ctrl_backEnd_t;
    using PRegData = IntegerRegisterReadStage_io::registerFile_intSrcRegDataA_t;
    enum : uint8_t { OOT_REG = 0, OOT_IMM = 1, OOT_PC = 2, RISCV_IMM_U = 3 };

    // IntegerRegisterReadStage.sv:23 Decode the immediate.
    LLMCPP_HELPER uint32_t RISCV_OpImm(uint32_t shiftIn) {
      using Imm = rsd::pk::RISCV_IntOperandImmShift;
      const uint32_t imm = Imm::imm(shiftIn);
      constexpr uint32_t sign = 1u << 19;
      return Imm::immType(shiftIn) == RISCV_IMM_U ? imm << 12 : (imm ^ sign) - sign;
    }

    // IntegerRegisterReadStage.sv:45 Select operand data and its validity.
    LLMCPP_HELPER uint64_t SelectOperandIntReg(
        uint8_t opType, uint64_t regV, uint32_t immV, uint32_t pcV) {
      if (opType == OOT_REG) return regV;
      PRegData::set_valid(regV, true);
      if (opType == OOT_IMM) PRegData::set_data(regV, immV);
      if (opType == OOT_PC) PRegData::set_data(regV, pcV);
      return regV;
    }

    // ActiveListIndexTypes.sv:20 Check the half-open recovery range with wraparound.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned opPtr) {
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      const bool inRange = head <= tail ? opPtr >= head && opPtr < tail
                                       : opPtr >= head || opPtr < tail;
      return in.recovery_toRecoveryPhase && (in.recovery_flushAllInsns || inRange);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 16 outputs:
    //   bypass_intPhyDstRegNum_0 bypass_intPhyDstRegNum_1 bypass_intPhySrcRegNumA_0 bypass_intPhySrcRegNumA_1
    //   bypass_intPhySrcRegNumB_0 bypass_intPhySrcRegNumB_1 bypass_intReadRegA_0 bypass_intReadRegA_1
    //   bypass_intReadRegB_0 bypass_intReadRegB_1 bypass_intWriteReg_0 bypass_intWriteReg_1
    //   registerFile_intSrcRegNumA_0 registerFile_intSrcRegNumA_1 registerFile_intSrcRegNumB_0
    //   registerFile_intSrcRegNumB_1
    // IntegerRegisterReadStage.sv:116 Drive register-file addresses and bypass requests.
    const auto driveRequests = [](const Q::PipeReg& entry, uint8_t& regA, uint8_t& regB,
                                  uint8_t& srcA, uint8_t& srcB, uint8_t& dst,
                                  uint8_t& readA, uint8_t& readB, uint8_t& write) {
      regA = srcA = Prev::intQueueData_opSrc_phySrcRegNumA(entry);
      regB = srcB = Prev::intQueueData_opSrc_phySrcRegNumB(entry);
      dst = Prev::intQueueData_opDst_phyDstRegNum(entry);
      readA = Prev::intQueueData_intOpInfo_intSubInfo_operandTypeA(entry) == OOT_REG;
      readB = Prev::intQueueData_intOpInfo_intSubInfo_operandTypeB(entry) == OOT_REG;
      write = Prev::intQueueData_opDst_writeReg(entry) && Prev::valid(entry);
    };
    driveRequests(q.pipeReg[0], out.registerFile_intSrcRegNumA_0, out.registerFile_intSrcRegNumB_0,
                  out.bypass_intPhySrcRegNumA_0, out.bypass_intPhySrcRegNumB_0,
                  out.bypass_intPhyDstRegNum_0, out.bypass_intReadRegA_0,
                  out.bypass_intReadRegB_0, out.bypass_intWriteReg_0);
    driveRequests(q.pipeReg[1], out.registerFile_intSrcRegNumA_1, out.registerFile_intSrcRegNumB_1,
                  out.bypass_intPhySrcRegNumA_1, out.bypass_intPhySrcRegNumB_1,
                  out.bypass_intPhyDstRegNum_1, out.bypass_intReadRegA_1,
                  out.bypass_intReadRegB_1, out.bypass_intWriteReg_1);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   port_nextStage_0 port_nextStage_1
    //   inputs that become readable at this phase (13):
    //     bypass_intCtrlOut_0 bypass_intCtrlOut_1 bypass_rst ctrl_backEnd port_rst recovery_flushAllInsns
    //     recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    //     registerFile_intSrcRegDataA_0 registerFile_intSrcRegDataA_1 registerFile_intSrcRegDataB_0
    //     registerFile_intSrcRegDataB_1
    // IntegerRegisterReadStage.sv:140 Assemble each execution-stage entry.
    const bool suppressValid = in.port_rst || Ctrl::stall(in.ctrl_backEnd)
                                           || Ctrl::clear(in.ctrl_backEnd);
    const auto driveNextStage = [&](const Q::PipeReg& entry, uint64_t regA, uint64_t regB,
                                   uint32_t bCtrl, auto& nextStage) {
      const auto imm = RISCV_OpImm(Prev::intQueueData_intOpInfo_intSubInfo_shiftIn(entry));
      constexpr auto pcSign = 1u << (rsd_cfg::PC_WIDTH - 1);
      const auto packedPC = Prev::intQueueData_pc(entry);
      const auto pc = (packedPC & (pcSign - 1))
                    | ((packedPC & pcSign) << (rsd_cfg::ADDR_WIDTH - rsd_cfg::PC_WIDTH));
      const auto typeA = Prev::intQueueData_intOpInfo_intSubInfo_operandTypeA(entry);
      const auto typeB = Prev::intQueueData_intOpInfo_intSubInfo_operandTypeB(entry);
      const bool flush = SelectiveFlushDetector(in, Prev::intQueueData_activeListPtr(entry));

      nextStage = {};
      Next::set_valid(nextStage, Prev::valid(entry) && !suppressValid && !flush);
      Next::set_intQueueData(nextStage, Prev::intQueueData(entry));
      Next::set_operandA(nextStage, SelectOperandIntReg(typeA, regA, imm, pc));
      Next::set_operandB(nextStage, SelectOperandIntReg(typeB, regB, imm, pc));
      Next::set_bCtrl(nextStage, bCtrl);
    };
    driveNextStage(q.pipeReg[0], in.registerFile_intSrcRegDataA_0,
                   in.registerFile_intSrcRegDataB_0, in.bypass_intCtrlOut_0, out.port_nextStage_0);
    driveNextStage(q.pipeReg[1], in.registerFile_intSrcRegDataA_1,
                   in.registerFile_intSrcRegDataB_1, in.bypass_intCtrlOut_1, out.port_nextStage_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      // Synchronous reset clears valid while retaining the registered payload.
      for (unsigned i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; ++i) {
        if (Prev::valid(q.pipeReg[i])) {
          d.pipeReg.update(i, [](auto& entry) { Prev::set_valid(entry, false); });
        }
      }
    } else if (!Ctrl::stall(in.ctrl_backEnd)) {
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
static_assert(std::is_same_v<IntegerRegisterReadStage::In, IntegerRegisterReadStage_In> && std::is_same_v<IntegerRegisterReadStage::Out, IntegerRegisterReadStage_Out> && IntegerRegisterReadStage::kFrameV3, "IntegerRegisterReadStage: the generated frame was changed");
