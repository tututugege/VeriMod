// Rob model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module Rob, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/Rob_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "llmcpp_dual.h"
#include "gen/Rob_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/Rob_io.h"
struct Rob {
  using In = Rob_In; using Out = Rob_Out; using Care = Rob_Care; using Out_S = Rob_Out_S;
  using In_0 = Rob_In_0; using Out_0 = Rob_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
    enum : int {
      kNumRobEntries = boom_cfg::kNumRobEntries,
      kMaxBrCount = boom_cfg::kMaxBrCount
    };
    enum State { s_reset, s_normal, s_rollback, s_wait_till_empty };
    using EntryMask = boom_cfg::uint_for_t<kNumRobEntries>;
    State rob_state = s_reset;
    unsigned rob_head = 0, rob_head_lsb = 0;
    unsigned rob_tail = 0, rob_tail_lsb = 0;
    bool maybe_full = false, r_partial_row = false;
    bool exception_delay = false, exception_delay2 = false;
    bool com_load_is_at_rob_head = false;

    EntryMask rob_val = 0, rob_bsy = 0, rob_exception = 0, rob_predicated = 0;
    struct RobUop {
      uint16_t br_mask{};
      uint8_t debug_fsrc{}, dst_rtype{}, edge_inst{}, flush_on_commit{}, fp_val{};
      uint8_t ftq_idx{}, is_br{}, is_fencei{}, is_jal{}, is_jalr{}, is_rvc{}, is_sys_pc2epc{};
      uint8_t ldst{}, ldst_val{}, pc_lob{}, pdst{}, stale_pdst{}, uopc{}, uses_ldq{}, uses_stq{};
    };
    template <class InT> static inline void load_enq0(const InT& in, RobUop& v) {
      v.uopc = in.io_enq_uops_0_uopc; v.is_rvc = in.io_enq_uops_0_is_rvc; v.is_br = in.io_enq_uops_0_is_br;
      v.is_jalr = in.io_enq_uops_0_is_jalr; v.is_jal = in.io_enq_uops_0_is_jal; v.br_mask = in.io_enq_uops_0_br_mask;
      v.ftq_idx = in.io_enq_uops_0_ftq_idx; v.edge_inst = in.io_enq_uops_0_edge_inst; v.pc_lob = in.io_enq_uops_0_pc_lob;
      v.pdst = in.io_enq_uops_0_pdst; v.stale_pdst = in.io_enq_uops_0_stale_pdst; v.is_fencei = in.io_enq_uops_0_is_fencei;
      v.uses_ldq = in.io_enq_uops_0_uses_ldq; v.uses_stq = in.io_enq_uops_0_uses_stq; v.is_sys_pc2epc = in.io_enq_uops_0_is_sys_pc2epc;
      v.flush_on_commit = in.io_enq_uops_0_flush_on_commit; v.ldst = in.io_enq_uops_0_ldst; v.ldst_val = in.io_enq_uops_0_ldst_val;
      v.dst_rtype = in.io_enq_uops_0_dst_rtype; v.fp_val = in.io_enq_uops_0_fp_val; v.debug_fsrc = in.io_enq_uops_0_debug_fsrc;
    }
    template <class InT> static inline void load_enq1(const InT& in, RobUop& v) {
      v.uopc = in.io_enq_uops_1_uopc; v.is_rvc = in.io_enq_uops_1_is_rvc; v.is_br = in.io_enq_uops_1_is_br;
      v.is_jalr = in.io_enq_uops_1_is_jalr; v.is_jal = in.io_enq_uops_1_is_jal; v.br_mask = in.io_enq_uops_1_br_mask;
      v.ftq_idx = in.io_enq_uops_1_ftq_idx; v.edge_inst = in.io_enq_uops_1_edge_inst; v.pc_lob = in.io_enq_uops_1_pc_lob;
      v.pdst = in.io_enq_uops_1_pdst; v.stale_pdst = in.io_enq_uops_1_stale_pdst; v.is_fencei = in.io_enq_uops_1_is_fencei;
      v.uses_ldq = in.io_enq_uops_1_uses_ldq; v.uses_stq = in.io_enq_uops_1_uses_stq; v.is_sys_pc2epc = in.io_enq_uops_1_is_sys_pc2epc;
      v.flush_on_commit = in.io_enq_uops_1_flush_on_commit; v.ldst = in.io_enq_uops_1_ldst; v.ldst_val = in.io_enq_uops_1_ldst_val;
      v.dst_rtype = in.io_enq_uops_1_dst_rtype; v.fp_val = in.io_enq_uops_1_fp_val; v.debug_fsrc = in.io_enq_uops_1_debug_fsrc;
    }
    struct UopTag {};
    struct FflagsTag {};
    llmcpp::SmallTab<RobUop, kNumRobEntries, UopTag> rob_uop;
    llmcpp::SmallTab<uint8_t, kNumRobEntries, FflagsTag> rob_fflags;

