// RenameStage_1 model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module RenameStage_1, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/RenameStage_1_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/RenameStage_1_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/RenameStage_1_io.h"
struct RenameStage_1 {
  using In = RenameStage_1_In; using Out = RenameStage_1_Out; using Care = RenameStage_1_Care; using Out_S = RenameStage_1_Out_S;
  using In_0 = RenameStage_1_In_0; using Out_0 = RenameStage_1_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      static constexpr int kPlWidth = boom_cfg::kDecodeWidth;
      static constexpr int kNumPregs = boom_cfg::kNumFpPhysRegisters;
      static constexpr int kPregSz = chisel::log2ceil(kNumPregs);
      static constexpr uint8_t kPregMask = (1u << kPregSz) - 1u;
      static constexpr int kNumLregs = 32;
      static constexpr uint8_t kLregMask = kNumLregs - 1;
      static constexpr int kMaxBrCount = boom_cfg::kMaxBrCount;
      using PregMask = boom_cfg::uint_for_t<kNumPregs>;
      using PlMask = boom_cfg::uint_for_t<kPlWidth>;
      static constexpr PregMask kFreeListReset = chisel::low_mask(kNumPregs) & ~PregMask(1);

      struct RenUop {
        uint8_t is_br, is_jalr, is_sfb, br_tag;
        uint8_t prs1, prs2, prs3, stale_pdst;
        uint8_t ldst, lrs1, lrs2, lrs3;
        uint8_t ldst_val, dst_rtype, lrs1_rtype, lrs2_rtype, frs3_en;
      };
      struct MapSnap {
        uint8_t map[kNumLregs];
      };

      // rename-stage.scala:124 pipeline registers (ren1 -> ren2, unreset)
      llmcpp::DArr<RenUop, kPlWidth> r_uop;
      // rename-maptable.scala:68-69 map table (reset to 0) and branch snapshots (unreset)
      llmcpp::DArr<uint8_t, kNumLregs> map_table;
      llmcpp::DArr<MapSnap, kMaxBrCount> br_snapshots;
      // rename-freelist.scala:49-50, 79-80 freelist (reset to ~1), branch alloc masks, output pipeline regs
      PregMask free_list = 0;
      llmcpp::DArr<PregMask, kMaxBrCount> br_alloc_lists;
      PlMask fl_r_valid = 0;
      llmcpp::DArr<uint8_t, kPlWidth> fl_r_sel;
      // rename-busytable.scala:45 busy table (reset to 0)
      PregMask busy_table = 0;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint8_t uop1_prs1_busy_raw = 0;
      uint8_t uop1_prs2_busy_raw = 0;
      uint8_t uop1_prs3_busy_raw = 0;
      uint8_t uop0_alloc_base = 0;
      uint8_t uop1_alloc_base = 0;
      uint8_t ren2_alloc_req_0 = 0;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models BoomTile.core.fp_rename_stage: RenameStage(float=true) with RenameMapTable, RenameFreeList, RenameBusyTable.
    //   ph_state: stall outputs, ren2 pdst from freelist r_sel, slot-0 ren2 operands & busy bits from q only.
    //   ph_0:     slot-1 intra-cycle BypassAllocations from slot 0 (using io_dis_fire_0).
    //   ph_next:  updates r_uop (with ren2->ren1 bypass), map_table & br_snapshots, freelist & br_alloc_lists, busy_table.
    static constexpr int kPlWidth = Q::kPlWidth;
    static constexpr int kNumPregs = Q::kNumPregs;
    static constexpr uint8_t kPregMask = Q::kPregMask;
    static constexpr int kNumLregs = Q::kNumLregs;
    static constexpr uint8_t kLregMask = Q::kLregMask;
    static constexpr int kMaxBrCount = Q::kMaxBrCount;
    using PregMask = Q::PregMask;
    using PlMask = Q::PlMask;

    // rename-busytable.scala:62-64 bounds-safe read of busy_table(prs)
    LLMCPP_HELPER uint8_t busy_read(PregMask bt, uint8_t prs) {
      return (prs < kNumPregs && chisel::bit(bt, prs)) ? 1u : 0u;
    }

    // rename-stage.scala:172-206 BypassAllocations: youngest allocating ren2 slot whose ldst matches lreg wins
    LLMCPP_HELPER bool bypass_preg(uint8_t lreg, const Q& q, const uint8_t (&alloc_reqs)[kPlWidth], uint8_t& dst) {
      bool hit = false;
      for (int k = 0; k < kPlWidth; ++k) {
        if (alloc_reqs[k] && q.r_uop[k].ldst == lreg) {
          dst = q.fl_r_sel[k];
          hit = true;
        }
      }
      return hit;
    }

