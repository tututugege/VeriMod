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
      // IssueSlot state & ready/poison bits stored as per-slot bitmasks (issue-slot.scala:102-116)
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> state_b0{};
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> state_b1{};
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> p1{};
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> p2{};
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> p3{};
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> ppred{};
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> p1_poisoned{};
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> p2_poisoned{};
      // IssueSlot MicroOp storage (issue-slot.scala:118)
      llmcpp::DArr<boom::MicroOp, boom_cfg::kIssueParams_numEntries_0> slot_uop{};
      // Registered dispatch ready (issue-unit-age-ordered.scala:82)
      uint8_t dis_ready{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> s1_mask{};
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> s2_mask{};
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> valid_mask{};
      boom_cfg::uint_for_t<boom_cfg::kIssueParams_numEntries_0> grant_mask{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models IssueUnitCollapsing (issue-unit-age-ordered.scala) + IssueSlot (issue-slot.scala)
    // for BoomTile.core.mem_issue_unit (IssueParams[0]: 12 slots, issueWidth=1, dispatchWidth=2, 5 wakeup ports).
    // - ph_state: drives registered io.dis_uops(w).ready and unpacks slot state masks.
    // - ph_0: computes slot request mask and selects oldest matching uop for io.iss_valids(0) / io.iss_uops(0).
    // - ph_next: computes compaction shifts, wakeup/spec-ld-wakeup/branch-kill updates, and next slot/ready state.
    static constexpr int kNumIssueSlots = boom_cfg::kIssueParams_numEntries_0;
    static constexpr int kIssueWidth = boom_cfg::kIssueParams_issueWidth_0;
    static constexpr int kDispatchWidth = boom_cfg::kDispatchWidth;
    static constexpr int kNumWakeupPorts = 5;
    static constexpr uint8_t kStateInvalid = 0;
    static constexpr uint8_t kStateValid1 = 1;
    static constexpr uint8_t kStateValid2 = 2;
    using SlotMask = boom_cfg::uint_for_t<kNumIssueSlots>;
    static constexpr SlotMask kZeroMask = 0;

    // issue-slot.scala:253-286 Build io.uop for an issued slot
    LLMCPP_HELPER void build_issued_uop(const Q& q, const Tmp& t, unsigned idx, boom::MicroOp& u) {
      u = q.slot_uop[idx];
      u.iw_p1_poisoned = chisel::bit(q.p1_poisoned, idx);
      u.iw_p2_poisoned = chisel::bit(q.p2_poisoned, idx);
      if (chisel::bit(t.s2_mask, idx)) {
        const bool p1_i = chisel::bit(q.p1, idx);
        const bool p2_i = chisel::bit(q.p2, idx);
        const bool ppred_i = chisel::bit(q.ppred, idx);
        if (p1_i && p2_i && ppred_i) {
          // send out the entire instruction as one uop
        } else if (p1_i && ppred_i) {
          u.lrs2_rtype = boom::RT_X;
        } else if (p2_i && ppred_i) {
          u.uopc = boom::uopSTD;
          u.lrs1_rtype = boom::RT_X;
        }
      }
    }

    // issue-slot.scala:129-277 Populate dst with slots[src].io.out_uop
    LLMCPP_HELPER void build_slot_out_uop(
        const In& in, const Q& q, const Tmp& t, unsigned src,
        SlotMask may_vacate_mask, SlotMask squash_grant_mask,
        SlotMask downgrade_p1_mask, SlotMask downgrade_p2_mask,
        boom::MicroOp& dst) {
      dst = q.slot_uop[src];
      const bool is_killed =
          ((dst.br_mask & in.io_brupdate_b1_mispredict_mask) != 0) || (in.io_flush_pipeline != 0);
      uint8_t next_st = chisel::bit(t.s2_mask, src)
          ? kStateValid2
          : (chisel::bit(t.s1_mask, src) ? kStateValid1 : kStateInvalid);
      if (is_killed) {
        next_st = kStateInvalid;
      } else if (chisel::bit(may_vacate_mask, src)) {
        if (!chisel::bit(squash_grant_mask, src)) {
          next_st = kStateInvalid;
        }
      } else if (chisel::bit(t.grant_mask, src) && chisel::bit(t.s2_mask, src)) {
        if (!chisel::bit(squash_grant_mask, src)) {
          next_st = kStateValid1;
        }
      }
      dst.iw_state = next_st;
      if (chisel::bit(downgrade_p1_mask, src)) {
        dst.uopc = boom::uopSTD;
        dst.lrs1_rtype = boom::RT_X;
      }
      if (chisel::bit(downgrade_p2_mask, src)) {
        dst.lrs2_rtype = boom::RT_X;
      }
      dst.br_mask = dst.br_mask & ~in.io_brupdate_b1_resolve_mask;
      dst.prs1_busy = !chisel::bit(q.p1, src);
      dst.prs2_busy = !chisel::bit(q.p2, src);
      dst.prs3_busy = !chisel::bit(q.p3, src);
      dst.ppred_busy = !chisel::bit(q.ppred, src);
      dst.iw_p1_poisoned = chisel::bit(q.p1_poisoned, src);
      dst.iw_p2_poisoned = chisel::bit(q.p2_poisoned, src);
    }

    // IssueUnit dispatch uop pre-processing (IssueUnitCollapsing_1.sv:1922-1929, 4628-4680)
    LLMCPP_HELPER void load_dis_uop(const In& in, unsigned w, boom::MicroOp& dst) {
      dst = boom::MicroOp{};
      if (w == 0) {
        IssueUnitCollapsing_1_io::load_io_dis_uops_0_bits(in, dst);
      } else {
        IssueUnitCollapsing_1_io::load_io_dis_uops_1_bits(in, dst);
      }
      const bool is_sta = (dst.uopc == boom::uopSTA);
      const bool is_2_uops = (is_sta && dst.lrs2_rtype == boom::RT_FIX) || (dst.uopc == boom::uopAMO_AG);
      const bool clr_lrs2 = is_sta && (dst.lrs2_rtype != boom::RT_FIX);
      dst.iw_state = is_2_uops ? kStateValid2 : kStateValid1;
      if (clr_lrs2) {
        dst.lrs2_rtype = boom::RT_X;
        dst.prs2_busy = 0;
      }
      dst.iw_p1_poisoned = 0;
      dst.iw_p2_poisoned = 0;
      dst.ppred = 0;
      dst.prs3_busy = 0;
      dst.ppred_busy = 0;
    }

    // issue-slot.scala:118 Reset fields of NullMicroOp
    LLMCPP_HELPER void apply_null_uop_reset(boom::MicroOp& u) {
      u.uopc = boom::uopNOP;
      u.pdst = 0;
      u.bypassable = 0;
      u.uses_ldq = 0;
      u.uses_stq = 0;
      u.dst_rtype = boom::RT_X;
      u.fp_val = 0;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   io_dis_uops_0_ready io_dis_uops_1_ready
    t.s1_mask = q.state_b0 & ~q.state_b1;
    t.s2_mask = ~q.state_b0 & q.state_b1;
    t.valid_mask = q.state_b0 | q.state_b1;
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
    // issue-slot.scala:241-250 Request logic
    const SlotMask req_s1 = t.s1_mask & q.p1 & q.p2 & q.p3 & q.ppred;
    const SlotMask req_s2 = t.s2_mask & (q.p1 | q.p2) & q.ppred;
    const SlotMask req_mask = in.io_flush_pipeline ? kZeroMask : (req_s1 | req_s2);

    // issue-unit-age-ordered.scala:88-115 Issue select logic (issueWidth = 1)
    bool granted = false;
    unsigned grant_idx = 0;
    LLMCPP_FOR_EACH_BIT(i, kNumIssueSlots, req_mask) {
      if (!granted && ((q.slot_uop[i].fu_code & in.io_fu_types_0) != 0)) {
        granted = true;
        grant_idx = i;
      }
    }
    t.grant_mask = granted ? chisel::UIntToOH<kNumIssueSlots>(grant_idx) : kZeroMask;
    out.io_iss_valids_0 = granted;
    boom::MicroOp iss_uop{};
    if (granted) {
      build_issued_uop(q, t, grant_idx, iss_uop);
    } else {
      iss_uop.dst_rtype = boom::RT_X;
      iss_uop.lrs1_rtype = boom::RT_X;
      iss_uop.lrs2_rtype = boom::RT_X;
    }
    IssueUnitCollapsing_1_io::store_io_iss_uops_0(out, iss_uop);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // issue-slot.scala:260-262 & 135-152 Per-slot vacate and 2-uop downgrade masks
    const SlotMask squash_grant_mask = in.io_ld_miss ? (q.p1_poisoned | q.p2_poisoned) : kZeroMask;
    const SlotMask may_vacate_mask = t.grant_mask & (t.s1_mask | (t.s2_mask & q.p1 & q.p2 & q.ppred));
    const SlotMask slot_will_be_valid_mask = t.valid_mask & ~(may_vacate_mask & ~squash_grant_mask);
    const SlotMask downgrade_p1_mask = in.io_flush_pipeline
        ? kZeroMask
        : (t.grant_mask & t.s2_mask & ~squash_grant_mask & q.p1 & ~(q.p2 & q.ppred));
    const SlotMask downgrade_p2_mask = in.io_flush_pipeline
        ? kZeroMask
        : (t.grant_mask & t.s2_mask & ~squash_grant_mask & ~q.p1);

    // issue-unit-age-ordered.scala:37-79 Compaction shift amounts & in_uop routing
    const bool dis_valid[kDispatchWidth] = {
        in.io_dis_uops_0_valid != 0,
        in.io_dis_uops_1_valid != 0,
    };
    const bool dis_will_be_valid[kDispatchWidth] = {
        dis_valid[0] && !in.io_dis_uops_0_bits_exception && !in.io_dis_uops_0_bits_is_fence && !in.io_dis_uops_0_bits_is_fencei,
        dis_valid[1] && !in.io_dis_uops_1_bits_exception && !in.io_dis_uops_1_bits_is_fence && !in.io_dis_uops_1_bits_is_fencei,
    };

    uint8_t shamts_oh[kNumIssueSlots + kDispatchWidth] = {};
    for (unsigned i = 1; i < kNumIssueSlots + kDispatchWidth; ++i) {
      const bool prev_vacant = (i - 1 < kNumIssueSlots)
          ? !chisel::bit(t.valid_mask, i - 1)
          : !dis_valid[i - 1 - kNumIssueSlots];
      const uint8_t prev = shamts_oh[i - 1];
      uint8_t next_sh = prev;
      if (prev == 0 && prev_vacant) {
        next_sh = 1;
      } else if (!chisel::bit(prev, kDispatchWidth - 1) && prev_vacant) {
        next_sh = prev << 1;
      }
      shamts_oh[i] = next_sh;
    }

    SlotMask in_uop_valid_mask = 0;
    SlotMask clear_mask = 0;
    uint8_t in_uop_src[kNumIssueSlots] = {};
    for (unsigned i = 0; i < kNumIssueSlots; ++i) {
      if (shamts_oh[i] != 0) {
        clear_mask |= chisel::onehot(i);
      }
      for (unsigned j = 1; j <= kDispatchWidth; ++j) {
        if (shamts_oh[i + j] == (1u << (j - 1))) {
          const unsigned src_idx = i + j;
          const bool src_wbv = (src_idx < kNumIssueSlots)
              ? chisel::bit(slot_will_be_valid_mask, src_idx)
              : dis_will_be_valid[src_idx - kNumIssueSlots];
          if (src_wbv) {
            in_uop_valid_mask |= chisel::onehot(i);
          } else {
            in_uop_valid_mask &= ~chisel::onehot(i);
          }
          in_uop_src[i] = src_idx;
        }
      }
    }

    // issue-unit-age-ordered.scala:77-83 Dispatch ready register (unreset)
    const SlotMask avail_mask = (~slot_will_be_valid_mask | clear_mask) & ~in_uop_valid_mask;
    const unsigned num_available = chisel::PopCount<kNumIssueSlots>(avail_mask);
    uint8_t next_dis_ready = 0;
    for (unsigned w = 0; w < kDispatchWidth; ++w) {
      if (num_available > w) {
        next_dis_ready |= (1u << w);
      }
    }
    if (next_dis_ready != q.dis_ready) {
      d.dis_ready = next_dis_ready;
    }

    // Wakeup port vectors for slot updates
    const uint8_t wk_valid[kNumWakeupPorts] = {
        in.io_wakeup_ports_0_valid,
        in.io_wakeup_ports_1_valid,
        in.io_wakeup_ports_2_valid,
        in.io_wakeup_ports_3_valid,
        in.io_wakeup_ports_4_valid,
    };
    const uint8_t wk_pdst[kNumWakeupPorts] = {
        in.io_wakeup_ports_0_bits_pdst,
        in.io_wakeup_ports_1_bits_pdst,
        in.io_wakeup_ports_2_bits_pdst,
        in.io_wakeup_ports_3_bits_pdst,
        in.io_wakeup_ports_4_bits_pdst,
    };

    SlotMask next_state_b0 = 0;
    SlotMask next_state_b1 = 0;
    SlotMask next_p1 = 0;
    SlotMask next_p2 = 0;
    SlotMask next_p3 = 0;
    SlotMask next_ppred = 0;
    SlotMask next_p1_poisoned = 0;
    SlotMask next_p2_poisoned = 0;

    for (unsigned i = 0; i < kNumIssueSlots; ++i) {
      const bool in_v = chisel::bit(in_uop_valid_mask, i);
      const SlotMask bit_i = chisel::onehot(i);
      const uint8_t cur_state = chisel::bit(t.s2_mask, i)
          ? kStateValid2
          : (chisel::bit(t.s1_mask, i) ? kStateValid1 : kStateInvalid);

      uint8_t next_prs1 = q.slot_uop[i].prs1;
      uint8_t next_prs2 = q.slot_uop[i].prs2;
      uint8_t next_prs3 = q.slot_uop[i].prs3;
      uint8_t next_lrs1_rtype = q.slot_uop[i].lrs1_rtype;
      uint8_t next_lrs2_rtype = q.slot_uop[i].lrs2_rtype;
      bool in_p1_b = false;
      bool in_p2_b = false;
      bool in_p3_b = false;
      bool in_ppred_b = false;
      bool next_p1_pois = chisel::bit(q.p1_poisoned, i);
      bool next_p2_pois = chisel::bit(q.p2_poisoned, i);
      uint8_t in_iw_state = kStateInvalid;

      if (in_v) {
        const unsigned src = in_uop_src[i];
        d.slot_uop.update(i, [&](boom::MicroOp& dst) {
          if (src < kNumIssueSlots) {
            build_slot_out_uop(
                in, q, t, src, may_vacate_mask, squash_grant_mask,
                downgrade_p1_mask, downgrade_p2_mask, dst);
          } else {
            load_dis_uop(in, src - kNumIssueSlots, dst);
          }
          if (in.reset) {
            apply_null_uop_reset(dst);
          } else {
            next_prs1 = dst.prs1;
            next_prs2 = dst.prs2;
            next_prs3 = dst.prs3;
            next_lrs1_rtype = dst.lrs1_rtype;
            next_lrs2_rtype = dst.lrs2_rtype;
            in_p1_b = (dst.prs1_busy != 0);
            in_p2_b = (dst.prs2_busy != 0);
            in_p3_b = (dst.prs3_busy != 0);
            in_ppred_b = (dst.ppred_busy != 0);
            next_p1_pois = (dst.iw_p1_poisoned != 0);
            next_p2_pois = (dst.iw_p2_poisoned != 0);
            in_iw_state = dst.iw_state;
          }
        });
      } else {
        const bool dg1 = chisel::bit(downgrade_p1_mask, i);
        const bool dg2 = chisel::bit(downgrade_p2_mask, i);
        const uint16_t new_br_mask = q.slot_uop[i].br_mask & ~in.io_brupdate_b1_resolve_mask;
        if (in.reset) {
          const boom::MicroOp& cur = q.slot_uop[i];
          const bool need_reset_fields =
              (cur.uopc != boom::uopNOP) || (cur.pdst != 0) || (cur.bypassable != 0) ||
              (cur.uses_ldq != 0) || (cur.uses_stq != 0) || (cur.dst_rtype != boom::RT_X) ||
              (cur.fp_val != 0);
          if (need_reset_fields || dg1 || dg2 || (new_br_mask != cur.br_mask)) {
            d.slot_uop.update(i, [&](boom::MicroOp& dst) {
              apply_null_uop_reset(dst);
              if (dg1) dst.lrs1_rtype = boom::RT_X;
              if (dg2) dst.lrs2_rtype = boom::RT_X;
              dst.br_mask = new_br_mask;
            });
          }
        } else if (dg1 || dg2 || (new_br_mask != q.slot_uop[i].br_mask)) {
          d.slot_uop.update(i, [&](boom::MicroOp& dst) {
            if (dg1) {
              dst.uopc = boom::uopSTD;
              dst.lrs1_rtype = boom::RT_X;
            }
            if (dg2) {
              dst.lrs2_rtype = boom::RT_X;
            }
            dst.br_mask = new_br_mask;
          });
        }
      }

      if (!in.reset) {

        const bool spec_ld_p1 = (in.io_spec_ld_wakeup_0_valid != 0) &&
            (in.io_spec_ld_wakeup_0_bits == next_prs1) && (next_lrs1_rtype == boom::RT_FIX);
        const bool spec_ld_p2 = (in.io_spec_ld_wakeup_0_valid != 0) &&
            (in.io_spec_ld_wakeup_0_bits == next_prs2) && (next_lrs2_rtype == boom::RT_FIX);
        bool wk_p1 = false;
        bool wk_p2 = false;
        bool wk_p3 = false;
        for (unsigned w = 0; w < kNumWakeupPorts; ++w) {
          if (wk_valid[w]) {
            if (wk_pdst[w] == next_prs1) wk_p1 = true;
            if (wk_pdst[w] == next_prs2) wk_p2 = true;
            if (wk_pdst[w] == next_prs3) wk_p3 = true;
          }
        }
        const bool base_p1 = !(in.io_ld_miss && next_p1_pois) && (in_v ? !in_p1_b : chisel::bit(q.p1, i));
        const bool base_p2 = !(in.io_ld_miss && next_p2_pois) && (in_v ? !in_p2_b : chisel::bit(q.p2, i));
        const bool base_p3 = in_v ? !in_p3_b : chisel::bit(q.p3, i);

        if (spec_ld_p1 || wk_p1 || base_p1) next_p1 |= bit_i;
        if (spec_ld_p2 || wk_p2 || base_p2) next_p2 |= bit_i;
        if (wk_p3 || base_p3) next_p3 |= bit_i;
        if (in_v ? !in_ppred_b : chisel::bit(q.ppred, i)) next_ppred |= bit_i;
        if (spec_ld_p1) next_p1_poisoned |= bit_i;
        if (spec_ld_p2) next_p2_poisoned |= bit_i;

        uint8_t next_st = cur_state;
        const bool br_killed = (q.slot_uop[i].br_mask & in.io_brupdate_b1_mispredict_mask) != 0;
        if (in.io_flush_pipeline) {
          next_st = kStateInvalid;
        } else if (in_v) {
          next_st = in_iw_state;
        } else if (chisel::bit(clear_mask, i) || br_killed) {
          next_st = kStateInvalid;
        } else if (chisel::bit(may_vacate_mask, i)) {
          if (!chisel::bit(squash_grant_mask, i)) {
            next_st = kStateInvalid;
          }
        } else if (chisel::bit(t.grant_mask, i) && (cur_state == kStateValid2)) {
          if (!chisel::bit(squash_grant_mask, i)) {
            next_st = kStateValid1;
          }
        }
        if (next_st & 1u) next_state_b0 |= bit_i;
        if (next_st & 2u) next_state_b1 |= bit_i;
      }
    }

    if (next_state_b0 != q.state_b0) d.state_b0 = next_state_b0;
    if (next_state_b1 != q.state_b1) d.state_b1 = next_state_b1;
    if (next_p1 != q.p1) d.p1 = next_p1;
    if (next_p2 != q.p2) d.p2 = next_p2;
    if (next_p3 != q.p3) d.p3 = next_p3;
    if (next_ppred != q.ppred) d.ppred = next_ppred;
    if (next_p1_poisoned != q.p1_poisoned) d.p1_poisoned = next_p1_poisoned;
    if (next_p2_poisoned != q.p2_poisoned) d.p2_poisoned = next_p2_poisoned;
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
