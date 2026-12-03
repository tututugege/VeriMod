// Rob model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module Rob, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/Rob_deps.txt
#pragma once
#include "llmcpp3_rt.h"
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
      static constexpr int kCoreWidth = boom_cfg::kDecodeWidth;
      static constexpr int kNumRobEntries = boom_cfg::kNumRobEntries;
      static constexpr int kNumRobRows = kNumRobEntries / kCoreWidth;
      static constexpr int kRowBits = chisel::log2ceil(kNumRobRows);
      static constexpr int kBankBits = chisel::log2ceil(kCoreWidth);
      static constexpr int kMaxBrCount = boom_cfg::kMaxBrCount;
      using EntryMask = boom_cfg::uint_for_t<kNumRobEntries>;
      using BrMask = boom_cfg::uint_for_t<kMaxBrCount>;

      // Compact per-entry MicroOp fields retained by Rob (rob.scala:226, br_mask stored separately for fast branch resolve)
      struct RobUop {
        uint8_t uopc{};
        uint8_t is_rvc{};
        uint8_t is_br{};
        uint8_t is_jalr{};
        uint8_t is_jal{};
        uint8_t ftq_idx{};
        uint8_t edge_inst{};
        uint8_t pc_lob{};
        uint8_t pdst{};
        uint8_t stale_pdst{};
        uint8_t is_fencei{};
        uint8_t uses_ldq{};
        uint8_t uses_stq{};
        uint8_t is_sys_pc2epc{};
        uint8_t flush_on_commit{};
        uint8_t ldst{};
        uint8_t ldst_val{};
        uint8_t dst_rtype{};
        uint8_t fp_val{};
        uint8_t debug_fsrc{};
      };

      // Resettable control & pointer registers (RegInit, rob.scala:188-209, 555)
      uint8_t rob_state{};
      uint8_t rob_head{};
      uint8_t rob_head_lsb{};
      uint8_t rob_tail{};
      uint8_t rob_tail_lsb{};
      uint8_t maybe_full{};
      uint8_t r_partial_row{};
      uint8_t r_xcpt_val{};

      // Unreset exception-tracking registers (Reg, rob.scala:208-209)
      BrMask r_xcpt_uop_br_mask{};
      uint8_t r_xcpt_uop_rob_idx{};
      uint64_t r_xcpt_uop_exc_cause{};
      uint64_t r_xcpt_badvaddr{};

      // Per-entry flag bitmasks indexed by rob_idx = (row << kBankBits) | bank (Speed rule A)
      EntryMask rob_val{};        // RegInit(0)
      EntryMask rob_bsy{};        // Reg
      EntryMask rob_exception{};  // Reg
      EntryMask rob_predicated{}; // Reg

      // Per-entry payload arrays (DArr for O(written) sync)
      llmcpp::DArr<RobUop, kNumRobEntries> rob_uop;
      llmcpp::DArr<BrMask, kNumRobEntries> rob_br_mask;
      llmcpp::DArr<uint8_t, kNumRobEntries> rob_fflags;

      // Unreset 2-cycle exception_thrown delay chain (block_commit_REG*, REG*, rob.scala:413, 681, 696)
      uint8_t xcpt_d1{};
      uint8_t xcpt_d2{};

      // Unreset output register (rob.scala:737)
      uint8_t com_load_is_at_rob_head{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint8_t rollback{};
      uint8_t com_idx{};
      uint8_t head_vals{};
      uint8_t com_vals{};
      uint8_t full{};
      uint8_t empty{};
      uint8_t rbk_row{};
      uint8_t rob_head_idx{};
      uint8_t rob_tail_idx{};
      uint8_t com_xcpt_entry{};
      uint8_t will_commit_mask{};
      uint8_t exception_thrown{};
      uint8_t flush_val{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models boom.v3.exu.Rob (generators/boom/src/main/scala/v3/exu/rob.scala).
    // - ph_state: pointer indices, empty/ready/rollback/rbk_valids, commit uops (except debug_fsrc), com_xcpt payload, com_load_is_at_rob_head.
    // - ph_0: commit/exception arbitration (depends on csr_stall), fflags, flush bundle, debug_fsrc b2 bypass.
    // - ph_next: dispatch, writeback, lsu_clr_bsy, fflags, lxcpt, rollback, branch kill/resolve, pointers, and ROB FSM.
    static constexpr int kCoreWidth = Q::kCoreWidth;
    static constexpr int kNumRobEntries = Q::kNumRobEntries;
    static constexpr int kNumRobRows = Q::kNumRobRows;
    static constexpr int kRowBits = Q::kRowBits;
    static constexpr int kBankBits = Q::kBankBits;
    static constexpr uint64_t kRowMask = chisel::low_mask(kRowBits);
    static constexpr uint64_t kBankMask = chisel::low_mask(kBankBits);
    static constexpr uint64_t kBankAllMask = chisel::low_mask(kCoreWidth);
    static constexpr int kCoreMaxAddrBits = 40;
    static constexpr int kIcBlockBytes = 64;
    static constexpr int kPcLobBits = chisel::log2ceil(kIcBlockBytes);

    // ROB FSM states (rob.scala:187)
    static constexpr uint8_t kSReset = 0;
    static constexpr uint8_t kSNormal = 1;
    static constexpr uint8_t kSRollback = 2;
    static constexpr uint8_t kSWaitTillEmpty = 3;

    // FlushTypes (rob.scala:131)
    static constexpr uint8_t kFlushNone = 0;
    static constexpr uint8_t kFlushXcpt = 1;
    static constexpr uint8_t kFlushRefetch = 2;
    static constexpr uint8_t kFlushEret = 3;
    static constexpr uint8_t kFlushNext = 4;

    // rob.scala:221 GetRowIdx / GetBankIdx / entry index
    LLMCPP_HELPER unsigned entry_idx(unsigned row, unsigned bank) { return (row << kBankBits) | bank; }

    // util.scala: IsOlder(i0, i1, head)
    LLMCPP_HELPER bool is_older(unsigned i0, unsigned i1, unsigned head) {
      return ((i0 < i1) ^ (i0 < head) ^ (i1 < head)) != 0;
    }

    // util.scala: MaskLower(in)
    LLMCPP_HELPER uint64_t mask_lower(uint64_t x, int w) {
      for (int s = 1; s < w; s <<= 1) x |= (x >> s);
      return x & chisel::low_mask(w);
    }

    // rob.scala:438 Sext(r_xcpt_badvaddr, xLen)
    LLMCPP_HELPER uint64_t sext_addr(uint64_t v) {
      const uint64_t m = chisel::low_mask(kCoreMaxAddrBits);
      const uint64_t masked = v & m;
      return chisel::bit(masked, kCoreMaxAddrBits - 1) ? (masked | ~m) : masked;
    }

    // rob.scala:142 FlushTypes.getType
    LLMCPP_HELPER uint8_t get_flush_type(bool valid, bool i_xcpt, bool i_eret, bool i_refetch) {
      if (!valid) return kFlushNone;
      if (i_eret) return kFlushEret;
      if (i_xcpt) return kFlushXcpt;
      if (i_refetch) return kFlushRefetch;
      return kFlushNext;
    }

    // rob.scala:244 Dispatch bank-0/bank-1 MicroOp fields directly into DArr entry (Speed rule B)
    template <class InT>
    LLMCPP_HELPER void write_enq_uop_0(const InT& in, Q::RobUop& dst) {
      dst.uopc = in.io_enq_uops_0_uopc;
      dst.is_rvc = in.io_enq_uops_0_is_rvc;
      dst.is_br = in.io_enq_uops_0_is_br;
      dst.is_jalr = in.io_enq_uops_0_is_jalr;
      dst.is_jal = in.io_enq_uops_0_is_jal;
      dst.ftq_idx = in.io_enq_uops_0_ftq_idx;
      dst.edge_inst = in.io_enq_uops_0_edge_inst;
      dst.pc_lob = in.io_enq_uops_0_pc_lob;
      dst.pdst = in.io_enq_uops_0_pdst;
      dst.stale_pdst = in.io_enq_uops_0_stale_pdst;
      dst.is_fencei = in.io_enq_uops_0_is_fencei;
      dst.uses_ldq = in.io_enq_uops_0_uses_ldq;
      dst.uses_stq = in.io_enq_uops_0_uses_stq;
      dst.is_sys_pc2epc = in.io_enq_uops_0_is_sys_pc2epc;
      dst.flush_on_commit = in.io_enq_uops_0_flush_on_commit;
      dst.ldst = in.io_enq_uops_0_ldst;
      dst.ldst_val = in.io_enq_uops_0_ldst_val;
      dst.dst_rtype = in.io_enq_uops_0_dst_rtype;
      dst.fp_val = in.io_enq_uops_0_fp_val;
      dst.debug_fsrc = in.io_enq_uops_0_debug_fsrc;
    }

    template <class InT>
    LLMCPP_HELPER void write_enq_uop_1(const InT& in, Q::RobUop& dst) {
      dst.uopc = in.io_enq_uops_1_uopc;
      dst.is_rvc = in.io_enq_uops_1_is_rvc;
      dst.is_br = in.io_enq_uops_1_is_br;
      dst.is_jalr = in.io_enq_uops_1_is_jalr;
      dst.is_jal = in.io_enq_uops_1_is_jal;
      dst.ftq_idx = in.io_enq_uops_1_ftq_idx;
      dst.edge_inst = in.io_enq_uops_1_edge_inst;
      dst.pc_lob = in.io_enq_uops_1_pc_lob;
      dst.pdst = in.io_enq_uops_1_pdst;
      dst.stale_pdst = in.io_enq_uops_1_stale_pdst;
      dst.is_fencei = in.io_enq_uops_1_is_fencei;
      dst.uses_ldq = in.io_enq_uops_1_uses_ldq;
      dst.uses_stq = in.io_enq_uops_1_uses_stq;
      dst.is_sys_pc2epc = in.io_enq_uops_1_is_sys_pc2epc;
      dst.flush_on_commit = in.io_enq_uops_1_flush_on_commit;
      dst.ldst = in.io_enq_uops_1_ldst;
      dst.ldst_val = in.io_enq_uops_1_ldst_val;
      dst.dst_rtype = in.io_enq_uops_1_dst_rtype;
      dst.fp_val = in.io_enq_uops_1_fp_val;
      dst.debug_fsrc = in.io_enq_uops_1_debug_fsrc;
    }

    // rob.scala:264-273 Writeback helper (clears busy and updates predicated)
    LLMCPP_HELPER void apply_wb(bool valid, unsigned rob_idx, bool predicated,
                                Q::EntryMask& next_bsy, Q::EntryMask& next_pred) {
      if (!valid) return;
      const Q::EntryMask bit_m = chisel::onehot(rob_idx);
      next_bsy &= ~bit_m;
      if (predicated) next_pred |= bit_m;
      else next_pred &= ~bit_m;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 38 outputs:
    // rob.scala:191-202, 340-342, 434-445, 663-669
    const bool rollback = (q.rob_state == kSRollback);
    const unsigned com_idx = rollback ? q.rob_tail : q.rob_head;
    const unsigned head_vals = (q.rob_val >> (q.rob_head << kBankBits)) & kBankAllMask;
    const unsigned com_vals = (q.rob_val >> (com_idx << kBankBits)) & kBankAllMask;
    const bool full = (q.rob_tail == q.rob_head) && (q.maybe_full != 0);
    const bool empty = (q.rob_head == q.rob_tail) && (head_vals == 0);
    const bool rbk_row = rollback && !full;
    const unsigned rob_head_idx = entry_idx(q.rob_head, q.rob_head_lsb);
    const unsigned rob_tail_idx = entry_idx(q.rob_tail, q.rob_tail_lsb);
    const unsigned com_xcpt_bank = chisel::PriorityEncoder<kCoreWidth>(head_vals);
    const unsigned com_xcpt_entry = entry_idx(com_idx, com_xcpt_bank);

    t.rollback = rollback ? 1 : 0;
    t.com_idx = com_idx;
    t.head_vals = head_vals;
    t.com_vals = com_vals;
    t.full = full ? 1 : 0;
    t.empty = empty ? 1 : 0;
    t.rbk_row = rbk_row ? 1 : 0;
    t.rob_head_idx = rob_head_idx;
    t.rob_tail_idx = rob_tail_idx;
    t.com_xcpt_entry = com_xcpt_entry;

    const Q::RobUop& xcpt_uop = q.rob_uop[com_xcpt_entry];
    const Q::RobUop& u0 = q.rob_uop[entry_idx(com_idx, 0)];
    const Q::RobUop& u1 = q.rob_uop[entry_idx(com_idx, 1)];

    out.io_com_load_is_at_rob_head = q.com_load_is_at_rob_head;
    out.io_com_xcpt_bits_badvaddr = sext_addr(q.r_xcpt_badvaddr);
    out.io_com_xcpt_bits_cause = q.r_xcpt_uop_exc_cause;
    out.io_com_xcpt_bits_ftq_idx = xcpt_uop.ftq_idx;
    out.io_com_xcpt_bits_edge_inst = xcpt_uop.edge_inst;
    out.io_com_xcpt_bits_pc_lob = xcpt_uop.pc_lob;

    out.io_commit_rollback = rollback ? 1 : 0;
    out.io_commit_rbk_valids_0 = (rbk_row && chisel::bit(com_vals, 0) && !boom_cfg::kEnableCommitMapTable) ? 1 : 0;
    out.io_commit_rbk_valids_1 = (rbk_row && chisel::bit(com_vals, 1) && !boom_cfg::kEnableCommitMapTable) ? 1 : 0;

    out.io_commit_uops_0_is_br = u0.is_br;
    out.io_commit_uops_0_is_jalr = u0.is_jalr;
    out.io_commit_uops_0_is_jal = u0.is_jal;
    out.io_commit_uops_0_ftq_idx = u0.ftq_idx;
    out.io_commit_uops_0_pdst = u0.pdst;
    out.io_commit_uops_0_stale_pdst = u0.stale_pdst;
    out.io_commit_uops_0_is_fencei = u0.is_fencei;
    out.io_commit_uops_0_uses_ldq = u0.uses_ldq;
    out.io_commit_uops_0_uses_stq = u0.uses_stq;
    out.io_commit_uops_0_ldst = u0.ldst;
    out.io_commit_uops_0_ldst_val = u0.ldst_val;
    out.io_commit_uops_0_dst_rtype = u0.dst_rtype;

    out.io_commit_uops_1_is_br = u1.is_br;
    out.io_commit_uops_1_is_jalr = u1.is_jalr;
    out.io_commit_uops_1_is_jal = u1.is_jal;
    out.io_commit_uops_1_ftq_idx = u1.ftq_idx;
    out.io_commit_uops_1_pdst = u1.pdst;
    out.io_commit_uops_1_stale_pdst = u1.stale_pdst;
    out.io_commit_uops_1_is_fencei = u1.is_fencei;
    out.io_commit_uops_1_uses_ldq = u1.uses_ldq;
    out.io_commit_uops_1_uses_stq = u1.uses_stq;
    out.io_commit_uops_1_ldst = u1.ldst;
    out.io_commit_uops_1_ldst_val = u1.ldst_val;
    out.io_commit_uops_1_dst_rtype = u1.dst_rtype;

    out.io_empty = empty ? 1 : 0;
    out.io_flush_frontend = q.r_xcpt_val;
    out.io_ready = ((q.rob_state == kSNormal) && !full && !q.r_xcpt_val) ? 1 : 0;
    out.io_rob_head_idx = rob_head_idx;
    out.io_rob_tail_idx = rob_tail_idx;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 15 outputs:
    // rob.scala:413-432 Commit & exception arbitration
    bool block_commit = ((q.rob_state != kSNormal) && (q.rob_state != kSWaitTillEmpty)) ||
                        (q.xcpt_d1 != 0) || (q.xcpt_d2 != 0);
    bool will_throw_exception = false;
    bool block_xcpt = false;
    uint8_t will_commit_mask = 0;

    for (int w = 0; w < kCoreWidth; ++w) {
      const unsigned e = entry_idx(q.rob_head, w);
      const bool head_val = chisel::bit(t.head_vals, w);
      const bool can_throw = head_val && chisel::bit(q.rob_exception, e);
      const bool can_com = head_val && !chisel::bit(q.rob_bsy, e) && !in.io_csr_stall;
      will_throw_exception = (can_throw && !block_commit && !block_xcpt) || will_throw_exception;
      const bool wc = can_com && !can_throw && !block_commit;
      if (wc) will_commit_mask |= (1u << w);
      block_commit = (head_val && (!can_com || can_throw)) || block_commit;
      block_xcpt = wc;
    }

    t.will_commit_mask = will_commit_mask;
    t.exception_thrown = will_throw_exception ? 1 : 0;

    // rob.scala:434-467 Exception & flush outputs
    const bool is_mini_exception = (q.r_xcpt_uop_exc_cause == boom::MINI_EXCEPTION_MEM_ORDERING) ||
                                   (q.r_xcpt_uop_exc_cause == boom::MINI_EXCEPTION_CSR_REPLAY);
    const Q::RobUop& xcpt_uop = q.rob_uop[t.com_xcpt_entry];
    const bool insn_sys_pc2epc = (t.head_vals != 0) && (xcpt_uop.is_sys_pc2epc != 0);
    const bool refetch_inst = will_throw_exception || insn_sys_pc2epc;

    uint8_t flush_commit_mask = 0;
    for (int w = 0; w < kCoreWidth; ++w) {
      if (chisel::bit(will_commit_mask, w) && q.rob_uop[entry_idx(t.com_idx, w)].flush_on_commit) {
        flush_commit_mask |= (1u << w);
      }
    }
    const bool flush_commit = (flush_commit_mask != 0);
    const bool flush_val = will_throw_exception || flush_commit;
    t.flush_val = flush_val ? 1 : 0;

    uint8_t fu_ftq_idx = 0;
    uint8_t fu_pc_lob = 0;
    uint8_t fu_edge_inst = 0;
    uint8_t fu_is_rvc = 0;
    uint8_t fu_uopc = 0;
    if (will_throw_exception) {
      fu_ftq_idx = xcpt_uop.ftq_idx;
      fu_pc_lob = xcpt_uop.pc_lob;
      fu_edge_inst = xcpt_uop.edge_inst;
      fu_is_rvc = xcpt_uop.is_rvc;
      fu_uopc = xcpt_uop.uopc;
    } else if (flush_commit) {
      for (int w = 0; w < kCoreWidth; ++w) {
        if (chisel::bit(flush_commit_mask, w)) {
          const Q::RobUop& u = q.rob_uop[entry_idx(t.com_idx, w)];
          fu_ftq_idx |= u.ftq_idx;
          fu_pc_lob |= u.pc_lob;
          fu_edge_inst |= u.edge_inst;
          fu_is_rvc |= u.is_rvc;
          fu_uopc |= u.uopc;
        }
      }
    }

    out.io_com_xcpt_valid = (will_throw_exception && !is_mini_exception) ? 1 : 0;
    out.io_flush_valid = flush_val ? 1 : 0;
    out.io_flush_bits_ftq_idx = fu_ftq_idx;
    out.io_flush_bits_pc_lob = fu_pc_lob;
    out.io_flush_bits_edge_inst = fu_edge_inst;
    out.io_flush_bits_is_rvc = fu_is_rvc;
    out.io_flush_bits_flush_typ = get_flush_type(
        flush_val,
        will_throw_exception && !is_mini_exception,
        flush_commit && (fu_uopc == boom::uopERET),
        refetch_inst);

    // rob.scala:322-335 Commit valids, arch_valids, debug_fsrc b2 bypass
    const bool wc0 = chisel::bit(will_commit_mask, 0);
    const bool wc1 = chisel::bit(will_commit_mask, 1);
    const unsigned com_e0 = entry_idx(t.com_idx, 0);
    const unsigned com_e1 = entry_idx(t.com_idx, 1);

    out.io_commit_valids_0 = wc0 ? 1 : 0;
    out.io_commit_valids_1 = wc1 ? 1 : 0;
    out.io_commit_arch_valids_0 = (wc0 && !chisel::bit(q.rob_predicated, com_e0)) ? 1 : 0;
    out.io_commit_arch_valids_1 = (wc1 && !chisel::bit(q.rob_predicated, com_e1)) ? 1 : 0;

    const unsigned b2_row = in.io_brupdate_b2_uop_rob_idx >> kBankBits;
    const unsigned b2_bank = in.io_brupdate_b2_uop_rob_idx & kBankMask;
    const bool b2_hit_com = (in.io_brupdate_b2_mispredict != 0) && (b2_row == t.com_idx);
    out.io_commit_uops_0_debug_fsrc = (b2_hit_com && b2_bank == 0) ? boom::BSRC_C : q.rob_uop[com_e0].debug_fsrc;
    out.io_commit_uops_1_debug_fsrc = (b2_hit_com && b2_bank == 1) ? boom::BSRC_C : q.rob_uop[com_e1].debug_fsrc;

    // rob.scala:470-496 FP flags accrual on commit
    bool fflags_val = false;
    uint8_t fflags_bits = 0;
    for (int w = 0; w < kCoreWidth; ++w) {
      const Q::RobUop& cu = q.rob_uop[entry_idx(t.com_idx, w)];
      if (chisel::bit(will_commit_mask, w) && cu.fp_val && !cu.uses_stq) {
        fflags_val = true;
        fflags_bits |= q.rob_fflags[entry_idx(q.rob_head, w)];
      }
    }
    out.io_commit_fflags_valid = fflags_val ? 1 : 0;
    out.io_commit_fflags_bits = fflags_bits;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // 1. Unreset pipeline / output registers (updated every cycle regardless of reset)
    // rob.scala:413, 681, 696, 737
    d.xcpt_d1 = t.exception_thrown;
    d.xcpt_d2 = q.xcpt_d1;
    const unsigned head_ld_bank = chisel::PriorityEncoder<kCoreWidth>(t.head_vals);
    d.com_load_is_at_rob_head =
        (q.rob_uop[entry_idx(q.rob_head, head_ld_bank)].uses_ldq && (t.will_commit_mask == 0)) ? 1 : 0;

    // 2. Unreset per-entry registers (rob_uop, rob_br_mask, rob_fflags, rob_bsy, rob_exception, rob_predicated)
    Q::EntryMask next_bsy = q.rob_bsy;
    Q::EntryMask next_exc = q.rob_exception;
    Q::EntryMask next_pred = q.rob_predicated;

    // 2a. Dispatch (rob.scala:244-258)
    if (in.io_enq_valids_0) {
      const unsigned e = entry_idx(q.rob_tail, 0);
      const Q::EntryMask bit_m = chisel::onehot(e);
      write_enq_uop_0(in, d.rob_uop.at(e));
      d.rob_br_mask.at(e) = in.io_enq_uops_0_br_mask;
      d.rob_fflags.at(e) = 0;
      if (!(in.io_enq_uops_0_is_fence || in.io_enq_uops_0_is_fencei)) next_bsy |= bit_m;
      else next_bsy &= ~bit_m;
      if (in.io_enq_uops_0_exception) next_exc |= bit_m;
      else next_exc &= ~bit_m;
      next_pred &= ~bit_m;
    }
    if (in.io_enq_valids_1) {
      const unsigned e = entry_idx(q.rob_tail, 1);
      const Q::EntryMask bit_m = chisel::onehot(e);
      write_enq_uop_1(in, d.rob_uop.at(e));
      d.rob_br_mask.at(e) = in.io_enq_uops_1_br_mask;
      d.rob_fflags.at(e) = 0;
      if (!(in.io_enq_uops_1_is_fence || in.io_enq_uops_1_is_fencei)) next_bsy |= bit_m;
      else next_bsy &= ~bit_m;
      if (in.io_enq_uops_1_exception) next_exc |= bit_m;
      else next_exc &= ~bit_m;
      next_pred &= ~bit_m;
    }

    // 2b. Writeback ports 0..4 (rob.scala:264-273; ports 1, 2, 4 have predicated=0 in this design)
    apply_wb(in.io_wb_resps_0_valid != 0, in.io_wb_resps_0_bits_uop_rob_idx, in.io_wb_resps_0_bits_predicated != 0, next_bsy, next_pred);
    apply_wb(in.io_wb_resps_1_valid != 0, in.io_wb_resps_1_bits_uop_rob_idx, false, next_bsy, next_pred);
    apply_wb(in.io_wb_resps_2_valid != 0, in.io_wb_resps_2_bits_uop_rob_idx, false, next_bsy, next_pred);
    apply_wb(in.io_wb_resps_3_valid != 0, in.io_wb_resps_3_bits_uop_rob_idx, in.io_wb_resps_3_bits_predicated != 0, next_bsy, next_pred);
    apply_wb(in.io_wb_resps_4_valid != 0, in.io_wb_resps_4_bits_uop_rob_idx, false, next_bsy, next_pred);

    // 2c. Store busy clears (rob.scala:282-290)
    if (in.io_lsu_clr_bsy_0_valid) next_bsy &= ~chisel::onehot(in.io_lsu_clr_bsy_0_bits);
    if (in.io_lsu_clr_bsy_1_valid) next_bsy &= ~chisel::onehot(in.io_lsu_clr_bsy_1_bits);

    // 2d. Accruing fflags (rob.scala:300-305)
    if (in.io_fflags_0_valid) d.rob_fflags.at(in.io_fflags_0_bits_uop_rob_idx) = in.io_fflags_0_bits_flags;
    if (in.io_fflags_1_valid) d.rob_fflags.at(in.io_fflags_1_bits_uop_rob_idx) = in.io_fflags_1_bits_flags;

    // 2e. LSU exceptions (rob.scala:311-319; csr_replay is constant 0 in this design)
    if (in.io_lxcpt_valid) next_exc |= chisel::onehot(in.io_lxcpt_bits_uop_rob_idx);

    // 2f. Rollback clears rob_exception for com_idx row (rob.scala:344-347)
    if (t.rbk_row) {
      next_exc &= ~(kBankAllMask << (t.com_idx << kBankBits));
    }

    // 2g. Branch resolve updates rob_br_mask for valid non-killed entries (rob.scala:360-372)
    const Q::BrMask res_mask = in.io_brupdate_b1_resolve_mask;
    const Q::BrMask mis_mask = in.io_brupdate_b1_mispredict_mask;
    if (res_mask != 0) {
      chisel::for_each_set(q.rob_val, [&](unsigned e) {
        const Q::BrMask bm = q.rob_br_mask[e];
        if ((bm & mis_mask) == 0 && (bm & res_mask) != 0) {
          d.rob_br_mask.at(e) = bm & ~res_mask;
        }
      });
    }

    // 2h. Branch b2 mispredict debug_fsrc update (rob.scala:376-380)
    if (in.io_brupdate_b2_mispredict) {
      d.rob_uop.at(in.io_brupdate_b2_uop_rob_idx).debug_fsrc = boom::BSRC_C;
    }

    if (next_bsy != q.rob_bsy) d.rob_bsy = next_bsy;
    if (next_exc != q.rob_exception) d.rob_exception = next_exc;
    if (next_pred != q.rob_predicated) d.rob_predicated = next_pred;

    // 3. Exception tracking logic (rob.scala:500-534)
    const bool enq_xcpt_0 = (in.io_enq_valids_0 != 0) && (in.io_enq_uops_0_exception != 0);
    const bool enq_xcpt_1 = (in.io_enq_valids_1 != 0) && (in.io_enq_uops_1_exception != 0);
    const bool enq_xcpt_any = enq_xcpt_0 || enq_xcpt_1;
    const bool can_track_xcpt = !t.flush_val && !t.rollback;

    Q::BrMask next_xcpt_br_mask = q.r_xcpt_uop_br_mask;
    bool set_xcpt_val = (q.r_xcpt_val != 0);

    if (can_track_xcpt) {
      if (in.io_lxcpt_valid) {
        if (!q.r_xcpt_val || is_older(in.io_lxcpt_bits_uop_rob_idx, q.r_xcpt_uop_rob_idx, t.rob_head_idx)) {
          set_xcpt_val = true;
          next_xcpt_br_mask = in.io_lxcpt_bits_uop_br_mask;
          d.r_xcpt_uop_rob_idx = in.io_lxcpt_bits_uop_rob_idx;
          d.r_xcpt_uop_exc_cause = in.io_lxcpt_bits_cause;
          d.r_xcpt_badvaddr = in.io_lxcpt_bits_badvaddr;
        }
      } else if (!q.r_xcpt_val && enq_xcpt_any) {
        set_xcpt_val = true;
        const uint64_t pc_base = in.io_xcpt_fetch_pc & ~chisel::low_mask(kPcLobBits);
        if (enq_xcpt_0) {
          next_xcpt_br_mask = in.io_enq_uops_0_br_mask;
          d.r_xcpt_uop_rob_idx = in.io_enq_uops_0_rob_idx;
          d.r_xcpt_uop_exc_cause = in.io_enq_uops_0_exc_cause;
          d.r_xcpt_badvaddr = pc_base | in.io_enq_uops_0_pc_lob;
        } else {
          next_xcpt_br_mask = in.io_enq_uops_1_br_mask;
          d.r_xcpt_uop_rob_idx = in.io_enq_uops_1_rob_idx;
          d.r_xcpt_uop_exc_cause = in.io_enq_uops_1_exc_cause;
          d.r_xcpt_badvaddr = pc_base | in.io_enq_uops_1_pc_lob;
        }
      }
    }
    d.r_xcpt_uop_br_mask = next_xcpt_br_mask & ~res_mask;

    // 4. Resettable registers (RegInit)
    if (in.reset) {
      d.rob_state = kSReset;
      d.rob_head = 0;
      d.rob_head_lsb = 0;
      d.rob_tail = 0;
      d.rob_tail_lsb = 0;
      d.maybe_full = 0;
      d.r_partial_row = 0;
      d.r_xcpt_val = 0;
      d.rob_val = 0;
      return;
    }

    const uint8_t enq_valids_mask = (in.io_enq_valids_1 << 1) | in.io_enq_valids_0;

    // 4a. r_partial_row (rob.scala:557-559)
    if (enq_valids_mask != 0) d.r_partial_row = in.io_enq_partial_stall;

    // 4b. ROB Head pointer (rob.scala:561-574)
    const bool finished_committing_row =
        (t.will_commit_mask != 0) &&
        ((t.will_commit_mask ^ t.head_vals) == 0) &&
        !(q.r_partial_row && (q.rob_head == q.rob_tail) && !q.maybe_full);
    bool rob_deq = false;
    if (finished_committing_row) {
      d.rob_head = (q.rob_head + 1) & kRowMask;
      d.rob_head_lsb = 0;
      rob_deq = true;
    } else {
      d.rob_head_lsb = chisel::OHToUInt<kCoreWidth>(chisel::PriorityEncoderOH<kCoreWidth>(t.head_vals));
    }

    // 4c. ROB Tail pointer (rob.scala:621-642)
    bool rob_enq = false;
    if (t.rollback && ((q.rob_tail != q.rob_head) || (q.maybe_full != 0))) {
      d.rob_tail = (q.rob_tail - 1) & kRowMask;
      d.rob_tail_lsb = kCoreWidth - 1;
      rob_deq = true;
    } else if (t.rollback && (q.rob_tail == q.rob_head) && !q.maybe_full) {
      d.rob_tail_lsb = q.rob_head_lsb;
    } else if (in.io_brupdate_b2_mispredict) {
      d.rob_tail = ((in.io_brupdate_b2_uop_rob_idx >> kBankBits) + 1) & kRowMask;
      d.rob_tail_lsb = 0;
    } else if ((enq_valids_mask != 0) && !in.io_enq_partial_stall) {
      d.rob_tail = (q.rob_tail + 1) & kRowMask;
      d.rob_tail_lsb = 0;
      rob_enq = true;
    } else if ((enq_valids_mask != 0) && in.io_enq_partial_stall) {
      d.rob_tail_lsb = chisel::PriorityEncoder<kCoreWidth>(~mask_lower(enq_valids_mask, kCoreWidth));
    }

    // 4d. maybe_full & r_xcpt_val (rob.scala:662, 532-534)
    d.maybe_full = ((!rob_deq && (rob_enq || (q.maybe_full != 0))) || (mis_mask != 0)) ? 1 : 0;
    d.r_xcpt_val = (!t.flush_val && ((mis_mask & next_xcpt_br_mask) == 0) && set_xcpt_val) ? 1 : 0;

    // 4e. rob_val bitmask (enq -> rbk -> branch kill -> commit, rob.scala:244, 344, 360, 383)
    Q::EntryMask next_val = q.rob_val;
    if (enq_valids_mask != 0) {
      next_val |= (Q::EntryMask(enq_valids_mask) << (q.rob_tail << kBankBits));
    }
    if (t.rbk_row) {
      next_val &= ~(kBankAllMask << (t.com_idx << kBankBits));
    }
    if (mis_mask != 0) {
      chisel::for_each_set(next_val, [&](unsigned e) {
        if ((q.rob_br_mask[e] & mis_mask) != 0) next_val &= ~chisel::onehot(e);
      });
    }
    if (t.will_commit_mask != 0) {
      next_val &= ~(Q::EntryMask(t.will_commit_mask) << (q.rob_head << kBankBits));
    }
    if (next_val != q.rob_val) d.rob_val = next_val;

    // 4f. ROB FSM (rob.scala:675-705, !kEnableCommitMapTable)
    switch (q.rob_state) {
      case kSReset:
        d.rob_state = kSNormal;
        break;
      case kSNormal:
        if (q.xcpt_d2) {
          d.rob_state = kSRollback;
        } else if ((in.io_enq_valids_0 && in.io_enq_uops_0_is_unique) ||
                   (in.io_enq_valids_1 && in.io_enq_uops_1_is_unique)) {
          d.rob_state = kSWaitTillEmpty;
        }
        break;
      case kSRollback:
        if (t.empty) d.rob_state = kSNormal;
        break;
      case kSWaitTillEmpty:
        if (q.xcpt_d1) d.rob_state = kSRollback;
        else if (t.empty) d.rob_state = kSNormal;
        break;
      default:
        break;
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