    bool r_xcpt_val = false;
    unsigned r_xcpt_rob_idx = 0;
    boom_cfg::uint_for_t<kMaxBrCount> r_xcpt_br_mask = 0;
    uint64_t r_xcpt_cause = 0, r_xcpt_badvaddr = 0;
    // PNR and debug memories have no surviving outputs in this instance.
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    unsigned com_idx, oldest_bank, rob_head_vals, will_commit;
    bool full, empty, rollback, rbk_row, exception_thrown, flush_val;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Rob (rob.scala): ph_state reads the head/rollback row; ph_0 decides
    // retirement and flush; ph_next applies queue updates and advances pointers.
    static constexpr int coreWidth = boom_cfg::kDecodeWidth;
    static constexpr int numRobRows = Q::kNumRobEntries / coreWidth;
    static constexpr int coreMaxAddrBits = 12 + 9 * boom_cfg::kPgLevels + 1;
    // The elaborated pc_lob ports carry the offset within a 64-byte fetch block.
    static constexpr int icBlockBytes = 64;
    static constexpr unsigned bankMask = chisel::low_mask(coreWidth);
    static_assert(!boom_cfg::kEnableCommitMapTable, "Rob uses row-by-row rollback");

    // rob.scala:282 Row and bank selection (entries of a row are contiguous).
    LLMCPP_HELPER unsigned GetRowIdx(unsigned rob_idx) { return rob_idx / coreWidth; }
    LLMCPP_HELPER unsigned GetBankIdx(unsigned rob_idx) { return rob_idx % coreWidth; }
    LLMCPP_HELPER unsigned MakeIdx(unsigned row, unsigned bank = 0) { return row * coreWidth + bank; }
    LLMCPP_HELPER unsigned RowVals(Q::EntryMask mask, unsigned row) {
      return (mask >> MakeIdx(row)) & bankMask;
    }

    // rob.scala:322 Dispatch. Other entry fields stay stale on invalidation.
    // Exact Rob.sv:4804-4809: if old entry was valid and not killed by mispredict,
    // br_mask holds old_br_mask & ~resolve even when dispatch targets idx and
    // mispredict==0 && resolve==0.
    LLMCPP_HELPER void dispatch(const In& in, const Q& q, D& d, unsigned enq_valids) {
      const unsigned mispredict = in.io_brupdate_b1_mispredict_mask;
      const unsigned resolve = in.io_brupdate_b1_resolve_mask;
      for (unsigned bank = 0; bank < (unsigned)coreWidth; ++bank) {
        if (!chisel::bit(enq_valids, bank)) continue;
        const unsigned idx = MakeIdx(q.rob_tail, bank);
        Q::RobUop u{};
        if (bank == 0) Q::load_enq0(in, u);
        else Q::load_enq1(in, u);
        if (chisel::bit(q.rob_val, idx)) {
          const unsigned old_br = q.rob_uop[idx].br_mask;
          if (!(old_br & mispredict)) u.br_mask = old_br & ~resolve;
        }
        d.rob_uop.set(idx, u);
        const auto entry = chisel::onehot(idx);
        const bool fence = bank ? (in.io_enq_uops_1_is_fence || in.io_enq_uops_1_is_fencei)
                                : (in.io_enq_uops_0_is_fence || in.io_enq_uops_0_is_fencei);
        const bool exception = bank ? in.io_enq_uops_1_exception : in.io_enq_uops_0_exception;
        d.rob_val |= entry;
        d.rob_bsy = (d.rob_bsy & ~entry) | (fence ? 0ull : entry);
        d.rob_exception = (d.rob_exception & ~entry) | (exception ? entry : 0ull);
        d.rob_predicated &= ~entry;
        d.rob_fflags.set(idx, 0);
      }
    }

