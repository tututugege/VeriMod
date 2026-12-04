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
      using ReadPath = FPExecutionStage_io::prev_nextStage_t;
      using StageBits = rsd_cfg::uint_for_t<rsd_cfg::FP_EXEC_STAGE_DEPTH>;
      static constexpr int LocalDepth = rsd_cfg::FP_EXEC_STAGE_DEPTH - 1;

      llmcpp::BV<ReadPath::W> pipeReg{};
      llmcpp::DArr<llmcpp::u128, LocalDepth> localPipeReg;
      StageBits valid{}, regValid{};

      struct Result {
          uint32_t data{};
          uint8_t flags{};
      };
      llmcpp::DArr<Result, 4> fma;
      llmcpp::DArr<Result, LocalDepth> other;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint32_t fuOpA{}, fuOpB{}, fuOpC{};
      uint64_t dataOut{};
      uint8_t rm{}, fpuCode{}, fflagsOut{};
      bool stall{}, clear{}, regValid{};
      Q::StageBits flush{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // FPExecutionStage and its two arithmetic pipelines. State exposes bypass
    // and replay payloads, phase 0 selects operands, and phase 1 applies recovery.
    using ReadPath = FPExecutionStage_io::prev_nextStage_t;
    using WritePath = FPExecutionStage_io::port_nextStage_t;
    using Queue = FPExecutionStage_io::scheduler_fpRecordData_t;
    using Operand = FPExecutionStage_io::bypass_fpDstRegDataOut_t;
    using Control = FPExecutionStage_io::ctrl_backEnd_t;
    using Result = Q::Result;

    enum {
        FC_ADD, FC_SUB, FC_MUL, FC_DIV, FC_SQRT, FC_SGNJ, FC_SGNJN, FC_SGNJX,
        FC_FMIN, FC_FMAX, FC_FCVT_WS, FC_FCVT_WUS, FC_FMV_XW, FC_FEQ, FC_FLT,
        FC_FLE, FC_FCLASS, FC_FCVT_SW, FC_FCVT_SWU, FC_FMV_WX,
        FC_FMADD, FC_FMSUB, FC_FNMSUB, FC_FNMADD
    };
    enum { FP_MOP_TYPE_ADD, FP_MOP_TYPE_MUL, FP_MOP_TYPE_DIV, FP_MOP_TYPE_SQRT, FP_MOP_TYPE_FMA };
    enum { RM_RNE, RM_RTZ, RM_RDN, RM_RUP, RM_RMM, RM_DYN = 7 };
    enum { OOT_REG = 0, NX = 1, UF = 2, OF = 4, NV = 16 };

    static constexpr uint32_t Sign = 0x80000000u;
    static constexpr uint32_t Inf = 0x7f800000u;
    static constexpr uint32_t NaN = 0x7fc00000u;
    static constexpr uint32_t Fraction = 0x007fffffu;
    static constexpr uint32_t Hidden = 0x00800000u;

    struct FloatBits {
        uint32_t bits;
        bool sign() const { return bits & Sign; }
        unsigned exponent() const { return (bits >> 23) & 255; }
        unsigned fraction() const { return bits & Fraction; }
        unsigned significand() const { return fraction() | (exponent() ? Hidden : 0); }
        int virtualExponent() const { return exponent() ? exponent() : 1; }
        bool zero() const { return (bits & ~Sign) == 0; }
        bool inf() const { return (bits & ~Sign) == Inf; }
        bool nan() const { return (bits & ~Sign) > Inf; }
        bool snan() const { return nan() && !(bits & 0x00400000u); }
    };

    // FP32PipelinedFMA.sv:266 and FP32PipelinedOther.sv:69, round a significand.
    LLMCPP_HELPER bool roundIncrement(unsigned rm, bool sign, bool negative,
                                     bool lsb, bool guard, bool tail) {
        switch (rm) {
        case RM_RTZ: return negative && guard && tail;
        case RM_RDN: return negative ? sign || (guard && tail) : sign && (guard || tail);
        case RM_RUP: return negative ? !sign || (guard && tail) : !sign && (guard || tail);
        case RM_RMM: return guard || (negative && tail);
        default: return negative ? guard || (lsb && tail) : guard && (lsb || tail);
        }
    }

    // FP32PipelinedFMA.sv:94–355, align, accumulate and round with integer arithmetic.
    LLMCPP_HELPER Result fused(FloatBits lhs, FloatBits rhs, FloatBits addend, unsigned rm) {
        const bool mulSign = lhs.sign() ^ rhs.sign();
        const bool subtract = mulSign ^ addend.sign();
        const bool zeroProduct = lhs.zero() || rhs.zero();
        const bool infProduct = lhs.inf() || rhs.inf();
        const bool invalid = lhs.snan() || rhs.snan() || addend.snan() ||
            (zeroProduct && infProduct) ||
            (subtract && infProduct && addend.inf() && !lhs.nan() && !rhs.nan());
        if (invalid || lhs.nan() || rhs.nan() || addend.nan())
            return {NaN, invalid ? uint8_t{NV} : uint8_t{0}};
        if (infProduct || addend.inf())
            return {Inf | ((addend.inf() ? addend.sign() : mulSign) ? Sign : 0), 0};

        constexpr llmcpp::u128 one = 1;
        constexpr llmcpp::u128 accumMask = (one << 76) - 1;
        int productExponent = lhs.virtualExponent() + rhs.virtualExponent() - 127;
        const int addendShift = addend.virtualExponent() - productExponent + 23;
        const bool dominantAddend = (zeroProduct || addendShift > 49) && !addend.zero();
        llmcpp::u128 sum;
        bool negative = false;
        if (dominantAddend) {
            productExponent = addend.virtualExponent() + 23;
            // Keep a nonzero product as a signed sticky bit.
            sum = (addend.significand() << 3) + (zeroProduct ? 0 : subtract ? -1 : 1);
        } else {
            const llmcpp::u128 product = uint64_t{lhs.significand()} * rhs.significand() << 3;
            const llmcpp::u128 expandedAddend = llmcpp::u128{addend.significand()} << 51;
            const unsigned shift = (49 - addendShift) & 1023;
            const llmcpp::u128 aligned = shift < 75 ? expandedAddend >> shift : 0;
            const bool sticky = expandedAddend && (shift >= 75 ||
                (expandedAddend & ((one << shift) - 1)) != 0);
            const llmcpp::u128 term = (aligned << 1) | sticky;
            sum = subtract ? product - term : product + term;
            negative = (sum >> 76) & 1;
            sum &= accumMask;
        }
        if (!sum)
            return {(subtract ? rm == RM_RDN : addend.sign()) ? Sign : 0, 0};

        const bool sign = dominantAddend ? addend.sign() : mulSign ^ negative;
        // The sign-adjusted leading bit measures |sum|-1 for negative sums.
        const llmcpp::u128 magnitude = negative ? sum ^ accumMask : sum;
        const uint64_t high = magnitude >> 64;
        const uint64_t low = magnitude;
        const int leadingZeros = high ? __builtin_clzll(high) - 52 :
                                 low ? __builtin_clzll(low) + 12 : 75;
        const int virtualExponent = productExponent - leadingZeros + 26;
        const bool subnormal = virtualExponent <= 0;
        const int budget = productExponent + 25;
        const bool shiftTiny = budget < 0;
        const int normalizeShift = shiftTiny ? 0 : subnormal ? budget : leadingZeros;
        const llmcpp::u128 normalized = (sum << normalizeShift) & accumMask;
        const bool complement = negative && !shiftTiny;
        const uint32_t window = shiftTiny ? 0 :
            (normalized >> 50) ^ (complement ? 0x03ffffffu : 0);
        const bool sticky = shiftTiny || (normalized & ((one << 50) - 1)) != 0;
        const bool tail = complement ? (window & 1) && !sticky : (window & 1) || sticky;
        const bool discarded = (window & 3) != (complement ? 3u : 0u) || sticky;
        const uint32_t rounded = (window >> 2) +
            roundIncrement(rm, sign, complement, window & 4, window & 2, tail);
        const bool overflow = !subnormal && (virtualExponent >= 255 ||
            (virtualExponent == 254 && (rounded >> 24)));
        if (overflow) {
            const bool toInf = rm == RM_RNE || rm == RM_RMM ||
                (rm == RM_RDN && sign) || (rm == RM_RUP && !sign);
            return {(sign ? Sign : 0) | (toInf ? Inf : Inf - 1), OF | NX};
        }

        const bool normalCarry = ((window >> 1) & 0xffffffu) == 0xffffffu &&
            roundIncrement(rm, sign, complement, window & 2, window & 1,
                           complement ? !sticky : sticky);
        const bool tiny = virtualExponent < 0 || (virtualExponent == 0 && !normalCarry);
        const uint32_t exponent = subnormal ? rounded >> 23 :
            virtualExponent + (rounded >> 24);
        const uint8_t flags = discarded ? NX | (tiny ? UF : 0) : 0;
        return {(sign ? Sign : 0) | (exponent << 23) | (rounded & Fraction), flags};
    }

    // FP32PipelinedOther.sv:44–139 and 263–294, integer conversions.
    LLMCPP_HELPER Result intToFloat(uint32_t value, bool sign, unsigned rm) {
        if (!value)
            return {};
        const uint32_t magnitude = sign ? -value : value;
        const unsigned zeros = __builtin_clz(magnitude);
        const uint32_t normalized = magnitude << zeros;
        const uint32_t significand = normalized >> 8;
        const uint32_t rounded = significand +
            roundIncrement(rm <= RM_RMM ? rm : unsigned{RM_RTZ}, sign, false,
                           significand & 1, normalized & 128, normalized & 127);
        const uint32_t exponent = 158 - zeros + (rounded >> 24);
        return {(sign ? Sign : 0) | (exponent << 23) | (rounded & Fraction),
                (normalized & 255) ? uint8_t{NX} : uint8_t{0}};
    }

    LLMCPP_HELPER Result floatToInt(FloatBits lhs, bool unsignedFormat, unsigned rm) {
        const unsigned exponent = lhs.exponent();
        const bool sign = lhs.sign();
        if (exponent >= 158) {
            if (unsignedFormat && !sign && exponent == 158)
                return {lhs.significand() << 8, 0};
            const bool negative = sign && !lhs.nan();
            const uint32_t saturated = unsignedFormat ? (negative ? 0 : 0xffffffffu) :
                                                        (negative ? Sign : Sign - 1);
            const bool exact = !unsignedFormat && sign && exponent == 158 && !lhs.fraction();
            return {saturated, exact ? uint8_t{0} : uint8_t{NV}};
        }
        const unsigned shift = exponent >= 126 ? 150 - exponent : 25;
        const uint64_t significand = lhs.significand();
        const uint32_t integral = exponent >= 150 ? significand << (exponent - 150) :
                                                    significand >> shift;
        const bool guard = exponent >= 126 && exponent < 150 &&
            ((significand >> (shift - 1)) & 1);
        const bool sticky = exponent < 126 ? !lhs.zero() :
            exponent < 150 && (significand & ((uint64_t{1} << (shift - 1)) - 1));
        const uint32_t rounded = integral +
            roundIncrement(rm <= RM_RMM ? rm : unsigned{RM_RTZ}, sign, false,
                           integral & 1, guard, sticky);
        if (unsignedFormat && sign && rounded)
            return {0, NV};
        const uint8_t flags = guard || sticky ? NX : 0;
        return {sign ? -rounded : rounded, flags};
    }

    // FP32PipelinedOther.sv:146–243, comparisons and bitwise operations.
    LLMCPP_HELPER Result otherResult(FloatBits lhs, FloatBits rhs, unsigned code, unsigned rm) {
        const bool nan = lhs.nan() || rhs.nan();
        const uint8_t invalid = lhs.snan() || rhs.snan() ? NV : 0;
        const bool smaller = (lhs.bits < rhs.bits) ^ (lhs.sign() || rhs.sign());
        const bool equal = lhs.bits == rhs.bits || (lhs.zero() && rhs.zero());
        switch (code) {
        case FC_SGNJ: return {(lhs.bits & ~Sign) | (rhs.bits & Sign), 0};
        case FC_SGNJN: return {(lhs.bits & ~Sign) | (~rhs.bits & Sign), 0};
        case FC_SGNJX: return {lhs.bits ^ (rhs.bits & Sign), 0};
        case FC_FMIN:
        case FC_FMAX:
            if (lhs.nan()) return {rhs.nan() ? NaN : rhs.bits, invalid};
            if (rhs.nan()) return {lhs.bits, invalid};
            return {smaller == (code == FC_FMIN) ? lhs.bits : rhs.bits, 0};
        case FC_FMV_XW:
        case FC_FMV_WX: return {lhs.bits, 0};
        case FC_FCVT_WS:
        case FC_FCVT_WUS: return floatToInt(lhs, code == FC_FCVT_WUS, rm);
        case FC_FCVT_SW:
        case FC_FCVT_SWU: return intToFloat(lhs.bits, code == FC_FCVT_SW && lhs.sign(), rm);
        case FC_FEQ: return {!nan && equal, invalid};
        case FC_FLT: return {!nan && smaller && !equal, nan ? uint8_t{NV} : uint8_t{0}};
        case FC_FLE: return {!nan && (smaller || equal), nan ? uint8_t{NV} : uint8_t{0}};
        case FC_FCLASS: {
            const unsigned category = lhs.inf() ? 0 : lhs.zero() ? 3 : lhs.exponent() ? 1 : 2;
            const unsigned bit = lhs.nan() ? (lhs.snan() ? 8 : 9) :
                lhs.sign() ? category : 7 - category;
            return {1u << bit, 0};
        }
        default: return {};
        }
    }

    // ActiveListIndexTypes.sv:20, recovery covers a half-open circular range.
    LLMCPP_HELPER bool selectiveFlush(const In_1& in, unsigned ptr) {
        const unsigned head = in.recovery_flushRangeHeadPtr;
        const unsigned tail = in.recovery_flushRangeTailPtr;
        return in.recovery_toRecoveryPhase && (in.recovery_flushAllInsns ||
            (tail >= head ? ptr >= head && ptr < tail : ptr >= head || ptr < tail));
    }

    // FPExecutionStage.sv:151, map ADD, SUB, MUL and fused operations onto the FMA.
    LLMCPP_HELPER Result fmaResult(const Tmp& t) {
        const auto code = t.fpuCode;
        const uint32_t lhs = t.fuOpA ^ ((code == FC_FNMSUB || code == FC_FNMADD) ? Sign : 0);
        if (code == FC_ADD || code == FC_SUB)
            return fused({lhs}, {0x3f800000u}, {t.fuOpB ^ (code == FC_SUB ? Sign : 0)}, t.rm);
        const uint32_t addend = code == FC_MUL ? (t.fuOpA ^ t.fuOpB) & Sign :
            t.fuOpC ^ ((code == FC_FMSUB || code == FC_FNMADD) ? Sign : 0);
        return fused({lhs}, {t.fuOpB}, {addend}, t.rm);
    }

    LLMCPP_HELPER bool isDivSqrt(unsigned opType) {
        return opType == FP_MOP_TYPE_DIV || opType == FP_MOP_TYPE_SQRT;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 4 outputs:
    //   bypass_fpCtrlIn_0 bypass_fpDstRegDataOut_0 fpDivSqrtUnit_is_divide scheduler_fpRecordData_0
    out.bypass_fpCtrlIn_0 = ReadPath::bCtrl(q.pipeReg);
    out.fpDivSqrtUnit_is_divide = ReadPath::fpQueueData_fpOpInfo_fpuCode(q.pipeReg) == FC_DIV;
    out.scheduler_fpRecordData_0 = q.localPipeReg[0];

    constexpr int last = Q::LocalDepth - 1;
    const auto opType = Queue::fpOpInfo_opType(q.localPipeReg[last]);
    if (!isDivSqrt(opType)) {
        const bool useFma = opType == FP_MOP_TYPE_ADD || opType == FP_MOP_TYPE_MUL ||
                            opType == FP_MOP_TYPE_FMA;
        const auto& result = useFma ? q.fma[3] : q.other[last];
        Operand::set_data(t.dataOut, result.data);
        Operand::set_valid(t.dataOut, (q.regValid >> last) & 1);
        t.fflagsOut = result.flags;
    }
    out.bypass_fpDstRegDataOut_0 = t.dataOut;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   fpDivSqrtUnit_dataInA fpDivSqrtUnit_dataInB fpDivSqrtUnit_rm fpDivSqrtUnit_stall
    //   inputs that become readable at this phase (11):
    //     bypass_fpSrcRegDataOutA_0 bypass_fpSrcRegDataOutB_0 bypass_fpSrcRegDataOutC_0 csrUnit_frm ctrl_backEnd
    //     fpDivSqrtUnit_Reserved port_rst recovery_flushRangeHeadPtr recovery_flushRangeTailPtr
    //     recovery_toRecoveryPhase scheduler_fpDivSqrtIsIssued
    const auto& pipe = q.pipeReg;
    const uint64_t operandA = ReadPath::bCtrl_rA_valid(pipe) ?
        in.bypass_fpSrcRegDataOutA_0 : ReadPath::operandA(pipe);
    const uint64_t operandB = ReadPath::bCtrl_rB_valid(pipe) ?
        in.bypass_fpSrcRegDataOutB_0 : ReadPath::operandB(pipe);
    const uint64_t operandC = ReadPath::bCtrl_rC_valid(pipe) ?
        in.bypass_fpSrcRegDataOutC_0 : ReadPath::operandC(pipe);
    t.fuOpA = Operand::data(operandA);
    t.fuOpB = Operand::data(operandB);
    t.fuOpC = Operand::data(operandC);
    t.regValid =
        (ReadPath::fpQueueData_fpOpInfo_operandTypeA(pipe) != OOT_REG || Operand::valid(operandA)) &&
        (ReadPath::fpQueueData_fpOpInfo_operandTypeB(pipe) != OOT_REG || Operand::valid(operandB)) &&
        (ReadPath::fpQueueData_fpOpInfo_operandTypeC(pipe) != OOT_REG || Operand::valid(operandC));
    const auto staticRM = ReadPath::fpQueueData_fpOpInfo_rm(pipe);
    t.rm = staticRM == RM_DYN ? in.csrUnit_frm : staticRM;
    t.fpuCode = ReadPath::fpQueueData_fpOpInfo_fpuCode(pipe);
    t.stall = Control::stall(in.ctrl_backEnd);
    t.clear = Control::clear(in.ctrl_backEnd);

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
    constexpr int last = Q::LocalDepth - 1;
    const bool entryFlush = selectiveFlush(in, ReadPath::fpQueueData_activeListPtr(q.pipeReg));
    for (int j = 0; j < Q::LocalDepth; ++j)
        t.flush |= selectiveFlush(in, Queue::activeListPtr(q.localPipeReg[j])) << j;
    t.flush |= Q::StageBits{entryFlush} << Q::LocalDepth;

    const bool running = !t.stall && !t.clear;
    out.fpDivSqrtUnit_Req = in.fpDivSqrtUnit_Reserved && !in.port_rst && running &&
        !entryFlush && ReadPath::valid(q.pipeReg) && t.regValid &&
        isDivSqrt(ReadPath::fpQueueData_fpOpInfo_opType(q.pipeReg));
    out.scheduler_fpRecordEntry = running && !(t.flush & 1) &&
        (q.valid & 1) && !(q.regValid & 1);

    auto& nextStage = out.port_nextStage_0;
    nextStage = {};
    WritePath::set_fpQueueData(nextStage, q.localPipeReg[last]);
    WritePath::set_fflagsOut(nextStage, t.fflagsOut);
    WritePath::set_valid(nextStage, running && !in.port_rst &&
                         !((t.flush >> last) & 1) && ((q.valid >> last) & 1));
    WritePath::set_dataOut(nextStage, t.dataOut);
    WritePath::set_divSqrtStarted(nextStage, (q.regValid >> last) & 1);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // Arithmetic pipelines advance on every clock, including backend stalls.
    d.fma.at(0) = fmaResult(t);
    for (int j = 1; j < 4; ++j)
        d.fma.set(j, q.fma[j - 1]);
    d.other.at(0) = otherResult({t.fuOpA}, {t.fuOpB}, t.fpuCode, t.rm);
    for (int j = 1; j < Q::LocalDepth; ++j)
        d.other.set(j, q.other[j - 1]);

    if (in.port_rst)
        ReadPath::set_valid(d.pipeReg, 0);
    else if (!t.stall)
        d.pipeReg = in.prev_nextStage_0;

    if (in.port_rst || t.clear) {
        d.valid = 0;
        d.regValid = 0;
    } else if (!t.stall) {
        constexpr auto stageMask = (uint64_t{1} << Q::LocalDepth) - 1;
        const bool entryFlush = (t.flush >> Q::LocalDepth) & 1;
        d.valid = (((q.valid & ~t.flush) << 1) |
                   (ReadPath::valid(q.pipeReg) && !entryFlush)) & stageMask;
        d.regValid = ((q.regValid << 1) | t.regValid) & stageMask;
        d.localPipeReg.at(0) = ReadPath::fpQueueData(q.pipeReg);
        for (int j = 1; j < Q::LocalDepth; ++j)
            d.localPipeReg.set(j, q.localPipeReg[j - 1]);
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
