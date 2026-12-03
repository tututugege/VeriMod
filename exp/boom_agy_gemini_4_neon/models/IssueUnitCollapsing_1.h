// IssueUnitCollapsing_1 model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module IssueUnitCollapsing_1, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/IssueUnitCollapsing_1_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/IssueUnitCollapsing_1_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/IssueUnitCollapsing_1_io.h"
struct IssueUnitCollapsing_1 {
  using In = IssueUnitCollapsing_1_In; using Out = IssueUnitCollapsing_1_Out; using Care = IssueUnitCollapsing_1_Care; using Out_S = IssueUnitCollapsing_1_Out_S;
  using In_0 = IssueUnitCollapsing_1_In_0; using Out_0 = IssueUnitCollapsing_1_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> state_v1{};      // IssueSlot.state == s_valid_1
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> state_v2{};      // IssueSlot.state == s_valid_2
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> p1{};            // IssueSlot.p1
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> p2{};            // IssueSlot.p2
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> p3{};            // IssueSlot.p3
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> ppred{};         // IssueSlot.ppred
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> p1_poisoned{};   // IssueSlot.p1_poisoned
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> p2_poisoned{};   // IssueSlot.p2_poisoned
      boom_cfg::uint_for_t<boom_cfg::kDispatchWidth> dis_ready{};                // io_dis_uops_*_ready_REG
      llmcpp::DArr<boom::MicroOp, boom_cfg::kIssueParams_numEntries_0> slot_uop{}; // IssueSlot.slot_uop
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> grant_mask{};    // one-hot granted slot from ph_0
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models IssueUnitCollapsing + IssueUnit + IssueSlot (BoomTile.core.mem_issue_unit).
    // Source: generators/boom/src/main/scala/v3/exu/issue-units/{issue-unit-age-ordered,issue-slot,issue-unit}.scala
    //   ph_state: drives registered io.dis_uops(w).ready from q.dis_ready.
    //   ph_0:     computes slot requests, selects oldest matching slot for issue port 0, drives io.iss_valids/uops.
    //   ph_next:  computes collapsing shift amounts, dispatch ready count, slot shifts/updates, wakeups, and poison.
    static constexpr int kNumEntries = boom_cfg::kIssueParams_numEntries_0;
    static constexpr int kDispatchWidth = boom_cfg::kDispatchWidth;
    static constexpr uint8_t kSInvalid = 0;
    static constexpr uint8_t kSValid1  = 1;
    static constexpr uint8_t kSValid2  = 2;
    using SlotMask = boom_cfg::uint_for_t<kNumEntries>;

    // issue-unit-age-ordered.scala:84-93 NullMicroOp default for non-issuing port
    LLMCPP_HELPER constexpr boom::MicroOp make_null_iss_uop() {
      boom::MicroOp u{};
      u.dst_rtype = boom::RT_X;
      u.lrs1_rtype = boom::RT_X;
      u.lrs2_rtype = boom::RT_X;
      return u;
    }

    // issue-unit.scala: prepare dispatched uop (2-uop STA/AMO state, FP store lrs2_rtype/prs2_busy clearing)
    template <class InT>
    LLMCPP_HELPER void load_dis_uop(const InT& in, int w, boom::MicroOp& u) {
      if (w == 0) IssueUnitCollapsing_1_io::load_io_dis_uops_0_bits(in, u);
      else        IssueUnitCollapsing_1_io::load_io_dis_uops_1_bits(in, u);
      const bool is_sta = (u.uopc == boom::uopSTA);
      const bool is_2uop = (is_sta && u.lrs2_rtype == boom::RT_FIX) || (u.uopc == boom::uopAMO_AG);
      u.iw_state = is_2uop ? kSValid2 : kSValid1;
      if (is_sta && !is_2uop) {
        u.lrs2_rtype = boom::RT_X;
        u.prs2_busy = 0;
      }
    }