    // rob.scala:344 Writeback and store busy clears, in port priority order.
    LLMCPP_HELPER void writeback_one(D& d, bool valid, unsigned idx, bool predicated) {
      if (!valid) return;
      const auto entry = chisel::onehot(idx);
      d.rob_bsy &= ~entry;
      d.rob_predicated = (d.rob_predicated & ~entry) | (predicated ? entry : 0ull);
    }
    LLMCPP_HELPER void writeback(const In& in, D& d) {
      writeback_one(d, in.io_wb_resps_0_valid, in.io_wb_resps_0_bits_uop_rob_idx, in.io_wb_resps_0_bits_predicated);
      writeback_one(d, in.io_wb_resps_1_valid, in.io_wb_resps_1_bits_uop_rob_idx, false);
      writeback_one(d, in.io_wb_resps_2_valid, in.io_wb_resps_2_bits_uop_rob_idx, false);
      writeback_one(d, in.io_wb_resps_3_valid, in.io_wb_resps_3_bits_uop_rob_idx, in.io_wb_resps_3_bits_predicated);
      writeback_one(d, in.io_wb_resps_4_valid, in.io_wb_resps_4_bits_uop_rob_idx, false);
      if (in.io_lsu_clr_bsy_0_valid) d.rob_bsy &= ~chisel::onehot(in.io_lsu_clr_bsy_0_bits);
      if (in.io_lsu_clr_bsy_1_valid) d.rob_bsy &= ~chisel::onehot(in.io_lsu_clr_bsy_1_bits);
    }

    // rob.scala:382 FP flags and per-entry exception indication.
    LLMCPP_HELPER void write_flags(const In& in, D& d) {
      if (in.io_fflags_0_valid) d.rob_fflags.set(in.io_fflags_0_bits_uop_rob_idx, in.io_fflags_0_bits_flags);
      if (in.io_fflags_1_valid) d.rob_fflags.set(in.io_fflags_1_bits_uop_rob_idx, in.io_fflags_1_bits_flags);
      if (in.io_lxcpt_valid) d.rob_exception |= chisel::onehot(in.io_lxcpt_bits_uop_rob_idx);
    }

    // rob.scala:409 Select the commit/rollback row. RTL returns bank 1's
    // payload when the head row is empty (PriorityMux's default case).
    LLMCPP_HELPER void commit_or_rollback(const Q& q, Tmp& t, Out_S& out) {
      t.rollback = q.rob_state == Q::s_rollback;
      t.com_idx = MakeIdx(t.rollback ? q.rob_tail : q.rob_head);
      t.rob_head_vals = RowVals(q.rob_val, q.rob_head);
      t.oldest_bank = chisel::PriorityEncoder<coreWidth>(t.rob_head_vals);
      t.full = q.rob_head == q.rob_tail && q.maybe_full;
      t.empty = q.rob_head == q.rob_tail && !t.rob_head_vals;
      t.rbk_row = t.rollback && !t.full;

      out.io_commit_rollback = t.rollback;
      out.io_commit_rbk_valids_0 = t.rbk_row && chisel::bit(q.rob_val, t.com_idx);
      out.io_commit_rbk_valids_1 = t.rbk_row && chisel::bit(q.rob_val, t.com_idx + 1);
      const auto& uop0 = q.rob_uop[t.com_idx];
      const auto& uop1 = q.rob_uop[t.com_idx + 1];
      // debug_fsrc is not written here: its branch-resolution bypass is in ph_0.
      out.io_commit_uops_0_dst_rtype = uop0.dst_rtype;
      out.io_commit_uops_0_ftq_idx = uop0.ftq_idx;
      out.io_commit_uops_0_is_br = uop0.is_br;
      out.io_commit_uops_0_is_fencei = uop0.is_fencei;
      out.io_commit_uops_0_is_jal = uop0.is_jal;
      out.io_commit_uops_0_is_jalr = uop0.is_jalr;
      out.io_commit_uops_0_ldst = uop0.ldst;
      out.io_commit_uops_0_ldst_val = uop0.ldst_val;
      out.io_commit_uops_0_pdst = uop0.pdst;
      out.io_commit_uops_0_stale_pdst = uop0.stale_pdst;
      out.io_commit_uops_0_uses_ldq = uop0.uses_ldq;
      out.io_commit_uops_0_uses_stq = uop0.uses_stq;
      out.io_commit_uops_1_dst_rtype = uop1.dst_rtype;
      out.io_commit_uops_1_ftq_idx = uop1.ftq_idx;
      out.io_commit_uops_1_is_br = uop1.is_br;
      out.io_commit_uops_1_is_fencei = uop1.is_fencei;
      out.io_commit_uops_1_is_jal = uop1.is_jal;
      out.io_commit_uops_1_is_jalr = uop1.is_jalr;
      out.io_commit_uops_1_ldst = uop1.ldst;
      out.io_commit_uops_1_ldst_val = uop1.ldst_val;
      out.io_commit_uops_1_pdst = uop1.pdst;
      out.io_commit_uops_1_stale_pdst = uop1.stale_pdst;
      out.io_commit_uops_1_uses_ldq = uop1.uses_ldq;
      out.io_commit_uops_1_uses_stq = uop1.uses_stq;
      const auto& xcpt_u = t.oldest_bank ? uop1 : uop0;
      out.io_com_xcpt_bits_ftq_idx = xcpt_u.ftq_idx;
      out.io_com_xcpt_bits_edge_inst = xcpt_u.edge_inst;
      out.io_com_xcpt_bits_pc_lob = xcpt_u.pc_lob;
    }

