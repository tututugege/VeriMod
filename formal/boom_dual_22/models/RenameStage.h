// RenameStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module RenameStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/RenameStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "llmcpp_dual.h"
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
      static constexpr int plWidth = boom_cfg::kDecodeWidth;
      static constexpr int numPregs = boom_cfg::kNumIntPhysRegisters;
      static constexpr int numLregs = 32;
      static constexpr int maxBrCount = boom_cfg::kMaxBrCount;
      using Preg = boom_cfg::uint_for_t<chisel::log2ceil(numPregs)>;
      using SlotMask = boom_cfg::uint_for_t<plWidth>;
      using PregMask = llmcpp::u128;
      struct MapRow { Preg pdst[numLregs]; };

      SlotMask r_valid{};
      llmcpp::DArr<boom::MicroOp, plWidth> r_uop;
      struct MtTag {};
      llmcpp::SmallTab<Preg, numLregs, MtTag> map_table;
      struct SnapTag {};
      llmcpp::SmallTab<MapRow, maxBrCount, SnapTag> br_snapshots;
      PregMask free_list{};
      struct BalTag {};
      llmcpp::SmallTab<PregMask, maxBrCount, BalTag> br_alloc_lists;
      SlotMask alloc_valid{};
      llmcpp::DArr<Preg, plWidth> r_sel;
      PregMask busy_table{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      struct OperandBusy { bool prs1, prs2; };
      Q::Preg ren2_pdst[Q::plWidth];
      OperandBusy busy_resps[Q::plWidth];
      bool ren2_alloc_req_0;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // AbstractRenameStage and integer RenameStage, including RenameMapTable,
    // RenameFreeList and RenameBusyTable. State emits registered uops and table
    // reads; ph_0 resolves branch masks; ph_1 forwards lane 0 to lane 1.
    // ph_next advances the pipeline and commits the three tables' updates.
    using Preg = Q::Preg;
    using PregMask = Q::PregMask;
    using SlotMask = Q::SlotMask;
    static constexpr int plWidth = Q::plWidth;
    static constexpr int numPregs = Q::numPregs;
    static constexpr int numLregs = Q::numLregs;
    static constexpr int maxBrCount = Q::maxBrCount;
    static constexpr unsigned rtype = boom::RT_FIX;
    static constexpr PregMask all_pregs = (PregMask{1} << numPregs) - 1;

    struct Dispatch {
      SlotMask alloc_reqs;
      SlotMask br_slots;
    };
    struct RemapReq { unsigned ldst; Preg pdst; };
    struct Commit {
      SlotMask remap_valid;
      RemapReq remap_reqs[plWidth];
      PregMask deallocs;
    };

    // rename-stage.scala:113 Pipeline registers. Payload updates are not
    // gated by validity or reset, including while a lane is held or killed.
    LLMCPP_HELPER void pipeline_registers(const In& in, const Q& q, const Tmp& t,
                                          SlotMask dis_fire, SlotMask alloc_reqs, D& d) {
      const bool load_decode = !in.io_kill && in.io_dis_ready;
      const SlotMask dec_fire = in.io_dec_fire_0 | (in.io_dec_fire_1 << 1);
      d.r_valid = in.reset || in.io_kill ? 0 :
                  load_decode ? dec_fire : q.r_valid & ~dis_fire;
      for (int lane = 0; lane < plWidth; ++lane) {
        const auto& old = q.r_uop[lane];
        auto lrs1 = old.lrs1, lrs2 = old.lrs2, ldst = old.ldst;
        auto prs1 = old.prs1, prs2 = old.prs2, stale_pdst = old.stale_pdst;
        auto br_mask = old.br_mask;
        if (load_decode) {
          auto& uop = d.r_uop.at(lane);
          if (lane == 0) RenameStage_io::load_io_dec_uops_0(in, uop);
          else           RenameStage_io::load_io_dec_uops_1(in, uop);
          lrs1 = uop.lrs1;
          lrs2 = uop.lrs2;
          ldst = uop.ldst;
          prs1 = read_mapping(q, lrs1);
          prs2 = read_mapping(q, lrs2);
          stale_pdst = read_mapping(q, ldst);
          br_mask = uop.br_mask;
        }
        bypass_allocations(q, t, alloc_reqs, lrs1, lrs2, ldst, prs1, prs2, stale_pdst);
        br_mask &= ~in.io_brupdate_b1_resolve_mask;
        if (load_decode || prs1 != old.prs1 || prs2 != old.prs2 ||
            stale_pdst != old.stale_pdst || br_mask != old.br_mask) {
          auto& uop = d.r_uop.at(lane);
          uop.prs1 = prs1;
          uop.prs2 = prs2;
          uop.stale_pdst = stale_pdst;
          uop.br_mask = br_mask;
        }
      }
    }

    // rename-stage.scala:173 BypassAllocations. Later lanes override earlier
    // ones; comparisons use the full logical register, not its map index.
    LLMCPP_HELPER bool bypass_hit(const boom::MicroOp& older, unsigned lreg) {
      return older.ldst == lreg;
    }
    LLMCPP_HELPER void bypass_allocations(const Q& q, const Tmp& t, SlotMask alloc_reqs,
                                         unsigned lrs1, unsigned lrs2, unsigned ldst,
                                         Preg& prs1, Preg& prs2, Preg& stale_pdst) {
      LLMCPP_FOR_EACH_BIT(lane, plWidth, alloc_reqs) {
        const auto& older = q.r_uop[lane];
        const auto pdst = t.ren2_pdst[lane];
        if (bypass_hit(older, lrs1)) prs1 = pdst;
        if (bypass_hit(older, lrs2)) prs2 = pdst;
        if (bypass_hit(older, ldst)) stale_pdst = pdst;
      }
    }

    // rename-stage.scala:233 Dispatch requests and commit/rollback qualifiers.
    LLMCPP_HELPER bool int_destination(const boom::MicroOp& uop) {
      return uop.ldst_val && uop.dst_rtype == rtype;
    }
    LLMCPP_HELPER Dispatch dispatch_reqs(const Q& q, const Tmp& t, SlotMask dis_fire) {
      Dispatch reqs{t.ren2_alloc_req_0, 0};
      LLMCPP_FOR_EACH_BIT(lane, plWidth, dis_fire) {
        const auto& uop = q.r_uop[lane];
        if (lane != 0 && int_destination(uop)) reqs.alloc_reqs |= chisel::onehot(lane);
        if ((uop.is_br && !uop.is_sfb) || uop.is_jalr) reqs.br_slots |= chisel::onehot(lane);
      }
      return reqs;
    }
    LLMCPP_HELPER Commit commit_reqs(const In& in, const Q& q, const Tmp& t, SlotMask alloc_reqs) {
      const SlotMask com_valids = in.io_com_valids_0 | (in.io_com_valids_1 << 1);
      const SlotMask rbk_valids = in.io_rbk_valids_0 | (in.io_rbk_valids_1 << 1);
      Commit reqs{alloc_reqs, {}, 0};
      for (int lane = 0; lane < plWidth; ++lane) {
        const unsigned reversed = plWidth - 1 - lane;
        const auto& uop = q.r_uop[reversed];
        if (!in.io_rollback) reqs.remap_reqs[reversed] = {uop.ldst, t.ren2_pdst[reversed]};
        if (!in.io_rollback && !chisel::bit(com_valids | rbk_valids, lane)) continue;
        boom::MicroOp com;
        if (lane == 0) RenameStage_io::load_io_com_uops_0(in, com);
        else           RenameStage_io::load_io_com_uops_1(in, com);
        if (in.io_rollback) reqs.remap_reqs[reversed] = {com.ldst, com.stale_pdst};
        if (!int_destination(com)) continue;
        if (chisel::bit(rbk_valids, lane)) reqs.remap_valid |= chisel::onehot(reversed);
        if (chisel::bit(com_valids | rbk_valids, lane)) {
          reqs.deallocs |= preg_bit(in.io_rollback ? com.pdst : com.stale_pdst);
        }
      }
      return reqs;
    }

    // rename-stage.scala:249 / rename-maptable.scala:67 Map reads use the
    // current table. Each branch snapshots the remaps through its own lane.
    LLMCPP_HELPER Preg read_mapping(const Q& q, unsigned lreg) {
      return q.map_table[lreg & (numLregs - 1)];
    }
    LLMCPP_HELPER void update_maptable(const In& in, const Q& q, const Dispatch& dispatch,
                                      const Commit& commit, unsigned repair_tag, D& d) {
      LLMCPP_FOR_EACH_BIT(lane, plWidth, dispatch.br_slots) {
        const auto tag = q.r_uop[lane].br_tag;
        if (tag < maxBrCount) {
          Q::MapRow snapshot = q.br_snapshots[tag];
          const unsigned rmask = commit.remap_valid & chisel::low_mask(lane + 1);
          for (unsigned lreg = 1; lreg < numLregs; ++lreg) {
            Preg pdst = q.map_table[lreg];
            LLMCPP_FOR_EACH_BIT(rl, plWidth, rmask) {
              if (commit.remap_reqs[rl].ldst == lreg) pdst = commit.remap_reqs[rl].pdst;
            }
            snapshot.pdst[lreg] = pdst;
          }
          d.br_snapshots.set(tag, snapshot);
        }
      }
      if (in.reset || in.io_brupdate_b2_mispredict) {
        const auto snapshot = q.br_snapshots[repair_tag];
        for (unsigned lreg = 1; lreg < numLregs; ++lreg) {
          const Preg pdst = in.reset ? 0 : snapshot.pdst[lreg];
          if (pdst != q.map_table[lreg]) d.map_table.set(lreg, pdst);
        }
      } else {
        LLMCPP_FOR_EACH_BIT(lane, plWidth, commit.remap_valid) {
          const auto& req = commit.remap_reqs[lane];
          if (req.ldst != 0 && req.ldst < numLregs) d.map_table.set(req.ldst, req.pdst);
        }
      }
    }

    // rename-stage.scala:288 / rename-freelist.scala:48 Reserve a free preg
    // per lane and track allocations younger than each outstanding branch.
    LLMCPP_HELPER PregMask preg_bit(unsigned preg) {
      return preg < numPregs ? PregMask{1} << preg : 0;
    }
    LLMCPP_HELPER Preg lowest_preg(PregMask free) {
      const uint64_t low = free;
      const uint64_t high = free >> 64;
      return low ? chisel::lowest_set(low) : 64 + chisel::lowest_set(high);
    }
    LLMCPP_HELPER void update_freelist(const In& in, const Q& q, const Dispatch& dispatch,
                                     const Commit& commit, unsigned repair_tag, D& d) {
      const PregMask br_deallocs = in.io_brupdate_b2_mispredict ? q.br_alloc_lists[repair_tag] : 0;
      PregMask sels = q.free_list;
      PregMask sel_mask = 0;
      PregMask alloc_masks[plWidth + 1];
      alloc_masks[plWidth] = 0;
      for (int lane = plWidth - 1; lane >= 0; --lane) {
        alloc_masks[lane] = alloc_masks[lane + 1];
        if (chisel::bit(dispatch.alloc_reqs, lane)) alloc_masks[lane] |= preg_bit(q.r_sel[lane]);
      }
      auto alloc_valid = q.alloc_valid & ~dispatch.alloc_reqs;
      for (int lane = 0; lane < plWidth && sels; ++lane) {
        const auto preg = lowest_preg(sels);
        const auto sel = preg_bit(preg);
        sels &= ~sel;
        if (!chisel::bit(alloc_valid, lane)) {
          d.r_sel.at(lane) = preg;
          sel_mask |= sel;
          alloc_valid |= chisel::onehot(lane);
        }
      }
      d.alloc_valid = in.reset ? 0 : alloc_valid;
      d.free_list = (in.reset ? all_pregs :
                    (q.free_list & ~sel_mask) | commit.deallocs | br_deallocs) & ~PregMask{1};

      if (alloc_masks[0] || br_deallocs || dispatch.br_slots) {
        for (unsigned tag = 0; tag < maxBrCount; ++tag) {
          PregMask new_list = 0;
          bool snapshot = false;
          LLMCPP_FOR_EACH_BIT(lane, plWidth, dispatch.br_slots) {
            if (q.r_uop[lane].br_tag == tag) {
              snapshot = true;
              new_list |= alloc_masks[lane + 1];
            }
          }
          const auto old_list = q.br_alloc_lists[tag];
          if (!snapshot) new_list = (old_list & ~br_deallocs) | alloc_masks[0];
          if (new_list != old_list) d.br_alloc_lists.set(tag, new_list);
        }
      }
    }

    // rename-stage.scala:310 / rename-busytable.scala:52 Read before write;
    // new allocations take priority over same-cycle wakeups.
    LLMCPP_HELPER Tmp::OperandBusy read_busy(const Q& q, const boom::MicroOp& uop) {
      return {uop.lrs1_rtype == rtype && (q.busy_table & preg_bit(uop.prs1)) != 0,
              uop.lrs2_rtype == rtype && (q.busy_table & preg_bit(uop.prs2)) != 0};
    }
    LLMCPP_HELPER void update_busytable(const In& in, const Q& q, const Tmp& t,
                                       SlotMask alloc_reqs, D& d) {
      const PregMask wakeups = (in.io_wakeups_0_valid ? preg_bit(in.io_wakeups_0_bits_uop_pdst) : 0)
                            | (in.io_wakeups_1_valid ? preg_bit(in.io_wakeups_1_bits_uop_pdst) : 0)
                            | (in.io_wakeups_2_valid ? preg_bit(in.io_wakeups_2_bits_uop_pdst) : 0)
                            | (in.io_wakeups_3_valid ? preg_bit(in.io_wakeups_3_bits_uop_pdst) : 0)
                            | (in.io_wakeups_4_valid ? preg_bit(in.io_wakeups_4_bits_uop_pdst) : 0);
      PregMask rebusy = 0;
      LLMCPP_FOR_EACH_BIT(lane, plWidth, alloc_reqs) { rebusy |= preg_bit(t.ren2_pdst[lane]); }
      d.busy_table = in.reset ? 0 : (q.busy_table & ~wakeups) | rebusy;
    }

    // rename-stage.scala:333 Output payload is observable even when its mask
    // is clear. The bundle writer targets a local Out so it cannot publish
    // any of the branch or lane-bypass outputs belonging to later phases.
    LLMCPP_HELPER void state_outputs(const Q& q, Tmp& t, Out_S& out) {
      Out uops;
      RenameStage_io::store_io_ren2_uops_0(uops, q.r_uop[0]);
      RenameStage_io::store_io_ren2_uops_1(uops, q.r_uop[1]);
      for (int lane = 0; lane < plWidth; ++lane) {
        const auto& uop = q.r_uop[lane];
        t.ren2_pdst[lane] = uop.ldst != 0 ? q.r_sel[lane] : 0;
        t.busy_resps[lane] = read_busy(q, uop);
      }
      uops.io_ren2_uops_0_pdst = t.ren2_pdst[0];
      uops.io_ren2_uops_1_pdst = t.ren2_pdst[1];
      uops.io_ren2_uops_0_prs1_busy = t.busy_resps[0].prs1;
      uops.io_ren2_uops_0_prs2_busy = t.busy_resps[0].prs2;
      uops.io_ren_stalls_0 = q.r_uop[0].dst_rtype == rtype && !chisel::bit(q.alloc_valid, 0);
      uops.io_ren_stalls_1 = q.r_uop[1].dst_rtype == rtype && !chisel::bit(q.alloc_valid, 1);
      uops.io_ren2_mask_0 = chisel::bit(q.r_valid, 0);
      uops.io_ren2_mask_1 = chisel::bit(q.r_valid, 1);
      out = uops;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 141 outputs:
    //   io_ren2_mask_0 io_ren2_mask_1 io_ren2_uops_0_bp_debug_if io_ren2_uops_0_bp_xcpt_if io_ren2_uops_0_br_tag
    //   io_ren2_uops_0_bypassable io_ren2_uops_0_csr_addr io_ren2_uops_0_ctrl_br_type io_ren2_uops_0_ctrl_csr_cmd
    //   io_ren2_uops_0_ctrl_fcn_dw io_ren2_uops_0_ctrl_imm_sel io_ren2_uops_0_ctrl_is_load
    //   io_ren2_uops_0_ctrl_is_sta io_ren2_uops_0_ctrl_is_std io_ren2_uops_0_ctrl_op1_sel
    //   io_ren2_uops_0_ctrl_op2_sel io_ren2_uops_0_ctrl_op_fcn io_ren2_uops_0_debug_fsrc io_ren2_uops_0_debug_inst
    //   io_ren2_uops_0_debug_pc io_ren2_uops_0_debug_tsrc io_ren2_uops_0_dst_rtype io_ren2_uops_0_edge_inst
    //   io_ren2_uops_0_exc_cause io_ren2_uops_0_exception io_ren2_uops_0_flush_on_commit io_ren2_uops_0_fp_single
    //   io_ren2_uops_0_fp_val io_ren2_uops_0_frs3_en io_ren2_uops_0_ftq_idx io_ren2_uops_0_fu_code
    //   io_ren2_uops_0_imm_packed io_ren2_uops_0_inst io_ren2_uops_0_iq_type io_ren2_uops_0_is_amo
    //   io_ren2_uops_0_is_br io_ren2_uops_0_is_fence io_ren2_uops_0_is_fencei io_ren2_uops_0_is_jal
    //   io_ren2_uops_0_is_jalr io_ren2_uops_0_is_rvc io_ren2_uops_0_is_sfb io_ren2_uops_0_is_sys_pc2epc
    //   io_ren2_uops_0_is_unique io_ren2_uops_0_iw_p1_poisoned io_ren2_uops_0_iw_p2_poisoned io_ren2_uops_0_iw_state
    //   io_ren2_uops_0_ldst io_ren2_uops_0_ldst_is_rs1 io_ren2_uops_0_ldst_val io_ren2_uops_0_lrs1
    //   io_ren2_uops_0_lrs1_rtype io_ren2_uops_0_lrs2 io_ren2_uops_0_lrs2_rtype io_ren2_uops_0_lrs3
    //   io_ren2_uops_0_mem_cmd io_ren2_uops_0_mem_signed io_ren2_uops_0_mem_size io_ren2_uops_0_pc_lob
    //   io_ren2_uops_0_pdst io_ren2_uops_0_prs1 io_ren2_uops_0_prs1_busy io_ren2_uops_0_prs2
    //   io_ren2_uops_0_prs2_busy io_ren2_uops_0_rxq_idx io_ren2_uops_0_stale_pdst io_ren2_uops_0_taken
    //   io_ren2_uops_0_uopc io_ren2_uops_0_uses_ldq io_ren2_uops_0_uses_stq io_ren2_uops_0_xcpt_ae_if
    //   io_ren2_uops_0_xcpt_ma_if io_ren2_uops_0_xcpt_pf_if io_ren2_uops_1_bp_debug_if io_ren2_uops_1_bp_xcpt_if
    //   io_ren2_uops_1_br_tag io_ren2_uops_1_bypassable io_ren2_uops_1_csr_addr io_ren2_uops_1_ctrl_br_type
    //   io_ren2_uops_1_ctrl_csr_cmd io_ren2_uops_1_ctrl_fcn_dw io_ren2_uops_1_ctrl_imm_sel
    //   io_ren2_uops_1_ctrl_is_load io_ren2_uops_1_ctrl_is_sta io_ren2_uops_1_ctrl_is_std
    //   io_ren2_uops_1_ctrl_op1_sel io_ren2_uops_1_ctrl_op2_sel io_ren2_uops_1_ctrl_op_fcn io_ren2_uops_1_debug_fsrc
    //   io_ren2_uops_1_debug_inst io_ren2_uops_1_debug_pc io_ren2_uops_1_debug_tsrc io_ren2_uops_1_dst_rtype
    //   io_ren2_uops_1_edge_inst io_ren2_uops_1_exc_cause io_ren2_uops_1_exception io_ren2_uops_1_flush_on_commit
    //   io_ren2_uops_1_fp_single io_ren2_uops_1_fp_val io_ren2_uops_1_frs3_en io_ren2_uops_1_ftq_idx
    //   io_ren2_uops_1_fu_code io_ren2_uops_1_imm_packed io_ren2_uops_1_inst io_ren2_uops_1_iq_type
    //   io_ren2_uops_1_is_amo io_ren2_uops_1_is_br io_ren2_uops_1_is_fence io_ren2_uops_1_is_fencei
    //   io_ren2_uops_1_is_jal io_ren2_uops_1_is_jalr io_ren2_uops_1_is_rvc io_ren2_uops_1_is_sfb
    //   io_ren2_uops_1_is_sys_pc2epc io_ren2_uops_1_is_unique io_ren2_uops_1_iw_p1_poisoned
    //   io_ren2_uops_1_iw_p2_poisoned io_ren2_uops_1_iw_state io_ren2_uops_1_ldst io_ren2_uops_1_ldst_is_rs1
    //   io_ren2_uops_1_ldst_val io_ren2_uops_1_lrs1 io_ren2_uops_1_lrs1_rtype io_ren2_uops_1_lrs2
    //   io_ren2_uops_1_lrs2_rtype io_ren2_uops_1_lrs3 io_ren2_uops_1_mem_cmd io_ren2_uops_1_mem_signed
    //   io_ren2_uops_1_mem_size io_ren2_uops_1_pc_lob io_ren2_uops_1_pdst io_ren2_uops_1_rxq_idx
    //   io_ren2_uops_1_taken io_ren2_uops_1_uopc io_ren2_uops_1_uses_ldq io_ren2_uops_1_uses_stq
    //   io_ren2_uops_1_xcpt_ae_if io_ren2_uops_1_xcpt_ma_if io_ren2_uops_1_xcpt_pf_if io_ren_stalls_0
    //   io_ren_stalls_1
    state_outputs(q, t, out);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   io_ren2_uops_0_br_mask io_ren2_uops_1_br_mask
    //   inputs that become readable at this phase (24):
    //     io_brupdate_b1_resolve_mask io_brupdate_b2_mispredict io_brupdate_b2_uop_br_tag io_com_uops_0_dst_rtype
    //     io_com_uops_0_ldst io_com_uops_0_ldst_val io_com_uops_0_pdst io_com_uops_0_stale_pdst
    //     io_com_uops_1_dst_rtype io_com_uops_1_ldst io_com_uops_1_ldst_val io_com_uops_1_pdst
    //     io_com_uops_1_stale_pdst io_debug_rob_empty io_dec_uops_0_br_mask io_dec_uops_0_br_tag io_rbk_valids_0
    //     io_rbk_valids_1 io_rollback io_wakeups_2_bits_uop_dst_rtype io_wakeups_2_bits_uop_pdst
    //     io_wakeups_4_bits_uop_dst_rtype io_wakeups_4_bits_uop_pdst reset
    out.io_ren2_uops_0_br_mask = q.r_uop[0].br_mask & ~in.io_brupdate_b1_resolve_mask;
    out.io_ren2_uops_1_br_mask = q.r_uop[1].br_mask & ~in.io_brupdate_b1_resolve_mask;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 5 outputs:
    //   io_ren2_uops_1_prs1 io_ren2_uops_1_prs1_busy io_ren2_uops_1_prs2 io_ren2_uops_1_prs2_busy
    //   io_ren2_uops_1_stale_pdst
    //   inputs that become readable at this phase (103):
    //     io_com_valids_0 io_com_valids_1 io_dec_uops_0_bp_debug_if io_dec_uops_0_bp_xcpt_if
    //     io_dec_uops_0_bypassable io_dec_uops_0_debug_fsrc io_dec_uops_0_debug_inst io_dec_uops_0_debug_pc
    //     io_dec_uops_0_dst_rtype io_dec_uops_0_edge_inst io_dec_uops_0_exc_cause io_dec_uops_0_exception
    //     io_dec_uops_0_flush_on_commit io_dec_uops_0_fp_single io_dec_uops_0_fp_val io_dec_uops_0_frs3_en
    //     io_dec_uops_0_ftq_idx io_dec_uops_0_fu_code io_dec_uops_0_imm_packed io_dec_uops_0_inst
    //     io_dec_uops_0_iq_type io_dec_uops_0_is_amo io_dec_uops_0_is_br io_dec_uops_0_is_fence
    //     io_dec_uops_0_is_fencei io_dec_uops_0_is_jal io_dec_uops_0_is_jalr io_dec_uops_0_is_rvc
    //     io_dec_uops_0_is_sfb io_dec_uops_0_is_sys_pc2epc io_dec_uops_0_is_unique io_dec_uops_0_ldst
    //     io_dec_uops_0_ldst_val io_dec_uops_0_lrs1 io_dec_uops_0_lrs1_rtype io_dec_uops_0_lrs2
    //     io_dec_uops_0_lrs2_rtype io_dec_uops_0_lrs3 io_dec_uops_0_mem_cmd io_dec_uops_0_mem_signed
    //     io_dec_uops_0_mem_size io_dec_uops_0_pc_lob io_dec_uops_0_taken io_dec_uops_0_uopc io_dec_uops_0_uses_ldq
    //     io_dec_uops_0_uses_stq io_dec_uops_0_xcpt_ae_if io_dec_uops_0_xcpt_pf_if io_dec_uops_1_bp_debug_if
    //     io_dec_uops_1_bp_xcpt_if io_dec_uops_1_br_tag io_dec_uops_1_bypassable io_dec_uops_1_debug_fsrc
    //     io_dec_uops_1_debug_inst io_dec_uops_1_debug_pc io_dec_uops_1_dst_rtype io_dec_uops_1_edge_inst
    //     io_dec_uops_1_exc_cause io_dec_uops_1_exception io_dec_uops_1_flush_on_commit io_dec_uops_1_fp_single
    //     io_dec_uops_1_fp_val io_dec_uops_1_frs3_en io_dec_uops_1_ftq_idx io_dec_uops_1_fu_code
    //     io_dec_uops_1_imm_packed io_dec_uops_1_inst io_dec_uops_1_iq_type io_dec_uops_1_is_amo io_dec_uops_1_is_br
    //     io_dec_uops_1_is_fence io_dec_uops_1_is_fencei io_dec_uops_1_is_jal io_dec_uops_1_is_jalr
    //     io_dec_uops_1_is_rvc io_dec_uops_1_is_sfb io_dec_uops_1_is_sys_pc2epc io_dec_uops_1_is_unique
    //     io_dec_uops_1_ldst io_dec_uops_1_ldst_val io_dec_uops_1_lrs1 io_dec_uops_1_lrs1_rtype io_dec_uops_1_lrs2
    //     io_dec_uops_1_lrs2_rtype io_dec_uops_1_lrs3 io_dec_uops_1_mem_cmd io_dec_uops_1_mem_signed
    //     io_dec_uops_1_mem_size io_dec_uops_1_pc_lob io_dec_uops_1_taken io_dec_uops_1_uopc io_dec_uops_1_uses_ldq
    //     io_dec_uops_1_uses_stq io_dec_uops_1_xcpt_ae_if io_dec_uops_1_xcpt_pf_if io_dis_fire_0 io_kill
    //     io_wakeups_1_bits_uop_dst_rtype io_wakeups_1_bits_uop_pdst io_wakeups_2_valid
    //     io_wakeups_3_bits_uop_dst_rtype io_wakeups_3_bits_uop_pdst io_wakeups_4_valid
    const auto& older = q.r_uop[0];
    const auto& younger = q.r_uop[1];
    t.ren2_alloc_req_0 = in.io_dis_fire_0 && int_destination(older);
    const bool rs1 = t.ren2_alloc_req_0 && bypass_hit(older, younger.lrs1);
    const bool rs2 = t.ren2_alloc_req_0 && bypass_hit(older, younger.lrs2);
    const bool dst = t.ren2_alloc_req_0 && bypass_hit(older, younger.ldst);
    out.io_ren2_uops_1_prs1 = rs1 ? t.ren2_pdst[0] : younger.prs1;
    out.io_ren2_uops_1_prs2 = rs2 ? t.ren2_pdst[0] : younger.prs2;
    out.io_ren2_uops_1_prs1_busy = rs1 || t.busy_resps[1].prs1;
    out.io_ren2_uops_1_prs2_busy = rs2 || t.busy_resps[1].prs2;
    out.io_ren2_uops_1_stale_pdst = dst ? t.ren2_pdst[0] : younger.stale_pdst;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const SlotMask dis_fire = in.io_dis_fire_0 | (in.io_dis_fire_1 << 1);
    const auto dispatch = dispatch_reqs(q, t, dis_fire);
    const auto commit = commit_reqs(in, q, t, dispatch.alloc_reqs);
    const auto tag = in.io_brupdate_b2_uop_br_tag;
    const unsigned repair_tag = tag < maxBrCount ? tag : 0;
    pipeline_registers(in, q, t, dis_fire, dispatch.alloc_reqs, d);
    update_maptable(in, q, dispatch, commit, repair_tag, d);
    update_freelist(in, q, dispatch, commit, repair_tag, d);
    update_busytable(in, q, t, dispatch.alloc_reqs, d);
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
