// IntegerExecutionStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module IntegerExecutionStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/IntegerExecutionStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/IntegerExecutionStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/IntegerExecutionStage_io.h"
struct IntegerExecutionStage {
  using In = IntegerExecutionStage_In; using Out = IntegerExecutionStage_Out; using Care = IntegerExecutionStage_Care; using Out_S = IntegerExecutionStage_Out_S;
  using In_0 = IntegerExecutionStage_In_0; using Out_0 = IntegerExecutionStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      // IntegerExecutionStage.sv:58-85 -- one packed pipeline register per issue lane.
      llmcpp::DArr<llmcpp::BV<240>, rsd_cfg::INT_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // All execution results are combinational; no cross-phase temporaries are needed.
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Model of IntegerExecutionStage and its IntALU/Shifter children. ph_state forwards the registered
    // bypass controls; ph_0 executes both lanes and builds the write-stage payload; ph_next clocks pipeReg.
    enum CondCode : uint8_t {
      COND_EQ = 0, COND_NE = 1, COND_AL = 2, COND_LT = 4,
      COND_GE = 5, COND_LTU = 6, COND_GEU = 7
    };
    enum IntALU_Code : uint8_t {
      AC_ADD = 0, AC_SUB = 1, AC_SLT = 2, AC_SLTU = 3, AC_EOR = 4,
      AC_ORR = 6, AC_AND = 7, AC_EQZ = 8, AC_NEZ = 9,
      AC_SH1ADD = 10, AC_SH2ADD = 11, AC_SH3ADD = 12
    };
    enum ShiftOperandType : uint8_t { SOT_IMM_SHIFT = 0, SOT_REG_SHIFT = 1 };
    enum ShiftType : uint8_t { ST_LSL = 0, ST_LSR = 1, ST_ASR = 2, ST_ROR = 3 };
    enum IntMicroOpSubType : uint8_t {
      INT_MOP_TYPE_ALU = 0, INT_MOP_TYPE_SHIFT = 1, INT_MOP_TYPE_BR = 2,
      INT_MOP_TYPE_RIJ = 3, INT_MOP_TYPE_LPL_CHECK = 4
    };
    enum OpOperandType : uint8_t { OOT_REG = 0 };

    // IntegerExecutionStage.sv:21-48 IsConditionEnabledInt.
    LLMCPP_HELPER bool IsConditionEnabledInt(uint8_t cond, uint32_t opA, uint32_t opB) {
      int32_t signedOpA = opA;
      int32_t signedOpB = opB;
      switch (cond) {
        case COND_EQ:  return opA == opB;
        case COND_NE:  return opA != opB;
        case COND_LT:  return signedOpA < signedOpB;
        case COND_LTU: return opA < opB;
        case COND_GE:  return signedOpA >= signedOpB;
        case COND_GEU: return opA >= opB;
        case COND_AL:  return true;
        default:       return true;
      }
    }

    // ExecUnit/IntALU.sv:105-159 -- the configured Zba and Zicond operations are included.
    LLMCPP_HELPER uint32_t IntALU(uint8_t aluCode, uint32_t opA, uint32_t opB) {
      int32_t signedOpA = opA;
      int32_t signedOpB = opB;
      switch (aluCode) {
        case AC_ADD:    return opA + opB;
        case AC_SUB:    return opA - opB;
        case AC_SLT:    return signedOpA < signedOpB;
        case AC_SLTU:   return opA < opB;
        case AC_EOR:    return opA ^ opB;
        case AC_ORR:    return opA | opB;
        case AC_SH1ADD: return (opA << 1) + opB;
        case AC_SH2ADD: return (opA << 2) + opB;
        case AC_SH3ADD: return (opA << 3) + opB;
        case AC_EQZ:    return opB == 0 ? 0 : opA;
        case AC_NEZ:    return opB != 0 ? 0 : opA;
        case AC_AND:
        default:        return opA & opB;
      }
    }