    // rob.scala:457 Squash on b1 or clear resolved speculation bits. A killed
    // slot keeps its old branch mask unless dispatch overwrites it this cycle.
    LLMCPP_HELPER void update_branches(const In& in, const Q& q, D& d, unsigned enq_valids) {
      const unsigned mispredict = in.io_brupdate_b1_mispredict_mask;
      const unsigned resolve = in.io_brupdate_b1_resolve_mask;
      if (mispredict || resolve) {
        const auto enqueued = uint64_t{enq_valids} << MakeIdx(q.rob_tail);
        LLMCPP_FOR_EACH_BIT(idx, Q::kNumRobEntries, q.rob_val | enqueued) {
          const auto old_u = q.rob_uop[idx];
          const unsigned br_mask = old_u.br_mask;
          if (br_mask & mispredict) d.rob_val &= ~chisel::onehot(idx);
          else if (chisel::bit(q.rob_val, idx) && (br_mask & resolve) && !chisel::bit(enqueued, idx)) {
            auto u = old_u;
            u.br_mask = br_mask & ~resolve;
            d.rob_uop.set(idx, u);
          }
        }
      }
      if (in.io_brupdate_b2_mispredict) {
        const unsigned b2_idx = in.io_brupdate_b2_uop_rob_idx;
        auto u = d.rob_uop[b2_idx];
        u.debug_fsrc = boom::BSRC_C;
        d.rob_uop.set(b2_idx, u);
      }
    }

    // rob.scala:561 Commit in bank order, stopping at a busy or faulting uop.
    LLMCPP_HELPER void commit_logic(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
      bool block_commit = (q.rob_state != Q::s_normal && q.rob_state != Q::s_wait_till_empty)
                          || q.exception_delay || q.exception_delay2;
      bool block_xcpt = false;
      LLMCPP_FOR_EACH_BIT(bank, coreWidth, t.rob_head_vals) {
        const unsigned idx = MakeIdx(q.rob_head, bank);
        const bool can_throw_exception = chisel::bit(q.rob_exception, idx);
        const bool can_commit = !chisel::bit(q.rob_bsy, idx) && !in.io_csr_stall;
        t.exception_thrown |= can_throw_exception && !block_commit && !block_xcpt;
        block_xcpt = can_commit && !can_throw_exception && !block_commit;
        if (block_xcpt) t.will_commit |= chisel::onehot(bank);
        block_commit |= !can_commit || can_throw_exception;
      }
      const unsigned arch_valids = t.will_commit & ~RowVals(q.rob_predicated, q.rob_head);
      out.io_commit_valids_0 = chisel::bit(t.will_commit, 0);
      out.io_commit_valids_1 = chisel::bit(t.will_commit, 1);
      out.io_commit_arch_valids_0 = chisel::bit(arch_valids, 0);
      out.io_commit_arch_valids_1 = chisel::bit(arch_valids, 1);
    }

