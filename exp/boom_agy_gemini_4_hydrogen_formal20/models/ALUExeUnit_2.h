// ALUExeUnit_2 model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module ALUExeUnit_2, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/ALUExeUnit_2_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/ALUExeUnit_2_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/ALUExeUnit_2_io.h"
struct ALUExeUnit_2 {
  using In = ALUExeUnit_2_In; using Out = ALUExeUnit_2_Out; using Care = ALUExeUnit_2_Care; using Out_S = ALUExeUnit_2_Out_S;
  using In_0 = ALUExeUnit_2_In_0; using Out_0 = ALUExeUnit_2_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      // ALUUnit (PipelinedFunctionalUnit numStages=1 + ALUUnit)
      uint8_t alu_r_valids_0{};
      uint8_t alu_r_uop_ctrl_csr_cmd{};
      boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> alu_r_uop_br_mask{};
      uint32_t alu_r_uop_imm_packed{};
      uint8_t alu_r_uop_rob_idx{};
      uint8_t alu_r_uop_pdst{};
      uint8_t alu_r_uop_bypassable{};
      uint8_t alu_r_uop_is_amo{};
      uint8_t alu_r_uop_uses_stq{};
      uint8_t alu_r_uop_dst_rtype{};
      uint64_t alu_r_data_0{};

      // DivUnit (IterativeFunctionalUnit)
      boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> div_r_uop_br_mask{};
      uint8_t div_r_uop_rob_idx{};
      uint8_t div_r_uop_pdst{};
      uint8_t div_r_uop_bypassable{};
      uint8_t div_r_uop_is_amo{};
      uint8_t div_r_uop_uses_stq{};
      uint8_t div_r_uop_dst_rtype{};

