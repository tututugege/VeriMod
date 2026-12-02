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
      using PipeReg = llmcpp::BV<IntegerExecutionStage_io::prev_nextStage_t::W>;
      llmcpp::DArr<PipeReg, rsd_cfg::INT_ISSUE_WIDTH> pipeReg;
      rsd_cfg::uint_for_t<rsd_cfg::INT_ISSUE_WIDTH> valid{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // IntegerExecutionStage and its IntALU/IntAdder and Shifter subtrees.
    // State exposes bypass control; phase 0 executes both lanes and builds writeback.
    // Next state latches register-read outputs on an unstalled edge.
    using Prev = IntegerExecutionStage_io::prev_nextStage_t;
    using Next = IntegerExecutionStage_io::port_nextStage_t;
    using Control = IntegerExecutionStage_io::ctrl_backEnd_t;
    using PReg = IntegerExecutionStage_io::bypass_intDstRegDataOut_t;
    using DataPath = rsd_cfg::uint_for_t<rsd_cfg::DATA_WIDTH>;
    using SignedDataPath = std::make_signed_t<DataPath>;
    using AddrPath = rsd_cfg::uint_for_t<rsd_cfg::ADDR_WIDTH>;
    using PC_Path = rsd_cfg::uint_for_t<rsd_cfg::PC_WIDTH>;

    enum : unsigned { COND_EQ = 0, COND_NE = 1, COND_AL = 2, COND_LT = 4,
                      COND_GE = 5, COND_LTU = 6, COND_GEU = 7 };
    enum : unsigned { AC_ADD = 0, AC_SUB = 1, AC_SLT = 2, AC_SLTU = 3, AC_EOR = 4,
                      AC_ORR = 6, AC_EQZ = 8, AC_NEZ = 9, AC_SH1ADD = 10,
                      AC_SH2ADD = 11, AC_SH3ADD = 12 };
    enum : unsigned { ST_LSL = 0, ST_LSR = 1, ST_ASR = 2, ST_ROR = 3, SOT_REG_SHIFT = 1 };
    enum : unsigned { INT_MOP_TYPE_ALU = 0, INT_MOP_TYPE_SHIFT = 1, INT_MOP_TYPE_BR = 2,
                      INT_MOP_TYPE_RIJ = 3, INT_MOP_TYPE_LPL_CHECK = 4, OOT_REG = 0 };

    // IntegerExecutionStage.sv:21 Evaluate the selected comparison.
    LLMCPP_HELPER bool IsConditionEnabledInt(unsigned cond, DataPath opA, DataPath opB) {
      const SignedDataPath signedOpA = opA, signedOpB = opB;
      switch (cond) {
        case COND_EQ: return opA == opB;
        case COND_NE: return opA != opB;
        case COND_LT: return signedOpA < signedOpB;
        case COND_GE: return signedOpA >= signedOpB;
        case COND_LTU: return opA < opB;
        case COND_GEU: return opA >= opB;
        default: return true;
      }
    }

    // IntALU.sv:104 Integer ALU, including the adder's low DATA_WIDTH bits.
    LLMCPP_HELPER DataPath IntALU(unsigned aluCode, DataPath opA, DataPath opB) {
      switch (aluCode) {
        case AC_EOR: return opA ^ opB;
        case AC_SUB: return opA - opB;
        case AC_ADD: return opA + opB;
        case AC_SLT: return IsConditionEnabledInt(COND_LT, opA, opB);
        case AC_SLTU: return opA < opB;
        case AC_ORR: return opA | opB;
        case AC_SH1ADD: return (opA << 1) + opB;
        case AC_SH2ADD: return (opA << 2) + opB;
        case AC_SH3ADD: return (opA << 3) + opB;
        case AC_EQZ: return opB == 0 ? 0 : opA;
        case AC_NEZ: return opB != 0 ? 0 : opA;
        default: return opA & opB;
      }
    }

    // Shifter.sv:266 Select the amount and compute the data output; carry is unused.
    LLMCPP_HELPER DataPath Shifter(const Q::PipeReg& pipeReg, DataPath opA, DataPath opB) {
      using ShiftImm = rsd::pk::RISCV_IntOperandImmShift;
      const auto shiftIn = Prev::intQueueData_intOpInfo_intSubInfo_shiftIn(pipeReg);
      const auto shiftOperandType = Prev::intQueueData_intOpInfo_intSubInfo_shiftType(pipeReg);
      const unsigned shiftAmount = shiftOperandType == SOT_REG_SHIFT
          ? sv::bits(opB, 0, rsd_cfg::SHIFT_AMOUNT_BIT_SIZE) : ShiftImm::shift(shiftIn);
      const SignedDataPath signedOpA = opA;
      switch (ShiftImm::shiftType(shiftIn)) {
        case ST_LSL: return opA << shiftAmount;
        case ST_LSR: return opA >> shiftAmount;
        case ST_ASR: return signedOpA >> shiftAmount;
        case ST_ROR: return shiftAmount == 0 ? opA
            : (opA >> shiftAmount) | (opA << (rsd_cfg::DATA_WIDTH - shiftAmount));
        default: return opA;
      }
    }

    // MemoryMapTypes.sv:54 Convert between the stored PC and the address datapath.
    LLMCPP_HELPER AddrPath ToAddrFromPC(PC_Path pc) {
      if constexpr (rsd_cfg::PC_WIDTH == rsd_cfg::ADDR_WIDTH) return pc;
      return (sv::bits(pc, rsd_cfg::PC_WIDTH - 1, 1) << (rsd_cfg::ADDR_WIDTH - 1)) |
             sv::bits(pc, 0, rsd_cfg::PC_WIDTH - 1);
    }
    LLMCPP_HELPER PC_Path ToPC_FromAddr(AddrPath addr) {
      if constexpr (rsd_cfg::PC_WIDTH == rsd_cfg::ADDR_WIDTH) return addr;
      return (sv::bits(addr, rsd_cfg::ADDR_WIDTH - 1, 1) << (rsd_cfg::PC_WIDTH - 1)) |
             sv::bits(addr, 0, rsd_cfg::PC_WIDTH - 1);
    }

    // ActiveListIndexTypes.sv:20 Test the circular recovery range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned opPtr) {
      if (!in.recovery_toRecoveryPhase) return false;
      if (in.recovery_flushAllInsns) return true;
      const auto headPtr = in.recovery_flushRangeHeadPtr;
      const auto tailPtr = in.recovery_flushRangeTailPtr;
      return headPtr <= tailPtr ? opPtr >= headPtr && opPtr < tailPtr
                                : opPtr >= headPtr || opPtr < tailPtr;
    }

    // IntegerExecutionStage.sv:180 Select the functional-unit result.
    LLMCPP_HELPER DataPath Execute(const Q::PipeReg& pipeReg, unsigned opType,
                                   AddrPath pc, DataPath opA, DataPath opB, bool isCondEnabled) {
      switch (opType) {
        case INT_MOP_TYPE_ALU:
          return IntALU(Prev::intQueueData_intOpInfo_intSubInfo_aluCode(pipeReg), opA, opB);
        case INT_MOP_TYPE_SHIFT: return Shifter(pipeReg, opA, opB);
        case INT_MOP_TYPE_BR:
        case INT_MOP_TYPE_RIJ: return pc + rsd_cfg::PC_OPERAND_OFFSET;
        default: return isCondEnabled ? opA : opB;
      }
    }

    // IntegerExecutionStage.sv:204 Resolve the branch and compare with its prediction.
    LLMCPP_HELPER bool ResolveBranch(const Q::PipeReg& pipeReg, unsigned opType, unsigned cond,
                                    AddrPath pc, DataPath opA, bool brTaken, bool brValid,
                                    llmcpp::u128& brResult) {
      using Pred = rsd::pk::BranchPred;
      using Result = rsd::pk::BranchResult;
      const auto bPred = Prev::intQueueData_intOpInfo_brSubInfo_bPred(pipeReg);
      const bool predTaken = Pred::predTaken(bPred);
      const bool isJump = opType == INT_MOP_TYPE_RIJ || (opType == INT_MOP_TYPE_BR && cond == COND_AL);
      AddrPath nextAddr = pc + rsd_cfg::INSN_BYTE_WIDTH;
      if (brTaken) {
        // OpFormat.sv:900 Direct branches encode halfword displacements; JALR clears bit 0.
        constexpr AddrPath signBit = AddrPath{1} << (rsd_cfg::BR_DISP_WIDTH - 1);
        const AddrPath brDisp = Prev::intQueueData_intOpInfo_brSubInfo_brDisp(pipeReg);
        const AddrPath disp = (brDisp ^ signBit) - signBit;
        nextAddr = opType == INT_MOP_TYPE_BR ? pc + (disp << 1) : (opA + disp) & ~AddrPath{1};
      }
      const PC_Path nextPC = ToPC_FromAddr(nextAddr);
      const bool predMiss = brValid && (predTaken != brTaken ||
          (brTaken && Pred::predAddr(bPred) != nextPC));
      Result::set_brAddr(brResult, ToPC_FromAddr(pc));
      Result::set_nextAddr(brResult, nextPC);
      Result::set_execTaken(brResult, brTaken);
      Result::set_predTaken(brResult, predTaken);
      Result::set_isCondBr(brResult, !isJump);
      Result::set_mispred(brResult, predMiss);
      Result::set_valid(brResult, brValid);
      Result::set_globalHistory(brResult, Pred::globalHistory(bPred));
      Result::set_phtPrevValue(brResult, Pred::phtPrevValue(bPred));
      return predMiss;
    }

    // IntegerExecutionStage.sv:252 Check the 20-bit LPAD label when ELP is set.
    LLMCPP_HELPER bool LandingPadCheck(const Q::PipeReg& pipeReg, unsigned opType,
                                       DataPath opA, DataPath opB, bool regValid) {
      if (!regValid || opType != INT_MOP_TYPE_LPL_CHECK || !Prev::intQueueData_elp(pipeReg)) return false;
      const auto expectedLabel = sv::bits(opB, 12, 20);
      return expectedLabel != 0 && expectedLabel != sv::bits(opA, 12, 20);
    }

    // IntegerExecutionStage.sv:145,266 Run one lane and pack its writeback output.
    LLMCPP_HELPER void ExecuteLane(const In_0& in, const Q::PipeReg& pipeReg, bool valid,
                                   uint64_t bypassA, uint64_t bypassB, uint64_t& dataOut,
                                   llmcpp::BV<Next::W>& nextStage) {
      const auto fuOpA = Prev::bCtrl_rA_valid(pipeReg) ? bypassA : Prev::operandA(pipeReg);
      const auto fuOpB = Prev::bCtrl_rB_valid(pipeReg) ? bypassB : Prev::operandB(pipeReg);
      const DataPath opA = PReg::data(fuOpA), opB = PReg::data(fuOpB);
      const bool regValid = (Prev::intQueueData_intOpInfo_intSubInfo_operandTypeA(pipeReg) != OOT_REG || PReg::valid(fuOpA)) &&
                            (Prev::intQueueData_intOpInfo_intSubInfo_operandTypeB(pipeReg) != OOT_REG || PReg::valid(fuOpB));
      const unsigned cond = Prev::intQueueData_cond(pipeReg);
      const unsigned opType = Prev::intQueueData_opType(pipeReg);
      const auto pc = ToAddrFromPC(Prev::intQueueData_pc(pipeReg));
      const bool isCondEnabled = IsConditionEnabledInt(cond, opA, opB);
      dataOut = 0;
      PReg::set_valid(dataOut, regValid);
      PReg::set_data(dataOut, Execute(pipeReg, opType, pc, opA, opB, isCondEnabled));

      const bool nextValid = valid && !in.port_rst && !Control::stall(in.ctrl_backEnd) &&
          !Control::clear(in.ctrl_backEnd) && !SelectiveFlushDetector(in, Prev::intQueueData_activeListPtr(pipeReg));
      nextStage = {};
      Next::set_valid(nextStage, nextValid);
      // The writeback payload stays zero when nextStage.valid is clear (don’t-care).
      if (!nextValid) return;
      const bool isBranch = opType == INT_MOP_TYPE_BR || opType == INT_MOP_TYPE_RIJ;
      llmcpp::u128 brResult = 0;
      const bool predMiss = ResolveBranch(pipeReg, opType, cond, pc, opA,
                                           isBranch && isCondEnabled, isBranch && regValid, brResult);
      Next::set_intQueueData(nextStage, Prev::intQueueData(pipeReg));
      Next::set_dataOut(nextStage, dataOut);
      Next::set_brResult(nextStage, brResult);
      Next::set_brMissPred(nextStage, predMiss);
      Next::set_lplCheckFail(nextStage, LandingPadCheck(pipeReg, opType, opA, opB, regValid));
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   bypass_intCtrlIn_0 bypass_intCtrlIn_1
    // IntegerExecutionStage.sv:200 Bypass control comes from the held pipe registers.
    out.bypass_intCtrlIn_0 = Prev::bCtrl(q.pipeReg[0]);
    out.bypass_intCtrlIn_1 = Prev::bCtrl(q.pipeReg[1]);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   bypass_intDstRegDataOut_0 bypass_intDstRegDataOut_1 port_nextStage_0 port_nextStage_1
    //   inputs that become readable at this phase (10):
    //     bypass_intSrcRegDataOutA_0 bypass_intSrcRegDataOutA_1 bypass_intSrcRegDataOutB_0
    //     bypass_intSrcRegDataOutB_1 ctrl_backEnd port_rst recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
    ExecuteLane(in, q.pipeReg[0], q.valid & 1, in.bypass_intSrcRegDataOutA_0,
                in.bypass_intSrcRegDataOutB_0, out.bypass_intDstRegDataOut_0, out.port_nextStage_0);
    ExecuteLane(in, q.pipeReg[1], q.valid & 2, in.bypass_intSrcRegDataOutA_1,
                in.bypass_intSrcRegDataOutB_1, out.bypass_intDstRegDataOut_1, out.port_nextStage_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // IntegerExecutionStage.sv:73 Reset clears only the valid bits, even on stall.
    if (in.port_rst) {
      d.valid = 0;
    } else if (!Control::stall(in.ctrl_backEnd)) {
      d.pipeReg.at(0) = in.prev_nextStage_0;
      d.pipeReg.at(1) = in.prev_nextStage_1;
      d.valid = Prev::valid(in.prev_nextStage_0) | (Prev::valid(in.prev_nextStage_1) << 1);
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
