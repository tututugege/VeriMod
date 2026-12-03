// IssueUnitCollapsing_2 model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module IssueUnitCollapsing_2, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/IssueUnitCollapsing_2_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/IssueUnitCollapsing_2_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/IssueUnitCollapsing_2_io.h"
struct IssueUnitCollapsing_2 {
  using In = IssueUnitCollapsing_2_In; using Out = IssueUnitCollapsing_2_Out; using Care = IssueUnitCollapsing_2_Care; using Out_S = IssueUnitCollapsing_2_Out_S;
  using In_0 = IssueUnitCollapsing_2_In_0; using Out_0 = IssueUnitCollapsing_2_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      static constexpr int kNumEntries = boom_cfg::kIssueParams_numEntries_1;
      static constexpr int kIssueWidth = boom_cfg::kIssueParams_issueWidth_1;
      static constexpr int kDispatchWidth = boom_cfg::kDispatchWidth;
      static constexpr int kNumWakeupPorts = 5;
      using SlotMask = boom_cfg::uint_for_t<kNumEntries>;

      // Per-slot state/ready/poison flags as bitmasks (Speed Rule A); state: 0=invalid, 1=valid_1, 2=valid_2
      SlotMask valid_1{};      // issue-slot.scala:82 (state === s_valid_1)
      SlotMask valid_2{};      // issue-slot.scala:82 (state === s_valid_2)
      SlotMask p1{};           // issue-slot.scala:83
      SlotMask p2{};           // issue-slot.scala:84
      SlotMask p3{};           // issue-slot.scala:85
      SlotMask ppred{};        // issue-slot.scala:86
      SlotMask p1_poisoned{};  // issue-slot.scala:91
      SlotMask p2_poisoned{};  // issue-slot.scala:92
      uint8_t dis_ready{};     // issue-unit-age-ordered.scala:88 (RegNext(num_available > w.U))
      llmcpp::DArr<boom::MicroOp, kNumEntries> slot_uop{};  // issue-slot.scala:98
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::SlotMask grant_mask{};  // issue-unit-age-ordered.scala:111 (per-slot grant from ph_0 issue select)
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models boom.v3.exu.IssueUnitCollapsing (int_issue_unit) and its IssueSlot array
    // (issue-unit-age-ordered.scala, issue-slot.scala).
    // - ph_state: registered dispatch ready signals (io_dis_uops_{0,1}_ready).
    // - ph_0:     age-ordered issue select over requesting slots -> io_iss_valids/io_iss_uops, saves grant_mask.
    // - ph_next:  collapsing queue shift/dispatch, num_available -> dis_ready, s_valid_2 split, branch kill, wakeup.
    static constexpr int kNumEntries = Q::kNumEntries;
    static constexpr int kIssueWidth = Q::kIssueWidth;
    static constexpr int kDispatchWidth = Q::kDispatchWidth;
    static constexpr int kNumWakeupPorts = Q::kNumWakeupPorts;
    using SlotMask = Q::SlotMask;
    static constexpr SlotMask kSlotAllMask = SlotMask(chisel::low_mask(kNumEntries));
    static constexpr uint8_t kSInvalid = 0;
    static constexpr uint8_t kSValid1 = 1;
    static constexpr uint8_t kSValid2 = 2;

    // issue-unit-age-ordered.scala:96 NullMicroOp with RT_X for lrs1/lrs2/dst
    static constexpr boom::MicroOp kNullIssueUop{
        .dst_rtype = boom::RT_X,
        .lrs1_rtype = boom::RT_X,
        .lrs2_rtype = boom::RT_X,
    };

    // issue-slot.scala:221-244 emit slot's io.uop to issue port 0 (or NullMicroOp if not issued)
    LLMCPP_HELPER void emit_iss_uop_0(const Q& q, int slot, Out_0& out) {
      if (slot < 0) {
        out.io_iss_valids_0 = 0;
        IssueUnitCollapsing_2_io::store_io_iss_uops_0(out, kNullIssueUop);
        return;
      }
      out.io_iss_valids_0 = 1;
      IssueUnitCollapsing_2_io::store_io_iss_uops_0(out, q.slot_uop[slot]);
      out.io_iss_uops_0_iw_p1_poisoned = chisel::bit(q.p1_poisoned, slot);
      out.io_iss_uops_0_iw_p2_poisoned = chisel::bit(q.p2_poisoned, slot);
      if (chisel::bit(q.valid_2, slot)) {
        const bool p1 = chisel::bit(q.p1, slot);
        const bool p2 = chisel::bit(q.p2, slot);
        const bool pp = chisel::bit(q.ppred, slot);
        if (p1 && p2 && pp) {
          // send out the entire instruction as one uop
        } else if (p1 && pp) {
          out.io_iss_uops_0_lrs2_rtype = boom::RT_X;
        } else if (p2 && pp) {
          out.io_iss_uops_0_uopc = boom::uopSTD;
          out.io_iss_uops_0_lrs1_rtype = boom::RT_X;
        }
      }
    }

