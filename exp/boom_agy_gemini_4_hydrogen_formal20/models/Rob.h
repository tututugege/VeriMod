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
    static constexpr int kWidth = boom_cfg::kDecodeWidth;
    static constexpr int kRows = boom_cfg::kNumRobEntries / boom_cfg::kDecodeWidth;
    static constexpr int kRowBits = chisel::log2ceil(kRows);
    static constexpr int kBankBits = chisel::log2ceil(kWidth);
    static constexpr int kRobAddrBits = chisel::log2ceil(boom_cfg::kNumRobEntries);
    static constexpr int kCoreMaxAddrBits = 40;
    static constexpr int kPcLobBits = 6;
    using EntryMask = boom_cfg::uint_for_t<boom_cfg::kNumRobEntries>;

    uint8_t rob_state = 0;             // 2b: 0=s_reset, 1=s_normal, 2=s_rollback, 3=s_wait_till_empty
    uint8_t rob_head = 0;              // kRowBits
    uint8_t rob_head_lsb = 0;          // kBankBits
    uint8_t rob_tail = 0;              // kRowBits
    uint8_t rob_tail_lsb = 0;          // kBankBits
    uint8_t maybe_full = 0;            // 1b
    uint8_t r_partial_row = 0;         // 1b

    uint8_t r_xcpt_val = 0;            // 1b
    uint16_t r_xcpt_uop_br_mask = 0;   // kMaxBrCount
    uint8_t r_xcpt_uop_rob_idx = 0;    // kRobAddrBits
    uint64_t r_xcpt_uop_exc_cause = 0; // 64b
    uint64_t r_xcpt_badvaddr = 0;      // kCoreMaxAddrBits

    uint8_t exc_thrown_d1 = 0;         // RegNext(exception_thrown)
    uint8_t exc_thrown_d2 = 0;         // RegNext(RegNext(exception_thrown))
    uint8_t io_com_load_is_at_rob_head_REG = 0;

    EntryMask rob_val = 0;             // per-entry valid bitmask indexed by rob_idx = (row << kBankBits) | bank
    EntryMask rob_bsy = 0;             // per-entry busy bitmask
    EntryMask rob_exception = 0;       // per-entry exception bitmask
    EntryMask rob_predicated = 0;      // per-entry predicated bitmask
    llmcpp::DArr<uint8_t, boom_cfg::kNumRobEntries> rob_fflags{};
    llmcpp::DArr<uint16_t, boom_cfg::kNumRobEntries> rob_br_mask{};
    llmcpp::DArr<boom::MicroOp, boom_cfg::kNumRobEntries> rob_uop{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    uint8_t com_idx = 0;
    uint8_t head_vals_mask = 0;
    uint8_t empty = 0;
    uint8_t full = 0;
    uint8_t rbk_row = 0;
    uint8_t rob_head_idx = 0;
    uint8_t will_commit_mask = 0;
    uint8_t exception_thrown = 0;
    uint8_t flush_val = 0;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models boom.v3.exu.Rob (src/generators/boom/src/main/scala/v3/exu/rob.scala).
    // Note: rob_pnr / rob_unsafe / debug_inst_mem / debug_wdata reach no output in Rob_Out and are omitted.
    // ph_state: pointer outputs, empty/ready, rollback signals, commit uop static fields, com_xcpt payload.
    // ph_0:     commit valids/arch_valids, debug_fsrc, fflags, com_xcpt.valid, flush.* outputs.
    // ph_next:  dispatch, wb_resps, lsu_clr_bsy, fflags, lxcpt, rollback, branch kill/resolve, pointers, FSM.
    static constexpr uint8_t kStateReset = 0;
    static constexpr uint8_t kStateNormal = 1;
    static constexpr uint8_t kStateRollback = 2;
    static constexpr uint8_t kStateWaitTillEmpty = 3;

    // util.scala:361 IsOlder
    LLMCPP_HELPER bool is_older(uint8_t i0, uint8_t i1, uint8_t head) {
      return ((i0 < i1) ^ (i0 < head) ^ (i1 < head)) != 0;
    }

    // util.scala:198 WrapInc
    template <int N>
    LLMCPP_HELPER uint8_t wrap_inc(uint8_t v) {
      if constexpr ((N & (N - 1)) == 0) {
        return (v + 1u) & chisel::low_mask(chisel::log2ceil(N));
      } else {
        return (v == (N - 1)) ? 0 : (v + 1u);
      }
    }

    // util.scala:215 WrapDec
    template <int N>
    LLMCPP_HELPER uint8_t wrap_dec(uint8_t v) {
      if constexpr ((N & (N - 1)) == 0) {
        return (v - 1u) & chisel::low_mask(chisel::log2ceil(N));
      } else {
        return (v == 0) ? (N - 1) : (v - 1u);
      }
    }

    // util.scala:369 MaskLower
    template <int N>
    LLMCPP_HELPER uint64_t mask_lower(uint64_t in) {
      uint64_t r = 0;
      for (int i = 0; i < N; ++i) r |= (in >> i);
      return r & chisel::low_mask(N);
    }

    // util.scala:257 Sext
    LLMCPP_HELPER uint64_t sext_addr(uint64_t addr) {
      uint64_t v = addr & chisel::low_mask(Q::kCoreMaxAddrBits);
      if (chisel::bit(v, Q::kCoreMaxAddrBits - 1)) v |= ~chisel::low_mask(Q::kCoreMaxAddrBits);
      return v;
    }

    // rob.scala:320 Writeback helper for a single port
    LLMCPP_HELPER void apply_wb(bool valid, uint8_t rob_idx, bool predicated,
                                Q::EntryMask& bsy, Q::EntryMask& pred) {
      if (valid) {
        Q::EntryMask bit = chisel::onehot(rob_idx);
        bsy &= ~bit;
        if (predicated) pred |= bit;
        else pred &= ~bit;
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
    // rob.scala:213-224, 650-655 Pointers, empty, ready, rollback
    t.com_idx = (q.rob_state == kStateRollback) ? q.rob_tail : q.rob_head;
    t.head_vals_mask = (q.rob_val >> (q.rob_head << Q::kBankBits)) & chisel::low_mask(Q::kWidth);
    t.rob_head_idx = (q.rob_head << Q::kBankBits) | q.rob_head_lsb;
    uint8_t rob_tail_idx = (q.rob_tail << Q::kBankBits) | q.rob_tail_lsb;
    t.empty = ((q.rob_head == q.rob_tail) && (t.head_vals_mask == 0)) ? 1 : 0;
    t.full = ((q.rob_head == q.rob_tail) && (q.maybe_full != 0)) ? 1 : 0;
    t.rbk_row = ((q.rob_state == kStateRollback) && !t.full) ? 1 : 0;

    out.io_rob_head_idx = t.rob_head_idx;
    out.io_rob_tail_idx = rob_tail_idx;
    out.io_empty = t.empty;
    out.io_ready = ((q.rob_state == kStateNormal) && !t.full && !q.r_xcpt_val) ? 1 : 0;
    out.io_flush_frontend = q.r_xcpt_val;
    out.io_com_load_is_at_rob_head = q.io_com_load_is_at_rob_head_REG;

    // rob.scala:344-354 Rollback outputs
    uint8_t com_vals = (q.rob_val >> (t.com_idx << Q::kBankBits)) & chisel::low_mask(Q::kWidth);
    uint8_t rbk_valids = t.rbk_row ? com_vals : 0;
    out.io_commit_rollback = (q.rob_state == kStateRollback) ? 1 : 0;
    out.io_commit_rbk_valids_0 = chisel::bit(rbk_valids, 0);
    out.io_commit_rbk_valids_1 = chisel::bit(rbk_valids, 1);

    // rob.scala:330 Commit uops (debug_fsrc depends on b2.mispredict so it is written in ph_0)
    const boom::MicroOp& u0 = q.rob_uop[(t.com_idx << Q::kBankBits) | 0];
    const boom::MicroOp& u1 = q.rob_uop[(t.com_idx << Q::kBankBits) | 1];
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

    // rob.scala:486-504 Communicate exceptions (static fields)
    const boom::MicroOp& com_xcpt_uop = chisel::bit(t.head_vals_mask, 0) ? u0 : u1;
    Rob_io::store_io_com_xcpt_bits(out, com_xcpt_uop);
    out.io_com_xcpt_bits_cause = q.r_xcpt_uop_exc_cause;
    out.io_com_xcpt_bits_badvaddr = sext_addr(q.r_xcpt_badvaddr);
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
    // rob.scala:455-485 Commit & exception throwing logic
    uint8_t head_bsy = (q.rob_bsy >> (q.rob_head << Q::kBankBits)) & chisel::low_mask(Q::kWidth);
    uint8_t head_exc = (q.rob_exception >> (q.rob_head << Q::kBankBits)) & chisel::low_mask(Q::kWidth);
    uint8_t can_throw_xcpt = t.head_vals_mask & head_exc;
    uint8_t can_commit = in.io_csr_stall ? 0 : (t.head_vals_mask & ~head_bsy);

    bool block_commit = ((q.rob_state != kStateNormal) && (q.rob_state != kStateWaitTillEmpty)) ||
                        q.exc_thrown_d1 || q.exc_thrown_d2;
    bool will_throw_exception = false;
    bool block_xcpt = false;
    uint8_t wc_mask = 0;

    for (int w = 0; w < Q::kWidth; ++w) {
      bool hv = chisel::bit(t.head_vals_mask, w);
      bool cc = chisel::bit(can_commit, w);
      bool ctex = chisel::bit(can_throw_xcpt, w);
      will_throw_exception = (ctex && !block_commit && !block_xcpt) || will_throw_exception;
      bool wc = cc && !ctex && !block_commit;
      if (wc) wc_mask |= (1u << w);
      block_commit = (hv && (!cc || ctex)) || block_commit;
      block_xcpt = wc;
    }

    t.will_commit_mask = wc_mask;
    t.exception_thrown = will_throw_exception ? 1 : 0;

    bool is_mini_xcpt = (q.r_xcpt_uop_exc_cause == boom::MINI_EXCEPTION_MEM_ORDERING) ||
                        (q.r_xcpt_uop_exc_cause == boom::MINI_EXCEPTION_CSR_REPLAY);
    out.io_com_xcpt_valid = (t.exception_thrown && !is_mini_xcpt) ? 1 : 0;

    out.io_commit_valids_0 = chisel::bit(wc_mask, 0);
    out.io_commit_valids_1 = chisel::bit(wc_mask, 1);
    uint8_t com_pred = (q.rob_predicated >> (t.com_idx << Q::kBankBits)) & chisel::low_mask(Q::kWidth);
    uint8_t arch_valids = wc_mask & ~com_pred;
    out.io_commit_arch_valids_0 = chisel::bit(arch_valids, 0);
    out.io_commit_arch_valids_1 = chisel::bit(arch_valids, 1);

    // rob.scala:335-341 b2.mispredict debug_fsrc override
    const boom::MicroOp& u0 = q.rob_uop[(t.com_idx << Q::kBankBits) | 0];
    const boom::MicroOp& u1 = q.rob_uop[(t.com_idx << Q::kBankBits) | 1];
    bool b2_match_row = in.io_brupdate_b2_mispredict && ((in.io_brupdate_b2_uop_rob_idx >> Q::kBankBits) == t.com_idx);
    uint8_t b2_bank = in.io_brupdate_b2_uop_rob_idx & chisel::low_mask(Q::kBankBits);
    out.io_commit_uops_0_debug_fsrc = (b2_match_row && b2_bank == 0) ? boom::BSRC_C : u0.debug_fsrc;
    out.io_commit_uops_1_debug_fsrc = (b2_match_row && b2_bank == 1) ? boom::BSRC_C : u1.debug_fsrc;

    // rob.scala:528-555 FP fflags
    bool fv0 = chisel::bit(wc_mask, 0) && u0.fp_val && !u0.uses_stq;
    bool fv1 = chisel::bit(wc_mask, 1) && u1.fp_val && !u1.uses_stq;
    out.io_commit_fflags_valid = (fv0 || fv1) ? 1 : 0;
    out.io_commit_fflags_bits = (fv0 ? q.rob_fflags[(q.rob_head << Q::kBankBits) | 0] : 0) |
                                (fv1 ? q.rob_fflags[(q.rob_head << Q::kBankBits) | 1] : 0);

    // rob.scala:495-525 Flush signals
    bool fcm0 = chisel::bit(wc_mask, 0) && u0.flush_on_commit;
    bool fcm1 = chisel::bit(wc_mask, 1) && u1.flush_on_commit;
    bool flush_commit = fcm0 || fcm1;
    t.flush_val = (t.exception_thrown || flush_commit) ? 1 : 0;

    const boom::MicroOp& com_xcpt_uop = chisel::bit(t.head_vals_mask, 0) ? u0 : u1;
    boom::MicroOp flush_uop{};
    if (t.exception_thrown) {
      flush_uop = com_xcpt_uop;
    } else {
      if (fcm0) {
        flush_uop.ftq_idx |= u0.ftq_idx;
        flush_uop.edge_inst |= u0.edge_inst;
        flush_uop.is_rvc |= u0.is_rvc;
        flush_uop.pc_lob |= u0.pc_lob;
        flush_uop.uopc |= u0.uopc;
      }
      if (fcm1) {
        flush_uop.ftq_idx |= u1.ftq_idx;
        flush_uop.edge_inst |= u1.edge_inst;
        flush_uop.is_rvc |= u1.is_rvc;
        flush_uop.pc_lob |= u1.pc_lob;
        flush_uop.uopc |= u1.uopc;
      }
    }
    Rob_io::store_io_flush_bits(out, flush_uop);
    out.io_flush_valid = t.flush_val;

    bool insn_sys_pc2epc = (t.head_vals_mask != 0) && com_xcpt_uop.is_sys_pc2epc;
    bool i_eret = flush_commit && (flush_uop.uopc == boom::uopERET);
    bool i_xcpt = t.exception_thrown && !is_mini_xcpt;
    bool i_refetch = t.exception_thrown || insn_sys_pc2epc;
    out.io_flush_bits_flush_typ = t.flush_val ? (i_eret ? 3 : (i_xcpt ? 1 : (i_refetch ? 2 : 4))) : 0;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // -------------------------------------------------------------------------
    // Registers outside `if (reset)` in Rob.sv (always updated unconditionally)
    // -------------------------------------------------------------------------
    d.exc_thrown_d1 = t.exception_thrown;
    d.exc_thrown_d2 = q.exc_thrown_d1;

    const boom::MicroOp& head_uop_sel = chisel::bit(t.head_vals_mask, 0)
                                          ? q.rob_uop[(q.rob_head << Q::kBankBits) | 0]
                                          : q.rob_uop[(q.rob_head << Q::kBankBits) | 1];
    d.io_com_load_is_at_rob_head_REG = (head_uop_sel.uses_ldq && (t.will_commit_mask == 0)) ? 1 : 0;

    // Exception tracking (rob.scala:558-595)
    uint16_t next_xcpt_br_mask = q.r_xcpt_uop_br_mask;
    bool enq_xcpt0 = in.io_enq_valids_0 && in.io_enq_uops_0_exception;
    bool enq_xcpt1 = in.io_enq_valids_1 && in.io_enq_uops_1_exception;
    bool next_xcpt_val = q.r_xcpt_val != 0;

    if (!t.flush_val && (q.rob_state != kStateRollback)) {
      if (in.io_lxcpt_valid) {
        if (!q.r_xcpt_val || is_older(in.io_lxcpt_bits_uop_rob_idx, q.r_xcpt_uop_rob_idx, t.rob_head_idx)) {
          next_xcpt_val = true;
          next_xcpt_br_mask = in.io_lxcpt_bits_uop_br_mask;
          d.r_xcpt_uop_rob_idx = in.io_lxcpt_bits_uop_rob_idx;
          d.r_xcpt_uop_exc_cause = in.io_lxcpt_bits_cause;
          d.r_xcpt_badvaddr = in.io_lxcpt_bits_badvaddr;
        }
      } else if (!q.r_xcpt_val && (enq_xcpt0 || enq_xcpt1)) {
        next_xcpt_val = true;
        if (enq_xcpt0) {
          next_xcpt_br_mask = in.io_enq_uops_0_br_mask;
          d.r_xcpt_uop_rob_idx = in.io_enq_uops_0_rob_idx;
          d.r_xcpt_uop_exc_cause = in.io_enq_uops_0_exc_cause;
          d.r_xcpt_badvaddr = (in.io_xcpt_fetch_pc & ~chisel::low_mask(Q::kPcLobBits)) | in.io_enq_uops_0_pc_lob;
        } else {
          next_xcpt_br_mask = in.io_enq_uops_1_br_mask;
          d.r_xcpt_uop_rob_idx = in.io_enq_uops_1_rob_idx;
          d.r_xcpt_uop_exc_cause = in.io_enq_uops_1_exc_cause;
          d.r_xcpt_badvaddr = (in.io_xcpt_fetch_pc & ~chisel::low_mask(Q::kPcLobBits)) | in.io_enq_uops_1_pc_lob;
        }
      }
    }
    d.r_xcpt_uop_br_mask = next_xcpt_br_mask & ~in.io_brupdate_b1_resolve_mask;

    // Per-entry non-reset updates in Chisel last-connect order
    Q::EntryMask next_bsy = q.rob_bsy;
    Q::EntryMask next_exc = q.rob_exception;
    Q::EntryMask next_pred = q.rob_predicated;

    // 1. Dispatch (enq)
    if (in.io_enq_valids_0) {
      uint8_t idx = (q.rob_tail << Q::kBankBits) | 0;
      Q::EntryMask bit = chisel::onehot(idx);
      boom::MicroOp u{};
      Rob_io::load_io_enq_uops_0(in, u);
      d.rob_uop.at(idx) = u;
      d.rob_br_mask.at(idx) = in.io_enq_uops_0_br_mask;
      d.rob_fflags.at(idx) = 0;
      if (!(in.io_enq_uops_0_is_fence || in.io_enq_uops_0_is_fencei)) next_bsy |= bit;
      else next_bsy &= ~bit;
      if (in.io_enq_uops_0_exception) next_exc |= bit;
      else next_exc &= ~bit;
      next_pred &= ~bit;
    }
    if (in.io_enq_valids_1) {
      uint8_t idx = (q.rob_tail << Q::kBankBits) | 1;
      Q::EntryMask bit = chisel::onehot(idx);
      boom::MicroOp u{};
      Rob_io::load_io_enq_uops_1(in, u);
      d.rob_uop.at(idx) = u;
      d.rob_br_mask.at(idx) = in.io_enq_uops_1_br_mask;
      d.rob_fflags.at(idx) = 0;
      if (!(in.io_enq_uops_1_is_fence || in.io_enq_uops_1_is_fencei)) next_bsy |= bit;
      else next_bsy &= ~bit;
      if (in.io_enq_uops_1_exception) next_exc |= bit;
      else next_exc &= ~bit;
      next_pred &= ~bit;
    }

    // 2. Writeback (wb_resps 0..4; ports 1, 2, 4 have predicated=0)
    apply_wb(in.io_wb_resps_0_valid != 0, in.io_wb_resps_0_bits_uop_rob_idx, in.io_wb_resps_0_bits_predicated != 0, next_bsy, next_pred);
    apply_wb(in.io_wb_resps_1_valid != 0, in.io_wb_resps_1_bits_uop_rob_idx, false, next_bsy, next_pred);
    apply_wb(in.io_wb_resps_2_valid != 0, in.io_wb_resps_2_bits_uop_rob_idx, false, next_bsy, next_pred);
    apply_wb(in.io_wb_resps_3_valid != 0, in.io_wb_resps_3_bits_uop_rob_idx, in.io_wb_resps_3_bits_predicated != 0, next_bsy, next_pred);
    apply_wb(in.io_wb_resps_4_valid != 0, in.io_wb_resps_4_bits_uop_rob_idx, false, next_bsy, next_pred);

    // 3. LSU clear busy (lsu_clr_bsy 0..1)
    if (in.io_lsu_clr_bsy_0_valid) next_bsy &= ~chisel::onehot(in.io_lsu_clr_bsy_0_bits);
    if (in.io_lsu_clr_bsy_1_valid) next_bsy &= ~chisel::onehot(in.io_lsu_clr_bsy_1_bits);

    // 4. Accruing fflags (fflags 0..1)
    if (in.io_fflags_0_valid) d.rob_fflags.at(in.io_fflags_0_bits_uop_rob_idx) = in.io_fflags_0_bits_flags;
    if (in.io_fflags_1_valid) d.rob_fflags.at(in.io_fflags_1_bits_uop_rob_idx) = in.io_fflags_1_bits_flags;

    // 5. LSU exception
    if (in.io_lxcpt_valid) next_exc |= chisel::onehot(in.io_lxcpt_bits_uop_rob_idx);

    // 6. Rollback clears rob_exception at com_idx
    Q::EntryMask rbk_row_mask = chisel::low_mask(Q::kWidth) << (t.com_idx << Q::kBankBits);
    if (t.rbk_row) next_exc &= ~rbk_row_mask;

    // 7. Branch resolve for valid entries not killed by mispredict
    LLMCPP_FOR_EACH_BIT(idx, boom_cfg::kNumRobEntries, q.rob_val) {
      uint16_t bm = q.rob_br_mask[idx];
      if ((bm & in.io_brupdate_b1_mispredict_mask) == 0) {
        d.rob_br_mask.at(idx) = bm & ~in.io_brupdate_b1_resolve_mask;
      }
    }

    // 8. b2 mispredict debug_fsrc update
    if (in.io_brupdate_b2_mispredict) {
      d.rob_uop.update(in.io_brupdate_b2_uop_rob_idx, [](auto& e) { e.debug_fsrc = boom::BSRC_C; });
    }

    d.rob_bsy = next_bsy;
    d.rob_exception = next_exc;
    d.rob_predicated = next_pred;

    // -------------------------------------------------------------------------
    // Registers inside `if (reset) ... else ...` in Rob.sv
    // -------------------------------------------------------------------------
    if (in.reset) {
      d.rob_state = kStateReset;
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

    // r_xcpt_val
    bool xcpt_killed = (in.io_brupdate_b1_mispredict_mask & next_xcpt_br_mask) != 0;
    d.r_xcpt_val = (next_xcpt_val && !t.flush_val && !xcpt_killed) ? 1 : 0;

    // rob_val
    Q::EntryMask enq_entry_mask = 0;
    if (in.io_enq_valids_0) enq_entry_mask |= chisel::onehot((q.rob_tail << Q::kBankBits) | 0);
    if (in.io_enq_valids_1) enq_entry_mask |= chisel::onehot((q.rob_tail << Q::kBankBits) | 1);
    Q::EntryMask next_val = q.rob_val | enq_entry_mask;
    if (t.rbk_row) next_val &= ~rbk_row_mask;
    if (in.io_brupdate_b1_mispredict_mask != 0) {
      LLMCPP_FOR_EACH_BIT(idx, boom_cfg::kNumRobEntries, next_val) {
        if ((q.rob_br_mask[idx] & in.io_brupdate_b1_mispredict_mask) != 0) {
          next_val &= ~chisel::onehot(idx);
        }
      }
    }
    next_val &= ~(Q::EntryMask(t.will_commit_mask) << (q.rob_head << Q::kBankBits));
    d.rob_val = next_val;

    // r_partial_row & head pointers
    uint8_t enq_mask = (in.io_enq_valids_1 ? 2u : 0u) | (in.io_enq_valids_0 ? 1u : 0u);
    if (enq_mask != 0) d.r_partial_row = in.io_enq_partial_stall;

    bool finished_committing_row = (t.will_commit_mask != 0) &&
                                   ((t.will_commit_mask ^ t.head_vals_mask) == 0) &&
                                   !(q.r_partial_row && (q.rob_head == q.rob_tail) && !q.maybe_full);
    bool rob_deq = false;
    if (finished_committing_row) {
      d.rob_head = wrap_inc<Q::kRows>(q.rob_head);
      d.rob_head_lsb = 0;
      rob_deq = true;
    } else {
      d.rob_head_lsb = chisel::OHToUInt<Q::kWidth>(chisel::PriorityEncoderOH<Q::kWidth>(t.head_vals_mask));
    }

    // tail pointers
    bool rob_enq = false;
    if ((q.rob_state == kStateRollback) && ((q.rob_tail != q.rob_head) || q.maybe_full)) {
      d.rob_tail = wrap_dec<Q::kRows>(q.rob_tail);
      d.rob_tail_lsb = Q::kWidth - 1;
      rob_deq = true;
    } else if ((q.rob_state == kStateRollback) && (q.rob_tail == q.rob_head) && !q.maybe_full) {
      d.rob_tail_lsb = q.rob_head_lsb;
    } else if (in.io_brupdate_b2_mispredict) {
      d.rob_tail = wrap_inc<Q::kRows>(in.io_brupdate_b2_uop_rob_idx >> Q::kBankBits);
      d.rob_tail_lsb = 0;
    } else if ((enq_mask != 0) && !in.io_enq_partial_stall) {
      d.rob_tail = wrap_inc<Q::kRows>(q.rob_tail);
      d.rob_tail_lsb = 0;
      rob_enq = true;
    } else if ((enq_mask != 0) && in.io_enq_partial_stall) {
      uint64_t ml = mask_lower<Q::kWidth>(enq_mask);
      d.rob_tail_lsb = chisel::PriorityEncoder<Q::kWidth>((~ml) & chisel::low_mask(Q::kWidth));
    }

    // maybe_full
    d.maybe_full = ((!rob_deq && (rob_enq || q.maybe_full)) || (in.io_brupdate_b1_mispredict_mask != 0)) ? 1 : 0;

    // ROB FSM (rob.scala:670-698)
    if (q.rob_state == kStateReset) {
      d.rob_state = kStateNormal;
    } else if (q.rob_state == kStateNormal) {
      if (q.exc_thrown_d2) {
        d.rob_state = kStateRollback;
      } else if ((in.io_enq_valids_0 && in.io_enq_uops_0_is_unique) ||
                 (in.io_enq_valids_1 && in.io_enq_uops_1_is_unique)) {
        d.rob_state = kStateWaitTillEmpty;
      }
    } else if (q.rob_state == kStateRollback) {
      if (t.empty) d.rob_state = kStateNormal;
    } else {
      if (q.exc_thrown_d1) d.rob_state = kStateRollback;
      else if (t.empty) d.rob_state = kStateNormal;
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
