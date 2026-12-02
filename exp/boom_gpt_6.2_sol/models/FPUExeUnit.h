// FPUExeUnit model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module FPUExeUnit, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/FPUExeUnit_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/FPUExeUnit_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/FPUExeUnit_io.h"
struct FPUExeUnit {
  using In = FPUExeUnit_In; using Out = FPUExeUnit_Out; using Care = FPUExeUnit_Care; using Out_S = FPUExeUnit_Out_S;
  using In_0 = FPUExeUnit_In_0; using Out_0 = FPUExeUnit_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
    using Bits = llmcpp::u128;
    using BrMask = boom_cfg::uint_for_t<boom_cfg::kMaxBrCount>;
    static constexpr unsigned dfmaLatency = 4; // FPUParams default
    static constexpr unsigned FU_FPU = 64, FU_FDV = 128, FU_F2I = 512;
    struct Uop {
      BrMask br_mask{};
      uint16_t fu_code{};
      uint8_t uopc{}, rob_idx{}, pdst{}, stq_idx{}, dst_rtype{};
      bool is_amo{}, uses_ldq{}, uses_stq{}, fp_val{};
    };
    struct Result { Bits data{}; uint8_t flags{}; };
    struct Resp { Uop uop{}; Bits data{}; };
    template<unsigned Entries> struct Queue {
      llmcpp::DArr<Resp, Entries> ram;
      boom_cfg::uint_for_t<Entries> valids{};
      unsigned enq_ptr{}, deq_ptr{};
      bool maybe_full{};
    };
    llmcpp::DArr<Uop, dfmaLatency> r_uops;
    unsigned r_valids{};
    enum Path { Fast, ToInt, SingleFma, DoubleFma, NoPath };
    struct Pipe {
      llmcpp::DArr<Result, dfmaLatency> bits;
      unsigned valid{};
    };
    Pipe fp_to_fp, fp_to_int, sfma, dfma;
    unsigned fpmu_double{};
    bool fpmu_double_out{};

