// FpPipeline_glue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module FpPipeline__glue (the module FpPipeline with its child units cut out; their ports are the child__port fields), cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/FpPipeline_glue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "llmcpp_dual.h"
#include "gen/FpPipeline_glue_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "fp_rec_inline.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/FpPipeline_glue_io.h"
struct FpPipeline_glue {
  using In = FpPipeline_glue_In; using Out = FpPipeline_glue_Out; using Care = FpPipeline_glue_Care; using Out_S = FpPipeline_glue_Out_S;
  using In_0 = FpPipeline_glue_In_0; using Out_0 = FpPipeline_glue_Out_0;
  using In_1 = FpPipeline_glue_In_1; using Out_1 = FpPipeline_glue_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
    enum : int {
      kNumIssueSlots = boom_cfg::kIssueParams_numEntries_2,
      kDispatchWidth = boom_cfg::kDispatchWidth,
      kFpPregSz = chisel::log2ceil(boom_cfg::kNumFpPhysRegisters),
      kNumFpPhysRegs = boom_cfg::kNumFpPhysRegisters
    };
    using SlotMask = boom_cfg::uint_for_t<kNumIssueSlots>;
    struct SlotTag {};
    struct FregTag {};
    llmcpp::SmallTab<boom::MicroOp, kNumIssueSlots, SlotTag> slot_uop;
    SlotMask valid{}, p1{}, p2{}, p3{};
    unsigned num_available{};
    uint16_t fu_types_mask{};

