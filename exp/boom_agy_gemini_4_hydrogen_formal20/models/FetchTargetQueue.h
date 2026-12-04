// FetchTargetQueue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module FetchTargetQueue, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/FetchTargetQueue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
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
    static constexpr int kNumEntries = boom_cfg::kNEntries;
    static constexpr int kIdxBits = chisel::log2ceil(kNumEntries);
    static constexpr int kFetchWidth = boom_cfg::kFetchWidth;
    static constexpr int kCfiIdxBits = chisel::log2ceil(kFetchWidth);
    static constexpr int kRasEntries = boom_cfg::kNumRasEntries;
    static constexpr int kRasIdxBits = chisel::log2ceil(kRasEntries);
    static constexpr int kCoreInstBytes = boom_cfg::kUseCompressed ? 2 : 4;
    static constexpr int kFetchBytes = kFetchWidth * kCoreInstBytes;
    static constexpr int kNBanks = (kFetchBytes <= 8) ? 1 : 2;
    static constexpr int kBankBytes = kFetchBytes / kNBanks;

    struct FTQEntry {
      uint64_t ras_top{};
      uint8_t cfi_idx_valid{};
      uint8_t cfi_idx_bits{};
      uint8_t cfi_taken{};
      uint8_t cfi_mispredicted{};
      uint8_t cfi_type{};
      uint8_t br_mask{};
      uint8_t cfi_is_call{};
      uint8_t cfi_is_ret{};
      uint8_t ras_idx{};
      uint8_t start_bank{};
    };

    struct GhistEntry {
      uint64_t old_history{};
      uint8_t current_saw_branch_not_taken{};
      uint8_t new_saw_branch_not_taken{};
      uint8_t new_saw_branch_taken{};
      uint8_t ras_idx{};
    };

    // Pointers & reset-initialized state
    uint8_t bpd_ptr{};
    uint8_t deq_ptr{};
    uint8_t enq_ptr{};
    GhistEntry prev_ghist{};
    FTQEntry prev_entry{};
    uint8_t first_empty{};
    uint8_t bpd_update_mispredict{};
    uint8_t bpd_update_repair{};

    // Storage arrays (pcs, ram, ghist SyncReadMem x2 ports, meta SyncReadMem)
    llmcpp::DArr<uint64_t, kNumEntries> pcs{};
    llmcpp::DArr<FTQEntry, kNumEntries> ram{};
    llmcpp::DArr<GhistEntry, kNumEntries> ghist_mem{};
    llmcpp::DArr<llmcpp::u128, kNumEntries> meta_mem{};

    // SyncReadMem registered read addresses
    uint8_t ghist0_raddr{};
    uint8_t ghist1_raddr{};
    uint8_t meta_raddr{};

    // Unreset control & pipeline registers
    uint8_t enq_ready_reg{};
    uint8_t ras_update_reg{};
    uint64_t ras_update_pc_reg{};
    uint8_t ras_update_idx_reg{};

    uint8_t bpd_repair_idx{};
    uint8_t bpd_end_idx{};
    uint64_t bpd_repair_pc{};
    uint8_t b2_mispredict_d1{};
    uint8_t b2_ftq_idx_d1{};
    uint8_t b2_enq_ptr_d1{};
    uint8_t bpd_update_mispredict_d1{};
    uint8_t redirect_valid_d1{};

    FTQEntry bpd_entry{};
    uint64_t bpd_pc{};
    uint64_t bpd_target{};
    uint8_t bpd_valid_d1{};
    uint8_t is_mispredict_update_d1{};
    uint8_t is_repair_update_d1{};

    uint8_t redirect_idx_d1{};
    FTQEntry redirect_new_entry_d1{};

    FTQEntry get_ftq_pc_0_entry_reg{};
    uint64_t get_ftq_pc_0_pc_reg{};
    uint64_t get_ftq_pc_0_next_pc_reg{};
    uint8_t get_ftq_pc_0_next_val_reg{};
    uint64_t get_ftq_pc_0_com_pc_reg{};

    FTQEntry get_ftq_pc_1_entry_reg{};
    uint64_t get_ftq_pc_1_pc_reg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
  // Models boom.v3.ifu.FetchTargetQueue (fetch-target-queue.scala) and boom.v3.ifu.GlobalHistory (frontend.scala).
  // ph_state: drives all 38 registered/SyncReadMem-read outputs from q (zero same-cycle input dependencies).
  // ph_next: computes enqueue ghist/entry updates, bpd update/repair FSM, redirect/mispredict repair, and Core Read PC regs.

  // util.scala:198 WrapInc
  template <int N>
  LLMCPP_HELPER uint8_t wrap_inc(uint8_t v) {
    if constexpr ((N & (N - 1)) == 0) {
      return (v + 1u) & chisel::low_mask(chisel::log2ceil(N));
    } else {
      return (v == N - 1) ? 0u : (v + 1u);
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
  template <int W>
  LLMCPP_HELPER uint64_t mask_lower(uint64_t in) {
    uint64_t r = 0;
    for (int i = 0; i < W; ++i) {
      r |= (in >> i);
    }
    return r & chisel::low_mask(W);
  }

  // frontend.scala:83 GlobalHistory.update (nBanks == 1 path used when fetchBytes <= 8)
  LLMCPP_HELPER Q::GhistEntry ghist_update(const Q::GhistEntry& prev_ghist, const Q::FTQEntry& prev_entry) {
    const uint8_t cfi_idx_fixed = prev_entry.cfi_idx_bits & chisel::low_mask(Q::kCfiIdxBits);
    const uint64_t cfi_idx_oh = chisel::UIntToOH<Q::kFetchWidth>(cfi_idx_fixed);
    const bool cfi_is_br = chisel::bit(prev_entry.br_mask, cfi_idx_fixed);
    const bool cfi_taken = (prev_entry.cfi_taken != 0);
    const bool cfi_valid = (prev_entry.cfi_idx_valid != 0);
    const uint64_t branches = prev_entry.br_mask;
    const uint64_t not_taken_mask = cfi_valid
      ? (mask_lower<Q::kFetchWidth>(cfi_idx_oh) & ~((cfi_is_br && cfi_taken) ? cfi_idx_oh : 0ull))
      : chisel::low_mask(Q::kFetchWidth);
    const uint64_t not_taken_branches = branches & not_taken_mask;

    Q::GhistEntry nh{};
    nh.current_saw_branch_not_taken = 0;
    nh.new_saw_branch_not_taken = 0;
    nh.new_saw_branch_taken = 0;
    const bool saw_not_taken = (not_taken_branches != 0) || (prev_ghist.current_saw_branch_not_taken != 0);
    const uint64_t hist_mask = chisel::low_mask(boom_cfg::kGlobalHistoryLength);
    if (cfi_is_br && cfi_taken && cfi_valid) {
      nh.old_history = ((prev_ghist.old_history << 1) | 1ull) & hist_mask;
    } else if (saw_not_taken) {
      nh.old_history = (prev_ghist.old_history << 1) & hist_mask;
    } else {
      nh.old_history = prev_ghist.old_history & hist_mask;
    }

    if (cfi_valid && prev_entry.cfi_is_call) {
      nh.ras_idx = wrap_inc<Q::kRasEntries>(prev_ghist.ras_idx);
    } else if (cfi_valid && prev_entry.cfi_is_ret) {
      nh.ras_idx = wrap_dec<Q::kRasEntries>(prev_ghist.ras_idx);
    } else {
      nh.ras_idx = prev_ghist.ras_idx;
    }
    return nh;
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
    // fetch-target-queue.scala:196 io.enq_idx, io.enq.ready
    out.io_enq_idx = q.enq_ptr;
    out.io_enq_ready = q.enq_ready_reg;

    // fetch-target-queue.scala:211 io.ras_update*
    out.io_ras_update = q.ras_update_reg;
    out.io_ras_update_idx = q.ras_update_idx_reg;
    out.io_ras_update_pc = q.ras_update_pc_reg;

    // fetch-target-queue.scala:279 io.bpdupdate
    const bool valid_repair = (q.bpd_pc != q.bpd_repair_pc);
    const uint8_t cfi_idx = q.bpd_entry.cfi_idx_bits;
    out.io_bpdupdate_valid = (q.bpd_valid_d1 && !q.first_empty &&
      (q.bpd_entry.cfi_idx_valid || q.bpd_entry.br_mask != 0) &&
      !(q.is_repair_update_d1 && !valid_repair)) ? 1 : 0;
    out.io_bpdupdate_bits_is_mispredict_update = q.is_mispredict_update_d1;
    out.io_bpdupdate_bits_is_repair_update = q.is_repair_update_d1;
    out.io_bpdupdate_bits_pc = q.bpd_pc;
    out.io_bpdupdate_bits_br_mask = q.bpd_entry.cfi_idx_valid
      ? (mask_lower<Q::kFetchWidth>(chisel::UIntToOH<Q::kFetchWidth>(cfi_idx)) & q.bpd_entry.br_mask)
      : q.bpd_entry.br_mask;
    out.io_bpdupdate_bits_cfi_idx_valid = q.bpd_entry.cfi_idx_valid;
    out.io_bpdupdate_bits_cfi_idx_bits = cfi_idx;
    out.io_bpdupdate_bits_cfi_mispredicted = q.bpd_entry.cfi_mispredicted;
    boom::MicroOp cfi_uop{};
    cfi_uop.taken = q.bpd_entry.cfi_taken;
    cfi_uop.is_br = chisel::bit(q.bpd_entry.br_mask, cfi_idx) ? 1 : 0;
    cfi_uop.is_jal = (q.bpd_entry.cfi_type == boom::CFI_JAL || q.bpd_entry.cfi_type == boom::CFI_JALR) ? 1 : 0;
    FetchTargetQueue_io::store_io_bpdupdate_bits_cfi(out, cfi_uop);
    out.io_bpdupdate_bits_target = q.bpd_target;
    out.io_bpdupdate_bits_ghist_old_history = q.ghist_mem[q.ghist0_raddr].old_history;
    out.io_bpdupdate_bits_meta_0 = q.meta_mem[q.meta_raddr];

    // fetch-target-queue.scala:344 Core Read PCs (port 0)
    out.io_get_ftq_pc_0_entry_cfi_idx_valid = q.get_ftq_pc_0_entry_reg.cfi_idx_valid;
    out.io_get_ftq_pc_0_entry_cfi_idx_bits = q.get_ftq_pc_0_entry_reg.cfi_idx_bits;
    out.io_get_ftq_pc_0_entry_ras_idx = q.get_ftq_pc_0_entry_reg.ras_idx;
    out.io_get_ftq_pc_0_entry_start_bank = q.get_ftq_pc_0_entry_reg.start_bank;
    out.io_get_ftq_pc_0_pc = q.get_ftq_pc_0_pc_reg;
    out.io_get_ftq_pc_0_next_pc = q.get_ftq_pc_0_next_pc_reg;
    out.io_get_ftq_pc_0_next_val = q.get_ftq_pc_0_next_val_reg;
    out.io_get_ftq_pc_0_com_pc = q.get_ftq_pc_0_com_pc_reg;

    // fetch-target-queue.scala:344 Core Read PCs (port 1)
    out.io_get_ftq_pc_1_entry_cfi_idx_bits = q.get_ftq_pc_1_entry_reg.cfi_idx_bits;
    out.io_get_ftq_pc_1_entry_br_mask = q.get_ftq_pc_1_entry_reg.br_mask;
    out.io_get_ftq_pc_1_entry_cfi_is_call = q.get_ftq_pc_1_entry_reg.cfi_is_call;
    out.io_get_ftq_pc_1_entry_cfi_is_ret = q.get_ftq_pc_1_entry_reg.cfi_is_ret;
    out.io_get_ftq_pc_1_entry_start_bank = q.get_ftq_pc_1_entry_reg.start_bank;
    const auto& g1 = q.ghist_mem[q.ghist1_raddr];
    out.io_get_ftq_pc_1_ghist_old_history = g1.old_history;
    out.io_get_ftq_pc_1_ghist_current_saw_branch_not_taken = g1.current_saw_branch_not_taken;
    out.io_get_ftq_pc_1_ghist_new_saw_branch_not_taken = g1.new_saw_branch_not_taken;
    out.io_get_ftq_pc_1_ghist_new_saw_branch_taken = g1.new_saw_branch_taken;
    out.io_get_ftq_pc_1_ghist_ras_idx = g1.ras_idx;
    out.io_get_ftq_pc_1_pc = q.get_ftq_pc_1_pc_reg;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool do_enq = (q.enq_ready_reg != 0) && (in.io_enq_valid != 0);
    const bool full = (wrap_inc<Q::kNumEntries>(wrap_inc<Q::kNumEntries>(q.enq_ptr)) == q.bpd_ptr) ||
                      (wrap_inc<Q::kNumEntries>(q.enq_ptr) == q.bpd_ptr);
    const bool do_commit_update = (!q.bpd_update_mispredict && !q.bpd_update_repair &&
                                   q.bpd_ptr != q.deq_ptr &&
                                   q.enq_ptr != wrap_inc<Q::kNumEntries>(q.bpd_ptr) &&
                                   !in.io_brupdate_b2_mispredict &&
                                   !in.io_redirect_valid && !q.redirect_valid_d1);
    const bool do_mispredict_update = (q.bpd_update_mispredict != 0);
    const bool do_repair_update = (q.bpd_update_repair != 0);
    const uint8_t bpd_idx = in.io_redirect_valid
      ? in.io_redirect_bits
      : ((q.bpd_update_repair || q.bpd_update_mispredict) ? q.bpd_repair_idx : q.bpd_ptr);

    // fetch-target-queue.scala:151 Enqueue bundle, ghist, and RAM/SRAM writes (unreset)
    Q::FTQEntry new_entry{};
    Q::GhistEntry new_ghist{};
    if (do_enq) {
      new_entry.cfi_idx_valid = in.io_enq_bits_cfi_idx_valid;
      new_entry.cfi_idx_bits = in.io_enq_bits_cfi_idx_bits;
      new_entry.cfi_taken = in.io_enq_bits_cfi_idx_valid;
      new_entry.cfi_mispredicted = 0;
      new_entry.cfi_type = in.io_enq_bits_cfi_type;
      new_entry.br_mask = in.io_enq_bits_br_mask & in.io_enq_bits_mask;
      new_entry.cfi_is_call = in.io_enq_bits_cfi_is_call;
      new_entry.cfi_is_ret = in.io_enq_bits_cfi_is_ret;
      new_entry.ras_top = in.io_enq_bits_ras_top;
      new_entry.ras_idx = in.io_enq_bits_ghist_ras_idx;
      new_entry.start_bank = (Q::kNBanks == 2)
        ? (chisel::bit(in.io_enq_bits_pc, chisel::log2ceil(Q::kBankBytes)) ? 1 : 0)
        : 0;

      if (in.io_enq_bits_ghist_current_saw_branch_not_taken) {
        new_ghist.old_history = in.io_enq_bits_ghist_old_history;
        new_ghist.current_saw_branch_not_taken = in.io_enq_bits_ghist_current_saw_branch_not_taken;
        new_ghist.new_saw_branch_not_taken = in.io_enq_bits_ghist_new_saw_branch_not_taken;
        new_ghist.new_saw_branch_taken = in.io_enq_bits_ghist_new_saw_branch_taken;
        new_ghist.ras_idx = in.io_enq_bits_ghist_ras_idx;
      } else {
        new_ghist = ghist_update(q.prev_ghist, q.prev_entry);
      }

      d.pcs.set(q.enq_ptr, in.io_enq_bits_pc);
      d.ram.set(q.enq_ptr, new_entry);
      d.ghist_mem.set(q.enq_ptr, new_ghist);
      d.meta_mem.set(q.enq_ptr, in.io_enq_bits_bpd_meta_0);
    }

    // fetch-target-queue.scala:310 Redirect entry preparation & delayed RAM repair
    const auto& redirect_entry = q.ram[in.io_redirect_bits];
    Q::FTQEntry redirect_new_entry = redirect_entry;
    if (in.io_redirect_valid && in.io_brupdate_b2_mispredict) {
      const uint8_t bank_xor = (Q::kNBanks == 2 && redirect_entry.start_bank == 1)
        ? (1u << chisel::log2ceil(Q::kBankBytes))
        : 0u;
      const uint8_t new_cfi_idx = ((in.io_brupdate_b2_uop_pc_lob ^ bank_xor) >> 1) & chisel::low_mask(Q::kCfiIdxBits);
      redirect_new_entry.cfi_idx_valid = 1;
      redirect_new_entry.cfi_idx_bits = new_cfi_idx;
      redirect_new_entry.cfi_mispredicted = 1;
      redirect_new_entry.cfi_taken = in.io_brupdate_b2_taken;
      redirect_new_entry.cfi_is_call = (redirect_entry.cfi_is_call && redirect_entry.cfi_idx_bits == new_cfi_idx) ? 1 : 0;
      redirect_new_entry.cfi_is_ret = (redirect_entry.cfi_is_ret && redirect_entry.cfi_idx_bits == new_cfi_idx) ? 1 : 0;
    }
    if (!in.io_redirect_valid && q.redirect_valid_d1) {
      d.ram.set(q.redirect_idx_d1, q.redirect_new_entry_d1);
    }

    // Reset-initialized registers
    if (in.reset) {
      d.bpd_ptr = 0;
      d.deq_ptr = 0;
      d.enq_ptr = 1;
      d.prev_ghist = {};
      d.prev_entry = {};
      d.first_empty = 1;
      d.bpd_update_mispredict = 0;
      d.bpd_update_repair = 0;
    } else {
      if (do_commit_update) {
        d.bpd_ptr = wrap_inc<Q::kNumEntries>(q.bpd_ptr);
      }
      if (in.io_deq_valid) {
        d.deq_ptr = in.io_deq_bits;
      }
      if (in.io_redirect_valid) {
        d.enq_ptr = wrap_inc<Q::kNumEntries>(in.io_redirect_bits);
      } else if (do_enq) {
        d.enq_ptr = wrap_inc<Q::kNumEntries>(q.enq_ptr);
      }

      if (!in.io_redirect_valid && q.redirect_valid_d1) {
        d.prev_entry = q.redirect_new_entry_d1;
        d.prev_ghist = q.ghist_mem[q.ghist0_raddr];
      } else if (do_enq) {
        d.prev_entry = new_entry;
        d.prev_ghist = new_ghist;
      }

      if (q.bpd_valid_d1) {
        d.first_empty = 0;
      }

      if (in.io_redirect_valid) {
        d.bpd_update_mispredict = 0;
        d.bpd_update_repair = 0;
      } else if (q.b2_mispredict_d1) {
        d.bpd_update_mispredict = 1;
      } else if (q.bpd_update_mispredict) {
        d.bpd_update_mispredict = 0;
        d.bpd_update_repair = 1;
      } else if (q.bpd_update_repair && q.bpd_update_mispredict_d1) {
        // bpd_update_repair stays 1
      } else if (q.bpd_update_repair) {
        if (wrap_inc<Q::kNumEntries>(q.bpd_repair_idx) == q.bpd_end_idx || q.bpd_pc == q.bpd_repair_pc) {
          d.bpd_update_repair = 0;
        }
      }
    }

    // Unreset bpd repair tracking & pipeline/SyncReadMem registers
    if (!in.io_redirect_valid) {
      if (q.b2_mispredict_d1) {
        d.bpd_repair_idx = q.b2_ftq_idx_d1;
        d.bpd_end_idx = q.b2_enq_ptr_d1;
      } else if (q.bpd_update_mispredict) {
        d.bpd_repair_idx = wrap_inc<Q::kNumEntries>(q.bpd_repair_idx);
      } else if (q.bpd_update_repair && q.bpd_update_mispredict_d1) {
        d.bpd_repair_pc = q.bpd_pc;
        d.bpd_repair_idx = wrap_inc<Q::kNumEntries>(q.bpd_repair_idx);
      } else if (q.bpd_update_repair) {
        d.bpd_repair_idx = wrap_inc<Q::kNumEntries>(q.bpd_repair_idx);
      }
    }

    d.ghist0_raddr = bpd_idx;
    d.meta_raddr = bpd_idx;
    d.ghist1_raddr = in.io_get_ftq_pc_1_ftq_idx;

    d.bpd_entry = q.ram[bpd_idx];
    d.bpd_pc = q.pcs[bpd_idx];
    d.bpd_target = q.pcs[wrap_inc<Q::kNumEntries>(bpd_idx)];

    d.b2_mispredict_d1 = in.io_brupdate_b2_mispredict;
    d.b2_ftq_idx_d1 = in.io_brupdate_b2_uop_ftq_idx;
    d.b2_enq_ptr_d1 = q.enq_ptr;
    d.bpd_update_mispredict_d1 = q.bpd_update_mispredict;
    d.redirect_valid_d1 = in.io_redirect_valid;

    d.bpd_valid_d1 = (do_commit_update || do_repair_update || do_mispredict_update) ? 1 : 0;
    d.is_mispredict_update_d1 = do_mispredict_update ? 1 : 0;
    d.is_repair_update_d1 = do_repair_update ? 1 : 0;
    d.enq_ready_reg = (!full || do_commit_update) ? 1 : 0;

    d.ras_update_reg = in.io_redirect_valid;
    d.ras_update_pc_reg = in.io_redirect_valid ? redirect_entry.ras_top : 0;
    d.ras_update_idx_reg = in.io_redirect_valid ? redirect_entry.ras_idx : 0;

    d.redirect_idx_d1 = in.io_redirect_bits;
    d.redirect_new_entry_d1 = redirect_new_entry;

    // fetch-target-queue.scala:344 Core Read PCs
    const uint8_t idx0 = in.io_get_ftq_pc_0_ftq_idx;
    const uint8_t next_idx0 = wrap_inc<Q::kNumEntries>(idx0);
    const bool next_is_enq0 = (next_idx0 == q.enq_ptr) && do_enq;
    d.get_ftq_pc_0_entry_reg = q.ram[idx0];
    d.get_ftq_pc_0_pc_reg = q.pcs[idx0];
    d.get_ftq_pc_0_next_pc_reg = next_is_enq0 ? in.io_enq_bits_pc : q.pcs[next_idx0];
    d.get_ftq_pc_0_next_val_reg = (next_idx0 != q.enq_ptr || next_is_enq0) ? 1 : 0;
    d.get_ftq_pc_0_com_pc_reg = q.pcs[in.io_deq_valid ? in.io_deq_bits : q.deq_ptr];

    const uint8_t idx1 = in.io_get_ftq_pc_1_ftq_idx;
    d.get_ftq_pc_1_entry_reg = q.ram[idx1];
    d.get_ftq_pc_1_pc_reg = q.pcs[idx1];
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
