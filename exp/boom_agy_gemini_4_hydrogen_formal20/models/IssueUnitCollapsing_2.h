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
      static constexpr int kNumIssueSlots = boom_cfg::kIssueParams_numEntries_1;
      static constexpr int kIssueWidth = boom_cfg::kIssueParams_issueWidth_1;
      static constexpr int kDispatchWidth = boom_cfg::kDispatchWidth;
      static constexpr int kNumWakeupPorts = 5;
      using SlotMask = boom_cfg::uint_for_t<kNumIssueSlots>;

      bool dis_uops_0_ready = false;   // io_dis_uops_0_ready_REG
      bool dis_uops_1_ready = false;   // io_dis_uops_1_ready_REG
      SlotMask valid_1 = 0;            // bit i: slot i in s_valid_1
      SlotMask valid_2 = 0;            // bit i: slot i in s_valid_2
      SlotMask p1 = 0;                 // bit i: slot i operand 1 ready
      SlotMask p2 = 0;                 // bit i: slot i operand 2 ready
      SlotMask p3 = 0;                 // bit i: slot i operand 3 ready
      SlotMask ppred = 0;              // bit i: slot i predicate ready
      SlotMask p1_poisoned = 0;        // bit i: slot i p1 speculatively woken by load
      SlotMask p2_poisoned = 0;        // bit i: slot i p2 speculatively woken by load
      llmcpp::DArr<boom::MicroOp, kNumIssueSlots> slot_uop;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::SlotMask grant_mask = 0;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models IssueUnitCollapsing (int_issue_unit) + IssueSlot_16 (20 entries, 2-wide dispatch/issue, 5 wakeup ports).
    // ph_state: registered dispatch readies. ph_0: age-ordered issue select and issued uops.
    // ph_next: slot update, collapsing shift, dispatch insertion, wakeups, and next dispatch readies.
    static constexpr uint8_t kStateInvalid = 0;
    static constexpr uint8_t kStateValid1 = 1;
    static constexpr uint8_t kStateValid2 = 2;
    static constexpr Q::SlotMask kValidSlotMask = (Q::SlotMask)chisel::low_mask(Q::kNumIssueSlots);

    LLMCPP_HELPER const boom::MicroOp& null_uop() {
      static constexpr boom::MicroOp m = [] {
        boom::MicroOp u{};
        u.dst_rtype = boom::RT_X;
        u.lrs1_rtype = boom::RT_X;
        u.lrs2_rtype = boom::RT_X;
        return u;
      }();
      return m;
    }

    // issue-slot.scala:247-274 io.uop adjustment for s_valid_2 (STA/STD split)
    LLMCPP_HELPER void apply_slot_uop_issue_mux(const Q& q, unsigned idx, boom::MicroOp& u) {
      u.iw_p1_poisoned = chisel::bit(q.p1_poisoned, idx) ? 1 : 0;
      u.iw_p2_poisoned = chisel::bit(q.p2_poisoned, idx) ? 1 : 0;
      if (chisel::bit(q.valid_2, idx)) {
        const bool rp1 = chisel::bit(q.p1, idx);
        const bool rp2 = chisel::bit(q.p2, idx);
        const bool rpp = chisel::bit(q.ppred, idx);
        if (rp1 && rp2 && rpp) {
          // send out entire instruction as one uop
        } else if (rp1 && rpp) {
          u.lrs2_rtype = boom::RT_X;
        } else if (rp2 && rpp) {
          u.uopc = boom::uopSTD;
          u.lrs1_rtype = boom::RT_X;
        }
      }
    }

    // issue-unit-age-ordered.scala:40-48 SaturatingCounterOH
    LLMCPP_HELPER uint8_t sat_counter_oh(uint8_t count_oh, bool inc) {
      uint8_t next = count_oh;
      if (count_oh == 0 && inc) {
        next = 1;
      } else if (!chisel::bit(count_oh, Q::kDispatchWidth - 1) && inc) {
        next = (uint8_t)(count_oh << 1);
      }
      return next;
    }

    // issue-slot.scala:184-194 wakeup comparison across numWakeupPorts=5
    LLMCPP_HELPER bool wakeup_hit(const In& in, uint8_t prs) {
      return (in.io_wakeup_ports_0_valid && in.io_wakeup_ports_0_bits_pdst == prs) ||
             (in.io_wakeup_ports_1_valid && in.io_wakeup_ports_1_bits_pdst == prs) ||
             (in.io_wakeup_ports_2_valid && in.io_wakeup_ports_2_bits_pdst == prs) ||
             (in.io_wakeup_ports_3_valid && in.io_wakeup_ports_3_bits_pdst == prs) ||
             (in.io_wakeup_ports_4_valid && in.io_wakeup_ports_4_bits_pdst == prs);
    }

    // IssueUnit base class dispatch uop preprocessing (IssueUnitCollapsing_2.sv:3098-3105, 7791-7842)
    LLMCPP_HELPER void load_dis_uop(const In& in, unsigned w, boom::MicroOp& e) {
      e = boom::MicroOp{};
      if (w == 0) IssueUnitCollapsing_2_io::load_io_dis_uops_0_bits(in, e);
      else IssueUnitCollapsing_2_io::load_io_dis_uops_1_bits(in, e);
      const bool is_sta = (e.uopc == boom::uopSTA);
      const bool two_uop = (is_sta && e.lrs2_rtype == boom::RT_FIX) || (e.uopc == boom::uopAMO_AG);
      e.iw_state = two_uop ? kStateValid2 : kStateValid1;
      if (is_sta && e.lrs2_rtype != boom::RT_FIX) {
        e.lrs2_rtype = boom::RT_X;
        e.prs2_busy = 0;
      }
      e.iw_p1_poisoned = 0;
      e.iw_p2_poisoned = 0;
      e.ppred = 0;
      e.prs3_busy = 0;
      e.ppred_busy = 0;
    }

    // issue-slot.scala:116-152, 232-264 compute next_state and mutated fields of an existing slot
    LLMCPP_HELPER void eval_slot_update(
        const In& in, const Q& q, const Tmp& t, unsigned idx,
        uint8_t& out_state, uint8_t& out_uopc, uint8_t& out_lrs1_rtype, uint8_t& out_lrs2_rtype,
        uint16_t& out_br_mask, bool& out_will_be_valid, bool& out_uopc_changed,
        bool& out_lrs1_changed, bool& out_lrs2_changed) {
      const auto& su = q.slot_uop[idx];
      const uint8_t cur_state = chisel::bit(q.valid_1, idx) ? kStateValid1
                              : (chisel::bit(q.valid_2, idx) ? kStateValid2 : kStateInvalid);
      const bool cur_p1 = chisel::bit(q.p1, idx);
      const bool cur_p2 = chisel::bit(q.p2, idx);
      const bool cur_ppred = chisel::bit(q.ppred, idx);
      const bool cur_p1_pois = chisel::bit(q.p1_poisoned, idx);
      const bool cur_p2_pois = chisel::bit(q.p2_poisoned, idx);
      const bool grant = chisel::bit(t.grant_mask, idx);
      const bool kill = in.io_flush_pipeline;
      const bool br_killed = (in.io_brupdate_b1_mispredict_mask & su.br_mask) != 0;

      const bool may_vacate = grant && ((cur_state == kStateValid1) ||
                                        ((cur_state == kStateValid2) && cur_p1 && cur_p2 && cur_ppred));
      const bool squash_grant = in.io_ld_miss && (cur_p1_pois || cur_p2_pois);

      out_will_be_valid = (cur_state != kStateInvalid) && !(may_vacate && !squash_grant);
      out_br_mask = su.br_mask & ~in.io_brupdate_b1_resolve_mask;

      out_state = cur_state;
      out_uopc = su.uopc;
      out_lrs1_rtype = su.lrs1_rtype;
      out_lrs2_rtype = su.lrs2_rtype;
      out_uopc_changed = false;
      out_lrs1_changed = false;
      out_lrs2_changed = false;

      if (kill || br_killed) {
        out_state = kStateInvalid;
      } else if (may_vacate) {
        if (!squash_grant) out_state = kStateInvalid;
      } else if (grant && (cur_state == kStateValid2) && !squash_grant) {
        out_state = kStateValid1;
      }

      if (!kill && !may_vacate && grant && (cur_state == kStateValid2) && !squash_grant) {
        if (cur_p1) {
          out_uopc = boom::uopSTD;
          out_lrs1_rtype = boom::RT_X;
          out_uopc_changed = true;
          out_lrs1_changed = true;
        } else {
          out_lrs2_rtype = boom::RT_X;
          out_lrs2_changed = true;
        }
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   io_dis_uops_0_ready io_dis_uops_1_ready
    out.io_dis_uops_0_ready = q.dis_uops_0_ready ? 1 : 0;
    out.io_dis_uops_1_ready = q.dis_uops_1_ready ? 1 : 0;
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

    // issue-slot.scala:236-243 request logic across all slots
    const Q::SlotMask not_killed = in.io_flush_pipeline ? Q::SlotMask(0) : kValidSlotMask;
    const Q::SlotMask req_1 = q.valid_1 & q.p1 & q.p2 & q.p3 & q.ppred;
    const Q::SlotMask req_2 = q.valid_2 & (q.p1 | q.p2) & q.ppred;
    const Q::SlotMask req_mask = (req_1 | req_2) & not_killed;

    // issue-unit-age-ordered.scala:88-107 age-ordered issue select
    bool port_issued[Q::kIssueWidth] = {false, false};
    uint8_t port_slot[Q::kIssueWidth] = {0, 0};
    Q::SlotMask grant_mask = 0;

    LLMCPP_FOR_EACH_BIT(i, Q::kNumIssueSlots, req_mask) {
      if (!port_issued[0] || !port_issued[1]) {
        const uint16_t fu = q.slot_uop[i].fu_code;
        bool uop_issued = false;
        if (!port_issued[0] && (fu & in.io_fu_types_0) != 0) {
          grant_mask |= (Q::SlotMask(1) << i);
          port_issued[0] = true;
          port_slot[0] = (uint8_t)i;
          uop_issued = true;
        }
        if (!uop_issued && !port_issued[1] && (fu & in.io_fu_types_1) != 0) {
          grant_mask |= (Q::SlotMask(1) << i);
          port_issued[1] = true;
          port_slot[1] = (uint8_t)i;
          uop_issued = true;
        }
      }
    }
    t.grant_mask = grant_mask;

    out.io_iss_valids_0 = port_issued[0] ? 1 : 0;
    out.io_iss_valids_1 = port_issued[1] ? 1 : 0;
    if (port_issued[0]) {
      boom::MicroOp u0 = q.slot_uop[port_slot[0]];
      apply_slot_uop_issue_mux(q, port_slot[0], u0);
      IssueUnitCollapsing_2_io::store_io_iss_uops_0(out, u0);
    } else {
      IssueUnitCollapsing_2_io::store_io_iss_uops_0(out, null_uop());
    }
    if (port_issued[1]) {
      boom::MicroOp u1 = q.slot_uop[port_slot[1]];
      apply_slot_uop_issue_mux(q, port_slot[1], u1);
      IssueUnitCollapsing_2_io::store_io_iss_uops_1(out, u1);
    } else {
      IssueUnitCollapsing_2_io::store_io_iss_uops_1(out, null_uop());
    }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const Q::SlotMask valid_mask = q.valid_1 | q.valid_2;

    // issue-unit-age-ordered.scala:36-52 shift amounts for collapsing queue
    uint8_t shamts_oh[Q::kNumIssueSlots + Q::kDispatchWidth]{};
    shamts_oh[0] = 0;
    for (unsigned i = 1; i <= (unsigned)Q::kNumIssueSlots; ++i) {
      shamts_oh[i] = sat_counter_oh(shamts_oh[i - 1], !chisel::bit(valid_mask, i - 1));
    }
    shamts_oh[Q::kNumIssueSlots + 1] = sat_counter_oh(shamts_oh[Q::kNumIssueSlots], !in.io_dis_uops_0_valid);

    // Per-slot out_uop / will_be_valid for valid existing slots
    uint8_t out_state[Q::kNumIssueSlots]{};
    uint8_t out_uopc[Q::kNumIssueSlots]{};
    uint8_t out_lrs1_rtype[Q::kNumIssueSlots]{};
    uint8_t out_lrs2_rtype[Q::kNumIssueSlots]{};
    uint16_t out_br_mask[Q::kNumIssueSlots]{};
    bool out_uopc_changed[Q::kNumIssueSlots]{};
    bool out_lrs1_changed[Q::kNumIssueSlots]{};
    bool out_lrs2_changed[Q::kNumIssueSlots]{};

    uint32_t wbv_mask = 0;
    LLMCPP_FOR_EACH_BIT(i, Q::kNumIssueSlots, valid_mask) {
      bool wbv = false;
      eval_slot_update(in, q, t, (unsigned)i,
                       out_state[i], out_uopc[i], out_lrs1_rtype[i], out_lrs2_rtype[i],
                       out_br_mask[i], wbv, out_uopc_changed[i], out_lrs1_changed[i], out_lrs2_changed[i]);
      if (wbv) wbv_mask |= (1u << i);
    }

    // Dispatched uops will_be_valid (issue-unit-age-ordered.scala:57-61)
    if (in.io_dis_uops_0_valid && !in.io_dis_uops_0_bits_exception &&
        !in.io_dis_uops_0_bits_is_fence && !in.io_dis_uops_0_bits_is_fencei) {
      wbv_mask |= (1u << Q::kNumIssueSlots);
    }
    if (in.io_dis_uops_1_valid && !in.io_dis_uops_1_bits_exception &&
        !in.io_dis_uops_1_bits_is_fence && !in.io_dis_uops_1_bits_is_fencei) {
      wbv_mask |= (1u << (Q::kNumIssueSlots + 1));
    }

    // Preload dispatched uops only if valid (at most 2 per cycle)
    boom::MicroOp dis_pre[Q::kDispatchWidth]{};
    if (chisel::bit(wbv_mask, Q::kNumIssueSlots)) load_dis_uop(in, 0, dis_pre[0]);
    if (chisel::bit(wbv_mask, Q::kNumIssueSlots + 1)) load_dis_uop(in, 1, dis_pre[1]);

    // Determine in_uop routing, clear, and num_available (issue-unit-age-ordered.scala:64-82)
    uint32_t in_uop_valid_mask = 0;
    uint8_t in_uop_src[Q::kNumIssueSlots]{};
    unsigned num_available = 0;

    for (unsigned dst = 0; dst < (unsigned)Q::kNumIssueSlots; ++dst) {
      const bool clr = (shamts_oh[dst] != 0);
      bool in_v = false;
      uint8_t src_idx = (uint8_t)(dst + 1);
      for (unsigned j = 1; j <= (unsigned)Q::kDispatchWidth; ++j) {
        if (shamts_oh[dst + j] == (1u << (j - 1))) {
          in_v = chisel::bit(wbv_mask, dst + j);
          src_idx = (uint8_t)(dst + j);
        }
      }
      if (in_v) {
        in_uop_valid_mask |= (1u << dst);
        in_uop_src[dst] = src_idx;
      }
      if ((!chisel::bit(wbv_mask, dst) || clr) && !in_v) {
        ++num_available;
      }
    }

    // io_dis_uops_*_ready_REG updates unconditionally (IssueUnitCollapsing_2.sv:3310-3311)
    d.dis_uops_0_ready = (num_available > 0);
    d.dis_uops_1_ready = (num_available > 1);

    if (in.reset) {
      d.valid_1 = 0;
      d.valid_2 = 0;
      d.p1 = 0;
      d.p2 = 0;
      d.p3 = 0;
      d.ppred = 0;
      d.p1_poisoned = 0;
      d.p2_poisoned = 0;
      for (unsigned dst = 0; dst < (unsigned)Q::kNumIssueSlots; ++dst) {
        const auto& cur = q.slot_uop[dst];
        const uint16_t new_bm = cur.br_mask & ~in.io_brupdate_b1_resolve_mask;
        if (cur.uopc != 0 || cur.pdst != 0 || cur.bypassable != 0 || cur.uses_ldq != 0 ||
            cur.uses_stq != 0 || cur.dst_rtype != boom::RT_X || cur.fp_val != 0 || cur.br_mask != new_bm) {
          d.slot_uop.update(dst, [&](auto& e) {
            e.uopc = 0;
            e.pdst = 0;
            e.bypassable = 0;
            e.uses_ldq = 0;
            e.uses_stq = 0;
            e.dst_rtype = boom::RT_X;
            e.fp_val = 0;
            e.br_mask = new_bm;
          });
        }
      }
      return;
    }

    Q::SlotMask next_v1 = 0;
    Q::SlotMask next_v2 = 0;
    Q::SlotMask next_p1 = 0;
    Q::SlotMask next_p2 = 0;
    Q::SlotMask next_p3 = 0;
    Q::SlotMask next_ppred = q.ppred;
    Q::SlotMask next_p1_pois = 0;
    Q::SlotMask next_p2_pois = 0;

    const Q::SlotMask active_dst = (Q::SlotMask)(valid_mask | in_uop_valid_mask);
    LLMCPP_FOR_EACH_BIT(dst, Q::kNumIssueSlots, active_dst) {
      const bool in_v = chisel::bit(in_uop_valid_mask, dst);
      const bool clr = (shamts_oh[dst] != 0);

      uint8_t dst_state = kStateInvalid;
      uint8_t next_prs1 = 0, next_prs2 = 0, next_prs3 = 0;
      uint8_t next_lrs1_rt = 0, next_lrs2_rt = 0;
      bool base_p1 = false, base_p2 = false, base_p3 = false, base_pp = false;
      bool base_p1_pois = false, base_p2_pois = false;

      if (in_v) {
        const unsigned src = in_uop_src[dst];
        if (src < (unsigned)Q::kNumIssueSlots) {
          const auto& su = q.slot_uop[src];
          dst_state = in.io_flush_pipeline ? kStateInvalid : out_state[src];
          next_prs1 = su.prs1;
          next_prs2 = su.prs2;
          next_prs3 = su.prs3;
          next_lrs1_rt = out_lrs1_rtype[src];
          next_lrs2_rt = out_lrs2_rtype[src];
          base_p1 = chisel::bit(q.p1, src);
          base_p2 = chisel::bit(q.p2, src);
          base_p3 = chisel::bit(q.p3, src);
          base_pp = chisel::bit(q.ppred, src);
          base_p1_pois = chisel::bit(q.p1_poisoned, src);
          base_p2_pois = chisel::bit(q.p2_poisoned, src);

          const uint8_t s_iw = out_state[src];
          const uint8_t s_uopc = out_uopc[src];
          const uint16_t s_bm = out_br_mask[src];
          d.slot_uop.update((int)dst, [&](auto& e) {
            e = q.slot_uop[src];
            e.iw_state = s_iw;
            e.uopc = s_uopc;
            e.lrs1_rtype = next_lrs1_rt;
            e.lrs2_rtype = next_lrs2_rt;
            e.br_mask = s_bm;
            e.prs1_busy = base_p1 ? 0 : 1;
            e.prs2_busy = base_p2 ? 0 : 1;
            e.prs3_busy = base_p3 ? 0 : 1;
            e.ppred_busy = base_pp ? 0 : 1;
            e.iw_p1_poisoned = base_p1_pois ? 1 : 0;
            e.iw_p2_poisoned = base_p2_pois ? 1 : 0;
          });
        } else {
          const unsigned dw = src - (unsigned)Q::kNumIssueSlots;
          const auto& du = dis_pre[dw];
          dst_state = in.io_flush_pipeline ? kStateInvalid : du.iw_state;
          next_prs1 = du.prs1;
          next_prs2 = du.prs2;
          next_prs3 = du.prs3;
          next_lrs1_rt = du.lrs1_rtype;
          next_lrs2_rt = du.lrs2_rtype;
          base_p1 = !du.prs1_busy;
          base_p2 = !du.prs2_busy;
          base_p3 = true;
          base_pp = true;
          base_p1_pois = false;
          base_p2_pois = false;
          d.slot_uop.set((int)dst, du);
        }
        if (base_pp) next_ppred |= (Q::SlotMask(1) << dst);
        else next_ppred &= ~(Q::SlotMask(1) << dst);
      } else {
        // Existing valid slot staying in place
        const auto& su = q.slot_uop[dst];
        dst_state = clr ? kStateInvalid : out_state[dst];
        next_prs1 = su.prs1;
        next_prs2 = su.prs2;
        next_prs3 = su.prs3;
        next_lrs1_rt = su.lrs1_rtype;
        next_lrs2_rt = su.lrs2_rtype;
        base_p1 = chisel::bit(q.p1, dst);
        base_p2 = chisel::bit(q.p2, dst);
        base_p3 = chisel::bit(q.p3, dst);
        base_p1_pois = chisel::bit(q.p1_poisoned, dst);
        base_p2_pois = chisel::bit(q.p2_poisoned, dst);

        const bool bm_changed = (su.br_mask != out_br_mask[dst]);
        if (bm_changed || out_uopc_changed[dst] || out_lrs1_changed[dst] || out_lrs2_changed[dst]) {
          const uint16_t s_bm = out_br_mask[dst];
          const bool uopc_c = out_uopc_changed[dst];
          const bool lrs1_c = out_lrs1_changed[dst];
          const bool lrs2_c = out_lrs2_changed[dst];
          d.slot_uop.update((int)dst, [&](auto& e) {
            e.br_mask = s_bm;
            if (uopc_c) e.uopc = boom::uopSTD;
            if (lrs1_c) e.lrs1_rtype = boom::RT_X;
            if (lrs2_c) e.lrs2_rtype = boom::RT_X;
          });
        }
      }

      if (dst_state == kStateValid1) next_v1 |= (Q::SlotMask(1) << dst);
      else if (dst_state == kStateValid2) next_v2 |= (Q::SlotMask(1) << dst);

      const bool ldmiss_p1 = in.io_ld_miss && base_p1_pois;
      const bool ldmiss_p2 = in.io_ld_miss && base_p2_pois;
      const bool spec_p1 = in.io_spec_ld_wakeup_0_valid &&
                           in.io_spec_ld_wakeup_0_bits == next_prs1 &&
                           next_lrs1_rt == boom::RT_FIX;
      const bool spec_p2 = in.io_spec_ld_wakeup_0_valid &&
                           in.io_spec_ld_wakeup_0_bits == next_prs2 &&
                           next_lrs2_rt == boom::RT_FIX;
      const bool new_p1 = spec_p1 || wakeup_hit(in, next_prs1) || (!ldmiss_p1 && base_p1);
      const bool new_p2 = spec_p2 || wakeup_hit(in, next_prs2) || (!ldmiss_p2 && base_p2);
      const bool new_p3 = wakeup_hit(in, next_prs3) || base_p3;

      if (new_p1) next_p1 |= (Q::SlotMask(1) << dst);
      if (new_p2) next_p2 |= (Q::SlotMask(1) << dst);
      if (new_p3) next_p3 |= (Q::SlotMask(1) << dst);
      if (spec_p1) next_p1_pois |= (Q::SlotMask(1) << dst);
      if (spec_p2) next_p2_pois |= (Q::SlotMask(1) << dst);
    }

    d.valid_1 = next_v1;
    d.valid_2 = next_v2;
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
