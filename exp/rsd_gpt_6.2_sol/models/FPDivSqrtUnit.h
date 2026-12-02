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
      using ActiveListIndexPath = rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH>;
      enum DividerPhase : uint8_t { FREE, RESERVED, PROCESSING, WRITE };
      enum Phase : uint8_t { FINISHED, PREPARATION, SRT_PROCESSING, ROUNDING };

      // The generated interface exposes the single configured divider lane.
      static_assert(rsd_cfg::FP_DIVSQRT_ISSUE_WIDTH == 1);
      DividerPhase regPhase{};
      ActiveListIndexPath regActiveListPtr{};
      uint8_t regOpDst{};
      bool regPassedRW{};

      Phase regSqrtPhase{};
      uint8_t regCounter{};
      rsd::FDivSqrtRegPath regData{};
      uint32_t regResult{};
      uint8_t regFFlags{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::DividerPhase nextPhase{};
      bool acquire{};
      bool req{};
      bool rst_divider{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // FPDivSqrtUnit and its FP32DivSqrter: state exposes retained outputs,
    // ph_0 resolves reservation and writeback, and next clocks the SRT engine.

    // ActiveListIndexTypes.sv:20: Select the recovery range, including wrap.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, Q::ActiveListIndexPath opPtr) {
      if (!in.recovery_toRecoveryPhase) return false;
      if (in.recovery_flushAllInsns) return true;
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      return head <= tail ? opPtr >= head && opPtr < tail : opPtr >= head || opPtr < tail;
    }

    // FPDivSqrtUnit.sv:64: Keep the reservation through operand replay and
    // qualify writeback with the registered RW acknowledgement.
    LLMCPP_HELPER void dividerControl(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
      const bool flush = q.regPhase != Q::FREE && SelectiveFlushDetector(in, q.regActiveListPtr);
      t.rst_divider = in.port_rst || flush;
      const bool enabled = !t.rst_divider && !in.port_stall;
      t.acquire = q.regPhase == Q::FREE && enabled && in.port_Acquire;
      t.req = q.regPhase == Q::RESERVED && enabled && in.port_Req;
      const bool writeValid = q.regPhase == Q::WRITE && q.regPassedRW && enabled;
      const bool writeAccepted = writeValid && in.port_writeReady;
      out.port_writeValid = writeValid;
      out.port_Busy = q.regPhase == Q::PROCESSING || (q.regPhase == Q::WRITE && !writeAccepted);

      t.nextPhase = q.regPhase;
      if (t.rst_divider || writeAccepted) t.nextPhase = Q::FREE;
      else if (t.acquire) t.nextPhase = Q::RESERVED;
      else if (t.req) t.nextPhase = Q::PROCESSING;
      else if (q.regPhase == Q::PROCESSING && q.regSqrtPhase == Q::FINISHED) t.nextPhase = Q::WRITE;
      out.port_Free = t.nextPhase == Q::FREE;
    }

    // FP32DivSqrter.sv:17: Choose a signed radix-4 digit from the truncated remainder.
    LLMCPP_HELPER int srt_table(int rem, unsigned div) {
      constexpr int th12[] = {6, 7, 8, 8, 9, 10};
      const int outer = div < 6 ? th12[div] : 11;
      const int inner = div < 2 ? 2 : div < 6 ? 3 : 4;
      if (rem < -outer) return -2;
      if (rem < -inner) return -1;
      if (rem < inner) return 0;
      return rem < outer ? 1 : 2;
    }

    // FP32DivSqrter.sv:30: Count within the binary32 fraction, not the host word.
    LLMCPP_HELPER unsigned leading_zeros_count(uint32_t mant) {
      return mant ? __builtin_clz(mant) - 9 : 23;
    }

    // FP32DivSqrter.sv:38: The retained quotient can lie above the exact value.
    LLMCPP_HELPER int RoundAdjustment(unsigned mode, bool sign, bool lsb, bool guard_bit,
                                      bool sticky_bit, bool rem_negative, bool rem_positive) {
      switch (mode) {
        case 1: case 2: case 3:
          if ((mode == 2 && sign) || (mode == 3 && !sign))
            return guard_bit || sticky_bit || rem_positive;
          return (!guard_bit && !sticky_bit && rem_negative) ? -1 : 0;
        case 4:
          return guard_bit && (sticky_bit || !rem_negative);
        default:
          return guard_bit && (sticky_bit || rem_positive || (!rem_negative && lsb));
      }
    }

    // FP32DivSqrter.sv:76,96: Classify and normalize operands at request acceptance.
    LLMCPP_HELPER void captureOperands(const In& in, rsd::FDivSqrtRegPath& data) {
      const uint32_t lhs = in.port_dataInA, rhs = in.port_dataInB;
      const unsigned lhs_expo = sv::bits(lhs, 23, 8), rhs_expo = sv::bits(rhs, 23, 8);
      const uint32_t lhs_mant = sv::bits(lhs, 0, 23), rhs_mant = sv::bits(rhs, 0, 23);
      const bool lhs_sign = lhs >> 31, rhs_sign = rhs >> 31;
      const bool lhs_zero = !lhs_expo && !lhs_mant, rhs_zero = !rhs_expo && !rhs_mant;
      const bool lhs_inf = lhs_expo == 255 && !lhs_mant, rhs_inf = rhs_expo == 255 && !rhs_mant;
      const bool lhs_nan = lhs_expo == 255 && lhs_mant, rhs_nan = rhs_expo == 255 && rhs_mant;
      const bool lhs_snan = lhs_nan && !sv::bits(lhs_mant, 22, 1);
      const bool rhs_snan = rhs_nan && !sv::bits(rhs_mant, 22, 1);
      const bool is_divide = in.port_is_divide;
      const bool negative = lhs_sign && !lhs_zero;
      const bool invalid_div = (lhs_zero && rhs_zero) || (lhs_inf && rhs_inf);
      const unsigned lhs_shift = lhs_expo ? 0 : leading_zeros_count(lhs_mant);
      const unsigned rhs_shift = rhs_expo ? 0 : leading_zeros_count(rhs_mant);

      data.v_lhs_expo = sv::bits(lhs_expo ? lhs_expo : -lhs_shift, 0, 10);
      data.v_rhs_expo = sv::bits(rhs_expo ? rhs_expo : -rhs_shift, 0, 10);
      data.v_lhs_mant = lhs_expo ? (1u << 23) | lhs_mant : lhs_mant << (lhs_shift + 1);
      data.v_rhs_mant = rhs_expo ? (1u << 23) | rhs_mant : rhs_mant << (rhs_shift + 1);
      data.rm = in.port_rm;
      data.is_divide = is_divide;
      data.result_sign = is_divide && (lhs_sign != rhs_sign);
      data.lhs_sign = lhs_sign;
      data.res_is_zero = lhs_zero || (is_divide && rhs_inf);
      data.res_is_inf = is_divide ? lhs_inf || rhs_zero : !lhs_sign && lhs_inf;
      data.res_is_nan = lhs_nan || (is_divide ? rhs_nan || invalid_div : negative);
      data.invalid = lhs_snan || (is_divide ? rhs_snan || invalid_div : negative && !lhs_nan);
      data.divide_by_zero = is_divide && rhs_zero && !lhs_zero && !lhs_inf && !lhs_nan;
    }

    // FP32DivSqrter.sv:102: Normalize the dividend or seed the square-root recurrence.
    LLMCPP_HELPER void prepareSrt(const rsd::FDivSqrtRegPath& data, rsd::FDivSqrtRegPath& nextData) {
      const bool dividend_normalize = data.v_lhs_mant < data.v_rhs_mant;
      const unsigned virtual_expo = sv::bits(data.v_lhs_expo - data.v_rhs_expo + 127 - dividend_normalize, 0, 10);
      nextData.virtual_expo = virtual_expo;
      nextData.subnormal = data.is_divide && (virtual_expo == 0 || sv::bits(virtual_expo, 9, 1));
      if (data.is_divide) {
        nextData.rem = data.v_lhs_mant << dividend_normalize;
        nextData.quo = 0;
      } else {
        const bool odd = sv::bits(data.v_lhs_expo, 0, 1);
        nextData.rem = sv::bits(odd ? (data.v_lhs_mant << 1) - 0x1e40000u
                                  : (data.v_lhs_mant << 2) - 0x2400000u, 0, 27);
        nextData.quo = odd ? 0x1600000 : 0x1800000;
      }
    }

    // FP32DivSqrter.sv:117: Advance one radix-4 digit. Unsigned arithmetic
    // preserves the two's-complement recurrence when truncated to RTL widths.
    LLMCPP_HELPER void srtStep(const rsd::FDivSqrtRegPath& data, unsigned counter,
                                rsd::FDivSqrtRegPath& nextData) {
      const unsigned div = data.is_divide ? sv::bits(data.v_rhs_mant, 20, 3)
                                        : (sv::bits(data.quo, 25, 1) << 3) | sv::bits(data.quo, 21, 3);
      int rem_high = data.rem >> 21;
      if (rem_high >= 32) rem_high -= 64;
      const uint32_t digit = srt_table(rem_high, div);
      const uint32_t correction = data.is_divide ? (data.v_rhs_mant << 2) * digit
                             : (data.quo << 1) * digit + ((digit * digit) << counter);
      nextData.rem = sv::bits((data.rem << 2) - correction, 0, 27);
      nextData.quo = sv::bits(data.quo + (digit << counter), 0, 26);
    }

    // FP32DivSqrter.sv:138: Round on the correct grid and retain the flags
    // alongside the packed binary32 result until completion or reset.
    LLMCPP_HELPER void roundResult(const rsd::FDivSqrtRegPath& data, D& d) {
      int virtual_expo = data.virtual_expo;
      if (virtual_expo >= 512) virtual_expo -= 1024;
      const bool very_tiny = data.is_divide && virtual_expo <= -24;
      const uint64_t quo = sv::bits(data.quo, 0, 24);
      const uint64_t before_round = very_tiny ? 1 : data.subnormal ?
        (((1ull << 24) | quo) << 23) >> -virtual_expo : quo << 24;
      const bool rem_negative = sv::bits(data.rem, 26, 1);
      const bool rem_positive = !rem_negative && data.rem != 0;
      const uint32_t significand = before_round >> 25;
      const int adjustment = RoundAdjustment(data.rm, data.result_sign, significand & 1,
          sv::bits(before_round, 24, 1), sv::bits(before_round, 0, 24) != 0,
          rem_negative, rem_positive);
      const bool exp_plus_one = (adjustment > 0 && significand == 0x7fffff) ||
                                 (data.subnormal && adjustment < 0 && significand == 0);
      const uint32_t result_mant = sv::bits(significand + adjustment, 0, 23);
      const unsigned base_expo = data.is_divide ? (data.subnormal ? 0 : data.virtual_expo)
                            : sv::bits(data.v_lhs_expo, 1, 8) + (data.v_lhs_expo & 1) + 63;
      const uint32_t result_expo = sv::bits(base_expo + exp_plus_one, 0, 8);
      const uint32_t sign = data.result_sign ? 0x80000000u : 0;
      const uint32_t inf = sign | 0x7f800000u;
      const bool finite_nonzero = !data.res_is_nan && !data.res_is_inf && data.v_lhs_mant &&
                                 (!data.is_divide || data.v_rhs_expo != 255);
      const bool overflow = finite_nonzero && data.is_divide &&
                            (virtual_expo >= 255 || (virtual_expo == 254 && exp_plus_one));
      const bool overflow_to_inf = data.rm == 0 || data.rm == 4 ||
                    (data.rm == 2 && data.result_sign) || (data.rm == 3 && !data.result_sign);

      if (data.res_is_nan) d.regResult = 0x7fc00000u;
      else if (data.res_is_zero) d.regResult = data.is_divide ? sign : (data.lhs_sign ? 0x80000000u : 0);
      else if (data.res_is_inf || (overflow && overflow_to_inf)) d.regResult = inf;
      else if (overflow) d.regResult = sign | 0x7f7fffffu;
      else d.regResult = sign | (result_expo << 23) | result_mant;

      const bool inexact = finite_nonzero && (overflow || sv::bits(before_round, 0, 25) || data.rem);
      // Tininess uses the rounded precision with an unbounded exponent,
      // independently of rounding to the subnormal grid for the result.
      const bool tiny = data.is_divide && (virtual_expo < 0 || (virtual_expo == 0 &&
          !((quo >> 1) == 0x7fffff && RoundAdjustment(data.rm, data.result_sign,
              sv::bits(quo, 1, 1), quo & 1, false, rem_negative, rem_positive) > 0)));
      using Flags = FPDivSqrtUnit_io::port_FFlagsOut_t;
      uint8_t fflags = 0;
      Flags::set_NV(fflags, data.invalid);
      Flags::set_DZ(fflags, data.divide_by_zero);
      Flags::set_OF(fflags, overflow);
      Flags::set_UF(fflags, tiny && inexact);
      Flags::set_NX(fflags, inexact);
      d.regFFlags = fflags;
    }

    // FP32DivSqrter.sv:192,208: Stall gates acceptance, not an in-flight SRT loop.
    LLMCPP_HELPER void advanceDivSqrter(const In& in, const Q& q, const Tmp& t, D& d) {
      if (t.rst_divider) {
        d.regSqrtPhase = Q::FINISHED;
        d.regResult = 0;
        d.regFFlags = 0;
        return;
      }
      // The work registers need no idle clear: acceptance and preparation
      // overwrite all live fields before the recurrence uses them again.
      switch (q.regSqrtPhase) {
        case Q::FINISHED:
          if (t.req) {
            captureOperands(in, d.regData);
            d.regSqrtPhase = Q::PREPARATION;
          }
          break;
        case Q::PREPARATION:
          prepareSrt(q.regData, d.regData);
          d.regCounter = q.regData.is_divide ? 24 : 22;
          d.regSqrtPhase = Q::SRT_PROCESSING;
          break;
        case Q::SRT_PROCESSING:
          srtStep(q.regData, q.regCounter, d.regData);
          if (q.regCounter == 0) d.regSqrtPhase = Q::ROUNDING;
          else d.regCounter = q.regCounter - 2;
          break;
        case Q::ROUNDING:
          roundResult(q.regData, d);
          d.regSqrtPhase = Q::FINISHED;
          break;
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 5 outputs:
    //   port_DataOut port_FFlagsOut_0 port_Reserved port_pendingDst_0 port_writePtr
    out.port_DataOut = q.regResult;
    out.port_FFlagsOut_0 = q.regFFlags;
    out.port_Reserved = q.regPhase == Q::RESERVED;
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
    dividerControl(in, q, t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    d.regPhase = t.nextPhase;
    if (in.port_rst) {
      d.regActiveListPtr = 0;
      d.regOpDst = 0;
    } else if (t.acquire) {
      d.regActiveListPtr = in.port_acquireActiveListPtr;
      d.regOpDst = in.port_acquireOpDst_0;
    }
    if (t.rst_divider || t.acquire) d.regPassedRW = false;
    else if (in.port_passedRW) d.regPassedRW = true;

    advanceDivSqrter(in, q, t, d);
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