    // rename-stage.scala:122-146 pipeline registers r_uop[0..kPlWidth-1] (unreset)
    LLMCPP_HELPER void update_pipeline_uops(const In& in, const Q& q, const uint8_t (&alloc_reqs)[kPlWidth], D& d) {
      const bool hold = in.io_kill || !in.io_dis_ready;
      const bool any_alloc = alloc_reqs[0] || alloc_reqs[1];
      if (hold) {
        if (!any_alloc) return;
        for (int w = 0; w < kPlWidth; ++w) {
          const auto& cur = q.r_uop[w];
          uint8_t p1 = cur.prs1, p2 = cur.prs2, p3 = cur.prs3, st = cur.stale_pdst;
          bool h1 = bypass_preg(cur.lrs1, q, alloc_reqs, p1);
          bool h2 = bypass_preg(cur.lrs2, q, alloc_reqs, p2);
          bool h3 = bypass_preg(cur.lrs3, q, alloc_reqs, p3);
          bool hd = bypass_preg(cur.ldst, q, alloc_reqs, st);
          if (h1 || h2 || h3 || hd) {
            auto& u = d.r_uop.at(w);
            if (h1) u.prs1 = p1;
            if (h2) u.prs2 = p2;
            if (h3) u.prs3 = p3;
            if (hd) u.stale_pdst = st;
          }
        }
        return;
      }

      auto load_slot = [&](int w, uint8_t is_br, uint8_t is_jalr, uint8_t is_sfb, uint8_t br_tag,
                           uint8_t ldst, uint8_t lrs1, uint8_t lrs2, uint8_t lrs3,
                           uint8_t ldst_val, uint8_t dst_rtype, uint8_t lrs1_rtype, uint8_t lrs2_rtype,
                           uint8_t frs3_en) {
        auto& u = d.r_uop.at(w);
        u.is_br = is_br;
        u.is_jalr = is_jalr;
        u.is_sfb = is_sfb;
        u.br_tag = br_tag;
        u.ldst = ldst;
        u.lrs1 = lrs1;
        u.lrs2 = lrs2;
        u.lrs3 = lrs3;
        u.ldst_val = ldst_val;
        u.dst_rtype = dst_rtype;
        u.lrs1_rtype = lrs1_rtype;
        u.lrs2_rtype = lrs2_rtype;
        u.frs3_en = frs3_en;
        // rename-maptable.scala:109-116 map_resps (bypass=false) + rename-stage.scala:140 BypassAllocations
        uint8_t p1 = q.map_table[lrs1 & kLregMask];
        uint8_t p2 = q.map_table[lrs2 & kLregMask];
        uint8_t p3 = q.map_table[lrs3 & kLregMask];
        uint8_t st = q.map_table[ldst & kLregMask];
        if (any_alloc) {
          bypass_preg(lrs1, q, alloc_reqs, p1);
          bypass_preg(lrs2, q, alloc_reqs, p2);
          bypass_preg(lrs3, q, alloc_reqs, p3);
          bypass_preg(ldst, q, alloc_reqs, st);
        }
        u.prs1 = p1;
        u.prs2 = p2;
        u.prs3 = p3;
        u.stale_pdst = st;
      };

      load_slot(0, in.io_dec_uops_0_is_br, in.io_dec_uops_0_is_jalr, in.io_dec_uops_0_is_sfb, in.io_dec_uops_0_br_tag,
                in.io_dec_uops_0_ldst, in.io_dec_uops_0_lrs1, in.io_dec_uops_0_lrs2, in.io_dec_uops_0_lrs3,
                in.io_dec_uops_0_ldst_val, in.io_dec_uops_0_dst_rtype, in.io_dec_uops_0_lrs1_rtype,
                in.io_dec_uops_0_lrs2_rtype, in.io_dec_uops_0_frs3_en);
      load_slot(1, in.io_dec_uops_1_is_br, in.io_dec_uops_1_is_jalr, in.io_dec_uops_1_is_sfb, in.io_dec_uops_1_br_tag,
                in.io_dec_uops_1_ldst, in.io_dec_uops_1_lrs1, in.io_dec_uops_1_lrs2, in.io_dec_uops_1_lrs3,
                in.io_dec_uops_1_ldst_val, in.io_dec_uops_1_dst_rtype, in.io_dec_uops_1_lrs1_rtype,
                in.io_dec_uops_1_lrs2_rtype, in.io_dec_uops_1_frs3_en);
    }