    // rob.scala:587 Exceptions and flushing commits supply redirection metadata.
    enum FlushType { none, xcpt, refetch, eret, next };
    LLMCPP_HELPER void flush(const Q& q, Tmp& t, Out_0& out) {
      const bool is_mini_exception = q.r_xcpt_cause == boom::MINI_EXCEPTION_MEM_ORDERING
                                     || q.r_xcpt_cause == boom::MINI_EXCEPTION_CSR_REPLAY;
      out.io_com_xcpt_valid = t.exception_thrown && !is_mini_exception;
      const auto& com_xcpt_uop = q.rob_uop[t.com_idx + t.oldest_bank];
      bool flush_commit = false;
      unsigned uopc = 0;
      // Mux1H returns all zeros on cycles without a flushing commit.
      out.io_flush_bits_ftq_idx = 0;
      out.io_flush_bits_pc_lob = 0;
      out.io_flush_bits_edge_inst = 0;
      out.io_flush_bits_is_rvc = 0;
      LLMCPP_FOR_EACH_BIT(bank, coreWidth, t.will_commit) {
        const auto& uop = q.rob_uop[t.com_idx + bank];
        if (!uop.flush_on_commit) continue;
        flush_commit = true;
        uopc |= uop.uopc;
        out.io_flush_bits_ftq_idx |= uop.ftq_idx;
        out.io_flush_bits_pc_lob |= uop.pc_lob;
        out.io_flush_bits_edge_inst |= uop.edge_inst;
        out.io_flush_bits_is_rvc |= uop.is_rvc;
      }
      if (t.exception_thrown) {
        out.io_flush_bits_ftq_idx = com_xcpt_uop.ftq_idx;
        out.io_flush_bits_edge_inst = com_xcpt_uop.edge_inst;
        out.io_flush_bits_pc_lob = com_xcpt_uop.pc_lob;
        out.io_flush_bits_is_rvc = com_xcpt_uop.is_rvc;
        uopc = com_xcpt_uop.uopc;
      }
      const bool refetch_inst = t.exception_thrown || (t.rob_head_vals && com_xcpt_uop.is_sys_pc2epc);
      t.flush_val = flush_commit || t.exception_thrown;
      out.io_flush_valid = t.flush_val;
      out.io_flush_bits_flush_typ = !t.flush_val ? none :
          (flush_commit && uopc == boom::uopERET) ? eret :
          out.io_com_xcpt_valid ? xcpt : refetch_inst ? refetch : next;
    }

    // rob.scala:626 Accrue flags from committing FP instructions, excluding stores.
    LLMCPP_HELPER void commit_fflags(const Q& q, const Tmp& t, Out_0& out) {
      out.io_commit_fflags_valid = false;
      out.io_commit_fflags_bits = 0;
      LLMCPP_FOR_EACH_BIT(bank, coreWidth, t.will_commit) {
        const auto& uop = q.rob_uop[t.com_idx + bank];
        if (uop.fp_val && !uop.uses_stq) {
          out.io_commit_fflags_valid = true;
          out.io_commit_fflags_bits |= q.rob_fflags[MakeIdx(q.rob_head, bank)];
        }
      }
    }

