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
    static constexpr int numIssueSlots = boom_cfg::kIssueParams_numEntries_0;
    static constexpr int issueWidth = boom_cfg::kIssueParams_issueWidth_0;
    static constexpr int dispatchWidth = boom_cfg::kDispatchWidth;
    using SlotMask = boom_cfg::uint_for_t<numIssueSlots>;

    llmcpp::DArr<boom::MicroOp, numIssueSlots> slot_uop;
    SlotMask valid{}, valid_2{};
    SlotMask p1{}, p2{};
    SlotMask p1_poisoned{}, p2_poisoned{};
    unsigned num_available{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    Q::SlotMask grant{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // IssueSlot and IssueUnitCollapsing: ph_state exposes registered dispatch
    // readiness; ph_0 selects the oldest compatible request. ph_next applies
    // grants, compacts the queue and wakes the operands of its next occupants.
    using SlotMask = Q::SlotMask;
    static constexpr int numIssueSlots = Q::numIssueSlots;
    static constexpr int maxShift = Q::dispatchWidth;
    static constexpr unsigned s_valid_1 = 1;
    static constexpr unsigned s_valid_2 = 2;

    struct Wakeup {
      bool valid;
      unsigned pdst;
    };

    // issue-slot.scala:130,227,260 — a grant can vacate a slot or leave half
    // of a split store. A branch kill changes the traveling state, but not
    // will_be_valid (and thus not this cycle's dispatch space calculation).
    LLMCPP_HELPER SlotMask will_be_valid(const In& in, const Q& q, SlotMask grant) {
      const SlotMask squash_grant = in.io_ld_miss ? q.p1_poisoned | q.p2_poisoned : 0;
      const SlotMask may_vacate = grant & (~q.valid_2 | (q.p1 & q.p2));
      return q.valid & ~(may_vacate & ~squash_grant);
    }

    // issue-slot.scala:142 — the other half of a split store remains queued.
    LLMCPP_HELPER void finish_half(boom::MicroOp& uop, bool p1) {
      if (p1) {
        uop.uopc = boom::uopSTD;
        uop.lrs1_rtype = boom::RT_X;
      } else {
        uop.lrs2_rtype = boom::RT_X;
      }
    }

    // issue-slot.scala:159 — a load miss undoes speculative readiness before
    // normal and speculative wakeups are applied. Poison lasts one cycle.
    // The RTL ties dispatched prs3_busy and ppred_busy low and has no predicate
    // wakeup in this instance, so both operands stay ready in every valid slot.
    template <unsigned N>
    LLMCPP_HELPER void wakeup(const In& in, const Wakeup (&ports)[N], D& d,
                              SlotMask slot, const boom::MicroOp& uop,
                              bool p1, bool p2, bool p1_poisoned, bool p2_poisoned) {
      const bool spec_p1 = in.io_spec_ld_wakeup_0_valid &&
          in.io_spec_ld_wakeup_0_bits == uop.prs1 && uop.lrs1_rtype == boom::RT_FIX;
      const bool spec_p2 = in.io_spec_ld_wakeup_0_valid &&
          in.io_spec_ld_wakeup_0_bits == uop.prs2 && uop.lrs2_rtype == boom::RT_FIX;
      p1 = spec_p1 || (p1 && !(in.io_ld_miss && p1_poisoned));
      p2 = spec_p2 || (p2 && !(in.io_ld_miss && p2_poisoned));
      for (const auto& port : ports) {
        p1 |= port.valid && port.pdst == uop.prs1;
        p2 |= port.valid && port.pdst == uop.prs2;
      }
      if (p1) d.p1 |= slot;
      if (p2) d.p2 |= slot;
      if (spec_p1) d.p1_poisoned |= slot;
      if (spec_p2) d.p2_poisoned |= slot;
    }

    // issue-slot.scala:240,280 — request with all operands for a single uop,
    // or with at least one half ready for a split store.
    LLMCPP_HELPER SlotMask requests(const Q& q) {
      return q.valid & ((q.p1 & q.p2) | (q.valid_2 & (q.p1 | q.p2)));
    }

    LLMCPP_HELPER void issue_uop(const Q& q, unsigned index, Out_0& out) {
      IssueUnitCollapsing_1_io::store_io_iss_uops_0(out, q.slot_uop[index]);
      out.io_iss_uops_0_iw_p1_poisoned = chisel::bit(q.p1_poisoned, index);
      out.io_iss_uops_0_iw_p2_poisoned = chisel::bit(q.p2_poisoned, index);
      if (chisel::bit(q.valid_2, index)) {
        const bool p1 = chisel::bit(q.p1, index);
        const bool p2 = chisel::bit(q.p2, index);
        if (p1 && !p2) out.io_iss_uops_0_lrs2_rtype = boom::RT_X;
        if (p2 && !p1) {
          out.io_iss_uops_0_uopc = boom::uopSTD;
          out.io_iss_uops_0_lrs1_rtype = boom::RT_X;
        }
      }
    }

    // issue-unit-age-ordered.scala:36,59 — only slots empty at the start of
    // the cycle contribute to shift distance; new vacancies count for ready.
    LLMCPP_HELPER unsigned shift_amount(SlotMask vacant, unsigned index) {
      const unsigned holes = chisel::PopCount<numIssueSlots>(vacant & chisel::low_mask(index));
      return holes < maxShift ? holes : maxShift;
    }

    // issue-unit-age-ordered.scala:59 — prepare a traveling uop using the
    // old slot's readiness, not the readiness latched with its payload.
    template <unsigned N>
    LLMCPP_HELPER void collapse_slots(const In& in, const Q& q, D& d,
                                      const Wakeup (&ports)[N], SlotMask surviving,
                                      SlotMask grant, SlotMask vacant) {
      const SlotMask partial = grant & surviving & q.valid_2 &
          ~(in.io_ld_miss ? q.p1_poisoned | q.p2_poisoned : 0);
      chisel::for_each_set(surviving, [&](unsigned src) {
        const auto& uop = q.slot_uop[src];
        if (uop.br_mask & in.io_brupdate_b1_mispredict_mask) return;

        const unsigned dst = src - shift_amount(vacant, src);
        const SlotMask slot = chisel::onehot(dst);
        const bool p1 = chisel::bit(q.p1, src);
        const bool p2 = chisel::bit(q.p2, src);
        const bool p1_poisoned = chisel::bit(q.p1_poisoned, src);
        const bool p2_poisoned = chisel::bit(q.p2_poisoned, src);
        const bool split = chisel::bit(partial, src);
        const bool valid_2 = chisel::bit(q.valid_2, src) && !split;
        const auto br_mask = uop.br_mask & ~in.io_brupdate_b1_resolve_mask;
        d.valid |= slot;
        if (valid_2) d.valid_2 |= slot;
        if (dst != src) {
          auto& moved = d.slot_uop.at(dst);
          moved = uop;
          moved.iw_state = valid_2 ? s_valid_2 : s_valid_1;
          moved.br_mask = br_mask;
          moved.prs1_busy = !p1;
          moved.prs2_busy = !p2;
          if (split) finish_half(moved, p1);
          wakeup(in, ports, d, slot, moved, p1, p2, p1_poisoned, p2_poisoned);
        } else {
          // A stationary slot's wakeup comparators see its pre-grant types.
          wakeup(in, ports, d, slot, uop, p1, p2, p1_poisoned, p2_poisoned);
          if (br_mask != uop.br_mask) d.slot_uop.at(dst).br_mask = br_mask;
          if (split) finish_half(d.slot_uop.at(dst), p1);
        }
      });
    }

    // issue-unit.scala: dispatch preprocessing for the memory queue. A store
    // with a noninteger data operand issues only its address from this queue.
    LLMCPP_HELPER void prepare_dispatch(boom::MicroOp& uop) {
      uop.iw_state = s_valid_1;
      if (uop.uopc == boom::uopAMO_AG ||
          (uop.uopc == boom::uopSTA && uop.lrs2_rtype == boom::RT_FIX)) {
        uop.iw_state = s_valid_2;
      } else if (uop.uopc == boom::uopSTA) {
        uop.lrs2_rtype = boom::RT_X;
        uop.prs2_busy = false;
      }
    }

    // issue-unit-age-ordered.scala:59,80 — dispatch valids contribute to the
    // vacancy count even when their payloads are filtered out of the queue.
    template <unsigned N>
    LLMCPP_HELPER SlotMask dispatch(const In& in, const Wakeup (&ports)[N], D& d,
                                     SlotMask vacant, bool killed) {
      const bool valid[maxShift] = {in.io_dis_uops_0_valid != 0, in.io_dis_uops_1_valid != 0};
      const bool enqueue[maxShift] = {
          valid[0] && !in.io_dis_uops_0_bits_exception &&
              !in.io_dis_uops_0_bits_is_fence && !in.io_dis_uops_0_bits_is_fencei,
          valid[1] && !in.io_dis_uops_1_bits_exception &&
              !in.io_dis_uops_1_bits_is_fence && !in.io_dis_uops_1_bits_is_fencei,
      };
      unsigned shift = shift_amount(vacant, numIssueSlots);
      SlotMask occupied = 0;
      for (unsigned lane = 0; lane < maxShift; ++lane) {
        if (enqueue[lane] && shift > lane) {
          const unsigned dst = numIssueSlots + lane - shift;
          const SlotMask slot = chisel::onehot(dst);
          occupied |= slot;
          if (!killed) {
            auto& uop = d.slot_uop.at(dst);
            // Zero the compiler-elided fields when replacing a vacated slot.
            uop = {};
            if (lane == 0) IssueUnitCollapsing_1_io::load_io_dis_uops_0_bits(in, uop);
            else IssueUnitCollapsing_1_io::load_io_dis_uops_1_bits(in, uop);
            prepare_dispatch(uop);
            d.valid |= slot;
            if (uop.iw_state == s_valid_2) d.valid_2 |= slot;
            wakeup(in, ports, d, slot, uop, !uop.prs1_busy, !uop.prs2_busy, false, false);
          }
        }
        if (!valid[lane] && shift < maxShift) ++shift;
      }
      return occupied;
    }

    // issue-unit-age-ordered.scala:91 — the single memory port is assigned to
    // the oldest ready slot that supports its functional-unit mask.
    LLMCPP_HELPER SlotMask select_issue(const In_0& in, const Q& q, Out_0& out) {
      static_assert(Q::issueWidth == 1);
      if (!in.io_flush_pipeline) {
        for (SlotMask pending = requests(q); pending; pending &= pending - 1) {
          const unsigned index = chisel::lowest_set(pending);
          if (q.slot_uop[index].fu_code & in.io_fu_types_0) {
            out.io_iss_valids_0 = true;
            issue_uop(q, index, out);
            return chisel::onehot(index);
          }
        }
      }
      // The null issue payload is defined even while issue valid is low.
      boom::MicroOp null_uop{};
      null_uop.dst_rtype = null_uop.lrs1_rtype = null_uop.lrs2_rtype = boom::RT_X;
      IssueUnitCollapsing_1_io::store_io_iss_uops_0(out, null_uop);
      out.io_iss_valids_0 = false;
      return 0;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   io_dis_uops_0_ready io_dis_uops_1_ready
    out.io_dis_uops_0_ready = q.num_available > 0;
    out.io_dis_uops_1_ready = q.num_available > 1;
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
    t.grant = select_issue(in, q, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const SlotMask vacant = chisel::low_mask(numIssueSlots) & ~q.valid;
    const SlotMask surviving = will_be_valid(in, q, t.grant);
    const bool killed = in.reset || in.io_flush_pipeline;
    const Wakeup ports[] = {
        {in.io_wakeup_ports_0_valid != 0, in.io_wakeup_ports_0_bits_pdst},
        {in.io_wakeup_ports_1_valid != 0, in.io_wakeup_ports_1_bits_pdst},
        {in.io_wakeup_ports_2_valid != 0, in.io_wakeup_ports_2_bits_pdst},
        {in.io_wakeup_ports_3_valid != 0, in.io_wakeup_ports_3_bits_pdst},
        {in.io_wakeup_ports_4_valid != 0, in.io_wakeup_ports_4_bits_pdst},
    };
    d.valid = d.valid_2 = 0;
    d.p1 = d.p2 = d.p1_poisoned = d.p2_poisoned = 0;
    if (!killed) collapse_slots(in, q, d, ports, surviving, t.grant, vacant);
    const SlotMask dispatched = dispatch(in, ports, d, vacant, killed);
    // issue-unit-age-ordered.scala:80 — ready does not account for a branch
    // kill or flush until the resulting invalid slots are visible next cycle.
    d.num_available = numIssueSlots - chisel::PopCount<numIssueSlots>(surviving) -
        chisel::PopCount<numIssueSlots>(dispatched);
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