    // rename-maptable.scala:71-106 RenameMapTable next-state (float=true: lreg 0 is remappable)
    LLMCPP_HELPER void update_maptable(const In& in, const Q& q,
                                       const uint8_t (&alloc_reqs)[kPlWidth], const uint8_t (&rbk_valids)[kPlWidth],
                                       const uint8_t (&com_ldst)[kPlWidth], const uint8_t (&com_stale)[kPlWidth],
                                       const uint8_t (&br_valids)[kPlWidth], const uint8_t (&br_tags)[kPlWidth],
                                       D& d) {
      // rename-stage.scala:253-263 rollback iterates io.com_uops.reverse
      uint8_t remap_ldst[kPlWidth];
      uint8_t remap_pdst[kPlWidth];
      uint8_t remap_valid[kPlWidth];
      for (int w = 0; w < kPlWidth; ++w) {
        const int rw = kPlWidth - 1 - w;
        remap_ldst[w] = in.io_rollback ? com_ldst[rw] : q.r_uop[w].ldst;
        remap_pdst[w] = (in.io_rollback ? com_stale[rw] : q.fl_r_sel[w]) & kPregMask;
        remap_valid[w] = (alloc_reqs[w] || rbk_valids[rw]) ? 1u : 0u;
      }

      // rename-maptable.scala:94-98 branch snapshots (unreset; later slot overrides same tag)
      for (int w = 0; w < kPlWidth; ++w) {
        if (br_valids[w] && br_tags[w] < kMaxBrCount) {
          auto& snap = d.br_snapshots.at(br_tags[w]);
          for (int i = 0; i < kNumLregs; ++i) snap.map[i] = q.map_table[i];
          for (int k = 0; k <= w; ++k) {
            if (remap_valid[k] && remap_ldst[k] < kNumLregs) {
              snap.map[remap_ldst[k]] = remap_pdst[k];
            }
          }
        }
      }

      // rename-maptable.scala:100-106 map_table reset / mispredict restore / normal remap
      if (in.reset) {
        for (int i = 0; i < kNumLregs; ++i) {
          if (q.map_table[i] != 0) d.map_table.at(i) = 0;
        }
      } else if (in.io_brupdate_b2_mispredict) {
        const unsigned br_idx = (in.io_brupdate_b2_uop_br_tag < kMaxBrCount) ? in.io_brupdate_b2_uop_br_tag : 0u;
        const auto& snap = q.br_snapshots[br_idx];
        for (int i = 0; i < kNumLregs; ++i) {
          if (q.map_table[i] != snap.map[i]) d.map_table.at(i) = snap.map[i];
        }
      } else {
        for (int w = 0; w < kPlWidth; ++w) {
          if (remap_valid[w] && remap_ldst[w] < kNumLregs) {
            d.map_table.at(remap_ldst[w]) = remap_pdst[w];
          }
        }
      }
    }

