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
  // Top-level BranchPredictor & shared BranchPredictorBank pipeline (unreset)
  uint64_t bp_f1_ghist{};
  uint64_t bp_f1_pc{};
  uint64_t bp_f2_pc{};
  uint64_t bp_f3_pc{};
  uint64_t s1_idx{};
  uint64_t s2_idx{};
  bool s1_valid{};
  bool s2_valid{};
  bool s3_valid{};
  uint8_t s1_mask{};
  uint8_t s2_mask{};
  uint8_t s3_mask{};
  uint64_t s1_pc{};

  bool s1_upd_valid{};
  bool s1_upd_is_mispredict{};
  bool s1_upd_is_repair{};
  uint8_t s1_upd_btb_mispredicts{};
  uint64_t s1_upd_pc{};
  uint64_t s1_upd_idx{};
  uint8_t s1_upd_br_mask{};
  bool s1_upd_cfi_idx_valid{};
  uint8_t s1_upd_cfi_idx_bits{};
  bool s1_upd_cfi_taken{};
  bool s1_upd_cfi_mispredicted{};
  bool s1_upd_cfi_is_br{};
  bool s1_upd_cfi_is_jal{};
  uint64_t s1_upd_ghist{};
  uint64_t s1_upd_target{};
  llmcpp::u128 s1_upd_meta{};

  // FAMicroBTBBranchPredictorBank (ubtb, 16 ways x 4 lanes)
  struct UbtbWayMeta {
    uint8_t is_br[4]{};
    uint8_t ctr[4]{};
    uint64_t tag[4]{};
  };
  struct UbtbWayData {
    uint16_t offset[4]{};
  };
  llmcpp::DArr<UbtbWayMeta, 16> ubtb_meta{};
  llmcpp::DArr<UbtbWayData, 16> ubtb_btb{};
  uint8_t ubtb_f2_pc_valid{};
  uint8_t ubtb_f2_is_br{};
  uint8_t ubtb_f2_is_jal{};
  uint64_t ubtb_f2_pc_bits[4]{};
  uint8_t ubtb_f3_pc_valid{};
  uint8_t ubtb_f3_is_br{};
  uint8_t ubtb_f3_is_jal{};
  uint64_t ubtb_f3_pc_bits[4]{};
  uint8_t ubtb_f2_meta{};
  uint8_t ubtb_f3_meta{};

  // BIMBranchPredictorBank (bim, 2048 sets x 4 lanes)
  struct TagBimData {};
  bool bim_doing_reset{};
  uint16_t bim_reset_idx{};
  llmcpp::Sram<uint8_t, 2048, 1, TagBimData> bim_data{};
  bool bim_r0_en_d0{};
  uint16_t bim_r0_addr_d0{};
  uint8_t bim_s2_req_rdata{};
  uint16_t bim_wrbypass_idxs[2]{};
  uint8_t bim_wrbypass[2]{};
  uint8_t bim_wrbypass_enq_idx{};
  uint8_t bim_f3_taken{};
  uint8_t bim_f3_meta{};

  // BTBBranchPredictorBank (btb, 128 sets x 2 ways x 4 lanes + 128 ebtb)
  struct BtbMetaRow { uint32_t lane[4]{}; };
  struct BtbDataRow { uint16_t lane[4]{}; };
  struct TagBtbMeta0 {}; struct TagBtbMeta1 {};
  struct TagBtbData0 {}; struct TagBtbData1 {};
  struct TagBtbEbtb {};
  bool btb_doing_reset{};
  uint8_t btb_reset_idx{};
  bool btb_r0_en_d0{};
  uint8_t btb_r0_addr_d0{};
  llmcpp::Sram<BtbMetaRow, 128, 1, TagBtbMeta0> btb_meta0{};
  llmcpp::Sram<BtbMetaRow, 128, 1, TagBtbMeta1> btb_meta1{};
  llmcpp::Sram<BtbDataRow, 128, 1, TagBtbData0> btb_data0{};
  llmcpp::Sram<BtbDataRow, 128, 1, TagBtbData1> btb_data1{};
  llmcpp::Sram<uint64_t, 128, 1, TagBtbEbtb> btb_ebtb{};
  uint8_t btb_f2_hits{};
  uint8_t btb_f2_pc_valid{};
  uint8_t btb_f2_is_br{};
  uint8_t btb_f2_is_jal{};
  uint8_t btb_f2_set_taken{};
  uint64_t btb_f2_pc_bits[4]{};
  uint8_t btb_f3_hits{};
  uint8_t btb_f3_pc_valid{};
  uint8_t btb_f3_is_br{};
  uint8_t btb_f3_is_jal{};
  uint8_t btb_f3_set_taken{};
  uint64_t btb_f3_pc_bits[4]{};
  bool btb_f2_meta{};
  bool btb_f3_meta{};

  // TageBranchPredictorBank (6 tables + 6-bit LFSR)
  struct TageRow { uint16_t lane[4]{}; };
  template <int NRows, class TagT, class TagH, class TagL>
  struct TageTableState {
    bool doing_reset{};
    uint8_t reset_idx{};
    uint32_t clear_u_ctr{};
    uint16_t s2_tag{};
    bool r0_en_d0{};
    uint8_t r0_addr_d0{};
    llmcpp::Sram<TageRow, NRows, 1, TagT> table{};
    llmcpp::Sram<uint8_t, NRows, 1, TagH> hi_us{};
    llmcpp::Sram<uint8_t, NRows, 1, TagL> lo_us{};
    uint8_t f3_valid{};
    uint8_t f3_u{};
    uint16_t f3_ctr{};
    uint16_t wrbypass_tags[2]{};
    uint8_t wrbypass_idxs[2]{};
    uint16_t wrbypass[2]{};
    uint8_t wrbypass_enq_idx{};
    uint8_t upd_mask{};
    uint8_t upd_taken{};
    uint8_t upd_alloc{};
    uint8_t upd_u_mask{};
    uint8_t upd_u{};
  };
  struct TT0T {}; struct TT0H {}; struct TT0L {};
  struct TT1T {}; struct TT1H {}; struct TT1L {};
  struct TT2T {}; struct TT2H {}; struct TT2L {};
  struct TT3T {}; struct TT3H {}; struct TT3L {};
  struct TT4T {}; struct TT4H {}; struct TT4L {};
  struct TT5T {}; struct TT5H {}; struct TT5L {};
  TageTableState<128, TT0T, TT0H, TT0L> tt0{};
  TageTableState<128, TT1T, TT1H, TT1L> tt1{};
  TageTableState<256, TT2T, TT2H, TT2L> tt2{};
  TageTableState<256, TT3T, TT3H, TT3L> tt3{};
  TageTableState<128, TT4T, TT4H, TT4L> tt4{};
  TageTableState<128, TT5T, TT5H, TT5L> tt5{};
  uint16_t tage_upd_old_ctr{};
  uint64_t tage_upd_pc{};
  uint64_t tage_upd_hist{};
  uint8_t tage_lfsr{};

  // LoopBranchPredictorBank (4 columns x 16 entries)
  struct LoopEntry {
    uint16_t tag{};
    uint8_t conf{};
    uint8_t age{};
    uint16_t p_cnt{};
    uint16_t s_cnt{};
  };
  struct LoopColState {
    bool doing_reset{};
    uint8_t reset_idx{};
    llmcpp::DArr<LoopEntry, 16> entries{};
    LoopEntry f3_entry{};
    uint64_t f3_idx{};
    bool f4_fire{};
    LoopEntry f4_entry{};
    uint16_t f4_tag{};
    uint16_t f4_scnt{};
    uint64_t f4_idx{};
  };
  LoopColState loop_col0{};
  LoopColState loop_col1{};
  LoopColState loop_col2{};
  LoopColState loop_col3{};
  uint8_t loop_f3_pred_br{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
  uint8_t ubtb_f1_pc_valid{};
  uint8_t ubtb_f1_is_br{};
  uint8_t ubtb_f1_is_jal{};
  uint64_t ubtb_f1_pc_bits[4]{};
  uint8_t ubtb_s1_meta{};
  uint8_t bim_s2_resp{};
  uint8_t btb_out_f2_pc_valid{};
  uint8_t btb_out_f2_is_br{};
  uint8_t btb_out_f2_is_jal{};
  uint64_t btb_out_f2_pc_bits[4]{};
  uint16_t loop_f3_scnt[4]{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
  // Models BOOM v3 BranchPredictor (predictor.scala, composer.scala, faubtb.scala, bim.scala, btb.scala, tage.scala, loop.scala).
  // Single-bank (kFetchWidth=4, kBankWidth=4, kVAddrBits=40): ph_state emits f1/f2/f3 predictions & f3_meta; ph_next updates pipelines, SRAMs, & tables.
  static constexpr int kFetchWidth = boom_cfg::kFetchWidth;
  static constexpr int kFetchBytes = kFetchWidth * (boom_cfg::kInstBits / 8);
  static constexpr int kBankWidth = kFetchWidth;
  static constexpr int kVAddrBits = 40;
  static constexpr int kFetchIdxBits = kVAddrBits - chisel::log2ceil(kFetchBytes);
  static constexpr uint64_t kPcMask = chisel::low_mask(kVAddrBits);
  static constexpr uint64_t kFetchIdxMask = chisel::low_mask(kFetchIdxBits);

  // Sign-extend W-bit unsigned value to 64-bit unsigned (for 40-bit modular PC addition)
  template <int W>
  LLMCPP_HELPER uint64_t sext_u64(uint64_t v) {
    uint64_t m = chisel::low_mask(W);
    v &= m;
    return (v & (1ull << (W - 1))) ? (v | ~m) : v;
  }

  // Sign-extend W-bit unsigned value to int64_t
  template <int W>
  LLMCPP_HELPER int64_t sext_i64(uint64_t v) {
    uint64_t u = sext_u64<W>(v);
    return int64_t(u);
  }

  // bim.scala:36 / faubtb.scala:29 2-bit saturating counter update
  LLMCPP_HELPER uint8_t bim_write(uint8_t v, bool taken) {
    v &= 3u;
    if (v == 3u && taken) return 3u;
    if (v == 0u && !taken) return 0u;
    return taken ? uint8_t(v + 1u) : uint8_t(v - 1u);
  }

  // tage.scala:58 3-bit saturating counter update
  LLMCPP_HELPER uint8_t tage_inc_ctr(uint8_t ctr, bool taken) {
    ctr &= 7u;
    if (!taken) return (ctr == 0u) ? 0u : uint8_t(ctr - 1u);
    return (ctr == 7u) ? 7u : uint8_t(ctr + 1u);
  }

  // tage.scala:206 2-bit useful counter update
  LLMCPP_HELPER uint8_t tage_inc_u(uint8_t u, bool alt_differs, bool mispredict) {
    u &= 3u;
    if (!alt_differs) return u;
    if (mispredict) return (u == 0u) ? 0u : uint8_t(u - 1u);
    return (u == 3u) ? 3u : uint8_t(u + 1u);
  }

  // tage.scala:44 fold hist[histLength-1:0] into L-bit chunks XORed together
  template <int HistLen, int L>
  LLMCPP_HELPER uint16_t tage_folded_hist(uint64_t hist) {
    uint64_t h = (HistLen >= 64) ? hist : (hist & chisel::low_mask(HistLen));
    uint16_t res = 0;
    uint16_t mask = uint16_t(chisel::low_mask(L));
    constexpr int kChunks = (HistLen + L - 1) / L;
    for (int i = 0; i < kChunks; ++i) {
      res ^= uint16_t((h >> (i * L)) & mask);
    }
    return res & mask;
  }

  // tage.scala:51 compute (idx, tag) from unhashed_idx and ghist
  template <int HistLen, int TagSz, int NRows>
  LLMCPP_HELPER void tage_tag_hash(uint64_t unhashed_idx, uint64_t hist, uint16_t& idx, uint16_t& tag) {
    constexpr int kIdxBits = chisel::log2ceil(NRows);
    uint16_t idx_hist = tage_folded_hist<HistLen, kIdxBits>(hist);
    idx = uint16_t((unhashed_idx ^ idx_hist) & chisel::low_mask(kIdxBits));
    uint16_t tag_hist = tage_folded_hist<HistLen, TagSz>(hist);
    tag = uint16_t(((unhashed_idx >> kIdxBits) ^ tag_hist) & chisel::low_mask(TagSz));
  }

  // PriorityEncoder on 6 bits matching CIRCT PriorityMux default=7 ({1, ~x[5], 1})
  LLMCPP_HELPER uint8_t pri_enc_6(uint8_t x) {
    x &= 0x3Fu;
    if (x == 0u) return 7u;
    return uint8_t(chisel::PriorityEncoder<6>(x));
  }

  // faubtb.scala:87 4-bit XOR fold of 65 x 37-bit fields (s1_idx + 16x4 meta tags)
  LLMCPP_HELPER uint8_t ubtb_alloc_way(const Q& q) {
    auto fold37_at = [](uint64_t v, int shift) -> uint8_t {
      uint64_t x = (v & kFetchIdxMask) << shift;
      uint64_t r = x ^ (x >> 4) ^ (x >> 8) ^ (x >> 12) ^ (x >> 16) ^ (x >> 20) ^ (x >> 24) ^ (x >> 28) ^ (x >> 32) ^ (x >> 36);
      return uint8_t(r & 0xFu);
    };
    uint8_t acc = fold37_at(q.s1_idx, 0);
    int k = 1;
    for (int way = 0; way < 16; ++way) {
      const auto& m = q.ubtb_meta[way];
      for (int w = 0; w < kBankWidth; ++w) {
        acc ^= fold37_at(m.tag[w], k & 3);
        ++k;
      }
    }
    return acc & 0xFu;
  }

  // faubtb.scala:58-97 evaluate f1 response and s1_meta
  LLMCPP_HELPER void ubtb_eval_f1(const Q& q, Tmp& t, Out_S& out) {
    uint16_t all_hit_oh = 0;
    uint8_t hits = 0;
    uint64_t req_tag = q.s1_idx & kFetchIdxMask;
    for (int w = 0; w < kBankWidth; ++w) {
      uint16_t hit_oh = 0;
      for (int way = 0; way < 16; ++way) {
        if (q.ubtb_meta[way].tag[w] == req_tag) hit_oh |= uint16_t(1u << way);
      }
      bool hit = (hit_oh != 0);
      uint8_t hit_way = uint8_t(chisel::PriorityEncoder<16>(hit_oh));
      all_hit_oh |= hit_oh;
      if (hit) hits |= uint8_t(1u << w);

      const auto& em = q.ubtb_meta[hit_way];
      const auto& eb = q.ubtb_btb[hit_way];
      bool pc_valid = q.s1_valid && hit;
      uint64_t pc_bits = (q.s1_pc + uint64_t(w << 1) + sext_u64<13>(eb.offset[w])) & kPcMask;
      bool is_br = pc_valid && (em.is_br[w] != 0);
      bool is_jal = pc_valid && (em.is_br[w] == 0);
      bool taken = (em.is_br[w] == 0) || ((em.ctr[w] >> 1) & 1u);

      if (pc_valid) t.ubtb_f1_pc_valid |= uint8_t(1u << w);
      if (is_br) t.ubtb_f1_is_br |= uint8_t(1u << w);
      if (is_jal) t.ubtb_f1_is_jal |= uint8_t(1u << w);
      t.ubtb_f1_pc_bits[w] = pc_bits;

      boom::MicroOp uop{};
      uop.is_br = is_br ? 1u : 0u;
      uop.is_jal = is_jal ? 1u : 0u;
      uop.taken = taken ? 1u : 0u;
      if (w == 0) {
        BranchPredictor_io::store_io_resp_f1_preds_0(out, uop);
        out.io_resp_f1_preds_0_predicted_pc_valid = pc_valid ? 1u : 0u;
        out.io_resp_f1_preds_0_predicted_pc_bits = pc_bits;
      } else if (w == 1) {
        BranchPredictor_io::store_io_resp_f1_preds_1(out, uop);
        out.io_resp_f1_preds_1_predicted_pc_valid = pc_valid ? 1u : 0u;
        out.io_resp_f1_preds_1_predicted_pc_bits = pc_bits;
      } else if (w == 2) {
        BranchPredictor_io::store_io_resp_f1_preds_2(out, uop);
        out.io_resp_f1_preds_2_predicted_pc_valid = pc_valid ? 1u : 0u;
        out.io_resp_f1_preds_2_predicted_pc_bits = pc_bits;
      } else {
        BranchPredictor_io::store_io_resp_f1_preds_3(out, uop);
        out.io_resp_f1_preds_3_predicted_pc_valid = pc_valid ? 1u : 0u;
        out.io_resp_f1_preds_3_predicted_pc_bits = pc_bits;
      }
    }
    uint8_t write_way = (hits != 0) ? uint8_t(chisel::PriorityEncoder<16>(all_hit_oh)) : ubtb_alloc_way(q);
    t.ubtb_s1_meta = uint8_t((hits << 4) | (write_way & 0xFu));
  }

  // tage.scala:94-171 update one TageTable instance
  template <int HistLen, int TagSz, int NRows, class TT>
  LLMCPP_HELPER void tage_table_next(const In& in, const TT& tq, TT& td,
                                     uint64_t f1_pc, bool f1_valid, uint64_t f1_ghist,
                                     uint64_t upd_pc, uint64_t upd_hist, uint16_t upd_old_ctr,
                                     uint8_t next_upd_mask, uint8_t next_upd_taken, uint8_t next_upd_alloc,
                                     uint8_t next_upd_u_mask, uint8_t next_upd_u) {
    constexpr int kIdxBits = chisel::log2ceil(NRows);
    constexpr uint32_t kRowMask = uint32_t(NRows - 1);
    constexpr uint32_t kClearWidth = 11u + kIdxBits + 1u;
    constexpr uint32_t kClearMask = (1u << kClearWidth) - 1u;
    constexpr uint16_t kTagMask = uint16_t(chisel::low_mask(TagSz));

    if (in.reset) {
      td.doing_reset = true;
      td.reset_idx = 0;
      td.clear_u_ctr = 0;
      td.wrbypass_enq_idx = 0;
    } else {
      td.doing_reset = tq.doing_reset && (tq.reset_idx != kRowMask);
      td.reset_idx = uint8_t((tq.reset_idx + (tq.doing_reset ? 1u : 0u)) & kRowMask);
      td.clear_u_ctr = tq.doing_reset ? 1u : ((tq.clear_u_ctr + 1u) & kClearMask);
    }

    // s1 read address/tag -> s2
    uint16_t s1_idx = 0, s1_tag = 0;
    tage_tag_hash<HistLen, TagSz, NRows>(f1_pc >> 3, f1_ghist, s1_idx, s1_tag);
    td.s2_tag = s1_tag;
    td.r0_en_d0 = f1_valid;
    td.r0_addr_d0 = uint8_t(s1_idx & kRowMask);

    // s2 read result -> f3
    uint8_t rhi = tq.r0_en_d0 ? tq.hi_us.read(tq.r0_addr_d0) : 0u;
    uint8_t rlo = tq.r0_en_d0 ? tq.lo_us.read(tq.r0_addr_d0) : 0u;
    typename Q::TageRow rt{};
    if (tq.r0_en_d0) rt = tq.table.read(tq.r0_addr_d0);

    uint8_t f3v = 0, f3u = 0;
    uint16_t f3c = 0;
    for (int w = 0; w < kBankWidth; ++w) {
      uint16_t e = rt.lane[w];
      bool ev = ((e >> (TagSz + 3)) & 1u) != 0;
      uint16_t etag = uint16_t((e >> 3) & kTagMask);
      uint16_t ectr = uint16_t(e & 7u);
      if (ev && (etag == tq.s2_tag) && !tq.doing_reset) f3v |= uint8_t(1u << w);
      uint8_t uval = uint8_t((((rhi >> w) & 1u) << 1) | ((rlo >> w) & 1u));
      f3u |= uint8_t(uval << (2 * w));
      f3c |= uint16_t(ectr << (3 * w));
    }
    td.f3_valid = f3v;
    td.f3_u = f3u;
    td.f3_ctr = f3c;

    // Update SRAMs & wrbypass
    uint16_t u_idx = 0, u_tag = 0;
    tage_tag_hash<HistLen, TagSz, NRows>(upd_pc >> 3, upd_hist, u_idx, u_tag);

    bool wb_hit0 = !tq.doing_reset && (tq.wrbypass_tags[0] == u_tag) && (tq.wrbypass_idxs[0] == u_idx);
    bool wb_hit1 = !tq.doing_reset && (tq.wrbypass_tags[1] == u_tag) && (tq.wrbypass_idxs[1] == u_idx);
    bool wb_hit = wb_hit0 || wb_hit1;
    int wb_idx = wb_hit0 ? 0 : 1;

    uint8_t new_ctrs[4]{};
    for (int w = 0; w < kBankWidth; ++w) {
      bool taken = ((tq.upd_taken >> w) & 1u) != 0;
      bool alloc = ((tq.upd_alloc >> w) & 1u) != 0;
      uint8_t old_c = wb_hit ? uint8_t((tq.wrbypass[wb_idx] >> (3 * w)) & 7u)
                             : uint8_t((upd_old_ctr >> (3 * w)) & 7u);
      new_ctrs[w] = alloc ? (taken ? 4u : 3u) : tage_inc_ctr(old_c, taken);
    }

    if (tq.doing_reset) {
      td.table.write(tq.reset_idx, typename Q::TageRow{});
    } else if (tq.upd_mask != 0) {
      typename Q::TageRow cur = tq.table.read(u_idx);
      for (int w = 0; w < kBankWidth; ++w) {
        if ((tq.upd_mask >> w) & 1u) {
          cur.lane[w] = uint16_t((1u << (TagSz + 3)) | (uint16_t(u_tag) << 3) | new_ctrs[w]);
        }
      }
      td.table.write(u_idx, cur);
    }

    bool doing_clear_u = (tq.clear_u_ctr & 0x7FFu) == 0u;
    bool doing_clear_u_hi = doing_clear_u && (((tq.clear_u_ctr >> (11 + kIdxBits)) & 1u) != 0);
    bool doing_clear_u_lo = doing_clear_u && (((tq.clear_u_ctr >> (11 + kIdxBits)) & 1u) == 0);
    uint8_t clear_u_idx = uint8_t((tq.clear_u_ctr >> 11) & kRowMask);

    if (tq.doing_reset) {
      td.hi_us.write(tq.reset_idx, 0u);
      td.lo_us.write(tq.reset_idx, 0u);
    } else {
      if (doing_clear_u_hi) {
        td.hi_us.write(clear_u_idx, 0u);
      } else if (tq.upd_u_mask != 0) {
        uint8_t cur = tq.hi_us.read(u_idx);
        for (int w = 0; w < kBankWidth; ++w) {
          if ((tq.upd_u_mask >> w) & 1u) {
            uint8_t b = uint8_t((tq.upd_u >> (2 * w + 1)) & 1u);
            cur = uint8_t((cur & ~(1u << w)) | (b << w));
          }
        }
        td.hi_us.write(u_idx, cur);
      }
      if (doing_clear_u_lo) {
        td.lo_us.write(clear_u_idx, 0u);
      } else if (tq.upd_u_mask != 0) {
        uint8_t cur = tq.lo_us.read(u_idx);
        for (int w = 0; w < kBankWidth; ++w) {
          if ((tq.upd_u_mask >> w) & 1u) {
            uint8_t b = uint8_t((tq.upd_u >> (2 * w)) & 1u);
            cur = uint8_t((cur & ~(1u << w)) | (b << w));
          }
        }
        td.lo_us.write(u_idx, cur);
      }
    }

    if (tq.upd_mask != 0) {
      uint16_t packed_ctrs = uint16_t(new_ctrs[0] | (new_ctrs[1] << 3) | (new_ctrs[2] << 6) | (new_ctrs[3] << 9));
      if (wb_hit) {
        td.wrbypass[wb_idx] = packed_ctrs;
      } else {
        int eidx = tq.wrbypass_enq_idx & 1;
        td.wrbypass[eidx] = packed_ctrs;
        td.wrbypass_tags[eidx] = u_tag;
        td.wrbypass_idxs[eidx] = uint8_t(u_idx);
        if (!in.reset) td.wrbypass_enq_idx = uint8_t(tq.wrbypass_enq_idx ^ 1u);
      }
    }

    td.upd_mask = next_upd_mask;
    td.upd_taken = next_upd_taken;
    td.upd_alloc = next_upd_alloc;
    td.upd_u_mask = next_upd_u_mask;
    td.upd_u = next_upd_u;
  }

  // loop.scala:48-152 update one LoopBranchPredictorColumn instance
  LLMCPP_HELPER void loop_col_next(const In& in, const Q::LoopColState& cq, Q::LoopColState& cd,
                                   uint64_t f2_idx, uint16_t f3_scnt, uint16_t f3_tag,
                                   bool f3_req_fire, bool upd_mispredict, bool upd_repair,
                                   uint64_t upd_idx, uint16_t upd_scnt) {
    if (in.reset) {
      cd.doing_reset = true;
      cd.reset_idx = 0;
    } else {
      cd.doing_reset = cq.doing_reset && (cq.reset_idx != 15u);
      cd.reset_idx = uint8_t((cq.reset_idx + (cq.doing_reset ? 1u : 0u)) & 0xFu);
    }

    // f2 -> f3 pipeline
    Q::LoopEntry f2e = cq.entries[f2_idx & 0xFu];
    if (upd_repair && (upd_idx == f2_idx)) {
      f2e.s_cnt = upd_scnt;
    } else if (upd_mispredict && (upd_idx == f2_idx)) {
      f2e.s_cnt = 0;
    }
    cd.f3_entry = f2e;
    cd.f3_idx = f2_idx;

    // f3 -> f4 pipeline
    cd.f4_fire = f3_req_fire;
    cd.f4_entry = cq.f3_entry;
    cd.f4_tag = f3_tag;
    cd.f4_scnt = f3_scnt;
    cd.f4_idx = cq.f3_idx;

    // entries updates (exact LoopBranchPredictorColumn.sv priority)
    uint8_t f4_slot = uint8_t(cq.f4_idx & 0xFu);
    bool f4_hit = cq.f4_fire && (cq.f4_entry.tag == cq.f4_tag);
    if (f4_hit) {
      bool hit_loop = (cq.f4_scnt == cq.f4_entry.p_cnt) && (cq.f4_entry.conf == 7u);
      uint16_t next_scnt = hit_loop ? 0u : uint16_t((cq.f4_scnt + 1u) & 0x3FFu);
      uint8_t next_age = (hit_loop || cq.f4_entry.age == 7u) ? 7u : uint8_t(cq.f4_entry.age + 1u);
      cd.entries.update(f4_slot, [&](auto& e) {
        e.s_cnt = next_scnt;
        e.age = next_age;
      });
    }

    uint8_t u_slot = uint8_t(upd_idx & 0xFu);
    uint16_t u_tag = uint16_t((upd_idx >> 4) & 0x3FFu);
    if (!cq.doing_reset) {
      if (upd_mispredict) {
        Q::LoopEntry we = cq.entries[u_slot];
        bool tag_match = (we.tag == u_tag);
        bool ctr_match = (we.p_cnt == upd_scnt);
        if (we.conf == 7u && tag_match) {
          we.s_cnt = 0;
          we.conf = 0;
        } else if (we.conf == 7u && !tag_match) {
          // keep
        } else if (we.conf != 0u && tag_match && ctr_match) {
          we.conf = uint8_t((we.conf + 1u) & 7u);
          we.s_cnt = 0;
        } else if (we.conf != 0u && tag_match && !ctr_match) {
          we.conf = 0;
          we.s_cnt = 0;
          we.p_cnt = upd_scnt;
        } else if (we.conf != 0u && !tag_match && we.age == 0u) {
          we.tag = u_tag;
          we.conf = 1;
          we.s_cnt = 0;
          we.p_cnt = upd_scnt;
        } else if (we.conf != 0u && !tag_match && we.age != 0u) {
          we.age = uint8_t(we.age - 1u);
        } else if (we.conf == 0u && tag_match && ctr_match) {
          we.conf = 1;
          we.age = 7;
          we.s_cnt = 0;
        } else if (we.conf == 0u && tag_match && !ctr_match) {
          we.p_cnt = upd_scnt;
          we.age = 7;
          we.s_cnt = 0;
        } else if (we.conf == 0u && !tag_match) {
          we.tag = u_tag;
          we.conf = 1;
          we.age = 7;
          we.s_cnt = 0;
          we.p_cnt = upd_scnt;
        }
        cd.entries.set(u_slot, we);
      } else if (upd_repair) {
        const auto& e = cq.entries[u_slot];
        if ((e.tag == u_tag) && !(cq.f4_fire && (upd_idx == cq.f4_idx))) {
          cd.entries.update(u_slot, [&](auto& w) { w.s_cnt = upd_scnt; });
        }
      }
    }

    if (cq.doing_reset) {
      cd.entries.set(cq.reset_idx, Q::LoopEntry{});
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
  // f1: FAMicroBTB combinational lookup
  ubtb_eval_f1(q, t, out);

  // f2: BIM taken + BTB target/type override over uBTB f2
  uint8_t bim_s2 = 0;
  for (int w = 0; w < kBankWidth; ++w) {
    bool bim_taken = q.s2_valid && (((q.bim_s2_req_rdata >> (2 * w + 1)) & 1u) != 0) && !q.bim_doing_reset;
    if (bim_taken) bim_s2 |= uint8_t(1u << w);

    bool btb_hit = ((q.btb_f2_hits >> w) & 1u) != 0;
    bool pc_valid = btb_hit ? (((q.btb_f2_pc_valid >> w) & 1u) != 0) : (((q.ubtb_f2_pc_valid >> w) & 1u) != 0);
    uint64_t pc_bits = btb_hit ? q.btb_f2_pc_bits[w] : q.ubtb_f2_pc_bits[w];
    bool is_br = btb_hit ? (((q.btb_f2_is_br >> w) & 1u) != 0) : (((q.ubtb_f2_is_br >> w) & 1u) != 0);
    bool is_jal = btb_hit ? (((q.btb_f2_is_jal >> w) & 1u) != 0) : (((q.ubtb_f2_is_jal >> w) & 1u) != 0);
    bool taken = (((q.btb_f2_set_taken >> w) & 1u) != 0) ? true : bim_taken;

    if (pc_valid) t.btb_out_f2_pc_valid |= uint8_t(1u << w);
    if (is_br) t.btb_out_f2_is_br |= uint8_t(1u << w);
    if (is_jal) t.btb_out_f2_is_jal |= uint8_t(1u << w);
    t.btb_out_f2_pc_bits[w] = pc_bits;

    boom::MicroOp uop{};
    uop.is_br = is_br ? 1u : 0u;
    uop.is_jal = is_jal ? 1u : 0u;
    uop.taken = taken ? 1u : 0u;
    if (w == 0) {
      BranchPredictor_io::store_io_resp_f2_preds_0(out, uop);
      out.io_resp_f2_preds_0_predicted_pc_valid = pc_valid ? 1u : 0u;
      out.io_resp_f2_preds_0_predicted_pc_bits = pc_bits;
    } else if (w == 1) {
      BranchPredictor_io::store_io_resp_f2_preds_1(out, uop);
      out.io_resp_f2_preds_1_predicted_pc_valid = pc_valid ? 1u : 0u;
      out.io_resp_f2_preds_1_predicted_pc_bits = pc_bits;
    } else if (w == 2) {
      BranchPredictor_io::store_io_resp_f2_preds_2(out, uop);
      out.io_resp_f2_preds_2_predicted_pc_valid = pc_valid ? 1u : 0u;
      out.io_resp_f2_preds_2_predicted_pc_bits = pc_bits;
    } else {
      BranchPredictor_io::store_io_resp_f2_preds_3(out, uop);
      out.io_resp_f2_preds_3_predicted_pc_valid = pc_valid ? 1u : 0u;
      out.io_resp_f2_preds_3_predicted_pc_bits = pc_bits;
    }
  }
  t.bim_s2_resp = bim_s2;

  // f3: BTB -> TAGE -> Loop + meta packing
  out.io_resp_f3_pc = q.bp_f3_pc;

  uint8_t tt_valid[6] = { q.tt0.f3_valid, q.tt1.f3_valid, q.tt2.f3_valid, q.tt3.f3_valid, q.tt4.f3_valid, q.tt5.f3_valid };
  uint8_t tt_u[6] = { q.tt0.f3_u, q.tt1.f3_u, q.tt2.f3_u, q.tt3.f3_u, q.tt4.f3_u, q.tt5.f3_u };
  uint16_t tt_ctr[6] = { q.tt0.f3_ctr, q.tt1.f3_ctr, q.tt2.f3_ctr, q.tt3.f3_ctr, q.tt4.f3_ctr, q.tt5.f3_ctr };

  uint64_t tage_meta = 0;
  uint64_t loop_meta = 0;

  for (int w = 0; w < kBankWidth; ++w) {
    bool btb_hit = ((q.btb_f3_hits >> w) & 1u) != 0;
    bool pc_valid = btb_hit ? (((q.btb_f3_pc_valid >> w) & 1u) != 0) : (((q.ubtb_f3_pc_valid >> w) & 1u) != 0);
    uint64_t pc_bits = btb_hit ? q.btb_f3_pc_bits[w] : q.ubtb_f3_pc_bits[w];
    bool is_br = btb_hit ? (((q.btb_f3_is_br >> w) & 1u) != 0) : (((q.ubtb_f3_is_br >> w) & 1u) != 0);
    bool is_jal = btb_hit ? (((q.btb_f3_is_jal >> w) & 1u) != 0) : (((q.ubtb_f3_is_jal >> w) & 1u) != 0);
    bool base_taken = (((q.btb_f3_set_taken >> w) & 1u) != 0) ? true : (((q.bim_f3_taken >> w) & 1u) != 0);

    // TAGE prediction & metadata
    bool altpred = base_taken;
    bool final_altpred = base_taken;
    bool provided = false;
    uint8_t provider = 0;
    bool tage_taken = base_taken;
    uint8_t alloc_slots = 0;
    for (int i = 0; i < 6; ++i) {
      bool hit = ((tt_valid[i] >> w) & 1u) != 0;
      uint8_t ctr = uint8_t((tt_ctr[i] >> (3 * w)) & 7u);
      uint8_t u = uint8_t((tt_u[i] >> (2 * w)) & 3u);
      if (hit) {
        tage_taken = (ctr == 3u || ctr == 4u) ? altpred : ((ctr >> 2) & 1u);
        final_altpred = altpred;
      }
      if (!hit && u == 0u) alloc_slots |= uint8_t(1u << i);
      provided = provided || hit;
      if (hit) provider = uint8_t(i);
      altpred = hit ? (((ctr >> 2) & 1u) != 0) : altpred;
    }
    if (provided) alloc_slots &= uint8_t(~((1u << (provider + 1u)) - 1u));
    uint8_t first_entry = pri_enc_6(alloc_slots);
    uint8_t masked_entry = pri_enc_6(alloc_slots & q.tage_lfsr);
    uint8_t alloc_entry = (masked_entry < 6u && ((alloc_slots >> masked_entry) & 1u)) ? masked_entry : first_entry;
    bool alloc_valid = (alloc_slots != 0u);
    bool alt_differs = (final_altpred != tage_taken);
    uint8_t prov_u = uint8_t((tt_u[provider] >> (2 * w)) & 3u);
    uint8_t prov_ctr = uint8_t((tt_ctr[provider] >> (3 * w)) & 7u);

    tage_meta |= (uint64_t(provided ? 1u : 0u) << (43 + 4 * w)) | (uint64_t(provider) << (40 + 4 * w));
    tage_meta |= (uint64_t(alt_differs ? 1u : 0u) << (36 + w));
    tage_meta |= (uint64_t(prov_u) << (28 + 2 * w));
    tage_meta |= (uint64_t(prov_ctr) << (16 + 3 * w));
    tage_meta |= (uint64_t(alloc_valid ? 1u : 0u) << (3 + 4 * w)) | (uint64_t(alloc_entry) << (4 * w));

    // Loop prediction & metadata
    const auto& col = (w == 0) ? q.loop_col0 : (w == 1) ? q.loop_col1 : (w == 2) ? q.loop_col2 : q.loop_col3;
    bool upd_repair = q.s1_upd_valid && (((q.s1_upd_br_mask >> w) & 1u) != 0) && q.s1_upd_is_repair;
    uint16_t upd_scnt = uint16_t(uint64_t(q.s1_upd_meta >> (73 + 10 * w)) & 0x3FFu);
    uint16_t f3_scnt = (upd_repair && (q.s1_upd_idx == col.f3_idx)) ? upd_scnt : col.f3_entry.s_cnt;
    uint16_t f3_tag = uint16_t((col.f3_idx >> 4) & 0x3FFu);
    bool loop_taken = (col.f3_entry.tag == f3_tag && f3_scnt == col.f3_entry.p_cnt && col.f3_entry.conf == 7u) ? !tage_taken : tage_taken;
    t.loop_f3_scnt[w] = f3_scnt;
    loop_meta |= (uint64_t(f3_scnt) << (10 * w));

    boom::MicroOp uop{};
    uop.is_br = is_br ? 1u : 0u;
    uop.is_jal = is_jal ? 1u : 0u;
    uop.taken = loop_taken ? 1u : 0u;
    if (w == 0) {
      BranchPredictor_io::store_io_resp_f3_preds_0(out, uop);
      out.io_resp_f3_preds_0_predicted_pc_valid = pc_valid ? 1u : 0u;
      out.io_resp_f3_preds_0_predicted_pc_bits = pc_bits;
    } else if (w == 1) {
      BranchPredictor_io::store_io_resp_f3_preds_1(out, uop);
      out.io_resp_f3_preds_1_predicted_pc_valid = pc_valid ? 1u : 0u;
      out.io_resp_f3_preds_1_predicted_pc_bits = pc_bits;
    } else if (w == 2) {
      BranchPredictor_io::store_io_resp_f3_preds_2(out, uop);
      out.io_resp_f3_preds_2_predicted_pc_valid = pc_valid ? 1u : 0u;
      out.io_resp_f3_preds_2_predicted_pc_bits = pc_bits;
    } else {
      BranchPredictor_io::store_io_resp_f3_preds_3(out, uop);
      out.io_resp_f3_preds_3_predicted_pc_valid = pc_valid ? 1u : 0u;
      out.io_resp_f3_preds_3_predicted_pc_bits = pc_bits;
    }
  }

  out.io_resp_f3_meta_0 = llmcpp::u128(q.bim_f3_meta)
                        | (llmcpp::u128(q.ubtb_f3_meta) << 8)
                        | (llmcpp::u128(q.btb_f3_meta ? 1u : 0u) << 16)
                        | (llmcpp::u128(tage_meta) << 17)
                        | (llmcpp::u128(loop_meta) << 73);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
  // Top-level & shared BranchPredictorBank pipelines (unreset)
  bool f0_valid = (in.io_f0_req_valid & 1u) != 0;
  uint64_t f0_pc = in.io_f0_req_bits_pc & ~uint64_t(kFetchBytes - 1);
  uint64_t f0_idx = (f0_pc >> 3) & kFetchIdxMask;
  uint8_t f0_mask = uint8_t((0xFu << ((in.io_f0_req_bits_pc >> 1) & 3u)) & 0xFu);

  d.bp_f1_ghist = in.io_f0_req_bits_ghist_old_history;
  d.bp_f1_pc = in.io_f0_req_bits_pc;
  d.bp_f2_pc = q.bp_f1_pc;
  d.bp_f3_pc = q.bp_f2_pc;

  d.s1_idx = f0_idx;
  d.s2_idx = q.s1_idx;
  d.s1_valid = f0_valid;
  d.s2_valid = q.s1_valid;
  d.s3_valid = q.s2_valid;
  d.s1_mask = f0_mask;
  d.s2_mask = q.s1_mask;
  d.s3_mask = q.s2_mask;
  d.s1_pc = f0_pc;

  d.s1_upd_valid = (in.io_update_valid & 1u) != 0;
  d.s1_upd_is_mispredict = (in.io_update_bits_is_mispredict_update & 1u) != 0;
  d.s1_upd_is_repair = (in.io_update_bits_is_repair_update & 1u) != 0;
  d.s1_upd_btb_mispredicts = in.io_update_bits_btb_mispredicts & 0xFu;
  uint64_t upd_f0_pc = in.io_update_bits_pc & ~uint64_t(kFetchBytes - 1);
  d.s1_upd_pc = upd_f0_pc;
  d.s1_upd_idx = (upd_f0_pc >> 3) & kFetchIdxMask;
  d.s1_upd_br_mask = in.io_update_bits_br_mask & 0xFu;
  d.s1_upd_cfi_idx_valid = (in.io_update_bits_cfi_idx_valid & 1u) != 0;
  d.s1_upd_cfi_idx_bits = in.io_update_bits_cfi_idx_bits & 3u;
  d.s1_upd_cfi_taken = (in.io_update_bits_cfi_taken & 1u) != 0;
  d.s1_upd_cfi_mispredicted = (in.io_update_bits_cfi_mispredicted & 1u) != 0;
  d.s1_upd_cfi_is_br = (in.io_update_bits_cfi_is_br & 1u) != 0;
  d.s1_upd_cfi_is_jal = (in.io_update_bits_cfi_is_jal & 1u) != 0;
  d.s1_upd_ghist = in.io_update_bits_ghist_old_history;
  d.s1_upd_target = in.io_update_bits_target;
  d.s1_upd_meta = in.io_update_bits_meta_0;

  bool s1_upd_is_commit = q.s1_upd_valid && !q.s1_upd_is_mispredict && !q.s1_upd_is_repair && (q.s1_upd_btb_mispredicts == 0u);

  // 1. FAMicroBTBBranchPredictorBank (ubtb)
  d.ubtb_f2_pc_valid = t.ubtb_f1_pc_valid;
  d.ubtb_f2_is_br = t.ubtb_f1_is_br;
  d.ubtb_f2_is_jal = t.ubtb_f1_is_jal;
  for (int w = 0; w < kBankWidth; ++w) d.ubtb_f2_pc_bits[w] = t.ubtb_f1_pc_bits[w];
  d.ubtb_f3_pc_valid = q.ubtb_f2_pc_valid;
  d.ubtb_f3_is_br = q.ubtb_f2_is_br;
  d.ubtb_f3_is_jal = q.ubtb_f2_is_jal;
  for (int w = 0; w < kBankWidth; ++w) d.ubtb_f3_pc_bits[w] = q.ubtb_f2_pc_bits[w];
  d.ubtb_f2_meta = t.ubtb_s1_meta;
  d.ubtb_f3_meta = q.ubtb_f2_meta;

  uint8_t ubtb_upd_meta = uint8_t(uint64_t(q.s1_upd_meta >> 8) & 0xFFu);
  uint8_t ubtb_upd_hits = (ubtb_upd_meta >> 4) & 0xFu;
  uint8_t ubtb_upd_way = ubtb_upd_meta & 0xFu;
  if (s1_upd_is_commit && q.s1_upd_cfi_taken && q.s1_upd_cfi_idx_valid) {
    uint16_t ubtb_new_off = uint16_t((q.s1_upd_target - (q.s1_upd_pc + uint64_t(q.s1_upd_cfi_idx_bits << 1))) & 0x1FFFu);
    d.ubtb_btb.update(ubtb_upd_way, [&](auto& e) { e.offset[q.s1_upd_cfi_idx_bits] = ubtb_new_off; });
  }
  if (in.reset) {
    for (int way = 0; way < 16; ++way) d.ubtb_meta.set(way, Q::UbtbWayMeta{});
  } else if (s1_upd_is_commit) {
    uint8_t write_lanes = q.s1_upd_br_mask;
    if (q.s1_upd_cfi_taken && q.s1_upd_cfi_idx_valid) write_lanes |= uint8_t(1u << q.s1_upd_cfi_idx_bits);
    if (write_lanes != 0u) {
      d.ubtb_meta.update(ubtb_upd_way, [&](auto& e) {
        for (int w = 0; w < kBankWidth; ++w) {
          if ((write_lanes >> w) & 1u) {
            bool was_taken = q.s1_upd_cfi_idx_valid && (q.s1_upd_cfi_idx_bits == w) && (q.s1_upd_cfi_taken || q.s1_upd_cfi_is_jal);
            e.is_br[w] = uint8_t((q.s1_upd_br_mask >> w) & 1u);
            e.tag[w] = q.s1_upd_idx;
            e.ctr[w] = ((ubtb_upd_hits >> w) & 1u) ? bim_write(e.ctr[w], was_taken) : (was_taken ? 3u : 0u);
          }
        }
      });
    }
  }

  // 2. BIMBranchPredictorBank (bim)
  if (in.reset) {
    d.bim_doing_reset = true;
    d.bim_reset_idx = 0;
    d.bim_wrbypass_enq_idx = 0;
  } else {
    d.bim_doing_reset = q.bim_doing_reset && (q.bim_reset_idx != 2047u);
    d.bim_reset_idx = uint16_t((q.bim_reset_idx + (q.bim_doing_reset ? 1u : 0u)) & 0x7FFu);
  }
  d.bim_r0_en_d0 = f0_valid;
  d.bim_r0_addr_d0 = uint16_t(f0_idx & 0x7FFu);
  d.bim_s2_req_rdata = q.bim_r0_en_d0 ? q.bim_data.read(q.bim_r0_addr_d0) : 0u;
  d.bim_f3_taken = t.bim_s2_resp;
  d.bim_f3_meta = q.bim_s2_req_rdata;

  uint16_t bim_upd_idx = uint16_t(q.s1_upd_idx & 0x7FFu);
  bool bim_wb_hit0 = !q.bim_doing_reset && (q.bim_wrbypass_idxs[0] == bim_upd_idx);
  bool bim_wb_hit1 = !q.bim_doing_reset && (q.bim_wrbypass_idxs[1] == bim_upd_idx);
  bool bim_wb_hit = bim_wb_hit0 || bim_wb_hit1;
  int bim_wb_idx = bim_wb_hit0 ? 0 : 1;
  uint8_t bim_upd_meta = uint8_t(uint64_t(q.s1_upd_meta) & 0xFFu);
  uint8_t bim_wmask = 0;
  uint8_t bim_wdata = 0;
  for (int w = 0; w < kBankWidth; ++w) {
    bool cfi_match = q.s1_upd_cfi_idx_valid && (q.s1_upd_cfi_idx_bits == w);
    if (((q.s1_upd_br_mask >> w) & 1u) || cfi_match) bim_wmask |= uint8_t(1u << w);
    bool was_taken = cfi_match && ((q.s1_upd_cfi_is_br && ((q.s1_upd_br_mask >> w) & 1u) && q.s1_upd_cfi_taken) || q.s1_upd_cfi_is_jal);
    uint8_t old_v = bim_wb_hit ? ((q.bim_wrbypass[bim_wb_idx] >> (2 * w)) & 3u) : ((bim_upd_meta >> (2 * w)) & 3u);
    bim_wdata |= uint8_t(bim_write(old_v, was_taken) << (2 * w));
  }
  if (q.bim_doing_reset) {
    d.bim_data.write(q.bim_reset_idx, 0xAAu);
  } else if (s1_upd_is_commit && bim_wmask != 0u) {
    uint8_t cur = q.bim_data.read(bim_upd_idx);
    for (int w = 0; w < kBankWidth; ++w) {
      if ((bim_wmask >> w) & 1u) {
        cur = uint8_t((cur & ~(3u << (2 * w))) | (bim_wdata & (3u << (2 * w))));
      }
    }
    d.bim_data.write(bim_upd_idx, cur);
  }
  if (bim_wmask != 0u && s1_upd_is_commit) {
    if (bim_wb_hit) {
      d.bim_wrbypass[bim_wb_idx] = bim_wdata;
    } else {
      int eidx = q.bim_wrbypass_enq_idx & 1;
      d.bim_wrbypass[eidx] = bim_wdata;
      d.bim_wrbypass_idxs[eidx] = bim_upd_idx;
      if (!in.reset) d.bim_wrbypass_enq_idx = uint8_t(q.bim_wrbypass_enq_idx ^ 1u);
    }
  }

  // 3. BTBBranchPredictorBank (btb)
  if (in.reset) {
    d.btb_doing_reset = true;
    d.btb_reset_idx = 0;
  } else {
    d.btb_doing_reset = q.btb_doing_reset && (q.btb_reset_idx != 127u);
    d.btb_reset_idx = uint8_t((q.btb_reset_idx + (q.btb_doing_reset ? 1u : 0u)) & 0x7Fu);
  }
  d.btb_r0_en_d0 = f0_valid;
  d.btb_r0_addr_d0 = uint8_t(f0_idx & 0x7Fu);

  Q::BtbMetaRow rmeta0{}, rmeta1{};
  Q::BtbDataRow rbtb0{}, rbtb1{};
  uint64_t rebtb = 0;
  if (q.btb_r0_en_d0) {
    rmeta0 = q.btb_meta0.read(q.btb_r0_addr_d0);
    rmeta1 = q.btb_meta1.read(q.btb_r0_addr_d0);
    rbtb0 = q.btb_data0.read(q.btb_r0_addr_d0);
    rbtb1 = q.btb_data1.read(q.btb_r0_addr_d0);
    rebtb = q.btb_ebtb.read(q.btb_r0_addr_d0);
  }
  uint32_t btb_req_tag = uint32_t((q.s1_idx >> 7) & chisel::low_mask(30));
  uint8_t btb_s1_hits = 0, btb_s1_pc_valid = 0, btb_s1_is_br = 0, btb_s1_is_jal = 0;
  bool btb_any_hit0 = false;
  for (int w = 0; w < kBankWidth; ++w) {
    bool h0 = (rmeta0.lane[w] & chisel::low_mask(30)) == btb_req_tag;
    bool h1 = (rmeta1.lane[w] & chisel::low_mask(30)) == btb_req_tag;
    if (h0) btb_any_hit0 = true;
    bool hit = h0 || h1;
    uint32_t emeta = h0 ? rmeta0.lane[w] : rmeta1.lane[w];
    uint16_t ebtb_e = h0 ? rbtb0.lane[w] : rbtb1.lane[w];
    bool resp_valid = !q.btb_doing_reset && q.s1_valid && hit;
    bool ext = (ebtb_e & 1u) != 0;
    uint64_t resp_bits = ext ? rebtb : ((q.s1_pc + uint64_t(w << 1) + sext_u64<13>(ebtb_e >> 1)) & kPcMask);
    bool entry_is_br = ((emeta >> 30) & 1u) != 0;
    bool is_br = !q.btb_doing_reset && resp_valid && entry_is_br;
    bool is_jal = !q.btb_doing_reset && resp_valid && !entry_is_br;

    if (hit) btb_s1_hits |= uint8_t(1u << w);
    if (resp_valid) btb_s1_pc_valid |= uint8_t(1u << w);
    if (is_br) btb_s1_is_br |= uint8_t(1u << w);
    if (is_jal) btb_s1_is_jal |= uint8_t(1u << w);
    d.btb_f2_pc_bits[w] = resp_bits;
  }
  d.btb_f2_hits = btb_s1_hits;
  d.btb_f2_pc_valid = btb_s1_pc_valid;
  d.btb_f2_is_br = btb_s1_is_br;
  d.btb_f2_is_jal = btb_s1_is_jal;
  d.btb_f2_set_taken = btb_s1_is_jal;

  d.btb_f3_hits = q.btb_f2_hits;
  d.btb_f3_pc_valid = t.btb_out_f2_pc_valid;
  d.btb_f3_is_br = t.btb_out_f2_is_br;
  d.btb_f3_is_jal = t.btb_out_f2_is_jal;
  d.btb_f3_set_taken = q.btb_f2_set_taken;
  for (int w = 0; w < kBankWidth; ++w) d.btb_f3_pc_bits[w] = t.btb_out_f2_pc_bits[w];

  uint32_t parity_acc = btb_req_tag;
  for (int w = 0; w < kBankWidth; ++w) {
    parity_acc ^= (rmeta0.lane[w] & uint32_t(chisel::low_mask(30)));
    parity_acc ^= (rmeta1.lane[w] & uint32_t(chisel::low_mask(30)));
  }
  bool btb_alloc_way = (chisel::PopCount<30>(parity_acc) & 1u) != 0;
  bool btb_s1_write_way = (btb_s1_hits != 0u) ? !btb_any_hit0 : btb_alloc_way;
  d.btb_f2_meta = btb_s1_write_way;
  d.btb_f3_meta = q.btb_f2_meta;

  bool btb_upd_write_way = ((uint64_t(q.s1_upd_meta >> 16)) & 1u) != 0;
  uint64_t btb_diff40 = (q.s1_upd_target - (q.s1_upd_pc + uint64_t(q.s1_upd_cfi_idx_bits << 1))) & kPcMask;
  int64_t btb_sdiff = sext_i64<40>(btb_diff40);
  bool btb_ext = (btb_sdiff > 4095) || (btb_sdiff < -4096);
  uint16_t btb_wentry = uint16_t(((btb_diff40 & 0x1FFFu) << 1) | (btb_ext ? 1u : 0u));
  uint8_t btb_wmask = (q.s1_upd_cfi_idx_valid && q.s1_upd_valid && q.s1_upd_cfi_taken && s1_upd_is_commit)
                      ? uint8_t(1u << q.s1_upd_cfi_idx_bits) : 0u;
  uint8_t btb_wmeta_mask = uint8_t((btb_wmask | q.s1_upd_br_mask) & ((q.s1_upd_valid && s1_upd_is_commit) ? 0xFu : (q.s1_upd_valid ? q.s1_upd_btb_mispredicts : 0u)));
  uint8_t btb_upd_idx = uint8_t(q.s1_upd_idx & 0x7Fu);

  if (q.btb_doing_reset) {
    d.btb_data0.write(q.btb_reset_idx, Q::BtbDataRow{});
    d.btb_data1.write(q.btb_reset_idx, Q::BtbDataRow{});
    d.btb_meta0.write(q.btb_reset_idx, Q::BtbMetaRow{});
    d.btb_meta1.write(q.btb_reset_idx, Q::BtbMetaRow{});
  } else {
    if (btb_wmask != 0u) {
      if (!btb_upd_write_way) {
        Q::BtbDataRow cur = q.btb_data0.read(btb_upd_idx);
        for (int w = 0; w < kBankWidth; ++w) if ((btb_wmask >> w) & 1u) cur.lane[w] = btb_wentry;
        d.btb_data0.write(btb_upd_idx, cur);
      } else {
        Q::BtbDataRow cur = q.btb_data1.read(btb_upd_idx);
        for (int w = 0; w < kBankWidth; ++w) if ((btb_wmask >> w) & 1u) cur.lane[w] = btb_wentry;
        d.btb_data1.write(btb_upd_idx, cur);
      }
    }
    if (btb_wmeta_mask != 0u) {
      auto upd_meta_row = [&](Q::BtbMetaRow cur) {
        for (int w = 0; w < kBankWidth; ++w) {
          if ((btb_wmeta_mask >> w) & 1u) {
            uint32_t tag = ((q.s1_upd_btb_mispredicts >> w) & 1u) ? 0u : uint32_t((q.s1_upd_idx >> 7) & chisel::low_mask(30));
            uint32_t is_br = ((q.s1_upd_br_mask >> w) & 1u) ? 1u : 0u;
            cur.lane[w] = (is_br << 30) | tag;
          }
        }
        return cur;
      };
      if (!btb_upd_write_way) d.btb_meta0.write(btb_upd_idx, upd_meta_row(q.btb_meta0.read(btb_upd_idx)));
      else                    d.btb_meta1.write(btb_upd_idx, upd_meta_row(q.btb_meta1.read(btb_upd_idx)));
    }
  }
  if (btb_wmask != 0u && btb_ext) {
    d.btb_ebtb.write(btb_upd_idx, q.s1_upd_target & kPcMask);
  }

  // 4. TageBranchPredictorBank (tage)
  if (in.reset) {
    d.tage_lfsr = 1u;
  } else {
    d.tage_lfsr = uint8_t(((q.tage_lfsr << 1) & 0x3Eu) | (((q.tage_lfsr >> 4) ^ (q.tage_lfsr >> 5)) & 1u));
  }
  uint64_t tage_s1_meta = uint64_t(q.s1_upd_meta >> 17) & chisel::low_mask(56);
  uint8_t next_upd_mask[6]{};
  const uint8_t default_taken_mask =
      (q.s1_upd_cfi_idx_valid && q.s1_upd_cfi_taken) ? uint8_t(1u << q.s1_upd_cfi_idx_bits) : 0u;
  uint8_t next_upd_taken[6] = {
      default_taken_mask, default_taken_mask, default_taken_mask,
      default_taken_mask, default_taken_mask, default_taken_mask,
  };
  uint8_t next_upd_alloc[6]{};
  uint8_t next_upd_u_mask[6]{};
  uint8_t next_upd_u[6]{};
  uint8_t base_new_u[4]{};

  for (int w = 0; w < kBankWidth; ++w) {
    bool prov_valid = ((tage_s1_meta >> (43 + 4 * w)) & 1u) != 0;
    uint8_t prov_bits = uint8_t((tage_s1_meta >> (40 + 4 * w)) & 7u);
    bool alt_differs = ((tage_s1_meta >> (36 + w)) & 1u) != 0;
    uint8_t prov_u = uint8_t((tage_s1_meta >> (28 + 2 * w)) & 3u);
    bool lane_misp = q.s1_upd_cfi_mispredicted && (q.s1_upd_cfi_idx_bits == w);
    base_new_u[w] = tage_inc_u(prov_u, alt_differs, lane_misp);

    if (((q.s1_upd_br_mask >> w) & 1u) && s1_upd_is_commit && prov_valid && prov_bits < 6u) {
      next_upd_mask[prov_bits] |= uint8_t(1u << w);
      next_upd_u_mask[prov_bits] |= uint8_t(1u << w);
      if (q.s1_upd_cfi_idx_valid && (q.s1_upd_cfi_idx_bits == w) && q.s1_upd_cfi_taken) {
        next_upd_taken[prov_bits] |= uint8_t(1u << w);
      }
    }
  }
  if (s1_upd_is_commit && q.s1_upd_cfi_mispredicted && q.s1_upd_cfi_idx_valid) {
    uint8_t idx = q.s1_upd_cfi_idx_bits;
    bool alloc_v = ((tage_s1_meta >> (3 + 4 * idx)) & 1u) != 0;
    uint8_t alloc_b = uint8_t((tage_s1_meta >> (4 * idx)) & 7u);
    if (alloc_v) {
      if (alloc_b < 6u) {
        next_upd_mask[alloc_b] |= uint8_t(1u << idx);
        next_upd_alloc[alloc_b] |= uint8_t(1u << idx);
        next_upd_u_mask[alloc_b] |= uint8_t(1u << idx);
        if (q.s1_upd_cfi_taken) next_upd_taken[alloc_b] |= uint8_t(1u << idx);
      }
    } else {
      bool prov_v = ((tage_s1_meta >> (43 + 4 * idx)) & 1u) != 0;
      uint8_t prov_b = uint8_t((tage_s1_meta >> (40 + 4 * idx)) & 7u);
      if (prov_v) {
        for (int i = 0; i < 6; ++i) {
          if (i > prov_b) next_upd_u_mask[i] |= uint8_t(1u << idx);
        }
      }
    }
  }
  // Pack next_upd_u[i] matching TageBranchPredictorBank.sv L711: zeroed on Step B alloc/decr, else base_new_u[w]
  for (int i = 0; i < 6; ++i) {
    for (int w = 0; w < kBankWidth; ++w) {
      bool zero_u = false;
      if (s1_upd_is_commit && q.s1_upd_cfi_mispredicted && q.s1_upd_cfi_idx_valid && (q.s1_upd_cfi_idx_bits == w)) {
        bool alloc_v = ((tage_s1_meta >> (3 + 4 * w)) & 1u) != 0;
        uint8_t alloc_b = uint8_t((tage_s1_meta >> (4 * w)) & 7u);
        bool prov_v = ((tage_s1_meta >> (43 + 4 * w)) & 1u) != 0;
        uint8_t prov_b = uint8_t((tage_s1_meta >> (40 + 4 * w)) & 7u);
        if (alloc_v ? (alloc_b == i) : (prov_v && (i > prov_b))) zero_u = true;
      }
      uint8_t uv = zero_u ? 0u : base_new_u[w];
      next_upd_u[i] |= uint8_t(uv << (2 * w));
    }
  }

  d.tage_upd_old_ctr = uint16_t((tage_s1_meta >> 16) & 0xFFFu);
  d.tage_upd_pc = q.s1_upd_pc;
  d.tage_upd_hist = q.s1_upd_ghist;

  tage_table_next<2, 7, 128>(in, q.tt0, d.tt0, q.s1_pc, q.s1_valid, q.bp_f1_ghist, q.tage_upd_pc, q.tage_upd_hist, q.tage_upd_old_ctr, next_upd_mask[0], next_upd_taken[0], next_upd_alloc[0], next_upd_u_mask[0], next_upd_u[0]);
  tage_table_next<4, 7, 128>(in, q.tt1, d.tt1, q.s1_pc, q.s1_valid, q.bp_f1_ghist, q.tage_upd_pc, q.tage_upd_hist, q.tage_upd_old_ctr, next_upd_mask[1], next_upd_taken[1], next_upd_alloc[1], next_upd_u_mask[1], next_upd_u[1]);
  tage_table_next<8, 8, 256>(in, q.tt2, d.tt2, q.s1_pc, q.s1_valid, q.bp_f1_ghist, q.tage_upd_pc, q.tage_upd_hist, q.tage_upd_old_ctr, next_upd_mask[2], next_upd_taken[2], next_upd_alloc[2], next_upd_u_mask[2], next_upd_u[2]);
  tage_table_next<16, 8, 256>(in, q.tt3, d.tt3, q.s1_pc, q.s1_valid, q.bp_f1_ghist, q.tage_upd_pc, q.tage_upd_hist, q.tage_upd_old_ctr, next_upd_mask[3], next_upd_taken[3], next_upd_alloc[3], next_upd_u_mask[3], next_upd_u[3]);
  tage_table_next<32, 9, 128>(in, q.tt4, d.tt4, q.s1_pc, q.s1_valid, q.bp_f1_ghist, q.tage_upd_pc, q.tage_upd_hist, q.tage_upd_old_ctr, next_upd_mask[4], next_upd_taken[4], next_upd_alloc[4], next_upd_u_mask[4], next_upd_u[4]);
  tage_table_next<64, 9, 128>(in, q.tt5, d.tt5, q.s1_pc, q.s1_valid, q.bp_f1_ghist, q.tage_upd_pc, q.tage_upd_hist, q.tage_upd_old_ctr, next_upd_mask[5], next_upd_taken[5], next_upd_alloc[5], next_upd_u_mask[5], next_upd_u[5]);

  // 5. LoopBranchPredictorBank (loop)
  d.loop_f3_pred_br = t.btb_out_f2_pc_valid & t.btb_out_f2_is_br;
  for (int w = 0; w < kBankWidth; ++w) {
    bool f3_req_fire = q.s3_valid && (((q.s3_mask >> w) & 1u) != 0) && ((in.io_f3_fire & 1u) != 0) && (((q.loop_f3_pred_br >> w) & 1u) != 0);
    bool upd_misp = q.s1_upd_valid && (((q.s1_upd_br_mask >> w) & 1u) != 0) && q.s1_upd_is_mispredict && q.s1_upd_cfi_mispredicted;
    bool upd_rep = q.s1_upd_valid && (((q.s1_upd_br_mask >> w) & 1u) != 0) && q.s1_upd_is_repair;
    uint16_t upd_scnt = uint16_t(uint64_t(q.s1_upd_meta >> (73 + 10 * w)) & 0x3FFu);
    const auto& cq = (w == 0) ? q.loop_col0 : (w == 1) ? q.loop_col1 : (w == 2) ? q.loop_col2 : q.loop_col3;
    auto& cd = (w == 0) ? d.loop_col0 : (w == 1) ? d.loop_col1 : (w == 2) ? d.loop_col2 : d.loop_col3;
    uint16_t f3_tag = uint16_t((cq.f3_idx >> 4) & 0x3FFu);
    loop_col_next(in, cq, cd, q.s2_idx, t.loop_f3_scnt[w], f3_tag, f3_req_fire, upd_misp, upd_rep, q.s1_upd_idx, upd_scnt);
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