    // rob.scala:654 Track the oldest exception, retaining the payload when invalid.
    LLMCPP_HELPER void track_exception(const In& in, const Q& q, const Tmp& t, D& d) {
      unsigned br_mask = q.r_xcpt_br_mask;
      bool valid = q.r_xcpt_val;
      if (!t.flush_val && !t.rollback) {
        if (in.io_lxcpt_valid) {
          const unsigned head = MakeIdx(q.rob_head, q.rob_head_lsb);
          const unsigned idx = in.io_lxcpt_bits_uop_rob_idx;
          const unsigned old = q.r_xcpt_rob_idx;
          const bool older = (idx < old) ^ (idx < head) ^ (old < head);
          if (!valid || older) {
            valid = true;
            br_mask = in.io_lxcpt_bits_uop_br_mask;
            d.r_xcpt_rob_idx = idx;
            d.r_xcpt_cause = in.io_lxcpt_bits_cause;
            d.r_xcpt_badvaddr = in.io_lxcpt_bits_badvaddr;
          }
        } else if (!valid) {
          const bool enq_xcpts_0 = in.io_enq_valids_0 && in.io_enq_uops_0_exception;
          const bool enq_xcpts_1 = in.io_enq_valids_1 && in.io_enq_uops_1_exception;
          if (enq_xcpts_0 || enq_xcpts_1) {
            valid = true;
            br_mask = enq_xcpts_0 ? in.io_enq_uops_0_br_mask : in.io_enq_uops_1_br_mask;
            d.r_xcpt_rob_idx = enq_xcpts_0 ? in.io_enq_uops_0_rob_idx : in.io_enq_uops_1_rob_idx;
            d.r_xcpt_cause = enq_xcpts_0 ? in.io_enq_uops_0_exc_cause : in.io_enq_uops_1_exc_cause;
            d.r_xcpt_badvaddr = (in.io_xcpt_fetch_pc & ~(uint64_t{icBlockBytes} - 1)) |
                                (enq_xcpts_0 ? in.io_enq_uops_0_pc_lob : in.io_enq_uops_1_pc_lob);
          }
        }
      }
      d.r_xcpt_br_mask = br_mask & ~in.io_brupdate_b1_resolve_mask;
      d.r_xcpt_val = valid && !t.flush_val && !(br_mask & in.io_brupdate_b1_mispredict_mask);
    }

    // rob.scala:705 Head stays in place if dispatch still owes part of its row.
    LLMCPP_HELPER bool advance_head(const In& in, const Q& q, const Tmp& t, D& d, unsigned enq_valids) {
      if (enq_valids) d.r_partial_row = in.io_enq_partial_stall;
      const bool finished_committing_row = t.will_commit && t.will_commit == t.rob_head_vals &&
          !(q.r_partial_row && q.rob_head == q.rob_tail && !q.maybe_full);
      if (finished_committing_row) d.rob_head = (q.rob_head + 1) % numRobRows;
      d.rob_head_lsb = !finished_committing_row && t.rob_head_vals ? t.oldest_bank : 0;
      return finished_committing_row;
    }

    // rob.scala:782 Rollback and branch recovery take priority over dispatch.
    LLMCPP_HELPER void advance_tail(const In& in, const Q& q, const Tmp& t, D& d,
                                    unsigned enq_valids, bool rob_deq) {
      bool rob_enq = false;
      if (t.rollback) {
        if (q.rob_tail != q.rob_head || q.maybe_full) {
          d.rob_tail = (q.rob_tail + numRobRows - 1) % numRobRows;
          d.rob_tail_lsb = coreWidth - 1;
          rob_deq = true;
        } else {
          d.rob_tail_lsb = q.rob_head_lsb;
        }
      } else if (in.io_brupdate_b2_mispredict) {
        d.rob_tail = (GetRowIdx(in.io_brupdate_b2_uop_rob_idx) + 1) % numRobRows;
        d.rob_tail_lsb = 0;
      } else if (enq_valids) {
        if (in.io_enq_partial_stall) {
          // First bank above the last dispatched bank, or the last bank if none.
          d.rob_tail_lsb = coreWidth - chisel::PriorityEncoder<coreWidth>(chisel::Reverse<coreWidth>(enq_valids));
          if (d.rob_tail_lsb >= coreWidth) d.rob_tail_lsb = coreWidth - 1;
        } else {
          d.rob_tail = (q.rob_tail + 1) % numRobRows;
          d.rob_tail_lsb = 0;
          rob_enq = true;
        }
      }
      // rob.scala:817 Distinguish a wrapped/full tail from an empty ROB.
      d.maybe_full = (!rob_deq && (rob_enq || q.maybe_full)) || in.io_brupdate_b1_mispredict_mask;
    }

