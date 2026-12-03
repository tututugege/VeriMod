// RenameStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module RenameStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/RenameStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/RenameStage_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/RenameStage_io.h"
struct RenameStage {
  using In = RenameStage_In; using Out = RenameStage_Out; using Care = RenameStage_Care; using Out_S = RenameStage_Out_S;
  using In_0 = RenameStage_In_0; using Out_0 = RenameStage_Out_0;
  using In_1 = RenameStage_In_1; using Out_1 = RenameStage_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      // rename-maptable.scala:63 -- 32-entry arch->phys map snapshot per branch tag
      struct MapSnapshot { uint8_t map[32]{}; };
      // rename-stage.scala:103-105 -- stage 1->2 pipeline registers (r_valid reset to 0; r_uop unreset)
      boom_cfg::uint_for_t<boom_cfg::kDecodeWidth> r_valid{};
      llmcpp::DArr<boom::MicroOp, boom_cfg::kDecodeWidth> r_uop{};
      // rename-maptable.scala:62-63 -- integer map table (reset to 0) and branch snapshots (unreset)
      llmcpp::DArr<uint8_t, 32> map_table{};
      llmcpp::DArr<MapSnapshot, boom_cfg::kMaxBrCount> mt_br_snapshots{};
      // rename-freelist.scala:47-48,80-81 -- free list (reset to ~1), branch alloc lists, pre-selected preg regs
      llmcpp::u128 fl_free_list{};
      llmcpp::DArr<llmcpp::u128, boom_cfg::kMaxBrCount> fl_br_alloc_lists{};
      boom_cfg::uint_for_t<boom_cfg::kDecodeWidth> fl_r_valid{};
      llmcpp::DArr<uint8_t, boom_cfg::kDecodeWidth> fl_r_sel{};
      // rename-busytable.scala:46 -- physical register busy bitvector (reset to 0)
      llmcpp::u128 bt_busy_table{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint8_t pdst[boom_cfg::kDecodeWidth]{};
      uint8_t prs1_busy[boom_cfg::kDecodeWidth]{};
      uint8_t prs2_busy[boom_cfg::kDecodeWidth]{};
      uint8_t alloc_req_0{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models BOOM v3 integer RenameStage (AbstractRenameStage + RenameStage with float=false,
    // plWidth=kDecodeWidth, numPhysRegs=kNumIntPhysRegisters, numWbPorts=5) including its child
    // modules RenameMapTable, RenameFreeList, and RenameBusyTable.
    //   ph_state: ren2_mask, ren_stalls, and all state-only fields of ren2_uops (pdst from freelist,
    //             prs1/2_busy from busytable, constant-0 fields eliminated in decode).
    //   ph_0:     ren2_uops[0..1].br_mask cleared by brupdate.b1.resolve_mask.
    //   ph_1:     intra-cycle BypassAllocations from slot 0 into slot 1 (prs1/2, busy, stale_pdst).
    //   ph_next:  update pipeline regs (r_valid, r_uop), map table + snapshots, free list + branch
    //             alloc lists + pre-select pipeline, and busy table.
    static constexpr int kPlWidth = boom_cfg::kDecodeWidth;
    static constexpr int kNumPregs = boom_cfg::kNumIntPhysRegisters;
    static constexpr int kNumLregs = 32;
    static constexpr int kMaxBrCount = boom_cfg::kMaxBrCount;
    static constexpr llmcpp::u128 kPregMask = (llmcpp::u128(1) << kNumPregs) - 1;
    static constexpr llmcpp::u128 kFreeListInit = kPregMask & ~llmcpp::u128(1);
    static constexpr uint16_t kBrMaskMask = chisel::low_mask(kMaxBrCount);

    LLMCPP_HELPER bool preg_bit(llmcpp::u128 mask, uint8_t idx) {
      return ((mask >> idx) & llmcpp::u128(1)) != 0;
    }

    LLMCPP_HELPER llmcpp::u128 preg_oh(uint8_t idx) {
      return (idx < kNumPregs) ? (llmcpp::u128(1) << idx) : llmcpp::u128(0);
    }

    LLMCPP_HELPER uint8_t ctz128(llmcpp::u128 v) {
      const uint64_t lo = v;
      if (lo != 0) return __builtin_ctzll(lo);
      const uint64_t hi = v >> 64;
      return 64 + __builtin_ctzll(hi);
    }

    // rename-stage.scala:176-206 -- BypassAllocations for prs1/prs2/stale_pdst (youngest matching slot wins)
    LLMCPP_HELPER void bypass_uop_fields(
        uint8_t lrs1, uint8_t lrs2, uint8_t ldst,
        const Q& q, const Tmp& t, const bool alloc_reqs[kPlWidth],
        uint8_t& prs1, uint8_t& prs2, uint8_t& stale_pdst) {
      for (int j = kPlWidth - 1; j >= 0; --j) {
        if (alloc_reqs[j] && q.r_uop[j].ldst == lrs1) { prs1 = t.pdst[j]; break; }
      }
      for (int j = kPlWidth - 1; j >= 0; --j) {
        if (alloc_reqs[j] && q.r_uop[j].ldst == lrs2) { prs2 = t.pdst[j]; break; }
      }
      for (int j = kPlWidth - 1; j >= 0; --j) {
        if (alloc_reqs[j] && q.r_uop[j].ldst == ldst) { stale_pdst = t.pdst[j]; break; }
      }
    }

    // rename-stage.scala:330-338 -- state-only fields of io.ren2_uops(0) (br_mask written in ph_0)
    LLMCPP_HELPER void store_ren2_uop_0_state(
        Out_S& out, const boom::MicroOp& u, uint8_t pdst, uint8_t prs1_busy, uint8_t prs2_busy) {
      out.io_ren2_uops_0_uopc = u.uopc;
      out.io_ren2_uops_0_inst = u.inst;
      out.io_ren2_uops_0_debug_inst = u.debug_inst;
      out.io_ren2_uops_0_is_rvc = u.is_rvc;
      out.io_ren2_uops_0_debug_pc = u.debug_pc;
      out.io_ren2_uops_0_iq_type = u.iq_type;
      out.io_ren2_uops_0_fu_code = u.fu_code;
      out.io_ren2_uops_0_ctrl_br_type = 0;
      out.io_ren2_uops_0_ctrl_op1_sel = 0;
      out.io_ren2_uops_0_ctrl_op2_sel = 0;
      out.io_ren2_uops_0_ctrl_imm_sel = 0;
      out.io_ren2_uops_0_ctrl_op_fcn = 0;
      out.io_ren2_uops_0_ctrl_fcn_dw = 0;
      out.io_ren2_uops_0_ctrl_csr_cmd = 0;
      out.io_ren2_uops_0_ctrl_is_load = 0;
      out.io_ren2_uops_0_ctrl_is_sta = 0;
      out.io_ren2_uops_0_ctrl_is_std = 0;
      out.io_ren2_uops_0_iw_state = 0;
      out.io_ren2_uops_0_iw_p1_poisoned = 0;
      out.io_ren2_uops_0_iw_p2_poisoned = 0;
      out.io_ren2_uops_0_is_br = u.is_br;
      out.io_ren2_uops_0_is_jalr = u.is_jalr;
      out.io_ren2_uops_0_is_jal = u.is_jal;
      out.io_ren2_uops_0_is_sfb = u.is_sfb;
      out.io_ren2_uops_0_br_tag = u.br_tag;
      out.io_ren2_uops_0_ftq_idx = u.ftq_idx;
      out.io_ren2_uops_0_edge_inst = u.edge_inst;
      out.io_ren2_uops_0_pc_lob = u.pc_lob;
      out.io_ren2_uops_0_taken = u.taken;
      out.io_ren2_uops_0_imm_packed = u.imm_packed;
      out.io_ren2_uops_0_csr_addr = 0;
      out.io_ren2_uops_0_rxq_idx = 0;
      out.io_ren2_uops_0_pdst = pdst;
      out.io_ren2_uops_0_prs1 = u.prs1;
      out.io_ren2_uops_0_prs2 = u.prs2;
      out.io_ren2_uops_0_prs1_busy = prs1_busy;
      out.io_ren2_uops_0_prs2_busy = prs2_busy;
      out.io_ren2_uops_0_stale_pdst = u.stale_pdst;
      out.io_ren2_uops_0_exception = u.exception;
      out.io_ren2_uops_0_exc_cause = u.exc_cause;
      out.io_ren2_uops_0_bypassable = u.bypassable;
      out.io_ren2_uops_0_mem_cmd = u.mem_cmd;
      out.io_ren2_uops_0_mem_size = u.mem_size;
      out.io_ren2_uops_0_mem_signed = u.mem_signed;
      out.io_ren2_uops_0_is_fence = u.is_fence;
      out.io_ren2_uops_0_is_fencei = u.is_fencei;
      out.io_ren2_uops_0_is_amo = u.is_amo;
      out.io_ren2_uops_0_uses_ldq = u.uses_ldq;
      out.io_ren2_uops_0_uses_stq = u.uses_stq;
      out.io_ren2_uops_0_is_sys_pc2epc = u.is_sys_pc2epc;
      out.io_ren2_uops_0_is_unique = u.is_unique;
      out.io_ren2_uops_0_flush_on_commit = u.flush_on_commit;
      out.io_ren2_uops_0_ldst_is_rs1 = 0;
      out.io_ren2_uops_0_ldst = u.ldst;
      out.io_ren2_uops_0_lrs1 = u.lrs1;
      out.io_ren2_uops_0_lrs2 = u.lrs2;
      out.io_ren2_uops_0_lrs3 = u.lrs3;
      out.io_ren2_uops_0_ldst_val = u.ldst_val;
      out.io_ren2_uops_0_dst_rtype = u.dst_rtype;
      out.io_ren2_uops_0_lrs1_rtype = u.lrs1_rtype;
      out.io_ren2_uops_0_lrs2_rtype = u.lrs2_rtype;
      out.io_ren2_uops_0_frs3_en = u.frs3_en;
      out.io_ren2_uops_0_fp_val = u.fp_val;
      out.io_ren2_uops_0_fp_single = u.fp_single;
      out.io_ren2_uops_0_xcpt_pf_if = u.xcpt_pf_if;
      out.io_ren2_uops_0_xcpt_ae_if = u.xcpt_ae_if;
      out.io_ren2_uops_0_xcpt_ma_if = 0;
      out.io_ren2_uops_0_bp_debug_if = u.bp_debug_if;
      out.io_ren2_uops_0_bp_xcpt_if = u.bp_xcpt_if;
      out.io_ren2_uops_0_debug_fsrc = u.debug_fsrc;
      out.io_ren2_uops_0_debug_tsrc = 0;
    }

    // rename-stage.scala:330-338 -- state-only fields of io.ren2_uops(1) (br_mask in ph_0; bypassed fields in ph_1)
    LLMCPP_HELPER void store_ren2_uop_1_state(
        Out_S& out, const boom::MicroOp& u, uint8_t pdst) {
      out.io_ren2_uops_1_uopc = u.uopc;
      out.io_ren2_uops_1_inst = u.inst;
      out.io_ren2_uops_1_debug_inst = u.debug_inst;
      out.io_ren2_uops_1_is_rvc = u.is_rvc;
      out.io_ren2_uops_1_debug_pc = u.debug_pc;
      out.io_ren2_uops_1_iq_type = u.iq_type;
      out.io_ren2_uops_1_fu_code = u.fu_code;
      out.io_ren2_uops_1_ctrl_br_type = 0;
      out.io_ren2_uops_1_ctrl_op1_sel = 0;
      out.io_ren2_uops_1_ctrl_op2_sel = 0;
      out.io_ren2_uops_1_ctrl_imm_sel = 0;
      out.io_ren2_uops_1_ctrl_op_fcn = 0;
      out.io_ren2_uops_1_ctrl_fcn_dw = 0;
      out.io_ren2_uops_1_ctrl_csr_cmd = 0;
      out.io_ren2_uops_1_ctrl_is_load = 0;
      out.io_ren2_uops_1_ctrl_is_sta = 0;
      out.io_ren2_uops_1_ctrl_is_std = 0;
      out.io_ren2_uops_1_iw_state = 0;
      out.io_ren2_uops_1_iw_p1_poisoned = 0;
      out.io_ren2_uops_1_iw_p2_poisoned = 0;
      out.io_ren2_uops_1_is_br = u.is_br;
      out.io_ren2_uops_1_is_jalr = u.is_jalr;
      out.io_ren2_uops_1_is_jal = u.is_jal;
      out.io_ren2_uops_1_is_sfb = u.is_sfb;
      out.io_ren2_uops_1_br_tag = u.br_tag;
      out.io_ren2_uops_1_ftq_idx = u.ftq_idx;
      out.io_ren2_uops_1_edge_inst = u.edge_inst;
      out.io_ren2_uops_1_pc_lob = u.pc_lob;
      out.io_ren2_uops_1_taken = u.taken;
      out.io_ren2_uops_1_imm_packed = u.imm_packed;
      out.io_ren2_uops_1_csr_addr = 0;
      out.io_ren2_uops_1_rxq_idx = 0;
      out.io_ren2_uops_1_pdst = pdst;
      out.io_ren2_uops_1_exception = u.exception;
      out.io_ren2_uops_1_exc_cause = u.exc_cause;
      out.io_ren2_uops_1_bypassable = u.bypassable;
      out.io_ren2_uops_1_mem_cmd = u.mem_cmd;
      out.io_ren2_uops_1_mem_size = u.mem_size;
      out.io_ren2_uops_1_mem_signed = u.mem_signed;
      out.io_ren2_uops_1_is_fence = u.is_fence;
      out.io_ren2_uops_1_is_fencei = u.is_fencei;
      out.io_ren2_uops_1_is_amo = u.is_amo;
      out.io_ren2_uops_1_uses_ldq = u.uses_ldq;
      out.io_ren2_uops_1_uses_stq = u.uses_stq;
      out.io_ren2_uops_1_is_sys_pc2epc = u.is_sys_pc2epc;
      out.io_ren2_uops_1_is_unique = u.is_unique;
      out.io_ren2_uops_1_flush_on_commit = u.flush_on_commit;
      out.io_ren2_uops_1_ldst_is_rs1 = 0;
      out.io_ren2_uops_1_ldst = u.ldst;
      out.io_ren2_uops_1_lrs1 = u.lrs1;
      out.io_ren2_uops_1_lrs2 = u.lrs2;
      out.io_ren2_uops_1_lrs3 = u.lrs3;
      out.io_ren2_uops_1_ldst_val = u.ldst_val;
      out.io_ren2_uops_1_dst_rtype = u.dst_rtype;
      out.io_ren2_uops_1_lrs1_rtype = u.lrs1_rtype;
      out.io_ren2_uops_1_lrs2_rtype = u.lrs2_rtype;
      out.io_ren2_uops_1_frs3_en = u.frs3_en;
      out.io_ren2_uops_1_fp_val = u.fp_val;
      out.io_ren2_uops_1_fp_single = u.fp_single;
      out.io_ren2_uops_1_xcpt_pf_if = u.xcpt_pf_if;
      out.io_ren2_uops_1_xcpt_ae_if = u.xcpt_ae_if;
      out.io_ren2_uops_1_xcpt_ma_if = 0;
      out.io_ren2_uops_1_bp_debug_if = u.bp_debug_if;
      out.io_ren2_uops_1_bp_xcpt_if = u.bp_xcpt_if;
      out.io_ren2_uops_1_debug_fsrc = u.debug_fsrc;
      out.io_ren2_uops_1_debug_tsrc = 0;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 141 outputs:
    // rename-stage.scala:302-322 -- freelist pdst and busytable read (bypass=false, float=false)
    for (int w = 0; w < kPlWidth; ++w) {
      const auto& u = q.r_uop[w];
      t.pdst[w] = (u.ldst != 0) ? q.fl_r_sel[w] : 0;
      t.prs1_busy[w] = (u.lrs1_rtype == boom::RT_FIX) && preg_bit(q.bt_busy_table, u.prs1);
      t.prs2_busy[w] = (u.lrs2_rtype == boom::RT_FIX) && preg_bit(q.bt_busy_table, u.prs2);
    }
    // rename-stage.scala:128,332 -- valid mask and free-list stall outputs
    out.io_ren2_mask_0 = chisel::bit(q.r_valid, 0);
    out.io_ren2_mask_1 = chisel::bit(q.r_valid, 1);
    out.io_ren_stalls_0 = (q.r_uop[0].dst_rtype == boom::RT_FIX) && !chisel::bit(q.fl_r_valid, 0);
    out.io_ren_stalls_1 = (q.r_uop[1].dst_rtype == boom::RT_FIX) && !chisel::bit(q.fl_r_valid, 1);
    store_ren2_uop_0_state(out, q.r_uop[0], t.pdst[0], t.prs1_busy[0], t.prs2_busy[0]);
    store_ren2_uop_1_state(out, q.r_uop[1], t.pdst[1]);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    // rename-stage.scala:337 -- GetNewUopAndBrMask clears resolved branch bits
    const uint16_t keep_mask = (~in.io_brupdate_b1_resolve_mask) & kBrMaskMask;
    out.io_ren2_uops_0_br_mask = q.r_uop[0].br_mask & keep_mask;
    out.io_ren2_uops_1_br_mask = q.r_uop[1].br_mask & keep_mask;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 5 outputs:
    // rename-stage.scala:247,334-337 -- intra-cycle BypassAllocations from slot 0 into slot 1
    const auto& u0 = q.r_uop[0];
    const auto& u1 = q.r_uop[1];
    const bool alloc0 = u0.ldst_val && (u0.dst_rtype == boom::RT_FIX) && in.io_dis_fire_0;
    t.alloc_req_0 = alloc0;
    const bool hit_rs1 = alloc0 && (u0.ldst == u1.lrs1);
    const bool hit_rs2 = alloc0 && (u0.ldst == u1.lrs2);
    const bool hit_dst = alloc0 && (u0.ldst == u1.ldst);
    out.io_ren2_uops_1_prs1 = hit_rs1 ? t.pdst[0] : u1.prs1;
    out.io_ren2_uops_1_prs2 = hit_rs2 ? t.pdst[0] : u1.prs2;
    out.io_ren2_uops_1_prs1_busy = t.prs1_busy[1] || hit_rs1;
    out.io_ren2_uops_1_prs2_busy = t.prs2_busy[1] || hit_rs2;
    out.io_ren2_uops_1_stale_pdst = hit_dst ? t.pdst[0] : u1.stale_pdst;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // --- Stage-2 control, commit/rollback, and branch tags (rename-stage.scala:246-252) ---
    const bool dec_fire[kPlWidth] = {in.io_dec_fire_0 != 0, in.io_dec_fire_1 != 0};
    const bool dis_fire[kPlWidth] = {in.io_dis_fire_0 != 0, in.io_dis_fire_1 != 0};
    const bool alloc_reqs[kPlWidth] = {
      t.alloc_req_0 != 0,
      q.r_uop[1].ldst_val && (q.r_uop[1].dst_rtype == boom::RT_FIX) && dis_fire[1]
    };
    bool ren2_br_valid[kPlWidth];
    uint8_t ren2_br_tag[kPlWidth];
    for (int w = 0; w < kPlWidth; ++w) {
      const auto& u = q.r_uop[w];
      ren2_br_valid[w] = dis_fire[w] && ((u.is_br && !u.is_sfb) || u.is_jalr);
      ren2_br_tag[w] = u.br_tag;
    }

    boom::MicroOp com_uops[kPlWidth]{};
    RenameStage_io::load_io_com_uops_0(in, com_uops[0]);
    RenameStage_io::load_io_com_uops_1(in, com_uops[1]);
    const bool in_com_v[kPlWidth] = {in.io_com_valids_0 != 0, in.io_com_valids_1 != 0};
    const bool in_rbk_v[kPlWidth] = {in.io_rbk_valids_0 != 0, in.io_rbk_valids_1 != 0};
    bool com_valids[kPlWidth], rbk_valids[kPlWidth];
    for (int w = 0; w < kPlWidth; ++w) {
      const bool fix_dst = com_uops[w].ldst_val && (com_uops[w].dst_rtype == boom::RT_FIX);
      com_valids[w] = fix_dst && in_com_v[w];
      rbk_valids[w] = fix_dst && in_rbk_v[w];
    }
    const uint16_t keep_br_mask = (~in.io_brupdate_b1_resolve_mask) & kBrMaskMask;

    // --- Pipeline registers r_valid (reset) and r_uop (unreset) (rename-stage.scala:102-121) ---
    if (in.reset) {
      d.r_valid = 0;
    } else {
      boom_cfg::uint_for_t<kPlWidth> next_valid = 0;
      if (!in.io_kill) {
        for (int w = 0; w < kPlWidth; ++w) {
          const bool v = in.io_dis_ready ? dec_fire[w] : (chisel::bit(q.r_valid, w) && !dis_fire[w]);
          if (v) next_valid |= (1u << w);
        }
      }
      d.r_valid = next_valid;
    }

    const bool load_new = !in.io_kill && in.io_dis_ready;
    if (load_new) {
      for (int w = 0; w < kPlWidth; ++w) {
        boom::MicroOp nxt{};
        if (w == 0) RenameStage_io::load_io_dec_uops_0(in, nxt);
        else        RenameStage_io::load_io_dec_uops_1(in, nxt);
        // rename-maptable.scala:102-110 -- read current map_table (bypass=false)
        nxt.prs1 = q.map_table[nxt.lrs1 & (kNumLregs - 1)];
        nxt.prs2 = q.map_table[nxt.lrs2 & (kNumLregs - 1)];
        nxt.stale_pdst = q.map_table[nxt.ldst & (kNumLregs - 1)];
        bypass_uop_fields(nxt.lrs1, nxt.lrs2, nxt.ldst, q, t, alloc_reqs, nxt.prs1, nxt.prs2, nxt.stale_pdst);
        nxt.br_mask &= keep_br_mask;
        d.r_uop.at(w) = nxt;
      }
    } else {
      for (int w = 0; w < kPlWidth; ++w) {
        const auto& cur = q.r_uop[w];
        const uint16_t new_brmask = cur.br_mask & keep_br_mask;
        uint8_t new_prs1 = cur.prs1, new_prs2 = cur.prs2, new_stale = cur.stale_pdst;
        bypass_uop_fields(cur.lrs1, cur.lrs2, cur.ldst, q, t, alloc_reqs, new_prs1, new_prs2, new_stale);
        if (new_brmask != cur.br_mask || new_prs1 != cur.prs1 || new_prs2 != cur.prs2 || new_stale != cur.stale_pdst) {
          auto& dst = d.r_uop.at(w);
          dst.br_mask = new_brmask;
          dst.prs1 = new_prs1;
          dst.prs2 = new_prs2;
          dst.stale_pdst = new_stale;
        }
      }
    }

    // --- RenameMapTable next state (rename-maptable.scala:65-100, rename-stage.scala:260-272) ---
    uint8_t remap_ldst[kPlWidth], remap_pdst[kPlWidth];
    bool remap_valid[kPlWidth];
    for (int w = 0; w < kPlWidth; ++w) {
      const int rev = kPlWidth - 1 - w;
      remap_ldst[w] = in.io_rollback ? com_uops[rev].ldst : q.r_uop[w].ldst;
      remap_pdst[w] = in.io_rollback ? com_uops[rev].stale_pdst : t.pdst[w];
      remap_valid[w] = alloc_reqs[w] || rbk_valids[rev];
    }

    // Branch snapshots (unreset; slot w captures remap_table(w+1))
    for (int w = 0; w < kPlWidth; ++w) {
      if (ren2_br_valid[w] && ren2_br_tag[w] < kMaxBrCount) {
        auto& snap = d.mt_br_snapshots.at(ren2_br_tag[w]);
        snap.map[0] = 0;
        for (int i = 1; i < kNumLregs; ++i) snap.map[i] = q.map_table[i];
        for (int k = 0; k <= w; ++k) {
          if (remap_valid[k] && remap_ldst[k] >= 1 && remap_ldst[k] < kNumLregs) {
            snap.map[remap_ldst[k]] = remap_pdst[k];
          }
        }
      }
    }

    const unsigned b2_tag = (in.io_brupdate_b2_uop_br_tag < kMaxBrCount) ? in.io_brupdate_b2_uop_br_tag : 0u;
    if (in.reset) {
      for (int i = 0; i < kNumLregs; ++i) {
        if (q.map_table[i] != 0) d.map_table.at(i) = 0;
      }
    } else if (in.io_brupdate_b2_mispredict) {
      const auto& snap = q.mt_br_snapshots[b2_tag];
      for (int i = 1; i < kNumLregs; ++i) {
        if (q.map_table[i] != snap.map[i]) d.map_table.at(i) = snap.map[i];
      }
    } else {
      for (int k = 0; k < kPlWidth; ++k) {
        if (remap_valid[k] && remap_ldst[k] >= 1 && remap_ldst[k] < kNumLregs) {
          d.map_table.at(remap_ldst[k]) = remap_pdst[k];
        }
      }
    }

    // --- RenameFreeList next state (rename-freelist.scala:51-96) ---
    llmcpp::u128 sels[kPlWidth];
    llmcpp::u128 rem = q.fl_free_list;
    bool sel_fire[kPlWidth];
    for (int w = 0; w < kPlWidth; ++w) {
      const llmcpp::u128 s = rem & (~rem + llmcpp::u128(1));
      sels[w] = s;
      rem &= ~s;
      sel_fire[w] = (!chisel::bit(q.fl_r_valid, w) || alloc_reqs[w]) && (s != 0);
      if (sel_fire[w]) d.fl_r_sel.at(w) = ctz128(s);   // unreset RegEnable
    }

    llmcpp::u128 alloc_masks[kPlWidth + 1];
    alloc_masks[kPlWidth] = 0;
    for (int w = kPlWidth - 1; w >= 0; --w) {
      alloc_masks[w] = alloc_masks[w + 1] | (alloc_reqs[w] ? preg_oh(q.fl_r_sel[w]) : llmcpp::u128(0));
    }
    const llmcpp::u128 br_deallocs = in.io_brupdate_b2_mispredict ? q.fl_br_alloc_lists[b2_tag] : llmcpp::u128(0);

    // Branch allocation lists (unreset)
    if (alloc_masks[0] != 0 || br_deallocs != 0 || ren2_br_valid[0] || ren2_br_valid[1]) {
      for (int i = 0; i < kMaxBrCount; ++i) {
        bool new_list = false;
        llmcpp::u128 new_val = 0;
        for (int w = 0; w < kPlWidth; ++w) {
          if (ren2_br_valid[w] && ren2_br_tag[w] == i) {
            new_list = true;
            new_val |= alloc_masks[w + 1];
          }
        }
        const llmcpp::u128 next_l = new_list ? new_val : ((q.fl_br_alloc_lists[i] & ~br_deallocs) | alloc_masks[0]);
        if (next_l != q.fl_br_alloc_lists[i]) d.fl_br_alloc_lists.at(i) = next_l;
      }
    }

    if (in.reset) {
      d.fl_free_list = kFreeListInit;
      d.fl_r_valid = 0;
    } else {
      llmcpp::u128 sel_mask = 0;
      llmcpp::u128 dealloc_mask = br_deallocs;
      boom_cfg::uint_for_t<kPlWidth> next_fl_valid = 0;
      for (int w = 0; w < kPlWidth; ++w) {
        if (sel_fire[w]) sel_mask |= sels[w];
        if (com_valids[w] || rbk_valids[w]) {
          dealloc_mask |= preg_oh(in.io_rollback ? com_uops[w].pdst : com_uops[w].stale_pdst);
        }
        if ((chisel::bit(q.fl_r_valid, w) && !alloc_reqs[w]) || (sels[w] != 0)) {
          next_fl_valid |= (1u << w);
        }
      }
      d.fl_free_list = ((q.fl_free_list & ~sel_mask) | dealloc_mask) & kFreeListInit;
      d.fl_r_valid = next_fl_valid;
    }

    // --- RenameBusyTable next state (rename-busytable.scala:47-54) ---
    if (in.reset) {
      d.bt_busy_table = 0;
    } else {
      llmcpp::u128 wb_mask = 0;
      if (in.io_wakeups_0_valid) wb_mask |= preg_oh(in.io_wakeups_0_bits_uop_pdst);
      if (in.io_wakeups_1_valid) wb_mask |= preg_oh(in.io_wakeups_1_bits_uop_pdst);
      if (in.io_wakeups_2_valid) wb_mask |= preg_oh(in.io_wakeups_2_bits_uop_pdst);
      if (in.io_wakeups_3_valid) wb_mask |= preg_oh(in.io_wakeups_3_bits_uop_pdst);
      if (in.io_wakeups_4_valid) wb_mask |= preg_oh(in.io_wakeups_4_bits_uop_pdst);
      llmcpp::u128 rebusy_mask = 0;
      for (int w = 0; w < kPlWidth; ++w) {
        if (alloc_reqs[w]) rebusy_mask |= preg_oh(t.pdst[w]);
      }
      d.bt_busy_table = ((q.bt_busy_table & ~wb_mask) | rebusy_mask) & kPregMask;
    }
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
static_assert(std::is_same_v<RenameStage::In, RenameStage_In> && std::is_same_v<RenameStage::Out, RenameStage_Out> && RenameStage::kFrameV3, "RenameStage: the generated frame was changed");
