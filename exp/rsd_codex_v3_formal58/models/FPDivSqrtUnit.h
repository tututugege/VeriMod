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
    enum class DividerPhase { Free, Reserved, Processing, Write };
    enum class ArithmeticPhase { Finished, Preparation, Processing, Rounding };
    struct Operand {
      uint32_t mantissa{};
      int exponent{};
      bool sign{}, zero{}, inf{}, nan{}, signaling{};
    };
    struct Arithmetic {
      ArithmeticPhase phase{};
      Operand lhs{}, rhs{};
      bool divide{};
      uint8_t rm{};
      int exponent{};
      int counter{};
      uint32_t rem{}, quo{}, result{};
      uint8_t flags{};
    };
    DividerPhase regPhase{};
    rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH> regActiveListPtr{};
    uint8_t regOpDst{};
    bool regPassedRW{};
    Arithmetic divider{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    Q::DividerPhase nextPhase{};
    bool flush{}, req{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // FPDivSqrtUnit exposes retained payloads in ph_state and arbitrates
    // reservations and writeback in ph_0. ph_next clocks FP32DivSqrter.
    static constexpr uint32_t fractionMask = 0x7fffff;
    static constexpr uint32_t quotientMask = 0x3ffffff;
    static constexpr uint32_t remainderMask = 0x7ffffff;

    // FP32DivSqrter.sv:65 Decode and normalize one binary32 operand.
    LLMCPP_HELPER Q::Operand decodeOperand(uint32_t bits) {
      const uint32_t fraction = bits & fractionMask;
      const int exponent = (bits >> 23) & 255;
      const bool zero = exponent == 0 && fraction == 0;
      const bool nan = exponent == 255 && fraction != 0;
      const int shift = exponent == 0 && !zero ? __builtin_clz(fraction) - 8 : 0;
      return {exponent ? fraction | 0x800000 : fraction << shift,
              exponent ? exponent : 1 - (zero ? 24 : shift),
              (bits >> 31) != 0, zero, exponent == 255 && !fraction,
              nan, nan && !(fraction & 0x400000)};
    }

    // FP32DivSqrter.sv:105 Seed the radix-4 recurrence.
    LLMCPP_HELPER void prepare(const Q::Arithmetic& q, Q::Arithmetic& d) {
      const bool normalize = q.lhs.mantissa < q.rhs.mantissa;
      d.exponent = q.lhs.exponent - q.rhs.exponent + 127 - normalize;
      d.counter = q.divide ? 24 : 22;
      if (q.divide) {
        d.rem = q.lhs.mantissa << normalize;
        d.quo = 0;
      } else {
        const bool odd = q.lhs.exponent & 1;
        d.rem = ((q.lhs.mantissa << (odd ? 1 : 2)) -
                 (odd ? 0x1e40000u : 0x2400000u)) & remainderMask;
        d.quo = odd ? 0x1600000 : 0x1800000;
      }
      d.phase = Q::ArithmeticPhase::Processing;
    }

    // FP32DivSqrter.sv:113 Select a signed digit and advance one iteration.
    LLMCPP_HELPER void iterate(const Q::Arithmetic& q, Q::Arithmetic& d) {
      const unsigned div = q.divide ? (q.rhs.mantissa >> 20) & 7 :
                           ((q.quo >> 22) & 8) | ((q.quo >> 21) & 7);
      static constexpr int outer[] = {6, 7, 8, 8, 9, 10, 11, 11};
      const int th12 = div < 7 ? outer[div] : 11;
      const int th01 = div < 2 ? 2 : div < 6 ? 3 : 4;
      const int rem = q.rem >> 21;
      const int signedRem = rem >= 32 ? rem - 64 : rem;
      const int digit = signedRem < -th12 ? -2 : signedRem < -th01 ? -1 :
                        signedRem < th01 ? 0 : signedRem < th12 ? 1 : 2;
      const uint32_t place = 1u << q.counter;
      const uint32_t correction = q.divide ? digit * (q.rhs.mantissa << 2) :
                                  digit * (q.quo << 1) + digit * digit * place;
      d.rem = ((q.rem << 2) - correction) & remainderMask;
      d.quo = (q.quo + digit * place) & quotientMask;
      if (q.counter == 0)
        d.phase = Q::ArithmeticPhase::Rounding;
      else
        d.counter = q.counter - 2;
    }

    // FP32DivSqrter.sv:32 Round a grid point using discarded bits and residual.
    LLMCPP_HELPER int roundAdjustment(unsigned rm, bool sign, bool lsb,
                                      bool guard, bool sticky, uint32_t rem) {
      const bool negative = rem >> 26;
      const bool positive = rem && !negative;
      switch (rm) {
        case 1:
        case 2:
        case 3:
          if ((rm == 2 && sign) || (rm == 3 && !sign))
            return guard || sticky || positive;
          return -(!guard && !sticky && negative);
        case 4:
          return guard && (sticky || !negative);
        default:
          return guard && (sticky || positive || (!negative && lsb));
      }
    }

    // FP32DivSqrter.sv:141 Round, pack, and retain the completed result.
    LLMCPP_HELPER void finish(const Q::Arithmetic& q, Q::Arithmetic& d) {
      const auto& a = q.lhs;
      const auto& b = q.rhs;
      const bool sign = q.divide && (a.sign != b.sign);
      const bool negativeRoot = a.sign && !a.zero;
      const bool invalidPair = (a.zero && b.zero) || (a.inf && b.inf);
      const bool nan = a.nan || (q.divide ? b.nan || invalidPair : negativeRoot);
      const bool invalid = a.signaling ||
                           (q.divide ? b.signaling || invalidPair : negativeRoot && !a.nan);
      const bool inf = q.divide ? a.inf || b.zero : a.inf && !a.sign;
      const bool zero = a.zero || (q.divide && b.inf);
      const bool finiteNonzero = !nan && !inf && !a.zero && (!q.divide || !b.inf);
      const bool subnormal = q.divide && q.exponent <= 0;
      const uint64_t fraction = q.quo & 0xffffff;
      const uint64_t beforeRound = !subnormal ? fraction << 24 :
          q.exponent <= -24 ? 1 : ((0x1000000 | fraction) << 23) >> -q.exponent;
      const uint32_t significand = beforeRound >> 25;
      const bool guard = (beforeRound >> 24) & 1;
      const bool sticky = beforeRound & 0xffffff;
      const int adjust = roundAdjustment(q.rm, sign, significand & 1, guard, sticky, q.rem);
      const bool expCarry = (adjust == 1 && significand == fractionMask) ||
                            (subnormal && adjust == -1 && significand == 0);
      const int exponent = q.divide ? (subnormal ? 0 : q.exponent) :
                           (a.exponent + 513) / 2 - 256 + 63;
      const uint32_t signBits = sign ? 0x80000000u : 0;
      const bool overflow = finiteNonzero && q.divide && q.exponent + expCarry >= 255;
      const bool overflowToInf = q.rm == 0 || q.rm == 4 ||
                                 (q.rm == 2 && sign) || (q.rm == 3 && !sign);
      if (nan)
        d.result = 0x7fc00000;
      else if (zero)
        d.result = (q.divide ? sign : a.sign) ? 0x80000000u : 0;
      else if (inf || overflow)
        d.result = signBits | (inf || overflowToInf ? 0x7f800000 : 0x7f7fffff);
      else {
        const uint32_t exponentBits = (exponent + expCarry) & 255;
        d.result = signBits | (exponentBits << 23) | ((significand + adjust) & fractionMask);
      }

      const bool inexact = finiteNonzero && (overflow || guard || sticky || q.rem);
      const bool normalCarry = (fraction >> 1) == fractionMask &&
          roundAdjustment(q.rm, sign, (fraction >> 1) & 1, fraction & 1, false, q.rem) == 1;
      const bool tiny = q.divide && q.exponent <= 0 && (q.exponent < 0 || !normalCarry);
      using Flags = FPDivSqrtUnit_io::port_FFlagsOut_t;
      Flags::set_NV(d.flags, invalid);
      Flags::set_DZ(d.flags, q.divide && b.zero && !a.zero && !a.inf && !a.nan);
      Flags::set_OF(d.flags, overflow);
      Flags::set_UF(d.flags, tiny && inexact);
      Flags::set_NX(d.flags, inexact);
      d.phase = Q::ArithmeticPhase::Finished;
    }

    // FPDivSqrtUnit.sv:74 Match the retained active-list tag against recovery.
    LLMCPP_HELPER bool selectiveFlush(const In_0& in, unsigned ptr) {
      const unsigned head = in.recovery_flushRangeHeadPtr;
      const unsigned tail = in.recovery_flushRangeTailPtr;
      return in.recovery_toRecoveryPhase && (in.recovery_flushAllInsns ||
          (tail >= head ? ptr >= head && ptr < tail : ptr >= head || ptr < tail));
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 5 outputs:
    //   port_DataOut port_FFlagsOut_0 port_Reserved port_pendingDst_0 port_writePtr
    out.port_DataOut = q.divider.result;
    out.port_FFlagsOut_0 = q.divider.flags;
    out.port_Reserved = q.regPhase == Q::DividerPhase::Reserved;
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
    using Phase = Q::DividerPhase;
    t.flush = q.regPhase != Phase::Free && selectiveFlush(in, q.regActiveListPtr);
    const bool enabled = !in.port_rst && !in.port_stall && !t.flush;
    t.req = enabled && q.regPhase == Phase::Reserved && in.port_Req;
    out.port_writeValid = enabled && q.regPhase == Phase::Write && q.regPassedRW;
    const bool write = out.port_writeValid && in.port_writeReady;
    t.nextPhase = q.regPhase;
    switch (q.regPhase) {
      case Phase::Free:
        if (enabled && in.port_Acquire)
          t.nextPhase = Phase::Reserved;
        break;
      case Phase::Reserved:
        if (t.req)
          t.nextPhase = Phase::Processing;
        break;
      case Phase::Processing:
        if (q.divider.phase == Q::ArithmeticPhase::Finished)
          t.nextPhase = Phase::Write;
        break;
      case Phase::Write:
        if (write)
          t.nextPhase = Phase::Free;
        break;
    }
    if (in.port_rst || t.flush)
      t.nextPhase = Phase::Free;
    out.port_Free = t.nextPhase == Phase::Free;
    out.port_Busy = q.regPhase == Phase::Processing || (q.regPhase == Phase::Write && !write);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    using Phase = Q::DividerPhase;
    using ArithmeticPhase = Q::ArithmeticPhase;
    d.regPhase = t.nextPhase;
    if (in.port_rst) {
      d.regActiveListPtr = 0;
      d.regOpDst = 0;
    }
    const bool acquire = q.regPhase == Phase::Free && t.nextPhase == Phase::Reserved;
    if (acquire) {
      d.regActiveListPtr = in.port_acquireActiveListPtr;
      d.regOpDst = in.port_acquireOpDst_0;
    }
    if (in.port_rst || t.flush || acquire)
      d.regPassedRW = false;
    else if (in.port_passedRW)
      d.regPassedRW = true;

    if (in.port_rst || t.flush) {
      d.divider = {};
      return;
    }
    switch (q.divider.phase) {
      case ArithmeticPhase::Finished:
        if (t.req) {
          d.divider.lhs = decodeOperand(in.port_dataInA);
          d.divider.rhs = decodeOperand(in.port_dataInB);
          d.divider.divide = in.port_is_divide;
          d.divider.rm = in.port_rm;
          d.divider.phase = ArithmeticPhase::Preparation;
        }
        break;
      case ArithmeticPhase::Preparation:
        prepare(q.divider, d.divider);
        break;
      case ArithmeticPhase::Processing:
        iterate(q.divider, d.divider);
        break;
      case ArithmeticPhase::Rounding:
        finish(q.divider, d.divider);
        break;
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
