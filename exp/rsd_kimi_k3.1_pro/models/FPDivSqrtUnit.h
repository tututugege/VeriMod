// FPDivSqrtUnit model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module FPDivSqrtUnit, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/FPDivSqrtUnit_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/FPDivSqrtUnit_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/FPDivSqrtUnit_io.h"
struct FPDivSqrtUnit {
  using In = FPDivSqrtUnit_In; using Out = FPDivSqrtUnit_Out; using Care = FPDivSqrtUnit_Care; using Out_S = FPDivSqrtUnit_Out_S;
  using In_0 = FPDivSqrtUnit_In_0; using Out_0 = FPDivSqrtUnit_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      // FPDivSqrtUnit.sv controller registers (the configured issue width is one).
      uint8_t regPhase{};
      uint8_t regActiveListPtr{};
      uint8_t regOpDst{};
      bool regPassedRW{};
      // FP32DivSqrter.sv iterative engine registers.
      uint8_t regDivPhase{};
      uint8_t regCounter{};
      rsd::FDivSqrtRegPath regData{};
      uint32_t regResult{};
      uint8_t regFFlags{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // FPDivSqrtUnit.sv always_comb results, shared with ph_next.
      uint8_t nextPhase{};
      uint8_t nextActiveListPtr{};
      uint8_t nextOpDst{};
      bool nextPassedRW{};
      bool flush{}, req{}, writeValid{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // FPDivSqrtUnit.sv and its FP32DivSqrter child. ph_state exposes retained
    // results and reservation metadata; ph_0 resolves recovery and controller
    // handshakes; ph_next advances the controller and iterative SRT engine.

    // RenameLogic/ActiveListIndexTypes.sv:20 SelectiveFlushDetector.
    LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                               uint8_t tailPtr, bool flushAll,
                                               uint8_t opPtr) {
      if (!detectRange) return false;
      if (flushAll) return true;
      if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
      return opPtr >= headPtr || opPtr < tailPtr;
    }

    // FP32DivSqrter.sv:17 radix-4 SRT digit selection, including signed rem.
    LLMCPP_HELPER uint8_t srt_table(uint8_t rem, uint8_t div) {
      const uint8_t th12 = div < 1 ? 6 : div < 2 ? 7 : div < 4 ? 8 :
                           div < 5 ? 9 : div < 6 ? 10 : 11;
      const uint8_t th01 = div < 2 ? 2 : div < 6 ? 3 : 4;
      const int signed_rem = (rem & 32) ? rem - 64 : rem;
      if (signed_rem < -th12) return 6;
      if (signed_rem < -th01) return 7;
      if (signed_rem < th01) return 0;
      if (signed_rem < th12) return 1;
      return 2;
    }

    // FP32DivSqrter.sv:30 leading_zeros_count for a 23-bit significand.
    LLMCPP_HELPER uint8_t leading_zeros_count(uint32_t x) {
      for (uint8_t count = 0; count <= 22; count++) {
        if ((x >> (22 - count)) != 0) return count;
      }
      return 23;
    }

    // FP32DivSqrter.sv:38 RoundAdjustment returns {decrement, increment}.
    LLMCPP_HELPER uint8_t RoundAdjustment(uint8_t mode, bool sign, bool lsb,
                                           bool guard_bit, bool sticky_bit,
                                           bool rem_negative, bool rem_positive) {
      bool increment = false;
      bool decrement = false;
      if (mode == 1 || mode == 2 || mode == 3) {
        if ((mode == 2 && sign) || (mode == 3 && !sign))
          increment = guard_bit || sticky_bit || rem_positive;
        else
          decrement = !guard_bit && !sticky_bit && rem_negative;
      }
      else if (mode == 4) {
        increment = guard_bit && (sticky_bit || !rem_negative);
      }
      else {
        increment = guard_bit &&
                    (sticky_bit || rem_positive || (!rem_negative && lsb));
      }
      return (decrement ? 2 : 0) | (increment ? 1 : 0);
    }

    LLMCPP_HELPER int Signed10(uint16_t value) {
      return (value & 0x200) ? value - 0x400 : value;
    }
    LLMCPP_HELPER uint16_t Wrap10(int value) {
      return value & 0x3ff;
    }

    // FP32DivSqrter.sv:69-100 input classification and request capture.
    LLMCPP_HELPER void CaptureRequest(const In& in, rsd::FDivSqrtRegPath& nextData) {
      const uint32_t lhs = in.port_dataInA;
      const uint32_t rhs = in.port_dataInB;
      const bool lhs_sign = (lhs >> 31) != 0;
      const bool rhs_sign = (rhs >> 31) != 0;
      const uint8_t lhs_expo = (lhs >> 23) & 0xff;
      const uint8_t rhs_expo = (rhs >> 23) & 0xff;
      const uint32_t lhs_mant = lhs & 0x7fffff;
      const uint32_t rhs_mant = rhs & 0x7fffff;
      const bool is_divide = in.port_is_divide;
      const bool lhs_is_zero = lhs_expo == 0 && lhs_mant == 0;
      const bool rhs_is_zero = rhs_expo == 0 && rhs_mant == 0;
      const bool lhs_is_inf = lhs_expo == 0xff && lhs_mant == 0;
      const bool rhs_is_inf = rhs_expo == 0xff && rhs_mant == 0;
      const bool lhs_is_nan = lhs_expo == 0xff && lhs_mant != 0;
      const bool rhs_is_nan = rhs_expo == 0xff && rhs_mant != 0;
      const bool lhs_is_neg = lhs_sign && lhs != 0x80000000;
      const uint8_t lhs_lzc = leading_zeros_count(lhs_mant);
      const uint8_t rhs_lzc = leading_zeros_count(rhs_mant);

      nextData.v_lhs_expo = lhs_expo == 0 ? Wrap10(-lhs_lzc) : lhs_expo;
      nextData.v_rhs_expo = rhs_expo == 0 ? Wrap10(-rhs_lzc) : rhs_expo;
      nextData.v_lhs_mant = lhs_expo == 0 ?
        ((lhs_mant << (lhs_lzc + 1)) & 0xffffff) : (0x800000 | lhs_mant);
      nextData.v_rhs_mant = rhs_expo == 0 ?
        ((rhs_mant << (rhs_lzc + 1)) & 0xffffff) : (0x800000 | rhs_mant);
      nextData.rm = in.port_rm;
      nextData.result_sign = is_divide && (lhs_sign != rhs_sign);
      nextData.lhs_sign = lhs_sign;
      nextData.is_divide = is_divide;
      nextData.res_is_nan = is_divide ?
        (lhs_is_nan || rhs_is_nan || (lhs_is_zero && rhs_is_zero) ||
         (lhs_is_inf && rhs_is_inf)) : (lhs_is_nan || lhs_is_neg);
      nextData.res_is_inf = is_divide ? (lhs_is_inf || rhs_is_zero) :
                                         (!lhs_sign && lhs_is_inf);
      nextData.res_is_zero = is_divide ? (lhs_is_zero || rhs_is_inf) : lhs_is_zero;
      nextData.invalid = is_divide ?
        ((lhs_is_nan && !(lhs_mant & 0x400000)) ||
         (rhs_is_nan && !(rhs_mant & 0x400000)) ||
         (lhs_is_zero && rhs_is_zero) || (lhs_is_inf && rhs_is_inf)) :
        ((lhs_is_nan && !(lhs_mant & 0x400000)) || (lhs_is_neg && !lhs_is_nan));
      nextData.divide_by_zero = is_divide && rhs_is_zero && !lhs_is_zero &&
                                !lhs_is_inf && !lhs_is_nan;
      nextData.nan = 0x7fc00000;
    }

    // FP32DivSqrter.sv:103-114 preparation and initial SRT remainder/quotient.
    LLMCPP_HELPER void Preparation(const rsd::FDivSqrtRegPath& regData,
                                   rsd::FDivSqrtRegPath& nextData,
                                   uint8_t& nextCounter) {
      const bool dividend_normalize = regData.v_lhs_mant < regData.v_rhs_mant;
      const uint16_t virtual_expo = Wrap10(Signed10(regData.v_lhs_expo) -
        Signed10(regData.v_rhs_expo) + 127 - (dividend_normalize ? 1 : 0));
      nextData.virtual_expo = virtual_expo;
      nextData.subnormal = regData.is_divide && Signed10(virtual_expo) <= 0;
      if (regData.is_divide) {
        nextData.rem = dividend_normalize ? (regData.v_lhs_mant << 1) : regData.v_lhs_mant;
        nextData.quo = 0;
        nextCounter = 24;
      }
      else {
        nextData.rem = ((regData.v_lhs_expo & 1) ?
          (regData.v_lhs_mant << 1) - 0x1e40000 :
          (regData.v_lhs_mant << 2) - 0x2400000) & 0x7ffffff;
        nextData.quo = (regData.v_lhs_expo & 1) ? 0x1600000 : 0x1800000;
        nextCounter = 22;
      }
    }

    // FP32DivSqrter.sv:117-136 one radix-4 SRT iteration.
    LLMCPP_HELPER void SRTStep(const rsd::FDivSqrtRegPath& regData,
                               uint8_t regCounter, uint32_t& rem, uint32_t& quo) {
      const uint32_t old_rem = regData.rem;
      const uint32_t old_quo = regData.quo;
      const uint8_t div = regData.is_divide ?
        ((regData.v_rhs_mant >> 20) & 7) :
        (((old_quo >> 22) & 8) | ((old_quo >> 21) & 7));
      const uint8_t q = srt_table((old_rem >> 21) & 0x3f, div);
      if (q == 2) {
        rem = regData.is_divide ? (old_rem << 2) - (regData.v_rhs_mant << 3) :
          (old_rem << 2) - ((old_quo & 0x1ffffff) << 2) - (4u << regCounter);
      }
      else if (q == 1) {
        rem = regData.is_divide ? (old_rem << 2) - (regData.v_rhs_mant << 2) :
          (old_rem << 2) - (old_quo << 1) - (1u << regCounter);
      }
      else if (q == 7) {
        rem = regData.is_divide ? (old_rem << 2) + (regData.v_rhs_mant << 2) :
          (old_rem << 2) + (old_quo << 1) - (1u << regCounter);
      }
      else if (q == 6) {
        rem = regData.is_divide ? (old_rem << 2) + (regData.v_rhs_mant << 3) :
          (old_rem << 2) + ((old_quo & 0x1ffffff) << 2) - (4u << regCounter);
      }
      else {
        rem = old_rem << 2;
      }
      rem &= 0x7ffffff;
      quo = q >= 6 ? (old_quo - ((4u - q) << regCounter)) :
                     (old_quo + (q << regCounter));
      quo &= 0x3ffffff;
    }

    // FP32DivSqrter.sv:138-189 rounding, overflow, and exception flags.
    LLMCPP_HELPER void Rounding(const rsd::FDivSqrtRegPath& regData,
                                uint32_t& final_result, uint8_t& nextFFlags) {
      const int virtual_expo_signed = Signed10(regData.virtual_expo);
      const bool very_tiny = regData.is_divide && virtual_expo_signed <= -24;
      const uint64_t quo24 = regData.quo & 0xffffff;
      uint64_t before_round;
      if (very_tiny)
        before_round = 1;
      else if (regData.subnormal)
        before_round = (0x800000000000ull | (quo24 << 23)) >> -virtual_expo_signed;
      else
        before_round = quo24 << 24;

      const bool rem_negative = (regData.rem & 0x4000000) != 0;
      const bool rem_positive = !rem_negative && regData.rem != 0;
      const uint8_t round_adjustment = RoundAdjustment(regData.rm,
        regData.result_sign, (before_round >> 25) & 1, (before_round >> 24) & 1,
        (before_round & 0xffffff) != 0, rem_negative, rem_positive);
      const bool increment = round_adjustment & 1;
      const bool decrement = round_adjustment & 2;
      const uint64_t upper = (before_round >> 25) & 0x7fffff;
      const bool exp_plus_one = (increment && upper == 0x7fffff) ||
        (regData.subnormal && decrement && upper == 0);
      // The generate loop is exactly an increment/decrement at bit 25.
      const uint32_t result_mant = (upper + (increment ? 1 : 0) -
                                    (decrement ? 1 : 0)) & 0x7fffff;
      const uint8_t result_expo = ((regData.is_divide ?
        (regData.subnormal ? 0 : (regData.virtual_expo & 0xff)) :
        (((regData.v_lhs_expo >> 1) & 0xff) + (regData.v_lhs_expo & 1) + 63)) +
        (exp_plus_one ? 1 : 0)) & 0xff;
      const uint32_t inf = (regData.result_sign ? 0x80000000 : 0) | 0x7f800000;
      const bool zero_sign = regData.is_divide ? regData.result_sign : regData.lhs_sign;
      const uint32_t zero = zero_sign ? 0x80000000 : 0;
      const bool finite_nonzero = !regData.res_is_nan && !regData.res_is_inf &&
        regData.v_lhs_mant != 0 && (!regData.is_divide || regData.v_rhs_expo != 255);
      const bool overflow = finite_nonzero && regData.is_divide &&
        (virtual_expo_signed >= 255 ||
         (regData.virtual_expo == 254 && exp_plus_one));
      const bool overflow_to_inf = regData.rm == 0 || regData.rm == 4 ||
        (regData.rm == 2 && regData.result_sign) ||
        (regData.rm == 3 && !regData.result_sign);
      const uint32_t overflow_result = overflow_to_inf ? inf :
        ((regData.result_sign ? 0x80000000 : 0) | 0x7f7fffff);
      if (regData.res_is_nan)
        final_result = regData.nan;
      else if (regData.res_is_zero)
        final_result = zero;
      else if (regData.res_is_inf)
        final_result = inf;
      else if (overflow)
        final_result = overflow_result;
      else
        final_result = (regData.result_sign ? 0x80000000 : 0) |
                       (result_expo << 23) | result_mant;

      const bool inexact = finite_nonzero &&
        (overflow || (before_round & 0x1ffffff) != 0 || regData.rem != 0);
      const uint8_t normal_round_adjustment = RoundAdjustment(regData.rm,
        regData.result_sign, (regData.quo >> 1) & 1, regData.quo & 1,
        false, rem_negative, rem_positive);
      const bool normal_exp_plus_one =
        ((regData.quo >> 1) & 0x7fffff) == 0x7fffff &&
        (normal_round_adjustment & 1);
      const bool tiny = regData.is_divide && (virtual_expo_signed < 0 ||
        (regData.virtual_expo == 0 && !normal_exp_plus_one));
      nextFFlags = (regData.invalid ? 16 : 0) | (regData.divide_by_zero ? 8 : 0) |
                   (overflow ? 4 : 0) | ((tiny && inexact) ? 2 : 0) |
                   (inexact ? 1 : 0);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 5 outputs:
    //   port_DataOut port_FFlagsOut_0 port_Reserved port_pendingDst_0 port_writePtr
    out.port_DataOut = q.regResult;
    out.port_FFlagsOut_0 = q.regFFlags;
    out.port_Reserved = q.regPhase == 1;
    out.port_pendingDst_0 = q.regOpDst;
    out.port_writePtr = q.regActiveListPtr;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 3 outputs:
    //   port_Busy port_Free port_writeValid
    //   inputs that become readable at this phase (16):
    //     port_Acquire port_Req port_acquireActiveListPtr port_acquireOpDst_0 port_dataInA port_dataInB
    //     port_is_divide port_passedRW port_rm port_rst port_stall port_writeReady recovery_flushAllInsns
    //     recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    // FPDivSqrtUnit.sv:64-147 recovery, handshakes, and next controller phase.
    t.flush = q.regPhase != 0 && SelectiveFlushDetector(
      in.recovery_toRecoveryPhase, in.recovery_flushRangeHeadPtr,
      in.recovery_flushRangeTailPtr, in.recovery_flushAllInsns,
      q.regActiveListPtr);
    t.req = in.port_Req && q.regPhase == 1 && !in.port_rst &&
            !in.port_stall && !t.flush;
    t.nextPhase = q.regPhase;
    t.nextActiveListPtr = q.regActiveListPtr;
    t.nextOpDst = q.regOpDst;
    t.nextPassedRW = q.regPassedRW || in.port_passedRW;
    t.writeValid = q.regPhase == 3 && q.regPassedRW && !in.port_rst &&
                   !in.port_stall && !t.flush;

    if (q.regPhase == 0) {
      if (in.port_Acquire && !in.port_rst && !in.port_stall) {
        t.nextPhase = 1;
        t.nextActiveListPtr = in.port_acquireActiveListPtr;
        t.nextOpDst = in.port_acquireOpDst_0;
        t.nextPassedRW = false;
      }
    }
    else if (q.regPhase == 1) {
      if (t.req) t.nextPhase = 2;
    }
    else if (q.regPhase == 2) {
      if (q.regDivPhase == 0) t.nextPhase = 3;
    }
    else {
      if (t.writeValid && in.port_writeReady) t.nextPhase = 0;
    }
    if (in.port_rst || t.flush) {
      t.nextPhase = 0;
      t.nextPassedRW = false;
    }
    out.port_writeValid = t.writeValid;
    out.port_Free = t.nextPhase == 0;
    out.port_Busy = q.regPhase == 2 ||
      (q.regPhase == 3 && !(t.writeValid && in.port_writeReady));
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // FPDivSqrtUnit.sv:47-62 controller sequential state.
    if (in.port_rst) {
      d.regPhase = 0;
      d.regActiveListPtr = 0;
      d.regOpDst = 0;
      d.regPassedRW = false;
    }
    else {
      d.regPhase = t.nextPhase;
      d.regActiveListPtr = t.nextActiveListPtr;
      d.regOpDst = t.nextOpDst;
      d.regPassedRW = t.nextPassedRW;
    }

    // FP32DivSqrter.sv:192-252 iterative engine sequential state.
    if (in.port_rst || t.flush) {
      d.regDivPhase = 0;
      d.regCounter = 0;
      d.regData = {};
      d.regResult = 0;
      d.regFFlags = 0;
    }
    else if (t.req && q.regDivPhase == 0) {
      CaptureRequest(in, d.regData);
      d.regDivPhase = 1;
    }
    else if (q.regDivPhase == 1) {
      Preparation(q.regData, d.regData, d.regCounter);
      d.regDivPhase = 2;
    }
    else if (q.regDivPhase == 2) {
      SRTStep(q.regData, q.regCounter, d.regData.rem, d.regData.quo);
      d.regCounter = (q.regCounter - 2) & 0x1f;
      d.regDivPhase = q.regCounter == 0 ? 3 : 2;
    }
    else if (q.regDivPhase == 3) {
      Rounding(q.regData, d.regResult, d.regFFlags);
      d.regDivPhase = 0;
      d.regCounter = 0;
      d.regData = {};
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
static_assert(std::is_same_v<FPDivSqrtUnit::In, FPDivSqrtUnit_In> && std::is_same_v<FPDivSqrtUnit::Out, FPDivSqrtUnit_Out> && FPDivSqrtUnit::kFrameV3, "FPDivSqrtUnit: the generated frame was changed");
