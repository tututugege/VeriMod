// BranchPredictor model, skeleton v3 (single-file dual-mode template version: ZERO #ifdef).
// Fast mode (default): zero-copy write-buffered Sram + compact DArr SmallTab + word-level XorFold.
// Formal mode (-DLLMCPP_FORMAL_MODE): O(1) static SMT Sram + scalarized StaticSlot SmallTab + RTL-order XorFold.
#pragma once
#include "llmcpp3_rt.h"
#include "llmcpp_dual.h"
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
    enum : int {
      bankWidth = boom_cfg::kFetchWidth,
      fetchShift = 3,
      pcBits = 12 + 9 * boom_cfg::kPgLevels + 1,
      offsetSz = 13,
      bimSets = 2048, btbSets = 128, btbWays = 2, microWays = 16,
      loopSets = 16, loopTagSz = 10, loopCntSz = 10,
      tageNTables = 6, tageMaxRows = 256, uBitPeriod = 2048,
      microWaySz = 4,
      bimMetaSz = 2 * bankWidth,
      btbMetaPos = bimMetaSz + microWaySz + bankWidth,
      tageMetaPos = btbMetaPos + 1,
      tageIndexSz = 3,
      tageChoiceSz = tageIndexSz + 1,
      tageCtrPos = tageChoiceSz * bankWidth,
      tageUPos = tageCtrPos + 3 * bankWidth,
      tageAltPos = tageUPos + 2 * bankWidth,
      tageProviderPos = tageAltPos + bankWidth,
      loopMetaPos = tageMetaPos + tageProviderPos + tageChoiceSz * bankWidth
    };

    struct Prediction {
      uint64_t pc{};
      bool valid{}, is_br{}, is_jal{}, taken{};
    };
    struct Update {
      uint64_t pc{}, target{}, ghist{};
      llmcpp::u128 meta{};
      unsigned br_mask{}, btb_mispredicts{}, cfi_idx{};
      bool valid{}, cfi_valid{}, taken{}, mispredicted{}, is_br{}, is_jal{};
      bool mispredict{}, repair{};
    };
    struct ResetWalk { unsigned idx{}; bool active{}; };
    struct MicroEntry { uint64_t tag{}; unsigned offset{}, ctr{}; bool is_br{}; };
    struct Bypass { unsigned idx{}, tag{}, ctrs{}; };
    struct TageWrite { unsigned mask{}, u_mask{}, taken{}, alloc{}, old_ctrs{}, us{}; };
    struct TagePipe {
      ResetWalk reset{};
      unsigned clear_u_ctr{}, s2_idx{}, s2_tag{};
      unsigned hits{}, ctrs{}, hi_us{}, lo_us{};
      unsigned enq_idx{};
      TageWrite update{};
    };
    struct LoopEntry { unsigned tag{}, conf{}, age{}, p_cnt{}, s_cnt{}; };
    struct LoopPipe {
      LoopEntry f3_entry{}, f4_entry{};
      unsigned f4_scnt{};
      bool f3_branch{}, f4_fire{};
    };

    uint64_t f1_pc{}, f2_pc{}, f3_pc{}, f1_ghist{};
    unsigned f1_mask{}, f2_mask{}, f3_mask{};
    bool f1_valid{}, f2_valid{}, f3_valid{};
    Update s1_update{};

    ResetWalk bim_reset{}, btb_reset{}, loop_reset{};

    // Small register banks: DArr in fast mode, independent top-level scalars in formal mode
    struct MicroTag {};
    struct LoopTag {};
    llmcpp::SmallTab<MicroEntry, bankWidth * microWays, MicroTag> micro;
    Prediction micro_f2[bankWidth]{}, micro_f3[bankWidth]{};
    unsigned micro_meta_f2{}, micro_meta_f3{};

    // 24 exact SRAMs: zero-copy write-buffered in fast mode, O(1) static SMT arrays in formal mode
    struct BimTag {};
    struct BtbD0Tag {}; struct BtbD1Tag {}; struct EbtbTag {};
    struct BtbM0Tag {}; struct BtbM1Tag {};
    struct TH0 {}; struct TL0 {}; struct TT0 {};
    struct TH1 {}; struct TL1 {}; struct TT1 {};
    struct TH2 {}; struct TL2 {}; struct TT2 {};
    struct TH3 {}; struct TL3 {}; struct TT3 {};
    struct TH4 {}; struct TL4 {}; struct TT4 {};
    struct TH5 {}; struct TL5 {}; struct TT5 {};

    llmcpp::Sram<uint64_t, bimSets, 1, BimTag> bim_data;
    Bypass bim_bypass[2]{};
    unsigned bim_enq_idx{}, s2_req_rdata{}, bim_meta_f3{}, bim_taken_f3{};

    llmcpp::Sram<uint64_t, btbSets, 1, BtbD0Tag> btb_data_w0;
    llmcpp::Sram<uint64_t, btbSets, 1, BtbD1Tag> btb_data_w1;
    llmcpp::Sram<uint64_t, btbSets, 1, EbtbTag>  ebtb;
    llmcpp::Sram<llmcpp::u128, btbSets, 1, BtbM0Tag> btb_meta_w0;
    llmcpp::Sram<llmcpp::u128, btbSets, 1, BtbM1Tag> btb_meta_w1;
    Prediction btb_f2[bankWidth]{}, btb_f3[bankWidth]{};
    unsigned btb_hits_f2{}, btb_hits_f3{}, btb_meta_f2{}, btb_meta_f3{};

    llmcpp::Sram<uint64_t, 128, 1, TH0> tage_hi_0; llmcpp::Sram<uint64_t, 128, 1, TL0> tage_lo_0; llmcpp::Sram<uint64_t, 128, 1, TT0> tage_tb_0;
    llmcpp::Sram<uint64_t, 128, 1, TH1> tage_hi_1; llmcpp::Sram<uint64_t, 128, 1, TL1> tage_lo_1; llmcpp::Sram<uint64_t, 128, 1, TT1> tage_tb_1;
    llmcpp::Sram<uint64_t, 256, 1, TH2> tage_hi_2; llmcpp::Sram<uint64_t, 256, 1, TL2> tage_lo_2; llmcpp::Sram<uint64_t, 256, 1, TT2> tage_tb_2;
    llmcpp::Sram<uint64_t, 256, 1, TH3> tage_hi_3; llmcpp::Sram<uint64_t, 256, 1, TL3> tage_lo_3; llmcpp::Sram<uint64_t, 256, 1, TT3> tage_tb_3;
    llmcpp::Sram<uint64_t, 128, 1, TH4> tage_hi_4; llmcpp::Sram<uint64_t, 128, 1, TL4> tage_lo_4; llmcpp::Sram<uint64_t, 128, 1, TT4> tage_tb_4;
    llmcpp::Sram<uint64_t, 128, 1, TH5> tage_hi_5; llmcpp::Sram<uint64_t, 128, 1, TL5> tage_lo_5; llmcpp::Sram<uint64_t, 128, 1, TT5> tage_tb_5;
    TagePipe tage_pipe[tageNTables]{};
    Bypass tage_bypass[2 * tageNTables]{};
    bool tage_s2_valid{};
    uint64_t tage_update_pc{}, tage_update_hist{};
    unsigned alloc_lfsr{};

    llmcpp::SmallTab<LoopEntry, loopSets * bankWidth, LoopTag> loop_entries;
    LoopPipe loop_pipe[bankWidth]{};
    uint64_t f4_idx{};
  };
  using D = Q;
  struct Tmp {
    Q::Prediction f1[Q::bankWidth]{}, f2[Q::bankWidth]{}, f3[Q::bankWidth]{};
    unsigned micro_meta{}, btb_meta{}, btb_hits{}, bim_taken{};
    Q::Prediction btb_f1[Q::bankWidth]{};
    unsigned loop_scnt[Q::bankWidth]{};
  };

  LLMCPP_HELPER uint64_t fetch_idx(uint64_t pc) { return pc >> Q::fetchShift; }
  LLMCPP_HELPER unsigned field(llmcpp::u128 word, unsigned pos, unsigned width) {
    return (unsigned)((word >> pos) & chisel::low_mask(width));
  }
  LLMCPP_HELPER unsigned sat(unsigned ctr, bool up, unsigned max) {
    return up ? ctr + (ctr != max) : ctr - (ctr != 0);
  }
  LLMCPP_HELPER uint64_t target_pc(uint64_t pc, unsigned lane, unsigned offset) {
    const uint64_t ext = (offset ^ chisel::onehot(Q::offsetSz - 1)) - chisel::onehot(Q::offsetSz - 1);
    return (pc + 2 * lane + ext) & chisel::low_mask(Q::pcBits);
  }
  LLMCPP_HELPER bool commit(const Q::Update& up) {
    return up.valid && !up.mispredict && !up.repair && !up.btb_mispredicts;
  }
  LLMCPP_HELPER unsigned taken_cfi(const Q::Update& up) {
    return commit(up) && up.cfi_valid && up.taken ? chisel::onehot(up.cfi_idx) : 0;
  }
  LLMCPP_HELPER Q::ResetWalk reset_walk(const Q::ResetWalk& walk, unsigned sets, bool reset) {
    if (reset) return {0, true};
    return {(walk.idx + walk.active) & (sets - 1), walk.active && walk.idx != sets - 1};
  }

  LLMCPP_HELPER void advance_request(const In& in, const Q& q, D& d) {
    d.f3_pc = q.f2_pc;
    d.f2_pc = q.f1_pc;
    d.f1_pc = in.io_f0_req_bits_pc;
    d.f1_ghist = in.io_f0_req_bits_ghist_old_history;
    d.f3_valid = q.f2_valid;
    d.f2_valid = q.f1_valid;
    d.f1_valid = in.io_f0_req_valid;
    d.f3_mask = q.f2_mask;
    d.f2_mask = q.f1_mask;
    d.f1_mask = (chisel::low_mask(Q::bankWidth) << ((d.f1_pc >> 1) & (Q::bankWidth - 1))) & chisel::low_mask(Q::bankWidth);
    auto& up = d.s1_update;
    up.pc = in.io_update_bits_pc & ~chisel::low_mask(Q::fetchShift);
    up.target = in.io_update_bits_target;
    up.ghist = in.io_update_bits_ghist_old_history;
    up.meta = in.io_update_bits_meta_0;
    up.br_mask = in.io_update_bits_br_mask;
    up.btb_mispredicts = in.io_update_bits_btb_mispredicts;
    up.cfi_idx = in.io_update_bits_cfi_idx_bits;
    up.valid = in.io_update_valid;
    up.cfi_valid = in.io_update_bits_cfi_idx_valid;
    up.taken = in.io_update_bits_cfi_taken;
    up.mispredicted = in.io_update_bits_cfi_mispredicted;
    up.is_br = in.io_update_bits_cfi_is_br;
    up.is_jal = in.io_update_bits_cfi_is_jal;
    up.mispredict = in.io_update_bits_is_mispredict_update;
    up.repair = in.io_update_bits_is_repair_update;
  }

  // faubtb.scala:58 parallel tag lookup, with dual-mode GF(2) XOR-folded replacement way.
  LLMCPP_HELPER void micro_predict(const Q& q, Tmp& t) {
    constexpr unsigned tagSz = Q::pcBits - Q::fetchShift;
    const auto idx = fetch_idx(q.f1_pc);
    const auto pc = idx << Q::fetchShift;
    unsigned hit_ways = 0, hits = 0;
    llmcpp::XorFold<Q::microWaySz> alloc;
    alloc.feed(idx, tagSz);
    for (unsigned way = 0; way < Q::microWays; ++way) {
      for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
        const auto ent = q.micro[way * Q::bankWidth + lane];
        if (ent.tag == idx) {
          hits |= chisel::onehot(lane);
          hit_ways |= chisel::onehot(way);
        }
        alloc.feed(ent.tag, tagSz);
      }
    }
    for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
      Q::MicroEntry entry = q.micro[(Q::microWays - 1) * Q::bankWidth + lane];
      for (int candidate = (int)Q::microWays - 1; candidate >= 0; --candidate) {
        const auto cand_ent = q.micro[candidate * Q::bankWidth + lane];
        if (cand_ent.tag == idx) entry = cand_ent;
      }
      const bool valid = q.f1_valid && chisel::bit(hits, lane);
      t.f1[lane] = {target_pc(pc, lane, entry.offset), valid, valid && entry.is_br,
                    valid && !entry.is_br, !entry.is_br || entry.ctr >= 2};
    }
    const unsigned way = hit_ways ? chisel::PriorityEncoder<Q::microWays>(hit_ways) : alloc.finish();
    t.micro_meta = (hits << Q::microWaySz) | way;
  }

  LLMCPP_HELPER void micro_update(const Q& q, const Tmp& t, D& d, bool reset) {
    d.micro_meta_f3 = q.micro_meta_f2;
    d.micro_meta_f2 = t.micro_meta;
    for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
      d.micro_f3[lane] = q.micro_f2[lane];
      d.micro_f2[lane] = t.f1[lane];
    }
    const auto& up = q.s1_update;
    const unsigned way = field(up.meta, Q::bimMetaSz, Q::microWaySz);
    const bool do_offset = taken_cfi(up) != 0;
    const unsigned new_offset = (unsigned)((up.target - up.pc - 2 * up.cfi_idx) & chisel::low_mask(Q::offsetSz));
    if (reset) {
      for (unsigned idx = 0; idx < Q::bankWidth * Q::microWays; ++idx) {
        auto entry = q.micro[idx];
        if (do_offset && idx == way * Q::bankWidth + up.cfi_idx) entry.offset = new_offset;
        entry.tag = 0;
        entry.is_br = false;
        entry.ctr = 0;
        d.micro.set(idx, entry);
      }
    } else {
      if (do_offset) {
        const unsigned idx = way * Q::bankWidth + up.cfi_idx;
        auto entry = q.micro[idx];
        entry.offset = new_offset;
        d.micro.set(idx, entry);
      }
      if (commit(up)) {
        const unsigned mask = up.br_mask | taken_cfi(up);
        LLMCPP_FOR_EACH_BIT(lane, Q::bankWidth, mask) {
          const unsigned idx = way * Q::bankWidth + lane;
          const bool taken = up.cfi_valid && up.cfi_idx == lane && (up.taken || up.is_jal);
          auto entry = q.micro[idx];
          if (do_offset && lane == up.cfi_idx) entry.offset = new_offset;
          entry.tag = fetch_idx(up.pc);
          entry.is_br = chisel::bit(up.br_mask, lane);
          entry.ctr = field(up.meta, Q::bimMetaSz + Q::microWaySz + lane, 1)
                          ? sat(q.micro[idx].ctr, taken, 3) : (taken ? 3u : 0u);
          d.micro.set(idx, entry);
        }
      }
    }
  }

  // bim.scala:54 synchronous read, prediction pipeline, and two-entry write bypass.
  LLMCPP_HELPER void bim_predict(const Q& q, Tmp& t) {
    if (q.f2_valid && !q.bim_reset.active) {
      for (unsigned lane = 0; lane < Q::bankWidth; ++lane)
        t.bim_taken |= chisel::Fill(1, chisel::bit(q.s2_req_rdata, 2 * lane + 1)) << lane;
    }
  }
  LLMCPP_HELPER void bim_update(const Q& q, const Tmp& t, D& d, bool reset) {
    d.s2_req_rdata = q.f1_valid ? (unsigned)(q.bim_data[fetch_idx(q.f1_pc) & (Q::bimSets - 1)] & 0xffu) : 0u;
    d.bim_taken_f3 = t.bim_taken;
    d.bim_meta_f3 = q.s2_req_rdata;
    d.bim_reset = reset_walk(q.bim_reset, Q::bimSets, reset);
    if (q.bim_reset.active) {
      unsigned init = 0;
      for (unsigned lane = 0; lane < Q::bankWidth; ++lane) init |= 2u << (2 * lane);
      d.bim_data.write(q.bim_reset.idx & (Q::bimSets - 1), init);
    }
    const auto& up = q.s1_update;
    const unsigned cfi = chisel::Fill(Q::bankWidth, up.cfi_valid) & chisel::onehot(up.cfi_idx);
    const unsigned mask = up.br_mask | cfi;
    if (commit(up) && mask) {
      const unsigned idx = (unsigned)(fetch_idx(up.pc) & (Q::bimSets - 1));
      const bool hit0 = !q.bim_reset.active && q.bim_bypass[0].idx == idx;
      const bool hit1 = !q.bim_reset.active && q.bim_bypass[1].idx == idx;
      const unsigned slot = hit0 ? 0 : hit1 ? 1 : q.bim_enq_idx;
      const unsigned old = hit0 || hit1 ? q.bim_bypass[slot].ctrs : field(up.meta, 0, Q::bimMetaSz);
      unsigned ctrs = 0, write_mask = 0;
      for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
        const bool taken = chisel::bit(cfi, lane) &&
                          ((up.is_br && chisel::bit(up.br_mask, lane) && up.taken) || up.is_jal);
        ctrs |= sat(field(old, 2 * lane, 2), taken, 3) << (2 * lane);
        if (chisel::bit(mask, lane)) write_mask |= 3u << (2 * lane);
      }
      d.bim_bypass[slot] = {idx, 0, ctrs};
      if (!hit0 && !hit1) d.bim_enq_idx = q.bim_enq_idx ^ 1;
      if (!q.bim_reset.active) {
        d.bim_data.write(idx, (q.bim_data[idx] & ~(uint64_t)write_mask) | (uint64_t)(ctrs & write_mask));
      }
    }
    if (reset) d.bim_enq_idx = 0;
  }

  // btb.scala:80 registered read address, then f2/f3 override on a tag hit.
  LLMCPP_HELPER void btb_predict(const Q& q, Tmp& t) {
    const auto idx = fetch_idx(q.f1_pc);
    const auto pc = idx << Q::fetchShift;
    const unsigned tag = (unsigned)((idx >> 7) & 0x3fffffffull);
    const unsigned row = (unsigned)(idx & (Q::btbSets - 1));
    const uint64_t d0 = q.f1_valid ? q.btb_data_w0[row] : 0ull;
    const uint64_t d1 = q.f1_valid ? q.btb_data_w1[row] : 0ull;
    const llmcpp::u128 m0 = q.f1_valid ? q.btb_meta_w0[row] : (llmcpp::u128)0ull;
    const llmcpp::u128 m1 = q.f1_valid ? q.btb_meta_w1[row] : (llmcpp::u128)0ull;
    const uint64_t eb = q.f1_valid ? q.ebtb[row] : 0ull;

    llmcpp::XorFold<1> alloc;
    alloc.feed(tag, 30u);
    for (unsigned lane = 0; lane < Q::bankWidth; ++lane)
      alloc.feed((uint64_t)(m0 >> (31u * lane)), 30u);
    for (unsigned lane = 0; lane < Q::bankWidth; ++lane)
      alloc.feed((uint64_t)(m1 >> (31u * lane)), 30u);

    bool hit0_any = false;
    for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
      const unsigned tag0 = (unsigned)((uint64_t)(m0 >> (31u * lane)) & 0x3fffffffull);
      const unsigned tag1 = (unsigned)((uint64_t)(m1 >> (31u * lane)) & 0x3fffffffull);
      const bool hit0 = tag == tag0;
      const bool hit = hit0 || tag == tag1;
      hit0_any |= hit0;
      if (hit) t.btb_hits |= chisel::onehot(lane);
      const uint64_t dw = hit0 ? d0 : d1;
      const llmcpp::u128 mw = hit0 ? m0 : m1;
      const bool valid = !q.btb_reset.active && q.f1_valid && hit;
      const bool br = (((uint64_t)(mw >> (31u * lane + 30u))) & 1ull) != 0;
      const bool ext = ((dw >> (14u * lane)) & 1ull) != 0;
      const unsigned off = (unsigned)((dw >> (14u * lane + 1u)) & 0x1fffull);
      const auto target = (q.f1_valid && ext) ? eb : target_pc(pc, lane, off);
      t.btb_f1[lane] = {target, valid, valid && br, valid && !br, false};
      t.f2[lane] = chisel::bit(q.btb_hits_f2, lane) ? q.btb_f2[lane] : q.micro_f2[lane];
      t.f3[lane] = chisel::bit(q.btb_hits_f3, lane) ? q.btb_f3[lane] : q.micro_f3[lane];
      t.f2[lane].taken = chisel::bit(t.bim_taken, lane) || q.btb_f2[lane].is_jal;
      t.f3[lane].taken = chisel::bit(q.bim_taken_f3, lane) || q.btb_f3[lane].is_jal;
    }
    t.btb_meta = t.btb_hits ? !hit0_any : alloc.finish();
  }

  // btb.scala:137 masked writes, with a shared absolute-target table.
  LLMCPP_HELPER void btb_update(const Q& q, const Tmp& t, D& d, bool reset) {
    d.btb_hits_f3 = q.btb_hits_f2;
    d.btb_hits_f2 = t.btb_hits;
    d.btb_meta_f3 = q.btb_meta_f2;
    d.btb_meta_f2 = t.btb_meta;
    for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
      d.btb_f3[lane] = t.f2[lane];
      d.btb_f3[lane].is_jal = q.btb_f2[lane].is_jal;
      d.btb_f2[lane] = t.btb_f1[lane];
    }
    const auto& up = q.s1_update;
    const auto idx = fetch_idx(up.pc);
    const unsigned row = (unsigned)(idx & (Q::btbSets - 1));
    const unsigned data_mask = taken_cfi(up);
    const unsigned meta_mask = up.valid ? (data_mask | up.br_mask) &
        (chisel::Fill(Q::bankWidth, commit(up)) | up.btb_mispredicts) : 0;
    const uint64_t offset = (up.target - up.pc - 2 * up.cfi_idx) & chisel::low_mask(Q::pcBits);
    const auto limit = chisel::onehot(Q::offsetSz - 1);
    const bool extended = ((offset + limit) & chisel::low_mask(Q::pcBits)) >= 2 * limit;
    if (data_mask && extended) d.ebtb.write(row, up.target);
    d.btb_reset = reset_walk(q.btb_reset, Q::btbSets, reset);
    if (q.btb_reset.active) {
      const unsigned ridx = q.btb_reset.idx & 127u;
      d.btb_data_w0.write(ridx, 0ull);
      d.btb_data_w1.write(ridx, 0ull);
      d.btb_meta_w0.write(ridx, (llmcpp::u128)0ull);
      d.btb_meta_w1.write(ridx, (llmcpp::u128)0ull);
    } else if (data_mask || meta_mask) {
      const unsigned wway = field(up.meta, Q::btbMetaPos, 1);
      uint64_t dw = (wway == 0u) ? q.btb_data_w0[row] : q.btb_data_w1[row];
      llmcpp::u128 mw = (wway == 0u) ? q.btb_meta_w0[row] : q.btb_meta_w1[row];
      if (data_mask) {
        const unsigned sh = 14u * up.cfi_idx;
        const uint64_t nv = (extended ? 1ull : 0ull) | ((offset & 0x1fffull) << 1);
        dw = (dw & ~(0x3fffull << sh)) | (nv << sh);
      }
      const uint64_t new_tag = (idx >> 7) & 0x3fffffffull;
      LLMCPP_FOR_EACH_BIT(lane, Q::bankWidth, meta_mask) {
        const unsigned sh = 31u * lane;
        const uint64_t tv = chisel::bit(up.btb_mispredicts, lane) ? 0ull : new_tag;
        const uint64_t bv = chisel::bit(up.br_mask, lane) ? 1ull : 0ull;
        const llmcpp::u128 nv = (llmcpp::u128)tv | ((llmcpp::u128)bv << 30);
        mw = (mw & ~(((llmcpp::u128)0x7fffffffull) << sh)) | (nv << sh);
      }
      if (wway == 0u) { d.btb_data_w0.write(row, dw); d.btb_meta_w0.write(row, mw); }
      else            { d.btb_data_w1.write(row, dw); d.btb_meta_w1.write(row, mw); }
    }
  }

  // tage.scala:48 fold history separately for the index and tag.
  LLMCPP_HELPER unsigned fold_history(uint64_t hist, unsigned length, unsigned width) {
    hist &= chisel::low_mask(length);
    unsigned folded = 0;
    const uint64_t wmask = chisel::low_mask(width);
    for (unsigned off = 0; off < 64u; off += width) {
      if (off >= length) break;
      folded ^= (unsigned)((hist >> off) & wmask);
    }
    return folded;
  }
  struct TageHash { unsigned idx, tag; };
  template <unsigned Rows, unsigned Hist, unsigned TagSz>
  LLMCPP_HELPER TageHash tage_hash_t(uint64_t pc, uint64_t hist) {
    const auto idx = fetch_idx(pc);
    constexpr unsigned idxSz = (Rows == 256u) ? 8u : 7u;
    const unsigned hash_idx = (unsigned)((idx ^ fold_history(hist, Hist, idxSz)) & (Rows - 1));
    const unsigned tag = (unsigned)(((idx >> idxSz) ^ fold_history(hist, Hist, TagSz)) & chisel::low_mask(TagSz));
    return {hash_idx, tag};
  }

  // tage.scala:87 compile-time specialized per-table step (zero pointer indirection!).
  template <unsigned Table, unsigned Rows, unsigned Hist, unsigned TagSz, class HiSram, class LoSram, class TbSram>
  LLMCPP_HELPER void tage_table_step_t(const Q& q, D& d, const HiSram& q_hi, const LoSram& q_lo, const TbSram& q_tb,
                                       HiSram& d_hi, LoSram& d_lo, TbSram& d_tb,
                                       const Q::TageWrite& update, bool reset) {
    const auto& pipe = q.tage_pipe[Table];
    auto& next = d.tage_pipe[Table];
    constexpr unsigned ew = 4u + TagSz;
    constexpr uint64_t tmask = (1ull << TagSz) - 1ull;
    constexpr uint64_t emask = (1ull << ew) - 1ull;
    const auto req = tage_hash_t<Rows, Hist, TagSz>(q.f1_pc, q.f1_ghist);
    next.s2_idx = req.idx;
    next.s2_tag = req.tag;
    next.hits = 0;
    next.ctrs = next.hi_us = next.lo_us = 0;
    if (q.tage_s2_valid) {
      const unsigned ridx = pipe.s2_idx & (Rows - 1);
      const uint64_t tb = q_tb[ridx];
      next.hi_us = (unsigned)(q_hi[ridx] & 0xfu);
      next.lo_us = (unsigned)(q_lo[ridx] & 0xfu);
      unsigned ctrs_rd = 0;
      for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
        const uint64_t ent = (tb >> (ew * lane)) & emask;
        ctrs_rd |= (unsigned)(ent & 7ull) << (3u * lane);
        const bool v = ((ent >> (3u + TagSz)) & 1ull) != 0;
        const unsigned tg = (unsigned)((ent >> 3u) & tmask);
        if (!pipe.reset.active && v && tg == pipe.s2_tag) next.hits |= (1u << lane);
      }
      next.ctrs = ctrs_rd;
    }

    next.reset = reset_walk(pipe.reset, Rows, reset);
    next.clear_u_ctr = reset ? 0 : pipe.reset.active ? 1 :
      (pipe.clear_u_ctr + 1) & (2 * Q::uBitPeriod * Rows - 1);
    next.update = update;
    if (pipe.reset.active) {
      const unsigned ridx = pipe.reset.idx & (Rows - 1);
      d_hi.write(ridx, 0ull); d_lo.write(ridx, 0ull); d_tb.write(ridx, 0ull);
    }
    const bool clear_u = !(pipe.clear_u_ctr & (Q::uBitPeriod - 1));
    const auto clear_idx = pipe.clear_u_ctr / Q::uBitPeriod;
    const bool clear_hi = clear_u && clear_idx >= Rows;
    const bool clear_lo = clear_u && !clear_hi;
    if (!pipe.reset.active && clear_u) {
      const unsigned cidx = clear_idx & (Rows - 1);
      if (clear_hi) d_hi.write(cidx, 0ull);
      else d_lo.write(cidx, 0ull);
    }

    const auto& wr = pipe.update;
    if (wr.mask || wr.u_mask) {
      const auto dest = tage_hash_t<Rows, Hist, TagSz>(q.tage_update_pc, q.tage_update_hist);
      const unsigned didx = dest.idx & (Rows - 1);
      if (wr.mask) {
        constexpr unsigned bp_base = Table * 2;
        const auto& bp0 = q.tage_bypass[bp_base];
        const auto& bp1 = q.tage_bypass[bp_base + 1];
        const bool hit0 = !pipe.reset.active && bp0.idx == dest.idx && bp0.tag == dest.tag;
        const bool hit1 = !pipe.reset.active && bp1.idx == dest.idx && bp1.tag == dest.tag;
        const unsigned slot = hit0 ? 0 : hit1 ? 1 : pipe.enq_idx;
        const unsigned old_ctrs = hit0 || hit1 ? q.tage_bypass[bp_base + slot].ctrs : wr.old_ctrs;
        unsigned ctrs = 0;
        uint64_t tb_cur = q_tb[didx];
        for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
          const bool taken = chisel::bit(wr.taken, lane);
          const unsigned ctr = chisel::bit(wr.alloc, lane) ? (taken ? 4 : 3) : sat(field(old_ctrs, 3 * lane, 3), taken, 7);
          ctrs |= ctr << (3 * lane);
          if ((wr.mask >> lane) & 1u) {
            const uint64_t nv = (uint64_t)ctr | (((uint64_t)(dest.tag & tmask)) << 3) | (1ull << (3u + TagSz));
            tb_cur = (tb_cur & ~(emask << (ew * lane))) | (nv << (ew * lane));
          }
        }
        d.tage_bypass[bp_base + slot] = {dest.idx, dest.tag, ctrs};
        if (!hit0 && !hit1) next.enq_idx = pipe.enq_idx ^ 1;
        if (!pipe.reset.active) d_tb.write(didx, tb_cur);
      }
      if (wr.u_mask && !pipe.reset.active && !(clear_hi && clear_lo)) {
        uint64_t hv = q_hi[didx];
        uint64_t lv = q_lo[didx];
        LLMCPP_FOR_EACH_BIT(lane, Q::bankWidth, wr.u_mask) {
          const uint64_t lmask = 1ull << lane;
          if (!clear_hi) hv = (hv & ~lmask) | (chisel::bit(wr.us, 2 * lane + 1) ? lmask : 0ull);
          if (!clear_lo) lv = (lv & ~lmask) | (chisel::bit(wr.us, 2 * lane) ? lmask : 0ull);
        }
        if (!clear_hi) d_hi.write(didx, hv);
        if (!clear_lo) d_lo.write(didx, lv);
      }
    }
    if (reset) next.enq_idx = 0;
  }

  // tage.scala:252 longest-history provider and random-biased allocation.
  LLMCPP_HELPER uint64_t tage_predict(const Q& q, Tmp& t) {
    uint64_t meta = 0;
    for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
      bool altpred = t.f3[lane].taken, final_altpred = altpred;
      bool provided = false;
      unsigned provider = 0, allocatable = 0;
      for (unsigned table = 0; table < Q::tageNTables; ++table) {
        const auto& pipe = q.tage_pipe[table];
        if (chisel::bit(pipe.hits, lane)) {
          provided = true;
          provider = table;
          allocatable = 0;
          const unsigned ctr = field(pipe.ctrs, 3 * lane, 3);
          const bool weak = ctr == 3 || ctr == 4;
          t.f3[lane].taken = weak ? altpred : ctr >= 4;
          final_altpred = altpred;
          altpred = ctr >= 4;
        } else if (!chisel::bit(pipe.hi_us | pipe.lo_us, lane)) {
          allocatable |= chisel::onehot(table);
        }
      }
      const auto& pipe = q.tage_pipe[provider];
      const unsigned provider_u = 2 * chisel::bit(pipe.hi_us, lane) + chisel::bit(pipe.lo_us, lane);
      const unsigned masked = allocatable & q.alloc_lfsr;
      const unsigned alloc = allocatable ? chisel::lowest_set(masked ? masked : allocatable) : chisel::low_mask(Q::tageIndexSz);
      const uint64_t valid_bit = chisel::onehot(Q::tageIndexSz);
      meta |= (alloc | (allocatable ? valid_bit : 0)) << (Q::tageChoiceSz * lane);
      meta |= uint64_t{field(pipe.ctrs, 3 * lane, 3)} << (Q::tageCtrPos + 3 * lane);
      meta |= uint64_t{provider_u} << (Q::tageUPos + 2 * lane);
      meta |= chisel::Fill(1, final_altpred != t.f3[lane].taken) << (Q::tageAltPos + lane);
      meta |= (provider | (provided ? valid_bit : 0)) << (Q::tageProviderPos + Q::tageChoiceSz * lane);
    }
    return meta;
  }

  // tage.scala:293 provider training, allocation and usefulness updates.
  LLMCPP_HELPER void tage_update(const Q& q, D& d, bool reset) {
    const auto& up = q.s1_update;
    const auto meta = up.meta >> Q::tageMetaPos;
    Q::TageWrite updates[Q::tageNTables]{};
    const unsigned old_c = field(meta, Q::tageCtrPos, 3 * Q::bankWidth);
    const unsigned taken_bcast = (up.cfi_valid && up.taken) ? chisel::onehot(up.cfi_idx) : 0u;
    for (unsigned t = 0; t < Q::tageNTables; ++t) { updates[t].old_ctrs = old_c; updates[t].taken = taken_bcast; }
    if (commit(up)) {
      LLMCPP_FOR_EACH_BIT(lane, Q::bankWidth, up.br_mask) {
        const unsigned choice = field(meta, Q::tageProviderPos + Q::tageChoiceSz * lane, Q::tageChoiceSz);
        const unsigned provider = choice & chisel::low_mask(Q::tageIndexSz);
        if (chisel::bit(choice, Q::tageIndexSz) && provider < Q::tageNTables) {
          auto& wr = updates[provider];
          const unsigned mask = chisel::onehot(lane);
          const bool cfi = up.cfi_idx == lane;
          wr.mask |= mask;
          wr.u_mask |= mask;
          if (cfi && up.cfi_valid && up.taken) wr.taken |= mask;
          const auto old_u = field(meta, Q::tageUPos + 2 * lane, 2);
          const bool alt_differs = field(meta, Q::tageAltPos + lane, 1);
          wr.us |= (alt_differs ? sat(old_u, !(cfi && up.mispredicted), 3) : old_u) << (2 * lane);
        }
      }
      if (up.mispredicted && up.cfi_valid) {
        const unsigned lane = up.cfi_idx;
        const unsigned mask = chisel::onehot(lane);
        const unsigned choice = field(meta, Q::tageChoiceSz * lane, Q::tageChoiceSz);
        const unsigned alloc = choice & chisel::low_mask(Q::tageIndexSz);
        if (chisel::bit(choice, Q::tageIndexSz)) {
          if (alloc < Q::tageNTables) {
            auto& wr = updates[alloc];
            wr.mask |= mask;
            wr.u_mask |= mask;
            wr.alloc |= mask;
            if (up.taken) wr.taken |= mask;
            else wr.taken &= ~mask;
            wr.us &= ~(3u << (2 * lane));
          }
        } else {
          const unsigned prov = field(meta, Q::tageProviderPos + Q::tageChoiceSz * lane, Q::tageChoiceSz);
          if (chisel::bit(prov, Q::tageIndexSz)) {
            const unsigned p = prov & chisel::low_mask(Q::tageIndexSz);
            for (unsigned table = 0; table < Q::tageNTables; ++table) {
              if (table > p) {
                updates[table].u_mask |= mask;
                updates[table].us &= ~(3u << (2 * lane));
              }
            }
          }
        }
      }
    }
    tage_table_step_t<0, 128, 2,  7>(q, d, q.tage_hi_0, q.tage_lo_0, q.tage_tb_0, d.tage_hi_0, d.tage_lo_0, d.tage_tb_0, updates[0], reset);
    tage_table_step_t<1, 128, 4,  7>(q, d, q.tage_hi_1, q.tage_lo_1, q.tage_tb_1, d.tage_hi_1, d.tage_lo_1, d.tage_tb_1, updates[1], reset);
    tage_table_step_t<2, 256, 8,  8>(q, d, q.tage_hi_2, q.tage_lo_2, q.tage_tb_2, d.tage_hi_2, d.tage_lo_2, d.tage_tb_2, updates[2], reset);
    tage_table_step_t<3, 256, 16, 8>(q, d, q.tage_hi_3, q.tage_lo_3, q.tage_tb_3, d.tage_hi_3, d.tage_lo_3, d.tage_tb_3, updates[3], reset);
    tage_table_step_t<4, 128, 32, 9>(q, d, q.tage_hi_4, q.tage_lo_4, q.tage_tb_4, d.tage_hi_4, d.tage_lo_4, d.tage_tb_4, updates[4], reset);
    tage_table_step_t<5, 128, boom_cfg::kGlobalHistoryLength, 9>(q, d, q.tage_hi_5, q.tage_lo_5, q.tage_tb_5, d.tage_hi_5, d.tage_lo_5, d.tage_tb_5, updates[5], reset);
    d.tage_s2_valid = q.f1_valid;
    d.tage_update_pc = up.pc;
    d.tage_update_hist = up.ghist;
    d.alloc_lfsr = reset ? 1 : ((q.alloc_lfsr << 1) |
        (chisel::bit(q.alloc_lfsr, 4) ^ chisel::bit(q.alloc_lfsr, 5))) & chisel::low_mask(Q::tageNTables);
  }

  // loop.scala:66 speculative count forwarding and confident loop exit prediction.
  LLMCPP_HELPER unsigned loop_tag(uint64_t idx) {
    return (unsigned)((idx >> 4) & chisel::low_mask(Q::loopTagSz));
  }
  LLMCPP_HELPER bool loop_repair(const Q::Update& up, unsigned lane) {
    return up.valid && up.repair && chisel::bit(up.br_mask, lane);
  }
  LLMCPP_HELPER bool loop_mispredict(const Q::Update& up, unsigned lane) {
    return up.valid && up.mispredict && up.mispredicted && chisel::bit(up.br_mask, lane);
  }
  LLMCPP_HELPER unsigned loop_update_count(const Q::Update& up, unsigned lane) {
    return field(up.meta, Q::loopMetaPos + Q::loopCntSz * lane, Q::loopCntSz);
  }
  LLMCPP_HELPER llmcpp::u128 loop_predict(const Q& q, Tmp& t) {
    const auto idx = fetch_idx(q.f3_pc);
    const auto& up = q.s1_update;
    llmcpp::u128 meta = 0;
    for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
      const auto& entry = q.loop_pipe[lane].f3_entry;
      const unsigned scnt = loop_repair(up, lane) && fetch_idx(up.pc) == idx ?
                            loop_update_count(up, lane) : entry.s_cnt;
      t.loop_scnt[lane] = scnt;
      if (entry.tag == loop_tag(idx) && entry.conf == 7 && entry.p_cnt == scnt)
        t.f3[lane].taken = !t.f3[lane].taken;
      meta |= llmcpp::u128{scnt} << (Q::loopCntSz * lane);
    }
    return meta;
  }

  LLMCPP_HELPER Q::LoopEntry loop_train(const Q::LoopEntry& entry, unsigned tag, unsigned count) {
    auto result = entry;
    const bool tag_match = tag == entry.tag;
    const bool cnt_match = count == entry.p_cnt;
    if (entry.conf == 7) {
      if (tag_match) { result.s_cnt = 0; result.conf = 0; }
    } else if (tag_match) {
      result.s_cnt = 0;
      result.conf = cnt_match ? entry.conf + 1 : 0;
      if (!cnt_match) result.p_cnt = count;
      if (!entry.conf) result.age = 7;
    } else if (entry.conf && entry.age) {
      result.age = entry.age - 1;
    } else {
      result.tag = tag;
      result.conf = 1;
      result.s_cnt = 0;
      result.p_cnt = count;
      if (!entry.conf) result.age = 7;
    }
    return result;
  }
  LLMCPP_HELPER void loop_update(const Q& q, const Tmp& t, D& d, bool fire, bool reset) {
    const auto& up = q.s1_update;
    const auto update_idx = fetch_idx(up.pc);
    const auto f2_idx = fetch_idx(q.f2_pc);
    d.f4_idx = fetch_idx(q.f3_pc);
    d.loop_reset = reset_walk(q.loop_reset, Q::loopSets, reset);
    for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
      const unsigned base = lane * Q::loopSets;
      const bool repair = loop_repair(up, lane);
      const bool mispredict = loop_mispredict(up, lane);
      const unsigned count = loop_update_count(up, lane);
      const auto& pipe = q.loop_pipe[lane];
      auto& next = d.loop_pipe[lane];
      next.f3_entry = q.loop_entries[base + (unsigned)(f2_idx & (Q::loopSets - 1))];
      if (update_idx == f2_idx) {
        if (repair) next.f3_entry.s_cnt = count;
        else if (mispredict) next.f3_entry.s_cnt = 0;
      }
      next.f3_branch = t.f2[lane].valid && t.f2[lane].is_br;
      next.f4_entry = pipe.f3_entry;
      next.f4_scnt = t.loop_scnt[lane];
      next.f4_fire = fire && q.f3_valid && chisel::bit(q.f3_mask, lane) && pipe.f3_branch;

      const auto& f4 = pipe.f4_entry;
      const unsigned f4_slot = base + (unsigned)(q.f4_idx & (Q::loopSets - 1));
      const unsigned slot = base + (unsigned)(update_idx & (Q::loopSets - 1));
      if (pipe.f4_fire && f4.tag == loop_tag(q.f4_idx)) {
        auto entry = q.loop_entries[f4_slot];
        const bool exit = f4.conf == 7 && f4.p_cnt == pipe.f4_scnt;
        entry.age = exit ? 7 : sat(f4.age, true, 7);
        entry.s_cnt = exit ? 0 : (pipe.f4_scnt + 1) & chisel::low_mask(Q::loopCntSz);
        d.loop_entries.set(f4_slot, entry);
      }
      const auto entry = q.loop_entries[slot];
      if (q.loop_reset.active) {
        d.loop_entries.set(base + (q.loop_reset.idx & (Q::loopSets - 1)), Q::LoopEntry{});
      } else if (mispredict) {
        d.loop_entries.set(slot, loop_train(entry, loop_tag(update_idx), count));
      } else if (repair && entry.tag == loop_tag(update_idx) && !(pipe.f4_fire && update_idx == q.f4_idx)) {
        auto e2 = entry;
        e2.s_cnt = count;
        d.loop_entries.set(slot, e2);
      }
    }
  }

  template<unsigned stage, unsigned lane>
  LLMCPP_HELPER void store_prediction(Out_S& out, const Q::Prediction& pred) {
    if constexpr (stage == 1 && lane == 0) {
      out.io_resp_f1_preds_0_is_br = pred.is_br; out.io_resp_f1_preds_0_is_jal = pred.is_jal;
      out.io_resp_f1_preds_0_taken = pred.taken; out.io_resp_f1_preds_0_predicted_pc_valid = pred.valid;
      out.io_resp_f1_preds_0_predicted_pc_bits = pred.pc;
    }
    if constexpr (stage == 1 && lane == 1) {
      out.io_resp_f1_preds_1_is_br = pred.is_br; out.io_resp_f1_preds_1_is_jal = pred.is_jal;
      out.io_resp_f1_preds_1_taken = pred.taken; out.io_resp_f1_preds_1_predicted_pc_valid = pred.valid;
      out.io_resp_f1_preds_1_predicted_pc_bits = pred.pc;
    }
    if constexpr (stage == 1 && lane == 2) {
      out.io_resp_f1_preds_2_is_br = pred.is_br; out.io_resp_f1_preds_2_is_jal = pred.is_jal;
      out.io_resp_f1_preds_2_taken = pred.taken; out.io_resp_f1_preds_2_predicted_pc_valid = pred.valid;
      out.io_resp_f1_preds_2_predicted_pc_bits = pred.pc;
    }
    if constexpr (stage == 1 && lane == 3) {
      out.io_resp_f1_preds_3_is_br = pred.is_br; out.io_resp_f1_preds_3_is_jal = pred.is_jal;
      out.io_resp_f1_preds_3_taken = pred.taken; out.io_resp_f1_preds_3_predicted_pc_valid = pred.valid;
      out.io_resp_f1_preds_3_predicted_pc_bits = pred.pc;
    }
    if constexpr (stage == 2 && lane == 0) {
      out.io_resp_f2_preds_0_is_br = pred.is_br; out.io_resp_f2_preds_0_is_jal = pred.is_jal;
      out.io_resp_f2_preds_0_taken = pred.taken; out.io_resp_f2_preds_0_predicted_pc_valid = pred.valid;
      out.io_resp_f2_preds_0_predicted_pc_bits = pred.pc;
    }
    if constexpr (stage == 2 && lane == 1) {
      out.io_resp_f2_preds_1_is_br = pred.is_br; out.io_resp_f2_preds_1_is_jal = pred.is_jal;
      out.io_resp_f2_preds_1_taken = pred.taken; out.io_resp_f2_preds_1_predicted_pc_valid = pred.valid;
      out.io_resp_f2_preds_1_predicted_pc_bits = pred.pc;
    }
    if constexpr (stage == 2 && lane == 2) {
      out.io_resp_f2_preds_2_is_br = pred.is_br; out.io_resp_f2_preds_2_is_jal = pred.is_jal;
      out.io_resp_f2_preds_2_taken = pred.taken; out.io_resp_f2_preds_2_predicted_pc_valid = pred.valid;
      out.io_resp_f2_preds_2_predicted_pc_bits = pred.pc;
    }
    if constexpr (stage == 2 && lane == 3) {
      out.io_resp_f2_preds_3_is_br = pred.is_br; out.io_resp_f2_preds_3_is_jal = pred.is_jal;
      out.io_resp_f2_preds_3_taken = pred.taken; out.io_resp_f2_preds_3_predicted_pc_valid = pred.valid;
      out.io_resp_f2_preds_3_predicted_pc_bits = pred.pc;
    }
    if constexpr (stage == 3 && lane == 0) {
      out.io_resp_f3_preds_0_is_br = pred.is_br; out.io_resp_f3_preds_0_is_jal = pred.is_jal;
      out.io_resp_f3_preds_0_taken = pred.taken; out.io_resp_f3_preds_0_predicted_pc_valid = pred.valid;
      out.io_resp_f3_preds_0_predicted_pc_bits = pred.pc;
    }
    if constexpr (stage == 3 && lane == 1) {
      out.io_resp_f3_preds_1_is_br = pred.is_br; out.io_resp_f3_preds_1_is_jal = pred.is_jal;
      out.io_resp_f3_preds_1_taken = pred.taken; out.io_resp_f3_preds_1_predicted_pc_valid = pred.valid;
      out.io_resp_f3_preds_1_predicted_pc_bits = pred.pc;
    }
    if constexpr (stage == 3 && lane == 2) {
      out.io_resp_f3_preds_2_is_br = pred.is_br; out.io_resp_f3_preds_2_is_jal = pred.is_jal;
      out.io_resp_f3_preds_2_taken = pred.taken; out.io_resp_f3_preds_2_predicted_pc_valid = pred.valid;
      out.io_resp_f3_preds_2_predicted_pc_bits = pred.pc;
    }
    if constexpr (stage == 3 && lane == 3) {
      out.io_resp_f3_preds_3_is_br = pred.is_br; out.io_resp_f3_preds_3_is_jal = pred.is_jal;
      out.io_resp_f3_preds_3_taken = pred.taken; out.io_resp_f3_preds_3_predicted_pc_valid = pred.valid;
      out.io_resp_f3_preds_3_predicted_pc_bits = pred.pc;
    }
  }
  template<unsigned lane = 0>
  LLMCPP_HELPER void store_responses(Out_S& out, const Tmp& t) {
    if constexpr (lane < Q::bankWidth) {
      store_prediction<1, lane>(out, t.f1[lane]);
      store_prediction<2, lane>(out, t.f2[lane]);
      store_prediction<3, lane>(out, t.f3[lane]);
      store_responses<lane + 1>(out, t);
    }
  }

  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    micro_predict(q, t);
    bim_predict(q, t);
    btb_predict(q, t);
    const llmcpp::u128 tage_meta = tage_predict(q, t);
    const auto loop_meta = loop_predict(q, t);
    store_responses(out, t);
    out.io_resp_f3_pc = q.f3_pc;
    out.io_resp_f3_meta_0 = (loop_meta << Q::loopMetaPos) | (tage_meta << Q::tageMetaPos) |
        (q.btb_meta_f3 << Q::btbMetaPos) | (q.micro_meta_f3 << Q::bimMetaSz) | q.bim_meta_f3;
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    advance_request(in, q, d);
    micro_update(q, t, d, in.reset);
    bim_update(q, t, d, in.reset);
    btb_update(q, t, d, in.reset);
    tage_update(q, d, in.reset);
    loop_update(q, t, d, in.io_f3_fire, in.reset);
  }
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
};
static_assert(std::is_same_v<BranchPredictor::In, BranchPredictor_In> && std::is_same_v<BranchPredictor::Out, BranchPredictor_Out> && BranchPredictor::kFrameV3, "BranchPredictor: the generated frame was changed");
