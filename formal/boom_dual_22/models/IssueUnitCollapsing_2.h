// IssueUnitCollapsing_2 model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module IssueUnitCollapsing_2, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/IssueUnitCollapsing_2_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "llmcpp_dual.h"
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
    enum : int {
      numIssueSlots = boom_cfg::kIssueParams_numEntries_1,
      dispatchWidth = boom_cfg::kDispatchWidth,
      issueWidth = boom_cfg::kIssueParams_issueWidth_1
    };
    using SlotMask = boom_cfg::uint_for_t<numIssueSlots>;
    struct SlotTag {};
    llmcpp::SmallTab<boom::MicroOp, numIssueSlots, SlotTag> slot_uop;
    SlotMask valid{}, valid_2{}, p1{}, p2{}, p1_poisoned{}, p2_poisoned{};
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
    // IssueSlot and IssueUnitCollapsing: state publishes registered dispatch credit,
    // phase 0 selects issues, and next compacts entries and applies wakeups.
    static constexpr int numIssueSlots = Q::numIssueSlots;
    static constexpr int dispatchWidth = Q::dispatchWidth;
    static constexpr int issueWidth = Q::issueWidth;
    static constexpr int maxShift = dispatchWidth;
    static constexpr unsigned s_valid_1 = 1, s_valid_2 = 2;
    static constexpr auto slot_mask = chisel::low_mask(numIssueSlots);

    // issue-slot.scala:239 Request logic. p3 and ppred are ready on every
    // live entry: dispatch ties both busy inputs low, and neither is poisoned.
    LLMCPP_HELPER auto requests(const In_0& in, const Q& q) {
        return in.io_flush_pipeline ? 0 : q.valid & ((q.p1 & q.p2) | (q.valid_2 & (q.p1 | q.p2)));
    }

    // issue-slot.scala:253 Issue payload, including the half of a split store.
    template <int port>
    LLMCPP_HELPER void issue_null(Out_0& out) {
        boom::MicroOp null_uop{};
        null_uop.dst_rtype = null_uop.lrs1_rtype = null_uop.lrs2_rtype = boom::RT_X;
        if constexpr (port == 0) IssueUnitCollapsing_2_io::store_io_iss_uops_0(out, null_uop);
        else IssueUnitCollapsing_2_io::store_io_iss_uops_1(out, null_uop);
    }

    template <int port>
    LLMCPP_HELPER void issue_uop(const Q& q, unsigned index, Out_0& out) {
        if constexpr (port == 0) {
            IssueUnitCollapsing_2_io::store_io_iss_uops_0(out, q.slot_uop[index]);
            out.io_iss_uops_0_iw_p1_poisoned = chisel::bit(q.p1_poisoned, index);
            out.io_iss_uops_0_iw_p2_poisoned = chisel::bit(q.p2_poisoned, index);
            if (chisel::bit(q.valid_2, index)) {
                if (!chisel::bit(q.p1, index)) {
                    out.io_iss_uops_0_uopc = boom::uopSTD;
                    out.io_iss_uops_0_lrs1_rtype = boom::RT_X;
                } else if (!chisel::bit(q.p2, index)) {
                    out.io_iss_uops_0_lrs2_rtype = boom::RT_X;
                }
            }
        } else {
            IssueUnitCollapsing_2_io::store_io_iss_uops_1(out, q.slot_uop[index]);
            out.io_iss_uops_1_iw_p1_poisoned = chisel::bit(q.p1_poisoned, index);
            out.io_iss_uops_1_iw_p2_poisoned = chisel::bit(q.p2_poisoned, index);
            if (chisel::bit(q.valid_2, index)) {
                if (!chisel::bit(q.p1, index)) {
                    out.io_iss_uops_1_uopc = boom::uopSTD;
                    out.io_iss_uops_1_lrs1_rtype = boom::RT_X;
                } else if (!chisel::bit(q.p2, index)) {
                    out.io_iss_uops_1_lrs2_rtype = boom::RT_X;
                }
            }
        }
    }

    // issue-unit-age-ordered.scala:91 Allocate the oldest compatible request
    // to the first available port, giving each entry at most one grant.
    LLMCPP_HELPER void issue_select(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
        const unsigned fu0 = in.io_fu_types_0, fu1 = in.io_fu_types_1;
        bool has0 = false, has1 = false;
        LLMCPP_FOR_EACH_BIT(index, numIssueSlots, requests(in, q)) {
            const auto fu_code = q.slot_uop[index].fu_code;
            if (!has0 && (fu_code & fu0)) {
                has0 = true;
                t.grant |= chisel::onehot(index);
                issue_uop<0>(q, index, out);
                if (has1) break;
            } else if (!has1 && (fu_code & fu1)) {
                has1 = true;
                t.grant |= chisel::onehot(index);
                issue_uop<1>(q, index, out);
                if (has0) break;
            }
        }
        out.io_iss_valids_0 = has0;
        out.io_iss_valids_1 = has1;
        if (!has0) issue_null<0>(out);
        if (!has1) issue_null<1>(out);
    }

    // issue-slot.scala:123 Grant consumes a single uop or leaves the other
    // half of a split store. A speculative-load miss squashes the grant.
    LLMCPP_HELPER auto effective_grants(const In& in, const Q& q, const Tmp& t) {
        return t.grant & ~(in.io_ld_miss ? q.p1_poisoned | q.p2_poisoned : 0);
    }

    // issue-slot.scala:161 Wakeups compare against the incoming uop if moved,
    // otherwise against the old slot's operands (before any partial grant).
    struct Wakeup {
        unsigned pdst;
        bool valid;
    };
    LLMCPP_HELPER bool matches(unsigned prs, const Wakeup& wakeup) {
        return wakeup.valid && wakeup.pdst == prs;
    }
    LLMCPP_HELPER void wakeup_operands(const In& in, D& d, unsigned index, const boom::MicroOp& uop,
                                       bool p1, bool p2, bool poison1, bool poison2,
                                       unsigned rtype1, unsigned rtype2, const Wakeup (&wakeups)[5]) {
        p1 &= !(in.io_ld_miss && poison1);
        p2 &= !(in.io_ld_miss && poison2);
        for (const auto& wakeup : wakeups) {
            p1 |= matches(uop.prs1, wakeup);
            p2 |= matches(uop.prs2, wakeup);
        }
        const auto bit = chisel::onehot(index);
        const Wakeup spec_ld{in.io_spec_ld_wakeup_0_bits, in.io_spec_ld_wakeup_0_valid != 0};
        const bool spec1 = rtype1 == boom::RT_FIX && matches(uop.prs1, spec_ld);
        const bool spec2 = rtype2 == boom::RT_FIX && matches(uop.prs2, spec_ld);
        if (spec1) d.p1_poisoned |= bit;
        if (spec2) d.p2_poisoned |= bit;
        if (p1 || spec1) d.p1 |= bit;
        if (p2 || spec2) d.p2 |= bit;
    }

    // issue-slot.scala:226 Resolve branch tags on the resident uop before
    // moving it; a mispredict invalidates it but does not affect will_be_valid.
    LLMCPP_HELPER void update_slot(const In& in, const Q& q, D& d, unsigned src,
                                   unsigned shift, bool partial, const Wakeup (&wakeups)[5]) {
        const auto uop = q.slot_uop[src];
        if (uop.br_mask & in.io_brupdate_b1_mispredict_mask) return;
        const unsigned dst = src - shift;
        const auto br_mask = uop.br_mask & ~in.io_brupdate_b1_resolve_mask;
        const auto src_bit = chisel::onehot(src);
        const auto dst_bit = chisel::onehot(dst);
        const bool p1 = q.p1 & src_bit, p2 = q.p2 & src_bit;
        const bool poison1 = q.p1_poisoned & src_bit, poison2 = q.p2_poisoned & src_bit;
        const bool split = q.valid_2 & src_bit;
        const auto rtype1 = partial && p1 ? boom::RT_X : uop.lrs1_rtype;
        const auto rtype2 = partial && !p1 ? boom::RT_X : uop.lrs2_rtype;
        d.valid |= dst_bit;
        if (split && !partial) d.valid_2 |= dst_bit;
        if (shift != 0) {
            boom::MicroOp incoming = uop;
            incoming.iw_state = split && !partial ? s_valid_2 : s_valid_1;
            incoming.prs1_busy = !p1;
            incoming.prs2_busy = !p2;
            incoming.br_mask = br_mask;
            incoming.lrs1_rtype = rtype1;
            incoming.lrs2_rtype = rtype2;
            if (partial && p1) incoming.uopc = boom::uopSTD;
            if (shift == 1 && src >= 1) d.slot_uop.set(src - 1, incoming);
            else if (shift == 2 && src >= 2) d.slot_uop.set(src - 2, incoming);
        } else {
            if (br_mask != uop.br_mask || partial) {
                boom::MicroOp resident = uop;
                resident.br_mask = br_mask;
                if (partial && p1) {
                    resident.uopc = boom::uopSTD;
                    resident.lrs1_rtype = rtype1;
                }
                if (partial && !p1) resident.lrs2_rtype = rtype2;
                d.slot_uop.set(src, resident);
            }
        }
        wakeup_operands(in, d, dst, uop, p1, p2, poison1, poison2,
                        shift == 0 ? uop.lrs1_rtype : rtype1,
                        shift == 0 ? uop.lrs2_rtype : rtype2, wakeups);
    }

    // issue-unit.scala Dispatch initializes issue state and strips the FP
    // data half of a store from this integer queue.
    LLMCPP_HELPER void insert_dispatch(const In& in, D& d, unsigned lane, unsigned dst,
                                      const Wakeup (&wakeups)[5]) {
        boom::MicroOp incoming{};
        if (lane == 0) IssueUnitCollapsing_2_io::load_io_dis_uops_0_bits(in, incoming);
        else IssueUnitCollapsing_2_io::load_io_dis_uops_1_bits(in, incoming);
        const bool split = (incoming.uopc == boom::uopSTA && incoming.lrs2_rtype == boom::RT_FIX)
                        || incoming.uopc == boom::uopAMO_AG;
        if (incoming.uopc == boom::uopSTA && !split) {
            incoming.lrs2_rtype = boom::RT_X;
            incoming.prs2_busy = false;
        }
        incoming.iw_state = split ? s_valid_2 : s_valid_1;
        if (dst == numIssueSlots - 2) d.slot_uop.set(numIssueSlots - 2, incoming);
        else if (dst == numIssueSlots - 1) d.slot_uop.set(numIssueSlots - 1, incoming);
        const auto bit = chisel::onehot(dst);
        d.valid |= bit;
        if (split) d.valid_2 |= bit;
        wakeup_operands(in, d, dst, incoming, !incoming.prs1_busy, !incoming.prs2_busy,
                        false, false, incoming.lrs1_rtype, incoming.lrs2_rtype, wakeups);
    }

    // issue-unit-age-ordered.scala:33 Saturated count of preceding holes.
    LLMCPP_HELPER unsigned shamt(uint64_t vacants, unsigned index) {
        const auto holes = chisel::PopCount<numIssueSlots + dispatchWidth>(vacants & chisel::low_mask(index));
        return holes < maxShift ? holes : maxShift;
    }

    // issue-unit-age-ordered.scala:59 Move surviving entries and count the
    // empty destinations. Only *current* vacancies contribute to shifts.
    LLMCPP_HELPER void collapse(const In& in, const Q& q, const Tmp& t, D& d) {
        const auto grants = effective_grants(in, q, t);
        const auto partial = grants & q.valid_2 & ~(q.p1 & q.p2);
        const uint64_t will_be_valid = q.valid & ~(grants & ~partial);
        const uint64_t vacants = (slot_mask & ~q.valid) |
                                 (in.io_dis_uops_0_valid ? 0 : chisel::onehot(numIssueSlots));
        const auto clear = vacants ? slot_mask & ~chisel::low_mask(chisel::lowest_set(vacants) + 1) : 0;
        const bool write_slots = !in.reset && !in.io_flush_pipeline;
        const Wakeup wakeups[] = {
            {in.io_wakeup_ports_0_bits_pdst, in.io_wakeup_ports_0_valid != 0},
            {in.io_wakeup_ports_1_bits_pdst, in.io_wakeup_ports_1_valid != 0},
            {in.io_wakeup_ports_2_bits_pdst, in.io_wakeup_ports_2_valid != 0},
            {in.io_wakeup_ports_3_bits_pdst, in.io_wakeup_ports_3_valid != 0},
            {in.io_wakeup_ports_4_bits_pdst, in.io_wakeup_ports_4_valid != 0},
        };
        d.valid = d.valid_2 = d.p1 = d.p2 = d.p1_poisoned = d.p2_poisoned = 0;
        uint64_t incoming = 0;
        LLMCPP_FOR_EACH_BIT(src, numIssueSlots, will_be_valid) {
            const auto shift = shamt(vacants, src);
            const auto dst = src - shift;
            if (shift) incoming |= chisel::onehot(dst);
            if (write_slots) update_slot(in, q, d, src, shift, chisel::bit(partial, src), wakeups);
        }
        const bool dispatch_valid[dispatchWidth] = {
            in.io_dis_uops_0_valid && !in.io_dis_uops_0_bits_exception &&
            !in.io_dis_uops_0_bits_is_fence && !in.io_dis_uops_0_bits_is_fencei,
            in.io_dis_uops_1_valid && !in.io_dis_uops_1_bits_exception &&
            !in.io_dis_uops_1_bits_is_fence && !in.io_dis_uops_1_bits_is_fencei,
        };
        for (unsigned lane = 0; lane < dispatchWidth; ++lane) {
            if (!dispatch_valid[lane]) continue;
            const auto src = numIssueSlots + lane;
            const auto dst = src - shamt(vacants, src);
            if (dst >= numIssueSlots) continue;
            incoming |= chisel::onehot(dst);
            if (write_slots) insert_dispatch(in, d, lane, dst, wakeups);
        }
        // issue-unit-age-ordered.scala:81 RegNext of available slots, without reset.
        d.num_available = chisel::PopCount<numIssueSlots>((~will_be_valid | clear) & ~incoming);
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
    issue_select(in, q, t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    collapse(in, q, t, d);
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