    // issue-slot.scala:221-244 emit slot's io.uop to issue port 1 (or NullMicroOp if not issued)
    LLMCPP_HELPER void emit_iss_uop_1(const Q& q, int slot, Out_0& out) {
      if (slot < 0) {
        out.io_iss_valids_1 = 0;
        IssueUnitCollapsing_2_io::store_io_iss_uops_1(out, kNullIssueUop);
        return;
      }
      out.io_iss_valids_1 = 1;
      IssueUnitCollapsing_2_io::store_io_iss_uops_1(out, q.slot_uop[slot]);
      out.io_iss_uops_1_iw_p1_poisoned = chisel::bit(q.p1_poisoned, slot);
      out.io_iss_uops_1_iw_p2_poisoned = chisel::bit(q.p2_poisoned, slot);
      if (chisel::bit(q.valid_2, slot)) {
        const bool p1 = chisel::bit(q.p1, slot);
        const bool p2 = chisel::bit(q.p2, slot);
        const bool pp = chisel::bit(q.ppred, slot);
        if (p1 && p2 && pp) {
          // send out the entire instruction as one uop
        } else if (p1 && pp) {
          out.io_iss_uops_1_lrs2_rtype = boom::RT_X;
        } else if (p2 && pp) {
          out.io_iss_uops_1_uopc = boom::uopSTD;
          out.io_iss_uops_1_lrs1_rtype = boom::RT_X;
        }
      }
    }

    // issue-unit.scala: preprocess dispatched uop (iw_state, FP-store lrs2_rtype/prs2_busy)
    template <class InT>
    LLMCPP_HELPER void load_dis_uop(const InT& in, int w, boom::MicroOp& dst) {
      dst = boom::MicroOp{};
      if (w == 0) {
        IssueUnitCollapsing_2_io::load_io_dis_uops_0_bits(in, dst);
      } else {
        IssueUnitCollapsing_2_io::load_io_dis_uops_1_bits(in, dst);
      }
      const bool is_sta = (dst.uopc == boom::uopSTA);
      const bool is_two_uop = (is_sta && dst.lrs2_rtype == boom::RT_FIX) || (dst.uopc == boom::uopAMO_AG);
      if (is_two_uop) {
        dst.iw_state = kSValid2;
      } else {
        dst.iw_state = kSValid1;
        if (is_sta && dst.lrs2_rtype != boom::RT_FIX) {
          dst.lrs2_rtype = boom::RT_X;
          dst.prs2_busy = 0;
        }
      }
    }

