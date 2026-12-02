// FPExecutionStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module FPExecutionStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/FPExecutionStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/FPExecutionStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/FPExecutionStage_io.h"
struct FPExecutionStage {
  using In = FPExecutionStage_In; using Out = FPExecutionStage_Out; using Care = FPExecutionStage_Care; using Out_S = FPExecutionStage_Out_S;
  using In_0 = FPExecutionStage_In_0; using Out_0 = FPExecutionStage_Out_0;
  using In_1 = FPExecutionStage_In_1; using Out_1 = FPExecutionStage_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      static constexpr int localDepth = rsd_cfg::FP_EXEC_STAGE_DEPTH - 1;
      static constexpr int fmaDelay = 4;
      using StageMask = rsd_cfg::uint_for_t<localDepth>;
      using QueueData = decltype(FPExecutionStage_Out_S::scheduler_fpRecordData_0);
      struct Result { uint32_t data; uint8_t fflags; };
      std::remove_cvref_t<decltype(In::prev_nextStage_0)> pipeReg{};
      llmcpp::DArr<QueueData, localDepth> localPipeReg;
      StageMask valid{}, regValid{};
      Result fmaDataOut{}, otherDataOut{};
      llmcpp::DArr<Result, fmaDelay - 1> fmaPipe;
      llmcpp::DArr<Result, (localDepth > 1 ? localDepth - 1 : 1)> otherPipe;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint32_t fuOpA{}, fuOpB{}, fuOpC{};
      uint64_t dataOut{};
      uint8_t fpuCode{}, rm{}, fflagsOut{};
      bool regValid{}, stall{}, clear{}, flushInput{};
      Q::StageMask flushLocal{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // FPExecutionStage and its FMA/Other children. State drives bypass and replay
    // data; phase 0 selects operands/mode; phase 1 applies flush and request gating.
    using RR = FPExecutionStage_io::prev_nextStage_t;
    using RW = FPExecutionStage_io::port_nextStage_t;
    using IQ = FPExecutionStage_io::scheduler_fpRecordData_t;
    using PReg = FPExecutionStage_io::bypass_fpDstRegDataOut_t;
    using Ctrl = FPExecutionStage_io::ctrl_backEnd_t;
    using Result = Q::Result;

    // OpFormat.sv:413,442 and MicroOp.sv:99,126: fixed packed encodings.
    enum : uint8_t {
      FC_ADD, FC_SUB, FC_MUL, FC_DIV, FC_SQRT, FC_SGNJ, FC_SGNJN, FC_SGNJX,
      FC_FMIN, FC_FMAX, FC_FCVT_WS, FC_FCVT_WUS, FC_FMV_XW, FC_FEQ, FC_FLT,
      FC_FLE, FC_FCLASS, FC_FCVT_SW, FC_FCVT_SWU, FC_FMV_WX, FC_FMADD,
      FC_FMSUB, FC_FNMSUB, FC_FNMADD
    };
    enum : uint8_t { RM_RNE, RM_RTZ, RM_RDN, RM_RUP, RM_RMM, RM_DYN = 7 };
    enum : uint8_t { FP_MOP_TYPE_ADD, FP_MOP_TYPE_MUL, FP_MOP_TYPE_DIV,
                    FP_MOP_TYPE_SQRT, FP_MOP_TYPE_FMA, FP_MOP_TYPE_OTHER };
    static constexpr uint8_t OOT_REG = 0;
    static constexpr uint32_t signBit = 0x80000000u, mantMask = 0x7fffffu;
    static constexpr uint32_t infinity = 0x7f800000u, nan = 0x7fc00000u;
    static constexpr uint8_t NV = 16, OF = 4, UF = 2, NX = 1;

    struct FP32 {
      uint32_t bits;
      bool sign() const { return bits & signBit; }
      unsigned expo() const { return sv::bits(bits, 23, 8); }
      int virtualExpo() const { return expo() ? expo() : 1; }
      uint32_t mant() const { return bits & mantMask; }
      uint32_t sig() const { return mant() | (expo() ? 1u << 23 : 0); }
      bool zero() const { return (bits & ~signBit) == 0; }
      bool inf() const { return (bits & ~signBit) == infinity; }
      bool isNan() const { return (bits & ~signBit) > infinity; }
      bool snan() const { return isNan() && !(bits & (1u << 22)); }
    };

    // FP32PipelinedFMA.sv:288: negative significands have a pending +1 in the tail.
    LLMCPP_HELPER bool RoundIncrement(unsigned rm, bool sign, bool negative,
                                     bool lsb, bool guard, bool tail) {
      const bool carry = negative && guard && tail;
      switch (rm) {
        case RM_RTZ: return carry;
        case RM_RDN: return (sign && (negative || guard || tail)) || carry;
        case RM_RUP: return (!sign && (negative || guard || tail)) || carry;
        case RM_RMM: return guard || (negative && tail);
        default: return negative ? guard || (lsb && tail) : guard && (lsb || tail);
      }
    }

    // FP32PipelinedFMA.sv:111,191: classify, align and accumulate the exact
    // 24x24 product. A dominant addend keeps the product as a signed sticky bit.
    LLMCPP_HELPER Result fusedMultiplyAdd(FP32 lhs, FP32 rhs, FP32 addend, unsigned rm) {
      using llmcpp::u128;
      const bool mulSign = lhs.sign() != rhs.sign();
      const bool subtract = mulSign != addend.sign();
      const bool productInf = lhs.inf() || rhs.inf();
      const bool productZero = lhs.zero() || rhs.zero();
      const bool invalid = lhs.snan() || rhs.snan() || addend.snan() ||
                           (productZero && productInf) ||
                           (subtract && productInf && addend.inf() && !lhs.isNan() && !rhs.isNan());
      if (invalid || lhs.isNan() || rhs.isNan() || addend.isNan()) return {nan, invalid ? NV : uint8_t{0}};
      if (addend.inf()) return {addend.bits, 0};
      if (productInf) return {infinity | (mulSign ? signBit : 0), 0};

      constexpr u128 highBit = u128{1} << 76;
      constexpr u128 rawMask = highBit - 1;
      int mulresExpo = lhs.virtualExpo() + rhs.virtualExpo() - 127;
      const int addendShift = addend.virtualExpo() - mulresExpo + 23;
      bool negative = false;
      bool resultSign = mulSign;
      u128 raw;
      if (!addend.zero() && (addendShift > 49 || productZero)) {
        raw = (addend.sig() << 3) + (productZero ? 0 : subtract ? -1 : 1);
        mulresExpo = addend.virtualExpo() + 23;
        resultSign = addend.sign();
      } else {
        const u128 product = (uint64_t{lhs.sig()} * rhs.sig()) << 3;
        const int shift = 49 - addendShift;
        u128 aligned = shift < 0 || shift >= 75 ? 0 : ((u128{addend.sig()} << 51) >> shift) << 1;
        if (addendShift < -2) {
          const int discarded = -addendShift - 2;
          if (addend.sig() & ((1u << (discarded < 24 ? discarded : 24)) - 1)) aligned |= 1;
        }
        const u128 sum = subtract ? product - aligned : product + aligned;
        negative = (sum & highBit) != 0;
        raw = sum & rawMask;
        resultSign = mulSign != negative;
      }
      if (!raw) return {(subtract ? rm == RM_RDN : addend.sign()) ? signBit : 0, 0};

      // FP32PipelinedFMA.sv:222: locate the leading transition, then stop
      // normalization at the subnormal floor.
      const u128 transitions = raw ^ ((raw >> 1) | (negative ? highBit >> 1 : 0));
      const uint64_t hi = sv::bits(transitions, 64, 12), lo = sv::bits(transitions, 0, 64);
      const int leadingZeros = hi ? __builtin_clzll(hi) - 52 : lo ? __builtin_clzll(lo) + 12 : 75;
      const int virtualExpo = mulresExpo - leadingZeros + 26;
      const bool subnormal = virtualExpo <= 0;
      const int shiftBudget = mulresExpo + 25;
      const bool shiftTiny = shiftBudget < 0;

      // FP32PipelinedFMA.sv:307: take the normalized rounding window and sticky.
      const u128 normalized = shiftTiny ? 0 : (raw << (subnormal ? shiftBudget : leadingZeros)) & rawMask;
      const bool sticky = shiftTiny || (normalized & ((u128{1} << 50) - 1));
      negative = negative && !shiftTiny;
      const uint32_t window = (normalized >> 50) ^ (negative ? 0x3ffffffu : 0);
      const bool guard = window & 2, round = window & 1;
      const bool discarded = guard != negative || round != negative || sticky;
      const bool tail = negative ? round && !sticky : round || sticky;
      const uint32_t rounded = (window >> 2) + RoundIncrement(rm, resultSign, negative, window & 4, guard, tail);
      const bool carry = rounded >> 24;
      const bool overflow = virtualExpo >= 255 || (virtualExpo == 254 && carry);
      const uint32_t sign = resultSign ? signBit : 0;
      if (overflow) {
        const bool toInf = rm == RM_RNE || rm == RM_RMM ||
                           (rm == RM_RDN && resultSign) || (rm == RM_RUP && !resultSign);
        return {sign | (toInf ? infinity : infinity - 1), OF | NX};
      }
      const bool normalCarry = ((window >> 1) & 0xffffff) == 0xffffff &&
          RoundIncrement(rm, resultSign, negative, guard, round, negative != sticky);
      const bool tiny = virtualExpo < 0 || (virtualExpo == 0 && !normalCarry);
      const uint32_t expo = subnormal ? (rounded >> 23) & 1 : virtualExpo + carry;
      return {sign | (expo << 23) | (rounded & mantMask),
              discarded ? (tiny ? uint8_t{UF | NX} : NX) : uint8_t{0}};
    }

    // FP32PipelinedOther.sv:56,103,268: normalize integer magnitude and round
    // its 24-bit significand. Reserved modes use the conversion's RTZ fallback.
    LLMCPP_HELPER Result intToFloat(uint32_t bits, bool signedInput, unsigned rm) {
      if (!bits) return {0, 0};
      const bool sign = signedInput && (bits & signBit);
      const uint32_t magnitude = sign ? -bits : bits;
      const unsigned leadingZeros = __builtin_clz(magnitude);
      const uint32_t normalized = magnitude << leadingZeros;
      const bool guard = normalized & 0x80, sticky = normalized & 0x7f;
      const uint32_t sig = normalized >> 8;
      const bool increment = RoundIncrement(rm <= RM_RMM ? rm : unsigned{RM_RTZ},
                                            sign, false, sig & 1, guard, sticky);
      const uint32_t rounded = sig + increment;
      const uint32_t expo = 158 - leadingZeros + (rounded >> 24);
      return {(sign ? signBit : 0) | (expo << 23) | (rounded & mantMask),
              guard || sticky ? NX : uint8_t{0}};
    }

    // FP32PipelinedOther.sv:65,295: round the fraction, then apply the sign
    // or saturate. Invalid conversions suppress inexact.
    LLMCPP_HELPER Result floatToInt(FP32 lhs, bool fmtUnsigned, unsigned rm) {
      const unsigned expo = lhs.expo();
      const bool sign = lhs.sign();
      if (expo >= 158) {
        const bool negativeLimit = sign && !lhs.isNan();
        if (fmtUnsigned) {
          if (expo == 158 && !sign) return {lhs.sig() << 8, 0};
          return {negativeLimit ? 0u : 0xffffffffu, NV};
        }
        return {negativeLimit ? signBit : signBit - 1,
                expo == 158 && sign && !lhs.mant() ? uint8_t{0} : NV};
      }
      uint32_t integral = 0;
      bool guard = false, sticky;
      if (expo >= 127) {
        const uint64_t fixed = (uint64_t{lhs.sig()} << 31) >> (158 - expo);
        integral = fixed >> 23;
        guard = fixed & (1u << 22);
        sticky = fixed & ((1u << 22) - 1);
      } else {
        guard = expo == 126;
        sticky = expo == 0 || guard ? lhs.mant() != 0 : true;
      }
      const bool increment = RoundIncrement(rm <= RM_RMM ? rm : unsigned{RM_RTZ},
                                            sign, false, integral & 1, guard, sticky);
      if (fmtUnsigned && sign && (integral || increment)) return {0, NV};
      const uint32_t rounded = integral + increment;
      return {sign ? -rounded : rounded, guard || sticky ? NX : uint8_t{0}};
    }

    // FP32PipelinedOther.sv:127: sign injection, comparisons and classification.
    LLMCPP_HELPER Result otherResult(FP32 lhs, FP32 rhs, unsigned code, unsigned rm) {
      const bool unordered = lhs.isNan() || rhs.isNan();
      const uint8_t signaling = lhs.snan() || rhs.snan() ? NV : 0;
      const bool smaller = (lhs.bits < rhs.bits) != (lhs.sign() || rhs.sign());
      const bool equal = lhs.bits == rhs.bits || (lhs.zero() && rhs.zero());
      switch (code) {
        case FC_SGNJ: return {(lhs.bits & ~signBit) | (rhs.bits & signBit), 0};
        case FC_SGNJN: return {(lhs.bits & ~signBit) | (~rhs.bits & signBit), 0};
        case FC_SGNJX: return {lhs.bits ^ (rhs.bits & signBit), 0};
        case FC_FMIN:
        case FC_FMAX:
          if (lhs.isNan()) return {rhs.isNan() ? nan : rhs.bits, signaling};
          if (rhs.isNan()) return {lhs.bits, signaling};
          return {smaller == (code == FC_FMIN) ? lhs.bits : rhs.bits, 0};
        case FC_FMV_WX:
        case FC_FMV_XW: return {lhs.bits, 0};
        case FC_FCVT_SW:
        case FC_FCVT_SWU: return intToFloat(lhs.bits, code == FC_FCVT_SW, rm);
        case FC_FCVT_WS:
        case FC_FCVT_WUS: return floatToInt(lhs, code == FC_FCVT_WUS, rm);
        case FC_FEQ: return {!unordered && equal, signaling};
        case FC_FLT: return {!unordered && smaller && !equal, unordered ? NV : uint8_t{0}};
        case FC_FLE: return {!unordered && (smaller || equal), unordered ? NV : uint8_t{0}};
        case FC_FCLASS: {
          if (lhs.isNan()) return {1u << (lhs.snan() ? 8 : 9), 0};
          if (lhs.inf()) return {1u << (lhs.sign() ? 0 : 7), 0};
          if (lhs.zero()) return {1u << (lhs.sign() ? 3 : 4), 0};
          if (!lhs.expo()) return {1u << (lhs.sign() ? 2 : 5), 0};
          return {1u << (lhs.sign() ? 1 : 6), 0};
        }
        default: return {0, 0};
      }
    }

    // FPExecutionStage.sv:175: map all add, multiply and fused variants to FMA.
    LLMCPP_HELPER Result fmaResult(const Tmp& t) {
      const auto code = t.fpuCode;
      const uint32_t lhs = t.fuOpA ^ ((code == FC_FNMSUB || code == FC_FNMADD) ? signBit : 0);
      const uint32_t rhs = code == FC_ADD || code == FC_SUB ? 0x3f800000u : t.fuOpB;
      uint32_t addend = t.fuOpC;
      switch (code) {
        case FC_MUL: addend = (t.fuOpA ^ t.fuOpB) & signBit; break;
        case FC_ADD: addend = t.fuOpB; break;
        case FC_SUB: addend = t.fuOpB ^ signBit; break;
        case FC_FMSUB:
        case FC_FNMADD: addend ^= signBit; break;
        default: break;
      }
      return fusedMultiplyAdd({lhs}, {rhs}, {addend}, t.rm);
    }

    // FPExecutionStage.sv:221,253: capture the mode and select forwarded operands.
    LLMCPP_HELPER void selectOperands(const In_0& in, const Q& q, Tmp& t) {
      const auto& p = q.pipeReg;
      const auto a = RR::bCtrl_rA_valid(p) ? in.bypass_fpSrcRegDataOutA_0 : RR::operandA(p);
      const auto b = RR::bCtrl_rB_valid(p) ? in.bypass_fpSrcRegDataOutB_0 : RR::operandB(p);
      const auto c = RR::bCtrl_rC_valid(p) ? in.bypass_fpSrcRegDataOutC_0 : RR::operandC(p);
      t.fuOpA = PReg::data(a);
      t.fuOpB = PReg::data(b);
      t.fuOpC = PReg::data(c);
      t.regValid = (RR::fpQueueData_fpOpInfo_operandTypeA(p) != OOT_REG || PReg::valid(a)) &&
                   (RR::fpQueueData_fpOpInfo_operandTypeB(p) != OOT_REG || PReg::valid(b)) &&
                   (RR::fpQueueData_fpOpInfo_operandTypeC(p) != OOT_REG || PReg::valid(c));
      t.fpuCode = RR::fpQueueData_fpOpInfo_fpuCode(p);
      const auto stRM = RR::fpQueueData_fpOpInfo_rm(p);
      t.rm = stRM == RM_DYN ? in.csrUnit_frm : stRM;
    }

    // ActiveListIndexTypes.sv:20: circular recovery range, excluding its tail.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_1& in, unsigned ptr) {
      const auto head = in.recovery_flushRangeHeadPtr, tail = in.recovery_flushRangeTailPtr;
      return in.recovery_toRecoveryPhase && (in.recovery_flushAllInsns ||
             (tail >= head ? ptr >= head && ptr < tail : ptr >= head || ptr < tail));
    }

