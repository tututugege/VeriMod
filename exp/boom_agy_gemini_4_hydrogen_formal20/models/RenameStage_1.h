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
      static constexpr unsigned kPlWidth = boom_cfg::kDecodeWidth;
      static constexpr unsigned kNumPregs = boom_cfg::kNumFpPhysRegisters;
      static constexpr unsigned kNumLregs = 32;
      static constexpr unsigned kMaxBrCount = boom_cfg::kMaxBrCount;
      using PregMaskT = boom_cfg::uint_for_t<kNumPregs>;

      struct MapSnap {
        uint8_t m[kNumLregs]{};
      };

      // RenameStage_1 pipeline registers (rename-stage.scala:111-129)
      llmcpp::DArr<boom::MicroOp, kPlWidth> r_uop{};

      // RenameMapTable_1 state (rename-maptable.scala:68-69)
      llmcpp::DArr<uint8_t, kNumLregs> map_table{};
      llmcpp::DArr<MapSnap, kMaxBrCount> br_snapshots{};

      // RenameFreeList_1 state (rename-freelist.scala:45-46, 70-71)
      PregMaskT free_list = 0;
      llmcpp::DArr<PregMaskT, kMaxBrCount> br_alloc_lists{};
      llmcpp::DArr<uint8_t, kPlWidth> fl_r_sel{};
      uint8_t fl_r_valid = 0;   // bitmask of r_valid[0..kPlWidth-1]

      // RenameBusyTable_1 state (rename-busytable.scala:45)
      PregMaskT busy_table = 0;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      static constexpr unsigned kPlWidth = boom_cfg::kDecodeWidth;
      uint8_t ren2_pdst[kPlWidth]{};
      bool ren2_uop1_prs1_busy_raw = false;
      bool ren2_uop1_prs2_busy_raw = false;
      bool ren2_uop1_prs3_busy_raw = false;
      bool alloc_req_0 = false;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models boom.v3.exu.RenameStage (float=true) with RenameMapTable, RenameFreeList, RenameBusyTable:
    //   ph_state: stalls, ren2_uops[0] (pdst, prs*, prs*_busy, stale_pdst), ren2_uops[1].pdst.
    //   ph_0:     ren2_uops[1] (prs*, prs*_busy, stale_pdst) with intra-cycle slot-0->slot-1 bypass.
    //   ph_next:  updates pipeline regs, maptable + snapshots, freelist + br_alloc_lists, busytable.
    static constexpr unsigned kPlWidth = boom_cfg::kDecodeWidth;
    static constexpr unsigned kNumPregs = boom_cfg::kNumFpPhysRegisters;
    static constexpr unsigned kNumLregs = 32;
    static constexpr unsigned kMaxBrCount = boom_cfg::kMaxBrCount;
    static constexpr unsigned kPregSz = chisel::log2ceil(kNumPregs);
    static constexpr uint64_t kPregMask = chisel::low_mask(kPregSz);
    static constexpr uint64_t kAllPregsMask = chisel::low_mask(kNumPregs);
    static constexpr unsigned kRtype = boom::RT_FLT;
    using PregMaskT = boom_cfg::uint_for_t<kNumPregs>;

    // rename-busytable.scala:56-62: safe busy bit lookup (guard against 7-bit prs >= 64)
    LLMCPP_HELPER bool read_busy(PregMaskT busy_tbl, uint8_t prs) {
      return (prs < kNumPregs) && chisel::bit(busy_tbl, prs);
    }

    // rename-stage.scala:186-219: BypassAllocations for a single uop against older ren2 uops
    LLMCPP_HELPER uint8_t bypass_preg(uint8_t lreg, uint8_t base_preg,
                                      const Q& q, const uint8_t ren2_pdst[kPlWidth],
                                      const bool alloc_req[kPlWidth], bool& hit) {
      if (alloc_req[1] && q.r_uop[1].ldst == lreg) {
        hit = true;
        return ren2_pdst[1];
      }
      if (alloc_req[0] && q.r_uop[0].ldst == lreg) {
        hit = true;
        return ren2_pdst[0];
      }
      hit = false;
      return base_preg;
    }

    // rename-stage.scala:111-129: update r_uop[w] from dec_uops / hold + bypass
    template <class InT>
    LLMCPP_HELPER void update_ren2_uop(unsigned w, const InT& in, const Q& q,
                                       const uint8_t ren2_pdst[kPlWidth],
                                       const bool alloc_req[kPlWidth], bool hold, D& d) {
      const auto& cur = q.r_uop[w];
      const uint8_t next_ldst = hold ? cur.ldst : (w == 0 ? in.io_dec_uops_0_ldst : in.io_dec_uops_1_ldst);
      const uint8_t next_lrs1 = hold ? cur.lrs1 : (w == 0 ? in.io_dec_uops_0_lrs1 : in.io_dec_uops_1_lrs1);
      const uint8_t next_lrs2 = hold ? cur.lrs2 : (w == 0 ? in.io_dec_uops_0_lrs2 : in.io_dec_uops_1_lrs2);
      const uint8_t next_lrs3 = hold ? cur.lrs3 : (w == 0 ? in.io_dec_uops_0_lrs3 : in.io_dec_uops_1_lrs3);

      bool hit1 = false, hit2 = false, hit3 = false, hitd = false;
      const uint8_t map1 = q.map_table[next_lrs1 & (kNumLregs - 1)];
      const uint8_t map2 = q.map_table[next_lrs2 & (kNumLregs - 1)];
      const uint8_t map3 = q.map_table[next_lrs3 & (kNumLregs - 1)];
      const uint8_t mapd = q.map_table[next_ldst & (kNumLregs - 1)];

      const uint8_t prs1 = bypass_preg(next_lrs1, hold ? cur.prs1 : map1, q, ren2_pdst, alloc_req, hit1);
      const uint8_t prs2 = bypass_preg(next_lrs2, hold ? cur.prs2 : map2, q, ren2_pdst, alloc_req, hit2);
      const uint8_t prs3 = bypass_preg(next_lrs3, hold ? cur.prs3 : map3, q, ren2_pdst, alloc_req, hit3);
      const uint8_t stale = bypass_preg(next_ldst, hold ? cur.stale_pdst : mapd, q, ren2_pdst, alloc_req, hitd);

      if (!hold || hit1 || hit2 || hit3 || hitd) {
        d.r_uop.update(w, [&](auto& u) {
          if (!hold) {
            if (w == 0) RenameStage_1_io::load_io_dec_uops_0(in, u);
            else RenameStage_1_io::load_io_dec_uops_1(in, u);
          }
          u.prs1 = prs1;
          u.prs2 = prs2;
          u.prs3 = prs3;
          u.stale_pdst = stale;
        });
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 11 outputs:
    //   io_ren2_uops_0_pdst io_ren2_uops_0_prs1 io_ren2_uops_0_prs1_busy io_ren2_uops_0_prs2
    //   io_ren2_uops_0_prs2_busy io_ren2_uops_0_prs3 io_ren2_uops_0_prs3_busy io_ren2_uops_0_stale_pdst
    //   io_ren2_uops_1_pdst io_ren_stalls_0 io_ren_stalls_1
    const auto& u0 = q.r_uop[0];
    const auto& u1 = q.r_uop[1];
    const uint8_t pdst0 = q.fl_r_sel[0];
    const uint8_t pdst1 = q.fl_r_sel[1];
    t.ren2_pdst[0] = pdst0;
    t.ren2_pdst[1] = pdst1;

    // rename-stage.scala:305, 340: stalls & pdst (float=true -> pdst = preg)
    out.io_ren_stalls_0 = (u0.dst_rtype == kRtype) && !chisel::bit(q.fl_r_valid, 0);
    out.io_ren_stalls_1 = (u1.dst_rtype == kRtype) && !chisel::bit(q.fl_r_valid, 1);

    out.io_ren2_uops_0_pdst = pdst0;
    out.io_ren2_uops_0_prs1 = u0.prs1;
    out.io_ren2_uops_0_prs2 = u0.prs2;
    out.io_ren2_uops_0_prs3 = u0.prs3;
    out.io_ren2_uops_0_stale_pdst = u0.stale_pdst;
    out.io_ren2_uops_0_prs1_busy = (u0.lrs1_rtype == kRtype) && read_busy(q.busy_table, u0.prs1);
    out.io_ren2_uops_0_prs2_busy = (u0.lrs2_rtype == kRtype) && read_busy(q.busy_table, u0.prs2);
    out.io_ren2_uops_0_prs3_busy = u0.frs3_en && read_busy(q.busy_table, u0.prs3);

    out.io_ren2_uops_1_pdst = pdst1;
    t.ren2_uop1_prs1_busy_raw = read_busy(q.busy_table, u1.prs1);
    t.ren2_uop1_prs2_busy_raw = read_busy(q.busy_table, u1.prs2);
    t.ren2_uop1_prs3_busy_raw = read_busy(q.busy_table, u1.prs3);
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
    const auto& u0 = q.r_uop[0];
    const auto& u1 = q.r_uop[1];
    const bool alloc_req_0 = u0.ldst_val && (u0.dst_rtype == kRtype) && in.io_dis_fire_0;
    t.alloc_req_0 = alloc_req_0;

    // rename-stage.scala:342-345: BypassAllocations for slot 1 from slot 0
    const bool byp_rs1 = alloc_req_0 && (u0.ldst == u1.lrs1);
    const bool byp_rs2 = alloc_req_0 && (u0.ldst == u1.lrs2);
    const bool byp_rs3 = alloc_req_0 && (u0.ldst == u1.lrs3);
    const bool byp_dst = alloc_req_0 && (u0.ldst == u1.ldst);

    const uint8_t pdst0 = t.ren2_pdst[0];
    out.io_ren2_uops_1_prs1 = byp_rs1 ? pdst0 : u1.prs1;
    out.io_ren2_uops_1_prs2 = byp_rs2 ? pdst0 : u1.prs2;
    out.io_ren2_uops_1_prs3 = byp_rs3 ? pdst0 : u1.prs3;
    out.io_ren2_uops_1_stale_pdst = byp_dst ? pdst0 : u1.stale_pdst;
    out.io_ren2_uops_1_prs1_busy = ((u1.lrs1_rtype == kRtype) && t.ren2_uop1_prs1_busy_raw) || byp_rs1;
    out.io_ren2_uops_1_prs2_busy = ((u1.lrs2_rtype == kRtype) && t.ren2_uop1_prs2_busy_raw) || byp_rs2;
    out.io_ren2_uops_1_prs3_busy = (u1.frs3_en && t.ren2_uop1_prs3_busy_raw) || byp_rs3;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const auto& u0 = q.r_uop[0];
    const auto& u1 = q.r_uop[1];
    const bool alloc_req[kPlWidth] = {
      t.alloc_req_0,
      u1.ldst_val && (u1.dst_rtype == kRtype) && in.io_dis_fire_1
    };
    const bool ren2_br_valid[kPlWidth] = {
      in.io_dis_fire_0 && ((u0.is_br && !u0.is_sfb) || u0.is_jalr),
      in.io_dis_fire_1 && ((u1.is_br && !u1.is_sfb) || u1.is_jalr)
    };
    const bool rbk_valid[kPlWidth] = {
      in.io_com_uops_0_ldst_val && (in.io_com_uops_0_dst_rtype == kRtype) && in.io_rbk_valids_0,
      in.io_com_uops_1_ldst_val && (in.io_com_uops_1_dst_rtype == kRtype) && in.io_rbk_valids_1
    };
    const bool com_valid[kPlWidth] = {
      in.io_com_uops_0_ldst_val && (in.io_com_uops_0_dst_rtype == kRtype) && in.io_com_valids_0,
      in.io_com_uops_1_ldst_val && (in.io_com_uops_1_dst_rtype == kRtype) && in.io_com_valids_1
    };

    // 1) RenameStage_1 pipeline registers (rename-stage.scala:111-129)
    const bool hold = in.io_kill || !in.io_dis_ready;
    update_ren2_uop(0, in, q, t.ren2_pdst, alloc_req, hold, d);
    update_ren2_uop(1, in, q, t.ren2_pdst, alloc_req, hold, d);

    // 2) RenameMapTable_1 (rename-maptable.scala:71-101)
    const uint8_t remap_ldst[kPlWidth] = {
      in.io_rollback ? in.io_com_uops_1_ldst : u0.ldst,
      in.io_rollback ? in.io_com_uops_0_ldst : u1.ldst
    };
    const uint8_t rpd0 = (in.io_rollback ? in.io_com_uops_1_stale_pdst : t.ren2_pdst[0]) & kPregMask;
    const uint8_t rpd1 = (in.io_rollback ? in.io_com_uops_0_stale_pdst : t.ren2_pdst[1]) & kPregMask;
    const uint8_t remap_pdst[kPlWidth] = { rpd0, rpd1 };
    const bool remap_valid[kPlWidth] = {
      alloc_req[0] || rbk_valid[1],
      alloc_req[1] || rbk_valid[0]
    };

    // Capture branch snapshots from remap_table(1) and remap_table(2) (outside reset in SV)
    if (ren2_br_valid[0] && u0.br_tag < kMaxBrCount) {
      Q::MapSnap snap{};
      for (unsigned i = 0; i < kNumLregs; ++i) snap.m[i] = q.map_table[i];
      if (remap_valid[0] && remap_ldst[0] < kNumLregs) snap.m[remap_ldst[0]] = remap_pdst[0];
      d.br_snapshots.set(u0.br_tag, snap);
    }
    if (ren2_br_valid[1] && u1.br_tag < kMaxBrCount) {
      Q::MapSnap snap{};
      for (unsigned i = 0; i < kNumLregs; ++i) snap.m[i] = q.map_table[i];
      if (remap_valid[0] && remap_ldst[0] < kNumLregs) snap.m[remap_ldst[0]] = remap_pdst[0];
      if (remap_valid[1] && remap_ldst[1] < kNumLregs) snap.m[remap_ldst[1]] = remap_pdst[1];
      d.br_snapshots.set(u1.br_tag, snap);
    }

    const uint8_t b2_br_tag = (in.io_brupdate_b2_uop_br_tag < kMaxBrCount) ? in.io_brupdate_b2_uop_br_tag : 0;
    if (in.reset) {
      for (unsigned i = 0; i < kNumLregs; ++i) {
        if (q.map_table[i] != 0) d.map_table.at(i) = 0;
      }
    } else if (in.io_brupdate_b2_mispredict) {
      const auto& snap = q.br_snapshots[b2_br_tag];
      for (unsigned i = 0; i < kNumLregs; ++i) {
        if (q.map_table[i] != snap.m[i]) d.map_table.at(i) = snap.m[i];
      }
    } else {
      if (remap_valid[0] && remap_ldst[0] < kNumLregs) d.map_table.set(remap_ldst[0], remap_pdst[0]);
      if (remap_valid[1] && remap_ldst[1] < kNumLregs) d.map_table.set(remap_ldst[1], remap_pdst[1]);
    }

    // 3) RenameFreeList_1 (rename-freelist.scala:48-82)
    const PregMaskT sels_0 = chisel::PriorityEncoderOH<kNumPregs>(q.free_list);
    const PregMaskT sels_1 = chisel::PriorityEncoderOH<kNumPregs>(q.free_list & ~sels_0);
    const bool can_sel_0 = (sels_0 != 0);
    const bool can_sel_1 = (sels_1 != 0);
    const bool rv0 = chisel::bit(q.fl_r_valid, 0);
    const bool rv1 = chisel::bit(q.fl_r_valid, 1);
    const bool sel_fire_0 = (!rv0 || alloc_req[0]) && can_sel_0;
    const bool sel_fire_1 = (!rv1 || alloc_req[1]) && can_sel_1;

    const PregMaskT alloc_0_oh = chisel::UIntToOH<kNumPregs>(t.ren2_pdst[0]);
    const PregMaskT alloc_1_oh = chisel::UIntToOH<kNumPregs>(t.ren2_pdst[1]);
    const PregMaskT alloc_masks_0 = (alloc_req[0] ? alloc_0_oh : 0) | (alloc_req[1] ? alloc_1_oh : 0);
    const PregMaskT alloc_masks_1 = alloc_req[1] ? alloc_1_oh : 0;
    const PregMaskT br_deallocs = in.io_brupdate_b2_mispredict ? q.br_alloc_lists[b2_br_tag] : 0;

    for (unsigned i = 0; i < kMaxBrCount; ++i) {
      const bool m0 = ren2_br_valid[0] && (u0.br_tag == i);
      const bool m1 = ren2_br_valid[1] && (u1.br_tag == i);
      if (m0 || m1) {
        d.br_alloc_lists.at(i) = m0 ? alloc_masks_1 : 0;
      } else {
        const PregMaskT nxt = (q.br_alloc_lists[i] & ~br_deallocs) | alloc_masks_0;
        if (nxt != q.br_alloc_lists[i]) d.br_alloc_lists.at(i) = nxt;
      }
    }

    if (sel_fire_0) d.fl_r_sel.at(0) = chisel::OHToUInt<kNumPregs>(sels_0);
    if (sel_fire_1) d.fl_r_sel.at(1) = chisel::OHToUInt<kNumPregs>(sels_1);

    if (in.reset) {
      d.free_list = kAllPregsMask & ~1ull;
      d.fl_r_valid = 0;
    } else {
      const bool d0_val = com_valid[0] || rbk_valid[0];
      const bool d1_val = com_valid[1] || rbk_valid[1];
      const uint8_t d0_bits = (in.io_rollback ? in.io_com_uops_0_pdst : in.io_com_uops_0_stale_pdst) & kPregMask;
      const uint8_t d1_bits = (in.io_rollback ? in.io_com_uops_1_pdst : in.io_com_uops_1_stale_pdst) & kPregMask;
      const PregMaskT dealloc_mask = (d0_val ? chisel::UIntToOH<kNumPregs>(d0_bits) : 0) |
                                     (d1_val ? chisel::UIntToOH<kNumPregs>(d1_bits) : 0) |
                                     br_deallocs;
      const PregMaskT sel_mask = (sel_fire_0 ? sels_0 : 0) | (sel_fire_1 ? sels_1 : 0);
      d.free_list = ((q.free_list & ~sel_mask) | dealloc_mask) & ~1ull;

      const bool next_rv0 = (rv0 && !alloc_req[0]) || can_sel_0;
      const bool next_rv1 = (rv1 && !alloc_req[1]) || can_sel_1;
      d.fl_r_valid = (next_rv0 ? 1u : 0u) | (next_rv1 ? 2u : 0u);
    }

    // 4) RenameBusyTable_1 (rename-busytable.scala:45-53)
    if (in.reset) {
      d.busy_table = 0;
    } else {
      const PregMaskT wb_mask =
        (in.io_wakeups_0_valid ? chisel::UIntToOH<kNumPregs>(in.io_wakeups_0_bits_uop_pdst & kPregMask) : 0) |
        (in.io_wakeups_1_valid ? chisel::UIntToOH<kNumPregs>(in.io_wakeups_1_bits_uop_pdst & kPregMask) : 0);
      d.busy_table = (q.busy_table & ~wb_mask) | alloc_masks_0;
    }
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
