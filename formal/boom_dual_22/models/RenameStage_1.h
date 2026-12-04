// RenameStage_1 model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module RenameStage_1, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/RenameStage_1_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "llmcpp_dual.h"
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
      static constexpr int plWidth = boom_cfg::kDecodeWidth;
      static constexpr int numPregs = boom_cfg::kNumFpPhysRegisters;
      static constexpr int maxBrCount = boom_cfg::kMaxBrCount;
      static constexpr int numLregs = 32;  // Architectural FP registers.
      using Preg = boom_cfg::uint_for_t<chisel::log2ceil(numPregs)>;
      using PregMask = boom_cfg::uint_for_t<numPregs>;
      using LaneMask = boom_cfg::uint_for_t<plWidth>;

      // Only the MicroOp fields that survive in this rename subtree.
      struct RenUop {
        uint8_t ldst{}, lrs1{}, lrs2{}, lrs3{}, br_tag{};
        bool ldst_val{}, fp_dst{}, fp_rs1{}, fp_rs2{}, frs3_en{}, allocate_brtag{};
        Preg prs1{}, prs2{}, prs3{}, stale_pdst{};
      };
      llmcpp::DArr<RenUop, plWidth> r_uop;
      struct MtTag {};
      llmcpp::SmallTab<Preg, numLregs, MtTag> map_table;
      struct MapRow { Preg pdst[numLregs]{}; };
      struct SnapTag {};
      llmcpp::SmallTab<MapRow, maxBrCount, SnapTag> br_snapshots;
      struct BalTag {};
      llmcpp::SmallTab<PregMask, maxBrCount, BalTag> br_alloc_lists;
      llmcpp::DArr<Preg, plWidth> r_sel;
      LaneMask r_valid{};  // Free-list reservations, not rename uop valids.
      PregMask free_list{}, busy_table{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::LaneMask ren2_alloc_reqs{};
      Q::PregMask dealloc_mask{}, br_deallocs{}, wb_mask{};
      struct RemapReq {
        unsigned ldst{};
        Q::Preg pdst{};
        bool valid{};
      };
      RemapReq rollback_remaps[Q::plWidth];
      boom::MicroOp ren1_uops[Q::plWidth];
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // AbstractRenameStage, RenameStage, RenameMapTable, RenameFreeList, RenameBusyTable.
    // State reads reservations and lane 0 operands; ph_0 forwards to lane 1 and
    // prepares early inputs. ph_next advances the stage and its three tables.
    using Preg = Q::Preg;
    using PregMask = Q::PregMask;
    using LaneMask = Q::LaneMask;
    using RenUop = Q::RenUop;
    static constexpr int plWidth = Q::plWidth;
    static constexpr int numPregs = Q::numPregs;
    static constexpr int numLregs = Q::numLregs;
    static constexpr int maxBrCount = Q::maxBrCount;
    static constexpr auto pregIndexMask = chisel::low_mask(chisel::log2ceil(numPregs));

    // rename-stage.scala:113 Pipeline registers. The unused r_valid and branch
    // masks are optimized away. Uop payloads still forward on a hold or kill.
    LLMCPP_HELPER void advance_uops(const Q& q, const Tmp& t, D& d,
                                    LaneMask ren2_alloc_reqs, bool load_ren1) {
      if (!load_ren1 && !ren2_alloc_reqs) return;
      for (int lane = 0; lane < plWidth; ++lane) {
        auto& next_uop = d.r_uop.at(lane);
        if (load_ren1) {
          const auto& ren1 = t.ren1_uops[lane];
          next_uop = {ren1.ldst, ren1.lrs1, ren1.lrs2, ren1.lrs3, ren1.br_tag,
                      bool{ren1.ldst_val != 0}, ren1.dst_rtype == boom::RT_FLT,
                      ren1.lrs1_rtype == boom::RT_FLT, ren1.lrs2_rtype == boom::RT_FLT,
                      bool{ren1.frs3_en != 0}, (ren1.is_br && !ren1.is_sfb) || ren1.is_jalr,
                      ren1.prs1, ren1.prs2, ren1.prs3, ren1.stale_pdst};
        }
        // Unlike output bypass, this includes every dispatching lane. A later
        // lane wins if multiple allocations match the same logical register.
        LLMCPP_FOR_EACH_BIT(older, plWidth, ren2_alloc_reqs) {
          bypass_allocations(next_uop, q.r_uop[older].ldst, q.r_sel[older]);
        }
      }
    }

    // rename-stage.scala:174 BypassAllocations, for the stored physical mappings.
    LLMCPP_HELPER void bypass_allocations(RenUop& uop, unsigned ldst, Preg pdst) {
      if (uop.lrs1 == ldst) uop.prs1 = pdst;
      if (uop.lrs2 == ldst) uop.prs2 = pdst;
      if (uop.lrs3 == ldst) uop.prs3 = pdst;
      if (uop.ldst == ldst) uop.stale_pdst = pdst;
    }

    // rename-stage.scala:235 Commit/Rollback and dispatch requests.
    LLMCPP_HELPER bool alloc_req(const RenUop& ren2, bool fire) {
      return ren2.ldst_val && ren2.fp_dst && fire;
    }

    LLMCPP_HELPER void commit_request(const boom::MicroOp& com, bool com_valid,
                                      bool rbk_valid, bool rollback, int lane, Tmp& t) {
      const bool fp_dest = com.ldst_val && com.dst_rtype == boom::RT_FLT;
      const Preg stale_pdst = com.stale_pdst & pregIndexMask;
      t.rollback_remaps[plWidth - 1 - lane] = {com.ldst, stale_pdst, fp_dest && rbk_valid};
      if (fp_dest && (com_valid || rbk_valid)) {
        const unsigned returned = rollback ? com.pdst : com.stale_pdst;
        t.dealloc_mask |= chisel::UIntToOH<numPregs>(returned & pregIndexMask);
      }
    }

    // rename-maptable.scala:111 Map reads use pre-edge state and truncate the
    // logical index. Remaps, by contrast, ignore indices outside the FP file.
    LLMCPP_HELPER void read_map(const Q& q, boom::MicroOp& ren1) {
      const auto lregMask = chisel::low_mask(chisel::log2ceil(numLregs));
      ren1.prs1 = q.map_table[ren1.lrs1 & lregMask];
      ren1.prs2 = q.map_table[ren1.lrs2 & lregMask];
      ren1.prs3 = q.map_table[ren1.lrs3 & lregMask];
      ren1.stale_pdst = q.map_table[ren1.ldst & lregMask];
    }

    // rename-maptable.scala:78 Apply remaps in lane order; snapshot each branch
    // after its own remap, and recover from the *old* snapshot on a mispredict.
    LLMCPP_HELPER void advance_map(const In& in, const Q& q, const Tmp& t, D& d,
                                   LaneMask ren2_alloc_reqs, LaneMask ren2_br_tags) {
      Tmp::RemapReq remaps[plWidth];
      for (int lane = 0; lane < plWidth; ++lane) {
        remaps[lane] = t.rollback_remaps[lane];
        if (!in.io_rollback) {
          remaps[lane].ldst = q.r_uop[lane].ldst;
          remaps[lane].pdst = q.r_sel[lane];
        }
        remaps[lane].valid |= chisel::bit(ren2_alloc_reqs, lane);
        remaps[lane].valid &= remaps[lane].ldst < numLregs;
      }
      LLMCPP_FOR_EACH_BIT(lane, plWidth, ren2_br_tags) {
        const unsigned tag = q.r_uop[lane].br_tag;
        if (tag < maxBrCount) {
          Q::MapRow sn{};
          for (int lreg = 0; lreg < numLregs; ++lreg) sn.pdst[lreg] = q.map_table[lreg];
          for (unsigned older = 0; older <= lane; ++older) {
            const auto& remap = remaps[older];
            if (remap.valid) sn.pdst[remap.ldst] = remap.pdst;
          }
          d.br_snapshots.set(tag, sn);
        }
      }
      if (in.reset || in.io_brupdate_b2_mispredict) {
        const auto sn = q.br_snapshots[recovery_tag(in.io_brupdate_b2_uop_br_tag)];
        for (int lreg = 0; lreg < numLregs; ++lreg) {
          const Preg pdst = in.reset ? 0 : sn.pdst[lreg];
          if (pdst != q.map_table[lreg]) d.map_table.set(lreg, pdst);
        }
      } else {
        for (const auto& remap : remaps) {
          if (remap.valid) d.map_table.set(remap.ldst, remap.pdst);
        }
      }
    }

    // rename-freelist.scala:50 Select from the current free pool, independently
    // of whether an earlier lane replaces its reservation this cycle.
    LLMCPP_HELPER unsigned recovery_tag(unsigned tag) {
      // The elaborated dynamic reads pad unused tag encodings with entry zero.
      return tag < maxBrCount ? tag : 0;
    }

    LLMCPP_HELPER void advance_freelist(const In& in, const Q& q, const Tmp& t, D& d,
                                        LaneMask ren2_alloc_reqs, LaneMask ren2_br_tags,
                                        PregMask alloc_mask) {
      PregMask remaining = q.free_list;
      PregMask sel_mask = 0;
      LaneMask r_valid = 0;
      for (int lane = 0; lane < plWidth; ++lane) {
        const PregMask sel = chisel::PriorityEncoderOH<numPregs>(remaining);
        const bool keep = chisel::bit(q.r_valid, lane) && !chisel::bit(ren2_alloc_reqs, lane);
        remaining &= ~sel;
        if (keep || sel) r_valid |= chisel::onehot(lane);
        if (!keep && sel) {
          d.r_sel.at(lane) = chisel::lowest_set(sel);
          sel_mask |= sel;
        }
      }
      d.r_valid = in.reset ? 0 : r_valid;
      d.free_list = in.reset ? chisel::low_mask(numPregs) & ~chisel::onehot(0)
                             : ((q.free_list & ~sel_mask) | t.dealloc_mask) & ~chisel::onehot(0);

      // A new branch owns only allocations from younger slots. For duplicate
      // tags, the oldest slot's suffix already contains all younger suffixes.
      unsigned new_lists = 0;
      PregMask suffix_allocs = 0;
      for (int lane = plWidth - 1; lane >= 0; --lane) {
        if (chisel::bit(ren2_br_tags, lane)) {
          const unsigned tag = q.r_uop[lane].br_tag;
          d.br_alloc_lists.set(tag, suffix_allocs);
          new_lists |= chisel::onehot(tag);
        }
        if (chisel::bit(ren2_alloc_reqs, lane)) suffix_allocs |= chisel::UIntToOH<numPregs>(q.r_sel[lane]);
      }
      if (alloc_mask || t.br_deallocs) {
        LLMCPP_FOR_EACH_BIT(tag, maxBrCount, chisel::low_mask(maxBrCount) & ~new_lists) {
          const PregMask list = (q.br_alloc_lists[tag] & ~t.br_deallocs) | alloc_mask;
          if (list != q.br_alloc_lists[tag]) d.br_alloc_lists.set(tag, list);
        }
      }
    }

    // rename-busytable.scala:48 Writebacks clear old busy bits before re-busy.
    LLMCPP_HELPER PregMask wakeup_mask(bool valid, unsigned pdst) {
      return valid ? chisel::UIntToOH<numPregs>(pdst & pregIndexMask) : 0;
    }

    LLMCPP_HELPER void advance_busytable(const In& in, const Q& q, const Tmp& t,
                                         D& d, PregMask alloc_mask) {
      const PregMask wb_mask = t.wb_mask | wakeup_mask(in.io_wakeups_0_valid, in.io_wakeups_0_bits_uop_pdst);
      d.busy_table = in.reset ? 0 : (q.busy_table & ~wb_mask) | alloc_mask;
    }

    // rename-stage.scala:310 Busy Table reads the original physical mappings;
    // a matching older allocation overrides the busy result even for non-FP operands.
    LLMCPP_HELPER void read_ren2(const Q& q, int lane, boom::MicroOp& out,
                                bool bypass = false) {
      const auto& uop = q.r_uop[lane];
      const unsigned older_ldst = q.r_uop[0].ldst;
      const bool hit1 = bypass && uop.lrs1 == older_ldst;
      const bool hit2 = bypass && uop.lrs2 == older_ldst;
      const bool hit3 = bypass && uop.lrs3 == older_ldst;
      out.pdst = q.r_sel[lane];
      out.prs1 = hit1 ? q.r_sel[0] : uop.prs1;
      out.prs2 = hit2 ? q.r_sel[0] : uop.prs2;
      out.prs3 = hit3 ? q.r_sel[0] : uop.prs3;
      out.prs1_busy = hit1 || (uop.fp_rs1 && chisel::bit(q.busy_table, uop.prs1));
      out.prs2_busy = hit2 || (uop.fp_rs2 && chisel::bit(q.busy_table, uop.prs2));
      out.prs3_busy = hit3 || (uop.frs3_en && chisel::bit(q.busy_table, uop.prs3));
      out.stale_pdst = bypass && uop.ldst == older_ldst ? q.r_sel[0] : uop.stale_pdst;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 11 outputs:
    //   io_ren2_uops_0_pdst io_ren2_uops_0_prs1 io_ren2_uops_0_prs1_busy io_ren2_uops_0_prs2
    //   io_ren2_uops_0_prs2_busy io_ren2_uops_0_prs3 io_ren2_uops_0_prs3_busy io_ren2_uops_0_stale_pdst
    //   io_ren2_uops_1_pdst io_ren_stalls_0 io_ren_stalls_1
    boom::MicroOp ren2;
    read_ren2(q, 0, ren2);
    RenameStage_1_io::store_io_ren2_uops_0(out, ren2);
    out.io_ren2_uops_1_pdst = q.r_sel[1];
    out.io_ren_stalls_0 = q.r_uop[0].fp_dst && !chisel::bit(q.r_valid, 0);
    out.io_ren_stalls_1 = q.r_uop[1].fp_dst && !chisel::bit(q.r_valid, 1);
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
    t.ren2_alloc_reqs = alloc_req(q.r_uop[0], in.io_dis_fire_0);
    boom::MicroOp ren2;
    read_ren2(q, 1, ren2, t.ren2_alloc_reqs != 0);
    out.io_ren2_uops_1_prs1 = ren2.prs1;
    out.io_ren2_uops_1_prs2 = ren2.prs2;
    out.io_ren2_uops_1_prs3 = ren2.prs3;
    out.io_ren2_uops_1_prs1_busy = ren2.prs1_busy;
    out.io_ren2_uops_1_prs2_busy = ren2.prs2_busy;
    out.io_ren2_uops_1_prs3_busy = ren2.prs3_busy;
    out.io_ren2_uops_1_stale_pdst = ren2.stale_pdst;

    t.br_deallocs = in.io_brupdate_b2_mispredict
        ? q.br_alloc_lists[recovery_tag(in.io_brupdate_b2_uop_br_tag)] : 0;
    t.dealloc_mask = t.br_deallocs;
    boom::MicroOp com;
    RenameStage_1_io::load_io_com_uops_0(in, com);
    commit_request(com, in.io_com_valids_0, in.io_rbk_valids_0, in.io_rollback, 0, t);
    RenameStage_1_io::load_io_com_uops_1(in, com);
    commit_request(com, in.io_com_valids_1, in.io_rbk_valids_1, in.io_rollback, 1, t);
    t.wb_mask = wakeup_mask(in.io_wakeups_1_valid, in.io_wakeups_1_bits_uop_pdst);
    if (!in.io_kill) {
      RenameStage_1_io::load_io_dec_uops_0(in, t.ren1_uops[0]);
      RenameStage_1_io::load_io_dec_uops_1(in, t.ren1_uops[1]);
      for (auto& ren1 : t.ren1_uops) read_map(q, ren1);
    }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    LaneMask ren2_alloc_reqs = t.ren2_alloc_reqs;
    if (alloc_req(q.r_uop[1], in.io_dis_fire_1)) ren2_alloc_reqs |= chisel::onehot(1);
    const bool ren2_fire[plWidth] = {in.io_dis_fire_0 != 0, in.io_dis_fire_1 != 0};
    LaneMask ren2_br_tags = 0;
    for (int lane = 0; lane < plWidth; ++lane) {
      const auto& ren2 = q.r_uop[lane];
      if (ren2_fire[lane] && ren2.allocate_brtag && ren2.br_tag < maxBrCount) {
        ren2_br_tags |= chisel::onehot(lane);
      }
    }
    PregMask alloc_mask = 0;
    LLMCPP_FOR_EACH_BIT(lane, plWidth, ren2_alloc_reqs) {
      alloc_mask |= chisel::UIntToOH<numPregs>(q.r_sel[lane]);
    }
    advance_uops(q, t, d, ren2_alloc_reqs, !in.io_kill && in.io_dis_ready);
    advance_map(in, q, t, d, ren2_alloc_reqs, ren2_br_tags);
    advance_freelist(in, q, t, d, ren2_alloc_reqs, ren2_br_tags, alloc_mask);
    advance_busytable(in, q, t, d, alloc_mask);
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
