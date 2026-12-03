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
      static constexpr int kFpuLatency = boom_cfg::kDfmaLatency;
      static constexpr int kQueueEntries = boom_cfg::kDfmaLatency + 10;
      static constexpr int kSdqEntries = 3;

      struct UopInfo {
        uint16_t br_mask{};    // maxBrCount bits
        uint8_t  uopc{};       // 7 bits
        uint8_t  rob_idx{};    // 6 bits
        uint8_t  stq_idx{};    // 4 bits
        uint8_t  pdst{};       // 7 bits
        uint8_t  dst_rtype{};  // 2 bits
        uint8_t  fu_f2i{};     // 1 bit (fu_code[9])
        uint8_t  is_amo{};     // 1 bit
        uint8_t  uses_ldq{};   // 1 bit
        uint8_t  uses_stq{};   // 1 bit
        uint8_t  fp_val{};     // 1 bit
      };
      struct FpRes65 { llmcpp::u128 data{}; uint8_t exc{}; };
      struct FpRes64 { uint64_t data{}; uint8_t exc{}; };

      // FPUUnit (PipelinedFunctionalUnit, numStages = dfmaLatency)
      boom_cfg::uint_for_t<kFpuLatency> fpu_valids{};
      llmcpp::DArr<UopInfo, kFpuLatency> fpu_uops{};

      // FPU internal 4-stage pipelines: dfma, sfma, fpiu, fpmu
      boom_cfg::uint_for_t<kFpuLatency> dfma_valids{};
      llmcpp::DArr<FpRes65, kFpuLatency> dfma_pipe{};
      boom_cfg::uint_for_t<kFpuLatency> sfma_valids{};
      llmcpp::DArr<FpRes64, kFpuLatency> sfma_pipe{};
      boom_cfg::uint_for_t<kFpuLatency> fpiu_valids{};
      llmcpp::DArr<FpRes64, kFpuLatency> fpiu_pipe{};
      boom_cfg::uint_for_t<kFpuLatency> fpmu_valids{};
      boom_cfg::uint_for_t<kFpuLatency> fpmu_double{};
      llmcpp::DArr<FpRes65, kFpuLatency> fpmu_pipe{};

      // FDivSqrtUnit + DivSqrtRecF64 timing FSM
      uint8_t fdiv_buf_val{};
      UopInfo fdiv_buf_uop{};
      uint8_t fdiv_buf_is_d{};
      uint8_t fdiv_buf_div{};
      uint8_t fdiv_buf_sqrt{};
      uint8_t fdiv_buf_rm{};
      llmcpp::u128 fdiv_buf_in1{};
      llmcpp::u128 fdiv_buf_in2{};

      uint8_t fdiv_run_val{};
      uint8_t fdiv_run_killed{};
      uint8_t fdiv_run_is_d{};
      uint8_t fdiv_run_rm{};
      UopInfo fdiv_run_uop{};
      uint8_t fdiv_cnt{};          // remaining cycles in DivSqrtRecF64 (1 => outValid)
      llmcpp::u128 fdiv_res_data{};
      uint8_t fdiv_res_flags{};
      int16_t fdiv_last_sexp{};    // DivSqrtRecF64ToRaw sExp_PC (retained across special cases)
      uint8_t fdiv_last_e_div{};   // DivSqrtRecF64ToRaw E_E_div (retained across special cases)
      uint64_t fdiv_last_sig56{};  // DivSqrtRecF64ToRaw rawOut_sig (retained across special cases)

      uint8_t fdiv_out_val{};
      UopInfo fdiv_out_uop{};
      llmcpp::u128 fdiv_out_wdata{};
      uint8_t fdiv_out_flags{};
      uint64_t fdiv_down_data{};   // cached 33-bit downvert_d2s(fdiv_out_wdata, fdiv_run_rm)
      uint8_t fdiv_down_flags{};

      // queue: BranchKillableQueue (entries = dfmaLatency + 10, flow = true)
      boom_cfg::uint_for_t<kQueueEntries> q_valids{};
      uint8_t q_enq_ptr{};
      uint8_t q_deq_ptr{};
      uint8_t q_maybe_full{};
      llmcpp::DArr<UopInfo, kQueueEntries> q_uops{};
      llmcpp::DArr<llmcpp::u128, kQueueEntries> q_data{};

      // fp_sdq: BranchKillableQueue (entries = 3, flow = true)
      boom_cfg::uint_for_t<kSdqEntries> sdq_valids{};
      uint8_t sdq_enq_ptr{};
      uint8_t sdq_deq_ptr{};
      uint8_t sdq_maybe_full{};
      llmcpp::DArr<UopInfo, kSdqEntries> sdq_uops{};
      llmcpp::DArr<llmcpp::u128, kSdqEntries> sdq_data{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint8_t fpu_resp_valid{};
      Q::UopInfo fpu_resp_uop{};
      llmcpp::u128 fpu_resp_data{};
      uint8_t q_empty{};
      uint8_t q_enq_valid{};
      uint8_t q_deq_valid{};
      uint8_t sdq_empty{};
      uint8_t sdq_enq_valid{};
      uint64_t sdq_enq_data{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models BOOM v3 FPUExeUnit (hasFpu=true, hasFdiv=true, hasFpiu=true):
    //   execution-unit.scala (FPUExeUnit), functional-unit.scala (FPUUnit),
    //   fpu.scala (UOPCodeFPUDecoder, FMADecoder, FPU), rocket-chip FPU.scala (FPToInt, FPToFP, FPUFMAPipe),
    //   fdiv.scala (UOPCodeFDivDecoder, FDivSqrtUnit, HardFloat DivSqrtRecF64 timing),
    //   util.scala (BranchKillableQueue for queue[dfmaLatency+10] and fp_sdq[3]), Arbiter2.
    // ph_0: computes io_fu_types, FPUUnit/FDivSqrtUnit responses -> io_fresp, and queue/fp_sdq -> io_ll_iresp.
    // ph_next: advances FPUUnit/FPU 4-stage pipelines, FDivSqrtUnit FSM, and BranchKillableQueues using io_ll_iresp_ready.

    static constexpr uint16_t kBrMaskMask = (uint16_t)chisel::low_mask(boom_cfg::kMaxBrCount);
    static constexpr uint16_t kFuFpu = 1u << 6;
    static constexpr uint16_t kFuFdv = 1u << 7;
    static constexpr uint16_t kFuF2i = 1u << 9;
    static constexpr uint64_t kRec33_qNaN = 0x0E0400000ULL;
    static constexpr llmcpp::u128 kRec65_qNaN = (llmcpp::u128(0xE008000000000000ULL));
    static constexpr llmcpp::u128 kRec65_Mask = (llmcpp::u128(1) << 65) - 1;

    struct FpuCtrl {
      bool ren2{};
      bool ren3{};
      bool swap23{};
      bool tag_in_d{};
      bool tag_out_d{};
      bool toint{};
      bool fastpipe{};
      bool fma{};
      bool wflags{};
      uint8_t fma_cmd{};
    };

    // util.scala:62 IsKilledByBranch / GetNewBrMask
    LLMCPP_HELPER bool is_killed(uint16_t mispredict_mask, uint16_t br_mask) {
      return (mispredict_mask & br_mask) != 0;
    }
    LLMCPP_HELPER uint16_t new_br_mask(uint16_t resolve_mask, uint16_t br_mask) {
      return (uint16_t)(br_mask & ~resolve_mask & kBrMaskMask);
    }

    template <class InT>
    LLMCPP_HELPER Q::UopInfo load_req_uop(const InT& in) {
      Q::UopInfo u;
      u.br_mask   = in.io_req_bits_uop_br_mask;
      u.uopc      = in.io_req_bits_uop_uopc;
      u.rob_idx   = in.io_req_bits_uop_rob_idx;
      u.stq_idx   = in.io_req_bits_uop_stq_idx;
      u.pdst      = in.io_req_bits_uop_pdst;
      u.dst_rtype = in.io_req_bits_uop_dst_rtype;
      u.fu_f2i    = chisel::bit(in.io_req_bits_uop_fu_code, 9) ? 1 : 0;
      u.is_amo    = in.io_req_bits_uop_is_amo;
      u.uses_ldq  = in.io_req_bits_uop_uses_ldq;
      u.uses_stq  = in.io_req_bits_uop_uses_stq;
      u.fp_val    = in.io_req_bits_uop_fp_val;
      return u;
    }

    // rocket-chip FPU.scala:286..419 HasFPUParameters NaN-boxing / recoding helpers
    LLMCPP_HELPER bool is_nan_d(llmcpp::u128 x) {
      return (((uint64_t)(x >> 61)) & 7u) == 7u;
    }
    LLMCPP_HELPER bool is_snan_d(llmcpp::u128 x) {
      return is_nan_d(x) && !chisel::bit((uint64_t)x, 51);
    }
    LLMCPP_HELPER bool is_box_d(llmcpp::u128 x) {
      return (((uint64_t)(x >> 60)) & 0x1Fu) == 0x1Fu;
    }
    LLMCPP_HELPER uint64_t unswizzle_s(llmcpp::u128 x) {
      uint64_t lo = (uint64_t)x;
      return (((lo >> 31) & 1ULL) << 32) | (((lo >> 52) & 1ULL) << 31) | (lo & 0x7FFFFFFFULL);
    }
    LLMCPP_HELPER llmcpp::u128 box_s(uint64_t y) {
      return (llmcpp::u128(0xFFFULL) << 53) |
             (llmcpp::u128((y >> 31) & 1ULL) << 52) |
             (llmcpp::u128(0xFFFFFULL) << 32) |
             (llmcpp::u128((y >> 32) & 1ULL) << 31) |
             llmcpp::u128(y & 0x7FFFFFFFULL);
    }
    LLMCPP_HELPER llmcpp::u128 sanitize_nan_d(llmcpp::u128 x) {
      if (!is_nan_d(x)) return x & kRec65_Mask;
      return x & ~((llmcpp::u128(1) << 60) | (llmcpp::u128(1) << 52)) & kRec65_Mask;
    }
    LLMCPP_HELPER uint64_t unbox_s_exact(llmcpp::u128 x) {
      return unswizzle_s(x) | (is_box_d(x) ? 0ULL : kRec33_qNaN);
    }
    LLMCPP_HELPER llmcpp::u128 unsafe_s_to_d(uint64_t s) {
      uint64_t sign = (s >> 32) & 1ULL;
      uint64_t exp_in = (s >> 23) & 0x1FFULL;
      uint64_t fract_in = s & 0x7FFFFFULL;
      uint64_t exp_code = (exp_in >> 6) & 7ULL;
      uint64_t common = (exp_in + 0x700ULL) & 0xFFFULL;
      uint64_t exp_out = (exp_code == 0 || exp_code >= 6) ? ((exp_code << 9) | (common & 0x1FFULL)) : common;
      return (llmcpp::u128(sign) << 64) | (llmcpp::u128(exp_out) << 52) | llmcpp::u128(fract_in << 29);
    }
    LLMCPP_HELPER uint64_t unsafe_d_to_s(llmcpp::u128 d) {
      uint64_t sign = (uint64_t)(d >> 64) & 1ULL;
      uint64_t exp_in = (uint64_t)(d >> 52) & 0xFFFULL;
      uint64_t fract_in = (uint64_t)d & 0xFFFFFFFFFFFFFULL;
      uint64_t exp_code = (exp_in >> 9) & 7ULL;
      uint64_t common = (exp_in - 0x100ULL) & 0x1FFULL;
      uint64_t exp_out = (exp_code == 0 || exp_code >= 6) ? ((exp_code << 6) | (common & 0x3FULL)) : common;
      return (sign << 32) | (exp_out << 23) | ((fract_in >> 29) & 0x7FFFFFULL);
    }
    LLMCPP_HELPER llmcpp::u128 unbox_none(llmcpp::u128 x, bool tag_d) {
      if (tag_d) return x;
      return is_box_d(x) ? unsafe_s_to_d(unswizzle_s(x)) : kRec65_qNaN;
    }

    // Exact HardFloat fNFromRecFN for arbitrary 65-bit/33-bit inputs (including idle bus patterns)
    LLMCPP_HELPER uint32_t hardfloat_rec33_to_f32(uint64_t rec) {
      uint32_t sign = (uint32_t)((rec >> 32) & 1u);
      uint32_t exp = (uint32_t)((rec >> 23) & 0x1FFu);
      uint32_t fract = (uint32_t)(rec & 0x7FFFFFu);
      uint32_t top3 = exp >> 6;
      bool is_nan = (top3 == 7u);
      bool is_inf = (top3 == 6u);
      bool is_sub = (exp < 0x82u);
      uint32_t exp_out = (is_sub ? 0u : ((exp - 0x81u) & 0xFFu)) | ((is_nan || is_inf) ? 0xFFu : 0u);
      uint32_t fract_out = fract;
      if (is_sub) {
        uint32_t shift = (1u - (exp & 0x1Fu)) & 0x1Fu;
        uint32_t sig = ((top3 != 0u) ? (1u << 22) : 0u) | (fract >> 1);
        fract_out = sig >> shift;
      } else if (is_inf) {
        fract_out = 0u;
      }
      return (sign << 31) | (exp_out << 23) | (fract_out & 0x7FFFFFu);
    }
    LLMCPP_HELPER uint64_t hardfloat_rec65_to_f64(llmcpp::u128 rec) {
      uint64_t sign = (uint64_t)(rec >> 64) & 1ULL;
      uint32_t exp = (uint32_t)((uint64_t)(rec >> 52) & 0xFFFu);
      uint64_t fract = (uint64_t)rec & 0xFFFFFFFFFFFFFULL;
      uint32_t top3 = exp >> 9;
      bool is_nan = (top3 == 7u);
      bool is_inf = (top3 == 6u);
      bool is_sub = (exp < 0x402u);
      uint64_t exp_out = (is_sub ? 0ULL : (uint64_t)((exp - 0x401u) & 0x7FFu)) | ((is_nan || is_inf) ? 0x7FFULL : 0ULL);
      uint64_t fract_out = fract;
      if (is_sub) {
        uint32_t shift = (1u - (exp & 0x3Fu)) & 0x3Fu;
        uint64_t sig = ((top3 != 0u) ? (1ULL << 51) : 0ULL) | (fract >> 1);
        fract_out = sig >> shift;
      } else if (is_inf) {
        fract_out = 0ULL;
      }
      return (sign << 63) | (exp_out << 52) | (fract_out & 0xFFFFFFFFFFFFFULL);
    }
    // HasFPUParameters.ieee(x, D): unrecodes D and replaces low 32b with unrecoded S when D.isNaN(x)
    LLMCPP_HELPER uint64_t ieee_from_rec65(llmcpp::u128 x) {
      uint64_t d_ieee = hardfloat_rec65_to_f64(x);
      if (!is_nan_d(x)) return d_ieee;
      uint32_t s_ieee = hardfloat_rec33_to_f32(unswizzle_s(x));
      return (d_ieee & 0xFFFFFFFF00000000ULL) | (uint64_t)s_ieee;
    }

    // fpu.scala:29 UOPCodeFPUDecoder + FMADecoder
    LLMCPP_HELPER FpuCtrl decode_fpu(uint8_t uopc) {
      FpuCtrl c;
      switch (uopc) {
        case boom::uopFCLASS_S:   c.toint = true; break;
        case boom::uopFMV_X_W:    c.tag_in_d = true; c.toint = true; break;
        case boom::uopFCVT_X_S:   c.toint = true; c.wflags = true; break;
        case boom::uopCMPR_S:     c.ren2 = true; c.toint = true; c.wflags = true; break;
        case boom::uopFSGNJ_S:    c.ren2 = true; c.fastpipe = true; break;
        case boom::uopFMINMAX_S:  c.ren2 = true; c.fastpipe = true; c.wflags = true; break;
        case boom::uopFADD_S:     c.ren2 = true; c.swap23 = true; c.fma = true; c.wflags = true; c.fma_cmd = 0; break;
        case boom::uopFSUB_S:     c.ren2 = true; c.swap23 = true; c.fma = true; c.wflags = true; c.fma_cmd = 1; break;
        case boom::uopFMUL_S:     c.ren2 = true; c.fma = true; c.wflags = true; c.fma_cmd = 0; break;
        case boom::uopFMADD_S:    c.ren2 = true; c.ren3 = true; c.fma = true; c.wflags = true; c.fma_cmd = 0; break;
        case boom::uopFMSUB_S:    c.ren2 = true; c.ren3 = true; c.fma = true; c.wflags = true; c.fma_cmd = 1; break;
        case boom::uopFNMADD_S:   c.ren2 = true; c.ren3 = true; c.fma = true; c.wflags = true; c.fma_cmd = 3; break;
        case boom::uopFNMSUB_S:   c.ren2 = true; c.ren3 = true; c.fma = true; c.wflags = true; c.fma_cmd = 2; break;
        case boom::uopFCLASS_D:   c.tag_in_d = true; c.tag_out_d = true; c.toint = true; break;
        case boom::uopFMV_X_D:    c.tag_in_d = true; c.tag_out_d = true; c.toint = true; break;
        case boom::uopFCVT_S_D:   c.tag_in_d = true; c.fastpipe = true; c.wflags = true; break;
        case boom::uopFCVT_D_S:   c.tag_out_d = true; c.fastpipe = true; c.wflags = true; break;
        case boom::uopFCVT_X_D:   c.tag_in_d = true; c.tag_out_d = true; c.toint = true; c.wflags = true; break;
        case boom::uopCMPR_D:     c.ren2 = true; c.tag_in_d = true; c.tag_out_d = true; c.toint = true; c.wflags = true; break;
        case boom::uopFSGNJ_D:    c.ren2 = true; c.tag_in_d = true; c.tag_out_d = true; c.fastpipe = true; break;
        case boom::uopFMINMAX_D:  c.ren2 = true; c.tag_in_d = true; c.tag_out_d = true; c.fastpipe = true; c.wflags = true; break;
        case boom::uopFADD_D:     c.ren2 = true; c.swap23 = true; c.tag_in_d = true; c.tag_out_d = true; c.fma = true; c.wflags = true; c.fma_cmd = 0; break;
        case boom::uopFSUB_D:     c.ren2 = true; c.swap23 = true; c.tag_in_d = true; c.tag_out_d = true; c.fma = true; c.wflags = true; c.fma_cmd = 1; break;
        case boom::uopFMUL_D:     c.ren2 = true; c.tag_in_d = true; c.tag_out_d = true; c.fma = true; c.wflags = true; c.fma_cmd = 0; break;
        case boom::uopFMADD_D:    c.ren2 = true; c.ren3 = true; c.tag_in_d = true; c.tag_out_d = true; c.fma = true; c.wflags = true; c.fma_cmd = 0; break;
        case boom::uopFMSUB_D:    c.ren2 = true; c.ren3 = true; c.tag_in_d = true; c.tag_out_d = true; c.fma = true; c.wflags = true; c.fma_cmd = 1; break;
        case boom::uopFNMADD_D:   c.ren2 = true; c.ren3 = true; c.tag_in_d = true; c.tag_out_d = true; c.fma = true; c.wflags = true; c.fma_cmd = 3; break;
        case boom::uopFNMSUB_D:   c.ren2 = true; c.ren3 = true; c.tag_in_d = true; c.tag_out_d = true; c.fma = true; c.wflags = true; c.fma_cmd = 2; break;
        default: break;
      }
      return c;
    }

    // FType.classify on recoded S (33b) or D (65b)
    LLMCPP_HELPER uint32_t classify_rec33(uint64_t x) {
      bool sign = ((x >> 32) & 1u) != 0;
      uint32_t exp = (uint32_t)((x >> 23) & 0x1FFu);
      uint32_t code = exp >> 6;
      uint32_t code_hi = code >> 1;
      bool is_special = (code_hi == 3u);
      bool is_high_sub = (exp & 0x7Fu) < 2u;
      bool is_sub = (code == 1u) || (code_hi == 1u && is_high_sub);
      bool is_norm = (code_hi == 1u && !is_high_sub) || (code_hi == 2u);
      bool is_zero = (code == 0u);
      bool is_inf = is_special && ((code & 1u) == 0u);
      bool is_nan = (code == 7u);
      bool is_snan = is_nan && !chisel::bit(x, 22);
      bool is_qnan = is_nan && chisel::bit(x, 22);
      return ((uint32_t)is_qnan << 9) | ((uint32_t)is_snan << 8) |
             ((uint32_t)(is_inf && !sign) << 7) | ((uint32_t)(is_norm && !sign) << 6) |
             ((uint32_t)(is_sub && !sign) << 5) | ((uint32_t)(is_zero && !sign) << 4) |
             ((uint32_t)(is_zero && sign) << 3) | ((uint32_t)(is_sub && sign) << 2) |
             ((uint32_t)(is_norm && sign) << 1) | (uint32_t)(is_inf && sign);
    }
    LLMCPP_HELPER uint32_t classify_rec65(llmcpp::u128 x) {
      bool sign = ((uint64_t)(x >> 64) & 1u) != 0;
      uint32_t exp = (uint32_t)((uint64_t)(x >> 52) & 0xFFFu);
      uint32_t code = exp >> 9;
      uint32_t code_hi = code >> 1;
      bool is_special = (code_hi == 3u);
      bool is_high_sub = (exp & 0x3FFu) < 2u;
      bool is_sub = (code == 1u) || (code_hi == 1u && is_high_sub);
      bool is_norm = (code_hi == 1u && !is_high_sub) || (code_hi == 2u);
      bool is_zero = (code == 0u);
      bool is_inf = is_special && ((code & 1u) == 0u);
      bool is_nan = (code == 7u);
      bool is_snan = is_nan && !chisel::bit((uint64_t)x, 51);
      bool is_qnan = is_nan && chisel::bit((uint64_t)x, 51);
      return ((uint32_t)is_qnan << 9) | ((uint32_t)is_snan << 8) |
             ((uint32_t)(is_inf && !sign) << 7) | ((uint32_t)(is_norm && !sign) << 6) |
             ((uint32_t)(is_sub && !sign) << 5) | ((uint32_t)(is_zero && !sign) << 4) |
             ((uint32_t)(is_zero && sign) << 3) | ((uint32_t)(is_sub && sign) << 2) |
             ((uint32_t)(is_norm && sign) << 1) | (uint32_t)(is_inf && sign);
    }

    // HardFloat CompareRecFN(11, 53)
    struct CmpRes { bool lt{}; bool eq{}; uint8_t exc{}; };
    LLMCPP_HELPER CmpRes compare_rec65(llmcpp::u128 a, llmcpp::u128 b, bool signaling) {
      uint32_t ea = (uint32_t)((uint64_t)(a >> 52) & 0xFFFu);
      uint32_t eb = (uint32_t)((uint64_t)(b >> 52) & 0xFFFu);
      uint32_t ca = ea >> 9, cb = eb >> 9;
      bool za = (ca == 0u), zb = (cb == 0u);
      bool ia = (ca == 6u), ib = (cb == 6u);
      bool na = (ca == 7u), nb = (cb == 7u);
      bool sa = ((uint64_t)(a >> 64) & 1u) != 0;
      bool sb = ((uint64_t)(b >> 64) & 1u) != 0;
      bool snan_a = na && !chisel::bit((uint64_t)a, 51);
      bool snan_b = nb && !chisel::bit((uint64_t)b, 51);
      bool ordered = !na && !nb;
      bool both_inf = ia && ib;
      bool both_zero = za && zb;
      uint64_t ma = (uint64_t)a, mb = (uint64_t)b;
      bool eq_mag = (ea == eb) && ((ma & 0xFFFFFFFFFFFFFULL) == (mb & 0xFFFFFFFFFFFFFULL));
      bool lt_mag = (ea < eb) || (ea == eb && ((ma & 0xFFFFFFFFFFFFFULL) < (mb & 0xFFFFFFFFFFFFFULL)));
      bool eq = ordered && (both_zero || ((sa == sb) && (both_inf || eq_mag)));
      bool lt = ordered && !both_zero && !eq &&
                ((sa && !sb) || (!sa && !sb && !ia && (ib || lt_mag)) || (sa && sb && !ib && (ia || !lt_mag)));
      bool inv = snan_a || snan_b || (signaling && !ordered);
      return {lt, eq, (uint8_t)(inv ? 0x10u : 0u)};
    }

    // rocket-chip FPU.scala:421 FPToInt (single-cycle computation)
    LLMCPP_HELPER Q::FpRes64 eval_fpiu(const FpuCtrl& ctrl, uint8_t rm, uint8_t typ, uint8_t fmt0,
                                       llmcpp::u128 in1, llmcpp::u128 in2) {
      uint64_t ieee1 = ieee_from_rec65(in1);
      uint64_t toint_ieee = ctrl.tag_out_d ? ieee1 : ((ieee1 & 0xFFFFFFFFULL) | ((ieee1 & 0xFFFFFFFFULL) << 32));
      uint64_t toint = toint_ieee;
      bool int_type = (fmt0 != 0);
      uint8_t exc = 0;

      if (ctrl.wflags) {
        if (ctrl.ren2) {
          CmpRes cmp = compare_rec65(in1, in2, (rm & 2u) == 0);
          uint32_t cmp_bits = ((uint32_t)cmp.lt << 1) | (uint32_t)cmp.eq;
          toint = (uint64_t)((((~rm) & cmp_bits) != 0) ? 1u : 0u);
          exc = cmp.exc;
          int_type = false;
        } else {
          uint64_t f64 = hardfloat_rec65_to_f64(in1);
          bool is_64 = ((typ >> 1) & 1u) != 0;
          bool is_u = (typ & 1u) != 0;
          llmcpp_fp::Res64 r = is_64
              ? (is_u ? llmcpp_fp::f64_to_ui64(f64, rm) : llmcpp_fp::f64_to_i64(f64, rm))
              : (is_u ? llmcpp_fp::f64_to_ui32(f64, rm) : llmcpp_fp::f64_to_i32(f64, rm));
          toint = r.v;
          exc = r.flags;
          int_type = is_64;
        }
      } else if (rm & 1u) {
        uint32_t cls = ctrl.tag_out_d ? classify_rec65(in1) : classify_rec33(unsafe_d_to_s(in1));
        toint = (uint64_t)cls;
        int_type = false;
      }

      uint64_t out_toint = int_type ? toint : (uint64_t)(int64_t)(int32_t)(uint32_t)toint;
      return {out_toint, exc};
    }

    // rocket-chip FPU.scala:528 FPToFP (single-cycle computation; stage 3 boxes S via fpmu_double)
    LLMCPP_HELPER Q::FpRes65 eval_fpmu(const FpuCtrl& ctrl, uint8_t rm, llmcpp::u128 in1, llmcpp::u128 in2) {
      llmcpp::u128 data{};
      uint8_t exc = 0;
      if (ctrl.wflags && !ctrl.ren2) {
        // fcvt.d.s (widening) or fcvt.s.d (narrowing)
        if (!ctrl.tag_out_d) {
          Q::FpRes64 r = downvert_d2s(in1, rm);
          data = llmcpp::u128(r.data);
          exc = r.exc;
        } else {
          data = is_nan_d(in1) ? kRec65_qNaN : in1;
          exc = is_snan_d(in1) ? 0x10u : 0u;
        }
      } else if (ctrl.wflags) {
        // fmin / fmax
        bool na = is_nan_d(in1), nb = is_nan_d(in2);
        bool inv = is_snan_d(in1) || is_snan_d(in2);
        CmpRes cmp = compare_rec65(in1, in2, (rm & 2u) == 0);
        bool lt = cmp.lt || (((uint64_t)(in1 >> 64) & 1u) && !((uint64_t)(in2 >> 64) & 1u));
        bool is_lhs = nb || ((((rm & 1u) != 0) != lt) && !na);
        llmcpp::u128 chosen = (na && nb) ? kRec65_qNaN : (is_lhs ? in1 : in2);
        data = ctrl.tag_out_d ? chosen : llmcpp::u128(unsafe_d_to_s(chosen));
        exc = inv ? 0x10u : 0u;
      } else {
        // fsgnj / fsgnjn / fsgnjx
        uint64_t s1 = (uint64_t)(in1 >> 64) & 1ULL;
        uint64_t s2 = (uint64_t)(in2 >> 64) & 1ULL;
        uint64_t sign = (rm & 2u) ? (s1 ^ s2) : ((rm & 1u) ? (s2 ^ 1ULL) : s2);
        llmcpp::u128 res = (llmcpp::u128(sign) << 64) | (in1 & ((llmcpp::u128(1) << 64) - 1));
        data = ctrl.tag_out_d ? res : llmcpp::u128(unsafe_d_to_s(res));
        exc = 0;
      }
      return {data & kRec65_Mask, exc};
    }

    // HardFloat RoundAnyRawFNToRecFN exact {sRoundedExp, roundedSig} for Zero/Inf/NaN outputs
    // Matches RoundAnyRawFNToRecFN_ie11_is53_oe8_os24, _ie8_is26_oe8_os24, _ie11_is55_oe11_os53[_1].
    struct SpecialRound { uint32_t s_exp{}; uint64_t fract{}; };
    LLMCPP_HELPER SpecialRound round_s_special_24(int32_t s_adj_exp, uint32_t sig26_hi, bool sig_extra,
                                                  bool shift_hi, uint8_t rm, bool sign) {
      // sig26_hi = in_sig[top : top-25] (26 bits: bit 25..0), sig_extra = |in_sig[top-26 : 0]
      uint32_t exp9 = (uint32_t)s_adj_exp & 0x1FFu;
      uint32_t round_mask = 0u;
      if ((exp9 & 0x100u) == 0u) {
        if (exp9 <= 0x6Au) {
          round_mask = 0x1FFFFFFu;
        } else if (exp9 <= 0x82u) {
          uint32_t sh = 0x82u - exp9;
          round_mask = (sh >= 23u) ? 0x1FFFFFFu : (((1u << (sh + 2u)) - 1u) & 0x1FFFFFFu);
        }
      }
      uint32_t g0 = (1u << 25) | (~round_mask & 0x1FFFFFFu);
      uint32_t g1 = (round_mask << 1) | 1u;
      uint32_t round_pos_bit = sig26_hi & g0 & g1;
      uint32_t extra26 = ((sig26_hi & 0x1FFFFFFu) << 1) | (sig_extra ? 1u : 0u);
      uint32_t any_round_extra = extra26 & g1;
      bool any_round = (round_pos_bit != 0u) || (any_round_extra != 0u);
      bool round_mag_up = (rm == 2u && sign) || (rm == 3u && !sign);
      bool near = (rm == 0u || rm == 4u);
      bool round_incr = (near && (round_pos_bit != 0u)) || (round_mag_up && any_round);
      uint32_t sig25 = sig26_hi >> 1;
      uint32_t rounded_sig;
      if (round_incr) {
        rounded_sig = ((sig25 | round_mask) + 1u) &
            ~((rm == 0u && round_pos_bit != 0u && any_round_extra == 0u) ? g1 : 0u);
      } else {
        rounded_sig = (sig25 & ~round_mask) | ((rm == 6u && any_round) ? (g0 & g1) : 0u);
      }
      uint32_t s_exp = (uint32_t)(s_adj_exp + (int32_t)((rounded_sig >> 24) & 3u));
      uint64_t fract = shift_hi ? ((rounded_sig >> 1) & 0x7FFFFFu) : (rounded_sig & 0x7FFFFFu);
      return {s_exp, fract};
    }

    LLMCPP_HELPER SpecialRound round_d_special_53(int32_t s_exp_in, uint64_t raw_sig56,
                                                  bool shift_hi, uint8_t rm, bool sign) {
      // raw_sig56 = io_in_sig[55:0] (56 bits) for RoundAnyRawFNToRecFN_ie11_is55_oe11_os53[_1]
      uint32_t exp12 = (uint32_t)s_exp_in & 0xFFFu;
      uint64_t round_mask = 0ULL;
      if ((exp12 & 0x800u) == 0u) {
        if (exp12 <= 0x3CDu) {
          round_mask = (1ULL << 54) - 1ULL;
        } else if (exp12 <= 0x402u) {
          uint32_t sh = 0x402u - exp12;
          round_mask = (sh >= 52u) ? ((1ULL << 54) - 1ULL) : (((1ULL << (sh + 2u)) - 1ULL) & ((1ULL << 54) - 1ULL));
        }
      }
      uint64_t m54 = (1ULL << 54) - 1ULL;
      uint64_t g0 = (1ULL << 54) | (~round_mask & m54);
      uint64_t g1 = (round_mask << 1) | 1ULL;
      uint64_t sig55 = (raw_sig56 >> 1) & ((1ULL << 55) - 1ULL);
      uint64_t round_pos_bit = sig55 & g0 & g1;
      uint64_t extra55 = ((raw_sig56 & ((1ULL << 55) - 1ULL))) & g1;
      bool any_round = (round_pos_bit != 0ULL) || (extra55 != 0ULL);
      bool round_mag_up = (rm == 2u && sign) || (rm == 3u && !sign);
      bool near = (rm == 0u || rm == 4u);
      bool round_incr = (near && (round_pos_bit != 0ULL)) || (round_mag_up && any_round);
      uint64_t sig54 = (raw_sig56 >> 2) & m54;
      uint64_t rounded_sig;
      if (round_incr) {
        rounded_sig = ((sig54 | round_mask) + 1ULL) &
            ~((rm == 0u && round_pos_bit != 0ULL && extra55 == 0ULL) ? g1 : 0ULL);
      } else {
        rounded_sig = (sig54 & ~round_mask) | ((rm == 6u && any_round) ? (g0 & g1) : 0ULL);
      }
      uint32_t s_exp = (uint32_t)(s_exp_in + (int32_t)((rounded_sig >> 53) & 3ULL));
      uint64_t fract = shift_hi ? ((rounded_sig >> 1) & 0xFFFFFFFFFFFFFULL) : (rounded_sig & 0xFFFFFFFFFFFFFULL);
      return {s_exp, fract};
    }

    // Exact HardFloat MulAddRecFN special-case exp[5:0]/fract (S) and exp[8:0]/fract (D) when result is Zero/Inf/NaN
    LLMCPP_HELPER SpecialRound muladd_s_special(uint64_t a_rec, uint64_t b_rec, uint64_t c_rec,
                                                uint8_t op, uint8_t rm, bool out_sign) {
      uint32_t ea = (uint32_t)((a_rec >> 23) & 0x1FFu);
      uint32_t eb = (uint32_t)((b_rec >> 23) & 0x1FFu);
      uint32_t ec = (uint32_t)((c_rec >> 23) & 0x1FFu);
      bool za = (ea >> 6) == 0u, zb = (eb >> 6) == 0u, zc = (ec >> 6) == 0u;
      bool sa = ((a_rec >> 32) & 1u) != 0u;
      bool sb = ((b_rec >> 32) & 1u) != 0u;
      bool sc = ((c_rec >> 32) & 1u) != 0u;
      bool sign_prod = sa ^ sb ^ (((op >> 1) & 1u) != 0u);
      bool do_sub = sign_prod ^ sc ^ ((op & 1u) != 0u);

      int32_t s_exp_prod = (int32_t)ea + (int32_t)eb - 0xE5;
      int32_t s_nat_dist = s_exp_prod - (int32_t)ec;
      bool is_min = za || zb || (s_nat_dist < 0);
      bool c_dom = !zc && (is_min || ((s_nat_dist & 0x3FF) < 0x19));
      uint32_t c_dist = is_min ? 0u : (((s_nat_dist & 0x3FF) < 0x4A) ? (uint32_t)(s_nat_dist & 0x7F) : 0x4Au);
      int32_t s_exp_sum = c_dom ? (int32_t)ec : (s_exp_prod - 0x18);

      uint64_t sig_a = (za ? 0ULL : (1ULL << 23)) | (a_rec & 0x7FFFFFULL);
      uint64_t sig_b = (zb ? 0ULL : (1ULL << 23)) | (b_rec & 0x7FFFFFULL);
      uint64_t sig_c = (zc ? 0ULL : (1ULL << 23)) | (c_rec & 0x7FFFFFULL);

      // mainAlignedSigC: 78 bits = {do_sub ? {1, ~sig_c} : {0, sig_c}, Fill(53, do_sub)} >>> c_dist
      llmcpp::u128 c_top = do_sub ? ((llmcpp::u128(1) << 24) | (~llmcpp::u128(sig_c) & 0xFFFFFFu))
                                  : llmcpp::u128(sig_c);
      llmcpp::u128 main_c = (c_top << 53) | (do_sub ? ((llmcpp::u128(1) << 53) - 1u) : llmcpp::u128(0));
      if (do_sub) main_c |= (~llmcpp::u128(0)) << 78;
      llmcpp::u128 aligned_c = main_c >> c_dist;
      uint64_t mul_add_c = (uint64_t)((aligned_c >> 3) & ((1ULL << 48) - 1ULL));
      uint32_t high_c = (uint32_t)((aligned_c >> 51) & 0x3FFFFFFu);

      // reduced4CExtra for bit0AlignedSigC
      uint32_t c_low_bits = (uint32_t)(aligned_c & 7u);
      bool c_extra = false;
      if (c_dist > 53u) {
        uint32_t drop = c_dist - 53u;
        uint32_t keep_groups = (drop + 3u) >> 2;
        uint32_t drop_mask = (keep_groups >= 6u) ? 0xFFFFFFu : ((1u << (keep_groups * 4u)) - 1u);
        c_extra = ((sig_c & drop_mask) != 0u);
      }
      bool bit0_c = do_sub ? ((c_low_bits == 7u) && !c_extra) : ((c_low_bits != 0u) || c_extra);

      uint64_t mul_add_res = (sig_a * sig_b) + mul_add_c;
      uint32_t sig_sum_hi = (high_c + (uint32_t)((mul_add_res >> 48) & 1ULL)) & 0x3FFFFFFu;

      int32_t raw_s_exp;
      uint32_t raw_sig27;
      if (c_dom) {
        raw_s_exp = s_exp_sum - (do_sub ? 1 : 0);
        uint64_t cdom_abs = do_sub
            ? (~(((uint64_t)sig_sum_hi << 24) | ((mul_add_res >> 24) & 0xFFFFFFULL)) & ((1ULL << 50) - 1ULL))
            : ((((uint64_t)(high_c >> 24) & 3ULL) << 47) | (((uint64_t)sig_sum_hi & 0xFFFFFFULL) << 23) | ((mul_add_res >> 25) & 0x7FFFFFULL));
        llmcpp::u128 shifted = llmcpp::u128(cdom_abs) << (c_dist & 0x1Fu);
        uint32_t main_sig = (uint32_t)((shifted >> 24) & 0x3FFFFFFu);
        bool sticky = ((shifted & 0xFFFFFFu) != 0u) ||
                      (do_sub ? ((mul_add_res & 0xFFFFFFULL) != 0xFFFFFFULL) : ((mul_add_res & 0x1FFFFFFULL) != 0ULL));
        raw_sig27 = (main_sig << 1) | (sticky ? 1u : 0u);
      } else {
        uint64_t raw_nc = (((uint64_t)(sig_sum_hi & 3u) << 49) | ((mul_add_res & ((1ULL << 48) - 1ULL)) << 1) | (bit0_c ? 1ULL : 0ULL));
        uint64_t nc_abs = ((sig_sum_hi >> 2) & 1u)
            ? (~raw_nc & ((1ULL << 51) - 1ULL))
            : ((raw_nc + (do_sub ? 1ULL : 0ULL)) & ((1ULL << 51) - 1ULL));
        uint32_t norm_r2 = 25u;
        for (int g = 25; g >= 0; g--) {
          uint32_t bits = (g == 25) ? (uint32_t)((nc_abs >> 50) & 1u) : (uint32_t)((nc_abs >> (g * 2)) & 3u);
          if (bits != 0u) { norm_r2 = (uint32_t)(25 - g); break; }
        }
        raw_s_exp = s_exp_sum - (int32_t)(norm_r2 << 1);
        llmcpp::u128 shifted = llmcpp::u128(nc_abs) << (norm_r2 << 1);
        uint32_t main_sig = (uint32_t)((shifted >> 26) & 0x3FFFFFFu);
        bool sticky = ((shifted & 0x3FFFFFFu) != 0u);
        raw_sig27 = (main_sig << 1) | (sticky ? 1u : 0u);
      }
      return round_s_special_24(raw_s_exp, raw_sig27 >> 1, (raw_sig27 & 1u) != 0u, ((raw_sig27 >> 26) & 1u) != 0u, rm, out_sign);
    }

    LLMCPP_HELPER SpecialRound muladd_d_special(llmcpp::u128 a_rec, llmcpp::u128 b_rec, llmcpp::u128 c_rec,
                                                uint8_t op, uint8_t rm, bool out_sign) {
      uint32_t ea = (uint32_t)((uint64_t)(a_rec >> 52) & 0xFFFu);
      uint32_t eb = (uint32_t)((uint64_t)(b_rec >> 52) & 0xFFFu);
      uint32_t ec = (uint32_t)((uint64_t)(c_rec >> 52) & 0xFFFu);
      bool za = (ea >> 9) == 0u, zb = (eb >> 9) == 0u, zc = (ec >> 9) == 0u;
      bool sa = ((uint64_t)(a_rec >> 64) & 1u) != 0u;
      bool sb = ((uint64_t)(b_rec >> 64) & 1u) != 0u;
      bool sc = ((uint64_t)(c_rec >> 64) & 1u) != 0u;
      bool sign_prod = sa ^ sb ^ (((op >> 1) & 1u) != 0u);
      bool do_sub = sign_prod ^ sc ^ ((op & 1u) != 0u);

      int32_t s_exp_prod = (int32_t)ea + (int32_t)eb - 0x7C8;
      int32_t s_nat_dist = s_exp_prod - (int32_t)ec;
      bool is_min = za || zb || (s_nat_dist < 0);
      bool c_dom = !zc && (is_min || ((s_nat_dist & 0x1FFF) < 0x36));
      uint32_t c_dist = is_min ? 0u : (((s_nat_dist & 0x1FFF) < 0xA1) ? (uint32_t)(s_nat_dist & 0xFF) : 0xA1u);
      int32_t s_exp_sum = c_dom ? (int32_t)ec : (s_exp_prod - 0x35);

      uint64_t sig_a = (za ? 0ULL : (1ULL << 52)) | ((uint64_t)a_rec & 0xFFFFFFFFFFFFFULL);
      uint64_t sig_b = (zb ? 0ULL : (1ULL << 52)) | ((uint64_t)b_rec & 0xFFFFFFFFFFFFFULL);
      uint64_t sig_c = (zc ? 0ULL : (1ULL << 52)) | ((uint64_t)c_rec & 0xFFFFFFFFFFFFFULL);

      // mainAlignedSigC: 165 bits = {c_top[53:0], Fill(111, do_sub)} >>> c_dist
      uint64_t c_top = do_sub ? ((1ULL << 53) | (~sig_c & ((1ULL << 53) - 1ULL))) : sig_c;
      llmcpp::u128 lo_in = (llmcpp::u128(c_top & 0x1FFFFULL) << 111) |
                           (do_sub ? ((llmcpp::u128(1) << 111) - 1u) : llmcpp::u128(0));
      uint64_t hi_in = (c_top >> 17) | (do_sub ? (~0ULL << 37) : 0ULL);
      llmcpp::u128 lo_out;
      uint64_t hi_out;
      if (c_dist == 0u) {
        lo_out = lo_in; hi_out = hi_in;
      } else if (c_dist < 128u) {
        lo_out = (lo_in >> c_dist) | (llmcpp::u128(hi_in) << (128u - c_dist));
        hi_out = (c_dist < 64u) ? ((hi_in >> c_dist) | (do_sub ? (~0ULL << (64u - c_dist)) : 0ULL))
                                : (do_sub ? ~0ULL : 0ULL);
      } else {
        uint32_t s = c_dist - 128u;
        lo_out = (s < 64u) ? llmcpp::u128((hi_in >> s) | (do_sub ? (~0ULL << (64u - s)) : 0ULL))
                           : (do_sub ? ~llmcpp::u128(0) : llmcpp::u128(0));
        if (do_sub && s < 64u) lo_out |= (~llmcpp::u128(0)) << 64;
        hi_out = do_sub ? ~0ULL : 0ULL;
      }
      llmcpp::u128 mul_add_c = (lo_out >> 3) & ((llmcpp::u128(1) << 106) - 1u);
      uint64_t high_c = (((uint64_t)(lo_out >> 109)) & 0x7FFFFULL) | ((hi_out & 0xFFFFFFFFFULL) << 19);

      uint32_t c_low_bits = (uint32_t)(lo_out & 7u);
      bool c_extra = false;
      if (c_dist > 111u) {
        uint32_t drop = c_dist - 111u;
        uint32_t keep_groups = (drop + 3u) >> 2;
        uint64_t drop_mask = (keep_groups >= 13u) ? ((1ULL << 53) - 1ULL) : ((1ULL << (keep_groups * 4u)) - 1ULL);
        c_extra = ((sig_c & drop_mask) != 0ULL);
      }
      bool bit0_c = do_sub ? ((c_low_bits == 7u) && !c_extra) : ((c_low_bits != 0u) || c_extra);

      llmcpp::u128 mul_add_res = (llmcpp::u128(sig_a) * llmcpp::u128(sig_b)) + mul_add_c;
      uint64_t sig_sum_hi = (high_c + (uint64_t)((mul_add_res >> 106) & 1u)) & ((1ULL << 55) - 1ULL);

      int32_t raw_s_exp;
      uint64_t raw_sig56;
      if (c_dom) {
        raw_s_exp = s_exp_sum - (do_sub ? 1 : 0);
        llmcpp::u128 cdom_abs = do_sub
            ? (~((llmcpp::u128(sig_sum_hi) << 53) | ((mul_add_res >> 53) & ((llmcpp::u128(1) << 53) - 1u))) & ((llmcpp::u128(1) << 108) - 1u))
            : ((llmcpp::u128((high_c >> 53) & 3ULL) << 105) | (llmcpp::u128(sig_sum_hi & ((1ULL << 53) - 1ULL)) << 52) | ((mul_add_res >> 54) & ((1ULL << 52) - 1ULL)));
        uint32_t sh = c_dist & 0x3Fu;
        // Need bits [107:53] of (cdom_abs << sh) = bits [107-sh : 53-sh] of cdom_abs
        uint64_t main_sig = (sh <= 53u) ? (uint64_t)((cdom_abs >> (53u - sh)) & ((1ULL << 55) - 1ULL))
                                        : (uint64_t)((cdom_abs << (sh - 53u)) & ((1ULL << 55) - 1ULL));
        bool low_nz = (sh <= 53u) ? ((cdom_abs & ((llmcpp::u128(1) << (53u - sh)) - 1u)) != 0u) : false;
        bool sticky = low_nz || (do_sub ? ((mul_add_res & ((1ULL << 53) - 1ULL)) != ((1ULL << 53) - 1ULL))
                                        : ((mul_add_res & ((1ULL << 54) - 1ULL)) != 0ULL));
        raw_sig56 = (main_sig << 1) | (sticky ? 1ULL : 0ULL);
      } else {
        llmcpp::u128 raw_nc = (llmcpp::u128(sig_sum_hi & 3ULL) << 107) |
                              ((mul_add_res & ((llmcpp::u128(1) << 106) - 1u)) << 1) |
                              llmcpp::u128(bit0_c ? 1u : 0u);
        llmcpp::u128 nc_abs = ((sig_sum_hi >> 2) & 1ULL)
            ? (~raw_nc & ((llmcpp::u128(1) << 109) - 1u))
            : ((raw_nc + llmcpp::u128(do_sub ? 1u : 0u)) & ((llmcpp::u128(1) << 109) - 1u));
        uint32_t norm_r2 = 54u;
        for (int g = 54; g >= 0; g--) {
          uint32_t bits = (g == 54) ? (uint32_t)((nc_abs >> 108) & 1u) : (uint32_t)((nc_abs >> (g * 2)) & 3u);
          if (bits != 0u) { norm_r2 = (uint32_t)(54 - g); break; }
        }
        raw_s_exp = s_exp_sum - (int32_t)(norm_r2 << 1);
        uint32_t sh = norm_r2 << 1;
        uint64_t main_sig = (sh <= 55u) ? (uint64_t)((nc_abs >> (55u - sh)) & ((1ULL << 55) - 1ULL))
                                        : (uint64_t)((nc_abs << (sh - 55u)) & ((1ULL << 55) - 1ULL));
        bool low_nz = (sh <= 55u) ? ((nc_abs & ((llmcpp::u128(1) << (55u - sh)) - 1u)) != 0u) : false;
        raw_sig56 = (main_sig << 1) | (low_nz ? 1ULL : 0ULL);
      }
      return round_d_special_53(raw_s_exp, raw_sig56, ((raw_sig56 >> 55) & 1ULL) != 0ULL, rm, out_sign);
    }

    // rocket-chip FPU.scala:627 FPUFMAPipe (single-precision & double-precision)
    LLMCPP_HELPER Q::FpRes64 eval_sfma(const FpuCtrl& ctrl, uint8_t rm,
                                       llmcpp::u128 rs1, llmcpp::u128 rs2, llmcpp::u128 rs3) {
      uint64_t a_rec = unbox_s_exact(rs1);
      uint64_t b_rec = unbox_s_exact(rs2);
      uint64_t c_rec = ctrl.swap23 ? b_rec : unbox_s_exact(rs3);
      uint64_t in2 = ctrl.swap23 ? (1ULL << 31) : b_rec;
      uint64_t in3 = (ctrl.ren3 || ctrl.swap23) ? c_rec : ((a_rec ^ b_rec) & (1ULL << 32));
      uint32_t a = hardfloat_rec33_to_f32(a_rec);
      uint32_t b = hardfloat_rec33_to_f32(in2);
      uint32_t c = hardfloat_rec33_to_f32(in3);
      if (ctrl.fma_cmd & 2u) a ^= 0x80000000u;
      if (ctrl.fma_cmd & 1u) c ^= 0x80000000u;
      llmcpp_fp::Res32 r = llmcpp_fp::f32_fma(a, b, c, rm);
      uint64_t out_rec = llmcpp_fp::f32_to_rec33(r.v);
      uint32_t top3 = (uint32_t)((out_rec >> 29) & 7u);
      if (top3 == 0u || top3 == 6u || top3 == 7u) {
        SpecialRound sp = muladd_s_special(a_rec, in2, in3, ctrl.fma_cmd, rm, ((out_rec >> 32) & 1u) != 0u);
        out_rec = (out_rec & ~(0x3FULL << 23)) | ((uint64_t)(sp.s_exp & 0x3Fu) << 23);
        if (top3 == 6u) out_rec = (out_rec & ~0x7FFFFFULL) | (sp.fract & 0x7FFFFFULL);
      }
      return {out_rec, r.flags};
    }
    LLMCPP_HELPER Q::FpRes65 eval_dfma(const FpuCtrl& ctrl, uint8_t rm,
                                       llmcpp::u128 rs1, llmcpp::u128 rs2, llmcpp::u128 rs3) {
      llmcpp::u128 c_rec = ctrl.swap23 ? rs2 : rs3;
      llmcpp::u128 in2 = ctrl.swap23 ? (llmcpp::u128(1) << 63) : rs2;
      llmcpp::u128 in3 = (ctrl.ren3 || ctrl.swap23) ? c_rec : ((rs1 ^ rs2) & (llmcpp::u128(1) << 64));
      uint64_t a = hardfloat_rec65_to_f64(rs1);
      uint64_t b = hardfloat_rec65_to_f64(in2);
      uint64_t c = hardfloat_rec65_to_f64(in3);
      if (ctrl.fma_cmd & 2u) a ^= 0x8000000000000000ULL;
      if (ctrl.fma_cmd & 1u) c ^= 0x8000000000000000ULL;
      llmcpp_fp::Res64 r = llmcpp_fp::f64_fma(a, b, c, rm);
      llmcpp::u128 out_rec = llmcpp_fp::f64_to_rec65(r.v);
      uint32_t top3 = (uint32_t)((uint64_t)(out_rec >> 61) & 7u);
      if (top3 == 0u || top3 == 6u || top3 == 7u) {
        SpecialRound sp = muladd_d_special(rs1, in2, in3, ctrl.fma_cmd, rm, ((uint64_t)(out_rec >> 64) & 1u) != 0u);
        out_rec = (out_rec & ~(llmcpp::u128(0x1FFu) << 52)) | (llmcpp::u128(sp.s_exp & 0x1FFu) << 52);
        if (top3 == 6u) out_rec = (out_rec & ~llmcpp::u128(0xFFFFFFFFFFFFFULL)) | llmcpp::u128(sp.fract);
      }
      return {sanitize_nan_d(out_rec), r.flags};
    }

    // fdiv.scala:122 upconvert (RecFNToRecFN 8,24 -> 11,53) and downvert_d2s (11,53 -> 8,24)
    LLMCPP_HELPER llmcpp::u128 upconvert_s2d(llmcpp::u128 rs) {
      uint32_t f32 = hardfloat_rec33_to_f32(unbox_s_exact(rs));
      llmcpp_fp::Res64 r = llmcpp_fp::f32_to_f64(f32);
      return sanitize_nan_d(llmcpp_fp::f64_to_rec65(r.v));
    }
    LLMCPP_HELPER Q::FpRes64 downvert_d2s(llmcpp::u128 d_rec, uint8_t rm) {
      if (d_rec == 0) return {0ULL, 0u};
      llmcpp_fp::Res32 r = llmcpp_fp::f64_to_f32(hardfloat_rec65_to_f64(d_rec), rm);
      uint64_t out_rec = llmcpp_fp::f32_to_rec33(r.v);
      uint32_t top3 = (uint32_t)((out_rec >> 29) & 7u);
      if (top3 == 0u || top3 == 6u || top3 == 7u) {
        uint32_t in_exp = (uint32_t)((uint64_t)(d_rec >> 52) & 0xFFFu);
        uint32_t in_top3 = in_exp >> 9;
        bool in_sign = ((uint64_t)(d_rec >> 64) & 1u) != 0u;
        int32_t s_adj = (int32_t)in_exp - 0x700;
        uint64_t in_sig = ((in_top3 != 0u ? 1ULL : 0ULL) << 52) | ((uint64_t)d_rec & 0xFFFFFFFFFFFFFULL);
        SpecialRound sp = round_s_special_24(s_adj, (uint32_t)(in_sig >> 28), (in_sig & 0xFFFFFFFULL) != 0ULL, false, rm, in_sign);
        out_rec = (out_rec & ~(0x3FULL << 23)) | ((uint64_t)(sp.s_exp & 0x3Fu) << 23);
        if (top3 == 6u) out_rec = (out_rec & ~0x7FFFFFULL) | (sp.fract & 0x7FFFFFULL);
      }
      return {out_rec, r.flags};
    }

    // util.scala:322 BranchKillableQueue (flow = true) next-state helper
    template <int N, class MaskT>
    LLMCPP_HELPER void update_bkq(bool reset, bool flush, uint16_t mispredict, uint16_t resolve,
                                  bool enq_valid, const Q::UopInfo& enq_uop, llmcpp::u128 enq_data,
                                  bool deq_ready,
                                  MaskT q_valids, uint8_t q_enq_ptr, uint8_t q_deq_ptr, uint8_t q_maybe_full,
                                  const llmcpp::DArr<Q::UopInfo, N>& q_uops,
                                  MaskT& d_valids, uint8_t& d_enq_ptr, uint8_t& d_deq_ptr, uint8_t& d_maybe_full,
                                  llmcpp::DArr<Q::UopInfo, N>& d_uops, llmcpp::DArr<llmcpp::u128, N>& d_data) {
      if (reset) {
        if (q_valids) d_valids = 0;
        if (q_enq_ptr) d_enq_ptr = 0;
        if (q_deq_ptr) d_deq_ptr = 0;
        if (q_maybe_full) d_maybe_full = 0;
        return;
      }
      bool ptr_match = (q_enq_ptr == q_deq_ptr);
      bool empty = ptr_match && !q_maybe_full;
      bool full = ptr_match && q_maybe_full;
      bool do_enq = enq_valid && !full;
      bool do_deq = (deq_ready || !chisel::bit(q_valids, q_deq_ptr)) && !empty;
      if (empty) {
        do_deq = false;
        if (deq_ready) do_enq = false;
      }

      MaskT next_valids = q_valids;
      chisel::for_each_set(q_valids, [&](unsigned i) {
        uint16_t m = q_uops[i].br_mask;
        if (is_killed(mispredict, m) || flush) {
          next_valids = (MaskT)(next_valids & ~(MaskT)chisel::onehot(i));
        }
        uint16_t nm = new_br_mask(resolve, m);
        if (nm != m) d_uops.at(i).br_mask = nm;
      });

      if (do_enq) {
        d_data.at(q_enq_ptr) = enq_data;
        d_uops.at(q_enq_ptr) = enq_uop;
        d_uops.at(q_enq_ptr).br_mask = new_br_mask(resolve, enq_uop.br_mask);
        next_valids = (MaskT)(next_valids | (MaskT)chisel::onehot(q_enq_ptr));
        d_enq_ptr = (uint8_t)((q_enq_ptr + 1 == N) ? 0 : (q_enq_ptr + 1));
      }
      if (do_deq) {
        next_valids = (MaskT)(next_valids & ~(MaskT)chisel::onehot(q_deq_ptr));
        d_deq_ptr = (uint8_t)((q_deq_ptr + 1 == N) ? 0 : (q_deq_ptr + 1));
      }
      if (next_valids != q_valids) d_valids = next_valids;
      if (do_enq != do_deq) d_maybe_full = do_enq ? 1 : 0;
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
    const uint16_t mispredict = in.io_brupdate_b1_mispredict_mask;
    const uint16_t resolve = in.io_brupdate_b1_resolve_mask;
    constexpr int kLast = Q::kFpuLatency - 1;

    // 1. FPUUnit + FPU response (functional-unit.scala:440, fpu.scala:179)
    const Q::UopInfo& fpu_uop_raw = q.fpu_uops[kLast];
    const bool fpu_resp_valid = chisel::bit(q.fpu_valids, kLast) && !is_killed(mispredict, fpu_uop_raw.br_mask);
    Q::UopInfo fpu_resp_uop = fpu_uop_raw;
    fpu_resp_uop.br_mask = new_br_mask(resolve, fpu_uop_raw.br_mask);

    const bool dfma_out_v = chisel::bit(q.dfma_valids, kLast);
    const bool sfma_out_v = chisel::bit(q.sfma_valids, kLast);
    const bool fpiu_out_v = chisel::bit(q.fpiu_valids, kLast);
    const bool fpmu_out_v = chisel::bit(q.fpmu_valids, kLast);
    const bool fpmu_out_d = chisel::bit(q.fpmu_double, kLast);

    llmcpp::u128 fpu_data;
    uint8_t fpu_flags;
    if (dfma_out_v) {
      fpu_data = q.dfma_pipe[kLast].data;
      fpu_flags = q.dfma_pipe[kLast].exc;
    } else if (sfma_out_v) {
      fpu_data = box_s(q.sfma_pipe[kLast].data);
      fpu_flags = q.sfma_pipe[kLast].exc;
    } else if (fpiu_out_v) {
      fpu_data = llmcpp::u128(q.fpiu_pipe[kLast].data);
      fpu_flags = q.fpiu_pipe[kLast].exc;
    } else {
      fpu_data = fpmu_out_d ? q.fpmu_pipe[kLast].data : box_s((uint64_t)q.fpmu_pipe[kLast].data);
      fpu_flags = q.fpmu_pipe[kLast].exc;
    }
    const bool fpu_fflags_valid = dfma_out_v || sfma_out_v || fpiu_out_v || fpmu_out_v;

    t.fpu_resp_valid = fpu_resp_valid ? 1 : 0;
    t.fpu_resp_uop = fpu_resp_uop;
    t.fpu_resp_data = fpu_data;

    // 2. FDivSqrtUnit response (fdiv.scala:221)
    const bool fdiv_resp_valid = (q.fdiv_out_val != 0) && !is_killed(mispredict, q.fdiv_out_uop.br_mask);
    const llmcpp::u128 fdiv_data = q.fdiv_run_is_d ? q.fdiv_out_wdata : box_s(q.fdiv_down_data);
    const uint8_t fdiv_flags = (uint8_t)(q.fdiv_out_flags | (q.fdiv_run_is_d ? 0u : q.fdiv_down_flags));

    // 3. Write Port #0: io_fresp (execution-unit.scala:356)
    out.io_fresp_valid = ((fpu_resp_valid || fdiv_resp_valid) && !(fpu_resp_valid && fpu_resp_uop.fu_f2i)) ? 1 : 0;
    const Q::UopInfo& fresp_uop = fpu_resp_valid ? fpu_resp_uop : q.fdiv_out_uop;
    out.io_fresp_bits_uop_rob_idx   = fresp_uop.rob_idx;
    out.io_fresp_bits_uop_pdst      = fresp_uop.pdst;
    out.io_fresp_bits_uop_is_amo    = fresp_uop.is_amo;
    out.io_fresp_bits_uop_uses_ldq  = fresp_uop.uses_ldq;
    out.io_fresp_bits_uop_uses_stq  = fresp_uop.uses_stq;
    out.io_fresp_bits_uop_dst_rtype = fresp_uop.dst_rtype;
    out.io_fresp_bits_uop_fp_val    = fresp_uop.fp_val;
    out.io_fresp_bits_data          = fpu_resp_valid ? fpu_data : fdiv_data;
    out.io_fresp_bits_fflags_valid            = fpu_resp_valid ? (fpu_fflags_valid ? 1 : 0) : (fdiv_resp_valid ? 1 : 0);
    out.io_fresp_bits_fflags_bits_uop_rob_idx = fresp_uop.rob_idx;
    out.io_fresp_bits_fflags_bits_flags       = fpu_resp_valid ? fpu_flags : fdiv_flags;

    // 4. Write Port #1: queue + fp_sdq -> resp_arb -> io_ll_iresp (execution-unit.scala:364)
    const bool q_empty = (q.q_enq_ptr == q.q_deq_ptr) && !q.q_maybe_full;
    const bool q_enq_valid = fpu_resp_valid && fpu_resp_uop.fu_f2i && (fpu_resp_uop.uopc != boom::uopSTA);
    bool q_deq_valid;
    Q::UopInfo q_deq_uop;
    llmcpp::u128 q_deq_data;
    if (q_empty) {
      q_deq_valid = q_enq_valid;
      q_deq_uop = fpu_resp_uop;
      q_deq_uop.br_mask = new_br_mask(resolve, fpu_resp_uop.br_mask);
      q_deq_data = fpu_data;
    } else {
      const Q::UopInfo& hu = q.q_uops[q.q_deq_ptr];
      q_deq_valid = chisel::bit(q.q_valids, q.q_deq_ptr) && !is_killed(mispredict, hu.br_mask) && !in.io_req_bits_kill;
      q_deq_uop = hu;
      q_deq_uop.br_mask = new_br_mask(resolve, hu.br_mask);
      q_deq_data = q.q_data[q.q_deq_ptr];
    }

    const bool sdq_empty = (q.sdq_enq_ptr == q.sdq_deq_ptr) && !q.sdq_maybe_full;
    const bool sdq_enq_valid = in.io_req_valid && (in.io_req_bits_uop_uopc == boom::uopSTA) &&
                               !is_killed(mispredict, in.io_req_bits_uop_br_mask);
    uint64_t sdq_enq_data = 0;
    if (sdq_enq_valid || (!q_deq_valid && sdq_empty)) {
      sdq_enq_data = ieee_from_rec65(in.io_req_bits_rs2_data);
    }

    bool sdq_deq_valid;
    Q::UopInfo sdq_deq_uop;
    llmcpp::u128 sdq_deq_data;
    if (sdq_empty) {
      sdq_deq_valid = sdq_enq_valid;
      sdq_deq_uop = load_req_uop(in);
      sdq_deq_uop.br_mask = new_br_mask(resolve, in.io_req_bits_uop_br_mask);
      sdq_deq_data = llmcpp::u128(sdq_enq_data);
    } else {
      const Q::UopInfo& hu = q.sdq_uops[q.sdq_deq_ptr];
      sdq_deq_valid = chisel::bit(q.sdq_valids, q.sdq_deq_ptr) && !is_killed(mispredict, hu.br_mask) && !in.io_req_bits_kill;
      sdq_deq_uop = hu;
      sdq_deq_uop.br_mask = new_br_mask(resolve, hu.br_mask);
      sdq_deq_data = q.sdq_data[q.sdq_deq_ptr];
    }

    t.q_empty = q_empty ? 1 : 0;
    t.q_enq_valid = q_enq_valid ? 1 : 0;
    t.q_deq_valid = q_deq_valid ? 1 : 0;
    t.sdq_empty = sdq_empty ? 1 : 0;
    t.sdq_enq_valid = sdq_enq_valid ? 1 : 0;
    t.sdq_enq_data = sdq_enq_data;

    // Arbiter2_ExeUnitResp: in(0) = queue, in(1) = fp_sdq
    out.io_ll_iresp_valid = (q_deq_valid || sdq_deq_valid) ? 1 : 0;
    const Q::UopInfo& iresp_uop = q_deq_valid ? q_deq_uop : sdq_deq_uop;
    out.io_ll_iresp_bits_uop_uopc      = iresp_uop.uopc;
    out.io_ll_iresp_bits_uop_br_mask   = iresp_uop.br_mask;
    out.io_ll_iresp_bits_uop_rob_idx   = iresp_uop.rob_idx;
    out.io_ll_iresp_bits_uop_stq_idx   = iresp_uop.stq_idx;
    out.io_ll_iresp_bits_uop_pdst      = iresp_uop.pdst;
    out.io_ll_iresp_bits_uop_is_amo    = iresp_uop.is_amo;
    out.io_ll_iresp_bits_uop_uses_stq  = iresp_uop.uses_stq;
    out.io_ll_iresp_bits_uop_dst_rtype = iresp_uop.dst_rtype;
    out.io_ll_iresp_bits_data          = q_deq_valid ? q_deq_data : sdq_deq_data;
    out.io_ll_iresp_bits_predicated    = 0;

    // 5. io_fu_types (execution-unit.scala:315)
    const bool fdiv_busy = (q.fdiv_buf_val != 0) || (in.io_req_valid && chisel::bit(in.io_req_bits_uop_fu_code, 7));
    const bool fpiu_busy = !(q_empty && sdq_empty);
    out.io_fu_types = (uint16_t)(kFuFpu | (fdiv_busy ? 0u : kFuFdv) | (fpiu_busy ? 0u : kFuF2i));
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool reset = (in.reset != 0);
    const bool kill = (in.io_req_bits_kill != 0);
    const uint16_t mispredict = in.io_brupdate_b1_mispredict_mask;
    const uint16_t resolve = in.io_brupdate_b1_resolve_mask;
    constexpr int kLat = Q::kFpuLatency;
    constexpr uint8_t kLatMask = (uint8_t)chisel::low_mask(kLat);

    // 1. FPUUnit request + 4-stage uop pipeline (functional-unit.scala:221)
    const bool fpu_req_valid = in.io_req_valid &&
        (chisel::bit(in.io_req_bits_uop_fu_code, 6) || chisel::bit(in.io_req_bits_uop_fu_code, 9));
    if (reset) {
      if (q.fpu_valids) d.fpu_valids = 0;
    } else {
      uint8_t nv = 0;
      if (fpu_req_valid && !is_killed(mispredict, in.io_req_bits_uop_br_mask) && !kill) {
        nv |= 1u;
        Q::UopInfo u0 = load_req_uop(in);
        u0.br_mask = new_br_mask(resolve, u0.br_mask);
        d.fpu_uops.at(0) = u0;
      }
      for (int i = 1; i < kLat; i++) {
        if (chisel::bit(q.fpu_valids, i - 1) && !is_killed(mispredict, q.fpu_uops[i - 1].br_mask) && !kill) {
          nv |= (uint8_t)(1u << i);
          Q::UopInfo ui = q.fpu_uops[i - 1];
          ui.br_mask = new_br_mask(resolve, ui.br_mask);
          d.fpu_uops.at(i) = ui;
        }
      }
      if (nv != q.fpu_valids) d.fpu_valids = nv;
    }

    // 2. FPU internal 4-stage pipelines (fpu.scala:145)
    bool dfma_in_v = false, sfma_in_v = false, fpiu_in_v = false, fpmu_in_v = false;
    FpuCtrl ctrl;
    uint8_t fp_rm = 0;
    if (fpu_req_valid) {
      ctrl = decode_fpu(in.io_req_bits_uop_uopc);
      uint8_t imm_rm = (uint8_t)(in.io_req_bits_uop_imm_packed & 7u);
      fp_rm = (imm_rm == 7u) ? in.io_fcsr_rm : imm_rm;
      dfma_in_v = ctrl.fma && ctrl.tag_out_d;
      sfma_in_v = ctrl.fma && !ctrl.tag_out_d;
      fpiu_in_v = ctrl.toint && !ctrl.fastpipe;
      fpmu_in_v = ctrl.fastpipe;
    }

    // dfma: stage 0 valid is RegNext(io.in.valid) (not reset); stages 1..3 reset to 0
    {
      uint8_t nv = reset ? (uint8_t)(dfma_in_v ? 1u : 0u)
                         : (uint8_t)(((q.dfma_valids << 1) | (dfma_in_v ? 1u : 0u)) & kLatMask);
      if (nv != q.dfma_valids) d.dfma_valids = nv;
      if (dfma_in_v) d.dfma_pipe.at(0) = eval_dfma(ctrl, fp_rm, in.io_req_bits_rs1_data, in.io_req_bits_rs2_data, in.io_req_bits_rs3_data);
      for (int i = 1; i < kLat; i++) {
        if (chisel::bit(q.dfma_valids, i - 1)) d.dfma_pipe.at(i) = q.dfma_pipe[i - 1];
      }
    }

    // sfma: stage 0 valid is RegNext(io.in.valid) (not reset); stages 1..3 reset to 0
    {
      uint8_t nv = reset ? (uint8_t)(sfma_in_v ? 1u : 0u)
                         : (uint8_t)(((q.sfma_valids << 1) | (sfma_in_v ? 1u : 0u)) & kLatMask);
      if (nv != q.sfma_valids) d.sfma_valids = nv;
      if (sfma_in_v) d.sfma_pipe.at(0) = eval_sfma(ctrl, fp_rm, in.io_req_bits_rs1_data, in.io_req_bits_rs2_data, in.io_req_bits_rs3_data);
      for (int i = 1; i < kLat; i++) {
        if (chisel::bit(q.sfma_valids, i - 1)) d.sfma_pipe.at(i) = q.sfma_pipe[i - 1];
      }
    }

    // fpiu: stage 0 valid is fpiu_out_REG (not reset); stages 1..3 reset to 0
    {
      uint8_t nv = reset ? (uint8_t)(fpiu_in_v ? 1u : 0u)
                         : (uint8_t)(((q.fpiu_valids << 1) | (fpiu_in_v ? 1u : 0u)) & kLatMask);
      if (nv != q.fpiu_valids) d.fpiu_valids = nv;
      if (fpiu_in_v) {
        llmcpp::u128 in1 = unbox_none(in.io_req_bits_rs1_data, ctrl.tag_in_d);
        llmcpp::u128 in2 = unbox_none(in.io_req_bits_rs2_data, ctrl.tag_in_d);
        uint8_t typ = (uint8_t)((in.io_req_bits_uop_imm_packed >> 8) & 3u);
        uint8_t fmt0 = (in.io_req_bits_uop_uopc == boom::uopFMV_X_W) ? 0u : (ctrl.tag_in_d ? 1u : 0u);
        d.fpiu_pipe.at(0) = eval_fpiu(ctrl, fp_rm, typ, fmt0, in1, in2);
      }
      for (int i = 1; i < kLat; i++) {
        if (chisel::bit(q.fpiu_valids, i - 1)) d.fpiu_pipe.at(i) = q.fpiu_pipe[i - 1];
      }
    }

    // fpmu: all 4 stage valids reset to 0; data/double gated on prev valid (stage 3 retains stale value)
    {
      uint8_t nv = reset ? 0u : (uint8_t)(((q.fpmu_valids << 1) | (fpmu_in_v ? 1u : 0u)) & kLatMask);
      if (nv != q.fpmu_valids) d.fpmu_valids = nv;
      uint8_t nd = q.fpmu_double;
      if (fpmu_in_v) {
        llmcpp::u128 in1 = unbox_none(in.io_req_bits_rs1_data, ctrl.tag_in_d);
        llmcpp::u128 in2 = unbox_none(in.io_req_bits_rs2_data, ctrl.tag_in_d);
        d.fpmu_pipe.at(0) = eval_fpmu(ctrl, fp_rm, in1, in2);
        nd = (uint8_t)((nd & ~1u) | (ctrl.tag_out_d ? 1u : 0u));
      }
      for (int i = 1; i < kLat; i++) {
        if (chisel::bit(q.fpmu_valids, i - 1)) {
          d.fpmu_pipe.at(i) = q.fpmu_pipe[i - 1];
          bool prev_d = chisel::bit(q.fpmu_double, i - 1);
          nd = (uint8_t)((nd & ~(1u << i)) | (prev_d ? (1u << i) : 0u));
        }
      }
      if (nd != q.fpmu_double) d.fpmu_double = nd;
    }

    // 3. FDivSqrtUnit + DivSqrtRecF64 timing FSM (fdiv.scala:94)
    {
      const bool fdiv_req_valid = in.io_req_valid && chisel::bit(in.io_req_bits_uop_fu_code, 7);
      const bool enq_buf = fdiv_req_valid && !is_killed(mispredict, in.io_req_bits_uop_br_mask) && !kill;
      const bool may_fire = (q.fdiv_buf_val != 0) && ((q.fdiv_buf_div != 0) || (q.fdiv_buf_sqrt != 0)) &&
                            (q.fdiv_run_val == 0) && (q.fdiv_out_val == 0);
      const bool div_done = (q.fdiv_cnt == 1u);
      const bool fdiv_resp_ready = (t.fpu_resp_valid == 0);

      // Input buffer
      if (reset) {
        if (q.fdiv_buf_val) d.fdiv_buf_val = 0;
      } else {
        uint8_t next_buf_val = (!may_fire && (enq_buf || (q.fdiv_buf_val && !is_killed(mispredict, q.fdiv_buf_uop.br_mask) && !kill))) ? 1 : 0;
        if (next_buf_val != q.fdiv_buf_val) d.fdiv_buf_val = next_buf_val;
      }
      if (enq_buf) {
        Q::UopInfo bu = load_req_uop(in);
        bu.br_mask = new_br_mask(resolve, bu.br_mask);
        d.fdiv_buf_uop = bu;
        uint8_t uopc = in.io_req_bits_uop_uopc;
        bool is_d = (uopc == boom::uopFDIV_D || uopc == boom::uopFSQRT_D);
        bool is_div = (uopc == boom::uopFDIV_S || uopc == boom::uopFDIV_D);
        bool is_sqrt = (uopc == boom::uopFSQRT_S || uopc == boom::uopFSQRT_D);
        uint8_t imm_rm = (uint8_t)(in.io_req_bits_uop_imm_packed & 7u);
        d.fdiv_buf_is_d = is_d ? 1 : 0;
        d.fdiv_buf_div = is_div ? 1 : 0;
        d.fdiv_buf_sqrt = is_sqrt ? 1 : 0;
        d.fdiv_buf_rm = (imm_rm == 7u) ? in.io_fcsr_rm : imm_rm;
        d.fdiv_buf_in1 = is_d ? in.io_req_bits_rs1_data : upconvert_s2d(in.io_req_bits_rs1_data);
        d.fdiv_buf_in2 = is_d ? in.io_req_bits_rs2_data : upconvert_s2d(in.io_req_bits_rs2_data);
      } else {
        uint16_t nm = new_br_mask(resolve, q.fdiv_buf_uop.br_mask);
        if (nm != q.fdiv_buf_uop.br_mask) d.fdiv_buf_uop.br_mask = nm;
      }

      // Inflight div/sqrt + DivSqrtRecF64 latency countdown
      if (reset) {
        if (q.fdiv_run_val) d.fdiv_run_val = 0;
        if (q.fdiv_cnt) d.fdiv_cnt = 0;
      } else {
        uint8_t next_run_val = (!div_done && (may_fire || (q.fdiv_run_val != 0))) ? 1 : 0;
        if (next_run_val != q.fdiv_run_val) d.fdiv_run_val = next_run_val;
        if (may_fire) {
          llmcpp::u128 a = q.fdiv_buf_in1;
          llmcpp::u128 b = q.fdiv_buf_sqrt ? q.fdiv_buf_in1 : q.fdiv_buf_in2;
          uint32_t ea = (uint32_t)((uint64_t)(a >> 61) & 7u);
          uint32_t eb = (uint32_t)((uint64_t)(b >> 61) & 7u);
          bool sp_a = (ea == 0u || ea >= 6u);
          bool sp_b = (eb == 0u || eb >= 6u);
          bool neg_b = ((uint64_t)(b >> 64) & 1u) != 0;
          bool normal_case = q.fdiv_buf_sqrt ? (!sp_b && !neg_b) : (!sp_a && !sp_b);
          d.fdiv_cnt = normal_case ? (q.fdiv_buf_sqrt ? 26u : 18u) : 1u;
          uint64_t af = hardfloat_rec65_to_f64(a);
          uint64_t bf = hardfloat_rec65_to_f64(b);
          llmcpp_fp::Res64 r = q.fdiv_buf_sqrt ? llmcpp_fp::f64_sqrt(af, q.fdiv_buf_rm)
                                               : llmcpp_fp::f64_div(af, bf, q.fdiv_buf_rm);
          llmcpp::u128 out_rec = llmcpp_fp::f64_to_rec65(r.v);
          int16_t cur_sexp = q.fdiv_last_sexp;
          uint8_t cur_ediv = q.fdiv_last_e_div;
          uint64_t cur_sig56 = q.fdiv_last_sig56;
          if (normal_case) {
            uint32_t a_exp = (uint32_t)((uint64_t)(a >> 52) & 0xFFFu);
            uint32_t b_exp = (uint32_t)((uint64_t)(b >> 52) & 0xFFFu);
            if (q.fdiv_buf_sqrt) {
              cur_sexp = (int16_t)b_exp;
              cur_ediv = 0u;
            } else {
              int32_t q_exp = (int32_t)a_exp + (0x7FF - (int32_t)b_exp);
              int32_t q_clamped = (q_exp > 0xDFF) ? (0xC00 | (q_exp & 0x1FF)) : (q_exp & 0x1FFF);
              if (q_clamped & 0x1000) q_clamped -= 0x2000;
              cur_sexp = (int16_t)q_clamped;
              cur_ediv = (((uint64_t)a & 0xFFFFFFFFFFFFFULL) < ((uint64_t)b & 0xFFFFFFFFFFFFFULL)) ? 1u : 0u;
            }
            cur_sig56 = (1ULL << 54) | (((uint64_t)out_rec & 0xFFFFFFFFFFFFFULL) << 2) | (r.flags & 1u);
            d.fdiv_last_sexp = cur_sexp;
            d.fdiv_last_e_div = cur_ediv;
            d.fdiv_last_sig56 = cur_sig56;
          }
          uint32_t top3 = (uint32_t)((uint64_t)(out_rec >> 61) & 7u);
          if (top3 == 0u || top3 == 6u || top3 == 7u) {
            int32_t raw_s_exp = q.fdiv_buf_sqrt ? (((int32_t)cur_sexp >> 1) + 0x400)
                                                : (cur_ediv ? (int32_t)cur_sexp : ((int32_t)cur_sexp + 1));
            SpecialRound sp = round_d_special_53(raw_s_exp, cur_sig56, false, q.fdiv_buf_rm, ((uint64_t)(out_rec >> 64) & 1u) != 0u);
            out_rec = (out_rec & ~(llmcpp::u128(0x1FFu) << 52)) | (llmcpp::u128(sp.s_exp & 0x1FFu) << 52);
            if (top3 == 6u) out_rec = (out_rec & ~llmcpp::u128(0xFFFFFFFFFFFFFULL)) | llmcpp::u128(sp.fract);
          }
          d.fdiv_res_data = sanitize_nan_d(out_rec);
          d.fdiv_res_flags = r.flags;
        } else if (q.fdiv_cnt > 0u) {
          d.fdiv_cnt = (uint8_t)(q.fdiv_cnt - 1u);
        }
      }

      if (may_fire) {
        d.fdiv_run_is_d = q.fdiv_buf_is_d;
        d.fdiv_run_rm = q.fdiv_buf_rm;
        d.fdiv_run_uop = q.fdiv_buf_uop;
        d.fdiv_run_uop.br_mask = new_br_mask(resolve, q.fdiv_buf_uop.br_mask);
        d.fdiv_run_killed = (is_killed(mispredict, q.fdiv_buf_uop.br_mask) || kill) ? 1 : 0;
      } else {
        uint8_t nk = (q.fdiv_run_killed || is_killed(mispredict, q.fdiv_run_uop.br_mask) || kill) ? 1 : 0;
        if (nk != q.fdiv_run_killed) d.fdiv_run_killed = nk;
        uint16_t nm = new_br_mask(resolve, q.fdiv_run_uop.br_mask);
        if (nm != q.fdiv_run_uop.br_mask) d.fdiv_run_uop.br_mask = nm;
      }

      // Output buffer
      if (reset) {
        if (q.fdiv_out_val) d.fdiv_out_val = 0;
      } else {
        uint8_t next_out_val = div_done
            ? ((!q.fdiv_run_killed && !is_killed(mispredict, q.fdiv_run_uop.br_mask) && !kill) ? 1 : 0)
            : ((fdiv_resp_ready || is_killed(mispredict, q.fdiv_out_uop.br_mask) || kill) ? 0 : q.fdiv_out_val);
        if (next_out_val != q.fdiv_out_val) d.fdiv_out_val = next_out_val;
      }
      if (div_done) {
        d.fdiv_out_uop = q.fdiv_run_uop;
        d.fdiv_out_uop.br_mask = new_br_mask(resolve, q.fdiv_run_uop.br_mask);
        d.fdiv_out_wdata = q.fdiv_res_data;
        d.fdiv_out_flags = q.fdiv_res_flags;
      } else {
        uint16_t nm = new_br_mask(resolve, q.fdiv_out_uop.br_mask);
        if (nm != q.fdiv_out_uop.br_mask) d.fdiv_out_uop.br_mask = nm;
      }
      if (may_fire || div_done) {
        llmcpp::u128 next_wdata = div_done ? q.fdiv_res_data : q.fdiv_out_wdata;
        uint8_t next_rm = may_fire ? q.fdiv_buf_rm : q.fdiv_run_rm;
        Q::FpRes64 dv = downvert_d2s(next_wdata, next_rm);
        d.fdiv_down_data = dv.data;
        d.fdiv_down_flags = dv.exc;
      }
    }

    // 4. Write Port #1 queues: queue (in 0) and fp_sdq (in 1) via Arbiter2 (execution-unit.scala:364)
    const bool q_deq_ready = (in.io_ll_iresp_ready != 0);
    const bool sdq_deq_ready = (t.q_deq_valid == 0) && (in.io_ll_iresp_ready != 0);
    update_bkq<Q::kQueueEntries>(
        reset, kill, mispredict, resolve,
        t.q_enq_valid != 0, t.fpu_resp_uop, t.fpu_resp_data, q_deq_ready,
        q.q_valids, q.q_enq_ptr, q.q_deq_ptr, q.q_maybe_full, q.q_uops,
        d.q_valids, d.q_enq_ptr, d.q_deq_ptr, d.q_maybe_full, d.q_uops, d.q_data);

    Q::UopInfo sdq_enq_uop = load_req_uop(in);
    update_bkq<Q::kSdqEntries>(
        reset, kill, mispredict, resolve,
        t.sdq_enq_valid != 0, sdq_enq_uop, llmcpp::u128(t.sdq_enq_data), sdq_deq_ready,
        q.sdq_valids, q.sdq_enq_ptr, q.sdq_deq_ptr, q.sdq_maybe_full, q.sdq_uops,
        d.sdq_valids, d.sdq_enq_ptr, d.sdq_deq_ptr, d.sdq_maybe_full, d.sdq_uops, d.sdq_data);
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
