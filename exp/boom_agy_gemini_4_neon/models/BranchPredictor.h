// BranchPredictor model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module BranchPredictor, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/BranchPredictor_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/BranchPredictor_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/BranchPredictor_io.h"
struct BranchPredictor {
  using In = BranchPredictor_In; using Out = BranchPredictor_Out; using Care = BranchPredictor_Care; using Out_S = BranchPredictor_Out_S;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
    // Architectural & sub-predictor parameters (rule D: derived from boom_cfg.h)
    static constexpr int kFetchWidth = boom_cfg::kFetchWidth;                     // 4
    static constexpr int kBankWidth = boom_cfg::kFetchWidth;                      // 4 (nBanks = 1)
    static constexpr int kInstBytes = boom_cfg::kInstBits / 8;                    // 2
    static constexpr int kFetchIdxShift = chisel::log2ceil(kFetchWidth * kInstBytes); // 3
    static constexpr int kVAddrBits = 40;
    static constexpr uint64_t kVAddrMask = chisel::low_mask(kVAddrBits);
    static constexpr int kFetchIdxBits = kVAddrBits - kFetchIdxShift;             // 37
    static constexpr uint64_t kFetchIdxMask = chisel::low_mask(kFetchIdxBits);

    // FAMicroBTB params (faubtb.scala: BoomFAMicroBTBParams)
    static constexpr int kUbtbWays = 16;
    static constexpr int kUbtbOffsetSz = 13;

    // BIM params (bim.scala: BoomBIMParams)
    static constexpr int kBimSets = 2048;
    static constexpr int kBimWrBypass = 2;

    // BTB params (btb.scala: BoomBTBParams)
    static constexpr int kBtbSets = 128;
    static constexpr int kBtbIdxBits = chisel::log2ceil(kBtbSets);                // 7
    static constexpr int kBtbWays = 2;
    static constexpr int kBtbTagSz = kVAddrBits - kBtbIdxBits - chisel::log2ceil(kFetchWidth) - 1; // 30
    static constexpr int kBtbOffsetSz = 13;
    static constexpr int kEbtbSets = 128;

    // TAGE params (tage.scala: BoomTageParams)
    static constexpr int kTageNTables = 6;
    static constexpr int kTageUBitPeriod = 2048;
    static constexpr int kTageUBitShift = chisel::log2ceil(kTageUBitPeriod);      // 11
    static constexpr int kTageWrBypass = 2;
    static constexpr int kTageNRows[kTageNTables]   = {128, 128, 256, 256, 128, 128};
    static constexpr int kTageHistLen[kTageNTables] = {  2,   4,   8,  16,  32,  64};
    static constexpr int kTageTagSz[kTageNTables]   = {  7,   7,   8,   8,   9,   9};

    // Loop predictor params (loop.scala: LoopBranchPredictorBank)
    static constexpr int kLoopSets = 16;
    static constexpr int kLoopIdxBits = chisel::log2ceil(kLoopSets);              // 4
    static constexpr int kLoopTagSz = 10;

    // Sub-predictor table entry types
    struct UbtbRow {
      uint64_t tag[kBankWidth]{};     // 37b per lane
      uint16_t offset[kBankWidth]{};  // 13b signed offset (raw bits)
      uint8_t is_br{};                // 4b mask
      uint8_t ctr{};                  // 4 x 2b packed
    };
    struct PredLane {
      uint64_t pc{};                  // 40b
      uint8_t valid{};                // 1b
      uint8_t is_br{};                // 1b
      uint8_t is_jal{};               // 1b
      uint8_t taken{};                // 1b
    };
    struct BtbMetaRow {
      uint32_t entry[kBankWidth]{};   // bit 30: is_br, bits [29:0]: tag
    };
    struct BtbDataRow {
      uint16_t entry[kBankWidth]{};   // bits [13:1]: offset, bit 0: extended
    };
    struct TageDataRow {
      uint16_t entry[kBankWidth]{};   // bit 12: valid, bits [11:3]: tag, bits [2:0]: ctr
    };
    template <int NRows>
    struct TageTableState {
      llmcpp::DArr<TageDataRow, NRows> table;
      llmcpp::DArr<uint8_t, NRows> hi_us;  // 4b per row
      llmcpp::DArr<uint8_t, NRows> lo_us;  // 4b per row
      uint8_t doing_reset{};               // 1b (reset=1)
      uint8_t reset_idx{};                 // 7b or 8b (reset=0)
      uint32_t clear_u_ctr{};              // 19b or 20b (reset=0)
      uint8_t r0_en{};                     // 1b
      uint8_t r0_addr{};                   // 7b or 8b
      uint16_t s2_tag{};                   // 7..9b
      uint8_t f3_valid{};                  // 4b
      uint8_t f3_u{};                      // 4 x 2b
      uint16_t f3_ctr{};                   // 4 x 3b
      uint16_t wrbypass_tag[kTageWrBypass]{};
      uint8_t wrbypass_idx[kTageWrBypass]{};
      uint16_t wrbypass_ctr[kTageWrBypass]{}; // 4 x 3b
      uint8_t wrbypass_enq{};              // 1b (reset=0)
    };
    struct LoopEntry {
      uint16_t tag{};   // 10b
      uint16_t p_cnt{}; // 10b
      uint16_t s_cnt{}; // 10b
      uint8_t conf{};   // 3b
      uint8_t age{};    // 3b
    };

    // --- BranchPredictor top-level pipeline registers (predictor.scala) ---
    uint64_t f1_ghist{};
    uint64_t resp_f1_pc{};
    uint64_t resp_f2_pc{};
    uint64_t resp_f3_pc{};

    // --- Shared BranchPredictorBank pipeline registers (predictor.scala) ---
    uint8_t s1_valid{}, s2_valid{}, s3_valid{};
    uint8_t s1_mask{}, s2_mask{}, s3_mask{};
    uint64_t s1_pc{};     // bank-aligned 40b
    uint64_t s2_idx{};    // 37b fetchIdx

    // Shared s1_update registers (bank-aligned pc)
    uint8_t s1_upd_valid{};
    uint8_t s1_upd_is_mispredict{};
    uint8_t s1_upd_is_repair{};
    uint8_t s1_upd_btb_mispredicts{};
    uint64_t s1_upd_pc{}; // bank-aligned 40b
    uint8_t s1_upd_br_mask{};
    uint8_t s1_upd_cfi_idx_valid{};
    uint8_t s1_upd_cfi_idx_bits{};
    uint8_t s1_upd_cfi_taken{};
    uint8_t s1_upd_cfi_mispredicted{};
    uint8_t s1_upd_cfi_is_br{};
    uint8_t s1_upd_cfi_is_jal{};
    uint64_t s1_upd_ghist{};
    uint64_t s1_upd_target{};
    llmcpp::u128 s1_upd_meta{};

    // --- FAMicroBTBBranchPredictorBank state (faubtb.scala) ---
    llmcpp::DArr<UbtbRow, kUbtbWays> ubtb;
    uint64_t ubtb_tag_xor[kBankWidth]{}; // XOR of meta[0..15][w].tag for O(1) alloc_way
    PredLane ubtb_f2[kBankWidth]{};
    PredLane ubtb_f3[kBankWidth]{};
    uint8_t ubtb_meta_f2{};
    uint8_t ubtb_meta_f3{};

    // --- BIMBranchPredictorBank state (bim.scala) ---
    llmcpp::DArr<uint8_t, kBimSets> bim_data; // 4 x 2b packed per set
    uint8_t bim_doing_reset{};                // reset=1
    uint16_t bim_reset_idx{};                 // reset=0
    uint8_t bim_r0_en{};
    uint16_t bim_r0_addr{};
    uint8_t bim_s2_rdata{};                   // 4 x 2b
    uint8_t bim_f3_taken{};                   // 4b
    uint8_t bim_f3_meta{};                    // 8b
    uint16_t bim_wrbypass_idx[kBimWrBypass]{};
    uint8_t bim_wrbypass_data[kBimWrBypass]{};
    uint8_t bim_wrbypass_enq{};               // reset=0

    // --- BTBBranchPredictorBank state (btb.scala) ---
    llmcpp::DArr<BtbMetaRow, kBtbSets> btb_meta[kBtbWays];
    llmcpp::DArr<BtbDataRow, kBtbSets> btb_data[kBtbWays];
    llmcpp::DArr<uint64_t, kEbtbSets> ebtb;
    uint8_t btb_doing_reset{};                // reset=1
    uint8_t btb_reset_idx{};                  // reset=0
    uint8_t btb_r0_en{};
    uint8_t btb_r0_addr{};
    uint8_t btb_s2_hit{}, btb_s3_hit{};       // 4b
    uint8_t btb_s2_valid{}, btb_s3_valid{};   // 4b
    uint8_t btb_s2_is_br{}, btb_s3_is_br{};   // 4b
    uint8_t btb_s2_is_jal{}, btb_s3_is_jal{}; // 4b
    uint64_t btb_s2_pc[kBankWidth]{};
    uint64_t btb_s3_pc[kBankWidth]{};
    uint8_t btb_meta_f2{}, btb_meta_f3{};     // 1b

