// FetchTargetQueue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module FetchTargetQueue, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/FetchTargetQueue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "llmcpp_dual.h"
#include "gen/FetchTargetQueue_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/FetchTargetQueue_io.h"
struct FetchTargetQueue {
  using In = FetchTargetQueue_In; using Out = FetchTargetQueue_Out; using Care = FetchTargetQueue_Care; using Out_S = FetchTargetQueue_Out_S;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
    static constexpr int num_entries = boom_cfg::kNEntries;
    using Index = boom_cfg::uint_for_t<chisel::log2ceil(num_entries)>;
    using RasIndex = boom_cfg::uint_for_t<chisel::log2ceil(boom_cfg::kNumRasEntries)>;
    using HistoryBits = boom_cfg::uint_for_t<boom_cfg::kGlobalHistoryLength>;
    using Meta = std::decay_t<decltype(FetchTargetQueue_In::io_enq_bits_bpd_meta_0)>;

    struct FTQBundle {
      uint64_t ras_top{};
      RasIndex ras_idx{};
      boom_cfg::uint_for_t<boom_cfg::kFetchWidth> br_mask{};
      boom_cfg::uint_for_t<chisel::log2ceil(boom_cfg::kFetchWidth)> cfi_idx{};
      boom_cfg::uint_for_t<boom::CFI_SZ> cfi_type{};
      bool cfi_valid{}, cfi_taken{}, cfi_mispredicted{}, cfi_is_call{}, cfi_is_ret{};
    };
    struct GlobalHistory {
      HistoryBits old_history{};
      RasIndex ras_idx{};
      bool current_saw_branch_not_taken{}, new_saw_branch_not_taken{}, new_saw_branch_taken{};
    };

    Index bpd_ptr{}, deq_ptr{}, enq_ptr{};
    bool enq_ready{};
    struct PcsTag {}; struct RamTag {}; struct MetaTag {}; struct GhistTag {};
    llmcpp::Sram<uint64_t, num_entries, 1, PcsTag> pcs;
    llmcpp::Sram<FTQBundle, num_entries, 2, RamTag> ram;
    llmcpp::Sram<Meta, num_entries, 1, MetaTag> meta;
    // The two history SRAMs have identical writes and independent read addresses.
    llmcpp::Sram<GlobalHistory, num_entries, 1, GhistTag> ghist;
    FTQBundle prev_entry{};
    GlobalHistory prev_ghist{};

    bool first_empty{};
    bool bpd_update_mispredict{}, bpd_update_repair{};
    Index bpd_repair_idx{}, bpd_end_idx{};
    uint64_t bpd_repair_pc{};
    bool mispredict_d{}, repair_d{}, update_d{}, br_mispredict_d{};
    Index br_ftq_idx_d{}, enq_ptr_d{};
    FTQBundle bpd_entry{};
    Index bpd_idx_d{};
    uint64_t bpd_pc{}, bpd_target{};

    bool redirect_valid_d{};
    Index redirect_idx_d{};
    FTQBundle redirect_new_entry_d{};
    uint64_t ras_update_pc{};
    RasIndex ras_update_idx{};

