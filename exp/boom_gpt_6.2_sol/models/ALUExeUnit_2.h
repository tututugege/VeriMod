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
      struct RespUop {
        boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> br_mask{};
        boom_cfg::uint_for_t<chisel::log2ceil(boom_cfg::kNumRobEntries)> rob_idx{};
        boom_cfg::uint_for_t<chisel::log2ceil(boom_cfg::kNumIntPhysRegisters)> pdst{};
        uint8_t dst_rtype{};
        bool bypassable{}, is_amo{}, uses_stq{};
      };
      RespUop r_uops_0{}, r_uop{};
      bool r_valids_0{};
      uint64_t r_data_0{};
      uint16_t csr_addr{};
      uint8_t csr_cmd{};

      enum DivState { s_ready, s_neg_inputs, s_mul, s_div, s_neg_output, s_done_mul, s_done_div };
      DivState state{};
      uint8_t count{};
      bool req_dw{}, neg_out{}, isHi{}, resHi{};
      llmcpp::u128 divisor{};
      // The iterative datapath splits the remainder at the multiplier sign bit.
      llmcpp::u128 remainder_hi{};
      bool remainder_sign{};
      uint64_t remainder_lo{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      boom::MicroOp uop{};
      uint64_t rs1{}, rs2{}, alu_out{};
      bool alu_req{}, req_killed{}, alu_resp{}, div_fire{}, do_kill{}, div_done{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ALUExeUnit, ALUUnit/RocketALU, and DivUnit/MulDiv. State exposes
    // registered CSR fields; phase 0 computes bypass, branch and writeback;
    // next state advances the ALU stage and the iterative arithmetic engine.
    static constexpr unsigned FU_ALU = 1, FU_JMP = 2, FU_DIV = 16, FU_CSR = 32;
    enum AluFn {
      FN_ADD = 0, FN_SL = 1, FN_MULHSU = 2, FN_MULHU = 3, FN_XOR = 4, FN_SR = 5,
      FN_OR = 6, FN_AND = 7, FN_SUB = 10, FN_SRA = 11, FN_SLT = 12, FN_SGE = 13,
      FN_SLTU = 14, FN_SGEU = 15, FN_BEXT = 19, FN_ANDN = 24, FN_ORN = 25, FN_XNOR = 26,
      FN_MUL = FN_ADD, FN_MULH = FN_SL, FN_DIV = FN_XOR, FN_DIVU = FN_SR,
      FN_REM = FN_OR, FN_REMU = FN_AND
    };

    // execution-unit.scala:276 Request routing (divider selection is a mask test).
    LLMCPP_HELPER void route_request(const In_0& in, const Q& q, Tmp& t) {
      const auto fu_code = t.uop.fu_code;
      t.alu_req = in.io_req_valid && (fu_code == FU_ALU || fu_code == FU_JMP ||
        (fu_code == FU_CSR && t.uop.uopc != boom::uopROCC));
      t.req_killed = in.io_req_bits_kill || (t.uop.br_mask & in.io_brupdate_b1_mispredict_mask);
      t.div_fire = in.io_req_valid && (fu_code & FU_DIV) && q.state == Q::s_ready;
      t.do_kill = t.div_fire ? t.req_killed : in.io_req_bits_kill ||
        (q.r_uop.br_mask & in.io_brupdate_b1_mispredict_mask);
    }

    // execution-unit.scala:409 The last PriorityMux arm drives even when invalid.
    LLMCPP_HELPER void writeback(const Q& q, const Tmp& t, Out_0& out) {
      const auto& uop = t.alu_resp ? q.r_uops_0 : q.r_uop;
      out.io_iresp_valid = t.alu_resp || (t.div_done && !t.do_kill);
      out.io_iresp_bits_data = t.alu_resp ? q.r_data_0 : muldiv_data(q);
      out.io_iresp_bits_uop_rob_idx = uop.rob_idx;
      out.io_iresp_bits_uop_pdst = uop.pdst;
      out.io_iresp_bits_uop_dst_rtype = uop.dst_rtype;
      out.io_iresp_bits_uop_bypassable = uop.bypassable;
      out.io_iresp_bits_uop_is_amo = uop.is_amo;
      out.io_iresp_bits_uop_uses_stq = uop.uses_stq;
    }

    // functional-unit.scala:236,655 Only the response metadata survives elaboration.
    LLMCPP_HELPER void capture_uop(Q::RespUop& dst, const boom::MicroOp& src, unsigned resolve) {
      dst.br_mask = src.br_mask & ~resolve;
      dst.rob_idx = src.rob_idx;
      dst.pdst = src.pdst;
      dst.dst_rtype = src.dst_rtype;
      dst.bypassable = src.bypassable;
      dst.is_amo = src.is_amo;
      dst.uses_stq = src.uses_stq;
    }

    // util.scala:269 Reassemble the packed immediate, then sign-extend.
    LLMCPP_HELPER uint64_t sext(uint64_t value, unsigned width) {
      const auto sign = chisel::onehot(width - 1);
      return ((value & chisel::low_mask(width)) ^ sign) - sign;
    }
    LLMCPP_HELPER uint64_t imm_gen(unsigned packed, unsigned sel) {
      using namespace boom;
      const bool sign = chisel::bit(packed, LONGEST_IMM_SZ - 1);
      if (sel == IS_U) return sext(uint64_t{packed} << 12, 32);
      const unsigned low = ((packed >> 8) & 0x7fe) |
        ((sel == IS_I || sel == IS_S) && chisel::bit(packed, 8));
      const bool bit11 = sel == IS_B || sel == IS_J ? chisel::bit(packed, 8) : sign;
      const unsigned mid = sel == IS_J ? packed & 0xff : chisel::Fill(8, sign);
      return sext((unsigned{sign} << 20) | (mid << 12) | (unsigned{bit11} << 11) | low, 21);
    }

    // functional-unit.scala:305,449 Non-jump operands and the MOV override.
    LLMCPP_HELPER uint64_t alu_data(const Tmp& t, uint64_t imm) {
      using namespace boom;
      const auto& uop = t.uop;
      if (uop.uopc == uopMOV) return t.rs2;
      const uint64_t op1 = uop.ctrl_op1_sel == OP1_RS1 ? t.rs1 : 0;
      uint64_t op2 = 0;
      switch (uop.ctrl_op2_sel) {
        case OP2_RS2: op2 = t.rs2; break;
        case OP2_IMM: op2 = imm; break;
        case OP2_IMMC: op2 = uop.prs1 & chisel::low_mask(5); break;
        case OP2_NEXT: op2 = uop.is_rvc ? 2 : 4; break;
      }
      return rocket_alu(op1, op2, uop.ctrl_op_fcn, uop.ctrl_fcn_dw);
    }

    // functional-unit.scala:342 Condition evaluation and branch resolution.
    LLMCPP_HELPER unsigned branch_pc_sel(unsigned br_type, uint64_t rs1, uint64_t rs2) {
      using namespace boom;
      const int64_t lhs = rs1, rhs = rs2;
      switch (br_type) {
        case BR_NE: return rs1 != rs2 ? PC_BRJMP : PC_PLUS4;
        case BR_EQ: return rs1 == rs2 ? PC_BRJMP : PC_PLUS4;
        case BR_GE: return lhs >= rhs ? PC_BRJMP : PC_PLUS4;
        case BR_GEU: return rs1 >= rs2 ? PC_BRJMP : PC_PLUS4;
        case BR_LT: return lhs < rhs ? PC_BRJMP : PC_PLUS4;
        case BR_LTU: return rs1 < rs2 ? PC_BRJMP : PC_PLUS4;
        case BR_J: return PC_BRJMP;
        case BR_JR: return PC_JALR;
        default: return PC_PLUS4;
      }
    }
    LLMCPP_HELPER void branch_info(const Tmp& t, uint64_t imm, Out_0& out) {
      using namespace boom;
      const auto& uop = t.uop;
      const auto pc_sel = branch_pc_sel(uop.ctrl_br_type, t.rs1, t.rs2);
      const bool live = t.alu_req && !t.req_killed;
      const bool is_br = live && uop.is_br && !uop.is_sfb;
      const bool is_jalr = live && uop.is_jalr;
      out.io_brinfo_target_offset = imm & chisel::low_mask(21);
      out.io_brinfo_valid = is_br || is_jalr;
      out.io_brinfo_taken = live && pc_sel != PC_PLUS4 && (uop.is_br || uop.is_jalr || uop.is_jal);
      out.io_brinfo_pc_sel = pc_sel;
      out.io_brinfo_cfi_type = is_jalr ? CFI_JALR : is_br ? CFI_BR : CFI_X;
      out.io_brinfo_mispredict = (is_br || is_jalr) &&
        (pc_sel == PC_BRJMP ? !uop.taken : pc_sel == PC_PLUS4 && uop.taken);
      ALUExeUnit_2_io::store_io_brinfo_uop(out, uop);
    }

    // ALU.scala:65 RocketALU with Zbb, Zbs and conditional zero disabled.
    LLMCPP_HELPER uint64_t rocket_alu(uint64_t lhs, uint64_t rhs, unsigned fn, bool dw) {
      const unsigned shamt = rhs & chisel::low_mask(dw ? 6 : 5);
      const int64_t slhs = lhs, srhs = rhs;
      uint64_t result = 0;
      switch (fn) {
        case FN_ADD: result = lhs + rhs; break;
        case FN_SUB: result = lhs - rhs; break;
        case FN_SL: result = lhs << shamt; break;
        case FN_SR: case FN_BEXT: result = (lhs & chisel::low_mask(dw ? 64 : 32)) >> shamt; break;
        case FN_SRA: {
          const int64_t shin = dw ? lhs : sext(lhs, 32);
          result = shin >> shamt;
          break;
        }
        case FN_XOR: result = lhs ^ rhs; break;
        case FN_OR: result = lhs | rhs; break;
        case FN_AND: result = lhs & rhs; break;
        case FN_SLT: case FN_SGE: result = slhs < srhs; break;
        case FN_SLTU: case FN_SGEU: result = lhs < rhs; break;
        case FN_ANDN: result = lhs & ~rhs; break;
        case FN_ORN: result = lhs | ~rhs; break;
        case FN_XNOR: result = ~(lhs ^ rhs); break;
      }
      return dw ? result : sext(result, 32);
    }

    static constexpr llmcpp::u128 kBit64 = llmcpp::u128{1} << 64;
    static constexpr llmcpp::u128 kMask65 = (kBit64 << 1) - 1;

    // Multiplier.scala:68,167 Decode and expose the intermediate or final result.
    LLMCPP_HELPER uint64_t div_result(const Q& q) {
      return q.resHi ? q.remainder_hi : q.remainder_lo;
    }
    LLMCPP_HELPER uint64_t muldiv_data(const Q& q) {
      const auto result = div_result(q);
      if (q.req_dw) return result;
      const bool outMul = q.state == Q::s_ready || q.state == Q::s_mul || q.state == Q::s_done_mul;
      return sext(outMul ? result >> 32 : result, 32);
    }
    LLMCPP_HELPER void start_muldiv(const Tmp& t, D& d) {
      const unsigned fn = t.uop.ctrl_op_fcn & 7;
      const bool cmdMul = fn < FN_DIV;
      const bool cmdHi = fn == FN_MULH || fn == FN_MULHSU || fn == FN_MULHU || fn == FN_REM || fn == FN_REMU;
      const bool lhsSigned = fn != FN_MULHU && fn != FN_DIVU && fn != FN_REMU;
      const bool rhsSigned = lhsSigned && fn != FN_MULHSU;
      const bool dw = t.uop.ctrl_fcn_dw;
      const bool lhs_sign = lhsSigned && chisel::bit(t.rs1, dw ? 63 : 31);
      const bool rhs_sign = rhsSigned && chisel::bit(t.rs2, dw ? 63 : 31);
      const uint64_t lhs = dw ? t.rs1 : lhs_sign ? sext(t.rs1, 32) : t.rs1 & chisel::low_mask(32);
      const uint64_t rhs = dw ? t.rs2 : rhs_sign ? sext(t.rs2, 32) : t.rs2 & chisel::low_mask(32);
      d.state = cmdMul ? Q::s_mul : lhs_sign || rhs_sign ? Q::s_neg_inputs : Q::s_div;
      d.req_dw = dw;
      d.count = cmdMul && !dw ? 32 : 0;
      d.isHi = cmdHi;
      d.resHi = false;
      d.neg_out = cmdHi ? lhs_sign : lhs_sign != rhs_sign;
      d.divisor = rhs | (rhs_sign ? kBit64 : 0);
      d.remainder_lo = lhs;
      d.remainder_hi = 0;
      d.remainder_sign = false;
    }

    // Multiplier.scala:106 Radix-2 multiply with a signed final multiplier digit.
    LLMCPP_HELPER void multiply_step(const Q& q, D& d) {
      const auto accum = (q.remainder_hi ^ kBit64) - kBit64;
      const auto mpcand = (q.divisor ^ kBit64) - kBit64;
      const auto prod = accum + (chisel::bit(q.remainder_lo, 0) ? mpcand : 0) -
        (q.remainder_sign ? mpcand << 1 : 0);
      d.remainder_hi = (prod >> 1) & kMask65;
      d.remainder_lo = (q.remainder_lo >> 1) | ((prod & 1) << 63);
      d.remainder_sign = q.count == 62 && q.neg_out;
      d.count = q.count + 1;
      if (q.count == 63) {
        d.state = Q::s_done_mul;
        d.resHi = q.isHi;
      }
    }

    // Multiplier.scala:129 Restoring division. Early-out skips leading quotient
    // zeros by advancing both the partial dividend and iteration counter.
    LLMCPP_HELPER unsigned msb_index(uint64_t value) {
      return value ? 63 - __builtin_clzll(value) : 0;
    }
    LLMCPP_HELPER void divide_step(const Q& q, D& d) {
      const auto partial = ((q.remainder_hi << 1) | q.remainder_sign) & kMask65;
      const auto difference = (partial - q.divisor) & kMask65;
      const bool less = (difference & kBit64) != 0;
      if (q.count == 0) {
        if (less) {
          const unsigned skip = (msb_index(q.divisor) - msb_index(q.remainder_lo) - 1) & chisel::low_mask(6);
          if (skip) {
            const auto shifted = llmcpp::u128{q.remainder_lo} << skip;
            d.remainder_lo = shifted;
            d.remainder_sign = (shifted & kBit64) != 0;
            d.remainder_hi = shifted >> 65;
            d.count = skip;
            return;
          }
        } else if (!q.isHi) {
          d.neg_out = false;
        }
      }
      d.remainder_hi = (less ? partial : difference) & chisel::low_mask(64);
      d.remainder_sign = chisel::bit(q.remainder_lo, 63);
      d.remainder_lo = (q.remainder_lo << 1) | !less;
      d.count = q.count + 1;
      if (q.count == 64) {
        d.state = q.neg_out ? Q::s_neg_output : Q::s_done_div;
        d.resHi = q.isHi;
      }
    }

    // Multiplier.scala:92,159 Normalize signs, then apply control overrides.
    LLMCPP_HELPER void advance_muldiv(const In& in, const Q& q, const Tmp& t, D& d) {
      if (t.div_fire && !t.do_kill) {
        start_muldiv(t, d);
      } else {
        switch (q.state) {
          case Q::s_neg_inputs:
            if (chisel::bit(q.remainder_lo, 63)) d.remainder_lo = -q.remainder_lo;
            if (q.divisor & chisel::onehot(63)) d.divisor = -q.divisor & kMask65;
            d.state = Q::s_div;
            break;
          case Q::s_mul: multiply_step(q, d); break;
          case Q::s_div: divide_step(q, d); break;
          case Q::s_neg_output:
            d.remainder_lo = -div_result(q);
            d.remainder_hi = 0;
            d.remainder_sign = false;
            d.resHi = false;
            d.state = Q::s_done_div;
            break;
          default: break;
        }
        if (t.do_kill || (t.div_done && !t.alu_resp)) d.state = Q::s_ready;
      }
      if (in.reset) d.state = Q::s_ready;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   io_iresp_bits_uop_csr_addr io_iresp_bits_uop_ctrl_csr_cmd
    out.io_iresp_bits_uop_csr_addr = q.csr_addr;
    out.io_iresp_bits_uop_ctrl_csr_cmd = q.csr_cmd;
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
    ALUExeUnit_2_io::load_io_req_bits_uop(in, t.uop);
    t.rs1 = in.io_req_bits_rs1_data;
    t.rs2 = in.io_req_bits_rs2_data;
    route_request(in, q, t);
    const auto imm = imm_gen(t.uop.imm_packed, t.uop.ctrl_imm_sel);
    t.alu_out = alu_data(t, imm);
    branch_info(t, imm, out);
    out.io_bypass_0_valid = t.alu_req;
    out.io_bypass_0_bits_data = t.alu_out;
    out.io_bypass_0_bits_uop_pdst = t.uop.pdst;
    out.io_bypass_0_bits_uop_dst_rtype = t.uop.dst_rtype;

    const bool div_busy = q.state != Q::s_ready || t.div_fire;
    out.io_fu_types = FU_ALU | FU_CSR | (div_busy ? 0u : FU_DIV);
    t.alu_resp = q.r_valids_0 && !(q.r_uops_0.br_mask & in.io_brupdate_b1_mispredict_mask);
    t.div_done = q.state == Q::s_done_div || q.state == Q::s_done_mul;
    writeback(q, t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const unsigned resolve = in.io_brupdate_b1_resolve_mask;
    d.r_valids_0 = !in.reset && t.alu_req && !t.req_killed;
    capture_uop(d.r_uops_0, t.uop, resolve);
    d.r_data_0 = t.alu_out;
    d.csr_addr = t.uop.imm_packed >> 8;
    d.csr_cmd = t.uop.ctrl_csr_cmd;

    // DivUnit captures the uop even when a same-cycle kill suppresses MulDiv's request.
    if (t.div_fire) capture_uop(d.r_uop, t.uop, resolve);
    else d.r_uop.br_mask = q.r_uop.br_mask & ~resolve;
    advance_muldiv(in, q, t, d);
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
