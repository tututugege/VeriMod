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
      static constexpr int kCoreInstBytes = boom_cfg::kInstBits / 8;
      static constexpr int kFetchBytes = kFetchWidth * kCoreInstBytes;
      static constexpr int kNBanks = (kFetchBytes <= 8) ? 1 : 2;
      static constexpr int kBankBytes = kFetchBytes / kNBanks;
      static constexpr int kBankWidth = kFetchWidth / kNBanks;
      static constexpr int kLog2BankBytes = chisel::log2ceil(kBankBytes);
      static constexpr int kBlockBytes = 64;
      static constexpr int kNumChunks = kBlockBytes / kBankBytes;
      static constexpr int kNumRasEntries = boom_cfg::kNumRasEntries;
      static constexpr int kGlobalHistoryLength = boom_cfg::kGlobalHistoryLength;
      static constexpr unsigned kFetchMask = unsigned(chisel::low_mask(kFetchWidth));
      static constexpr unsigned kCfiIdxMask = unsigned(chisel::low_mask(kCfiIdxBits));
      static constexpr uint64_t kGhistMask = chisel::low_mask(kGlobalHistoryLength);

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

      struct PrevEntry {
        uint8_t cfi_idx_valid{};
        uint8_t cfi_idx_bits{};
        uint8_t cfi_taken{};
        uint8_t br_mask{};
        uint8_t cfi_is_call{};
        uint8_t cfi_is_ret{};
      };

      struct GhistEntry {
        uint64_t old_history{};
        uint8_t current_saw_branch_not_taken{};
        uint8_t new_saw_branch_not_taken{};
        uint8_t new_saw_branch_taken{};
        uint8_t ras_idx{};
      };

      // Queue pointers (fetch-target-queue.scala:134-136)
      uint8_t bpd_ptr{};
      uint8_t deq_ptr{};
      uint8_t enq_ptr{};

      // FTQ storage arrays & SyncReadMem backing stores (fetch-target-queue.scala:142-145)
      llmcpp::DArr<uint64_t, kNumEntries> pcs{};
      llmcpp::DArr<llmcpp::u128, kNumEntries> meta_mem{};
      llmcpp::DArr<FTQEntry, kNumEntries> ram{};
      llmcpp::DArr<GhistEntry, kNumEntries> ghist_mem{};

      // Registered SyncReadMem read ports (ghist_32x72.sv, meta_32x120.sv)
      uint8_t bpd_sram_raddr{};
      uint8_t ghist1_sram_raddr{};
      uint8_t sram_ren{};

      // Previous fetch packet state for incremental global history (fetch-target-queue.scala:156-158)
      GhistEntry prev_ghist{};
      PrevEntry prev_entry{};
      uint64_t prev_pc{};

      // Suppress spurious BPD update on initial empty entry (fetch-target-queue.scala:214)
      uint8_t first_empty{};

      // Registered RAS update outputs (fetch-target-queue.scala:222-224)
      uint8_t ras_update_reg{};
      uint64_t ras_update_pc_reg{};
      uint8_t ras_update_idx_reg{};

      // BPD mispredict / repair FSM & pipeline registers (fetch-target-queue.scala:226-288)
      uint8_t bpd_update_mispredict{};
      uint8_t bpd_update_repair{};
      uint8_t bpd_repair_idx{};
      uint8_t bpd_end_idx{};
      uint64_t bpd_repair_pc{};
      FTQEntry bpd_entry{};
      uint64_t bpd_pc{};
      uint64_t bpd_target{};

      uint8_t brupdate_b2_mispredict_d1{};
      uint8_t brupdate_b2_ftq_idx_d1{};
      uint8_t enq_ptr_d1{};
      uint8_t bpd_update_mispredict_d1{};
      uint8_t redirect_valid_d1{};
      uint8_t redirect_bits_d1{};
      FTQEntry redirect_new_entry_d1{};
      uint8_t do_bpd_update_d1{};
      uint8_t do_mispredict_update_d1{};
      uint8_t do_repair_update_d1{};

      // Registered enqueue ready (fetch-target-queue.scala:295)
      uint8_t enq_ready_reg{};

      // Registered Core Read PC ports (fetch-target-queue.scala:328-341)
      uint8_t get_pc0_entry_cfi_idx_valid{};
      uint8_t get_pc0_entry_cfi_idx_bits{};
      uint8_t get_pc0_entry_ras_idx{};
      uint8_t get_pc0_entry_start_bank{};
      uint64_t get_pc0_pc{};
      uint64_t get_pc0_next_pc{};
      uint8_t get_pc0_next_val{};
      uint64_t get_pc0_com_pc{};

      uint8_t get_pc1_entry_cfi_idx_bits{};
      uint8_t get_pc1_entry_br_mask{};
      uint8_t get_pc1_entry_cfi_is_call{};
      uint8_t get_pc1_entry_cfi_is_ret{};
      uint8_t get_pc1_entry_start_bank{};
      uint64_t get_pc1_pc{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models FetchTargetQueue (generators/boom/src/main/scala/v3/ifu/fetch-target-queue.scala)
    // and GlobalHistory.update (generators/boom/src/main/scala/v3/ifu/frontend.scala).
    // All 38 outputs are state-only (ph_state); ph_next updates pointers, FTQ RAM/SRAMs, BPD FSM, and read pipelines.

    // util: WrapInc / WrapDec
    LLMCPP_HELPER uint8_t wrap_inc_ftq(uint8_t v) {
      return (v == Q::kNumEntries - 1) ? 0 : (v + 1);
    }
    LLMCPP_HELPER uint8_t wrap_inc_ras(uint8_t v) {
      return (v == Q::kNumRasEntries - 1) ? 0 : (v + 1);
    }
    LLMCPP_HELPER uint8_t wrap_dec_ras(uint8_t v) {
      return (v == 0) ? (Q::kNumRasEntries - 1) : (v - 1);
    }

    // frontend.scala:151 bank(addr)
    LLMCPP_HELPER uint8_t pc_bank(uint64_t addr) {
      if constexpr (Q::kNBanks == 2) {
        return chisel::bit(addr, Q::kLog2BankBytes) ? 1 : 0;
      } else {
        return 0;
      }
    }

    // frontend.scala:83 GlobalHistory.update
    LLMCPP_HELPER Q::GhistEntry update_ghist(const Q::GhistEntry& prev, const Q::PrevEntry& pe, uint64_t prev_pc) {
      const unsigned cfi_idx = pe.cfi_idx_bits & Q::kCfiIdxMask;
      const unsigned cfi_idx_oh = unsigned(chisel::UIntToOH<Q::kFetchWidth>(cfi_idx));
      const bool cfi_is_br = chisel::bit(pe.br_mask, cfi_idx);
      const unsigned lower_mask = unsigned(chisel::low_mask(cfi_idx + 1));
      const unsigned taken_br_oh = (cfi_is_br && pe.cfi_taken) ? cfi_idx_oh : 0u;
      const unsigned not_taken_branches =
          pe.br_mask & (pe.cfi_idx_valid ? (lower_mask & ~taken_br_oh) : Q::kFetchMask);

      Q::GhistEntry nh{};
      nh.current_saw_branch_not_taken = 0;
      if constexpr (Q::kNBanks == 1) {
        // frontend.scala:94 single-bank global history update (DontCare new_saw_* lowered to 0)
        const bool saw_not_taken = (not_taken_branches != 0u) || (prev.current_saw_branch_not_taken != 0);
        const uint64_t h0 = prev.old_history;
        if (cfi_is_br && pe.cfi_taken && pe.cfi_idx_valid) {
          nh.old_history = ((h0 << 1) | 1ull) & Q::kGhistMask;
        } else if (saw_not_taken) {
          nh.old_history = (h0 << 1) & Q::kGhistMask;
        } else {
          nh.old_history = h0;
        }
        nh.new_saw_branch_not_taken = 0;
        nh.new_saw_branch_taken = 0;
      } else {
        // frontend.scala:103 dual-bank global history update
        const uint64_t h1 = prev.new_saw_branch_taken
                                ? (((prev.old_history << 1) | 1ull) & Q::kGhistMask)
                                : (prev.new_saw_branch_not_taken ? ((prev.old_history << 1) & Q::kGhistMask)
                                                                 : prev.old_history);
        const bool cfi_in_bank0 = pe.cfi_idx_valid && pe.cfi_taken && (cfi_idx < Q::kBankWidth);
        const bool last_bank_in_block =
            (((prev_pc >> Q::kLog2BankBytes) & (Q::kNumChunks - 1)) == (Q::kNumChunks - 1));
        const bool ignore_second_bank = cfi_in_bank0 || last_bank_in_block;
        const unsigned bank0_mask = unsigned(chisel::low_mask(Q::kBankWidth));
        const bool first_bank_saw_nt =
            ((not_taken_branches & bank0_mask) != 0u) || (prev.current_saw_branch_not_taken != 0);
        if (ignore_second_bank) {
          nh.old_history = h1;
          nh.new_saw_branch_not_taken = first_bank_saw_nt ? 1 : 0;
          nh.new_saw_branch_taken = (cfi_is_br && cfi_in_bank0) ? 1 : 0;
        } else {
          if (cfi_is_br && cfi_in_bank0) {
            nh.old_history = ((h1 << 1) | 1ull) & Q::kGhistMask;
          } else if (first_bank_saw_nt) {
            nh.old_history = (h1 << 1) & Q::kGhistMask;
          } else {
            nh.old_history = h1;
          }
          nh.new_saw_branch_not_taken = ((not_taken_branches >> Q::kBankWidth) != 0u) ? 1 : 0;
          nh.new_saw_branch_taken = (pe.cfi_idx_valid && pe.cfi_taken && cfi_is_br && !cfi_in_bank0) ? 1 : 0;
        }
      }

      if (pe.cfi_idx_valid && pe.cfi_is_call) {
        nh.ras_idx = wrap_inc_ras(prev.ras_idx);
      } else if (pe.cfi_idx_valid && pe.cfi_is_ret) {
        nh.ras_idx = wrap_dec_ras(prev.ras_idx);
      } else {
        nh.ras_idx = prev.ras_idx;
      }
      return nh;
    }

    LLMCPP_HELPER Q::PrevEntry to_prev_entry(const Q::FTQEntry& e) {
      Q::PrevEntry pe{};
      pe.cfi_idx_valid = e.cfi_idx_valid;
      pe.cfi_idx_bits = e.cfi_idx_bits;
      pe.cfi_taken = e.cfi_taken;
      pe.br_mask = e.br_mask;
      pe.cfi_is_call = e.cfi_is_call;
      pe.cfi_is_ret = e.cfi_is_ret;
      return pe;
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
    (void)t;

    // fetch-target-queue.scala:198,295 enqueue port
    out.io_enq_idx = q.enq_ptr;
    out.io_enq_ready = q.enq_ready_reg;

    // fetch-target-queue.scala:222-224 RAS update port
    out.io_ras_update = q.ras_update_reg;
    out.io_ras_update_idx = q.ras_update_idx_reg;
    out.io_ras_update_pc = q.ras_update_pc_reg;

    // fetch-target-queue.scala:272-292 BPD update port
    const unsigned bpd_cfi_idx = q.bpd_entry.cfi_idx_bits & Q::kCfiIdxMask;
    const bool valid_repair = (q.bpd_pc != q.bpd_repair_pc);
    out.io_bpdupdate_valid =
        (q.do_bpd_update_d1 && !q.first_empty &&
         (q.bpd_entry.cfi_idx_valid || q.bpd_entry.br_mask != 0) &&
         !(q.do_repair_update_d1 && !valid_repair))
            ? 1 : 0;
    out.io_bpdupdate_bits_is_mispredict_update = q.do_mispredict_update_d1;
    out.io_bpdupdate_bits_is_repair_update = q.do_repair_update_d1;
    out.io_bpdupdate_bits_pc = q.bpd_pc;
    out.io_bpdupdate_bits_br_mask =
        q.bpd_entry.cfi_idx_valid
            ? uint8_t(chisel::low_mask(bpd_cfi_idx + 1) & q.bpd_entry.br_mask)
            : q.bpd_entry.br_mask;
    out.io_bpdupdate_bits_cfi_idx_valid = q.bpd_entry.cfi_idx_valid;
    out.io_bpdupdate_bits_cfi_idx_bits = q.bpd_entry.cfi_idx_bits;
    out.io_bpdupdate_bits_cfi_mispredicted = q.bpd_entry.cfi_mispredicted;
    out.io_bpdupdate_bits_cfi_taken = q.bpd_entry.cfi_taken;
    out.io_bpdupdate_bits_target = q.bpd_target;
    out.io_bpdupdate_bits_cfi_is_br = chisel::bit(q.bpd_entry.br_mask, bpd_cfi_idx) ? 1 : 0;
    out.io_bpdupdate_bits_cfi_is_jal =
        (q.bpd_entry.cfi_type == boom::CFI_JAL || q.bpd_entry.cfi_type == boom::CFI_JALR) ? 1 : 0;
    out.io_bpdupdate_bits_ghist_old_history =
        q.sram_ren ? q.ghist_mem[q.bpd_sram_raddr].old_history : 0ull;
    out.io_bpdupdate_bits_meta_0 =
        q.sram_ren ? q.meta_mem[q.bpd_sram_raddr] : llmcpp::u128{0};

    // fetch-target-queue.scala:328-341 Core Read PC port 0
    out.io_get_ftq_pc_0_entry_cfi_idx_valid = q.get_pc0_entry_cfi_idx_valid;
    out.io_get_ftq_pc_0_entry_cfi_idx_bits = q.get_pc0_entry_cfi_idx_bits;
    out.io_get_ftq_pc_0_entry_ras_idx = q.get_pc0_entry_ras_idx;
    out.io_get_ftq_pc_0_entry_start_bank = q.get_pc0_entry_start_bank;
    out.io_get_ftq_pc_0_pc = q.get_pc0_pc;
    out.io_get_ftq_pc_0_next_pc = q.get_pc0_next_pc;
    out.io_get_ftq_pc_0_next_val = q.get_pc0_next_val;
    out.io_get_ftq_pc_0_com_pc = q.get_pc0_com_pc;

    // fetch-target-queue.scala:328-341 Core Read PC port 1
    out.io_get_ftq_pc_1_entry_cfi_idx_bits = q.get_pc1_entry_cfi_idx_bits;
    out.io_get_ftq_pc_1_entry_br_mask = q.get_pc1_entry_br_mask;
    out.io_get_ftq_pc_1_entry_cfi_is_call = q.get_pc1_entry_cfi_is_call;
    out.io_get_ftq_pc_1_entry_cfi_is_ret = q.get_pc1_entry_cfi_is_ret;
    out.io_get_ftq_pc_1_entry_start_bank = q.get_pc1_entry_start_bank;
    out.io_get_ftq_pc_1_pc = q.get_pc1_pc;
    if (q.sram_ren) {
      const Q::GhistEntry& g1 = q.ghist_mem[q.ghist1_sram_raddr];
      out.io_get_ftq_pc_1_ghist_old_history = g1.old_history;
      out.io_get_ftq_pc_1_ghist_current_saw_branch_not_taken = g1.current_saw_branch_not_taken;
      out.io_get_ftq_pc_1_ghist_new_saw_branch_not_taken = g1.new_saw_branch_not_taken;
      out.io_get_ftq_pc_1_ghist_new_saw_branch_taken = g1.new_saw_branch_taken;
      out.io_get_ftq_pc_1_ghist_ras_idx = g1.ras_idx;
    } else {
      out.io_get_ftq_pc_1_ghist_old_history = 0ull;
      out.io_get_ftq_pc_1_ghist_current_saw_branch_not_taken = 0;
      out.io_get_ftq_pc_1_ghist_new_saw_branch_not_taken = 0;
      out.io_get_ftq_pc_1_ghist_new_saw_branch_taken = 0;
      out.io_get_ftq_pc_1_ghist_ras_idx = 0;
    }
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    (void)t;

    const bool do_enq = (q.enq_ready_reg != 0) && (in.io_enq_valid != 0);
    const uint8_t enq_ptr_p1 = wrap_inc_ftq(q.enq_ptr);
    const uint8_t enq_ptr_p2 = wrap_inc_ftq(enq_ptr_p1);
    const bool full = (enq_ptr_p2 == q.bpd_ptr) || (enq_ptr_p1 == q.bpd_ptr);
    const uint8_t bpd_ptr_p1 = wrap_inc_ftq(q.bpd_ptr);

    // fetch-target-queue.scala:264-271 BPD update triggers
    const bool do_commit_update =
        !q.bpd_update_mispredict && !q.bpd_update_repair &&
        (q.bpd_ptr != q.deq_ptr) && (q.enq_ptr != bpd_ptr_p1) &&
        !in.io_brupdate_b2_mispredict && !in.io_redirect_valid && !q.redirect_valid_d1;
    const bool do_mispredict_update = (q.bpd_update_mispredict != 0);
    const bool do_repair_update = (q.bpd_update_repair != 0);

    // fetch-target-queue.scala:232-243 BPD SRAM & RAM read address
    const uint8_t bpd_idx =
        in.io_redirect_valid
            ? in.io_redirect_bits
            : ((q.bpd_update_repair || q.bpd_update_mispredict) ? q.bpd_repair_idx : q.bpd_ptr);

    // fetch-target-queue.scala:159-196 Enqueue entry & ghist calculation
    Q::FTQEntry new_entry{};
    Q::GhistEntry new_ghist{};
    if (do_enq) {
      new_entry.cfi_idx_valid = in.io_enq_bits_cfi_idx_valid;
      new_entry.cfi_idx_bits = in.io_enq_bits_cfi_idx_bits;
      new_entry.cfi_taken = in.io_enq_bits_cfi_idx_valid;
      new_entry.cfi_mispredicted = 0;
      new_entry.cfi_type = in.io_enq_bits_cfi_type;
      new_entry.cfi_is_call = in.io_enq_bits_cfi_is_call;
      new_entry.cfi_is_ret = in.io_enq_bits_cfi_is_ret;
      new_entry.ras_top = in.io_enq_bits_ras_top;
      new_entry.ras_idx = in.io_enq_bits_ghist_ras_idx;
      new_entry.br_mask = in.io_enq_bits_br_mask & in.io_enq_bits_mask;
      new_entry.start_bank = pc_bank(in.io_enq_bits_pc);

      if (in.io_enq_bits_ghist_current_saw_branch_not_taken) {
        new_ghist.old_history = in.io_enq_bits_ghist_old_history;
        new_ghist.current_saw_branch_not_taken = in.io_enq_bits_ghist_current_saw_branch_not_taken;
        new_ghist.new_saw_branch_not_taken = in.io_enq_bits_ghist_new_saw_branch_not_taken;
        new_ghist.new_saw_branch_taken = in.io_enq_bits_ghist_new_saw_branch_taken;
        new_ghist.ras_idx = in.io_enq_bits_ghist_ras_idx;
      } else {
        new_ghist = update_ghist(q.prev_ghist, q.prev_entry, q.prev_pc);
      }

      // Unreset RAM/SRAM writes execute regardless of reset
      d.pcs.at(q.enq_ptr) = in.io_enq_bits_pc;
      d.meta_mem.at(q.enq_ptr) = in.io_enq_bits_bpd_meta_0;
      d.ghist_mem.at(q.enq_ptr) = new_ghist;
      d.ram.at(q.enq_ptr) = new_entry;
    }

    // fetch-target-queue.scala:297-322 Redirect entry preparation & delayed RAM writeback
    const Q::FTQEntry& redirect_entry = q.ram[in.io_redirect_bits];
    Q::FTQEntry redirect_new_entry = redirect_entry;
    if (in.io_redirect_valid && in.io_brupdate_b2_mispredict) {
      const unsigned xor_mask = redirect_entry.start_bank ? (1u << Q::kLog2BankBytes) : 0u;
      const uint8_t new_cfi_idx = ((in.io_brupdate_b2_uop_pc_lob ^ xor_mask) >> 1) & Q::kCfiIdxMask;
      redirect_new_entry.cfi_idx_valid = 1;
      redirect_new_entry.cfi_idx_bits = new_cfi_idx;
      redirect_new_entry.cfi_mispredicted = 1;
      redirect_new_entry.cfi_taken = in.io_brupdate_b2_taken;
      redirect_new_entry.cfi_is_call =
          (redirect_entry.cfi_is_call && redirect_entry.cfi_idx_bits == new_cfi_idx) ? 1 : 0;
      redirect_new_entry.cfi_is_ret =
          (redirect_entry.cfi_is_ret && redirect_entry.cfi_idx_bits == new_cfi_idx) ? 1 : 0;
    }
    if (!in.io_redirect_valid && q.redirect_valid_d1) {
      // Later Chisel when overrides do_enq write if indices collide
      d.ram.at(q.redirect_bits_d1) = q.redirect_new_entry_d1;
    }

    // Resettable registers (RegInit in Chisel)
    if (in.reset) {
      d.bpd_ptr = 0;
      d.deq_ptr = 0;
      d.enq_ptr = 1;
      d.prev_ghist = Q::GhistEntry{};
      d.prev_entry = Q::PrevEntry{};
      d.prev_pc = 0ull;
      d.first_empty = 1;
      d.bpd_update_mispredict = 0;
      d.bpd_update_repair = 0;
    } else {
      // Pointers
      if (do_commit_update) {
        d.bpd_ptr = bpd_ptr_p1;
      }
      if (in.io_deq_valid) {
        d.deq_ptr = in.io_deq_bits;
      }
      if (in.io_redirect_valid) {
        d.enq_ptr = wrap_inc_ftq(in.io_redirect_bits);
      } else if (do_enq) {
        d.enq_ptr = enq_ptr_p1;
      }

      // prev_ghist / prev_entry / prev_pc (redirect_valid_d1 overrides do_enq)
      if (!in.io_redirect_valid && q.redirect_valid_d1) {
        d.prev_entry = to_prev_entry(q.redirect_new_entry_d1);
        d.prev_ghist = q.sram_ren ? q.ghist_mem[q.bpd_sram_raddr] : Q::GhistEntry{};
        d.prev_pc = q.bpd_pc;
      } else if (do_enq) {
        d.prev_pc = in.io_enq_bits_pc;
        d.prev_entry = to_prev_entry(new_entry);
        d.prev_ghist = new_ghist;
      }

      // first_empty (fetch-target-queue.scala:291)
      if (q.do_bpd_update_d1) {
        d.first_empty = 0;
      }

      // BPD FSM resettable state bits (fetch-target-queue.scala:246-262)
      if (in.io_redirect_valid) {
        d.bpd_update_mispredict = 0;
        d.bpd_update_repair = 0;
      } else if (q.brupdate_b2_mispredict_d1) {
        d.bpd_update_mispredict = 1;
      } else if (q.bpd_update_mispredict) {
        d.bpd_update_mispredict = 0;
        d.bpd_update_repair = 1;
      } else if (q.bpd_update_repair && q.bpd_update_mispredict_d1) {
        // stay in repair while capturing bpd_repair_pc
      } else if (q.bpd_update_repair) {
        if (wrap_inc_ftq(q.bpd_repair_idx) == q.bpd_end_idx || q.bpd_pc == q.bpd_repair_pc) {
          d.bpd_update_repair = 0;
        }
      }
    }

    // Unreset BPD FSM registers (fetch-target-queue.scala:228-262)
    if (in.io_redirect_valid) {
      // no update to bpd_repair_idx / bpd_end_idx / bpd_repair_pc
    } else if (q.brupdate_b2_mispredict_d1) {
      d.bpd_repair_idx = q.brupdate_b2_ftq_idx_d1;
      d.bpd_end_idx = q.enq_ptr_d1;
    } else if (q.bpd_update_mispredict) {
      d.bpd_repair_idx = wrap_inc_ftq(q.bpd_repair_idx);
    } else if (q.bpd_update_repair && q.bpd_update_mispredict_d1) {
      d.bpd_repair_pc = q.bpd_pc;
      d.bpd_repair_idx = wrap_inc_ftq(q.bpd_repair_idx);
    } else if (q.bpd_update_repair) {
      d.bpd_repair_idx = wrap_inc_ftq(q.bpd_repair_idx);
    }

    // Unreset pipeline registers (RegNext)
    d.ras_update_reg = in.io_redirect_valid;
    d.ras_update_pc_reg = in.io_redirect_valid ? redirect_entry.ras_top : 0ull;
    d.ras_update_idx_reg = in.io_redirect_valid ? redirect_entry.ras_idx : 0;

    d.bpd_entry = q.ram[bpd_idx];
    d.bpd_pc = q.pcs[bpd_idx];
    d.bpd_target = q.pcs[wrap_inc_ftq(bpd_idx)];
    d.bpd_sram_raddr = bpd_idx;
    d.ghist1_sram_raddr = in.io_get_ftq_pc_1_ftq_idx;
    d.sram_ren = 1;

    d.brupdate_b2_mispredict_d1 = in.io_brupdate_b2_mispredict;
    d.brupdate_b2_ftq_idx_d1 = in.io_brupdate_b2_uop_ftq_idx;
    d.enq_ptr_d1 = q.enq_ptr;
    d.bpd_update_mispredict_d1 = q.bpd_update_mispredict;
    d.redirect_valid_d1 = in.io_redirect_valid;
    d.redirect_bits_d1 = in.io_redirect_bits;
    d.redirect_new_entry_d1 = redirect_new_entry;
    d.do_bpd_update_d1 = (do_commit_update || do_repair_update || do_mispredict_update) ? 1 : 0;
    d.do_mispredict_update_d1 = do_mispredict_update ? 1 : 0;
    d.do_repair_update_d1 = do_repair_update ? 1 : 0;
    d.enq_ready_reg = (!full || do_commit_update) ? 1 : 0;

    // fetch-target-queue.scala:328-341 Core Read PC pipeline registers
    const uint8_t idx0 = in.io_get_ftq_pc_0_ftq_idx;
    const uint8_t next_idx0 = wrap_inc_ftq(idx0);
    const bool next_is_enq0 = (next_idx0 == q.enq_ptr) && do_enq;
    const Q::FTQEntry& e0 = q.ram[idx0];
    d.get_pc0_entry_cfi_idx_valid = e0.cfi_idx_valid;
    d.get_pc0_entry_cfi_idx_bits = e0.cfi_idx_bits;
    d.get_pc0_entry_ras_idx = e0.ras_idx;
    d.get_pc0_entry_start_bank = e0.start_bank;
    d.get_pc0_pc = q.pcs[idx0];
    d.get_pc0_next_pc = next_is_enq0 ? in.io_enq_bits_pc : q.pcs[next_idx0];
    d.get_pc0_next_val = ((next_idx0 != q.enq_ptr) || next_is_enq0) ? 1 : 0;
    d.get_pc0_com_pc = q.pcs[in.io_deq_valid ? in.io_deq_bits : q.deq_ptr];

    const uint8_t idx1 = in.io_get_ftq_pc_1_ftq_idx;
    const Q::FTQEntry& e1 = q.ram[idx1];
    d.get_pc1_entry_cfi_idx_bits = e1.cfi_idx_bits;
    d.get_pc1_entry_br_mask = e1.br_mask;
    d.get_pc1_entry_cfi_is_call = e1.cfi_is_call;
    d.get_pc1_entry_cfi_is_ret = e1.cfi_is_ret;
    d.get_pc1_entry_start_bank = e1.start_bank;
    d.get_pc1_pc = q.pcs[idx1];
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