    llmcpp::Sram<llmcpp::u128, kNumFpPhysRegs, 2, FregTag> fregfile;
    bool ll_write_valid{};
    uint8_t ll_write_addr{};
    llmcpp::u128 ll_write_data{};
    bool rrd_valid{}, exe_reg_valid{};
    boom::MicroOp rrd_uop, exe_reg_uop;
    llmcpp::u128 exe_reg_rs1_data{}, exe_reg_rs2_data{}, exe_reg_rs3_data{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    bool fresp_wakeup{}, ll_wakeup{};
    uint8_t ll_pdst{}, ll_dst_rtype{};
    llmcpp::u128 ll_data{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // FpPipeline and its uncut issue window, register read, register file and arbiter.
    // State exposes dispatch ready and the execute request. Phase 0 routes FPU
    // results; phase 1 resolves the response handshakes and load/int writeback.

    // fp-pipeline.scala:113 / issue-unit-age-ordered.scala:106: oldest eligible slot.
    LLMCPP_HELPER int issue_select(const In& in, const Q& q) {
      if (in.io_flush_pipeline) return -1;
      const auto fu_types = in.fpu_exe_unit__io_fu_types & q.fu_types_mask;
      LLMCPP_FOR_EACH_BIT(slot, Q::kNumIssueSlots, q.valid & q.p1 & q.p2 & q.p3) {
        if (q.slot_uop[slot].fu_code & fu_types) return (int)slot;
      }
      return -1;
    }

    // issue-slot.scala:130: wakeups compare against the incoming uop if it replaces
    // this slot, otherwise against the resident uop. Busy payload bits are only
    // refreshed when the uop moves; readiness of a resident lives in p1/p2/p3.
    LLMCPP_HELPER bool source_ready(const In& in, const Tmp& t, unsigned prs) {
      return (t.ll_wakeup && t.ll_pdst == prs) ||
             (t.fresp_wakeup && in.fpu_exe_unit__io_fresp_bits_uop_pdst == prs);
    }

    // issue-unit.scala dispatch defaults: FP dispatch only creates single-uop
    // entries. A store address issues here for its data, not its integer base.
    LLMCPP_HELPER void dispatch(boom::MicroOp& uop) {
      uop.iw_state = 1;
      if (uop.uopc == boom::uopSTA) {
        uop.lrs1_rtype = boom::RT_X;
        uop.prs1_busy = false;
      }
    }

    // issue-unit-age-ordered.scala:42: compact by at most dispatchWidth holes.
    LLMCPP_HELPER void collapse(const In& in, const Q& q, const Tmp& t, int issued, D& d) {
      constexpr int kSlots = Q::kNumIssueSlots;
      constexpr int kShift = Q::kDispatchWidth;
      const auto vacants = chisel::low_mask(kSlots) & ~q.valid;
      const auto will_be_valid = q.valid & ~(issued < 0 ? 0ull : chisel::onehot((unsigned)issued));
      Q::SlotMask occupied_next{}, valid_next{}, p1{}, p2{}, p3{};
      const bool flush_or_rst = in.reset || in.io_flush_pipeline;
      LLMCPP_FOR_EACH_BIT(slot, kSlots, will_be_valid) {
        const auto holes = chisel::PopCount<kSlots>(vacants & chisel::low_mask(slot));
        const auto shift = holes < (unsigned)kShift ? holes : (unsigned)kShift;
        const unsigned dest = slot - shift;
        const auto bit = chisel::onehot(dest);
        occupied_next |= bit;
        const auto& uop = q.slot_uop[slot];
        if (!flush_or_rst && !(uop.br_mask & in.io_brupdate_b1_mispredict_mask)) {
          valid_next |= bit;
          const bool ready1 = chisel::bit(q.p1, slot);
          const bool ready2 = chisel::bit(q.p2, slot);
          const bool ready3 = chisel::bit(q.p3, slot);
          if (shift != 0u) {
            boom::MicroOp moved = uop;
            moved.br_mask &= ~in.io_brupdate_b1_resolve_mask;
            moved.prs1_busy = !ready1;
            moved.prs2_busy = !ready2;
            moved.prs3_busy = !ready3;
            if (shift == 1u && slot >= 1u) d.slot_uop.set(slot - 1u, moved);
            else if (shift == 2u && slot >= 2u) d.slot_uop.set(slot - 2u, moved);
          } else if (uop.br_mask & in.io_brupdate_b1_resolve_mask) {
            boom::MicroOp stayed = uop;
            stayed.br_mask &= ~in.io_brupdate_b1_resolve_mask;
            d.slot_uop.set(slot, stayed);
          }
          if (ready1 || source_ready(in, t, uop.prs1)) p1 |= bit;
          if (ready2 || source_ready(in, t, uop.prs2)) p2 |= bit;
          if (ready3 || source_ready(in, t, uop.prs3)) p3 |= bit;
        }
      }

      const auto holes = chisel::PopCount<kSlots>(vacants);
      for (unsigned lane = 0; lane < (unsigned)kShift; ++lane) {
        const bool valid = lane == 0 ? in.io_dis_uops_0_valid : in.io_dis_uops_1_valid;
        const auto prior_holes = holes + (lane != 0 && !in.io_dis_uops_0_valid);
        const auto shift = prior_holes < (unsigned)kShift ? prior_holes : (unsigned)kShift;
        if (!valid || shift <= lane) continue;
        boom::MicroOp uop{};
        if (lane == 0) FpPipeline_glue_io::load_io_dis_uops_0_bits(in, uop);
        else FpPipeline_glue_io::load_io_dis_uops_1_bits(in, uop);
        if (uop.exception || uop.is_fence || uop.is_fencei) continue;
        dispatch(uop);
        const unsigned dest = (unsigned)kSlots + lane - shift;
        const auto bit = chisel::onehot(dest);
        occupied_next |= bit;
        if (!flush_or_rst) {
          valid_next |= bit;
          if (dest == (unsigned)(kSlots - 2)) d.slot_uop.set(kSlots - 2, uop);
          else if (dest == (unsigned)(kSlots - 1)) d.slot_uop.set(kSlots - 1, uop);
          if (!uop.prs1_busy || source_ready(in, t, uop.prs1)) p1 |= bit;
          if (!uop.prs2_busy || source_ready(in, t, uop.prs2)) p2 |= bit;
          if (!uop.prs3_busy || source_ready(in, t, uop.prs3)) p3 |= bit;
        }
      }
      d.num_available = kSlots - chisel::PopCount<kSlots>(occupied_next);
      d.valid = valid_next;
      d.p1 = p1;
      d.p2 = p2;
      d.p3 = p3;
    }

    // func-unit-decode.scala:363: controls for the register-read uop.
    LLMCPP_HELPER void register_read_decode(boom::MicroOp& uop) {
      using namespace boom;
      enum AluFn { FpDontCare = 31, Add = 0, ShiftLeft = 1, Xor = 4, ShiftRight = 5, Or = 6,
                   And = 7, Sub = 10, ShiftArith = 11, Slt = 12, Sltu = 14 };
      constexpr unsigned kLoadReserved = 6;
      const unsigned opcode = uop.uopc;
      uop.ctrl_is_load = opcode == uopLD;
      uop.ctrl_is_sta = opcode == uopSTA || opcode == uopAMO_AG;
      uop.ctrl_is_std = opcode == uopSTD || (uop.ctrl_is_sta && uop.lrs2_rtype == RT_FIX);
      if (opcode == uopAMO_AG || (uop.ctrl_is_load && uop.mem_cmd == kLoadReserved))
        uop.imm_packed = 0;

      uop.ctrl_fcn_dw = true;
      uop.ctrl_op2_sel = opcode <= uopSRLI || opcode == uopADDIW ||
                         opcode == uopSLLIW || opcode == uopSRAIW ||
                         opcode == uopSRLIW ? OP2_IMM : OP2_RS2;
      if (opcode == uopLUI) {
        uop.ctrl_op1_sel = OP1_ZERO;
        uop.ctrl_imm_sel = IS_U;
      }
      switch (opcode) {
        case uopBEQ:  uop.ctrl_br_type = BR_EQ; break;
        case uopBNE:  uop.ctrl_br_type = BR_NE; break;
        case uopBGE:  uop.ctrl_br_type = BR_GE; break;
        case uopBGEU: uop.ctrl_br_type = BR_GEU; break;
        case uopBLT:  uop.ctrl_br_type = BR_LT; break;
        case uopBLTU: uop.ctrl_br_type = BR_LTU; break;
      }
      if (uop.ctrl_br_type != BR_N) uop.ctrl_imm_sel = IS_B;
      if (opcode >= uopADDIW && opcode <= uopSRLW) uop.ctrl_fcn_dw = false;
      switch (opcode) {
        case uopSLL: case uopSLLI: case uopSLLW: case uopSLLIW:
          uop.ctrl_op_fcn = ShiftLeft; break;
        case uopSRL: case uopSRLI: case uopSRLW: case uopSRLIW:
          uop.ctrl_op_fcn = ShiftRight; break;
        case uopSRA: case uopSRAI: case uopSRAW: case uopSRAIW:
          uop.ctrl_op_fcn = ShiftArith; break;
        case uopXOR: case uopXORI: uop.ctrl_op_fcn = Xor; break;
        case uopAND: case uopANDI: uop.ctrl_op_fcn = And; break;
        case uopOR: case uopORI: uop.ctrl_op_fcn = Or; break;
        case uopSUB: case uopSUBW: case uopBEQ: case uopBNE: uop.ctrl_op_fcn = Sub; break;
        case uopSLT: case uopSLTI: case uopBGE: case uopBLT: uop.ctrl_op_fcn = Slt; break;
        case uopSLTU: case uopSLTIU: case uopBGEU: case uopBLTU: uop.ctrl_op_fcn = Sltu; break;
        default:
          // The elaborated decoder chooses all ones for FP table FN_X.
          uop.ctrl_op_fcn = opcode >= uopFMV_X_W && opcode <= uopFSQRT_D ? FpDontCare : Add;
          break;
      }
    }

    // regfile.scala:96 / register-read.scala:85: no bypass, and physical zero
    // reads zero even when there is a value in the register-file array.
    LLMCPP_HELPER llmcpp::u128 read_operand(const Q& q, unsigned prs) {
      return prs ? q.fregfile.read(prs & chisel::low_mask(Q::kFpPregSz)) : llmcpp::u128{0};
    }

    LLMCPP_HELPER void register_read(const In& in, const Q& q, int issued, D& d) {
      const auto resolve = in.io_brupdate_b1_resolve_mask;
      const auto mispredict = in.io_brupdate_b1_mispredict_mask;
      const bool rrd_kill = in.io_flush_pipeline || (q.rrd_uop.br_mask & mispredict);
      d.exe_reg_uop = rrd_kill ? boom::MicroOp{} : q.rrd_uop;
      if (rrd_kill) d.exe_reg_uop.dst_rtype = boom::RT_X;
      d.exe_reg_uop.br_mask = q.rrd_uop.br_mask & ~resolve;
      d.exe_reg_valid = !in.reset && !rrd_kill && q.rrd_valid;
      d.exe_reg_rs1_data = read_operand(q, q.rrd_uop.prs1);
      d.exe_reg_rs2_data = read_operand(q, q.rrd_uop.prs2);
      d.exe_reg_rs3_data = read_operand(q, q.rrd_uop.prs3);

      if (issued >= 0) {
        d.rrd_uop = q.slot_uop[(unsigned)issued];
      } else {
        d.rrd_uop = {};
        d.rrd_uop.dst_rtype = boom::RT_X;
        d.rrd_uop.lrs1_rtype = boom::RT_X;
        d.rrd_uop.lrs2_rtype = boom::RT_X;
      }
      d.rrd_valid = issued >= 0 && !(d.rrd_uop.br_mask & mispredict);
      d.rrd_uop.br_mask &= ~resolve;
      register_read_decode(d.rrd_uop);
    }

    // FPU.scala:334,419: recode the IEEE word, then swizzle any NaN to
    // retain the embedded single in the Rocket double-precision NaN box.
    LLMCPP_HELPER llmcpp::u128 recode_load(uint64_t ieee, bool single) {
      if (single) ieee |= ~chisel::low_mask(32);
      auto rec = llmcpp_fp::f64_to_rec65_inline(ieee);
      // HardFloat leaves the low recoded exponent bits of exact zero at
      // the subnormal adjustment for a zero fraction (the library uses 0).
      constexpr uint64_t kZeroExp64 = (1026 - 1 - 51) & chisel::low_mask(9);
      if ((ieee & chisel::low_mask(63)) == 0) rec |= kZeroExp64 << 52;
      const uint64_t outer = rec;
      if (((outer >> 61) & 7) != 7) return rec;
      auto inner = llmcpp_fp::f32_to_rec33_inline(ieee & chisel::low_mask(32));
      constexpr uint64_t kZeroExp32 = (130 - 1 - 22) & chisel::low_mask(6);
      if ((ieee & chisel::low_mask(31)) == 0) inner |= kZeroExp32 << 23;
      const auto upper_fract = (outer >> 32) & chisel::low_mask(20);
      llmcpp::u128 boxed = rec >> 61;
      boxed = (boxed << 1) | (upper_fract == chisel::low_mask(20));
      boxed = (boxed << 7) | ((outer >> 53) & chisel::low_mask(7));
      boxed = (boxed << 1) | chisel::bit(inner, 31);
      boxed = (boxed << 20) | upper_fract;
      boxed = (boxed << 1) | chisel::bit(inner, 32);
      return (boxed << 31) | (inner & chisel::low_mask(31));
    }

    // fp-pipeline.scala:169 / Arbiter2_ExeUnitResp: load has priority; the
    // selected payload is driven even if neither input is valid.
    LLMCPP_HELPER void ll_writeback(const In_1& in, Tmp& t, Out_1& out) {
      const bool load = in.io_ll_wports_0_valid;
      t.ll_wakeup = load || in.io_from_int_valid;
      t.ll_pdst = load ? in.io_ll_wports_0_bits_uop_pdst : in.io_from_int_bits_uop_pdst;
      t.ll_dst_rtype = load ? in.io_ll_wports_0_bits_uop_dst_rtype : in.io_from_int_bits_uop_dst_rtype;
      if (load && t.ll_dst_rtype == boom::RT_FLT)
        t.ll_data = recode_load(in.io_ll_wports_0_bits_data, in.io_ll_wports_0_bits_uop_mem_size == 2);
      else
        t.ll_data = in.io_from_int_bits_data;
      out.io_from_int_ready = !load;
      out.io_wakeups_0_valid = t.ll_wakeup;
      out.io_wakeups_0_bits_uop_pdst = t.ll_pdst;
      out.io_wakeups_0_bits_uop_dst_rtype = t.ll_dst_rtype;
      out.io_wakeups_0_bits_uop_rob_idx = load ? in.io_ll_wports_0_bits_uop_rob_idx : in.io_from_int_bits_uop_rob_idx;
      out.io_wakeups_0_bits_uop_fp_val = load ? in.io_ll_wports_0_bits_uop_fp_val : in.io_from_int_bits_uop_fp_val;
      out.io_wakeups_0_bits_predicated = !load && in.io_from_int_bits_predicated;
      out.io_wakeups_0_bits_fflags_valid = !load && in.io_from_int_bits_fflags_valid;
      out.io_wakeups_0_bits_fflags_bits_uop_rob_idx = load ? 0 : in.io_from_int_bits_fflags_bits_uop_rob_idx;
      out.io_wakeups_0_bits_fflags_bits_flags = load ? 0 : in.io_from_int_bits_fflags_bits_flags;
    }

    // fp-pipeline.scala:184: the long-latency port writes one cycle after
    // wakeup. It is W1 of the physical memory and wins a same-address write.
    LLMCPP_HELPER void write_register_file(const In& in, const Q& q, const Tmp& t, D& d) {
      const auto addr_mask = chisel::low_mask(Q::kFpPregSz);
      if (in.fpu_exe_unit__io_fresp_valid && in.fpu_exe_unit__io_fresp_bits_uop_dst_rtype != boom::RT_X)
        d.fregfile.write(in.fpu_exe_unit__io_fresp_bits_uop_pdst & addr_mask, in.fpu_exe_unit__io_fresp_bits_data);
      if (q.ll_write_valid) d.fregfile.write(q.ll_write_addr & addr_mask, q.ll_write_data);
      d.ll_write_valid = t.ll_wakeup && t.ll_dst_rtype == boom::RT_FLT;
      if (d.ll_write_valid) {
        d.ll_write_addr = t.ll_pdst & addr_mask;
        d.ll_write_data = t.ll_data;
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 85 outputs:
    //   fpu_exe_unit__io_req_bits_rs1_data fpu_exe_unit__io_req_bits_rs2_data fpu_exe_unit__io_req_bits_rs3_data
    //   fpu_exe_unit__io_req_bits_uop_bp_debug_if fpu_exe_unit__io_req_bits_uop_bp_xcpt_if
    //   fpu_exe_unit__io_req_bits_uop_br_mask fpu_exe_unit__io_req_bits_uop_br_tag
    //   fpu_exe_unit__io_req_bits_uop_bypassable fpu_exe_unit__io_req_bits_uop_csr_addr
    //   fpu_exe_unit__io_req_bits_uop_ctrl_br_type fpu_exe_unit__io_req_bits_uop_ctrl_csr_cmd
    //   fpu_exe_unit__io_req_bits_uop_ctrl_fcn_dw fpu_exe_unit__io_req_bits_uop_ctrl_imm_sel
    //   fpu_exe_unit__io_req_bits_uop_ctrl_is_load fpu_exe_unit__io_req_bits_uop_ctrl_is_sta
    //   fpu_exe_unit__io_req_bits_uop_ctrl_is_std fpu_exe_unit__io_req_bits_uop_ctrl_op1_sel
    //   fpu_exe_unit__io_req_bits_uop_ctrl_op2_sel fpu_exe_unit__io_req_bits_uop_ctrl_op_fcn
    //   fpu_exe_unit__io_req_bits_uop_debug_fsrc fpu_exe_unit__io_req_bits_uop_debug_inst
    //   fpu_exe_unit__io_req_bits_uop_debug_pc fpu_exe_unit__io_req_bits_uop_debug_tsrc
    //   fpu_exe_unit__io_req_bits_uop_dst_rtype fpu_exe_unit__io_req_bits_uop_edge_inst
    //   fpu_exe_unit__io_req_bits_uop_exc_cause fpu_exe_unit__io_req_bits_uop_exception
    //   fpu_exe_unit__io_req_bits_uop_flush_on_commit fpu_exe_unit__io_req_bits_uop_fp_single
    //   fpu_exe_unit__io_req_bits_uop_fp_val fpu_exe_unit__io_req_bits_uop_frs3_en
    //   fpu_exe_unit__io_req_bits_uop_ftq_idx fpu_exe_unit__io_req_bits_uop_fu_code
    //   fpu_exe_unit__io_req_bits_uop_imm_packed fpu_exe_unit__io_req_bits_uop_inst
    //   fpu_exe_unit__io_req_bits_uop_iq_type fpu_exe_unit__io_req_bits_uop_is_amo
    //   fpu_exe_unit__io_req_bits_uop_is_br fpu_exe_unit__io_req_bits_uop_is_fence
    //   fpu_exe_unit__io_req_bits_uop_is_fencei fpu_exe_unit__io_req_bits_uop_is_jal
    //   fpu_exe_unit__io_req_bits_uop_is_jalr fpu_exe_unit__io_req_bits_uop_is_rvc
    //   fpu_exe_unit__io_req_bits_uop_is_sfb fpu_exe_unit__io_req_bits_uop_is_sys_pc2epc
    //   fpu_exe_unit__io_req_bits_uop_is_unique fpu_exe_unit__io_req_bits_uop_iw_p1_poisoned
    //   fpu_exe_unit__io_req_bits_uop_iw_p2_poisoned fpu_exe_unit__io_req_bits_uop_iw_state
    //   fpu_exe_unit__io_req_bits_uop_ldq_idx fpu_exe_unit__io_req_bits_uop_ldst
    //   fpu_exe_unit__io_req_bits_uop_ldst_is_rs1 fpu_exe_unit__io_req_bits_uop_ldst_val
    //   fpu_exe_unit__io_req_bits_uop_lrs1 fpu_exe_unit__io_req_bits_uop_lrs1_rtype
    //   fpu_exe_unit__io_req_bits_uop_lrs2 fpu_exe_unit__io_req_bits_uop_lrs2_rtype
    //   fpu_exe_unit__io_req_bits_uop_lrs3 fpu_exe_unit__io_req_bits_uop_mem_cmd
    //   fpu_exe_unit__io_req_bits_uop_mem_signed fpu_exe_unit__io_req_bits_uop_mem_size
    //   fpu_exe_unit__io_req_bits_uop_pc_lob fpu_exe_unit__io_req_bits_uop_pdst fpu_exe_unit__io_req_bits_uop_ppred
    //   fpu_exe_unit__io_req_bits_uop_ppred_busy fpu_exe_unit__io_req_bits_uop_prs1
    //   fpu_exe_unit__io_req_bits_uop_prs1_busy fpu_exe_unit__io_req_bits_uop_prs2
    //   fpu_exe_unit__io_req_bits_uop_prs2_busy fpu_exe_unit__io_req_bits_uop_prs3
    //   fpu_exe_unit__io_req_bits_uop_prs3_busy fpu_exe_unit__io_req_bits_uop_rob_idx
    //   fpu_exe_unit__io_req_bits_uop_rxq_idx fpu_exe_unit__io_req_bits_uop_stale_pdst
    //   fpu_exe_unit__io_req_bits_uop_stq_idx fpu_exe_unit__io_req_bits_uop_taken fpu_exe_unit__io_req_bits_uop_uopc
    //   fpu_exe_unit__io_req_bits_uop_uses_ldq fpu_exe_unit__io_req_bits_uop_uses_stq
    //   fpu_exe_unit__io_req_bits_uop_xcpt_ae_if fpu_exe_unit__io_req_bits_uop_xcpt_ma_if
    //   fpu_exe_unit__io_req_bits_uop_xcpt_pf_if fpu_exe_unit__io_req_valid io_dis_uops_0_ready io_dis_uops_1_ready
    out.io_dis_uops_0_ready = q.num_available > 0;
    out.io_dis_uops_1_ready = q.num_available > 1;
    out.fpu_exe_unit__io_req_valid = q.exe_reg_valid;
    FpPipeline_glue_io::store_fpu_exe_unit__io_req_bits_uop(out, q.exe_reg_uop);
    out.fpu_exe_unit__io_req_bits_rs1_data = q.exe_reg_rs1_data;
    out.fpu_exe_unit__io_req_bits_rs2_data = q.exe_reg_rs2_data;
    out.fpu_exe_unit__io_req_bits_rs3_data = q.exe_reg_rs3_data;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 3 outputs:
    //   io_to_int_bits_data io_to_sdq_bits_data io_wakeups_1_valid
    //   inputs that become readable at this phase (165):
    //     fpu_exe_unit__io_fresp_bits_data fpu_exe_unit__io_fresp_bits_fflags_bits_flags
    //     fpu_exe_unit__io_fresp_bits_fflags_bits_uop_rob_idx fpu_exe_unit__io_fresp_bits_fflags_valid
    //     fpu_exe_unit__io_fresp_bits_uop_dst_rtype fpu_exe_unit__io_fresp_bits_uop_fp_val
    //     fpu_exe_unit__io_fresp_bits_uop_is_amo fpu_exe_unit__io_fresp_bits_uop_pdst
    //     fpu_exe_unit__io_fresp_bits_uop_rob_idx fpu_exe_unit__io_fresp_bits_uop_uses_ldq
    //     fpu_exe_unit__io_fresp_bits_uop_uses_stq fpu_exe_unit__io_fresp_valid fpu_exe_unit__io_fu_types
    //     fpu_exe_unit__io_ll_iresp_bits_data fpu_exe_unit__io_ll_iresp_bits_predicated
    //     fpu_exe_unit__io_ll_iresp_bits_uop_br_mask fpu_exe_unit__io_ll_iresp_bits_uop_dst_rtype
    //     fpu_exe_unit__io_ll_iresp_bits_uop_is_amo fpu_exe_unit__io_ll_iresp_bits_uop_pdst
    //     fpu_exe_unit__io_ll_iresp_bits_uop_rob_idx fpu_exe_unit__io_ll_iresp_bits_uop_stq_idx
    //     fpu_exe_unit__io_ll_iresp_bits_uop_uopc fpu_exe_unit__io_ll_iresp_bits_uop_uses_stq
    //     fpu_exe_unit__io_ll_iresp_valid io_brupdate_b1_mispredict_mask io_brupdate_b1_resolve_mask
    //     io_dis_uops_0_bits_bp_debug_if io_dis_uops_0_bits_bp_xcpt_if io_dis_uops_0_bits_br_mask
    //     io_dis_uops_0_bits_br_tag io_dis_uops_0_bits_bypassable io_dis_uops_0_bits_csr_addr
    //     io_dis_uops_0_bits_debug_fsrc io_dis_uops_0_bits_debug_inst io_dis_uops_0_bits_debug_pc
    //     io_dis_uops_0_bits_debug_tsrc io_dis_uops_0_bits_dst_rtype io_dis_uops_0_bits_edge_inst
    //     io_dis_uops_0_bits_exc_cause io_dis_uops_0_bits_exception io_dis_uops_0_bits_flush_on_commit
    //     io_dis_uops_0_bits_fp_single io_dis_uops_0_bits_fp_val io_dis_uops_0_bits_frs3_en
    //     io_dis_uops_0_bits_ftq_idx io_dis_uops_0_bits_fu_code io_dis_uops_0_bits_imm_packed
    //     io_dis_uops_0_bits_inst io_dis_uops_0_bits_iq_type io_dis_uops_0_bits_is_amo io_dis_uops_0_bits_is_br
    //     io_dis_uops_0_bits_is_fence io_dis_uops_0_bits_is_fencei io_dis_uops_0_bits_is_jal
    //     io_dis_uops_0_bits_is_jalr io_dis_uops_0_bits_is_rvc io_dis_uops_0_bits_is_sfb
    //     io_dis_uops_0_bits_is_sys_pc2epc io_dis_uops_0_bits_is_unique io_dis_uops_0_bits_ldq_idx
    //     io_dis_uops_0_bits_ldst io_dis_uops_0_bits_ldst_is_rs1 io_dis_uops_0_bits_ldst_val io_dis_uops_0_bits_lrs1
    //     io_dis_uops_0_bits_lrs1_rtype io_dis_uops_0_bits_lrs2 io_dis_uops_0_bits_lrs2_rtype
    //     io_dis_uops_0_bits_lrs3 io_dis_uops_0_bits_mem_cmd io_dis_uops_0_bits_mem_signed
    //     io_dis_uops_0_bits_mem_size io_dis_uops_0_bits_pc_lob io_dis_uops_0_bits_pdst io_dis_uops_0_bits_prs1
    //     io_dis_uops_0_bits_prs1_busy io_dis_uops_0_bits_prs2 io_dis_uops_0_bits_prs2_busy io_dis_uops_0_bits_prs3
    //     io_dis_uops_0_bits_prs3_busy io_dis_uops_0_bits_rob_idx io_dis_uops_0_bits_rxq_idx
    //     io_dis_uops_0_bits_stale_pdst io_dis_uops_0_bits_stq_idx io_dis_uops_0_bits_taken io_dis_uops_0_bits_uopc
    //     io_dis_uops_0_bits_uses_ldq io_dis_uops_0_bits_uses_stq io_dis_uops_0_bits_xcpt_ae_if
    //     io_dis_uops_0_bits_xcpt_ma_if io_dis_uops_0_bits_xcpt_pf_if io_dis_uops_0_valid
    //     io_dis_uops_1_bits_bp_debug_if io_dis_uops_1_bits_bp_xcpt_if io_dis_uops_1_bits_br_mask
    //     io_dis_uops_1_bits_br_tag io_dis_uops_1_bits_bypassable io_dis_uops_1_bits_csr_addr
    //     io_dis_uops_1_bits_debug_fsrc io_dis_uops_1_bits_debug_inst io_dis_uops_1_bits_debug_pc
    //     io_dis_uops_1_bits_debug_tsrc io_dis_uops_1_bits_dst_rtype io_dis_uops_1_bits_edge_inst
    //     io_dis_uops_1_bits_exc_cause io_dis_uops_1_bits_exception io_dis_uops_1_bits_flush_on_commit
    //     io_dis_uops_1_bits_fp_single io_dis_uops_1_bits_fp_val io_dis_uops_1_bits_frs3_en
    //     io_dis_uops_1_bits_ftq_idx io_dis_uops_1_bits_fu_code io_dis_uops_1_bits_imm_packed
    //     io_dis_uops_1_bits_inst io_dis_uops_1_bits_iq_type io_dis_uops_1_bits_is_amo io_dis_uops_1_bits_is_br
    //     io_dis_uops_1_bits_is_fence io_dis_uops_1_bits_is_fencei io_dis_uops_1_bits_is_jal
    //     io_dis_uops_1_bits_is_jalr io_dis_uops_1_bits_is_rvc io_dis_uops_1_bits_is_sfb
    //     io_dis_uops_1_bits_is_sys_pc2epc io_dis_uops_1_bits_is_unique io_dis_uops_1_bits_ldst
    //     io_dis_uops_1_bits_ldst_is_rs1 io_dis_uops_1_bits_ldst_val io_dis_uops_1_bits_lrs1
    //     io_dis_uops_1_bits_lrs1_rtype io_dis_uops_1_bits_lrs2 io_dis_uops_1_bits_lrs2_rtype
    //     io_dis_uops_1_bits_lrs3 io_dis_uops_1_bits_mem_cmd io_dis_uops_1_bits_mem_signed
    //     io_dis_uops_1_bits_mem_size io_dis_uops_1_bits_pc_lob io_dis_uops_1_bits_pdst io_dis_uops_1_bits_rob_idx
    //     io_dis_uops_1_bits_rxq_idx io_dis_uops_1_bits_taken io_dis_uops_1_bits_uopc io_dis_uops_1_bits_uses_ldq
    //     io_dis_uops_1_bits_uses_stq io_dis_uops_1_bits_xcpt_ae_if io_dis_uops_1_bits_xcpt_ma_if
    //     io_dis_uops_1_bits_xcpt_pf_if io_fcsr_rm io_flush_pipeline io_from_int_bits_data
    //     io_from_int_bits_fflags_bits_flags io_from_int_bits_fflags_bits_uop_rob_idx io_from_int_bits_fflags_valid
    //     io_from_int_bits_predicated io_from_int_bits_uop_br_mask io_from_int_bits_uop_dst_rtype
    //     io_from_int_bits_uop_fp_val io_from_int_bits_uop_is_amo io_from_int_bits_uop_pdst
    //     io_from_int_bits_uop_rob_idx io_from_int_bits_uop_stq_idx io_from_int_bits_uop_uopc
    //     io_from_int_bits_uop_uses_stq io_from_int_valid io_to_sdq_ready reset
    out.io_to_int_bits_data = in.fpu_exe_unit__io_ll_iresp_bits_data;
    out.io_to_sdq_bits_data = out.io_to_int_bits_data;
    t.fresp_wakeup = in.fpu_exe_unit__io_fresp_valid &&
                     in.fpu_exe_unit__io_fresp_bits_uop_dst_rtype == boom::RT_FLT;
    out.io_wakeups_1_valid = t.fresp_wakeup;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 13 outputs:
    //   fpu_exe_unit__io_ll_iresp_ready io_from_int_ready io_to_int_valid io_to_sdq_valid
    //   io_wakeups_0_bits_fflags_bits_flags io_wakeups_0_bits_fflags_bits_uop_rob_idx io_wakeups_0_bits_fflags_valid
    //   io_wakeups_0_bits_predicated io_wakeups_0_bits_uop_dst_rtype io_wakeups_0_bits_uop_fp_val
    //   io_wakeups_0_bits_uop_pdst io_wakeups_0_bits_uop_rob_idx io_wakeups_0_valid
    //   inputs that become readable at this phase (23):
    //     io_dis_uops_1_bits_ldq_idx io_dis_uops_1_bits_prs1 io_dis_uops_1_bits_prs1_busy io_dis_uops_1_bits_prs2
    //     io_dis_uops_1_bits_prs2_busy io_dis_uops_1_bits_prs3 io_dis_uops_1_bits_prs3_busy
    //     io_dis_uops_1_bits_stale_pdst io_dis_uops_1_bits_stq_idx io_dis_uops_1_valid io_ll_wports_0_bits_data
    //     io_ll_wports_0_bits_uop_br_mask io_ll_wports_0_bits_uop_dst_rtype io_ll_wports_0_bits_uop_fp_val
    //     io_ll_wports_0_bits_uop_is_amo io_ll_wports_0_bits_uop_mem_size io_ll_wports_0_bits_uop_pdst
    //     io_ll_wports_0_bits_uop_rob_idx io_ll_wports_0_bits_uop_stq_idx io_ll_wports_0_bits_uop_uopc
    //     io_ll_wports_0_bits_uop_uses_stq io_ll_wports_0_valid io_to_int_ready
    const bool ready = in.io_to_sdq_ready && in.io_to_int_ready;
    const bool fire = ready && in.fpu_exe_unit__io_ll_iresp_valid;
    const bool is_sdq = in.fpu_exe_unit__io_ll_iresp_bits_uop_uopc == boom::uopSTA;
    out.fpu_exe_unit__io_ll_iresp_ready = ready;
    out.io_to_int_valid = fire && !is_sdq;
    out.io_to_sdq_valid = fire && is_sdq;
    ll_writeback(in, t, out);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    constexpr unsigned kFDiv = 128;
    constexpr unsigned kFuMask = chisel::low_mask(10);
    const int issued = issue_select(in, q);
    register_read(in, q, issued, d);
    d.fu_types_mask = kFuMask & ~(issued >= 0 && (d.rrd_uop.fu_code & kFDiv) ? kFDiv : 0);
    collapse(in, q, t, issued, d);
    write_register_file(in, q, t, d);
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    ph_1(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<FpPipeline_glue::In, FpPipeline_glue_In> && std::is_same_v<FpPipeline_glue::Out, FpPipeline_glue_Out> && FpPipeline_glue::kFrameV3, "FpPipeline_glue: the generated frame was changed");