    // rename-freelist.scala:52-88 RenameFreeList next-state
    LLMCPP_HELPER void update_freelist(const In& in, const Q& q,
                                       const uint8_t (&alloc_reqs)[kPlWidth],
                                       const uint8_t (&com_valids)[kPlWidth], const uint8_t (&rbk_valids)[kPlWidth],
                                       const uint8_t (&com_pdst)[kPlWidth], const uint8_t (&com_stale)[kPlWidth],
                                       const uint8_t (&br_valids)[kPlWidth], const uint8_t (&br_tags)[kPlWidth],
                                       D& d) {
      // SelectFirstN(free_list, kPlWidth)
      PregMask rem = q.free_list;
      PregMask sels[kPlWidth];
      bool sel_fire[kPlWidth];
      for (int w = 0; w < kPlWidth; ++w) {
        sels[w] = chisel::PriorityEncoderOH<kNumPregs>(rem);
        rem &= ~sels[w];
        sel_fire[w] = (!chisel::bit(q.fl_r_valid, w) || alloc_reqs[w]) && (sels[w] != 0);
      }

      // Allocations seen by branches in each pipeline slot (scanRight)
      PregMask alloc_masks[kPlWidth + 1];
      alloc_masks[kPlWidth] = 0;
      for (int w = kPlWidth - 1; w >= 0; --w) {
        const PregMask a = alloc_reqs[w] ? chisel::UIntToOH<kNumPregs>(q.fl_r_sel[w]) : PregMask(0);
        alloc_masks[w] = alloc_masks[w + 1] | a;
      }

      const unsigned br_idx = (in.io_brupdate_b2_uop_br_tag < kMaxBrCount) ? in.io_brupdate_b2_uop_br_tag : 0u;
      const PregMask br_deallocs = in.io_brupdate_b2_mispredict ? q.br_alloc_lists[br_idx] : PregMask(0);

      // rename-freelist.scala:67-72 br_alloc_lists (unreset)
      const bool any_br = br_valids[0] || br_valids[1];
      if (any_br || br_deallocs != 0 || alloc_masks[0] != 0) {
        for (int i = 0; i < kMaxBrCount; ++i) {
          bool new_list = false;
          PregMask new_val = 0;
          for (int w = 0; w < kPlWidth; ++w) {
            if (br_valids[w] && br_tags[w] == i) {
              new_list = true;
              new_val |= alloc_masks[w + 1];
            }
          }
          const PregMask next_list = new_list ? new_val : ((q.br_alloc_lists[i] & ~br_deallocs) | alloc_masks[0]);
          if (next_list != q.br_alloc_lists[i]) d.br_alloc_lists.at(i) = next_list;
        }
      }

      // rename-freelist.scala:75, 79-83 free_list and r_valid (reset)
      if (in.reset) {
        d.free_list = Q::kFreeListReset;
        d.fl_r_valid = 0;
      } else {
        PregMask sel_mask = 0;
        PlMask next_valid = 0;
        for (int w = 0; w < kPlWidth; ++w) {
          if (sel_fire[w]) sel_mask |= sels[w];
          if ((chisel::bit(q.fl_r_valid, w) && !alloc_reqs[w]) || (sels[w] != 0)) {
            next_valid |= PlMask(1u << w);
          }
        }
        PregMask dealloc_mask = br_deallocs;
        for (int w = 0; w < kPlWidth; ++w) {
          if (com_valids[w] || rbk_valids[w]) {
            const uint8_t preg = (in.io_rollback ? com_pdst[w] : com_stale[w]) & kPregMask;
            dealloc_mask |= chisel::UIntToOH<kNumPregs>(preg);
          }
        }
        d.free_list = ((q.free_list & ~sel_mask) | dealloc_mask) & Q::kFreeListReset;
        d.fl_r_valid = next_valid;
      }

      // rename-freelist.scala:80 r_sel is RegEnable(OHToUInt(sels(w)), sel_fire(w)) (unreset)
      for (int w = 0; w < kPlWidth; ++w) {
        if (sel_fire[w]) {
          d.fl_r_sel.at(w) = chisel::OHToUInt<kNumPregs>(sels[w]);
        }
      }
    }

