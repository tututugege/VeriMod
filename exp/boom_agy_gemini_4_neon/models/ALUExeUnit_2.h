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
    // ALUUnit (PipelinedFunctionalUnit, numStages = 1)
    uint8_t alu_r_valid{};
    uint8_t alu_r_ctrl_csr_cmd{};
    boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> alu_r_br_mask{};
    uint32_t alu_r_imm_packed{};
    uint8_t alu_r_rob_idx{};
    uint8_t alu_r_pdst{};
    uint8_t alu_r_bypassable{};
    uint8_t alu_r_is_amo{};
    uint8_t alu_r_uses_stq{};
    uint8_t alu_r_dst_rtype{};
    uint64_t alu_r_data{};

    // DivUnit (IterativeFunctionalUnit)
    boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> div_r_br_mask{};
    uint8_t div_r_rob_idx{};
    uint8_t div_r_pdst{};
    uint8_t div_r_bypassable{};
    uint8_t div_r_is_amo{};
    uint8_t div_r_uses_stq{};
    uint8_t div_r_dst_rtype{};

    // MulDiv (Rocket iterative divider/multiplier, width = 64, unroll = 1, divEarlyOut = true)
    uint8_t md_state{};
    uint8_t md_req_dw{};
    uint8_t md_count{};
    uint8_t md_neg_out{};
    uint8_t md_is_hi{};
    uint8_t md_res_hi{};
    llmcpp::u128 md_divisor{};   // 65 bits
    uint64_t md_rem_lo{};        // remainder[63:0]
    llmcpp::u128 md_rem_hi{};    // remainder[129:64] (66 bits)
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    uint64_t alu_out{};
    uint64_t md_result{};
    bool alu_req_valid{};
    bool alu_resp_valid{};
    bool alu_killed{};
    bool div_req_valid{};
    bool div_req_fire{};
    bool div_do_kill{};
    bool md_resp_valid{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models ALUExeUnit (hasAlu=true, hasCSR=true, hasDiv=true, numStages=1, isJmpUnit=false)
    // with ALUUnit (RocketALU) and DivUnit (Rocket MulDiv, unroll=1, divEarlyOut=true).
    // - ph_state: CSR addr/cmd directly from ALUUnit pipeline register.
    // - ph_0: ALU datapath, branch resolution, bypass, MulDiv response, and iresp arbitration.
    // - ph_next: ALUUnit 1-stage pipeline, DivUnit uop register, and MulDiv iterative FSM.

    // FUConstants (functional-unit.scala:32)
    static constexpr uint16_t kFuAlu = 1u;
    static constexpr uint16_t kFuJmp = 2u;
    static constexpr uint16_t kFuDiv = 16u;
    static constexpr uint16_t kFuCsr = 32u;

    // Rocket ALU function codes (ALU.scala:12)
    static constexpr uint8_t kFnAdd  = 0u;
    static constexpr uint8_t kFnSl   = 1u;
    static constexpr uint8_t kFnXor  = 4u;
    static constexpr uint8_t kFnSr   = 5u;
    static constexpr uint8_t kFnOr   = 6u;
    static constexpr uint8_t kFnAnd  = 7u;
    static constexpr uint8_t kFnSub  = 10u;
    static constexpr uint8_t kFnSra  = 11u;
    static constexpr uint8_t kFnSlt  = 12u;
    static constexpr uint8_t kFnSgeu = 15u;
    static constexpr uint8_t kFnBext = 19u;
    static constexpr uint8_t kFnAndn = 24u;
    static constexpr uint8_t kFnOrn  = 25u;
    static constexpr uint8_t kFnXnor = 26u;

    // MulDiv FSM states (Multiplier.scala:47)
    static constexpr uint8_t kMdReady     = 0u;
    static constexpr uint8_t kMdNegInputs = 1u;
    static constexpr uint8_t kMdMul       = 2u;
    static constexpr uint8_t kMdDiv       = 3u;
    static constexpr uint8_t kMdNegOutput = 5u;
    static constexpr uint8_t kMdDoneMul   = 6u;
    static constexpr uint8_t kMdDoneDiv   = 7u;

    static constexpr uint32_t kBrMaskAll = uint32_t(chisel::low_mask(boom_cfg::kMaxBrCount));

    // util.scala:269 ImmGen: unpack BOOM's 20-bit packed immediate into 32-bit signed immediate
    LLMCPP_HELPER uint32_t imm_gen(uint32_t ip, uint8_t isel) {
      const uint32_t sign   = (ip >> (boom::LONGEST_IMM_SZ - 1)) & 1u;
      const uint32_t i30_20 = (isel == boom::IS_U) ? ((ip >> 8) & 0x7FFu) : (sign ? 0x7FFu : 0u);
      const uint32_t i19_12 = (isel == boom::IS_U || isel == boom::IS_J) ? (ip & 0xFFu) : (sign ? 0xFFu : 0u);
      const uint32_t i11    = (isel == boom::IS_U) ? 0u
                            : ((isel == boom::IS_J || isel == boom::IS_B) ? ((ip >> 8) & 1u) : sign);
      const uint32_t i10_1  = (isel == boom::IS_U) ? 0u : ((ip >> 9) & 0x3FFu);
      const uint32_t i0     = (isel == boom::IS_S || isel == boom::IS_I) ? ((ip >> 8) & 1u) : 0u;
      return (sign << 31) | (i30_20 << 20) | (i19_12 << 12) | (i11 << 11) | (i10_1 << 1) | i0;
    }

    // ALU.scala:77 RocketALU (xLen=64, useZbb=false, useZbs=false, usingConditionalZero=false)
    LLMCPP_HELPER uint64_t rocket_alu(bool dw64, uint8_t fn, uint64_t in1, uint64_t in2) {
      const bool is_sub = ((fn >> 3) & 1u) != 0u;
      const uint64_t in2_inv = is_sub ? ~in2 : in2;
      const uint64_t adder_out = in1 + in2_inv + (is_sub ? 1ull : 0ull);
      if (fn == kFnAdd || fn == kFnSub) {
        return dw64 ? adder_out : uint64_t(int64_t(int32_t(adder_out)));
      }

      const bool in1_msb = ((in1 >> 63) & 1u) != 0u;
      const bool in2_msb = ((in2 >> 63) & 1u) != 0u;
      const bool slt = (in1_msb == in2_msb) ? (((adder_out >> 63) & 1u) != 0u)
                                            : ((((fn >> 1) & 1u) != 0u) ? in2_msb : in1_msb);
      const uint64_t cmp_out = (fn >= kFnSlt && fn <= kFnSgeu && slt) ? 1ull : 0ull;

      const uint64_t logic_xor = (fn == kFnXor || fn == kFnOr || fn == kFnOrn || fn == kFnXnor) ? (in1 ^ in2_inv) : 0ull;
      const uint64_t logic_and = (fn == kFnOr || fn == kFnAnd || fn == kFnOrn || fn == kFnAndn) ? (in1 & in2_inv) : 0ull;

      uint64_t shout = 0ull;
      if (fn == kFnSr || fn == kFnSra || fn == kFnBext || fn == kFnSl) {
        const uint32_t shamt = uint32_t(in2 & 0x1Fu) | (dw64 ? uint32_t(in2 & 0x20u) : 0u);
        const uint64_t shin_hi = dw64 ? (in1 & 0xFFFFFFFF00000000ull)
                                      : ((is_sub && (((in1 >> 31) & 1u) != 0u)) ? 0xFFFFFFFF00000000ull : 0ull);
        const uint64_t shin_r = shin_hi | (in1 & 0xFFFFFFFFull);
        if (fn == kFnSl) {
          shout = shin_r << shamt;
        } else {
          const bool arith_sign = is_sub && (((shin_r >> 63) & 1u) != 0u);
          shout = (shamt == 0u) ? shin_r : ((shin_r >> shamt) | (arith_sign ? (~0ull << (64u - shamt)) : 0ull));
        }
      }

      const uint64_t out = cmp_out | logic_xor | logic_and | shout;
      return dw64 ? out : uint64_t(int64_t(int32_t(out)));
    }

    // Multiplier.scala:148 Chisel Log2(x, 64): highest set bit index, 0 when x == 0
    LLMCPP_HELPER uint32_t log2_64(uint64_t x) {
      return x ? (63u - uint32_t(__builtin_clzll(x))) : 0u;
    }

    LLMCPP_HELPER bool is_killed_by_branch(uint32_t mispredict_mask, uint32_t br_mask) {
      return (mispredict_mask & br_mask) != 0u;
    }

    LLMCPP_HELPER boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> get_new_br_mask(uint32_t resolve_mask, uint32_t br_mask) {
      return boom_cfg::uint_for_t<boom_cfg::kMaxBrCount>(br_mask & ~resolve_mask & kBrMaskAll);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   io_iresp_bits_uop_csr_addr io_iresp_bits_uop_ctrl_csr_cmd
    // execution-unit.scala:419 pulled out from ALUUnit response for critical path
    (void)t;
    out.io_iresp_bits_uop_csr_addr = uint16_t((q.alu_r_imm_packed >> 8) & chisel::low_mask(boom::CSR_ADDR_SZ));
    out.io_iresp_bits_uop_ctrl_csr_cmd = q.alu_r_ctrl_csr_cmd;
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
    const uint64_t rs1 = uint64_t(in.io_req_bits_rs1_data);
    const uint64_t rs2 = uint64_t(in.io_req_bits_rs2_data);

    // execution-unit.scala:260 ALUUnit request decode
    const bool alu_req_valid = in.io_req_valid && (
        in.io_req_bits_uop_fu_code == kFuAlu ||
        in.io_req_bits_uop_fu_code == kFuJmp ||
        (in.io_req_bits_uop_fu_code == kFuCsr && in.io_req_bits_uop_uopc != boom::uopROCC));
    const bool alu_killed = (in.io_req_bits_kill != 0u) ||
        is_killed_by_branch(in.io_brupdate_b1_mispredict_mask, in.io_req_bits_uop_br_mask);

    // functional-unit.scala:305 ALUUnit operands and RocketALU
    const uint32_t imm32 = imm_gen(in.io_req_bits_uop_imm_packed, in.io_req_bits_uop_ctrl_imm_sel);
    const uint64_t op1_data = (in.io_req_bits_uop_ctrl_op1_sel == boom::OP1_RS1) ? rs1 : 0ull;
    uint64_t op2_data = 0ull;
    if (in.io_req_bits_uop_ctrl_op2_sel == boom::OP2_IMM) {
      op2_data = uint64_t(int64_t(int32_t(imm32)));
    } else if (in.io_req_bits_uop_ctrl_op2_sel == boom::OP2_IMMC) {
      op2_data = uint64_t(in.io_req_bits_uop_prs1 & 0x1Fu);
    } else if (in.io_req_bits_uop_ctrl_op2_sel == boom::OP2_RS2) {
      op2_data = rs2;
    } else if (in.io_req_bits_uop_ctrl_op2_sel == boom::OP2_NEXT) {
      op2_data = in.io_req_bits_uop_is_rvc ? 2ull : 4ull;
    }

    const uint64_t alu_res = rocket_alu(in.io_req_bits_uop_ctrl_fcn_dw != 0u,
                                        in.io_req_bits_uop_ctrl_op_fcn, op1_data, op2_data);
    const uint64_t alu_out = (in.io_req_bits_uop_uopc == boom::uopMOV) ? rs2 : alu_res;

    // functional-unit.scala:342 Branch resolution
    const bool br_eq  = (rs1 == rs2);
    const bool br_ltu = (rs1 < rs2);
    const bool br_lt  = (int64_t(rs1) < int64_t(rs2));
    uint8_t pc_sel = boom::PC_PLUS4;
    switch (in.io_req_bits_uop_ctrl_br_type) {
      case boom::BR_NE:  pc_sel = !br_eq  ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_EQ:  pc_sel =  br_eq  ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_GE:  pc_sel = !br_lt  ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_GEU: pc_sel = !br_ltu ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_LT:  pc_sel =  br_lt  ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_LTU: pc_sel =  br_ltu ? boom::PC_BRJMP : boom::PC_PLUS4; break;
      case boom::BR_J:   pc_sel = boom::PC_BRJMP; break;
      case boom::BR_JR:  pc_sel = boom::PC_JALR;  break;
      default:           pc_sel = boom::PC_PLUS4; break;
    }

    const bool is_br   = alu_req_valid && !alu_killed && (in.io_req_bits_uop_is_br != 0u) && (in.io_req_bits_uop_is_sfb == 0u);
    const bool is_jalr = alu_req_valid && !alu_killed && (in.io_req_bits_uop_is_jalr != 0u);
    const bool brinfo_valid = is_br || is_jalr;
    const bool mispredict = brinfo_valid && (
        (pc_sel == boom::PC_BRJMP) ? (in.io_req_bits_uop_taken == 0u)
                                   : ((pc_sel == boom::PC_PLUS4) && (in.io_req_bits_uop_taken != 0u)));
    const bool is_taken = alu_req_valid && !alu_killed &&
        ((in.io_req_bits_uop_is_br != 0u) || (in.io_req_bits_uop_is_jalr != 0u) || (in.io_req_bits_uop_is_jal != 0u)) &&
        (pc_sel != boom::PC_PLUS4);

    out.io_brinfo_valid = brinfo_valid ? 1u : 0u;
    out.io_brinfo_mispredict = mispredict ? 1u : 0u;
    out.io_brinfo_taken = is_taken ? 1u : 0u;
    out.io_brinfo_cfi_type = is_jalr ? boom::CFI_JALR : (is_br ? boom::CFI_BR : boom::CFI_X);
    out.io_brinfo_pc_sel = pc_sel;
    out.io_brinfo_target_offset = imm32 & 0x1FFFFFu;
    out.io_brinfo_uop_is_rvc = in.io_req_bits_uop_is_rvc;
    out.io_brinfo_uop_br_mask = in.io_req_bits_uop_br_mask;
    out.io_brinfo_uop_br_tag = in.io_req_bits_uop_br_tag;
    out.io_brinfo_uop_ftq_idx = in.io_req_bits_uop_ftq_idx;
    out.io_brinfo_uop_edge_inst = in.io_req_bits_uop_edge_inst;
    out.io_brinfo_uop_pc_lob = in.io_req_bits_uop_pc_lob;
    out.io_brinfo_uop_rob_idx = in.io_req_bits_uop_rob_idx;
    out.io_brinfo_uop_ldq_idx = in.io_req_bits_uop_ldq_idx;
    out.io_brinfo_uop_stq_idx = in.io_req_bits_uop_stq_idx;

    // functional-unit.scala:464 ALU bypass (stage 0)
    out.io_bypass_0_valid = alu_req_valid ? 1u : 0u;
    out.io_bypass_0_bits_uop_pdst = in.io_req_bits_uop_pdst;
    out.io_bypass_0_bits_uop_dst_rtype = in.io_req_bits_uop_dst_rtype;
    out.io_bypass_0_bits_data = llmcpp::u128(alu_out);

    // functional-unit.scala:254 ALUUnit response
    const bool alu_resp_valid = (q.alu_r_valid != 0u) &&
        !is_killed_by_branch(in.io_brupdate_b1_mispredict_mask, q.alu_r_br_mask);

    // execution-unit.scala:356 & functional-unit.scala:645 DivUnit + MulDiv response
    const bool div_req_valid = (in.io_req_valid != 0u) && ((in.io_req_bits_uop_fu_code & kFuDiv) != 0u);
    const bool md_req_ready = (q.md_state == kMdReady);
    const bool div_req_fire = md_req_ready && div_req_valid;
    const bool div_do_kill = div_req_fire
        ? (is_killed_by_branch(in.io_brupdate_b1_mispredict_mask, in.io_req_bits_uop_br_mask) || (in.io_req_bits_kill != 0u))
        : (is_killed_by_branch(in.io_brupdate_b1_mispredict_mask, q.div_r_br_mask) || (in.io_req_bits_kill != 0u));

    const bool md_resp_valid = (q.md_state == kMdDoneMul) || (q.md_state == kMdDoneDiv);
    const bool div_resp_valid = md_resp_valid && !div_do_kill;

    // Multiplier.scala:84 & 175 MulDiv output formatting
    const uint64_t md_result = (q.md_res_hi != 0u) ? uint64_t(q.md_rem_hi >> 1) : q.md_rem_lo;
    const bool md_half_w = (q.md_req_dw == 0u);
    const bool md_out_mul = ((q.md_state & 1u) == 0u);
    const uint32_t md_lo_out = (md_half_w && md_out_mul) ? uint32_t(md_result >> 32) : uint32_t(md_result);
    const uint32_t md_hi_out = md_half_w ? (((md_lo_out >> 31) != 0u) ? 0xFFFFFFFFu : 0u) : uint32_t(md_result >> 32);
    const uint64_t md_resp_data = (uint64_t(md_hi_out) << 32) | uint64_t(md_lo_out);

    // execution-unit.scala:244 & 374 io.fu_types
    const bool div_busy = !md_req_ready || div_req_valid;
    out.io_fu_types = uint16_t(kFuAlu | kFuCsr | (div_busy ? 0u : kFuDiv));

    // execution-unit.scala:407 Write Port #0 (PriorityMux: ALUUnit before DivUnit)
    out.io_iresp_valid = (alu_resp_valid || div_resp_valid) ? 1u : 0u;
    out.io_iresp_bits_data = llmcpp::u128(alu_resp_valid ? q.alu_r_data : md_resp_data);
    out.io_iresp_bits_uop_rob_idx = alu_resp_valid ? q.alu_r_rob_idx : q.div_r_rob_idx;
    out.io_iresp_bits_uop_pdst = alu_resp_valid ? q.alu_r_pdst : q.div_r_pdst;
    out.io_iresp_bits_uop_bypassable = alu_resp_valid ? q.alu_r_bypassable : q.div_r_bypassable;
    out.io_iresp_bits_uop_is_amo = alu_resp_valid ? q.alu_r_is_amo : q.div_r_is_amo;
    out.io_iresp_bits_uop_uses_stq = alu_resp_valid ? q.alu_r_uses_stq : q.div_r_uses_stq;
    out.io_iresp_bits_uop_dst_rtype = alu_resp_valid ? q.alu_r_dst_rtype : q.div_r_dst_rtype;

    // Save values reused in ph_next
    t.alu_out = alu_out;
    t.md_result = md_result;
    t.alu_req_valid = alu_req_valid;
    t.alu_resp_valid = alu_resp_valid;
    t.alu_killed = alu_killed;
    t.div_req_valid = div_req_valid;
    t.div_req_fire = div_req_fire;
    t.div_do_kill = div_do_kill;
    t.md_resp_valid = md_resp_valid;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // functional-unit.scala:235 & 448 ALUUnit pipeline registers (only r_valids_0 resets)
    d.alu_r_valid = in.reset ? 0u : ((t.alu_req_valid && !t.alu_killed) ? 1u : 0u);
    d.alu_r_ctrl_csr_cmd = in.io_req_bits_uop_ctrl_csr_cmd;
    d.alu_r_br_mask = get_new_br_mask(in.io_brupdate_b1_resolve_mask, in.io_req_bits_uop_br_mask);
    d.alu_r_imm_packed = in.io_req_bits_uop_imm_packed;
    d.alu_r_rob_idx = in.io_req_bits_uop_rob_idx;
    d.alu_r_pdst = in.io_req_bits_uop_pdst;
    d.alu_r_bypassable = in.io_req_bits_uop_bypassable;
    d.alu_r_is_amo = in.io_req_bits_uop_is_amo;
    d.alu_r_uses_stq = in.io_req_bits_uop_uses_stq;
    d.alu_r_dst_rtype = in.io_req_bits_uop_dst_rtype;
    d.alu_r_data = t.alu_out;

    // functional-unit.scala:656 DivUnit uop register (unreset)
    d.div_r_br_mask = get_new_br_mask(in.io_brupdate_b1_resolve_mask,
                                      t.div_req_fire ? in.io_req_bits_uop_br_mask : q.div_r_br_mask);
    if (t.div_req_fire) {
      d.div_r_rob_idx = in.io_req_bits_uop_rob_idx;
      d.div_r_pdst = in.io_req_bits_uop_pdst;
      d.div_r_bypassable = in.io_req_bits_uop_bypassable;
      d.div_r_is_amo = in.io_req_bits_uop_is_amo;
      d.div_r_uses_stq = in.io_req_bits_uop_uses_stq;
      d.div_r_dst_rtype = in.io_req_bits_uop_dst_rtype;
    }

    // Multiplier.scala:83-174 MulDiv iterative FSM
    const bool md_req_fire = (q.md_state == kMdReady) && t.div_req_valid && !t.div_do_kill;
    const bool md_resp_fire = !t.alu_resp_valid && t.md_resp_valid;
    const bool md_kill = t.div_do_kill;

    const llmcpp::u128 kMask65 = (llmcpp::u128(1) << 65) - 1;
    const llmcpp::u128 kMask66 = (llmcpp::u128(1) << 66) - 1;
    const llmcpp::u128 subtractor = ((q.md_rem_hi & kMask65) - q.md_divisor) & kMask65;
    const bool sub_msb = ((subtractor >> 64) & 1) != 0;
    const uint64_t negated_rem = uint64_t(0) - t.md_result;

    // Decode incoming MulDiv request (Multiplier.scala:69, Espresso-minimized on fn[2:0])
    const uint8_t fn0 = in.io_req_bits_uop_ctrl_op_fcn & 1u;
    const uint8_t fn1 = (in.io_req_bits_uop_ctrl_op_fcn >> 1) & 1u;
    const uint8_t fn2 = (in.io_req_bits_uop_ctrl_op_fcn >> 2) & 1u;
    const bool cmd_mul = (fn2 == 0u);
    const bool cmd_hi  = (fn1 != 0u) || ((fn0 != 0u) && (fn2 == 0u));
    const bool lhs_signed = (fn0 == 0u) || ((fn1 == 0u) && (fn2 == 0u));
    const bool rhs_signed = ((fn1 == 0u) && (fn2 == 0u)) || ((fn0 == 0u) && (fn2 != 0u));
    const bool req_dw64 = (in.io_req_bits_uop_ctrl_fcn_dw != 0u);
    const uint64_t rs1 = uint64_t(in.io_req_bits_rs1_data);
    const uint64_t rs2 = uint64_t(in.io_req_bits_rs2_data);
    const bool lhs_sign = lhs_signed && (((req_dw64 ? (rs1 >> 63) : (rs1 >> 31)) & 1u) != 0u);
    const bool rhs_sign = rhs_signed && (((req_dw64 ? (rs2 >> 63) : (rs2 >> 31)) & 1u) != 0u);

    // State register (resets to kMdReady; priority matches Chisel last-when-wins order)
    if (in.reset) {
      d.md_state = kMdReady;
    } else if (md_req_fire) {
      d.md_state = cmd_mul ? kMdMul : ((lhs_sign || rhs_sign) ? kMdNegInputs : kMdDiv);
    } else if (md_resp_fire || md_kill) {
      d.md_state = kMdReady;
    } else if (q.md_state == kMdDiv && q.md_count == 64u) {
      d.md_state = (q.md_neg_out != 0u) ? kMdNegOutput : kMdDoneDiv;
    } else if (q.md_state == kMdMul && q.md_count == 63u) {
      d.md_state = kMdDoneMul;
    } else if (q.md_state == kMdNegOutput) {
      d.md_state = kMdDoneDiv;
    } else if (q.md_state == kMdNegInputs) {
      d.md_state = kMdDiv;
    }

    // Datapath registers of MulDiv (unreset)
    if (md_req_fire) {
      const uint64_t lhs_in = req_dw64 ? rs1 : ((lhs_sign ? 0xFFFFFFFF00000000ull : 0ull) | (rs1 & 0xFFFFFFFFull));
      const uint64_t rhs_in = req_dw64 ? rs2 : ((rhs_sign ? 0xFFFFFFFF00000000ull : 0ull) | (rs2 & 0xFFFFFFFFull));
      d.md_req_dw = in.io_req_bits_uop_ctrl_fcn_dw;
      d.md_count = (cmd_mul && !req_dw64) ? 32u : 0u;
      d.md_is_hi = cmd_hi ? 1u : 0u;
      d.md_res_hi = 0u;
      d.md_neg_out = (cmd_hi ? lhs_sign : (lhs_sign != rhs_sign)) ? 1u : 0u;
      d.md_divisor = (llmcpp::u128(rhs_sign ? 1u : 0u) << 64) | llmcpp::u128(rhs_in);
      d.md_rem_lo = lhs_in;
      d.md_rem_hi = 0;
    } else if (q.md_state == kMdDiv) {
      const bool divby0 = (q.md_count == 0u) && !sub_msb;
      const uint32_t diff_msb = (log2_64(q.md_rem_lo) - log2_64(uint64_t(q.md_divisor))) & 0x3Fu;
      const uint32_t e_out_pos = (~diff_msb) & 0x3Fu;
      const bool e_out = (q.md_count == 0u) && !divby0 && (e_out_pos != 0u);
      if (e_out) {
        d.md_count = uint8_t(e_out_pos);
        const llmcpp::u128 shifted = llmcpp::u128(q.md_rem_lo) << e_out_pos;
        d.md_rem_lo = uint64_t(shifted);
        d.md_rem_hi = shifted >> 64;
      } else {
        d.md_count = uint8_t((q.md_count + 1u) & 0x7Fu);
        const uint64_t next_hi = sub_msb ? uint64_t(q.md_rem_hi) : uint64_t(subtractor);
        d.md_rem_lo = (q.md_rem_lo << 1) | (sub_msb ? 0ull : 1ull);
        d.md_rem_hi = (llmcpp::u128(next_hi) << 1) | llmcpp::u128((q.md_rem_lo >> 63) & 1u);
      }
      if (q.md_count == 64u) {
        d.md_res_hi = q.md_is_hi;
      }
      if (divby0 && (q.md_is_hi == 0u)) {
        d.md_neg_out = 0u;
      }
    } else if (q.md_state == kMdMul) {
      const bool mplier_sign = (q.md_rem_hi & 1) != 0;
      const bool mplier_lsb = (q.md_rem_lo & 1u) != 0u;
      const llmcpp::u128 mplier_val = (mplier_sign ? (~llmcpp::u128(1)) : llmcpp::u128(0)) | llmcpp::u128(mplier_lsb ? 1u : 0u);
      const llmcpp::u128 mpcand = q.md_divisor | (((q.md_divisor >> 64) & 1) ? (~llmcpp::u128(0) << 65) : llmcpp::u128(0));
      const llmcpp::u128 accum_raw = q.md_rem_hi >> 1;
      const llmcpp::u128 accum = accum_raw | (((accum_raw >> 64) & 1) ? (~llmcpp::u128(0) << 65) : llmcpp::u128(0));
      const llmcpp::u128 prod = (mplier_val * mpcand + accum) & kMask66;
      const bool next_mplier_sign = (q.md_count == 62u) && (q.md_neg_out != 0u);
      d.md_count = uint8_t((q.md_count + 1u) & 0x7Fu);
      d.md_rem_lo = (uint64_t(prod & 1) << 63) | (q.md_rem_lo >> 1);
      d.md_rem_hi = ((prod >> 1) << 1) | llmcpp::u128(next_mplier_sign ? 1u : 0u);
      if (q.md_count == 63u) {
        d.md_res_hi = q.md_is_hi;
      }
    } else if (q.md_state == kMdNegOutput) {
      d.md_rem_lo = negated_rem;
      d.md_rem_hi = 0;
      d.md_res_hi = 0u;
    } else if (q.md_state == kMdNegInputs) {
      if ((q.md_rem_lo >> 63) & 1u) {
        d.md_rem_lo = negated_rem;
        d.md_rem_hi = 0;
      }
      if ((q.md_divisor >> 63) & 1) {
        d.md_divisor = subtractor;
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
static_assert(std::is_same_v<ALUExeUnit_2::In, ALUExeUnit_2_In> && std::is_same_v<ALUExeUnit_2::Out, ALUExeUnit_2_Out> && ALUExeUnit_2::kFrameV3, "ALUExeUnit_2: the generated frame was changed");
