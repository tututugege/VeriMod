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
      static constexpr int bankWidth = boom_cfg::kFetchWidth;
      static constexpr int fetchShift = chisel::log2ceil(bankWidth) + 1;
      static constexpr int pcBits = 12 + 9 * boom_cfg::kPgLevels + 1;
      static constexpr int offsetSz = 13;
      static constexpr int bimSets = 2048, btbSets = 128, btbWays = 2, microWays = 16;
      static constexpr int loopSets = 16, loopTagSz = 10, loopCntSz = 10;
      static constexpr int tageNTables = 6, tageMaxRows = 256, uBitPeriod = 2048;
      static constexpr int microWaySz = chisel::log2ceil(microWays);
      static constexpr int bimMetaSz = 2 * bankWidth;
      static constexpr int btbMetaPos = bimMetaSz + microWaySz + bankWidth;
      static constexpr int tageMetaPos = btbMetaPos + chisel::log2ceil(btbWays);
      static constexpr int tageIndexSz = chisel::log2ceil(tageNTables);
      static constexpr int tageChoiceSz = tageIndexSz + 1;
      static constexpr int tageCtrPos = tageChoiceSz * bankWidth;
      static constexpr int tageUPos = tageCtrPos + 3 * bankWidth;
      static constexpr int tageAltPos = tageUPos + 2 * bankWidth;
      static constexpr int tageProviderPos = tageAltPos + bankWidth;
      static constexpr int loopMetaPos = tageMetaPos + tageProviderPos + tageChoiceSz * bankWidth;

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
      struct BtbRow {
        uint32_t tag[bankWidth]{};
        uint16_t offset[bankWidth]{};
        unsigned is_br{}, extended{};
      };
      struct Bypass { unsigned idx{}, tag{}, ctrs{}; };
      struct TageRow {
        uint16_t tag[bankWidth]{};
        unsigned valid{}, ctrs{}, hi_us{}, lo_us{};
      };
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
      llmcpp::DArr<MicroEntry, bankWidth * microWays> micro;
      llmcpp::DArr<Prediction, bankWidth> micro_f2, micro_f3;
      unsigned micro_meta_f2{}, micro_meta_f3{};

      llmcpp::DArr<unsigned, bimSets> bim_data;
      llmcpp::DArr<Bypass, 2> bim_bypass;
      unsigned bim_enq_idx{}, s2_req_rdata{}, bim_meta_f3{}, bim_taken_f3{};

      llmcpp::DArr<BtbRow, btbSets * btbWays> btb;
      llmcpp::DArr<uint64_t, btbSets> ebtb;
      llmcpp::DArr<Prediction, bankWidth> btb_f2, btb_f3;
      unsigned btb_hits_f2{}, btb_hits_f3{}, btb_meta_f2{}, btb_meta_f3{};

      llmcpp::DArr<TageRow, tageNTables * tageMaxRows> tage_table;
      llmcpp::DArr<TagePipe, tageNTables> tage_pipe;
      llmcpp::DArr<Bypass, 2 * tageNTables> tage_bypass;
      bool tage_s2_valid{};
      uint64_t tage_update_pc{}, tage_update_hist{};
      unsigned alloc_lfsr{};

      llmcpp::DArr<LoopEntry, loopSets * bankWidth> loop_entries;
      llmcpp::DArr<LoopPipe, bankWidth> loop_pipe;
      uint64_t f4_idx{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    Q::Prediction f1[Q::bankWidth]{}, f2[Q::bankWidth]{}, f3[Q::bankWidth]{};
    unsigned micro_meta{}, btb_meta{}, btb_hits{}, bim_taken{};
    Q::Prediction btb_f1[Q::bankWidth]{};
    unsigned loop_scnt[Q::bankWidth]{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // BranchPredictor and its composed banks: ph_state resolves the prediction
    // pipeline; ph_next advances it and applies training and reset writes.
    LLMCPP_HELPER uint64_t fetch_idx(uint64_t pc) { return pc >> Q::fetchShift; }
    LLMCPP_HELPER unsigned field(llmcpp::u128 word, unsigned pos, unsigned width) {
      return (word >> pos) & chisel::low_mask(width);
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

    // predictor.scala:173 request and update register stages (single bank).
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

    // faubtb.scala:58 parallel tag lookup, with XOR-folded replacement way.
    LLMCPP_HELPER void micro_predict(const Q& q, Tmp& t) {
      constexpr int tagSz = Q::pcBits - Q::fetchShift;
      const auto idx = fetch_idx(q.f1_pc);
      const auto pc = idx << Q::fetchShift;
      unsigned hit_ways = 0, hits = 0;
      uint64_t alloc = idx;
      unsigned shift = tagSz % Q::microWaySz;
      for (unsigned way = 0; way < Q::microWays; ++way) {
        for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
          const auto tag = q.micro[way * Q::bankWidth + lane].tag;
          if (tag == idx) {
            hits |= chisel::onehot(lane);
            hit_ways |= chisel::onehot(way);
          }
          alloc ^= tag << shift;
          shift = (shift + tagSz) % Q::microWaySz;
        }
      }
      for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
        unsigned way = Q::microWays - 1;
        for (unsigned ways = hit_ways; ways; ways &= ways - 1) {
          const unsigned candidate = chisel::lowest_set(ways);
          if (q.micro[candidate * Q::bankWidth + lane].tag == idx) {
            way = candidate;
            break;
          }
        }
        const auto& entry = q.micro[way * Q::bankWidth + lane];
        const bool valid = q.f1_valid && chisel::bit(hits, lane);
        t.f1[lane] = {target_pc(pc, lane, entry.offset), valid, valid && entry.is_br,
                     valid && !entry.is_br, !entry.is_br || entry.ctr >= 2};
      }
      for (unsigned shift = Q::microWaySz; (alloc >> shift) != 0; shift += Q::microWaySz) {
        alloc ^= (alloc >> shift) & chisel::low_mask(Q::microWaySz);
      }
      const unsigned way = hit_ways ? chisel::PriorityEncoder<Q::microWays>(hit_ways) :
                                      alloc & (Q::microWays - 1);
      t.micro_meta = (hits << Q::microWaySz) | way;
    }

    // faubtb.scala:112 write the selected target and train its direction counters.
    LLMCPP_HELPER void micro_update(const Q& q, const Tmp& t, D& d, bool reset) {
      d.micro_meta_f3 = q.micro_meta_f2;
      d.micro_meta_f2 = t.micro_meta;
      for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
        d.micro_f3.at(lane) = q.micro_f2[lane];
        d.micro_f2.at(lane) = t.f1[lane];
      }
      const auto& up = q.s1_update;
      const unsigned way = field(up.meta, Q::bimMetaSz, Q::microWaySz);
      if (taken_cfi(up)) {
        d.micro.at(way * Q::bankWidth + up.cfi_idx).offset =
            (up.target - up.pc - 2 * up.cfi_idx) & chisel::low_mask(Q::offsetSz);
      }
      if (reset) {
        for (unsigned idx = 0; idx < Q::bankWidth * Q::microWays; ++idx) {
          auto& entry = d.micro.at(idx);
          entry.tag = 0;
          entry.is_br = false;
          entry.ctr = 0;
        }
      } else if (commit(up)) {
        chisel::for_each_set(up.br_mask | taken_cfi(up), [&](unsigned lane) {
          const unsigned idx = way * Q::bankWidth + lane;
          const bool taken = up.cfi_valid && up.cfi_idx == lane && (up.taken || up.is_jal);
          auto& entry = d.micro.at(idx);
          entry.tag = fetch_idx(up.pc);
          entry.is_br = chisel::bit(up.br_mask, lane);
          entry.ctr = field(up.meta, Q::bimMetaSz + Q::microWaySz + lane, 1)
                          ? sat(q.micro[idx].ctr, taken, 3) : taken ? 3 : 0;
        });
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
      d.s2_req_rdata = q.f1_valid ? q.bim_data[fetch_idx(q.f1_pc) & (Q::bimSets - 1)] : 0;
      d.bim_taken_f3 = t.bim_taken;
      d.bim_meta_f3 = q.s2_req_rdata;
      d.bim_reset = reset_walk(q.bim_reset, Q::bimSets, reset);
      if (q.bim_reset.active) {
        unsigned init = 0;
        for (unsigned lane = 0; lane < Q::bankWidth; ++lane) init |= 2u << (2 * lane);
        d.bim_data.at(q.bim_reset.idx) = init;
      }
      const auto& up = q.s1_update;
      const unsigned cfi = chisel::Fill(Q::bankWidth, up.cfi_valid) & chisel::onehot(up.cfi_idx);
      const unsigned mask = up.br_mask | cfi;
      if (commit(up) && mask) {
        const unsigned idx = fetch_idx(up.pc) & (Q::bimSets - 1);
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
        d.bim_bypass.at(slot) = {idx, 0, ctrs};
        if (!hit0 && !hit1) d.bim_enq_idx = q.bim_enq_idx ^ 1;
        if (!q.bim_reset.active) d.bim_data.at(idx) = (q.bim_data[idx] & ~write_mask) | (ctrs & write_mask);
      }
      if (reset) d.bim_enq_idx = 0;
    }

    // btb.scala:80 registered read address, then f2/f3 override on a tag hit.
    LLMCPP_HELPER void btb_predict(const Q& q, Tmp& t) {
      const auto idx = fetch_idx(q.f1_pc);
      const auto pc = idx << Q::fetchShift;
      const unsigned tag = idx >> chisel::log2ceil(Q::btbSets);
      const unsigned row = idx & (Q::btbSets - 1);
      const auto& way0 = q.btb[row];
      const auto& way1 = q.btb[Q::btbSets + row];
      unsigned alloc = tag;
      bool hit0_any = false;
      for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
        const unsigned tag0 = q.f1_valid ? way0.tag[lane] : 0;
        const unsigned tag1 = q.f1_valid ? way1.tag[lane] : 0;
        const bool hit0 = tag == tag0;
        const bool hit = hit0 || tag == tag1;
        hit0_any |= hit0;
        if (hit) t.btb_hits |= chisel::onehot(lane);
        alloc ^= tag0 ^ tag1;
        const auto& entry = hit0 ? way0 : way1;
        const bool valid = !q.btb_reset.active && q.f1_valid && hit;
        const bool br = chisel::bit(entry.is_br, lane);
        const auto target = q.f1_valid && chisel::bit(entry.extended, lane) ? q.ebtb[row] :
                            target_pc(pc, lane, q.f1_valid ? entry.offset[lane] : 0);
        t.btb_f1[lane] = {target, valid, valid && br, valid && !br, false};
        t.f2[lane] = chisel::bit(q.btb_hits_f2, lane) ? q.btb_f2[lane] : q.micro_f2[lane];
        t.f3[lane] = chisel::bit(q.btb_hits_f3, lane) ? q.btb_f3[lane] : q.micro_f3[lane];
        t.f2[lane].taken = chisel::bit(t.bim_taken, lane) || q.btb_f2[lane].is_jal;
        t.f3[lane].taken = chisel::bit(q.bim_taken_f3, lane) || q.btb_f3[lane].is_jal;
      }
      t.btb_meta = t.btb_hits ? !hit0_any : __builtin_parity(alloc);
    }

    // btb.scala:137 masked writes, with a shared absolute-target table.
    LLMCPP_HELPER void btb_update(const Q& q, const Tmp& t, D& d, bool reset) {
      d.btb_hits_f3 = q.btb_hits_f2;
      d.btb_hits_f2 = t.btb_hits;
      d.btb_meta_f3 = q.btb_meta_f2;
      d.btb_meta_f2 = t.btb_meta;
      for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
        d.btb_f3.at(lane) = t.f2[lane];
        d.btb_f3.at(lane).is_jal = q.btb_f2[lane].is_jal;
        d.btb_f2.at(lane) = t.btb_f1[lane];
      }
      const auto& up = q.s1_update;
      const auto idx = fetch_idx(up.pc);
      const unsigned row = idx & (Q::btbSets - 1);
      const unsigned data_mask = taken_cfi(up);
      const unsigned meta_mask = up.valid ? (data_mask | up.br_mask) &
          (chisel::Fill(Q::bankWidth, commit(up)) | up.btb_mispredicts) : 0;
      const uint64_t offset = (up.target - up.pc - 2 * up.cfi_idx) & chisel::low_mask(Q::pcBits);
      const auto limit = chisel::onehot(Q::offsetSz - 1);
      const bool extended = ((offset + limit) & chisel::low_mask(Q::pcBits)) >= 2 * limit;
      if (data_mask && extended) d.ebtb.at(row) = up.target;
      d.btb_reset = reset_walk(q.btb_reset, Q::btbSets, reset);
      if (q.btb_reset.active) {
        for (unsigned way = 0; way < Q::btbWays; ++way) d.btb.at(way * Q::btbSets + q.btb_reset.idx) = {};
      } else if (data_mask || meta_mask) {
        auto& entry = d.btb.at(field(up.meta, Q::btbMetaPos, chisel::log2ceil(Q::btbWays)) * Q::btbSets + row);
        if (data_mask) {
          entry.offset[up.cfi_idx] = offset & chisel::low_mask(Q::offsetSz);
          entry.extended = (entry.extended & ~data_mask) | (extended ? data_mask : 0);
        }
        chisel::for_each_set(meta_mask, [&](unsigned lane) {
          entry.tag[lane] = chisel::bit(up.btb_mispredicts, lane) ? 0 : idx >> chisel::log2ceil(Q::btbSets);
        });
        entry.is_br = (entry.is_br & ~meta_mask) | (up.br_mask & meta_mask);
      }
    }

    // tage.scala:48 fold history separately for the index and tag.
    struct TageParams { unsigned rows, history, tagSz; };
    static constexpr TageParams tageParams[Q::tageNTables] = {
      {128, 2, 7}, {128, 4, 7}, {256, 8, 8}, {256, 16, 8}, {128, 32, 9},
      {128, boom_cfg::kGlobalHistoryLength, 9}
    };
    LLMCPP_HELPER unsigned fold_history(uint64_t hist, unsigned length, unsigned width) {
      hist &= chisel::low_mask(length);
      unsigned folded = 0;
      for (; hist; hist >>= width) folded ^= hist & chisel::low_mask(width);
      return folded;
    }
    struct TageHash { unsigned idx, tag; };
    LLMCPP_HELPER TageHash tage_hash(const TageParams& params, uint64_t pc, uint64_t hist) {
      const auto idx = fetch_idx(pc);
      const unsigned idxSz = chisel::log2ceil(params.rows);
      const unsigned hash_idx = (idx ^ fold_history(hist, params.history, idxSz)) & (params.rows - 1);
      const unsigned tag = ((idx >> idxSz) ^ fold_history(hist, params.history, params.tagSz)) & chisel::low_mask(params.tagSz);
      return {hash_idx, tag};
    }

    // tage.scala:87 synchronous read, hit register, aging and bypassed writes.
    LLMCPP_HELPER void tage_table_step(const Q& q, D& d, unsigned table, const Q::TageWrite& update, bool reset) {
      const auto& params = tageParams[table];
      const auto& pipe = q.tage_pipe[table];
      auto& next = d.tage_pipe.at(table);
      const unsigned base = table * Q::tageMaxRows;
      const auto req = tage_hash(params, q.f1_pc, q.f1_ghist);
      next.s2_idx = req.idx;
      next.s2_tag = req.tag;
      next.hits = 0;
      next.ctrs = next.hi_us = next.lo_us = 0;
      if (q.tage_s2_valid) {
        const auto& row = q.tage_table[base + pipe.s2_idx];
        next.ctrs = row.ctrs;
        next.hi_us = row.hi_us;
        next.lo_us = row.lo_us;
        if (!pipe.reset.active) {
          chisel::for_each_set(row.valid, [&](unsigned lane) {
            if (row.tag[lane] == pipe.s2_tag) next.hits |= chisel::onehot(lane);
          });
        }
      }

      next.reset = reset_walk(pipe.reset, params.rows, reset);
      next.clear_u_ctr = reset ? 0 : pipe.reset.active ? 1 :
        (pipe.clear_u_ctr + 1) & (2 * Q::uBitPeriod * params.rows - 1);
      next.update = update;
      if (pipe.reset.active) d.tage_table.at(base + pipe.reset.idx) = {};
      const bool clear_u = !(pipe.clear_u_ctr & (Q::uBitPeriod - 1));
      const auto clear_idx = pipe.clear_u_ctr / Q::uBitPeriod;
      const bool clear_hi = clear_u && clear_idx >= params.rows;
      const bool clear_lo = clear_u && !clear_hi;
      if (!pipe.reset.active && clear_u) {
        auto& row = d.tage_table.at(base + (clear_idx & (params.rows - 1)));
        if (clear_hi) row.hi_us = 0;
        else row.lo_us = 0;
      }

      const auto& wr = pipe.update;
      if (wr.mask || wr.u_mask) {
        const auto dest = tage_hash(params, q.tage_update_pc, q.tage_update_hist);
        if (wr.mask) {
          const unsigned bp_base = table * 2;
          const auto& bp0 = q.tage_bypass[bp_base];
          const auto& bp1 = q.tage_bypass[bp_base + 1];
          const bool hit0 = !pipe.reset.active && bp0.idx == dest.idx && bp0.tag == dest.tag;
          const bool hit1 = !pipe.reset.active && bp1.idx == dest.idx && bp1.tag == dest.tag;
          const unsigned slot = hit0 ? 0 : hit1 ? 1 : pipe.enq_idx;
          const unsigned old_ctrs = hit0 || hit1 ? q.tage_bypass[bp_base + slot].ctrs : wr.old_ctrs;
          unsigned ctrs = 0, mask = 0;
          for (unsigned lane = 0; lane < Q::bankWidth; ++lane) {
            const bool taken = chisel::bit(wr.taken, lane);
            const unsigned ctr = chisel::bit(wr.alloc, lane) ? (taken ? 4 : 3) : sat(field(old_ctrs, 3 * lane, 3), taken, 7);
            ctrs |= ctr << (3 * lane);
            if (chisel::bit(wr.mask, lane)) mask |= 7u << (3 * lane);
          }
          d.tage_bypass.at(bp_base + slot) = {dest.idx, dest.tag, ctrs};
          if (!hit0 && !hit1) next.enq_idx = pipe.enq_idx ^ 1;
          if (!pipe.reset.active) {
            auto& row = d.tage_table.at(base + dest.idx);
            row.valid |= wr.mask;
            row.ctrs = (row.ctrs & ~mask) | (ctrs & mask);
            chisel::for_each_set(wr.mask, [&](unsigned lane) { row.tag[lane] = dest.tag; });
          }
        }
        if (wr.u_mask && !pipe.reset.active && !(clear_hi && clear_lo)) {
          auto& row = d.tage_table.at(base + dest.idx);
          chisel::for_each_set(wr.u_mask, [&](unsigned lane) {
            const unsigned mask = chisel::onehot(lane);
            if (!clear_hi) row.hi_us = (row.hi_us & ~mask) | (chisel::bit(wr.us, 2 * lane + 1) ? mask : 0);
            if (!clear_lo) row.lo_us = (row.lo_us & ~mask) | (chisel::bit(wr.us, 2 * lane) ? mask : 0);
          });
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
      // Old counters feed the per-table bypass even for lanes not being written.
      const unsigned taken_mask = (up.cfi_valid && up.taken) ? chisel::onehot(up.cfi_idx) : 0;
      for (auto& wr : updates) {
        wr.old_ctrs = field(meta, Q::tageCtrPos, 3 * Q::bankWidth);
        wr.taken = taken_mask;
      }
      if (commit(up)) {
        chisel::for_each_set(up.br_mask, [&](unsigned lane) {
          const unsigned choice = field(meta, Q::tageProviderPos + Q::tageChoiceSz * lane, Q::tageChoiceSz);
          const unsigned provider = choice & chisel::low_mask(Q::tageIndexSz);
          if (!chisel::bit(choice, Q::tageIndexSz) || provider >= Q::tageNTables) return;
          auto& wr = updates[provider];
          const unsigned mask = chisel::onehot(lane);
          const bool cfi = up.cfi_idx == lane;
          wr.mask |= mask;
          wr.u_mask |= mask;
          if (cfi && up.cfi_valid && up.taken) wr.taken |= mask;
          const auto old_u = field(meta, Q::tageUPos + 2 * lane, 2);
          const bool alt_differs = field(meta, Q::tageAltPos + lane, 1);
          wr.us |= (alt_differs ? sat(old_u, !(cfi && up.mispredicted), 3) : old_u) << (2 * lane);
        });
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
              for (unsigned table = 1 + (prov & chisel::low_mask(Q::tageIndexSz)); table < Q::tageNTables; ++table) {
                updates[table].u_mask |= mask;
                updates[table].us &= ~(3u << (2 * lane));
              }
            }
          }
        }
      }
      for (unsigned table = 0; table < Q::tageNTables; ++table)
        tage_table_step(q, d, table, updates[table], reset);
      d.tage_s2_valid = q.f1_valid;
      d.tage_update_pc = up.pc;
      d.tage_update_hist = up.ghist;
      // MaxPeriodFibonacciLFSR_3.sv:63 all four generators have the same seed and taps.
      d.alloc_lfsr = reset ? 1 : ((q.alloc_lfsr << 1) |
          (chisel::bit(q.alloc_lfsr, 4) ^ chisel::bit(q.alloc_lfsr, 5))) & chisel::low_mask(Q::tageNTables);
    }

    // loop.scala:66 speculative count forwarding and confident loop exit prediction.
    LLMCPP_HELPER unsigned loop_tag(uint64_t idx) {
      return (idx >> chisel::log2ceil(Q::loopSets)) & chisel::low_mask(Q::loopTagSz);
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

    // loop.scala:92 speculative count advance and recovery/training priority.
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
        auto& next = d.loop_pipe.at(lane);
        next.f3_entry = q.loop_entries[base + (f2_idx & (Q::loopSets - 1))];
        if (update_idx == f2_idx) {
          if (repair) next.f3_entry.s_cnt = count;
          else if (mispredict) next.f3_entry.s_cnt = 0;
        }
        next.f3_branch = t.f2[lane].valid && t.f2[lane].is_br;
        next.f4_entry = pipe.f3_entry;
        next.f4_scnt = t.loop_scnt[lane];
        next.f4_fire = fire && q.f3_valid && chisel::bit(q.f3_mask, lane) && pipe.f3_branch;
        const auto& f4 = pipe.f4_entry;
        if (pipe.f4_fire && f4.tag == loop_tag(q.f4_idx)) {
          auto& entry = d.loop_entries.at(base + (q.f4_idx & (Q::loopSets - 1)));
          const bool exit = f4.conf == 7 && f4.p_cnt == pipe.f4_scnt;
          entry.age = exit ? 7 : sat(f4.age, true, 7);
          entry.s_cnt = exit ? 0 : (pipe.f4_scnt + 1) & chisel::low_mask(Q::loopCntSz);
        }
        const unsigned slot = base + (update_idx & (Q::loopSets - 1));
        const auto& entry = q.loop_entries[slot];
        if (q.loop_reset.active) {
          d.loop_entries.at(base + q.loop_reset.idx) = {};
        } else if (mispredict) {
          d.loop_entries.at(slot) = loop_train(entry, loop_tag(update_idx), count);
        } else if (repair && entry.tag == loop_tag(update_idx) && !(pipe.f4_fire && update_idx == q.f4_idx)) {
          d.loop_entries.at(slot) = entry;
          d.loop_entries.at(slot).s_cnt = count;
        }
      }
    }

    // predictor.scala:269 direct (unshuffled) predictions of the one bank.
    template<unsigned stage, unsigned lane>
    LLMCPP_HELPER void store_prediction(Out_S& out, const Q::Prediction& pred) {
      if constexpr (stage == 1 && lane == 0) {
        out.io_resp_f1_preds_0_is_br = pred.is_br;
        out.io_resp_f1_preds_0_is_jal = pred.is_jal;
        out.io_resp_f1_preds_0_taken = pred.taken;
        out.io_resp_f1_preds_0_predicted_pc_valid = pred.valid;
        out.io_resp_f1_preds_0_predicted_pc_bits = pred.pc;
      }
      if constexpr (stage == 1 && lane == 1) {
        out.io_resp_f1_preds_1_is_br = pred.is_br;
        out.io_resp_f1_preds_1_is_jal = pred.is_jal;
        out.io_resp_f1_preds_1_taken = pred.taken;
        out.io_resp_f1_preds_1_predicted_pc_valid = pred.valid;
        out.io_resp_f1_preds_1_predicted_pc_bits = pred.pc;
      }
      if constexpr (stage == 1 && lane == 2) {
        out.io_resp_f1_preds_2_is_br = pred.is_br;
        out.io_resp_f1_preds_2_is_jal = pred.is_jal;
        out.io_resp_f1_preds_2_taken = pred.taken;
        out.io_resp_f1_preds_2_predicted_pc_valid = pred.valid;
        out.io_resp_f1_preds_2_predicted_pc_bits = pred.pc;
      }
      if constexpr (stage == 1 && lane == 3) {
        out.io_resp_f1_preds_3_is_br = pred.is_br;
        out.io_resp_f1_preds_3_is_jal = pred.is_jal;
        out.io_resp_f1_preds_3_taken = pred.taken;
        out.io_resp_f1_preds_3_predicted_pc_valid = pred.valid;
        out.io_resp_f1_preds_3_predicted_pc_bits = pred.pc;
      }
      if constexpr (stage == 2 && lane == 0) {
        out.io_resp_f2_preds_0_is_br = pred.is_br;
        out.io_resp_f2_preds_0_is_jal = pred.is_jal;
        out.io_resp_f2_preds_0_taken = pred.taken;
        out.io_resp_f2_preds_0_predicted_pc_valid = pred.valid;
        out.io_resp_f2_preds_0_predicted_pc_bits = pred.pc;
      }
      if constexpr (stage == 2 && lane == 1) {
        out.io_resp_f2_preds_1_is_br = pred.is_br;
        out.io_resp_f2_preds_1_is_jal = pred.is_jal;
        out.io_resp_f2_preds_1_taken = pred.taken;
        out.io_resp_f2_preds_1_predicted_pc_valid = pred.valid;
        out.io_resp_f2_preds_1_predicted_pc_bits = pred.pc;
      }
      if constexpr (stage == 2 && lane == 2) {
        out.io_resp_f2_preds_2_is_br = pred.is_br;
        out.io_resp_f2_preds_2_is_jal = pred.is_jal;
        out.io_resp_f2_preds_2_taken = pred.taken;
        out.io_resp_f2_preds_2_predicted_pc_valid = pred.valid;
        out.io_resp_f2_preds_2_predicted_pc_bits = pred.pc;
      }
      if constexpr (stage == 2 && lane == 3) {
        out.io_resp_f2_preds_3_is_br = pred.is_br;
        out.io_resp_f2_preds_3_is_jal = pred.is_jal;
        out.io_resp_f2_preds_3_taken = pred.taken;
        out.io_resp_f2_preds_3_predicted_pc_valid = pred.valid;
        out.io_resp_f2_preds_3_predicted_pc_bits = pred.pc;
      }
      if constexpr (stage == 3 && lane == 0) {
        out.io_resp_f3_preds_0_is_br = pred.is_br;
        out.io_resp_f3_preds_0_is_jal = pred.is_jal;
        out.io_resp_f3_preds_0_taken = pred.taken;
        out.io_resp_f3_preds_0_predicted_pc_valid = pred.valid;
        out.io_resp_f3_preds_0_predicted_pc_bits = pred.pc;
      }
      if constexpr (stage == 3 && lane == 1) {
        out.io_resp_f3_preds_1_is_br = pred.is_br;
        out.io_resp_f3_preds_1_is_jal = pred.is_jal;
        out.io_resp_f3_preds_1_taken = pred.taken;
        out.io_resp_f3_preds_1_predicted_pc_valid = pred.valid;
        out.io_resp_f3_preds_1_predicted_pc_bits = pred.pc;
      }
      if constexpr (stage == 3 && lane == 2) {
        out.io_resp_f3_preds_2_is_br = pred.is_br;
        out.io_resp_f3_preds_2_is_jal = pred.is_jal;
        out.io_resp_f3_preds_2_taken = pred.taken;
        out.io_resp_f3_preds_2_predicted_pc_valid = pred.valid;
        out.io_resp_f3_preds_2_predicted_pc_bits = pred.pc;
      }
      if constexpr (stage == 3 && lane == 3) {
        out.io_resp_f3_preds_3_is_br = pred.is_br;
        out.io_resp_f3_preds_3_is_jal = pred.is_jal;
        out.io_resp_f3_preds_3_taken = pred.taken;
        out.io_resp_f3_preds_3_predicted_pc_valid = pred.valid;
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
    micro_predict(q, t);
    bim_predict(q, t);
    btb_predict(q, t);
    const llmcpp::u128 tage_meta = tage_predict(q, t);
    const auto loop_meta = loop_predict(q, t);
    store_responses(out, t);
    out.io_resp_f3_pc = q.f3_pc;
    out.io_resp_f3_meta_0 = (loop_meta << Q::loopMetaPos) | (tage_meta << Q::tageMetaPos) |
        (q.btb_meta_f3 << Q::btbMetaPos) | (q.micro_meta_f3 << Q::bimMetaSz) | q.bim_meta_f3;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    advance_request(in, q, d);
    micro_update(q, t, d, in.reset);
    bim_update(q, t, d, in.reset);
    btb_update(q, t, d, in.reset);
    tage_update(q, d, in.reset);
    loop_update(q, t, d, in.io_f3_fire, in.reset);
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