    // ExecUnit/Shifter.sv:264-407 -- unified shifter result (its carry is unused here).
    LLMCPP_HELPER uint32_t Shifter(uint8_t shiftOperandType, uint8_t shiftType,
                                   uint8_t immShiftAmount, uint8_t regShiftAmount,
                                   uint32_t dataIn) {
      const uint8_t shiftAmount = shiftOperandType == SOT_REG_SHIFT ?
                                  regShiftAmount : immShiftAmount;
      switch (shiftType) {
        case ST_LSR: return dataIn >> shiftAmount;
        case ST_ASR: {
          int32_t signedData = dataIn;
          return signedData >> shiftAmount;
        }
        case ST_ROR:
          return shiftAmount == 0 ? dataIn :
                 ((dataIn >> shiftAmount) | (dataIn << (rsd_cfg::DATA_WIDTH - shiftAmount)));
        case ST_LSL:
        default:     return dataIn << shiftAmount;
      }
    }

    // Config/MemoryMapTypes.sv:54-69 PC/address conversions, including narrow-PC configurations.
    LLMCPP_HELPER uint32_t ToAddrFromPC(uint32_t pc) {
      if constexpr (rsd_cfg::PC_WIDTH == rsd_cfg::ADDR_WIDTH) return pc;
      else {
        const uint32_t lowMask = (uint32_t{1} << (rsd_cfg::PC_WIDTH - 1)) - 1;
        const uint32_t high = (pc >> (rsd_cfg::PC_WIDTH - 1)) & 1;
        return (high << (rsd_cfg::ADDR_WIDTH - 1)) | (pc & lowMask);
      }
    }
    LLMCPP_HELPER uint32_t ToPC_FromAddr(uint32_t addr) {
      if constexpr (rsd_cfg::PC_WIDTH == rsd_cfg::ADDR_WIDTH) return addr;
      else {
        const uint32_t lowMask = (uint32_t{1} << (rsd_cfg::PC_WIDTH - 1)) - 1;
        const uint32_t high = (addr >> (rsd_cfg::ADDR_WIDTH - 1)) & 1;
        return (high << (rsd_cfg::PC_WIDTH - 1)) | (addr & lowMask);
      }
    }

    // Decoder/OpFormat.sv:900-932 branch and register-indirect target calculations.
    LLMCPP_HELPER uint32_t ExtendJALR_Target(uint32_t brDisp) {
      const uint32_t sign = uint32_t{1} << (rsd_cfg::BR_DISP_WIDTH - 1);
      const uint32_t dispMask = (uint32_t{1} << rsd_cfg::BR_DISP_WIDTH) - 1;
      return (brDisp & sign) ? (brDisp | ~dispMask) : brDisp;
    }
    LLMCPP_HELPER uint32_t ExtendBranchDisplacement(uint32_t brDisp) {
      return ExtendJALR_Target(brDisp) << 1;
    }
    LLMCPP_HELPER uint32_t AddJALR_TargetOffset(uint32_t data, uint32_t brDisp) {
      return (data + ExtendJALR_Target(brDisp)) & ~uint32_t{1};
    }

