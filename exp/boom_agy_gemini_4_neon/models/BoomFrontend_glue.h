// BoomFrontend_glue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module BoomFrontend__glue (the module BoomFrontend with its child units cut out; their ports are the child__port fields), cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/BoomFrontend_glue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/BoomFrontend_glue_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/BoomFrontend_glue_io.h"
struct BoomFrontend_glue {
  using In = BoomFrontend_glue_In; using Out = BoomFrontend_glue_Out; using Care = BoomFrontend_glue_Care; using Out_S = BoomFrontend_glue_Out_S;
  using In_0 = BoomFrontend_glue_In_0; using Out_0 = BoomFrontend_glue_Out_0;
  using In_1 = BoomFrontend_glue_In_1; using Out_1 = BoomFrontend_glue_Out_1;
  using In_2 = BoomFrontend_glue_In_2; using Out_2 = BoomFrontend_glue_Out_2;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      struct GlobalHistory {
        uint64_t old_history{};
        uint8_t current_saw_branch_not_taken{};
        uint8_t new_saw_branch_not_taken{};
        uint8_t new_saw_branch_taken{};
        uint8_t ras_idx{};
      };
      struct FrontendResp {
        uint64_t pc{};
        uint64_t data{};
        uint8_t mask{};
        uint8_t xcpt_pf_if{};
        uint8_t xcpt_ae_if{};
        GlobalHistory ghist{};
        uint8_t fsrc{};
        uint8_t tsrc{};
      };
      struct BpdPred {
        uint8_t taken{};
        uint8_t is_br{};
        uint8_t is_jal{};
        uint8_t pred_valid{};
        uint64_t pred_pc{};
      };
      struct BpdResp {
        BpdPred preds[boom_cfg::kFetchWidth]{};
        llmcpp::u128 meta_0{};
      };
      struct FetchBundle {
        uint64_t pc{};
        uint8_t edge_inst{};
        uint32_t insts[boom_cfg::kFetchWidth]{};
        uint32_t exp_insts[boom_cfg::kFetchWidth]{};
        uint8_t sfbs{};
        uint8_t cfi_idx_valid{};
        uint8_t cfi_idx_bits{};
        uint8_t cfi_type{};
        uint8_t cfi_is_call{};
        uint8_t cfi_is_ret{};
        uint64_t ras_top{};
        uint8_t mask{};
        uint8_t br_mask{};
        GlobalHistory ghist{};
        uint8_t xcpt_pf_if{};
        uint8_t xcpt_ae_if{};
        llmcpp::u128 bpd_meta_0{};
        uint8_t fsrc{};
      };
      struct BtbUpdate {
        uint8_t btb_mispredicts{};
        uint64_t pc{};
        uint64_t ghist_old_history{};
        llmcpp::u128 meta_0{};
      };

      // Frontend reset delay (frontend.scala:291 RegNext(reset.asBool))
      bool reset_d{};

      // F1 stage registers (frontend.scala:305-327)
      uint64_t s1_vpc{};
      bool s1_valid{};
      GlobalHistory s1_ghist{};
      bool s1_is_replay{};
      bool s1_is_sfence{};
      uint8_t s1_tsrc{};
      bool tlb_sfence_valid{};
      bool tlb_sfence_rs1{};
      bool tlb_sfence_rs2{};
      uint64_t tlb_sfence_addr{};
      bool s1_tlb_pf_reg{};
      bool s1_tlb_ae_reg{};
      uint32_t s1_ppc_reg{};

      // F2 stage registers (frontend.scala:355-366)
      bool s2_valid{};
      uint64_t s2_vpc{};
      GlobalHistory s2_ghist{};
      uint32_t s2_ppc{};
      uint8_t s2_tsrc{};
      bool s2_tlb_pf{};
      bool s2_tlb_ae{};
      bool s2_tlb_miss{};
      bool s2_is_replay_reg{};

      // ICache state (icache.scala:116-247, MaxPeriodFibonacciLFSR, SRAMs)
      static constexpr int kBlockBytes = 64;
      static constexpr int kFetchBytes = boom_cfg::kFetchWidth * (boom_cfg::kInstBits / 8);
      static constexpr int kRefillCycles = kBlockBytes / kFetchBytes;
      bool ic_s1_valid{};
      bool ic_s2_valid{};
      bool ic_s2_hit{};
      bool ic_invalidated{};
      bool ic_refill_valid{};
      bool ic_s2_miss_reg{};
      uint32_t ic_refill_paddr{};
      uint16_t ic_r_counter{};
      uint16_t ic_lfsr{};
      uint8_t ic_s2_tag_hit{};
      llmcpp::DArr<uint64_t, boom_cfg::kNWays> ic_vb_array{};
      llmcpp::DArr<uint32_t, boom_cfg::kNSets * boom_cfg::kNWays> ic_tag_mem{};
      uint8_t ic_tag_raddr_d0{};
      bool ic_tag_ren_d0{};
      bool ic_tag_rmode_d0{};
      llmcpp::DArr<uint64_t, boom_cfg::kNSets * kRefillCycles * boom_cfg::kNWays> ic_data_mem{};
      uint16_t ic_data_raddr_d0{};
      bool ic_data_ren_d0{};
      bool ic_data_rmode_d0{};
      llmcpp::DArr<uint64_t, boom_cfg::kNWays> ic_s2_dout{};

      // F3 queue, F3 BPD resp queue, RAS, and RVC half-inst tracking (frontend.scala:416-462)
      bool f3_maybe_full{};
      llmcpp::DArr<FrontendResp, 1> f3_ram{};
      bool f3_bpd_maybe_full{};
      bool f3_bpd_enq_valid_reg{};
      llmcpp::DArr<BpdResp, 1> f3_bpd_ram{};
      uint8_t ras_read_idx{};
      uint64_t ras_read_addr{};
      llmcpp::DArr<uint64_t, boom_cfg::kNumRasEntries> ras{};
      uint16_t f3_prev_half{};
      bool f3_prev_is_half{};

      // F4 BTB fast-repair queue (frontend.scala:502)
      uint8_t btb_enq_ptr{};
      uint8_t btb_deq_ptr{};
      bool btb_maybe_full{};
      llmcpp::DArr<BtbUpdate, 2> btb_ram{};

      // F4 queue (frontend.scala:519)
      bool f4_maybe_full{};
      llmcpp::DArr<FetchBundle, 1> f4_ram{};

