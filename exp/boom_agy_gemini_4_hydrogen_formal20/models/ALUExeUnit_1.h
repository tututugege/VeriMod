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

      struct AluUop {
        boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> br_mask{};
        uint8_t rob_idx{};
        uint8_t pdst{};
        uint8_t bypassable{};
        uint8_t is_amo{};
        uint8_t uses_stq{};
        uint8_t dst_rtype{};
      };
      struct QueueUop {
        uint8_t uopc{};
        boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> br_mask{};
        uint8_t rob_idx{};
        uint8_t stq_idx{};
        uint8_t pdst{};
        uint8_t is_amo{};
        uint8_t uses_stq{};
        uint8_t dst_rtype{};
        uint8_t fp_val{};
      };
      struct QueueRamEntry {
        llmcpp::u128 data{};
        uint8_t fflags_valid{};
        uint8_t fflags_rob_idx{};
        uint8_t fflags_flags{};
      };

      // ALUUnit pipeline (3 stages)
      uint8_t alu_valids = 0;
      uint8_t alu_val = 0;
      llmcpp::DArr<AluUop, kAluStages> alu_uops{};
      llmcpp::DArr<uint64_t, kAluStages> alu_data{};

      // PipelinedMulUnit + PipelinedMultiplier (3 stages)
      uint8_t mul_valids = 0;
      llmcpp::DArr<AluUop, kMulStages> mul_uops{};
      uint8_t mul_pipe_v = 0;
      uint8_t mul_in_fn = 0;
      uint8_t mul_in_dw = 0;
      uint64_t mul_in1 = 0;
      uint64_t mul_in2 = 0;
      llmcpp::DArr<uint64_t, 2> mul_pipe_data{};

      // IntToFPUnit + IntToFP (2 stages)
      uint8_t ifpu_valids = 0;
      llmcpp::DArr<QueueUop, kIfpuLatency> ifpu_uops{};
      uint8_t ifpu_out_double_v = 0;
      uint8_t ifpu_out_double_b = 0;
      uint8_t ifpu_out_double_out = 0;
      uint8_t ifpu_in_v = 0;
      uint8_t ifpu_in_type_tag = 0;
      uint8_t ifpu_in_wflags = 0;
      uint8_t ifpu_in_rm = 0;
      uint8_t ifpu_in_typ = 0;
      uint64_t ifpu_in_in1 = 0;
      uint8_t ifpu_out_v = 0;
      llmcpp::u128 ifpu_out_data = 0;
      uint8_t ifpu_out_exc = 0;

      // BranchKillableQueue_3 (entries = 12, flow = true)
      uint16_t q_valids = 0;
      uint8_t q_enq_ptr = 0;
      uint8_t q_deq_ptr = 0;
      bool q_maybe_full = false;
      llmcpp::DArr<QueueUop, kQueueEntries> q_uops{};
      llmcpp::DArr<QueueRamEntry, kQueueEntries> q_ram{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool q_empty = false;
      bool q_full = false;
      bool alu_req_valid = false;
      uint64_t alu_out = 0;
      bool mul_req_valid = false;
      bool ifpu_req_valid = false;
      uint8_t ifpu_type_tag_in = 0;
      uint8_t ifpu_type_tag_out = 0;
      uint8_t ifpu_wflags = 0;
      bool ifpu_resp_valid = false;
      llmcpp::u128 ifpu_resp_data = 0;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models boom.v3.exu.ALUExeUnit (hasAlu=true, hasJmpUnit=true, hasMul=true, hasIfpu=true):
    //   ph_state: bypass[1..2], io_fu_types, and state-only ll_fresp payload fields.
    //   ph_0:     ALUUnit combinational branch/ALU/bypass_0, iresp mux (ALU vs IMul), ll_fresp valid & br_mask.
    //   ph_next:  pipeline registers for ALUUnit, PipelinedMulUnit, IntToFPUnit, and BranchKillableQueue_3.

    // util.scala:244 ImmGen(imm_packed, imm_sel) -> 32-bit signed immediate (returned zero-extended to uint32_t)
    LLMCPP_HELPER uint32_t imm_gen(uint32_t ip, uint8_t isel) {
      uint32_t sign = (ip >> 19) & 1u;
      uint32_t i30_20 = (isel == boom::IS_U) ? ((ip >> 8) & 0x7FFu) : (sign ? 0x7FFu : 0u);
      uint32_t i19_12 = (isel == boom::IS_U || isel == boom::IS_J) ? (ip & 0xFFu) : (sign ? 0xFFu : 0u);
      uint32_t i11 = (isel == boom::IS_U) ? 0u : ((isel == boom::IS_J || isel == boom::IS_B) ? ((ip >> 8) & 1u) : sign);
      uint32_t i10_5 = (isel == boom::IS_U) ? 0u : ((ip >> 14) & 0x1Fu);
      uint32_t i4_1 = (isel == boom::IS_U) ? 0u : ((ip >> 9) & 0x1Fu);
      uint32_t i0 = (isel == boom::IS_S || isel == boom::IS_I) ? ((ip >> 8) & 1u) : 0u;
      return (sign << 31) | (i30_20 << 20) | (i19_12 << 12) | (i11 << 11) | (i10_5 << 6) | (i4_1 << 1) | i0;
    }

    LLMCPP_HELPER uint64_t sext32(uint32_t v) { return uint64_t(int64_t(int32_t(v))); }
    LLMCPP_HELPER uint64_t sext21(uint32_t v) { return uint64_t(int64_t(int32_t(v << 11) >> 11)); }
    LLMCPP_HELPER uint64_t sext40(uint64_t v) { return uint64_t(int64_t(v << 24) >> 24); }

    // rocket/ALU.scala: RocketALU (useZbs=false, useZbb=false, usingConditionalZero=false)
    LLMCPP_HELPER uint64_t rocket_alu(uint8_t dw, uint8_t fn, uint64_t in1, uint64_t in2) {
      uint64_t is_sub = (fn >> 3) & 1u;
      uint64_t in2_inv = is_sub ? ~in2 : in2;
      uint64_t adder_out = in1 + in2_inv + is_sub;
      uint64_t slt = ((in1 >> 63) == (in2 >> 63))
                       ? ((adder_out >> 63) & 1u)
                       : (((fn >> 1) & 1u) ? ((in2 >> 63) & 1u) : ((in1 >> 63) & 1u));
      uint64_t shin_hi = dw ? (in1 >> 32) : ((is_sub && ((in1 >> 31) & 1u)) ? 0xFFFFFFFFULL : 0ULL);
      uint64_t shin_r = (shin_hi << 32) | (in1 & 0xFFFFFFFFULL);
      unsigned shamt = unsigned(((dw ? ((in2 >> 5) & 1u) : 0u) << 5) | (in2 & 0x1Fu));
      uint64_t shout_r = is_sub ? uint64_t(int64_t(shin_r) >> shamt) : (shin_r >> shamt);
      uint64_t out = 0;
      if (fn == 0 || fn == 10) {
        out = adder_out;
      } else {
        uint64_t cmp = (!(fn & 16u) && fn > 11u) ? slt : 0ULL;
        uint64_t l_xor = (fn == 4 || fn == 6 || fn == 25 || fn == 26) ? (in1 ^ in2_inv) : 0ULL;
        uint64_t l_and = (fn == 6 || fn == 7 || fn == 24 || fn == 25) ? (in1 & in2_inv) : 0ULL;
        uint64_t sh = (fn == 5 || fn == 11 || fn == 19) ? shout_r : (fn == 1 ? (shin_r << shamt) : 0ULL);
        out = cmp | l_xor | l_and | sh;
      }
      return dw ? out : sext32(uint32_t(out));
    }

    // fpu.scala: UOPCodeFPUDecoder (outputs consumed by IntToFPUnit)
    LLMCPP_HELPER void decode_fpu_uop(uint8_t uopc, uint8_t& type_tag_in, uint8_t& type_tag_out, uint8_t& wflags) {
      bool u0 = (uopc >> 0) & 1u, u1 = (uopc >> 1) & 1u, u2 = (uopc >> 2) & 1u;
      bool u3 = (uopc >> 3) & 1u, u4 = (uopc >> 4) & 1u, u5 = (uopc >> 5) & 1u, u6 = (uopc >> 6) & 1u;
      bool i0 = !u0, i1 = !u1, i2 = !u2, i3 = !u3, i4 = !u4, i5 = !u5;
      bool t3 = u0 && u2 && i4 && i5 && u6;
      bool t14 = i1 && u4 && i5 && u6;
      bool t22 = u0 && u2 && u4 && i5 && u6;
      bool t27 = u1 && i2 && u3 && u4 && i5 && u6;
      bool t28 = i0 && i1 && u2 && u3 && u4 && i5 && u6;
      bool t31 = i0 && i1 && i3 && i4 && u5 && u6;
      bool t32 = i2 && i3 && i4 && u5 && u6;
      bool t33 = u0 && i2 && i3 && i4 && u5 && u6;
      bool t34 = u1 && i2 && i3 && i4 && u5 && u6;
      type_tag_in = uint8_t(t3 || (u1 && u2 && i3 && i4 && i5 && u6) || (u0 && i1 && u3 && i4 && i5 && u6) ||
                            (i0 && i1 && i2 && u3 && i5 && u6) || (u0 && i1 && u3 && u4 && i5 && u6) ||
                            (u0 && u1 && i2 && u4 && i5 && u6) || t28 || t33 || t34 ||
                            (i0 && i1 && u2 && i3 && i4 && u5 && u6));
      type_tag_out = uint8_t((i0 && i1 && u2 && i3 && i4 && u6) || (u0 && i1 && u2 && i3 && i5 && u6) || t3 ||
                             (u0 && u3 && i4 && i5 && u6) || (u0 && i2 && i3 && u4 && i5 && u6) ||
                             t27 || t28 || t33 || t34);
      wflags = uint8_t((u1 && u3 && i5 && u6) || (u2 && u3 && i5 && u6) || t14 || t22 || t31 || t32);
    }

    // FPU.scala: HasFPUParameters.box(x, false) for f32 -> 65-bit NaN-boxed recoded
    LLMCPP_HELPER llmcpp::u128 box_rec33_to_65(uint64_t r33) {
      return (llmcpp::u128(0xFFFull) << 53) | (llmcpp::u128((r33 >> 31) & 1ULL) << 52) |
             (llmcpp::u128(0xFFFFFull) << 32) | (llmcpp::u128((r33 >> 32) & 1ULL) << 31) |
             llmcpp::u128(r33 & 0x7FFFFFFFULL);
    }

    // FPU.scala: HasFPUParameters.recode(x, tag) for 64-bit integer -> 65-bit recoded (with S->D NaN swizzle)
    LLMCPP_HELPER llmcpp::u128 recode_to_65(uint64_t in1, uint8_t tag) {
      uint64_t raw64 = (tag & 1u) ? in1 : (0xFFFFFFFF00000000ULL | (in1 & 0xFFFFFFFFULL));
      llmcpp::u128 d_rec = ((raw64 & 0x7FFFFFFFFFFFFFFFULL) == 0)
                             ? ((llmcpp::u128(raw64 >> 63) << 64) | (llmcpp::u128(0x1CEULL) << 52))
                             : llmcpp_fp::f64_to_rec65(raw64);
      if (((d_rec >> 61) & 7) != 7) return d_rec;
      uint32_t raw32 = uint32_t(raw64);
      uint64_t s_rec = ((raw32 & 0x7FFFFFFFu) == 0)
                         ? ((uint64_t(raw32 >> 31) << 32) | 0x15800000ULL)
                         : llmcpp_fp::f32_to_rec33(raw32);
      uint64_t hi20 = uint64_t((d_rec >> 32) & 0xFFFFFULL);
      return (((d_rec >> 61) & 0xF) << 61) | (llmcpp::u128(hi20 == 0xFFFFFULL) << 60) |
             (((d_rec >> 53) & 0x7F) << 53) | (llmcpp::u128((s_rec >> 31) & 1ULL) << 52) |
             (llmcpp::u128(hi20) << 32) | (llmcpp::u128((s_rec >> 32) & 1ULL) << 31) |
             llmcpp::u128(s_rec & 0x7FFFFFFFULL);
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
    out.io_bypass_1_valid = chisel::bit(q.alu_val, 0);
    out.io_bypass_1_bits_uop_pdst = q.alu_uops[0].pdst;
    out.io_bypass_1_bits_uop_dst_rtype = q.alu_uops[0].dst_rtype;
    out.io_bypass_1_bits_data = q.alu_data[0];

    out.io_bypass_2_valid = chisel::bit(q.alu_val, 1);
    out.io_bypass_2_bits_uop_pdst = q.alu_uops[1].pdst;
    out.io_bypass_2_bits_uop_dst_rtype = q.alu_uops[1].dst_rtype;
    out.io_bypass_2_bits_data = q.alu_data[1];

    bool ptr_match = (q.q_enq_ptr == q.q_deq_ptr);
    t.q_empty = ptr_match && !q.q_maybe_full;
    t.q_full = ptr_match && q.q_maybe_full;

    out.io_fu_types = (t.q_empty ? 0x100u : 0u) | 0x00Bu;

    t.ifpu_resp_data = q.ifpu_out_double_out
                         ? q.ifpu_out_data
                         : box_rec33_to_65(uint64_t(q.ifpu_out_data));

    if (t.q_empty) {
      const auto& u = q.ifpu_uops[Q::kIfpuLatency - 1];
      out.io_ll_fresp_bits_uop_uopc = u.uopc;
      out.io_ll_fresp_bits_uop_rob_idx = u.rob_idx;
      out.io_ll_fresp_bits_uop_stq_idx = u.stq_idx;
      out.io_ll_fresp_bits_uop_pdst = u.pdst;
      out.io_ll_fresp_bits_uop_is_amo = u.is_amo;
      out.io_ll_fresp_bits_uop_uses_stq = u.uses_stq;
      out.io_ll_fresp_bits_uop_dst_rtype = u.dst_rtype;
      out.io_ll_fresp_bits_uop_fp_val = u.fp_val;
      out.io_ll_fresp_bits_data = t.ifpu_resp_data;
      out.io_ll_fresp_bits_predicated = 0;
      out.io_ll_fresp_bits_fflags_valid = q.ifpu_out_v;
      out.io_ll_fresp_bits_fflags_bits_uop_rob_idx = u.rob_idx;
      out.io_ll_fresp_bits_fflags_bits_flags = q.ifpu_out_exc;
    } else {
      const auto& u = q.q_uops[q.q_deq_ptr];
      const auto& r = q.q_ram[q.q_deq_ptr];
      out.io_ll_fresp_bits_uop_uopc = u.uopc;
      out.io_ll_fresp_bits_uop_rob_idx = u.rob_idx;
      out.io_ll_fresp_bits_uop_stq_idx = u.stq_idx;
      out.io_ll_fresp_bits_uop_pdst = u.pdst;
      out.io_ll_fresp_bits_uop_is_amo = u.is_amo;
      out.io_ll_fresp_bits_uop_uses_stq = u.uses_stq;
      out.io_ll_fresp_bits_uop_dst_rtype = u.dst_rtype;
      out.io_ll_fresp_bits_uop_fp_val = u.fp_val;
      out.io_ll_fresp_bits_data = r.data;
      out.io_ll_fresp_bits_predicated = 0;
      out.io_ll_fresp_bits_fflags_valid = r.fflags_valid;
      out.io_ll_fresp_bits_fflags_bits_uop_rob_idx = r.fflags_rob_idx;
      out.io_ll_fresp_bits_fflags_bits_flags = r.fflags_flags;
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
    uint16_t fu = in.io_req_bits_uop_fu_code;
    t.alu_req_valid = in.io_req_valid && (fu == 1u || fu == 2u || (fu == 32u && in.io_req_bits_uop_uopc != boom::uopROCC));
    t.mul_req_valid = in.io_req_valid && ((fu >> 3) & 1u);
    t.ifpu_req_valid = in.io_req_valid && ((fu >> 8) & 1u);
    decode_fpu_uop(in.io_req_bits_uop_uopc, t.ifpu_type_tag_in, t.ifpu_type_tag_out, t.ifpu_wflags);

    uint64_t rs1 = uint64_t(in.io_req_bits_rs1_data);
    uint64_t rs2 = uint64_t(in.io_req_bits_rs2_data);
    uint32_t imm_xprlen = imm_gen(in.io_req_bits_uop_imm_packed, in.io_req_bits_uop_ctrl_imm_sel);

    uint64_t uop_pc = ((in.io_get_ftq_pc_pc & ~0x3FULL) | uint64_t(in.io_req_bits_uop_pc_lob)) -
                      (in.io_req_bits_uop_edge_inst ? 2ULL : 0ULL);
    uop_pc &= chisel::low_mask(40);

    uint64_t op1 = 0;
    if (in.io_req_bits_uop_ctrl_op1_sel == boom::OP1_RS1) op1 = rs1;
    else if (in.io_req_bits_uop_ctrl_op1_sel == boom::OP1_PC) op1 = sext40(uop_pc);

    uint64_t op2 = 0;
    uint8_t op2_sel = in.io_req_bits_uop_ctrl_op2_sel;
    if (op2_sel == boom::OP2_IMM) op2 = sext32(imm_xprlen);
    else if (op2_sel == boom::OP2_IMMC) op2 = uint64_t(in.io_req_bits_uop_prs1 & 0x1Fu);
    else if (op2_sel == boom::OP2_RS2) op2 = rs2;
    else if (op2_sel == boom::OP2_NEXT) op2 = in.io_req_bits_uop_is_rvc ? 2ULL : 4ULL;

    uint64_t rocket_out = rocket_alu(in.io_req_bits_uop_ctrl_fcn_dw, in.io_req_bits_uop_ctrl_op_fcn, op1, op2);
    t.alu_out = (in.io_req_bits_uop_uopc == boom::uopMOV) ? rs2 : rocket_out;

    out.io_bypass_0_valid = t.alu_req_valid;
    out.io_bypass_0_bits_uop_pdst = in.io_req_bits_uop_pdst;
    out.io_bypass_0_bits_uop_dst_rtype = in.io_req_bits_uop_dst_rtype;
    out.io_bypass_0_bits_data = t.alu_out;

    // Branch resolution
    bool br_eq = (rs1 == rs2);
    bool br_ltu = (rs1 < rs2);
    bool br_lt = (int64_t(rs1) < int64_t(rs2));
    uint8_t pc_sel = boom::PC_PLUS4;
    switch (in.io_req_bits_uop_ctrl_br_type) {
      case boom::BR_NE:  pc_sel = !br_eq  ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_EQ:  pc_sel = br_eq   ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_GE:  pc_sel = !br_lt  ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_GEU: pc_sel = !br_ltu ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_LT:  pc_sel = br_lt   ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_LTU: pc_sel = br_ltu  ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_J:   pc_sel = boom::PC_BRJMP; break;
      case boom::BR_JR:  pc_sel = boom::PC_JALR;  break;
      default:           pc_sel = boom::PC_PLUS4; break;
    }

    uint16_t mispred = in.io_brupdate_b1_mispredict_mask;
    uint16_t resolve = in.io_brupdate_b1_resolve_mask;
    bool req_killed = in.io_req_bits_kill || ((mispred & in.io_req_bits_uop_br_mask) != 0);
    bool is_br = t.alu_req_valid && !req_killed && in.io_req_bits_uop_is_br && !in.io_req_bits_uop_is_sfb;
    bool is_jalr = t.alu_req_valid && !req_killed && in.io_req_bits_uop_is_jalr;
    bool brinfo_valid = is_br || is_jalr;

    uint32_t target_offset = imm_xprlen & uint32_t(chisel::low_mask(21));
    uint64_t jalr_target_xlen = rs1 + sext21(target_offset);
    uint64_t hi25 = jalr_target_xlen >> 39;
    uint64_t msb = (hi25 == 0 || hi25 == 0x1FFFFFFULL) ? ((jalr_target_xlen >> 39) & 1ULL) : (((jalr_target_xlen >> 38) & 1ULL) ^ 1ULL);
    uint64_t jalr_target = ((msb << 39) | (jalr_target_xlen & chisel::low_mask(39))) & ~1ULL;

    bool mispredict = false;
    if (pc_sel == boom::PC_JALR) {
      uint8_t cfi_idx = (in.io_req_bits_uop_pc_lob >> 1) & 3u;
      mispredict = !in.io_get_ftq_pc_next_val || (in.io_get_ftq_pc_next_pc != jalr_target) ||
                   !in.io_get_ftq_pc_entry_cfi_idx_valid || (in.io_get_ftq_pc_entry_cfi_idx_bits != cfi_idx);
    } else {
      mispredict = brinfo_valid && (pc_sel == boom::PC_BRJMP ? !in.io_req_bits_uop_taken : in.io_req_bits_uop_taken);
    }

    out.io_brinfo_valid = brinfo_valid;
    out.io_brinfo_mispredict = mispredict;
    out.io_brinfo_taken = t.alu_req_valid && !req_killed &&
                          (in.io_req_bits_uop_is_br || in.io_req_bits_uop_is_jalr || in.io_req_bits_uop_is_jal) &&
                          (pc_sel != boom::PC_PLUS4);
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

    // Integer writeback (ALUUnit vs PipelinedMulUnit)
    bool alu_resp_valid = chisel::bit(q.alu_valids, Q::kAluStages - 1) &&
                          ((mispred & q.alu_uops[Q::kAluStages - 1].br_mask) == 0);
    bool mul_resp_valid = chisel::bit(q.mul_valids, Q::kMulStages - 1) &&
                          ((mispred & q.mul_uops[Q::kMulStages - 1].br_mask) == 0);
    out.io_iresp_valid = alu_resp_valid || mul_resp_valid;
    const auto& resp_uop = alu_resp_valid ? q.alu_uops[Q::kAluStages - 1] : q.mul_uops[Q::kMulStages - 1];
    out.io_iresp_bits_uop_rob_idx = resp_uop.rob_idx;
    out.io_iresp_bits_uop_pdst = resp_uop.pdst;
    out.io_iresp_bits_uop_bypassable = resp_uop.bypassable;
    out.io_iresp_bits_uop_is_amo = resp_uop.is_amo;
    out.io_iresp_bits_uop_uses_stq = resp_uop.uses_stq;
    out.io_iresp_bits_uop_dst_rtype = resp_uop.dst_rtype;
    out.io_iresp_bits_data = alu_resp_valid ? q.alu_data[Q::kAluStages - 1] : q.mul_pipe_data[1];

    // IntToFP + BranchKillableQueue_3 outputs
    t.ifpu_resp_valid = chisel::bit(q.ifpu_valids, Q::kIfpuLatency - 1) &&
                        ((mispred & q.ifpu_uops[Q::kIfpuLatency - 1].br_mask) == 0);
    if (t.q_empty) {
      out.io_ll_fresp_valid = t.ifpu_resp_valid;
      out.io_ll_fresp_bits_uop_br_mask = q.ifpu_uops[Q::kIfpuLatency - 1].br_mask & ~resolve;
    } else {
      bool head_valid = chisel::bit(q.q_valids, q.q_deq_ptr);
      uint16_t head_brmask = q.q_uops[q.q_deq_ptr].br_mask;
      out.io_ll_fresp_valid = head_valid && ((mispred & head_brmask) == 0) && !in.io_req_bits_kill;
      out.io_ll_fresp_bits_uop_br_mask = head_brmask & ~resolve;
    }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    uint16_t mispred = in.io_brupdate_b1_mispredict_mask;
    uint16_t resolve = in.io_brupdate_b1_resolve_mask;
    bool kill = in.io_req_bits_kill;

    auto mk_alu_uop = [&]() -> Q::AluUop {
      return Q::AluUop{
        uint16_t(in.io_req_bits_uop_br_mask & ~resolve),
        in.io_req_bits_uop_rob_idx,
        in.io_req_bits_uop_pdst,
        in.io_req_bits_uop_bypassable,
        in.io_req_bits_uop_is_amo,
        in.io_req_bits_uop_uses_stq,
        in.io_req_bits_uop_dst_rtype,
      };
    };

    // 1. ALUUnit pipeline
    if (in.reset) {
      d.alu_valids = 0;
      d.alu_val = 0;
    } else {
      uint8_t nv = 0;
      if (t.alu_req_valid && ((mispred & in.io_req_bits_uop_br_mask) == 0) && !kill) nv |= 1u;
      if (chisel::bit(q.alu_valids, 0) && ((mispred & q.alu_uops[0].br_mask) == 0) && !kill) nv |= 2u;
      if (chisel::bit(q.alu_valids, 1) && ((mispred & q.alu_uops[1].br_mask) == 0) && !kill) nv |= 4u;
      d.alu_valids = nv;
      d.alu_val = uint8_t((t.alu_req_valid ? 1u : 0u) | (chisel::bit(q.alu_val, 0) ? 2u : 0u));
    }
    d.alu_uops.at(0) = mk_alu_uop();
    d.alu_data.at(0) = t.alu_out;
    for (int i = 1; i < Q::kAluStages; ++i) {
      auto u = q.alu_uops[i - 1];
      u.br_mask &= ~resolve;
      d.alu_uops.at(i) = u;
      d.alu_data.at(i) = q.alu_data[i - 1];
    }

    // 2. PipelinedMulUnit + PipelinedMultiplier
    if (in.reset) {
      d.mul_valids = 0;
      d.mul_pipe_v = 0;
    } else {
      uint8_t nv = 0;
      if (t.mul_req_valid && ((mispred & in.io_req_bits_uop_br_mask) == 0) && !kill) nv |= 1u;
      if (chisel::bit(q.mul_valids, 0) && ((mispred & q.mul_uops[0].br_mask) == 0) && !kill) nv |= 2u;
      if (chisel::bit(q.mul_valids, 1) && ((mispred & q.mul_uops[1].br_mask) == 0) && !kill) nv |= 4u;
      d.mul_valids = nv;
      d.mul_pipe_v = uint8_t((t.mul_req_valid ? 1u : 0u) | (chisel::bit(q.mul_pipe_v, 0) ? 2u : 0u));
    }
    d.mul_uops.at(0) = mk_alu_uop();
    for (int i = 1; i < Q::kMulStages; ++i) {
      auto u = q.mul_uops[i - 1];
      u.br_mask &= ~resolve;
      d.mul_uops.at(i) = u;
    }
    if (t.mul_req_valid) {
      d.mul_in_fn = in.io_req_bits_uop_ctrl_op_fcn;
      d.mul_in_dw = in.io_req_bits_uop_ctrl_fcn_dw;
      d.mul_in1 = uint64_t(in.io_req_bits_rs1_data);
      d.mul_in2 = uint64_t(in.io_req_bits_rs2_data);
    }
    if (chisel::bit(q.mul_pipe_v, 0)) {
      bool lhs_signed = ((q.mul_in_fn & 3u) != 3u);
      bool rhs_signed = ((q.mul_in_fn & 2u) == 0u);
      llmcpp::u128 lhs = lhs_signed ? llmcpp::u128(__int128(int64_t(q.mul_in1))) : llmcpp::u128(q.mul_in1);
      llmcpp::u128 rhs = rhs_signed ? llmcpp::u128(__int128(int64_t(q.mul_in2))) : llmcpp::u128(q.mul_in2);
      llmcpp::u128 prod = lhs * rhs;
      bool cmd_hi = ((q.mul_in_fn & 3u) != 0u);
      d.mul_pipe_data.at(0) = cmd_hi
                                ? uint64_t(prod >> 64)
                                : (q.mul_in_dw ? uint64_t(prod) : sext32(uint32_t(prod)));
    }
    if (chisel::bit(q.mul_pipe_v, 1)) {
      d.mul_pipe_data.at(1) = q.mul_pipe_data[0];
    }

    // 3. IntToFPUnit + IntToFP
    if (in.reset) {
      d.ifpu_valids = 0;
      d.ifpu_out_double_v = 0;
      d.ifpu_in_v = 0;
      d.ifpu_out_v = 0;
    } else {
      uint8_t nv = 0;
      if (t.ifpu_req_valid && ((mispred & in.io_req_bits_uop_br_mask) == 0) && !kill) nv |= 1u;
      if (chisel::bit(q.ifpu_valids, 0) && ((mispred & q.ifpu_uops[0].br_mask) == 0) && !kill) nv |= 2u;
      d.ifpu_valids = nv;
      d.ifpu_out_double_v = t.ifpu_req_valid ? 1u : 0u;
      d.ifpu_in_v = t.ifpu_req_valid ? 1u : 0u;
      d.ifpu_out_v = q.ifpu_in_v;
    }
    d.ifpu_uops.at(0) = Q::QueueUop{
      in.io_req_bits_uop_uopc,
      uint16_t(in.io_req_bits_uop_br_mask & ~resolve),
      in.io_req_bits_uop_rob_idx,
      in.io_req_bits_uop_stq_idx,
      in.io_req_bits_uop_pdst,
      in.io_req_bits_uop_is_amo,
      in.io_req_bits_uop_uses_stq,
      in.io_req_bits_uop_dst_rtype,
      in.io_req_bits_uop_fp_val,
    };
    {
      auto u = q.ifpu_uops[0];
      u.br_mask &= ~resolve;
      d.ifpu_uops.at(1) = u;
    }
    if (t.ifpu_req_valid) {
      d.ifpu_out_double_b = (t.ifpu_type_tag_out == 1u) ? 1u : 0u;
      d.ifpu_in_type_tag = t.ifpu_type_tag_in;
      d.ifpu_in_wflags = t.ifpu_wflags;
      uint8_t rm_imm = uint8_t(in.io_req_bits_uop_imm_packed & 7u);
      d.ifpu_in_rm = (rm_imm == 7u) ? in.io_fcsr_rm : rm_imm;
      d.ifpu_in_typ = uint8_t((in.io_req_bits_uop_imm_packed >> 8) & 3u);
      d.ifpu_in_in1 = uint64_t(in.io_req_bits_rs1_data);
    }
    if (q.ifpu_out_double_v) {
      d.ifpu_out_double_out = q.ifpu_out_double_b;
    }
    if (q.ifpu_in_v) {
      if (q.ifpu_in_wflags) {
        uint64_t int_val = (q.ifpu_in_typ & 2u)
                             ? q.ifpu_in_in1
                             : ((q.ifpu_in_typ & 1u) ? (q.ifpu_in_in1 & 0xFFFFFFFFULL) : sext32(uint32_t(q.ifpu_in_in1)));
        uint8_t rm_eff = (q.ifpu_in_rm == 5u || q.ifpu_in_rm == 7u) ? llmcpp_fp::kRM_RTZ : q.ifpu_in_rm;
        if (q.ifpu_in_type_tag & 1u) {
          auto res = (q.ifpu_in_typ & 1u)
                       ? llmcpp_fp::ui64_to_f64(int_val, rm_eff)
                       : llmcpp_fp::i64_to_f64(int64_t(int_val), rm_eff);
          d.ifpu_out_data = llmcpp_fp::f64_to_rec65(res.v);
          d.ifpu_out_exc = res.flags;
        } else {
          auto res = (q.ifpu_in_typ & 1u)
                       ? llmcpp_fp::ui64_to_f32(int_val, rm_eff)
                       : llmcpp_fp::i64_to_f32(int64_t(int_val), rm_eff);
          d.ifpu_out_data = llmcpp::u128(llmcpp_fp::f32_to_rec33(res.v));
          d.ifpu_out_exc = res.flags;
        }
      } else {
        d.ifpu_out_data = recode_to_65(q.ifpu_in_in1, q.ifpu_in_type_tag);
        d.ifpu_out_exc = 0;
      }
    }

    // 4. BranchKillableQueue_3
    if (in.reset) {
      d.q_valids = 0;
      d.q_enq_ptr = 0;
      d.q_deq_ptr = 0;
      d.q_maybe_full = false;
    } else {
      bool head_valid = chisel::bit(q.q_valids, q.q_deq_ptr);
      bool do_enq = !(t.q_empty && in.io_ll_fresp_ready) && !t.q_full && t.ifpu_resp_valid;
      bool do_deq = !t.q_empty && (in.io_ll_fresp_ready || !head_valid);

      uint16_t nv = 0;
      for (int i = 0; i < Q::kQueueEntries; ++i) {
        bool v = chisel::bit(q.q_valids, unsigned(i));
        if (v) {
          d.q_uops.at(i).br_mask = q.q_uops[i].br_mask & ~resolve;
          if (((mispred & q.q_uops[i].br_mask) == 0) && !kill) {
            nv |= uint16_t(1u << i);
          }
        }
      }
      if (do_enq) {
        nv |= uint16_t(1u << q.q_enq_ptr);
        const auto& src_uop = q.ifpu_uops[Q::kIfpuLatency - 1];
        d.q_uops.set(q.q_enq_ptr, Q::QueueUop{
          src_uop.uopc,
          uint16_t(src_uop.br_mask & ~resolve),
          src_uop.rob_idx,
          src_uop.stq_idx,
          src_uop.pdst,
          src_uop.is_amo,
          src_uop.uses_stq,
          src_uop.dst_rtype,
          src_uop.fp_val,
        });
        d.q_ram.set(q.q_enq_ptr, Q::QueueRamEntry{
          t.ifpu_resp_data,
          q.ifpu_out_v,
          src_uop.rob_idx,
          q.ifpu_out_exc,
        });
        d.q_enq_ptr = (q.q_enq_ptr == Q::kQueueEntries - 1) ? 0 : uint8_t(q.q_enq_ptr + 1);
      }
      if (do_deq) {
        nv &= uint16_t(~(1u << q.q_deq_ptr));
        d.q_deq_ptr = (q.q_deq_ptr == Q::kQueueEntries - 1) ? 0 : uint8_t(q.q_deq_ptr + 1);
      }
      d.q_valids = nv;
      if (do_enq != do_deq) {
        d.q_maybe_full = do_enq;
      }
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
