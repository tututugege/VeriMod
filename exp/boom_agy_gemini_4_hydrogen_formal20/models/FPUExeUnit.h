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
  struct FpuPipeUop {
    uint16_t br_mask{};
    uint8_t uopc{};
    uint8_t fu_code_f2i{};
    uint8_t rob_idx{};
    uint8_t stq_idx{};
    uint8_t pdst{};
    uint8_t is_amo{};
    uint8_t uses_ldq{};
    uint8_t uses_stq{};
    uint8_t dst_rtype{};
    uint8_t fp_val{};
  };
  struct FpuPipeStage {
    FpuPipeUop uop{};
    llmcpp::u128 data{};
    uint8_t flags{};
    uint8_t kind{}; // 0=none, 1=dfma, 2=sfma, 3=fpiu, 4=fpmu
  };
  struct FdivUop {
    uint16_t br_mask{};
    uint8_t rob_idx{};
    uint8_t pdst{};
    uint8_t is_amo{};
    uint8_t uses_ldq{};
    uint8_t uses_stq{};
    uint8_t dst_rtype{};
    uint8_t fp_val{};
  };
  struct QueueEntry {
    uint16_t br_mask{};
    uint8_t uopc{};
    uint8_t rob_idx{};
    uint8_t stq_idx{};
    uint8_t pdst{};
    uint8_t is_amo{};
    uint8_t uses_stq{};
    uint8_t dst_rtype{};
    llmcpp::u128 data{};
  };

  static constexpr int kFpuLatency = boom_cfg::kDfmaLatency;
  static constexpr int kFpiuQueueEntries = kFpuLatency + 10;
  static constexpr int kFpSdqEntries = 3;

  // FPUUnit / FPU (fpu.scala, functional-unit.scala)
  uint8_t fpu_valid_mask{};
  llmcpp::DArr<FpuPipeStage, kFpuLatency> fpu_pipe{};
  llmcpp::u128 fpmu_last_raw_data{};
  uint8_t fpmu_last_flags{};
  bool fpmu_last_double{};

  // FDivSqrtUnit (fdiv.scala)
  bool r_buffer_val{};
  FdivUop r_buffer_uop{};
  uint8_t r_buffer_fin_typeTagIn{};
  bool r_buffer_fin_div{};
  bool r_buffer_fin_sqrt{};
  uint8_t r_buffer_fin_rm{};
  llmcpp::u128 r_buffer_fin_in1{};
  llmcpp::u128 r_buffer_fin_in2{};

  bool r_divsqrt_val{};
  bool r_divsqrt_killed{};
  FdivUop r_divsqrt_uop{};
  uint8_t r_divsqrt_fin_typeTagIn{};
  uint8_t r_divsqrt_fin_rm{};
  uint8_t divsqrt_cnt{};
  llmcpp::u128 divsqrt_res_data{};
  uint8_t divsqrt_res_flags{};
  uint16_t ds_sexp_pc{};
  bool ds_e_e_div{};
  uint64_t ds_sig_e{};

  bool r_out_val{};
  FdivUop r_out_uop{};
  uint8_t r_out_flags_double{};
  llmcpp::u128 r_out_wdata_double{};

  // HasFpiu queues: BranchKillableQueue (14 entries) & fp_sdq (3 entries)
  uint16_t queue_valids{};
  uint8_t queue_enq_ptr{};
  uint8_t queue_deq_ptr{};
  bool queue_maybe_full{};
  llmcpp::DArr<QueueEntry, kFpiuQueueEntries> queue_entries{};

  uint8_t fp_sdq_valids{};
  uint8_t fp_sdq_enq_ptr{};
  uint8_t fp_sdq_deq_ptr{};
  bool fp_sdq_maybe_full{};
  llmcpp::DArr<QueueEntry, kFpSdqEntries> fp_sdq_entries{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
  bool fpu_resp_valid{};
  bool divsqrt_out_valid{};
  bool queue_enq_valid{};
  bool queue_deq_valid{};
  bool fp_sdq_enq_valid{};
  bool fp_sdq_deq_valid{};
  bool queue_empty{};
  bool fp_sdq_empty{};
  Q::QueueEntry queue_enq_entry{};
  Q::QueueEntry fp_sdq_enq_entry{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
  // Models boom.v3.exu.FPUExeUnit (execution-unit.scala) with FPUUnit/FPU (fpu.scala),
  // FDivSqrtUnit (fdiv.scala), and BranchKillableQueue (util.scala) for F2I & FP store data.
  // ph_state: empty (all outputs depend on ph_0 inputs/masks); ph_0: all 24 outputs; ph_next: state updates.
  static constexpr uint16_t kBrMaskAll = (uint16_t)chisel::low_mask(boom_cfg::kMaxBrCount);
  static constexpr unsigned kFU_FPU = 1u << 6;
  static constexpr unsigned kFU_FDV = 1u << 7;
  static constexpr unsigned kFU_F2I = 1u << 9;
  static constexpr llmcpp::u128 kMask65 = ((llmcpp::u128)1 << 65) - 1;
  static constexpr uint64_t kCanonRec33 = 0x0E0400000ull;
  static constexpr llmcpp::u128 kCanonRec65 = ((llmcpp::u128)0x0E008ull << 48);

  LLMCPP_HELPER bool is_killed(uint16_t mispredict_mask, uint16_t br_mask) {
    return (mispredict_mask & br_mask) != 0;
  }

  LLMCPP_HELPER uint16_t clear_br_mask(uint16_t resolve_mask, uint16_t br_mask) {
    return (uint16_t)(br_mask & ~resolve_mask) & kBrMaskAll;
  }

  LLMCPP_HELPER uint8_t norm_rm(uint8_t rm) {
    return (rm == 5 || rm == 7) ? llmcpp_fp::kRM_RTZ : rm;
  }

  LLMCPP_HELPER llmcpp::u128 box_rec33(uint64_t r33) {
    uint64_t v = r33 & chisel::low_mask(33);
    return ((llmcpp::u128)0xFFFull << 53) |
           ((llmcpp::u128)chisel::bit(v, 31) << 52) |
           ((llmcpp::u128)0xFFFFFull << 32) |
           ((llmcpp::u128)chisel::bit(v, 32) << 31) |
           (llmcpp::u128)(v & chisel::low_mask(31));
  }

  LLMCPP_HELPER bool is_box_rec65(llmcpp::u128 r65) {
    return ((uint64_t)(r65 >> 60) & 0x1Fu) == 0x1Fu;
  }

  LLMCPP_HELPER uint64_t unbox_rec65_to_rec33(llmcpp::u128 r65) {
    uint64_t lo = uint64_t(r65);
    uint64_t raw = (uint64_t(chisel::bit(lo, 31)) << 32) | (uint64_t(chisel::bit(lo, 52)) << 31) | (lo & chisel::low_mask(31));
    return is_box_rec65(r65) ? raw : kCanonRec33;
  }

  LLMCPP_HELPER llmcpp::u128 sanitize_nan65(llmcpp::u128 r65) {
    if (((uint64_t)(r65 >> 61) & 7u) == 7u) {
      return r65 & ~(((llmcpp::u128)1 << 52) | ((llmcpp::u128)1 << 60));
    }
    return r65 & kMask65;
  }

  LLMCPP_HELPER uint32_t ieee_rec33(uint64_t r33) {
    if (((r33 >> 29) & 7u) == 7u) {
      return ((uint32_t)chisel::bit(r33, 32) << 31) | (0xFFu << 23) | (uint32_t)(r33 & 0x7FFFFFu);
    }
    return llmcpp_fp::rec33_to_f32(r33);
  }

  // Matches rocket-chip HasFPUParameters.ieee(x) for fLen=64, minFLen=32
  LLMCPP_HELPER uint64_t ieee_rec65(llmcpp::u128 r65) {
    if (((uint64_t)(r65 >> 61) & 7u) == 7u) {
      uint32_t sign65 = chisel::bit(uint64_t(r65 >> 64), 0) ? 1u : 0u;
      uint32_t hi = (sign65 << 31) | (0x7FFu << 20) | (uint32_t)(uint64_t(r65 >> 32) & 0xFFFFFu);
      uint64_t lo_raw = uint64_t(r65);
      uint64_t prev_rec = (uint64_t(chisel::bit(lo_raw, 31)) << 32) | (uint64_t(chisel::bit(lo_raw, 52)) << 31) | (lo_raw & chisel::low_mask(31));
      uint32_t lo = ieee_rec33(prev_rec);
      return ((uint64_t)hi << 32) | lo;
    }
    return llmcpp_fp::rec65_to_f64(r65);
  }

  LLMCPP_HELPER uint32_t f32_from_rec65(llmcpp::u128 r65) {
    if (!is_box_rec65(r65)) return llmcpp_fp::kCanonNaN32;
    uint64_t lo = uint64_t(r65);
    uint64_t r33 = (uint64_t(chisel::bit(lo, 31)) << 32) | (uint64_t(chisel::bit(lo, 52)) << 31) | (lo & chisel::low_mask(31));
    uint32_t f = ieee_rec33(r33);
    if (((r33 >> 29) & 7u) == 7u && (r33 & 0x7FFFFFull) == 0) f |= 1u;
    return f;
  }

  LLMCPP_HELPER uint64_t f64_from_rec65(llmcpp::u128 r65) {
    uint64_t f = llmcpp_fp::rec65_to_f64(r65);
    if (((uint64_t)(r65 >> 61) & 7u) == 7u && (uint64_t(r65) & 0xFFFFFFFFFFFFFull) == 0) f |= 1ull;
    return f;
  }

  // Exact RecFN33 classify (matching FType.classify in FPToInt.sv)
  LLMCPP_HELPER uint16_t classify_rec33(uint64_t r33) {
    bool sign = chisel::bit(r33, 32);
    unsigned code = (unsigned)((r33 >> 29) & 7u);
    unsigned code_hi = code >> 1;
    unsigned exp9 = (unsigned)((r33 >> 23) & 0x1FFu);
    bool is_high_sub = (exp9 & 0x7Fu) < 2u;
    bool is_sub = (code == 1u) || (code_hi == 1u && is_high_sub);
    bool is_norm = (code_hi == 1u && !is_high_sub) || (code_hi == 2u);
    bool is_zero = (code == 0u);
    bool is_inf = (code == 6u);
    bool is_nan = (code == 7u);
    bool is_snan = is_nan && !chisel::bit(r33, 22);
    bool is_qnan = is_nan && chisel::bit(r33, 22);
    return (uint16_t)(
      ((is_qnan ? 1u : 0u) << 9) |
      ((is_snan ? 1u : 0u) << 8) |
      (((is_inf && !sign) ? 1u : 0u) << 7) |
      (((is_norm && !sign) ? 1u : 0u) << 6) |
      (((is_sub && !sign) ? 1u : 0u) << 5) |
      (((is_zero && !sign) ? 1u : 0u) << 4) |
      (((is_zero && sign) ? 1u : 0u) << 3) |
      (((is_sub && sign) ? 1u : 0u) << 2) |
      (((is_norm && sign) ? 1u : 0u) << 1) |
      ((is_inf && sign) ? 1u : 0u));
  }

  // Exact RecFN65 classify (matching FType.classify in FPToInt.sv)
  LLMCPP_HELPER uint16_t classify_rec65(llmcpp::u128 r65) {
    bool sign = chisel::bit(uint64_t(r65 >> 64), 0);
    unsigned code = (unsigned)((uint64_t)(r65 >> 61) & 7u);
    unsigned code_hi = code >> 1;
    unsigned exp12 = (unsigned)((uint64_t)(r65 >> 52) & 0xFFFu);
    bool is_high_sub = (exp12 & 0x3FFu) < 2u;
    bool is_sub = (code == 1u) || (code_hi == 1u && is_high_sub);
    bool is_norm = (code_hi == 1u && !is_high_sub) || (code_hi == 2u);
    bool is_zero = (code == 0u);
    bool is_inf = (code == 6u);
    bool is_nan = (code == 7u);
    bool is_snan = is_nan && !chisel::bit(uint64_t(r65), 51);
    bool is_qnan = is_nan && chisel::bit(uint64_t(r65), 51);
    return (uint16_t)(
      ((is_qnan ? 1u : 0u) << 9) |
      ((is_snan ? 1u : 0u) << 8) |
      (((is_inf && !sign) ? 1u : 0u) << 7) |
      (((is_norm && !sign) ? 1u : 0u) << 6) |
      (((is_sub && !sign) ? 1u : 0u) << 5) |
      (((is_zero && !sign) ? 1u : 0u) << 4) |
      (((is_zero && sign) ? 1u : 0u) << 3) |
      (((is_sub && sign) ? 1u : 0u) << 2) |
      (((is_norm && sign) ? 1u : 0u) << 1) |
      ((is_inf && sign) ? 1u : 0u));
  }

  // FDivSqrtUnit.upconvert: RecFN32 -> RecFN65 (RecFNToRecFN_1.sv)
  LLMCPP_HELPER llmcpp::u128 upconvert_s2d(llmcpp::u128 r65) {
    uint64_t r33 = unbox_rec65_to_rec33(r65);
    unsigned code = (unsigned)((r33 >> 29) & 7u);
    bool sign = chisel::bit(r33, 32);
    if (code == 7u) return kCanonRec65;
    if (code == 6u) return ((llmcpp::u128)sign << 64) | ((llmcpp::u128)0xC00ull << 52);
    if (code == 0u) {
      unsigned exp9 = (unsigned)((r33 >> 23) & 0x1FFu);
      unsigned exp12 = (exp9 + 0x700u) & 0x1FFu;
      return ((llmcpp::u128)sign << 64) | ((llmcpp::u128)exp12 << 52);
    }
    unsigned exp9 = (unsigned)((r33 >> 23) & 0x1FFu);
    unsigned exp12 = (exp9 + 0x700u) & 0xFFFu;
    uint64_t fract52 = (r33 & 0x7FFFFFull) << 29;
    return ((llmcpp::u128)sign << 64) | ((llmcpp::u128)exp12 << 52) | (llmcpp::u128)fract52;
  }

  // HardFloat 25-bit rounding mask (RoundAnyRawFNToRecFN_ie11_is53 / ie8_is26)
  LLMCPP_HELPER uint32_t round_mask25(uint16_t rm_t1) {
    uint8_t sh = (uint8_t)(rm_t1 & 0x3Fu);
    auto rbit = [&](unsigned p) -> uint32_t { return (p + sh >= 64u) ? 1u : 0u; };
    if (!chisel::bit(rm_t1, 8)) return 0u;
    if (!chisel::bit(rm_t1, 7)) {
      return chisel::bit(rm_t1, 6) ? ((rbit(0u) << 2) | (rbit(1u) << 1) | rbit(2u)) : 0u;
    }
    if (chisel::bit(rm_t1, 6)) return 0x1FFFFFFu;
    uint32_t hi22 = 0u;
    for (unsigned i = 0; i < 22; ++i) hi22 |= (rbit(42u + i) << (21u - i));
    return (hi22 << 3) | 7u;
  }

  // Exact sRoundedExp & roundedSig from RoundAnyRawFNToRecFN_ie11_is53_oe8_os24.sv
  struct RawD2sParts { int16_t s_rnd; uint32_t rsig; };
  LLMCPP_HELPER RawD2sParts round_d2s_raw_parts(llmcpp::u128 r65, uint8_t rm) {
    uint16_t in_sexp = (uint16_t)((uint64_t)(r65 >> 52) & 0xFFFu);
    int16_t s_adj = (int16_t)in_sexp - 0x700;
    uint32_t mask25 = round_mask25((uint16_t)(~s_adj & 0x1FFu));
    uint64_t fract52 = uint64_t(r65) & 0xFFFFFFFFFFFFFull;
    bool is_nz = ((in_sexp >> 9) != 0u);
    uint64_t in_sig54 = ((is_nz ? 1ull : 0ull) << 52) | fract52;
    uint32_t sig_hi26 = (uint32_t)((in_sig54 >> 28) & 0x3FFFFFFu);
    uint32_t gen0 = (1u << 25) | (~mask25 & 0x1FFFFFFu);
    uint32_t gen1 = (mask25 << 1) | 1u;
    uint32_t round_pos = sig_hi26 & gen0 & gen1;
    uint32_t any_extra = (((uint32_t)((in_sig54 >> 28) & 0x1FFFFFFu) << 1) | ((in_sig54 & chisel::low_mask(28)) != 0 ? 1u : 0u)) & gen1;
    bool sign = chisel::bit(uint64_t(r65 >> 64), 0);
    bool rne = (rm == 0u), rmm = (rm == 4u), r_odd = (rm == 6u);
    bool mag_up = (rm == 2u && sign) || (rm == 3u && !sign);
    uint32_t rsig = 0u;
    if (((rne || rmm) && round_pos != 0u) || (mag_up && (round_pos != 0u || any_extra != 0u))) {
      rsig = (((uint32_t)((in_sig54 >> 29) & 0x1FFFFFFu) | mask25) + 1u) &
             ~((rne && round_pos != 0u && any_extra == 0u) ? gen1 : 0u);
    } else {
      rsig = ((uint32_t)((in_sig54 >> 29) & 0x1FFFFFFu) & ~mask25) |
             ((r_odd && (round_pos != 0u || any_extra != 0u)) ? (gen0 & gen1) : 0u);
    }
    int16_t s_rnd = s_adj + (int16_t)((rsig >> 24) & 3u);
    return {s_rnd, rsig};
  }

  // Exact special-case (NaN / Inf / Zero / overflow-Inf / totalUnderflow) RecFN32 for d2s
  LLMCPP_HELPER uint64_t d2s_special_rec33(llmcpp::u128 r65, uint32_t ieee_v, uint8_t rm_e) {
    unsigned code = (unsigned)((uint64_t)(r65 >> 61) & 7u);
    bool sign = chisel::bit(uint64_t(r65 >> 64), 0);
    if (code == 7u) {
      uint64_t exp9 = 0x1C0ull | (((uint64_t)(r65 >> 52) - 0x700ull) & 0x3Full);
      return (exp9 << 23) | (1ull << 22);
    }
    RawD2sParts p = round_d2s_raw_parts(r65, rm_e);
    if (code == 6u || ieee_v == 0x7F800000u || ieee_v == 0xFF800000u) {
      uint64_t exp9 = 0x180ull | (uint64_t)(p.s_rnd & 0x3Fu);
      return ((uint64_t)sign << 32) | (exp9 << 23) | (uint64_t)(p.rsig & 0x7FFFFFull);
    }
    uint64_t exp9 = (uint64_t)(p.s_rnd & 0x3Fu);
    return ((uint64_t)sign << 32) | (exp9 << 23);
  }

  // Exact RoundAnyRawFNToRecFN_ie11_is55_oe11_os53{_1} for FMA/DivSqrt special/overflow/underflow outputs
  LLMCPP_HELPER llmcpp::u128 round_raw_d_special(
      bool is_fma, bool is_nan, bool is_inf, bool sign,
      uint16_t in_sexp13, uint64_t in_sig56, uint8_t rm) {
    uint16_t rm_t1 = (uint16_t)(~in_sexp13 & 0xFFFu);
    uint8_t sh = (uint8_t)(rm_t1 & 0x3Fu);
    auto rbit = [&](unsigned p) -> uint64_t { return (p + sh >= 64u) ? 1ull : 0ull; };
    uint64_t mask54 = 0ull;
    if (chisel::bit(rm_t1, 11)) {
      if (chisel::bit(rm_t1, 10)) {
        if (((rm_t1 >> 6) & 0xFu) != 0u) {
          mask54 = chisel::low_mask(54);
        } else {
          uint64_t hi51 = 0ull;
          for (unsigned i = 0; i < 51; ++i) hi51 |= (rbit(13u + i) << (50u - i));
          mask54 = (hi51 << 3) | 7ull;
        }
      } else if (((rm_t1 >> 6) & 0xFu) == 0xFu) {
        mask54 = (rbit(0u) << 2) | (rbit(1u) << 1) | rbit(2u);
      }
    }
    bool under_t4 = chisel::bit(mask54, 0) || (is_fma && chisel::bit(in_sig56, 55));
    uint64_t mask_hi = (mask54 & ~1ull) | (under_t4 ? 1ull : 0ull);
    uint64_t gen0 = (1ull << 54) | (~mask_hi & chisel::low_mask(54));
    uint64_t gen1 = (mask_hi << 1) | 1ull;
    uint64_t round_pos = ((in_sig56 >> 1) & chisel::low_mask(55)) & gen0 & gen1;
    uint64_t any_extra = (in_sig56 & chisel::low_mask(55)) & gen1;
    bool rne = (rm == 0u), rmm = (rm == 4u), r_odd = (rm == 6u);
    bool mag_up = (rm == 2u && sign) || (rm == 3u && !sign);
    uint64_t rsig = 0ull;
    if (((rne || rmm) && round_pos != 0ull) || (mag_up && (round_pos != 0ull || any_extra != 0ull))) {
      rsig = (((in_sig56 >> 2) & chisel::low_mask(54)) | mask_hi) + 1ull;
      rsig &= ~((rne && round_pos != 0ull && any_extra == 0ull) ? gen1 : 0ull);
    } else {
      rsig = (((in_sig56 >> 2) & chisel::low_mask(54)) & ~mask_hi) |
             ((r_odd && (round_pos != 0ull || any_extra != 0ull)) ? (gen0 & gen1) : 0ull);
    }
    int16_t s_in = (in_sexp13 & 0x1000u) ? (int16_t)(in_sexp13 | 0xE000u) : (int16_t)in_sexp13;
    int16_t s_rnd = s_in + (int16_t)((rsig >> 53) & 3u);
    if (is_nan) {
      uint16_t exp12 = (uint16_t)(0xE00u | (s_rnd & 0x0FEu));
      return ((llmcpp::u128)exp12 << 52) | ((llmcpp::u128)1 << 51);
    }
    if (is_inf) {
      uint16_t exp12 = (uint16_t)(0xC00u | (s_rnd & 0x1FFu));
      uint64_t fract52 = ((is_fma && chisel::bit(in_sig56, 55)) ? (rsig >> 1) : rsig) & chisel::low_mask(52);
      return ((llmcpp::u128)sign << 64) | ((llmcpp::u128)exp12 << 52) | (llmcpp::u128)fract52;
    }
    return ((llmcpp::u128)sign << 64) | ((llmcpp::u128)(s_rnd & 0x1FFu) << 52);
  }

  // FDivSqrtUnit.downvert_d2s: RecFN65 -> RecFN32 with detectTininess = 0 (RecFNToRecFN.sv)
  struct DownvertRes { uint64_t rec33; uint8_t flags; };
  LLMCPP_HELPER DownvertRes downvert_d2s(llmcpp::u128 r65, uint8_t rm) {
    unsigned code = (unsigned)((uint64_t)(r65 >> 61) & 7u);
    uint8_t rm_e = norm_rm(rm);
    if (code == 7u) {
      bool inv = !chisel::bit(uint64_t(r65), 51);
      return {d2s_special_rec33(r65, 0u, rm_e), (uint8_t)(inv ? 0x10u : 0u)};
    }
    if (code == 6u || code == 0u) {
      return {d2s_special_rec33(r65, 0u, rm_e), 0u};
    }
    uint64_t dval = llmcpp_fp::rec65_to_f64(r65);
    llmcpp_fp::Res32 res = llmcpp_fp::f64_to_f32(dval, rm_e);
    uint8_t flags = res.flags;
    // detectTininess = 0 (tininess before rounding): inexact with |dval| < 2^-126 sets UF
    if (((dval >> 52) & 0x7FFu) < 0x381u && (flags & 1u)) {
      flags |= 2u;
    }
    uint64_t r33 = llmcpp_fp::f32_to_rec33(res.v);
    if (res.v == 0u || res.v == 0x80000000u || res.v == 0x7F800000u || res.v == 0xFF800000u) {
      r33 = d2s_special_rec33(r65, res.v, rm_e);
    }
    return {r33, flags};
  }

  LLMCPP_HELPER unsigned msb64(uint64_t v) {
    unsigned r = 0;
    if (v >> 32) { v >>= 32; r += 32; }
    if (v >> 16) { v >>= 16; r += 16; }
    if (v >> 8)  { v >>= 8;  r += 8;  }
    if (v >> 4)  { v >>= 4;  r += 4;  }
    if (v >> 2)  { v >>= 2;  r += 2;  }
    if (v >> 1)  { r += 1; }
    return r;
  }

  struct MulAddRaw { uint16_t sexp; uint64_t main_sig; };

  // Exact raw sExp + main_sig for MulAddRecFNPipe_l2_e11_s53 when output is Zero, Inf, or NaN
  LLMCPP_HELPER MulAddRaw muladd_raw_d(llmcpp::u128 a, llmcpp::u128 b, llmcpp::u128 c, uint8_t op) {
    bool sign_a = chisel::bit(uint64_t(a >> 64), 0);
    bool sign_b = chisel::bit(uint64_t(b >> 64), 0);
    bool sign_c = chisel::bit(uint64_t(c >> 64), 0);
    uint16_t exp_a = (uint16_t)((uint64_t)(a >> 52) & 0xFFFu);
    uint16_t exp_b = (uint16_t)((uint64_t)(b >> 52) & 0xFFFu);
    uint16_t exp_c = (uint16_t)((uint64_t)(c >> 52) & 0xFFFu);
    bool zero_a = ((exp_a >> 9) == 0u);
    bool zero_b = ((exp_b >> 9) == 0u);
    bool zero_c = ((exp_c >> 9) == 0u);
    bool sign_prod = sign_a ^ sign_b ^ ((op >> 1) & 1u);
    bool do_sub = sign_prod ^ sign_c ^ (op & 1u);
    int32_t exp_prod = (int32_t)exp_a + (int32_t)exp_b - 0x7C8;
    int32_t nat_dist = exp_prod - (int32_t)exp_c;
    bool is_min_align = zero_a || zero_b || (nat_dist < 0);
    bool c_dom = !zero_c && (is_min_align || ((nat_dist & 0x1FFF) < 0x36));
    uint16_t sexp_sum = c_dom ? exp_c : (uint16_t)((exp_prod - 0x35) & 0x1FFF);
    uint8_t c_align = is_min_align ? 0u : (((nat_dist & 0x1FFF) < 0xA1) ? (uint8_t)(nat_dist & 0xFF) : 0xA1u);
    uint64_t fc = uint64_t(c) & 0xFFFFFFFFFFFFFull;
    uint64_t top54 = ((do_sub ? 1ull : 0ull) << 53) | ((do_sub ? (zero_c ? 1ull : 0ull) : (zero_c ? 0ull : 1ull)) << 52) | (do_sub ? (~fc & 0xFFFFFFFFFFFFFull) : fc);
    int64_t hi_s = (int64_t)(top54 >> 17);
    if (do_sub) hi_s = (int64_t)(uint64_t(hi_s) | ~chisel::low_mask(37));
    llmcpp::u128 lo_u = ((llmcpp::u128)(top54 & chisel::low_mask(17)) << 111) | (do_sub ? (((llmcpp::u128)1 << 111) - 1) : 0);
    int64_t res_hi = 0;
    llmcpp::u128 res_lo = 0;
    if (c_align == 0) {
      res_hi = hi_s; res_lo = lo_u;
    } else if (c_align < 128) {
      res_lo = (lo_u >> c_align) | ((llmcpp::u128)uint64_t(hi_s) << (128 - c_align));
      res_hi = (c_align < 64) ? (hi_s >> c_align) : (do_sub ? -1 : 0);
    } else {
      res_lo = (llmcpp::u128)(__int128)(hi_s >> (c_align - 128));
      res_hi = do_sub ? -1 : 0;
    }
    llmcpp::u128 mul_a = ((llmcpp::u128)(!zero_a ? 1ull : 0ull) << 52) | (uint64_t(a) & 0xFFFFFFFFFFFFFull);
    llmcpp::u128 mul_b = ((llmcpp::u128)(!zero_b ? 1ull : 0ull) << 52) | (uint64_t(b) & 0xFFFFFFFFFFFFFull);
    llmcpp::u128 mul_c = (res_lo >> 3) & (((llmcpp::u128)1 << 106) - 1);
    llmcpp::u128 mul_res = mul_a * mul_b + mul_c;
    uint64_t high_c = ((uint64_t)(res_lo >> 109) | (uint64_t(res_hi) << 19)) & chisel::low_mask(55);
    uint64_t sig_sum_3 = (chisel::bit(uint64_t(mul_res >> 106), 0) ? (high_c + 1ull) : high_c) & chisel::low_mask(55);
    if (c_dom) {
      uint8_t cd_sh = (uint8_t)(c_align & 0x3Fu);
      llmcpp::u128 cdom_abs = do_sub
        ? (~((((llmcpp::u128)sig_sum_3) << 53) | ((mul_res >> 53) & chisel::low_mask(53))) & (((llmcpp::u128)1 << 108) - 1))
        : ((((llmcpp::u128)(high_c >> 53)) << 105) | (((llmcpp::u128)(sig_sum_3 & chisel::low_mask(53))) << 52) | ((mul_res >> 54) & chisel::low_mask(52)));
    uint64_t main_sig = uint64_t((cdom_abs << cd_sh) >> 53) & chisel::low_mask(55);
      llmcpp::u128 sh171 = cdom_abs << cd_sh;
      uint8_t cd_sh4 = (uint8_t)((~(c_align >> 2)) & 0xFu);
      bool c_ext = (((uint64_t)(sh171 >> 50) & 7ull) != 0) ||
                   ((13u + cd_sh4 >= 16u) && (((uint64_t)cdom_abs & 3u) != 0)) ||
                   (do_sub ? ((mul_res & (((llmcpp::u128)1 << 53) - 1)) != (((llmcpp::u128)1 << 53) - 1))
                           : ((mul_res & (((llmcpp::u128)1 << 54) - 1)) != 0));
      for (unsigned k_i = 0; k_i < 12u; ++k_i) {
        if ((k_i + 1u + cd_sh4 >= 16u) && (((uint64_t)(cdom_abs >> (46u - 4u * k_i)) & 0xFu) != 0)) c_ext = true;
      }
      return {(uint16_t)((sexp_sum - (do_sub ? 1u : 0u)) & 0x1FFF), (main_sig << 1) | (c_ext ? 1ull : 0ull)};
    }
    uint8_t k = c_align >> 2;
    bool gen_nonzero = false;
    for (int i = 0; i < 13; ++i) {
      if (k >= (uint8_t)(28 + i) && ((fc >> (4 * i)) & 0xFu) != 0) gen_nonzero = true;
    }
    uint8_t low3 = (uint8_t)(uint64_t(res_lo) & 7u);
    bool bit0 = do_sub ? ((low3 == 7u) && !gen_nonzero) : ((low3 != 0u) || gen_nonzero);
    llmcpp::u128 raw109 = (((llmcpp::u128)(sig_sum_3 & 3ull)) << 107) | ((mul_res & (((llmcpp::u128)1 << 106) - 1)) << 1) | (bit0 ? 1u : 0u);
    llmcpp::u128 abs_sum = chisel::bit(sig_sum_3, 2)
      ? (~raw109 & (((llmcpp::u128)1 << 109) - 1))
      : ((raw109 + (do_sub ? 1u : 0u)) & (((llmcpp::u128)1 << 109) - 1));
    unsigned norm_dist = 0x36u;
    if (abs_sum >= 4) {
      uint64_t top64 = uint64_t(abs_sum >> 45);
      unsigned msb = top64 ? (45u + msb64(top64)) : msb64(uint64_t(abs_sum));
      norm_dist = (108u - msb + 1u) >> 1;
    }
    uint64_t main_sig = uint64_t((abs_sum << (norm_dist << 1)) >> 55) & chisel::low_mask(55);
    llmcpp::u128 nsh = abs_sum << (norm_dist << 1);
    uint8_t nd_sh4 = (uint8_t)((~(norm_dist >> 1)) & 0x1Fu);
    bool nc_ext = (((uint64_t)(nsh >> 52) & 7ull) != 0);
    for (unsigned k_i = 0; k_i < 13u; ++k_i) {
      if ((k_i + 1u + nd_sh4 >= 32u) && (((uint64_t)(abs_sum >> (48u - 4u * k_i)) & 0xFu) != 0)) nc_ext = true;
    }
    return {(uint16_t)((sexp_sum - (norm_dist << 1)) & 0x1FFF), (main_sig << 1) | (nc_ext ? 1ull : 0ull)};
  }

  // Exact raw sExp + main_sig for MulAddRecFNPipe_l2_e8_s24 when output is Zero, Inf, or NaN
  LLMCPP_HELPER MulAddRaw muladd_raw_s(uint64_t a, uint64_t b, uint64_t c, uint8_t op) {
    bool sign_a = chisel::bit(a, 32);
    bool sign_b = chisel::bit(b, 32);
    bool sign_c = chisel::bit(c, 32);
    uint16_t exp_a = (uint16_t)((a >> 23) & 0x1FFu);
    uint16_t exp_b = (uint16_t)((b >> 23) & 0x1FFu);
    uint16_t exp_c = (uint16_t)((c >> 23) & 0x1FFu);
    bool zero_a = ((exp_a >> 6) == 0u);
    bool zero_b = ((exp_b >> 6) == 0u);
    bool zero_c = ((exp_c >> 6) == 0u);
    bool sign_prod = sign_a ^ sign_b ^ ((op >> 1) & 1u);
    bool do_sub = sign_prod ^ sign_c ^ (op & 1u);
    int32_t exp_prod = (int32_t)exp_a + (int32_t)exp_b - 0xE5;
    int32_t nat_dist = exp_prod - (int32_t)exp_c;
    bool is_min_align = zero_a || zero_b || (nat_dist < 0);
    bool c_dom = !zero_c && (is_min_align || ((nat_dist & 0x3FF) < 0x19));
    uint16_t sexp_sum = c_dom ? exp_c : (uint16_t)((exp_prod - 0x18) & 0x3FF);
    uint8_t c_align = is_min_align ? 0u : (((nat_dist & 0x3FF) < 0x4A) ? (uint8_t)(nat_dist & 0x7F) : 0x4Au);
    uint32_t fc = (uint32_t)(c & 0x7FFFFFull);
    llmcpp::u128 top25 = (((llmcpp::u128)(do_sub ? 1u : 0u)) << 24) |
                         (((llmcpp::u128)(do_sub ? (zero_c ? 1u : 0u) : (zero_c ? 0u : 1u))) << 23) |
                         (llmcpp::u128)(do_sub ? (~fc & 0x7FFFFFull) : fc);
    llmcpp::u128 w78 = (top25 << 53) | (do_sub ? (((llmcpp::u128)1 << 53) - 1) : 0);
    if (do_sub) w78 |= (~(((llmcpp::u128)1 << 78) - 1));
    __int128 s_w78 = (__int128)w78;
    llmcpp::u128 aligned = (llmcpp::u128)(s_w78 >> c_align);
    uint64_t mul_a = ((!zero_a ? 1ull : 0ull) << 23) | (a & 0x7FFFFFull);
    uint64_t mul_b = ((!zero_b ? 1ull : 0ull) << 23) | (b & 0x7FFFFFull);
    uint64_t mul_c = uint64_t(aligned >> 3) & chisel::low_mask(48);
    uint64_t mul_res = mul_a * mul_b + mul_c;
    uint32_t high_c = (uint32_t)(uint64_t(aligned >> 51) & 0x3FFFFFFu);
    uint32_t sig_sum_3 = (chisel::bit(mul_res, 48) ? (high_c + 1u) : high_c) & 0x3FFFFFFu;
    if (c_dom) {
      uint8_t cd_sh = (uint8_t)(c_align & 0x1Fu);
      uint64_t cdom_abs = do_sub
        ? (~(((uint64_t)sig_sum_3 << 24) | ((mul_res >> 24) & chisel::low_mask(24))) & chisel::low_mask(50))
        : ((((uint64_t)(high_c >> 24)) << 47) | (((uint64_t)(sig_sum_3 & chisel::low_mask(24))) << 23) | ((mul_res >> 25) & chisel::low_mask(23)));
      llmcpp::u128 shifted = (llmcpp::u128)cdom_abs << cd_sh;
      uint64_t main_sig = uint64_t(shifted >> 24) & chisel::low_mask(26);
      uint8_t cd_sh4 = (uint8_t)((~(c_align >> 2)) & 7u);
      bool c_ext = (((uint64_t)(shifted >> 21) & 7u) != 0) ||
                   ((6u + cd_sh4 >= 8u) && ((cdom_abs & 1u) != 0)) ||
                   (do_sub ? ((mul_res & chisel::low_mask(24)) != chisel::low_mask(24))
                           : ((mul_res & chisel::low_mask(25)) != 0));
      for (unsigned k_i = 0; k_i < 5u; ++k_i) {
        if ((k_i + 1u + cd_sh4 >= 8u) && (((cdom_abs >> (17u - 4u * k_i)) & 0xFu) != 0)) c_ext = true;
      }
      return {(uint16_t)((sexp_sum - (do_sub ? 1u : 0u)) & 0x3FF), (main_sig << 1) | (c_ext ? 1ull : 0ull)};
    }
    uint8_t k = c_align >> 2;
    bool gen_nonzero = false;
    if (k >= 13 && (fc & 3u) != 0) gen_nonzero = true;
    for (int i = 0; i < 5; ++i) {
      if (k >= (uint8_t)(14 + i) && ((fc >> (2 + 4 * i)) & 0xFu) != 0) gen_nonzero = true;
    }
    uint8_t low3 = (uint8_t)(uint64_t(aligned) & 7u);
    bool bit0 = do_sub ? ((low3 == 7u) && !gen_nonzero) : ((low3 != 0u) || gen_nonzero);
    uint64_t raw51 = ((uint64_t)(sig_sum_3 & 3u) << 49) | ((mul_res & chisel::low_mask(48)) << 1) | (bit0 ? 1ull : 0ull);
    uint64_t abs_sum = chisel::bit(sig_sum_3, 2)
      ? (~raw51 & chisel::low_mask(51))
      : ((raw51 + (do_sub ? 1ull : 0ull)) & chisel::low_mask(51));
    unsigned norm_dist = 0x19u;
    if (abs_sum >= 4ull) {
      unsigned msb = msb64(abs_sum);
      norm_dist = (50u - msb + 1u) >> 1;
    }
    llmcpp::u128 shifted = (llmcpp::u128)abs_sum << (norm_dist << 1);
    uint64_t main_sig = uint64_t(shifted >> 26) & chisel::low_mask(26);
    uint8_t nd_sh4 = (uint8_t)((~(norm_dist >> 1)) & 0xFu);
    bool nc_ext = (((uint64_t)(shifted >> 23) & 7u) != 0);
    for (unsigned k_i = 0; k_i < 6u; ++k_i) {
      if ((k_i + 1u + nd_sh4 >= 16u) && (((abs_sum >> (20u - 4u * k_i)) & 0xFu) != 0)) nc_ext = true;
    }
    return {(uint16_t)((sexp_sum - (norm_dist << 1)) & 0x3FF), (main_sig << 1) | (nc_ext ? 1ull : 0ull)};
  }

  // Exact RoundAnyRawFNToRecFN_ie8_is26_oe8_os24 for MulAddRecFNPipe_l2_e8_s24 special outputs
  LLMCPP_HELPER uint64_t round_raw_fma_s(
      bool is_nan, bool is_inf, bool sign,
      uint16_t in_sexp10, uint64_t in_sig27, uint8_t rm) {
    uint32_t mask25 = round_mask25((uint16_t)(~in_sexp10 & 0x1FFu));
    bool under_t4 = chisel::bit(mask25, 0) || chisel::bit(in_sig27, 26);
    uint32_t mask_hi = (mask25 & ~1u) | (under_t4 ? 1u : 0u);
    uint32_t gen0 = (1u << 25) | (~mask_hi & 0x1FFFFFFu);
    uint32_t gen1 = (mask_hi << 1) | 1u;
    uint32_t round_pos = (uint32_t)((in_sig27 >> 1) & 0x3FFFFFFu) & gen0 & gen1;
    uint32_t any_extra = (uint32_t)(in_sig27 & 0x3FFFFFFu) & gen1;
    bool rne = (rm == 0u), rmm = (rm == 4u), r_odd = (rm == 6u);
    bool mag_up = (rm == 2u && sign) || (rm == 3u && !sign);
    uint32_t rsig = 0u;
    if (((rne || rmm) && round_pos != 0u) || (mag_up && (round_pos != 0u || any_extra != 0u))) {
      rsig = (((uint32_t)((in_sig27 >> 2) & 0x1FFFFFFu) | mask_hi) + 1u) &
             ~((rne && round_pos != 0u && any_extra == 0u) ? gen1 : 0u);
    } else {
      rsig = ((uint32_t)((in_sig27 >> 2) & 0x1FFFFFFu) & ~mask_hi) |
             ((r_odd && (round_pos != 0u || any_extra != 0u)) ? (gen0 & gen1) : 0u);
    }
    int16_t s_in = (in_sexp10 & 0x200u) ? (int16_t)(in_sexp10 | 0xFC00u) : (int16_t)in_sexp10;
    int16_t s_rnd = s_in + (int16_t)((rsig >> 24) & 3u);
    if (is_nan) {
      return ((uint64_t)(0x1C0u | (s_rnd & 0x3Fu)) << 23) | (1ull << 22);
    }
    if (is_inf) {
      uint16_t exp9 = (uint16_t)(0x180u | (s_rnd & 0x3Fu));
      uint64_t fract23 = (chisel::bit(in_sig27, 26) ? (rsig >> 1) : rsig) & 0x7FFFFFull;
      return ((uint64_t)sign << 32) | ((uint64_t)exp9 << 23) | fract23;
    }
    return ((uint64_t)sign << 32) | ((uint64_t)(s_rnd & 0x3Fu) << 23);
  }

  LLMCPP_HELPER llmcpp::u128 finish_fma_d(llmcpp_fp::Res64 r, llmcpp::u128 a, llmcpp::u128 b, llmcpp::u128 c, uint8_t op, uint8_t rm_e) {
    llmcpp::u128 r65 = llmcpp_fp::f64_to_rec65(r.v);
    bool is_zero = (r.v == 0ull || r.v == 0x8000000000000000ull);
    bool is_nan = llmcpp_fp::is_nan64(r.v);
    bool is_inf = ((r.v & 0x7FFFFFFFFFFFFFFFull) == 0x7FF0000000000000ull) && !(r.flags & 4u);
    if (is_zero || is_nan || is_inf) {
      MulAddRaw raw = muladd_raw_d(a, b, c, op);
      return round_raw_d_special(true, is_nan, is_inf, chisel::bit(r.v, 63), raw.sexp, raw.main_sig, rm_e);
    }
    return r65 & kMask65;
  }

  LLMCPP_HELPER llmcpp::u128 finish_fma_s(llmcpp_fp::Res32 r, llmcpp::u128 ra, llmcpp::u128 rb, llmcpp::u128 rc, uint8_t op, uint8_t rm_e) {
    uint64_t r33 = llmcpp_fp::f32_to_rec33(r.v);
    bool is_zero = (r.v == 0u || r.v == 0x80000000u);
    bool is_nan = llmcpp_fp::is_nan32(r.v);
    bool is_inf = ((r.v & 0x7FFFFFFFu) == 0x7F800000u) && !(r.flags & 4u);
    if (is_zero || is_nan || is_inf) {
      uint64_t lo_a = uint64_t(ra), lo_b = uint64_t(rb), lo_c = uint64_t(rc);
      uint64_t sa = ((uint64_t)chisel::bit(lo_a, 31) << 32) | ((uint64_t)chisel::bit(lo_a, 52) << 31) | (lo_a & chisel::low_mask(31)) | (is_box_rec65(ra) ? 0ull : kCanonRec33);
      uint64_t sb = ((uint64_t)chisel::bit(lo_b, 31) << 32) | ((uint64_t)chisel::bit(lo_b, 52) << 31) | (lo_b & chisel::low_mask(31)) | (is_box_rec65(rb) ? 0ull : kCanonRec33);
      uint64_t sc = ((uint64_t)chisel::bit(lo_c, 31) << 32) | ((uint64_t)chisel::bit(lo_c, 52) << 31) | (lo_c & chisel::low_mask(31)) | (is_box_rec65(rc) ? 0ull : kCanonRec33);
      MulAddRaw raw = muladd_raw_s(sa, sb, sc, op);
      r33 = round_raw_fma_s(is_nan, is_inf, chisel::bit(r.v, 31), raw.sexp, raw.main_sig, rm_e);
    }
    return box_rec33(r33);
  }

  // FPU.scala: execute FP operation at cycle 0 (all pipelines have uniform latency kFpuLatency=4)
  LLMCPP_HELPER Q::FpuPipeStage eval_fpu_stage0(const FPUExeUnit_In_0& in) {
    Q::FpuPipeStage s{};
    s.uop.br_mask = in.io_req_bits_uop_br_mask;
    s.uop.uopc = in.io_req_bits_uop_uopc;
    s.uop.fu_code_f2i = (uint8_t)((in.io_req_bits_uop_fu_code & kFU_F2I) != 0);
    s.uop.rob_idx = in.io_req_bits_uop_rob_idx;
    s.uop.stq_idx = in.io_req_bits_uop_stq_idx;
    s.uop.pdst = in.io_req_bits_uop_pdst;
    s.uop.is_amo = in.io_req_bits_uop_is_amo;
    s.uop.uses_ldq = in.io_req_bits_uop_uses_ldq;
    s.uop.uses_stq = in.io_req_bits_uop_uses_stq;
    s.uop.dst_rtype = in.io_req_bits_uop_dst_rtype;
    s.uop.fp_val = in.io_req_bits_uop_fp_val;

    bool fpu_req_valid = in.io_req_valid && ((in.io_req_bits_uop_fu_code & (kFU_FPU | kFU_F2I)) != 0);
    if (!fpu_req_valid) return s;

    uint8_t uopc = in.io_req_bits_uop_uopc;
    uint8_t imm_rm = (uint8_t)(in.io_req_bits_uop_imm_packed & 7u);
    uint8_t rm = (imm_rm == 7u) ? in.io_fcsr_rm : imm_rm;
    uint8_t rm_e = norm_rm(rm);
    uint8_t typ = (uint8_t)((in.io_req_bits_uop_imm_packed >> 8) & 3u);

    llmcpp::u128 r1 = in.io_req_bits_rs1_data;
    llmcpp::u128 r2 = in.io_req_bits_rs2_data;
    llmcpp::u128 r3 = in.io_req_bits_rs3_data;

    switch (uopc) {
      // Single-precision FMA / Add / Sub / Mul (sfma: kind=2)
      case boom::uopFADD_S: {
        auto r = llmcpp_fp::f32_add(f32_from_rec65(r1), f32_from_rec65(r2), rm_e);
        s.kind = 2; s.data = finish_fma_s(r, r1, box_rec33(0x080000000ull), r2, 0u, rm_e); s.flags = r.flags; break;
      }
      case boom::uopFSUB_S: {
        auto r = llmcpp_fp::f32_sub(f32_from_rec65(r1), f32_from_rec65(r2), rm_e);
        s.kind = 2; s.data = finish_fma_s(r, r1, box_rec33(0x080000000ull), r2, 1u, rm_e); s.flags = r.flags; break;
      }
      case boom::uopFMUL_S: {
        auto r = llmcpp_fp::f32_mul(f32_from_rec65(r1), f32_from_rec65(r2), rm_e);
        llmcpp::u128 z3 = ((r1 ^ r2) & ((llmcpp::u128)1 << 31)) | box_rec33(0ull);
        s.kind = 2; s.data = finish_fma_s(r, r1, r2, z3, 0u, rm_e); s.flags = r.flags; break;
      }
      case boom::uopFMADD_S: {
        auto r = llmcpp_fp::f32_fma(f32_from_rec65(r1), f32_from_rec65(r2), f32_from_rec65(r3), rm_e);
        s.kind = 2; s.data = finish_fma_s(r, r1, r2, r3, 0u, rm_e); s.flags = r.flags; break;
      }
      case boom::uopFMSUB_S: {
        auto r = llmcpp_fp::f32_fma(f32_from_rec65(r1), f32_from_rec65(r2), f32_from_rec65(r3) ^ 0x80000000u, rm_e);
        s.kind = 2; s.data = finish_fma_s(r, r1, r2, r3, 1u, rm_e); s.flags = r.flags; break;
      }
      case boom::uopFNMADD_S: {
        auto r = llmcpp_fp::f32_fma(f32_from_rec65(r1) ^ 0x80000000u, f32_from_rec65(r2), f32_from_rec65(r3) ^ 0x80000000u, rm_e);
        s.kind = 2; s.data = finish_fma_s(r, r1, r2, r3, 3u, rm_e); s.flags = r.flags; break;
      }
      case boom::uopFNMSUB_S: {
        auto r = llmcpp_fp::f32_fma(f32_from_rec65(r1) ^ 0x80000000u, f32_from_rec65(r2), f32_from_rec65(r3), rm_e);
        s.kind = 2; s.data = finish_fma_s(r, r1, r2, r3, 2u, rm_e); s.flags = r.flags; break;
      }

      // Double-precision FMA / Add / Sub / Mul (dfma: kind=1)
      case boom::uopFADD_D: {
        auto r = llmcpp_fp::f64_add(f64_from_rec65(r1), f64_from_rec65(r2), rm_e);
        s.kind = 1; s.data = finish_fma_d(r, r1, ((llmcpp::u128)0x800ull << 52), r2, 0u, rm_e); s.flags = r.flags; break;
      }
      case boom::uopFSUB_D: {
        auto r = llmcpp_fp::f64_sub(f64_from_rec65(r1), f64_from_rec65(r2), rm_e);
        s.kind = 1; s.data = finish_fma_d(r, r1, ((llmcpp::u128)0x800ull << 52), r2, 1u, rm_e); s.flags = r.flags; break;
      }
      case boom::uopFMUL_D: {
        auto r = llmcpp_fp::f64_mul(f64_from_rec65(r1), f64_from_rec65(r2), rm_e);
        llmcpp::u128 z3 = (r1 ^ r2) & ((llmcpp::u128)1 << 64);
        s.kind = 1; s.data = finish_fma_d(r, r1, r2, z3, 0u, rm_e); s.flags = r.flags; break;
      }
      case boom::uopFMADD_D: {
        auto r = llmcpp_fp::f64_fma(f64_from_rec65(r1), f64_from_rec65(r2), f64_from_rec65(r3), rm_e);
        s.kind = 1; s.data = finish_fma_d(r, r1, r2, r3, 0u, rm_e); s.flags = r.flags; break;
      }
      case boom::uopFMSUB_D: {
        auto r = llmcpp_fp::f64_fma(f64_from_rec65(r1), f64_from_rec65(r2), f64_from_rec65(r3) ^ 0x8000000000000000ull, rm_e);
        s.kind = 1; s.data = finish_fma_d(r, r1, r2, r3, 1u, rm_e); s.flags = r.flags; break;
      }
      case boom::uopFNMADD_D: {
        auto r = llmcpp_fp::f64_fma(f64_from_rec65(r1) ^ 0x8000000000000000ull, f64_from_rec65(r2), f64_from_rec65(r3) ^ 0x8000000000000000ull, rm_e);
        s.kind = 1; s.data = finish_fma_d(r, r1, r2, r3, 3u, rm_e); s.flags = r.flags; break;
      }
      case boom::uopFNMSUB_D: {
        auto r = llmcpp_fp::f64_fma(f64_from_rec65(r1) ^ 0x8000000000000000ull, f64_from_rec65(r2), f64_from_rec65(r3), rm_e);
        s.kind = 1; s.data = finish_fma_d(r, r1, r2, r3, 2u, rm_e); s.flags = r.flags; break;
      }

      // FPIU (toint: kind=3)
      case boom::uopFCLASS_S: {
        s.kind = 3; s.data = classify_rec33(unbox_rec65_to_rec33(r1)); s.flags = 0; break;
      }
      case boom::uopFCLASS_D: {
        s.kind = 3; s.data = classify_rec65(r1); s.flags = 0; break;
      }
      case boom::uopFMV_X_W: {
        uint32_t w = (uint32_t)ieee_rec65(r1);
        s.kind = 3; s.data = uint64_t((int64_t)(int32_t)w); s.flags = 0; break;
      }
      case boom::uopFMV_X_D: {
        s.kind = 3; s.data = ieee_rec65(r1); s.flags = 0; break;
      }
      case boom::uopFCVT_X_S: {
        uint32_t a = f32_from_rec65(r1);
        llmcpp_fp::Res64 r{};
        if (typ == 0) r = llmcpp_fp::f32_to_i32(a, rm_e);
        else if (typ == 1) r = llmcpp_fp::f32_to_ui32(a, rm_e);
        else if (typ == 2) r = llmcpp_fp::f32_to_i64(a, rm_e);
        else r = llmcpp_fp::f32_to_ui64(a, rm_e);
        s.kind = 3; s.data = r.v; s.flags = r.flags; break;
      }
      case boom::uopFCVT_X_D: {
        uint64_t a = f64_from_rec65(r1);
        llmcpp_fp::Res64 r{};
        if (typ == 0) r = llmcpp_fp::f64_to_i32(a, rm_e);
        else if (typ == 1) r = llmcpp_fp::f64_to_ui32(a, rm_e);
        else if (typ == 2) r = llmcpp_fp::f64_to_i64(a, rm_e);
        else r = llmcpp_fp::f64_to_ui64(a, rm_e);
        s.kind = 3; s.data = r.v; s.flags = r.flags; break;
      }
      case boom::uopCMPR_S: {
        uint32_t a = f32_from_rec65(r1);
        uint32_t b = f32_from_rec65(r2);
        llmcpp_fp::ResBool r{};
        if (rm == 0) r = llmcpp_fp::f32_le(a, b);
        else if (rm == 1) r = llmcpp_fp::f32_lt(a, b);
        else if (rm == 2) r = llmcpp_fp::f32_eq(a, b);
        else {
          bool nan_a = llmcpp_fp::is_nan32(a), nan_b = llmcpp_fp::is_nan32(b);
          bool sig = !(rm & 2u);
          bool inv = llmcpp_fp::is_snan32(a) || llmcpp_fp::is_snan32(b) || (sig && (nan_a || nan_b));
          r = {false, (uint8_t)(inv ? 0x10u : 0u)};
        }
        s.kind = 3; s.data = r.v ? 1ull : 0ull; s.flags = r.flags; break;
      }
      case boom::uopCMPR_D: {
        uint64_t a = f64_from_rec65(r1);
        uint64_t b = f64_from_rec65(r2);
        llmcpp_fp::ResBool r{};
        if (rm == 0) r = llmcpp_fp::f64_le(a, b);
        else if (rm == 1) r = llmcpp_fp::f64_lt(a, b);
        else if (rm == 2) r = llmcpp_fp::f64_eq(a, b);
        else {
          bool nan_a = llmcpp_fp::is_nan64(a), nan_b = llmcpp_fp::is_nan64(b);
          bool sig = !(rm & 2u);
          bool inv = llmcpp_fp::is_snan64(a) || llmcpp_fp::is_snan64(b) || (sig && (nan_a || nan_b));
          r = {false, (uint8_t)(inv ? 0x10u : 0u)};
        }
        s.kind = 3; s.data = r.v ? 1ull : 0ull; s.flags = r.flags; break;
      }

      // FPMU (fastpipe: kind=4)
      case boom::uopFSGNJ_S: {
        uint64_t s1_rec = unbox_rec65_to_rec33(r1);
        bool sign1 = chisel::bit(s1_rec, 32);
        bool sign2 = is_box_rec65(r2) ? chisel::bit(uint64_t(r2), 31) : false;
        bool sout = (rm & 2u) ? (sign1 ^ sign2) : ((rm & 1u) ? !sign2 : sign2);
        uint64_t out33 = ((uint64_t)sout << 32) | (s1_rec & 0xFFFFFFFFull);
        s.kind = 4; s.data = box_rec33(out33); s.flags = 0; break;
      }
      case boom::uopFSGNJ_D: {
        bool sign1 = chisel::bit(uint64_t(r1 >> 64), 0);
        bool sign2 = chisel::bit(uint64_t(r2 >> 64), 0);
        bool sout = (rm & 2u) ? (sign1 ^ sign2) : ((rm & 1u) ? !sign2 : sign2);
        s.kind = 4; s.data = ((llmcpp::u128)sout << 64) | (r1 & (((llmcpp::u128)1 << 64) - 1)); s.flags = 0; break;
      }
      case boom::uopFMINMAX_S: {
        uint64_t s1 = unbox_rec65_to_rec33(r1), s2 = unbox_rec65_to_rec33(r2);
        bool nan1 = ((s1 >> 29) & 7u) == 7u, nan2 = ((s2 >> 29) & 7u) == 7u;
        uint32_t a = f32_from_rec65(r1), b = f32_from_rec65(r2);
        auto r = (rm & 1u) ? llmcpp_fp::f32_max(a, b) : llmcpp_fp::f32_min(a, b);
        if (nan1 && nan2) {
          s.data = box_rec33(kCanonRec33);
        } else if (nan2) {
          s.data = box_rec33(s1);
        } else if (nan1) {
          s.data = box_rec33(s2);
        } else {
          bool sgn1 = chisel::bit(s1, 32), sgn2 = chisel::bit(s2, 32);
          bool lt = llmcpp_fp::f32_lt(a, b).v || (sgn1 && !sgn2);
          bool is_lhs = ((rm & 1u) != (lt ? 1u : 0u));
          s.data = box_rec33(is_lhs ? s1 : s2);
        }
        s.kind = 4; s.flags = r.flags; break;
      }
      case boom::uopFMINMAX_D: {
        bool nan1 = ((uint64_t)(r1 >> 61) & 7u) == 7u, nan2 = ((uint64_t)(r2 >> 61) & 7u) == 7u;
        uint64_t a = f64_from_rec65(r1), b = f64_from_rec65(r2);
        auto r = (rm & 1u) ? llmcpp_fp::f64_max(a, b) : llmcpp_fp::f64_min(a, b);
        if (nan1 && nan2) {
          s.data = kCanonRec65;
        } else if (nan2) {
          s.data = r1;
        } else if (nan1) {
          s.data = r2;
        } else {
          bool sgn1 = chisel::bit(uint64_t(r1 >> 64), 0), sgn2 = chisel::bit(uint64_t(r2 >> 64), 0);
          bool lt = llmcpp_fp::f64_lt(a, b).v || (sgn1 && !sgn2);
          bool is_lhs = ((rm & 1u) != (lt ? 1u : 0u));
          s.data = is_lhs ? r1 : r2;
        }
        s.kind = 4; s.flags = r.flags; break;
      }
      case boom::uopFCVT_S_D: {
        auto r = llmcpp_fp::f64_to_f32(f64_from_rec65(r1), rm_e);
        uint64_t r33 = llmcpp_fp::f32_to_rec33(r.v);
        unsigned c1 = (unsigned)((uint64_t)(r1 >> 61) & 7u);
        if (c1 == 7u || c1 == 6u || c1 == 0u ||
            r.v == 0u || r.v == 0x80000000u || r.v == 0x7F800000u || r.v == 0xFF800000u) {
          r33 = d2s_special_rec33(r1, r.v, rm_e);
        }
        s.kind = 4; s.data = box_rec33(r33); s.flags = r.flags; break;
      }
      case boom::uopFCVT_D_S: {
        auto r = llmcpp_fp::f32_to_f64(f32_from_rec65(r1));
        s.kind = 4; s.data = sanitize_nan65(llmcpp_fp::f64_to_rec65(r.v)); s.flags = r.flags; break;
      }
      default: break;
    }
    return s;
  }

  template <int N>
  LLMCPP_HELPER uint8_t wrap_inc(uint8_t ptr) {
    uint8_t next = (uint8_t)(ptr + 1);
    return (next == (uint8_t)N) ? 0 : next;
  }

  template <int N, class MaskT>
  LLMCPP_HELPER void update_bkq(
      bool reset, bool enq_valid, bool deq_ready, bool empty, bool full,
      uint16_t mispredict_mask, uint16_t resolve_mask, bool flush,
      const Q::QueueEntry& enq_entry,
      MaskT q_valids, uint8_t q_enq_ptr, uint8_t q_deq_ptr, bool q_maybe_full,
      const llmcpp::DArr<Q::QueueEntry, N>& q_entries,
      MaskT& d_valids, uint8_t& d_enq_ptr, uint8_t& d_deq_ptr, bool& d_maybe_full,
      llmcpp::DArr<Q::QueueEntry, N>& d_entries) {
    if (reset) {
      d_valids = 0;
      d_enq_ptr = 0;
      d_deq_ptr = 0;
      d_maybe_full = false;
      return;
    }
    bool head_valid = chisel::bit(q_valids, q_deq_ptr);
    bool do_enq = enq_valid && !full && !(empty && deq_ready);
    bool do_deq = !empty && (deq_ready || !head_valid);

    MaskT next_valids = 0;
    for (unsigned i = 0; i < (unsigned)N; ++i) {
      bool v = chisel::bit(q_valids, i);
      const auto& e = q_entries[i];
      if (v) {
        d_entries.at(i).br_mask = clear_br_mask(resolve_mask, e.br_mask);
        if (!is_killed(mispredict_mask, e.br_mask) && !flush) {
          next_valids |= (MaskT)(1u << i);
        }
      }
    }
    if (do_enq) {
      Q::QueueEntry we = enq_entry;
      we.br_mask = clear_br_mask(resolve_mask, enq_entry.br_mask);
      d_entries.set(q_enq_ptr, we);
      next_valids |= (MaskT)(1u << q_enq_ptr);
      d_enq_ptr = wrap_inc<N>(q_enq_ptr);
    }
    if (do_deq) {
      next_valids &= (MaskT)~(1u << q_deq_ptr);
      d_deq_ptr = wrap_inc<N>(q_deq_ptr);
    }
    d_valids = next_valids;
    if (do_enq != do_deq) {
      d_maybe_full = do_enq;
    }
  }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // (none)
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
    // Queue empty/full & busy flags
    t.queue_empty = (q.queue_enq_ptr == q.queue_deq_ptr) && !q.queue_maybe_full;
    t.fp_sdq_empty = (q.fp_sdq_enq_ptr == q.fp_sdq_deq_ptr) && !q.fp_sdq_maybe_full;
    bool fdiv_busy = q.r_buffer_val || (in.io_req_valid && ((in.io_req_bits_uop_fu_code & kFU_FDV) != 0));
    bool fpiu_busy = !(t.queue_empty && t.fp_sdq_empty);
    out.io_fu_types = (uint16_t)(kFU_FPU | (!fdiv_busy ? kFU_FDV : 0u) | (!fpiu_busy ? kFU_F2I : 0u));

    // FPUUnit response
    const auto& fpu_out = q.fpu_pipe[Q::kFpuLatency - 1];
    t.fpu_resp_valid = chisel::bit(q.fpu_valid_mask, Q::kFpuLatency - 1) &&
                       !is_killed(in.io_brupdate_b1_mispredict_mask, fpu_out.uop.br_mask);
    uint16_t fpu_out_br_mask = clear_br_mask(in.io_brupdate_b1_resolve_mask, fpu_out.uop.br_mask);
    bool fpu_has_res = (fpu_out.kind != 0);
    llmcpp::u128 fpmu_stale_data = q.fpmu_last_double ? q.fpmu_last_raw_data : box_rec33(uint64_t(q.fpmu_last_raw_data));
    llmcpp::u128 fpu_out_data = fpu_has_res ? fpu_out.data : fpmu_stale_data;
    uint8_t fpu_out_fflags_valid = fpu_has_res ? 1u : 0u;
    uint8_t fpu_out_flags = fpu_has_res ? fpu_out.flags : q.fpmu_last_flags;

    // FDivSqrtUnit response
    t.divsqrt_out_valid = q.r_divsqrt_val && (q.divsqrt_cnt == 1);
    bool fdiv_resp_valid = q.r_out_val && !is_killed(in.io_brupdate_b1_mispredict_mask, q.r_out_uop.br_mask);
    llmcpp::u128 fdiv_resp_data{};
    uint8_t fdiv_resp_flags = q.r_out_flags_double;
    if (q.r_divsqrt_fin_typeTagIn == 0) {
      DownvertRes dv = downvert_d2s(q.r_out_wdata_double, q.r_divsqrt_fin_rm);
      fdiv_resp_data = box_rec33(dv.rec33);
      fdiv_resp_flags |= dv.flags;
    } else {
      fdiv_resp_data = q.r_out_wdata_double;
    }

    // Write Port #0: io_fresp
    out.io_fresp_valid = (uint8_t)((t.fpu_resp_valid || fdiv_resp_valid) && !(t.fpu_resp_valid && fpu_out.uop.fu_code_f2i));
    if (t.fpu_resp_valid) {
      out.io_fresp_bits_uop_rob_idx = fpu_out.uop.rob_idx;
      out.io_fresp_bits_uop_pdst = fpu_out.uop.pdst;
      out.io_fresp_bits_uop_is_amo = fpu_out.uop.is_amo;
      out.io_fresp_bits_uop_uses_ldq = fpu_out.uop.uses_ldq;
      out.io_fresp_bits_uop_uses_stq = fpu_out.uop.uses_stq;
      out.io_fresp_bits_uop_dst_rtype = fpu_out.uop.dst_rtype;
      out.io_fresp_bits_uop_fp_val = fpu_out.uop.fp_val;
      out.io_fresp_bits_data = fpu_out_data;
      out.io_fresp_bits_fflags_valid = fpu_out_fflags_valid;
      out.io_fresp_bits_fflags_bits_uop_rob_idx = fpu_out.uop.rob_idx;
      out.io_fresp_bits_fflags_bits_flags = fpu_out_flags;
    } else {
      out.io_fresp_bits_uop_rob_idx = q.r_out_uop.rob_idx;
      out.io_fresp_bits_uop_pdst = q.r_out_uop.pdst;
      out.io_fresp_bits_uop_is_amo = q.r_out_uop.is_amo;
      out.io_fresp_bits_uop_uses_ldq = q.r_out_uop.uses_ldq;
      out.io_fresp_bits_uop_uses_stq = q.r_out_uop.uses_stq;
      out.io_fresp_bits_uop_dst_rtype = q.r_out_uop.dst_rtype;
      out.io_fresp_bits_uop_fp_val = q.r_out_uop.fp_val;
      out.io_fresp_bits_data = fdiv_resp_data;
      out.io_fresp_bits_fflags_valid = (uint8_t)fdiv_resp_valid;
      out.io_fresp_bits_fflags_bits_uop_rob_idx = q.r_out_uop.rob_idx;
      out.io_fresp_bits_fflags_bits_flags = fdiv_resp_flags;
    }

    // Write Port #1: FPIU queue & fp_sdq -> resp_arb -> io_ll_iresp
    t.queue_enq_valid = t.fpu_resp_valid && fpu_out.uop.fu_code_f2i && (fpu_out.uop.uopc != boom::uopSTA);
    t.queue_enq_entry.uopc = fpu_out.uop.uopc;
    t.queue_enq_entry.br_mask = fpu_out_br_mask;
    t.queue_enq_entry.rob_idx = fpu_out.uop.rob_idx;
    t.queue_enq_entry.stq_idx = fpu_out.uop.stq_idx;
    t.queue_enq_entry.pdst = fpu_out.uop.pdst;
    t.queue_enq_entry.is_amo = fpu_out.uop.is_amo;
    t.queue_enq_entry.uses_stq = fpu_out.uop.uses_stq;
    t.queue_enq_entry.dst_rtype = fpu_out.uop.dst_rtype;
    t.queue_enq_entry.data = fpu_out_data;

    Q::QueueEntry queue_deq_bits{};
    if (t.queue_empty) {
      t.queue_deq_valid = t.queue_enq_valid;
      queue_deq_bits = t.queue_enq_entry;
      queue_deq_bits.br_mask = clear_br_mask(in.io_brupdate_b1_resolve_mask, fpu_out_br_mask);
    } else {
      const auto& h = q.queue_entries[q.queue_deq_ptr];
      t.queue_deq_valid = chisel::bit(q.queue_valids, q.queue_deq_ptr) &&
                          !is_killed(in.io_brupdate_b1_mispredict_mask, h.br_mask) &&
                          !in.io_req_bits_kill;
      queue_deq_bits = h;
      queue_deq_bits.br_mask = clear_br_mask(in.io_brupdate_b1_resolve_mask, h.br_mask);
    }

    t.fp_sdq_enq_valid = in.io_req_valid && (in.io_req_bits_uop_uopc == boom::uopSTA) &&
                         !is_killed(in.io_brupdate_b1_mispredict_mask, in.io_req_bits_uop_br_mask);
    t.fp_sdq_enq_entry.uopc = in.io_req_bits_uop_uopc;
    t.fp_sdq_enq_entry.br_mask = in.io_req_bits_uop_br_mask;
    t.fp_sdq_enq_entry.rob_idx = in.io_req_bits_uop_rob_idx;
    t.fp_sdq_enq_entry.stq_idx = in.io_req_bits_uop_stq_idx;
    t.fp_sdq_enq_entry.pdst = in.io_req_bits_uop_pdst;
    t.fp_sdq_enq_entry.is_amo = in.io_req_bits_uop_is_amo;
    t.fp_sdq_enq_entry.uses_stq = in.io_req_bits_uop_uses_stq;
    t.fp_sdq_enq_entry.dst_rtype = in.io_req_bits_uop_dst_rtype;
    t.fp_sdq_enq_entry.data = (llmcpp::u128)ieee_rec65(in.io_req_bits_rs2_data);

    Q::QueueEntry fp_sdq_deq_bits{};
    if (t.fp_sdq_empty) {
      t.fp_sdq_deq_valid = t.fp_sdq_enq_valid;
      fp_sdq_deq_bits = t.fp_sdq_enq_entry;
      fp_sdq_deq_bits.br_mask = clear_br_mask(in.io_brupdate_b1_resolve_mask, in.io_req_bits_uop_br_mask);
    } else {
      const auto& h = q.fp_sdq_entries[q.fp_sdq_deq_ptr];
      t.fp_sdq_deq_valid = chisel::bit(q.fp_sdq_valids, q.fp_sdq_deq_ptr) &&
                           !is_killed(in.io_brupdate_b1_mispredict_mask, h.br_mask) &&
                           !in.io_req_bits_kill;
      fp_sdq_deq_bits = h;
      fp_sdq_deq_bits.br_mask = clear_br_mask(in.io_brupdate_b1_resolve_mask, h.br_mask);
    }

    out.io_ll_iresp_valid = (uint8_t)(t.queue_deq_valid || t.fp_sdq_deq_valid);
    const Q::QueueEntry& iresp = t.queue_deq_valid ? queue_deq_bits : fp_sdq_deq_bits;
    out.io_ll_iresp_bits_uop_uopc = iresp.uopc;
    out.io_ll_iresp_bits_uop_br_mask = iresp.br_mask;
    out.io_ll_iresp_bits_uop_rob_idx = iresp.rob_idx;
    out.io_ll_iresp_bits_uop_stq_idx = iresp.stq_idx;
    out.io_ll_iresp_bits_uop_pdst = iresp.pdst;
    out.io_ll_iresp_bits_uop_is_amo = iresp.is_amo;
    out.io_ll_iresp_bits_uop_uses_stq = iresp.uses_stq;
    out.io_ll_iresp_bits_uop_dst_rtype = iresp.dst_rtype;
    out.io_ll_iresp_bits_data = iresp.data;
    out.io_ll_iresp_bits_predicated = 0;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // 1. FPUUnit & FPU 4-stage pipeline
    if (in.reset) {
      d.fpu_valid_mask = 0;
    } else {
      bool fpu_req_valid = in.io_req_valid && ((in.io_req_bits_uop_fu_code & (kFU_FPU | kFU_F2I)) != 0);
      uint8_t next_mask = 0;
      if (fpu_req_valid && !is_killed(in.io_brupdate_b1_mispredict_mask, in.io_req_bits_uop_br_mask) && !in.io_req_bits_kill) {
        next_mask |= 1u;
      }
      for (int i = 1; i < Q::kFpuLatency; ++i) {
        if (chisel::bit(q.fpu_valid_mask, i - 1) &&
            !is_killed(in.io_brupdate_b1_mispredict_mask, q.fpu_pipe[i - 1].uop.br_mask) &&
            !in.io_req_bits_kill) {
          next_mask |= (uint8_t)(1u << i);
        }
      }
      d.fpu_valid_mask = next_mask;
    }

    if (q.fpu_pipe[Q::kFpuLatency - 1].kind == 4) {
      d.fpmu_last_raw_data = q.fpu_pipe[Q::kFpuLatency - 1].data;
      d.fpmu_last_flags = q.fpu_pipe[Q::kFpuLatency - 1].flags;
      d.fpmu_last_double = true;
    }
    for (int i = 1; i < Q::kFpuLatency; ++i) {
      Q::FpuPipeStage st = q.fpu_pipe[i - 1];
      st.uop.br_mask = clear_br_mask(in.io_brupdate_b1_resolve_mask, st.uop.br_mask);
      if (in.reset) st.kind = 0;
      d.fpu_pipe.set(i, st);
    }
    {
      Q::FpuPipeStage st0 = eval_fpu_stage0(in);
      st0.uop.br_mask = clear_br_mask(in.io_brupdate_b1_resolve_mask, st0.uop.br_mask);
      if (in.reset) st0.kind = 0;
      d.fpu_pipe.at(0) = st0;
    }

    // 2. FDivSqrtUnit (fdiv.scala)
    bool fdiv_req_valid = in.io_req_valid && ((in.io_req_bits_uop_fu_code & kFU_FDV) != 0);
    bool fdiv_req_accept = fdiv_req_valid &&
                           !is_killed(in.io_brupdate_b1_mispredict_mask, in.io_req_bits_uop_br_mask) &&
                           !in.io_req_bits_kill;
    bool may_fire_input = q.r_buffer_val && (q.r_buffer_fin_div || q.r_buffer_fin_sqrt) && !q.r_divsqrt_val && !q.r_out_val;
    bool divsqrt_fire = may_fire_input; // divsqrt_ready is always 1 whenever !r_divsqrt_val

    if (in.reset) {
      d.r_buffer_val = false;
      d.r_divsqrt_val = false;
      d.r_out_val = false;
      d.divsqrt_cnt = 0;
    } else {
      d.r_buffer_val = !divsqrt_fire && (fdiv_req_accept || (!is_killed(in.io_brupdate_b1_mispredict_mask, q.r_buffer_uop.br_mask) && !in.io_req_bits_kill && q.r_buffer_val));
      d.r_divsqrt_val = !t.divsqrt_out_valid && (divsqrt_fire || q.r_divsqrt_val);
      bool fdiv_resp_ready = !t.fpu_resp_valid;
      if (t.divsqrt_out_valid) {
        d.r_out_val = !q.r_divsqrt_killed && !is_killed(in.io_brupdate_b1_mispredict_mask, q.r_divsqrt_uop.br_mask) && !in.io_req_bits_kill;
      } else {
        d.r_out_val = !(fdiv_resp_ready || is_killed(in.io_brupdate_b1_mispredict_mask, q.r_out_uop.br_mask) || in.io_req_bits_kill) && q.r_out_val;
      }

      if (divsqrt_fire) {
        llmcpp::u128 a65 = q.r_buffer_fin_in1;
        llmcpp::u128 b65 = q.r_buffer_fin_sqrt ? q.r_buffer_fin_in1 : q.r_buffer_fin_in2;
        unsigned code_a = (unsigned)((uint64_t)(a65 >> 61) & 7u);
        unsigned code_b = (unsigned)((uint64_t)(b65 >> 61) & 7u);
        bool spec_a = (code_a == 7u) || (code_a == 6u) || (code_a == 0u);
        bool spec_b = (code_b == 7u) || (code_b == 6u) || (code_b == 0u);
        bool sign_b = chisel::bit(uint64_t(b65 >> 64), 0);
        bool normal_case = q.r_buffer_fin_sqrt ? (!spec_b && !sign_b) : (!spec_a && !spec_b);
        d.divsqrt_cnt = (uint8_t)(normal_case ? (q.r_buffer_fin_sqrt ? 26u : 18u) : 1u);

        uint8_t rm_e = norm_rm(q.r_buffer_fin_rm);
        llmcpp_fp::Res64 r = q.r_buffer_fin_sqrt
          ? llmcpp_fp::f64_sqrt(f64_from_rec65(b65), rm_e)
          : llmcpp_fp::f64_div(f64_from_rec65(a65), f64_from_rec65(b65), rm_e);

        uint16_t sexp_pc = q.ds_sexp_pc;
        bool e_e_div = q.ds_e_e_div;
        uint64_t sig_e = q.ds_sig_e;
        if (normal_case) {
          if (q.r_buffer_fin_sqrt) {
            uint16_t b_sexp = (uint16_t)((uint64_t)(b65 >> 52) & 0xFFFu);
            sexp_pc = b_sexp;
            e_e_div = false;
            uint64_t sb = (1ull << 52) | (uint64_t(b65) & 0xFFFFFFFFFFFFFull);
            llmcpp::u128 rad = (llmcpp::u128)sb << ((b_sexp & 1u) ? 55u : 54u);
            uint64_t sq = 0ull;
            for (int b = 53; b >= 0; --b) {
              uint64_t cand = sq | (1ull << b);
              if ((llmcpp::u128)cand * cand <= rad) sq = cand;
            }
            bool rem_nz = ((llmcpp::u128)sq * sq != rad);
            sig_e = (sq << 1) | (rem_nz ? 1ull : 0ull);
          } else {
            int32_t ea = (int32_t)((uint64_t)(a65 >> 52) & 0xFFFu);
            int32_t eb = (int32_t)((uint64_t)(b65 >> 52) & 0xFFFu);
            int32_t qexp = ea - eb + 0x7FF;
            if (qexp > 0xDFF) sexp_pc = (uint16_t)((0x6u << 9) | (qexp & 0x1FF));
            else sexp_pc = (uint16_t)(qexp & 0x1FFF);
            uint64_t fa = uint64_t(a65) & 0xFFFFFFFFFFFFFull;
            uint64_t fb = uint64_t(b65) & 0xFFFFFFFFFFFFFull;
            e_e_div = (fa < fb);
            uint64_t sa = (1ull << 52) | fa;
            uint64_t sb = (1ull << 52) | fb;
            llmcpp::u128 num = (llmcpp::u128)sa << (e_e_div ? 54u : 53u);
            uint64_t quot = (uint64_t)(num / sb);
            uint64_t rem = (uint64_t)(num % sb);
            sig_e = (quot << 1) | (rem != 0ull ? 1ull : 0ull);
          }
          d.ds_sexp_pc = sexp_pc;
          d.ds_e_e_div = e_e_div;
          d.ds_sig_e = sig_e;
        }
        llmcpp::u128 r65 = llmcpp_fp::f64_to_rec65(r.v);
        unsigned rcode = (unsigned)((uint64_t)(r65 >> 61) & 7u);
        if (rcode == 7u || rcode == 6u || rcode == 0u) {
          int16_t se_signed = (sexp_pc & 0x1000u) ? (int16_t)(sexp_pc | 0xE000u) : (int16_t)sexp_pc;
          uint16_t raw_sexp = q.r_buffer_fin_sqrt
            ? (uint16_t)(((se_signed >> 1) + 0x400) & 0x1FFFu)
            : (uint16_t)((e_e_div ? sexp_pc : (sexp_pc + 1u)) & 0x1FFFu);
          d.divsqrt_res_data = round_raw_d_special(
              false, rcode == 7u, rcode == 6u, chisel::bit(r.v, 63),
              raw_sexp, sig_e, rm_e);
        } else {
          d.divsqrt_res_data = r65 & kMask65;
        }
        d.divsqrt_res_flags = r.flags;
      } else if (q.r_divsqrt_val && q.divsqrt_cnt > 0) {
        d.divsqrt_cnt = (uint8_t)(q.divsqrt_cnt - 1u);
      }
    }

    if (fdiv_req_accept) {
      d.r_buffer_uop.rob_idx = in.io_req_bits_uop_rob_idx;
      d.r_buffer_uop.pdst = in.io_req_bits_uop_pdst;
      d.r_buffer_uop.is_amo = in.io_req_bits_uop_is_amo;
      d.r_buffer_uop.uses_ldq = in.io_req_bits_uop_uses_ldq;
      d.r_buffer_uop.uses_stq = in.io_req_bits_uop_uses_stq;
      d.r_buffer_uop.dst_rtype = in.io_req_bits_uop_dst_rtype;
      d.r_buffer_uop.fp_val = in.io_req_bits_uop_fp_val;
      d.r_buffer_uop.br_mask = clear_br_mask(in.io_brupdate_b1_resolve_mask, in.io_req_bits_uop_br_mask);

      uint8_t uopc = in.io_req_bits_uop_uopc;
      bool is_s = (uopc == boom::uopFDIV_S) || (uopc == boom::uopFSQRT_S);
      bool is_div = (uopc == boom::uopFDIV_S) || (uopc == boom::uopFDIV_D);
      bool is_sqrt = (uopc == boom::uopFSQRT_S) || (uopc == boom::uopFSQRT_D);
      d.r_buffer_fin_typeTagIn = is_s ? 0u : 1u;
      d.r_buffer_fin_div = is_div;
      d.r_buffer_fin_sqrt = is_sqrt;
      uint8_t imm_rm = (uint8_t)(in.io_req_bits_uop_imm_packed & 7u);
      d.r_buffer_fin_rm = (imm_rm == 7u) ? in.io_fcsr_rm : imm_rm;
      d.r_buffer_fin_in1 = is_s ? upconvert_s2d(in.io_req_bits_rs1_data) : in.io_req_bits_rs1_data;
      d.r_buffer_fin_in2 = is_s ? upconvert_s2d(in.io_req_bits_rs2_data) : in.io_req_bits_rs2_data;
    } else {
      d.r_buffer_uop.br_mask = clear_br_mask(in.io_brupdate_b1_resolve_mask, q.r_buffer_uop.br_mask);
    }

    if (divsqrt_fire) {
      d.r_divsqrt_killed = is_killed(in.io_brupdate_b1_mispredict_mask, q.r_buffer_uop.br_mask) || in.io_req_bits_kill;
      d.r_divsqrt_fin_typeTagIn = q.r_buffer_fin_typeTagIn;
      d.r_divsqrt_fin_rm = q.r_buffer_fin_rm;
      d.r_divsqrt_uop = q.r_buffer_uop;
      d.r_divsqrt_uop.br_mask = clear_br_mask(in.io_brupdate_b1_resolve_mask, q.r_buffer_uop.br_mask);
    } else {
      d.r_divsqrt_killed = q.r_divsqrt_killed || is_killed(in.io_brupdate_b1_mispredict_mask, q.r_divsqrt_uop.br_mask) || in.io_req_bits_kill;
      d.r_divsqrt_uop.br_mask = clear_br_mask(in.io_brupdate_b1_resolve_mask, q.r_divsqrt_uop.br_mask);
    }

    if (t.divsqrt_out_valid) {
      d.r_out_uop = q.r_divsqrt_uop;
      d.r_out_uop.br_mask = clear_br_mask(in.io_brupdate_b1_resolve_mask, q.r_divsqrt_uop.br_mask);
      d.r_out_flags_double = q.divsqrt_res_flags;
      d.r_out_wdata_double = q.divsqrt_res_data;
    } else {
      d.r_out_uop.br_mask = clear_br_mask(in.io_brupdate_b1_resolve_mask, q.r_out_uop.br_mask);
    }

    // 3. BranchKillableQueue (queue & fp_sdq)
    bool queue_full = (q.queue_enq_ptr == q.queue_deq_ptr) && q.queue_maybe_full;
    bool queue_deq_ready = in.io_ll_iresp_ready;
    update_bkq<Q::kFpiuQueueEntries>(
        in.reset, t.queue_enq_valid, queue_deq_ready, t.queue_empty, queue_full,
        in.io_brupdate_b1_mispredict_mask, in.io_brupdate_b1_resolve_mask, in.io_req_bits_kill,
        t.queue_enq_entry,
        q.queue_valids, q.queue_enq_ptr, q.queue_deq_ptr, q.queue_maybe_full, q.queue_entries,
        d.queue_valids, d.queue_enq_ptr, d.queue_deq_ptr, d.queue_maybe_full, d.queue_entries);

    bool fp_sdq_full = (q.fp_sdq_enq_ptr == q.fp_sdq_deq_ptr) && q.fp_sdq_maybe_full;
    bool fp_sdq_deq_ready = !t.queue_deq_valid && in.io_ll_iresp_ready;
    update_bkq<Q::kFpSdqEntries>(
        in.reset, t.fp_sdq_enq_valid, fp_sdq_deq_ready, t.fp_sdq_empty, fp_sdq_full,
        in.io_brupdate_b1_mispredict_mask, in.io_brupdate_b1_resolve_mask, in.io_req_bits_kill,
        t.fp_sdq_enq_entry,
        q.fp_sdq_valids, q.fp_sdq_enq_ptr, q.fp_sdq_deq_ptr, q.fp_sdq_maybe_full, q.fp_sdq_entries,
        d.fp_sdq_valids, d.fp_sdq_enq_ptr, d.fp_sdq_deq_ptr, d.fp_sdq_maybe_full, d.fp_sdq_entries);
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