    // RenameLogic/ActiveListIndexTypes.sv:20-58 SelectiveFlushDetector.
    LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                               uint8_t tailPtr, bool flushAllInsns,
                                               uint8_t opPtr) {
      if (!detectRange) return false;
      if (flushAllInsns) return true;
      if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
      return opPtr >= headPtr || opPtr < tailPtr;
    }

    // IntegerExecutionStage.sv:147-287 -- operands, execution, bypass, branch, LPAD and nextStage.
    LLMCPP_HELPER void executeLane(const In_0& in, const llmcpp::BV<240>& pipeReg,
                                   uint64_t srcRegDataOutA, uint64_t srcRegDataOutB,
                                   uint64_t& intDstRegDataOut,
                                   llmcpp::BV<269>& nextStage) {
      using Pipe = IntegerExecutionStage_io::prev_nextStage_t;
      using PReg = IntegerExecutionStage_io::bypass_intDstRegDataOut_t;
      using Next = IntegerExecutionStage_io::port_nextStage_t;
      using ShiftIn = rsd::pk::RISCV_IntOperandImmShift;

      const uint8_t opType = Pipe::intQueueData_opType(pipeReg);
      const uint8_t cond = Pipe::intQueueData_cond(pipeReg);
      const uint32_t pc = ToAddrFromPC(Pipe::intQueueData_pc(pipeReg));
      const bool flush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
          in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
          in.recovery_flushAllInsns, Pipe::intQueueData_activeListPtr(pipeReg));

      const uint64_t fuOpA = Pipe::bCtrl_rA_valid(pipeReg) ? srcRegDataOutA : Pipe::operandA(pipeReg);
      const uint64_t fuOpB = Pipe::bCtrl_rB_valid(pipeReg) ? srcRegDataOutB : Pipe::operandB(pipeReg);
      const uint32_t opA = PReg::data(fuOpA);
      const uint32_t opB = PReg::data(fuOpB);
      const bool isCondEnabled = IsConditionEnabledInt(cond, opA, opB);

      const uint8_t aluCode = Pipe::intQueueData_intOpInfo_intSubInfo_aluCode(pipeReg);
      const uint8_t shiftOperandType = Pipe::intQueueData_intOpInfo_intSubInfo_shiftType(pipeReg);
      const uint32_t shiftIn = Pipe::intQueueData_intOpInfo_intSubInfo_shiftIn(pipeReg);
      const uint8_t regShiftAmount = sv::bits(opB, 0, rsd_cfg::SHIFT_AMOUNT_BIT_SIZE);
      const uint32_t aluDataOut = IntALU(aluCode, opA, opB);
      const uint32_t shiftDataOut = Shifter(shiftOperandType, ShiftIn::shiftType(shiftIn),
          ShiftIn::shift(shiftIn), regShiftAmount, opA);

      uint32_t data = isCondEnabled ? opA : opB;
      if (opType == INT_MOP_TYPE_ALU) data = aluDataOut;
      else if (opType == INT_MOP_TYPE_SHIFT) data = shiftDataOut;
      else if (opType == INT_MOP_TYPE_BR || opType == INT_MOP_TYPE_RIJ)
        data = pc + rsd_cfg::PC_OPERAND_OFFSET;

      const bool regValid =
          (Pipe::intQueueData_intOpInfo_intSubInfo_operandTypeA(pipeReg) != OOT_REG || PReg::valid(fuOpA)) &&
          (Pipe::intQueueData_intOpInfo_intSubInfo_operandTypeB(pipeReg) != OOT_REG || PReg::valid(fuOpB));
      uint64_t dataOut = 0;
      PReg::set_data(dataOut, data);
      PReg::set_valid(dataOut, regValid);
      intDstRegDataOut = dataOut;

      const bool isBranch = opType == INT_MOP_TYPE_BR || opType == INT_MOP_TYPE_RIJ;
      const bool isJump = (opType == INT_MOP_TYPE_BR && cond == COND_AL) || opType == INT_MOP_TYPE_RIJ;
      const bool brTaken = Pipe::valid(pipeReg) && isBranch && isCondEnabled;
      const uint32_t brDisp = Pipe::intQueueData_intOpInfo_brSubInfo_brDisp(pipeReg);
      uint32_t nextAddr = pc + rsd_cfg::INSN_BYTE_WIDTH;
      if (brTaken) {
        const uint32_t target = opType == INT_MOP_TYPE_BR ?
            pc + ExtendBranchDisplacement(brDisp) : AddJALR_TargetOffset(opA, brDisp);
        nextAddr = ToPC_FromAddr(target);
      }
      const bool predTaken = Pipe::intQueueData_intOpInfo_brSubInfo_bPred_predTaken(pipeReg);
      const uint32_t predAddr = Pipe::intQueueData_intOpInfo_brSubInfo_bPred_predAddr(pipeReg);
      const bool brValid = isBranch && Pipe::valid(pipeReg) && regValid;
      const bool predMiss = brValid && ((predTaken != brTaken) ||
                                        (brTaken && predAddr != nextAddr));
      const bool lplCheckFail = Pipe::valid(pipeReg) && regValid &&
          Pipe::intQueueData_elp(pipeReg) && opType == INT_MOP_TYPE_LPL_CHECK &&
          (opB >> 12) != 0 && (opB >> 12) != (opA >> 12);

      nextStage = llmcpp::BV<269>{};
      Next::set_intQueueData(nextStage, Pipe::intQueueData(pipeReg));
      Next::set_dataOut(nextStage, dataOut);
      Next::set_valid(nextStage,
          IntegerExecutionStage_io::ctrl_backEnd_t::stall(in.ctrl_backEnd) ||
          IntegerExecutionStage_io::ctrl_backEnd_t::clear(in.ctrl_backEnd) ||
          in.port_rst || flush ? false : Pipe::valid(pipeReg));
      Next::set_brResult_brAddr(nextStage, ToPC_FromAddr(pc));
      Next::set_brResult_nextAddr(nextStage, nextAddr);
      Next::set_brResult_execTaken(nextStage, brTaken);
      Next::set_brResult_predTaken(nextStage, predTaken);
      Next::set_brResult_isCondBr(nextStage, !isJump);
      Next::set_brResult_mispred(nextStage, predMiss);
      Next::set_brResult_valid(nextStage, brValid);
      Next::set_brResult_globalHistory(nextStage,
          Pipe::intQueueData_intOpInfo_brSubInfo_bPred_globalHistory(pipeReg));
      Next::set_brResult_phtPrevValue(nextStage,
          Pipe::intQueueData_intOpInfo_brSubInfo_bPred_phtPrevValue(pipeReg));
      Next::set_brMissPred(nextStage, predMiss);
      Next::set_lplCheckFail(nextStage, lplCheckFail);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   bypass_intCtrlIn_0 bypass_intCtrlIn_1
    using Pipe = IntegerExecutionStage_io::prev_nextStage_t;
    out.bypass_intCtrlIn_0 = Pipe::bCtrl(q.pipeReg[0]);
    out.bypass_intCtrlIn_1 = Pipe::bCtrl(q.pipeReg[1]);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   bypass_intDstRegDataOut_0 bypass_intDstRegDataOut_1 port_nextStage_0 port_nextStage_1
    //   inputs that become readable at this phase (10):
    //     bypass_intSrcRegDataOutA_0 bypass_intSrcRegDataOutA_1 bypass_intSrcRegDataOutB_0
    //     bypass_intSrcRegDataOutB_1 ctrl_backEnd port_rst recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
    executeLane(in, q.pipeReg[0], in.bypass_intSrcRegDataOutA_0, in.bypass_intSrcRegDataOutB_0,
                out.bypass_intDstRegDataOut_0, out.port_nextStage_0);
    executeLane(in, q.pipeReg[1], in.bypass_intSrcRegDataOutA_1, in.bypass_intSrcRegDataOutB_1,
                out.bypass_intDstRegDataOut_1, out.port_nextStage_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // IntegerExecutionStage.sv:73-85 -- synchronous reset has priority over the back-end stall.
    using Pipe = IntegerExecutionStage_io::prev_nextStage_t;
    if (in.port_rst) {
      for (unsigned i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; ++i)
        Pipe::set_valid(d.pipeReg.at(i), false);
    } else if (!IntegerExecutionStage_io::ctrl_backEnd_t::stall(in.ctrl_backEnd)) {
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
static_assert(std::is_same_v<IntegerExecutionStage::In, IntegerExecutionStage_In> && std::is_same_v<IntegerExecutionStage::Out, IntegerExecutionStage_Out> && IntegerExecutionStage::kFrameV3, "IntegerExecutionStage: the generated frame was changed");