    // FPExecutionStage.sv:276: the final metadata selects a free-running result.
    LLMCPP_HELPER void selectResult(const Q& q, Tmp& t) {
      const auto opType = IQ::fpOpInfo_opType(q.localPipeReg[Q::localDepth - 1]);
      if (opType == FP_MOP_TYPE_DIV || opType == FP_MOP_TYPE_SQRT) {
        t.dataOut = 0;
        t.fflagsOut = 0;
        return;
      }
      const bool useFma = opType == FP_MOP_TYPE_ADD || opType == FP_MOP_TYPE_MUL || opType == FP_MOP_TYPE_FMA;
      const auto& result = useFma ? q.fmaDataOut : q.otherDataOut;
      t.dataOut = 0;
      PReg::set_valid(t.dataOut, (q.regValid >> (Q::localDepth - 1)) & 1);
      PReg::set_data(t.dataOut, result.data);
      t.fflagsOut = result.fflags;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 4 outputs:
    //   bypass_fpCtrlIn_0 bypass_fpDstRegDataOut_0 fpDivSqrtUnit_is_divide scheduler_fpRecordData_0
    selectResult(q, t);
    out.bypass_fpCtrlIn_0 = RR::bCtrl(q.pipeReg);
    out.bypass_fpDstRegDataOut_0 = t.dataOut;
    out.fpDivSqrtUnit_is_divide = RR::fpQueueData_fpOpInfo_fpuCode(q.pipeReg) == FC_DIV;
    out.scheduler_fpRecordData_0 = q.localPipeReg[0];
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   fpDivSqrtUnit_dataInA fpDivSqrtUnit_dataInB fpDivSqrtUnit_rm fpDivSqrtUnit_stall
    //   inputs that become readable at this phase (11):
    //     bypass_fpSrcRegDataOutA_0 bypass_fpSrcRegDataOutB_0 bypass_fpSrcRegDataOutC_0 csrUnit_frm ctrl_backEnd
    //     fpDivSqrtUnit_Reserved port_rst recovery_flushRangeHeadPtr recovery_flushRangeTailPtr
    //     recovery_toRecoveryPhase scheduler_fpDivSqrtIsIssued
    selectOperands(in, q, t);
    t.stall = Ctrl::stall(in.ctrl_backEnd);
    t.clear = Ctrl::clear(in.ctrl_backEnd);
    out.fpDivSqrtUnit_dataInA = t.fuOpA;
    out.fpDivSqrtUnit_dataInB = t.fuOpB;
    out.fpDivSqrtUnit_rm = t.rm;
    out.fpDivSqrtUnit_stall = t.stall;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 3 outputs:
    //   fpDivSqrtUnit_Req port_nextStage_0 scheduler_fpRecordEntry
    //   inputs that become readable at this phase (1):
    //     recovery_flushAllInsns
    t.flushInput = SelectiveFlushDetector(in, RR::fpQueueData_activeListPtr(q.pipeReg));
    for (unsigned pending = in.recovery_toRecoveryPhase ? q.valid : 0; pending; pending &= pending - 1) {
      const int j = __builtin_ctz(pending);
      if (SelectiveFlushDetector(in, IQ::activeListPtr(q.localPipeReg[j]))) t.flushLocal |= 1u << j;
    }
    const auto opType = RR::fpQueueData_fpOpInfo_opType(q.pipeReg);
    const bool divSqrt = opType == FP_MOP_TYPE_DIV || opType == FP_MOP_TYPE_SQRT;
    const bool running = !t.stall && !t.clear && !in.port_rst;
    out.fpDivSqrtUnit_Req = in.fpDivSqrtUnit_Reserved && running && !t.flushInput &&
                          RR::valid(q.pipeReg) && divSqrt && t.regValid;
    out.scheduler_fpRecordEntry = !t.stall && !t.clear &&
                                  ((q.valid & ~t.flushLocal & ~q.regValid) & 1);

    constexpr int last = Q::localDepth - 1;
    auto& nextStage = out.port_nextStage_0;
    nextStage = {};
    RW::set_fpQueueData(nextStage, q.localPipeReg[last]);
    RW::set_fflagsOut(nextStage, t.fflagsOut);
    RW::set_dataOut(nextStage, t.dataOut);
    RW::set_divSqrtStarted(nextStage, (q.regValid >> last) & 1);
    RW::set_valid(nextStage, running && (((q.valid & ~t.flushLocal) >> last) & 1));
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // FPExecutionStage.sv:66,100,331: reset/clear invalidate metadata but
    // preserve its stale payload; a stall holds the metadata in place.
    if (in.port_rst) RR::set_valid(d.pipeReg, 0);
    else if (!t.stall) d.pipeReg = in.prev_nextStage_0;

    if (in.port_rst || t.clear) {
      d.valid = 0;
      d.regValid = 0;
    } else if (!t.stall) {
      constexpr auto mask = (uint64_t{1} << Q::localDepth) - 1;
      d.valid = (((q.valid & ~t.flushLocal) << 1) | (!t.flushInput && RR::valid(q.pipeReg))) & mask;
      d.regValid = ((q.regValid << 1) | t.regValid) & mask;
      d.localPipeReg.at(0) = RR::fpQueueData(q.pipeReg);
      for (int j = 1; j < Q::localDepth; ++j) d.localPipeReg.at(j) = q.localPipeReg[j - 1];
    }

    // FP32PipelinedFMA.sv:72 and FP32PipelinedOther.sv:298: no stall or
    // reset on the arithmetic registers. Delay fully computed results by
    // the original number of edges, independently of the metadata above.
    d.fmaPipe.at(0) = fmaResult(t);
    for (int j = 1; j < Q::fmaDelay - 1; ++j) d.fmaPipe.at(j) = q.fmaPipe[j - 1];
    d.fmaDataOut = q.fmaPipe[Q::fmaDelay - 2];
    const auto other = otherResult({t.fuOpA}, {t.fuOpB}, t.fpuCode, t.rm);
    if constexpr (Q::localDepth > 1) {
      d.otherPipe.at(0) = other;
      for (int j = 1; j < Q::localDepth - 1; ++j) d.otherPipe.at(j) = q.otherPipe[j - 1];
      d.otherDataOut = q.otherPipe[Q::localDepth - 2];
    } else {
      d.otherDataOut = other;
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
static_assert(std::is_same_v<FPExecutionStage::In, FPExecutionStage_In> && std::is_same_v<FPExecutionStage::Out, FPExecutionStage_Out> && FPExecutionStage::kFrameV3, "FPExecutionStage: the generated frame was changed");
