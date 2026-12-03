// ALUExeUnit_1 model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module ALUExeUnit_1, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/ALUExeUnit_1_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/ALUExeUnit_1_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/ALUExeUnit_1_io.h"
struct ALUExeUnit_1 {
  using In = ALUExeUnit_1_In; using Out = ALUExeUnit_1_Out; using Care = ALUExeUnit_1_Care; using Out_S = ALUExeUnit_1_Out_S;
  using In_0 = ALUExeUnit_1_In_0; using Out_0 = ALUExeUnit_1_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      static constexpr int kAluStages = boom_cfg::kImulLatency;
      static constexpr int kMulStages = boom_cfg::kImulLatency;
      static constexpr int kIfpuLatency = boom_cfg::kIntToFpLatency;
      static constexpr int kQueueEntries = boom_cfg::kIntToFpLatency + 10;

      // Compact pipeline uop for ALUUnit and PipelinedMulUnit (execution-unit.scala / functional-unit.scala)
      struct IntPipeUop {
        uint16_t br_mask{};     // 12 bits
        uint8_t rob_idx{};      // 6 bits
        uint8_t pdst{};         // 7 bits
        uint8_t bypassable{};   // 1 bit
        uint8_t is_amo{};       // 1 bit
        uint8_t uses_stq{};     // 1 bit
        uint8_t dst_rtype{};    // 2 bits
      };

      // Compact pipeline uop for IntToFPUnit and BranchKillableQueue_3
      struct IfpuPipeUop {
        uint16_t br_mask{};     // 12 bits
        uint8_t uopc{};         // 7 bits
        uint8_t rob_idx{};      // 6 bits
        uint8_t stq_idx{};      // 4 bits
        uint8_t pdst{};         // 7 bits
        uint8_t is_amo{};       // 1 bit
        uint8_t uses_stq{};     // 1 bit
        uint8_t dst_rtype{};    // 2 bits
        uint8_t fp_val{};       // 1 bit
      };

      // Payload stored in BranchKillableQueue_3 ram_12x78
      struct QueueRamEntry {
        llmcpp::u128 data{};    // 65 bits
        uint8_t fflags_valid{}; // 1 bit
        uint8_t fflags_rob{};   // 6 bits
        uint8_t fflags_flags{}; // 5 bits
      };

      // ALUUnit (numStages = kImulLatency, numBypassStages = kImulLatency)
      boom_cfg::uint_for_t<kAluStages> alu_r_valids{};
      boom_cfg::uint_for_t<kAluStages - 1> alu_r_val{};
      llmcpp::DArr<uint64_t, kAluStages> alu_r_data;
      llmcpp::DArr<IntPipeUop, kAluStages> alu_r_uops;

      // PipelinedMulUnit + PipelinedMultiplier (numStages = kImulLatency)
      boom_cfg::uint_for_t<kMulStages> mul_r_valids{};
      llmcpp::DArr<IntPipeUop, kMulStages> mul_r_uops;
      uint8_t mul_in_v{};
      uint8_t mul_in_fn{};
      uint8_t mul_in_dw{};
      uint64_t mul_in_in1{};
      uint64_t mul_in_in2{};
      boom_cfg::uint_for_t<(kMulStages > 2 ? kMulStages - 2 : 1)> mul_pipe_v{};
      llmcpp::DArr<uint64_t, kMulStages - 1> mul_pipe_data;

      // IntToFPUnit + IntToFP (latency = kIntToFpLatency)
      boom_cfg::uint_for_t<kIfpuLatency> ifpu_r_valids{};
      llmcpp::DArr<IfpuPipeUop, kIfpuLatency> ifpu_r_uops;
      uint8_t ifpu_in_v{};
      uint8_t ifpu_in_tag{};        // typeTagIn[0]: 0=S, 1=D
      uint8_t ifpu_in_wflags{};
      uint8_t ifpu_in_rm{};
      uint8_t ifpu_in_typ{};
      uint64_t ifpu_in_in1{};
      uint8_t ifpu_out_double_0{};
      uint8_t ifpu_out_double_1{};
      uint8_t ifpu_out_v{};
      llmcpp::u128 ifpu_out_data{}; // 65 bits
      uint8_t ifpu_out_exc{};       // 5 bits