    // --- TageBranchPredictorBank state (tage.scala) ---
    TageTableState<128> tt0, tt1, tt4, tt5;
    TageTableState<256> tt2, tt3;
    uint8_t tage_alloc_lfsr{};                // 6b (reset=1)
    uint64_t tage_u2_pc{};                    // 40b
    uint64_t tage_u2_hist{};                  // 64b
    uint8_t tage_u2_mask[kTageNTables]{};     // 4b each
    uint8_t tage_u2_taken{};                  // 4b (shared across tables)
    uint8_t tage_u2_alloc[kTageNTables]{};    // 4b each
    uint16_t tage_u2_old_ctr{};               // 4 x 3b (shared across tables)
    uint8_t tage_u2_u_mask[kTageNTables]{};   // 4b each
    uint8_t tage_u2_u[kTageNTables]{};        // 4 x 2b each

    // --- LoopBranchPredictorBank state (loop.scala) ---
    llmcpp::DArr<LoopEntry, kLoopSets> loop_entries[kBankWidth];
    uint8_t loop_doing_reset{};               // reset=1
    uint8_t loop_reset_idx{};                 // reset=0
    uint8_t loop_f3_req_fire_pred{};          // 4b: RegNext(f2.valid && f2.is_br)
    LoopEntry loop_f3_entry[kBankWidth]{};
    uint64_t loop_f3_req_idx{};               // 37b
    uint8_t loop_f4_fire{};                   // 4b
    LoopEntry loop_f4_entry[kBankWidth]{};
    uint16_t loop_f4_scnt[kBankWidth]{};      // 10b
    uint64_t loop_f4_idx{};                   // 37b
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    Q::PredLane ubtb_f1[Q::kBankWidth]{};
    uint8_t ubtb_s1_meta{};
    uint8_t bim_s2_resp{};
    uint8_t f2_valid_br_mask{};
    uint16_t loop_f3_scnt[Q::kBankWidth]{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
  // Behavioral model of BOOM v3 BranchPredictor (predictor.scala, composer.scala,
  // faubtb.scala, bim.scala, btb.scala, tage.scala, loop.scala, MaxPeriodFibonacciLFSR_3).
  // All 62 outputs depend only on state (ph_state); ph_next advances pipelines, SRAMs, and tables.
  static constexpr bool kSramZeroWhenDisabled = true;

  // Sign-extend an N-bit unsigned value (N <= 63) to int64_t
  template <int N>
  LLMCPP_HELPER int64_t sext(uint64_t v) {
    uint64_t m = 1ull << (N - 1);
    return (int64_t)(((v & chisel::low_mask(N)) ^ m) - m);
  }

  // bim.scala:32 / faubtb.scala:27 saturating 2-bit counter update
  LLMCPP_HELPER uint8_t bim_write(uint8_t v, bool taken) {
    if (v == 3u && taken) return 3u;
    if (v == 0u && !taken) return 0u;
    return taken ? (uint8_t)(v + 1u) : (uint8_t)(v - 1u);
  }

  // tage.scala:60 saturating 3-bit counter update
  LLMCPP_HELPER uint8_t tage_inc_ctr(uint8_t ctr, bool taken) {
    if (!taken) return (ctr == 0u) ? 0u : (uint8_t)(ctr - 1u);
    return (ctr == 7u) ? 7u : (uint8_t)(ctr + 1u);
  }

  // tage.scala:206 saturating 2-bit usefulness update
  LLMCPP_HELPER uint8_t tage_inc_u(uint8_t u, bool alt_differs, bool mispredict) {
    if (!alt_differs) return u;
    if (mispredict) return (u == 0u) ? 0u : (uint8_t)(u - 1u);
    return (u == 3u) ? 3u : (uint8_t)(u + 1u);
  }

  // tage.scala:271 Chisel PriorityEncoder on 6-bit UInt returns 7 when input == 0
  LLMCPP_HELPER uint8_t tage_pe6(uint8_t mask) {
    mask &= 0x3Fu;
    return mask ? (uint8_t)chisel::lowest_set(mask) : 7u;
  }

  // tage.scala:44 folded history hash
  template <int HistLen, int L>
  LLMCPP_HELPER uint16_t tage_folded_hist(uint64_t hist) {
    uint64_t h = (HistLen == 64) ? hist : (hist & chisel::low_mask(HistLen));
    uint64_t r = 0;
    for (int i = 0; i < HistLen; i += L) r ^= (h >> i);
    return (uint16_t)(r & chisel::low_mask(L));
  }

  // tage.scala:52 compute (idx, tag) for a TAGE table
  template <int NRows, int HistLen, int TagSz>
  LLMCPP_HELPER void tage_hash(uint64_t pc, uint64_t hist, uint8_t& idx, uint16_t& tag) {
    constexpr int kIdxBits = chisel::log2ceil(NRows);
    uint64_t unhashed = (pc >> Q::kFetchIdxShift) & Q::kFetchIdxMask;
    uint16_t idx_h = tage_folded_hist<HistLen, kIdxBits>(hist);
    idx = (uint8_t)((unhashed ^ idx_h) & chisel::low_mask(kIdxBits));
    uint16_t tag_h = tage_folded_hist<HistLen, TagSz>(hist);
    tag = (uint16_t)(((unhashed >> kIdxBits) ^ tag_h) & chisel::low_mask(TagSz));
  }

  // tage.scala:16-168 advance one TageTable instance
  template <int NRows, int HistLen, int TagSz>
  LLMCPP_HELPER void tage_table_next(
      bool reset,
      const Q& q,
      int ti,
      const Q::TageTableState<NRows>& qt,
      Q::TageTableState<NRows>& dt) {
    constexpr int kIdxBits = chisel::log2ceil(NRows);
    constexpr uint32_t kClrMask = (uint32_t)chisel::low_mask(Q::kTageUBitShift + kIdxBits + 1);

    // s1: compute hashed lookup index & tag for f1 request
    uint8_t s1_idx = 0;
    uint16_t s1_tag = 0;
    tage_hash<NRows, HistLen, TagSz>(q.s1_pc, q.f1_ghist, s1_idx, s1_tag);
    dt.r0_en = q.s1_valid;
    dt.r0_addr = s1_idx;
    dt.s2_tag = s1_tag;

    // s2 -> f3: read SRAMs using previous cycle's r0_en/r0_addr
    const bool r_en = !kSramZeroWhenDisabled || (qt.r0_en != 0);
    const Q::TageDataRow r_row = r_en ? qt.table[qt.r0_addr] : Q::TageDataRow{};
    const uint8_t r_hiu = r_en ? qt.hi_us[qt.r0_addr] : 0u;
    const uint8_t r_lou = r_en ? qt.lo_us[qt.r0_addr] : 0u;

    uint8_t f3_v = 0, f3_u = 0;
    uint16_t f3_c = 0;
    for (int w = 0; w < Q::kBankWidth; ++w) {
      uint16_t ent = r_row.entry[w];
      bool valid = ((ent >> 12) & 1u) != 0;
      uint16_t tag = (uint16_t)((ent >> 3) & chisel::low_mask(TagSz));
      uint8_t ctr = (uint8_t)(ent & 7u);
      bool hit = valid && (tag == qt.s2_tag) && !qt.doing_reset;
      if (hit) f3_v |= (uint8_t)(1u << w);
      uint8_t u_w = (uint8_t)((((r_hiu >> w) & 1u) << 1) | ((r_lou >> w) & 1u));
      f3_u |= (uint8_t)(u_w << (2 * w));
      f3_c |= (uint16_t)((uint16_t)ctr << (3 * w));
    }
    dt.f3_valid = f3_v;
    dt.f3_u = f3_u;
    dt.f3_ctr = f3_c;

    // clear_u signals
    const bool doing_clear_u = (qt.clear_u_ctr & chisel::low_mask(Q::kTageUBitShift)) == 0;
    const bool clr_hi_sel = ((qt.clear_u_ctr >> (Q::kTageUBitShift + kIdxBits)) & 1u) != 0;
    const bool doing_clear_u_hi = doing_clear_u && clr_hi_sel;
    const bool doing_clear_u_lo = doing_clear_u && !clr_hi_sel;
    const uint8_t clear_u_idx = (uint8_t)((qt.clear_u_ctr >> Q::kTageUBitShift) & (NRows - 1));

    // Update address & wrbypass lookup
    uint8_t upd_idx = 0;
    uint16_t upd_tag = 0;
    tage_hash<NRows, HistLen, TagSz>(q.tage_u2_pc, q.tage_u2_hist, upd_idx, upd_tag);

    const bool wb_hit0 = !qt.doing_reset && qt.wrbypass_tag[0] == upd_tag && qt.wrbypass_idx[0] == upd_idx;
    const bool wb_hit1 = !qt.doing_reset && qt.wrbypass_tag[1] == upd_tag && qt.wrbypass_idx[1] == upd_idx;
    const bool wb_hit = wb_hit0 || wb_hit1;
    const int wb_slot = wb_hit0 ? 0 : 1;

    const uint8_t upd_mask = q.tage_u2_mask[ti];
    const uint8_t upd_alloc = q.tage_u2_alloc[ti];
    const uint8_t upd_u_mask = q.tage_u2_u_mask[ti];
    const uint8_t upd_u = q.tage_u2_u[ti];

    // Compute new counters for all 4 lanes (wrbypass stores all 4 lanes)
    uint16_t new_ctrs = 0;
    if (upd_mask != 0) {
      for (int w = 0; w < Q::kBankWidth; ++w) {
        bool alloc_w = ((upd_alloc >> w) & 1u) != 0;
        bool taken_w = ((q.tage_u2_taken >> w) & 1u) != 0;
        uint8_t base_ctr = wb_hit ? (uint8_t)((qt.wrbypass_ctr[wb_slot] >> (3 * w)) & 7u)
                                  : (uint8_t)((q.tage_u2_old_ctr >> (3 * w)) & 7u);
        uint8_t nctr = alloc_w ? (taken_w ? 4u : 3u) : tage_inc_ctr(base_ctr, taken_w);
        new_ctrs |= (uint16_t)((uint16_t)nctr << (3 * w));
      }
    }

    // table SRAM write
    if (qt.doing_reset) {
      dt.table.at(qt.reset_idx) = Q::TageDataRow{};
    } else if (upd_mask != 0) {
      auto& dst = dt.table.at(upd_idx);
      for (int w = 0; w < Q::kBankWidth; ++w) {
        if ((upd_mask >> w) & 1u) {
          uint8_t nctr = (uint8_t)((new_ctrs >> (3 * w)) & 7u);
          dst.entry[w] = (uint16_t)((1u << 12) | ((uint16_t)upd_tag << 3) | nctr);
        }
      }
    }

    // hi_us SRAM write
    if (qt.doing_reset) {
      dt.hi_us.at(qt.reset_idx) = 0u;
    } else if (doing_clear_u_hi) {
      dt.hi_us.at(clear_u_idx) = 0u;
    } else if (upd_u_mask != 0) {
      uint8_t cur = qt.hi_us[upd_idx];
      for (int w = 0; w < Q::kBankWidth; ++w) {
        if ((upd_u_mask >> w) & 1u) {
          if ((upd_u >> (2 * w + 1)) & 1u) cur |= (uint8_t)(1u << w);
          else                             cur &= (uint8_t)~(1u << w);
        }
      }
      dt.hi_us.at(upd_idx) = cur;
    }

    // lo_us SRAM write
    if (qt.doing_reset) {
      dt.lo_us.at(qt.reset_idx) = 0u;
    } else if (doing_clear_u_lo) {
      dt.lo_us.at(clear_u_idx) = 0u;
    } else if (upd_u_mask != 0) {
      uint8_t cur = qt.lo_us[upd_idx];
      for (int w = 0; w < Q::kBankWidth; ++w) {
        if ((upd_u_mask >> w) & 1u) {
          if ((upd_u >> (2 * w)) & 1u) cur |= (uint8_t)(1u << w);
          else                         cur &= (uint8_t)~(1u << w);
        }
      }
      dt.lo_us.at(upd_idx) = cur;
    }

    // wrbypass update (only enq_idx is reset)
    if (upd_mask != 0) {
      if (wb_hit) {
        dt.wrbypass_ctr[wb_slot] = new_ctrs;
      } else {
        dt.wrbypass_ctr[qt.wrbypass_enq] = new_ctrs;
        dt.wrbypass_tag[qt.wrbypass_enq] = upd_tag;
        dt.wrbypass_idx[qt.wrbypass_enq] = upd_idx;
        dt.wrbypass_enq = (uint8_t)(qt.wrbypass_enq ^ 1u);
      }
    }

    // Resettable control registers
    if (reset) {
      dt.doing_reset = 1u;
      dt.reset_idx = 0u;
      dt.clear_u_ctr = 0u;
      dt.wrbypass_enq = 0u;
    } else {
      dt.reset_idx = (uint8_t)((qt.reset_idx + qt.doing_reset) & (NRows - 1));
      if (qt.reset_idx == (NRows - 1)) dt.doing_reset = 0u;
      dt.clear_u_ctr = qt.doing_reset ? 1u : ((qt.clear_u_ctr + 1u) & kClrMask);
    }
  }

  // Helper to read a TAGE table's f3 response fields by runtime index
  LLMCPP_HELPER void tage_get_f3(const Q& q, int ti, uint8_t& valid, uint8_t& u, uint16_t& ctr) {
    switch (ti) {
      case 0: valid = q.tt0.f3_valid; u = q.tt0.f3_u; ctr = q.tt0.f3_ctr; break;
      case 1: valid = q.tt1.f3_valid; u = q.tt1.f3_u; ctr = q.tt1.f3_ctr; break;
      case 2: valid = q.tt2.f3_valid; u = q.tt2.f3_u; ctr = q.tt2.f3_ctr; break;
      case 3: valid = q.tt3.f3_valid; u = q.tt3.f3_u; ctr = q.tt3.f3_ctr; break;
      case 4: valid = q.tt4.f3_valid; u = q.tt4.f3_u; ctr = q.tt4.f3_ctr; break;
      default: valid = q.tt5.f3_valid; u = q.tt5.f3_u; ctr = q.tt5.f3_ctr; break;
    }
  }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 62 outputs:
    //   io_resp_f1_preds_0_is_br io_resp_f1_preds_0_is_jal io_resp_f1_preds_0_predicted_pc_bits
    //   io_resp_f1_preds_0_predicted_pc_valid io_resp_f1_preds_0_taken io_resp_f1_preds_1_is_br
    //   io_resp_f1_preds_1_is_jal io_resp_f1_preds_1_predicted_pc_bits io_resp_f1_preds_1_predicted_pc_valid
    //   io_resp_f1_preds_1_taken io_resp_f1_preds_2_is_br io_resp_f1_preds_2_is_jal
    //   io_resp_f1_preds_2_predicted_pc_bits io_resp_f1_preds_2_predicted_pc_valid io_resp_f1_preds_2_taken
    //   io_resp_f1_preds_3_is_br io_resp_f1_preds_3_is_jal io_resp_f1_preds_3_predicted_pc_bits
    //   io_resp_f1_preds_3_predicted_pc_valid io_resp_f1_preds_3_taken io_resp_f2_preds_0_is_br
    //   io_resp_f2_preds_0_is_jal io_resp_f2_preds_0_predicted_pc_bits io_resp_f2_preds_0_predicted_pc_valid
    //   io_resp_f2_preds_0_taken io_resp_f2_preds_1_is_br io_resp_f2_preds_1_is_jal
    //   io_resp_f2_preds_1_predicted_pc_bits io_resp_f2_preds_1_predicted_pc_valid io_resp_f2_preds_1_taken
    //   io_resp_f2_preds_2_is_br io_resp_f2_preds_2_is_jal io_resp_f2_preds_2_predicted_pc_bits
    //   io_resp_f2_preds_2_predicted_pc_valid io_resp_f2_preds_2_taken io_resp_f2_preds_3_is_br
    //   io_resp_f2_preds_3_is_jal io_resp_f2_preds_3_predicted_pc_bits io_resp_f2_preds_3_predicted_pc_valid
    //   io_resp_f2_preds_3_taken io_resp_f3_meta_0 io_resp_f3_pc io_resp_f3_preds_0_is_br io_resp_f3_preds_0_is_jal
    //   io_resp_f3_preds_0_predicted_pc_bits io_resp_f3_preds_0_predicted_pc_valid io_resp_f3_preds_0_taken
    //   io_resp_f3_preds_1_is_br io_resp_f3_preds_1_is_jal io_resp_f3_preds_1_predicted_pc_bits
    //   io_resp_f3_preds_1_predicted_pc_valid io_resp_f3_preds_1_taken io_resp_f3_preds_2_is_br
    //   io_resp_f3_preds_2_is_jal io_resp_f3_preds_2_predicted_pc_bits io_resp_f3_preds_2_predicted_pc_valid
    //   io_resp_f3_preds_2_taken io_resp_f3_preds_3_is_br io_resp_f3_preds_3_is_jal
    //   io_resp_f3_preds_3_predicted_pc_bits io_resp_f3_preds_3_predicted_pc_valid io_resp_f3_preds_3_taken
    // 1. FAMicroBTB s1 lookup (faubtb.scala:60-95)
    const uint64_t s1_req_tag = (q.s1_pc >> Q::kFetchIdxShift) & Q::kFetchIdxMask;
    uint16_t hit_oh[Q::kBankWidth] = {};
    for (int way = 0; way < Q::kUbtbWays; ++way) {
      const auto& row = q.ubtb[way];
      for (int w = 0; w < Q::kBankWidth; ++w) {
        if (row.tag[w] == s1_req_tag) hit_oh[w] |= (uint16_t)(1u << way);
      }
    }
    uint8_t s1_hits_mask = 0;
    for (int w = 0; w < Q::kBankWidth; ++w) {
      const bool hit = hit_oh[w] != 0;
      if (hit) s1_hits_mask |= (uint8_t)(1u << w);
      const unsigned hw = chisel::PriorityEncoder<Q::kUbtbWays>(hit_oh[w]);
      const auto& row = q.ubtb[hw];
      const bool is_br_ent = ((row.is_br >> w) & 1u) != 0;
      const uint8_t ctr_ent = (uint8_t)((row.ctr >> (2 * w)) & 3u);
      const int64_t off = sext<Q::kUbtbOffsetSz>(row.offset[w]);
      const bool valid = (q.s1_valid != 0) && hit;
      t.ubtb_f1[w].valid  = valid ? 1u : 0u;
      t.ubtb_f1[w].pc     = (q.s1_pc + (uint64_t)(w << 1) + (uint64_t)off) & Q::kVAddrMask;
      t.ubtb_f1[w].is_br  = (valid && is_br_ent) ? 1u : 0u;
      t.ubtb_f1[w].is_jal = (valid && !is_br_ent) ? 1u : 0u;
      t.ubtb_f1[w].taken  = (!is_br_ent || ((ctr_ent >> 1) & 1u)) ? 1u : 0u;
    }
    const uint16_t any_oh = (uint16_t)(hit_oh[0] | hit_oh[1] | hit_oh[2] | hit_oh[3]);
    uint8_t ubtb_write_way = 0;
    if (any_oh != 0) {
      ubtb_write_way = (uint8_t)chisel::PriorityEncoder<Q::kUbtbWays>(any_oh);
    } else {
      // XOR-fold {meta[15][3].tag, ..., meta[0][0].tag, s1_req_tag} into 4 bits
      uint64_t x = (s1_req_tag ^ q.ubtb_tag_xor[3])
                 ^ (q.ubtb_tag_xor[0] << 1)
                 ^ (q.ubtb_tag_xor[1] << 2)
                 ^ (q.ubtb_tag_xor[2] << 3);
      x ^= x >> 32;
      x ^= x >> 16;
      x ^= x >> 8;
      x ^= x >> 4;
      ubtb_write_way = (uint8_t)(x & 0xFu);
    }
    t.ubtb_s1_meta = (uint8_t)((s1_hits_mask << 4) | ubtb_write_way);

    // 2. BIM s2 taken prediction (bim.scala:55-60)
    uint8_t bim_s2 = 0;
    for (int w = 0; w < Q::kBankWidth; ++w) {
      if (q.s2_valid && ((q.bim_s2_rdata >> (2 * w + 1)) & 1u) && !q.bim_doing_reset) {
        bim_s2 |= (uint8_t)(1u << w);
      }
    }
    t.bim_s2_resp = bim_s2;

    // 3. Compose f2 predictions: ubtb -> bim -> btb (btb.scala:94-116)
    Q::PredLane f2[Q::kBankWidth];
    uint8_t f2_vbr = 0;
    for (int w = 0; w < Q::kBankWidth; ++w) {
      f2[w] = q.ubtb_f2[w];
      f2[w].taken = (uint8_t)((bim_s2 >> w) & 1u);
      if ((q.btb_s2_hit >> w) & 1u) {
        f2[w].valid  = (uint8_t)((q.btb_s2_valid >> w) & 1u);
        f2[w].pc     = q.btb_s2_pc[w];
        f2[w].is_br  = (uint8_t)((q.btb_s2_is_br >> w) & 1u);
        f2[w].is_jal = (uint8_t)((q.btb_s2_is_jal >> w) & 1u);
        if (f2[w].is_jal) f2[w].taken = 1u;
      }
      if (f2[w].valid && f2[w].is_br) f2_vbr |= (uint8_t)(1u << w);
    }
    t.f2_valid_br_mask = f2_vbr;

    // 4. Compose f3 predictions: ubtb -> bim -> btb -> tage -> loop
    Q::PredLane f3[Q::kBankWidth];
    for (int w = 0; w < Q::kBankWidth; ++w) {
      f3[w] = q.ubtb_f3[w];
      f3[w].taken = (uint8_t)((q.bim_f3_taken >> w) & 1u);
      if ((q.btb_s3_hit >> w) & 1u) {
        f3[w].valid  = (uint8_t)((q.btb_s3_valid >> w) & 1u);
        f3[w].pc     = q.btb_s3_pc[w];
        f3[w].is_br  = (uint8_t)((q.btb_s3_is_br >> w) & 1u);
        f3[w].is_jal = (uint8_t)((q.btb_s3_is_jal >> w) & 1u);
        if (f3[w].is_jal) f3[w].taken = 1u;
      }
    }

    // TAGE f3 prediction & meta (tage.scala:236-277)
    uint8_t tt_valid[Q::kTageNTables];
    uint8_t tt_u[Q::kTageNTables];
    uint16_t tt_ctr[Q::kTageNTables];
    for (int ti = 0; ti < Q::kTageNTables; ++ti) {
      tage_get_f3(q, ti, tt_valid[ti], tt_u[ti], tt_ctr[ti]);
    }

    uint64_t tage_f3_meta = 0; // 56 bits
    for (int w = 0; w < Q::kBankWidth; ++w) {
      uint8_t altpred = f3[w].taken;
      uint8_t final_altpred = f3[w].taken;
      bool provided = false;
      uint8_t provider = 0;
      uint8_t taken = f3[w].taken;

      for (int ti = 0; ti < Q::kTageNTables; ++ti) {
        bool hit = ((tt_valid[ti] >> w) & 1u) != 0;
        uint8_t ctr = (uint8_t)((tt_ctr[ti] >> (3 * w)) & 7u);
        if (hit) {
          taken = (ctr == 3u || ctr == 4u) ? altpred : (uint8_t)((ctr >> 2) & 1u);
          final_altpred = altpred;
          provided = true;
          provider = (uint8_t)ti;
          altpred = (uint8_t)((ctr >> 2) & 1u);
        }
      }
      f3[w].taken = taken;

      uint8_t prov_u = (uint8_t)((tt_u[provider] >> (2 * w)) & 3u);
      uint8_t prov_ctr = (uint8_t)((tt_ctr[provider] >> (3 * w)) & 7u);
      bool alt_differs = (final_altpred != taken);

      uint8_t useless_miss = 0;
      for (int ti = 0; ti < Q::kTageNTables; ++ti) {
        bool hit = ((tt_valid[ti] >> w) & 1u) != 0;
        uint8_t u_w = (uint8_t)((tt_u[ti] >> (2 * w)) & 3u);
        if (!hit && u_w == 0u) useless_miss |= (uint8_t)(1u << ti);
      }
      uint8_t lower_mask = provided ? (uint8_t)(((1u << (provider + 1u)) - 1u) & 0x3Fu) : 0u;
      uint8_t alloc_slots = (uint8_t)(useless_miss & (~lower_mask & 0x3Fu));
      uint8_t first_ent = tage_pe6(alloc_slots);
      uint8_t masked_ent = tage_pe6((uint8_t)(alloc_slots & q.tage_alloc_lfsr));
      uint8_t alloc_ent = (masked_ent < Q::kTageNTables && ((alloc_slots >> masked_ent) & 1u))
                          ? masked_ent : first_ent;
      bool alloc_valid = (alloc_slots != 0u);

      // Pack TageMeta[55:0]
      tage_f3_meta |= ((uint64_t)(provided ? 1u : 0u) << (43 + 4 * w));
      tage_f3_meta |= ((uint64_t)provider << (40 + 4 * w));
      tage_f3_meta |= ((uint64_t)(alt_differs ? 1u : 0u) << (36 + w));
      tage_f3_meta |= ((uint64_t)prov_u << (28 + 2 * w));
      tage_f3_meta |= ((uint64_t)prov_ctr << (16 + 3 * w));
      tage_f3_meta |= ((uint64_t)(alloc_valid ? 1u : 0u) << (3 + 4 * w));
      tage_f3_meta |= ((uint64_t)alloc_ent << (4 * w));
    }

    // Loop f3 prediction & meta (loop.scala:69-81)
    const uint64_t upd_idx = (q.s1_upd_pc >> Q::kFetchIdxShift) & Q::kFetchIdxMask;
    const uint16_t f3_tag = (uint16_t)((q.loop_f3_req_idx >> Q::kLoopIdxBits) & chisel::low_mask(Q::kLoopTagSz));
    uint64_t loop_f3_meta = 0; // 40 bits
    for (int w = 0; w < Q::kBankWidth; ++w) {
      bool upd_rep = q.s1_upd_valid && ((q.s1_upd_br_mask >> w) & 1u) && q.s1_upd_is_repair;
      uint16_t upd_scnt = (uint16_t)((q.s1_upd_meta >> (73 + 10 * w)) & 0x3FFu);
      uint16_t f3_scnt = (upd_rep && upd_idx == q.loop_f3_req_idx) ? upd_scnt : q.loop_f3_entry[w].s_cnt;
      t.loop_f3_scnt[w] = f3_scnt;
      if (q.loop_f3_entry[w].tag == f3_tag && f3_scnt == q.loop_f3_entry[w].p_cnt && q.loop_f3_entry[w].conf == 7u) {
        f3[w].taken ^= 1u;
      }
      loop_f3_meta |= ((uint64_t)f3_scnt << (10 * w));
    }

    // 5. Drive all 62 outputs
    out.io_resp_f1_preds_0_taken = t.ubtb_f1[0].taken;
    out.io_resp_f1_preds_0_is_br = t.ubtb_f1[0].is_br;
    out.io_resp_f1_preds_0_is_jal = t.ubtb_f1[0].is_jal;
    out.io_resp_f1_preds_0_predicted_pc_valid = t.ubtb_f1[0].valid;
    out.io_resp_f1_preds_0_predicted_pc_bits = t.ubtb_f1[0].pc;
    out.io_resp_f1_preds_1_taken = t.ubtb_f1[1].taken;
    out.io_resp_f1_preds_1_is_br = t.ubtb_f1[1].is_br;
    out.io_resp_f1_preds_1_is_jal = t.ubtb_f1[1].is_jal;
    out.io_resp_f1_preds_1_predicted_pc_valid = t.ubtb_f1[1].valid;
    out.io_resp_f1_preds_1_predicted_pc_bits = t.ubtb_f1[1].pc;
    out.io_resp_f1_preds_2_taken = t.ubtb_f1[2].taken;
    out.io_resp_f1_preds_2_is_br = t.ubtb_f1[2].is_br;
    out.io_resp_f1_preds_2_is_jal = t.ubtb_f1[2].is_jal;
    out.io_resp_f1_preds_2_predicted_pc_valid = t.ubtb_f1[2].valid;
    out.io_resp_f1_preds_2_predicted_pc_bits = t.ubtb_f1[2].pc;
    out.io_resp_f1_preds_3_taken = t.ubtb_f1[3].taken;
    out.io_resp_f1_preds_3_is_br = t.ubtb_f1[3].is_br;
    out.io_resp_f1_preds_3_is_jal = t.ubtb_f1[3].is_jal;
    out.io_resp_f1_preds_3_predicted_pc_valid = t.ubtb_f1[3].valid;
    out.io_resp_f1_preds_3_predicted_pc_bits = t.ubtb_f1[3].pc;

    out.io_resp_f2_preds_0_taken = f2[0].taken;
    out.io_resp_f2_preds_0_is_br = f2[0].is_br;
    out.io_resp_f2_preds_0_is_jal = f2[0].is_jal;
    out.io_resp_f2_preds_0_predicted_pc_valid = f2[0].valid;
    out.io_resp_f2_preds_0_predicted_pc_bits = f2[0].pc;
    out.io_resp_f2_preds_1_taken = f2[1].taken;
    out.io_resp_f2_preds_1_is_br = f2[1].is_br;
    out.io_resp_f2_preds_1_is_jal = f2[1].is_jal;
    out.io_resp_f2_preds_1_predicted_pc_valid = f2[1].valid;
    out.io_resp_f2_preds_1_predicted_pc_bits = f2[1].pc;
    out.io_resp_f2_preds_2_taken = f2[2].taken;
    out.io_resp_f2_preds_2_is_br = f2[2].is_br;
    out.io_resp_f2_preds_2_is_jal = f2[2].is_jal;
    out.io_resp_f2_preds_2_predicted_pc_valid = f2[2].valid;
    out.io_resp_f2_preds_2_predicted_pc_bits = f2[2].pc;
    out.io_resp_f2_preds_3_taken = f2[3].taken;
    out.io_resp_f2_preds_3_is_br = f2[3].is_br;
    out.io_resp_f2_preds_3_is_jal = f2[3].is_jal;
    out.io_resp_f2_preds_3_predicted_pc_valid = f2[3].valid;
    out.io_resp_f2_preds_3_predicted_pc_bits = f2[3].pc;

    out.io_resp_f3_pc = q.resp_f3_pc;
    out.io_resp_f3_preds_0_taken = f3[0].taken;
    out.io_resp_f3_preds_0_is_br = f3[0].is_br;
    out.io_resp_f3_preds_0_is_jal = f3[0].is_jal;
    out.io_resp_f3_preds_0_predicted_pc_valid = f3[0].valid;
    out.io_resp_f3_preds_0_predicted_pc_bits = f3[0].pc;
    out.io_resp_f3_preds_1_taken = f3[1].taken;
    out.io_resp_f3_preds_1_is_br = f3[1].is_br;
    out.io_resp_f3_preds_1_is_jal = f3[1].is_jal;
    out.io_resp_f3_preds_1_predicted_pc_valid = f3[1].valid;
    out.io_resp_f3_preds_1_predicted_pc_bits = f3[1].pc;
    out.io_resp_f3_preds_2_taken = f3[2].taken;
    out.io_resp_f3_preds_2_is_br = f3[2].is_br;
    out.io_resp_f3_preds_2_is_jal = f3[2].is_jal;
    out.io_resp_f3_preds_2_predicted_pc_valid = f3[2].valid;
    out.io_resp_f3_preds_2_predicted_pc_bits = f3[2].pc;
    out.io_resp_f3_preds_3_taken = f3[3].taken;
    out.io_resp_f3_preds_3_is_br = f3[3].is_br;
    out.io_resp_f3_preds_3_is_jal = f3[3].is_jal;
    out.io_resp_f3_preds_3_predicted_pc_valid = f3[3].valid;
    out.io_resp_f3_preds_3_predicted_pc_bits = f3[3].pc;

    // Composed f3_meta[119:0]: {7'h0, loop[39:0], tage[55:0], btb[0], ubtb[7:0], bim[7:0]}
    out.io_resp_f3_meta_0 =
        ((llmcpp::u128)loop_f3_meta << 73) |
        ((llmcpp::u128)tage_f3_meta << 17) |
        ((llmcpp::u128)(q.btb_meta_f3 & 1u) << 16) |
        ((llmcpp::u128)q.ubtb_meta_f3 << 8) |
        ((llmcpp::u128)q.bim_f3_meta);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool reset = (in.reset != 0);
    const uint64_t f0_pc_aligned = in.io_f0_req_bits_pc & ~chisel::low_mask(Q::kFetchIdxShift);
    const uint64_t f0_idx = (in.io_f0_req_bits_pc >> Q::kFetchIdxShift) & Q::kFetchIdxMask;
    const uint8_t f0_mask = (uint8_t)((chisel::low_mask(Q::kBankWidth) << ((in.io_f0_req_bits_pc >> 1) & (Q::kBankWidth - 1))) & chisel::low_mask(Q::kBankWidth));

    // --- 0. Top-level & shared BranchPredictorBank pipeline advance (predictor.scala) ---
    d.f1_ghist = in.io_f0_req_bits_ghist_old_history;
    d.resp_f1_pc = in.io_f0_req_bits_pc;
    d.resp_f2_pc = q.resp_f1_pc;
    d.resp_f3_pc = q.resp_f2_pc;

    d.s1_valid = in.io_f0_req_valid;
    d.s2_valid = q.s1_valid;
    d.s3_valid = q.s2_valid;
    d.s1_mask = f0_mask;
    d.s2_mask = q.s1_mask;
    d.s3_mask = q.s2_mask;
    d.s1_pc = f0_pc_aligned;
    d.s2_idx = (q.s1_pc >> Q::kFetchIdxShift) & Q::kFetchIdxMask;

    d.s1_upd_valid = in.io_update_valid;
    d.s1_upd_is_mispredict = in.io_update_bits_is_mispredict_update;
    d.s1_upd_is_repair = in.io_update_bits_is_repair_update;
    d.s1_upd_btb_mispredicts = in.io_update_bits_btb_mispredicts;
    d.s1_upd_pc = in.io_update_bits_pc & ~chisel::low_mask(Q::kFetchIdxShift);
    d.s1_upd_br_mask = in.io_update_bits_br_mask;
    d.s1_upd_cfi_idx_valid = in.io_update_bits_cfi_idx_valid;
    d.s1_upd_cfi_idx_bits = in.io_update_bits_cfi_idx_bits;
    d.s1_upd_cfi_taken = in.io_update_bits_cfi_taken;
    d.s1_upd_cfi_mispredicted = in.io_update_bits_cfi_mispredicted;
    d.s1_upd_cfi_is_br = in.io_update_bits_cfi_is_br;
    d.s1_upd_cfi_is_jal = in.io_update_bits_cfi_is_jal;
    d.s1_upd_ghist = in.io_update_bits_ghist_old_history;
    d.s1_upd_target = in.io_update_bits_target;
    d.s1_upd_meta = in.io_update_bits_meta_0;

    const bool is_commit = !(q.s1_upd_is_mispredict || q.s1_upd_is_repair || q.s1_upd_btb_mispredicts != 0);
    const uint64_t upd_idx_full = (q.s1_upd_pc >> Q::kFetchIdxShift) & Q::kFetchIdxMask;

    // --- 1. FAMicroBTBBranchPredictorBank next state (faubtb.scala) ---
    for (int w = 0; w < Q::kBankWidth; ++w) {
      d.ubtb_f2[w] = t.ubtb_f1[w];
      d.ubtb_f3[w] = q.ubtb_f2[w];
    }
    d.ubtb_meta_f2 = t.ubtb_s1_meta;
    d.ubtb_meta_f3 = q.ubtb_meta_f2;
    {
      const uint8_t ubtb_upd_meta = (uint8_t)((q.s1_upd_meta >> 8) & 0xFFu);
      const uint8_t write_way = (uint8_t)(ubtb_upd_meta & 0xFu);
      const uint8_t hits_bits = (uint8_t)((ubtb_upd_meta >> 4) & 0xFu);
      const uint8_t cfi_idx = q.s1_upd_cfi_idx_bits;
      const uint16_t new_off = (uint16_t)((q.s1_upd_target - (q.s1_upd_pc + ((uint64_t)cfi_idx << 1))) & chisel::low_mask(Q::kUbtbOffsetSz));

      if (q.s1_upd_valid && q.s1_upd_cfi_taken && q.s1_upd_cfi_idx_valid && is_commit) {
        d.ubtb.at(write_way).offset[cfi_idx] = new_off;
      }
      if (reset) {
        for (int way = 0; way < Q::kUbtbWays; ++way) {
          auto& row = d.ubtb.at(way);
          for (int w = 0; w < Q::kBankWidth; ++w) row.tag[w] = 0;
          row.is_br = 0;
          row.ctr = 0;
        }
        for (int w = 0; w < Q::kBankWidth; ++w) d.ubtb_tag_xor[w] = 0;
      } else if (q.s1_upd_valid && is_commit) {
        for (int w = 0; w < Q::kBankWidth; ++w) {
          const bool br_w = ((q.s1_upd_br_mask >> w) & 1u) != 0;
          const bool cfi_m = (q.s1_upd_cfi_idx_valid != 0) && (cfi_idx == w);
          if (br_w || (cfi_m && q.s1_upd_cfi_taken)) {
            const bool was_taken = cfi_m && (q.s1_upd_cfi_taken || q.s1_upd_cfi_is_jal);
            auto& row = d.ubtb.at(write_way);
            d.ubtb_tag_xor[w] ^= q.ubtb[write_way].tag[w] ^ upd_idx_full;
            row.tag[w] = upd_idx_full;
            if (br_w) row.is_br |= (uint8_t)(1u << w);
            else      row.is_br &= (uint8_t)~(1u << w);
            const uint8_t old_ctr = (uint8_t)((q.ubtb[write_way].ctr >> (2 * w)) & 3u);
            const bool hit_w = ((hits_bits >> w) & 1u) != 0;
            const uint8_t new_ctr = !hit_w ? (was_taken ? 3u : 0u) : bim_write(old_ctr, was_taken);
            row.ctr = (uint8_t)((row.ctr & ~(3u << (2 * w))) | (new_ctr << (2 * w)));
          }
        }
      }
    }

    // --- 2. BIMBranchPredictorBank next state (bim.scala) ---
    {
      d.bim_r0_en = in.io_f0_req_valid;
      d.bim_r0_addr = (uint16_t)(f0_idx & (Q::kBimSets - 1));
      const bool r_en = !kSramZeroWhenDisabled || (q.bim_r0_en != 0);
      d.bim_s2_rdata = r_en ? q.bim_data[q.bim_r0_addr] : 0u;
      d.bim_f3_taken = t.bim_s2_resp;
      d.bim_f3_meta = q.bim_s2_rdata;

      const uint16_t bim_upd_idx = (uint16_t)(upd_idx_full & (Q::kBimSets - 1));
      const bool wb_hit0 = !q.bim_doing_reset && (q.bim_wrbypass_idx[0] == bim_upd_idx);
      const bool wb_hit1 = !q.bim_doing_reset && (q.bim_wrbypass_idx[1] == bim_upd_idx);
      const bool wb_hit = wb_hit0 || wb_hit1;
      const int wb_slot = wb_hit0 ? 0 : 1;
      const uint8_t bim_upd_meta = (uint8_t)(q.s1_upd_meta & 0xFFu);

      uint8_t wmask = 0;
      uint8_t wdata = 0;
      for (int w = 0; w < Q::kBankWidth; ++w) {
        const bool br_w = ((q.s1_upd_br_mask >> w) & 1u) != 0;
        const bool cfi_m = (q.s1_upd_cfi_idx_valid != 0) && (q.s1_upd_cfi_idx_bits == w);
        if (br_w || cfi_m) wmask |= (uint8_t)(1u << w);
        const bool was_taken = cfi_m && ((q.s1_upd_cfi_is_br && br_w && q.s1_upd_cfi_taken) || q.s1_upd_cfi_is_jal);
        const uint8_t old_v = wb_hit ? (uint8_t)((q.bim_wrbypass_data[wb_slot] >> (2 * w)) & 3u)
                                     : (uint8_t)((bim_upd_meta >> (2 * w)) & 3u);
        wdata |= (uint8_t)(bim_write(old_v, was_taken) << (2 * w));
      }

      if (q.bim_doing_reset) {
        d.bim_data.at(q.bim_reset_idx) = 0xAAu; // 4 x 2'b10
      } else if (q.s1_upd_valid && is_commit && wmask != 0) {
        uint8_t cur = q.bim_data[bim_upd_idx];
        for (int w = 0; w < Q::kBankWidth; ++w) {
          if ((wmask >> w) & 1u) {
            cur = (uint8_t)((cur & ~(3u << (2 * w))) | (wdata & (3u << (2 * w))));
          }
        }
        d.bim_data.at(bim_upd_idx) = cur;
      }

      if (wmask != 0 && q.s1_upd_valid && is_commit) {
        if (wb_hit) {
          d.bim_wrbypass_data[wb_slot] = wdata;
        } else {
          d.bim_wrbypass_data[q.bim_wrbypass_enq] = wdata;
          d.bim_wrbypass_idx[q.bim_wrbypass_enq] = bim_upd_idx;
          d.bim_wrbypass_enq = (uint8_t)(q.bim_wrbypass_enq ^ 1u);
        }
      }

      if (reset) {
        d.bim_doing_reset = 1u;
        d.bim_reset_idx = 0u;
        d.bim_wrbypass_enq = 0u;
      } else {
        d.bim_reset_idx = (uint16_t)((q.bim_reset_idx + q.bim_doing_reset) & (Q::kBimSets - 1));
        if (q.bim_reset_idx == (Q::kBimSets - 1)) d.bim_doing_reset = 0u;
      }
    }

    // --- 3. BTBBranchPredictorBank next state (btb.scala) ---
    {
      d.btb_r0_en = in.io_f0_req_valid;
      d.btb_r0_addr = (uint8_t)(f0_idx & (Q::kBtbSets - 1));

      // s1 lookup from SRAMs
      const bool r_en = !kSramZeroWhenDisabled || (q.btb_r0_en != 0);
      const Q::BtbMetaRow rm0 = r_en ? q.btb_meta[0][q.btb_r0_addr] : Q::BtbMetaRow{};
      const Q::BtbMetaRow rm1 = r_en ? q.btb_meta[1][q.btb_r0_addr] : Q::BtbMetaRow{};
      const Q::BtbDataRow rd0 = r_en ? q.btb_data[0][q.btb_r0_addr] : Q::BtbDataRow{};
      const Q::BtbDataRow rd1 = r_en ? q.btb_data[1][q.btb_r0_addr] : Q::BtbDataRow{};
      const uint64_t rebtb = r_en ? q.ebtb[q.btb_r0_addr] : 0ull;

      const uint32_t s1_req_tag = (uint32_t)(((q.s1_pc >> (Q::kFetchIdxShift + Q::kBtbIdxBits))) & chisel::low_mask(Q::kBtbTagSz));
      uint8_t s1_hits = 0, s1_hit0_any = 0, s1_valids = 0, s1_is_brs = 0, s1_is_jals = 0;
      uint32_t tag_parity = s1_req_tag;

      for (int w = 0; w < Q::kBankWidth; ++w) {
        const uint32_t t0 = rm0.entry[w] & (uint32_t)chisel::low_mask(Q::kBtbTagSz);
        const uint32_t t1 = rm1.entry[w] & (uint32_t)chisel::low_mask(Q::kBtbTagSz);
        tag_parity ^= t0 ^ t1;
        const bool h0 = (t0 == s1_req_tag);
        const bool h1 = (t1 == s1_req_tag);
        const bool hit = h0 || h1;
        if (hit) s1_hits |= (uint8_t)(1u << w);
        if (h0) s1_hit0_any = 1u;

        const uint32_t em = h0 ? rm0.entry[w] : rm1.entry[w];
        const uint16_t eb = h0 ? rd0.entry[w] : rd1.entry[w];
        const bool valid = !q.btb_doing_reset && (q.s1_valid != 0) && hit;
        const bool is_ext = (eb & 1u) != 0;
        const int64_t off = sext<Q::kBtbOffsetSz>(eb >> 1);
        const uint64_t tgt = is_ext ? rebtb : ((q.s1_pc + (uint64_t)(w << 1) + (uint64_t)off) & Q::kVAddrMask);
        const bool em_is_br = ((em >> Q::kBtbTagSz) & 1u) != 0;

        if (valid) s1_valids |= (uint8_t)(1u << w);
        if (valid && em_is_br) s1_is_brs |= (uint8_t)(1u << w);
        if (valid && !em_is_br) s1_is_jals |= (uint8_t)(1u << w);
        d.btb_s2_pc[w] = tgt;
        d.btb_s3_pc[w] = q.btb_s2_pc[w];
      }
      d.btb_s2_hit = s1_hits;
      d.btb_s3_hit = q.btb_s2_hit;
      d.btb_s2_valid = s1_valids;
      d.btb_s3_valid = q.btb_s2_valid;
      d.btb_s2_is_br = s1_is_brs;
      d.btb_s3_is_br = q.btb_s2_is_br;
      d.btb_s2_is_jal = s1_is_jals;
      d.btb_s3_is_jal = q.btb_s2_is_jal;

      const uint8_t alloc_way = (uint8_t)(chisel::PopCount<Q::kBtbTagSz>(tag_parity) & 1u);
      d.btb_meta_f2 = (s1_hits != 0) ? (uint8_t)(s1_hit0_any ? 0u : 1u) : alloc_way;
      d.btb_meta_f3 = q.btb_meta_f2;

      // BTB update writes
      const uint8_t upd_set = (uint8_t)(upd_idx_full & (Q::kBtbSets - 1));
      const uint32_t upd_tag = (uint32_t)((upd_idx_full >> Q::kBtbIdxBits) & chisel::low_mask(Q::kBtbTagSz));
      const uint8_t upd_way = (uint8_t)((q.s1_upd_meta >> 16) & 1u);
      const int64_t new_off_40 = sext<Q::kVAddrBits>((q.s1_upd_target - (q.s1_upd_pc + ((uint64_t)q.s1_upd_cfi_idx_bits << 1))) & Q::kVAddrMask);
      const bool off_ext = (new_off_40 > 4095) || (new_off_40 < -4096);
      const uint16_t wbtb_ent = (uint16_t)((((uint64_t)new_off_40 & chisel::low_mask(Q::kBtbOffsetSz)) << 1) | (off_ext ? 1u : 0u));
      const uint8_t wbtb_mask = (q.s1_upd_valid && is_commit && q.s1_upd_cfi_idx_valid && q.s1_upd_cfi_taken)
                                ? (uint8_t)(1u << q.s1_upd_cfi_idx_bits) : 0u;
      const uint8_t wmeta_mask = (uint8_t)((wbtb_mask | q.s1_upd_br_mask) &
                                 ((q.s1_upd_valid && is_commit ? 0xFu : 0u) | (q.s1_upd_valid ? q.s1_upd_btb_mispredicts : 0u)));

      if (q.btb_doing_reset) {
        for (int wy = 0; wy < Q::kBtbWays; ++wy) {
          d.btb_data[wy].at(q.btb_reset_idx) = Q::BtbDataRow{};
          d.btb_meta[wy].at(q.btb_reset_idx) = Q::BtbMetaRow{};
        }
      } else {
        if (wbtb_mask != 0) {
          d.btb_data[upd_way].at(upd_set).entry[q.s1_upd_cfi_idx_bits] = wbtb_ent;
        }
        if (wmeta_mask != 0) {
          auto& mrow = d.btb_meta[upd_way].at(upd_set);
          for (int w = 0; w < Q::kBankWidth; ++w) {
            if ((wmeta_mask >> w) & 1u) {
              const bool misp_w = ((q.s1_upd_btb_mispredicts >> w) & 1u) != 0;
              const uint32_t t_w = misp_w ? 0u : upd_tag;
              const uint32_t br_w = ((q.s1_upd_br_mask >> w) & 1u);
              mrow.entry[w] = (br_w << Q::kBtbTagSz) | t_w;
            }
          }
        }
      }
      if (wbtb_mask != 0 && off_ext) {
        d.ebtb.at(upd_set) = q.s1_upd_target;
      }

      if (reset) {
        d.btb_doing_reset = 1u;
        d.btb_reset_idx = 0u;
      } else {
        d.btb_reset_idx = (uint8_t)((q.btb_reset_idx + q.btb_doing_reset) & (Q::kBtbSets - 1));
        if (q.btb_reset_idx == (Q::kBtbSets - 1)) d.btb_doing_reset = 0u;
      }
    }

    // --- 4. TageBranchPredictorBank & 6 TageTables next state (tage.scala) ---
    {
      // LFSR step (MaxPeriodFibonacciLFSR_3)
      if (reset) {
        d.tage_alloc_lfsr = 1u;
      } else {
        const uint8_t fb = (uint8_t)(((q.tage_alloc_lfsr >> 4) ^ (q.tage_alloc_lfsr >> 5)) & 1u);
        d.tage_alloc_lfsr = (uint8_t)(((q.tage_alloc_lfsr << 1) | fb) & 0x3Fu);
      }

      // Compute stage-1 -> stage-2 update bundles for all 6 tables
      const uint64_t tmeta = (uint64_t)((q.s1_upd_meta >> 17) & chisel::low_mask(56));
      uint8_t u_mask[Q::kTageNTables] = {};
      uint8_t u_alloc[Q::kTageNTables] = {};
      uint8_t u_umask[Q::kTageNTables] = {};
      uint8_t u_u[Q::kTageNTables] = {};
      uint8_t u_taken = 0;
      uint16_t u_old_ctr = (uint16_t)((tmeta >> 16) & 0xFFFu);

      // Default u_u for all tables is new_u(w) (matches CIRCT DontCare collapsing)
      uint8_t base_new_u = 0;
      for (int w = 0; w < Q::kBankWidth; ++w) {
        const bool misp_w = (q.s1_upd_cfi_mispredicted != 0) && (q.s1_upd_cfi_idx_bits == w);
        const bool alt_diff_w = ((tmeta >> (36 + w)) & 1u) != 0;
        const uint8_t prov_u_w = (uint8_t)((tmeta >> (28 + 2 * w)) & 3u);
        const uint8_t nu = tage_inc_u(prov_u_w, alt_diff_w, misp_w);
        base_new_u |= (uint8_t)(nu << (2 * w));
        if (q.s1_upd_cfi_idx_valid && (q.s1_upd_cfi_idx_bits == w) && q.s1_upd_cfi_taken) {
          u_taken |= (uint8_t)(1u << w);
        }
      }
      for (int ti = 0; ti < Q::kTageNTables; ++ti) u_u[ti] = base_new_u;

      // Provider updates (tage.scala:278-296)
      if (q.s1_upd_valid && is_commit) {
        for (int w = 0; w < Q::kBankWidth; ++w) {
          if ((q.s1_upd_br_mask >> w) & 1u) {
            const bool prov_v = ((tmeta >> (43 + 4 * w)) & 1u) != 0;
            const uint8_t prov_i = (uint8_t)((tmeta >> (40 + 4 * w)) & 7u);
            if (prov_v && prov_i < Q::kTageNTables) {
              u_mask[prov_i] |= (uint8_t)(1u << w);
              u_umask[prov_i] |= (uint8_t)(1u << w);
            }
          }
        }
      }

      // Allocation or u-decrement on misprediction (tage.scala:298-319)
      if (q.s1_upd_valid && is_commit && q.s1_upd_cfi_mispredicted && q.s1_upd_cfi_idx_valid) {
        const uint8_t idx = q.s1_upd_cfi_idx_bits;
        const bool alloc_v = ((tmeta >> (3 + 4 * idx)) & 1u) != 0;
        const uint8_t alloc_i = (uint8_t)((tmeta >> (4 * idx)) & 7u);
        if (alloc_v) {
          if (alloc_i < Q::kTageNTables) {
            u_mask[alloc_i] |= (uint8_t)(1u << idx);
            u_alloc[alloc_i] |= (uint8_t)(1u << idx);
            u_umask[alloc_i] |= (uint8_t)(1u << idx);
            u_u[alloc_i] &= (uint8_t)~(3u << (2 * idx));
          }
        } else {
          const bool prov_v = ((tmeta >> (43 + 4 * idx)) & 1u) != 0;
          const uint8_t prov_i = (uint8_t)((tmeta >> (40 + 4 * idx)) & 7u);
          if (prov_v) {
            for (int ti = (int)prov_i + 1; ti < Q::kTageNTables; ++ti) {
              u_umask[ti] |= (uint8_t)(1u << idx);
              u_u[ti] &= (uint8_t)~(3u << (2 * idx));
            }
          }
        }
      }

      d.tage_u2_pc = q.s1_upd_pc;
      d.tage_u2_hist = q.s1_upd_ghist;
      d.tage_u2_taken = u_taken;
      d.tage_u2_old_ctr = u_old_ctr;
      for (int ti = 0; ti < Q::kTageNTables; ++ti) {
        d.tage_u2_mask[ti] = u_mask[ti];
        d.tage_u2_alloc[ti] = u_alloc[ti];
        d.tage_u2_u_mask[ti] = u_umask[ti];
        d.tage_u2_u[ti] = u_u[ti];
      }

      // Advance the 6 TageTable instances
      tage_table_next<128,  2, 7>(reset, q, 0, q.tt0, d.tt0);
      tage_table_next<128,  4, 7>(reset, q, 1, q.tt1, d.tt1);
      tage_table_next<256,  8, 8>(reset, q, 2, q.tt2, d.tt2);
      tage_table_next<256, 16, 8>(reset, q, 3, q.tt3, d.tt3);
      tage_table_next<128, 32, 9>(reset, q, 4, q.tt4, d.tt4);
      tage_table_next<128, 64, 9>(reset, q, 5, q.tt5, d.tt5);
    }

    // --- 5. LoopBranchPredictorBank & 4 Columns next state (loop.scala) ---
    {
      d.loop_f3_req_fire_pred = t.f2_valid_br_mask;
      d.loop_f3_req_idx = q.s2_idx;
      d.loop_f4_idx = q.loop_f3_req_idx;

      const uint8_t upd_set = (uint8_t)(upd_idx_full & (Q::kLoopSets - 1));
      const uint16_t upd_tag = (uint16_t)((upd_idx_full >> Q::kLoopIdxBits) & chisel::low_mask(Q::kLoopTagSz));
      const uint8_t f4_set = (uint8_t)(q.loop_f4_idx & (Q::kLoopSets - 1));
      const uint16_t f4_tag = (uint16_t)((q.loop_f4_idx >> Q::kLoopIdxBits) & chisel::low_mask(Q::kLoopTagSz));
      const uint8_t f2_set = (uint8_t)(q.s2_idx & (Q::kLoopSets - 1));

      uint8_t next_f4_fire = 0;
      for (int w = 0; w < Q::kBankWidth; ++w) {
        const bool upd_misp = q.s1_upd_valid && ((q.s1_upd_br_mask >> w) & 1u) && q.s1_upd_is_mispredict && q.s1_upd_cfi_mispredicted;
        const bool upd_rep = q.s1_upd_valid && ((q.s1_upd_br_mask >> w) & 1u) && q.s1_upd_is_repair;
        const uint16_t upd_scnt = (uint16_t)((q.s1_upd_meta >> (73 + 10 * w)) & 0x3FFu);

        // f2 -> f3 pipeline with repair/mispredict bypass
        Q::LoopEntry f2e = q.loop_entries[w][f2_set];
        if (upd_rep && upd_idx_full == q.s2_idx) f2e.s_cnt = upd_scnt;
        else if (upd_misp && upd_idx_full == q.s2_idx) f2e.s_cnt = 0u;
        d.loop_f3_entry[w] = f2e;

        // f3 -> f4 pipeline
        const bool f3_fire = q.s3_valid && ((q.s3_mask >> w) & 1u) && in.io_f3_fire && ((q.loop_f3_req_fire_pred >> w) & 1u);
        if (f3_fire) next_f4_fire |= (uint8_t)(1u << w);
        d.loop_f4_entry[w] = q.loop_f3_entry[w];
        d.loop_f4_scnt[w] = t.loop_f3_scnt[w];

        // Priority 1 (lowest): f4_fire speculative update
        const bool f4_fire_w = ((q.loop_f4_fire >> w) & 1u) != 0;
        if (f4_fire_w) {
          const auto& f4e = q.loop_f4_entry[w];
          if (f4e.tag == f4_tag) {
            auto& dst = d.loop_entries[w].at(f4_set);
            if (q.loop_f4_scnt[w] == f4e.p_cnt && f4e.conf == 7u) {
              dst.age = 7u;
              dst.s_cnt = 0u;
            } else {
              dst.s_cnt = (uint16_t)((q.loop_f4_scnt[w] + 1u) & 0x3FFu);
              dst.age = (f4e.age == 7u) ? 7u : (uint8_t)(f4e.age + 1u);
            }
          }
        }

        // Priority 2: mispredict / repair update (reads q, overwrites f4_fire)
        const Q::LoopEntry& cur_e = q.loop_entries[w][upd_set];
        const bool tag_match = (cur_e.tag == upd_tag);
        const bool ctr_match = (cur_e.p_cnt == upd_scnt);
        if (upd_misp && !q.loop_doing_reset) {
          Q::LoopEntry we = cur_e;
          if (cur_e.conf == 7u && tag_match) {
            we.s_cnt = 0u;
            we.conf = 0u;
          } else if (cur_e.conf == 7u && !tag_match) {
            // do not evict learned entry
          } else if (cur_e.conf != 0u && tag_match && ctr_match) {
            we.conf = (uint8_t)((cur_e.conf + 1u) & 7u);
            we.s_cnt = 0u;
          } else if (cur_e.conf != 0u && tag_match && !ctr_match) {
            we.conf = 0u;
            we.s_cnt = 0u;
            we.p_cnt = upd_scnt;
          } else if (cur_e.conf != 0u && !tag_match && cur_e.age == 0u) {
            we.tag = upd_tag;
            we.conf = 1u;
            we.s_cnt = 0u;
            we.p_cnt = upd_scnt;
          } else if (cur_e.conf != 0u && !tag_match && cur_e.age != 0u) {
            we.age = (uint8_t)((cur_e.age - 1u) & 7u);
          } else if (cur_e.conf == 0u && tag_match && ctr_match) {
            we.conf = 1u;
            we.age = 7u;
            we.s_cnt = 0u;
          } else if (cur_e.conf == 0u && tag_match && !ctr_match) {
            we.p_cnt = upd_scnt;
            we.age = 7u;
            we.s_cnt = 0u;
          } else if (cur_e.conf == 0u && !tag_match) {
            we.tag = upd_tag;
            we.conf = 1u;
            we.age = 7u;
            we.s_cnt = 0u;
            we.p_cnt = upd_scnt;
          }
          d.loop_entries[w].at(upd_set) = we;
        } else if (upd_rep && !q.loop_doing_reset) {
          if (tag_match && !(f4_fire_w && upd_idx_full == q.loop_f4_idx)) {
            Q::LoopEntry we = cur_e;
            we.s_cnt = upd_scnt;
            d.loop_entries[w].at(upd_set) = we;
          }
        }

        // Priority 3 (highest): doing_reset clears reset_idx
        if (q.loop_doing_reset) {
          d.loop_entries[w].at(q.loop_reset_idx) = Q::LoopEntry{};
        }
      }
      d.loop_f4_fire = next_f4_fire;

      if (reset) {
        d.loop_doing_reset = 1u;
        d.loop_reset_idx = 0u;
      } else {
        d.loop_reset_idx = (uint8_t)((q.loop_reset_idx + q.loop_doing_reset) & (Q::kLoopSets - 1));
        if (q.loop_reset_idx == (Q::kLoopSets - 1)) d.loop_doing_reset = 0u;
      }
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
static_assert(std::is_same_v<BranchPredictor::In, BranchPredictor_In> && std::is_same_v<BranchPredictor::Out, BranchPredictor_Out> && BranchPredictor::kFrameV3, "BranchPredictor: the generated frame was changed");
