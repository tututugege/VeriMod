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
      using PipeRegBits = std::decay_t<decltype(In::prev_nextStage_0)>;
      llmcpp::DArr<PipeRegBits, rsd_cfg::INT_ISSUE_WIDTH> pipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint8_t operandTypeA[rsd_cfg::INT_ISSUE_WIDTH];
      uint8_t operandTypeB[rsd_cfg::INT_ISSUE_WIDTH];
      bool stall;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // IntegerRegisterReadStage.sv: state drives register-file and bypass requests;
    // ph_0 selects operands and forms the execution latch; ph_next clocks pipeReg.
    using PipeReg = IntegerRegisterReadStage_io::prev_nextStage_t;
    using NextStage = IntegerRegisterReadStage_io::port_nextStage_t;
    using RegData = IntegerRegisterReadStage_io::registerFile_intSrcRegDataA_t;
    using Control = IntegerRegisterReadStage_io::ctrl_backEnd_t;
    using DataPath = rsd_cfg::uint_for_t<rsd_cfg::DATA_WIDTH>;
    using AddrPath = rsd_cfg::uint_for_t<rsd_cfg::ADDR_WIDTH>;
    using PC_Path = rsd_cfg::uint_for_t<rsd_cfg::PC_WIDTH>;
    using OperandBits = rsd_cfg::uint_for_t<RegData::W>;
    using BypassBits = rsd_cfg::uint_for_t<IntegerRegisterReadStage_io::bypass_intCtrlOut_t::W>;
    enum : uint8_t { OOT_REG = 0, OOT_IMM = 1, OOT_PC = 2, RISCV_IMM_U = 3 };

    // IntegerRegisterReadStage.sv:23 Decode the packed RISC-V immediate.
    LLMCPP_HELPER DataPath RISCV_OpImm(uint32_t shiftIn) {
      using ImmShift = rsd::pk::RISCV_IntOperandImmShift;
      const DataPath imm = ImmShift::imm(shiftIn);
      if (ImmShift::immType(shiftIn) == RISCV_IMM_U) return imm << 12;
      constexpr DataPath sign = DataPath{1} << 19;
      return (imm ^ sign) - sign;
    }

    // IntegerRegisterReadStage.sv:46 Mux the operand and carry the register valid only for OOT_REG.
    LLMCPP_HELPER OperandBits SelectOperandIntReg(uint8_t opType, OperandBits regV,
                                                 DataPath immV, AddrPath pcV) {
      if (opType == OOT_REG) return regV;
      const DataPath data = opType == OOT_IMM ? immV :
                            opType == OOT_PC ? pcV : RegData::data(regV);
      RegData::set_data(regV, data);
      RegData::set_valid(regV, true);
      return regV;
    }

    // IntegerRegisterReadStage.sv:85 Synchronous reset invalidates the stored lanes,
    // but deliberately leaves their payloads available to the state outputs.
    LLMCPP_HELPER void latchPipeReg(const In& in, const Tmp& t, D& d) {
      if (in.port_rst) {
        for (int lane = 0; lane < rsd_cfg::INT_ISSUE_WIDTH; ++lane)
          PipeReg::set_valid(d.pipeReg.at(lane), false);
      } else if (!t.stall) {
        d.pipeReg.at(0) = in.prev_nextStage_0;
        d.pipeReg.at(1) = in.prev_nextStage_1;
      }
    }

    // Config/MemoryMapTypes.sv:54 Restore the address tag if PCs are compressed.
    LLMCPP_HELPER AddrPath ToAddrFromPC(PC_Path pc) {
      if constexpr (rsd_cfg::PC_TAG == 0) return pc;
      return (sv::bits(pc, rsd_cfg::PC_WIDTH - 1, 1) << (rsd_cfg::ADDR_WIDTH - 1)) |
             sv::bits(pc, 0, rsd_cfg::PC_WIDTH - 1);
    }

    // IntegerRegisterReadStage.sv:124 Both consumers use the same physical source tags.
    LLMCPP_HELPER void readRequests(const Q::PipeRegBits& pipeReg,
                                    uint8_t& operandTypeA, uint8_t& operandTypeB,
                                    auto& srcA, auto& srcB, auto& dst,
                                    auto& readA, auto& readB, auto& writeReg) {
      srcA = PipeReg::intQueueData_opSrc_phySrcRegNumA(pipeReg);
      srcB = PipeReg::intQueueData_opSrc_phySrcRegNumB(pipeReg);
      dst = PipeReg::intQueueData_opDst_phyDstRegNum(pipeReg);
      operandTypeA = PipeReg::intQueueData_intOpInfo_intSubInfo_operandTypeA(pipeReg);
      operandTypeB = PipeReg::intQueueData_intOpInfo_intSubInfo_operandTypeB(pipeReg);
      readA = operandTypeA == OOT_REG;
      readB = operandTypeB == OOT_REG;
      writeReg = PipeReg::valid(pipeReg) && PipeReg::intQueueData_opDst_writeReg(pipeReg);
    }

    // RenameLogic/ActiveListIndexTypes.sv:20 Test the circular, tail-exclusive recovery range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned opPtr) {
      if (!in.recovery_toRecoveryPhase) return false;
      if (in.recovery_flushAllInsns) return true;
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      return tail >= head ? opPtr >= head && opPtr < tail : opPtr >= head || opPtr < tail;
    }

    // IntegerRegisterReadStage.sv:143 Select both operands and forward payload and bypass control.
    LLMCPP_HELPER void prepareNextStage(const In_0& in, const Q::PipeRegBits& pipeReg,
                                        const Tmp& t, int lane, bool clear,
                                        OperandBits regA, OperandBits regB, BypassBits bCtrl,
                                        decltype(Out_0::port_nextStage_0)& nextStage) {
      const auto opTypeA = t.operandTypeA[lane];
      const auto opTypeB = t.operandTypeB[lane];
      const DataPath immOut = (opTypeA == OOT_IMM || opTypeB == OOT_IMM)
          ? RISCV_OpImm(PipeReg::intQueueData_intOpInfo_intSubInfo_shiftIn(pipeReg)) : 0;
      const AddrPath pc = ToAddrFromPC(PipeReg::intQueueData_pc(pipeReg));
      const bool valid = PipeReg::valid(pipeReg) && !t.stall && !clear && !in.port_rst &&
                         !SelectiveFlushDetector(in, PipeReg::intQueueData_activeListPtr(pipeReg));
      nextStage = {};
      NextStage::set_valid(nextStage, valid);
      NextStage::set_intQueueData(nextStage, PipeReg::intQueueData(pipeReg));
      NextStage::set_operandA(nextStage, SelectOperandIntReg(opTypeA, regA, immOut, pc));
      NextStage::set_operandB(nextStage, SelectOperandIntReg(opTypeB, regB, immOut, pc));
      NextStage::set_bCtrl(nextStage, bCtrl);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 16 outputs:
    //   bypass_intPhyDstRegNum_0 bypass_intPhyDstRegNum_1 bypass_intPhySrcRegNumA_0 bypass_intPhySrcRegNumA_1
    //   bypass_intPhySrcRegNumB_0 bypass_intPhySrcRegNumB_1 bypass_intReadRegA_0 bypass_intReadRegA_1
    //   bypass_intReadRegB_0 bypass_intReadRegB_1 bypass_intWriteReg_0 bypass_intWriteReg_1
    //   registerFile_intSrcRegNumA_0 registerFile_intSrcRegNumA_1 registerFile_intSrcRegNumB_0
    //   registerFile_intSrcRegNumB_1
    readRequests(q.pipeReg[0], t.operandTypeA[0], t.operandTypeB[0],
                 out.bypass_intPhySrcRegNumA_0, out.bypass_intPhySrcRegNumB_0,
                 out.bypass_intPhyDstRegNum_0, out.bypass_intReadRegA_0,
                 out.bypass_intReadRegB_0, out.bypass_intWriteReg_0);
    readRequests(q.pipeReg[1], t.operandTypeA[1], t.operandTypeB[1],
                 out.bypass_intPhySrcRegNumA_1, out.bypass_intPhySrcRegNumB_1,
                 out.bypass_intPhyDstRegNum_1, out.bypass_intReadRegA_1,
                 out.bypass_intReadRegB_1, out.bypass_intWriteReg_1);
    out.registerFile_intSrcRegNumA_0 = out.bypass_intPhySrcRegNumA_0;
    out.registerFile_intSrcRegNumB_0 = out.bypass_intPhySrcRegNumB_0;
    out.registerFile_intSrcRegNumA_1 = out.bypass_intPhySrcRegNumA_1;
    out.registerFile_intSrcRegNumB_1 = out.bypass_intPhySrcRegNumB_1;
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
    t.stall = Control::stall(in.ctrl_backEnd);
    const bool clear = Control::clear(in.ctrl_backEnd);
    prepareNextStage(in, q.pipeReg[0], t, 0, clear,
                     in.registerFile_intSrcRegDataA_0, in.registerFile_intSrcRegDataB_0,
                     in.bypass_intCtrlOut_0, out.port_nextStage_0);
    prepareNextStage(in, q.pipeReg[1], t, 1, clear,
                     in.registerFile_intSrcRegDataA_1, in.registerFile_intSrcRegDataB_1,
                     in.bypass_intCtrlOut_1, out.port_nextStage_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    latchPipeReg(in, t, d);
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
