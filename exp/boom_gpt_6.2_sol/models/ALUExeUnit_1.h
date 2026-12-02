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
    static constexpr unsigned kMulStages = boom_cfg::kImulLatency;
    static constexpr unsigned kFpStages = boom_cfg::kIntToFpLatency;
    static constexpr unsigned kQueueEntries = kFpStages + 10;
    using BrMask = boom_cfg::uint_for_t<boom_cfg::kMaxBrCount>;
    struct IntResult {
      uint64_t data{};
      BrMask br_mask{};
      uint8_t rob_idx{}, pdst{}, dst_rtype{};
      bool bypassable{}, is_amo{}, uses_stq{};
    };
    struct FpUop {
      BrMask br_mask{};
      uint8_t uopc{}, rob_idx{}, pdst{}, stq_idx{}, dst_rtype{};
      bool fp_val{}, is_amo{}, uses_stq{};
    };
    struct FpValue {
      llmcpp::u128 data{};
      uint8_t flags{};
    };
    struct FpQueueEntry {
      FpUop uop;
      FpValue value;
    };
    llmcpp::DArr<IntResult, kMulStages> alu, imul;
    llmcpp::DArr<FpUop, kFpStages> ifpu;
    unsigned alu_valid{}, alu_bypass_valid{}, imul_valid{}, imul_pipe_valid{};
    unsigned ifpu_valid{}, ifpu_pipe_valid{};
    uint64_t imul_in1{}, imul_in2{};
    llmcpp::DArr<uint64_t, kMulStages> imul_data;
    uint8_t imul_fn{};
    bool imul_dw{};
    uint64_t ifpu_in1{};
    uint8_t ifpu_uopc{}, ifpu_rm{}, ifpu_typ{};
    FpValue ifpu_result;
    bool out_double{};
    llmcpp::DArr<FpQueueEntry, kQueueEntries> queue;
    boom_cfg::uint_for_t<kQueueEntries> valids{};
    unsigned enq_ptr{}, deq_ptr{};
    bool maybe_full{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    uint64_t alu_out{};
    bool alu_req{}, imul_req{}, ifpu_req{};
    bool empty{}, ifpu_resp{};
    Q::FpValue ifpu_value;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ALUExeUnit, ALUUnit, PipelinedMulUnit, IntToFPUnit and BranchKillableQueue.
    // State exposes registered bypasses and the queue payload. Phase 0 resolves
    // branches and selects writebacks; next state advances all three pipelines.
    static constexpr unsigned kVaddrBits = 12 + 9 * boom_cfg::kPgLevels;
    static constexpr unsigned kPcBits = kVaddrBits + 1;
    static constexpr unsigned kICBlockBytes = 64;
    static constexpr unsigned FU_ALU = 1, FU_JMP = 2, FU_MUL = 8, FU_CSR = 32, FU_I2F = 256;

    // util.scala:269 ImmGen: reconstruct the signed immediate from its packed form.
    LLMCPP_HELPER uint64_t Sext(uint64_t value, unsigned width) {
      const auto sign = chisel::onehot(width - 1);
      return ((value & chisel::low_mask(width)) ^ sign) - sign;
    }
    LLMCPP_HELPER uint64_t ImmGen(unsigned packed, unsigned sel) {
      using namespace boom;
      const bool sign = chisel::bit(packed, 19);
      if (sel == IS_U) return Sext(uint64_t{packed} << 12, 32);
      const unsigned low = ((packed >> 8) & 0x7fe) |
        ((sel == IS_I || sel == IS_S) && chisel::bit(packed, 8));
      const bool bit11 = sel == IS_B || sel == IS_J ? chisel::bit(packed, 8) : sign;
      const unsigned mid = sel == IS_J ? packed & 0xff : chisel::Fill(8, sign);
      return Sext((unsigned{sign} << 20) | (mid << 12) | (unsigned{bit11} << 11) | low, 21);
    }

    // ALU.scala:65 RocketALU, with Zbb, Zbs and conditional-zero disabled.
    LLMCPP_HELPER uint64_t rocket_alu(uint64_t lhs, uint64_t rhs, unsigned fn, bool dw) {
      const unsigned shamt = rhs & (dw ? 63 : 31);
      const int64_t slhs = lhs, srhs = rhs;
      uint64_t result = 0;
      switch (fn) {
        case 0: result = lhs + rhs; break;
        case 1: result = lhs << shamt; break;
        case 4: result = lhs ^ rhs; break;
        case 5: case 19: result = (lhs & chisel::low_mask(dw ? 64 : 32)) >> shamt; break;
        case 6: result = lhs | rhs; break;
        case 7: result = lhs & rhs; break;
        case 10: result = lhs - rhs; break;
        case 11: {
          const int64_t shin = dw ? lhs : Sext(lhs, 32);
          result = shin >> shamt;
          break;
        }
        case 12: case 13: result = slhs < srhs; break;
        case 14: case 15: result = lhs < rhs; break;
        case 24: result = lhs & ~rhs; break;
        case 25: result = lhs | ~rhs; break;
        case 26: result = ~(lhs ^ rhs); break;
      }
      return dw ? result : Sext(result, 32);
    }

    // functional-unit.scala:305 ALU operand selection and uopMOV override.
    LLMCPP_HELPER uint64_t alu_data(const In_0& in, uint64_t imm, uint64_t rs1, uint64_t rs2) {
      using namespace boom;
      if (in.io_req_bits_uop_uopc == uopMOV) return rs2;
      const auto block_pc = in.io_get_ftq_pc_pc & ~(uint64_t{kICBlockBytes} - 1);
      const auto uop_pc = (block_pc | in.io_req_bits_uop_pc_lob) - 2 * in.io_req_bits_uop_edge_inst;
      const auto op1_sel = in.io_req_bits_uop_ctrl_op1_sel;
      const uint64_t op1 = op1_sel == OP1_RS1 ? rs1 : op1_sel == OP1_PC ? Sext(uop_pc, kPcBits) : 0;
      uint64_t op2 = 0;
      switch (in.io_req_bits_uop_ctrl_op2_sel) {
        case OP2_RS2: op2 = rs2; break;
        case OP2_IMM: op2 = imm; break;
        case OP2_IMMC: op2 = in.io_req_bits_uop_prs1 & chisel::low_mask(5); break;
        case OP2_NEXT: op2 = in.io_req_bits_uop_is_rvc ? 2 : 4; break;
      }
      return rocket_alu(op1, op2, in.io_req_bits_uop_ctrl_op_fcn, in.io_req_bits_uop_ctrl_fcn_dw);
    }

    // functional-unit.scala:342 branch condition, target, and prediction check.
    LLMCPP_HELPER unsigned branch_pc_sel(unsigned br_type, uint64_t rs1, uint64_t rs2) {
      using namespace boom;
      const int64_t lhs = rs1, rhs = rs2;
      bool taken;
      switch (br_type) {
        case BR_NE: taken = rs1 != rs2; break;
        case BR_EQ: taken = rs1 == rs2; break;
        case BR_GE: taken = lhs >= rhs; break;
        case BR_GEU: taken = rs1 >= rs2; break;
        case BR_LT: taken = lhs < rhs; break;
        case BR_LTU: taken = rs1 < rs2; break;
        case BR_J: return PC_BRJMP;
        case BR_JR: return PC_JALR;
        default: return PC_PLUS4;
      }
      return taken ? PC_BRJMP : PC_PLUS4;
    }
    LLMCPP_HELPER void branch_info(const In_0& in, bool live, uint64_t imm,
                                  uint64_t rs1, uint64_t rs2, Out_0& out) {
      using namespace boom;
      const auto pc_sel = branch_pc_sel(in.io_req_bits_uop_ctrl_br_type, rs1, rs2);
      const bool is_br = live && in.io_req_bits_uop_is_br && !in.io_req_bits_uop_is_sfb;
      const bool is_jalr = live && in.io_req_bits_uop_is_jalr;
      const auto target = rs1 + Sext(imm, 21);
      const auto upper = target >> kVaddrBits;
      const bool canonical_upper = upper == 0 || upper == chisel::low_mask(64 - kVaddrBits);
      const bool msb = canonical_upper ? chisel::bit(target, kVaddrBits) : !chisel::bit(target, kVaddrBits - 1);
      out.io_brinfo_jalr_target = ((uint64_t{msb} << kVaddrBits) | (target & chisel::low_mask(kVaddrBits))) & ~1ull;
      out.io_brinfo_target_offset = imm & chisel::low_mask(21);
      out.io_brinfo_valid = is_br || is_jalr;
      out.io_brinfo_taken = live && pc_sel != PC_PLUS4 &&
        (in.io_req_bits_uop_is_br || in.io_req_bits_uop_is_jalr || in.io_req_bits_uop_is_jal);
      out.io_brinfo_pc_sel = pc_sel;
      out.io_brinfo_cfi_type = is_jalr ? CFI_JALR : is_br ? CFI_BR : CFI_X;
      // The bank correction is above the CFI index slice in this tile.
      const auto cfi_idx = (in.io_req_bits_uop_pc_lob >> 1) & chisel::low_mask(chisel::log2ceil(boom_cfg::kFetchWidth));
      out.io_brinfo_mispredict = pc_sel == PC_JALR
        ? !in.io_get_ftq_pc_next_val || in.io_get_ftq_pc_next_pc != out.io_brinfo_jalr_target ||
          !in.io_get_ftq_pc_entry_cfi_idx_valid || in.io_get_ftq_pc_entry_cfi_idx_bits != cfi_idx
        : (is_br || is_jalr) && ((pc_sel == PC_BRJMP) != bool{in.io_req_bits_uop_taken != 0});
    }

    // Multiplier.scala:192 product selection; sign correction is modulo 2^128.
    LLMCPP_HELPER uint64_t multiply(const Q& q) {
      const unsigned fn = q.imul_fn & 3;
      llmcpp::u128 product = llmcpp::u128{q.imul_in1} * q.imul_in2;
      if (fn == 0) { const uint64_t low = product; return q.imul_dw ? low : Sext(low, 32); }
      if (fn != 3 && chisel::bit(q.imul_in1, 63)) product -= llmcpp::u128{q.imul_in2} << 64;
      if (fn == 1 && chisel::bit(q.imul_in2, 63)) product -= llmcpp::u128{q.imul_in1} << 64;
      return product >> 64;
    }

    // fpu.scala:109 UOPCodeFPUDecoder: only the format tags and wflags survive.
    struct FpControl { bool in_double, out_double, wflags; };
    LLMCPP_HELPER FpControl fp_control(unsigned uopc) {
      using namespace boom;
      switch (uopc) {
        case uopFMV_W_X: return {false, true, false};
        case uopFMV_X_W: return {true, false, false};
        case uopFCVT_D_S: return {false, true, true};
        case uopFMV_D_X: case uopFMV_X_D: case uopFCLASS_D: case uopFSGNJ_D:
          return {true, true, false};
        case uopFCVT_S_D: return {true, false, true};
        case uopFCVT_D_X: case uopFCVT_X_D: case uopCMPR_D: case uopFMINMAX_D:
        case uopFADD_D: case uopFSUB_D: case uopFMUL_D: case uopFMADD_D:
        case uopFMSUB_D: case uopFNMADD_D: case uopFNMSUB_D:
          return {true, true, true};
        case uopFCVT_S_X: case uopFCVT_X_S: case uopCMPR_S: case uopFMINMAX_S:
        case uopFADD_S: case uopFSUB_S: case uopFMUL_S: case uopFMADD_S:
        case uopFMSUB_S: case uopFNMADD_S: case uopFNMSUB_S:
          return {false, false, true};
        default: return {};
      }
    }

    // FPU.scala:334,419 HardFloat recoding and NaN-box swizzle for bit moves.
    LLMCPP_HELPER llmcpp::u128 recode_move(uint64_t ieee, bool in_double) {
      using namespace chisel;
      if (!in_double) ieee |= ~low_mask(32);
      auto rec = llmcpp_fp::f64_to_rec65(ieee);
      if ((ieee & low_mask(63)) == 0) rec |= uint64_t{(1025 - 51) & low_mask(9)} << 52;
      const uint64_t outer = rec;
      if (((outer >> 61) & 7) != 7) return rec;
      auto inner = llmcpp_fp::f32_to_rec33(ieee);
      if ((ieee & low_mask(31)) == 0) inner |= ((129 - 22) & low_mask(6)) << 23;
      const auto upper_fract = (outer >> 32) & low_mask(20);
      const llmcpp::u128 top = rec >> 61;
      return (top << 61) | (llmcpp::u128{upper_fract == low_mask(20)} << 60) |
        (((rec >> 53) & low_mask(7)) << 53) | (uint64_t{bit(inner, 31)} << 52) |
        (upper_fract << 32) | (uint64_t{bit(inner, 32)} << 31) | (inner & low_mask(31));
    }

    // FPU.scala:534 IntToFP conversion and recoding.
    LLMCPP_HELPER Q::FpValue int_to_fp(const Q& q, FpControl ctrl) {
      using namespace llmcpp_fp;
      if (!ctrl.wflags) return {recode_move(q.ifpu_in1, ctrl.in_double), 0};
      const bool is_unsigned = chisel::bit(q.ifpu_typ, 0);
      const bool wide = chisel::bit(q.ifpu_typ, 1);
      const uint64_t input = wide ? q.ifpu_in1 : is_unsigned ? q.ifpu_in1 & chisel::low_mask(32) : Sext(q.ifpu_in1, 32);
      const int64_t signed_input = input;
      // HardFloat truncates reserved modes, and jams the low bit for round-to-odd.
      const unsigned rm = q.ifpu_rm <= 4 ? q.ifpu_rm : 1;
      const bool round_odd = q.ifpu_rm == 6;
      llmcpp::u128 double_data = 0;
      if (ctrl.in_double || ctrl.out_double) {
        const auto result = is_unsigned ? ui64_to_f64(input, rm) : i64_to_f64(signed_input, rm);
        double_data = input ? f64_to_rec65(result.v | (round_odd && result.flags)) : 0;
        if (ctrl.in_double) return {double_data, result.flags};
      }
      const auto result = is_unsigned ? ui64_to_f32(input, rm) : i64_to_f32(signed_input, rm);
      const auto single_data = input ? f32_to_rec33(result.v | (round_odd && result.flags)) : 0;
      return {((double_data >> 33) << 33) | single_data, result.flags};
    }

    // functional-unit.scala:602 box the staged result according to typeTagOut.
    LLMCPP_HELPER llmcpp::u128 box_result(llmcpp::u128 data, bool out_double) {
      if (out_double) return data;
      const uint64_t low = data;
      constexpr llmcpp::u128 ones = (llmcpp::u128{1} << 65) - 1;
      constexpr uint64_t swizzled = chisel::onehot(52) | chisel::low_mask(32);
      return (ones & ~llmcpp::u128{swizzled}) | (uint64_t{chisel::bit(low, 31)} << 52) |
        (uint64_t{chisel::bit(low, 32)} << 31) | (low & chisel::low_mask(31));
    }

    // util.scala:448 BranchKillableQueue: holes drain at the head; an empty
    // queue flows directly to the consumer even during a same-cycle flush.
    LLMCPP_HELPER void advance_queue(const In& in, const Q& q, const Tmp& t, D& d) {
      const auto mispredict = in.io_brupdate_b1_mispredict_mask;
      const auto resolve = in.io_brupdate_b1_resolve_mask;
      const bool full = q.enq_ptr == q.deq_ptr && q.maybe_full;
      const bool do_enq = !full && t.ifpu_resp && !(t.empty && in.io_ll_fresp_ready);
      const bool do_deq = !t.empty && (in.io_ll_fresp_ready || !chisel::bit(q.valids, q.deq_ptr));
      auto valids = q.valids;
      for (unsigned pending = q.valids; pending; pending &= pending - 1) {
        const auto index = chisel::lowest_set(pending);
        const auto mask = q.queue[index].uop.br_mask;
        if (mask & resolve) d.queue.at(index).uop.br_mask = mask & ~resolve;
        if (in.io_req_bits_kill || (mask & mispredict)) valids &= ~chisel::onehot(index);
      }
      if (do_enq) {
        auto& slot = d.queue.at(q.enq_ptr);
        slot.uop = q.ifpu[Q::kFpStages - 1];
        slot.uop.br_mask &= ~resolve;
        slot.value = t.ifpu_value;
        valids |= chisel::onehot(q.enq_ptr);
        d.enq_ptr = (q.enq_ptr + 1) % Q::kQueueEntries;
      }
      if (do_deq) {
        valids &= ~chisel::onehot(q.deq_ptr);
        d.deq_ptr = (q.deq_ptr + 1) % Q::kQueueEntries;
      }
      if (do_enq != do_deq) d.maybe_full = do_enq;
      d.valids = valids;
      if (in.reset) {
        d.enq_ptr = d.deq_ptr = d.valids = 0;
        d.maybe_full = false;
      }
    }

    // functional-unit.scala:236 propagate metadata every cycle, but invalidate
    // each pipeline stage using the branch mask that was present before resolve.
    template <typename Entry, int N>
    LLMCPP_HELPER unsigned advance_uops(const llmcpp::DArr<Entry, N>& src,
                                         llmcpp::DArr<Entry, N>& dst, unsigned valid,
                                         const Entry& req, bool req_valid, const In& in) {
      const auto resolve = in.io_brupdate_b1_resolve_mask;
      const auto mispredict = in.io_brupdate_b1_mispredict_mask;
      dst.at(0) = req;
      dst.at(0).br_mask &= ~resolve;
      unsigned result = req_valid && !(req.br_mask & mispredict);
      for (unsigned stage = 1; stage < N; ++stage) {
        const auto& older = src[stage - 1];
        dst.at(stage) = older;
        dst.at(stage).br_mask &= ~resolve;
        if (chisel::bit(valid, stage - 1) && !(older.br_mask & mispredict)) result |= chisel::onehot(stage);
      }
      return in.reset || in.io_req_bits_kill ? 0 : result;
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
    out.io_bypass_1_valid = chisel::bit(q.alu_bypass_valid, 0);
    out.io_bypass_1_bits_data = q.alu[0].data;
    out.io_bypass_1_bits_uop_pdst = q.alu[0].pdst;
    out.io_bypass_1_bits_uop_dst_rtype = q.alu[0].dst_rtype;
    out.io_bypass_2_valid = chisel::bit(q.alu_bypass_valid, 1);
    out.io_bypass_2_bits_data = q.alu[1].data;
    out.io_bypass_2_bits_uop_pdst = q.alu[1].pdst;
    out.io_bypass_2_bits_uop_dst_rtype = q.alu[1].dst_rtype;

    constexpr auto last = Q::kFpStages - 1;
    t.empty = q.enq_ptr == q.deq_ptr && !q.maybe_full;
    out.io_fu_types = FU_ALU | FU_JMP | FU_MUL | (t.empty ? FU_I2F : 0);
    t.ifpu_value = {box_result(q.ifpu_result.data, q.out_double), q.ifpu_result.flags};
    const auto& head = q.queue[q.deq_ptr];
    const auto& uop = t.empty ? q.ifpu[last] : head.uop;
    const auto& value = t.empty ? t.ifpu_value : head.value;
    out.io_ll_fresp_bits_uop_uopc = uop.uopc;
    out.io_ll_fresp_bits_uop_rob_idx = uop.rob_idx;
    out.io_ll_fresp_bits_uop_pdst = uop.pdst;
    out.io_ll_fresp_bits_uop_stq_idx = uop.stq_idx;
    out.io_ll_fresp_bits_uop_dst_rtype = uop.dst_rtype;
    out.io_ll_fresp_bits_uop_fp_val = uop.fp_val;
    out.io_ll_fresp_bits_uop_is_amo = uop.is_amo;
    out.io_ll_fresp_bits_uop_uses_stq = uop.uses_stq;
    out.io_ll_fresp_bits_data = value.data;
    out.io_ll_fresp_bits_predicated = false;
    out.io_ll_fresp_bits_fflags_valid = !t.empty || chisel::bit(q.ifpu_pipe_valid, last);
    out.io_ll_fresp_bits_fflags_bits_uop_rob_idx = uop.rob_idx;
    out.io_ll_fresp_bits_fflags_bits_flags = value.flags;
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
    using namespace boom;
    const auto fu = in.io_req_bits_uop_fu_code;
    const auto mispredict = in.io_brupdate_b1_mispredict_mask;
    t.alu_req = in.io_req_valid && (fu == FU_ALU || fu == FU_JMP ||
      (fu == FU_CSR && in.io_req_bits_uop_uopc != uopROCC));
    t.imul_req = in.io_req_valid && (fu & FU_MUL);
    t.ifpu_req = in.io_req_valid && (fu & FU_I2F);

    const uint64_t rs1 = in.io_req_bits_rs1_data, rs2 = in.io_req_bits_rs2_data;
    const auto imm = ImmGen(in.io_req_bits_uop_imm_packed, in.io_req_bits_uop_ctrl_imm_sel);
    const bool live = t.alu_req && !in.io_req_bits_kill && !(in.io_req_bits_uop_br_mask & mispredict);
    branch_info(in, live, imm, rs1, rs2, out);
    MicroOp req;
    ALUExeUnit_1_io::load_io_req_bits_uop(in, req);
    ALUExeUnit_1_io::store_io_brinfo_uop(out, req);
    t.alu_out = alu_data(in, imm, rs1, rs2);
    out.io_bypass_0_valid = t.alu_req;
    out.io_bypass_0_bits_data = t.alu_out;
    out.io_bypass_0_bits_uop_pdst = req.pdst;
    out.io_bypass_0_bits_uop_dst_rtype = req.dst_rtype;

    // execution-unit.scala:431 The last input of PriorityMux drives the
    // payload even when neither integer producer is valid.
    constexpr auto int_last = Q::kMulStages - 1;
    const auto& alu = q.alu[int_last];
    const auto& imul = q.imul[int_last];
    const bool alu_resp = chisel::bit(q.alu_valid, int_last) && !(alu.br_mask & mispredict);
    const bool mul_resp = chisel::bit(q.imul_valid, int_last) && !(imul.br_mask & mispredict);
    const auto& resp = alu_resp ? alu : imul;
    out.io_iresp_valid = alu_resp || mul_resp;
    out.io_iresp_bits_data = alu_resp ? alu.data : q.imul_data[int_last];
    out.io_iresp_bits_uop_rob_idx = resp.rob_idx;
    out.io_iresp_bits_uop_pdst = resp.pdst;
    out.io_iresp_bits_uop_dst_rtype = resp.dst_rtype;
    out.io_iresp_bits_uop_bypassable = resp.bypassable;
    out.io_iresp_bits_uop_is_amo = resp.is_amo;
    out.io_iresp_bits_uop_uses_stq = resp.uses_stq;

    constexpr auto fp_last = Q::kFpStages - 1;
    const auto ifpu_mask = q.ifpu[fp_last].br_mask;
    t.ifpu_resp = chisel::bit(q.ifpu_valid, fp_last) && !(ifpu_mask & mispredict);
    const auto head_mask = q.queue[q.deq_ptr].uop.br_mask;
    out.io_ll_fresp_valid = t.empty ? t.ifpu_resp :
      chisel::bit(q.valids, q.deq_ptr) && !(head_mask & mispredict) && !in.io_req_bits_kill;
    out.io_ll_fresp_bits_uop_br_mask = (t.empty ? ifpu_mask : head_mask) & ~in.io_brupdate_b1_resolve_mask;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const Q::IntResult req{
      t.alu_out, in.io_req_bits_uop_br_mask, in.io_req_bits_uop_rob_idx,
      in.io_req_bits_uop_pdst, in.io_req_bits_uop_dst_rtype,
      in.io_req_bits_uop_bypassable != 0, in.io_req_bits_uop_is_amo != 0,
      in.io_req_bits_uop_uses_stq != 0
    };
    d.alu_valid = advance_uops(q.alu, d.alu, q.alu_valid, req, t.alu_req, in);
    d.imul_valid = advance_uops(q.imul, d.imul, q.imul_valid, req, t.imul_req, in);
    d.alu_bypass_valid = in.reset ? 0 : ((q.alu_bypass_valid << 1) | t.alu_req) & chisel::low_mask(Q::kMulStages - 1);

    if (t.imul_req) {
      d.imul_in1 = in.io_req_bits_rs1_data;
      d.imul_in2 = in.io_req_bits_rs2_data;
      d.imul_fn = in.io_req_bits_uop_ctrl_op_fcn;
      d.imul_dw = in.io_req_bits_uop_ctrl_fcn_dw;
    }
    if (chisel::bit(q.imul_pipe_valid, 0)) d.imul_data.at(1) = multiply(q);
    for (unsigned stage = 2; stage < Q::kMulStages; ++stage) {
      if (chisel::bit(q.imul_pipe_valid, stage - 1)) d.imul_data.at(stage) = q.imul_data[stage - 1];
    }
    d.imul_pipe_valid = in.reset ? 0 : ((q.imul_pipe_valid << 1) | t.imul_req) & chisel::low_mask(Q::kMulStages - 1);

    const Q::FpUop fp_req{
      in.io_req_bits_uop_br_mask, in.io_req_bits_uop_uopc, in.io_req_bits_uop_rob_idx,
      in.io_req_bits_uop_pdst, in.io_req_bits_uop_stq_idx, in.io_req_bits_uop_dst_rtype,
      in.io_req_bits_uop_fp_val != 0, in.io_req_bits_uop_is_amo != 0, in.io_req_bits_uop_uses_stq != 0
    };
    d.ifpu_valid = advance_uops(q.ifpu, d.ifpu, q.ifpu_valid, fp_req, t.ifpu_req, in);
    if (t.ifpu_req) {
      const unsigned imm = in.io_req_bits_uop_imm_packed;
      const unsigned rm = imm & 7;
      d.ifpu_in1 = in.io_req_bits_rs1_data;
      d.ifpu_uopc = fp_req.uopc;
      d.ifpu_rm = rm == 7 ? in.io_fcsr_rm : rm;
      d.ifpu_typ = (imm >> 8) & 3;
    }
    if (chisel::bit(q.ifpu_pipe_valid, 0)) {
      const auto ctrl = fp_control(q.ifpu_uopc);
      d.ifpu_result = int_to_fp(q, ctrl);
      d.out_double = ctrl.out_double;
    }
    d.ifpu_pipe_valid = in.reset ? 0 : ((q.ifpu_pipe_valid << 1) | t.ifpu_req) & chisel::low_mask(Q::kFpStages);
    advance_queue(in, q, t, d);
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