    // issue-slot.scala:175-224 wakeup & speculative-load poison update for one slot
    template <class InT>
    LLMCPP_HELPER void update_slot_wakeups(
        const InT& in, uint8_t wk_valid_mask, const uint8_t (&wk_pdst)[5],
        uint8_t prs1, uint8_t prs2, uint8_t prs3,
        uint8_t lrs1_rtype, uint8_t lrs2_rtype,
        bool cur_p1_pois, bool cur_p2_pois,
        bool& np1, bool& np2, bool& np3,
        bool& new_p1_pois, bool& new_p2_pois) {
      if (in.io_ld_miss) {
        if (cur_p1_pois) np1 = false;
        if (cur_p2_pois) np2 = false;
      }
      if (wk_valid_mask) {
        chisel::for_each_set(wk_valid_mask, [&](unsigned p) {
          const uint8_t pdst = wk_pdst[p];
          if (pdst == prs1) np1 = true;
          if (pdst == prs2) np2 = true;
          if (pdst == prs3) np3 = true;
        });
      }
      new_p1_pois = false;
      new_p2_pois = false;
      if (in.io_spec_ld_wakeup_0_valid) {
        const uint8_t sdst = in.io_spec_ld_wakeup_0_bits;
        if (sdst == prs1 && lrs1_rtype == boom::RT_FIX) {
          np1 = true;
          new_p1_pois = true;
        }
        if (sdst == prs2 && lrs2_rtype == boom::RT_FIX) {
          np2 = true;
          new_p2_pois = true;
        }
      }
    }

