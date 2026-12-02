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
      enum Encoding : uint8_t {
        FP_MOP_TYPE_ADD = 0, FP_MOP_TYPE_MUL = 1, FP_MOP_TYPE_DIV = 2,
        FP_MOP_TYPE_SQRT = 3, FP_MOP_TYPE_FMA = 4, FP_MOP_TYPE_OTHER = 5,
        OOT_REG = 0,
        FC_ADD = 0, FC_SUB = 1, FC_MUL = 2, FC_DIV = 3, FC_SQRT = 4,
        FC_SGNJ = 5, FC_SGNJN = 6, FC_SGNJX = 7, FC_FMIN = 8, FC_FMAX = 9,
        FC_FCVT_WS = 10, FC_FCVT_WUS = 11, FC_FMV_XW = 12,
        FC_FEQ = 13, FC_FLT = 14, FC_FLE = 15, FC_FCLASS = 16,
        FC_FCVT_SW = 17, FC_FCVT_SWU = 18, FC_FMV_WX = 19,
        FC_FMADD = 20, FC_FMSUB = 21, FC_FNMSUB = 22, FC_FNMADD = 23,
        RM_RNE = 0, RM_RTZ = 1, RM_RDN = 2, RM_RUP = 3, RM_RMM = 4, RM_DYN = 7
      };
      struct LocalPipeReg {
        llmcpp::u128 fpQueueData{};
        bool valid{}, regValid{};
      };
      struct OtherFirstRegPath {
        uint32_t data{};
        uint8_t fflags{};
        bool isI2F{};
        uint8_t control{};
      };

      // FPExecutionStage's boundary and local control pipelines.
      llmcpp::BV<215> pipeReg;
      llmcpp::DArr<LocalPipeReg, rsd_cfg::FP_EXEC_STAGE_DEPTH - 1> localPipeReg;

      // FP32PipelinedFMA's multiplier and FMAStage1--FMAStage4 registers.
      uint32_t multiplier_lhs{}, multiplier_rhs{};
      llmcpp::u128 multiplier_addend{}, fma_result{};
      bool is_subtract{};
      rsd::FMAStage1RegPath fmaStage1;
      rsd::FMAStage2RegPath fmaStage2;
      rsd::FMAStage3RegPath fmaStage3;
      rsd::FMAStage4RegPath fmaStage4;

      // FP32PipelinedOther's firstStage and delayResult.pipeReg.
      OtherFirstRegPath otherFirstStage;
      llmcpp::DArr<uint64_t, rsd_cfg::FP_EXEC_STAGE_DEPTH - 2> otherPipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint64_t fuOpA{}, fuOpB{}, fuOpC{};
      uint32_t fmaMulLHS{}, fmaMulRHS{}, fmaAddend{};
      uint64_t dataOut{};
      uint8_t fpuCode{}, opType{}, rm{}, fflagsOut{};
      uint8_t flush{};
      bool stall{}, clear{}, regValid{}, isDivSqrt{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // FPExecutionStage.sv with FP32PipelinedFMA.sv and FP32PipelinedOther.sv.
    // ph_state selects the registered results; ph_0/ph_1 resolve operands,
    // flush and replay; ph_next advances the independent arithmetic pipelines.

    // RenameLogic/ActiveListIndexTypes.sv:20 SelectiveFlushDetector.
    LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                               uint8_t tailPtr, bool flushAll,
                                               uint8_t opPtr) {
      if (!detectRange) return false;
      if (flushAll) return true;
      if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
      return opPtr >= headPtr || opPtr < tailPtr;
    }

    LLMCPP_HELPER int Signed10(uint16_t value) {
      return (value & 0x200) ? value - 0x400 : value;
    }
    LLMCPP_HELPER uint16_t Wrap10(int value) {
      return value & 0x3ff;
    }
    LLMCPP_HELPER llmcpp::u128 Mask76(llmcpp::u128 value) {
      return value & ((llmcpp::u128{1} << 76) - 1);
    }
    LLMCPP_HELPER llmcpp::u128 Mask77(llmcpp::u128 value) {
      return value & ((llmcpp::u128{1} << 77) - 1);
    }

    // FP32PipelinedFMA.sv:111 FMAStage0: classify, align and prepare the FMA.
    LLMCPP_HELPER rsd::FMAStage1RegPath FMAStage0(
        uint32_t mullhs, uint32_t mulrhs, uint32_t addend, uint8_t rm,
        uint32_t& mlhs, uint32_t& mrhs, llmcpp::u128& maddend,
        bool& isSubtract) {
      const bool mullhs_sign = sv::bits(mullhs, 31, 1);
      const bool mulrhs_sign = sv::bits(mulrhs, 31, 1);
      const bool addend_sign = sv::bits(addend, 31, 1);
      const uint8_t mullhs_expo = sv::bits(mullhs, 23, 8);
      const uint8_t mulrhs_expo = sv::bits(mulrhs, 23, 8);
      const uint8_t addend_expo = sv::bits(addend, 23, 8);
      const uint32_t mullhs_mant = sv::bits(mullhs, 0, 23);
      const uint32_t mulrhs_mant = sv::bits(mulrhs, 0, 23);
      const uint32_t addend_mant = sv::bits(addend, 0, 23);
      isSubtract = mullhs_sign ^ mulrhs_sign ^ addend_sign;

      const bool mullhs_is_zero = mullhs_expo == 0 && mullhs_mant == 0;
      const bool mulrhs_is_zero = mulrhs_expo == 0 && mulrhs_mant == 0;
      const bool addend_is_zero = addend_expo == 0 && addend_mant == 0;
      const bool mullhs_is_inf = mullhs_expo == 0xff && mullhs_mant == 0;
      const bool mulrhs_is_inf = mulrhs_expo == 0xff && mulrhs_mant == 0;
      const bool addend_is_inf = addend_expo == 0xff && addend_mant == 0;
      const bool mullhs_is_nan = mullhs_expo == 0xff && mullhs_mant != 0;
      const bool mulrhs_is_nan = mulrhs_expo == 0xff && mulrhs_mant != 0;
      const bool addend_is_nan = addend_expo == 0xff && addend_mant != 0;
      const bool invalid_product = (mullhs_is_zero && mulrhs_is_inf) ||
                                   (mullhs_is_inf && mulrhs_is_zero);
      const bool invalid_sum = isSubtract && (mullhs_is_inf || mulrhs_is_inf) &&
                               addend_is_inf && !mullhs_is_nan && !mulrhs_is_nan;
      const bool invalid = (mullhs_is_nan && !sv::bits(mullhs_mant, 22, 1)) ||
                           (mulrhs_is_nan && !sv::bits(mulrhs_mant, 22, 1)) ||
                           (addend_is_nan && !sv::bits(addend_mant, 22, 1)) ||
                           invalid_product || invalid_sum;

      const uint16_t v_mullhs_expo = mullhs_expo == 0 ? 1 : mullhs_expo;
      const uint16_t v_mulrhs_expo = mulrhs_expo == 0 ? 1 : mulrhs_expo;
      const uint16_t mulres_expo = Wrap10(v_mullhs_expo + v_mulrhs_expo - 127);
      bool resIsAddend = false;
      if (addend_is_zero) {
        maddend = 0;
      }
      else {
        const uint16_t v_addend_expo = addend_expo == 0 ? 1 : addend_expo;
        const uint16_t addend_shift = Wrap10(v_addend_expo - mulres_expo + 23);
        const int signed_addend_shift = Signed10(addend_shift);
        const uint32_t addend_significand =
          ((addend_expo != 0 ? 1u : 0u) << 23) | addend_mant;

        bool addend_sticky = false;
        if (signed_addend_shift < -26) {
          addend_sticky = addend_significand != 0;
        }
        else if (signed_addend_shift < 0) {
          const unsigned shift = 26 + signed_addend_shift;
          addend_sticky = ((addend_significand << shift) & 0xffffff) != 0;
        }
        const unsigned alignment = Wrap10(49 - addend_shift);
        llmcpp::u128 aligned_addend = 0;
        if (alignment < 52)
          aligned_addend = llmcpp::u128{addend_significand} << (52 - alignment);
        else if (alignment < 75)
          aligned_addend = (llmcpp::u128{addend_significand} >> (alignment - 52)) & ~llmcpp::u128{1};
        maddend = aligned_addend | addend_sticky;
        resIsAddend = signed_addend_shift > 49 || mullhs_is_zero || mulrhs_is_zero;
      }
      mlhs = ((mullhs_expo != 0 ? 1u : 0u) << 23) | mullhs_mant;
      mrhs = ((mulrhs_expo != 0 ? 1u : 0u) << 23) | mulrhs_mant;

      rsd::FMAStage1RegPath out;
      out.rm = rm;
      out.mulres_expo = mulres_expo;
      out.result_is_inf = addend_is_inf || mullhs_is_inf || mulrhs_is_inf;
      out.result_is_nan = mullhs_is_nan || mulrhs_is_nan || addend_is_nan || invalid;
      out.invalid = invalid;
      out.res_is_addend = resIsAddend;
      out.addend_inexact = !mullhs_is_zero && !mulrhs_is_zero;
      out.mul_sign = mullhs_sign ^ mulrhs_sign;
      out.prop_inf_sign = addend_is_inf ? addend_sign : out.mul_sign;
      out.addend_sign = addend_sign;
      out.is_subtract = isSubtract;
      out.nan = 0x7fc00000;
      out.addend = addend;
      return out;
    }

    // FP32PipelinedFMA.sv:179 FMAStage1 register transfer.
    LLMCPP_HELPER rsd::FMAStage2RegPath FMAStage1(const rsd::FMAStage1RegPath& in) {
      rsd::FMAStage2RegPath out;
      out.rm = in.rm; out.mulres_expo = in.mulres_expo;
      out.result_is_inf = in.result_is_inf; out.result_is_nan = in.result_is_nan;
      out.invalid = in.invalid; out.res_is_addend = in.res_is_addend;
      out.addend_inexact = in.addend_inexact; out.mul_sign = in.mul_sign;
      out.prop_inf_sign = in.prop_inf_sign; out.addend_sign = in.addend_sign;
      out.is_subtract = in.is_subtract; out.nan = in.nan; out.addend = in.addend;
      return out;
    }

    // FP32PipelinedFMA.sv:191 FMAStage2: form the signed accumulator.
    LLMCPP_HELPER rsd::FMAStage3RegPath FMAStage2(
        const rsd::FMAStage2RegPath& in, llmcpp::u128 fmaResult) {
      rsd::FMAStage3RegPath out;
      const bool resIsNegative = !in.res_is_addend && sv::bits(fmaResult, 76, 1);
      uint32_t addendResult = ((sv::bits(in.addend, 23, 8) != 0 ? 1u : 0u) << 26) |
                              (sv::bits(in.addend, 0, 23) << 3);
      if (in.addend_inexact)
        addendResult = (addendResult + (in.is_subtract ? 0x7ffffff : 1)) & 0x7ffffff;
      const uint16_t addendExpo = sv::bits(in.addend, 23, 8) == 0 ? 1 : sv::bits(in.addend, 23, 8);
      out.rm = in.rm;
      out.fma_result = in.res_is_addend ? Mask76(addendResult) : Mask76(fmaResult);
      out.mulres_expo = in.res_is_addend ? Wrap10(addendExpo + 23) : in.mulres_expo;
      out.res_is_negative = resIsNegative;
      out.result_is_inf = in.result_is_inf; out.result_is_nan = in.result_is_nan;
      out.invalid = in.invalid; out.res_is_zero = out.fma_result == 0;
      out.result_sign = in.res_is_addend ? in.addend_sign : (in.mul_sign ^ resIsNegative);
      out.prop_inf_sign = in.prop_inf_sign; out.addend_sign = in.addend_sign;
      out.is_subtract = in.is_subtract; out.nan = in.nan;
      return out;
    }
    // FP32PipelinedFMA.sv:222 FMAStage3: find the leading transition and normalize.
    LLMCPP_HELPER uint8_t FMALeadingZerosCount(llmcpp::u128 value) {
      const uint64_t high = sv::bits(value, 64, 12);
      if (high) return __builtin_clzll(high) - 52;
      const uint64_t low = sv::bits(value, 0, 64);
      return low ? __builtin_clzll(low) + 12 : 75;
    }
    LLMCPP_HELPER rsd::FMAStage4RegPath FMAStage3(const rsd::FMAStage3RegPath& in) {
      rsd::FMAStage4RegPath out;
      out.rm = in.rm; out.fma_result = in.fma_result;
      out.res_is_negative = in.res_is_negative;
      out.result_is_inf = in.result_is_inf; out.result_is_nan = in.result_is_nan;
      out.invalid = in.invalid; out.res_is_zero = in.res_is_zero;
      out.result_sign = in.result_sign; out.prop_inf_sign = in.prop_inf_sign;
      out.addend_sign = in.addend_sign; out.is_subtract = in.is_subtract; out.nan = in.nan;
      if (in.result_is_nan || in.result_is_inf || in.res_is_zero) return out;

      const llmcpp::u128 transitions = Mask76(in.fma_result ^
        ((in.fma_result >> 1) | (llmcpp::u128{in.res_is_negative} << 75)));
      const uint8_t leadingZeros = FMALeadingZerosCount(transitions);
      const uint16_t virtualExpo = Wrap10(in.mulres_expo - leadingZeros + 26);
      const bool subnormal = Signed10(virtualExpo) <= 0;
      const uint16_t shiftBudget = Wrap10(Signed10(in.mulres_expo) + 25);
      const bool shiftTiny = Signed10(shiftBudget) < 0;
      out.normalize_shift = shiftTiny ? 0 : subnormal ? (shiftBudget & 0x7f) : (leadingZeros & 0x7f);
      out.shift_tiny = shiftTiny; out.virtual_expo = virtualExpo; out.subnormal = subnormal;
      return out;
    }

    // FP32PipelinedFMA.sv:284 RoundIncrement.
    LLMCPP_HELPER bool RoundIncrement(uint8_t rm, bool sign, bool negative,
                                      bool lsb, bool guardBit, bool tailBit) {
      switch (rm) {
        case Q::RM_RTZ: return negative && guardBit && tailBit;
        case Q::RM_RDN: return negative ? sign || (guardBit && tailBit)
                                        : sign && (guardBit || tailBit);
        case Q::RM_RUP: return negative ? !sign || (guardBit && tailBit)
                                        : !sign && (guardBit || tailBit);
        case Q::RM_RMM: return guardBit || (negative && tailBit);
        default: return negative ? guardBit || (lsb && tailBit)
                                 : guardBit && (lsb || tailBit);
      }
    }

    // FP32PipelinedFMA.sv:261 FMAStage4: narrow, round and report flags.
    LLMCPP_HELPER uint64_t FMAStage4(const rsd::FMAStage4RegPath& in) {
      const uint64_t specialFlags = uint64_t{in.invalid} << 36;
      if (in.result_is_nan) return uint64_t{in.nan} | specialFlags;
      if (in.result_is_inf)
        return uint64_t{(uint32_t{in.prop_inf_sign} << 31) | 0x7f800000} | specialFlags;
      if (in.res_is_zero) {
        const bool zeroSign = in.is_subtract ? in.rm == Q::RM_RDN : in.addend_sign;
        return uint64_t{uint32_t{zeroSign} << 31} | specialFlags;
      }
      const uint8_t sh = in.normalize_shift;
      // The narrowing cascade selects normalized[75:50] and reduces
      // normalized[49:0] to sticky, where normalized = fma_result << sh.
      const llmcpp::u128 normalized = in.fma_result << sh;
      const uint32_t norm1 = sv::bits(normalized, 50, 26);
      const bool normSticky = sv::bits(normalized, 0, 50) != 0;
      const bool negative = in.res_is_negative && !in.shift_tiny;
      const uint32_t shifterResult = in.shift_tiny ? 0 : (norm1 ^ (negative ? 0x3ffffff : 0));
      const bool sticky = in.shift_tiny ? !in.res_is_zero : normSticky;
      const bool discardedBits = (negative ? (shifterResult & 3) != 3 : (shifterResult & 3) != 0) || sticky;
      const bool roundTail = negative ? (shifterResult & 1) && !sticky : (shifterResult & 1) || sticky;
      const bool roundAway = RoundIncrement(in.rm, in.result_sign, negative,
        sv::bits(shifterResult, 2, 1), sv::bits(shifterResult, 1, 1), roundTail);
      const uint32_t rounded = (shifterResult >> 2) + roundAway;
      const uint32_t resultMant = rounded & 0x7fffff;
      const uint8_t resultExpo = in.subnormal ? sv::bits(rounded, 23, 1) :
        ((in.virtual_expo & 0xff) + sv::bits(rounded, 24, 1)) & 0xff;
      const bool overflow = !in.subnormal && (Signed10(in.virtual_expo) >= 255 ||
        (in.virtual_expo == 254 && sv::bits(rounded, 24, 1)));
      const bool overflowToInf = in.rm == Q::RM_RNE || in.rm == Q::RM_RMM ||
        (in.rm == Q::RM_RDN && in.result_sign) || (in.rm == Q::RM_RUP && !in.result_sign);
      const uint32_t overflowResult = (uint32_t{in.result_sign} << 31) |
        (overflowToInf ? 0x7f800000 : 0x7f7fffff);
      const uint32_t ordinary = (uint32_t{in.result_sign} << 31) |
                                (uint32_t{resultExpo} << 23) | resultMant;
      const uint32_t result = overflow ? overflowResult : ordinary;

      const bool normalCarry = ((shifterResult >> 1) & 0xffffff) == 0xffffff &&
        RoundIncrement(in.rm, in.result_sign, negative, sv::bits(shifterResult, 1, 1),
          sv::bits(shifterResult, 0, 1), negative ? !sticky : sticky);
      const bool tiny = Signed10(in.virtual_expo) < 0 || (in.virtual_expo == 0 && !normalCarry);
      const bool of = overflow;
      const bool uf = tiny && discardedBits;
      const bool nx = discardedBits || overflow;
      const uint8_t fflags = (uint8_t{in.invalid} << 4) | (uint8_t{of} << 2) |
                             (uint8_t{uf} << 1) | nx;
      return uint64_t{result} | (uint64_t{fflags} << 32);
    }
    // FP32PipelinedOther.sv:4 leading_zeros_count.
    LLMCPP_HELPER uint8_t OtherLeadingZerosCount(uint32_t value) {
      return value ? __builtin_clz(value) : 32;
    }

    // FP32PipelinedOther.sv:24-240 classify inputs and prepare conversions.
    LLMCPP_HELPER Q::OtherFirstRegPath OtherFirstInput(
        uint32_t lhs, uint32_t rhs, uint8_t fpuCode, uint8_t rm) {
      Q::OtherFirstRegPath out;
      if (fpuCode < Q::FC_SGNJ || fpuCode > Q::FC_FMV_WX) return out;
      const bool lhsSign = sv::bits(lhs, 31, 1), rhsSign = sv::bits(rhs, 31, 1);
      const uint8_t lhsExpo = sv::bits(lhs, 23, 8), rhsExpo = sv::bits(rhs, 23, 8);
      const uint32_t lhsMant = sv::bits(lhs, 0, 23), rhsMant = sv::bits(rhs, 0, 23);
      const bool lhsZero = lhsExpo == 0 && lhsMant == 0;
      const bool rhsZero = rhsExpo == 0 && rhsMant == 0;
      const bool lhsInf = lhsExpo == 0xff && lhsMant == 0;
      const bool rhsInf = rhsExpo == 0xff && rhsMant == 0;
      const bool lhsNan = lhsExpo == 0xff && lhsMant != 0;
      const bool rhsNan = rhsExpo == 0xff && rhsMant != 0;
      const bool lhsSnan = lhsNan && !sv::bits(lhsMant, 22, 1);
      const bool rhsSnan = rhsNan && !sv::bits(rhsMant, 22, 1);
      const bool lhsSubnormal = lhsExpo == 0 && lhsMant != 0;
      const bool lhsNormal = !(lhsZero || lhsInf || lhsNan || lhsSubnormal);
      const bool lhsSmaller = (lhs < rhs) ^ (lhsSign || rhsSign);
      const bool lhsEqual = lhs == rhs || (lhsZero && rhsZero);
      switch (fpuCode) {
        case Q::FC_SGNJ: out.data = (uint32_t{rhsSign} << 31) | (lhs & 0x7fffffff); break;
        case Q::FC_SGNJN: out.data = (uint32_t{!rhsSign} << 31) | (lhs & 0x7fffffff); break;
        case Q::FC_SGNJX: out.data = ((uint32_t{lhsSign} ^ uint32_t{rhsSign}) << 31) | (lhs & 0x7fffffff); break;
        case Q::FC_FMIN:
          if (lhsNan && rhsNan) out.data = 0x7fc00000;
          else if (lhsNan) out.data = rhs;
          else if (rhsNan) out.data = lhs;
          else out.data = lhsSmaller ? lhs : rhs;
          out.fflags = (lhsSnan || rhsSnan) << 4;
          break;
        case Q::FC_FMAX:
          if (lhsNan && rhsNan) out.data = 0x7fc00000;
          else if (lhsNan) out.data = rhs;
          else if (rhsNan) out.data = lhs;
          else out.data = lhsSmaller ? rhs : lhs;
          out.fflags = (lhsSnan || rhsSnan) << 4;
          break;
        case Q::FC_FMV_WX:
        case Q::FC_FMV_XW: out.data = lhs; break;
        case Q::FC_FCVT_SW:
        case Q::FC_FCVT_SWU: {
      const bool i2fSign = fpuCode == Q::FC_FCVT_SW && lhsSign;
      const uint32_t i2fTransitions = lhs ^ ((lhs >> 1) | (uint32_t{i2fSign} << 31));
      const uint8_t i2fLzc = OtherLeadingZerosCount(i2fTransitions);
      const uint8_t i2fLeadingZeros = i2fSign && i2fLzc == 32 ? 31 : i2fLzc;
      const uint32_t i2fShifted = i2fLeadingZeros >= 32 ? 0 : lhs << i2fLeadingZeros;

          out.data = (i2fShifted & 0xffffff80) |
                     (uint32_t{(i2fShifted & 0x7f) != 0} << 6) | i2fLeadingZeros;
          out.isI2F = true;
          out.control = (uint8_t{i2fSign} << 3) | rm;
          break;
        }
        case Q::FC_FCVT_WS:
        case Q::FC_FCVT_WUS: {
      const bool fmtUnsigned = fpuCode == Q::FC_FCVT_SWU || fpuCode == Q::FC_FCVT_WUS;

      const bool f2iSmall = lhsExpo <= 126;
      const bool f2iShiftRange = lhsExpo >= 127 && lhsExpo <= 157;
      const uint8_t f2iShiftAmount = (158 - lhsExpo) & 31;
      const uint64_t f2iShifted = ((uint64_t{1} << 54) | (uint64_t{lhsMant} << 31)) >> f2iShiftAmount;
      const bool f2iLsb = f2iShiftRange && sv::bits(f2iShifted, 23, 1);
      const bool f2iGuard = lhsExpo == 126 || (f2iShiftRange && sv::bits(f2iShifted, 22, 1));
      const bool f2iSmallSticky = (lhsExpo == 0 || lhsExpo == 126) ? lhsMant != 0 : true;
      const bool f2iSticky = (f2iSmall && f2iSmallSticky) ||
                             (f2iShiftRange && sv::bits(f2iShifted, 0, 22) != 0);
      bool f2iRoundUp = false;
      switch (rm) {
        case Q::RM_RNE: f2iRoundUp = f2iGuard && (f2iLsb || f2iSticky); break;
        case Q::RM_RTZ: f2iRoundUp = false; break;
        case Q::RM_RDN: f2iRoundUp = (f2iGuard || f2iSticky) && lhsSign; break;
        case Q::RM_RUP: f2iRoundUp = (f2iGuard || f2iSticky) && !lhsSign; break;
        case Q::RM_RMM: f2iRoundUp = f2iGuard; break;
        default: f2iRoundUp = false; break;
      }
      uint32_t f2iIntResult = 0;
      if (f2iSmall) {
        f2iIntResult = 0;
      }
      else if (f2iShiftRange) {
        f2iIntResult = sv::bits(f2iShifted, 23, 32);
      }
      else if (lhsExpo == 158) {
        if (fmtUnsigned) f2iIntResult = lhsSign ? 0 : (0x80000000 | (lhsMant << 8));
        else f2iIntResult = lhsSign ? 0x80000000 : 0x7fffffff;
      }
      else {
        if (fmtUnsigned) f2iIntResult = !lhsNan && lhsSign ? 0 : 0xffffffff;
        else f2iIntResult = !lhsNan && lhsSign ? 0x80000000 : 0x7fffffff;
      }
      const bool f2iNegativeUnsigned = fmtUnsigned && lhsSign;
      const bool f2iNeedsRound = lhsExpo <= 157 && !f2iNegativeUnsigned;
      const uint32_t f2iPrepared = lhsExpo <= 157 && f2iNegativeUnsigned ? 0 : f2iIntResult;
      const bool f2iInvalid = lhsExpo >= 159 ||
        (!fmtUnsigned && lhsExpo == 158 && (!lhsSign || (lhsSign && lhsMant != 0))) ||
        (fmtUnsigned && lhsSign && (lhsExpo >= 127 || f2iRoundUp));
      const bool f2iInexact = !f2iInvalid && (f2iGuard || f2iSticky);

          out.data = f2iPrepared;
          out.fflags = (uint8_t{f2iInvalid} << 4) | f2iInexact;
          if (f2iNeedsRound)
            out.control = 0x8 | (uint8_t{f2iRoundUp} << 2) | (uint8_t{lhsSign} << 1);
          break;
        }
        case Q::FC_FEQ:
          out.data = (lhsNan || rhsNan) ? 0 : lhsEqual;
          out.fflags = (lhsSnan || rhsSnan) << 4;
          break;
        case Q::FC_FLT:
          out.data = (lhsNan || rhsNan) ? 0 : (lhsSmaller && !lhsEqual);
          out.fflags = (lhsNan || rhsNan) << 4;
          break;
        case Q::FC_FLE:
          out.data = (lhsNan || rhsNan) ? 0 : (lhsSmaller || lhsEqual);
          out.fflags = (lhsNan || rhsNan) << 4;
          break;
        case Q::FC_FCLASS:
          out.data = (uint32_t{lhsNan && !lhsSnan} << 9) | (uint32_t{lhsSnan} << 8) |
            (uint32_t{!lhsSign && lhsInf} << 7) | (uint32_t{!lhsSign && lhsNormal} << 6) |
            (uint32_t{!lhsSign && lhsSubnormal} << 5) | (uint32_t{!lhsSign && lhsZero} << 4) |
            (uint32_t{lhsSign && lhsZero} << 3) | (uint32_t{lhsSign && lhsSubnormal} << 2) |
            (uint32_t{lhsSign && lhsNormal} << 1) | (lhsSign && lhsInf);
          break;
        default: break;
      }
      return out;
    }

    // FP32PipelinedOther.sv:258-298 complete the saved conversion.
    LLMCPP_HELPER uint64_t OtherNextResult(const Q::OtherFirstRegPath& in) {
      if (in.isI2F) {
        const uint32_t rawSignificand = sv::bits(in.data, 8, 24);
        const bool rawGuard = sv::bits(in.data, 7, 1), rawSticky = sv::bits(in.data, 6, 1);
        const uint8_t leadingZeros = sv::bits(in.data, 0, 6);
        const bool sign = sv::bits(in.control, 3, 1);
        const uint8_t rm = sv::bits(in.control, 0, 3);
        const uint32_t significand = rawSignificand ^ (sign ? 0xffffff : 0);
        const bool guard = rawGuard ^ sign;
        const bool tail = sign ? !rawSticky : rawSticky;
        bool roundUp = false;
        switch (rm) {
          case Q::RM_RNE: roundUp = sign ? guard || ((significand & 1) && tail)
                                              : guard && ((significand & 1) || tail); break;
          case Q::RM_RTZ: roundUp = sign && guard && tail; break;
          case Q::RM_RDN: roundUp = sign; break;
          case Q::RM_RUP: roundUp = sign ? guard && tail : guard || tail; break;
          case Q::RM_RMM: roundUp = guard || (sign && tail); break;
          default: roundUp = sign && guard && tail; break;
        }
        const uint32_t rounded = significand + roundUp;
        const uint8_t expo = leadingZeros == 32 ? 0 : (158 - leadingZeros + sv::bits(rounded, 24, 1)) & 0xff;
        const uint32_t result = (uint32_t{sign} << 31) | (uint32_t{expo} << 23) | (rounded & 0x7fffff);
        return uint64_t{result} | (uint64_t{rawGuard || rawSticky} << 32);
      }

      const bool needsRound = sv::bits(in.control, 3, 1);
      const bool f2iRoundUp = sv::bits(in.control, 2, 1);
      const bool f2iSign = sv::bits(in.control, 1, 1);
      const uint32_t f2iRounded = in.data + f2iRoundUp;
      const uint32_t f2iSignedResult = f2iSign ? 0 - f2iRounded : f2iRounded;
      const uint32_t result = needsRound ? f2iSignedResult : in.data;
      return uint64_t{result} | (uint64_t{in.fflags} << 32);
    }

    // FPExecutionStage.sv:259-285 final-stage result and flag selection.
    LLMCPP_HELPER uint8_t LastOpType(const Q& q) {
      return rsd::pk::FPIssueQueueEntry::fpOpInfo_opType(
        q.localPipeReg[rsd_cfg::FP_EXEC_STAGE_DEPTH - 2].fpQueueData);
    }
    LLMCPP_HELPER uint64_t DataOutAndFlags(const Q& q, uint8_t& fflags) {
      const auto& last = q.localPipeReg[rsd_cfg::FP_EXEC_STAGE_DEPTH - 2];
      const uint8_t opType = LastOpType(q);
      if (opType == Q::FP_MOP_TYPE_DIV || opType == Q::FP_MOP_TYPE_SQRT) {
        fflags = 0;
        return 0;
      }
      const uint64_t result = opType == Q::FP_MOP_TYPE_ADD || opType == Q::FP_MOP_TYPE_MUL ||
        opType == Q::FP_MOP_TYPE_FMA ? FMAStage4(q.fmaStage4) : q.otherPipeReg[0];
      fflags = sv::bits(result, 32, 5);
      return (uint64_t{last.regValid} << 32) | sv::bits(result, 0, 32);
    }

    LLMCPP_HELPER bool PipelineFlush(const In_1& in, const Q& q, int stage) {
      const uint8_t ptr = stage == 0 ?
        FPExecutionStage_io::prev_nextStage_t::fpQueueData_activeListPtr(q.pipeReg) :
        rsd::pk::FPIssueQueueEntry::activeListPtr(q.localPipeReg[stage - 1].fpQueueData);
      return SelectiveFlushDetector(in.recovery_toRecoveryPhase,
        in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
        in.recovery_flushAllInsns, ptr);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 4 outputs:
    //   bypass_fpCtrlIn_0 bypass_fpDstRegDataOut_0 fpDivSqrtUnit_is_divide scheduler_fpRecordData_0
    using Prev = FPExecutionStage_io::prev_nextStage_t;
    out.bypass_fpCtrlIn_0 = Prev::bCtrl(q.pipeReg);
    t.dataOut = DataOutAndFlags(q, t.fflagsOut);
    out.bypass_fpDstRegDataOut_0 = t.dataOut;
    out.fpDivSqrtUnit_is_divide = Prev::fpQueueData_fpOpInfo_fpuCode(q.pipeReg) == Q::FC_DIV;
    out.scheduler_fpRecordData_0 = q.localPipeReg[0].fpQueueData;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   fpDivSqrtUnit_dataInA fpDivSqrtUnit_dataInB fpDivSqrtUnit_rm fpDivSqrtUnit_stall
    //   inputs that become readable at this phase (11):
    //     bypass_fpSrcRegDataOutA_0 bypass_fpSrcRegDataOutB_0 bypass_fpSrcRegDataOutC_0 csrUnit_frm ctrl_backEnd
    //     fpDivSqrtUnit_Reserved port_rst recovery_flushRangeHeadPtr recovery_flushRangeTailPtr
    //     recovery_toRecoveryPhase scheduler_fpDivSqrtIsIssued
    using Prev = FPExecutionStage_io::prev_nextStage_t;
    using Ctrl = FPExecutionStage_io::ctrl_backEnd_t;
    using PReg = FPExecutionStage_io::bypass_fpSrcRegDataOutA_t;
    t.fuOpA = Prev::bCtrl_rA_valid(q.pipeReg) ? in.bypass_fpSrcRegDataOutA_0 : Prev::operandA(q.pipeReg);
    t.fuOpB = Prev::bCtrl_rB_valid(q.pipeReg) ? in.bypass_fpSrcRegDataOutB_0 : Prev::operandB(q.pipeReg);
    t.fuOpC = Prev::bCtrl_rC_valid(q.pipeReg) ? in.bypass_fpSrcRegDataOutC_0 : Prev::operandC(q.pipeReg);
    t.fpuCode = Prev::fpQueueData_fpOpInfo_fpuCode(q.pipeReg);
    t.opType = Prev::fpQueueData_fpOpInfo_opType(q.pipeReg);
    const uint8_t stRM = Prev::fpQueueData_fpOpInfo_rm(q.pipeReg);
    t.rm = stRM == Q::RM_DYN ? in.csrUnit_frm : stRM;
    t.stall = Ctrl::stall(in.ctrl_backEnd);
    t.clear = Ctrl::clear(in.ctrl_backEnd);
    t.regValid =
      (Prev::fpQueueData_fpOpInfo_operandTypeA(q.pipeReg) != Q::OOT_REG || PReg::valid(t.fuOpA)) &&
      (Prev::fpQueueData_fpOpInfo_operandTypeB(q.pipeReg) != Q::OOT_REG || PReg::valid(t.fuOpB)) &&
      (Prev::fpQueueData_fpOpInfo_operandTypeC(q.pipeReg) != Q::OOT_REG || PReg::valid(t.fuOpC));
    t.isDivSqrt = t.opType == Q::FP_MOP_TYPE_DIV || t.opType == Q::FP_MOP_TYPE_SQRT;

    const uint32_t opA = PReg::data(t.fuOpA), opB = PReg::data(t.fuOpB), opC = PReg::data(t.fuOpC);
    t.fmaMulLHS = (t.fpuCode == Q::FC_FNMSUB || t.fpuCode == Q::FC_FNMADD) ? opA ^ 0x80000000 : opA;
    t.fmaMulRHS = (t.fpuCode == Q::FC_ADD || t.fpuCode == Q::FC_SUB) ? 0x3f800000 : opB;
    if (t.fpuCode == Q::FC_MUL) t.fmaAddend = (opA ^ opB) & 0x80000000;
    else if (t.fpuCode == Q::FC_ADD) t.fmaAddend = opB;
    else if (t.fpuCode == Q::FC_SUB) t.fmaAddend = opB ^ 0x80000000;
    else t.fmaAddend = (t.fpuCode == Q::FC_FMSUB || t.fpuCode == Q::FC_FNMADD) ? opC ^ 0x80000000 : opC;

    out.fpDivSqrtUnit_dataInA = opA;
    out.fpDivSqrtUnit_dataInB = opB;
    out.fpDivSqrtUnit_rm = t.rm;
    out.fpDivSqrtUnit_stall = t.stall;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 3 outputs:
    //   fpDivSqrtUnit_Req port_nextStage_0 scheduler_fpRecordEntry
    //   inputs that become readable at this phase (1):
    //     recovery_flushAllInsns
    using Prev = FPExecutionStage_io::prev_nextStage_t;
    using Next = FPExecutionStage_io::port_nextStage_t;
    t.flush = 0;
    for (int j = 0; j < rsd_cfg::FP_EXEC_STAGE_DEPTH; ++j)
      if (PipelineFlush(in, q, j)) t.flush |= 1u << j;

    out.fpDivSqrtUnit_Req = in.fpDivSqrtUnit_Reserved && !in.port_rst && !t.stall && !t.clear &&
      !(t.flush & 1) && Prev::valid(q.pipeReg) && t.isDivSqrt && t.regValid;
    out.scheduler_fpRecordEntry = !t.stall && !t.clear && !(t.flush & 2) &&
      q.localPipeReg[0].valid && !q.localPipeReg[0].regValid;

    const auto& last = q.localPipeReg[rsd_cfg::FP_EXEC_STAGE_DEPTH - 2];
    out.port_nextStage_0 = {};
    Next::set_fpQueueData(out.port_nextStage_0, last.fpQueueData);
    Next::set_fflagsOut(out.port_nextStage_0, t.fflagsOut);
    Next::set_valid(out.port_nextStage_0, !(t.stall || t.clear || in.port_rst ||
      (t.flush & (1u << (rsd_cfg::FP_EXEC_STAGE_DEPTH - 1)))) && last.valid);
    Next::set_dataOut(out.port_nextStage_0, t.dataOut);
    Next::set_divSqrtStarted(out.port_nextStage_0, last.regValid);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    using Prev = FPExecutionStage_io::prev_nextStage_t;

    // The arithmetic units have no stall or reset input and advance every edge.
    bool isSub = false;
    uint32_t mlhs = 0, mrhs = 0;
    llmcpp::u128 maddend = 0;
    d.fmaStage1 = FMAStage0(t.fmaMulLHS, t.fmaMulRHS, t.fmaAddend, t.rm,
                            mlhs, mrhs, maddend, isSub);
    d.multiplier_lhs = mlhs; d.multiplier_rhs = mrhs;
    d.multiplier_addend = maddend; d.is_subtract = isSub;
    const uint64_t product = uint64_t{q.multiplier_lhs} * q.multiplier_rhs;
    const llmcpp::u128 alignedProduct = llmcpp::u128{product} << 3;
    d.fma_result = Mask77(q.is_subtract ? alignedProduct - q.multiplier_addend
                                        : alignedProduct + q.multiplier_addend);
    d.fmaStage2 = FMAStage1(q.fmaStage1);
    d.fmaStage3 = FMAStage2(q.fmaStage2, q.fma_result);
    d.fmaStage4 = FMAStage3(q.fmaStage3);

    d.otherFirstStage = OtherFirstInput(sv::bits(t.fuOpA, 0, 32), sv::bits(t.fuOpB, 0, 32),
                                        t.fpuCode, t.rm);
    constexpr int resultDelay = rsd_cfg::FP_EXEC_STAGE_DEPTH - 2;
    for (int i = 1; i < resultDelay; ++i) d.otherPipeReg.at(i - 1) = q.otherPipeReg[i];
    d.otherPipeReg.at(resultDelay - 1) = OtherNextResult(q.otherFirstStage);

    // FPExecutionStage.sv:72 localPipeReg synchronous reset/clear and stall.
    if (in.port_rst || t.clear) {
      for (int j = 0; j < rsd_cfg::FP_EXEC_STAGE_DEPTH - 1; ++j) {
        d.localPipeReg.at(j).valid = false;
        d.localPipeReg.at(j).regValid = false;
      }
    }
    else if (!t.stall) {
      d.localPipeReg.at(0).valid = (t.flush & 1) ? false : Prev::valid(q.pipeReg);
      d.localPipeReg.at(0).regValid = t.regValid;
      d.localPipeReg.at(0).fpQueueData = Prev::fpQueueData(q.pipeReg);
      for (int j = 1; j < rsd_cfg::FP_EXEC_STAGE_DEPTH - 1; ++j) {
        d.localPipeReg.at(j).valid = (t.flush & (1u << j)) ? false : q.localPipeReg[j - 1].valid;
        d.localPipeReg.at(j).regValid = q.localPipeReg[j - 1].regValid;
        d.localPipeReg.at(j).fpQueueData = q.localPipeReg[j - 1].fpQueueData;
      }
    }

    // FPExecutionStage.sv:102 boundary pipeReg resets only its valid bit.
    if (in.port_rst) Prev::set_valid(d.pipeReg, 0);
    else if (!t.stall) d.pipeReg = in.prev_nextStage_0;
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