      // MulDiv (freechips.rocketchip.rocket.MulDiv)
      uint8_t muldiv_state{};
      uint8_t muldiv_req_dw{};
      uint8_t muldiv_count{};
      uint8_t muldiv_neg_out{};
      uint8_t muldiv_isHi{};
      uint8_t muldiv_resHi{};
      llmcpp::u128 muldiv_divisor{};
      uint64_t muldiv_rem_lo{};
      llmcpp::u128 muldiv_rem_hi{};   // bits [129:64] of 130-bit remainder
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool alu_req_valid{};
      bool alu_killed{};
      uint64_t alu_out{};
      bool alu_resp_valid{};
      bool div_req_valid{};
      bool div_enq_fire{};
      bool div_do_kill{};
      bool muldiv_resp_valid{};
      bool div_resp_ready{};
      llmcpp::u128 muldiv_sub{};
      uint64_t muldiv_result{};
      bool muldiv_divby0{};
      uint8_t muldiv_eout_shift{};
      bool muldiv_eout{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    //   ALUExeUnit -> ALUUnit (PipelinedFunctionalUnit numStages=1 + RocketALU) + DivUnit (MulDiv).
    // Models ALUExeUnit (hasAlu=true, hasDiv=true, hasCSR=true, hasMul=false, hasJmpUnit=false):
    //   ALUExeUnit -> ALUUnit (PipelinedFunctionalUnit numStages=1 + RocketALU) + DivUnit (MulDiv).
    // ph_state: outputs csr_addr and ctrl_csr_cmd directly from ALUUnit's pipeline register.
    // ph_0: evaluates ALU + branch resolution, bypass, MulDiv output/busy, and iresp mux.
    // ph_next: updates ALUUnit pipeline reg, DivUnit r_uop, and MulDiv FSM/datapath.

    static constexpr uint16_t kFuAlu = 1;
    static constexpr uint16_t kFuJmp = 2;
    static constexpr uint16_t kFuDiv = 16;
    static constexpr uint16_t kFuCsr = 32;

    static constexpr uint8_t kFnAdd  = 0;
    static constexpr uint8_t kFnSl   = 1;
    static constexpr uint8_t kFnXor  = 4;
    static constexpr uint8_t kFnSr   = 5;
    static constexpr uint8_t kFnOr   = 6;
    static constexpr uint8_t kFnAnd  = 7;
    static constexpr uint8_t kFnSub  = 10;
    static constexpr uint8_t kFnSra  = 11;
    static constexpr uint8_t kFnSlt  = 12;
    static constexpr uint8_t kFnSgeu = 15;
    static constexpr uint8_t kFnBext = 19;
    static constexpr uint8_t kFnAndn = 24;
    static constexpr uint8_t kFnOrn  = 25;
    static constexpr uint8_t kFnXnor = 26;

    static constexpr uint8_t kSReady     = 0;
    static constexpr uint8_t kSNegInputs = 1;
    static constexpr uint8_t kSMul       = 2;
    static constexpr uint8_t kSDiv       = 3;
    static constexpr uint8_t kSNegOutput = 5;
    static constexpr uint8_t kSDoneMul   = 6;
    static constexpr uint8_t kSDoneDiv   = 7;

    // util.scala:269 ImmGen: decode 20-bit packed immediate into 32-bit immediate
    LLMCPP_HELPER uint32_t imm_gen32(uint32_t ip, uint8_t isel) {
      const uint32_t sign = (ip >> 19) & 1u;
      const uint32_t i30_20 = (isel == boom::IS_U) ? ((ip >> 8) & 0x7FFu) : (sign ? 0x7FFu : 0u);
      const uint32_t i19_12 = (isel == boom::IS_U || isel == boom::IS_J) ? (ip & 0xFFu) : (sign ? 0xFFu : 0u);
      const uint32_t i11 = (isel == boom::IS_U) ? 0u
                         : ((isel == boom::IS_J || isel == boom::IS_B) ? ((ip >> 8) & 1u) : sign);
      const uint32_t i10_5 = (isel == boom::IS_U) ? 0u : ((ip >> 14) & 0x1Fu);
      const uint32_t i4_1  = (isel == boom::IS_U) ? 0u : ((ip >> 9) & 0x1Fu);
      const uint32_t i0    = (isel == boom::IS_S || isel == boom::IS_I) ? ((ip >> 8) & 1u) : 0u;
      return (sign << 31) | (i30_20 << 20) | (i19_12 << 12) | (i11 << 11) | (i10_5 << 6) | (i4_1 << 1) | i0;
    }

    LLMCPP_HELPER uint64_t sext32(uint64_t v) {
      const uint64_t lo = v & 0xFFFFFFFFULL;
      return (lo & 0x80000000ULL) ? (0xFFFFFFFF00000000ULL | lo) : lo;
    }

    // ALU.scala:71 RocketALU: 64-bit / 32-bit integer ALU (useZbb=false, useZbs=false, usingConditionalZero=false)
    LLMCPP_HELPER uint64_t eval_rocket_alu(bool dw, uint8_t fn, uint64_t in1, uint64_t in2) {
      const bool is_sub = ((fn >> 3) & 1u) != 0;
      const uint64_t in2_inv = is_sub ? ~in2 : in2;
      const uint64_t adder_out = in1 + in2_inv + (is_sub ? 1ULL : 0ULL);

      const uint64_t s1 = (in1 >> 63) & 1ULL;
      const uint64_t s2 = (in2 >> 63) & 1ULL;
      const bool cmp_unsigned = ((fn >> 1) & 1u) != 0;
      const uint64_t slt = (s1 == s2) ? ((adder_out >> 63) & 1ULL) : (cmp_unsigned ? s2 : s1);

      const unsigned shamt = (dw ? (unsigned)(in2 & 32u) : 0u) | (unsigned)(in2 & 31u);
      const uint64_t shin_lo = in1 & 0xFFFFFFFFULL;
      const uint64_t shin_hi = dw ? (in1 >> 32) : ((is_sub && ((in1 >> 31) & 1ULL)) ? 0xFFFFFFFFULL : 0ULL);
      const uint64_t shin_r = (shin_hi << 32) | shin_lo;
      const uint64_t ar_fill = (is_sub && ((shin_r >> 63) & 1ULL) && shamt != 0u) ? (~0ULL << (64u - shamt)) : 0ULL;
      const uint64_t shout_r = (shin_r >> shamt) | ar_fill;
      const uint64_t shout_l = in1 << shamt;
      const uint64_t shout = ((fn == kFnSr || fn == kFnSra || fn == kFnBext) ? shout_r : 0ULL)
                           | ((fn == kFnSl) ? shout_l : 0ULL);

      const uint64_t logic = ((fn == kFnXor || fn == kFnOr || fn == kFnOrn || fn == kFnXnor) ? (in1 ^ in2_inv) : 0ULL)
                           | ((fn == kFnOr  || fn == kFnAnd || fn == kFnOrn || fn == kFnAndn) ? (in1 & in2_inv) : 0ULL);
      const bool is_cmp = (fn >= kFnSlt && fn <= kFnSgeu);
      const uint64_t shift_logic = (is_cmp ? slt : 0ULL) | logic | shout;
      const uint64_t out = (fn == kFnAdd || fn == kFnSub) ? adder_out : shift_logic;
      return dw ? out : sext32(out);
    }

    // Multiplier.scala:145 Log2(x, 64) returning 0 when x == 0
    LLMCPP_HELPER uint8_t log2_64(uint64_t x) {
      uint8_t r = 0;
      if (x >> 32) { x >>= 32; r += 32; }
      if (x >> 16) { x >>= 16; r += 16; }
      if (x >> 8)  { x >>= 8;  r += 8;  }
      if (x >> 4)  { x >>= 4;  r += 4;  }
      if (x >> 2)  { x >>= 2;  r += 2;  }
      if (x >> 1)  { r += 1; }
      return r;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   io_iresp_bits_uop_csr_addr io_iresp_bits_uop_ctrl_csr_cmd
    // execution-unit.scala:420-421 ALUExeUnit CSR fields from ALUUnit resp
    out.io_iresp_bits_uop_csr_addr = (uint16_t)((q.alu_r_uop_imm_packed >> 8) & 0xFFFu);
    out.io_iresp_bits_uop_ctrl_csr_cmd = q.alu_r_uop_ctrl_csr_cmd;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 28 outputs:
    //   io_brinfo_cfi_type io_brinfo_mispredict io_brinfo_pc_sel io_brinfo_taken io_brinfo_target_offset
    //   io_brinfo_uop_br_mask io_brinfo_uop_br_tag io_brinfo_uop_edge_inst io_brinfo_uop_ftq_idx
    //   io_brinfo_uop_is_rvc io_brinfo_uop_ldq_idx io_brinfo_uop_pc_lob io_brinfo_uop_rob_idx io_brinfo_uop_stq_idx
    //   io_brinfo_valid io_bypass_0_bits_data io_bypass_0_bits_uop_dst_rtype io_bypass_0_bits_uop_pdst
    //   io_bypass_0_valid io_fu_types io_iresp_bits_data io_iresp_bits_uop_bypassable io_iresp_bits_uop_dst_rtype
    //   io_iresp_bits_uop_is_amo io_iresp_bits_uop_pdst io_iresp_bits_uop_rob_idx io_iresp_bits_uop_uses_stq
    //   io_iresp_valid
    //   inputs that become readable at this phase (37):
    //     io_brupdate_b1_mispredict_mask io_brupdate_b1_resolve_mask io_req_bits_kill io_req_bits_rs1_data
    //     io_req_bits_rs2_data io_req_bits_uop_br_mask io_req_bits_uop_br_tag io_req_bits_uop_bypassable
    //     io_req_bits_uop_ctrl_br_type io_req_bits_uop_ctrl_csr_cmd io_req_bits_uop_ctrl_fcn_dw
    //     io_req_bits_uop_ctrl_imm_sel io_req_bits_uop_ctrl_op1_sel io_req_bits_uop_ctrl_op2_sel
    //     io_req_bits_uop_ctrl_op_fcn io_req_bits_uop_dst_rtype io_req_bits_uop_edge_inst io_req_bits_uop_ftq_idx
    //     io_req_bits_uop_fu_code io_req_bits_uop_imm_packed io_req_bits_uop_is_amo io_req_bits_uop_is_br
    //     io_req_bits_uop_is_jal io_req_bits_uop_is_jalr io_req_bits_uop_is_rvc io_req_bits_uop_is_sfb
    //     io_req_bits_uop_ldq_idx io_req_bits_uop_pc_lob io_req_bits_uop_pdst io_req_bits_uop_prs1
    //     io_req_bits_uop_rob_idx io_req_bits_uop_stq_idx io_req_bits_uop_taken io_req_bits_uop_uopc
    //     io_req_bits_uop_uses_stq io_req_valid reset
    // execution-unit.scala:259 ALUUnit request steering
    const uint16_t fu_code = in.io_req_bits_uop_fu_code;
    t.alu_req_valid = (in.io_req_valid != 0) &&
      (fu_code == kFuAlu || fu_code == kFuJmp ||
       (fu_code == kFuCsr && in.io_req_bits_uop_uopc != boom::uopROCC));
    const bool alu_br_killed = (in.io_brupdate_b1_mispredict_mask & in.io_req_bits_uop_br_mask) != 0;
    t.alu_killed = (in.io_req_bits_kill != 0) || alu_br_killed;

    // functional-unit.scala:305 ALUUnit operand selection and RocketALU evaluation
    const uint32_t imm32 = imm_gen32(in.io_req_bits_uop_imm_packed, in.io_req_bits_uop_ctrl_imm_sel);
    const uint64_t rs1 = (uint64_t)in.io_req_bits_rs1_data;
    const uint64_t rs2 = (uint64_t)in.io_req_bits_rs2_data;
    const uint64_t op1_data = (in.io_req_bits_uop_ctrl_op1_sel == boom::OP1_RS1) ? rs1 : 0ULL;
    uint64_t op2_data = 0ULL;
    switch (in.io_req_bits_uop_ctrl_op2_sel) {
      case boom::OP2_IMM:  op2_data = sext32(imm32); break;
      case boom::OP2_IMMC: op2_data = (uint64_t)(in.io_req_bits_uop_prs1 & 0x1Fu); break;
      case boom::OP2_RS2:  op2_data = rs2; break;
      case boom::OP2_NEXT: op2_data = in.io_req_bits_uop_is_rvc ? 2ULL : 4ULL; break;
      default:             op2_data = 0ULL; break;
    }
    const uint64_t rocket_out = eval_rocket_alu(in.io_req_bits_uop_ctrl_fcn_dw != 0,
                                                in.io_req_bits_uop_ctrl_op_fcn, op1_data, op2_data);
    t.alu_out = (in.io_req_bits_uop_uopc == boom::uopMOV) ? rs2 : rocket_out;

    // functional-unit.scala:342 ALUUnit branch resolution
    const bool br_eq  = (rs1 == rs2);
    const bool br_ltu = (rs1 < rs2);
    const bool rs1_neg = ((rs1 >> 63) & 1ULL) != 0;
    const bool rs2_neg = ((rs2 >> 63) & 1ULL) != 0;
    const bool br_lt  = (rs1_neg == rs2_neg) ? br_ltu : rs1_neg;
    uint8_t pc_sel = boom::PC_PLUS4;
    switch (in.io_req_bits_uop_ctrl_br_type) {
      case boom::BR_NE:  pc_sel = !br_eq  ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_EQ:  pc_sel =  br_eq  ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_GE:  pc_sel = !br_lt  ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_GEU: pc_sel = !br_ltu ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_LT:  pc_sel =  br_lt  ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_LTU: pc_sel =  br_ltu ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_J:   pc_sel = boom::PC_BRJMP; break;
      case boom::BR_JR:  pc_sel = boom::PC_JALR; break;
      default:           pc_sel = boom::PC_PLUS4; break;
    }
    const bool is_br   = t.alu_req_valid && !t.alu_killed && (in.io_req_bits_uop_is_br != 0) && (in.io_req_bits_uop_is_sfb == 0);
    const bool is_jalr = t.alu_req_valid && !t.alu_killed && (in.io_req_bits_uop_is_jalr != 0);
    const bool is_jal  = t.alu_req_valid && !t.alu_killed && (in.io_req_bits_uop_is_jal != 0);
    const bool brinfo_valid = is_br || is_jalr;
    const bool mispredict = brinfo_valid && ((pc_sel == boom::PC_BRJMP) ? (in.io_req_bits_uop_taken == 0)
                                           : (pc_sel == boom::PC_PLUS4 && (in.io_req_bits_uop_taken != 0)));
    const bool is_taken = t.alu_req_valid && !t.alu_killed &&
                          ((in.io_req_bits_uop_is_br != 0) || (in.io_req_bits_uop_is_jalr != 0) || is_jal) &&
                          (pc_sel != boom::PC_PLUS4);

    boom::MicroOp req_uop{};
    ALUExeUnit_2_io::load_io_req_bits_uop(in, req_uop);
    ALUExeUnit_2_io::store_io_brinfo_uop(out, req_uop);
    out.io_brinfo_valid = brinfo_valid ? 1 : 0;
    out.io_brinfo_mispredict = mispredict ? 1 : 0;
    out.io_brinfo_taken = is_taken ? 1 : 0;
    out.io_brinfo_cfi_type = is_jalr ? boom::CFI_JALR : (is_br ? boom::CFI_BR : boom::CFI_X);
    out.io_brinfo_pc_sel = pc_sel;
    out.io_brinfo_target_offset = imm32 & 0x1FFFFFu;

    // functional-unit.scala:440 ALUUnit bypass stage 0
    out.io_bypass_0_valid = t.alu_req_valid ? 1 : 0;
    out.io_bypass_0_bits_uop_pdst = in.io_req_bits_uop_pdst;
    out.io_bypass_0_bits_uop_dst_rtype = in.io_req_bits_uop_dst_rtype;
    out.io_bypass_0_bits_data = llmcpp::u128{t.alu_out};

    // functional-unit.scala:675 DivUnit + Multiplier.scala:38 MulDiv combinational
    t.div_req_valid = (in.io_req_valid != 0) && ((fu_code & kFuDiv) != 0);
    const bool muldiv_req_ready = (q.muldiv_state == kSReady);
    t.div_enq_fire = muldiv_req_ready && t.div_req_valid;
    const uint16_t div_br_mask_sel = t.div_enq_fire ? in.io_req_bits_uop_br_mask : q.div_r_uop_br_mask;
    t.div_do_kill = ((in.io_brupdate_b1_mispredict_mask & div_br_mask_sel) != 0) || (in.io_req_bits_kill != 0);

    t.muldiv_resp_valid = (q.muldiv_state == kSDoneMul || q.muldiv_state == kSDoneDiv);
    const bool div_resp_valid = t.muldiv_resp_valid && !t.div_do_kill;

    t.alu_resp_valid = (q.alu_r_valids_0 != 0) && ((in.io_brupdate_b1_mispredict_mask & q.alu_r_uop_br_mask) == 0);
    t.div_resp_ready = !t.alu_resp_valid;

    const llmcpp::u128 mask65 = (llmcpp::u128{1} << 65) - 1;
    t.muldiv_sub = ((q.muldiv_rem_hi & mask65) - q.muldiv_divisor) & mask65;
    t.muldiv_result = q.muldiv_resHi ? (uint64_t)((q.muldiv_rem_hi >> 1) & 0xFFFFFFFFFFFFFFFFULL) : q.muldiv_rem_lo;
    t.muldiv_divby0 = (q.muldiv_count == 0) && (((t.muldiv_sub >> 64) & 1) == 0);
    const uint8_t eout_pos_t = (uint8_t)((log2_64(q.muldiv_rem_lo) - log2_64((uint64_t)(q.muldiv_divisor & 0xFFFFFFFFFFFFFFFFULL))) & 0x3Fu);
    t.muldiv_eout_shift = (~eout_pos_t) & 0x3Fu;
    t.muldiv_eout = (q.muldiv_count == 0) && !t.muldiv_divby0 && (eout_pos_t != 0x3Fu);

    const uint64_t lo_out = (q.muldiv_req_dw || ((q.muldiv_state & 1u) != 0))
                          ? (t.muldiv_result & 0xFFFFFFFFULL)
                          : (t.muldiv_result >> 32);
    const uint64_t div_resp_data = q.muldiv_req_dw
                                 ? (((t.muldiv_result >> 32) << 32) | lo_out)
                                 : sext32(lo_out);

    // execution-unit.scala:247,410 ALUExeUnit fu_types & iresp mux
    const bool div_busy = !muldiv_req_ready || t.div_req_valid;
    out.io_fu_types = (uint16_t)(kFuAlu | kFuCsr | (div_busy ? 0 : kFuDiv));

    out.io_iresp_valid = (t.alu_resp_valid || div_resp_valid) ? 1 : 0;
    if (t.alu_resp_valid) {
      out.io_iresp_bits_uop_rob_idx    = q.alu_r_uop_rob_idx;
      out.io_iresp_bits_uop_pdst       = q.alu_r_uop_pdst;
      out.io_iresp_bits_uop_bypassable = q.alu_r_uop_bypassable;
      out.io_iresp_bits_uop_is_amo     = q.alu_r_uop_is_amo;
      out.io_iresp_bits_uop_uses_stq   = q.alu_r_uop_uses_stq;
      out.io_iresp_bits_uop_dst_rtype  = q.alu_r_uop_dst_rtype;
      out.io_iresp_bits_data           = llmcpp::u128{q.alu_r_data_0};
    } else {
      out.io_iresp_bits_uop_rob_idx    = q.div_r_uop_rob_idx;
      out.io_iresp_bits_uop_pdst       = q.div_r_uop_pdst;
      out.io_iresp_bits_uop_bypassable = q.div_r_uop_bypassable;
      out.io_iresp_bits_uop_is_amo     = q.div_r_uop_is_amo;
      out.io_iresp_bits_uop_uses_stq   = q.div_r_uop_uses_stq;
      out.io_iresp_bits_uop_dst_rtype  = q.div_r_uop_dst_rtype;
      out.io_iresp_bits_data           = llmcpp::u128{div_resp_data};
    }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // functional-unit.scala:236,423 ALUUnit pipeline register update
    const auto br_keep_mask = (boom_cfg::uint_for_t<boom_cfg::kMaxBrCount>)chisel::low_mask(boom_cfg::kMaxBrCount);
    d.alu_r_valids_0 = in.reset ? 0 : ((t.alu_req_valid && !t.alu_killed) ? 1 : 0);
    d.alu_r_uop_ctrl_csr_cmd = in.io_req_bits_uop_ctrl_csr_cmd;
    d.alu_r_uop_br_mask = (in.io_req_bits_uop_br_mask & ~in.io_brupdate_b1_resolve_mask) & br_keep_mask;
    d.alu_r_uop_imm_packed = in.io_req_bits_uop_imm_packed;
    d.alu_r_uop_rob_idx = in.io_req_bits_uop_rob_idx;
    d.alu_r_uop_pdst = in.io_req_bits_uop_pdst;
    d.alu_r_uop_bypassable = in.io_req_bits_uop_bypassable;
    d.alu_r_uop_is_amo = in.io_req_bits_uop_is_amo;
    d.alu_r_uop_uses_stq = in.io_req_bits_uop_uses_stq;
    d.alu_r_uop_dst_rtype = in.io_req_bits_uop_dst_rtype;
    d.alu_r_data_0 = t.alu_out;

    // functional-unit.scala:650 IterativeFunctionalUnit (DivUnit) r_uop update
    const uint16_t div_br_src = t.div_enq_fire ? in.io_req_bits_uop_br_mask : q.div_r_uop_br_mask;
    d.div_r_uop_br_mask = (div_br_src & ~in.io_brupdate_b1_resolve_mask) & br_keep_mask;
    if (t.div_enq_fire) {
      d.div_r_uop_rob_idx    = in.io_req_bits_uop_rob_idx;
      d.div_r_uop_pdst       = in.io_req_bits_uop_pdst;
      d.div_r_uop_bypassable = in.io_req_bits_uop_bypassable;
      d.div_r_uop_is_amo     = in.io_req_bits_uop_is_amo;
      d.div_r_uop_uses_stq   = in.io_req_bits_uop_uses_stq;
      d.div_r_uop_dst_rtype  = in.io_req_bits_uop_dst_rtype;
    }

    // Multiplier.scala:82 MulDiv state machine and datapath update
    const bool muldiv_req_fire = t.div_enq_fire && !t.div_do_kill;
    const uint8_t fn = in.io_req_bits_uop_ctrl_op_fcn;
    const bool fn0 = ((fn >> 0) & 1u) != 0;
    const bool fn1 = ((fn >> 1) & 1u) != 0;
    const bool fn2 = ((fn >> 2) & 1u) != 0;
    const bool cmd_mul = !fn2;
    const bool cmd_hi  = (fn0 && !fn2) || fn1;
    const bool lhs_signed = !fn0 || (!fn1 && !fn2);
    const bool rhs_signed = (!fn1 && !fn2) || (!fn0 && fn2);
    const bool dw = (in.io_req_bits_uop_ctrl_fcn_dw != 0);
    const uint64_t in1 = (uint64_t)in.io_req_bits_rs1_data;
    const uint64_t in2 = (uint64_t)in.io_req_bits_rs2_data;
    const bool lhs_sign = lhs_signed && (dw ? (((in1 >> 63) & 1ULL) != 0) : (((in1 >> 31) & 1ULL) != 0));
    const bool rhs_sign = rhs_signed && (dw ? (((in2 >> 63) & 1ULL) != 0) : (((in2 >> 31) & 1ULL) != 0));

    if (in.reset) {
      d.muldiv_state = kSReady;
    } else if (muldiv_req_fire) {
      d.muldiv_state = cmd_mul ? kSMul : ((lhs_sign || rhs_sign) ? kSNegInputs : kSDiv);
    } else if ((t.div_resp_ready && t.muldiv_resp_valid) || t.div_do_kill) {
      d.muldiv_state = kSReady;
    } else if (q.muldiv_state == kSDiv && q.muldiv_count == 64) {
      d.muldiv_state = q.muldiv_neg_out ? kSNegOutput : kSDoneDiv;
    } else if (q.muldiv_state == kSMul && q.muldiv_count == 63) {
      d.muldiv_state = kSDoneMul;
    } else if (q.muldiv_state == kSNegOutput) {
      d.muldiv_state = kSDoneDiv;
    } else if (q.muldiv_state == kSNegInputs) {
      d.muldiv_state = kSDiv;
    }

    if (muldiv_req_fire) {
      d.muldiv_req_dw = dw ? 1 : 0;
      d.muldiv_count = (cmd_mul && !dw) ? 32 : 0;
      d.muldiv_isHi = cmd_hi ? 1 : 0;
      const uint64_t rhs_ext = dw ? in2 : ((rhs_sign ? 0xFFFFFFFF00000000ULL : 0ULL) | (in2 & 0xFFFFFFFFULL));
      const uint64_t lhs_ext = dw ? in1 : ((lhs_sign ? 0xFFFFFFFF00000000ULL : 0ULL) | (in1 & 0xFFFFFFFFULL));
      d.muldiv_divisor = (rhs_sign ? (llmcpp::u128{1} << 64) : llmcpp::u128{0}) | llmcpp::u128{rhs_ext};
      d.muldiv_rem_hi = 0;
      d.muldiv_rem_lo = lhs_ext;
    } else {
      if (q.muldiv_state == kSDiv) {
        if (t.muldiv_eout) {
          d.muldiv_count = t.muldiv_eout_shift;
          const llmcpp::u128 shifted = llmcpp::u128{q.muldiv_rem_lo} << t.muldiv_eout_shift;
          d.muldiv_rem_lo = (uint64_t)shifted;
          d.muldiv_rem_hi = (shifted >> 64) & ((llmcpp::u128{1} << 63) - 1);
        } else {
          d.muldiv_count = (uint8_t)((q.muldiv_count + 1) & 0x7Fu);
          const bool borrow = ((t.muldiv_sub >> 64) & 1) != 0;
          d.muldiv_rem_lo = (q.muldiv_rem_lo << 1) | (borrow ? 0ULL : 1ULL);
          const uint64_t bit64 = (q.muldiv_rem_lo >> 63) & 1ULL;
          const uint64_t hi64 = borrow ? (uint64_t)(q.muldiv_rem_hi & 0xFFFFFFFFFFFFFFFFULL) : (uint64_t)t.muldiv_sub;
          d.muldiv_rem_hi = (llmcpp::u128{hi64} << 1) | llmcpp::u128{bit64};
        }
      } else if (q.muldiv_state == kSMul) {
        d.muldiv_count = (uint8_t)((q.muldiv_count + 1) & 0x7Fu);
        const llmcpp::u128 mask66 = (llmcpp::u128{1} << 66) - 1;
        const llmcpp::u128 mask65 = (llmcpp::u128{1} << 65) - 1;
        const llmcpp::u128 m0 = ((q.muldiv_rem_hi & 1) != 0)
                              ? (((llmcpp::u128{1} << 66) - 2) | llmcpp::u128{q.muldiv_rem_lo & 1ULL})
                              : llmcpp::u128{q.muldiv_rem_lo & 1ULL};
        const llmcpp::u128 d66 = q.muldiv_divisor | ((((q.muldiv_divisor >> 64) & 1) != 0) ? (llmcpp::u128{1} << 65) : llmcpp::u128{0});
        const llmcpp::u128 accum_hi = (q.muldiv_rem_hi >> 1) & mask65;
        const llmcpp::u128 accum66 = accum_hi | ((((accum_hi >> 64) & 1) != 0) ? (llmcpp::u128{1} << 65) : llmcpp::u128{0});
        const llmcpp::u128 prod = (m0 * d66 + accum66) & mask66;
        d.muldiv_rem_lo = ((uint64_t)(prod & 1) << 63) | (q.muldiv_rem_lo >> 1);
        const uint64_t next_mplier_sign = (q.muldiv_count == 0x3E && q.muldiv_neg_out != 0) ? 1ULL : 0ULL;
        d.muldiv_rem_hi = ((prod >> 1) << 1) | llmcpp::u128{next_mplier_sign};
      } else if (q.muldiv_state == kSNegOutput || (q.muldiv_state == kSNegInputs && ((q.muldiv_rem_lo >> 63) & 1ULL) != 0)) {
        d.muldiv_rem_lo = 0ULL - t.muldiv_result;
        d.muldiv_rem_hi = 0;
      }
      if (q.muldiv_state == kSNegInputs && ((q.muldiv_divisor >> 63) & 1) != 0) {
        d.muldiv_divisor = t.muldiv_sub;
      }
    }

    if (muldiv_req_fire) {
      d.muldiv_neg_out = (cmd_hi ? lhs_sign : (lhs_sign != rhs_sign)) ? 1 : 0;
    } else if (q.muldiv_state == kSDiv && t.muldiv_divby0 && q.muldiv_isHi == 0) {
      d.muldiv_neg_out = 0;
    }

    if (muldiv_req_fire) {
      d.muldiv_resHi = 0;
    } else if ((q.muldiv_state == kSDiv && q.muldiv_count == 64) || (q.muldiv_state == kSMul && q.muldiv_count == 63)) {
      d.muldiv_resHi = q.muldiv_isHi;
    } else if (q.muldiv_state == kSNegOutput) {
      d.muldiv_resHi = 0;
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
static_assert(std::is_same_v<ALUExeUnit_2::In, ALUExeUnit_2_In> && std::is_same_v<ALUExeUnit_2::Out, ALUExeUnit_2_Out> && ALUExeUnit_2::kFrameV3, "ALUExeUnit_2: the generated frame was changed");
