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
      static constexpr int kPlWidth = boom_cfg::kDecodeWidth;
      static constexpr int kNumPregs = boom_cfg::kNumIntPhysRegisters;
      static constexpr int kNumLregs = boom_cfg::kUseRVE ? 16 : 32;
      static constexpr int kNumWbPorts = 5;
      using PregMaskT = std::conditional_t<(kNumPregs <= 64), boom_cfg::uint_for_t<kNumPregs>, llmcpp::u128>;
      struct MapSnap { uint8_t e[kNumLregs]; };

      // RenameStage pipeline registers (rename-stage.scala)
      boom_cfg::uint_for_t<kPlWidth> r_valid{};
      llmcpp::DArr<boom::MicroOp, kPlWidth> r_uop;

      // RenameMapTable registers (rename-maptable.scala)
      llmcpp::DArr<uint8_t, kNumLregs> map_table;
      llmcpp::DArr<MapSnap, boom_cfg::kMaxBrCount> br_snapshots;

      // RenameFreeList registers (rename-freelist.scala)
      PregMaskT free_list{};
      llmcpp::DArr<PregMaskT, boom_cfg::kMaxBrCount> br_alloc_lists;
      boom_cfg::uint_for_t<kPlWidth> fl_valid{};
      llmcpp::DArr<uint8_t, kPlWidth> fl_sel;

      // RenameBusyTable registers (rename-busytable.scala)
      PregMaskT busy_table{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint8_t ren2_pdst[Q::kPlWidth]{};
      bool raw_prs1_busy[Q::kPlWidth]{};
      bool raw_prs2_busy[Q::kPlWidth]{};
      bool ren2_alloc_req_0{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Integer RenameStage (plWidth=kDecodeWidth, numPhysRegs=kNumIntPhysRegisters, numWbPorts=5, float=false).
    // Models RenameStage + RenameMapTable + RenameFreeList + RenameBusyTable:
    //   ph_state: stalls, masks, and all state-only fields of ren2_uops[0..1] (with busytable lookup).
    //   ph_0:     resolves br_mask against brupdate.b1.resolve_mask.
    //   ph_1:     bypasses slot-0 allocation onto slot-1 prs1/prs2/stale_pdst and busy bits when dis_fire_0.
    //   ph_next:  updates busy_table, free_list/br_alloc_lists, map_table/br_snapshots, and r_valid/r_uop.

    LLMCPP_HELPER constexpr Q::PregMaskT preg_mask() {
      if constexpr (Q::kNumPregs == 128) return ~Q::PregMaskT(0);
      else return (Q::PregMaskT(1) << Q::kNumPregs) - Q::PregMaskT(1);
    }

    LLMCPP_HELPER constexpr Q::PregMaskT preg_onehot(unsigned idx) {
      return (idx < Q::kNumPregs) ? (Q::PregMaskT(1) << idx) : Q::PregMaskT(0);
    }

    LLMCPP_HELPER constexpr bool preg_bit(Q::PregMaskT m, unsigned idx) {
      return (idx < Q::kNumPregs) && (((m >> idx) & Q::PregMaskT(1)) != 0);
    }

    LLMCPP_HELPER constexpr Q::PregMaskT preg_priority_oh(Q::PregMaskT m) {
      m &= preg_mask();
      return m & (~m + Q::PregMaskT(1));
    }

    LLMCPP_HELPER uint8_t preg_ohtouint(Q::PregMaskT oh) {
      oh &= preg_mask();
      if constexpr (Q::kNumPregs <= 64) {
        return uint8_t(chisel::OHToUInt<Q::kNumPregs>(uint64_t(oh)));
      } else {
        const uint64_t lo = uint64_t(oh);
        const uint64_t hi = uint64_t(oh >> 64);
        return uint8_t(chisel::OHToUInt<64>(lo) | (hi ? (64u | chisel::OHToUInt<Q::kNumPregs - 64>(hi)) : 0u));
      }
    }

    LLMCPP_HELPER bool allocate_brtag(const boom::MicroOp& uop) {
      return (uop.is_br && !uop.is_sfb) || uop.is_jalr;
    }

    // rename-stage.scala:172 BypassAllocations (float=false) for stage-2 register update.
    // Loop order 0..kPlWidth-1 gives youngest matching slot highest priority (PriorityEncoderOH(hits.reverse).reverse).
    LLMCPP_HELPER void bypass_allocations(boom::MicroOp& uop, const Q& q, const Tmp& t, const bool alloc_reqs[Q::kPlWidth]) {
      for (unsigned j = 0; j < Q::kPlWidth; ++j) {
        if (alloc_reqs[j]) {
          const uint8_t old_ldst = q.r_uop[j].ldst;
          const uint8_t old_pdst = t.ren2_pdst[j];
          if (old_ldst == uop.lrs1) uop.prs1 = old_pdst;
          if (old_ldst == uop.lrs2) uop.prs2 = old_pdst;
          if (old_ldst == uop.ldst) uop.stale_pdst = old_pdst;
        }
      }
    }

    template <class InT>
    LLMCPP_HELPER void load_dec_uop(unsigned w, const InT& in, boom::MicroOp& v) {
      if (w == 0) RenameStage_io::load_io_dec_uops_0(in, v);
      else        RenameStage_io::load_io_dec_uops_1(in, v);
    }

    template <class InT>
    LLMCPP_HELPER void load_com_uop(unsigned w, const InT& in, boom::MicroOp& v) {
      if (w == 0) RenameStage_io::load_io_com_uops_0(in, v);
      else        RenameStage_io::load_io_com_uops_1(in, v);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 141 outputs:
    for (unsigned w = 0; w < Q::kPlWidth; ++w) {
      const boom::MicroOp& u = q.r_uop[w];
      t.ren2_pdst[w] = (u.ldst != 0) ? q.fl_sel[w] : 0;
      t.raw_prs1_busy[w] = (u.lrs1_rtype == boom::RT_FIX) && preg_bit(q.busy_table, u.prs1);
      t.raw_prs2_busy[w] = (u.lrs2_rtype == boom::RT_FIX) && preg_bit(q.busy_table, u.prs2);
    }

    out.io_ren_stalls_0 = (q.r_uop[0].dst_rtype == boom::RT_FIX) && !chisel::bit(q.fl_valid, 0);
    out.io_ren_stalls_1 = (q.r_uop[1].dst_rtype == boom::RT_FIX) && !chisel::bit(q.fl_valid, 1);
    out.io_ren2_mask_0 = chisel::bit(q.r_valid, 0);
    out.io_ren2_mask_1 = chisel::bit(q.r_valid, 1);

    {
      const boom::MicroOp& u0 = q.r_uop[0];
      out.io_ren2_uops_0_uopc = u0.uopc;
      out.io_ren2_uops_0_inst = u0.inst;
      out.io_ren2_uops_0_debug_inst = u0.debug_inst;
      out.io_ren2_uops_0_is_rvc = u0.is_rvc;
      out.io_ren2_uops_0_debug_pc = u0.debug_pc;
      out.io_ren2_uops_0_iq_type = u0.iq_type;
      out.io_ren2_uops_0_fu_code = u0.fu_code;
      out.io_ren2_uops_0_ctrl_br_type = 0;
      out.io_ren2_uops_0_ctrl_op1_sel = 0;
      out.io_ren2_uops_0_ctrl_op2_sel = 0;
      out.io_ren2_uops_0_ctrl_imm_sel = 0;
      out.io_ren2_uops_0_ctrl_op_fcn = 0;
      out.io_ren2_uops_0_ctrl_fcn_dw = u0.ctrl_fcn_dw;
      out.io_ren2_uops_0_ctrl_csr_cmd = 0;
      out.io_ren2_uops_0_ctrl_is_load = u0.ctrl_is_load;
      out.io_ren2_uops_0_ctrl_is_sta = u0.ctrl_is_sta;
      out.io_ren2_uops_0_ctrl_is_std = u0.ctrl_is_std;
      out.io_ren2_uops_0_iw_state = 0;
      out.io_ren2_uops_0_iw_p1_poisoned = u0.iw_p1_poisoned;
      out.io_ren2_uops_0_iw_p2_poisoned = u0.iw_p2_poisoned;
      out.io_ren2_uops_0_is_br = u0.is_br;
      out.io_ren2_uops_0_is_jalr = u0.is_jalr;
      out.io_ren2_uops_0_is_jal = u0.is_jal;
      out.io_ren2_uops_0_is_sfb = u0.is_sfb;
      out.io_ren2_uops_0_br_tag = u0.br_tag;
      out.io_ren2_uops_0_ftq_idx = u0.ftq_idx;
      out.io_ren2_uops_0_edge_inst = u0.edge_inst;
      out.io_ren2_uops_0_pc_lob = u0.pc_lob;
      out.io_ren2_uops_0_taken = u0.taken;
      out.io_ren2_uops_0_imm_packed = u0.imm_packed;
      out.io_ren2_uops_0_csr_addr = 0;
      out.io_ren2_uops_0_rxq_idx = 0;
      out.io_ren2_uops_0_pdst = t.ren2_pdst[0];
      out.io_ren2_uops_0_prs1 = u0.prs1;
      out.io_ren2_uops_0_prs2 = u0.prs2;
      out.io_ren2_uops_0_prs1_busy = t.raw_prs1_busy[0];
      out.io_ren2_uops_0_prs2_busy = t.raw_prs2_busy[0];
      out.io_ren2_uops_0_stale_pdst = u0.stale_pdst;
      out.io_ren2_uops_0_exception = u0.exception;
      out.io_ren2_uops_0_exc_cause = u0.exc_cause;
      out.io_ren2_uops_0_bypassable = u0.bypassable;
      out.io_ren2_uops_0_mem_cmd = u0.mem_cmd;
      out.io_ren2_uops_0_mem_size = u0.mem_size;
      out.io_ren2_uops_0_mem_signed = u0.mem_signed;
      out.io_ren2_uops_0_is_fence = u0.is_fence;
      out.io_ren2_uops_0_is_fencei = u0.is_fencei;
      out.io_ren2_uops_0_is_amo = u0.is_amo;
      out.io_ren2_uops_0_uses_ldq = u0.uses_ldq;
      out.io_ren2_uops_0_uses_stq = u0.uses_stq;
      out.io_ren2_uops_0_is_sys_pc2epc = u0.is_sys_pc2epc;
      out.io_ren2_uops_0_is_unique = u0.is_unique;
      out.io_ren2_uops_0_flush_on_commit = u0.flush_on_commit;
      out.io_ren2_uops_0_ldst_is_rs1 = u0.ldst_is_rs1;
      out.io_ren2_uops_0_ldst = u0.ldst;
      out.io_ren2_uops_0_lrs1 = u0.lrs1;
      out.io_ren2_uops_0_lrs2 = u0.lrs2;
      out.io_ren2_uops_0_lrs3 = u0.lrs3;
      out.io_ren2_uops_0_ldst_val = u0.ldst_val;
      out.io_ren2_uops_0_dst_rtype = u0.dst_rtype;
      out.io_ren2_uops_0_lrs1_rtype = u0.lrs1_rtype;
      out.io_ren2_uops_0_lrs2_rtype = u0.lrs2_rtype;
      out.io_ren2_uops_0_frs3_en = u0.frs3_en;
      out.io_ren2_uops_0_fp_val = u0.fp_val;
      out.io_ren2_uops_0_fp_single = u0.fp_single;
      out.io_ren2_uops_0_xcpt_pf_if = u0.xcpt_pf_if;
      out.io_ren2_uops_0_xcpt_ae_if = u0.xcpt_ae_if;
      out.io_ren2_uops_0_xcpt_ma_if = u0.xcpt_ma_if;
      out.io_ren2_uops_0_bp_debug_if = u0.bp_debug_if;
      out.io_ren2_uops_0_bp_xcpt_if = u0.bp_xcpt_if;
      out.io_ren2_uops_0_debug_fsrc = u0.debug_fsrc;
      out.io_ren2_uops_0_debug_tsrc = 0;
    }

    {
      const boom::MicroOp& u1 = q.r_uop[1];
      out.io_ren2_uops_1_uopc = u1.uopc;
      out.io_ren2_uops_1_inst = u1.inst;
      out.io_ren2_uops_1_debug_inst = u1.debug_inst;
      out.io_ren2_uops_1_is_rvc = u1.is_rvc;
      out.io_ren2_uops_1_debug_pc = u1.debug_pc;
      out.io_ren2_uops_1_iq_type = u1.iq_type;
      out.io_ren2_uops_1_fu_code = u1.fu_code;
      out.io_ren2_uops_1_ctrl_br_type = 0;
      out.io_ren2_uops_1_ctrl_op1_sel = 0;
      out.io_ren2_uops_1_ctrl_op2_sel = 0;
      out.io_ren2_uops_1_ctrl_imm_sel = 0;
      out.io_ren2_uops_1_ctrl_op_fcn = 0;
      out.io_ren2_uops_1_ctrl_fcn_dw = u1.ctrl_fcn_dw;
      out.io_ren2_uops_1_ctrl_csr_cmd = 0;
      out.io_ren2_uops_1_ctrl_is_load = u1.ctrl_is_load;
      out.io_ren2_uops_1_ctrl_is_sta = u1.ctrl_is_sta;
      out.io_ren2_uops_1_ctrl_is_std = u1.ctrl_is_std;
      out.io_ren2_uops_1_iw_state = 0;
      out.io_ren2_uops_1_iw_p1_poisoned = u1.iw_p1_poisoned;
      out.io_ren2_uops_1_iw_p2_poisoned = u1.iw_p2_poisoned;
      out.io_ren2_uops_1_is_br = u1.is_br;
      out.io_ren2_uops_1_is_jalr = u1.is_jalr;
      out.io_ren2_uops_1_is_jal = u1.is_jal;
      out.io_ren2_uops_1_is_sfb = u1.is_sfb;
      out.io_ren2_uops_1_br_tag = u1.br_tag;
      out.io_ren2_uops_1_ftq_idx = u1.ftq_idx;
      out.io_ren2_uops_1_edge_inst = u1.edge_inst;
      out.io_ren2_uops_1_pc_lob = u1.pc_lob;
      out.io_ren2_uops_1_taken = u1.taken;
      out.io_ren2_uops_1_imm_packed = u1.imm_packed;
      out.io_ren2_uops_1_csr_addr = 0;
      out.io_ren2_uops_1_rxq_idx = 0;
      out.io_ren2_uops_1_pdst = t.ren2_pdst[1];
      out.io_ren2_uops_1_exception = u1.exception;
      out.io_ren2_uops_1_exc_cause = u1.exc_cause;
      out.io_ren2_uops_1_bypassable = u1.bypassable;
      out.io_ren2_uops_1_mem_cmd = u1.mem_cmd;
      out.io_ren2_uops_1_mem_size = u1.mem_size;
      out.io_ren2_uops_1_mem_signed = u1.mem_signed;
      out.io_ren2_uops_1_is_fence = u1.is_fence;
      out.io_ren2_uops_1_is_fencei = u1.is_fencei;
      out.io_ren2_uops_1_is_amo = u1.is_amo;
      out.io_ren2_uops_1_uses_ldq = u1.uses_ldq;
      out.io_ren2_uops_1_uses_stq = u1.uses_stq;
      out.io_ren2_uops_1_is_sys_pc2epc = u1.is_sys_pc2epc;
      out.io_ren2_uops_1_is_unique = u1.is_unique;
      out.io_ren2_uops_1_flush_on_commit = u1.flush_on_commit;
      out.io_ren2_uops_1_ldst_is_rs1 = u1.ldst_is_rs1;
      out.io_ren2_uops_1_ldst = u1.ldst;
      out.io_ren2_uops_1_lrs1 = u1.lrs1;
      out.io_ren2_uops_1_lrs2 = u1.lrs2;
      out.io_ren2_uops_1_lrs3 = u1.lrs3;
      out.io_ren2_uops_1_ldst_val = u1.ldst_val;
      out.io_ren2_uops_1_dst_rtype = u1.dst_rtype;
      out.io_ren2_uops_1_lrs1_rtype = u1.lrs1_rtype;
      out.io_ren2_uops_1_lrs2_rtype = u1.lrs2_rtype;
      out.io_ren2_uops_1_frs3_en = u1.frs3_en;
      out.io_ren2_uops_1_fp_val = u1.fp_val;
      out.io_ren2_uops_1_fp_single = u1.fp_single;
      out.io_ren2_uops_1_xcpt_pf_if = u1.xcpt_pf_if;
      out.io_ren2_uops_1_xcpt_ae_if = u1.xcpt_ae_if;
      out.io_ren2_uops_1_xcpt_ma_if = u1.xcpt_ma_if;
      out.io_ren2_uops_1_bp_debug_if = u1.bp_debug_if;
      out.io_ren2_uops_1_bp_xcpt_if = u1.bp_xcpt_if;
      out.io_ren2_uops_1_debug_fsrc = u1.debug_fsrc;
      out.io_ren2_uops_1_debug_tsrc = 0;
    }
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    const uint16_t keep_br_mask = uint16_t(~in.io_brupdate_b1_resolve_mask & chisel::low_mask(boom_cfg::kMaxBrCount));
    out.io_ren2_uops_0_br_mask = q.r_uop[0].br_mask & keep_br_mask;
    out.io_ren2_uops_1_br_mask = q.r_uop[1].br_mask & keep_br_mask;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 5 outputs:
    const bool alloc_req_0 = q.r_uop[0].ldst_val && (q.r_uop[0].dst_rtype == boom::RT_FIX) && in.io_dis_fire_0;
    t.ren2_alloc_req_0 = alloc_req_0;

    const bool hit_rs1 = alloc_req_0 && (q.r_uop[0].ldst == q.r_uop[1].lrs1);
    const bool hit_rs2 = alloc_req_0 && (q.r_uop[0].ldst == q.r_uop[1].lrs2);
    const bool hit_dst = alloc_req_0 && (q.r_uop[0].ldst == q.r_uop[1].ldst);

    out.io_ren2_uops_1_prs1 = hit_rs1 ? t.ren2_pdst[0] : q.r_uop[1].prs1;
    out.io_ren2_uops_1_prs2 = hit_rs2 ? t.ren2_pdst[0] : q.r_uop[1].prs2;
    out.io_ren2_uops_1_stale_pdst = hit_dst ? t.ren2_pdst[0] : q.r_uop[1].stale_pdst;
    out.io_ren2_uops_1_prs1_busy = t.raw_prs1_busy[1] || hit_rs1;
    out.io_ren2_uops_1_prs2_busy = t.raw_prs2_busy[1] || hit_rs2;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool dec_fire[Q::kPlWidth] = {bool(in.io_dec_fire_0), bool(in.io_dec_fire_1)};
    const bool dis_fire[Q::kPlWidth] = {bool(in.io_dis_fire_0), bool(in.io_dis_fire_1)};
    const bool com_in_valid[Q::kPlWidth] = {bool(in.io_com_valids_0), bool(in.io_com_valids_1)};
    const bool rbk_in_valid[Q::kPlWidth] = {bool(in.io_rbk_valids_0), bool(in.io_rbk_valids_1)};

    boom::MicroOp com_uops[Q::kPlWidth]{};
    for (unsigned w = 0; w < Q::kPlWidth; ++w) {
      load_com_uop(w, in, com_uops[w]);
    }

    const bool ren2_alloc_reqs[Q::kPlWidth] = {
      t.ren2_alloc_req_0,
      bool(q.r_uop[1].ldst_val && (q.r_uop[1].dst_rtype == boom::RT_FIX) && dis_fire[1])
    };
    bool ren2_br_tags_valid[Q::kPlWidth]{};
    uint8_t ren2_br_tags_bits[Q::kPlWidth]{};
    bool com_valids[Q::kPlWidth]{};
    bool rbk_valids[Q::kPlWidth]{};
    for (unsigned w = 0; w < Q::kPlWidth; ++w) {
      ren2_br_tags_valid[w] = dis_fire[w] && allocate_brtag(q.r_uop[w]);
      ren2_br_tags_bits[w] = q.r_uop[w].br_tag;
      const bool is_int_dst = com_uops[w].ldst_val && (com_uops[w].dst_rtype == boom::RT_FIX);
      com_valids[w] = is_int_dst && com_in_valid[w];
      rbk_valids[w] = is_int_dst && rbk_in_valid[w];
    }

    // 1. RenameBusyTable (rename-busytable.scala)
    if (in.reset) {
      d.busy_table = 0;
    } else {
      Q::PregMaskT wb_mask = 0;
      if (in.io_wakeups_0_valid) wb_mask |= preg_onehot(in.io_wakeups_0_bits_uop_pdst);
      if (in.io_wakeups_1_valid) wb_mask |= preg_onehot(in.io_wakeups_1_bits_uop_pdst);
      if (in.io_wakeups_2_valid) wb_mask |= preg_onehot(in.io_wakeups_2_bits_uop_pdst);
      if (in.io_wakeups_3_valid) wb_mask |= preg_onehot(in.io_wakeups_3_bits_uop_pdst);
      if (in.io_wakeups_4_valid) wb_mask |= preg_onehot(in.io_wakeups_4_bits_uop_pdst);

      Q::PregMaskT rebusy_mask = 0;
      for (unsigned w = 0; w < Q::kPlWidth; ++w) {
        if (ren2_alloc_reqs[w]) rebusy_mask |= preg_onehot(t.ren2_pdst[w]);
      }
      d.busy_table = ((q.busy_table & ~wb_mask) | rebusy_mask) & preg_mask();
    }

    // 2. RenameFreeList (rename-freelist.scala)
    Q::PregMaskT sels[Q::kPlWidth]{};
    {
      Q::PregMaskT fl_avail = q.free_list & preg_mask();
      for (unsigned w = 0; w < Q::kPlWidth; ++w) {
        sels[w] = preg_priority_oh(fl_avail);
        fl_avail &= ~sels[w];
      }
    }
    bool sel_fire[Q::kPlWidth]{};
    for (unsigned w = 0; w < Q::kPlWidth; ++w) {
      const bool can_sel = (sels[w] != 0);
      sel_fire[w] = (!chisel::bit(q.fl_valid, w) || ren2_alloc_reqs[w]) && can_sel;
      if (sel_fire[w]) {
        d.fl_sel.set(w, preg_ohtouint(sels[w]));
      }
    }

    const uint8_t b2_br_tag = (in.io_brupdate_b2_uop_br_tag < boom_cfg::kMaxBrCount) ? in.io_brupdate_b2_uop_br_tag : 0;
    const Q::PregMaskT br_deallocs = in.io_brupdate_b2_mispredict ? q.br_alloc_lists[b2_br_tag] : Q::PregMaskT(0);

    {
      Q::PregMaskT alloc_masks[Q::kPlWidth + 1]{};
      for (int w = Q::kPlWidth - 1; w >= 0; --w) {
        const Q::PregMaskT a = preg_onehot(q.fl_sel[w]);
        alloc_masks[w] = alloc_masks[w + 1] | (ren2_alloc_reqs[w] ? a : Q::PregMaskT(0));
      }
      for (unsigned i = 0; i < boom_cfg::kMaxBrCount; ++i) {
        bool new_list = false;
        Q::PregMaskT init_mask = 0;
        for (unsigned w = 0; w < Q::kPlWidth; ++w) {
          if (ren2_br_tags_valid[w] && ren2_br_tags_bits[w] == i) {
            new_list = true;
            init_mask |= alloc_masks[w + 1];
          }
        }
        const Q::PregMaskT next_list = new_list ? init_mask : ((q.br_alloc_lists[i] & ~br_deallocs) | alloc_masks[0]);
        if (next_list != q.br_alloc_lists[i]) d.br_alloc_lists.at(i) = next_list;
      }
    }

    if (in.reset) {
      d.free_list = preg_mask() & ~Q::PregMaskT(1);
      d.fl_valid = 0;
    } else {
      Q::PregMaskT sel_mask = 0;
      for (unsigned w = 0; w < Q::kPlWidth; ++w) {
        if (sel_fire[w]) sel_mask |= sels[w];
      }
      Q::PregMaskT dealloc_mask = br_deallocs;
      for (unsigned w = 0; w < Q::kPlWidth; ++w) {
        if (com_valids[w] || rbk_valids[w]) {
          const uint8_t d_preg = in.io_rollback ? com_uops[w].pdst : com_uops[w].stale_pdst;
          dealloc_mask |= preg_onehot(d_preg);
        }
      }
      d.free_list = ((q.free_list & ~sel_mask) | dealloc_mask) & preg_mask() & ~Q::PregMaskT(1);

      boom_cfg::uint_for_t<Q::kPlWidth> next_fl_valid = 0;
      for (unsigned w = 0; w < Q::kPlWidth; ++w) {
        const bool v = (chisel::bit(q.fl_valid, w) && !ren2_alloc_reqs[w]) || (sels[w] != 0);
        if (v) next_fl_valid |= boom_cfg::uint_for_t<Q::kPlWidth>(1u << w);
      }
      d.fl_valid = next_fl_valid;
    }

    // 3. RenameMapTable (rename-maptable.scala)
    uint8_t remap_ldst[Q::kPlWidth]{};
    uint8_t remap_pdst[Q::kPlWidth]{};
    bool remap_valid[Q::kPlWidth]{};
    for (unsigned w = 0; w < Q::kPlWidth; ++w) {
      const unsigned rw = Q::kPlWidth - 1 - w;
      remap_ldst[w] = in.io_rollback ? com_uops[rw].ldst : q.r_uop[w].ldst;
      remap_pdst[w] = in.io_rollback ? com_uops[rw].stale_pdst : t.ren2_pdst[w];
      remap_valid[w] = ren2_alloc_reqs[w] || rbk_valids[rw];
    }

    for (unsigned w = 0; w < Q::kPlWidth; ++w) {
      if (ren2_br_tags_valid[w] && ren2_br_tags_bits[w] < boom_cfg::kMaxBrCount) {
        d.br_snapshots.update(ren2_br_tags_bits[w], [&](auto& snap) {
          snap.e[0] = 0;
          for (unsigned i = 1; i < Q::kNumLregs; ++i) snap.e[i] = q.map_table[i];
          for (unsigned k = 0; k <= w; ++k) {
            if (remap_valid[k] && remap_ldst[k] >= 1 && remap_ldst[k] < Q::kNumLregs) {
              snap.e[remap_ldst[k]] = remap_pdst[k];
            }
          }
        });
      }
    }

    if (in.reset) {
      for (unsigned i = 0; i < Q::kNumLregs; ++i) {
        if (q.map_table[i] != 0) d.map_table.at(i) = 0;
      }
    } else if (in.io_brupdate_b2_mispredict) {
      const auto& snap = q.br_snapshots[b2_br_tag];
      d.map_table.at(0) = 0;
      for (unsigned i = 1; i < Q::kNumLregs; ++i) {
        d.map_table.at(i) = snap.e[i];
      }
    } else {
      for (unsigned w = 0; w < Q::kPlWidth; ++w) {
        if (remap_valid[w] && remap_ldst[w] >= 1 && remap_ldst[w] < Q::kNumLregs) {
          d.map_table.set(remap_ldst[w], remap_pdst[w]);
        }
      }
    }

    // 4. RenameStage pipeline registers (rename-stage.scala)
    if (in.reset || in.io_kill) {
      d.r_valid = 0;
    } else if (in.io_dis_ready) {
      boom_cfg::uint_for_t<Q::kPlWidth> next_rv = 0;
      for (unsigned w = 0; w < Q::kPlWidth; ++w) {
        if (dec_fire[w]) next_rv |= boom_cfg::uint_for_t<Q::kPlWidth>(1u << w);
      }
      d.r_valid = next_rv;
    } else {
      boom_cfg::uint_for_t<Q::kPlWidth> dis_mask = 0;
      for (unsigned w = 0; w < Q::kPlWidth; ++w) {
        if (dis_fire[w]) dis_mask |= boom_cfg::uint_for_t<Q::kPlWidth>(1u << w);
      }
      d.r_valid = q.r_valid & ~dis_mask;
    }

    const uint16_t keep_br_mask = uint16_t(~in.io_brupdate_b1_resolve_mask & chisel::low_mask(boom_cfg::kMaxBrCount));
    const bool load_ren1 = !in.io_kill && in.io_dis_ready;
    for (unsigned w = 0; w < Q::kPlWidth; ++w) {
      boom::MicroOp next_uop{};
      if (load_ren1) {
        load_dec_uop(w, in, next_uop);
        next_uop.prs1 = q.map_table[next_uop.lrs1 & (Q::kNumLregs - 1)];
        next_uop.prs2 = q.map_table[next_uop.lrs2 & (Q::kNumLregs - 1)];
        next_uop.stale_pdst = q.map_table[next_uop.ldst & (Q::kNumLregs - 1)];
      } else {
        next_uop = q.r_uop[w];
      }
      bypass_allocations(next_uop, q, t, ren2_alloc_reqs);
      next_uop.br_mask &= keep_br_mask;
      d.r_uop.set(w, next_uop);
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