      // FetchBuffer (fetch-buffer.scala:48-55)
      static constexpr int kFbRows = boom_cfg::kNumFetchBufferEntries / boom_cfg::kDecodeWidth;
      boom_cfg::uint_for_t<kFbRows> fb_head{};
      boom_cfg::uint_for_t<boom_cfg::kNumFetchBufferEntries> fb_tail{};
      bool fb_maybe_full{};
      llmcpp::DArr<boom::MicroOp, boom_cfg::kNumFetchBufferEntries> fb_ram{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // ph_state -> later phases
      bool s2_is_replay{};
      bool s2_xcpt{};
      bool ic_s2_miss{};
      bool ic_a_valid{};
      bool ic_resp_valid{};
      uint64_t ic_resp_data{};
      bool fb_do_enq{};
      uint8_t fb_slot_will_hit_tail{};
      uint8_t fb_deq_valids{};

      // ph_0 -> ph_1 / ph_next
      bool btb_do_deq{};
      uint64_t f1_predicted_target{};
      Q::GlobalHistory f1_predicted_ghist{};
      uint64_t f2_predicted_target{};
      Q::GlobalHistory f2_predicted_ghist{};
      bool f2_correct_f1_ghist{};

      Q::FetchBundle f3_bundle{};
      bool f3_cfi_npc_plus4{};
      bool f3_redirects_any{};
      uint64_t f3_predicted_target{};
      Q::GlobalHistory f3_predicted_ghist{};
      bool f3_correct_f1_ghist{};
      bool f3_correct_f2_ghist{};
      uint8_t f3_btb_mispredicts{};
      uint16_t f3_bank_prev_half{};
      bool f3_bank_prev_is_half{};

      // ph_1 -> ph_2 / ph_next
      bool f3_clear{};
      bool f4_clear{};
      bool f4_enq_valid{};
      bool f4_delay{};
      bool f4_deq_ready{};
      bool f4_ready{};
      bool f3_ready{};
      bool s1_tlb_miss{};
      bool s1_tlb_pf{};
      bool s1_tlb_ae{};
      uint32_t s1_ppc{};
      bool s0_valid{};
      uint64_t s0_vpc_no_redir{};
      bool use_redirect_pc{};
      Q::GlobalHistory s0_ghist{};
      uint8_t s0_tsrc{};
      bool s0_is_replay{};
      bool s0_is_sfence{};
      bool f1_clear{};
      bool f2_clear{};
      uint8_t s2_fsrc{};
      Q::GlobalHistory s2_ghist_next{};
      Q::GlobalHistory f3_enq_ghist{};
      uint8_t f3_fsrc{};

      // ph_2 -> ph_next
      uint64_t s0_vpc{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models BoomFrontendModule (frontend.scala), ICacheModule (icache.scala), FetchBuffer (fetch-buffer.scala),
    // BoomRAS (ras.scala), BranchDecode (decode.scala), RVCExpander (RVC.scala), and internal queues/arbiter.
    //   ph_state: ICache A-channel, FTQ enq bits (from f4), FetchBuffer deq bits/valid, TLB vaddr/sfence
    //   ph_0:     FetchBuffer uop valids, bpd_update_arbiter, F1/F2/F3 branch prediction & RVC/BranchDecode
    //   ph_1:     F0-F5 redirect/clear priority chain, F3/F4 flow control, TLB req valid, perf counters, FTQ deq/enq valid
    //   ph_2:     s0_vpc (muxing io_cpu_redirect_pc) -> bpd__io_f0_req_bits_pc
    //   ph_next:  All sequential state (F1/F2 regs, ICache SRAMs/LFSR/vb_array, F3/F4/BTB queues, RAS, FetchBuffer)
    static constexpr int kFetchWidth = boom_cfg::kFetchWidth;
    static constexpr int kDecodeWidth = boom_cfg::kDecodeWidth;
    static constexpr int kInstBytes = boom_cfg::kInstBits / 8;
    static constexpr int kFetchBytes = kFetchWidth * kInstBytes;
    static constexpr int kBlockBytes = 64;
    static constexpr int kBlockOffBits = chisel::log2ceil(kBlockBytes);
    static constexpr int kSetBits = chisel::log2ceil(boom_cfg::kNSets);
    static constexpr int kUntagBits = kBlockOffBits + kSetBits;
    static constexpr int kPAddrBits = 32;
    static constexpr int kTagBits = kPAddrBits - kUntagBits;
    static constexpr int kRefillCycles = kBlockBytes / kFetchBytes;
    static constexpr int kRefillBits = chisel::log2ceil(kRefillCycles);
    static constexpr int kVAddrBits = 40;
    static constexpr uint64_t kVAddrMask = chisel::low_mask(kVAddrBits);
    static constexpr uint64_t kResetVector = 0x10000ULL;
    static constexpr int kFbEntries = boom_cfg::kNumFetchBufferEntries;
    static constexpr int kFbRows = kFbEntries / kDecodeWidth;

    struct BranchDecOut {
      bool is_ret{};
      bool is_call{};
      uint64_t target{};
      uint8_t cfi_type{};
      bool sfb_offset_valid{};
      uint8_t sfb_offset_bits{};
    };

    // frontend.scala:146-163 HasBoomFrontendParameters (nBanks == 1 for fetchBytes <= 8)
    LLMCPP_HELPER uint64_t bankAlign(uint64_t addr) {
      return addr & ~uint64_t(kFetchBytes - 1);
    }
    LLMCPP_HELPER uint64_t nextFetch(uint64_t addr) {
      return (bankAlign(addr) + uint64_t(kFetchBytes)) & kVAddrMask;
    }
    LLMCPP_HELPER uint8_t fetchMask(uint64_t addr) {
      const unsigned idx = (addr >> chisel::log2ceil(kInstBytes)) & (kFetchWidth - 1);
      return uint8_t((chisel::low_mask(kFetchWidth) << idx) & chisel::low_mask(kFetchWidth));
    }

    // frontend.scala:75-128 GlobalHistory === and update (nBanks == 1)
    LLMCPP_HELPER bool ghist_eq(const Q::GlobalHistory& a, const Q::GlobalHistory& b) {
      return a.old_history == b.old_history &&
             a.new_saw_branch_not_taken == b.new_saw_branch_not_taken &&
             a.new_saw_branch_taken == b.new_saw_branch_taken;
    }
    LLMCPP_HELPER Q::GlobalHistory ghist_update(
        const Q::GlobalHistory& cur, uint8_t branches, bool cfi_taken, bool cfi_is_br,
        unsigned cfi_idx, bool cfi_valid, bool cfi_is_call, bool cfi_is_ret) {
      const unsigned idx = cfi_idx & (kFetchWidth - 1);
      uint8_t lower = uint8_t(chisel::low_mask(kFetchWidth));
      if (cfi_valid) {
        lower = uint8_t(chisel::low_mask(idx + 1));
        if (cfi_is_br && cfi_taken) lower &= uint8_t(~(1u << idx));
      }
      const uint8_t not_taken_branches = branches & lower;
      const bool saw_not_taken = (not_taken_branches != 0) || (cur.current_saw_branch_not_taken != 0);
      Q::GlobalHistory nxt{};
      nxt.current_saw_branch_not_taken = 0;
      nxt.new_saw_branch_not_taken = 0;
      nxt.new_saw_branch_taken = 0;
      if (cfi_is_br && cfi_taken && cfi_valid) {
        nxt.old_history = (cur.old_history << 1) | 1ULL;
      } else if (saw_not_taken) {
        nxt.old_history = cur.old_history << 1;
      } else {
        nxt.old_history = cur.old_history;
      }
      const uint8_t ras_mask = uint8_t(boom_cfg::kNumRasEntries - 1);
      if (cfi_valid && cfi_is_call) {
        nxt.ras_idx = uint8_t((cur.ras_idx + 1u) & ras_mask);
      } else if (cfi_valid && cfi_is_ret) {
        nxt.ras_idx = uint8_t((cur.ras_idx - 1u) & ras_mask);
      } else {
        nxt.ras_idx = cur.ras_idx;
      }
      return nxt;
    }

    // RVC.scala:18-137 RVCDecoder (xLen=64, fLen=64, useAddiForMv=false)
    LLMCPP_HELPER uint32_t expandRVC(uint32_t x) {
      if (!boom_cfg::kUseCompressed || (x & 3u) == 3u) return x;
      const uint32_t q = x & 3u;
      const uint32_t f3 = (x >> 13) & 7u;
      const uint32_t rd = (x >> 7) & 0x1Fu;
      const uint32_t rs2 = (x >> 2) & 0x1Fu;
      const uint32_t rs1p = 8u | ((x >> 7) & 7u);
      const uint32_t rs2p = 8u | ((x >> 2) & 7u);
      const uint32_t x12 = (x >> 12) & 1u;
      const uint32_t addiImm = (x12 ? 0xFE0u : 0u) | rs2;
      const uint32_t shamt = (x12 << 5) | rs2;
      if (q == 0) {
        const uint32_t lwImm = (((x >> 5) & 1u) << 6) | (((x >> 10) & 7u) << 3) | (((x >> 6) & 1u) << 2);
        const uint32_t ldImm = (((x >> 5) & 3u) << 6) | (((x >> 10) & 7u) << 3);
        switch (f3) {
          case 0: {
            const uint32_t imm = (((x >> 7) & 0xFu) << 6) | (((x >> 11) & 3u) << 4) | (((x >> 5) & 1u) << 3) | (((x >> 6) & 1u) << 2);
            const uint32_t opc = ((x >> 5) & 0xFFu) ? 0x13u : 0x1Fu;
            return (imm << 20) | (2u << 15) | (rs2p << 7) | opc;
          }
          case 1: return (ldImm << 20) | (rs1p << 15) | (3u << 12) | (rs2p << 7) | 0x07u;
          case 2: return (lwImm << 20) | (rs1p << 15) | (2u << 12) | (rs2p << 7) | 0x03u;
          case 3: return (ldImm << 20) | (rs1p << 15) | (3u << 12) | (rs2p << 7) | 0x03u;
          case 4: return ((lwImm >> 5) << 25) | (rs2p << 20) | (rs1p << 15) | (2u << 12) | ((lwImm & 0x1Fu) << 7) | 0x3Fu;
          case 5: return ((ldImm >> 5) << 25) | (rs2p << 20) | (rs1p << 15) | (3u << 12) | ((ldImm & 0x1Fu) << 7) | 0x27u;
          case 6: return ((lwImm >> 5) << 25) | (rs2p << 20) | (rs1p << 15) | (2u << 12) | ((lwImm & 0x1Fu) << 7) | 0x23u;
          default: return ((ldImm >> 5) << 25) | (rs2p << 20) | (rs1p << 15) | (3u << 12) | ((ldImm & 0x1Fu) << 7) | 0x23u;
        }
      } else if (q == 1) {
        switch (f3) {
          case 0: return (addiImm << 20) | (rd << 15) | (rd << 7) | 0x13u;
          case 1: return (addiImm << 20) | (rd << 15) | (rd << 7) | (rd ? 0x1Bu : 0x1Fu);
          case 2: return (addiImm << 20) | (rd << 7) | 0x13u;
          case 3: {
            if (rd == 0u || rd == 2u) {
              const uint32_t imm16 = (x12 ? 0xE00u : 0u) | (((x >> 3) & 3u) << 7) | (((x >> 5) & 1u) << 6) | (((x >> 2) & 1u) << 5) | (((x >> 6) & 1u) << 4);
              return (imm16 << 20) | (rd << 15) | (rd << 7) | (addiImm ? 0x13u : 0x1Fu);
            }
            const uint32_t lui20 = (x12 ? 0xFFFE0u : 0u) | rs2;
            return (lui20 << 12) | (rd << 7) | (addiImm ? 0x37u : 0x3Fu);
          }
          case 4: {
            const uint32_t op2 = (x >> 10) & 3u;
            if (op2 == 0u) return (shamt << 20) | (rs1p << 15) | (5u << 12) | (rs1p << 7) | 0x13u;
            if (op2 == 1u) return (1u << 30) | (shamt << 20) | (rs1p << 15) | (5u << 12) | (rs1p << 7) | 0x13u;
            if (op2 == 2u) return (addiImm << 20) | (rs1p << 15) | (7u << 12) | (rs1p << 7) | 0x13u;
            static constexpr uint8_t kFunct[8] = {0, 4, 6, 7, 0, 0, 2, 3};
            const uint32_t idx = (x12 << 2) | ((x >> 5) & 3u);
            const uint32_t sub = (((x >> 5) & 3u) == 0u) ? (1u << 30) : 0u;
            const uint32_t opc = x12 ? 0x3Bu : 0x33u;
            return sub | (rs2p << 20) | (rs1p << 15) | (uint32_t(kFunct[idx]) << 12) | (rs1p << 7) | opc;
          }
          case 5: {
            const uint32_t jImm = (x12 ? 0x1FF800u : 0u) | (((x >> 8) & 1u) << 10) | (((x >> 9) & 3u) << 8) |
                                  (((x >> 6) & 1u) << 7) | (((x >> 7) & 1u) << 6) | (((x >> 2) & 1u) << 5) |
                                  (((x >> 11) & 1u) << 4) | (((x >> 3) & 7u) << 1);
            return (((jImm >> 20) & 1u) << 31) | (((jImm >> 1) & 0x3FFu) << 21) | (((jImm >> 11) & 1u) << 20) |
                   (((jImm >> 12) & 0xFFu) << 12) | 0x6Fu;
          }
          default: {
            const uint32_t bImm = (x12 ? 0x1F00u : 0u) | (((x >> 5) & 3u) << 6) | (((x >> 2) & 1u) << 5) |
                                  (((x >> 10) & 3u) << 3) | (((x >> 3) & 3u) << 1);
            const uint32_t bf3 = (f3 == 6u) ? 0u : 1u;
            return (((bImm >> 12) & 1u) << 31) | (((bImm >> 5) & 0x3Fu) << 25) | (rs1p << 15) | (bf3 << 12) |
                   (((bImm >> 1) & 0xFu) << 8) | (((bImm >> 11) & 1u) << 7) | 0x63u;
          }
        }
      } else {
        const uint32_t load_opc = rd ? 0x03u : 0x1Fu;
        const uint32_t lwspImm = (((x >> 2) & 3u) << 6) | (x12 << 5) | (((x >> 4) & 7u) << 2);
        const uint32_t ldspImm = (((x >> 2) & 7u) << 6) | (x12 << 5) | (((x >> 5) & 3u) << 3);
        const uint32_t swspImm = (((x >> 7) & 3u) << 6) | (((x >> 9) & 0xFu) << 2);
        const uint32_t sdspImm = (((x >> 7) & 7u) << 6) | (((x >> 10) & 7u) << 3);
        switch (f3) {
          case 0: return (shamt << 20) | (rd << 15) | (1u << 12) | (rd << 7) | 0x13u;
          case 1: return (ldspImm << 20) | (2u << 15) | (3u << 12) | (rd << 7) | 0x07u;
          case 2: return (lwspImm << 20) | (2u << 15) | (2u << 12) | (rd << 7) | load_opc;
          case 3: return (ldspImm << 20) | (2u << 15) | (3u << 12) | (rd << 7) | load_opc;
          case 4: {
            if (!x12) {
              if (rs2) return (rs2 << 20) | (rd << 7) | 0x33u;
              return rd ? ((rd << 15) | 0x67u) : 0x1Fu;
            }
            if (rs2) return (rs2 << 20) | (rd << 15) | (rd << 7) | 0x33u;
            return rd ? ((rd << 15) | (1u << 7) | 0x67u) : ((1u << 20) | 0x73u);
          }
          case 5: return ((sdspImm >> 5) << 25) | (rs2 << 20) | (2u << 15) | (3u << 12) | ((sdspImm & 0x1Fu) << 7) | 0x27u;
          case 6: return ((swspImm >> 5) << 25) | (rs2 << 20) | (2u << 15) | (2u << 12) | ((swspImm & 0x1Fu) << 7) | 0x23u;
          default: return ((sdspImm >> 5) << 25) | (rs2 << 20) | (2u << 15) | (3u << 12) | ((sdspImm & 0x1Fu) << 7) | 0x23u;
        }
      }
    }

    // decode.scala:380-467 BranchDecode
    LLMCPP_HELPER BranchDecOut branchDecode(uint32_t inst, uint64_t pc) {
      const uint32_t opc = inst & 0x7Fu;
      const uint32_t f3 = (inst >> 12) & 7u;
      const uint32_t rd = (inst >> 7) & 0x1Fu;
      const uint32_t rs1 = (inst >> 15) & 0x1Fu;
      const bool is_br = (opc == 0x63u) && ((f3 & 6u) != 2u);
      const bool is_jal = (opc == 0x6Fu);
      const bool is_jalr = (opc == 0x67u) && (f3 == 0u);

      BranchDecOut out{};
      out.is_call = (is_jal || is_jalr) && (rd == boom::RA);
      out.is_ret = is_jalr && ((rs1 & 0x1Bu) == 1u) && (rd == boom::X0);
      out.cfi_type = is_jalr ? boom::CFI_JALR : (is_jal ? boom::CFI_JAL : (is_br ? boom::CFI_BR : boom::CFI_X));

      uint64_t br_imm = (uint64_t((inst >> 7) & 1u) << 11) | (uint64_t((inst >> 25) & 0x3Fu) << 5) |
                        (uint64_t((inst >> 8) & 0xFu) << 1);
      const uint32_t br_offset = uint32_t(br_imm);
      if (chisel::bit(inst, 31)) br_imm |= (~0ULL << 12);

      uint64_t jal_imm = (uint64_t((inst >> 12) & 0xFFu) << 12) | (uint64_t((inst >> 20) & 1u) << 11) |
                         (uint64_t((inst >> 21) & 0x3FFu) << 1);
      if (chisel::bit(inst, 31)) jal_imm |= (~0ULL << 20);

      out.target = ((pc + (is_br ? br_imm : jal_imm)) & ~1ULL) & kVAddrMask;
      out.sfb_offset_valid = is_br && !chisel::bit(inst, 31) && (br_offset != 0u) && ((br_offset >> kBlockOffBits) == 0u);
      out.sfb_offset_bits = uint8_t(br_offset & chisel::low_mask(kBlockOffBits));
      return out;
    }

    template <int N>
    LLMCPP_HELPER boom_cfg::uint_for_t<N> rotl1(boom_cfg::uint_for_t<N> v) {
      return boom_cfg::uint_for_t<N>(((v << 1) | (v >> (N - 1))) & chisel::low_mask(N));
    }

    // Load BPD stage responses from In_0 view
    template <class InT>
    LLMCPP_HELPER void load_bpd_f1(const InT& in, Q::BpdPred p[kFetchWidth]) {
      p[0] = {in.bpd__io_resp_f1_preds_0_taken, in.bpd__io_resp_f1_preds_0_is_br, in.bpd__io_resp_f1_preds_0_is_jal, in.bpd__io_resp_f1_preds_0_predicted_pc_valid, in.bpd__io_resp_f1_preds_0_predicted_pc_bits};
      p[1] = {in.bpd__io_resp_f1_preds_1_taken, in.bpd__io_resp_f1_preds_1_is_br, in.bpd__io_resp_f1_preds_1_is_jal, in.bpd__io_resp_f1_preds_1_predicted_pc_valid, in.bpd__io_resp_f1_preds_1_predicted_pc_bits};
      p[2] = {in.bpd__io_resp_f1_preds_2_taken, in.bpd__io_resp_f1_preds_2_is_br, in.bpd__io_resp_f1_preds_2_is_jal, in.bpd__io_resp_f1_preds_2_predicted_pc_valid, in.bpd__io_resp_f1_preds_2_predicted_pc_bits};
      p[3] = {in.bpd__io_resp_f1_preds_3_taken, in.bpd__io_resp_f1_preds_3_is_br, in.bpd__io_resp_f1_preds_3_is_jal, in.bpd__io_resp_f1_preds_3_predicted_pc_valid, in.bpd__io_resp_f1_preds_3_predicted_pc_bits};
    }
    template <class InT>
    LLMCPP_HELPER void load_bpd_f2(const InT& in, Q::BpdPred p[kFetchWidth]) {
      p[0] = {in.bpd__io_resp_f2_preds_0_taken, in.bpd__io_resp_f2_preds_0_is_br, in.bpd__io_resp_f2_preds_0_is_jal, in.bpd__io_resp_f2_preds_0_predicted_pc_valid, in.bpd__io_resp_f2_preds_0_predicted_pc_bits};
      p[1] = {in.bpd__io_resp_f2_preds_1_taken, in.bpd__io_resp_f2_preds_1_is_br, in.bpd__io_resp_f2_preds_1_is_jal, in.bpd__io_resp_f2_preds_1_predicted_pc_valid, in.bpd__io_resp_f2_preds_1_predicted_pc_bits};
      p[2] = {in.bpd__io_resp_f2_preds_2_taken, in.bpd__io_resp_f2_preds_2_is_br, in.bpd__io_resp_f2_preds_2_is_jal, in.bpd__io_resp_f2_preds_2_predicted_pc_valid, in.bpd__io_resp_f2_preds_2_predicted_pc_bits};
      p[3] = {in.bpd__io_resp_f2_preds_3_taken, in.bpd__io_resp_f2_preds_3_is_br, in.bpd__io_resp_f2_preds_3_is_jal, in.bpd__io_resp_f2_preds_3_predicted_pc_valid, in.bpd__io_resp_f2_preds_3_predicted_pc_bits};
    }
    template <class InT>
    LLMCPP_HELPER Q::BpdResp load_bpd_f3(const InT& in) {
      Q::BpdResp r{};
      r.preds[0] = {in.bpd__io_resp_f3_preds_0_taken, in.bpd__io_resp_f3_preds_0_is_br, in.bpd__io_resp_f3_preds_0_is_jal, in.bpd__io_resp_f3_preds_0_predicted_pc_valid, in.bpd__io_resp_f3_preds_0_predicted_pc_bits};
      r.preds[1] = {in.bpd__io_resp_f3_preds_1_taken, in.bpd__io_resp_f3_preds_1_is_br, in.bpd__io_resp_f3_preds_1_is_jal, in.bpd__io_resp_f3_preds_1_predicted_pc_valid, in.bpd__io_resp_f3_preds_1_predicted_pc_bits};
      r.preds[2] = {in.bpd__io_resp_f3_preds_2_taken, in.bpd__io_resp_f3_preds_2_is_br, in.bpd__io_resp_f3_preds_2_is_jal, in.bpd__io_resp_f3_preds_2_predicted_pc_valid, in.bpd__io_resp_f3_preds_2_predicted_pc_bits};
      r.preds[3] = {in.bpd__io_resp_f3_preds_3_taken, in.bpd__io_resp_f3_preds_3_is_br, in.bpd__io_resp_f3_preds_3_is_jal, in.bpd__io_resp_f3_preds_3_predicted_pc_valid, in.bpd__io_resp_f3_preds_3_predicted_pc_bits};
      r.meta_0 = in.bpd__io_resp_f3_meta_0;
      return r;
    }

    // frontend.scala:332-354 / 371-390 F1/F2 BPD target & ghist prediction
    LLMCPP_HELPER void compute_f1_f2_pred(
        bool valid, uint64_t vpc, const Q::GlobalHistory& ghist, const Q::BpdPred preds[kFetchWidth],
        uint64_t& target_out, Q::GlobalHistory& ghist_out) {
      const uint8_t fmask = fetchMask(vpc);
      uint8_t redirects = 0;
      uint8_t br_valid = 0;
      for (int i = 0; i < kFetchWidth; ++i) {
        const bool m = chisel::bit(fmask, i);
        if (valid && m && preds[i].pred_valid && (preds[i].is_jal || (preds[i].is_br && preds[i].taken))) {
          redirects |= uint8_t(1u << i);
        }
        if (m && preds[i].is_br && preds[i].pred_valid) {
          br_valid |= uint8_t(1u << i);
        }
      }
      const unsigned ridx = chisel::PriorityEncoder<kFetchWidth>(redirects);
      const bool do_redir = (redirects != 0) && boom_cfg::kEnableBranchPrediction;
      target_out = do_redir ? preds[ridx].pred_pc : nextFetch(vpc);
      ghist_out = ghist_update(ghist, br_valid, preds[ridx].taken && do_redir, preds[ridx].is_br != 0, ridx, do_redir, false, false);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 51 outputs:
    // ICache S2 response & TileLink A-channel (icache.scala:236-247, frontend.scala:364-368)
    t.s2_is_replay = q.s2_is_replay_reg && q.s2_valid;
    t.s2_xcpt = q.s2_valid && (q.s2_tlb_ae || q.s2_tlb_pf) && !t.s2_is_replay;
    t.ic_s2_miss = q.ic_s2_valid && !q.ic_s2_hit && !q.ic_s2_miss_reg;
    t.ic_a_valid = t.ic_s2_miss && !q.ic_refill_valid && !t.s2_xcpt;
    t.ic_resp_valid = q.ic_s2_valid && q.ic_s2_hit;
    uint64_t ic_data = 0;
    chisel::for_each_set(q.ic_s2_tag_hit, [&](unsigned w) { ic_data |= q.ic_s2_dout[w]; });
    t.ic_resp_data = ic_data;

    out.auto_icache_master_out_a_valid = t.ic_a_valid ? 1 : 0;
    out.auto_icache_master_out_a_bits_address = q.ic_refill_paddr & ~uint32_t(kBlockBytes - 1);

    // FTQ enqueue bits from F4 queue head (frontend.scala:554-555)
    const auto& f4d = q.f4_ram[0];
    out.ftq__io_enq_bits_pc = f4d.pc;
    out.ftq__io_enq_bits_cfi_idx_valid = f4d.cfi_idx_valid;
    out.ftq__io_enq_bits_cfi_idx_bits = f4d.cfi_idx_bits;
    out.ftq__io_enq_bits_cfi_type = f4d.cfi_type;
    out.ftq__io_enq_bits_cfi_is_call = f4d.cfi_is_call;
    out.ftq__io_enq_bits_cfi_is_ret = f4d.cfi_is_ret;
    out.ftq__io_enq_bits_ras_top = f4d.ras_top;
    out.ftq__io_enq_bits_mask = f4d.mask;
    out.ftq__io_enq_bits_br_mask = f4d.br_mask;
    out.ftq__io_enq_bits_ghist_old_history = f4d.ghist.old_history;
    out.ftq__io_enq_bits_ghist_current_saw_branch_not_taken = f4d.ghist.current_saw_branch_not_taken;
    out.ftq__io_enq_bits_ghist_new_saw_branch_not_taken = f4d.ghist.new_saw_branch_not_taken;
    out.ftq__io_enq_bits_ghist_new_saw_branch_taken = f4d.ghist.new_saw_branch_taken;
    out.ftq__io_enq_bits_ghist_ras_idx = f4d.ghist.ras_idx;
    out.ftq__io_enq_bits_bpd_meta_0 = f4d.bpd_meta_0;

    // FetchBuffer dequeue bits, deq.valid, and enq.ready (fetch-buffer.scala:64-154)
    uint8_t slot_hit = 0;
    if (q.fb_head) {
      const unsigned h_row = chisel::lowest_set(q.fb_head);
      slot_hit = uint8_t((q.fb_tail >> (h_row * kDecodeWidth)) & chisel::low_mask(kDecodeWidth));
      if (q.fb_maybe_full) slot_hit &= uint8_t(~1u);
      BoomFrontend_glue_io::store_io_cpu_fetchpacket_bits_uops_0_bits(out, q.fb_ram[h_row * kDecodeWidth + 0]);
      BoomFrontend_glue_io::store_io_cpu_fetchpacket_bits_uops_1_bits(out, q.fb_ram[h_row * kDecodeWidth + 1]);
    } else {
      const boom::MicroOp zero_uop{};
      BoomFrontend_glue_io::store_io_cpu_fetchpacket_bits_uops_0_bits(out, zero_uop);
      BoomFrontend_glue_io::store_io_cpu_fetchpacket_bits_uops_1_bits(out, zero_uop);
    }
    t.fb_slot_will_hit_tail = slot_hit;
    t.fb_deq_valids = slot_hit ? uint8_t(chisel::low_mask(chisel::lowest_set(slot_hit))) : uint8_t(chisel::low_mask(kDecodeWidth));
    out.io_cpu_fetchpacket_valid = (t.fb_deq_valids != 0) ? 1 : 0;

    bool fb_do_enq = true;
    if (q.fb_head && q.fb_tail) {
      const unsigned h_entry = chisel::lowest_set(q.fb_head) * kDecodeWidth;
      const unsigned t_entry = chisel::lowest_set(q.fb_tail);
      const unsigned dist = (h_entry - t_entry) & (kFbEntries - 1);
      const bool at_head = (dist == 0u);
      const bool might_hit_head = (dist >= 1u && dist < unsigned(kFetchWidth));
      fb_do_enq = !((at_head && q.fb_maybe_full) || might_hit_head);
    }
    t.fb_do_enq = fb_do_enq;

    // TLB state-only outputs (frontend.scala:312-320)
    out.tlb__io_req_bits_vaddr = q.s1_vpc;
    out.tlb__io_sfence_valid = q.tlb_sfence_valid ? 1 : 0;
    out.tlb__io_sfence_bits_rs1 = q.tlb_sfence_rs1 ? 1 : 0;
    out.tlb__io_sfence_bits_rs2 = q.tlb_sfence_rs2 ? 1 : 0;
    out.tlb__io_sfence_bits_addr = q.tlb_sfence_addr;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 17 outputs:
    // FetchBuffer uop valids gated by reset (fetch-buffer.scala:174)
    out.io_cpu_fetchpacket_bits_uops_0_valid = (!in.reset && chisel::bit(t.fb_deq_valids, 0)) ? 1 : 0;
    out.io_cpu_fetchpacket_bits_uops_1_valid = (!in.reset && chisel::bit(t.fb_deq_valids, 1)) ? 1 : 0;

    // BPD update arbiter: port 0 = ftq.bpdupdate (priority), port 1 = f4_btb_corrections (frontend.scala:557-563)
    const bool btb_empty = (q.btb_enq_ptr == q.btb_deq_ptr) && !q.btb_maybe_full;
    const bool btb_valid = !btb_empty;
    t.btb_do_deq = !in.ftq__io_bpdupdate_valid && btb_valid;
    out.bpd__io_update_valid = (in.ftq__io_bpdupdate_valid || btb_valid) ? 1 : 0;
    if (in.ftq__io_bpdupdate_valid) {
      out.bpd__io_update_bits_is_mispredict_update = in.ftq__io_bpdupdate_bits_is_mispredict_update;
      out.bpd__io_update_bits_is_repair_update = in.ftq__io_bpdupdate_bits_is_repair_update;
      out.bpd__io_update_bits_btb_mispredicts = 0;
      out.bpd__io_update_bits_pc = in.ftq__io_bpdupdate_bits_pc;
      out.bpd__io_update_bits_br_mask = in.ftq__io_bpdupdate_bits_br_mask;
      out.bpd__io_update_bits_cfi_idx_valid = in.ftq__io_bpdupdate_bits_cfi_idx_valid;
      out.bpd__io_update_bits_cfi_idx_bits = in.ftq__io_bpdupdate_bits_cfi_idx_bits;
      out.bpd__io_update_bits_cfi_taken = in.ftq__io_bpdupdate_bits_cfi_taken;
      out.bpd__io_update_bits_cfi_mispredicted = in.ftq__io_bpdupdate_bits_cfi_mispredicted;
      out.bpd__io_update_bits_cfi_is_br = in.ftq__io_bpdupdate_bits_cfi_is_br;
      out.bpd__io_update_bits_cfi_is_jal = in.ftq__io_bpdupdate_bits_cfi_is_jal;
      out.bpd__io_update_bits_ghist_old_history = in.ftq__io_bpdupdate_bits_ghist_old_history;
      out.bpd__io_update_bits_target = in.ftq__io_bpdupdate_bits_target;
      out.bpd__io_update_bits_meta_0 = in.ftq__io_bpdupdate_bits_meta_0;
    } else {
      const auto& btb = q.btb_ram[q.btb_deq_ptr];
      out.bpd__io_update_bits_is_mispredict_update = 0;
      out.bpd__io_update_bits_is_repair_update = 0;
      out.bpd__io_update_bits_btb_mispredicts = btb.btb_mispredicts;
      out.bpd__io_update_bits_pc = btb.pc;
      out.bpd__io_update_bits_br_mask = 0;
      out.bpd__io_update_bits_cfi_idx_valid = 0;
      out.bpd__io_update_bits_cfi_idx_bits = 0;
      out.bpd__io_update_bits_cfi_taken = 0;
      out.bpd__io_update_bits_cfi_mispredicted = 0;
      out.bpd__io_update_bits_cfi_is_br = 0;
      out.bpd__io_update_bits_cfi_is_jal = 0;
      out.bpd__io_update_bits_ghist_old_history = btb.ghist_old_history;
      out.bpd__io_update_bits_target = 0;
      out.bpd__io_update_bits_meta_0 = btb.meta_0;
    }

    // F1 & F2 BPD target/ghist prediction (frontend.scala:332-391)
    Q::BpdPred f1_preds[kFetchWidth];
    load_bpd_f1(in, f1_preds);
    compute_f1_f2_pred(q.s1_valid, q.s1_vpc, q.s1_ghist, f1_preds, t.f1_predicted_target, t.f1_predicted_ghist);

    Q::BpdPred f2_preds[kFetchWidth];
    load_bpd_f2(in, f2_preds);
    compute_f1_f2_pred(q.s2_valid, q.s2_vpc, q.s2_ghist, f2_preds, t.f2_predicted_target, t.f2_predicted_ghist);
    t.f2_correct_f1_ghist = !ghist_eq(q.s1_ghist, t.f2_predicted_ghist) && boom_cfg::kEnableGHistStallRepair;

    // F3 RVC expansion & BranchDecode (frontend.scala:455-555)
    const Q::BpdResp f3_bpd = q.f3_bpd_maybe_full ? q.f3_bpd_ram[0] : load_bpd_f3(in);
    const auto& f3_imem = q.f3_ram[0];
    const uint64_t f3_aligned_pc = bankAlign(f3_imem.pc);
    const uint64_t f3_data = f3_imem.data;

    auto& fb_out = t.f3_bundle;
    fb_out.pc = f3_imem.pc;
    fb_out.edge_inst = q.f3_prev_is_half ? 1 : 0;
    fb_out.xcpt_pf_if = f3_imem.xcpt_pf_if;
    fb_out.xcpt_ae_if = f3_imem.xcpt_ae_if;
    fb_out.ghist = f3_imem.ghist;
    fb_out.bpd_meta_0 = f3_bpd.meta_0;
    fb_out.ras_top = q.ras_read_addr;
    fb_out.fsrc = f3_imem.fsrc;

    bool redirect_found = false;
    bool bank_mask[kFetchWidth]{};
    bool is_rvc[kFetchWidth]{};
    uint64_t f3_targs[kFetchWidth]{};
    uint8_t f3_cfi_types[kFetchWidth]{};
    bool f3_call_mask[kFetchWidth]{};
    bool f3_ret_mask[kFetchWidth]{};
    bool f3_npc_plus4[kFetchWidth]{};
    uint8_t f3_redirects = 0;
    uint8_t f3_mask = 0;
    uint8_t f3_br_mask = 0;
    uint8_t f3_sfbs = 0;
    uint8_t f3_btb_misp = 0;

    for (int w = 0; w < kFetchWidth; ++w) {
      uint32_t inst = 0;
      uint64_t pc = (f3_aligned_pc + (uint64_t(w) << 1)) & kVAddrMask;
      bool valid = false;
      if (w == 0) {
        if (q.f3_prev_is_half) {
          inst = uint32_t(((f3_data & 0xFFFFULL) << 16) | q.f3_prev_half);
          pc = (f3_aligned_pc - 2ULL) & kVAddrMask;
        } else {
          inst = uint32_t(f3_data & 0xFFFFFFFFULL);
        }
        valid = true;
      } else if (w == 1) {
        inst = uint32_t((f3_data >> 16) & 0xFFFFFFFFULL);
        valid = q.f3_prev_is_half || !(bank_mask[0] && !is_rvc[0]);
      } else if (w == kFetchWidth - 1) {
        inst = uint32_t((f3_data >> (w * 16)) & 0xFFFFULL);
        const bool rvc_w = ((inst & 3u) != 3u);
        valid = !((bank_mask[w - 1] && !is_rvc[w - 1]) || !rvc_w);
      } else {
        inst = uint32_t((f3_data >> (w * 16)) & 0xFFFFFFFFULL);
        valid = !(bank_mask[w - 1] && !is_rvc[w - 1]);
      }

      const uint32_t exp_inst = expandRVC(inst);
      const BranchDecOut brsigs = branchDecode(exp_inst, pc);
      is_rvc[w] = ((inst & 3u) != 3u);
      fb_out.insts[w] = inst;
      fb_out.exp_insts[w] = exp_inst;

      const bool m = q.f3_maybe_full && chisel::bit(f3_imem.mask, w) && valid && !redirect_found;
      bank_mask[w] = m;
      if (m) f3_mask |= uint8_t(1u << w);

      f3_targs[w] = (brsigs.cfi_type == boom::CFI_JALR) ? f3_bpd.preds[w].pred_pc : brsigs.target;
      if (brsigs.cfi_type == boom::CFI_JAL && valid && f3_bpd.preds[w].pred_valid &&
          f3_bpd.preds[w].pred_pc != brsigs.target) {
        f3_btb_misp |= uint8_t(1u << w);
      }

      f3_npc_plus4[w] = (w == 0) ? (!is_rvc[0] && !q.f3_prev_is_half) : !is_rvc[w];
      const unsigned off_from_aligned = (unsigned(w << 1) + brsigs.sfb_offset_bits - ((w == 0 && q.f3_prev_is_half) ? 2u : 0u)) & chisel::low_mask(kBlockOffBits + 1);
      if (m && brsigs.sfb_offset_valid && off_from_aligned <= unsigned(2 * kFetchBytes)) {
        f3_sfbs |= uint8_t(1u << w);
      }

      const bool redir = m && (brsigs.cfi_type == boom::CFI_JAL || brsigs.cfi_type == boom::CFI_JALR ||
                               (brsigs.cfi_type == boom::CFI_BR && f3_bpd.preds[w].taken && boom_cfg::kEnableBranchPrediction));
      if (redir) f3_redirects |= uint8_t(1u << w);
      if (m && brsigs.cfi_type == boom::CFI_BR) f3_br_mask |= uint8_t(1u << w);

      f3_cfi_types[w] = brsigs.cfi_type;
      f3_call_mask[w] = brsigs.is_call;
      f3_ret_mask[w] = brsigs.is_ret;
      redirect_found = redirect_found || redir;
    }

    const uint16_t last_inst = uint16_t((f3_data >> ((kFetchWidth - 1) * 16)) & 0xFFFFULL);
    t.f3_bank_prev_is_half = !(bank_mask[kFetchWidth - 2] && !is_rvc[kFetchWidth - 2]) && ((last_inst & 3u) == 3u);
    t.f3_bank_prev_half = last_inst;

    const unsigned cfi_idx = chisel::PriorityEncoder<kFetchWidth>(f3_redirects);
    const bool cfi_valid = (f3_redirects != 0);
    fb_out.mask = f3_mask;
    fb_out.br_mask = f3_br_mask;
    fb_out.sfbs = f3_sfbs;
    fb_out.cfi_idx_valid = cfi_valid ? 1 : 0;
    fb_out.cfi_idx_bits = uint8_t(cfi_idx);
    fb_out.cfi_type = f3_cfi_types[cfi_idx];
    fb_out.cfi_is_call = f3_call_mask[cfi_idx] ? 1 : 0;
    fb_out.cfi_is_ret = f3_ret_mask[cfi_idx] ? 1 : 0;
    t.f3_cfi_npc_plus4 = f3_npc_plus4[cfi_idx];
    t.f3_redirects_any = cfi_valid;
    t.f3_btb_mispredicts = f3_btb_misp;

    t.f3_predicted_target = cfi_valid
        ? ((fb_out.cfi_is_ret && boom_cfg::kEnableBranchPrediction) ? q.ras_read_addr : f3_targs[cfi_idx])
        : nextFetch(f3_imem.pc);
    t.f3_predicted_ghist = ghist_update(
        f3_imem.ghist, f3_br_mask, cfi_valid, chisel::bit(f3_br_mask, cfi_idx),
        cfi_idx, cfi_valid, fb_out.cfi_is_call != 0, fb_out.cfi_is_ret != 0);
    t.f3_correct_f1_ghist = !ghist_eq(q.s1_ghist, t.f3_predicted_ghist) && boom_cfg::kEnableGHistStallRepair;
    t.f3_correct_f2_ghist = !ghist_eq(q.s2_ghist, t.f3_predicted_ghist) && boom_cfg::kEnableGHistStallRepair;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 8 outputs:
    // F3/F4 flow control (frontend.scala:424-445, 519-555)
    t.f3_clear = (in.io_cpu_sfence_valid != 0) || (in.io_cpu_redirect_flush != 0);
    t.f4_clear = t.f3_clear;
    t.f4_enq_valid = q.f3_maybe_full && !t.f3_clear;
    const auto& f4d = q.f4_ram[0];
    t.f4_delay = (f4d.sfbs != 0) && !f4d.cfi_idx_valid && !t.f4_enq_valid && !f4d.xcpt_pf_if && !f4d.xcpt_ae_if;
    t.f4_deq_ready = t.fb_do_enq && (in.ftq__io_enq_ready != 0) && !t.f4_delay;
    t.f4_ready = t.f4_deq_ready || !q.f4_maybe_full;
    t.f3_ready = t.f4_ready || !q.f3_maybe_full;

    const bool f3_bpd_enq_ready = t.f4_ready || !q.f3_bpd_maybe_full;
    const bool f3_bpd_enq_valid = q.f3_maybe_full && q.f3_bpd_enq_valid_reg;
    out.bpd__io_f3_fire = (f3_bpd_enq_ready && f3_bpd_enq_valid) ? 1 : 0;
    out.ftq__io_enq_valid = (q.f4_maybe_full && t.fb_do_enq && !t.f4_delay) ? 1 : 0;
    out.ftq__io_deq_bits = uint8_t(in.io_cpu_commit_bits & chisel::low_mask(chisel::log2ceil(boom_cfg::kNEntries)));
    out.io_cpu_perf_acquire = (in.auto_icache_master_out_a_ready && t.ic_a_valid) ? 1 : 0;
    out.io_cpu_perf_tlbMiss = (in.io_ptw_req_ready && in.tlb__io_ptw_req_valid) ? 1 : 0;

    // Next-PC / clear / ghist priority chain in Chisel last-connect order (frontend.scala:276-606)
    bool s0_valid = false;
    uint64_t s0_vpc_no_redir = 0;
    Q::GlobalHistory s0_ghist{};
    uint8_t s0_tsrc = 0;
    bool s0_is_replay = false;
    bool s0_is_sfence = false;
    bool f1_clear = false;
    bool f2_clear = false;
    uint8_t s2_fsrc = boom::BSRC_1;
    Q::GlobalHistory s2_ghist_next = q.s1_ghist;
    Q::GlobalHistory f3_enq_ghist = q.s2_ghist;
    uint8_t f3_fsrc = q.f3_ram[0].fsrc;

    // F0 reset release (frontend.scala:291)
    if (q.reset_d && !in.reset) {
      s0_valid = true;
      s0_vpc_no_redir = kResetVector;
      s0_ghist = Q::GlobalHistory{};
      s0_tsrc = boom::BSRC_C;
    }

    // F1 (frontend.scala:322-354)
    t.s1_tlb_miss = !q.s1_is_replay && (in.tlb__io_resp_miss != 0);
    t.s1_tlb_pf = q.s1_is_replay ? q.s1_tlb_pf_reg : (in.tlb__io_resp_pf_inst != 0);
    t.s1_tlb_ae = q.s1_is_replay ? q.s1_tlb_ae_reg : (in.tlb__io_resp_ae_inst != 0);
    t.s1_ppc = q.s1_is_replay ? q.s1_ppc_reg : in.tlb__io_resp_paddr;

    if (q.s1_valid && !t.s1_tlb_miss) {
      s0_valid = !(t.s1_tlb_ae || t.s1_tlb_pf);
      s0_tsrc = boom::BSRC_1;
      s0_vpc_no_redir = t.f1_predicted_target;
      s0_ghist = t.f1_predicted_ghist;
      s0_is_replay = false;
    }

    // F2 (frontend.scala:393-417)
    if ((q.s2_valid && !t.ic_resp_valid) || (q.s2_valid && t.ic_resp_valid && !t.f3_ready)) {
      s0_valid = (!q.s2_tlb_ae && !q.s2_tlb_pf) || t.s2_is_replay || q.s2_tlb_miss;
      s0_vpc_no_redir = q.s2_vpc;
      s0_is_replay = q.s2_valid && t.ic_resp_valid;
      s0_ghist = q.s2_ghist;
      s0_tsrc = q.s2_tsrc;
      f1_clear = true;
    } else if (q.s2_valid && t.f3_ready) {
      if (q.s1_valid && q.s1_vpc == t.f2_predicted_target && !t.f2_correct_f1_ghist) {
        s2_ghist_next = t.f2_predicted_ghist;
      }
      if ((q.s1_valid && (q.s1_vpc != t.f2_predicted_target || t.f2_correct_f1_ghist)) || !q.s1_valid) {
        f1_clear = true;
        s0_valid = !((q.s2_tlb_ae || q.s2_tlb_pf) && !t.s2_is_replay);
        s0_vpc_no_redir = t.f2_predicted_target;
        s0_is_replay = false;
        s0_ghist = t.f2_predicted_ghist;
        s2_fsrc = boom::BSRC_2;
        s0_tsrc = boom::BSRC_2;
      }
    }

    // F3 (frontend.scala:486-510)
    if (q.f3_maybe_full && t.f4_ready) {
      if (q.s2_valid && q.s2_vpc == t.f3_predicted_target && !t.f3_correct_f2_ghist) {
        f3_enq_ghist = t.f3_predicted_ghist;
      } else if (!q.s2_valid && q.s1_valid && q.s1_vpc == t.f3_predicted_target && !t.f3_correct_f1_ghist) {
        s2_ghist_next = t.f3_predicted_ghist;
      } else if ((q.s2_valid && (q.s2_vpc != t.f3_predicted_target || t.f3_correct_f2_ghist)) ||
                 (!q.s2_valid && q.s1_valid && (q.s1_vpc != t.f3_predicted_target || t.f3_correct_f1_ghist)) ||
                 (!q.s2_valid && !q.s1_valid)) {
        f2_clear = true;
        f1_clear = true;
        s0_valid = !(q.f3_ram[0].xcpt_pf_if || q.f3_ram[0].xcpt_ae_if);
        s0_vpc_no_redir = t.f3_predicted_target;
        s0_is_replay = false;
        s0_ghist = t.f3_predicted_ghist;
        s0_tsrc = boom::BSRC_3;
        f3_fsrc = boom::BSRC_3;
      }
    }

    // F5 Core sfence / redirect (frontend.scala:583-606)
    bool use_redirect_pc = false;
    if (in.io_cpu_sfence_valid) {
      f2_clear = true;
      f1_clear = true;
      s0_valid = false;
      s0_vpc_no_redir = in.io_cpu_sfence_bits_addr;
      s0_is_replay = false;
      s0_is_sfence = true;
    } else if (in.io_cpu_redirect_flush) {
      f2_clear = true;
      f1_clear = true;
      s0_valid = (in.io_cpu_redirect_val != 0);
      use_redirect_pc = true;
      s0_ghist.old_history = in.io_cpu_redirect_ghist_old_history;
      s0_ghist.current_saw_branch_not_taken = in.io_cpu_redirect_ghist_current_saw_branch_not_taken;
      s0_ghist.new_saw_branch_not_taken = in.io_cpu_redirect_ghist_new_saw_branch_not_taken;
      s0_ghist.new_saw_branch_taken = in.io_cpu_redirect_ghist_new_saw_branch_taken;
      s0_ghist.ras_idx = in.io_cpu_redirect_ghist_ras_idx;
      s0_tsrc = boom::BSRC_C;
      s0_is_replay = false;
    }

    t.s0_valid = s0_valid;
    t.s0_vpc_no_redir = s0_vpc_no_redir;
    t.use_redirect_pc = use_redirect_pc;
    t.s0_ghist = s0_ghist;
    t.s0_tsrc = s0_tsrc;
    t.s0_is_replay = s0_is_replay;
    t.s0_is_sfence = s0_is_sfence;
    t.f1_clear = f1_clear;
    t.f2_clear = f2_clear;
    t.s2_fsrc = s2_fsrc;
    t.s2_ghist_next = s2_ghist_next;
    t.f3_enq_ghist = f3_enq_ghist;
    t.f3_fsrc = f3_fsrc;

    out.bpd__io_f0_req_valid = s0_valid ? 1 : 0;
    out.bpd__io_f0_req_bits_ghist_old_history = s0_ghist.old_history;
    out.tlb__io_req_valid = ((q.s1_valid && !q.s1_is_replay && !f1_clear) || q.s1_is_sfence) ? 1 : 0;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 1 outputs:
    t.s0_vpc = t.use_redirect_pc ? in.io_cpu_redirect_pc : t.s0_vpc_no_redir;
    out.bpd__io_f0_req_bits_pc = t.s0_vpc;
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool rst = (in.reset != 0);

    // Frontend F1/F2 pipeline registers (frontend.scala:291-366)
    d.reset_d = rst;
    d.s1_vpc = t.s0_vpc;
    d.s1_valid = rst ? false : t.s0_valid;
    d.s1_ghist = t.s0_ghist;
    d.s1_is_replay = t.s0_is_replay;
    d.s1_is_sfence = t.s0_is_sfence;
    d.s1_tsrc = t.s0_tsrc;
    d.tlb_sfence_valid = (in.io_cpu_sfence_valid != 0);
    d.tlb_sfence_rs1 = (in.io_cpu_sfence_bits_rs1 != 0);
    d.tlb_sfence_rs2 = (in.io_cpu_sfence_bits_rs2 != 0);
    d.tlb_sfence_addr = in.io_cpu_sfence_bits_addr;
    d.s1_tlb_pf_reg = q.s2_tlb_pf;
    d.s1_tlb_ae_reg = q.s2_tlb_ae;
    d.s1_ppc_reg = q.s2_ppc;

    d.s2_valid = rst ? false : (q.s1_valid && !t.f1_clear);
    d.s2_vpc = q.s1_vpc;
    d.s2_ghist = t.s2_ghist_next;
    d.s2_ppc = t.s1_ppc;
    d.s2_tsrc = q.s1_tsrc;
    d.s2_tlb_pf = t.s1_tlb_pf;
    d.s2_tlb_ae = t.s1_tlb_ae;
    d.s2_tlb_miss = t.s1_tlb_miss;
    d.s2_is_replay_reg = q.s1_is_replay;

    // ICache sequential updates (icache.scala:116-254)
    const bool refill_one_beat = (in.auto_icache_master_out_d_valid != 0) && ((in.auto_icache_master_out_d_bits_opcode & 1u) != 0);
    const bool ic_s0_valid = !refill_one_beat && t.s0_valid;
    const bool ic_s1_kill = (in.tlb__io_resp_miss != 0) || t.f1_clear;
    const uint32_t beats_dec = 0xFFFu << in.auto_icache_master_out_d_bits_size;
    const uint16_t r_beats1 = (in.auto_icache_master_out_d_bits_opcode & 1u) ? uint16_t((~beats_dec >> 3) & 0x1FFu) : 0u;
    const uint16_t r_counter1 = uint16_t((q.ic_r_counter - 1u) & 0x1FFu);
    const uint16_t refill_cnt = uint16_t(r_beats1 & (~r_counter1 & 0x1FFu));
    const bool refill_done = refill_one_beat && (q.ic_r_counter == 1u || r_beats1 == 0u);
    const bool refill_fire = (in.auto_icache_master_out_a_ready != 0) && t.ic_a_valid;
    const unsigned repl_way = q.ic_lfsr & (boom_cfg::kNWays - 1u);

    const bool tag_read_ok = q.ic_tag_ren_d0 && !q.ic_tag_rmode_d0;
    const unsigned s1_idx = (t.s1_ppc >> kBlockOffBits) & (boom_cfg::kNSets - 1u);
    const uint32_t s1_tag = (t.s1_ppc >> kUntagBits) & uint32_t(chisel::low_mask(kTagBits));
    uint8_t s1_tag_hit_mask = 0;
    for (int w = 0; w < boom_cfg::kNWays; ++w) {
      const bool vb = chisel::bit(q.ic_vb_array[w], s1_idx);
      const uint32_t tag = tag_read_ok ? q.ic_tag_mem[q.ic_tag_raddr_d0 * boom_cfg::kNWays + w] : 0u;
      if (vb && tag == s1_tag) s1_tag_hit_mask |= uint8_t(1u << w);
    }

    const unsigned refill_idx = (q.ic_refill_paddr >> kBlockOffBits) & (boom_cfg::kNSets - 1u);
    const uint32_t refill_tag = (q.ic_refill_paddr >> kUntagBits) & uint32_t(chisel::low_mask(kTagBits));
    const bool tag_en = ic_s0_valid || refill_done;
    const uint8_t tag_addr = uint8_t(refill_done ? refill_idx : ((t.s0_vpc >> kBlockOffBits) & (boom_cfg::kNSets - 1u)));
    d.ic_tag_raddr_d0 = tag_addr;
    d.ic_tag_ren_d0 = tag_en;
    d.ic_tag_rmode_d0 = refill_one_beat;
    if (tag_en && refill_one_beat) {
      d.ic_tag_mem.at(tag_addr * boom_cfg::kNWays + repl_way) = refill_tag;
    }

    const bool data_read_ok = q.ic_data_ren_d0 && !q.ic_data_rmode_d0;
    for (int w = 0; w < boom_cfg::kNWays; ++w) {
      d.ic_s2_dout.at(w) = data_read_ok ? q.ic_data_mem[w * (boom_cfg::kNSets * kRefillCycles) + q.ic_data_raddr_d0] : 0ULL;
    }
    const uint16_t data_addr = uint16_t(refill_one_beat
        ? (((refill_idx << kRefillBits) | refill_cnt) & ((boom_cfg::kNSets * kRefillCycles) - 1u))
        : ((t.s0_vpc >> chisel::log2ceil(kFetchBytes)) & ((boom_cfg::kNSets * kRefillCycles) - 1u)));
    d.ic_data_raddr_d0 = data_addr;
    d.ic_data_ren_d0 = ic_s0_valid;
    d.ic_data_rmode_d0 = refill_one_beat;
    if (refill_one_beat && !q.ic_invalidated) {
      d.ic_data_mem.at(repl_way * (boom_cfg::kNSets * kRefillCycles) + data_addr) = in.auto_icache_master_out_d_bits_data;
    }

    d.ic_s1_valid = ic_s0_valid;
    d.ic_s2_valid = q.ic_s1_valid && !ic_s1_kill;
    d.ic_s2_hit = (s1_tag_hit_mask != 0);
    d.ic_s2_tag_hit = s1_tag_hit_mask;
    d.ic_invalidated = q.ic_refill_valid && ((in.io_cpu_flush_icache != 0) || q.ic_invalidated);
    d.ic_s2_miss_reg = q.ic_refill_valid;
    if (q.ic_s1_valid && !(q.ic_refill_valid || t.ic_s2_miss)) {
      d.ic_refill_paddr = t.s1_ppc;
    }
    if (rst) {
      d.ic_refill_valid = false;
      d.ic_r_counter = 0;
      for (int w = 0; w < boom_cfg::kNWays; ++w) d.ic_vb_array.at(w) = 0;
      d.ic_lfsr = 1u;
    } else {
      d.ic_refill_valid = !refill_done && (refill_fire || q.ic_refill_valid);
      if (in.auto_icache_master_out_d_valid) {
        d.ic_r_counter = (q.ic_r_counter == 0u) ? r_beats1 : r_counter1;
      }
      if (in.io_cpu_flush_icache) {
        for (int w = 0; w < boom_cfg::kNWays; ++w) d.ic_vb_array.at(w) = 0;
      } else if (refill_one_beat) {
        if (refill_done && !q.ic_invalidated) {
          d.ic_vb_array.at(repl_way) = q.ic_vb_array[repl_way] | (1ULL << refill_idx);
        } else {
          d.ic_vb_array.at(repl_way) = q.ic_vb_array[repl_way] & ~(1ULL << refill_idx);
        }
      }
      if (refill_fire) {
        const uint16_t s = q.ic_lfsr;
        const uint16_t fb = uint16_t(((s >> 10) ^ (s >> 12) ^ (s >> 13) ^ (s >> 15)) & 1u);
        d.ic_lfsr = uint16_t(((s << 1) & 0xFFFFu) | fb);
      }
    }

    // F3 Queue (Queue1_FrontendResp, pipe=true, flow=false, reset=rst||f3_clear)
    const bool f3_enq_valid = q.s2_valid && !t.f2_clear &&
                              (t.ic_resp_valid || ((q.s2_tlb_ae || q.s2_tlb_pf) && !q.s2_tlb_miss));
    const bool f3_do_enq = t.f3_ready && f3_enq_valid;
    const bool f3_do_deq = t.f4_ready && q.f3_maybe_full;
    if (rst || t.f3_clear) {
      d.f3_maybe_full = false;
    } else if (f3_do_enq != f3_do_deq) {
      d.f3_maybe_full = f3_do_enq;
    }
    if (f3_do_enq) {
      auto& e = d.f3_ram.at(0);
      e.pc = q.s2_vpc;
      e.data = t.s2_xcpt ? 0ULL : t.ic_resp_data;
      e.mask = fetchMask(q.s2_vpc);
      e.xcpt_pf_if = q.s2_tlb_pf ? 1 : 0;
      e.xcpt_ae_if = q.s2_tlb_ae ? 1 : 0;
      e.ghist = t.f3_enq_ghist;
      e.fsrc = t.s2_fsrc;
      e.tsrc = q.s2_tsrc;
    }

    // RAS & ras_read_idx (frontend.scala:438-443, 476-486, 565-569; ras.scala:30-42)
    const uint8_t ras_ridx = f3_do_enq ? t.f3_enq_ghist.ras_idx : q.ras_read_idx;
    if (rst) {
      d.ras_read_idx = 0;
    } else if (f3_do_enq) {
      d.ras_read_idx = t.f3_enq_ghist.ras_idx;
    }
    bool ras_w_valid = q.f3_maybe_full && t.f4_ready && (t.f3_bundle.cfi_is_call != 0) && (t.f3_bundle.cfi_idx_valid != 0);
    uint8_t ras_w_idx = uint8_t((q.f3_ram[0].ghist.ras_idx + 1u) & (boom_cfg::kNumRasEntries - 1u));
    uint64_t ras_w_addr = (bankAlign(q.f3_ram[0].pc) + (uint64_t(t.f3_bundle.cfi_idx_bits) << 1) +
                           (t.f3_cfi_npc_plus4 ? 4ULL : 2ULL)) & kVAddrMask;
    if (in.ftq__io_ras_update && boom_cfg::kEnableRasTopRepair) {
      ras_w_valid = true;
      ras_w_idx = in.ftq__io_ras_update_idx;
      ras_w_addr = in.ftq__io_ras_update_pc;
    }
    if (ras_w_valid) {
      d.ras.at(ras_w_idx) = ras_w_addr;
    }
    d.ras_read_addr = (ras_w_valid && ras_w_idx == ras_ridx) ? ras_w_addr : q.ras[ras_ridx];

    // F3 BPD resp queue (Queue1_BranchPredictionBundle, pipe=true, flow=true, reset=rst||f3_clear)
    d.f3_bpd_enq_valid_reg = t.f3_ready;
    const bool f3_bpd_enq_valid = q.f3_maybe_full && q.f3_bpd_enq_valid_reg;
    const bool f3_bpd_enq_ready = t.f4_ready || !q.f3_bpd_maybe_full;
    const bool f3_bpd_do_enq = !(!q.f3_bpd_maybe_full && t.f4_ready) && f3_bpd_enq_ready && f3_bpd_enq_valid;
    const bool f3_bpd_do_deq = q.f3_bpd_maybe_full && t.f4_ready;
    if (rst || t.f3_clear) {
      d.f3_bpd_maybe_full = false;
    } else if (f3_bpd_do_enq != f3_bpd_do_deq) {
      d.f3_bpd_maybe_full = f3_bpd_do_enq;
    }
    if (f3_bpd_do_enq) {
      d.f3_bpd_ram.at(0) = load_bpd_f3(in);
    }

    // F3 RVC half-instruction tracking (frontend.scala:449-456, 488-490, 597)
    if (f3_do_deq) {
      d.f3_prev_half = t.f3_bank_prev_half;
    }
    if (rst) {
      d.f3_prev_is_half = false;
    } else {
      bool next_half = q.f3_prev_is_half;
      if (f3_do_deq) next_half = t.f3_bank_prev_is_half;
      if (t.f3_clear) next_half = false;
      if (q.f3_maybe_full && t.f4_ready && t.f3_redirects_any) next_half = false;
      if (!in.io_cpu_sfence_valid && in.io_cpu_redirect_flush) next_half = false;
      d.f3_prev_is_half = next_half;
    }

    // F4 BTB fast-repair queue (Queue2_BranchPredictionUpdate, frontend.scala:502-514)
    const bool btb_enq_valid = f3_do_deq && (t.f3_btb_mispredicts != 0) && boom_cfg::kEnableBTBFastRepair;
    const bool btb_enq_ready = !((q.btb_enq_ptr == q.btb_deq_ptr) && q.btb_maybe_full);
    const bool btb_do_enq = btb_enq_ready && btb_enq_valid;
    if (btb_do_enq) {
      auto& e = d.btb_ram.at(q.btb_enq_ptr);
      e.btb_mispredicts = t.f3_btb_mispredicts;
      e.pc = q.f3_ram[0].pc;
      e.ghist_old_history = q.f3_ram[0].ghist.old_history;
      e.meta_0 = t.f3_bundle.bpd_meta_0;
    }
    if (rst) {
      d.btb_enq_ptr = 0;
      d.btb_deq_ptr = 0;
      d.btb_maybe_full = false;
    } else {
      if (btb_do_enq) d.btb_enq_ptr = q.btb_enq_ptr ^ 1u;
      if (t.btb_do_deq) d.btb_deq_ptr = q.btb_deq_ptr ^ 1u;
      if (btb_do_enq != t.btb_do_deq) d.btb_maybe_full = btb_do_enq;
    }

    // F4 Queue (Queue1_FetchBundle, pipe=true, flow=false, reset=rst||f4_clear)
    const bool f4_do_enq = t.f4_ready && t.f4_enq_valid;
    const bool f4_do_deq = t.f4_deq_ready && q.f4_maybe_full;
    if (rst || t.f4_clear) {
      d.f4_maybe_full = false;
    } else if (f4_do_enq != f4_do_deq) {
      d.f4_maybe_full = f4_do_enq;
    }
    if (f4_do_enq) {
      auto& e = d.f4_ram.at(0);
      e = t.f3_bundle;
      e.fsrc = t.f3_fsrc;
    }

    // FetchBuffer (fetch-buffer.scala:82-171)
    const bool fb_enq_valid = q.f4_maybe_full && (in.ftq__io_enq_ready != 0) && !t.f4_delay;
    const auto& f4d = q.f4_ram[0];
    const uint8_t in_mask = fb_enq_valid ? f4d.mask : 0u;
    const bool fb_do_deq = (in.io_cpu_fetchpacket_ready != 0) && (t.fb_slot_will_hit_tail == 0);
    auto enq_idx = q.fb_tail;
    const uint64_t f4_base_pc = bankAlign(f4d.pc);
    for (int i = 0; i < kFetchWidth; ++i) {
      if (chisel::bit(in_mask, i)) {
        if (t.fb_do_enq && enq_idx) {
          const unsigned j = chisel::lowest_set(enq_idx);
          const uint64_t pc = (f4_base_pc + (uint64_t(i) << 1)) & kVAddrMask;
          const bool is_edge = (i == 0) && (f4d.edge_inst != 0);
          auto& dst = d.fb_ram.at(j);
          dst.edge_inst = is_edge ? 1 : 0;
          dst.debug_pc = is_edge ? ((f4_base_pc - 2ULL) & kVAddrMask) : pc;
          dst.pc_lob = uint8_t((is_edge ? f4_base_pc : pc) & 0x3Fu);
          dst.is_sfb = 0;
          dst.ftq_idx = in.ftq__io_enq_idx;
          dst.inst = f4d.exp_insts[i];
          dst.debug_inst = f4d.insts[i];
          dst.is_rvc = ((f4d.insts[i] & 3u) != 3u) ? 1 : 0;
          dst.taken = (f4d.cfi_idx_valid && f4d.cfi_idx_bits == unsigned(i)) ? 1 : 0;
          dst.xcpt_pf_if = f4d.xcpt_pf_if;
          dst.xcpt_ae_if = f4d.xcpt_ae_if;
          dst.bp_debug_if = 0;
          dst.bp_xcpt_if = 0;
          dst.debug_fsrc = f4d.fsrc;
        }
        enq_idx = rotl1<kFbEntries>(enq_idx);
      }
    }
    if (rst || t.f4_clear) {
      d.fb_head = 1u;
      d.fb_tail = 1u;
      d.fb_maybe_full = false;
    } else {
      bool next_maybe_full = q.fb_maybe_full;
      if (t.fb_do_enq) {
        d.fb_tail = enq_idx;
        if (in_mask != 0u) next_maybe_full = true;
      }
      if (fb_do_deq) {
        d.fb_head = rotl1<kFbRows>(q.fb_head);
        next_maybe_full = false;
      }
      d.fb_maybe_full = next_maybe_full;
    }
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    ph_1(in, q, t, out);
    ph_2(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<BoomFrontend_glue::In, BoomFrontend_glue_In> && std::is_same_v<BoomFrontend_glue::Out, BoomFrontend_glue_Out> && BoomFrontend_glue::kFrameV3, "BoomFrontend_glue: the generated frame was changed");