      // BranchKillableQueue_3 (entries = kIntToFpLatency + 10, flow = true)
      llmcpp::DArr<QueueRamEntry, kQueueEntries> q_ram;
      llmcpp::DArr<IfpuPipeUop, kQueueEntries> q_uops;
      boom_cfg::uint_for_t<kQueueEntries> q_valids{};
      uint8_t q_enq_ptr{};
      uint8_t q_deq_ptr{};
      uint8_t q_maybe_full{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool q_empty{};
      bool q_full{};
      llmcpp::u128 ifpu_resp_data{};
      bool alu_req_valid{};
      bool mul_req_valid{};
      bool ifpu_req_valid{};
      uint64_t alu_out{};
      bool ifpu_resp_valid{};
      uint16_t ifpu_resp_br_mask{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models ALUExeUnit (execution-unit.scala:147) with hasAlu=true, hasJmpUnit=true, hasMul=true, hasIfpu=true,
    // including ALUUnit + RocketALU, PipelinedMulUnit + PipelinedMultiplier, IntToFPUnit + UOPCodeFPUDecoder + IntToFP,
    // and BranchKillableQueue_3 (flow=true).
    // - ph_state: drives registered bypass stages 1/2, io_fu_types, and state-only ll_fresp payload fields.
    // - ph_0: evaluates ALU/branch resolution (bypass_0, brinfo), iresp arbitration (ALU vs Mul), and ll_fresp valid/br_mask.
    // - ph_next: advances ALU, Mul, IntToFP pipelines and BranchKillableQueue_3 state.

    // FUConstants (functional-unit.scala:35)
    static constexpr uint16_t kFU_ALU = 1u;
    static constexpr uint16_t kFU_JMP = 2u;
    static constexpr uint16_t kFU_MUL = 8u;
    static constexpr uint16_t kFU_CSR = 32u;
    static constexpr uint16_t kFU_I2F = 256u;

    // RocketALU function codes (ALU.scala:13)
    static constexpr uint8_t kFN_ADD  = 0u;
    static constexpr uint8_t kFN_SL   = 1u;
    static constexpr uint8_t kFN_XOR  = 4u;
    static constexpr uint8_t kFN_SR   = 5u;
    static constexpr uint8_t kFN_OR   = 6u;
    static constexpr uint8_t kFN_AND  = 7u;
    static constexpr uint8_t kFN_SUB  = 10u;
    static constexpr uint8_t kFN_SRA  = 11u;
    static constexpr uint8_t kFN_SLT  = 12u;
    static constexpr uint8_t kFN_SGEU = 15u;
    static constexpr uint8_t kFN_BEXT = 19u;
    static constexpr uint8_t kFN_ANDN = 24u;
    static constexpr uint8_t kFN_ORN  = 25u;
    static constexpr uint8_t kFN_XNOR = 26u;

    // Address / frontend constants derived from boom_cfg (parameters.scala)
    static constexpr int kVAddrBits = 12 + 9 * boom_cfg::kPgLevels;
    static constexpr int kVAddrBitsExtended = kVAddrBits + 1;
    static constexpr int kIcBlockOffsetBits = 6;  // icBlockBytes = 64
    static constexpr uint16_t kBrMaskAll = (uint16_t)chisel::low_mask(boom_cfg::kMaxBrCount);

    // util.scala:291 ImmGen — unpack 20-bit imm_packed into 32-bit signed immediate
    LLMCPP_HELPER uint32_t imm_gen(uint32_t ip, uint8_t isel) {
      const uint32_t sign = (ip >> (boom::LONGEST_IMM_SZ - 1)) & 1u;
      const uint32_t i30_20 = (isel == boom::IS_U) ? ((ip >> 8) & 0x7FFu) : (sign ? 0x7FFu : 0u);
      const uint32_t i19_12 = (isel == boom::IS_U || isel == boom::IS_J) ? (ip & 0xFFu) : (sign ? 0xFFu : 0u);
      const uint32_t i11 = (isel == boom::IS_U) ? 0u
                         : ((isel == boom::IS_J || isel == boom::IS_B) ? ((ip >> 8) & 1u) : sign);
      const uint32_t i10_5 = (isel == boom::IS_U) ? 0u : ((ip >> 14) & 0x1Fu);
      const uint32_t i4_1  = (isel == boom::IS_U) ? 0u : ((ip >> 9) & 0x1Fu);
      const uint32_t i0    = (isel == boom::IS_S || isel == boom::IS_I) ? ((ip >> 8) & 1u) : 0u;
      return (sign << 31) | (i30_20 << 20) | (i19_12 << 12) | (i11 << 11) | (i10_5 << 6) | (i4_1 << 1) | i0;
    }

    // ALU.scala:72 RocketALU — 64/32-bit integer ALU
    LLMCPP_HELPER uint64_t rocket_alu(uint8_t dw, uint8_t fn, uint64_t in1, uint64_t in2) {
      const bool is_sub = chisel::bit(fn, 3);
      const uint64_t in2_inv = is_sub ? ~in2 : in2;
      const uint64_t adder_out = in1 + in2_inv + (is_sub ? 1ull : 0ull);

      const bool s1 = chisel::bit(in1, 63);
      const bool s2 = chisel::bit(in2, 63);
      const bool slt = (s1 == s2) ? chisel::bit(adder_out, 63) : (chisel::bit(fn, 1) ? s2 : s1);
      const bool is_cmp = (fn >= kFN_SLT && fn <= kFN_SGEU);

      const uint32_t shin_hi = dw ? (uint32_t)(in1 >> 32) : ((is_sub && chisel::bit(in1, 31)) ? 0xFFFFFFFFu : 0u);
      const uint64_t shin_r = ((uint64_t)shin_hi << 32) | (in1 & 0xFFFFFFFFull);
      const unsigned shamt = (unsigned)(dw ? (in2 & 0x3Fu) : (in2 & 0x1Fu));
      const bool sign_ext = is_sub && chisel::bit(shin_r, 63);
      const uint64_t shout_r = (shin_r >> shamt) | ((sign_ext && shamt) ? (~0ull << (64u - shamt)) : 0ull);
      const uint64_t shout_l = shin_r << shamt;

      const bool xor_en = (fn == kFN_XOR || fn == kFN_OR || fn == kFN_ORN || fn == kFN_XNOR);
      const bool and_en = (fn == kFN_OR || fn == kFN_AND || fn == kFN_ORN || fn == kFN_ANDN);
      const uint64_t logic_out = (xor_en ? (in1 ^ in2_inv) : 0ull) | (and_en ? (in1 & in2_inv) : 0ull);

      uint64_t out = 0ull;
      if (fn == kFN_ADD || fn == kFN_SUB) {
        out = adder_out;
      } else {
        const uint64_t shift_out =
            ((fn == kFN_SR || fn == kFN_SRA || fn == kFN_BEXT) ? shout_r : 0ull) |
            ((fn == kFN_SL) ? shout_l : 0ull);
        out = (is_cmp && slt ? 1ull : 0ull) | logic_out | shift_out;
      }
      return dw ? out : (uint64_t)(int64_t)(int32_t)(uint32_t)out;
    }

    // Multiplier.scala:199 PipelinedMultiplier combinational product stage
    LLMCPP_HELPER uint64_t mul_compute(uint8_t fn, uint8_t dw, uint64_t in1, uint64_t in2) {
      const uint8_t f = fn & 3u;
      const bool cmd_hi = (f != 0u);
      const bool lhs_signed = (f != 3u);
      const bool rhs_signed = ((f & 2u) == 0u);
      const llmcpp::u128 lhs = llmcpp::u128(in1)
          | ((lhs_signed && chisel::bit(in1, 63)) ? (~llmcpp::u128(0) << 64) : llmcpp::u128(0));
      const llmcpp::u128 rhs = llmcpp::u128(in2)
          | ((rhs_signed && chisel::bit(in2, 63)) ? (~llmcpp::u128(0) << 64) : llmcpp::u128(0));
      const llmcpp::u128 prod = lhs * rhs;
      if (cmd_hi) return (uint64_t)(prod >> 64);
      const uint64_t lo = (uint64_t)prod;
      return dw ? lo : (uint64_t)(int64_t)(int32_t)(uint32_t)lo;
    }

    // fpu.scala:27 UOPCodeFPUDecoder — decode typeTagIn[0], typeTagOut[0], wflags for IntToFPUnit
    struct FpuDecSigs {
      uint8_t typeTagIn{};
      uint8_t typeTagOut{};
      uint8_t wflags{};
    };
    LLMCPP_HELPER FpuDecSigs decode_fpu_uopc(uint8_t uopc) {
      switch (uopc) {
        case boom::uopFMV_W_X:  return {0u, 1u, 0u};
        case boom::uopFMV_D_X:  return {1u, 1u, 0u};
        case boom::uopFCVT_S_X: return {0u, 0u, 1u};
        case boom::uopFCVT_D_X: return {1u, 1u, 1u};
        case boom::uopFMV_X_W:  return {1u, 0u, 0u};
        case boom::uopFMV_X_D:
        case boom::uopFCLASS_D:
        case boom::uopFSGNJ_D:  return {1u, 1u, 0u};
        case boom::uopFCVT_S_D: return {1u, 0u, 1u};
        case boom::uopFCVT_D_S: return {0u, 1u, 1u};
        case boom::uopFCVT_X_S:
        case boom::uopCMPR_S:
        case boom::uopFMINMAX_S:
        case boom::uopFADD_S:
        case boom::uopFSUB_S:
        case boom::uopFMUL_S:
        case boom::uopFMADD_S:
        case boom::uopFMSUB_S:
        case boom::uopFNMADD_S:
        case boom::uopFNMSUB_S: return {0u, 0u, 1u};
        case boom::uopFCVT_X_D:
        case boom::uopCMPR_D:
        case boom::uopFMINMAX_D:
        case boom::uopFADD_D:
        case boom::uopFSUB_D:
        case boom::uopFMUL_D:
        case boom::uopFMADD_D:
        case boom::uopFMSUB_D:
        case boom::uopFNMADD_D:
        case boom::uopFNMSUB_D: return {1u, 1u, 1u};
        default:                return {0u, 0u, 0u};
      }
    }

    // FPU.scala:200,235 box(rec33, S -> D) for IntToFPUnit output NaN-boxing
    LLMCPP_HELPER llmcpp::u128 box_rec33_to_rec65(uint64_t rec33) {
      return (llmcpp::u128(0xFFFu) << 53)
           | (llmcpp::u128((rec33 >> 31) & 1u) << 52)
           | (llmcpp::u128(0xFFFFFu) << 32)
           | (llmcpp::u128((rec33 >> 32) & 1u) << 31)
           | llmcpp::u128(rec33 & 0x7FFFFFFFull);
    }

    // FPU.scala:253 recode(x, tag) — NaN-box & HardFloat recode for FMV.W.X / FMV.D.X
    // Note: HardFloat recFNFromFN leaves lower exp don't-care bits for +-0.0 (0x1CE for f64, 0x2B for f32).
    LLMCPP_HELPER llmcpp::u128 recode_to_rec65(uint64_t in1, bool is_double) {
      const uint64_t x64 = (is_double ? 0ull : 0xFFFFFFFF00000000ull) | in1;
      const llmcpp::u128 rec65 = ((x64 & 0x7FFFFFFFFFFFFFFFull) == 0ull)
          ? ((llmcpp::u128(x64 >> 63) << 64) | (llmcpp::u128(0x1CEu) << 52))
          : llmcpp_fp::f64_to_rec65(x64);
      if (((uint64_t)(rec65 >> 61) & 7u) != 7u) return rec65;
      const uint32_t x32 = (uint32_t)x64;
      const uint64_t rec33 = ((x32 & 0x7FFFFFFFu) == 0u)
          ? (((uint64_t)(x32 >> 31) << 32) | (0x2Bull << 23))
          : llmcpp_fp::f32_to_rec33(x32);
      const uint64_t frac_hi = (uint64_t)(rec65 >> 32) & 0xFFFFFull;
      const uint64_t is_box_lo = (frac_hi == 0xFFFFFull) ? 1ull : 0ull;
      return ((rec65 >> 61) << 61)
           | (llmcpp::u128(is_box_lo) << 60)
           | (llmcpp::u128((uint64_t)(rec65 >> 53) & 0x7Fu) << 53)
           | (llmcpp::u128((rec33 >> 31) & 1u) << 52)
           | (llmcpp::u128(frac_hi) << 32)
           | (llmcpp::u128((rec33 >> 32) & 1u) << 31)
           | llmcpp::u128(rec33 & 0x7FFFFFFFull);
    }

    // FPU.scala:337 IntToFP — integer-to-recoded-FP conversion using Spike SoftFloat (fp_soft.h)
    LLMCPP_HELPER void int_to_fp_exec(uint64_t in1, uint8_t typ, uint8_t rm, bool is_double, bool wflags,
                                      llmcpp::u128& out_data, uint8_t& out_exc) {
      if (!wflags) {
        out_data = recode_to_rec65(in1, is_double);
        out_exc = 0u;
        return;
      }
      if (is_double) {
        llmcpp_fp::Res64 r{};
        switch (typ & 3u) {
          case 0u: r = llmcpp_fp::i32_to_f64((int32_t)(uint32_t)in1, rm); break;
          case 1u: r = llmcpp_fp::ui32_to_f64((uint32_t)in1, rm); break;
          case 2u: r = llmcpp_fp::i64_to_f64((int64_t)in1, rm); break;
          default: r = llmcpp_fp::ui64_to_f64(in1, rm); break;
        }
        out_data = llmcpp_fp::f64_to_rec65(r.v);
        out_exc = r.flags;
      } else {
        llmcpp_fp::Res32 r{};
        switch (typ & 3u) {
          case 0u: r = llmcpp_fp::i32_to_f32((int32_t)(uint32_t)in1, rm); break;
          case 1u: r = llmcpp_fp::ui32_to_f32((uint32_t)in1, rm); break;
          case 2u: r = llmcpp_fp::i64_to_f32((int64_t)in1, rm); break;
          default: r = llmcpp_fp::ui64_to_f32(in1, rm); break;
        }
        out_data = llmcpp::u128(llmcpp_fp::f32_to_rec33(r.v));
        out_exc = r.flags;
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 22 outputs:
    //   io_bypass_1_bits_data io_bypass_1_bits_uop_dst_rtype io_bypass_1_bits_uop_pdst io_bypass_1_valid
    //   io_bypass_2_bits_data io_bypass_2_bits_uop_dst_rtype io_bypass_2_bits_uop_pdst io_bypass_2_valid io_fu_types
    //   io_ll_fresp_bits_data io_ll_fresp_bits_fflags_bits_flags io_ll_fresp_bits_fflags_bits_uop_rob_idx
    //   io_ll_fresp_bits_fflags_valid io_ll_fresp_bits_predicated io_ll_fresp_bits_uop_dst_rtype
    //   io_ll_fresp_bits_uop_fp_val io_ll_fresp_bits_uop_is_amo io_ll_fresp_bits_uop_pdst
    //   io_ll_fresp_bits_uop_rob_idx io_ll_fresp_bits_uop_stq_idx io_ll_fresp_bits_uop_uopc
    //   io_ll_fresp_bits_uop_uses_stq
    // ALUUnit bypass stages 1 & 2 (functional-unit.scala:405)
    out.io_bypass_1_valid = chisel::bit(q.alu_r_val, 0);
    out.io_bypass_1_bits_uop_pdst = q.alu_r_uops[0].pdst;
    out.io_bypass_1_bits_uop_dst_rtype = q.alu_r_uops[0].dst_rtype;
    out.io_bypass_1_bits_data = llmcpp::u128(q.alu_r_data[0]);

    out.io_bypass_2_valid = chisel::bit(q.alu_r_val, 1);
    out.io_bypass_2_bits_uop_pdst = q.alu_r_uops[1].pdst;
    out.io_bypass_2_bits_uop_dst_rtype = q.alu_r_uops[1].dst_rtype;
    out.io_bypass_2_bits_data = llmcpp::u128(q.alu_r_data[1]);

    // BranchKillableQueue_3 status & io_fu_types (execution-unit.scala:191, util.scala:409)
    const bool ptr_match = (q.q_enq_ptr == q.q_deq_ptr);
    t.q_empty = ptr_match && !q.q_maybe_full;
    t.q_full = ptr_match && (q.q_maybe_full != 0);
    out.io_fu_types = (uint16_t)(kFU_ALU | kFU_JMP | kFU_MUL | (t.q_empty ? kFU_I2F : 0u));

    // IntToFPUnit boxed response data (functional-unit.scala:544)
    t.ifpu_resp_data = q.ifpu_out_double_1
        ? q.ifpu_out_data
        : box_rec33_to_rec65((uint64_t)q.ifpu_out_data);

    // BranchKillableQueue_3 flow output payload (util.scala:443)
    const Q::IfpuPipeUop& fresp_uop = t.q_empty
        ? q.ifpu_r_uops[Q::kIfpuLatency - 1]
        : q.q_uops[q.q_deq_ptr];
    out.io_ll_fresp_bits_uop_uopc = fresp_uop.uopc;
    out.io_ll_fresp_bits_uop_rob_idx = fresp_uop.rob_idx;
    out.io_ll_fresp_bits_uop_stq_idx = fresp_uop.stq_idx;
    out.io_ll_fresp_bits_uop_pdst = fresp_uop.pdst;
    out.io_ll_fresp_bits_uop_is_amo = fresp_uop.is_amo;
    out.io_ll_fresp_bits_uop_uses_stq = fresp_uop.uses_stq;
    out.io_ll_fresp_bits_uop_dst_rtype = fresp_uop.dst_rtype;
    out.io_ll_fresp_bits_uop_fp_val = fresp_uop.fp_val;
    out.io_ll_fresp_bits_predicated = 0u;  // IntToFPUnit predicated is always false

    if (t.q_empty) {
      out.io_ll_fresp_bits_data = t.ifpu_resp_data;
      out.io_ll_fresp_bits_fflags_valid = q.ifpu_out_v;
      out.io_ll_fresp_bits_fflags_bits_uop_rob_idx = q.ifpu_r_uops[Q::kIfpuLatency - 1].rob_idx;
      out.io_ll_fresp_bits_fflags_bits_flags = q.ifpu_out_exc;
    } else {
      const Q::QueueRamEntry& er = q.q_ram[q.q_deq_ptr];
      out.io_ll_fresp_bits_data = er.data;
      out.io_ll_fresp_bits_fflags_valid = er.fflags_valid;
      out.io_ll_fresp_bits_fflags_bits_uop_rob_idx = er.fflags_rob;
      out.io_ll_fresp_bits_fflags_bits_flags = er.fflags_flags;
    }
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 30 outputs:
    //   io_brinfo_cfi_type io_brinfo_jalr_target io_brinfo_mispredict io_brinfo_pc_sel io_brinfo_taken
    //   io_brinfo_target_offset io_brinfo_uop_br_mask io_brinfo_uop_br_tag io_brinfo_uop_edge_inst
    //   io_brinfo_uop_ftq_idx io_brinfo_uop_is_rvc io_brinfo_uop_ldq_idx io_brinfo_uop_pc_lob io_brinfo_uop_rob_idx
    //   io_brinfo_uop_stq_idx io_brinfo_valid io_bypass_0_bits_data io_bypass_0_bits_uop_dst_rtype
    //   io_bypass_0_bits_uop_pdst io_bypass_0_valid io_iresp_bits_data io_iresp_bits_uop_bypassable
    //   io_iresp_bits_uop_dst_rtype io_iresp_bits_uop_is_amo io_iresp_bits_uop_pdst io_iresp_bits_uop_rob_idx
    //   io_iresp_bits_uop_uses_stq io_iresp_valid io_ll_fresp_bits_uop_br_mask io_ll_fresp_valid
    //   inputs that become readable at this phase (91):
    //     io_brupdate_b1_mispredict_mask io_brupdate_b1_resolve_mask io_fcsr_rm io_get_ftq_pc_entry_cfi_idx_bits
    //     io_get_ftq_pc_entry_cfi_idx_valid io_get_ftq_pc_entry_start_bank io_get_ftq_pc_next_pc
    //     io_get_ftq_pc_next_val io_get_ftq_pc_pc io_req_bits_kill io_req_bits_rs1_data io_req_bits_rs2_data
    //     io_req_bits_uop_bp_debug_if io_req_bits_uop_bp_xcpt_if io_req_bits_uop_br_mask io_req_bits_uop_br_tag
    //     io_req_bits_uop_bypassable io_req_bits_uop_csr_addr io_req_bits_uop_ctrl_br_type
    //     io_req_bits_uop_ctrl_csr_cmd io_req_bits_uop_ctrl_fcn_dw io_req_bits_uop_ctrl_imm_sel
    //     io_req_bits_uop_ctrl_is_load io_req_bits_uop_ctrl_is_sta io_req_bits_uop_ctrl_is_std
    //     io_req_bits_uop_ctrl_op1_sel io_req_bits_uop_ctrl_op2_sel io_req_bits_uop_ctrl_op_fcn
    //     io_req_bits_uop_debug_fsrc io_req_bits_uop_debug_inst io_req_bits_uop_debug_pc io_req_bits_uop_debug_tsrc
    //     io_req_bits_uop_dst_rtype io_req_bits_uop_edge_inst io_req_bits_uop_exc_cause io_req_bits_uop_exception
    //     io_req_bits_uop_flush_on_commit io_req_bits_uop_fp_single io_req_bits_uop_fp_val io_req_bits_uop_frs3_en
    //     io_req_bits_uop_ftq_idx io_req_bits_uop_fu_code io_req_bits_uop_imm_packed io_req_bits_uop_inst
    //     io_req_bits_uop_iq_type io_req_bits_uop_is_amo io_req_bits_uop_is_br io_req_bits_uop_is_fence
    //     io_req_bits_uop_is_fencei io_req_bits_uop_is_jal io_req_bits_uop_is_jalr io_req_bits_uop_is_rvc
    //     io_req_bits_uop_is_sfb io_req_bits_uop_is_sys_pc2epc io_req_bits_uop_is_unique io_req_bits_uop_iw_state
    //     io_req_bits_uop_ldq_idx io_req_bits_uop_ldst io_req_bits_uop_ldst_is_rs1 io_req_bits_uop_ldst_val
    //     io_req_bits_uop_lrs1 io_req_bits_uop_lrs1_rtype io_req_bits_uop_lrs2 io_req_bits_uop_lrs2_rtype
    //     io_req_bits_uop_lrs3 io_req_bits_uop_mem_cmd io_req_bits_uop_mem_signed io_req_bits_uop_mem_size
    //     io_req_bits_uop_pc_lob io_req_bits_uop_pdst io_req_bits_uop_ppred io_req_bits_uop_ppred_busy
    //     io_req_bits_uop_prs1 io_req_bits_uop_prs1_busy io_req_bits_uop_prs2 io_req_bits_uop_prs2_busy
    //     io_req_bits_uop_prs3 io_req_bits_uop_prs3_busy io_req_bits_uop_rob_idx io_req_bits_uop_rxq_idx
    //     io_req_bits_uop_stale_pdst io_req_bits_uop_stq_idx io_req_bits_uop_taken io_req_bits_uop_uopc
    //     io_req_bits_uop_uses_ldq io_req_bits_uop_uses_stq io_req_bits_uop_xcpt_ae_if io_req_bits_uop_xcpt_ma_if
    //     io_req_bits_uop_xcpt_pf_if io_req_valid reset
    // Request routing (execution-unit.scala:205,253,266)
    const uint16_t fu_code = in.io_req_bits_uop_fu_code;
    const bool req_v = (in.io_req_valid != 0);
    t.alu_req_valid = req_v && (fu_code == kFU_ALU || fu_code == kFU_JMP ||
                                (fu_code == kFU_CSR && in.io_req_bits_uop_uopc != boom::uopROCC));
    t.mul_req_valid = req_v && ((fu_code & kFU_MUL) != 0);
    t.ifpu_req_valid = req_v && ((fu_code & kFU_I2F) != 0);

    // ALUUnit operand selection & RocketALU (functional-unit.scala:255)
    const uint64_t rs1 = (uint64_t)in.io_req_bits_rs1_data;
    const uint64_t rs2 = (uint64_t)in.io_req_bits_rs2_data;
    const uint32_t imm32 = imm_gen(in.io_req_bits_uop_imm_packed, in.io_req_bits_uop_ctrl_imm_sel);
    const uint64_t imm64 = (uint64_t)(int64_t)(int32_t)imm32;

    const uint64_t block_pc = in.io_get_ftq_pc_pc & ~chisel::low_mask(kIcBlockOffsetBits);
    const uint64_t uop_pc = ((block_pc | (uint64_t)in.io_req_bits_uop_pc_lob) -
                             (in.io_req_bits_uop_edge_inst ? 2ull : 0ull)) & chisel::low_mask(kVAddrBitsExtended);
    const uint64_t uop_pc_sext = chisel::bit(uop_pc, kVAddrBitsExtended - 1)
        ? (uop_pc | ~chisel::low_mask(kVAddrBitsExtended)) : uop_pc;

    const uint8_t op1_sel = in.io_req_bits_uop_ctrl_op1_sel;
    const uint64_t op1_data = (op1_sel == boom::OP1_RS1) ? rs1
                            : ((op1_sel == boom::OP1_PC) ? uop_pc_sext : 0ull);
    const uint8_t op2_sel = in.io_req_bits_uop_ctrl_op2_sel;
    const uint64_t op2_data = (op2_sel == boom::OP2_IMM) ? imm64
                            : (op2_sel == boom::OP2_IMMC) ? (uint64_t)(in.io_req_bits_uop_prs1 & 0x1Fu)
                            : (op2_sel == boom::OP2_RS2) ? rs2
                            : (op2_sel == boom::OP2_NEXT) ? (in.io_req_bits_uop_is_rvc ? 2ull : 4ull)
                            : 0ull;

    const uint64_t r_alu_out = rocket_alu(in.io_req_bits_uop_ctrl_fcn_dw,
                                          in.io_req_bits_uop_ctrl_op_fcn, op1_data, op2_data);
    t.alu_out = (in.io_req_bits_uop_uopc == boom::uopMOV) ? rs2 : r_alu_out;

    // ALUUnit bypass stage 0 (functional-unit.scala:402)
    out.io_bypass_0_valid = t.alu_req_valid ? 1u : 0u;
    out.io_bypass_0_bits_uop_pdst = in.io_req_bits_uop_pdst;
    out.io_bypass_0_bits_uop_dst_rtype = in.io_req_bits_uop_dst_rtype;
    out.io_bypass_0_bits_data = llmcpp::u128(t.alu_out);

    // ALUUnit branch resolution (functional-unit.scala:295)
    const bool br_eq = (rs1 == rs2);
    const bool br_ltu = (rs1 < rs2);
    const bool br_lt = ((int64_t)rs1 < (int64_t)rs2);
    uint8_t pc_sel = boom::PC_PLUS4;
    switch (in.io_req_bits_uop_ctrl_br_type) {
      case boom::BR_NE:  pc_sel = !br_eq ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_EQ:  pc_sel = br_eq  ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_GE:  pc_sel = !br_lt ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_GEU: pc_sel = !br_ltu ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_LT:  pc_sel = br_lt  ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_LTU: pc_sel = br_ltu ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_J:   pc_sel = boom::PC_BRJMP; break;
      case boom::BR_JR:  pc_sel = boom::PC_JALR; break;
      default:           pc_sel = boom::PC_PLUS4; break;
    }

    const uint16_t misp_mask = in.io_brupdate_b1_mispredict_mask;
    const uint16_t res_mask = in.io_brupdate_b1_resolve_mask;
    const bool killed = (in.io_req_bits_kill != 0) || ((misp_mask & in.io_req_bits_uop_br_mask) != 0);
    const bool is_br = t.alu_req_valid && !killed && in.io_req_bits_uop_is_br && !in.io_req_bits_uop_is_sfb;
    const bool is_jalr = t.alu_req_valid && !killed && in.io_req_bits_uop_is_jalr;
    const bool brinfo_valid = is_br || is_jalr;
    const bool is_taken = t.alu_req_valid && !killed &&
                          (in.io_req_bits_uop_is_br || in.io_req_bits_uop_is_jalr || in.io_req_bits_uop_is_jal) &&
                          (pc_sel != boom::PC_PLUS4);

    // JALR target & virtual address encoding (functional-unit.scala:348)
    const uint32_t target_offset = imm32 & 0x1FFFFFu;
    const uint64_t target_offset_sext = (uint64_t)((int64_t)((uint64_t)target_offset << 43) >> 43);
    const uint64_t jalr_xlen = rs1 + target_offset_sext;
    const uint64_t jalr_hi = jalr_xlen >> kVAddrBits;
    const bool va_canon = (jalr_hi == 0ull) || (jalr_hi == chisel::low_mask(64 - kVAddrBits));
    const uint64_t jalr_msb = va_canon ? (chisel::bit(jalr_xlen, kVAddrBits) ? 1ull : 0ull)
                                       : (chisel::bit(jalr_xlen, kVAddrBits - 1) ? 0ull : 1ull);
    const uint64_t jalr_target = (jalr_msb << kVAddrBits) | (jalr_xlen & (chisel::low_mask(kVAddrBits) & ~1ull));

    const uint8_t cfi_idx = (uint8_t)((in.io_req_bits_uop_pc_lob >> 1) &
                                      chisel::low_mask(chisel::log2ceil(boom_cfg::kFetchWidth)));
    bool mispredict = false;
    if (pc_sel == boom::PC_JALR) {
      mispredict = !in.io_get_ftq_pc_next_val ||
                   (in.io_get_ftq_pc_next_pc != jalr_target) ||
                   !in.io_get_ftq_pc_entry_cfi_idx_valid ||
                   (in.io_get_ftq_pc_entry_cfi_idx_bits != cfi_idx);
    } else if (brinfo_valid) {
      mispredict = (pc_sel == boom::PC_BRJMP) ? !in.io_req_bits_uop_taken : (in.io_req_bits_uop_taken != 0);
    }

    out.io_brinfo_valid = brinfo_valid ? 1u : 0u;
    out.io_brinfo_mispredict = mispredict ? 1u : 0u;
    out.io_brinfo_taken = is_taken ? 1u : 0u;
    out.io_brinfo_cfi_type = is_jalr ? boom::CFI_JALR : (is_br ? boom::CFI_BR : boom::CFI_X);
    out.io_brinfo_pc_sel = pc_sel;
    out.io_brinfo_jalr_target = jalr_target;
    out.io_brinfo_target_offset = target_offset;
    out.io_brinfo_uop_is_rvc = in.io_req_bits_uop_is_rvc;
    out.io_brinfo_uop_br_mask = in.io_req_bits_uop_br_mask;
    out.io_brinfo_uop_br_tag = in.io_req_bits_uop_br_tag;
    out.io_brinfo_uop_ftq_idx = in.io_req_bits_uop_ftq_idx;
    out.io_brinfo_uop_edge_inst = in.io_req_bits_uop_edge_inst;
    out.io_brinfo_uop_pc_lob = in.io_req_bits_uop_pc_lob;
    out.io_brinfo_uop_rob_idx = in.io_req_bits_uop_rob_idx;
    out.io_brinfo_uop_ldq_idx = in.io_req_bits_uop_ldq_idx;
    out.io_brinfo_uop_stq_idx = in.io_req_bits_uop_stq_idx;

    // Integer writeback port #0 arbitration: ALUUnit over PipelinedMulUnit (execution-unit.scala:322)
    const Q::IntPipeUop& alu_last_uop = q.alu_r_uops[Q::kAluStages - 1];
    const Q::IntPipeUop& mul_last_uop = q.mul_r_uops[Q::kMulStages - 1];
    const bool alu_resp_valid = chisel::bit(q.alu_r_valids, Q::kAluStages - 1) &&
                                ((misp_mask & alu_last_uop.br_mask) == 0);
    const bool mul_resp_valid = chisel::bit(q.mul_r_valids, Q::kMulStages - 1) &&
                                ((misp_mask & mul_last_uop.br_mask) == 0);
    const Q::IntPipeUop& iresp_uop = alu_resp_valid ? alu_last_uop : mul_last_uop;

    out.io_iresp_valid = (alu_resp_valid || mul_resp_valid) ? 1u : 0u;
    out.io_iresp_bits_uop_rob_idx = iresp_uop.rob_idx;
    out.io_iresp_bits_uop_pdst = iresp_uop.pdst;
    out.io_iresp_bits_uop_bypassable = iresp_uop.bypassable;
    out.io_iresp_bits_uop_is_amo = iresp_uop.is_amo;
    out.io_iresp_bits_uop_uses_stq = iresp_uop.uses_stq;
    out.io_iresp_bits_uop_dst_rtype = iresp_uop.dst_rtype;
    out.io_iresp_bits_data = llmcpp::u128(alu_resp_valid ? q.alu_r_data[Q::kAluStages - 1]
                                                         : q.mul_pipe_data[Q::kMulStages - 2]);

    // IntToFPUnit response & BranchKillableQueue_3 valid / br_mask (util.scala:443)
    const Q::IfpuPipeUop& ifpu_last_uop = q.ifpu_r_uops[Q::kIfpuLatency - 1];
    t.ifpu_resp_valid = chisel::bit(q.ifpu_r_valids, Q::kIfpuLatency - 1) &&
                        ((misp_mask & ifpu_last_uop.br_mask) == 0);
    t.ifpu_resp_br_mask = (uint16_t)(ifpu_last_uop.br_mask & ~res_mask & kBrMaskAll);

    if (t.q_empty) {
      out.io_ll_fresp_valid = t.ifpu_resp_valid ? 1u : 0u;
      out.io_ll_fresp_bits_uop_br_mask = t.ifpu_resp_br_mask;
    } else {
      const uint16_t head_br_mask = q.q_uops[q.q_deq_ptr].br_mask;
      const bool head_valid = chisel::bit(q.q_valids, q.q_deq_ptr);
      out.io_ll_fresp_valid = (head_valid && ((misp_mask & head_br_mask) == 0) && !in.io_req_bits_kill) ? 1u : 0u;
      out.io_ll_fresp_bits_uop_br_mask = (uint16_t)(head_br_mask & ~res_mask & kBrMaskAll);
    }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const uint16_t misp_mask = in.io_brupdate_b1_mispredict_mask;
    const uint16_t res_mask = in.io_brupdate_b1_resolve_mask;
    const bool kill = (in.io_req_bits_kill != 0);
    const bool req_not_killed = ((misp_mask & in.io_req_bits_uop_br_mask) == 0) && !kill;

    Q::IntPipeUop in_int_uop{};
    in_int_uop.br_mask = (uint16_t)(in.io_req_bits_uop_br_mask & ~res_mask & kBrMaskAll);
    in_int_uop.rob_idx = in.io_req_bits_uop_rob_idx;
    in_int_uop.pdst = in.io_req_bits_uop_pdst;
    in_int_uop.bypassable = in.io_req_bits_uop_bypassable;
    in_int_uop.is_amo = in.io_req_bits_uop_is_amo;
    in_int_uop.uses_stq = in.io_req_bits_uop_uses_stq;
    in_int_uop.dst_rtype = in.io_req_bits_uop_dst_rtype;

    // 1. ALUUnit pipeline advance (functional-unit.scala:192,386)
    if (in.reset) {
      d.alu_r_valids = 0u;
      d.alu_r_val = 0u;
    } else {
      boom_cfg::uint_for_t<Q::kAluStages> next_alu_valids = 0u;
      if (t.alu_req_valid && req_not_killed) next_alu_valids |= 1u;
      for (int i = 1; i < Q::kAluStages; i++) {
        if (chisel::bit(q.alu_r_valids, i - 1) && ((misp_mask & q.alu_r_uops[i - 1].br_mask) == 0) && !kill) {
          next_alu_valids |= (boom_cfg::uint_for_t<Q::kAluStages>)chisel::onehot(i);
        }
      }
      d.alu_r_valids = next_alu_valids;
      d.alu_r_val = (boom_cfg::uint_for_t<Q::kAluStages - 1>)(
          ((q.alu_r_val << 1) | (t.alu_req_valid ? 1u : 0u)) & chisel::low_mask(Q::kAluStages - 1));
    }
    d.alu_r_data.at(0) = t.alu_out;
    d.alu_r_uops.at(0) = in_int_uop;
    for (int i = 1; i < Q::kAluStages; i++) {
      d.alu_r_data.at(i) = q.alu_r_data[i - 1];
      Q::IntPipeUop u = q.alu_r_uops[i - 1];
      u.br_mask = (uint16_t)(u.br_mask & ~res_mask & kBrMaskAll);
      d.alu_r_uops.at(i) = u;
    }

    // 2. PipelinedMulUnit + PipelinedMultiplier advance (functional-unit.scala:625, Multiplier.scala:197)
    if (in.reset) {
      d.mul_r_valids = 0u;
      d.mul_in_v = 0u;
      d.mul_pipe_v = 0u;
    } else {
      boom_cfg::uint_for_t<Q::kMulStages> next_mul_valids = 0u;
      if (t.mul_req_valid && req_not_killed) next_mul_valids |= 1u;
      for (int i = 1; i < Q::kMulStages; i++) {
        if (chisel::bit(q.mul_r_valids, i - 1) && ((misp_mask & q.mul_r_uops[i - 1].br_mask) == 0) && !kill) {
          next_mul_valids |= (boom_cfg::uint_for_t<Q::kMulStages>)chisel::onehot(i);
        }
      }
      d.mul_r_valids = next_mul_valids;
      d.mul_in_v = t.mul_req_valid ? 1u : 0u;
      if constexpr (Q::kMulStages > 2) {
        d.mul_pipe_v = (boom_cfg::uint_for_t<Q::kMulStages - 2>)(
            ((q.mul_pipe_v << 1) | q.mul_in_v) & chisel::low_mask(Q::kMulStages - 2));
      }
    }
    d.mul_r_uops.at(0) = in_int_uop;
    for (int i = 1; i < Q::kMulStages; i++) {
      Q::IntPipeUop u = q.mul_r_uops[i - 1];
      u.br_mask = (uint16_t)(u.br_mask & ~res_mask & kBrMaskAll);
      d.mul_r_uops.at(i) = u;
    }
    if (t.mul_req_valid) {
      d.mul_in_fn = in.io_req_bits_uop_ctrl_op_fcn;
      d.mul_in_dw = in.io_req_bits_uop_ctrl_fcn_dw;
      d.mul_in_in1 = (uint64_t)in.io_req_bits_rs1_data;
      d.mul_in_in2 = (uint64_t)in.io_req_bits_rs2_data;
    }
    if (q.mul_in_v) {
      d.mul_pipe_data.at(0) = mul_compute(q.mul_in_fn, q.mul_in_dw, q.mul_in_in1, q.mul_in_in2);
    }
    for (int s = 1; s < Q::kMulStages - 1; s++) {
      if (chisel::bit(q.mul_pipe_v, s - 1)) {
        d.mul_pipe_data.at(s) = q.mul_pipe_data[s - 1];
      }
    }

    // 3. IntToFPUnit + IntToFP advance (functional-unit.scala:504, FPU.scala:337)
    if (in.reset) {
      d.ifpu_r_valids = 0u;
      d.ifpu_in_v = 0u;
      d.ifpu_out_v = 0u;
    } else {
      boom_cfg::uint_for_t<Q::kIfpuLatency> next_ifpu_valids = 0u;
      if (t.ifpu_req_valid && req_not_killed) next_ifpu_valids |= 1u;
      for (int i = 1; i < Q::kIfpuLatency; i++) {
        if (chisel::bit(q.ifpu_r_valids, i - 1) && ((misp_mask & q.ifpu_r_uops[i - 1].br_mask) == 0) && !kill) {
          next_ifpu_valids |= (boom_cfg::uint_for_t<Q::kIfpuLatency>)chisel::onehot(i);
        }
      }
      d.ifpu_r_valids = next_ifpu_valids;
      d.ifpu_in_v = t.ifpu_req_valid ? 1u : 0u;
      d.ifpu_out_v = q.ifpu_in_v;
    }
    {
      Q::IfpuPipeUop in_fp_uop{};
      in_fp_uop.br_mask = (uint16_t)(in.io_req_bits_uop_br_mask & ~res_mask & kBrMaskAll);
      in_fp_uop.uopc = in.io_req_bits_uop_uopc;
      in_fp_uop.rob_idx = in.io_req_bits_uop_rob_idx;
      in_fp_uop.stq_idx = in.io_req_bits_uop_stq_idx;
      in_fp_uop.pdst = in.io_req_bits_uop_pdst;
      in_fp_uop.is_amo = in.io_req_bits_uop_is_amo;
      in_fp_uop.uses_stq = in.io_req_bits_uop_uses_stq;
      in_fp_uop.dst_rtype = in.io_req_bits_uop_dst_rtype;
      in_fp_uop.fp_val = in.io_req_bits_uop_fp_val;
      d.ifpu_r_uops.at(0) = in_fp_uop;
    }
    for (int i = 1; i < Q::kIfpuLatency; i++) {
      Q::IfpuPipeUop u = q.ifpu_r_uops[i - 1];
      u.br_mask = (uint16_t)(u.br_mask & ~res_mask & kBrMaskAll);
      d.ifpu_r_uops.at(i) = u;
    }
    if (t.ifpu_req_valid) {
      const FpuDecSigs dec = decode_fpu_uopc(in.io_req_bits_uop_uopc);
      const uint8_t imm_rm = (uint8_t)(in.io_req_bits_uop_imm_packed & 7u);
      d.ifpu_in_tag = dec.typeTagIn;
      d.ifpu_in_wflags = dec.wflags;
      d.ifpu_in_rm = (imm_rm == 7u) ? in.io_fcsr_rm : imm_rm;
      d.ifpu_in_typ = (uint8_t)((in.io_req_bits_uop_imm_packed >> 8) & 3u);
      d.ifpu_in_in1 = (uint64_t)in.io_req_bits_rs1_data;
      d.ifpu_out_double_0 = dec.typeTagOut;
    }
    if (q.ifpu_in_v) {
      llmcpp::u128 fp_data = 0;
      uint8_t fp_exc = 0;
      int_to_fp_exec(q.ifpu_in_in1, q.ifpu_in_typ, q.ifpu_in_rm, q.ifpu_in_tag != 0,
                     q.ifpu_in_wflags != 0, fp_data, fp_exc);
      d.ifpu_out_data = fp_data;
      d.ifpu_out_exc = fp_exc;
      d.ifpu_out_double_1 = q.ifpu_out_double_0;
    }

    // 4. BranchKillableQueue_3 advance (util.scala:405)
    const bool deq_ready = (in.io_ll_fresp_ready != 0);
    const bool do_deq = !t.q_empty && (deq_ready || !chisel::bit(q.q_valids, q.q_deq_ptr));
    const bool do_enq = !(t.q_empty && deq_ready) && !t.q_full && t.ifpu_resp_valid;

    boom_cfg::uint_for_t<Q::kQueueEntries> next_q_valids = kill ? 0u : q.q_valids;
    chisel::for_each_set(q.q_valids, [&](unsigned i) {
      const uint16_t old_mask = q.q_uops[i].br_mask;
      if (old_mask & res_mask) {
        d.q_uops.at(i).br_mask = (uint16_t)(old_mask & ~res_mask & kBrMaskAll);
      }
      if (!kill && (old_mask & misp_mask)) {
        next_q_valids &= (boom_cfg::uint_for_t<Q::kQueueEntries>)~chisel::onehot(i);
      }
    });
    if (do_enq) {
      Q::QueueRamEntry re{};
      re.data = t.ifpu_resp_data;
      re.fflags_valid = q.ifpu_out_v;
      re.fflags_rob = q.ifpu_r_uops[Q::kIfpuLatency - 1].rob_idx;
      re.fflags_flags = q.ifpu_out_exc;
      d.q_ram.at(q.q_enq_ptr) = re;

      Q::IfpuPipeUop eu = q.ifpu_r_uops[Q::kIfpuLatency - 1];
      eu.br_mask = t.ifpu_resp_br_mask;
      d.q_uops.at(q.q_enq_ptr) = eu;
      next_q_valids |= (boom_cfg::uint_for_t<Q::kQueueEntries>)chisel::onehot(q.q_enq_ptr);
    }
    if (do_deq) {
      next_q_valids &= (boom_cfg::uint_for_t<Q::kQueueEntries>)~chisel::onehot(q.q_deq_ptr);
    }

    if (in.reset) {
      d.q_valids = 0u;
      d.q_enq_ptr = 0u;
      d.q_deq_ptr = 0u;
      d.q_maybe_full = 0u;
    } else {
      d.q_valids = next_q_valids;
      if (do_enq) d.q_enq_ptr = (uint8_t)((q.q_enq_ptr + 1u == Q::kQueueEntries) ? 0u : (q.q_enq_ptr + 1u));
      if (do_deq) d.q_deq_ptr = (uint8_t)((q.q_deq_ptr + 1u == Q::kQueueEntries) ? 0u : (q.q_deq_ptr + 1u));
      if (do_enq != do_deq) d.q_maybe_full = do_enq ? 1u : 0u;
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
static_assert(std::is_same_v<ALUExeUnit_1::In, ALUExeUnit_1_In> && std::is_same_v<ALUExeUnit_1::Out, ALUExeUnit_1_Out> && ALUExeUnit_1::kFrameV3, "ALUExeUnit_1: the generated frame was changed");