    // rename-busytable.scala:45-53 RenameBusyTable next-state
    LLMCPP_HELPER void update_busytable(const In& in, const Q& q, const uint8_t (&alloc_reqs)[kPlWidth], D& d) {
      if (in.reset) {
        d.busy_table = 0;
        return;
      }
      PregMask wb_mask = 0;
      if (in.io_wakeups_0_valid) wb_mask |= chisel::UIntToOH<kNumPregs>(in.io_wakeups_0_bits_uop_pdst & kPregMask);
      if (in.io_wakeups_1_valid) wb_mask |= chisel::UIntToOH<kNumPregs>(in.io_wakeups_1_bits_uop_pdst & kPregMask);
      PregMask rebusy_mask = 0;
      for (int w = 0; w < kPlWidth; ++w) {
        if (alloc_reqs[w]) rebusy_mask |= chisel::UIntToOH<kNumPregs>(q.fl_r_sel[w]);
      }
      d.busy_table = (q.busy_table & ~wb_mask) | rebusy_mask;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 11 outputs:
    //   io_ren2_uops_0_pdst io_ren2_uops_0_prs1 io_ren2_uops_0_prs1_busy io_ren2_uops_0_prs2
    //   io_ren2_uops_0_prs2_busy io_ren2_uops_0_prs3 io_ren2_uops_0_prs3_busy io_ren2_uops_0_stale_pdst
    //   io_ren2_uops_1_pdst io_ren_stalls_0 io_ren_stalls_1
    const auto& u0 = q.r_uop[0];
    const auto& u1 = q.r_uop[1];
    const bool u0_fp_dst = (u0.dst_rtype == boom::RT_FLT);
    const bool u1_fp_dst = (u1.dst_rtype == boom::RT_FLT);

    // rename-stage.scala:322 ren_stalls
    out.io_ren_stalls_0 = (u0_fp_dst && !chisel::bit(q.fl_r_valid, 0)) ? 1u : 0u;
    out.io_ren_stalls_1 = (u1_fp_dst && !chisel::bit(q.fl_r_valid, 1)) ? 1u : 0u;

    // rename-stage.scala:291-294 freelist pdst (float=true: pdst = preg)
    out.io_ren2_uops_0_pdst = q.fl_r_sel[0];
    out.io_ren2_uops_1_pdst = q.fl_r_sel[1];

    // rename-stage.scala:307-315, 326 slot 0 has no older ren2 slot to bypass from
    out.io_ren2_uops_0_prs1 = u0.prs1;
    out.io_ren2_uops_0_prs2 = u0.prs2;
    out.io_ren2_uops_0_prs3 = u0.prs3;
    out.io_ren2_uops_0_stale_pdst = u0.stale_pdst;
    out.io_ren2_uops_0_prs1_busy = (u0.lrs1_rtype == boom::RT_FLT && busy_read(q.busy_table, u0.prs1)) ? 1u : 0u;
    out.io_ren2_uops_0_prs2_busy = (u0.lrs2_rtype == boom::RT_FLT && busy_read(q.busy_table, u0.prs2)) ? 1u : 0u;
    out.io_ren2_uops_0_prs3_busy = (u0.frs3_en && busy_read(q.busy_table, u0.prs3)) ? 1u : 0u;

    // Precompute slot-1 raw busy bits and alloc bases for ph_0 / ph_next
    t.uop1_prs1_busy_raw = (u1.lrs1_rtype == boom::RT_FLT && busy_read(q.busy_table, u1.prs1)) ? 1u : 0u;
    t.uop1_prs2_busy_raw = (u1.lrs2_rtype == boom::RT_FLT && busy_read(q.busy_table, u1.prs2)) ? 1u : 0u;
    t.uop1_prs3_busy_raw = (u1.frs3_en && busy_read(q.busy_table, u1.prs3)) ? 1u : 0u;
    t.uop0_alloc_base = (u0.ldst_val && u0_fp_dst) ? 1u : 0u;
    t.uop1_alloc_base = (u1.ldst_val && u1_fp_dst) ? 1u : 0u;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 7 outputs:
    //   io_ren2_uops_1_prs1 io_ren2_uops_1_prs1_busy io_ren2_uops_1_prs2 io_ren2_uops_1_prs2_busy
    //   io_ren2_uops_1_prs3 io_ren2_uops_1_prs3_busy io_ren2_uops_1_stale_pdst
    //   inputs that become readable at this phase (50):
    //     io_brupdate_b2_mispredict io_brupdate_b2_uop_br_tag io_com_uops_0_dst_rtype io_com_uops_0_ldst
    //     io_com_uops_0_ldst_val io_com_uops_0_pdst io_com_uops_0_stale_pdst io_com_uops_1_dst_rtype
    //     io_com_uops_1_ldst io_com_uops_1_ldst_val io_com_uops_1_pdst io_com_uops_1_stale_pdst io_com_valids_0
    //     io_com_valids_1 io_debug_rob_empty io_dec_uops_0_br_tag io_dec_uops_0_dst_rtype io_dec_uops_0_frs3_en
    //     io_dec_uops_0_is_br io_dec_uops_0_is_jalr io_dec_uops_0_is_sfb io_dec_uops_0_ldst io_dec_uops_0_ldst_val
    //     io_dec_uops_0_lrs1 io_dec_uops_0_lrs1_rtype io_dec_uops_0_lrs2 io_dec_uops_0_lrs2_rtype io_dec_uops_0_lrs3
    //     io_dec_uops_1_br_tag io_dec_uops_1_dst_rtype io_dec_uops_1_frs3_en io_dec_uops_1_is_br
    //     io_dec_uops_1_is_jalr io_dec_uops_1_is_sfb io_dec_uops_1_ldst io_dec_uops_1_ldst_val io_dec_uops_1_lrs1
    //     io_dec_uops_1_lrs1_rtype io_dec_uops_1_lrs2 io_dec_uops_1_lrs2_rtype io_dec_uops_1_lrs3 io_dis_fire_0
    //     io_kill io_rbk_valids_0 io_rbk_valids_1 io_rollback io_wakeups_1_bits_uop_dst_rtype
    //     io_wakeups_1_bits_uop_pdst io_wakeups_1_valid reset
    // rename-stage.scala:236, 325 slot-1 BypassAllocations from slot 0
    const uint8_t alloc0 = (t.uop0_alloc_base && in.io_dis_fire_0) ? 1u : 0u;
    t.ren2_alloc_req_0 = alloc0;

    const auto& u0 = q.r_uop[0];
    const auto& u1 = q.r_uop[1];
    const uint8_t p0 = q.fl_r_sel[0];
    const bool hit_rs1 = alloc0 && (u0.ldst == u1.lrs1);
    const bool hit_rs2 = alloc0 && (u0.ldst == u1.lrs2);
    const bool hit_rs3 = alloc0 && (u0.ldst == u1.lrs3);
    const bool hit_dst = alloc0 && (u0.ldst == u1.ldst);

    out.io_ren2_uops_1_prs1 = hit_rs1 ? p0 : u1.prs1;
    out.io_ren2_uops_1_prs2 = hit_rs2 ? p0 : u1.prs2;
    out.io_ren2_uops_1_prs3 = hit_rs3 ? p0 : u1.prs3;
    out.io_ren2_uops_1_stale_pdst = hit_dst ? p0 : u1.stale_pdst;
    out.io_ren2_uops_1_prs1_busy = (t.uop1_prs1_busy_raw || hit_rs1) ? 1u : 0u;
    out.io_ren2_uops_1_prs2_busy = (t.uop1_prs2_busy_raw || hit_rs2) ? 1u : 0u;
    out.io_ren2_uops_1_prs3_busy = (t.uop1_prs3_busy_raw || hit_rs3) ? 1u : 0u;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // rename-stage.scala:235-242 per-slot alloc, branch-tag, commit, and rollback control signals
    const uint8_t alloc_reqs[kPlWidth] = {
      t.ren2_alloc_req_0,
      (t.uop1_alloc_base && in.io_dis_fire_1) ? uint8_t(1) : uint8_t(0)
    };
    const uint8_t br_valids[kPlWidth] = {
      (in.io_dis_fire_0 && ((q.r_uop[0].is_br && !q.r_uop[0].is_sfb) || q.r_uop[0].is_jalr)) ? uint8_t(1) : uint8_t(0),
      (in.io_dis_fire_1 && ((q.r_uop[1].is_br && !q.r_uop[1].is_sfb) || q.r_uop[1].is_jalr)) ? uint8_t(1) : uint8_t(0)
    };
    const uint8_t br_tags[kPlWidth] = { q.r_uop[0].br_tag, q.r_uop[1].br_tag };

    const bool com0_fp = in.io_com_uops_0_ldst_val && (in.io_com_uops_0_dst_rtype == boom::RT_FLT);
    const bool com1_fp = in.io_com_uops_1_ldst_val && (in.io_com_uops_1_dst_rtype == boom::RT_FLT);
    const uint8_t com_valids[kPlWidth] = {
      (com0_fp && in.io_com_valids_0) ? uint8_t(1) : uint8_t(0),
      (com1_fp && in.io_com_valids_1) ? uint8_t(1) : uint8_t(0)
    };
    const uint8_t rbk_valids[kPlWidth] = {
      (com0_fp && in.io_rbk_valids_0) ? uint8_t(1) : uint8_t(0),
      (com1_fp && in.io_rbk_valids_1) ? uint8_t(1) : uint8_t(0)
    };
    const uint8_t com_ldst[kPlWidth] = { in.io_com_uops_0_ldst, in.io_com_uops_1_ldst };
    const uint8_t com_pdst[kPlWidth] = { in.io_com_uops_0_pdst, in.io_com_uops_1_pdst };
    const uint8_t com_stale[kPlWidth] = { in.io_com_uops_0_stale_pdst, in.io_com_uops_1_stale_pdst };

    update_pipeline_uops(in, q, alloc_reqs, d);
    update_maptable(in, q, alloc_reqs, rbk_valids, com_ldst, com_stale, br_valids, br_tags, d);
    update_freelist(in, q, alloc_reqs, com_valids, rbk_valids, com_pdst, com_stale, br_valids, br_tags, d);
    update_busytable(in, q, alloc_reqs, d);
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
static_assert(std::is_same_v<RenameStage_1::In, RenameStage_1_In> && std::is_same_v<RenameStage_1::Out, RenameStage_1_Out> && RenameStage_1::kFrameV3, "RenameStage_1: the generated frame was changed");