    FTQBundle get_entry_0{}, get_entry_1{};
    uint64_t get_pc_0{}, get_pc_1{}, next_pc_0{}, com_pc{};
    bool next_val_0{};
    Index ghist_read_idx_1{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // FetchTargetQueue and its history/metadata SRAMs: ph_state exposes the
    // registered reads, and ph_next advances the queue and update pipelines.
    LLMCPP_HELPER Q::Index wrap_inc(Q::Index idx) {
      return idx + 1 == Q::num_entries ? 0 : idx + 1;
    }

    // fetch-target-queue.scala:151 Enqueue and chain single-bank history.
    // frontend.scala:83 GlobalHistory.update (single-bank path).
    LLMCPP_HELPER Q::GlobalHistory new_ghist(const In& in, const Q& q) {
      if (in.io_enq_bits_ghist_current_saw_branch_not_taken) {
        return {in.io_enq_bits_ghist_old_history, in.io_enq_bits_ghist_ras_idx,
                true, in.io_enq_bits_ghist_new_saw_branch_not_taken != 0,
                in.io_enq_bits_ghist_new_saw_branch_taken != 0};
      }
      const auto& prev = q.prev_entry;
      const bool taken_br = prev.cfi_valid && prev.cfi_taken && chisel::bit(prev.br_mask, prev.cfi_idx);
      const auto not_taken = prev.br_mask & (prev.cfi_valid
        ? chisel::low_mask(prev.cfi_idx + !taken_br) : chisel::low_mask(boom_cfg::kFetchWidth));
      Q::GlobalHistory history{};
      history.old_history = q.prev_ghist.old_history;
      if (taken_br || not_taken || q.prev_ghist.current_saw_branch_not_taken) {
        history.old_history = ((history.old_history << 1) | taken_br) &
                              chisel::low_mask(boom_cfg::kGlobalHistoryLength);
      }
      constexpr auto ras_entries = boom_cfg::kNumRasEntries;
      const auto ras_idx = q.prev_ghist.ras_idx;
      history.ras_idx = ras_idx;
      if (prev.cfi_valid && prev.cfi_is_call)
        history.ras_idx = (ras_idx + 1) % ras_entries;
      else if (prev.cfi_valid && prev.cfi_is_ret)
        history.ras_idx = ras_idx ? ras_idx - 1 : ras_entries - 1;
      return history;
    }

    LLMCPP_HELPER void enqueue(const In& in, const Q& q, D& d) {
      const auto history = new_ghist(in, q);
      Q::FTQBundle entry{};
      entry.ras_top = in.io_enq_bits_ras_top;
      entry.ras_idx = in.io_enq_bits_ghist_ras_idx;
      entry.br_mask = in.io_enq_bits_br_mask & in.io_enq_bits_mask;
      entry.cfi_idx = in.io_enq_bits_cfi_idx_bits;
      entry.cfi_type = in.io_enq_bits_cfi_type;
      entry.cfi_valid = entry.cfi_taken = in.io_enq_bits_cfi_idx_valid;
      entry.cfi_is_call = in.io_enq_bits_cfi_is_call;
      entry.cfi_is_ret = in.io_enq_bits_cfi_is_ret;
      d.pcs.write(q.enq_ptr, in.io_enq_bits_pc);
      d.ram.write(q.enq_ptr, entry);
      d.ghist.write(q.enq_ptr, history);
      d.meta.write(q.enq_ptr, in.io_enq_bits_bpd_meta_0);
      d.prev_entry = entry;
      d.prev_ghist = history;
      d.enq_ptr = wrap_inc(q.enq_ptr);
    }

    // fetch-target-queue.scala:226 Select the predictor read and advance repair.
    LLMCPP_HELPER void read_bpd(const In& in, const Q& q, D& d) {
      const auto idx = in.io_redirect_valid ? in.io_redirect_bits :
        (q.bpd_update_repair || q.bpd_update_mispredict ? q.bpd_repair_idx : q.bpd_ptr);
      d.bpd_entry = q.ram[idx];
      d.bpd_pc = q.pcs[idx];
      d.bpd_target = q.pcs[wrap_inc(idx)];
      d.bpd_idx_d = idx;

      if (in.io_redirect_valid) {
        d.bpd_update_mispredict = false;
        d.bpd_update_repair = false;
      } else if (q.br_mispredict_d) {
        d.bpd_update_mispredict = true;
        d.bpd_repair_idx = q.br_ftq_idx_d;
        d.bpd_end_idx = q.enq_ptr_d;
      } else if (q.bpd_update_mispredict) {
        d.bpd_update_mispredict = false;
        d.bpd_update_repair = true;
        d.bpd_repair_idx = wrap_inc(q.bpd_repair_idx);
      } else if (q.bpd_update_repair) {
        const auto next_idx = wrap_inc(q.bpd_repair_idx);
        d.bpd_repair_idx = next_idx;
        if (q.mispredict_d)
          d.bpd_repair_pc = q.bpd_pc;
        else if (next_idx == q.bpd_end_idx || q.bpd_pc == q.bpd_repair_pc)
          d.bpd_update_repair = false;
      }
      d.br_mispredict_d = in.io_brupdate_b2_mispredict;
      d.br_ftq_idx_d = in.io_brupdate_b2_uop_ftq_idx;
      d.enq_ptr_d = q.enq_ptr;
    }

    // fetch-target-queue.scala:269 Retire a predictor entry and register readiness.
    LLMCPP_HELPER void advance_updates(const In& in, const Q& q, D& d) {
      const auto next_bpd = wrap_inc(q.bpd_ptr);
      const bool do_commit_update = !q.bpd_update_mispredict && !q.bpd_update_repair &&
        q.bpd_ptr != q.deq_ptr && q.enq_ptr != next_bpd &&
        !in.io_brupdate_b2_mispredict && !in.io_redirect_valid && !q.redirect_valid_d;
      const auto next_enq = wrap_inc(q.enq_ptr);
      const bool full = next_enq == q.bpd_ptr || wrap_inc(next_enq) == q.bpd_ptr;
      d.enq_ready = !full || do_commit_update;
      d.update_d = do_commit_update || q.bpd_update_repair || q.bpd_update_mispredict;
      d.mispredict_d = q.bpd_update_mispredict;
      d.repair_d = q.bpd_update_repair;
      if (do_commit_update) d.bpd_ptr = next_bpd;
      if (q.update_d) d.first_empty = false;
    }

    // fetch-target-queue.scala:279 Publish the aligned predictor read. The SRAM
    // outputs use the registered address and can see writes from the same edge.
    LLMCPP_HELPER void bpd_update(const Q& q, Out_S& out) {
      const auto& entry = q.bpd_entry;
      out.io_bpdupdate_valid = q.update_d && !q.first_empty &&
        (entry.cfi_valid || entry.br_mask) && !(q.repair_d && q.bpd_pc == q.bpd_repair_pc);
      out.io_bpdupdate_bits_is_mispredict_update = q.mispredict_d;
      out.io_bpdupdate_bits_is_repair_update = q.repair_d;
      out.io_bpdupdate_bits_pc = q.bpd_pc;
      out.io_bpdupdate_bits_br_mask = entry.cfi_valid
        ? entry.br_mask & chisel::low_mask(entry.cfi_idx + 1) : entry.br_mask;
      out.io_bpdupdate_bits_cfi_idx_valid = entry.cfi_valid;
      out.io_bpdupdate_bits_cfi_idx_bits = entry.cfi_idx;
      out.io_bpdupdate_bits_cfi_mispredicted = entry.cfi_mispredicted;
      out.io_bpdupdate_bits_cfi_taken = entry.cfi_taken;
      out.io_bpdupdate_bits_cfi_is_br = chisel::bit(entry.br_mask, entry.cfi_idx);
      out.io_bpdupdate_bits_cfi_is_jal = entry.cfi_type == boom::CFI_JAL || entry.cfi_type == boom::CFI_JALR;
      out.io_bpdupdate_bits_target = q.bpd_target;
      out.io_bpdupdate_bits_ghist_old_history = q.ghist[q.bpd_idx_d].old_history;
      out.io_bpdupdate_bits_meta_0 = q.meta[q.bpd_idx_d];
    }

    // fetch-target-queue.scala:310 Redirect now, then repair the entry and
    // enqueue history on the next non-redirect cycle.
    LLMCPP_HELPER void redirect(const In& in, const Q& q, D& d) {
      d.redirect_valid_d = in.io_redirect_valid;
      if (in.io_redirect_valid) {
        const auto idx = in.io_redirect_bits;
        const auto entry = q.ram[idx];
        d.enq_ptr = wrap_inc(idx);
        d.redirect_idx_d = idx;
        d.redirect_new_entry_d = entry;
        if (in.io_brupdate_b2_mispredict) {
          // Single bank: no start-bank XOR. The low bit is the byte offset.
          const auto new_cfi_idx = (in.io_brupdate_b2_uop_pc_lob >> 1) &
            chisel::low_mask(chisel::log2ceil(boom_cfg::kFetchWidth));
          auto& corrected = d.redirect_new_entry_d;
          corrected.cfi_idx = new_cfi_idx;
          corrected.cfi_valid = corrected.cfi_mispredicted = true;
          corrected.cfi_taken = in.io_brupdate_b2_taken;
          corrected.cfi_is_call = entry.cfi_is_call && entry.cfi_idx == new_cfi_idx;
          corrected.cfi_is_ret = entry.cfi_is_ret && entry.cfi_idx == new_cfi_idx;
        }
        d.ras_update_pc = entry.ras_top;
        d.ras_update_idx = entry.ras_idx;
      } else {
        d.ras_update_pc = 0;
        d.ras_update_idx = 0;
        if (q.redirect_valid_d) {
          d.prev_entry = q.redirect_new_entry_d;
          d.prev_ghist = q.ghist[q.bpd_idx_d];
          d.ram.write(q.redirect_idx_d, q.redirect_new_entry_d);
        }
      }
    }

    // fetch-target-queue.scala:341 Core PC lookups and explicit enqueue bypass.
    LLMCPP_HELPER void read_core_pcs(const In& in, const Q& q, D& d, bool do_enq) {
      const auto idx0 = in.io_get_ftq_pc_0_ftq_idx;
      const auto idx1 = in.io_get_ftq_pc_1_ftq_idx;
      const auto next_idx = wrap_inc(idx0);
      const bool next_is_enq = next_idx == q.enq_ptr && do_enq;
      d.get_entry_0 = q.ram[idx0];
      d.get_entry_1 = q.ram[idx1];
      d.get_pc_0 = q.pcs[idx0];
      d.get_pc_1 = q.pcs[idx1];
      d.next_pc_0 = next_is_enq ? in.io_enq_bits_pc : q.pcs[next_idx];
      d.next_val_0 = next_idx != q.enq_ptr || next_is_enq;
      d.com_pc = q.pcs[in.io_deq_valid ? in.io_deq_bits : q.deq_ptr];
      d.ghist_read_idx_1 = idx1;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 38 outputs:
    //   io_bpdupdate_bits_br_mask io_bpdupdate_bits_cfi_idx_bits io_bpdupdate_bits_cfi_idx_valid
    //   io_bpdupdate_bits_cfi_is_br io_bpdupdate_bits_cfi_is_jal io_bpdupdate_bits_cfi_mispredicted
    //   io_bpdupdate_bits_cfi_taken io_bpdupdate_bits_ghist_old_history io_bpdupdate_bits_is_mispredict_update
    //   io_bpdupdate_bits_is_repair_update io_bpdupdate_bits_meta_0 io_bpdupdate_bits_pc io_bpdupdate_bits_target
    //   io_bpdupdate_valid io_enq_idx io_enq_ready io_get_ftq_pc_0_com_pc io_get_ftq_pc_0_entry_cfi_idx_bits
    //   io_get_ftq_pc_0_entry_cfi_idx_valid io_get_ftq_pc_0_entry_ras_idx io_get_ftq_pc_0_entry_start_bank
    //   io_get_ftq_pc_0_next_pc io_get_ftq_pc_0_next_val io_get_ftq_pc_0_pc io_get_ftq_pc_1_entry_br_mask
    //   io_get_ftq_pc_1_entry_cfi_idx_bits io_get_ftq_pc_1_entry_cfi_is_call io_get_ftq_pc_1_entry_cfi_is_ret
    //   io_get_ftq_pc_1_entry_start_bank io_get_ftq_pc_1_ghist_current_saw_branch_not_taken
    //   io_get_ftq_pc_1_ghist_new_saw_branch_not_taken io_get_ftq_pc_1_ghist_new_saw_branch_taken
    //   io_get_ftq_pc_1_ghist_old_history io_get_ftq_pc_1_ghist_ras_idx io_get_ftq_pc_1_pc io_ras_update
    //   io_ras_update_idx io_ras_update_pc
    out.io_enq_idx = q.enq_ptr;
    out.io_enq_ready = q.enq_ready;
    bpd_update(q, out);
    out.io_ras_update = q.redirect_valid_d;
    out.io_ras_update_pc = q.ras_update_pc;
    out.io_ras_update_idx = q.ras_update_idx;

    out.io_get_ftq_pc_0_entry_cfi_idx_valid = q.get_entry_0.cfi_valid;
    out.io_get_ftq_pc_0_entry_cfi_idx_bits = q.get_entry_0.cfi_idx;
    out.io_get_ftq_pc_0_entry_ras_idx = q.get_entry_0.ras_idx;
    out.io_get_ftq_pc_0_entry_start_bank = 0;  // Single fetch bank.
    out.io_get_ftq_pc_0_pc = q.get_pc_0;
    out.io_get_ftq_pc_0_com_pc = q.com_pc;
    out.io_get_ftq_pc_0_next_pc = q.next_pc_0;
    out.io_get_ftq_pc_0_next_val = q.next_val_0;

    out.io_get_ftq_pc_1_entry_br_mask = q.get_entry_1.br_mask;
    out.io_get_ftq_pc_1_entry_cfi_idx_bits = q.get_entry_1.cfi_idx;
    out.io_get_ftq_pc_1_entry_cfi_is_call = q.get_entry_1.cfi_is_call;
    out.io_get_ftq_pc_1_entry_cfi_is_ret = q.get_entry_1.cfi_is_ret;
    out.io_get_ftq_pc_1_entry_start_bank = 0;
    out.io_get_ftq_pc_1_pc = q.get_pc_1;
    const auto history = q.ghist[q.ghist_read_idx_1];
    out.io_get_ftq_pc_1_ghist_old_history = history.old_history;
    out.io_get_ftq_pc_1_ghist_ras_idx = history.ras_idx;
    out.io_get_ftq_pc_1_ghist_current_saw_branch_not_taken = history.current_saw_branch_not_taken;
    out.io_get_ftq_pc_1_ghist_new_saw_branch_not_taken = history.new_saw_branch_not_taken;
    out.io_get_ftq_pc_1_ghist_new_saw_branch_taken = history.new_saw_branch_taken;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool do_enq = in.io_enq_valid && q.enq_ready;
    if (do_enq) enqueue(in, q, d);
    if (in.io_deq_valid) d.deq_ptr = in.io_deq_bits;
    read_bpd(in, q, d);
    advance_updates(in, q, d);
    redirect(in, q, d);
    read_core_pcs(in, q, d, do_enq);

    // Synchronous reset applies only to the source's RegInit state.
    if (in.reset) {
      d.bpd_ptr = d.deq_ptr = 0;
      d.enq_ptr = 1;
      d.prev_ghist = {};
      d.prev_entry = {};
      d.first_empty = true;
      d.bpd_update_mispredict = d.bpd_update_repair = false;
    }
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<FetchTargetQueue::In, FetchTargetQueue_In> && std::is_same_v<FetchTargetQueue::Out, FetchTargetQueue_Out> && FetchTargetQueue::kFrameV3, "FetchTargetQueue: the generated frame was changed");
