// FPUExeUnit model, skeleton v3 (single-file dual-mode version: ZERO #ifdef).
// Behaviour: the SV module FPUExeUnit, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/FPUExeUnit_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "llmcpp_dual.h"
#include "llmcpp_arith_dual.h"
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
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr/SmallTab/Sram
    using Bits = llmcpp::u128;
    using BrMask = boom_cfg::uint_for_t<boom_cfg::kMaxBrCount>;
    enum : int { dfmaLatency = 4, FU_FPU = 64, FU_FDV = 128, FU_F2I = 512 };
    struct TagIntQueue {};
    struct TagSdqQueue {};
    struct Uop {
      BrMask br_mask{};
      uint16_t fu_code{};
      uint8_t uopc{}, rob_idx{}, pdst{}, stq_idx{}, dst_rtype{};
      bool is_amo{}, uses_ldq{}, uses_stq{}, fp_val{};
    };
    struct Result { Bits data{}; uint8_t flags{}; };
    struct Resp { Uop uop{}; Bits data{}; };
    template<int Entries, class Tag> struct Queue {
      llmcpp::SmallTab<Resp, Entries, Tag> ram;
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
    Queue<dfmaLatency + 10, TagIntQueue> queue;
    Queue<3, TagSdqQueue> fp_sdq;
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
    enum : unsigned { last = 3u };

    LLMCPP_HELPER Bits kSignD() { return Bits{1} << 64; }
    LLMCPP_HELPER uint64_t kSignS() { return 1ull << 32; }
    LLMCPP_HELPER Bits kQNaND() { return Bits{0xe008000000000000ull}; }
    LLMCPP_HELPER uint64_t kQNaNS() { return 0xe0400000ull; }

    // tile/FPU.scala:316 recoded formats, NaN boxing and unboxing.
    LLMCPP_HELPER unsigned expD(Bits rec) { return unsigned((rec >> 52) & 0xfffu); }
    LLMCPP_HELPER unsigned expS(uint64_t rec) { return unsigned((rec >> 23) & 0x1ffu); }
    LLMCPP_HELPER Bits boxS(uint64_t rec) {
      return (Bits{0xfff} << 53) | ((Bits{rec} & (1ull << 31)) << 21) |
             (Bits{0xfffff} << 32) | ((rec & kSignS()) >> 1) | (rec & chisel::low_mask(31));
    }
    LLMCPP_HELPER uint64_t unswizzle(Bits rec) {
      return uint64_t(((rec & (1ull << 31)) << 1) | ((rec >> 21) & (1ull << 31)) |
             (rec & chisel::low_mask(31)));
    }
    LLMCPP_HELPER uint64_t unboxS(Bits rec) {
      return unswizzle(rec) | ((rec >> 60) == 31 ? 0ull : kQNaNS());
    }
    LLMCPP_HELPER Bits unsafeWiden(uint64_t rec) {
      unsigned exponent = expS(rec), code = exponent >> 6;
      unsigned converted = exponent + 1792u;
      if (code == 0 || code >= 6) converted = (code << 9) | (converted & 511u);
      return ((rec & kSignS()) ? kSignD() : Bits{0}) | (Bits{converted} << 52) |
             (Bits{rec & chisel::low_mask(23)} << 29);
    }
    LLMCPP_HELPER Bits unbox(Bits rec, bool single) {
      return !single ? rec : (rec >> 60) == 31 ? unsafeWiden(unswizzle(rec)) : kQNaND();
    }
    LLMCPP_HELPER uint64_t ieee(Bits rec) {
      uint64_t data = llmcpp_arith::rec65_to_f64_inline(rec);
      if ((expD(rec) >> 9) == 7u)
        data = (data & ~chisel::low_mask(32)) | llmcpp_arith::rec33_to_f32_inline(unswizzle(rec));
      return data;
    }
    LLMCPP_HELPER Bits sanitizeNaN(Bits rec) {
      return llmcpp_arith::sanitizeNaN(rec);
    }
    LLMCPP_HELPER unsigned roundingMode(const In& in) {
      unsigned rm = in.io_req_bits_uop_imm_packed & 7u;
      return rm == 7u ? unsigned(in.io_fcsr_rm & 7u) : rm;
    }
    LLMCPP_HELPER Result narrow(Bits rec, unsigned rm) {
      auto r = llmcpp_arith::fpu_narrow(rec, rm);
      return {r.data, r.flags};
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
      bool single = uopc == uopFCLASS_S || uopc == uopCMPR_S || uopc == uopFCVT_X_S;
      bool ren2 = uopc == uopCMPR_S || uopc == uopCMPR_D;
      bool wflags = ren2 || uopc == uopFCVT_X_S || uopc == uopFCVT_X_D;
      bool typeTagOut0 = uopc == uopFMV_X_D || uopc == uopFCVT_X_D || uopc == uopCMPR_D || uopc == uopFCLASS_D;
      bool fmt0 = (uopc != uopFMV_X_W) && !single;
      Bits in1 = unbox(in.io_req_bits_rs1_data, single);
      Bits in2 = ren2 ? unbox(in.io_req_bits_rs2_data, single) : Bits{0};
      unsigned typ = (in.io_req_bits_uop_imm_packed >> 8) & 3u;
      auto r = llmcpp_arith::fpu_to_int(fmt0, in1, in2, ren2, rm, typ, typeTagOut0, wflags);
      return {r.data, r.flags};
    }

    // tile/FPU.scala:573 FPToFP: sign injection and min/max preserve recoded payloads.
    LLMCPP_HELPER Result toFP(const In& in, unsigned uopc, unsigned rm, bool& outDouble) {
      using namespace boom;
      bool single = uopc == uopFCVT_D_S || uopc == uopFSGNJ_S || uopc == uopFMINMAX_S;
      outDouble = uopc == uopFCVT_D_S || uopc == uopFSGNJ_D || uopc == uopFMINMAX_D;
      bool ren2 = uopc == uopFSGNJ_S || uopc == uopFSGNJ_D || uopc == uopFMINMAX_S || uopc == uopFMINMAX_D;
      bool wflags = uopc == uopFCVT_S_D || uopc == uopFCVT_D_S || uopc == uopFMINMAX_S || uopc == uopFMINMAX_D;
      Bits a = unbox(in.io_req_bits_rs1_data, single);
      Bits b = ren2 ? unbox(in.io_req_bits_rs2_data, single) : Bits{0};
      auto r = llmcpp_arith::fpu_to_fp(a, b, ren2, rm, outDouble, wflags);
      return {r.data, r.flags};
    }

    // tile/FPU.scala:697 FMA pipe: one rounded result with four cycles of latency.
    LLMCPP_HELPER Result fma(const In& in, unsigned uopc, unsigned rm, bool single) {
      using namespace boom;
      bool add = uopc == uopFADD_S || uopc == uopFADD_D;
      bool sub = uopc == uopFSUB_S || uopc == uopFSUB_D;
      bool mul = uopc == uopFMUL_S || uopc == uopFMUL_D;
      bool negProd = uopc == uopFNMADD_S || uopc == uopFNMADD_D || uopc == uopFNMSUB_S || uopc == uopFNMSUB_D;
      bool negAddend = uopc == uopFMSUB_S || uopc == uopFMSUB_D || uopc == uopFNMADD_S || uopc == uopFNMADD_D;
      unsigned fmaCmd = (negProd ? 2u : 0u) | ((negAddend || sub) ? 1u : 0u);
      if (single) {
        uint64_t a = unboxS(in.io_req_bits_rs1_data);
        uint64_t b_raw = unboxS(in.io_req_bits_rs2_data);
        uint64_t b = (add || sub) ? (uint64_t{256} << 23) : b_raw;
        uint64_t c = (add || sub) ? b_raw : mul ? ((a ^ b_raw) & kSignS()) : unboxS(in.io_req_bits_rs3_data);
        auto r = llmcpp_arith::fpu_sfma(fmaCmd, a, b, c, rm);
        return {r.data, r.flags};
      }
      Bits a = in.io_req_bits_rs1_data;
      Bits b_raw = in.io_req_bits_rs2_data;
      Bits b = (add || sub) ? (Bits{2048} << 52) : b_raw;
      Bits c = (add || sub) ? b_raw : mul ? ((a ^ b_raw) & kSignD()) : in.io_req_bits_rs3_data;
      auto r = llmcpp_arith::fpu_dfma(fmaCmd, a, b, c, rm);
      return {r.data, r.flags};
    }

    // fpu.scala:232 writeback mux (the fast pipe's payload is the invalid-cycle default).
    LLMCPP_HELPER Result fpuResult(const Q& q, bool& valid) {
      valid = chisel::bit(q.dfma.valid | q.sfma.valid | q.fp_to_int.valid | q.fp_to_fp.valid, last);
      if (chisel::bit(q.dfma.valid, last)) return q.dfma.bits[last];
      if (chisel::bit(q.sfma.valid, last)) return {boxS(uint64_t(q.sfma.bits[last].data)), q.sfma.bits[last].flags};
      if (chisel::bit(q.fp_to_int.valid, last)) return q.fp_to_int.bits[last];
      const auto& fast = q.fp_to_fp.bits[last];
      return {q.fpmu_double_out ? fast.data : boxS(uint64_t(fast.data)), fast.flags};
    }
    LLMCPP_HELPER void advancePipe(const Q::Pipe& q, Q::Pipe& d, bool valid, const Result& result, bool reset) {
      d.valid = reset ? 0u : (((q.valid << 1) | (valid ? 1u : 0u)) & 0xfu);
      if (q.valid & 1u) d.bits.at(1) = q.bits[0];
      if (q.valid & 2u) d.bits.at(2) = q.bits[1];
      if (q.valid & 4u) d.bits.at(3) = q.bits[2];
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
      return (in.io_brupdate_b1_mispredict_mask & uop.br_mask) != 0;
    }
    LLMCPP_HELPER Uop resolved(const In_0& in, Uop uop) {
      uop.br_mask &= ~in.io_brupdate_b1_resolve_mask;
      return uop;
    }
    LLMCPP_HELPER void advanceFpu(const In& in, const Q& q, Q& d, const Uop& uop) {
      bool req = in.io_req_valid && ((uop.fu_code & (Q::FU_FPU | Q::FU_F2I)) != 0);
      d.r_uops.at(0) = resolved(in, uop);
      d.r_valids = (req && !in.io_req_bits_kill && !killed(in, uop)) ? 1u : 0u;
      for (unsigned stage = 1u; stage < 4u; ++stage) {
        const auto& prev = q.r_uops[stage - 1u];
        d.r_uops.at(stage) = resolved(in, prev);
        if (!in.io_req_bits_kill && !killed(in, prev) && chisel::bit(q.r_valids, stage - 1u))
          d.r_valids |= chisel::onehot(stage);
      }
      if (in.reset) d.r_valids = 0u;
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
      d.fpmu_double = ((q.fpmu_double << 1) | (outDouble ? 1u : 0u)) & 7u;
      if (chisel::bit(q.fp_to_fp.valid, 2u)) d.fpmu_double_out = chisel::bit(q.fpmu_double, 2u);
    }

    // fdiv.scala:95 Exact RoundAnyRawFNToRecFN_ie8_is24_oe11_os53 (fixes NaN/zero/inf exp bug).
    LLMCPP_HELPER Bits divOperand(Bits rec, bool single) {
      if (!single) return rec;
      uint64_t operand = unboxS(rec);
      unsigned e = expS(operand);
      unsigned code = e >> 6;
      bool isZero = (code == 0u);
      bool isInf = (code == 6u);
      bool isNaN = (code == 7u);
      bool sign = (!isNaN) && ((operand & kSignS()) != 0);
      unsigned expOut = (e + 0x700u) & 0xfffu;
      if (isZero) expOut &= ~0xe00u;
      if (isInf) expOut = (expOut & ~0x200u) | 0xc00u;
      if (isNaN) expOut |= 0xe00u;
      Bits frac = (isNaN || isZero) ? (isNaN ? (Bits{1} << 51) : Bits{0}) : (Bits{operand & chisel::low_mask(23)} << 29);
      return (sign ? kSignD() : Bits{0}) | (Bits{expOut} << 52) | frac;
    }
    LLMCPP_HELPER bool normalOperand(Bits rec) {
      unsigned code = expD(rec) >> 9;
      return code != 0u && code < 6u;
    }
    // DivSqrtRecF64ToRaw_mulAddZ31.sv:245 special results bypass stages A/B;
    // normal results take the full A/B/C/E schedule.
    LLMCPP_HELPER void advanceDiv(const In& in, const Q& q, Q& d, const Uop& uop, bool fpuValid) {
      using namespace boom;
      bool flush = in.io_req_bits_kill;
      d.r_buffer_val = q.r_buffer_val && !flush && !killed(in, q.r_buffer_uop);
      d.r_buffer_uop.br_mask &= ~in.io_brupdate_b1_resolve_mask;
      if (in.io_req_valid && ((uop.fu_code & Q::FU_FDV) != 0) && !flush && !killed(in, uop)) {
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
      if (q.divsqrt_cycles) d.divsqrt_cycles = q.divsqrt_cycles - 1u;
      const auto& fin = q.r_buffer_fin;
      if (!q.divsqrt_cycles && q.r_buffer_val && !q.r_out_val && (fin.div || fin.sqrt)) {
        bool normal = normalOperand(fin.in1) && (fin.sqrt ? !(fin.in1 & kSignD()) : normalOperand(fin.in2));
        auto res = llmcpp_arith::fpu_divsqrt(
          fin.in1, fin.in2, fin.rm, fin.sqrt, normal,
          q.divsqrt_exp_PC, q.divsqrt_exp_adjust, q.divsqrt_last_sqrt, q.divsqrt_fraction,
          d.divsqrt_exp_PC, d.divsqrt_exp_adjust, d.divsqrt_last_sqrt, d.divsqrt_fraction);
        d.divsqrt_result = {res.data, res.flags};
        d.divsqrt_cycles = normal ? (fin.sqrt ? 26u : 18u) : 1u;
        d.r_buffer_val = false;
        d.r_divsqrt_uop = resolved(in, q.r_buffer_uop);
        d.r_divsqrt_killed = killed(in, q.r_buffer_uop) || flush;
        d.r_divsqrt_single = fin.single;
        d.r_divsqrt_rm = fin.rm;
      }
      d.r_out_uop.br_mask &= ~in.io_brupdate_b1_resolve_mask;
      if (!fpuValid || killed(in, q.r_out_uop) || flush) d.r_out_val = false;
      if (q.divsqrt_cycles == 1u) {
        d.r_out_val = !q.r_divsqrt_killed && !killedInFlight;
        d.r_out_uop = resolved(in, q.r_divsqrt_uop);
        d.r_out_double = q.divsqrt_result;
      }
      if (in.reset) {
        d.r_buffer_val = d.r_out_val = false;
        d.divsqrt_cycles = 0u;
      }
    }
    // fdiv.scala:216 output conversion uses the saved precision and rounding mode.
    LLMCPP_HELPER Result divResult(const Q& q) {
      if (!q.r_divsqrt_single) return q.r_out_double;
      auto cvt = narrow(q.r_out_double.data, q.r_divsqrt_rm);
      return {boxS(uint64_t(cvt.data)), uint8_t(cvt.flags | q.r_out_double.flags)};
    }

    // util.scala:448 BranchKillableQueue: flow-through when empty, skip holes at the head.
    template<int N, class Tag> LLMCPP_HELPER bool empty(const Q::Queue<N, Tag>& q) {
      return q.enq_ptr == q.deq_ptr && !q.maybe_full;
    }
    template<int N, class Tag> LLMCPP_HELPER bool deqValid(const In_0& in, const Q::Queue<N, Tag>& q, bool enqValid) {
      if (empty(q)) return enqValid;
      return chisel::bit(q.valids, q.deq_ptr) && !in.io_req_bits_kill && !killed(in, q.ram[q.deq_ptr].uop);
    }
    template<int N, class Tag> LLMCPP_HELPER Q::Resp deqBits(const Q::Queue<N, Tag>& q, const Q::Resp& enq) {
      return empty(q) ? enq : q.ram[q.deq_ptr];
    }
    template<int N, class Tag> LLMCPP_HELPER void advanceQueue(const In& in, const Q::Queue<N, Tag>& q, Q::Queue<N, Tag>& d,
                                                               const Q::Resp& enq, bool enqValid, bool ready) {
      bool isEmpty = empty(q), full = q.enq_ptr == q.deq_ptr && q.maybe_full;
      bool doEnq = enqValid && !full && !(isEmpty && ready);
      bool doDeq = !isEmpty && (ready || !chisel::bit(q.valids, q.deq_ptr));
      if (in.io_req_bits_kill || in.io_brupdate_b1_mispredict_mask || in.io_brupdate_b1_resolve_mask) {
        LLMCPP_FOR_EACH_BIT(idx, N, q.valids) {
          auto entry = q.ram[idx];
          if (killed(in, entry.uop) || in.io_req_bits_kill) d.valids &= ~chisel::onehot(idx);
          if (entry.uop.br_mask & in.io_brupdate_b1_resolve_mask) {
            entry.uop.br_mask &= ~in.io_brupdate_b1_resolve_mask;
            d.ram.set(idx, entry);
          }
        }
      }
      if (doEnq) {
        d.ram.set(q.enq_ptr, {resolved(in, enq.uop), enq.data});
        d.valids |= chisel::onehot(q.enq_ptr);
        d.enq_ptr = (q.enq_ptr + 1u == (unsigned)N) ? 0u : (q.enq_ptr + 1u);
      }
      if (doDeq) {
        d.valids &= ~chisel::onehot(q.deq_ptr);
        d.deq_ptr = (q.deq_ptr + 1u == (unsigned)N) ? 0u : (q.deq_ptr + 1u);
      }
      if (doEnq != doDeq) d.maybe_full = doEnq;
      if (in.reset) {
        d.valids = d.enq_ptr = d.deq_ptr = 0u;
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
    // execution-unit.scala:524 FPU has priority even on integer-only responses.
    const auto& fpuUop = q.r_uops[last];
    t.fpu_resp_val = chisel::bit(q.r_valids, last) && !killed(in, fpuUop);
    bool divValid = q.r_out_val && !killed(in, q.r_out_uop);
    bool fpuToInt = t.fpu_resp_val && ((fpuUop.fu_code & Q::FU_F2I) != 0);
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
    const auto ir = t.queue_valid ? deqBits(q.queue, t.int_enq) : deqBits(q.fp_sdq, t.sdq_enq);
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
    bool fdiv_busy = q.r_buffer_val || (in.io_req_valid && ((in.io_req_bits_uop_fu_code & Q::FU_FDV) != 0));
    out.io_fu_types = Q::FU_FPU | (fdiv_busy ? 0u : Q::FU_FDV) |
                      (empty(q.queue) && empty(q.fp_sdq) ? Q::FU_F2I : 0u);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change; read q, not d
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