    // issue-slot.scala:236-283 & issue-unit-age-ordered.scala:83-112 request & age-ordered issue select
    template <class InT, class OutT>
    LLMCPP_HELPER void issue_select(const InT& in, const Q& q, Tmp& t, OutT& out) {
      const SlotMask req_mask = in.io_flush_pipeline
          ? 0u
          : (((q.state_v1 & q.p1 & q.p2 & q.p3) | (q.state_v2 & (q.p1 | q.p2))) & q.ppred);
      const uint16_t fu_type = in.io_fu_types_0;
      if (req_mask && fu_type) {
        SlotMask rem = req_mask;
        while (rem) {
          const unsigned i = chisel::lowest_set(rem);
          rem &= rem - 1u;
          const boom::MicroOp& u = q.slot_uop[i];
          if ((u.fu_code & fu_type) != 0) {
            t.grant_mask = chisel::onehot(i);
            out.io_iss_valids_0 = 1;
            IssueUnitCollapsing_1_io::store_io_iss_uops_0(out, u);
            out.io_iss_uops_0_iw_p1_poisoned = chisel::bit(q.p1_poisoned, i);
            out.io_iss_uops_0_iw_p2_poisoned = chisel::bit(q.p2_poisoned, i);
            if (chisel::bit(q.state_v2, i)) {
              const bool sp1 = chisel::bit(q.p1, i);
              const bool sp2 = chisel::bit(q.p2, i);
              const bool sppred = chisel::bit(q.ppred, i);
              if (!(sp1 && sp2 && sppred)) {
                if (sp1 && sppred) {
                  out.io_iss_uops_0_lrs2_rtype = boom::RT_X;
                } else if (sp2 && sppred) {
                  out.io_iss_uops_0_uopc = boom::uopSTD;
                  out.io_iss_uops_0_lrs1_rtype = boom::RT_X;
                }
              }
            }
            return;
          }
        }
      }
      out.io_iss_valids_0 = 0;
      constexpr boom::MicroOp kNull = make_null_iss_uop();
      IssueUnitCollapsing_1_io::store_io_iss_uops_0(out, kNull);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   io_dis_uops_0_ready io_dis_uops_1_ready
    out.io_dis_uops_0_ready = chisel::bit(q.dis_ready, 0);
    out.io_dis_uops_1_ready = chisel::bit(q.dis_ready, 1);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 70 outputs:
    //   io_iss_uops_0_bp_debug_if io_iss_uops_0_bp_xcpt_if io_iss_uops_0_br_mask io_iss_uops_0_br_tag
    //   io_iss_uops_0_bypassable io_iss_uops_0_csr_addr io_iss_uops_0_debug_fsrc io_iss_uops_0_debug_inst
    //   io_iss_uops_0_debug_pc io_iss_uops_0_debug_tsrc io_iss_uops_0_dst_rtype io_iss_uops_0_edge_inst
    //   io_iss_uops_0_exc_cause io_iss_uops_0_exception io_iss_uops_0_flush_on_commit io_iss_uops_0_fp_single
    //   io_iss_uops_0_fp_val io_iss_uops_0_frs3_en io_iss_uops_0_ftq_idx io_iss_uops_0_fu_code
    //   io_iss_uops_0_imm_packed io_iss_uops_0_inst io_iss_uops_0_iq_type io_iss_uops_0_is_amo io_iss_uops_0_is_br
    //   io_iss_uops_0_is_fence io_iss_uops_0_is_fencei io_iss_uops_0_is_jal io_iss_uops_0_is_jalr
    //   io_iss_uops_0_is_rvc io_iss_uops_0_is_sfb io_iss_uops_0_is_sys_pc2epc io_iss_uops_0_is_unique
    //   io_iss_uops_0_iw_p1_poisoned io_iss_uops_0_iw_p2_poisoned io_iss_uops_0_iw_state io_iss_uops_0_ldq_idx
    //   io_iss_uops_0_ldst io_iss_uops_0_ldst_is_rs1 io_iss_uops_0_ldst_val io_iss_uops_0_lrs1
    //   io_iss_uops_0_lrs1_rtype io_iss_uops_0_lrs2 io_iss_uops_0_lrs2_rtype io_iss_uops_0_lrs3
    //   io_iss_uops_0_mem_cmd io_iss_uops_0_mem_signed io_iss_uops_0_mem_size io_iss_uops_0_pc_lob
    //   io_iss_uops_0_pdst io_iss_uops_0_ppred io_iss_uops_0_ppred_busy io_iss_uops_0_prs1 io_iss_uops_0_prs1_busy
    //   io_iss_uops_0_prs2 io_iss_uops_0_prs2_busy io_iss_uops_0_prs3 io_iss_uops_0_prs3_busy io_iss_uops_0_rob_idx
    //   io_iss_uops_0_rxq_idx io_iss_uops_0_stale_pdst io_iss_uops_0_stq_idx io_iss_uops_0_taken io_iss_uops_0_uopc
    //   io_iss_uops_0_uses_ldq io_iss_uops_0_uses_stq io_iss_uops_0_xcpt_ae_if io_iss_uops_0_xcpt_ma_if
    //   io_iss_uops_0_xcpt_pf_if io_iss_valids_0
    //   inputs that become readable at this phase (9):
    //     io_brupdate_b1_mispredict_mask io_brupdate_b1_resolve_mask io_flush_pipeline io_fu_types_0
    //     io_spec_ld_wakeup_0_bits io_spec_ld_wakeup_0_valid io_wakeup_ports_2_bits_pdst io_wakeup_ports_4_bits_pdst
    //     reset
    issue_select(in, q, t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // issue-unit-age-ordered.scala:34-78 collapsing shifts & dispatch ready (unreset RegNext)
    const SlotMask valid_mask = q.state_v1 | q.state_v2;
    const SlotMask squash_mask = in.io_ld_miss ? (q.p1_poisoned | q.p2_poisoned) : 0u;
    const SlotMask grant_mask = t.grant_mask;
    const SlotMask vacate_mask = grant_mask & (q.state_v1 | (q.state_v2 & q.p1 & q.p2 & q.ppred)) & ~squash_mask;
    const SlotMask slot_wbv_mask = valid_mask & ~vacate_mask;

    const bool dis_valid[kDispatchWidth] = {
      in.io_dis_uops_0_valid != 0,
      in.io_dis_uops_1_valid != 0
    };
    const bool dis_wbv[kDispatchWidth] = {
      dis_valid[0] && !in.io_dis_uops_0_bits_exception && !in.io_dis_uops_0_bits_is_fence && !in.io_dis_uops_0_bits_is_fencei,
      dis_valid[1] && !in.io_dis_uops_1_bits_exception && !in.io_dis_uops_1_bits_is_fence && !in.io_dis_uops_1_bits_is_fencei
    };

    // Saturating count of prior vacants (0..kDispatchWidth) matches SaturatingCounterOH
    uint8_t shamt[kNumEntries + kDispatchWidth];
    shamt[0] = 0;
    uint8_t vac_cnt = 0;
    for (int i = 0; i < kNumEntries + kDispatchWidth - 1; ++i) {
      const bool vacant = (i < kNumEntries) ? !chisel::bit(valid_mask, i) : !dis_valid[i - kNumEntries];
      if (vacant && vac_cnt < kDispatchWidth) ++vac_cnt;
      shamt[i + 1] = vac_cnt;
    }

    // Per-slot incoming source index (-1 if none) and in_uop_valid, plus num_available
    int in_src[kNumEntries];
    SlotMask in_valid_mask = 0;
    SlotMask clear_mask = 0;
    for (int i = 0; i < kNumEntries; ++i) {
      if (shamt[i] != 0) clear_mask |= chisel::onehot(i);
      int src = -1;
      for (int j = kDispatchWidth; j >= 1; --j) {
        if (shamt[i + j] == j) {
          src = i + j;
          break;
        }
      }
      in_src[i] = src;
      if (src >= 0) {
        const bool wbv = (src < kNumEntries) ? chisel::bit(slot_wbv_mask, src) : dis_wbv[src - kNumEntries];
        if (wbv) in_valid_mask |= chisel::onehot(i);
      }
    }

    const SlotMask all_slots = chisel::low_mask(kNumEntries);
    const SlotMask will_be_avail = ((~slot_wbv_mask | clear_mask) & ~in_valid_mask) & all_slots;
    const unsigned num_available = chisel::PopCount<kNumEntries>(will_be_avail);
    boom_cfg::uint_for_t<kDispatchWidth> next_dis_ready = 0;
    for (unsigned w = 0; w < kDispatchWidth; ++w) {
      if (num_available > w) next_dis_ready |= chisel::onehot(w);
    }
    d.dis_ready = next_dis_ready;

    // Reset or pipeline flush invalidates all slots (dead state for invalid slots omitted)
    if (in.reset || in.io_flush_pipeline) {
      d.state_v1 = 0;
      d.state_v2 = 0;
      d.p1 = 0;
      d.p2 = 0;
      d.p3 = 0;
      d.ppred = 0;
      d.p1_poisoned = 0;
      d.p2_poisoned = 0;
      return;
    }

    // Pack active wakeup ports once per cycle
    const uint8_t wk_valid_mask =
      (in.io_wakeup_ports_0_valid ? 1u : 0u) |
      (in.io_wakeup_ports_1_valid ? 2u : 0u) |
      (in.io_wakeup_ports_2_valid ? 4u : 0u) |
      (in.io_wakeup_ports_3_valid ? 8u : 0u) |
      (in.io_wakeup_ports_4_valid ? 16u : 0u);
    const uint8_t wk_pdst[5] = {
      in.io_wakeup_ports_0_bits_pdst,
      in.io_wakeup_ports_1_bits_pdst,
      in.io_wakeup_ports_2_bits_pdst,
      in.io_wakeup_ports_3_bits_pdst,
      in.io_wakeup_ports_4_bits_pdst
    };

    const uint16_t misp_mask = in.io_brupdate_b1_mispredict_mask;
    const uint16_t res_mask = in.io_brupdate_b1_resolve_mask;

    // Only slots that are currently valid or receive a valid incoming uop can become/remain valid
    const SlotMask active_mask = valid_mask | in_valid_mask;
    SlotMask n_v1 = 0, n_v2 = 0, n_p1 = 0, n_p2 = 0, n_p3 = 0, n_ppred = 0, n_p1p = 0, n_p2p = 0;

    chisel::for_each_set(active_mask, [&](unsigned i) {
      const SlotMask bit_i = chisel::onehot(i);
      if (in_valid_mask & bit_i) {
        const int src = in_src[i];
        if (src < kNumEntries) {
          // Shift from slot src (issue-slot.scala:124-156, 257-269)
          const boom::MicroOp& su = q.slot_uop[src];
          if ((misp_mask & su.br_mask) != 0) return;  // killed by branch -> next state invalid

          const bool s_v2 = chisel::bit(q.state_v2, src);
          const bool s_grant = chisel::bit(grant_mask, src);
          const bool s_squash = chisel::bit(squash_mask, src);
          const bool s_split = s_grant && s_v2 && !s_squash;
          const bool s_p1 = chisel::bit(q.p1, src);
          const uint8_t next_st = s_split ? kSValid1 : (s_v2 ? kSValid2 : kSValid1);

          boom::MicroOp& dst = d.slot_uop.at(i);
          dst = su;
          dst.iw_state = next_st;
          if (s_split) {
            if (s_p1) {
              dst.uopc = boom::uopSTD;
              dst.lrs1_rtype = boom::RT_X;
            } else {
              dst.lrs2_rtype = boom::RT_X;
            }
          }
          dst.br_mask = su.br_mask & ~res_mask;
          dst.prs1_busy = !s_p1;
          dst.prs2_busy = !chisel::bit(q.p2, src);
          dst.prs3_busy = !chisel::bit(q.p3, src);
          dst.ppred_busy = !chisel::bit(q.ppred, src);

          bool np1 = s_p1;
          bool np2 = chisel::bit(q.p2, src);
          bool np3 = chisel::bit(q.p3, src);
          const bool nppred = chisel::bit(q.ppred, src);
          bool np1p = false, np2p = false;
          update_slot_wakeups(
              in, wk_valid_mask, wk_pdst,
              dst.prs1, dst.prs2, dst.prs3, dst.lrs1_rtype, dst.lrs2_rtype,
              chisel::bit(q.p1_poisoned, src), chisel::bit(q.p2_poisoned, src),
              np1, np2, np3, np1p, np2p);

          if (next_st == kSValid1) n_v1 |= bit_i;
          else                     n_v2 |= bit_i;
          if (np1)    n_p1 |= bit_i;
          if (np2)    n_p2 |= bit_i;
          if (np3)    n_p3 |= bit_i;
          if (nppred) n_ppred |= bit_i;
          if (np1p)   n_p1p |= bit_i;
          if (np2p)   n_p2p |= bit_i;
        } else {
          // Dispatch from io.dis_uops(src - kNumEntries)
          boom::MicroOp& dst = d.slot_uop.at(i);
          dst = boom::MicroOp{};
          load_dis_uop(in, src - kNumEntries, dst);

          bool np1 = !dst.prs1_busy;
          bool np2 = !dst.prs2_busy;
          bool np3 = true;
          bool np1p = false, np2p = false;
          update_slot_wakeups(
              in, wk_valid_mask, wk_pdst,
              dst.prs1, dst.prs2, dst.prs3, dst.lrs1_rtype, dst.lrs2_rtype,
              false, false,
              np1, np2, np3, np1p, np2p);

          if (dst.iw_state == kSValid1) n_v1 |= bit_i;
          else                          n_v2 |= bit_i;
          if (np1)  n_p1 |= bit_i;
          if (np2)  n_p2 |= bit_i;
          if (np3)  n_p3 |= bit_i;
          n_ppred |= bit_i;
          if (np1p) n_p1p |= bit_i;
          if (np2p) n_p2p |= bit_i;
        }
      } else {
        // Stay in place (currently valid, no incoming shift)
        if ((clear_mask & bit_i) || (vacate_mask & bit_i)) return;
        const boom::MicroOp& su = q.slot_uop[i];
        if ((misp_mask & su.br_mask) != 0) return;

        const bool s_v2 = chisel::bit(q.state_v2, i);
        const bool s_grant = chisel::bit(grant_mask, i);
        const bool s_squash = chisel::bit(squash_mask, i);
        const bool s_split = s_grant && s_v2 && !s_squash;
        const bool s_p1 = chisel::bit(q.p1, i);
        const uint8_t next_st = s_split ? kSValid1 : (s_v2 ? kSValid2 : kSValid1);

        if (s_split) {
          boom::MicroOp& dst = d.slot_uop.at(i);
          if (s_p1) {
            dst.uopc = boom::uopSTD;
            dst.lrs1_rtype = boom::RT_X;
          } else {
            dst.lrs2_rtype = boom::RT_X;
          }
        }
        if ((su.br_mask & res_mask) != 0) {
          d.slot_uop.at(i).br_mask = su.br_mask & ~res_mask;
        }

        bool np1 = s_p1;
        bool np2 = chisel::bit(q.p2, i);
        bool np3 = chisel::bit(q.p3, i);
        const bool nppred = chisel::bit(q.ppred, i);
        bool np1p = false, np2p = false;
        update_slot_wakeups(
            in, wk_valid_mask, wk_pdst,
            su.prs1, su.prs2, su.prs3, su.lrs1_rtype, su.lrs2_rtype,
            chisel::bit(q.p1_poisoned, i), chisel::bit(q.p2_poisoned, i),
            np1, np2, np3, np1p, np2p);

        if (next_st == kSValid1) n_v1 |= bit_i;
        else                     n_v2 |= bit_i;
        if (np1)    n_p1 |= bit_i;
        if (np2)    n_p2 |= bit_i;
        if (np3)    n_p3 |= bit_i;
        if (nppred) n_ppred |= bit_i;
        if (np1p)   n_p1p |= bit_i;
        if (np2p)   n_p2p |= bit_i;
      }
    });

    d.state_v1 = n_v1;
    d.state_v2 = n_v2;
    d.p1 = n_p1;
    d.p2 = n_p2;
    d.p3 = n_p3;
    d.ppred = n_ppred;
    d.p1_poisoned = n_p1p;
    d.p2_poisoned = n_p2p;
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
static_assert(std::is_same_v<IssueUnitCollapsing_1::In, IssueUnitCollapsing_1_In> && std::is_same_v<IssueUnitCollapsing_1::Out, IssueUnitCollapsing_1_Out> && IssueUnitCollapsing_1::kFrameV3, "IssueUnitCollapsing_1: the generated frame was changed");
