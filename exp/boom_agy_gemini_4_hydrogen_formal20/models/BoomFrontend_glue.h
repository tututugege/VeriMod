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
    // Pipeline constants derived from boom_cfg (rule D)
    static constexpr int kVaddrBits = 40;
    static constexpr int kPaddrBits = 32;
    static constexpr int kCoreInstBytes = boom_cfg::kInstBits / 8;
    static constexpr int kFetchBytes = boom_cfg::kFetchWidth * kCoreInstBytes;
    static constexpr int kIcBlockBytes = 64;
    static constexpr int kRefillCycles = kIcBlockBytes / kFetchBytes;
    static constexpr int kTagBits = 20;
    static constexpr int kUntagBits = 12;
    static constexpr int kFbRows = boom_cfg::kNumFetchBufferEntries / boom_cfg::kDecodeWidth;

    struct GlobalHistory {
      uint64_t old_history = 0;
      uint8_t current_saw_branch_not_taken = 0;
      uint8_t new_saw_branch_not_taken = 0;
      uint8_t new_saw_branch_taken = 0;
      uint8_t ras_idx = 0;
    };

    struct BpdPred {
      uint8_t taken = 0;
      uint8_t is_br = 0;
      uint8_t is_jal = 0;
      uint8_t predicted_pc_valid = 0;
      uint64_t predicted_pc_bits = 0;
    };

    struct FrontendResp {
      uint64_t pc = 0;
      uint64_t data = 0;
      uint8_t mask = 0;
      uint8_t xcpt_pf_inst = 0;
      uint8_t xcpt_ae_inst = 0;
      GlobalHistory ghist{};
      uint8_t fsrc = 0;
      uint8_t tsrc = 0;
    };

    struct BpdResp {
      uint64_t pc = 0;
      BpdPred preds[boom_cfg::kFetchWidth]{};
      llmcpp::u128 meta_0 = 0;
    };

    struct FetchBundle {
      uint64_t pc = 0;
      uint8_t edge_inst = 0;
      uint32_t insts[boom_cfg::kFetchWidth]{};
      uint32_t exp_insts[boom_cfg::kFetchWidth]{};
      uint8_t sfbs = 0;
      uint8_t cfi_idx_valid = 0;
      uint8_t cfi_idx_bits = 0;
      uint8_t cfi_type = 0;
      uint8_t cfi_is_call = 0;
      uint8_t cfi_is_ret = 0;
      uint64_t ras_top = 0;
      uint8_t mask = 0;
      uint8_t br_mask = 0;
      GlobalHistory ghist{};
      uint8_t xcpt_pf_if = 0;
      uint8_t xcpt_ae_if = 0;
      llmcpp::u128 bpd_meta_0 = 0;
      uint8_t fsrc = 0;
    };

    struct BtbCorrectionEntry {
      uint8_t btb_mispredicts = 0;
      uint64_t pc = 0;
      uint64_t ghist_old_history = 0;
      llmcpp::u128 meta_0 = 0;
    };

    struct FbUop {
      uint32_t inst = 0;
      uint32_t debug_inst = 0;
      uint64_t debug_pc = 0;
      uint8_t ftq_idx = 0;
      uint8_t pc_lob = 0;
      uint8_t debug_fsrc = 0;
      uint8_t is_rvc = 0;
      uint8_t is_sfb = 0;
      uint8_t edge_inst = 0;
      uint8_t taken = 0;
      uint8_t xcpt_pf_if = 0;
      uint8_t xcpt_ae_if = 0;
      uint8_t bp_debug_if = 0;
      uint8_t bp_xcpt_if = 0;
    };

    struct TagSet {
      uint32_t tags[boom_cfg::kNWays]{};
    };

    template <int W> struct IcDataTag {};

    // BoomFrontend reset pulse register (frontend.scala:381 RegNext(reset))
    uint8_t reset_reg = 0;

    // F1 / S1 registers (frontend.scala:399-413)
    uint64_t s1_vpc = 0;
    uint8_t s1_valid = 0;
    GlobalHistory s1_ghist{};
    uint8_t s1_is_replay = 0;
    uint8_t s1_is_sfence = 0;
    uint8_t s1_tsrc = 0;
    uint8_t tlb_sfence_valid = 0;
    uint8_t tlb_sfence_rs1 = 0;
    uint8_t tlb_sfence_rs2 = 0;
    uint64_t tlb_sfence_addr = 0;
    uint8_t s1_tlb_resp_pf = 0;
    uint8_t s1_tlb_resp_ae = 0;
    uint32_t s1_ppc_reg = 0;

    // F2 / S2 registers (frontend.scala:482-494)
    uint8_t s2_valid = 0;
    uint64_t s2_vpc = 0;
    GlobalHistory s2_ghist{};
    uint32_t s2_ppc = 0;
    uint8_t s2_tsrc = 0;
    uint8_t s2_tlb_resp_pf = 0;
    uint8_t s2_tlb_resp_ae = 0;
    uint8_t s2_tlb_miss = 0;
    uint8_t s2_is_replay_reg = 0;

    // F3 registers (frontend.scala:601-647)
    uint8_t ras_read_idx = 0;
    uint8_t f3_bpd_enq_valid_reg = 0;
    uint16_t f3_prev_half = 0;
    uint8_t f3_prev_is_half = 0;
    uint8_t f3_maybe_full = 0;
    FrontendResp f3_ram{};
    uint8_t f3_bpd_maybe_full = 0;
    BpdResp f3_bpd_ram{};

    // F4 registers (frontend.scala:813-857)
    uint8_t f4_maybe_full = 0;
    FetchBundle f4_ram{};
    uint8_t f4_btb_enq_ptr = 0;
    uint8_t f4_btb_deq_ptr = 0;
    uint8_t f4_btb_maybe_full = 0;
    llmcpp::DArr<BtbCorrectionEntry, 2> f4_btb_ram;

    // BoomRAS (ras.scala:29-39)
    llmcpp::DArr<uint64_t, boom_cfg::kNumRasEntries> ras;
    uint64_t ras_read_addr = 0;

    // FetchBuffer (fetch-buffer.scala:38-46)
    llmcpp::DArr<FbUop, boom_cfg::kNumFetchBufferEntries> fb_ram;
    uint8_t fb_head = 0;
    uint16_t fb_tail = 0;
    uint8_t fb_maybe_full = 0;

    // ICache (icache.scala:105-260)
    uint8_t ic_s1_valid = 0;
    uint8_t ic_s2_valid = 0;
    uint8_t ic_s2_hit = 0;
    uint8_t ic_s2_tag_hit = 0;
    uint8_t ic_invalidated = 0;
    uint8_t ic_refill_valid = 0;
    uint8_t ic_s2_miss_reg = 0;
    uint32_t ic_refill_paddr = 0;
    uint16_t ic_r_counter = 0;
    uint16_t ic_lfsr = 0;
    llmcpp::DArr<uint64_t, boom_cfg::kNWays> ic_vb;
    llmcpp::DArr<TagSet, boom_cfg::kNSets> ic_tag_array;
    TagSet ic_tag_rdata{};
    llmcpp::Sram<uint64_t, boom_cfg::kNSets * kRefillCycles, 1, IcDataTag<0>> ic_data_0;
    llmcpp::Sram<uint64_t, boom_cfg::kNSets * kRefillCycles, 1, IcDataTag<1>> ic_data_1;
    llmcpp::Sram<uint64_t, boom_cfg::kNSets * kRefillCycles, 1, IcDataTag<2>> ic_data_2;
    llmcpp::Sram<uint64_t, boom_cfg::kNSets * kRefillCycles, 1, IcDataTag<3>> ic_data_3;
    uint16_t ic_data_raddr = 0;
    uint8_t ic_data_ren = 0;
    llmcpp::DArr<uint64_t, boom_cfg::kNWays> ic_s2_dout;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    // State-derived wires (computed in ph_state)
    uint8_t s2_is_replay = 0;
    uint8_t s2_xcpt = 0;
    uint8_t ic_s2_miss = 0;
    uint8_t ic_a_valid = 0;
    uint8_t ic_resp_valid = 0;
    uint64_t ic_resp_data = 0;
    uint8_t fb_enq_ready = 0;
    uint8_t fb_deq_valids = 0;
    uint8_t fb_deq_valid = 0;

    // Phase 0 combinational values (F1/F2/F3 prediction & decode, BTB arbiter)
    uint8_t f1_do_redirect = 0;
    uint64_t f1_predicted_target = 0;
    Q::GlobalHistory f1_predicted_ghist{};
    uint64_t f2_predicted_target = 0;
    Q::GlobalHistory f2_predicted_ghist{};
    uint8_t f2_correct_f1_ghist = 0;

    uint8_t f3_bpd_deq_pc_match = 0;
    Q::FetchBundle f3_bundle{};
    uint8_t f3_cfi_npc_plus4 = 0;
    uint8_t f3_btb_mispredicts = 0;
    uint8_t f3_end_half_valid = 0;
    uint16_t f3_end_half_bits = 0;
    uint64_t f3_predicted_target = 0;
    Q::GlobalHistory f3_predicted_ghist{};
    uint8_t f3_correct_f1_ghist = 0;
    uint8_t f3_correct_f2_ghist = 0;
    uint8_t f4_btb_deq_valid = 0;

    // Phase 1 combinational values (pipeline control, F0 valid/ghist)
    uint8_t f4_clear = 0;
    uint8_t f4_delay = 0;
    uint8_t f4_ready = 0;
    uint8_t f3_enq_ready = 0;
    uint8_t f3_bpd_enq_valid = 0;
    uint8_t f3_bpd_enq_ready = 0;
    uint8_t f3_deq_fire = 0;
    uint8_t f3_match_s2 = 0;
    uint8_t f3_match_s1 = 0;
    uint8_t f3_mismatch = 0;
    uint8_t f3_redirects_earlier = 0;
    uint8_t f2_stall = 0;
    uint8_t f2_mismatch = 0;
    uint8_t f2_redirects_earlier = 0;
    uint8_t f2_clear = 0;
    uint8_t f1_clear = 0;
    uint8_t s1_tlb_miss = 0;
    uint8_t s1_tlb_resp_pf = 0;
    uint8_t s1_tlb_resp_ae = 0;
    uint32_t s1_ppc = 0;
    uint8_t ic_refill_fire = 0;
    uint8_t reset_pulse = 0;

    uint8_t s0_valid = 0;
    Q::GlobalHistory s0_ghist{};
    uint8_t s0_tsrc = 0;
    uint8_t s0_is_replay = 0;
    uint8_t s0_is_sfence = 0;

    // Phase 2 combinational values (F0 PC)
    uint64_t s0_vpc = 0;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    //   ph_state: ICache A-channel request, FTQ enq bits, FetchBuffer deq bits/valid, TLB req vaddr & sfence
    //   ph_0: FetchBuffer uop valids, BPD update arbiter, F1/F2/F3 prediction & instruction decode
    //   ph_1: F1/F2/F3/F5 pipeline control, TLB/ICache/FTQ/BPD control outputs, F0 valid & ghist
    //   ph_2: F0 PC (s0_vpc) including late io_cpu_redirect_pc
    //   ph_next: pipeline registers, queues, RAS, FetchBuffer, ICache tag/data/LFSR
    //   ph_state: ICache A-channel request, FTQ enq bits, FetchBuffer deq bits/valid, TLB req vaddr & sfence
    //   ph_0: FetchBuffer uop valids, BPD update arbiter, F1/F2/F3 prediction & instruction decode
    //   ph_1: F1/F2/F3/F5 pipeline control, TLB/ICache/FTQ/BPD control outputs, F0 valid & ghist
    //   ph_2: F0 PC (s0_vpc) including late io_cpu_redirect_pc
    //   ph_next: pipeline registers, queues, RAS, FetchBuffer, ICache tag/data/LFSR
    // Models BoomFrontend_glue (BoomFrontendModule + ICache + BoomRAS + FetchBuffer + BranchDecode + RVCExpander + Queues + Arbiter):
    //   ph_state: ICache A-channel request, FTQ enq bits, FetchBuffer deq bits/valid, TLB req vaddr & sfence
    //   ph_0: FetchBuffer uop valids, BPD update arbiter, F1/F2/F3 prediction & instruction decode
    //   ph_1: F1/F2/F3/F5 pipeline control, TLB/ICache/FTQ/BPD control outputs, F0 valid & ghist
    //   ph_2: F0 PC (s0_vpc) including late io_cpu_redirect_pc
    //   ph_next: pipeline registers, queues, RAS, FetchBuffer, ICache tag/data/LFSR

    static constexpr uint64_t kVaddrMask = chisel::low_mask(Q::kVaddrBits);
    static constexpr uint64_t kResetVector = 0x10000ULL;

    // frontend.scala:147-187 HasBoomFrontendParameters (nBanks == 1)
    LLMCPP_HELPER uint64_t bank_align(uint64_t addr) {
      return addr & ~uint64_t(Q::kFetchBytes - 1);
    }
    LLMCPP_HELPER uint64_t next_fetch(uint64_t addr) {
      return (bank_align(addr) + uint64_t(Q::kFetchBytes)) & kVaddrMask;
    }
    LLMCPP_HELPER uint8_t fetch_mask(uint64_t addr) {
      unsigned idx = (addr >> 1) & unsigned(boom_cfg::kFetchWidth - 1);
      return uint8_t((chisel::low_mask(boom_cfg::kFetchWidth) << idx) & chisel::low_mask(boom_cfg::kFetchWidth));
    }

    // frontend.scala:69-125 GlobalHistory (nBanks == 1)
    LLMCPP_HELPER bool ghist_eq(const Q::GlobalHistory& a, const Q::GlobalHistory& b) {
      return (a.old_history == b.old_history) &&
             (a.new_saw_branch_not_taken == b.new_saw_branch_not_taken) &&
             (a.new_saw_branch_taken == b.new_saw_branch_taken);
    }
    LLMCPP_HELPER Q::GlobalHistory ghist_update(
        const Q::GlobalHistory& cur, uint8_t branches, bool cfi_taken, bool cfi_is_br,
        uint8_t cfi_idx, bool cfi_valid, bool cfi_is_call, bool cfi_is_ret) {
      uint8_t idx = cfi_idx & uint8_t(boom_cfg::kFetchWidth - 1);
      uint8_t oh = uint8_t(chisel::UIntToOH<boom_cfg::kFetchWidth>(idx));
      uint8_t lower_mask = uint8_t((oh | (oh - 1u)) & chisel::low_mask(boom_cfg::kFetchWidth));
      uint8_t not_taken_mask = cfi_valid ? uint8_t(lower_mask & ~((cfi_is_br && cfi_taken) ? oh : 0u))
                                         : uint8_t(chisel::low_mask(boom_cfg::kFetchWidth));
      uint8_t not_taken_branches = branches & not_taken_mask;
      bool saw_not_taken = (not_taken_branches != 0) || cur.current_saw_branch_not_taken;

      Q::GlobalHistory nh{};
      nh.current_saw_branch_not_taken = 0;
      nh.new_saw_branch_not_taken = 0;
      nh.new_saw_branch_taken = 0;
      if (cfi_is_br && cfi_taken && cfi_valid) {
        nh.old_history = (cur.old_history << 1) | 1ULL;
      } else if (saw_not_taken) {
        nh.old_history = cur.old_history << 1;
      } else {
        nh.old_history = cur.old_history;
      }
      uint8_t ras_mask = uint8_t(boom_cfg::kNumRasEntries - 1);
      if (cfi_valid && cfi_is_call) {
        nh.ras_idx = (cur.ras_idx + 1u) & ras_mask;
      } else if (cfi_valid && cfi_is_ret) {
        nh.ras_idx = (cur.ras_idx - 1u) & ras_mask;
      } else {
        nh.ras_idx = cur.ras_idx;
      }
      return nh;
    }

    // RVC.scala:19-169 RVCDecoder (xLen=64, fLen=64, useAddiForMv=false)
    LLMCPP_HELPER uint32_t expand_rvc(uint32_t inst) {
      if ((inst & 3u) == 3u) return inst;
      uint32_t x = inst & 0xFFFFu;
      uint32_t op = x & 3u;
      uint32_t f3 = (x >> 13) & 7u;
      uint32_t rs1p = 8u | ((x >> 7) & 7u);
      uint32_t rs2p = 8u | ((x >> 2) & 7u);
      uint32_t rs2 = (x >> 2) & 0x1Fu;
      uint32_t rd = (x >> 7) & 0x1Fu;
      uint32_t x12 = (x >> 12) & 1u;

      if (op == 0u) {
        uint32_t lwImm = (((x >> 5) & 1u) << 6) | (((x >> 10) & 7u) << 3) | (((x >> 6) & 1u) << 2);
        uint32_t ldImm = (((x >> 5) & 3u) << 6) | (((x >> 10) & 7u) << 3);
        switch (f3) {
          case 0u: {
            uint32_t imm = (((x >> 7) & 0xFu) << 6) | (((x >> 11) & 3u) << 4) | (((x >> 5) & 1u) << 3) | (((x >> 6) & 1u) << 2);
            uint32_t opc = ((x >> 5) & 0xFFu) ? 0x13u : 0x1Fu;
            return (imm << 20) | (2u << 15) | (0u << 12) | (rs2p << 7) | opc;
          }
          case 1u: return (ldImm << 20) | (rs1p << 15) | (3u << 12) | (rs2p << 7) | 0x07u;
          case 2u: return (lwImm << 20) | (rs1p << 15) | (2u << 12) | (rs2p << 7) | 0x03u;
          case 3u: return (ldImm << 20) | (rs1p << 15) | (3u << 12) | (rs2p << 7) | 0x03u;
          case 4u: return ((lwImm >> 5) << 25) | (rs2p << 20) | (rs1p << 15) | (2u << 12) | ((lwImm & 0x1Fu) << 7) | 0x3Fu;
          case 5u: return ((ldImm >> 5) << 25) | (rs2p << 20) | (rs1p << 15) | (3u << 12) | ((ldImm & 0x1Fu) << 7) | 0x27u;
          case 6u: return ((lwImm >> 5) << 25) | (rs2p << 20) | (rs1p << 15) | (2u << 12) | ((lwImm & 0x1Fu) << 7) | 0x23u;
          default: return ((ldImm >> 5) << 25) | (rs2p << 20) | (rs1p << 15) | (3u << 12) | ((ldImm & 0x1Fu) << 7) | 0x23u;
        }
      } else if (op == 1u) {
        uint32_t addiImm = ((x12 ? 0x7Fu : 0u) << 5) | ((x >> 2) & 0x1Fu);
        switch (f3) {
          case 0u: return (addiImm << 20) | (rd << 15) | (0u << 12) | (rd << 7) | 0x13u;
          case 1u: return (addiImm << 20) | (rd << 15) | (0u << 12) | (rd << 7) | (rd ? 0x1Bu : 0x1Fu);
          case 2u: return (addiImm << 20) | (0u << 15) | (0u << 12) | (rd << 7) | 0x13u;
          case 3u: {
            if (rd == 0u || rd == 2u) {
              uint32_t imm16 = ((x12 ? 0x7u : 0u) << 9) | (((x >> 3) & 3u) << 7) | (((x >> 5) & 1u) << 6) | (((x >> 2) & 1u) << 5) | (((x >> 6) & 1u) << 4);
              uint32_t opc = addiImm ? 0x13u : 0x1Fu;
              return (imm16 << 20) | (rd << 15) | (0u << 12) | (rd << 7) | opc;
            }
            uint32_t luiHi = ((x12 ? 0x7FFFu : 0u) << 5) | ((x >> 2) & 0x1Fu);
            uint32_t opc = addiImm ? 0x37u : 0x3Fu;
            return (luiHi << 12) | (rd << 7) | opc;
          }
          case 4u: {
            uint32_t shamt = (x12 << 5) | ((x >> 2) & 0x1Fu);
            uint32_t subf = (x >> 10) & 3u;
            if (subf == 0u) return (shamt << 20) | (rs1p << 15) | (5u << 12) | (rs1p << 7) | 0x13u;
            if (subf == 1u) return (shamt << 20) | (rs1p << 15) | (5u << 12) | (rs1p << 7) | 0x13u | (1u << 30);
            if (subf == 2u) return (addiImm << 20) | (rs1p << 15) | (7u << 12) | (rs1p << 7) | 0x13u;
            static constexpr uint8_t kFunct[8] = {0u, 4u, 6u, 7u, 0u, 0u, 2u, 3u};
            uint32_t ridx = (x12 << 2) | ((x >> 5) & 3u);
            uint32_t sub_bit = (((x >> 5) & 3u) == 0u) ? (1u << 30) : 0u;
            uint32_t opc = x12 ? 0x3Bu : 0x33u;
            return (rs2p << 20) | (rs1p << 15) | (uint32_t(kFunct[ridx]) << 12) | (rs1p << 7) | opc | sub_bit;
          }
          case 5u: {
            uint32_t j_20 = x12;
            uint32_t j_10_1 = (((x >> 8) & 1u) << 9) | (((x >> 9) & 3u) << 7) | (((x >> 6) & 1u) << 6) | (((x >> 7) & 1u) << 5) | (((x >> 2) & 1u) << 4) | (((x >> 11) & 1u) << 3) | ((x >> 3) & 7u);
            uint32_t j_11 = x12;
            uint32_t j_19_12 = x12 ? 0xFFu : 0u;
            return (j_20 << 31) | (j_10_1 << 21) | (j_11 << 20) | (j_19_12 << 12) | 0x6Fu;
          }
          default: {
            uint32_t b_12 = x12;
            uint32_t b_10_5 = ((x12 ? 0x7u : 0u) << 3) | (((x >> 5) & 3u) << 1) | ((x >> 2) & 1u);
            uint32_t b_4_1 = (((x >> 10) & 3u) << 2) | ((x >> 3) & 3u);
            uint32_t b_11 = x12;
            uint32_t fn = (f3 == 7u) ? 1u : 0u;
            return (b_12 << 31) | (b_10_5 << 25) | (rs1p << 15) | (fn << 12) | (b_4_1 << 8) | (b_11 << 7) | 0x63u;
          }
        }
      } else {
        uint32_t load_opc = rd ? 0x03u : 0x1Fu;
        uint32_t lwspImm = (((x >> 2) & 3u) << 6) | (x12 << 5) | (((x >> 4) & 7u) << 2);
        uint32_t ldspImm = (((x >> 2) & 7u) << 6) | (x12 << 5) | (((x >> 5) & 3u) << 3);
        uint32_t swspImm = (((x >> 7) & 3u) << 6) | (((x >> 9) & 0xFu) << 2);
        uint32_t sdspImm = (((x >> 7) & 7u) << 6) | (((x >> 10) & 7u) << 3);
        switch (f3) {
          case 0u: {
            uint32_t shamt = (x12 << 5) | rs2;
            return (shamt << 20) | (rd << 15) | (1u << 12) | (rd << 7) | 0x13u;
          }
          case 1u: return (ldspImm << 20) | (2u << 15) | (3u << 12) | (rd << 7) | 0x07u;
          case 2u: return (lwspImm << 20) | (2u << 15) | (2u << 12) | (rd << 7) | load_opc;
          case 3u: return (ldspImm << 20) | (2u << 15) | (3u << 12) | (rd << 7) | load_opc;
          case 4u: {
            if (!x12) {
              if (rs2) return (rs2 << 20) | (0u << 15) | (0u << 12) | (rd << 7) | 0x33u;
              return (rd << 15) | (rd ? 0x67u : 0x1Fu);
            }
            if (rs2) return (rs2 << 20) | (rd << 15) | (0u << 12) | (rd << 7) | 0x33u;
            if (rd) return (rd << 15) | (1u << 7) | 0x67u;
            return (1u << 20) | 0x73u;
          }
          case 5u: return ((sdspImm >> 5) << 25) | (rs2 << 20) | (2u << 15) | (3u << 12) | ((sdspImm & 0x1Fu) << 7) | 0x27u;
          case 6u: return ((swspImm >> 5) << 25) | (rs2 << 20) | (2u << 15) | (2u << 12) | ((swspImm & 0x1Fu) << 7) | 0x23u;
          default: return ((sdspImm >> 5) << 25) | (rs2 << 20) | (2u << 15) | (3u << 12) | ((sdspImm & 0x1Fu) << 7) | 0x23u;
        }
      }
    }

    struct BranchDecodeOut {
      uint8_t is_ret = 0;
      uint8_t is_call = 0;
      uint64_t target = 0;
      uint8_t cfi_type = 0;
      uint8_t sfb_offset_valid = 0;
      uint8_t sfb_offset_bits = 0;
    };

    // decode.scala:423-513 BranchDecode
    LLMCPP_HELPER BranchDecodeOut branch_decode(uint32_t inst, uint64_t pc) {
      uint32_t opc = inst & 0x7Fu;
      uint32_t f3 = (inst >> 12) & 7u;
      bool is_jal = (opc == 0x6Fu);
      bool is_jalr = (opc == 0x67u) && (f3 == 0u);
      bool is_br = (opc == 0x63u) && (f3 != 2u) && (f3 != 3u);

      uint32_t rd = (inst >> boom::RD_LSB) & 0x1Fu;
      uint32_t rs1 = (inst >> boom::RS1_LSB) & 0x1Fu;

      BranchDecodeOut out{};
      out.is_call = (is_jal || is_jalr) && (rd == boom::RA);
      out.is_ret = is_jalr && ((rs1 & 0x1Bu) == 1u) && (rd == boom::X0);

      uint64_t br_imm = (((inst >> 31) & 1u) ? ~0xFFFULL : 0ULL) |
                        (uint64_t((inst >> 7) & 1u) << 11) |
                        (uint64_t((inst >> 25) & 0x3Fu) << 5) |
                        (uint64_t((inst >> 8) & 0xFu) << 1);
      uint64_t jal_imm = (((inst >> 31) & 1u) ? ~0xFFFFFULL : 0ULL) |
                         (uint64_t((inst >> 12) & 0xFFu) << 12) |
                         (uint64_t((inst >> 20) & 1u) << 11) |
                         (uint64_t((inst >> 21) & 0x3FFu) << 1);
      out.target = (pc + (is_br ? br_imm : jal_imm)) & (kVaddrMask & ~1ULL);

      if (is_jalr) out.cfi_type = boom::CFI_JALR;
      else if (is_jal) out.cfi_type = boom::CFI_JAL;
      else if (is_br) out.cfi_type = boom::CFI_BR;
      else out.cfi_type = boom::CFI_X;

      uint32_t br_off = (((inst >> 7) & 1u) << 11) |
                        (((inst >> 25) & 0x3Fu) << 5) |
                        (((inst >> 8) & 0xFu) << 1);
      out.sfb_offset_bits = uint8_t(br_off & uint32_t(Q::kIcBlockBytes - 1));
      out.sfb_offset_valid = is_br && (((inst >> 31) & 1u) == 0u) && (br_off != 0u) && ((br_off >> 6) == 0u);
      return out;
    }

    // Load BPD prediction vector for F1/F2/F3
    template <int Stage, class In>
    LLMCPP_HELPER void load_bpd_preds(const In& in, Q::BpdPred (&preds)[boom_cfg::kFetchWidth]) {
      if constexpr (Stage == 1) {
        boom::MicroOp u0{}, u1{}, u2{}, u3{};
        BoomFrontend_glue_io::load_bpd__io_resp_f1_preds_0(in, u0);
        BoomFrontend_glue_io::load_bpd__io_resp_f1_preds_1(in, u1);
        BoomFrontend_glue_io::load_bpd__io_resp_f1_preds_2(in, u2);
        BoomFrontend_glue_io::load_bpd__io_resp_f1_preds_3(in, u3);
        preds[0] = {u0.taken, u0.is_br, u0.is_jal, in.bpd__io_resp_f1_preds_0_predicted_pc_valid, in.bpd__io_resp_f1_preds_0_predicted_pc_bits};
        preds[1] = {u1.taken, u1.is_br, u1.is_jal, in.bpd__io_resp_f1_preds_1_predicted_pc_valid, in.bpd__io_resp_f1_preds_1_predicted_pc_bits};
        preds[2] = {u2.taken, u2.is_br, u2.is_jal, in.bpd__io_resp_f1_preds_2_predicted_pc_valid, in.bpd__io_resp_f1_preds_2_predicted_pc_bits};
        preds[3] = {u3.taken, u3.is_br, u3.is_jal, in.bpd__io_resp_f1_preds_3_predicted_pc_valid, in.bpd__io_resp_f1_preds_3_predicted_pc_bits};
      } else if constexpr (Stage == 2) {
        boom::MicroOp u0{}, u1{}, u2{}, u3{};
        BoomFrontend_glue_io::load_bpd__io_resp_f2_preds_0(in, u0);
        BoomFrontend_glue_io::load_bpd__io_resp_f2_preds_1(in, u1);
        BoomFrontend_glue_io::load_bpd__io_resp_f2_preds_2(in, u2);
        BoomFrontend_glue_io::load_bpd__io_resp_f2_preds_3(in, u3);
        preds[0] = {u0.taken, u0.is_br, u0.is_jal, in.bpd__io_resp_f2_preds_0_predicted_pc_valid, in.bpd__io_resp_f2_preds_0_predicted_pc_bits};
        preds[1] = {u1.taken, u1.is_br, u1.is_jal, in.bpd__io_resp_f2_preds_1_predicted_pc_valid, in.bpd__io_resp_f2_preds_1_predicted_pc_bits};
        preds[2] = {u2.taken, u2.is_br, u2.is_jal, in.bpd__io_resp_f2_preds_2_predicted_pc_valid, in.bpd__io_resp_f2_preds_2_predicted_pc_bits};
        preds[3] = {u3.taken, u3.is_br, u3.is_jal, in.bpd__io_resp_f2_preds_3_predicted_pc_valid, in.bpd__io_resp_f2_preds_3_predicted_pc_bits};
      } else {
        boom::MicroOp u0{}, u1{}, u2{}, u3{};
        BoomFrontend_glue_io::load_bpd__io_resp_f3_preds_0(in, u0);
        BoomFrontend_glue_io::load_bpd__io_resp_f3_preds_1(in, u1);
        BoomFrontend_glue_io::load_bpd__io_resp_f3_preds_2(in, u2);
        BoomFrontend_glue_io::load_bpd__io_resp_f3_preds_3(in, u3);
        preds[0] = {u0.taken, u0.is_br, u0.is_jal, in.bpd__io_resp_f3_preds_0_predicted_pc_valid, in.bpd__io_resp_f3_preds_0_predicted_pc_bits};
        preds[1] = {u1.taken, u1.is_br, u1.is_jal, in.bpd__io_resp_f3_preds_1_predicted_pc_valid, in.bpd__io_resp_f3_preds_1_predicted_pc_bits};
        preds[2] = {u2.taken, u2.is_br, u2.is_jal, in.bpd__io_resp_f3_preds_2_predicted_pc_valid, in.bpd__io_resp_f3_preds_2_predicted_pc_bits};
        preds[3] = {u3.taken, u3.is_br, u3.is_jal, in.bpd__io_resp_f3_preds_3_predicted_pc_valid, in.bpd__io_resp_f3_preds_3_predicted_pc_bits};
      }
    }

    // frontend.scala:440-467 & 500-520 F1/F2 BPD target & ghist prediction
    LLMCPP_HELPER void eval_early_bpd(
        bool stage_valid, uint64_t stage_vpc, const Q::GlobalHistory& stage_ghist,
        const Q::BpdPred (&preds)[boom_cfg::kFetchWidth],
        uint8_t& out_do_redirect, uint64_t& out_target, Q::GlobalHistory& out_ghist) {
      uint8_t mask = fetch_mask(stage_vpc);
      uint8_t redirects = 0;
      uint8_t br_mask = 0;
      for (unsigned i = 0; i < unsigned(boom_cfg::kFetchWidth); ++i) {
        bool mi = ((mask >> i) & 1u) != 0;
        if (mi && preds[i].is_br && preds[i].predicted_pc_valid) {
          br_mask |= uint8_t(1u << i);
        }
        if (stage_valid && mi && preds[i].predicted_pc_valid &&
            (preds[i].is_jal || (preds[i].is_br && preds[i].taken))) {
          redirects |= uint8_t(1u << i);
        }
      }
      uint8_t r_idx = uint8_t(chisel::PriorityEncoder<boom_cfg::kFetchWidth>(redirects));
      bool do_redir = (redirects != 0) && boom_cfg::kEnableBranchPrediction;
      out_do_redirect = do_redir ? 1u : 0u;
      out_target = do_redir ? preds[r_idx].predicted_pc_bits : next_fetch(stage_vpc);
      out_ghist = ghist_update(
          stage_ghist, br_mask, preds[r_idx].taken && do_redir, preds[r_idx].is_br != 0,
          r_idx, do_redir, false, false);
    }

    LLMCPP_HELPER boom::MicroOp to_boom_uop(const Q::FbUop& e) {
      boom::MicroOp u{};
      u.inst = e.inst;
      u.debug_inst = e.debug_inst;
      u.is_rvc = e.is_rvc;
      u.debug_pc = e.debug_pc;
      u.is_sfb = e.is_sfb;
      u.ftq_idx = e.ftq_idx;
      u.edge_inst = e.edge_inst;
      u.pc_lob = e.pc_lob;
      u.taken = e.taken;
      u.xcpt_pf_if = e.xcpt_pf_if;
      u.xcpt_ae_if = e.xcpt_ae_if;
      u.bp_debug_if = e.bp_debug_if;
      u.bp_xcpt_if = e.bp_xcpt_if;
      u.debug_fsrc = e.debug_fsrc;
      return u;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 51 outputs:
    //   auto_icache_master_out_a_bits_address auto_icache_master_out_a_valid ftq__io_enq_bits_bpd_meta_0
    //   ftq__io_enq_bits_br_mask ftq__io_enq_bits_cfi_idx_bits ftq__io_enq_bits_cfi_idx_valid
    //   ftq__io_enq_bits_cfi_is_call ftq__io_enq_bits_cfi_is_ret ftq__io_enq_bits_cfi_type
    //   ftq__io_enq_bits_ghist_current_saw_branch_not_taken ftq__io_enq_bits_ghist_new_saw_branch_not_taken
    //   ftq__io_enq_bits_ghist_new_saw_branch_taken ftq__io_enq_bits_ghist_old_history
    //   ftq__io_enq_bits_ghist_ras_idx ftq__io_enq_bits_mask ftq__io_enq_bits_pc ftq__io_enq_bits_ras_top
    //   io_cpu_fetchpacket_bits_uops_0_bits_bp_debug_if io_cpu_fetchpacket_bits_uops_0_bits_bp_xcpt_if
    //   io_cpu_fetchpacket_bits_uops_0_bits_debug_fsrc io_cpu_fetchpacket_bits_uops_0_bits_debug_inst
    //   io_cpu_fetchpacket_bits_uops_0_bits_debug_pc io_cpu_fetchpacket_bits_uops_0_bits_edge_inst
    //   io_cpu_fetchpacket_bits_uops_0_bits_ftq_idx io_cpu_fetchpacket_bits_uops_0_bits_inst
    //   io_cpu_fetchpacket_bits_uops_0_bits_is_rvc io_cpu_fetchpacket_bits_uops_0_bits_is_sfb
    //   io_cpu_fetchpacket_bits_uops_0_bits_pc_lob io_cpu_fetchpacket_bits_uops_0_bits_taken
    //   io_cpu_fetchpacket_bits_uops_0_bits_xcpt_ae_if io_cpu_fetchpacket_bits_uops_0_bits_xcpt_pf_if
    //   io_cpu_fetchpacket_bits_uops_1_bits_bp_debug_if io_cpu_fetchpacket_bits_uops_1_bits_bp_xcpt_if
    //   io_cpu_fetchpacket_bits_uops_1_bits_debug_fsrc io_cpu_fetchpacket_bits_uops_1_bits_debug_inst
    //   io_cpu_fetchpacket_bits_uops_1_bits_debug_pc io_cpu_fetchpacket_bits_uops_1_bits_edge_inst
    //   io_cpu_fetchpacket_bits_uops_1_bits_ftq_idx io_cpu_fetchpacket_bits_uops_1_bits_inst
    //   io_cpu_fetchpacket_bits_uops_1_bits_is_rvc io_cpu_fetchpacket_bits_uops_1_bits_is_sfb
    //   io_cpu_fetchpacket_bits_uops_1_bits_pc_lob io_cpu_fetchpacket_bits_uops_1_bits_taken
    //   io_cpu_fetchpacket_bits_uops_1_bits_xcpt_ae_if io_cpu_fetchpacket_bits_uops_1_bits_xcpt_pf_if
    //   io_cpu_fetchpacket_valid tlb__io_req_bits_vaddr tlb__io_sfence_bits_addr tlb__io_sfence_bits_rs1
    //   tlb__io_sfence_bits_rs2 tlb__io_sfence_valid
    // F2 exception & ICache miss/resp (frontend.scala:495, icache.scala:147,258)
    t.s2_is_replay = (q.s2_is_replay_reg && q.s2_valid) ? 1u : 0u;
    t.s2_xcpt = (q.s2_valid && (q.s2_tlb_resp_ae || q.s2_tlb_resp_pf) && !t.s2_is_replay) ? 1u : 0u;
    t.ic_s2_miss = (q.ic_s2_valid && !q.ic_s2_hit && !q.ic_s2_miss_reg) ? 1u : 0u;
    t.ic_a_valid = (t.ic_s2_miss && !q.ic_refill_valid && !t.s2_xcpt) ? 1u : 0u;
    t.ic_resp_valid = (q.ic_s2_valid && q.ic_s2_hit) ? 1u : 0u;
    t.ic_resp_data = ((q.ic_s2_tag_hit & 1u) ? q.ic_s2_dout[0] : 0ULL) |
                     ((q.ic_s2_tag_hit & 2u) ? q.ic_s2_dout[1] : 0ULL) |
                     ((q.ic_s2_tag_hit & 4u) ? q.ic_s2_dout[2] : 0ULL) |
                     ((q.ic_s2_tag_hit & 8u) ? q.ic_s2_dout[3] : 0ULL);

    out.auto_icache_master_out_a_bits_address = q.ic_refill_paddr & ~uint32_t(Q::kIcBlockBytes - 1);
    out.auto_icache_master_out_a_valid = t.ic_a_valid;

    // FTQ enq bits from F4 queue (frontend.scala:832)
    out.ftq__io_enq_bits_bpd_meta_0 = q.f4_ram.bpd_meta_0;
    out.ftq__io_enq_bits_br_mask = q.f4_ram.br_mask;
    out.ftq__io_enq_bits_cfi_idx_bits = q.f4_ram.cfi_idx_bits;
    out.ftq__io_enq_bits_cfi_idx_valid = q.f4_ram.cfi_idx_valid;
    out.ftq__io_enq_bits_cfi_is_call = q.f4_ram.cfi_is_call;
    out.ftq__io_enq_bits_cfi_is_ret = q.f4_ram.cfi_is_ret;
    out.ftq__io_enq_bits_cfi_type = q.f4_ram.cfi_type;
    out.ftq__io_enq_bits_ghist_current_saw_branch_not_taken = q.f4_ram.ghist.current_saw_branch_not_taken;
    out.ftq__io_enq_bits_ghist_new_saw_branch_not_taken = q.f4_ram.ghist.new_saw_branch_not_taken;
    out.ftq__io_enq_bits_ghist_new_saw_branch_taken = q.f4_ram.ghist.new_saw_branch_taken;
    out.ftq__io_enq_bits_ghist_old_history = q.f4_ram.ghist.old_history;
    out.ftq__io_enq_bits_ghist_ras_idx = q.f4_ram.ghist.ras_idx;
    out.ftq__io_enq_bits_mask = q.f4_ram.mask;
    out.ftq__io_enq_bits_pc = q.f4_ram.pc;
    out.ftq__io_enq_bits_ras_top = q.f4_ram.ras_top;

    // FetchBuffer dequeue & readiness (fetch-buffer.scala:50-55, 118-130)
    bool at_head = false;
    bool might_hit_head = false;
    uint8_t hit_tail_mask = 0;
    unsigned head_entry = 0;
    for (unsigned r = 0; r < unsigned(Q::kFbRows); ++r) {
      if ((q.fb_head >> r) & 1u) {
        unsigned base = r * unsigned(boom_cfg::kDecodeWidth);
        head_entry = base;
        if ((q.fb_tail >> base) & 1u) at_head = true;
        for (unsigned s = 0; s < unsigned(boom_cfg::kDecodeWidth); ++s) {
          if (((q.fb_tail >> (base + s)) & 1u) && (!q.fb_maybe_full || s != 0u)) {
            hit_tail_mask |= uint8_t(1u << s);
          }
        }
        for (unsigned k = 1u; k < unsigned(boom_cfg::kFetchWidth); ++k) {
          unsigned prev_pos = (base + unsigned(boom_cfg::kNumFetchBufferEntries) - k) % unsigned(boom_cfg::kNumFetchBufferEntries);
          if ((q.fb_tail >> prev_pos) & 1u) might_hit_head = true;
        }
      }
    }
    t.fb_enq_ready = (!(at_head && q.fb_maybe_full) && !might_hit_head) ? 1u : 0u;

    uint8_t upper_mask = 0;
    for (unsigned s = 0; s < unsigned(boom_cfg::kDecodeWidth); ++s) {
      if (hit_tail_mask & chisel::low_mask(int(s + 1u))) upper_mask |= uint8_t(1u << s);
    }
    t.fb_deq_valids = uint8_t((~upper_mask) & chisel::low_mask(boom_cfg::kDecodeWidth));
    t.fb_deq_valid = (t.fb_deq_valids != 0u) ? 1u : 0u;

    out.io_cpu_fetchpacket_valid = t.fb_deq_valid;
    if (q.fb_head) {
      BoomFrontend_glue_io::store_io_cpu_fetchpacket_bits_uops_0_bits(out, to_boom_uop(q.fb_ram[head_entry + 0u]));
      BoomFrontend_glue_io::store_io_cpu_fetchpacket_bits_uops_1_bits(out, to_boom_uop(q.fb_ram[head_entry + 1u]));
    } else {
      boom::MicroOp zero_uop{};
      BoomFrontend_glue_io::store_io_cpu_fetchpacket_bits_uops_0_bits(out, zero_uop);
      BoomFrontend_glue_io::store_io_cpu_fetchpacket_bits_uops_1_bits(out, zero_uop);
    }

    // TLB request address & registered sfence (frontend.scala:405-413)
    out.tlb__io_req_bits_vaddr = q.s1_vpc;
    out.tlb__io_sfence_valid = q.tlb_sfence_valid;
    out.tlb__io_sfence_bits_rs1 = q.tlb_sfence_rs1;
    out.tlb__io_sfence_bits_rs2 = q.tlb_sfence_rs2;
    out.tlb__io_sfence_bits_addr = q.tlb_sfence_addr;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 17 outputs:
    //   bpd__io_update_bits_br_mask bpd__io_update_bits_btb_mispredicts bpd__io_update_bits_cfi_idx_bits
    //   bpd__io_update_bits_cfi_idx_valid bpd__io_update_bits_cfi_is_br bpd__io_update_bits_cfi_is_jal
    //   bpd__io_update_bits_cfi_mispredicted bpd__io_update_bits_cfi_taken bpd__io_update_bits_ghist_old_history
    //   bpd__io_update_bits_is_mispredict_update bpd__io_update_bits_is_repair_update bpd__io_update_bits_meta_0
    //   bpd__io_update_bits_pc bpd__io_update_bits_target bpd__io_update_valid io_cpu_fetchpacket_bits_uops_0_valid
    //   io_cpu_fetchpacket_bits_uops_1_valid
    //   inputs that become readable at this phase (194):
    //     auto_icache_master_out_d_bits_data auto_icache_master_out_d_bits_opcode auto_icache_master_out_d_bits_size
    //     bpd__io_resp_f1_preds_0_is_br bpd__io_resp_f1_preds_0_is_jal bpd__io_resp_f1_preds_0_predicted_pc_bits
    //     bpd__io_resp_f1_preds_0_predicted_pc_valid bpd__io_resp_f1_preds_0_taken bpd__io_resp_f1_preds_1_is_br
    //     bpd__io_resp_f1_preds_1_is_jal bpd__io_resp_f1_preds_1_predicted_pc_bits
    //     bpd__io_resp_f1_preds_1_predicted_pc_valid bpd__io_resp_f1_preds_1_taken bpd__io_resp_f1_preds_2_is_br
    //     bpd__io_resp_f1_preds_2_is_jal bpd__io_resp_f1_preds_2_predicted_pc_bits
    //     bpd__io_resp_f1_preds_2_predicted_pc_valid bpd__io_resp_f1_preds_2_taken bpd__io_resp_f1_preds_3_is_br
    //     bpd__io_resp_f1_preds_3_is_jal bpd__io_resp_f1_preds_3_predicted_pc_bits
    //     bpd__io_resp_f1_preds_3_predicted_pc_valid bpd__io_resp_f1_preds_3_taken bpd__io_resp_f2_preds_0_is_br
    //     bpd__io_resp_f2_preds_0_is_jal bpd__io_resp_f2_preds_0_predicted_pc_bits
    //     bpd__io_resp_f2_preds_0_predicted_pc_valid bpd__io_resp_f2_preds_0_taken bpd__io_resp_f2_preds_1_is_br
    //     bpd__io_resp_f2_preds_1_is_jal bpd__io_resp_f2_preds_1_predicted_pc_bits
    //     bpd__io_resp_f2_preds_1_predicted_pc_valid bpd__io_resp_f2_preds_1_taken bpd__io_resp_f2_preds_2_is_br
    //     bpd__io_resp_f2_preds_2_is_jal bpd__io_resp_f2_preds_2_predicted_pc_bits
    //     bpd__io_resp_f2_preds_2_predicted_pc_valid bpd__io_resp_f2_preds_2_taken bpd__io_resp_f2_preds_3_is_br
    //     bpd__io_resp_f2_preds_3_is_jal bpd__io_resp_f2_preds_3_predicted_pc_bits
    //     bpd__io_resp_f2_preds_3_predicted_pc_valid bpd__io_resp_f2_preds_3_taken bpd__io_resp_f3_meta_0
    //     bpd__io_resp_f3_pc bpd__io_resp_f3_preds_0_is_br bpd__io_resp_f3_preds_0_is_jal
    //     bpd__io_resp_f3_preds_0_predicted_pc_bits bpd__io_resp_f3_preds_0_predicted_pc_valid
    //     bpd__io_resp_f3_preds_0_taken bpd__io_resp_f3_preds_1_is_br bpd__io_resp_f3_preds_1_is_jal
    //     bpd__io_resp_f3_preds_1_predicted_pc_bits bpd__io_resp_f3_preds_1_predicted_pc_valid
    //     bpd__io_resp_f3_preds_1_taken bpd__io_resp_f3_preds_2_is_br bpd__io_resp_f3_preds_2_is_jal
    //     bpd__io_resp_f3_preds_2_predicted_pc_bits bpd__io_resp_f3_preds_2_predicted_pc_valid
    //     bpd__io_resp_f3_preds_2_taken bpd__io_resp_f3_preds_3_is_br bpd__io_resp_f3_preds_3_is_jal
    //     bpd__io_resp_f3_preds_3_predicted_pc_bits bpd__io_resp_f3_preds_3_predicted_pc_valid
    //     bpd__io_resp_f3_preds_3_taken ftq__io_bpdupdate_bits_br_mask ftq__io_bpdupdate_bits_cfi_idx_bits
    //     ftq__io_bpdupdate_bits_cfi_idx_valid ftq__io_bpdupdate_bits_cfi_is_br ftq__io_bpdupdate_bits_cfi_is_jal
    //     ftq__io_bpdupdate_bits_cfi_mispredicted ftq__io_bpdupdate_bits_cfi_taken
    //     ftq__io_bpdupdate_bits_ghist_old_history ftq__io_bpdupdate_bits_is_mispredict_update
    //     ftq__io_bpdupdate_bits_is_repair_update ftq__io_bpdupdate_bits_meta_0 ftq__io_bpdupdate_bits_pc
    //     ftq__io_bpdupdate_bits_target ftq__io_bpdupdate_valid ftq__io_enq_idx ftq__io_enq_ready
    //     ftq__io_get_ftq_pc_0_com_pc ftq__io_get_ftq_pc_0_entry_cfi_idx_bits
    //     ftq__io_get_ftq_pc_0_entry_cfi_idx_valid ftq__io_get_ftq_pc_0_entry_ras_idx
    //     ftq__io_get_ftq_pc_0_entry_start_bank ftq__io_get_ftq_pc_0_next_pc ftq__io_get_ftq_pc_0_next_val
    //     ftq__io_get_ftq_pc_0_pc ftq__io_get_ftq_pc_1_entry_br_mask ftq__io_get_ftq_pc_1_entry_cfi_idx_bits
    //     ftq__io_get_ftq_pc_1_entry_cfi_is_call ftq__io_get_ftq_pc_1_entry_cfi_is_ret
    //     ftq__io_get_ftq_pc_1_entry_start_bank ftq__io_get_ftq_pc_1_ghist_current_saw_branch_not_taken
    //     ftq__io_get_ftq_pc_1_ghist_new_saw_branch_not_taken ftq__io_get_ftq_pc_1_ghist_new_saw_branch_taken
    //     ftq__io_get_ftq_pc_1_ghist_old_history ftq__io_get_ftq_pc_1_ghist_ras_idx ftq__io_get_ftq_pc_1_pc
    //     ftq__io_ras_update ftq__io_ras_update_idx ftq__io_ras_update_pc io_cpu_brupdate_b2_mispredict
    //     io_cpu_brupdate_b2_taken io_cpu_brupdate_b2_uop_ftq_idx io_cpu_brupdate_b2_uop_pc_lob
    //     io_cpu_redirect_ftq_idx io_cpu_redirect_val io_cpu_sfence_bits_addr io_cpu_sfence_bits_rs1
    //     io_cpu_sfence_bits_rs2 io_cpu_sfence_valid io_ptw_pmp_0_addr io_ptw_pmp_0_cfg_a io_ptw_pmp_0_cfg_l
    //     io_ptw_pmp_0_cfg_r io_ptw_pmp_0_cfg_w io_ptw_pmp_0_cfg_x io_ptw_pmp_0_mask io_ptw_pmp_1_addr
    //     io_ptw_pmp_1_cfg_a io_ptw_pmp_1_cfg_l io_ptw_pmp_1_cfg_r io_ptw_pmp_1_cfg_w io_ptw_pmp_1_cfg_x
    //     io_ptw_pmp_1_mask io_ptw_pmp_2_addr io_ptw_pmp_2_cfg_a io_ptw_pmp_2_cfg_l io_ptw_pmp_2_cfg_r
    //     io_ptw_pmp_2_cfg_w io_ptw_pmp_2_cfg_x io_ptw_pmp_2_mask io_ptw_pmp_3_addr io_ptw_pmp_3_cfg_a
    //     io_ptw_pmp_3_cfg_l io_ptw_pmp_3_cfg_r io_ptw_pmp_3_cfg_w io_ptw_pmp_3_cfg_x io_ptw_pmp_3_mask
    //     io_ptw_pmp_4_addr io_ptw_pmp_4_cfg_a io_ptw_pmp_4_cfg_l io_ptw_pmp_4_cfg_r io_ptw_pmp_4_cfg_w
    //     io_ptw_pmp_4_cfg_x io_ptw_pmp_4_mask io_ptw_pmp_5_addr io_ptw_pmp_5_cfg_a io_ptw_pmp_5_cfg_l
    //     io_ptw_pmp_5_cfg_r io_ptw_pmp_5_cfg_w io_ptw_pmp_5_cfg_x io_ptw_pmp_5_mask io_ptw_pmp_6_addr
    //     io_ptw_pmp_6_cfg_a io_ptw_pmp_6_cfg_l io_ptw_pmp_6_cfg_r io_ptw_pmp_6_cfg_w io_ptw_pmp_6_cfg_x
    //     io_ptw_pmp_6_mask io_ptw_pmp_7_addr io_ptw_pmp_7_cfg_a io_ptw_pmp_7_cfg_l io_ptw_pmp_7_cfg_r
    //     io_ptw_pmp_7_cfg_w io_ptw_pmp_7_cfg_x io_ptw_pmp_7_mask io_ptw_ptbr_mode io_ptw_resp_bits_ae_final
    //     io_ptw_resp_bits_ae_ptw io_ptw_resp_bits_gf io_ptw_resp_bits_hr io_ptw_resp_bits_hw io_ptw_resp_bits_hx
    //     io_ptw_resp_bits_level io_ptw_resp_bits_pf io_ptw_resp_bits_pte_a io_ptw_resp_bits_pte_d
    //     io_ptw_resp_bits_pte_g io_ptw_resp_bits_pte_ppn io_ptw_resp_bits_pte_r io_ptw_resp_bits_pte_u
    //     io_ptw_resp_bits_pte_v io_ptw_resp_bits_pte_w io_ptw_resp_bits_pte_x io_ptw_resp_valid io_ptw_status_debug
    //     io_ptw_status_prv reset tlb__io_ptw_req_bits_bits_addr tlb__io_ptw_req_bits_bits_need_gpa
    //     tlb__io_ptw_req_valid
    // FetchBuffer uop valids gated by reset (fetch-buffer.scala:149)
    out.io_cpu_fetchpacket_bits_uops_0_valid = (!in.reset && ((t.fb_deq_valids >> 0u) & 1u)) ? 1u : 0u;
    out.io_cpu_fetchpacket_bits_uops_1_valid = (!in.reset && ((t.fb_deq_valids >> 1u) & 1u)) ? 1u : 0u;

    // BPD update arbiter: FTQ (prio 0) vs f4_btb_corrections (prio 1) (frontend.scala:834-839)
    bool f4_btb_empty = (q.f4_btb_enq_ptr == q.f4_btb_deq_ptr) && !q.f4_btb_maybe_full;
    t.f4_btb_deq_valid = !f4_btb_empty ? 1u : 0u;
    if (in.ftq__io_bpdupdate_valid) {
      boom::MicroOp cfi{};
      BoomFrontend_glue_io::load_ftq__io_bpdupdate_bits_cfi(in, cfi);
      BoomFrontend_glue_io::store_bpd__io_update_bits_cfi(out, cfi);
      out.bpd__io_update_valid = 1u;
      out.bpd__io_update_bits_is_mispredict_update = in.ftq__io_bpdupdate_bits_is_mispredict_update;
      out.bpd__io_update_bits_is_repair_update = in.ftq__io_bpdupdate_bits_is_repair_update;
      out.bpd__io_update_bits_btb_mispredicts = 0u;
      out.bpd__io_update_bits_pc = in.ftq__io_bpdupdate_bits_pc;
      out.bpd__io_update_bits_br_mask = in.ftq__io_bpdupdate_bits_br_mask;
      out.bpd__io_update_bits_cfi_idx_valid = in.ftq__io_bpdupdate_bits_cfi_idx_valid;
      out.bpd__io_update_bits_cfi_idx_bits = in.ftq__io_bpdupdate_bits_cfi_idx_bits;
      out.bpd__io_update_bits_cfi_mispredicted = in.ftq__io_bpdupdate_bits_cfi_mispredicted;
      out.bpd__io_update_bits_ghist_old_history = in.ftq__io_bpdupdate_bits_ghist_old_history;
      out.bpd__io_update_bits_target = in.ftq__io_bpdupdate_bits_target;
      out.bpd__io_update_bits_meta_0 = in.ftq__io_bpdupdate_bits_meta_0;
    } else {
      const auto& e = q.f4_btb_ram[q.f4_btb_deq_ptr];
      out.bpd__io_update_valid = t.f4_btb_deq_valid;
      out.bpd__io_update_bits_is_mispredict_update = 0u;
      out.bpd__io_update_bits_is_repair_update = 0u;
      out.bpd__io_update_bits_btb_mispredicts = e.btb_mispredicts;
      out.bpd__io_update_bits_pc = e.pc;
      out.bpd__io_update_bits_br_mask = 0u;
      out.bpd__io_update_bits_cfi_idx_valid = 0u;
      out.bpd__io_update_bits_cfi_idx_bits = 0u;
      out.bpd__io_update_bits_cfi_taken = 0u;
      out.bpd__io_update_bits_cfi_mispredicted = 0u;
      out.bpd__io_update_bits_cfi_is_br = 0u;
      out.bpd__io_update_bits_cfi_is_jal = 0u;
      out.bpd__io_update_bits_ghist_old_history = e.ghist_old_history;
      out.bpd__io_update_bits_target = 0ULL;
      out.bpd__io_update_bits_meta_0 = e.meta_0;
    }

    // F1 & F2 early BPD predictions (frontend.scala:440-467, 500-520)
    Q::BpdPred f1_preds[boom_cfg::kFetchWidth]{};
    load_bpd_preds<1>(in, f1_preds);
    eval_early_bpd(q.s1_valid != 0u, q.s1_vpc, q.s1_ghist, f1_preds,
                   t.f1_do_redirect, t.f1_predicted_target, t.f1_predicted_ghist);

    Q::BpdPred f2_preds[boom_cfg::kFetchWidth]{};
    load_bpd_preds<2>(in, f2_preds);
    uint8_t f2_do_redir_unused = 0;
    eval_early_bpd(q.s2_valid != 0u, q.s2_vpc, q.s2_ghist, f2_preds,
                   f2_do_redir_unused, t.f2_predicted_target, t.f2_predicted_ghist);
    t.f2_correct_f1_ghist = (!ghist_eq(q.s1_ghist, t.f2_predicted_ghist) && boom_cfg::kEnableGHistStallRepair) ? 1u : 0u;

    // F3 BPD flow queue output + instruction decode (frontend.scala:613-770)
    Q::BpdPred f3_bpd_preds[boom_cfg::kFetchWidth]{};
    llmcpp::u128 f3_bpd_meta_0 = 0;
    uint64_t f3_bpd_pc = 0;
    if (q.f3_bpd_maybe_full) {
      f3_bpd_pc = q.f3_bpd_ram.pc;
      f3_bpd_meta_0 = q.f3_bpd_ram.meta_0;
      for (unsigned i = 0; i < unsigned(boom_cfg::kFetchWidth); ++i) {
        f3_bpd_preds[i] = q.f3_bpd_ram.preds[i];
      }
    } else {
      f3_bpd_pc = in.bpd__io_resp_f3_pc;
      f3_bpd_meta_0 = in.bpd__io_resp_f3_meta_0;
      load_bpd_preds<3>(in, f3_bpd_preds);
    }
    t.f3_bpd_deq_pc_match = (f3_bpd_pc == q.f3_ram.pc) ? 1u : 0u;

    uint64_t f3_aligned_pc = bank_align(q.f3_ram.pc);
    uint64_t f3_data = q.f3_ram.data;
    bool redirect_found = false;
    uint8_t f3_mask = 0;
    uint8_t f3_br_mask = 0;
    uint8_t f3_redirects = 0;
    uint8_t f3_is_rvc = 0;
    uint8_t f3_bank_mask = 0;
    uint64_t f3_targs[boom_cfg::kFetchWidth]{};
    uint8_t f3_cfi_types[boom_cfg::kFetchWidth]{};
    uint8_t f3_call_mask = 0;
    uint8_t f3_ret_mask = 0;
    uint8_t f3_npc_plus4_mask = 0;

    for (unsigned w = 0; w < unsigned(boom_cfg::kFetchWidth); ++w) {
      uint32_t inst = 0;
      uint64_t pc = 0;
      bool valid = false;
      if (w == 0u) {
        uint32_t inst0 = uint32_t(((f3_data & 0xFFFFULL) << 16) | uint64_t(q.f3_prev_half));
        uint32_t inst1 = uint32_t(f3_data & 0xFFFFFFFFULL);
        inst = q.f3_prev_is_half ? inst0 : inst1;
        pc = q.f3_prev_is_half ? ((f3_aligned_pc - 2ULL) & kVaddrMask) : f3_aligned_pc;
        valid = true;
      } else if (w == 1u) {
        inst = uint32_t((f3_data >> 16) & 0xFFFFFFFFULL);
        pc = (f3_aligned_pc + 2ULL) & kVaddrMask;
        valid = q.f3_prev_is_half || !(((f3_bank_mask >> 0u) & 1u) && !((f3_is_rvc >> 0u) & 1u));
      } else if (w == unsigned(boom_cfg::kFetchWidth - 1)) {
        inst = uint32_t((f3_data >> (w * 16u)) & 0xFFFFULL);
        pc = (f3_aligned_pc + uint64_t(w * 2u)) & kVaddrMask;
        bool prev_32b = (((f3_bank_mask >> (w - 1u)) & 1u) != 0u) && (((f3_is_rvc >> (w - 1u)) & 1u) == 0u);
        bool cur_rvc = (inst & 3u) != 3u;
        valid = !(prev_32b || !cur_rvc);
      } else {
        inst = uint32_t((f3_data >> (w * 16u)) & 0xFFFFFFFFULL);
        pc = (f3_aligned_pc + uint64_t(w * 2u)) & kVaddrMask;
        bool prev_32b = (((f3_bank_mask >> (w - 1u)) & 1u) != 0u) && (((f3_is_rvc >> (w - 1u)) & 1u) == 0u);
        valid = !prev_32b;
      }

      uint32_t exp_inst = expand_rvc(inst);
      BranchDecodeOut br = branch_decode(exp_inst, pc);
      bool rvc = (inst & 3u) != 3u;
      if (rvc) f3_is_rvc |= uint8_t(1u << w);

      bool m = q.f3_maybe_full && (((q.f3_ram.mask >> w) & 1u) != 0u) && valid && !redirect_found;
      if (m) {
        f3_bank_mask |= uint8_t(1u << w);
        f3_mask |= uint8_t(1u << w);
      }

      t.f3_bundle.insts[w] = inst;
      t.f3_bundle.exp_insts[w] = exp_inst;
      f3_targs[w] = (br.cfi_type == boom::CFI_JALR) ? f3_bpd_preds[w].predicted_pc_bits : br.target;

      if (br.cfi_type == boom::CFI_JAL && valid &&
          f3_bpd_preds[w].predicted_pc_valid && f3_bpd_preds[w].predicted_pc_bits != br.target) {
        t.f3_btb_mispredicts |= uint8_t(1u << w);
      }

      bool npc_p4 = (w == 0u) ? (!rvc && !q.f3_prev_is_half) : !rvc;
      if (npc_p4) f3_npc_plus4_mask |= uint8_t(1u << w);

      uint8_t off_aligned = uint8_t(((w << 1u) + br.sfb_offset_bits - ((q.f3_prev_is_half && w == 0u) ? 2u : 0u)) & 0x7Fu);
      if (m && br.sfb_offset_valid && (off_aligned <= uint8_t(2 * Q::kFetchBytes))) {
        t.f3_bundle.sfbs |= uint8_t(1u << w);
      }

      bool redir = m && (br.cfi_type == boom::CFI_JAL || br.cfi_type == boom::CFI_JALR ||
                         (br.cfi_type == boom::CFI_BR && f3_bpd_preds[w].taken && boom_cfg::kEnableBranchPrediction));
      if (redir) f3_redirects |= uint8_t(1u << w);
      if (m && br.cfi_type == boom::CFI_BR) f3_br_mask |= uint8_t(1u << w);

      f3_cfi_types[w] = br.cfi_type;
      if (br.is_call) f3_call_mask |= uint8_t(1u << w);
      if (br.is_ret) f3_ret_mask |= uint8_t(1u << w);
      redirect_found = redirect_found || redir;
    }

    uint16_t last_inst = uint16_t((f3_data >> 48) & 0xFFFFULL);
    t.f3_end_half_valid = (!(((f3_bank_mask >> 2u) & 1u) && !((f3_is_rvc >> 2u) & 1u)) && !((f3_is_rvc >> 3u) & 1u)) ? 1u : 0u;
    t.f3_end_half_bits = last_inst;

    uint8_t cfi_idx = uint8_t(chisel::PriorityEncoder<boom_cfg::kFetchWidth>(f3_redirects));
    bool cfi_valid = (f3_redirects != 0u);
    bool cfi_is_call = ((f3_call_mask >> cfi_idx) & 1u) != 0u;
    bool cfi_is_ret = ((f3_ret_mask >> cfi_idx) & 1u) != 0u;
    t.f3_cfi_npc_plus4 = ((f3_npc_plus4_mask >> cfi_idx) & 1u) != 0u ? 1u : 0u;

    t.f3_bundle.pc = q.f3_ram.pc;
    t.f3_bundle.edge_inst = q.f3_prev_is_half;
    t.f3_bundle.cfi_idx_valid = cfi_valid ? 1u : 0u;
    t.f3_bundle.cfi_idx_bits = cfi_idx;
    t.f3_bundle.cfi_type = f3_cfi_types[cfi_idx];
    t.f3_bundle.cfi_is_call = cfi_is_call ? 1u : 0u;
    t.f3_bundle.cfi_is_ret = cfi_is_ret ? 1u : 0u;
    t.f3_bundle.ras_top = q.ras_read_addr;
    t.f3_bundle.mask = f3_mask;
    t.f3_bundle.br_mask = f3_br_mask;
    t.f3_bundle.ghist = q.f3_ram.ghist;
    t.f3_bundle.xcpt_pf_if = q.f3_ram.xcpt_pf_inst;
    t.f3_bundle.xcpt_ae_if = q.f3_ram.xcpt_ae_inst;
    t.f3_bundle.bpd_meta_0 = f3_bpd_meta_0;
    t.f3_bundle.fsrc = q.f3_ram.fsrc;

    t.f3_predicted_target = cfi_valid
        ? ((cfi_is_ret && boom_cfg::kEnableBranchPrediction) ? q.ras_read_addr : f3_targs[cfi_idx])
        : next_fetch(q.f3_ram.pc);
    t.f3_predicted_ghist = ghist_update(
        q.f3_ram.ghist, f3_br_mask, cfi_valid, ((f3_br_mask >> cfi_idx) & 1u) != 0u,
        cfi_idx, cfi_valid, cfi_is_call, cfi_is_ret);
    t.f3_correct_f1_ghist = (!ghist_eq(q.s1_ghist, t.f3_predicted_ghist) && boom_cfg::kEnableGHistStallRepair) ? 1u : 0u;
    t.f3_correct_f2_ghist = (!ghist_eq(q.s2_ghist, t.f3_predicted_ghist) && boom_cfg::kEnableGHistStallRepair) ? 1u : 0u;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 8 outputs:
    //   bpd__io_f0_req_bits_ghist_old_history bpd__io_f0_req_valid bpd__io_f3_fire ftq__io_deq_bits
    //   ftq__io_enq_valid io_cpu_perf_acquire io_cpu_perf_tlbMiss tlb__io_req_valid
    //   inputs that become readable at this phase (18):
    //     auto_icache_master_out_a_ready auto_icache_master_out_d_valid io_cpu_commit_bits io_cpu_commit_valid
    //     io_cpu_flush_icache io_cpu_get_pc_1_ftq_idx io_cpu_redirect_flush
    //     io_cpu_redirect_ghist_current_saw_branch_not_taken io_cpu_redirect_ghist_new_saw_branch_not_taken
    //     io_cpu_redirect_ghist_new_saw_branch_taken io_cpu_redirect_ghist_old_history io_cpu_redirect_ghist_ras_idx
    //     io_ptw_req_ready io_ptw_resp_bits_homogeneous tlb__io_resp_ae_inst tlb__io_resp_miss tlb__io_resp_paddr
    //     tlb__io_resp_pf_inst
    // F4/F3/F2/F1 pipeline control (frontend.scala:813-893)
    t.f4_clear = (in.io_cpu_sfence_valid || in.io_cpu_redirect_flush) ? 1u : 0u;
    bool f4_enq_valid = q.f3_maybe_full && !t.f4_clear;
    t.f4_delay = ((q.f4_ram.sfbs != 0u) && !q.f4_ram.cfi_idx_valid && !f4_enq_valid &&
                  !q.f4_ram.xcpt_pf_if && !q.f4_ram.xcpt_ae_if) ? 1u : 0u;
    bool f4_deq_ready = t.fb_enq_ready && in.ftq__io_enq_ready && !t.f4_delay;
    t.f4_ready = (f4_deq_ready || !q.f4_maybe_full) ? 1u : 0u;
    t.f3_enq_ready = (t.f4_ready || !q.f3_maybe_full) ? 1u : 0u;

    t.f3_bpd_enq_valid = (q.f3_maybe_full && q.f3_bpd_enq_valid_reg) ? 1u : 0u;
    t.f3_bpd_enq_ready = (t.f4_ready || !q.f3_bpd_maybe_full) ? 1u : 0u;
    out.bpd__io_f3_fire = (t.f3_bpd_enq_ready && t.f3_bpd_enq_valid) ? 1u : 0u;

    out.ftq__io_enq_valid = (q.f4_maybe_full && t.fb_enq_ready && !t.f4_delay) ? 1u : 0u;
    out.ftq__io_deq_bits = uint8_t(in.io_cpu_commit_bits & chisel::low_mask(chisel::log2ceil(boom_cfg::kNEntries)));

    // F3 & F2 redirect/clear conditions
    t.f3_deq_fire = (q.f3_maybe_full && t.f4_ready) ? 1u : 0u;
    t.f3_match_s2 = (q.s2_valid && (q.s2_vpc == t.f3_predicted_target) && !t.f3_correct_f2_ghist) ? 1u : 0u;
    t.f3_match_s1 = (!q.s2_valid && q.s1_valid && (q.s1_vpc == t.f3_predicted_target) && !t.f3_correct_f1_ghist) ? 1u : 0u;
    t.f3_mismatch = ((q.s2_valid && (q.s2_vpc != t.f3_predicted_target || t.f3_correct_f2_ghist)) ||
                     (!q.s2_valid && q.s1_valid && (q.s1_vpc != t.f3_predicted_target || t.f3_correct_f1_ghist)) ||
                     (!q.s2_valid && !q.s1_valid)) ? 1u : 0u;
    t.f3_redirects_earlier = (t.f3_deq_fire && t.f3_mismatch) ? 1u : 0u;

    t.f2_stall = ((q.s2_valid && !t.ic_resp_valid) || (q.s2_valid && t.ic_resp_valid && !t.f3_enq_ready)) ? 1u : 0u;
    t.f2_mismatch = ((q.s1_valid && (q.s1_vpc != t.f2_predicted_target || t.f2_correct_f1_ghist)) || !q.s1_valid) ? 1u : 0u;
    t.f2_redirects_earlier = (!t.f2_stall && q.s2_valid && t.f3_enq_ready && t.f2_mismatch) ? 1u : 0u;

    t.f2_clear = (t.f4_clear || t.f3_redirects_earlier) ? 1u : 0u;
    t.f1_clear = (t.f4_clear || t.f3_redirects_earlier || t.f2_stall || t.f2_redirects_earlier) ? 1u : 0u;

    // F1 TLB responses
    t.s1_tlb_miss = (!q.s1_is_replay && in.tlb__io_resp_miss) ? 1u : 0u;
    t.s1_tlb_resp_pf = q.s1_is_replay ? q.s1_tlb_resp_pf : in.tlb__io_resp_pf_inst;
    t.s1_tlb_resp_ae = q.s1_is_replay ? q.s1_tlb_resp_ae : in.tlb__io_resp_ae_inst;
    t.s1_ppc = q.s1_is_replay ? q.s1_ppc_reg : in.tlb__io_resp_paddr;

    out.tlb__io_req_valid = ((q.s1_valid && !q.s1_is_replay && !t.f1_clear) || q.s1_is_sfence) ? 1u : 0u;

    // Perf counters (frontend.scala:351-352)
    t.ic_refill_fire = (in.auto_icache_master_out_a_ready && t.ic_a_valid) ? 1u : 0u;
    out.io_cpu_perf_acquire = t.ic_refill_fire;
    out.io_cpu_perf_tlbMiss = (in.io_ptw_req_ready && in.tlb__io_ptw_req_valid) ? 1u : 0u;

    // F0 next-PC control (excluding s0_vpc, which needs redirect_pc in ph_2)
    t.reset_pulse = (q.reset_reg && !in.reset) ? 1u : 0u;
    t.s0_valid = 0u;
    t.s0_ghist = {};
    t.s0_tsrc = 0u;
    t.s0_is_replay = 0u;
    t.s0_is_sfence = 0u;

    if (t.reset_pulse) {
      t.s0_valid = 1u;
      t.s0_ghist = {};
      t.s0_tsrc = boom::BSRC_C;
    }
    if (q.s1_valid && !t.s1_tlb_miss) {
      t.s0_valid = !(t.s1_tlb_resp_ae || t.s1_tlb_resp_pf) ? 1u : 0u;
      t.s0_tsrc = boom::BSRC_1;
      t.s0_ghist = t.f1_predicted_ghist;
      t.s0_is_replay = 0u;
    }
    if (t.f2_stall) {
      t.s0_valid = ((!q.s2_tlb_resp_ae && !q.s2_tlb_resp_pf) || t.s2_is_replay || q.s2_tlb_miss) ? 1u : 0u;
      t.s0_is_replay = (q.s2_valid && t.ic_resp_valid) ? 1u : 0u;
      t.s0_ghist = q.s2_ghist;
      t.s0_tsrc = q.s2_tsrc;
    } else if (q.s2_valid && t.f3_enq_ready) {
      if (t.f2_mismatch) {
        t.s0_valid = !((q.s2_tlb_resp_ae || q.s2_tlb_resp_pf) && !t.s2_is_replay) ? 1u : 0u;
        t.s0_is_replay = 0u;
        t.s0_ghist = t.f2_predicted_ghist;
        t.s0_tsrc = boom::BSRC_2;
      }
    }
    if (t.f3_redirects_earlier) {
      t.s0_valid = !(q.f3_ram.xcpt_pf_inst || q.f3_ram.xcpt_ae_inst) ? 1u : 0u;
      t.s0_is_replay = 0u;
      t.s0_ghist = t.f3_predicted_ghist;
      t.s0_tsrc = boom::BSRC_3;
    }
    if (in.io_cpu_sfence_valid) {
      t.s0_valid = 0u;
      t.s0_is_replay = 0u;
      t.s0_is_sfence = 1u;
    } else if (in.io_cpu_redirect_flush) {
      t.s0_valid = in.io_cpu_redirect_val;
      t.s0_ghist.old_history = in.io_cpu_redirect_ghist_old_history;
      t.s0_ghist.current_saw_branch_not_taken = in.io_cpu_redirect_ghist_current_saw_branch_not_taken;
      t.s0_ghist.new_saw_branch_not_taken = in.io_cpu_redirect_ghist_new_saw_branch_not_taken;
      t.s0_ghist.new_saw_branch_taken = in.io_cpu_redirect_ghist_new_saw_branch_taken;
      t.s0_ghist.ras_idx = in.io_cpu_redirect_ghist_ras_idx;
      t.s0_tsrc = boom::BSRC_C;
      t.s0_is_replay = 0u;
    }

    out.bpd__io_f0_req_valid = t.s0_valid;
    out.bpd__io_f0_req_bits_ghist_old_history = t.s0_ghist.old_history;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 1 outputs:
    //   bpd__io_f0_req_bits_pc
    //   inputs that become readable at this phase (2):
    //     io_cpu_get_pc_0_ftq_idx io_cpu_redirect_pc
    // F0 PC selection (frontend.scala:381-893)
    uint64_t vpc = 0ULL;
    if (t.reset_pulse) {
      vpc = kResetVector;
    }
    if (q.s1_valid && !t.s1_tlb_miss) {
      vpc = t.f1_predicted_target;
    }
    if (t.f2_stall) {
      vpc = q.s2_vpc;
    } else if (q.s2_valid && t.f3_enq_ready) {
      if (t.f2_mismatch) {
        vpc = t.f2_predicted_target;
      }
    }
    if (t.f3_redirects_earlier) {
      vpc = t.f3_predicted_target;
    }
    if (in.io_cpu_sfence_valid) {
      vpc = in.io_cpu_sfence_bits_addr;
    } else if (in.io_cpu_redirect_flush) {
      vpc = in.io_cpu_redirect_pc;
    }
    t.s0_vpc = vpc;
    out.bpd__io_f0_req_bits_pc = vpc;
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // 1. F0 -> F1 pipeline registers (frontend.scala:399-413)
    d.reset_reg = in.reset;
    d.s1_vpc = t.s0_vpc;
    d.s1_valid = in.reset ? 0u : t.s0_valid;
    d.s1_ghist = t.s0_ghist;
    d.s1_is_replay = t.s0_is_replay;
    d.s1_is_sfence = t.s0_is_sfence;
    d.s1_tsrc = t.s0_tsrc;
    d.tlb_sfence_valid = in.io_cpu_sfence_valid;
    d.tlb_sfence_rs1 = in.io_cpu_sfence_bits_rs1;
    d.tlb_sfence_rs2 = in.io_cpu_sfence_bits_rs2;
    d.tlb_sfence_addr = in.io_cpu_sfence_bits_addr;
    d.s1_tlb_resp_pf = q.s2_tlb_resp_pf;
    d.s1_tlb_resp_ae = q.s2_tlb_resp_ae;
    d.s1_ppc_reg = q.s2_ppc;

    // 2. F1 -> F2 pipeline registers (frontend.scala:482-537, 799)
    d.s2_valid = in.reset ? 0u : ((q.s1_valid && !t.f1_clear) ? 1u : 0u);
    d.s2_vpc = q.s1_vpc;
    d.s2_ppc = t.s1_ppc;
    d.s2_tsrc = q.s1_tsrc;
    d.s2_tlb_resp_pf = t.s1_tlb_resp_pf;
    d.s2_tlb_resp_ae = t.s1_tlb_resp_ae;
    d.s2_tlb_miss = t.s1_tlb_miss;
    d.s2_is_replay_reg = q.s1_is_replay;
    d.s2_ghist = q.s1_ghist;
    if (!t.f2_stall && q.s2_valid && t.f3_enq_ready && q.s1_valid &&
        (q.s1_vpc == t.f2_predicted_target) && !t.f2_correct_f1_ghist) {
      d.s2_ghist = t.f2_predicted_ghist;
    }
    if (t.f3_deq_fire && t.f3_match_s1) {
      d.s2_ghist = t.f3_predicted_ghist;
    }

    // 3. F2 -> F3 queues & F3 registers (frontend.scala:583-647, 775-809)
    bool f3_enq_valid = q.s2_valid && !t.f2_clear &&
                        (t.ic_resp_valid || ((q.s2_tlb_resp_ae || q.s2_tlb_resp_pf) && !q.s2_tlb_miss));
    bool f3_do_enq = t.f3_enq_ready && f3_enq_valid;
    if (in.reset || t.f4_clear) {
      d.f3_maybe_full = 0u;
    } else if (f3_do_enq != (t.f3_deq_fire != 0u)) {
      d.f3_maybe_full = f3_do_enq ? 1u : 0u;
    }
    Q::GlobalHistory f3_enq_ghist = (t.f3_deq_fire && t.f3_match_s2) ? t.f3_predicted_ghist : q.s2_ghist;
    if (f3_do_enq) {
      d.f3_ram.pc = q.s2_vpc;
      d.f3_ram.data = t.s2_xcpt ? 0ULL : t.ic_resp_data;
      d.f3_ram.mask = fetch_mask(q.s2_vpc);
      d.f3_ram.xcpt_pf_inst = q.s2_tlb_resp_pf;
      d.f3_ram.xcpt_ae_inst = q.s2_tlb_resp_ae;
      d.f3_ram.ghist = f3_enq_ghist;
      d.f3_ram.fsrc = (!t.f2_stall && t.f2_redirects_earlier) ? boom::BSRC_2 : boom::BSRC_1;
      d.f3_ram.tsrc = q.s2_tsrc;
    }

    d.f3_bpd_enq_valid_reg = t.f3_enq_ready;
    bool f3_bpd_do_enq = (q.f3_bpd_maybe_full || !t.f4_ready) && t.f3_bpd_enq_ready && t.f3_bpd_enq_valid;
    bool f3_bpd_do_deq = q.f3_bpd_maybe_full && t.f4_ready;
    if (in.reset || t.f4_clear) {
      d.f3_bpd_maybe_full = 0u;
    } else if (f3_bpd_do_enq != f3_bpd_do_deq) {
      d.f3_bpd_maybe_full = f3_bpd_do_enq ? 1u : 0u;
    }
    if (f3_bpd_do_enq) {
      d.f3_bpd_ram.pc = in.bpd__io_resp_f3_pc;
      d.f3_bpd_ram.meta_0 = in.bpd__io_resp_f3_meta_0;
      load_bpd_preds<3>(in, d.f3_bpd_ram.preds);
    }

    uint8_t ras_ridx = f3_do_enq ? f3_enq_ghist.ras_idx : q.ras_read_idx;
    d.ras_read_idx = in.reset ? 0u : ras_ridx;
    if (t.f3_deq_fire) {
      d.f3_prev_half = t.f3_end_half_bits;
    }
    if (in.reset || t.f4_clear) {
      d.f3_prev_is_half = 0u;
    } else if (t.f3_deq_fire) {
      d.f3_prev_is_half = t.f3_bundle.cfi_idx_valid ? 0u : t.f3_end_half_valid;
    }

    // 4. BoomRAS (ras.scala:29-39, frontend.scala:787-845)
    bool ras_f3_write = t.f3_deq_fire && t.f3_bundle.cfi_idx_valid && t.f3_bundle.cfi_is_call;
    bool ras_ftq_write = in.ftq__io_ras_update && boom_cfg::kEnableRasTopRepair;
    bool ras_write_valid = ras_ftq_write || ras_f3_write;
    uint8_t ras_write_idx = ras_ftq_write
        ? in.ftq__io_ras_update_idx
        : uint8_t((q.f3_ram.ghist.ras_idx + 1u) & uint8_t(boom_cfg::kNumRasEntries - 1));
    uint64_t ras_write_addr = ras_ftq_write
        ? in.ftq__io_ras_update_pc
        : ((bank_align(q.f3_ram.pc) + uint64_t(t.f3_bundle.cfi_idx_bits << 1u) + (t.f3_cfi_npc_plus4 ? 4ULL : 2ULL)) & kVaddrMask);
    d.ras_read_addr = (ras_write_valid && ras_write_idx == ras_ridx) ? ras_write_addr : q.ras[ras_ridx];
    if (ras_write_valid) {
      d.ras.set(ras_write_idx, ras_write_addr);
    }

    // 5. F3 -> F4 queues (frontend.scala:813-857)
    bool f4_enq_valid = q.f3_maybe_full && !t.f4_clear;
    bool f4_do_enq = t.f4_ready && f4_enq_valid;
    bool f4_do_deq = q.f4_maybe_full && t.fb_enq_ready && in.ftq__io_enq_ready && !t.f4_delay;
    if (in.reset || t.f4_clear) {
      d.f4_maybe_full = 0u;
    } else if (f4_do_enq != f4_do_deq) {
      d.f4_maybe_full = f4_do_enq ? 1u : 0u;
    }
    if (f4_do_enq) {
      d.f4_ram = t.f3_bundle;
      if (t.f3_redirects_earlier) {
        d.f4_ram.fsrc = boom::BSRC_3;
      }
    }

    bool btb_enq_ready = !((q.f4_btb_enq_ptr == q.f4_btb_deq_ptr) && q.f4_btb_maybe_full);
    bool btb_enq_valid = t.f3_deq_fire && (t.f3_btb_mispredicts != 0u) && boom_cfg::kEnableBTBFastRepair;
    bool btb_do_enq = btb_enq_ready && btb_enq_valid;
    bool btb_do_deq = !in.ftq__io_bpdupdate_valid && t.f4_btb_deq_valid;
    if (in.reset) {
      d.f4_btb_enq_ptr = 0u;
      d.f4_btb_deq_ptr = 0u;
      d.f4_btb_maybe_full = 0u;
    } else {
      if (btb_do_enq) d.f4_btb_enq_ptr = q.f4_btb_enq_ptr ^ 1u;
      if (btb_do_deq) d.f4_btb_deq_ptr = q.f4_btb_deq_ptr ^ 1u;
      if (btb_do_enq != btb_do_deq) d.f4_btb_maybe_full = btb_do_enq ? 1u : 0u;
    }
    if (btb_do_enq) {
      Q::BtbCorrectionEntry be{};
      be.btb_mispredicts = t.f3_btb_mispredicts;
      be.pc = q.f3_ram.pc;
      be.ghist_old_history = q.f3_ram.ghist.old_history;
      be.meta_0 = t.f3_bundle.bpd_meta_0;
      d.f4_btb_ram.set(q.f4_btb_enq_ptr, be);
    }

    // 6. FetchBuffer (fetch-buffer.scala:55-147)
    bool fb_enq_valid = q.f4_maybe_full && in.ftq__io_enq_ready && !t.f4_delay;
    bool fb_do_enq = (t.fb_enq_ready != 0u);
    bool fb_do_deq = in.io_cpu_fetchpacket_ready && (t.fb_deq_valids == uint8_t(chisel::low_mask(boom_cfg::kDecodeWidth)));
    uint16_t cur_tail = q.fb_tail;
    bool any_in_mask = false;
    uint64_t f4_pc_aligned = bank_align(q.f4_ram.pc);
    for (unsigned w = 0; w < unsigned(boom_cfg::kFetchWidth); ++w) {
      bool in_m = fb_enq_valid && (((q.f4_ram.mask >> w) & 1u) != 0u);
      if (in_m) {
        any_in_mask = true;
        if (fb_do_enq && cur_tail) {
          unsigned slot = chisel::OHToUInt<boom_cfg::kNumFetchBufferEntries>(cur_tail);
          uint64_t upc = (f4_pc_aligned + uint64_t(w << 1u)) & kVaddrMask;
          Q::FbUop u{};
          u.inst = q.f4_ram.exp_insts[w];
          u.debug_inst = q.f4_ram.insts[w];
          u.is_rvc = ((q.f4_ram.insts[w] & 3u) != 3u) ? 1u : 0u;
          u.edge_inst = (w == 0u && q.f4_ram.edge_inst) ? 1u : 0u;
          u.debug_pc = u.edge_inst ? ((f4_pc_aligned - 2ULL) & kVaddrMask) : upc;
          u.pc_lob = uint8_t((u.edge_inst ? f4_pc_aligned : upc) & 0x3FULL);
          u.is_sfb = 0u;
          u.ftq_idx = in.ftq__io_enq_idx;
          u.taken = (q.f4_ram.cfi_idx_valid && q.f4_ram.cfi_idx_bits == w) ? 1u : 0u;
          u.xcpt_pf_if = q.f4_ram.xcpt_pf_if;
          u.xcpt_ae_if = q.f4_ram.xcpt_ae_if;
          u.bp_debug_if = 0u;
          u.bp_xcpt_if = 0u;
          u.debug_fsrc = q.f4_ram.fsrc;
          d.fb_ram.set(int(slot), u);
        }
        cur_tail = uint16_t(((cur_tail << 1u) | (cur_tail >> (boom_cfg::kNumFetchBufferEntries - 1))) &
                            chisel::low_mask(boom_cfg::kNumFetchBufferEntries));
      }
    }
    if (in.reset || t.f4_clear) {
      d.fb_head = 1u;
      d.fb_tail = 1u;
      d.fb_maybe_full = 0u;
    } else {
      if (fb_do_deq) {
        d.fb_head = uint8_t(((q.fb_head << 1u) | (q.fb_head >> (Q::kFbRows - 1))) & chisel::low_mask(Q::kFbRows));
      }
      if (fb_do_enq) d.fb_tail = cur_tail;
      d.fb_maybe_full = (!fb_do_deq && ((fb_do_enq && any_in_mask) || q.fb_maybe_full)) ? 1u : 0u;
    }

    // 7. ICache (icache.scala:105-268)
    bool refill_one_beat = in.auto_icache_master_out_d_valid && ((in.auto_icache_master_out_d_bits_opcode & 1u) != 0u);
    bool ic_req_ready = !refill_one_beat;
    bool ic_s0_valid = ic_req_ready && t.s0_valid;
    uint32_t beats_decode = 0xFFFu << in.auto_icache_master_out_d_bits_size;
    uint16_t r_beats1 = (in.auto_icache_master_out_d_bits_opcode & 1u) ? uint16_t((~beats_decode >> 3u) & 0x1FFu) : 0u;
    uint16_t refill_cnt = uint16_t(r_beats1 & ~((q.ic_r_counter - 1u) & 0x1FFu));
    bool refill_done = refill_one_beat && (q.ic_r_counter == 1u || r_beats1 == 0u);
    uint8_t repl_way = uint8_t(q.ic_lfsr & uint16_t(boom_cfg::kNWays - 1));

    uint8_t s1_idx = uint8_t((t.s1_ppc >> 6u) & uint32_t(boom_cfg::kNSets - 1));
    uint32_t s1_tag = (t.s1_ppc >> Q::kUntagBits) & uint32_t(chisel::low_mask(Q::kTagBits));
    uint8_t s1_tag_hit = 0u;
    for (unsigned w = 0; w < unsigned(boom_cfg::kNWays); ++w) {
      bool vb = ((q.ic_vb[w] >> s1_idx) & 1ULL) != 0ULL;
      if (vb && (q.ic_tag_rdata.tags[w] == s1_tag)) {
        s1_tag_hit |= uint8_t(1u << w);
      }
    }
    bool s1_hit = (s1_tag_hit != 0u);
    bool ic_s1_kill = (in.tlb__io_resp_miss || t.f1_clear);

    d.ic_s1_valid = ic_s0_valid ? 1u : 0u;
    d.ic_s2_valid = (q.ic_s1_valid && !ic_s1_kill) ? 1u : 0u;
    d.ic_s2_hit = s1_hit ? 1u : 0u;
    d.ic_s2_tag_hit = s1_tag_hit;
    d.ic_invalidated = (q.ic_refill_valid && (in.io_cpu_flush_icache || q.ic_invalidated)) ? 1u : 0u;
    d.ic_s2_miss_reg = q.ic_refill_valid;
    if (q.ic_s1_valid && !(q.ic_refill_valid || t.ic_s2_miss)) {
      d.ic_refill_paddr = t.s1_ppc;
    }
    if (q.ic_s1_valid) {
      d.ic_s2_dout.at(0) = q.ic_data_0.read(q.ic_data_raddr);
      d.ic_s2_dout.at(1) = q.ic_data_1.read(q.ic_data_raddr);
      d.ic_s2_dout.at(2) = q.ic_data_2.read(q.ic_data_raddr);
      d.ic_s2_dout.at(3) = q.ic_data_3.read(q.ic_data_raddr);
    }
    d.ic_data_ren = ic_s0_valid ? 1u : 0u;
    d.ic_data_raddr = uint16_t((t.s0_vpc >> 3u) & 0x1FFu);

    if (!refill_done && ic_s0_valid) {
      uint8_t s0_idx = uint8_t((t.s0_vpc >> 6u) & uint32_t(boom_cfg::kNSets - 1));
      d.ic_tag_rdata = q.ic_tag_array[s0_idx];
    }
    if (refill_done) {
      uint8_t r_idx = uint8_t((q.ic_refill_paddr >> 6u) & uint32_t(boom_cfg::kNSets - 1));
      uint32_t r_tag = (q.ic_refill_paddr >> Q::kUntagBits) & uint32_t(chisel::low_mask(Q::kTagBits));
      d.ic_tag_array.update(r_idx, [&](auto& ts) { ts.tags[repl_way] = r_tag; });
    }
    if (refill_one_beat && !q.ic_invalidated) {
      uint16_t waddr = uint16_t((((q.ic_refill_paddr >> 6u) & 0x3Fu) << 3u) | (refill_cnt & 0x1FFu));
      if (repl_way == 0u) d.ic_data_0.write(waddr, in.auto_icache_master_out_d_bits_data);
      else if (repl_way == 1u) d.ic_data_1.write(waddr, in.auto_icache_master_out_d_bits_data);
      else if (repl_way == 2u) d.ic_data_2.write(waddr, in.auto_icache_master_out_d_bits_data);
      else d.ic_data_3.write(waddr, in.auto_icache_master_out_d_bits_data);
    }

    if (in.reset) {
      d.ic_refill_valid = 0u;
      d.ic_r_counter = 0u;
      d.ic_lfsr = 1u;
      for (unsigned w = 0; w < unsigned(boom_cfg::kNWays); ++w) {
        d.ic_vb.at(w) = 0ULL;
      }
    } else {
      d.ic_refill_valid = (!refill_done && (t.ic_refill_fire || q.ic_refill_valid)) ? 1u : 0u;
      if (in.auto_icache_master_out_d_valid) {
        d.ic_r_counter = (q.ic_r_counter == 0u) ? r_beats1 : uint16_t((q.ic_r_counter - 1u) & 0x1FFu);
      }
      if (t.ic_refill_fire) {
        uint16_t b0 = ((q.ic_lfsr >> 10u) ^ (q.ic_lfsr >> 12u) ^ (q.ic_lfsr >> 13u) ^ (q.ic_lfsr >> 15u)) & 1u;
        d.ic_lfsr = uint16_t(((q.ic_lfsr << 1u) | b0) & 0xFFFFu);
      }
      if (in.io_cpu_flush_icache) {
        for (unsigned w = 0; w < unsigned(boom_cfg::kNWays); ++w) {
          d.ic_vb.at(w) = 0ULL;
        }
      } else if (refill_one_beat) {
        uint8_t r_idx = uint8_t((q.ic_refill_paddr >> 6u) & uint32_t(boom_cfg::kNSets - 1));
        uint64_t bit = 1ULL << r_idx;
        if (refill_done && !q.ic_invalidated) {
          d.ic_vb.set(repl_way, q.ic_vb[repl_way] | bit);
        } else {
          d.ic_vb.set(repl_way, q.ic_vb[repl_way] & ~bit);
        }
      }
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