    // issue-slot.scala:143-190 per-slot wakeup compare & ldspec poison/miss logic
    LLMCPP_HELPER void apply_wakeup(
        unsigned idx, bool base_p1, bool base_p2, bool base_p3, bool base_ppred,
        bool cur_p1_pois, bool cur_p2_pois, bool ld_miss,
        uint8_t prs1, uint8_t prs2, uint8_t prs3,
        uint8_t lrs1_rtype, uint8_t lrs2_rtype,
        const uint8_t* wk_pdst, int n_wk, bool spec_ld_en, uint8_t spec_ld_pdst,
        SlotMask& next_p1, SlotMask& next_p2, SlotMask& next_p3, SlotMask& next_ppred,
        SlotMask& next_p1_pois, SlotMask& next_p2_pois) {
      bool p1_v = (ld_miss && cur_p1_pois) ? false : base_p1;
      bool p2_v = (ld_miss && cur_p2_pois) ? false : base_p2;
      bool p3_v = base_p3;
      for (int k = 0; k < n_wk; ++k) {
        const uint8_t pd = wk_pdst[k];
        if (pd == prs1) p1_v = true;
        if (pd == prs2) p2_v = true;
        if (pd == prs3) p3_v = true;
      }
      bool p1_po = false;
      bool p2_po = false;
      if (spec_ld_en) {
        if (spec_ld_pdst == prs1 && lrs1_rtype == boom::RT_FIX) {
          p1_v = true;
          p1_po = true;
        }
        if (spec_ld_pdst == prs2 && lrs2_rtype == boom::RT_FIX) {
          p2_v = true;
          p2_po = true;
        }
      }
      const SlotMask bit = SlotMask(chisel::onehot(idx));
      if (p1_v) next_p1 |= bit;
      if (p2_v) next_p2 |= bit;
      if (p3_v) next_p3 |= bit;
      if (base_ppred) next_ppred |= bit;
      if (p1_po) next_p1_pois |= bit;
      if (p2_po) next_p2_pois |= bit;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   io_dis_uops_0_ready io_dis_uops_1_ready
    // issue-unit-age-ordered.scala:88
    out.io_dis_uops_0_ready = chisel::bit(q.dis_ready, 0);
    out.io_dis_uops_1_ready = chisel::bit(q.dis_ready, 1);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 101 outputs:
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
    //   io_iss_uops_0_xcpt_pf_if io_iss_uops_1_br_mask io_iss_uops_1_br_tag io_iss_uops_1_bypassable
    //   io_iss_uops_1_dst_rtype io_iss_uops_1_edge_inst io_iss_uops_1_ftq_idx io_iss_uops_1_fu_code
    //   io_iss_uops_1_imm_packed io_iss_uops_1_is_amo io_iss_uops_1_is_br io_iss_uops_1_is_jal io_iss_uops_1_is_jalr
    //   io_iss_uops_1_is_rvc io_iss_uops_1_is_sfb io_iss_uops_1_iw_p1_poisoned io_iss_uops_1_iw_p2_poisoned
    //   io_iss_uops_1_ldq_idx io_iss_uops_1_ldst_val io_iss_uops_1_lrs1_rtype io_iss_uops_1_lrs2_rtype
    //   io_iss_uops_1_mem_cmd io_iss_uops_1_pc_lob io_iss_uops_1_pdst io_iss_uops_1_prs1 io_iss_uops_1_prs2
    //   io_iss_uops_1_rob_idx io_iss_uops_1_stq_idx io_iss_uops_1_taken io_iss_uops_1_uopc io_iss_uops_1_uses_stq
    //   io_iss_valids_0 io_iss_valids_1
    //   inputs that become readable at this phase (131):
    //     io_brupdate_b1_mispredict_mask io_brupdate_b1_resolve_mask io_dis_uops_0_bits_bp_debug_if
    //     io_dis_uops_0_bits_bp_xcpt_if io_dis_uops_0_bits_br_mask io_dis_uops_0_bits_br_tag
    //     io_dis_uops_0_bits_bypassable io_dis_uops_0_bits_csr_addr io_dis_uops_0_bits_debug_fsrc
    //     io_dis_uops_0_bits_debug_inst io_dis_uops_0_bits_debug_pc io_dis_uops_0_bits_debug_tsrc
    //     io_dis_uops_0_bits_dst_rtype io_dis_uops_0_bits_edge_inst io_dis_uops_0_bits_exc_cause
    //     io_dis_uops_0_bits_exception io_dis_uops_0_bits_flush_on_commit io_dis_uops_0_bits_fp_single
    //     io_dis_uops_0_bits_fp_val io_dis_uops_0_bits_frs3_en io_dis_uops_0_bits_ftq_idx io_dis_uops_0_bits_fu_code
    //     io_dis_uops_0_bits_imm_packed io_dis_uops_0_bits_inst io_dis_uops_0_bits_iq_type io_dis_uops_0_bits_is_amo
    //     io_dis_uops_0_bits_is_br io_dis_uops_0_bits_is_fence io_dis_uops_0_bits_is_fencei
    //     io_dis_uops_0_bits_is_jal io_dis_uops_0_bits_is_jalr io_dis_uops_0_bits_is_rvc io_dis_uops_0_bits_is_sfb
    //     io_dis_uops_0_bits_is_sys_pc2epc io_dis_uops_0_bits_is_unique io_dis_uops_0_bits_ldq_idx
    //     io_dis_uops_0_bits_ldst io_dis_uops_0_bits_ldst_is_rs1 io_dis_uops_0_bits_ldst_val io_dis_uops_0_bits_lrs1
    //     io_dis_uops_0_bits_lrs1_rtype io_dis_uops_0_bits_lrs2 io_dis_uops_0_bits_lrs2_rtype
    //     io_dis_uops_0_bits_lrs3 io_dis_uops_0_bits_mem_cmd io_dis_uops_0_bits_mem_signed
    //     io_dis_uops_0_bits_mem_size io_dis_uops_0_bits_pc_lob io_dis_uops_0_bits_pdst io_dis_uops_0_bits_prs1
    //     io_dis_uops_0_bits_prs1_busy io_dis_uops_0_bits_prs2 io_dis_uops_0_bits_prs2_busy io_dis_uops_0_bits_prs3
    //     io_dis_uops_0_bits_rob_idx io_dis_uops_0_bits_rxq_idx io_dis_uops_0_bits_stale_pdst
    //     io_dis_uops_0_bits_stq_idx io_dis_uops_0_bits_taken io_dis_uops_0_bits_uopc io_dis_uops_0_bits_uses_ldq
    //     io_dis_uops_0_bits_uses_stq io_dis_uops_0_bits_xcpt_ae_if io_dis_uops_0_bits_xcpt_ma_if
    //     io_dis_uops_0_bits_xcpt_pf_if io_dis_uops_0_valid io_dis_uops_1_bits_bp_debug_if
    //     io_dis_uops_1_bits_bp_xcpt_if io_dis_uops_1_bits_br_mask io_dis_uops_1_bits_br_tag
    //     io_dis_uops_1_bits_bypassable io_dis_uops_1_bits_csr_addr io_dis_uops_1_bits_debug_fsrc
    //     io_dis_uops_1_bits_debug_inst io_dis_uops_1_bits_debug_pc io_dis_uops_1_bits_debug_tsrc
    //     io_dis_uops_1_bits_dst_rtype io_dis_uops_1_bits_edge_inst io_dis_uops_1_bits_exc_cause
    //     io_dis_uops_1_bits_exception io_dis_uops_1_bits_flush_on_commit io_dis_uops_1_bits_fp_single
    //     io_dis_uops_1_bits_fp_val io_dis_uops_1_bits_frs3_en io_dis_uops_1_bits_ftq_idx io_dis_uops_1_bits_fu_code
    //     io_dis_uops_1_bits_imm_packed io_dis_uops_1_bits_inst io_dis_uops_1_bits_iq_type io_dis_uops_1_bits_is_amo
    //     io_dis_uops_1_bits_is_br io_dis_uops_1_bits_is_fence io_dis_uops_1_bits_is_fencei
    //     io_dis_uops_1_bits_is_jal io_dis_uops_1_bits_is_jalr io_dis_uops_1_bits_is_rvc io_dis_uops_1_bits_is_sfb
    //     io_dis_uops_1_bits_is_sys_pc2epc io_dis_uops_1_bits_is_unique io_dis_uops_1_bits_ldst
    //     io_dis_uops_1_bits_ldst_is_rs1 io_dis_uops_1_bits_ldst_val io_dis_uops_1_bits_lrs1
    //     io_dis_uops_1_bits_lrs1_rtype io_dis_uops_1_bits_lrs2 io_dis_uops_1_bits_lrs2_rtype
    //     io_dis_uops_1_bits_lrs3 io_dis_uops_1_bits_mem_cmd io_dis_uops_1_bits_mem_signed
    //     io_dis_uops_1_bits_mem_size io_dis_uops_1_bits_pc_lob io_dis_uops_1_bits_pdst io_dis_uops_1_bits_rob_idx
    //     io_dis_uops_1_bits_rxq_idx io_dis_uops_1_bits_taken io_dis_uops_1_bits_uopc io_dis_uops_1_bits_uses_ldq
    //     io_dis_uops_1_bits_uses_stq io_dis_uops_1_bits_xcpt_ae_if io_dis_uops_1_bits_xcpt_ma_if
    //     io_dis_uops_1_bits_xcpt_pf_if io_flush_pipeline io_fu_types_0 io_fu_types_1 io_spec_ld_wakeup_0_bits
    //     io_spec_ld_wakeup_0_valid io_wakeup_ports_2_bits_pdst io_wakeup_ports_2_valid io_wakeup_ports_4_bits_pdst
    //     io_wakeup_ports_4_valid reset
    // issue-slot.scala:206-216 per-slot request bitmask
    const SlotMask req_mask = in.io_flush_pipeline
        ? SlotMask(0)
        : SlotMask(((q.valid_1 & q.p1 & q.p2 & q.p3) | (q.valid_2 & (q.p1 | q.p2))) & q.ppred);

    // issue-unit-age-ordered.scala:104-127 age-ordered issue select
    const uint16_t fu_types[kIssueWidth] = {in.io_fu_types_0, in.io_fu_types_1};
    int iss_slot[kIssueWidth];
    for (int w = 0; w < kIssueWidth; ++w) iss_slot[w] = -1;
    uint8_t port_issued = 0;
    const uint8_t all_ports = uint8_t(chisel::low_mask(kIssueWidth));
    SlotMask grant_mask = 0;

    for (SlotMask m = req_mask; m && port_issued != all_ports; m &= m - 1) {
      const unsigned i = chisel::lowest_set(m);
      const uint16_t fu = q.slot_uop[i].fu_code;
      for (int w = 0; w < kIssueWidth; ++w) {
        if (!chisel::bit(port_issued, w) && (fu & fu_types[w])) {
          port_issued |= uint8_t(chisel::onehot(w));
          iss_slot[w] = int(i);
          grant_mask |= SlotMask(chisel::onehot(i));
          break;
        }
      }
    }
    t.grant_mask = grant_mask;

    emit_iss_uop_0(q, iss_slot[0], out);
    emit_iss_uop_1(q, iss_slot[1], out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // issue-slot.scala:224-226 slot valid & will_be_valid bitmasks
    const SlotMask valid_mask = q.valid_1 | q.valid_2;
    const SlotMask squash_grant_mask = in.io_ld_miss ? (q.p1_poisoned | q.p2_poisoned) : SlotMask(0);
    const SlotMask may_vacate_mask = t.grant_mask & (q.valid_1 | (q.valid_2 & q.p1 & q.p2 & q.ppred));
    const SlotMask slot_will_be_valid = valid_mask & ~(may_vacate_mask & ~squash_grant_mask);

    // issue-unit-age-ordered.scala:38-55 collapsing shift amounts via first kDispatchWidth vacant positions
    uint32_t vacant_mask = (~valid_mask) & kSlotAllMask;
    if (!in.io_dis_uops_0_valid) vacant_mask |= uint32_t(chisel::onehot(kNumEntries + 0));
    if (!in.io_dis_uops_1_valid) vacant_mask |= uint32_t(chisel::onehot(kNumEntries + 1));

    int v[kDispatchWidth];
    uint32_t vm = vacant_mask;
    for (int k = 0; k < kDispatchWidth; ++k) {
      if (vm) {
        v[k] = int(chisel::lowest_set(vm));
        vm &= vm - 1;
      } else {
        v[k] = kNumEntries + kDispatchWidth;
      }
    }

    const SlotMask clear_mask = (v[0] < kNumEntries - 1)
        ? SlotMask(kSlotAllMask & ~SlotMask(chisel::low_mask(v[0] + 1)))
        : SlotMask(0);

    // issue-unit-age-ordered.scala:60-78 will_be_valid & in_uop.valid masks
    const bool dis_wbv_0 = in.io_dis_uops_0_valid && !in.io_dis_uops_0_bits_exception &&
                           !in.io_dis_uops_0_bits_is_fence && !in.io_dis_uops_0_bits_is_fencei;
    const bool dis_wbv_1 = in.io_dis_uops_1_valid && !in.io_dis_uops_1_bits_exception &&
                           !in.io_dis_uops_1_bits_is_fence && !in.io_dis_uops_1_bits_is_fencei;
    const uint32_t all_wbv = slot_will_be_valid |
        (dis_wbv_0 ? uint32_t(chisel::onehot(kNumEntries + 0)) : 0u) |
        (dis_wbv_1 ? uint32_t(chisel::onehot(kNumEntries + 1)) : 0u);

    SlotMask assigned = 0;
    SlotMask shift_mask[kDispatchWidth]{};
    SlotMask in_valid_mask = 0;
    for (int j = kDispatchWidth; j >= 1; --j) {
      const int start = v[j - 1] - (j - 1);
      const SlotMask m = (start < kNumEntries)
          ? SlotMask((kSlotAllMask & ~SlotMask(chisel::low_mask(start))) & ~assigned)
          : SlotMask(0);
      shift_mask[j - 1] = m;
      assigned |= m;
      in_valid_mask |= m & SlotMask(all_wbv >> j);
    }

    // issue-unit-age-ordered.scala:84-89 dis_uops.ready is RegNext (updates even during reset/flush)
    const SlotMask will_be_available = ((~slot_will_be_valid | clear_mask) & ~in_valid_mask) & kSlotAllMask;
    const unsigned num_available = chisel::PopCount<kNumEntries>(will_be_available);
    uint8_t next_ready = 0;
    for (int w = 0; w < kDispatchWidth; ++w) {
      if (num_available > unsigned(w)) next_ready |= uint8_t(chisel::onehot(w));
    }
    d.dis_ready = next_ready;

    // issue-slot.scala:105-106 reset or pipeline flush invalidates all slots
    if (in.reset || in.io_flush_pipeline) {
      d.valid_1 = 0;
      d.valid_2 = 0;
      d.p1 = 0;
      d.p2 = 0;
      d.p3 = 0;
      d.ppred = 0;
      d.p1_poisoned = 0;
      d.p2_poisoned = 0;
      return;
    }

    // Collect active wakeup ports once per cycle (issue-slot.scala:162-189)
    uint8_t wk_pdst[kNumWakeupPorts];
    int n_wk = 0;
    if (in.io_wakeup_ports_0_valid) wk_pdst[n_wk++] = in.io_wakeup_ports_0_bits_pdst;
    if (in.io_wakeup_ports_1_valid) wk_pdst[n_wk++] = in.io_wakeup_ports_1_bits_pdst;
    if (in.io_wakeup_ports_2_valid) wk_pdst[n_wk++] = in.io_wakeup_ports_2_bits_pdst;
    if (in.io_wakeup_ports_3_valid) wk_pdst[n_wk++] = in.io_wakeup_ports_3_bits_pdst;
    if (in.io_wakeup_ports_4_valid) wk_pdst[n_wk++] = in.io_wakeup_ports_4_bits_pdst;
    const bool spec_ld_en = in.io_spec_ld_wakeup_0_valid != 0;
    const uint8_t spec_ld_pdst = in.io_spec_ld_wakeup_0_bits;
    const bool ld_miss = in.io_ld_miss != 0;
    const uint16_t mispredict_mask = in.io_brupdate_b1_mispredict_mask;
    const uint16_t resolve_keep = uint16_t(~in.io_brupdate_b1_resolve_mask);

    SlotMask next_valid_1 = 0, next_valid_2 = 0;
    SlotMask next_p1 = 0, next_p2 = 0, next_p3 = 0, next_ppred = 0;
    SlotMask next_p1_pois = 0, next_p2_pois = 0;

    // 1) Slots receiving a shifted slot or newly dispatched uop (in_uop.valid == 1)
    for (int j = 1; j <= kDispatchWidth; ++j) {
      chisel::for_each_set(in_valid_mask & shift_mask[j - 1], [&](unsigned i) {
        const unsigned src = i + unsigned(j);
        if (src < unsigned(kNumEntries)) {
          // Shift from existing slot src (issue-slot.scala:228-239 out_uop -> in_uop)
          const auto& s_uop = q.slot_uop[src];
          if (mispredict_mask & s_uop.br_mask) return;  // killed by branch -> next_state = s_invalid
          auto& dst = d.slot_uop.at(i);
          dst = s_uop;
          dst.br_mask = uint16_t(s_uop.br_mask & resolve_keep);
          const bool sp1 = chisel::bit(q.p1, src);
          const bool sp2 = chisel::bit(q.p2, src);
          const bool sp3 = chisel::bit(q.p3, src);
          const bool sppred = chisel::bit(q.ppred, src);
          const bool sp1_po = chisel::bit(q.p1_poisoned, src);
          const bool sp2_po = chisel::bit(q.p2_poisoned, src);
          dst.prs1_busy = !sp1;
          dst.prs2_busy = !sp2;
          dst.prs3_busy = !sp3;
          dst.ppred_busy = !sppred;
          dst.iw_p1_poisoned = sp1_po;
          dst.iw_p2_poisoned = sp2_po;

          const bool src_v2 = chisel::bit(q.valid_2, src);
          const bool src_split = src_v2 && chisel::bit(t.grant_mask, src) &&
                                 !(sp1 && sp2 && sppred) && !(ld_miss && (sp1_po || sp2_po));
          if (src_split) {
            dst.iw_state = kSValid1;
            if (sp1) {
              dst.uopc = boom::uopSTD;
              dst.lrs1_rtype = boom::RT_X;
            } else {
              dst.lrs2_rtype = boom::RT_X;
            }
          } else {
            dst.iw_state = src_v2 ? kSValid2 : kSValid1;
          }
          if (dst.iw_state == kSValid2) next_valid_2 |= SlotMask(chisel::onehot(i));
          else next_valid_1 |= SlotMask(chisel::onehot(i));

          apply_wakeup(i, sp1, sp2, sp3, sppred, sp1_po, sp2_po, ld_miss,
                       dst.prs1, dst.prs2, dst.prs3, dst.lrs1_rtype, dst.lrs2_rtype,
                       wk_pdst, n_wk, spec_ld_en, spec_ld_pdst,
                       next_p1, next_p2, next_p3, next_ppred, next_p1_pois, next_p2_pois);
        } else {
          // Dispatch from dis_uops[w]
          const int w = int(src) - kNumEntries;
          auto& dst = d.slot_uop.at(i);
          load_dis_uop(in, w, dst);
          if (dst.iw_state == kSValid2) next_valid_2 |= SlotMask(chisel::onehot(i));
          else next_valid_1 |= SlotMask(chisel::onehot(i));

          apply_wakeup(i, !dst.prs1_busy, !dst.prs2_busy, true, true, false, false, ld_miss,
                       dst.prs1, dst.prs2, dst.prs3, dst.lrs1_rtype, dst.lrs2_rtype,
                       wk_pdst, n_wk, spec_ld_en, spec_ld_pdst,
                       next_p1, next_p2, next_p3, next_ppred, next_p1_pois, next_p2_pois);
        }
      });
    }

    // 2) Slots staying in place (not cleared, not vacated, not overwritten)
    const SlotMask stay_mask = slot_will_be_valid & ~clear_mask & ~in_valid_mask;
    chisel::for_each_set(stay_mask, [&](unsigned i) {
      const auto& cur = q.slot_uop[i];
      if (mispredict_mask & cur.br_mask) return;  // killed by branch -> s_invalid
      const uint16_t nbrm = uint16_t(cur.br_mask & resolve_keep);
      if (nbrm != cur.br_mask) d.slot_uop.at(i).br_mask = nbrm;

      const bool sp1 = chisel::bit(q.p1, i);
      const bool sp2 = chisel::bit(q.p2, i);
      const bool sp3 = chisel::bit(q.p3, i);
      const bool sppred = chisel::bit(q.ppred, i);
      const bool sp1_po = chisel::bit(q.p1_poisoned, i);
      const bool sp2_po = chisel::bit(q.p2_poisoned, i);
      const bool is_v2 = chisel::bit(q.valid_2, i);
      const bool split = is_v2 && chisel::bit(t.grant_mask, i) &&
                         !(sp1 && sp2 && sppred) && !(ld_miss && (sp1_po || sp2_po));
      if (split) {
        next_valid_1 |= SlotMask(chisel::onehot(i));
        if (sp1) {
          d.slot_uop.at(i).uopc = boom::uopSTD;
          d.slot_uop.at(i).lrs1_rtype = boom::RT_X;
        } else {
          d.slot_uop.at(i).lrs2_rtype = boom::RT_X;
        }
      } else if (is_v2) {
        next_valid_2 |= SlotMask(chisel::onehot(i));
      } else {
        next_valid_1 |= SlotMask(chisel::onehot(i));
      }

      apply_wakeup(i, sp1, sp2, sp3, sppred, sp1_po, sp2_po, ld_miss,
                   cur.prs1, cur.prs2, cur.prs3, cur.lrs1_rtype, cur.lrs2_rtype,
                   wk_pdst, n_wk, spec_ld_en, spec_ld_pdst,
                   next_p1, next_p2, next_p3, next_ppred, next_p1_pois, next_p2_pois);
    });

    d.valid_1 = next_valid_1;
    d.valid_2 = next_valid_2;
    d.p1 = next_p1;
    d.p2 = next_p2;
    d.p3 = next_p3;
    d.ppred = next_ppred;
    d.p1_poisoned = next_p1_pois;
    d.p2_poisoned = next_p2_pois;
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
static_assert(std::is_same_v<IssueUnitCollapsing_2::In, IssueUnitCollapsing_2_In> && std::is_same_v<IssueUnitCollapsing_2::Out, IssueUnitCollapsing_2_Out> && IssueUnitCollapsing_2::kFrameV3, "IssueUnitCollapsing_2: the generated frame was changed");