    // rob.scala:836 Wait for older instructions to drain or roll back from the tail.
    LLMCPP_HELPER void rob_fsm(const In& in, const Q& q, const Tmp& t, D& d) {
      switch (q.rob_state) {
        case Q::s_reset:
          d.rob_state = Q::s_normal;
          break;
        case Q::s_normal:
          if (q.exception_delay2) d.rob_state = Q::s_rollback;
          else if ((in.io_enq_valids_0 && in.io_enq_uops_0_is_unique) ||
                   (in.io_enq_valids_1 && in.io_enq_uops_1_is_unique)) d.rob_state = Q::s_wait_till_empty;
          break;
        case Q::s_rollback:
          if (t.empty) d.rob_state = Q::s_normal;
          break;
        case Q::s_wait_till_empty:
          if (q.exception_delay) d.rob_state = Q::s_rollback;
          else if (t.empty) d.rob_state = Q::s_normal;
          break;
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 38 outputs:
    //   io_com_load_is_at_rob_head io_com_xcpt_bits_badvaddr io_com_xcpt_bits_cause io_com_xcpt_bits_edge_inst
    //   io_com_xcpt_bits_ftq_idx io_com_xcpt_bits_pc_lob io_commit_rbk_valids_0 io_commit_rbk_valids_1
    //   io_commit_rollback io_commit_uops_0_dst_rtype io_commit_uops_0_ftq_idx io_commit_uops_0_is_br
    //   io_commit_uops_0_is_fencei io_commit_uops_0_is_jal io_commit_uops_0_is_jalr io_commit_uops_0_ldst
    //   io_commit_uops_0_ldst_val io_commit_uops_0_pdst io_commit_uops_0_stale_pdst io_commit_uops_0_uses_ldq
    //   io_commit_uops_0_uses_stq io_commit_uops_1_dst_rtype io_commit_uops_1_ftq_idx io_commit_uops_1_is_br
    //   io_commit_uops_1_is_fencei io_commit_uops_1_is_jal io_commit_uops_1_is_jalr io_commit_uops_1_ldst
    //   io_commit_uops_1_ldst_val io_commit_uops_1_pdst io_commit_uops_1_stale_pdst io_commit_uops_1_uses_ldq
    //   io_commit_uops_1_uses_stq io_empty io_flush_frontend io_ready io_rob_head_idx io_rob_tail_idx
    commit_or_rollback(q, t, out);
    out.io_rob_head_idx = MakeIdx(q.rob_head, q.rob_head_lsb);
    out.io_rob_tail_idx = MakeIdx(q.rob_tail, q.rob_tail_lsb);
    out.io_empty = t.empty;
    out.io_ready = q.rob_state == Q::s_normal && !t.full && !q.r_xcpt_val;
    out.io_flush_frontend = q.r_xcpt_val;
    out.io_com_load_is_at_rob_head = q.com_load_is_at_rob_head;
    out.io_com_xcpt_bits_cause = q.r_xcpt_cause;
    out.io_com_xcpt_bits_badvaddr = q.r_xcpt_badvaddr |
        (chisel::bit(q.r_xcpt_badvaddr, coreMaxAddrBits - 1) ? ~chisel::low_mask(coreMaxAddrBits) : 0);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 15 outputs:
    //   io_com_xcpt_valid io_commit_arch_valids_0 io_commit_arch_valids_1 io_commit_fflags_bits
    //   io_commit_fflags_valid io_commit_uops_0_debug_fsrc io_commit_uops_1_debug_fsrc io_commit_valids_0
    //   io_commit_valids_1 io_flush_bits_edge_inst io_flush_bits_flush_typ io_flush_bits_ftq_idx
    //   io_flush_bits_is_rvc io_flush_bits_pc_lob io_flush_valid
    //   inputs that become readable at this phase (71):
    //     io_brupdate_b1_mispredict_mask io_brupdate_b1_resolve_mask io_brupdate_b2_mispredict
    //     io_brupdate_b2_uop_rob_idx io_csr_stall io_enq_uops_0_br_mask io_enq_uops_0_debug_fsrc
    //     io_enq_uops_0_dst_rtype io_enq_uops_0_edge_inst io_enq_uops_0_exc_cause io_enq_uops_0_exception
    //     io_enq_uops_0_flush_on_commit io_enq_uops_0_fp_val io_enq_uops_0_ftq_idx io_enq_uops_0_is_br
    //     io_enq_uops_0_is_fence io_enq_uops_0_is_fencei io_enq_uops_0_is_jal io_enq_uops_0_is_jalr
    //     io_enq_uops_0_is_rvc io_enq_uops_0_is_sys_pc2epc io_enq_uops_0_is_unique io_enq_uops_0_ldst
    //     io_enq_uops_0_ldst_val io_enq_uops_0_pc_lob io_enq_uops_0_uopc io_enq_uops_0_uses_ldq
    //     io_enq_uops_0_uses_stq io_enq_uops_1_br_mask io_enq_uops_1_debug_fsrc io_enq_uops_1_dst_rtype
    //     io_enq_uops_1_edge_inst io_enq_uops_1_exc_cause io_enq_uops_1_exception io_enq_uops_1_flush_on_commit
    //     io_enq_uops_1_fp_val io_enq_uops_1_ftq_idx io_enq_uops_1_is_br io_enq_uops_1_is_fence
    //     io_enq_uops_1_is_fencei io_enq_uops_1_is_jal io_enq_uops_1_is_jalr io_enq_uops_1_is_rvc
    //     io_enq_uops_1_is_sys_pc2epc io_enq_uops_1_is_unique io_enq_uops_1_ldst io_enq_uops_1_ldst_val
    //     io_enq_uops_1_pc_lob io_enq_uops_1_uopc io_enq_uops_1_uses_ldq io_enq_uops_1_uses_stq
    //     io_fflags_1_bits_flags io_fflags_1_bits_uop_rob_idx io_fflags_1_valid io_lsu_clr_bsy_0_bits
    //     io_lsu_clr_bsy_0_valid io_lsu_clr_bsy_1_bits io_lsu_clr_bsy_1_valid io_lxcpt_bits_badvaddr
    //     io_lxcpt_bits_cause io_lxcpt_bits_uop_br_mask io_lxcpt_bits_uop_rob_idx io_lxcpt_valid
    //     io_wb_resps_1_bits_uop_pdst io_wb_resps_1_bits_uop_rob_idx io_wb_resps_2_bits_uop_pdst
    //     io_wb_resps_2_bits_uop_rob_idx io_wb_resps_4_bits_uop_pdst io_wb_resps_4_bits_uop_rob_idx io_xcpt_fetch_pc
    //     reset
    const unsigned branch_idx = in.io_brupdate_b2_uop_rob_idx;
    const bool bypass_fsrc = in.io_brupdate_b2_mispredict && MakeIdx(GetRowIdx(branch_idx)) == t.com_idx;
    out.io_commit_uops_0_debug_fsrc = bypass_fsrc && GetBankIdx(branch_idx) == 0
        ? boom::BSRC_C : q.rob_uop[t.com_idx].debug_fsrc;
    out.io_commit_uops_1_debug_fsrc = bypass_fsrc && GetBankIdx(branch_idx) == 1
        ? boom::BSRC_C : q.rob_uop[t.com_idx + 1].debug_fsrc;
    commit_logic(in, q, t, out);
    flush(q, t, out);
    commit_fflags(q, t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const unsigned enq_valids = in.io_enq_valids_0 | (in.io_enq_valids_1 << 1);
    if (enq_valids) dispatch(in, q, d, enq_valids);
    writeback(in, d);
    write_flags(in, d);
    if (t.rbk_row) {
      const auto row = uint64_t{bankMask} << t.com_idx;
      d.rob_val &= ~row;
      d.rob_exception &= ~row;
    }
    update_branches(in, q, d, enq_valids);
    d.rob_val &= ~(uint64_t{t.will_commit} << MakeIdx(q.rob_head));

    track_exception(in, q, t, d);
    const bool rob_deq = advance_head(in, q, t, d, enq_valids);
    advance_tail(in, q, t, d, enq_valids, rob_deq);
    rob_fsm(in, q, t, d);

    d.exception_delay = t.exception_thrown;
    d.exception_delay2 = q.exception_delay;
    d.com_load_is_at_rob_head = !t.will_commit && q.rob_uop[MakeIdx(q.rob_head, t.oldest_bank)].uses_ldq;
    if (in.reset) {
      d.rob_state = Q::s_reset;
      d.rob_head = d.rob_head_lsb = d.rob_tail = d.rob_tail_lsb = 0;
      d.rob_val = 0;
      d.maybe_full = d.r_partial_row = d.r_xcpt_val = false;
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
static_assert(std::is_same_v<Rob::In, Rob_In> && std::is_same_v<Rob::Out, Rob_Out> && Rob::kFrameV3, "Rob: the generated frame was changed");
