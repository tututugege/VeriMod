// FpPipeline_glue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module FpPipeline__glue (the module FpPipeline with its child units cut out; their ports are the child__port fields), cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/FpPipeline_glue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/FpPipeline_glue_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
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
    static constexpr int kNumSlots = boom_cfg::kIssueParams_numEntries_2;
    static constexpr int kDispatchWidth = boom_cfg::kDispatchWidth;
    static constexpr int kNumRegs = boom_cfg::kNumFpPhysRegisters;
    static constexpr int kNumRfReadPorts = 3;
    static constexpr unsigned kFuFdv = 128u;
    static constexpr unsigned kFuMaskBits = 10u;
    using SlotMask = boom_cfg::uint_for_t<kNumSlots>;

    // FpPipeline: FDIV availability mask (REG) and delayed regfile write port 0
    uint16_t fu_mask{};
    uint8_t wport0_valid{};
    uint8_t wport0_addr{};
    llmcpp::u128 wport0_data{};

    // IssueUnitCollapsing: dispatch ready registers and per-slot bitmasks + MicroOps
    uint8_t dis_ready_0{};
    uint8_t dis_ready_1{};
    SlotMask slot_valid{};
    SlotMask slot_is_s2{};
    SlotMask slot_p1{};
    SlotMask slot_p2{};
    SlotMask slot_p3{};
    SlotMask slot_ppred{};
    llmcpp::DArr<boom::MicroOp, kNumSlots> slot_uop{};

    // RegisterFileSynthesizable (64 x 65b) + registered read addresses
    llmcpp::DArr<llmcpp::u128, kNumRegs> fregfile{};
    llmcpp::DArr<uint8_t, kNumRfReadPorts> rf_read_addrs{};

    // RegisterRead pipeline stages (rrd -> exe)
    uint8_t rrd_valid{};
    boom::MicroOp rrd_uop{};
    uint8_t rrd_rs1_zero{};
    uint8_t rrd_rs2_zero{};
    uint8_t rrd_rs3_zero{};

    uint8_t exe_valid{};
    boom::MicroOp exe_uop{};
    llmcpp::u128 exe_rs1_data{};
    llmcpp::u128 exe_rs2_data{};
    llmcpp::u128 exe_rs3_data{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    // Computed in ph_0 (from fpu_exe_unit__io_fu_types & io_flush_pipeline)
    bool iss_valid{};
    uint8_t iss_idx{};
    boom::MicroOp iss_uop{};
    bool wakeups_1_valid{};

    // Computed in ph_1 (from ll_wbarb)
    bool ll_wbarb_out_valid{};
    uint8_t ll_wbarb_out_pdst{};
    uint8_t ll_wbarb_out_dst_rtype{};
    llmcpp::u128 ll_wbarb_out_data{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
  //   - IssueUnitCollapsing (16-entry age-ordered FP issue queue + IssueSlot[0..15])
  //   - RegisterFileSynthesizable (64x65b, 3R2W, delayed wport0, non-bypassable)
  //   - RegisterRead + RegisterReadDecode (1-wide, 2-stage rrd -> exe)
  //   - Arbiter2_ExeUnitResp (ll_wbarb) + HardFloat IEEE->rec65/NaN-box recode
  //   ph_state: outputs from Q (dis_uops ready, fpu_exe_unit req)
  //   ph_0:     to_int/to_sdq data, wakeups_1_valid, issue selection for ph_next
  //   ph_1:     ll_iresp_ready, to_int/to_sdq valid, ll_wbarb -> wakeups_0 & from_int_ready
  //   ph_next:  update REG, wport0, fregfile, RegisterRead pipeline, IssueUnitCollapsing slots
  // FpPipeline_glue models boom.v3.exu.FpPipeline with fpu_exe_unit cut out:
  //   - IssueUnitCollapsing (16-entry age-ordered FP issue queue + IssueSlot[0..15])
  //   - RegisterFileSynthesizable (64x65b, 3R2W, delayed wport0, non-bypassable)
  //   - RegisterRead + RegisterReadDecode (1-wide, 2-stage rrd -> exe)
  //   - Arbiter2_ExeUnitResp (ll_wbarb) + HardFloat IEEE->rec65/NaN-box recode
  // Phases:
  //   ph_state: outputs from Q (dis_uops ready, fpu_exe_unit req)
  //   ph_0:     to_int/to_sdq data, wakeups_1_valid, issue selection for ph_next
  //   ph_1:     ll_iresp_ready, to_int/to_sdq valid, ll_wbarb -> wakeups_0 & from_int_ready
  //   ph_next:  update REG, wport0, fregfile, RegisterRead pipeline, IssueUnitCollapsing slots

  // fp-pipeline.scala:179, FPU.scala:419 recode + NaN-box for 32/64-bit FP loads
  // HardFloat recFNFromFN leaves adjustedExp low bits (0x1ce for f64, 0x2b for f32) on +-0.0.
  LLMCPP_HELPER llmcpp::u128 recode_ll_wport(llmcpp::u128 data, uint8_t mem_size) {
    const uint64_t raw64 = llmcpp::lo64(data);
    const uint64_t ieee64 = ((mem_size == 2u) ? 0xFFFFFFFF00000000ull : 0ull) | raw64;
    llmcpp::u128 x = llmcpp_fp::f64_to_rec65(ieee64);
    if ((ieee64 & 0x7FFFFFFFFFFFFFFFull) == 0ull) {
      x |= llmcpp::u128(0x1CEull) << 52;
    }
    if (((x >> 61) & 7u) != 7u) return x;
    uint64_t y = llmcpp_fp::f32_to_rec33(ieee64 & 0xFFFFFFFFull);
    if ((ieee64 & 0x7FFFFFFFull) == 0ull) {
      y |= 0x15800000ull;
    }
    const uint64_t box_hi_and = (((x >> 32) & 0xFFFFFull) == 0xFFFFFull) ? 1ull : 0ull;
    return ((x >> 61) << 61)
         | (llmcpp::u128(box_hi_and) << 60)
         | (((x >> 53) & 0x7Full) << 53)
         | (llmcpp::u128((y >> 31) & 1u) << 52)
         | (((x >> 32) & 0xFFFFFull) << 32)
         | (llmcpp::u128((y >> 32) & 1u) << 31)
         | llmcpp::u128(y & 0x7FFFFFFFull);
  }

  // issue-unit-age-ordered.scala:36 SaturatingCounterOH for maxShift = 2
  LLMCPP_HELPER uint8_t saturating_counter_oh(uint8_t count_oh, bool inc) {
    if (!inc) return count_oh;
    if (count_oh == 0u) return 1u;
    if ((count_oh & 2u) == 0u) return count_oh << 1;
    return count_oh;
  }

  // issue-unit-age-ordered.scala:89 NullMicroOp for idle issue port
  LLMCPP_HELPER boom::MicroOp null_issue_uop() {
    boom::MicroOp u{};
    u.dst_rtype = boom::RT_X;
    u.lrs1_rtype = boom::RT_X;
    u.lrs2_rtype = boom::RT_X;
    return u;
  }

  // func-unit-decode.scala:255 RegisterReadDecode (fpu=true, fdiv=true; exact PLA from RegisterReadDecode.sv)
  LLMCPP_HELPER boom::MicroOp rrd_decode_uop(const boom::MicroOp& in_uop) {
    boom::MicroOp out = in_uop;
    const uint8_t u = in_uop.uopc & 0x7Fu;
    const bool t3  = (u == 0x04u);
    const bool t6  = (u & 0x3Eu) == 0x06u;
    const bool t49 = (u == 0x2Du);
    const bool t52 = (u & 0x7Cu) == 0x30u;
    const bool t55 = (u & 0x76u) == 0x46u;
    const bool t57 = (u & 0x5Fu) == 0x48u;
    const bool t58 = (u & 0x68u) == 0x48u;
    const bool t59 = (u & 0x72u) == 0x50u;
    const bool t60 = (u & 0x74u) == 0x50u;
    const bool t61 = (u & 0x71u) == 0x51u;
    const bool t62 = (u & 0x78u) == 0x60u;

    const uint8_t br2 = ((u == 0x1Bu) || ((u & 0x7Eu) == 0x1Cu)) ? 4u : 0u;
    const uint8_t br1 = (((u & 0x7Du) == 0x18u) || (u == 0x1Du)) ? 2u : 0u;
    const uint8_t br0 = ((u == 0x19u) || (u == 0x1Au) || (u == 0x1Cu)) ? 1u : 0u;
    out.ctrl_br_type = br2 | br1 | br0;

    out.ctrl_op1_sel = t3 ? 1u : 0u;

    const bool op2_0 = ((u & 0x72u) == 0x00u) || ((u & 0x78u) == 0x00u) || ((u & 0x7Cu) == 0x08u)
                    || ((u & 0x5Du) == 0x09u) || (u == 0x2Eu) || ((u & 0x7Du) == 0x30u);
    out.ctrl_op2_sel = op2_0 ? 1u : 0u;

    const bool imm1 = t3 || ((u & 0x70u) == 0x10u);
    out.ctrl_imm_sel = (imm1 ? 2u : 0u) | (t3 ? 1u : 0u);

    const bool fcn4 = t55 || ((u & 0x67u) == 0x47u) || t57 || t58 || t59 || t60 || t62;
    const bool fcn3 = ((u & 0x2Fu) == 0x09u) || ((u & 0x2Fu) == 0x0Au) || ((u & 0x2Fu) == 0x0Cu)
                   || ((u & 0x35u) == 0x10u) || ((u & 0x5Eu) == 0x10u) || ((u & 0x7Bu) == 0x12u)
                   || ((u & 0x3Au) == 0x18u) || ((u & 0x3Cu) == 0x18u)
                   || t49 || t55 || t57 || t58 || t59 || t61 || t62;
    const bool fcn2 = t6 || ((u & 0x3Du) == 0x08u) || ((u & 0x3Bu) == 0x09u)
                   || ((u & 0x39u) == 0x11u) || ((u & 0x36u) == 0x12u) || ((u & 0x5Eu) == 0x12u)
                   || ((u & 0x36u) == 0x14u) || t57 || t58 || t60 || t62;
    const bool fcn1 = t6 || ((u & 0x3Fu) == 0x0Au) || ((u & 0x3Fu) == 0x0Cu)
                   || ((u & 0x37u) == 0x10u) || ((u & 0x79u) == 0x10u) || ((u & 0x37u) == 0x13u)
                   || ((u & 0x3Bu) == 0x19u) || t49 || ((u & 0x7Eu) == 0x30u)
                   || t57 || t58 || t59 || t60 || t61 || t62;
    const bool fcn0 = ((u & 0x37u) == 0x06u) || ((u & 0x6Fu) == 0x06u) || ((u & 0x3Fu) == 0x0Bu)
                   || ((u & 0x3Eu) == 0x0Cu) || ((u & 0x3Bu) == 0x13u) || ((u & 0x7Eu) == 0x2Eu)
                   || t52 || t55 || t57 || t58 || t59 || t60 || t62;
    out.ctrl_op_fcn = (fcn4 ? 16u : 0u) | (fcn3 ? 8u : 0u) | (fcn2 ? 4u : 0u) | (fcn1 ? 2u : 0u) | (fcn0 ? 1u : 0u);

    out.ctrl_fcn_dw = !(((u & 0x7Bu) == 0x2Bu) || ((u & 0x7Cu) == 0x2Cu) || t52);
    out.ctrl_csr_cmd = 0u;
    out.ctrl_is_load = (u == boom::uopLD);
    out.ctrl_is_sta  = (u == boom::uopSTA) || (u == boom::uopAMO_AG);
    out.ctrl_is_std  = (u == boom::uopSTD) || (out.ctrl_is_sta && (in_uop.lrs2_rtype == boom::RT_FIX));
    if ((u == boom::uopAMO_AG) || (out.ctrl_is_load && (in_uop.mem_cmd == 6u))) {
      out.imm_packed = 0u;
    }
    return out;
  }

  // issue-unit.scala: normalize dispatched uop for FP issue queue
  template <class InT>
  LLMCPP_HELPER boom::MicroOp load_dis_uop(const InT& in, unsigned w) {
    boom::MicroOp u{};
    if (w == 0u) FpPipeline_glue_io::load_io_dis_uops_0_bits(in, u);
    else         FpPipeline_glue_io::load_io_dis_uops_1_bits(in, u);
    u.iw_state = 1u;
    u.ppred = 0u;
    u.ppred_busy = 0u;
    u.iw_p1_poisoned = 0u;
    u.iw_p2_poisoned = 0u;
    if (u.uopc == boom::uopSTA) {
      u.lrs1_rtype = boom::RT_X;
      u.prs1_busy = 0u;
    }
    return u;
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
    out.io_dis_uops_0_ready = q.dis_ready_0;
    out.io_dis_uops_1_ready = q.dis_ready_1;
    out.fpu_exe_unit__io_req_valid = q.exe_valid;
    out.fpu_exe_unit__io_req_bits_rs1_data = q.exe_rs1_data;
    out.fpu_exe_unit__io_req_bits_rs2_data = q.exe_rs2_data;
    out.fpu_exe_unit__io_req_bits_rs3_data = q.exe_rs3_data;
    FpPipeline_glue_io::store_fpu_exe_unit__io_req_bits_uop(out, q.exe_uop);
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
    // fp-pipeline.scala:215 to_int/to_sdq data and wakeups_1 valid
    const uint64_t lli_data = llmcpp::lo64(in.fpu_exe_unit__io_ll_iresp_bits_data);
    out.io_to_int_bits_data = lli_data;
    out.io_to_sdq_bits_data = lli_data;
    t.wakeups_1_valid = in.fpu_exe_unit__io_fresp_valid && (in.fpu_exe_unit__io_fresp_bits_uop_dst_rtype == boom::RT_FLT);
    out.io_wakeups_1_valid = t.wakeups_1_valid;

    // fp-pipeline.scala:119 issue select (IssueUnitCollapsing, issueWidth = 1)
    const uint16_t fu_types = in.fpu_exe_unit__io_fu_types & q.fu_mask;
    const Q::SlotMask s1_req = (~q.slot_is_s2) & q.slot_p1 & q.slot_p2 & q.slot_p3;
    const Q::SlotMask s2_req = q.slot_is_s2 & (q.slot_p1 | q.slot_p2);
    const Q::SlotMask req_mask = in.io_flush_pipeline ? Q::SlotMask(0) : (q.slot_valid & q.slot_ppred & (s1_req | s2_req));

    Q::SlotMask eligible_mask = 0;
    LLMCPP_FOR_EACH_BIT(i, Q::kNumSlots, req_mask) {
      if ((q.slot_uop[i].fu_code & fu_types) != 0u) {
        eligible_mask |= chisel::UIntToOH<Q::kNumSlots>(i);
      }
    }

    t.iss_valid = (eligible_mask != 0);
    if (t.iss_valid) {
      t.iss_idx = chisel::PriorityEncoder<Q::kNumSlots>(eligible_mask);
      t.iss_uop = q.slot_uop.get(t.iss_idx);
      if (chisel::bit(q.slot_is_s2, t.iss_idx)) {
        const bool p1 = chisel::bit(q.slot_p1, t.iss_idx);
        const bool p2 = chisel::bit(q.slot_p2, t.iss_idx);
        const bool pp = chisel::bit(q.slot_ppred, t.iss_idx);
        if (!(p1 && p2 && pp)) {
          if (p1 && pp) {
            t.iss_uop.lrs2_rtype = boom::RT_X;
          } else if (p2 && pp) {
            t.iss_uop.uopc = boom::uopSTD;
            t.iss_uop.lrs1_rtype = boom::RT_X;
          }
        }
      }
    } else {
      t.iss_uop = null_issue_uop();
    }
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
    // fp-pipeline.scala:212 fpiu -> to_int / to_sdq
    const bool lli_ready = in.io_to_sdq_ready && in.io_to_int_ready;
    const bool lli_fire = lli_ready && in.fpu_exe_unit__io_ll_iresp_valid;
    const bool is_sdq = (in.fpu_exe_unit__io_ll_iresp_bits_uop_uopc == boom::uopSTA);
    out.fpu_exe_unit__io_ll_iresp_ready = lli_ready;
    out.io_to_sdq_valid = lli_fire && is_sdq;
    out.io_to_int_valid = lli_fire && !is_sdq;

    // fp-pipeline.scala:175 ll_wbarb (in0=ll_wports[0], in1=from_int, out.ready=1)
    out.io_from_int_ready = !in.io_ll_wports_0_valid;
    t.ll_wbarb_out_valid = in.io_ll_wports_0_valid || in.io_from_int_valid;
    if (in.io_ll_wports_0_valid) {
      t.ll_wbarb_out_pdst = in.io_ll_wports_0_bits_uop_pdst;
      t.ll_wbarb_out_dst_rtype = in.io_ll_wports_0_bits_uop_dst_rtype;
      t.ll_wbarb_out_data = recode_ll_wport(in.io_ll_wports_0_bits_data, in.io_ll_wports_0_bits_uop_mem_size);
      out.io_wakeups_0_bits_uop_rob_idx = in.io_ll_wports_0_bits_uop_rob_idx;
      out.io_wakeups_0_bits_uop_fp_val = in.io_ll_wports_0_bits_uop_fp_val;
      out.io_wakeups_0_bits_predicated = 0u;
      out.io_wakeups_0_bits_fflags_valid = 0u;
      out.io_wakeups_0_bits_fflags_bits_uop_rob_idx = 0u;
      out.io_wakeups_0_bits_fflags_bits_flags = 0u;
    } else {
      t.ll_wbarb_out_pdst = in.io_from_int_bits_uop_pdst;
      t.ll_wbarb_out_dst_rtype = in.io_from_int_bits_uop_dst_rtype;
      t.ll_wbarb_out_data = in.io_from_int_bits_data;
      out.io_wakeups_0_bits_uop_rob_idx = in.io_from_int_bits_uop_rob_idx;
      out.io_wakeups_0_bits_uop_fp_val = in.io_from_int_bits_uop_fp_val;
      out.io_wakeups_0_bits_predicated = in.io_from_int_bits_predicated;
      out.io_wakeups_0_bits_fflags_valid = in.io_from_int_bits_fflags_valid;
      out.io_wakeups_0_bits_fflags_bits_uop_rob_idx = in.io_from_int_bits_fflags_bits_uop_rob_idx;
      out.io_wakeups_0_bits_fflags_bits_flags = in.io_from_int_bits_fflags_bits_flags;
    }
    out.io_wakeups_0_valid = t.ll_wbarb_out_valid;
    out.io_wakeups_0_bits_uop_pdst = t.ll_wbarb_out_pdst;
    out.io_wakeups_0_bits_uop_dst_rtype = t.ll_wbarb_out_dst_rtype;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // 1. FpPipeline: FDIV availability mask (REG) and delayed write port 0
    const bool fdiv_issued = t.iss_valid && ((t.iss_uop.fu_code & Q::kFuFdv) != 0u);
    d.fu_mask = chisel::low_mask(Q::kFuMaskBits) & ~(fdiv_issued ? Q::kFuFdv : 0u);
    d.wport0_valid = (t.ll_wbarb_out_valid && (t.ll_wbarb_out_dst_rtype == boom::RT_FLT)) ? 1u : 0u;
    d.wport0_addr = t.ll_wbarb_out_pdst & (Q::kNumRegs - 1);
    d.wport0_data = t.ll_wbarb_out_data;

    // 2. RegisterFileSynthesizable (reads before writes, W0=fresp, W1=wport0)
    const llmcpp::u128 rf0 = q.fregfile.get(q.rf_read_addrs[0] & (Q::kNumRegs - 1));
    const llmcpp::u128 rf1 = q.fregfile.get(q.rf_read_addrs[1] & (Q::kNumRegs - 1));
    const llmcpp::u128 rf2 = q.fregfile.get(q.rf_read_addrs[2] & (Q::kNumRegs - 1));
    d.rf_read_addrs.at(0) = t.iss_uop.prs1;
    d.rf_read_addrs.at(1) = t.iss_uop.prs2;
    d.rf_read_addrs.at(2) = t.iss_uop.prs3;

    if (in.fpu_exe_unit__io_fresp_valid && (in.fpu_exe_unit__io_fresp_bits_uop_dst_rtype != boom::RT_X)) {
      d.fregfile.set(in.fpu_exe_unit__io_fresp_bits_uop_pdst & (Q::kNumRegs - 1), in.fpu_exe_unit__io_fresp_bits_data);
    }
    if (q.wport0_valid) {
      d.fregfile.set(q.wport0_addr & (Q::kNumRegs - 1), q.wport0_data);
    }

    // 3. RegisterRead + RegisterReadDecode
    const boom::MicroOp rrd_dec = rrd_decode_uop(t.iss_uop);
    d.rrd_valid = (t.iss_valid && ((in.io_brupdate_b1_mispredict_mask & rrd_dec.br_mask) == 0u)) ? 1u : 0u;
    d.rrd_uop = rrd_dec;
    d.rrd_uop.br_mask = rrd_dec.br_mask & ~in.io_brupdate_b1_resolve_mask;
    d.rrd_rs1_zero = (t.iss_uop.prs1 == 0u) ? 1u : 0u;
    d.rrd_rs2_zero = (t.iss_uop.prs2 == 0u) ? 1u : 0u;
    d.rrd_rs3_zero = (t.iss_uop.prs3 == 0u) ? 1u : 0u;

    const bool rrd_kill = in.io_flush_pipeline || ((in.io_brupdate_b1_mispredict_mask & q.rrd_uop.br_mask) != 0u);
    d.exe_valid = in.reset ? 0u : ((!rrd_kill && q.rrd_valid) ? 1u : 0u);
    if (rrd_kill) {
      d.exe_uop = boom::MicroOp{};
      d.exe_uop.dst_rtype = boom::RT_X;
    } else {
      d.exe_uop = q.rrd_uop;
    }
    d.exe_uop.br_mask = q.rrd_uop.br_mask & ~in.io_brupdate_b1_resolve_mask;
    d.exe_rs1_data = q.rrd_rs1_zero ? llmcpp::u128(0) : rf0;
    d.exe_rs2_data = q.rrd_rs2_zero ? llmcpp::u128(0) : rf1;
    d.exe_rs3_data = q.rrd_rs3_zero ? llmcpp::u128(0) : rf2;

    // 4. IssueUnitCollapsing: collapsing shift, dispatch availability, slot updates + wakeups
    uint8_t shamts_oh[Q::kNumSlots + Q::kDispatchWidth]{};
    shamts_oh[0] = 0u;
    for (int i = 1; i < Q::kNumSlots + Q::kDispatchWidth; ++i) {
      const bool prev_vac = (i - 1 < Q::kNumSlots) ? !chisel::bit(q.slot_valid, i - 1) : !in.io_dis_uops_0_valid;
      shamts_oh[i] = saturating_counter_oh(shamts_oh[i - 1], prev_vac);
    }

    Q::SlotMask vacate_mask = 0;
    if (t.iss_valid) {
      const bool s2 = chisel::bit(q.slot_is_s2, t.iss_idx);
      const bool all_rdy = chisel::bit(q.slot_p1, t.iss_idx) && chisel::bit(q.slot_p2, t.iss_idx) && chisel::bit(q.slot_ppred, t.iss_idx);
      if (!s2 || all_rdy) {
        vacate_mask = chisel::UIntToOH<Q::kNumSlots>(t.iss_idx);
      }
    }
    const Q::SlotMask slot_will_be_valid = q.slot_valid & ~vacate_mask;

    bool dis_will_be_valid[Q::kDispatchWidth]{};
    dis_will_be_valid[0] = in.io_dis_uops_0_valid && !in.io_dis_uops_0_bits_exception && !in.io_dis_uops_0_bits_is_fence && !in.io_dis_uops_0_bits_is_fencei;
    dis_will_be_valid[1] = in.io_dis_uops_1_valid && !in.io_dis_uops_1_bits_exception && !in.io_dis_uops_1_bits_is_fence && !in.io_dis_uops_1_bits_is_fencei;

    const bool w0_v = t.ll_wbarb_out_valid;
    const uint8_t w0_pdst = t.ll_wbarb_out_pdst;
    const bool w1_v = t.wakeups_1_valid;
    const uint8_t w1_pdst = in.fpu_exe_unit__io_fresp_bits_uop_pdst;

    unsigned num_available = 0;
    Q::SlotMask next_valid = 0;
    Q::SlotMask next_is_s2 = 0;
    Q::SlotMask next_p1 = 0;
    Q::SlotMask next_p2 = 0;
    Q::SlotMask next_p3 = 0;
    Q::SlotMask next_ppred = 0;

    for (unsigned i = 0; i < Q::kNumSlots; ++i) {
      const bool clear_i = (shamts_oh[i] != 0u);
      bool in_valid_i = false;
      unsigned in_src_i = i + 1u;
      for (unsigned j = 1; j <= Q::kDispatchWidth; ++j) {
        if (shamts_oh[i + j] == (1u << (j - 1u))) {
          const unsigned idx = i + j;
          in_valid_i = (idx < Q::kNumSlots) ? chisel::bit(slot_will_be_valid, idx) : dis_will_be_valid[idx - Q::kNumSlots];
          in_src_i = idx;
        }
      }

      if ((!chisel::bit(slot_will_be_valid, i) || clear_i) && !in_valid_i) {
        num_available++;
      }

      if (in.reset) {
        continue;
      }

      if (in_valid_i) {
        uint8_t st = 0;
        bool p1_b = false, p2_b = false, p3_b = false, pp_b = false;
        uint8_t prs1_c = 0, prs2_c = 0, prs3_c = 0;

        if (in_src_i < Q::kNumSlots) {
          const boom::MicroOp& src_uop = q.slot_uop[in_src_i];
          const bool src_s2 = chisel::bit(q.slot_is_s2, in_src_i);
          const bool src_p1 = chisel::bit(q.slot_p1, in_src_i);
          const bool src_p2 = chisel::bit(q.slot_p2, in_src_i);
          const bool src_p3 = chisel::bit(q.slot_p3, in_src_i);
          const bool src_pp = chisel::bit(q.slot_ppred, in_src_i);
          const bool granted_s = t.iss_valid && (t.iss_idx == in_src_i);
          const bool vac_s = chisel::bit(vacate_mask, in_src_i);
          const bool killed_s = ((in.io_brupdate_b1_mispredict_mask & src_uop.br_mask) != 0u);
          const bool partial_s = !in.io_flush_pipeline && !vac_s && granted_s && src_s2;

          if (in.io_flush_pipeline || killed_s || vac_s) st = 0u;
          else if (granted_s && src_s2) st = 1u;
          else st = src_s2 ? 2u : 1u;

          d.slot_uop.set(i, src_uop);
          d.slot_uop.update(i, [&](boom::MicroOp& u) {
            u.iw_state = st;
            u.br_mask = src_uop.br_mask & ~in.io_brupdate_b1_resolve_mask;
            u.prs1_busy = src_p1 ? 0u : 1u;
            u.prs2_busy = src_p2 ? 0u : 1u;
            u.prs3_busy = src_p3 ? 0u : 1u;
            u.ppred_busy = src_pp ? 0u : 1u;
            u.iw_p1_poisoned = 0u;
            u.iw_p2_poisoned = 0u;
            if (partial_s) {
              if (src_p1) { u.uopc = boom::uopSTD; u.lrs1_rtype = boom::RT_X; }
              else        { u.lrs2_rtype = boom::RT_X; }
            }
          });
          p1_b = src_p1; p2_b = src_p2; p3_b = src_p3; pp_b = src_pp;
          prs1_c = src_uop.prs1; prs2_c = src_uop.prs2; prs3_c = src_uop.prs3;
        } else {
          const boom::MicroOp dis_uop = load_dis_uop(in, in_src_i - Q::kNumSlots);
          d.slot_uop.set(i, dis_uop);
          st = in.io_flush_pipeline ? 0u : 1u;
          p1_b = !dis_uop.prs1_busy;
          p2_b = !dis_uop.prs2_busy;
          p3_b = !dis_uop.prs3_busy;
          pp_b = !dis_uop.ppred_busy;
          prs1_c = dis_uop.prs1; prs2_c = dis_uop.prs2; prs3_c = dis_uop.prs3;
        }

        if (st != 0u) {
          const Q::SlotMask bit_i = chisel::UIntToOH<Q::kNumSlots>(i);
          next_valid |= bit_i;
          if (st == 2u) next_is_s2 |= bit_i;
          if (p1_b || (w0_v && w0_pdst == prs1_c) || (w1_v && w1_pdst == prs1_c)) next_p1 |= bit_i;
          if (p2_b || (w0_v && w0_pdst == prs2_c) || (w1_v && w1_pdst == prs2_c)) next_p2 |= bit_i;
          if (p3_b || (w0_v && w0_pdst == prs3_c) || (w1_v && w1_pdst == prs3_c)) next_p3 |= bit_i;
          if (pp_b) next_ppred |= bit_i;
        }
      } else if (chisel::bit(q.slot_valid, i)) {
        const boom::MicroOp& cur = q.slot_uop[i];
        const bool cur_s2 = chisel::bit(q.slot_is_s2, i);
        const bool cur_p1 = chisel::bit(q.slot_p1, i);
        const bool cur_p2 = chisel::bit(q.slot_p2, i);
        const bool cur_p3 = chisel::bit(q.slot_p3, i);
        const bool cur_pp = chisel::bit(q.slot_ppred, i);
        const bool granted_i = t.iss_valid && (t.iss_idx == i);
        const bool vac_i = chisel::bit(vacate_mask, i);
        const bool killed_i = ((in.io_brupdate_b1_mispredict_mask & cur.br_mask) != 0u);
        const bool partial_i = !in.io_flush_pipeline && !vac_i && granted_i && cur_s2;

        uint8_t st = 0;
        if (in.io_flush_pipeline || clear_i || killed_i || vac_i) st = 0u;
        else if (granted_i && cur_s2) st = 1u;
        else st = cur_s2 ? 2u : 1u;

        if (st != 0u) {
          const uint16_t next_bmask = cur.br_mask & ~in.io_brupdate_b1_resolve_mask;
          if (next_bmask != cur.br_mask || partial_i) {
            d.slot_uop.update(i, [&](boom::MicroOp& u) {
              u.br_mask = next_bmask;
              if (partial_i) {
                if (cur_p1) { u.uopc = boom::uopSTD; u.lrs1_rtype = boom::RT_X; }
                else        { u.lrs2_rtype = boom::RT_X; }
              }
            });
          }
          const Q::SlotMask bit_i = chisel::UIntToOH<Q::kNumSlots>(i);
          next_valid |= bit_i;
          if (st == 2u) next_is_s2 |= bit_i;
          if (cur_p1 || (w0_v && w0_pdst == cur.prs1) || (w1_v && w1_pdst == cur.prs1)) next_p1 |= bit_i;
          if (cur_p2 || (w0_v && w0_pdst == cur.prs2) || (w1_v && w1_pdst == cur.prs2)) next_p2 |= bit_i;
          if (cur_p3 || (w0_v && w0_pdst == cur.prs3) || (w1_v && w1_pdst == cur.prs3)) next_p3 |= bit_i;
          if (cur_pp) next_ppred |= bit_i;
        }
      }
    }

    d.slot_valid = in.reset ? Q::SlotMask(0) : next_valid;
    d.slot_is_s2 = in.reset ? Q::SlotMask(0) : next_is_s2;
    d.slot_p1    = in.reset ? Q::SlotMask(0) : next_p1;
    d.slot_p2    = in.reset ? Q::SlotMask(0) : next_p2;
    d.slot_p3    = in.reset ? Q::SlotMask(0) : next_p3;
    d.slot_ppred = in.reset ? Q::SlotMask(0) : next_ppred;
    d.dis_ready_0 = (num_available > 0u) ? 1u : 0u;
    d.dis_ready_1 = (num_available > 1u) ? 1u : 0u;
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