    bool r_buffer_val{}, r_divsqrt_killed{}, r_out_val{};
    struct DivInput {
      Bits in1{}, in2{};
      uint8_t rm{};
      bool single{}, div{}, sqrt{};
    };
    Uop r_buffer_uop{}, r_divsqrt_uop{}, r_out_uop{};
    DivInput r_buffer_fin{};
    unsigned divsqrt_cycles{};
    int divsqrt_exp_PC{};
    unsigned divsqrt_exp_adjust{1};
    bool divsqrt_last_sqrt{};
    uint64_t divsqrt_fraction{};
    Result divsqrt_result{}, r_out_double{};
    bool r_divsqrt_single{true};
    uint8_t r_divsqrt_rm{};
    Queue<dfmaLatency + 10> queue;
    Queue<3> fp_sdq;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    bool fpu_resp_val{}, queue_valid{}, sdq_enq_valid{}, int_enq_valid{};
    Q::Resp int_enq{}, sdq_enq{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // FPUExeUnit and descendants: ph_0 selects responses and queue bypasses;
    // ph_next clocks the arithmetic pipelines, divider and branch-killable queues.
    using Bits = Q::Bits;
    using Uop = Q::Uop;
    using Result = Q::Result;
    static constexpr Bits signD = Bits{1} << 64;
    static constexpr uint64_t signS = 1ull << 32;
    static constexpr Bits qNaND = 0xe008000000000000ull;
    static constexpr uint64_t qNaNS = 0xe0400000ull;
    static constexpr unsigned last = Q::dfmaLatency - 1;

    // tile/FPU.scala:316 recoded formats, NaN boxing and unboxing.
    LLMCPP_HELPER unsigned expD(Bits rec) { return (rec >> 52) & 0xfff; }
    LLMCPP_HELPER unsigned expS(uint64_t rec) { return (rec >> 23) & 0x1ff; }
    LLMCPP_HELPER Bits boxS(uint64_t rec) {
      return (Bits{0xfff} << 53) | ((Bits{rec} & (1ull << 31)) << 21) |
             (Bits{0xfffff} << 32) | ((rec & signS) >> 1) | (rec & chisel::low_mask(31));
    }
    LLMCPP_HELPER uint64_t unswizzle(Bits rec) {
      return ((rec & (1ull << 31)) << 1) | ((rec >> 21) & (1ull << 31)) |
             (rec & chisel::low_mask(31));
    }
    LLMCPP_HELPER uint64_t unboxS(Bits rec) {
      return unswizzle(rec) | ((rec >> 60) == 31 ? 0 : qNaNS);
    }
    LLMCPP_HELPER Bits unsafeWiden(uint64_t rec) {
      unsigned exponent = expS(rec), code = exponent >> 6;
      unsigned converted = exponent + 1792;
      if (code == 0 || code >= 6) converted = (code << 9) | (converted & 511);
      return ((rec & signS) ? signD : 0) | (Bits{converted} << 52) |
             (Bits{rec & chisel::low_mask(23)} << 29);
    }
    LLMCPP_HELPER uint64_t unsafeNarrow(Bits rec) {
      unsigned exponent = expD(rec), code = exponent >> 9;
      unsigned converted = (exponent - 1792) & 511;
      if (code == 0 || code >= 6) converted = (code << 6) | (converted & 63);
      return ((rec & signD) ? signS : 0) | (uint64_t{converted} << 23) |
             ((rec >> 29) & chisel::low_mask(23));
    }
    LLMCPP_HELPER Bits unbox(Bits rec, bool single) {
      return !single ? rec : (rec >> 60) == 31 ? unsafeWiden(unswizzle(rec)) : qNaND;
    }
    LLMCPP_HELPER uint64_t ieee(Bits rec) {
      uint64_t data = llmcpp_fp::rec65_to_f64(rec);
      if ((expD(rec) >> 9) == 7)
        data = (data & ~chisel::low_mask(32)) | llmcpp_fp::rec33_to_f32(unswizzle(rec));
      return data;
    }
    LLMCPP_HELPER Bits sanitizeNaN(Bits rec) {
      return (expD(rec) >> 9) == 7 ? rec & ~Bits{0x1010000000000000ull} : rec;
    }
    LLMCPP_HELPER unsigned roundingMode(const In& in) {
      unsigned rm = in.io_req_bits_uop_imm_packed & 7;
      return rm == 7 ? in.io_fcsr_rm : rm;
    }
    LLMCPP_HELPER Result narrow(Bits rec, unsigned rm) {
      using namespace llmcpp_fp;
      if (!(rec & ~signD)) return {(rec & signD) ? signS : 0, 0};
      auto cvt = f64_to_f32(rec65_to_f64(rec), rm);
      uint64_t out = f32_to_rec33(cvt.v);
      unsigned code = expS(out) >> 6;
      if (code == 0 || code >= 6) {
        // The recoder has overwritten the class, not the low exponent bits.
        int exponent = int(expD(rec)) - 1792;
        unsigned inputCode = expD(rec) >> 9;
        uint64_t frac = rec & chisel::low_mask(52);
        uint64_t tail = frac & chisel::low_mask(29);
        uint64_t upper = frac >> 29;
        bool up = rm == 2 ? bool(rec & signD) : rm == 3 && !(rec & signD);
        if ((rm == 0 || rm == 4) && (tail > (1u << 28) || (tail == (1u << 28) && (rm == 4 || (upper & 1))))) ++upper;
        else if (up && tail) ++upper;
        if (code >= 6 && (upper >> 23)) ++exponent;
        out |= uint64_t(unsigned(exponent) & 63) << 23;
        if (code == 6 && inputCode != 0) out |= upper & chisel::low_mask(23);
      }
      return {out, cvt.flags};
    }

    // fpu.scala:30 decode the arithmetic path and precision tags.
    LLMCPP_HELPER Q::Path decode(unsigned uopc) {
      using namespace boom;
      switch (uopc) {
        case uopFADD_S: case uopFSUB_S: case uopFMUL_S:
        case uopFMADD_S: case uopFMSUB_S: case uopFNMADD_S: case uopFNMSUB_S: return Q::SingleFma;
        case uopFADD_D: case uopFSUB_D: case uopFMUL_D:
        case uopFMADD_D: case uopFMSUB_D: case uopFNMADD_D: case uopFNMSUB_D: return Q::DoubleFma;
        case uopFCLASS_S: case uopFCLASS_D: case uopFMV_X_W: case uopFMV_X_D:
        case uopCMPR_S: case uopCMPR_D: case uopFCVT_X_S: case uopFCVT_X_D: return Q::ToInt;
        case uopFSGNJ_S: case uopFSGNJ_D: case uopFMINMAX_S: case uopFMINMAX_D:
        case uopFCVT_D_S: case uopFCVT_S_D: return Q::Fast;
        default: return Q::NoPath;
      }
    }

    // tile/FPU.scala:453 FPToInt: moves, classification, comparisons and conversion.
    LLMCPP_HELPER Result toInt(const In& in, unsigned uopc, unsigned rm) {
      using namespace boom;
      using namespace llmcpp_fp;
      bool single = uopc == uopFCLASS_S || uopc == uopCMPR_S || uopc == uopFCVT_X_S;
      Bits rec = unbox(in.io_req_bits_rs1_data, single);
      uint64_t operand = rec65_to_f64(rec);
      if (uopc == uopCMPR_S || uopc == uopCMPR_D) {
        uint64_t rhs = rec65_to_f64(unbox(in.io_req_bits_rs2_data, single));
        auto eq = rm & 1 ? ResBool{} : f64_eq(operand, rhs);
        auto lt = rm & 2 ? ResBool{} : f64_lt(operand, rhs);
        return {eq.v || lt.v, uint8_t(eq.flags | lt.flags)};
      }
      if (uopc == uopFCVT_X_S || uopc == uopFCVT_X_D) {
        unsigned typ = (in.io_req_bits_uop_imm_packed >> 8) & 3;
        auto cvt = typ == 0 ? f64_to_i32(operand, rm) : typ == 1 ? f64_to_ui32(operand, rm) :
                   typ == 2 ? f64_to_i64(operand, rm) : f64_to_ui64(operand, rm);
        return {cvt.v, cvt.flags};
      }
      if (rm & 1) return {single ? f32_classify(rec33_to_f32(unsafeNarrow(rec))) : f64_classify(operand), 0};
      uint64_t data = ieee(rec);
      if (uopc == uopFMV_X_W || single) {
        data &= chisel::low_mask(32);
        if (chisel::bit(data, 31)) data |= ~chisel::low_mask(32);
      }
      return {data, 0};
    }

    // tile/FPU.scala:573 FPToFP: sign injection and min/max preserve recoded payloads.
    LLMCPP_HELPER Result toFP(const In& in, unsigned uopc, unsigned rm, bool& outDouble) {
      using namespace boom;
      using namespace llmcpp_fp;
      bool single = uopc == uopFCVT_D_S || uopc == uopFSGNJ_S || uopc == uopFMINMAX_S;
      outDouble = uopc == uopFCVT_D_S || uopc == uopFSGNJ_D || uopc == uopFMINMAX_D;
      Bits a = unbox(in.io_req_bits_rs1_data, single);
      Bits b = unbox(in.io_req_bits_rs2_data, single);
      bool nanA = (expD(a) >> 9) == 7, nanB = (expD(b) >> 9) == 7;
      bool snanA = nanA && !(a & (Bits{1} << 51));
      bool snanB = nanB && !(b & (Bits{1} << 51));
      if (uopc == uopFCVT_S_D) return narrow(a, rm);
      if (uopc == uopFCVT_D_S) return {nanA ? qNaND : a, uint8_t(snanA ? 16 : 0)};
      uint8_t flags = 0;
      if (uopc == uopFMINMAX_S || uopc == uopFMINMAX_D) {
        bool lt = ((a & signD) && !(b & signD)) || f64_lt(rec65_to_f64(a), rec65_to_f64(b)).v;
        bool lhs = nanB || (bool(rm & 1) != lt && !nanA);
        a = nanA && nanB ? qNaND : lhs ? a : b;
        flags = snanA || snanB ? 16 : 0;
      } else {
        Bits sign = rm & 2 ? a ^ b : rm & 1 ? ~b : b;
        a = (a & ~signD) | (sign & signD);
      }
      return {outDouble ? a : unsafeNarrow(a), flags};
    }

    // MulAddRecFNToRaw and RoundRawFNToRecFN preserve some exponent bits even
    // for zeros, infinities and NaNs. Recover those bits only on that path;
    // normal IEEE results and exception flags come from SoftFloat.
    template<unsigned Sig, unsigned Exp>
    LLMCPP_HELPER Bits fmaSpecial(Bits rec, Bits lhs, Bits rhs, Bits addend,
                                  bool subMags, unsigned rm) {
      constexpr unsigned fracBits = Sig - 1;
      constexpr unsigned sigTop = 2 * Sig + 2;
      constexpr unsigned codeShift = Exp - 2;
      constexpr unsigned expMask = (2u << Exp) - 1;
      constexpr unsigned payloadMask = (1u << codeShift) - 1;
      constexpr auto fracMask = chisel::low_mask(fracBits);
      constexpr Bits sign = Bits{1} << (Sig + Exp);
      unsigned code = (rec >> (fracBits + codeShift)) & 7;
      if (code != 0 && code < 6) return rec;
      int expA = (lhs >> fracBits) & expMask;
      int expB = (rhs >> fracBits) & expMask;
      int expC = (addend >> fracBits) & expMask;
      auto sigOf = [&](Bits operand, int exponent) {
        return (operand & fracMask) | (exponent >> codeShift ? Bits{1} << fracBits : 0);
      };
      Bits sigA = sigOf(lhs, expA), sigB = sigOf(rhs, expB), sigC = sigOf(addend, expC);
      int prodExp = expA + expB - ((1 << Exp) - 3);
      int align = prodExp + Sig - expC;
      int exponent;
      Bits magnitude;
      unsigned point = sigTop;
      if ((expC >> codeShift) && (!(expA >> codeShift) || !(expB >> codeShift) || align <= int(Sig))) {
        exponent = expC;
        // C is at least as large as the product, so keep C at the radix point.
        magnitude = sigC << (point - fracBits);
        if ((expA >> codeShift) && (expB >> codeShift)) {
          Bits product = sigA * sigB;
          int shift = prodExp - expC + int(point) - 2 * int(fracBits);
          Bits aligned = shift >= 0 ? product << shift : shift > -128 ? product >> -shift : 0;
          magnitude = subMags ? magnitude - aligned : magnitude + aligned;
        }
        if (magnitude && magnitude < (Bits{1} << point)) { --exponent; magnitude <<= 1; }
      } else {
        Bits product = sigA * sigB << 1;
        if (!(expA >> codeShift) || !(expB >> codeShift) || align < 0) align = 0;
        int shift = int(sigTop + 1) - align;
        Bits aligned = 0;
        if (shift >= 0) aligned = sigC << shift;
        else if (shift <= -128) aligned = sigC != 0;
        else {
          aligned = sigC >> -shift;
          aligned |= sigC != (aligned << -shift);
        }
        magnitude = !subMags ? product + aligned : product >= aligned ? product - aligned : aligned - product;
        unsigned norm = Sig + 1;
        if (magnitude) {
          uint64_t high = magnitude >> 64, low = magnitude;
          unsigned top = high ? 127 - __builtin_clzll(high) : 63 - __builtin_clzll(low);
          norm = top >= sigTop ? 0 : (sigTop - top + 1) / 2;
        }
        magnitude <<= 2 * norm;
        exponent = prodExp - 2 * int(norm);
      }
      int rawExponent = exponent;
      if (magnitude >> (point + 1)) { ++exponent; ++point; }
      unsigned discarded = point - fracBits;
      // The rounder indexes its mask with the low exponent bits, even
      // when the extended exponent is outside the representable range.
      if (rawExponent > int(expMask) && (unsigned(rawExponent) & expMask) < (1 << (Exp - 1)) + 3 - fracBits)
        discarded += Sig;
      if (code == 0 && exponent < (1 << (Exp - 1)) + 3 - int(fracBits))
        discarded += (1 << (Exp - 1)) + 3 - int(fracBits) - exponent;
      Bits rounded = 0;
      if (discarded < 128) {
        Bits unit = Bits{1} << discarded;
        Bits tail = magnitude & (unit - 1);
        rounded = magnitude >> discarded;
        bool up = rm == 2 ? bool(rec & sign) : rm == 3 && !(rec & sign);
        if ((rm == 0 || rm == 4) && (tail > unit / 2 || (tail == unit / 2 && (rm == 4 || (rounded & 1))))) ++rounded;
        else if (up && tail) ++rounded;
        if (discarded > point - fracBits) rounded <<= discarded - (point - fracBits);
        if (rounded >> Sig) { ++exponent; rounded >>= 1; }
      }
      unsigned encoded = (code << codeShift) | (unsigned(exponent) & payloadMask);
      Bits fraction = code == 7 ? Bits{1} << (fracBits - 1) : code == 6 ? rounded & fracMask : 0;
      return (rec & sign) | (Bits{encoded} << fracBits) | fraction;
    }

    // tile/FPU.scala:697 FMA pipe: one rounded result with four cycles of latency.
    LLMCPP_HELPER Result fma(const In& in, unsigned uopc, unsigned rm, bool single) {
      using namespace boom;
      using namespace llmcpp_fp;
      bool add = uopc == uopFADD_S || uopc == uopFADD_D;
      bool sub = uopc == uopFSUB_S || uopc == uopFSUB_D;
      bool mul = uopc == uopFMUL_S || uopc == uopFMUL_D;
      bool negProd = uopc == uopFNMADD_S || uopc == uopFNMADD_D || uopc == uopFNMSUB_S || uopc == uopFNMSUB_D;
      bool negAddend = uopc == uopFMSUB_S || uopc == uopFMSUB_D || uopc == uopFNMADD_S || uopc == uopFNMADD_D;
      if (single) {
        uint32_t lhs = rec33_to_f32(unboxS(in.io_req_bits_rs1_data));
        uint32_t rhs = rec33_to_f32(unboxS(in.io_req_bits_rs2_data));
        uint32_t addend = rec33_to_f32(unboxS(in.io_req_bits_rs3_data));
        auto res = add ? f32_add(lhs, rhs, rm) : sub ? f32_sub(lhs, rhs, rm) : mul ? f32_mul(lhs, rhs, rm) :
                   f32_fma(lhs ^ (negProd ? 0x80000000u : 0), rhs, addend ^ (negAddend ? 0x80000000u : 0), rm);
        Bits a = unboxS(in.io_req_bits_rs1_data), b = unboxS(in.io_req_bits_rs2_data);
        Bits c = add || sub ? b : mul ? (a ^ b) & signS : unboxS(in.io_req_bits_rs3_data);
        if (add || sub) b = uint64_t{256} << 23;
        bool subMags = bool((a ^ b ^ c) & signS) != (negProd ^ negAddend ^ sub);
        return {fmaSpecial<24, 8>(f32_to_rec33(res.v), a, b, c, subMags, rm), res.flags};
      }
      uint64_t lhs = rec65_to_f64(in.io_req_bits_rs1_data);
      uint64_t rhs = rec65_to_f64(in.io_req_bits_rs2_data);
      uint64_t addend = rec65_to_f64(in.io_req_bits_rs3_data);
      auto res = add ? f64_add(lhs, rhs, rm) : sub ? f64_sub(lhs, rhs, rm) : mul ? f64_mul(lhs, rhs, rm) :
                 f64_fma(lhs ^ (negProd ? (1ull << 63) : 0), rhs, addend ^ (negAddend ? (1ull << 63) : 0), rm);
      Bits a = in.io_req_bits_rs1_data, b = in.io_req_bits_rs2_data;
      Bits c = add || sub ? b : mul ? (a ^ b) & signD : in.io_req_bits_rs3_data;
      if (add || sub) b = Bits{2048} << 52;
      bool subMags = bool((a ^ b ^ c) & signD) != (negProd ^ negAddend ^ sub);
      return {sanitizeNaN(fmaSpecial<53, 11>(f64_to_rec65(res.v), a, b, c, subMags, rm)), res.flags};
    }

    // fpu.scala:232 writeback mux (the fast pipe's payload is the invalid-cycle default).
    LLMCPP_HELPER Result fpuResult(const Q& q, bool& valid) {
      valid = chisel::bit(q.dfma.valid | q.sfma.valid | q.fp_to_int.valid | q.fp_to_fp.valid, last);
      if (chisel::bit(q.dfma.valid, last)) return q.dfma.bits[last];
      if (chisel::bit(q.sfma.valid, last)) return {boxS(q.sfma.bits[last].data), q.sfma.bits[last].flags};
      if (chisel::bit(q.fp_to_int.valid, last)) return q.fp_to_int.bits[last];
      const auto& fast = q.fp_to_fp.bits[last];
      return {q.fpmu_double_out ? fast.data : boxS(fast.data), fast.flags};
    }
    LLMCPP_HELPER void advancePipe(const Q::Pipe& q, Q::Pipe& d, bool valid, const Result& result, bool reset) {
      d.valid = reset ? 0 : ((q.valid << 1) | valid) & chisel::low_mask(Q::dfmaLatency);
      for (unsigned pending = q.valid & chisel::low_mask(last); pending; pending &= pending - 1) {
        unsigned stage = chisel::lowest_set(pending);
        d.bits.at(stage + 1) = q.bits[stage];
      }
      if (valid) d.bits.at(0) = result;
    }

    // functional-unit.scala:564 FPUUnit: metadata follows the arithmetic independently of decode.
    LLMCPP_HELPER Uop requestUop(const In_0& in) {
      return {in.io_req_bits_uop_br_mask, in.io_req_bits_uop_fu_code,
        in.io_req_bits_uop_uopc, in.io_req_bits_uop_rob_idx, in.io_req_bits_uop_pdst,
        in.io_req_bits_uop_stq_idx, in.io_req_bits_uop_dst_rtype, bool(in.io_req_bits_uop_is_amo),
        bool(in.io_req_bits_uop_uses_ldq), bool(in.io_req_bits_uop_uses_stq), bool(in.io_req_bits_uop_fp_val)};
    }
    LLMCPP_HELPER bool killed(const In_0& in, const Uop& uop) {
      return in.io_brupdate_b1_mispredict_mask & uop.br_mask;
    }
    LLMCPP_HELPER Uop resolved(const In_0& in, Uop uop) {
      uop.br_mask &= ~in.io_brupdate_b1_resolve_mask;
      return uop;
    }
    LLMCPP_HELPER void advanceFpu(const In& in, const Q& q, Q& d, const Uop& uop) {
      bool req = in.io_req_valid && (uop.fu_code & (Q::FU_FPU | Q::FU_F2I));
      d.r_uops.at(0) = resolved(in, uop);
      d.r_valids = req && !in.io_req_bits_kill && !killed(in, uop);
      for (unsigned stage = 1; stage < Q::dfmaLatency; ++stage) {
        const auto& prev = q.r_uops[stage - 1];
        d.r_uops.at(stage) = resolved(in, prev);
        if (!in.io_req_bits_kill && !killed(in, prev) && chisel::bit(q.r_valids, stage - 1))
          d.r_valids |= chisel::onehot(stage);
      }
      if (in.reset) d.r_valids = 0;
      auto path = req ? decode(uop.uopc) : Q::NoPath;
      unsigned rm = roundingMode(in);
      bool outDouble = false;
      advancePipe(q.fp_to_fp, d.fp_to_fp, path == Q::Fast,
                  path == Q::Fast ? toFP(in, uop.uopc, rm, outDouble) : Result{}, in.reset);
      advancePipe(q.fp_to_int, d.fp_to_int, path == Q::ToInt,
                  path == Q::ToInt ? toInt(in, uop.uopc, rm) : Result{}, in.reset);
      advancePipe(q.sfma, d.sfma, path == Q::SingleFma,
                  path == Q::SingleFma ? fma(in, uop.uopc, rm, true) : Result{}, in.reset);
      advancePipe(q.dfma, d.dfma, path == Q::DoubleFma,
                  path == Q::DoubleFma ? fma(in, uop.uopc, rm, false) : Result{}, in.reset);
      d.fpmu_double = ((q.fpmu_double << 1) | outDouble) & chisel::low_mask(last);
      if (chisel::bit(q.fp_to_fp.valid, last - 1)) d.fpmu_double_out = chisel::bit(q.fpmu_double, last - 1);
    }

    // fdiv.scala:95 input buffering and conversion; only one request enters HardFloat at a time.
    LLMCPP_HELPER Bits divOperand(Bits rec, bool single) {
      if (!single) return rec;
      uint64_t operand = unboxS(rec);
      if ((expS(operand) >> 6) == 7) return qNaND | (Bits{expS(operand) & 63} << 52) |
                                                 (Bits{1} << 60);
      return unsafeWiden(operand);
    }
    LLMCPP_HELPER bool normalOperand(Bits rec) {
      unsigned code = expD(rec) >> 9;
      return code != 0 && code < 6;
    }
    // DivSqrtRecF64ToRaw_mulAddZ31.sv:245 special results bypass stages A/B;
    // normal results take the full A/B/C/E schedule.
    LLMCPP_HELPER void advanceDiv(const In& in, const Q& q, Q& d, const Uop& uop, bool fpuValid) {
      using namespace boom;
      using namespace llmcpp_fp;
      bool flush = in.io_req_bits_kill;
      d.r_buffer_val = q.r_buffer_val && !flush && !killed(in, q.r_buffer_uop);
      d.r_buffer_uop.br_mask &= ~in.io_brupdate_b1_resolve_mask;
      if (in.io_req_valid && (uop.fu_code & Q::FU_FDV) && !flush && !killed(in, uop)) {
        bool single = uop.uopc != uopFDIV_D && uop.uopc != uopFSQRT_D;
        d.r_buffer_fin = {divOperand(in.io_req_bits_rs1_data, single), divOperand(in.io_req_bits_rs2_data, single),
                          uint8_t(roundingMode(in)), single, uop.uopc == uopFDIV_S || uop.uopc == uopFDIV_D,
                          uop.uopc == uopFSQRT_S || uop.uopc == uopFSQRT_D};
        d.r_buffer_uop = resolved(in, uop);
        d.r_buffer_val = true;
      }
      bool killedInFlight = killed(in, q.r_divsqrt_uop) || flush;
      d.r_divsqrt_killed = q.r_divsqrt_killed || killedInFlight;
      d.r_divsqrt_uop.br_mask &= ~in.io_brupdate_b1_resolve_mask;
      if (q.divsqrt_cycles) --d.divsqrt_cycles;
      const auto& fin = q.r_buffer_fin;
      if (!q.divsqrt_cycles && q.r_buffer_val && !q.r_out_val && (fin.div || fin.sqrt)) {
        bool normal = normalOperand(fin.in1) && (fin.sqrt ? !(fin.in1 & signD) : normalOperand(fin.in2));
        uint64_t lhs = rec65_to_f64(fin.in1);
        auto res = fin.sqrt ? f64_sqrt(lhs, fin.rm) : f64_div(lhs, rec65_to_f64(fin.in2), fin.rm);
        Bits rec = f64_to_rec65(res.v);
        if (normal) {
          int expA = expD(fin.in1), expB = expD(fin.in2);
          int quotientExp = expA - expB + 2047;
          if (quotientExp > 0xdff) quotientExp = 0xc00 | (quotientExp & 511);
          d.divsqrt_exp_PC = fin.sqrt ? expA : quotientExp;
          d.divsqrt_last_sqrt = fin.sqrt;
          int base = fin.sqrt ? expA / 2 + 1024 : quotientExp;
          unsigned code = expD(rec) >> 9;
          d.divsqrt_exp_adjust = code != 0 && code < 6 ? expD(rec) - base : 0;
          d.divsqrt_fraction = rec & chisel::low_mask(52);
        } else {
          // Specials bypass the stages that update the raw exponent/significand.
          int base = fin.sqrt ? (q.divsqrt_exp_PC >> 1) + 1024 : q.divsqrt_exp_PC;
          unsigned code = expD(rec) >> 9;
          unsigned adjust = q.divsqrt_exp_adjust + q.divsqrt_last_sqrt - fin.sqrt;
          rec |= Bits{(base + adjust) & 511u} << 52;
          if (code == 6) rec |= q.divsqrt_fraction;
        }
        d.divsqrt_result = {sanitizeNaN(rec), res.flags};
        d.divsqrt_cycles = normal ? (fin.sqrt ? 6 + 10 + 6 + 4 : 3 + 6 + 5 + 4) : 1;
        d.r_buffer_val = false;
        d.r_divsqrt_uop = resolved(in, q.r_buffer_uop);
        d.r_divsqrt_killed = killed(in, q.r_buffer_uop) || flush;
        d.r_divsqrt_single = fin.single;
        d.r_divsqrt_rm = fin.rm;
      }
      d.r_out_uop.br_mask &= ~in.io_brupdate_b1_resolve_mask;
      if (!fpuValid || killed(in, q.r_out_uop) || flush) d.r_out_val = false;
      if (q.divsqrt_cycles == 1) {
        d.r_out_val = !q.r_divsqrt_killed && !killedInFlight;
        d.r_out_uop = resolved(in, q.r_divsqrt_uop);
        d.r_out_double = q.divsqrt_result;
      }
      if (in.reset) {
        d.r_buffer_val = d.r_out_val = false;
        d.divsqrt_cycles = 0;
      }
    }
    // fdiv.scala:216 output conversion uses the saved precision and rounding mode.
    LLMCPP_HELPER Result divResult(const Q& q) {
      if (!q.r_divsqrt_single) return q.r_out_double;
      auto cvt = narrow(q.r_out_double.data, q.r_divsqrt_rm);
      return {boxS(cvt.data), uint8_t(cvt.flags | q.r_out_double.flags)};
    }

    // util.scala:448 BranchKillableQueue: flow-through when empty, skip holes at the head.
    template<unsigned N> LLMCPP_HELPER bool empty(const Q::Queue<N>& q) {
      return q.enq_ptr == q.deq_ptr && !q.maybe_full;
    }
    template<unsigned N> LLMCPP_HELPER bool deqValid(const In_0& in, const Q::Queue<N>& q, bool enqValid) {
      if (empty(q)) return enqValid;
      return chisel::bit(q.valids, q.deq_ptr) && !in.io_req_bits_kill && !killed(in, q.ram[q.deq_ptr].uop);
    }
    template<unsigned N> LLMCPP_HELPER const Q::Resp& deqBits(const Q::Queue<N>& q, const Q::Resp& enq) {
      return empty(q) ? enq : q.ram[q.deq_ptr];
    }
    template<unsigned N> LLMCPP_HELPER void advanceQueue(const In& in, const Q::Queue<N>& q, Q::Queue<N>& d,
                                                         const Q::Resp& enq, bool enqValid, bool ready) {
      bool isEmpty = empty(q), full = q.enq_ptr == q.deq_ptr && q.maybe_full;
      bool doEnq = enqValid && !full && !(isEmpty && ready);
      bool doDeq = !isEmpty && (ready || !chisel::bit(q.valids, q.deq_ptr));
      if (in.io_req_bits_kill || in.io_brupdate_b1_mispredict_mask || in.io_brupdate_b1_resolve_mask) {
        for (unsigned pending = q.valids; pending; pending &= pending - 1) {
          unsigned idx = chisel::lowest_set(pending);
          const auto& uop = q.ram[idx].uop;
          if (killed(in, uop) || in.io_req_bits_kill) d.valids &= ~chisel::onehot(idx);
          if (uop.br_mask & in.io_brupdate_b1_resolve_mask)
            d.ram.at(idx).uop.br_mask = uop.br_mask & ~in.io_brupdate_b1_resolve_mask;
        }
      }
      if (doEnq) {
        d.ram.at(q.enq_ptr) = {resolved(in, enq.uop), enq.data};
        d.valids |= chisel::onehot(q.enq_ptr);
        d.enq_ptr = q.enq_ptr + 1 == N ? 0 : q.enq_ptr + 1;
      }
      if (doDeq) {
        d.valids &= ~chisel::onehot(q.deq_ptr);
        d.deq_ptr = q.deq_ptr + 1 == N ? 0 : q.deq_ptr + 1;
      }
      if (doEnq != doDeq) d.maybe_full = doEnq;
      if (in.reset) {
        d.valids = d.enq_ptr = d.deq_ptr = 0;
        d.maybe_full = false;
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 24 outputs:
    //   io_fresp_bits_data io_fresp_bits_fflags_bits_flags io_fresp_bits_fflags_bits_uop_rob_idx
    //   io_fresp_bits_fflags_valid io_fresp_bits_uop_dst_rtype io_fresp_bits_uop_fp_val io_fresp_bits_uop_is_amo
    //   io_fresp_bits_uop_pdst io_fresp_bits_uop_rob_idx io_fresp_bits_uop_uses_ldq io_fresp_bits_uop_uses_stq
    //   io_fresp_valid io_fu_types io_ll_iresp_bits_data io_ll_iresp_bits_predicated io_ll_iresp_bits_uop_br_mask
    //   io_ll_iresp_bits_uop_dst_rtype io_ll_iresp_bits_uop_is_amo io_ll_iresp_bits_uop_pdst
    //   io_ll_iresp_bits_uop_rob_idx io_ll_iresp_bits_uop_stq_idx io_ll_iresp_bits_uop_uopc
    //   io_ll_iresp_bits_uop_uses_stq io_ll_iresp_valid
    //   inputs that become readable at this phase (88):
    //     io_brupdate_b1_mispredict_mask io_brupdate_b1_resolve_mask io_fcsr_rm io_req_bits_kill
    //     io_req_bits_rs1_data io_req_bits_rs2_data io_req_bits_rs3_data io_req_bits_uop_bp_debug_if
    //     io_req_bits_uop_bp_xcpt_if io_req_bits_uop_br_mask io_req_bits_uop_br_tag io_req_bits_uop_bypassable
    //     io_req_bits_uop_csr_addr io_req_bits_uop_ctrl_br_type io_req_bits_uop_ctrl_csr_cmd
    //     io_req_bits_uop_ctrl_fcn_dw io_req_bits_uop_ctrl_imm_sel io_req_bits_uop_ctrl_is_load
    //     io_req_bits_uop_ctrl_is_sta io_req_bits_uop_ctrl_is_std io_req_bits_uop_ctrl_op1_sel
    //     io_req_bits_uop_ctrl_op2_sel io_req_bits_uop_ctrl_op_fcn io_req_bits_uop_debug_fsrc
    //     io_req_bits_uop_debug_inst io_req_bits_uop_debug_pc io_req_bits_uop_debug_tsrc io_req_bits_uop_dst_rtype
    //     io_req_bits_uop_edge_inst io_req_bits_uop_exc_cause io_req_bits_uop_exception
    //     io_req_bits_uop_flush_on_commit io_req_bits_uop_fp_single io_req_bits_uop_fp_val io_req_bits_uop_frs3_en
    //     io_req_bits_uop_ftq_idx io_req_bits_uop_fu_code io_req_bits_uop_imm_packed io_req_bits_uop_inst
    //     io_req_bits_uop_iq_type io_req_bits_uop_is_amo io_req_bits_uop_is_br io_req_bits_uop_is_fence
    //     io_req_bits_uop_is_fencei io_req_bits_uop_is_jal io_req_bits_uop_is_jalr io_req_bits_uop_is_rvc
    //     io_req_bits_uop_is_sfb io_req_bits_uop_is_sys_pc2epc io_req_bits_uop_is_unique
    //     io_req_bits_uop_iw_p1_poisoned io_req_bits_uop_iw_p2_poisoned io_req_bits_uop_iw_state
    //     io_req_bits_uop_ldq_idx io_req_bits_uop_ldst io_req_bits_uop_ldst_is_rs1 io_req_bits_uop_ldst_val
    //     io_req_bits_uop_lrs1 io_req_bits_uop_lrs1_rtype io_req_bits_uop_lrs2 io_req_bits_uop_lrs2_rtype
    //     io_req_bits_uop_lrs3 io_req_bits_uop_mem_cmd io_req_bits_uop_mem_signed io_req_bits_uop_mem_size
    //     io_req_bits_uop_pc_lob io_req_bits_uop_pdst io_req_bits_uop_ppred io_req_bits_uop_ppred_busy
    //     io_req_bits_uop_prs1 io_req_bits_uop_prs1_busy io_req_bits_uop_prs2 io_req_bits_uop_prs2_busy
    //     io_req_bits_uop_prs3 io_req_bits_uop_prs3_busy io_req_bits_uop_rob_idx io_req_bits_uop_rxq_idx
    //     io_req_bits_uop_stale_pdst io_req_bits_uop_stq_idx io_req_bits_uop_taken io_req_bits_uop_uopc
    //     io_req_bits_uop_uses_ldq io_req_bits_uop_uses_stq io_req_bits_uop_xcpt_ae_if io_req_bits_uop_xcpt_ma_if
    //     io_req_bits_uop_xcpt_pf_if io_req_valid reset
    // execution-unit.scala:524 FPU has priority even on integer-only responses.
    const auto& fpuUop = q.r_uops[last];
    t.fpu_resp_val = chisel::bit(q.r_valids, last) && !killed(in, fpuUop);
    bool divValid = q.r_out_val && !killed(in, q.r_out_uop);
    bool fpuToInt = t.fpu_resp_val && (fpuUop.fu_code & Q::FU_F2I);
    bool flagsValid = divValid;
    Result result = t.fpu_resp_val ? fpuResult(q, flagsValid) : divResult(q);
    const auto& fpUop = t.fpu_resp_val ? fpuUop : q.r_out_uop;
    out.io_fresp_valid = (t.fpu_resp_val || divValid) && !fpuToInt;
    out.io_fresp_bits_data = result.data;
    out.io_fresp_bits_fflags_valid = flagsValid;
    out.io_fresp_bits_fflags_bits_flags = result.flags;
    out.io_fresp_bits_fflags_bits_uop_rob_idx = fpUop.rob_idx;
    out.io_fresp_bits_uop_dst_rtype = fpUop.dst_rtype;
    out.io_fresp_bits_uop_fp_val = fpUop.fp_val;
    out.io_fresp_bits_uop_is_amo = fpUop.is_amo;
    out.io_fresp_bits_uop_pdst = fpUop.pdst;
    out.io_fresp_bits_uop_rob_idx = fpUop.rob_idx;
    out.io_fresp_bits_uop_uses_ldq = fpUop.uses_ldq;
    out.io_fresp_bits_uop_uses_stq = fpUop.uses_stq;

    // execution-unit.scala:537 Integer writeback and FP store data share an arbiter.
    t.int_enq_valid = fpuToInt && fpuUop.uopc != boom::uopSTA;
    t.int_enq = {resolved(in, fpuUop), result.data};
    t.queue_valid = deqValid(in, q.queue, t.int_enq_valid);
    const auto storeUop = requestUop(in);
    t.sdq_enq_valid = in.io_req_valid && storeUop.uopc == boom::uopSTA && !killed(in, storeUop);
    if (t.sdq_enq_valid || (!t.queue_valid && empty(q.fp_sdq)))
      t.sdq_enq = {storeUop, ieee(in.io_req_bits_rs2_data)};
    out.io_ll_iresp_valid = t.queue_valid || deqValid(in, q.fp_sdq, t.sdq_enq_valid);
    const auto& ir = t.queue_valid ? deqBits(q.queue, t.int_enq) : deqBits(q.fp_sdq, t.sdq_enq);
    out.io_ll_iresp_bits_data = ir.data;
    out.io_ll_iresp_bits_predicated = 0;
    out.io_ll_iresp_bits_uop_br_mask = ir.uop.br_mask & ~in.io_brupdate_b1_resolve_mask;
    out.io_ll_iresp_bits_uop_dst_rtype = ir.uop.dst_rtype;
    out.io_ll_iresp_bits_uop_is_amo = ir.uop.is_amo;
    out.io_ll_iresp_bits_uop_pdst = ir.uop.pdst;
    out.io_ll_iresp_bits_uop_rob_idx = ir.uop.rob_idx;
    out.io_ll_iresp_bits_uop_stq_idx = ir.uop.stq_idx;
    out.io_ll_iresp_bits_uop_uopc = ir.uop.uopc;
    out.io_ll_iresp_bits_uop_uses_stq = ir.uop.uses_stq;
    bool fdiv_busy = q.r_buffer_val || (in.io_req_valid && (in.io_req_bits_uop_fu_code & Q::FU_FDV));
    out.io_fu_types = Q::FU_FPU | (fdiv_busy ? 0 : Q::FU_FDV) |
                      (empty(q.queue) && empty(q.fp_sdq) ? Q::FU_F2I : 0);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const auto uop = requestUop(in);
    advanceFpu(in, q, d, uop);
    advanceDiv(in, q, d, uop, t.fpu_resp_val);
    advanceQueue(in, q.queue, d.queue, t.int_enq, t.int_enq_valid, in.io_ll_iresp_ready);
    advanceQueue(in, q.fp_sdq, d.fp_sdq, t.sdq_enq, t.sdq_enq_valid, in.io_ll_iresp_ready && !t.queue_valid);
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
static_assert(std::is_same_v<FPUExeUnit::In, FPUExeUnit_In> && std::is_same_v<FPUExeUnit::Out, FPUExeUnit_Out> && FPUExeUnit::kFrameV3, "FPUExeUnit: the generated frame was changed");
