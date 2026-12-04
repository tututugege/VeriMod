// BoomTile_glue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module BoomTile__glue (the module BoomTile with its child units cut out; their ports are the child__port fields), cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/BoomTile_glue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/BoomTile_glue_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/BoomTile_glue_io.h"
struct BoomTile_glue {
  using In = BoomTile_glue_In; using Out = BoomTile_glue_Out; using Care = BoomTile_glue_Care; using Out_S = BoomTile_glue_Out_S;
  using In_0 = BoomTile_glue_In_0; using Out_0 = BoomTile_glue_Out_0;
  using In_1 = BoomTile_glue_In_1; using Out_1 = BoomTile_glue_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Modeled classes:
    //   - BoomTile / BoomTileModuleImp (tile.scala:82,174): glue wiring with core/lsu/dcache/frontend/ptw/tlMasterXbar cut out
    //   - IntXbar_i4_o1 (Xbar.scala:12): 4-input interrupt concatenation to core interrupts
    //   - HellaCacheArbiter(n=1) (HellaCacheArbiter.scala:11): single-requestor passthrough between ptw.io.mem and lsu.io.hellacache
    // Phase summary:
    //   - ph_state: no state outputs
    //   - ph_0: forwards external interrupts via IntXbar and HellaCacheArbiter request/s1_kill/req_ready/s2_nack/s2_xcpt_ae_ld
    //   - ph_1: forwards HellaCacheArbiter response (resp_valid, resp_bits_data) from lsu to ptw
    //   - ph_next: stateless (no registers)
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 11 outputs:
    //   core__io_interrupts_debug core__io_interrupts_meip core__io_interrupts_msip core__io_interrupts_mtip
    //   core__io_interrupts_seip lsu__io_hellacache_req_bits_addr lsu__io_hellacache_req_valid
    //   lsu__io_hellacache_s1_kill ptw__io_mem_req_ready ptw__io_mem_s2_nack ptw__io_mem_s2_xcpt_ae_ld
    //   inputs that become readable at this phase (608):
    //     auto_buffer_out_a_ready auto_buffer_out_b_bits_address auto_buffer_out_b_bits_corrupt
    //     auto_buffer_out_b_bits_mask auto_buffer_out_b_bits_opcode auto_buffer_out_b_bits_param
    //     auto_buffer_out_b_bits_size auto_buffer_out_b_bits_source auto_buffer_out_b_valid auto_buffer_out_c_ready
    //     auto_buffer_out_d_bits_corrupt auto_buffer_out_d_bits_data auto_buffer_out_d_bits_denied
    //     auto_buffer_out_d_bits_opcode auto_buffer_out_d_bits_param auto_buffer_out_d_bits_sink
    //     auto_buffer_out_d_bits_size auto_buffer_out_d_bits_source auto_buffer_out_d_valid auto_buffer_out_e_ready
    //     auto_hartid_in auto_int_local_in_0_0 auto_int_local_in_1_0 auto_int_local_in_1_1 auto_int_local_in_2_0
    //     auto_int_local_in_3_0 core__io_ifu_brupdate_b2_mispredict core__io_ifu_brupdate_b2_taken
    //     core__io_ifu_brupdate_b2_uop_ftq_idx core__io_ifu_brupdate_b2_uop_pc_lob core__io_ifu_redirect_ftq_idx
    //     core__io_ifu_redirect_val core__io_ifu_sfence_bits_addr core__io_ifu_sfence_bits_rs1
    //     core__io_ifu_sfence_bits_rs2 core__io_ifu_sfence_valid core__io_lsu_brupdate_b1_mispredict_mask
    //     core__io_lsu_brupdate_b1_resolve_mask core__io_lsu_brupdate_b2_mispredict
    //     core__io_lsu_brupdate_b2_uop_ldq_idx core__io_lsu_brupdate_b2_uop_stq_idx
    //     core__io_lsu_commit_load_at_rob_head core__io_lsu_commit_uops_0_uses_ldq
    //     core__io_lsu_commit_uops_0_uses_stq core__io_lsu_commit_uops_1_uses_ldq
    //     core__io_lsu_commit_uops_1_uses_stq core__io_lsu_dis_uops_0_bits_bp_debug_if
    //     core__io_lsu_dis_uops_0_bits_bp_xcpt_if core__io_lsu_dis_uops_0_bits_br_tag
    //     core__io_lsu_dis_uops_0_bits_bypassable core__io_lsu_dis_uops_0_bits_csr_addr
    //     core__io_lsu_dis_uops_0_bits_ctrl_br_type core__io_lsu_dis_uops_0_bits_ctrl_csr_cmd
    //     core__io_lsu_dis_uops_0_bits_ctrl_fcn_dw core__io_lsu_dis_uops_0_bits_ctrl_imm_sel
    //     core__io_lsu_dis_uops_0_bits_ctrl_is_load core__io_lsu_dis_uops_0_bits_ctrl_is_sta
    //     core__io_lsu_dis_uops_0_bits_ctrl_is_std core__io_lsu_dis_uops_0_bits_ctrl_op1_sel
    //     core__io_lsu_dis_uops_0_bits_ctrl_op2_sel core__io_lsu_dis_uops_0_bits_ctrl_op_fcn
    //     core__io_lsu_dis_uops_0_bits_debug_fsrc core__io_lsu_dis_uops_0_bits_debug_inst
    //     core__io_lsu_dis_uops_0_bits_debug_pc core__io_lsu_dis_uops_0_bits_debug_tsrc
    //     core__io_lsu_dis_uops_0_bits_dst_rtype core__io_lsu_dis_uops_0_bits_edge_inst
    //     core__io_lsu_dis_uops_0_bits_exc_cause core__io_lsu_dis_uops_0_bits_exception
    //     core__io_lsu_dis_uops_0_bits_flush_on_commit core__io_lsu_dis_uops_0_bits_fp_single
    //     core__io_lsu_dis_uops_0_bits_fp_val core__io_lsu_dis_uops_0_bits_frs3_en
    //     core__io_lsu_dis_uops_0_bits_ftq_idx core__io_lsu_dis_uops_0_bits_fu_code
    //     core__io_lsu_dis_uops_0_bits_imm_packed core__io_lsu_dis_uops_0_bits_inst
    //     core__io_lsu_dis_uops_0_bits_iq_type core__io_lsu_dis_uops_0_bits_is_amo
    //     core__io_lsu_dis_uops_0_bits_is_br core__io_lsu_dis_uops_0_bits_is_fence
    //     core__io_lsu_dis_uops_0_bits_is_fencei core__io_lsu_dis_uops_0_bits_is_jal
    //     core__io_lsu_dis_uops_0_bits_is_jalr core__io_lsu_dis_uops_0_bits_is_rvc
    //     core__io_lsu_dis_uops_0_bits_is_sfb core__io_lsu_dis_uops_0_bits_is_sys_pc2epc
    //     core__io_lsu_dis_uops_0_bits_is_unique core__io_lsu_dis_uops_0_bits_iw_p1_poisoned
    //     core__io_lsu_dis_uops_0_bits_iw_p2_poisoned core__io_lsu_dis_uops_0_bits_iw_state
    //     core__io_lsu_dis_uops_0_bits_ldq_idx core__io_lsu_dis_uops_0_bits_ldst
    //     core__io_lsu_dis_uops_0_bits_ldst_is_rs1 core__io_lsu_dis_uops_0_bits_ldst_val
    //     core__io_lsu_dis_uops_0_bits_lrs1 core__io_lsu_dis_uops_0_bits_lrs1_rtype
    //     core__io_lsu_dis_uops_0_bits_lrs2 core__io_lsu_dis_uops_0_bits_lrs2_rtype
    //     core__io_lsu_dis_uops_0_bits_lrs3 core__io_lsu_dis_uops_0_bits_mem_cmd
    //     core__io_lsu_dis_uops_0_bits_mem_signed core__io_lsu_dis_uops_0_bits_mem_size
    //     core__io_lsu_dis_uops_0_bits_pc_lob core__io_lsu_dis_uops_0_bits_prs3 core__io_lsu_dis_uops_0_bits_rxq_idx
    //     core__io_lsu_dis_uops_0_bits_stq_idx core__io_lsu_dis_uops_0_bits_taken core__io_lsu_dis_uops_0_bits_uopc
    //     core__io_lsu_dis_uops_0_bits_uses_ldq core__io_lsu_dis_uops_0_bits_uses_stq
    //     core__io_lsu_dis_uops_0_bits_xcpt_ae_if core__io_lsu_dis_uops_0_bits_xcpt_ma_if
    //     core__io_lsu_dis_uops_0_bits_xcpt_pf_if core__io_lsu_dis_uops_1_bits_bp_debug_if
    //     core__io_lsu_dis_uops_1_bits_bp_xcpt_if core__io_lsu_dis_uops_1_bits_br_tag
    //     core__io_lsu_dis_uops_1_bits_bypassable core__io_lsu_dis_uops_1_bits_csr_addr
    //     core__io_lsu_dis_uops_1_bits_ctrl_br_type core__io_lsu_dis_uops_1_bits_ctrl_csr_cmd
    //     core__io_lsu_dis_uops_1_bits_ctrl_fcn_dw core__io_lsu_dis_uops_1_bits_ctrl_imm_sel
    //     core__io_lsu_dis_uops_1_bits_ctrl_is_load core__io_lsu_dis_uops_1_bits_ctrl_is_sta
    //     core__io_lsu_dis_uops_1_bits_ctrl_is_std core__io_lsu_dis_uops_1_bits_ctrl_op1_sel
    //     core__io_lsu_dis_uops_1_bits_ctrl_op2_sel core__io_lsu_dis_uops_1_bits_ctrl_op_fcn
    //     core__io_lsu_dis_uops_1_bits_debug_fsrc core__io_lsu_dis_uops_1_bits_debug_inst
    //     core__io_lsu_dis_uops_1_bits_debug_pc core__io_lsu_dis_uops_1_bits_debug_tsrc
    //     core__io_lsu_dis_uops_1_bits_dst_rtype core__io_lsu_dis_uops_1_bits_edge_inst
    //     core__io_lsu_dis_uops_1_bits_exc_cause core__io_lsu_dis_uops_1_bits_exception
    //     core__io_lsu_dis_uops_1_bits_flush_on_commit core__io_lsu_dis_uops_1_bits_fp_single
    //     core__io_lsu_dis_uops_1_bits_fp_val core__io_lsu_dis_uops_1_bits_frs3_en
    //     core__io_lsu_dis_uops_1_bits_ftq_idx core__io_lsu_dis_uops_1_bits_fu_code
    //     core__io_lsu_dis_uops_1_bits_imm_packed core__io_lsu_dis_uops_1_bits_inst
    //     core__io_lsu_dis_uops_1_bits_iq_type core__io_lsu_dis_uops_1_bits_is_amo
    //     core__io_lsu_dis_uops_1_bits_is_br core__io_lsu_dis_uops_1_bits_is_fence
    //     core__io_lsu_dis_uops_1_bits_is_fencei core__io_lsu_dis_uops_1_bits_is_jal
    //     core__io_lsu_dis_uops_1_bits_is_jalr core__io_lsu_dis_uops_1_bits_is_rvc
    //     core__io_lsu_dis_uops_1_bits_is_sfb core__io_lsu_dis_uops_1_bits_is_sys_pc2epc
    //     core__io_lsu_dis_uops_1_bits_is_unique core__io_lsu_dis_uops_1_bits_iw_p1_poisoned
    //     core__io_lsu_dis_uops_1_bits_iw_p2_poisoned core__io_lsu_dis_uops_1_bits_iw_state
    //     core__io_lsu_dis_uops_1_bits_ldst core__io_lsu_dis_uops_1_bits_ldst_is_rs1
    //     core__io_lsu_dis_uops_1_bits_ldst_val core__io_lsu_dis_uops_1_bits_lrs1
    //     core__io_lsu_dis_uops_1_bits_lrs1_rtype core__io_lsu_dis_uops_1_bits_lrs2
    //     core__io_lsu_dis_uops_1_bits_lrs2_rtype core__io_lsu_dis_uops_1_bits_lrs3
    //     core__io_lsu_dis_uops_1_bits_mem_cmd core__io_lsu_dis_uops_1_bits_mem_signed
    //     core__io_lsu_dis_uops_1_bits_mem_size core__io_lsu_dis_uops_1_bits_pc_lob
    //     core__io_lsu_dis_uops_1_bits_rxq_idx core__io_lsu_dis_uops_1_bits_taken core__io_lsu_dis_uops_1_bits_uopc
    //     core__io_lsu_dis_uops_1_bits_uses_ldq core__io_lsu_dis_uops_1_bits_uses_stq
    //     core__io_lsu_dis_uops_1_bits_xcpt_ae_if core__io_lsu_dis_uops_1_bits_xcpt_ma_if
    //     core__io_lsu_dis_uops_1_bits_xcpt_pf_if core__io_lsu_exception core__io_lsu_exe_0_req_bits_addr
    //     core__io_lsu_exe_0_req_bits_data core__io_lsu_exe_0_req_bits_mxcpt_valid
    //     core__io_lsu_exe_0_req_bits_sfence_bits_addr core__io_lsu_exe_0_req_bits_sfence_bits_rs1
    //     core__io_lsu_exe_0_req_bits_sfence_bits_rs2 core__io_lsu_exe_0_req_bits_sfence_valid
    //     core__io_lsu_exe_0_req_bits_uop_bp_debug_if core__io_lsu_exe_0_req_bits_uop_bp_xcpt_if
    //     core__io_lsu_exe_0_req_bits_uop_br_mask core__io_lsu_exe_0_req_bits_uop_br_tag
    //     core__io_lsu_exe_0_req_bits_uop_bypassable core__io_lsu_exe_0_req_bits_uop_csr_addr
    //     core__io_lsu_exe_0_req_bits_uop_ctrl_br_type core__io_lsu_exe_0_req_bits_uop_ctrl_csr_cmd
    //     core__io_lsu_exe_0_req_bits_uop_ctrl_fcn_dw core__io_lsu_exe_0_req_bits_uop_ctrl_imm_sel
    //     core__io_lsu_exe_0_req_bits_uop_ctrl_is_load core__io_lsu_exe_0_req_bits_uop_ctrl_is_sta
    //     core__io_lsu_exe_0_req_bits_uop_ctrl_is_std core__io_lsu_exe_0_req_bits_uop_ctrl_op1_sel
    //     core__io_lsu_exe_0_req_bits_uop_ctrl_op2_sel core__io_lsu_exe_0_req_bits_uop_ctrl_op_fcn
    //     core__io_lsu_exe_0_req_bits_uop_debug_fsrc core__io_lsu_exe_0_req_bits_uop_debug_inst
    //     core__io_lsu_exe_0_req_bits_uop_debug_pc core__io_lsu_exe_0_req_bits_uop_debug_tsrc
    //     core__io_lsu_exe_0_req_bits_uop_dst_rtype core__io_lsu_exe_0_req_bits_uop_edge_inst
    //     core__io_lsu_exe_0_req_bits_uop_exc_cause core__io_lsu_exe_0_req_bits_uop_exception
    //     core__io_lsu_exe_0_req_bits_uop_flush_on_commit core__io_lsu_exe_0_req_bits_uop_fp_single
    //     core__io_lsu_exe_0_req_bits_uop_fp_val core__io_lsu_exe_0_req_bits_uop_frs3_en
    //     core__io_lsu_exe_0_req_bits_uop_ftq_idx core__io_lsu_exe_0_req_bits_uop_fu_code
    //     core__io_lsu_exe_0_req_bits_uop_imm_packed core__io_lsu_exe_0_req_bits_uop_inst
    //     core__io_lsu_exe_0_req_bits_uop_iq_type core__io_lsu_exe_0_req_bits_uop_is_amo
    //     core__io_lsu_exe_0_req_bits_uop_is_br core__io_lsu_exe_0_req_bits_uop_is_fence
    //     core__io_lsu_exe_0_req_bits_uop_is_fencei core__io_lsu_exe_0_req_bits_uop_is_jal
    //     core__io_lsu_exe_0_req_bits_uop_is_jalr core__io_lsu_exe_0_req_bits_uop_is_rvc
    //     core__io_lsu_exe_0_req_bits_uop_is_sfb core__io_lsu_exe_0_req_bits_uop_is_sys_pc2epc
    //     core__io_lsu_exe_0_req_bits_uop_is_unique core__io_lsu_exe_0_req_bits_uop_iw_state
    //     core__io_lsu_exe_0_req_bits_uop_ldq_idx core__io_lsu_exe_0_req_bits_uop_ldst
    //     core__io_lsu_exe_0_req_bits_uop_ldst_is_rs1 core__io_lsu_exe_0_req_bits_uop_ldst_val
    //     core__io_lsu_exe_0_req_bits_uop_lrs1 core__io_lsu_exe_0_req_bits_uop_lrs1_rtype
    //     core__io_lsu_exe_0_req_bits_uop_lrs2 core__io_lsu_exe_0_req_bits_uop_lrs2_rtype
    //     core__io_lsu_exe_0_req_bits_uop_lrs3 core__io_lsu_exe_0_req_bits_uop_mem_cmd
    //     core__io_lsu_exe_0_req_bits_uop_mem_signed core__io_lsu_exe_0_req_bits_uop_mem_size
    //     core__io_lsu_exe_0_req_bits_uop_pc_lob core__io_lsu_exe_0_req_bits_uop_pdst
    //     core__io_lsu_exe_0_req_bits_uop_ppred core__io_lsu_exe_0_req_bits_uop_ppred_busy
    //     core__io_lsu_exe_0_req_bits_uop_prs1 core__io_lsu_exe_0_req_bits_uop_prs1_busy
    //     core__io_lsu_exe_0_req_bits_uop_prs2 core__io_lsu_exe_0_req_bits_uop_prs2_busy
    //     core__io_lsu_exe_0_req_bits_uop_prs3 core__io_lsu_exe_0_req_bits_uop_prs3_busy
    //     core__io_lsu_exe_0_req_bits_uop_rob_idx core__io_lsu_exe_0_req_bits_uop_rxq_idx
    //     core__io_lsu_exe_0_req_bits_uop_stale_pdst core__io_lsu_exe_0_req_bits_uop_stq_idx
    //     core__io_lsu_exe_0_req_bits_uop_taken core__io_lsu_exe_0_req_bits_uop_uopc
    //     core__io_lsu_exe_0_req_bits_uop_uses_ldq core__io_lsu_exe_0_req_bits_uop_uses_stq
    //     core__io_lsu_exe_0_req_bits_uop_xcpt_ae_if core__io_lsu_exe_0_req_bits_uop_xcpt_ma_if
    //     core__io_lsu_exe_0_req_bits_uop_xcpt_pf_if core__io_lsu_exe_0_req_valid core__io_lsu_rob_head_idx
    //     core__io_ptw_pmp_0_addr core__io_ptw_pmp_0_cfg_a core__io_ptw_pmp_0_cfg_l core__io_ptw_pmp_0_cfg_r
    //     core__io_ptw_pmp_0_cfg_w core__io_ptw_pmp_0_cfg_x core__io_ptw_pmp_0_mask core__io_ptw_pmp_1_addr
    //     core__io_ptw_pmp_1_cfg_a core__io_ptw_pmp_1_cfg_l core__io_ptw_pmp_1_cfg_r core__io_ptw_pmp_1_cfg_w
    //     core__io_ptw_pmp_1_cfg_x core__io_ptw_pmp_1_mask core__io_ptw_pmp_2_addr core__io_ptw_pmp_2_cfg_a
    //     core__io_ptw_pmp_2_cfg_l core__io_ptw_pmp_2_cfg_r core__io_ptw_pmp_2_cfg_w core__io_ptw_pmp_2_cfg_x
    //     core__io_ptw_pmp_2_mask core__io_ptw_pmp_3_addr core__io_ptw_pmp_3_cfg_a core__io_ptw_pmp_3_cfg_l
    //     core__io_ptw_pmp_3_cfg_r core__io_ptw_pmp_3_cfg_w core__io_ptw_pmp_3_cfg_x core__io_ptw_pmp_3_mask
    //     core__io_ptw_pmp_4_addr core__io_ptw_pmp_4_cfg_a core__io_ptw_pmp_4_cfg_l core__io_ptw_pmp_4_cfg_r
    //     core__io_ptw_pmp_4_cfg_w core__io_ptw_pmp_4_cfg_x core__io_ptw_pmp_4_mask core__io_ptw_pmp_5_addr
    //     core__io_ptw_pmp_5_cfg_a core__io_ptw_pmp_5_cfg_l core__io_ptw_pmp_5_cfg_r core__io_ptw_pmp_5_cfg_w
    //     core__io_ptw_pmp_5_cfg_x core__io_ptw_pmp_5_mask core__io_ptw_pmp_6_addr core__io_ptw_pmp_6_cfg_a
    //     core__io_ptw_pmp_6_cfg_l core__io_ptw_pmp_6_cfg_r core__io_ptw_pmp_6_cfg_w core__io_ptw_pmp_6_cfg_x
    //     core__io_ptw_pmp_6_mask core__io_ptw_pmp_7_addr core__io_ptw_pmp_7_cfg_a core__io_ptw_pmp_7_cfg_l
    //     core__io_ptw_pmp_7_cfg_r core__io_ptw_pmp_7_cfg_w core__io_ptw_pmp_7_cfg_x core__io_ptw_pmp_7_mask
    //     core__io_ptw_ptbr_mode core__io_ptw_ptbr_ppn core__io_ptw_sfence_bits_addr core__io_ptw_sfence_bits_rs1
    //     core__io_ptw_sfence_bits_rs2 core__io_ptw_sfence_valid core__io_ptw_status_debug core__io_ptw_status_dprv
    //     core__io_ptw_status_mxr core__io_ptw_status_prv core__io_ptw_status_sum dcache__auto_out_a_bits_address
    //     dcache__auto_out_a_bits_data dcache__auto_out_a_bits_mask dcache__auto_out_a_bits_opcode
    //     dcache__auto_out_a_bits_param dcache__auto_out_a_bits_size dcache__auto_out_a_bits_source
    //     dcache__auto_out_a_valid dcache__auto_out_b_ready dcache__auto_out_c_bits_address
    //     dcache__auto_out_c_bits_data dcache__auto_out_c_bits_opcode dcache__auto_out_c_bits_param
    //     dcache__auto_out_c_bits_size dcache__auto_out_c_bits_source dcache__auto_out_c_valid
    //     dcache__auto_out_e_bits_sink dcache__auto_out_e_valid dcache__io_lsu_nack_0_bits_is_hella
    //     dcache__io_lsu_nack_0_bits_uop_ldq_idx dcache__io_lsu_nack_0_bits_uop_stq_idx
    //     dcache__io_lsu_nack_0_bits_uop_uses_ldq dcache__io_lsu_nack_0_bits_uop_uses_stq
    //     dcache__io_lsu_release_bits_address dcache__io_lsu_release_valid
    //     frontend__auto_icache_master_out_a_bits_address frontend__auto_icache_master_out_a_valid
    //     frontend__io_cpu_fetchpacket_bits_uops_0_bits_bp_debug_if
    //     frontend__io_cpu_fetchpacket_bits_uops_0_bits_bp_xcpt_if
    //     frontend__io_cpu_fetchpacket_bits_uops_0_bits_debug_fsrc
    //     frontend__io_cpu_fetchpacket_bits_uops_0_bits_debug_inst
    //     frontend__io_cpu_fetchpacket_bits_uops_0_bits_debug_pc
    //     frontend__io_cpu_fetchpacket_bits_uops_0_bits_edge_inst
    //     frontend__io_cpu_fetchpacket_bits_uops_0_bits_ftq_idx frontend__io_cpu_fetchpacket_bits_uops_0_bits_inst
    //     frontend__io_cpu_fetchpacket_bits_uops_0_bits_is_rvc frontend__io_cpu_fetchpacket_bits_uops_0_bits_is_sfb
    //     frontend__io_cpu_fetchpacket_bits_uops_0_bits_pc_lob frontend__io_cpu_fetchpacket_bits_uops_0_bits_taken
    //     frontend__io_cpu_fetchpacket_bits_uops_0_bits_xcpt_ae_if
    //     frontend__io_cpu_fetchpacket_bits_uops_0_bits_xcpt_pf_if
    //     frontend__io_cpu_fetchpacket_bits_uops_1_bits_bp_debug_if
    //     frontend__io_cpu_fetchpacket_bits_uops_1_bits_bp_xcpt_if
    //     frontend__io_cpu_fetchpacket_bits_uops_1_bits_debug_fsrc
    //     frontend__io_cpu_fetchpacket_bits_uops_1_bits_debug_inst
    //     frontend__io_cpu_fetchpacket_bits_uops_1_bits_debug_pc
    //     frontend__io_cpu_fetchpacket_bits_uops_1_bits_edge_inst
    //     frontend__io_cpu_fetchpacket_bits_uops_1_bits_ftq_idx frontend__io_cpu_fetchpacket_bits_uops_1_bits_inst
    //     frontend__io_cpu_fetchpacket_bits_uops_1_bits_is_rvc frontend__io_cpu_fetchpacket_bits_uops_1_bits_is_sfb
    //     frontend__io_cpu_fetchpacket_bits_uops_1_bits_pc_lob frontend__io_cpu_fetchpacket_bits_uops_1_bits_taken
    //     frontend__io_cpu_fetchpacket_bits_uops_1_bits_xcpt_ae_if
    //     frontend__io_cpu_fetchpacket_bits_uops_1_bits_xcpt_pf_if frontend__io_cpu_fetchpacket_valid
    //     frontend__io_cpu_get_pc_0_com_pc frontend__io_cpu_get_pc_0_entry_cfi_idx_bits
    //     frontend__io_cpu_get_pc_0_entry_cfi_idx_valid frontend__io_cpu_get_pc_0_entry_ras_idx
    //     frontend__io_cpu_get_pc_0_entry_start_bank frontend__io_cpu_get_pc_0_next_pc
    //     frontend__io_cpu_get_pc_0_next_val frontend__io_cpu_get_pc_0_pc frontend__io_cpu_get_pc_1_entry_br_mask
    //     frontend__io_cpu_get_pc_1_entry_cfi_idx_bits frontend__io_cpu_get_pc_1_entry_cfi_is_call
    //     frontend__io_cpu_get_pc_1_entry_cfi_is_ret frontend__io_cpu_get_pc_1_entry_start_bank
    //     frontend__io_cpu_get_pc_1_ghist_current_saw_branch_not_taken
    //     frontend__io_cpu_get_pc_1_ghist_new_saw_branch_not_taken
    //     frontend__io_cpu_get_pc_1_ghist_new_saw_branch_taken frontend__io_cpu_get_pc_1_ghist_old_history
    //     frontend__io_cpu_get_pc_1_ghist_ras_idx frontend__io_cpu_get_pc_1_pc frontend__io_ptw_req_bits_bits_addr
    //     frontend__io_ptw_req_bits_bits_need_gpa frontend__io_ptw_req_valid lsu__io_core_clr_bsy_0_bits
    //     lsu__io_core_clr_bsy_1_bits lsu__io_core_dis_ldq_idx_0 lsu__io_core_dis_stq_idx_0 lsu__io_core_ldq_full_0
    //     lsu__io_core_lxcpt_bits_badvaddr lsu__io_core_lxcpt_bits_cause lsu__io_core_lxcpt_bits_uop_br_mask
    //     lsu__io_core_lxcpt_bits_uop_rob_idx lsu__io_core_spec_ld_wakeup_0_bits lsu__io_core_spec_ld_wakeup_0_valid
    //     lsu__io_core_stq_full_0 lsu__io_dmem_brupdate_b1_mispredict_mask lsu__io_dmem_brupdate_b1_resolve_mask
    //     lsu__io_dmem_exception lsu__io_hellacache_req_ready lsu__io_hellacache_s2_nack
    //     lsu__io_hellacache_s2_xcpt_ae_ld lsu__io_ptw_req_bits_bits_addr lsu__io_ptw_req_valid
    //     ptw__io_dpath_perf_l2miss ptw__io_mem_req_bits_addr ptw__io_mem_req_valid ptw__io_mem_s1_kill
    //     ptw__io_requestor_0_pmp_0_addr ptw__io_requestor_0_pmp_0_cfg_a ptw__io_requestor_0_pmp_0_cfg_l
    //     ptw__io_requestor_0_pmp_0_cfg_r ptw__io_requestor_0_pmp_0_cfg_w ptw__io_requestor_0_pmp_0_cfg_x
    //     ptw__io_requestor_0_pmp_0_mask ptw__io_requestor_0_pmp_1_addr ptw__io_requestor_0_pmp_1_cfg_a
    //     ptw__io_requestor_0_pmp_1_cfg_l ptw__io_requestor_0_pmp_1_cfg_r ptw__io_requestor_0_pmp_1_cfg_w
    //     ptw__io_requestor_0_pmp_1_cfg_x ptw__io_requestor_0_pmp_1_mask ptw__io_requestor_0_pmp_2_addr
    //     ptw__io_requestor_0_pmp_2_cfg_a ptw__io_requestor_0_pmp_2_cfg_l ptw__io_requestor_0_pmp_2_cfg_r
    //     ptw__io_requestor_0_pmp_2_cfg_w ptw__io_requestor_0_pmp_2_cfg_x ptw__io_requestor_0_pmp_2_mask
    //     ptw__io_requestor_0_pmp_3_addr ptw__io_requestor_0_pmp_3_cfg_a ptw__io_requestor_0_pmp_3_cfg_l
    //     ptw__io_requestor_0_pmp_3_cfg_r ptw__io_requestor_0_pmp_3_cfg_w ptw__io_requestor_0_pmp_3_cfg_x
    //     ptw__io_requestor_0_pmp_3_mask ptw__io_requestor_0_pmp_4_addr ptw__io_requestor_0_pmp_4_cfg_a
    //     ptw__io_requestor_0_pmp_4_cfg_l ptw__io_requestor_0_pmp_4_cfg_r ptw__io_requestor_0_pmp_4_cfg_w
    //     ptw__io_requestor_0_pmp_4_cfg_x ptw__io_requestor_0_pmp_4_mask ptw__io_requestor_0_pmp_5_addr
    //     ptw__io_requestor_0_pmp_5_cfg_a ptw__io_requestor_0_pmp_5_cfg_l ptw__io_requestor_0_pmp_5_cfg_r
    //     ptw__io_requestor_0_pmp_5_cfg_w ptw__io_requestor_0_pmp_5_cfg_x ptw__io_requestor_0_pmp_5_mask
    //     ptw__io_requestor_0_pmp_6_addr ptw__io_requestor_0_pmp_6_cfg_a ptw__io_requestor_0_pmp_6_cfg_l
    //     ptw__io_requestor_0_pmp_6_cfg_r ptw__io_requestor_0_pmp_6_cfg_w ptw__io_requestor_0_pmp_6_cfg_x
    //     ptw__io_requestor_0_pmp_6_mask ptw__io_requestor_0_pmp_7_addr ptw__io_requestor_0_pmp_7_cfg_a
    //     ptw__io_requestor_0_pmp_7_cfg_l ptw__io_requestor_0_pmp_7_cfg_r ptw__io_requestor_0_pmp_7_cfg_w
    //     ptw__io_requestor_0_pmp_7_cfg_x ptw__io_requestor_0_pmp_7_mask ptw__io_requestor_0_ptbr_mode
    //     ptw__io_requestor_0_req_ready ptw__io_requestor_0_resp_bits_ae_final ptw__io_requestor_0_resp_bits_level
    //     ptw__io_requestor_0_resp_bits_pte_a ptw__io_requestor_0_resp_bits_pte_d
    //     ptw__io_requestor_0_resp_bits_pte_g ptw__io_requestor_0_resp_bits_pte_ppn
    //     ptw__io_requestor_0_resp_bits_pte_r ptw__io_requestor_0_resp_bits_pte_u
    //     ptw__io_requestor_0_resp_bits_pte_v ptw__io_requestor_0_resp_bits_pte_w
    //     ptw__io_requestor_0_resp_bits_pte_x ptw__io_requestor_0_resp_valid ptw__io_requestor_0_status_debug
    //     ptw__io_requestor_0_status_dprv ptw__io_requestor_0_status_mxr ptw__io_requestor_0_status_sum
    //     ptw__io_requestor_1_pmp_0_addr ptw__io_requestor_1_pmp_0_cfg_a ptw__io_requestor_1_pmp_0_cfg_l
    //     ptw__io_requestor_1_pmp_0_cfg_r ptw__io_requestor_1_pmp_0_cfg_w ptw__io_requestor_1_pmp_0_cfg_x
    //     ptw__io_requestor_1_pmp_0_mask ptw__io_requestor_1_pmp_1_addr ptw__io_requestor_1_pmp_1_cfg_a
    //     ptw__io_requestor_1_pmp_1_cfg_l ptw__io_requestor_1_pmp_1_cfg_r ptw__io_requestor_1_pmp_1_cfg_w
    //     ptw__io_requestor_1_pmp_1_cfg_x ptw__io_requestor_1_pmp_1_mask ptw__io_requestor_1_pmp_2_addr
    //     ptw__io_requestor_1_pmp_2_cfg_a ptw__io_requestor_1_pmp_2_cfg_l ptw__io_requestor_1_pmp_2_cfg_r
    //     ptw__io_requestor_1_pmp_2_cfg_w ptw__io_requestor_1_pmp_2_cfg_x ptw__io_requestor_1_pmp_2_mask
    //     ptw__io_requestor_1_pmp_3_addr ptw__io_requestor_1_pmp_3_cfg_a ptw__io_requestor_1_pmp_3_cfg_l
    //     ptw__io_requestor_1_pmp_3_cfg_r ptw__io_requestor_1_pmp_3_cfg_w ptw__io_requestor_1_pmp_3_cfg_x
    //     ptw__io_requestor_1_pmp_3_mask ptw__io_requestor_1_pmp_4_addr ptw__io_requestor_1_pmp_4_cfg_a
    //     ptw__io_requestor_1_pmp_4_cfg_l ptw__io_requestor_1_pmp_4_cfg_r ptw__io_requestor_1_pmp_4_cfg_w
    //     ptw__io_requestor_1_pmp_4_cfg_x ptw__io_requestor_1_pmp_4_mask ptw__io_requestor_1_pmp_5_addr
    //     ptw__io_requestor_1_pmp_5_cfg_a ptw__io_requestor_1_pmp_5_cfg_l ptw__io_requestor_1_pmp_5_cfg_r
    //     ptw__io_requestor_1_pmp_5_cfg_w ptw__io_requestor_1_pmp_5_cfg_x ptw__io_requestor_1_pmp_5_mask
    //     ptw__io_requestor_1_pmp_6_addr ptw__io_requestor_1_pmp_6_cfg_a ptw__io_requestor_1_pmp_6_cfg_l
    //     ptw__io_requestor_1_pmp_6_cfg_r ptw__io_requestor_1_pmp_6_cfg_w ptw__io_requestor_1_pmp_6_cfg_x
    //     ptw__io_requestor_1_pmp_6_mask ptw__io_requestor_1_pmp_7_addr ptw__io_requestor_1_pmp_7_cfg_a
    //     ptw__io_requestor_1_pmp_7_cfg_l ptw__io_requestor_1_pmp_7_cfg_r ptw__io_requestor_1_pmp_7_cfg_w
    //     ptw__io_requestor_1_pmp_7_cfg_x ptw__io_requestor_1_pmp_7_mask ptw__io_requestor_1_ptbr_mode
    //     ptw__io_requestor_1_resp_bits_ae_final ptw__io_requestor_1_resp_bits_ae_ptw
    //     ptw__io_requestor_1_resp_bits_gf ptw__io_requestor_1_resp_bits_hr ptw__io_requestor_1_resp_bits_hw
    //     ptw__io_requestor_1_resp_bits_hx ptw__io_requestor_1_resp_bits_level ptw__io_requestor_1_resp_bits_pf
    //     ptw__io_requestor_1_resp_bits_pte_a ptw__io_requestor_1_resp_bits_pte_d
    //     ptw__io_requestor_1_resp_bits_pte_g ptw__io_requestor_1_resp_bits_pte_ppn
    //     ptw__io_requestor_1_resp_bits_pte_r ptw__io_requestor_1_resp_bits_pte_u
    //     ptw__io_requestor_1_resp_bits_pte_v ptw__io_requestor_1_resp_bits_pte_w
    //     ptw__io_requestor_1_resp_bits_pte_x ptw__io_requestor_1_resp_valid ptw__io_requestor_1_status_debug
    //     ptw__io_requestor_1_status_prv reset tlMasterXbar__auto_anon_in_0_b_bits_address
    //     tlMasterXbar__auto_anon_in_0_b_bits_param tlMasterXbar__auto_anon_in_0_b_bits_size
    //     tlMasterXbar__auto_anon_in_0_c_ready tlMasterXbar__auto_anon_in_0_d_bits_data
    //     tlMasterXbar__auto_anon_in_0_d_bits_opcode tlMasterXbar__auto_anon_in_0_d_bits_param
    //     tlMasterXbar__auto_anon_in_0_d_bits_sink tlMasterXbar__auto_anon_in_0_d_bits_size
    //     tlMasterXbar__auto_anon_in_0_e_ready tlMasterXbar__auto_anon_in_1_d_bits_data
    //     tlMasterXbar__auto_anon_in_1_d_bits_opcode tlMasterXbar__auto_anon_in_1_d_bits_size
    //     tlMasterXbar__auto_anon_out_c_bits_address tlMasterXbar__auto_anon_out_c_bits_data
    //     tlMasterXbar__auto_anon_out_c_bits_opcode tlMasterXbar__auto_anon_out_c_bits_param
    //     tlMasterXbar__auto_anon_out_c_bits_size tlMasterXbar__auto_anon_out_c_valid
    //     tlMasterXbar__auto_anon_out_e_bits_sink tlMasterXbar__auto_anon_out_e_valid
    // tile.scala:186 decodeCoreInterrupts via IntXbar_i4_o1 (Xbar.scala:22)
    out.core__io_interrupts_debug = in.auto_int_local_in_0_0;
    out.core__io_interrupts_msip  = in.auto_int_local_in_1_0;
    out.core__io_interrupts_mtip  = in.auto_int_local_in_1_1;
    out.core__io_interrupts_meip  = in.auto_int_local_in_2_0;
    out.core__io_interrupts_seip  = in.auto_int_local_in_3_0;
    // tile.scala:255-257 hellaCacheArb (HellaCacheArbiter.scala:18, n=1 passthrough)
    out.lsu__io_hellacache_req_valid     = in.ptw__io_mem_req_valid;
    out.lsu__io_hellacache_req_bits_addr = in.ptw__io_mem_req_bits_addr;
    out.lsu__io_hellacache_s1_kill       = in.ptw__io_mem_s1_kill;
    out.ptw__io_mem_req_ready            = in.lsu__io_hellacache_req_ready;
    out.ptw__io_mem_s2_nack              = in.lsu__io_hellacache_s2_nack;
    out.ptw__io_mem_s2_xcpt_ae_ld        = in.lsu__io_hellacache_s2_xcpt_ae_ld;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 2 outputs:
    //   ptw__io_mem_resp_bits_data ptw__io_mem_resp_valid
    //   inputs that become readable at this phase (196):
    //     core__io_ifu_commit_bits core__io_ifu_commit_valid core__io_ifu_flush_icache core__io_ifu_get_pc_0_ftq_idx
    //     core__io_ifu_get_pc_1_ftq_idx core__io_ifu_redirect_flush
    //     core__io_ifu_redirect_ghist_current_saw_branch_not_taken
    //     core__io_ifu_redirect_ghist_new_saw_branch_not_taken core__io_ifu_redirect_ghist_new_saw_branch_taken
    //     core__io_ifu_redirect_ghist_old_history core__io_ifu_redirect_ghist_ras_idx core__io_ifu_redirect_pc
    //     core__io_lsu_commit_valids_0 core__io_lsu_commit_valids_1 core__io_lsu_dis_uops_0_bits_br_mask
    //     core__io_lsu_dis_uops_0_bits_pdst core__io_lsu_dis_uops_0_bits_prs1 core__io_lsu_dis_uops_0_bits_prs1_busy
    //     core__io_lsu_dis_uops_0_bits_prs2 core__io_lsu_dis_uops_0_bits_prs2_busy
    //     core__io_lsu_dis_uops_0_bits_prs3_busy core__io_lsu_dis_uops_0_bits_rob_idx
    //     core__io_lsu_dis_uops_0_bits_stale_pdst core__io_lsu_dis_uops_0_valid core__io_lsu_dis_uops_1_bits_br_mask
    //     core__io_lsu_dis_uops_1_bits_ldq_idx core__io_lsu_dis_uops_1_bits_pdst core__io_lsu_dis_uops_1_bits_prs3
    //     core__io_lsu_dis_uops_1_bits_rob_idx core__io_lsu_dis_uops_1_bits_stq_idx core__io_lsu_fence_dmem
    //     core__io_lsu_fp_stdata_bits_data core__io_lsu_fp_stdata_bits_uop_br_mask
    //     core__io_lsu_fp_stdata_bits_uop_rob_idx core__io_lsu_fp_stdata_bits_uop_stq_idx dcache__auto_out_d_ready
    //     dcache__io_lsu_nack_0_valid dcache__io_lsu_ordered dcache__io_lsu_perf_acquire dcache__io_lsu_perf_release
    //     dcache__io_lsu_req_ready dcache__io_lsu_resp_0_bits_data dcache__io_lsu_resp_0_bits_is_hella
    //     dcache__io_lsu_resp_0_bits_uop_is_amo dcache__io_lsu_resp_0_bits_uop_ldq_idx
    //     dcache__io_lsu_resp_0_bits_uop_stq_idx dcache__io_lsu_resp_0_bits_uop_uses_ldq
    //     dcache__io_lsu_resp_0_bits_uop_uses_stq dcache__io_lsu_resp_0_valid
    //     frontend__io_cpu_fetchpacket_bits_uops_0_valid frontend__io_cpu_fetchpacket_bits_uops_1_valid
    //     frontend__io_cpu_perf_acquire frontend__io_cpu_perf_tlbMiss lsu__io_core_clr_bsy_0_valid
    //     lsu__io_core_clr_bsy_1_valid lsu__io_core_dis_ldq_idx_1 lsu__io_core_dis_stq_idx_1
    //     lsu__io_core_exe_0_fresp_bits_data lsu__io_core_exe_0_fresp_bits_uop_br_mask
    //     lsu__io_core_exe_0_fresp_bits_uop_dst_rtype lsu__io_core_exe_0_fresp_bits_uop_fp_val
    //     lsu__io_core_exe_0_fresp_bits_uop_is_amo lsu__io_core_exe_0_fresp_bits_uop_mem_size
    //     lsu__io_core_exe_0_fresp_bits_uop_pdst lsu__io_core_exe_0_fresp_bits_uop_rob_idx
    //     lsu__io_core_exe_0_fresp_bits_uop_stq_idx lsu__io_core_exe_0_fresp_bits_uop_uopc
    //     lsu__io_core_exe_0_fresp_bits_uop_uses_stq lsu__io_core_exe_0_fresp_valid
    //     lsu__io_core_exe_0_iresp_bits_data lsu__io_core_exe_0_iresp_bits_uop_dst_rtype
    //     lsu__io_core_exe_0_iresp_bits_uop_is_amo lsu__io_core_exe_0_iresp_bits_uop_pdst
    //     lsu__io_core_exe_0_iresp_bits_uop_rob_idx lsu__io_core_exe_0_iresp_bits_uop_uses_stq
    //     lsu__io_core_exe_0_iresp_valid lsu__io_core_fencei_rdy lsu__io_core_fp_stdata_ready lsu__io_core_ld_miss
    //     lsu__io_core_ldq_full_1 lsu__io_core_lxcpt_valid lsu__io_core_perf_acquire lsu__io_core_perf_release
    //     lsu__io_core_perf_tlbMiss lsu__io_core_stq_full_1 lsu__io_dmem_force_order lsu__io_dmem_release_ready
    //     lsu__io_dmem_req_bits_0_bits_addr lsu__io_dmem_req_bits_0_bits_data lsu__io_dmem_req_bits_0_bits_is_hella
    //     lsu__io_dmem_req_bits_0_bits_uop_bp_debug_if lsu__io_dmem_req_bits_0_bits_uop_bp_xcpt_if
    //     lsu__io_dmem_req_bits_0_bits_uop_br_mask lsu__io_dmem_req_bits_0_bits_uop_br_tag
    //     lsu__io_dmem_req_bits_0_bits_uop_bypassable lsu__io_dmem_req_bits_0_bits_uop_csr_addr
    //     lsu__io_dmem_req_bits_0_bits_uop_ctrl_br_type lsu__io_dmem_req_bits_0_bits_uop_ctrl_csr_cmd
    //     lsu__io_dmem_req_bits_0_bits_uop_ctrl_fcn_dw lsu__io_dmem_req_bits_0_bits_uop_ctrl_imm_sel
    //     lsu__io_dmem_req_bits_0_bits_uop_ctrl_is_load lsu__io_dmem_req_bits_0_bits_uop_ctrl_is_sta
    //     lsu__io_dmem_req_bits_0_bits_uop_ctrl_is_std lsu__io_dmem_req_bits_0_bits_uop_ctrl_op1_sel
    //     lsu__io_dmem_req_bits_0_bits_uop_ctrl_op2_sel lsu__io_dmem_req_bits_0_bits_uop_ctrl_op_fcn
    //     lsu__io_dmem_req_bits_0_bits_uop_debug_fsrc lsu__io_dmem_req_bits_0_bits_uop_debug_inst
    //     lsu__io_dmem_req_bits_0_bits_uop_debug_pc lsu__io_dmem_req_bits_0_bits_uop_debug_tsrc
    //     lsu__io_dmem_req_bits_0_bits_uop_dst_rtype lsu__io_dmem_req_bits_0_bits_uop_edge_inst
    //     lsu__io_dmem_req_bits_0_bits_uop_exc_cause lsu__io_dmem_req_bits_0_bits_uop_exception
    //     lsu__io_dmem_req_bits_0_bits_uop_flush_on_commit lsu__io_dmem_req_bits_0_bits_uop_fp_single
    //     lsu__io_dmem_req_bits_0_bits_uop_fp_val lsu__io_dmem_req_bits_0_bits_uop_frs3_en
    //     lsu__io_dmem_req_bits_0_bits_uop_ftq_idx lsu__io_dmem_req_bits_0_bits_uop_fu_code
    //     lsu__io_dmem_req_bits_0_bits_uop_imm_packed lsu__io_dmem_req_bits_0_bits_uop_inst
    //     lsu__io_dmem_req_bits_0_bits_uop_iq_type lsu__io_dmem_req_bits_0_bits_uop_is_amo
    //     lsu__io_dmem_req_bits_0_bits_uop_is_br lsu__io_dmem_req_bits_0_bits_uop_is_fence
    //     lsu__io_dmem_req_bits_0_bits_uop_is_fencei lsu__io_dmem_req_bits_0_bits_uop_is_jal
    //     lsu__io_dmem_req_bits_0_bits_uop_is_jalr lsu__io_dmem_req_bits_0_bits_uop_is_rvc
    //     lsu__io_dmem_req_bits_0_bits_uop_is_sfb lsu__io_dmem_req_bits_0_bits_uop_is_sys_pc2epc
    //     lsu__io_dmem_req_bits_0_bits_uop_is_unique lsu__io_dmem_req_bits_0_bits_uop_iw_p1_poisoned
    //     lsu__io_dmem_req_bits_0_bits_uop_iw_p2_poisoned lsu__io_dmem_req_bits_0_bits_uop_iw_state
    //     lsu__io_dmem_req_bits_0_bits_uop_ldq_idx lsu__io_dmem_req_bits_0_bits_uop_ldst
    //     lsu__io_dmem_req_bits_0_bits_uop_ldst_is_rs1 lsu__io_dmem_req_bits_0_bits_uop_ldst_val
    //     lsu__io_dmem_req_bits_0_bits_uop_lrs1 lsu__io_dmem_req_bits_0_bits_uop_lrs1_rtype
    //     lsu__io_dmem_req_bits_0_bits_uop_lrs2 lsu__io_dmem_req_bits_0_bits_uop_lrs2_rtype
    //     lsu__io_dmem_req_bits_0_bits_uop_lrs3 lsu__io_dmem_req_bits_0_bits_uop_mem_cmd
    //     lsu__io_dmem_req_bits_0_bits_uop_mem_signed lsu__io_dmem_req_bits_0_bits_uop_mem_size
    //     lsu__io_dmem_req_bits_0_bits_uop_pc_lob lsu__io_dmem_req_bits_0_bits_uop_pdst
    //     lsu__io_dmem_req_bits_0_bits_uop_ppred lsu__io_dmem_req_bits_0_bits_uop_ppred_busy
    //     lsu__io_dmem_req_bits_0_bits_uop_prs1 lsu__io_dmem_req_bits_0_bits_uop_prs1_busy
    //     lsu__io_dmem_req_bits_0_bits_uop_prs2 lsu__io_dmem_req_bits_0_bits_uop_prs2_busy
    //     lsu__io_dmem_req_bits_0_bits_uop_prs3 lsu__io_dmem_req_bits_0_bits_uop_prs3_busy
    //     lsu__io_dmem_req_bits_0_bits_uop_rob_idx lsu__io_dmem_req_bits_0_bits_uop_rxq_idx
    //     lsu__io_dmem_req_bits_0_bits_uop_stale_pdst lsu__io_dmem_req_bits_0_bits_uop_stq_idx
    //     lsu__io_dmem_req_bits_0_bits_uop_taken lsu__io_dmem_req_bits_0_bits_uop_uopc
    //     lsu__io_dmem_req_bits_0_bits_uop_uses_ldq lsu__io_dmem_req_bits_0_bits_uop_uses_stq
    //     lsu__io_dmem_req_bits_0_bits_uop_xcpt_ae_if lsu__io_dmem_req_bits_0_bits_uop_xcpt_ma_if
    //     lsu__io_dmem_req_bits_0_bits_uop_xcpt_pf_if lsu__io_dmem_req_bits_0_valid lsu__io_dmem_req_valid
    //     lsu__io_dmem_s1_kill_0 lsu__io_hellacache_resp_bits_data lsu__io_hellacache_resp_valid
    //     lsu__io_ptw_req_bits_valid ptw__io_requestor_0_resp_bits_homogeneous ptw__io_requestor_1_req_ready
    //     ptw__io_requestor_1_resp_bits_homogeneous tlMasterXbar__auto_anon_in_0_a_ready
    //     tlMasterXbar__auto_anon_in_0_b_bits_source tlMasterXbar__auto_anon_in_0_b_valid
    //     tlMasterXbar__auto_anon_in_0_d_bits_source tlMasterXbar__auto_anon_in_0_d_valid
    //     tlMasterXbar__auto_anon_in_1_a_ready tlMasterXbar__auto_anon_in_1_d_valid
    //     tlMasterXbar__auto_anon_out_a_bits_address tlMasterXbar__auto_anon_out_a_bits_data
    //     tlMasterXbar__auto_anon_out_a_bits_mask tlMasterXbar__auto_anon_out_a_bits_opcode
    //     tlMasterXbar__auto_anon_out_a_bits_param tlMasterXbar__auto_anon_out_a_bits_size
    //     tlMasterXbar__auto_anon_out_a_bits_source tlMasterXbar__auto_anon_out_a_valid
    //     tlMasterXbar__auto_anon_out_b_ready tlMasterXbar__auto_anon_out_c_bits_source
    //     tlMasterXbar__auto_anon_out_d_ready
    // tile.scala:255-257 hellaCacheArb (HellaCacheArbiter.scala:18, n=1 passthrough)
    out.ptw__io_mem_resp_valid     = in.lsu__io_hellacache_resp_valid;
    out.ptw__io_mem_resp_bits_data = in.lsu__io_hellacache_resp_bits_data;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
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
static_assert(std::is_same_v<BoomTile_glue::In, BoomTile_glue_In> && std::is_same_v<BoomTile_glue::Out, BoomTile_glue_Out> && BoomTile_glue::kFrameV3, "BoomTile_glue: the generated frame was changed");
