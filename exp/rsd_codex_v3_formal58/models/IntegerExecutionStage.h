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
      llmcpp::DArr<llmcpp::BV<IntegerExecutionStage_io::prev_nextStage_t::W>,
                   rsd_cfg::INT_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // IntegerExecutionStage, IntALU and Shifter. The state phase exposes bypass
    // control, phase 0 executes both lanes, and ph_next updates the pipeline.
    using Pipe = IntegerExecutionStage_io::prev_nextStage_t;
    using Next = IntegerExecutionStage_io::port_nextStage_t;
    using PRegData = IntegerExecutionStage_io::bypass_intDstRegDataOut_t;
    using BackEnd = IntegerExecutionStage_io::ctrl_backEnd_t;

    enum : unsigned {
        COND_EQ = 0, COND_NE = 1, COND_AL = 2, COND_LT = 4,
        COND_GE = 5, COND_LTU = 6, COND_GEU = 7
    };
    enum : unsigned {
        INT_MOP_TYPE_ALU = 0, INT_MOP_TYPE_SHIFT = 1, INT_MOP_TYPE_BR = 2,
        INT_MOP_TYPE_RIJ = 3, INT_MOP_TYPE_LPL_CHECK = 4, OOT_REG = 0
    };
    enum : unsigned {
        AC_ADD = 0, AC_SUB = 1, AC_SLT = 2, AC_SLTU = 3, AC_EOR = 4,
        AC_ORR = 6, AC_EQZ = 8, AC_NEZ = 9, AC_SH1ADD = 10,
        AC_SH2ADD = 11, AC_SH3ADD = 12
    };
    enum : unsigned { ST_LSL = 0, ST_LSR = 1, ST_ASR = 2, ST_ROR = 3 };

    // IntegerExecutionStage.sv:23 Branch and select conditions.
    LLMCPP_HELPER bool IsConditionEnabledInt(unsigned cond, uint32_t a, uint32_t b) {
        const int32_t signedA = a;
        const int32_t signedB = b;
        switch (cond) {
        case COND_EQ: return a == b;
        case COND_NE: return a != b;
        case COND_LT: return signedA < signedB;
        case COND_GE: return signedA >= signedB;
        case COND_LTU: return a < b;
        case COND_GEU: return a >= b;
        default: return true;
        }
    }

    // IntALU.sv:101 Integer arithmetic and logic.
    LLMCPP_HELPER uint32_t alu(unsigned code, uint32_t a, uint32_t b) {
        switch (code) {
        case AC_ADD: return a + b;
        case AC_SUB: return a - b;
        case AC_SLT: return IsConditionEnabledInt(COND_LT, a, b);
        case AC_SLTU: return a < b;
        case AC_EOR: return a ^ b;
        case AC_ORR: return a | b;
        case AC_EQZ: return b == 0 ? 0 : a;
        case AC_NEZ: return b != 0 ? 0 : a;
        case AC_SH1ADD: return (a << 1) + b;
        case AC_SH2ADD: return (a << 2) + b;
        case AC_SH3ADD: return (a << 3) + b;
        default: return a & b;
        }
    }

    // Shifter.sv:244 Only the shifted data reaches this stage's outputs.
    LLMCPP_HELPER uint32_t shift(unsigned type, unsigned amount, uint32_t data) {
        switch (type) {
        case ST_LSL: return data << amount;
        case ST_LSR: return data >> amount;
        case ST_ASR: {
            const int32_t signedData = data;
            return signedData >> amount;
        }
        case ST_ROR:
            return amount == 0 ? data :
                (data >> amount) | (data << (rsd_cfg::DATA_WIDTH - amount));
        default: return data;
        }
    }

    // ActiveListIndexTypes.sv:20 Recovery's half-open active-list range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned opPtr) {
        const unsigned head = in.recovery_flushRangeHeadPtr;
        const unsigned tail = in.recovery_flushRangeTailPtr;
        return in.recovery_toRecoveryPhase &&
            (in.recovery_flushAllInsns ||
             (tail >= head ? opPtr >= head && opPtr < tail : opPtr >= head || opPtr < tail));
    }

    // MemoryMapTypes.sv:54 The packed PC retains the address tag and low bits.
    LLMCPP_HELPER uint32_t ToAddrFromPC(uint32_t pc) {
        constexpr auto lowMask = (uint32_t{1} << (rsd_cfg::PC_WIDTH - 1)) - 1;
        return (pc & lowMask) | ((pc & ~lowMask) << (rsd_cfg::ADDR_WIDTH - rsd_cfg::PC_WIDTH));
    }

    // MemoryMapTypes.sv:63 Convert a target address back to the packed PC.
    LLMCPP_HELPER uint32_t ToPC_FromAddr(uint32_t addr) {
        constexpr auto lowMask = (uint32_t{1} << (rsd_cfg::PC_WIDTH - 1)) - 1;
        constexpr auto tagMask = uint32_t{1} << (rsd_cfg::ADDR_WIDTH - 1);
        return (addr & lowMask) | ((addr & tagMask) >> (rsd_cfg::ADDR_WIDTH - rsd_cfg::PC_WIDTH));
    }

    // IntegerExecutionStage.sv:152 Operand selection, execution and writeback.
    LLMCPP_HELPER void execute(const In_0& in, const llmcpp::BV<Pipe::W>& pipeReg,
                               uint64_t bypassA, uint64_t bypassB, uint64_t& dataOut,
                               llmcpp::BV<Next::W>& nextStage) {
        using IntOp = rsd::pk::IntOpSubInfo;
        using BrOp = rsd::pk::BrOpSubInfo;
        using ShiftIn = rsd::pk::RISCV_IntOperandImmShift;
        using Pred = rsd::pk::BranchPred;
        const auto intOpInfo = Pipe::intQueueData_intOpInfo(pipeReg);
        const auto opType = Pipe::intQueueData_opType(pipeReg);
        const auto cond = Pipe::intQueueData_cond(pipeReg);
        const auto brAddr = Pipe::intQueueData_pc(pipeReg);
        const auto pc = ToAddrFromPC(brAddr);
        const bool valid = Pipe::valid(pipeReg);

        const auto fuOpA = Pipe::bCtrl_rA_valid(pipeReg) ? bypassA : Pipe::operandA(pipeReg);
        const auto fuOpB = Pipe::bCtrl_rB_valid(pipeReg) ? bypassB : Pipe::operandB(pipeReg);
        const auto a = PRegData::data(fuOpA);
        const auto b = PRegData::data(fuOpB);
        const bool isCondEnabled = IsConditionEnabledInt(cond, a, b);
        const bool isBranch = opType == INT_MOP_TYPE_BR || opType == INT_MOP_TYPE_RIJ;
        const bool regValid = (IntOp::operandTypeA(intOpInfo) != OOT_REG || PRegData::valid(fuOpA)) &&
                              (IntOp::operandTypeB(intOpInfo) != OOT_REG || PRegData::valid(fuOpB));

        uint32_t result;
        switch (opType) {
        case INT_MOP_TYPE_ALU:
            result = alu(IntOp::aluCode(intOpInfo), a, b);
            break;
        case INT_MOP_TYPE_SHIFT: {
            constexpr auto shiftMask = (uint32_t{1} << rsd_cfg::SHIFT_AMOUNT_BIT_SIZE) - 1;
            const auto shiftIn = IntOp::shiftIn(intOpInfo);
            const auto amount = IntOp::shiftType(intOpInfo) ? b & shiftMask : ShiftIn::shift(shiftIn);
            result = shift(ShiftIn::shiftType(shiftIn), amount, a);
            break;
        }
        case INT_MOP_TYPE_BR:
        case INT_MOP_TYPE_RIJ:
            result = pc + rsd_cfg::PC_OPERAND_OFFSET;
            break;
        default:
            result = isCondEnabled ? a : b;
            break;
        }
        dataOut = {};
        PRegData::set_data(dataOut, result);
        PRegData::set_valid(dataOut, regValid);

        const bool isJump = (opType == INT_MOP_TYPE_BR && cond == COND_AL) ||
                            opType == INT_MOP_TYPE_RIJ;
        const bool brTaken = valid && isBranch && isCondEnabled;
        uint32_t nextAddr = pc + rsd_cfg::INSN_BYTE_WIDTH;
        if (brTaken) {
            constexpr auto signBit = uint32_t{1} << (rsd_cfg::BR_DISP_WIDTH - 1);
            const uint32_t disp = (BrOp::brDisp(intOpInfo) ^ signBit) - signBit;
            nextAddr = opType == INT_MOP_TYPE_BR ? pc + (disp << 1) : (a + disp) & ~uint32_t{1};
        }
        const auto nextPC = ToPC_FromAddr(nextAddr);
        const auto bPred = BrOp::bPred(intOpInfo);
        const bool predTaken = Pred::predTaken(bPred);
        const bool brValid = isBranch && valid && regValid;
        const bool predMiss = brValid &&
            (predTaken != brTaken || (brTaken && Pred::predAddr(bPred) != nextPC));

        const bool flush = SelectiveFlushDetector(in, Pipe::intQueueData_activeListPtr(pipeReg));
        const bool issueValid = valid && !in.port_rst && !flush &&
            !BackEnd::stall(in.ctrl_backEnd) && !BackEnd::clear(in.ctrl_backEnd);
        const bool lplCheckFail = valid && regValid && Pipe::intQueueData_elp(pipeReg) &&
            opType == INT_MOP_TYPE_LPL_CHECK && (b >> 12) != 0 && (b >> 12) != (a >> 12);

        nextStage = {};
        Next::set_valid(nextStage, issueValid);
        Next::set_intQueueData(nextStage, Pipe::intQueueData(pipeReg));
        Next::set_dataOut(nextStage, dataOut);
        Next::set_brMissPred(nextStage, predMiss);
        Next::set_brResult_brAddr(nextStage, brAddr);
        Next::set_brResult_nextAddr(nextStage, nextPC);
        Next::set_brResult_execTaken(nextStage, brTaken);
        Next::set_brResult_predTaken(nextStage, predTaken);
        Next::set_brResult_isCondBr(nextStage, !isJump);
        Next::set_brResult_mispred(nextStage, predMiss);
        Next::set_brResult_valid(nextStage, brValid);
        Next::set_brResult_globalHistory(nextStage, Pred::globalHistory(bPred));
        Next::set_brResult_phtPrevValue(nextStage, Pred::phtPrevValue(bPred));
        Next::set_lplCheckFail(nextStage, lplCheckFail);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   bypass_intCtrlIn_0 bypass_intCtrlIn_1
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
    execute(in, q.pipeReg[0], in.bypass_intSrcRegDataOutA_0, in.bypass_intSrcRegDataOutB_0,
            out.bypass_intDstRegDataOut_0, out.port_nextStage_0);
    execute(in, q.pipeReg[1], in.bypass_intSrcRegDataOutA_1, in.bypass_intSrcRegDataOutB_1,
            out.bypass_intDstRegDataOut_1, out.port_nextStage_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
        Pipe::set_valid(d.pipeReg.at(0), false);
        Pipe::set_valid(d.pipeReg.at(1), false);
    } else if (!BackEnd::stall(in.ctrl_backEnd)) {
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
