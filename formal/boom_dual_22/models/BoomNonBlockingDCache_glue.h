// BoomNonBlockingDCache_glue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module BoomNonBlockingDCache__glue (the module BoomNonBlockingDCache with its child units cut out; their ports are the child__port fields), cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/BoomNonBlockingDCache_glue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "llmcpp_dual.h"
#include "gen/BoomNonBlockingDCache_glue_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/BoomNonBlockingDCache_glue_io.h"
struct BoomNonBlockingDCache_glue {
  using In = BoomNonBlockingDCache_glue_In; using Out = BoomNonBlockingDCache_glue_Out; using Care = BoomNonBlockingDCache_glue_Care; using Out_S = BoomNonBlockingDCache_glue_Out_S;
  using In_0 = BoomNonBlockingDCache_glue_In_0; using Out_0 = BoomNonBlockingDCache_glue_Out_0;
  using In_1 = BoomNonBlockingDCache_glue_In_1; using Out_1 = BoomNonBlockingDCache_glue_Out_1;
  using In_2 = BoomNonBlockingDCache_glue_In_2; using Out_2 = BoomNonBlockingDCache_glue_Out_2;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      enum : int {
        nWays = boom_cfg::kNWays,
        nSets = boom_cfg::kNSets,
        rowBytes = boom_cfg::kRowBits / 8,
        blockBytes = 64,
        blockOffBits = chisel::log2ceil(blockBytes),
        rowOffBits = chisel::log2ceil(rowBytes),
        refillCycles = blockBytes / rowBytes,
        untagBits = blockOffBits + chisel::log2ceil(nSets),
        nDataRows = nSets * refillCycles,
        nMSHRs = boom_cfg::kNMSHRs
      };
      struct Request {
        boom::MicroOp uop{};
        uint64_t addr{}, data{};
        bool is_hella{};
      };
      struct Meta { uint32_t tag{}; uint8_t coh{}; };
      struct DataRow { uint64_t way[nWays]{}; };
      struct MetaRow { Meta way[nWays]{}; };
      struct Store { uint64_t addr{}, data{}; bool valid{}; };
      enum Type { t_replay, t_probe, t_wb, t_mshr_meta_read, t_lsu, t_prefetch };
      enum WbState { wb_invalid, wb_fill_buffer, wb_lsu_release, wb_active, wb_grant };
      enum ProbeState { p_invalid, p_meta_read, p_meta_resp, p_mshr_req, p_mshr_resp,
                        p_lsu_release, p_release, p_writeback_req, p_writeback_resp,
                        p_meta_write, p_meta_write_resp };
      struct WbReq { uint32_t tag{}; unsigned idx{}, param{}, way_en{}; bool voluntary{}; };
      struct ProbeReq { uint32_t address{}; unsigned param{}, size{}, source{}; };

      Request s1_req{}, s2_req{};
      Type s1_type{}, s2_type{};
      bool s1_valid{}, s2_valid{}, s1_send_resp_or_nack{}, s2_send_resp_or_nack{};
      bool s2_nack_hit{}, s2_wb_idx_matches{};
      unsigned s1_way_en{}, s2_tag_match_way{}, s2_replaced_way{}, s3_way{};
      unsigned lrsc_count{};
      uint64_t lrsc_addr{};
      Store s3_req{}, s4_req{}, s5_req{};
      struct MetaTag {};
      struct Data0Tag {};
      struct Data1Tag {};
      struct Data2Tag {};
      struct Data3Tag {};
      struct WbBufTag {};
      MetaRow s2_meta{};
      unsigned meta_rst_cnt{};
      llmcpp::Sram<llmcpp::u128, nSets, 1, MetaTag> meta;
      unsigned meta_ridx{};
      bool meta_read_en{};
      llmcpp::Sram<uint64_t, nDataRows, 1, Data0Tag> data_w0;
      llmcpp::Sram<uint64_t, nDataRows, 1, Data1Tag> data_w1;
      llmcpp::Sram<uint64_t, nDataRows, 1, Data2Tag> data_w2;
      llmcpp::Sram<uint64_t, nDataRows, 1, Data3Tag> data_w3;
      unsigned data_ridx{}, data_read_en{};
      DataRow s2_data{};
      uint16_t replacer_lfsr{};
      bool replace{};

      WbReq wb_req{};
      WbState wb_state{};
      unsigned data_req_cnt{}, r1_data_req_cnt{}, r2_data_req_cnt{};
      bool r1_data_req_fired{}, r2_data_req_fired{}, wb_acked{};
      llmcpp::SmallTab<uint64_t, refillCycles, WbBufTag> wb_buffer;
      ProbeReq prober_req{};
      ProbeState prober_state{};
      unsigned prober_way_en{}, prober_old_coh{};
      unsigned beatsLeft{}, acquire_beats{};
      bool c_wb{}, c_probe{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool wb_read{}, wb_resp{}, wb_release{}, prober_wb_req{}, prober_rep{};
      bool wb_lsu_release{}, prober_lsu_release{}, prober_meta_write{}, prober_meta_read{};
      bool prober_mshr_wb_rdy{}, lrsc_valid{}, c_valid{}, c_wb{}, c_probe{}, c_fire{};
      bool meta_write_ready{}, meta_read_ready{}, replay_ready{}, meta_mshr_ready{}, lsu_ready{};
      bool wb_fire{}, prober_fire{}, mshr_meta_fire{}, replay_fire{}, req_valid{};
      bool hit{}, has_permission{}, nack_victim{}, nack_wb{}, nack{}, store_failed{};
      bool s2_lr{}, s2_sc{}, s2_sc_fail{}, lrsc_addr_match{}, release_ack{};
      bool acquire_fire{};
      unsigned acquire_beats_minus_one{}, hit_state{}, prober_report{}, prober_new_coh{};
      uint64_t s2_data_muxed{}, s2_data_word{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // BoomNonBlockingDCacheModule and its uncut children. State drives tag and
    // release outputs; ph_0 handles write-side feedback, ph_1 read arbitration
    // and miss eligibility, and ph_2 resolves ready-dependent responses.
    using Request = Q::Request;
    static constexpr int wordBytes = 8;  // RV64
    static constexpr int wordOffBits = chisel::log2ceil(wordBytes);
    static constexpr int lrscCycles = 80;  // CoreParams.lrscCycles
    static constexpr int lrscBackoff = 3;
    static constexpr unsigned allWays = chisel::low_mask(Q::nWays);
    enum MemCmd { M_XRD = 0, M_XWR, M_PFR, M_PFW, M_XA_SWAP, M_FLUSH_ALL,
                  M_XLR, M_XSC, M_XA_ADD, M_XA_XOR, M_XA_OR, M_XA_AND,
                  M_XA_MIN, M_XA_MAX, M_XA_MINU, M_XA_MAXU, M_HLVX, M_PWR };
    enum Coh { Nothing, Branch, Trunk, Dirty };
    // dcache.scala:632 ClientMetadata.onAccess and branch/exception filtering.
    LLMCPP_HELPER bool is_amo(unsigned cmd) { return cmd == M_XA_SWAP || (cmd >= M_XA_ADD && cmd <= M_XA_MAXU); }
    LLMCPP_HELPER bool is_read(unsigned cmd) { return cmd == M_XRD || cmd == M_HLVX || cmd == M_XLR || cmd == M_XSC || is_amo(cmd); }
    LLMCPP_HELPER bool is_write(unsigned cmd) { return cmd == M_XWR || cmd == M_PWR || cmd == M_XSC || is_amo(cmd); }
    template<class Inputs>
    LLMCPP_HELPER bool survives(const Inputs& in, const boom::MicroOp& uop) {
      return !(in.io_lsu_brupdate_b1_mispredict_mask & uop.br_mask) && !(in.io_lsu_exception && uop.uses_ldq);
    }

    // dcache.scala:24 BoomWritebackUnit interfaces and refill buffer.
    LLMCPP_HELPER unsigned index(uint64_t addr) {
      return (addr >> Q::blockOffBits) & (Q::nSets - 1);
    }
    LLMCPP_HELPER uint32_t block_address(uint32_t tag, unsigned idx) {
      return ((tag << chisel::log2ceil(Q::nSets)) | idx) << Q::blockOffBits;
    }
    LLMCPP_HELPER uint32_t wb_address(const Q& q) {
      return block_address(q.wb_req.tag, q.wb_req.idx);
    }
    LLMCPP_HELPER uint32_t wb_read_address(const Q& q) {
      return wb_address(q) | ((q.data_req_cnt % Q::refillCycles) << Q::rowOffBits);
    }
    LLMCPP_HELPER void writeback_next(const In& in, const Q& q, const Tmp& t, D& d) {
      if (q.wb_state == Q::wb_invalid && (t.prober_wb_req || in.mshrs__io_wb_req_valid)) {
        if (t.prober_wb_req) {
          d.wb_req = {q.prober_req.address >> Q::untagBits, index(q.prober_req.address),
                      t.prober_report, q.prober_way_en, false};
        } else {
          d.wb_req = {in.mshrs__io_wb_req_bits_tag, in.mshrs__io_wb_req_bits_idx,
                      in.mshrs__io_wb_req_bits_param, in.mshrs__io_wb_req_bits_way_en,
                      in.mshrs__io_wb_req_bits_voluntary != 0};
        }
        d.wb_state = Q::wb_fill_buffer;
        d.data_req_cnt = 0;
        d.wb_acked = false;
      } else if (q.wb_state == Q::wb_fill_buffer) {
        d.r1_data_req_fired = t.wb_fire;
        d.r1_data_req_cnt = t.wb_fire ? q.data_req_cnt : 0;
        d.r2_data_req_fired = q.r1_data_req_fired;
        d.r2_data_req_cnt = q.r1_data_req_cnt;
        if (t.wb_fire) d.data_req_cnt = q.data_req_cnt + 1;
        if (q.r2_data_req_fired) d.wb_buffer.set(q.r2_data_req_cnt & (Q::refillCycles - 1), t.s2_data_muxed);
        if (t.wb_resp) {
          d.wb_state = Q::wb_lsu_release;
          d.data_req_cnt = 0;
        }
      } else if (t.wb_lsu_release && in.io_lsu_release_ready) {
        d.wb_state = Q::wb_active;
      } else if (q.wb_state == Q::wb_active || q.wb_state == Q::wb_grant) {
        if (t.release_ack && in.auto_out_d_valid) d.wb_acked = true;
        if (t.wb_release && t.c_wb && t.c_fire) {
          d.data_req_cnt = q.data_req_cnt + 1;
          if (q.data_req_cnt == Q::refillCycles - 1)
            d.wb_state = q.wb_req.voluntary ? Q::wb_grant : Q::wb_invalid;
        }
        if (q.wb_state == Q::wb_grant && q.wb_acked) d.wb_state = Q::wb_invalid;
      }
      if (in.reset) {
        d.wb_state = Q::wb_invalid;
        d.r1_data_req_fired = d.r2_data_req_fired = d.wb_acked = false;
        d.data_req_cnt = 0;
      }
    }

    // dcache.scala:145 BoomProbeUnit, including ClientMetadata.onProbe.
    LLMCPP_HELPER void probe_permissions(const Q& q, Tmp& t) {
      enum { toT, toB, toN };
      enum { TtoB, TtoN, BtoN, TtoT, BtoB, NtoN };
      const unsigned coh = q.prober_way_en ? q.prober_old_coh : Nothing;
      const bool trunk = coh >= Trunk;
      switch (q.prober_req.param) {
        case toT:
          t.prober_report = trunk ? TtoT : coh == Branch ? BtoB : NtoN;
          t.prober_new_coh = trunk ? Trunk : coh;
          break;
        case toB:
          t.prober_report = trunk ? TtoB : coh == Branch ? BtoB : NtoN;
          t.prober_new_coh = coh ? Branch : Nothing;
          break;
        case toN:
          t.prober_report = trunk ? TtoN : coh == Branch ? BtoN : NtoN;
          t.prober_new_coh = Nothing;
          break;
        default:
          t.prober_report = t.prober_new_coh = 0;
      }
    }
    LLMCPP_HELPER void probe_next(const In& in, const Q& q, const Tmp& t, D& d) {
      switch (q.prober_state) {
        case Q::p_invalid:
          if (in.auto_out_b_valid && !t.lrsc_valid) {
            d.prober_req = {in.auto_out_b_bits_address, in.auto_out_b_bits_param,
                            in.auto_out_b_bits_size, in.auto_out_b_bits_source};
            d.prober_state = Q::p_meta_read;
          }
          break;
        case Q::p_meta_read:
          if (t.prober_fire) d.prober_state = Q::p_meta_resp;
          break;
        case Q::p_meta_resp: d.prober_state = Q::p_mshr_req; break;
        case Q::p_mshr_req:
          d.prober_old_coh = t.hit_state;
          d.prober_way_en = q.s2_tag_match_way;
          d.prober_state = in.mshrs__io_probe_rdy &&
                           (q.wb_state == Q::wb_invalid || q.wb_req.idx != index(q.prober_req.address))
                           ? Q::p_mshr_resp : Q::p_meta_read;
          break;
        case Q::p_mshr_resp:
          d.prober_state = q.prober_way_en && q.prober_old_coh == Dirty && q.prober_req.param < 3
                           ? Q::p_writeback_req : Q::p_lsu_release;
          break;
        case Q::p_lsu_release:
          if (!t.wb_lsu_release && in.io_lsu_release_ready) d.prober_state = Q::p_release;
          break;
        case Q::p_release:
          if (t.c_probe && t.c_fire) d.prober_state = q.prober_way_en ? Q::p_meta_write : Q::p_invalid;
          break;
        case Q::p_writeback_req:
          if (q.wb_state == Q::wb_invalid) d.prober_state = Q::p_writeback_resp;
          break;
        case Q::p_writeback_resp:
          if (q.wb_state == Q::wb_invalid) d.prober_state = Q::p_meta_write;
          break;
        case Q::p_meta_write:
          if (t.meta_write_ready && !in.mshrs__io_meta_write_valid) d.prober_state = Q::p_meta_write_resp;
          break;
        case Q::p_meta_write_resp: d.prober_state = Q::p_invalid; break;
      }
      if (in.reset) d.prober_state = Q::p_invalid;
    }

    // dcache.scala:420 Metadata and duplicated data arrays; arbiters favor low inputs.
    LLMCPP_HELPER void arrays_next(const In& in, const Q& q, const Tmp& t, D& d) {
      const bool meta_init = !t.meta_write_ready;
      if (meta_init) {
        d.meta.write(q.meta_rst_cnt & (Q::nSets - 1), llmcpp::u128{0});
        d.meta_rst_cnt = (q.meta_rst_cnt + 1u) & ((Q::nSets << 1) - 1);
      } else if (in.mshrs__io_meta_write_valid || t.prober_meta_write) {
        const bool mshr = in.mshrs__io_meta_write_valid;
        const unsigned idx = (mshr ? in.mshrs__io_meta_write_bits_idx : index(q.prober_req.address)) & (Q::nSets - 1);
        const unsigned ways = mshr ? in.mshrs__io_meta_write_bits_way_en : q.prober_way_en;
        const uint32_t tag = (mshr ? in.mshrs__io_meta_write_bits_data_tag : (q.prober_req.address >> Q::untagBits)) & 0xfffffu;
        const uint32_t coh = (mshr ? in.mshrs__io_meta_write_bits_data_coh_state : t.prober_new_coh) & 3u;
        const llmcpp::u128 packed = llmcpp::u128(tag) | (llmcpp::u128(coh) << 20);
        const llmcpp::u128 wmask = llmcpp::u128(0x3fffffull);
        llmcpp::u128 cur = q.meta.read(idx);
        if (ways & 1u) cur = (cur & ~(wmask << 0))  | (packed << 0);
        if (ways & 2u) cur = (cur & ~(wmask << 22)) | (packed << 22);
        if (ways & 4u) cur = (cur & ~(wmask << 44)) | (packed << 44);
        if (ways & 8u) cur = (cur & ~(wmask << 66)) | (packed << 66);
        d.meta.write(idx, cur);
      }
      if (in.reset) d.meta_rst_cnt = 0;
      d.meta_read_en = t.meta_read_ready && (in.mshrs__io_replay_valid || t.prober_meta_read ||
                        t.wb_read || in.mshrs__io_meta_read_valid || in.io_lsu_req_valid);
      if (d.meta_read_en) {
        d.meta_ridx = in.mshrs__io_replay_valid ? index(in.mshrs__io_replay_bits_addr) :
                      t.prober_meta_read ? index(q.prober_req.address) :
                      t.wb_read ? q.wb_req.idx : in.mshrs__io_meta_read_valid ? in.mshrs__io_meta_read_bits_idx :
                      index(in.io_lsu_req_bits_0_bits_addr);
      }

      const auto row = [](uint64_t addr) { return (addr >> Q::rowOffBits) & (Q::nDataRows - 1); };
      const bool replay = in.mshrs__io_replay_valid;
      d.data_read_en = replay ? in.mshrs__io_replay_bits_way_en : t.wb_read ? q.wb_req.way_en :
                       (in.io_lsu_req_valid && in.io_lsu_req_bits_0_valid) ? allWays : 0;
      d.data_ridx = row(replay ? in.mshrs__io_replay_bits_addr : t.wb_read ? wb_read_address(q) :
                         in.io_lsu_req_bits_0_bits_addr);
      const unsigned ridx = q.data_ridx & (Q::nDataRows - 1);
      d.s2_data.way[0] = (q.data_read_en & 1u) ? q.data_w0.read(ridx) : 0ull;
      d.s2_data.way[1] = (q.data_read_en & 2u) ? q.data_w1.read(ridx) : 0ull;
      d.s2_data.way[2] = (q.data_read_en & 4u) ? q.data_w2.read(ridx) : 0ull;
      d.s2_data.way[3] = (q.data_read_en & 8u) ? q.data_w3.read(ridx) : 0ull;
      if (q.s3_req.valid || in.mshrs__io_refill_valid) {
        const bool store = q.s3_req.valid;
        const unsigned idx = row(store ? q.s3_req.addr : in.mshrs__io_refill_bits_addr);
        const uint64_t data = store ? q.s3_req.data : in.mshrs__io_refill_bits_data;
        const unsigned ways = store ? q.s3_way : in.mshrs__io_refill_bits_way_en;
        if (ways & 1u) d.data_w0.write(idx, data);
        if (ways & 2u) d.data_w1.write(idx, data);
        if (ways & 4u) d.data_w2.write(idx, data);
        if (ways & 8u) d.data_w3.write(idx, data);
      }
    }

    // dcache.scala:579 Select the stage-zero request, even when no request fires.
    LLMCPP_HELPER void request_pipeline_next(const In& in, const Q& q, const Tmp& t, D& d) {
      using namespace BoomNonBlockingDCache_glue_io;
      const bool lsu_fire = t.lsu_ready && in.io_lsu_req_valid;
      const bool internal_read = t.wb_fire || t.prober_fire || t.mshr_meta_fire;
      auto& req = d.s1_req;
      if (lsu_fire) {
        d.s1_type = Q::t_lsu;
        load_io_lsu_req_bits_0_bits_uop(in, req.uop);
        req.addr = in.io_lsu_req_bits_0_bits_addr;
        req.data = in.io_lsu_req_bits_0_bits_data;
        req.is_hella = in.io_lsu_req_bits_0_bits_is_hella;
      } else if (internal_read) {
        d.s1_type = t.wb_fire ? Q::t_wb : t.prober_fire ? Q::t_probe : Q::t_mshr_meta_read;
        req = {};
        req.uop.dst_rtype = boom::RT_X;
        req.addr = t.wb_fire ? wb_read_address(q) : t.prober_fire ? (q.prober_req.address & ~uint64_t(Q::blockBytes - 1)) :
                   block_address(in.mshrs__io_meta_read_bits_tag, in.mshrs__io_meta_read_bits_idx);
      } else {
        d.s1_type = Q::t_replay;
        load_mshrs__io_replay_bits_uop(in, req.uop);
        req.addr = in.mshrs__io_replay_bits_addr;
        req.data = in.mshrs__io_replay_bits_data;
        req.is_hella = in.mshrs__io_replay_bits_is_hella;
      }
      d.s1_way_en = d.s1_type == Q::t_wb ? q.wb_req.way_en : d.s1_type == Q::t_mshr_meta_read ?
                    in.mshrs__io_meta_read_bits_way_en : in.mshrs__io_replay_bits_way_en;
      d.s1_valid = !in.reset && (lsu_fire ? in.io_lsu_req_bits_0_valid : internal_read || t.replay_fire) &&
                   survives(in, req.uop) && !(t.store_failed && lsu_fire && req.uop.uses_stq);
      d.s1_send_resp_or_nack = lsu_fire ? in.io_lsu_req_bits_0_valid :
                              t.replay_fire && is_read(in.mshrs__io_replay_bits_uop_mem_cmd);
      req.uop.br_mask &= ~in.io_lsu_brupdate_b1_resolve_mask;

      d.s2_req = q.s1_req;
      d.s2_req.uop.br_mask &= ~in.io_lsu_brupdate_b1_resolve_mask;
      d.s2_type = q.s1_type;
      d.s2_send_resp_or_nack = q.s1_send_resp_or_nack;
      d.s2_valid = q.s1_valid && !in.io_lsu_s1_kill_0 && survives(in, q.s1_req.uop) &&
                   !(t.store_failed && q.s1_type == Q::t_lsu && q.s1_req.uop.uses_stq);
      d.s2_nack_hit = q.prober_state != Q::p_invalid && index(q.s1_req.addr) == index(q.prober_req.address);
      d.s2_wb_idx_matches = q.wb_state != Q::wb_invalid && index(q.s1_req.addr) == q.wb_req.idx;
      if (q.meta_read_en) {
        const llmcpp::u128 mr = q.meta.read(q.meta_ridx & (Q::nSets - 1));
        for (unsigned w = 0u; w < (unsigned)Q::nWays; ++w) {
          d.s2_meta.way[w].tag = uint32_t((mr >> (22u * w)) & 0xfffffull);
          d.s2_meta.way[w].coh = uint8_t((mr >> (22u * w + 20u)) & 3ull);
        }
      } else {
        d.s2_meta = Q::MetaRow{};
      }
      if (q.s1_type == Q::t_replay || q.s1_type == Q::t_wb || q.s1_type == Q::t_mshr_meta_read) {
        d.s2_tag_match_way = q.s1_way_en;
      } else {
        unsigned ways = 0;
        for (unsigned way = 0; way < Q::nWays; ++way) {
          const auto& entry = d.s2_meta.way[way];
          if (entry.coh && entry.tag == (q.s1_req.addr >> Q::untagBits)) ways |= chisel::onehot(way);
        }
        d.s2_tag_match_way = ways;
      }
    }

    // dcache.scala:645 Tag match, permission, and coherence-state transition.
    LLMCPP_HELPER void check_access(const In_1& in, const Q& q, Tmp& t) {
      const auto cmd = q.s2_req.uop.mem_cmd;
      const bool write = is_write(cmd);
      const bool write_intent = write || cmd == M_XLR || cmd == M_PFW;
      t.has_permission = q.s2_tag_match_way && t.hit_state >= (write_intent ? Trunk : Branch);
      const bool stable = !write || t.hit_state == Dirty;
      t.hit = (t.has_permission && stable && !in.mshrs__io_block_hit_0) ||
              q.s2_type == Q::t_replay || q.s2_type == Q::t_wb;
      t.nack_victim = q.s2_valid && t.hit && in.mshrs__io_secondary_miss_0;
      t.nack_wb = q.s2_valid && !t.hit && q.s2_wb_idx_matches;
      t.req_valid = q.s2_valid && !t.hit && !q.s2_nack_hit && !t.nack_victim && !t.nack_wb &&
                    (q.s2_type == Q::t_lsu || q.s2_type == Q::t_prefetch) && survives(in, q.s2_req.uop) &&
                    (is_read(cmd) || write || cmd == M_PFR || cmd == M_PFW);
    }

    // dcache.scala:657 Load reservation, and replacement policy (line 716).
    LLMCPP_HELPER void reservation_next(const In& in, const Q& q, const Tmp& t, D& d) {
      const bool access = q.s2_valid && ((q.s2_type == Q::t_lsu && t.hit && !t.nack) ||
                          (q.s2_type == Q::t_replay && q.s2_req.uop.mem_cmd != M_FLUSH_ALL));
      if (access && t.s2_lr) d.lrsc_addr = q.s2_req.addr >> Q::blockOffBits;
      if (in.reset || (q.s2_valid && q.s2_type == Q::t_lsu && !t.hit && !t.has_permission &&
                       t.lrsc_addr_match && !t.nack)) d.lrsc_count = 0;
      else if (access) d.lrsc_count = !q.lrsc_count && t.s2_lr ? lrscCycles - 1 : 0;
      else if (q.lrsc_count) d.lrsc_count = q.lrsc_count - 1;
    }
    LLMCPP_HELPER void replacer_next(const Q& q, bool reset, bool miss, D& d) {
      d.s2_replaced_way = q.replacer_lfsr & chisel::low_mask(chisel::log2ceil(Q::nWays));
      if (reset) d.replacer_lfsr = 1;
      else if (miss) {
        const auto lfsr = q.replacer_lfsr;
        const bool feedback = chisel::bit(lfsr, 10) ^ chisel::bit(lfsr, 12) ^
                              chisel::bit(lfsr, 13) ^ chisel::bit(lfsr, 15);
        d.replacer_lfsr = (lfsr << 1) | feedback;
      }
    }

    // dcache.scala:817 TileLink C arbitration locks onto a multibeat writeback.
    LLMCPP_HELPER void tilelink_next(const In& in, const Q& q, const Tmp& t, D& d) {
      if (in.reset) {
        d.beatsLeft = d.acquire_beats = 0;
        d.c_wb = d.c_probe = false;
      } else {
        if (!q.beatsLeft) {
          d.c_wb = t.c_wb;
          d.c_probe = t.c_probe;
        }
        if (t.c_fire) d.beatsLeft = q.beatsLeft ? q.beatsLeft - 1 : t.c_wb ? Q::refillCycles - 1 : 0;
        if (t.acquire_fire) d.acquire_beats = q.acquire_beats ? q.acquire_beats - 1 : t.acquire_beats_minus_one;
      }
    }

    // dcache.scala:825 LoadGen applies narrower lanes and sign extension in order.
    LLMCPP_HELPER uint64_t load_data(const Request& req, uint64_t data, bool sc) {
      for (int level = wordOffBits - 1; level >= 0; --level) {
        const unsigned bits = 8 << level;
        const auto mask = chisel::low_mask(bits);
        const bool zero = sc && level == 0;
        const auto lane = zero ? 0 : (data >> (chisel::bit(req.addr, level) ? bits : 0)) & mask;
        const auto upper = zero || req.uop.mem_size == level
            ? chisel::Fill(64, req.uop.mem_signed && chisel::bit(lane, bits - 1)) : data;
        data = (upper & ~mask) | lane;
      }
      return data;
    }

    // dcache.scala:870 Store pipeline and bypass, with StoreGen and AMOALU.
    LLMCPP_HELPER uint64_t bypass_data(const Q& q, uint64_t array_data) {
      const auto word = q.s2_req.addr >> wordOffBits;
      if (q.s3_req.valid && word == (q.s3_req.addr >> wordOffBits)) return q.s3_req.data;
      if (q.s4_req.valid && word == (q.s4_req.addr >> wordOffBits)) return q.s4_req.data;
      if (q.s5_req.valid && word == (q.s5_req.addr >> wordOffBits)) return q.s5_req.data;
      return array_data;
    }
    LLMCPP_HELPER uint64_t store_alu(const Request& req, uint64_t lhs) {
      unsigned bytes = 1;
      for (int level = 0; level < wordOffBits; ++level) {
        const unsigned half_bytes = 1 << level;
        const bool upper_addr = chisel::bit(req.addr, level);
        const unsigned upper = (upper_addr ? bytes : 0) | chisel::Fill(half_bytes, req.uop.mem_size > level);
        bytes = (upper << half_bytes) | (upper_addr ? 0 : bytes);
      }
      uint64_t mask = 0;
      LLMCPP_FOR_EACH_BIT(byte, wordBytes, bytes) { mask |= uint64_t{0xff} << (8 * byte); }
      const uint64_t rhs = req.data;
      uint64_t result = rhs;
      switch (req.uop.mem_cmd) {
        case M_XA_ADD: {
          const uint64_t carry_mask = chisel::bit(bytes, 3) ? ~uint64_t{0} : ~chisel::onehot(31);
          result = (lhs & carry_mask) + (rhs & carry_mask);
          break;
        }
        case M_XA_XOR: result = lhs ^ rhs; break;
        case M_XA_OR: result = lhs | rhs; break;
        case M_XA_AND: result = lhs & rhs; break;
        case M_XA_MIN: case M_XA_MAX: case M_XA_MINU: case M_XA_MAXU: {
          const unsigned cmd = req.uop.mem_cmd;
          const unsigned width = chisel::bit(bytes, wordBytes / 2) ? 64 : 32;
          const auto sign = (cmd == M_XA_MIN || cmd == M_XA_MAX) ? chisel::onehot(width - 1) : 0;
          const auto val_mask = chisel::low_mask(width);
          const bool less = ((lhs & val_mask) ^ sign) < ((rhs & val_mask) ^ sign);
          const bool min = cmd == M_XA_MIN || cmd == M_XA_MINU;
          result = less == min ? lhs : rhs;
          break;
        }
      }
      return (result & mask) | (lhs & ~mask);
    }
    LLMCPP_HELPER void store_pipeline_next(const Q& q, const Tmp& t, D& d) {
      d.s3_req = {q.s2_req.addr, store_alu(q.s2_req, t.s2_data_word),
                  q.s2_valid && t.hit && is_write(q.s2_req.uop.mem_cmd) &&
                  !t.s2_sc_fail && !(q.s2_send_resp_or_nack && t.nack)};
      d.s3_way = q.s2_tag_match_way;
      d.s4_req = q.s3_req;
      d.s5_req = q.s4_req;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 109 outputs:
    //   auto_out_b_ready auto_out_c_bits_address auto_out_c_bits_data auto_out_c_bits_opcode auto_out_c_bits_param
    //   auto_out_c_bits_size auto_out_c_bits_source auto_out_c_valid io_lsu_nack_0_bits_is_hella
    //   io_lsu_nack_0_bits_uop_ldq_idx io_lsu_nack_0_bits_uop_stq_idx io_lsu_nack_0_bits_uop_uses_ldq
    //   io_lsu_nack_0_bits_uop_uses_stq io_lsu_release_bits_address io_lsu_release_valid
    //   mshrs__io_meta_resp_bits_coh_state mshrs__io_meta_resp_valid mshrs__io_meta_write_ready
    //   mshrs__io_prober_state_bits mshrs__io_prober_state_valid mshrs__io_refill_ready mshrs__io_req_0_bits_addr
    //   mshrs__io_req_0_bits_data mshrs__io_req_0_bits_is_hella mshrs__io_req_0_bits_old_meta_coh_state
    //   mshrs__io_req_0_bits_old_meta_tag mshrs__io_req_0_bits_tag_match mshrs__io_req_0_bits_uop_bp_debug_if
    //   mshrs__io_req_0_bits_uop_bp_xcpt_if mshrs__io_req_0_bits_uop_br_tag mshrs__io_req_0_bits_uop_bypassable
    //   mshrs__io_req_0_bits_uop_csr_addr mshrs__io_req_0_bits_uop_ctrl_br_type
    //   mshrs__io_req_0_bits_uop_ctrl_csr_cmd mshrs__io_req_0_bits_uop_ctrl_fcn_dw
    //   mshrs__io_req_0_bits_uop_ctrl_imm_sel mshrs__io_req_0_bits_uop_ctrl_is_load
    //   mshrs__io_req_0_bits_uop_ctrl_is_sta mshrs__io_req_0_bits_uop_ctrl_is_std
    //   mshrs__io_req_0_bits_uop_ctrl_op1_sel mshrs__io_req_0_bits_uop_ctrl_op2_sel
    //   mshrs__io_req_0_bits_uop_ctrl_op_fcn mshrs__io_req_0_bits_uop_debug_fsrc mshrs__io_req_0_bits_uop_debug_inst
    //   mshrs__io_req_0_bits_uop_debug_pc mshrs__io_req_0_bits_uop_debug_tsrc mshrs__io_req_0_bits_uop_dst_rtype
    //   mshrs__io_req_0_bits_uop_edge_inst mshrs__io_req_0_bits_uop_exc_cause mshrs__io_req_0_bits_uop_exception
    //   mshrs__io_req_0_bits_uop_flush_on_commit mshrs__io_req_0_bits_uop_fp_single mshrs__io_req_0_bits_uop_fp_val
    //   mshrs__io_req_0_bits_uop_frs3_en mshrs__io_req_0_bits_uop_ftq_idx mshrs__io_req_0_bits_uop_fu_code
    //   mshrs__io_req_0_bits_uop_imm_packed mshrs__io_req_0_bits_uop_inst mshrs__io_req_0_bits_uop_iq_type
    //   mshrs__io_req_0_bits_uop_is_amo mshrs__io_req_0_bits_uop_is_br mshrs__io_req_0_bits_uop_is_fence
    //   mshrs__io_req_0_bits_uop_is_fencei mshrs__io_req_0_bits_uop_is_jal mshrs__io_req_0_bits_uop_is_jalr
    //   mshrs__io_req_0_bits_uop_is_rvc mshrs__io_req_0_bits_uop_is_sfb mshrs__io_req_0_bits_uop_is_sys_pc2epc
    //   mshrs__io_req_0_bits_uop_is_unique mshrs__io_req_0_bits_uop_iw_p1_poisoned
    //   mshrs__io_req_0_bits_uop_iw_p2_poisoned mshrs__io_req_0_bits_uop_iw_state mshrs__io_req_0_bits_uop_ldq_idx
    //   mshrs__io_req_0_bits_uop_ldst mshrs__io_req_0_bits_uop_ldst_is_rs1 mshrs__io_req_0_bits_uop_ldst_val
    //   mshrs__io_req_0_bits_uop_lrs1 mshrs__io_req_0_bits_uop_lrs1_rtype mshrs__io_req_0_bits_uop_lrs2
    //   mshrs__io_req_0_bits_uop_lrs2_rtype mshrs__io_req_0_bits_uop_lrs3 mshrs__io_req_0_bits_uop_mem_cmd
    //   mshrs__io_req_0_bits_uop_mem_signed mshrs__io_req_0_bits_uop_mem_size mshrs__io_req_0_bits_uop_pc_lob
    //   mshrs__io_req_0_bits_uop_pdst mshrs__io_req_0_bits_uop_ppred mshrs__io_req_0_bits_uop_ppred_busy
    //   mshrs__io_req_0_bits_uop_prs1 mshrs__io_req_0_bits_uop_prs1_busy mshrs__io_req_0_bits_uop_prs2
    //   mshrs__io_req_0_bits_uop_prs2_busy mshrs__io_req_0_bits_uop_prs3 mshrs__io_req_0_bits_uop_prs3_busy
    //   mshrs__io_req_0_bits_uop_rob_idx mshrs__io_req_0_bits_uop_rxq_idx mshrs__io_req_0_bits_uop_stale_pdst
    //   mshrs__io_req_0_bits_uop_stq_idx mshrs__io_req_0_bits_uop_taken mshrs__io_req_0_bits_uop_uopc
    //   mshrs__io_req_0_bits_uop_uses_ldq mshrs__io_req_0_bits_uop_uses_stq mshrs__io_req_0_bits_uop_xcpt_ae_if
    //   mshrs__io_req_0_bits_uop_xcpt_ma_if mshrs__io_req_0_bits_uop_xcpt_pf_if mshrs__io_req_0_bits_way_en
    //   mshrs__io_req_is_probe_0 mshrs__io_wb_req_ready mshrs__io_wb_resp
    t.wb_read = q.wb_state == Q::wb_fill_buffer && q.data_req_cnt < Q::refillCycles;
    t.wb_resp = q.wb_state == Q::wb_fill_buffer && q.r2_data_req_fired && q.r2_data_req_cnt == Q::refillCycles - 1;
    t.wb_release = q.wb_state == Q::wb_active && q.data_req_cnt < Q::refillCycles;
    t.wb_lsu_release = q.wb_state == Q::wb_lsu_release;
    t.prober_meta_read = q.prober_state == Q::p_meta_read;
    t.prober_meta_write = q.prober_state == Q::p_meta_write;
    t.prober_rep = q.prober_state == Q::p_release;
    t.prober_wb_req = q.prober_state == Q::p_writeback_req;
    t.prober_lsu_release = q.prober_state == Q::p_lsu_release;
    t.prober_mshr_wb_rdy = q.prober_state < Q::p_release;
    probe_permissions(q, t);

    LLMCPP_FOR_EACH_BIT(way, Q::nWays, q.s2_tag_match_way) {
      t.hit_state |= q.s2_meta.way[way].coh;
      t.s2_data_muxed |= q.s2_data.way[way];
    }
    t.s2_data_word = bypass_data(q, t.s2_data_muxed);
    t.meta_write_ready = q.meta_rst_cnt == Q::nSets;
    t.lrsc_valid = q.lrsc_count > lrscBackoff;
    t.lrsc_addr_match = t.lrsc_valid && q.lrsc_addr == (q.s2_req.addr >> Q::blockOffBits);
    const bool lrsc_allowed = !q.s2_nack_hit || q.s2_type == Q::t_replay;
    t.s2_sc = lrsc_allowed && q.s2_req.uop.mem_cmd == M_XSC;
    t.s2_lr = lrsc_allowed && q.s2_req.uop.mem_cmd == M_XLR;
    t.s2_sc_fail = t.s2_sc && !t.lrsc_addr_match;

    // The generated uop writer also has a br_mask field, owned by ph_0.
    Out req_payload;
    BoomNonBlockingDCache_glue_io::store_mshrs__io_req_0_bits_uop(req_payload, q.s2_req.uop);
    out = req_payload;
    BoomNonBlockingDCache_glue_io::store_io_lsu_nack_0_bits_uop(out, q.s2_req.uop);
    out.io_lsu_nack_0_bits_is_hella = q.s2_req.is_hella;
    out.mshrs__io_req_0_bits_addr = q.s2_req.addr;
    out.mshrs__io_req_0_bits_data = q.s2_req.data;
    out.mshrs__io_req_0_bits_is_hella = q.s2_req.is_hella;
    const bool tag_match = q.s2_tag_match_way != 0;
    out.mshrs__io_req_0_bits_tag_match = tag_match;
    const auto& replacement = q.s2_meta.way[q.s2_replaced_way];
    out.mshrs__io_req_0_bits_old_meta_tag = replacement.tag;
    out.mshrs__io_req_0_bits_old_meta_coh_state = tag_match ? t.hit_state : replacement.coh;
    out.mshrs__io_req_0_bits_way_en = tag_match ? q.s2_tag_match_way : chisel::UIntToOH<Q::nWays>(q.s2_replaced_way);
    out.mshrs__io_req_is_probe_0 = q.s2_type == Q::t_probe && q.s2_valid;
    out.mshrs__io_meta_resp_valid = !q.s2_nack_hit || t.prober_mshr_wb_rdy;
    out.mshrs__io_meta_resp_bits_coh_state = t.hit_state;
    out.mshrs__io_meta_write_ready = t.meta_write_ready;
    out.mshrs__io_refill_ready = !q.s3_req.valid;
    out.mshrs__io_wb_req_ready = q.wb_state == Q::wb_invalid && !t.prober_wb_req;
    out.mshrs__io_wb_resp = t.wb_resp;
    out.mshrs__io_prober_state_valid = q.prober_state != Q::p_invalid;
    out.mshrs__io_prober_state_bits = q.prober_req.address;
    out.io_lsu_release_valid = t.wb_lsu_release || t.prober_lsu_release;
    out.io_lsu_release_bits_address = t.wb_lsu_release ? wb_address(q) : q.prober_req.address;

    out.auto_out_b_ready = q.prober_state == Q::p_invalid && !t.lrsc_valid;
    t.c_wb = q.beatsLeft ? q.c_wb : t.wb_release;
    t.c_probe = q.beatsLeft ? q.c_probe : !t.wb_release && t.prober_rep;
    t.c_valid = (t.c_wb && t.wb_release) || (t.c_probe && t.prober_rep);
    out.auto_out_c_valid = t.c_valid;
    out.auto_out_c_bits_opcode = t.c_wb ? (q.wb_req.voluntary ? 7 : 5) : t.c_probe ? 4 : 0;
    out.auto_out_c_bits_param = t.c_wb ? q.wb_req.param : t.c_probe ? t.prober_report : 0;
    out.auto_out_c_bits_size = t.c_wb ? Q::blockOffBits : t.c_probe ? q.prober_req.size : 0;
    out.auto_out_c_bits_source = t.c_wb ? unsigned(Q::nMSHRs) : t.c_probe ? q.prober_req.source : 0;
    out.auto_out_c_bits_address = t.c_wb ? wb_address(q) : t.c_probe ? q.prober_req.address : 0;
    out.auto_out_c_bits_data = t.c_wb ? q.wb_buffer[q.data_req_cnt % Q::refillCycles] : 0;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   io_lsu_ordered io_lsu_perf_release mshrs__io_replay_ready mshrs__io_req_0_bits_uop_br_mask
    //   inputs that become readable at this phase (43):
    //     auto_out_b_bits_address auto_out_b_bits_param auto_out_b_bits_size auto_out_c_ready auto_out_d_bits_data
    //     auto_out_d_bits_opcode auto_out_d_bits_param auto_out_d_bits_sink auto_out_d_bits_size auto_out_e_ready
    //     io_lsu_brupdate_b1_mispredict_mask io_lsu_brupdate_b1_resolve_mask io_lsu_exception mshrs__io_fence_rdy
    //     mshrs__io_mem_acquire_bits_address mshrs__io_mem_acquire_bits_data mshrs__io_mem_acquire_bits_mask
    //     mshrs__io_mem_acquire_bits_opcode mshrs__io_mem_acquire_bits_param mshrs__io_mem_acquire_bits_size
    //     mshrs__io_mem_acquire_bits_source mshrs__io_mem_acquire_valid mshrs__io_mem_finish_bits_sink
    //     mshrs__io_mem_finish_valid mshrs__io_meta_write_bits_data_coh_state mshrs__io_meta_write_bits_data_tag
    //     mshrs__io_meta_write_bits_idx mshrs__io_meta_write_bits_way_en mshrs__io_meta_write_valid
    //     mshrs__io_resp_bits_data mshrs__io_resp_bits_is_hella mshrs__io_resp_bits_uop_is_amo
    //     mshrs__io_resp_bits_uop_ldq_idx mshrs__io_resp_bits_uop_stq_idx mshrs__io_resp_bits_uop_uses_ldq
    //     mshrs__io_resp_bits_uop_uses_stq mshrs__io_wb_req_bits_idx mshrs__io_wb_req_bits_param
    //     mshrs__io_wb_req_bits_tag mshrs__io_wb_req_bits_voluntary mshrs__io_wb_req_bits_way_en
    //     mshrs__io_wb_req_valid reset
    t.meta_read_ready = t.meta_write_ready && !in.mshrs__io_meta_write_valid && !t.prober_meta_write;
    t.replay_ready = t.meta_read_ready;
    t.c_fire = t.c_valid && in.auto_out_c_ready;
    out.io_lsu_perf_release = t.c_fire && (!t.c_wb || q.beatsLeft == 1);
    out.io_lsu_ordered = in.mshrs__io_fence_rdy && !q.s1_valid && !q.s2_valid;
    out.mshrs__io_replay_ready = t.replay_ready;
    out.mshrs__io_req_0_bits_uop_br_mask = q.s2_req.uop.br_mask & ~in.io_lsu_brupdate_b1_resolve_mask;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 5 outputs:
    //   io_lsu_perf_acquire io_lsu_req_ready mshrs__io_mem_grant_valid mshrs__io_meta_read_ready
    //   mshrs__io_req_0_valid
    //   inputs that become readable at this phase (180):
    //     auto_out_a_ready auto_out_b_bits_source auto_out_b_valid auto_out_d_bits_source auto_out_d_valid
    //     io_lsu_release_ready io_lsu_req_bits_0_bits_data io_lsu_req_bits_0_bits_is_hella
    //     io_lsu_req_bits_0_bits_uop_bp_debug_if io_lsu_req_bits_0_bits_uop_bp_xcpt_if
    //     io_lsu_req_bits_0_bits_uop_br_mask io_lsu_req_bits_0_bits_uop_br_tag io_lsu_req_bits_0_bits_uop_bypassable
    //     io_lsu_req_bits_0_bits_uop_csr_addr io_lsu_req_bits_0_bits_uop_ctrl_br_type
    //     io_lsu_req_bits_0_bits_uop_ctrl_csr_cmd io_lsu_req_bits_0_bits_uop_ctrl_fcn_dw
    //     io_lsu_req_bits_0_bits_uop_ctrl_imm_sel io_lsu_req_bits_0_bits_uop_ctrl_is_load
    //     io_lsu_req_bits_0_bits_uop_ctrl_is_sta io_lsu_req_bits_0_bits_uop_ctrl_is_std
    //     io_lsu_req_bits_0_bits_uop_ctrl_op1_sel io_lsu_req_bits_0_bits_uop_ctrl_op2_sel
    //     io_lsu_req_bits_0_bits_uop_ctrl_op_fcn io_lsu_req_bits_0_bits_uop_debug_fsrc
    //     io_lsu_req_bits_0_bits_uop_debug_inst io_lsu_req_bits_0_bits_uop_debug_pc
    //     io_lsu_req_bits_0_bits_uop_debug_tsrc io_lsu_req_bits_0_bits_uop_dst_rtype
    //     io_lsu_req_bits_0_bits_uop_edge_inst io_lsu_req_bits_0_bits_uop_exc_cause
    //     io_lsu_req_bits_0_bits_uop_exception io_lsu_req_bits_0_bits_uop_flush_on_commit
    //     io_lsu_req_bits_0_bits_uop_fp_single io_lsu_req_bits_0_bits_uop_fp_val io_lsu_req_bits_0_bits_uop_frs3_en
    //     io_lsu_req_bits_0_bits_uop_ftq_idx io_lsu_req_bits_0_bits_uop_fu_code
    //     io_lsu_req_bits_0_bits_uop_imm_packed io_lsu_req_bits_0_bits_uop_inst io_lsu_req_bits_0_bits_uop_iq_type
    //     io_lsu_req_bits_0_bits_uop_is_amo io_lsu_req_bits_0_bits_uop_is_br io_lsu_req_bits_0_bits_uop_is_fence
    //     io_lsu_req_bits_0_bits_uop_is_fencei io_lsu_req_bits_0_bits_uop_is_jal io_lsu_req_bits_0_bits_uop_is_jalr
    //     io_lsu_req_bits_0_bits_uop_is_rvc io_lsu_req_bits_0_bits_uop_is_sfb
    //     io_lsu_req_bits_0_bits_uop_is_sys_pc2epc io_lsu_req_bits_0_bits_uop_is_unique
    //     io_lsu_req_bits_0_bits_uop_iw_p1_poisoned io_lsu_req_bits_0_bits_uop_iw_p2_poisoned
    //     io_lsu_req_bits_0_bits_uop_iw_state io_lsu_req_bits_0_bits_uop_ldq_idx io_lsu_req_bits_0_bits_uop_ldst
    //     io_lsu_req_bits_0_bits_uop_ldst_is_rs1 io_lsu_req_bits_0_bits_uop_ldst_val io_lsu_req_bits_0_bits_uop_lrs1
    //     io_lsu_req_bits_0_bits_uop_lrs1_rtype io_lsu_req_bits_0_bits_uop_lrs2
    //     io_lsu_req_bits_0_bits_uop_lrs2_rtype io_lsu_req_bits_0_bits_uop_lrs3 io_lsu_req_bits_0_bits_uop_mem_cmd
    //     io_lsu_req_bits_0_bits_uop_mem_signed io_lsu_req_bits_0_bits_uop_mem_size
    //     io_lsu_req_bits_0_bits_uop_pc_lob io_lsu_req_bits_0_bits_uop_pdst io_lsu_req_bits_0_bits_uop_ppred
    //     io_lsu_req_bits_0_bits_uop_ppred_busy io_lsu_req_bits_0_bits_uop_prs1 io_lsu_req_bits_0_bits_uop_prs1_busy
    //     io_lsu_req_bits_0_bits_uop_prs2 io_lsu_req_bits_0_bits_uop_prs2_busy io_lsu_req_bits_0_bits_uop_prs3
    //     io_lsu_req_bits_0_bits_uop_prs3_busy io_lsu_req_bits_0_bits_uop_rob_idx io_lsu_req_bits_0_bits_uop_rxq_idx
    //     io_lsu_req_bits_0_bits_uop_stale_pdst io_lsu_req_bits_0_bits_uop_stq_idx io_lsu_req_bits_0_bits_uop_taken
    //     io_lsu_req_bits_0_bits_uop_uopc io_lsu_req_bits_0_bits_uop_uses_ldq io_lsu_req_bits_0_bits_uop_uses_stq
    //     io_lsu_req_bits_0_bits_uop_xcpt_ae_if io_lsu_req_bits_0_bits_uop_xcpt_ma_if
    //     io_lsu_req_bits_0_bits_uop_xcpt_pf_if mshrs__io_block_hit_0 mshrs__io_meta_read_bits_idx
    //     mshrs__io_meta_read_bits_tag mshrs__io_meta_read_bits_way_en mshrs__io_meta_read_valid mshrs__io_probe_rdy
    //     mshrs__io_replay_bits_addr mshrs__io_replay_bits_data mshrs__io_replay_bits_is_hella
    //     mshrs__io_replay_bits_uop_bp_debug_if mshrs__io_replay_bits_uop_bp_xcpt_if
    //     mshrs__io_replay_bits_uop_br_mask mshrs__io_replay_bits_uop_br_tag mshrs__io_replay_bits_uop_bypassable
    //     mshrs__io_replay_bits_uop_csr_addr mshrs__io_replay_bits_uop_ctrl_br_type
    //     mshrs__io_replay_bits_uop_ctrl_csr_cmd mshrs__io_replay_bits_uop_ctrl_fcn_dw
    //     mshrs__io_replay_bits_uop_ctrl_imm_sel mshrs__io_replay_bits_uop_ctrl_is_load
    //     mshrs__io_replay_bits_uop_ctrl_is_sta mshrs__io_replay_bits_uop_ctrl_is_std
    //     mshrs__io_replay_bits_uop_ctrl_op1_sel mshrs__io_replay_bits_uop_ctrl_op2_sel
    //     mshrs__io_replay_bits_uop_ctrl_op_fcn mshrs__io_replay_bits_uop_debug_fsrc
    //     mshrs__io_replay_bits_uop_debug_inst mshrs__io_replay_bits_uop_debug_pc
    //     mshrs__io_replay_bits_uop_debug_tsrc mshrs__io_replay_bits_uop_dst_rtype
    //     mshrs__io_replay_bits_uop_edge_inst mshrs__io_replay_bits_uop_exc_cause
    //     mshrs__io_replay_bits_uop_exception mshrs__io_replay_bits_uop_flush_on_commit
    //     mshrs__io_replay_bits_uop_fp_single mshrs__io_replay_bits_uop_fp_val mshrs__io_replay_bits_uop_frs3_en
    //     mshrs__io_replay_bits_uop_ftq_idx mshrs__io_replay_bits_uop_fu_code mshrs__io_replay_bits_uop_imm_packed
    //     mshrs__io_replay_bits_uop_inst mshrs__io_replay_bits_uop_iq_type mshrs__io_replay_bits_uop_is_amo
    //     mshrs__io_replay_bits_uop_is_br mshrs__io_replay_bits_uop_is_fence mshrs__io_replay_bits_uop_is_fencei
    //     mshrs__io_replay_bits_uop_is_jal mshrs__io_replay_bits_uop_is_jalr mshrs__io_replay_bits_uop_is_rvc
    //     mshrs__io_replay_bits_uop_is_sfb mshrs__io_replay_bits_uop_is_sys_pc2epc
    //     mshrs__io_replay_bits_uop_is_unique mshrs__io_replay_bits_uop_iw_p1_poisoned
    //     mshrs__io_replay_bits_uop_iw_p2_poisoned mshrs__io_replay_bits_uop_iw_state
    //     mshrs__io_replay_bits_uop_ldq_idx mshrs__io_replay_bits_uop_ldst mshrs__io_replay_bits_uop_ldst_is_rs1
    //     mshrs__io_replay_bits_uop_ldst_val mshrs__io_replay_bits_uop_lrs1 mshrs__io_replay_bits_uop_lrs1_rtype
    //     mshrs__io_replay_bits_uop_lrs2 mshrs__io_replay_bits_uop_lrs2_rtype mshrs__io_replay_bits_uop_lrs3
    //     mshrs__io_replay_bits_uop_mem_cmd mshrs__io_replay_bits_uop_mem_signed mshrs__io_replay_bits_uop_mem_size
    //     mshrs__io_replay_bits_uop_pc_lob mshrs__io_replay_bits_uop_pdst mshrs__io_replay_bits_uop_ppred
    //     mshrs__io_replay_bits_uop_ppred_busy mshrs__io_replay_bits_uop_prs1 mshrs__io_replay_bits_uop_prs1_busy
    //     mshrs__io_replay_bits_uop_prs2 mshrs__io_replay_bits_uop_prs2_busy mshrs__io_replay_bits_uop_prs3
    //     mshrs__io_replay_bits_uop_prs3_busy mshrs__io_replay_bits_uop_rob_idx mshrs__io_replay_bits_uop_rxq_idx
    //     mshrs__io_replay_bits_uop_stale_pdst mshrs__io_replay_bits_uop_stq_idx mshrs__io_replay_bits_uop_taken
    //     mshrs__io_replay_bits_uop_uopc mshrs__io_replay_bits_uop_uses_ldq mshrs__io_replay_bits_uop_uses_stq
    //     mshrs__io_replay_bits_uop_xcpt_ae_if mshrs__io_replay_bits_uop_xcpt_ma_if
    //     mshrs__io_replay_bits_uop_xcpt_pf_if mshrs__io_replay_bits_way_en mshrs__io_replay_valid
    //     mshrs__io_resp_bits_uop_br_mask mshrs__io_resp_valid mshrs__io_secondary_miss_0
    const bool read_available = t.meta_read_ready && !in.mshrs__io_replay_valid;
    t.replay_fire = t.replay_ready && in.mshrs__io_replay_valid;
    t.prober_fire = read_available && t.prober_meta_read;
    t.wb_fire = read_available && !t.prober_meta_read && t.wb_read;
    t.meta_mshr_ready = read_available && !t.prober_meta_read && !t.wb_read;
    t.mshr_meta_fire = t.meta_mshr_ready && in.mshrs__io_meta_read_valid;
    t.lsu_ready = t.meta_mshr_ready && !in.mshrs__io_meta_read_valid;
    out.io_lsu_req_ready = t.lsu_ready;
    out.mshrs__io_meta_read_ready = t.meta_mshr_ready;

    t.release_ack = in.auto_out_d_bits_source == unsigned(Q::nMSHRs);
    out.mshrs__io_mem_grant_valid = !t.release_ack && in.auto_out_d_valid;
    t.acquire_fire = in.auto_out_a_ready && in.mshrs__io_mem_acquire_valid;
    const unsigned size = in.mshrs__io_mem_acquire_bits_size;
    t.acquire_beats_minus_one = !chisel::bit(in.mshrs__io_mem_acquire_bits_opcode, 2) && size > Q::rowOffBits
        ? chisel::low_mask(size - Q::rowOffBits) & chisel::low_mask(12 - Q::rowOffBits) : 0;
    out.io_lsu_perf_acquire = t.acquire_fire && (t.acquire_beats_minus_one == 0 || q.acquire_beats == 1);
    check_access(in, q, t);
    out.mshrs__io_req_0_valid = t.req_valid;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 11 outputs:
    //   auto_out_d_ready io_lsu_nack_0_valid io_lsu_resp_0_bits_data io_lsu_resp_0_bits_is_hella
    //   io_lsu_resp_0_bits_uop_is_amo io_lsu_resp_0_bits_uop_ldq_idx io_lsu_resp_0_bits_uop_stq_idx
    //   io_lsu_resp_0_bits_uop_uses_ldq io_lsu_resp_0_bits_uop_uses_stq io_lsu_resp_0_valid mshrs__io_resp_ready
    //   inputs that become readable at this phase (6):
    //     mshrs__io_mem_grant_ready mshrs__io_refill_bits_addr mshrs__io_refill_bits_data
    //     mshrs__io_refill_bits_way_en mshrs__io_refill_valid mshrs__io_req_0_ready
    out.auto_out_d_ready = t.release_ack || in.mshrs__io_mem_grant_ready;
    t.nack = q.s2_type != Q::t_replay && (q.s2_nack_hit || t.nack_victim || t.nack_wb ||
             (q.s2_valid && !t.hit && !in.mshrs__io_req_0_ready));
    const bool send_nack = q.s2_valid && q.s2_send_resp_or_nack && t.nack;
    const auto& req = q.s2_req;
    t.store_failed = send_nack && req.uop.uses_stq;
    out.io_lsu_nack_0_valid = send_nack && survives(in, req.uop);
    const auto cmd = req.uop.mem_cmd;
    const bool store_miss = t.req_valid && in.mshrs__io_req_0_ready && is_write(cmd) && !is_read(cmd);
    const bool cache_resp = q.s2_valid && q.s2_send_resp_or_nack && !t.nack && (t.hit || store_miss);
    out.mshrs__io_resp_ready = !cache_resp;
    if (cache_resp) {
      out.io_lsu_resp_0_valid = survives(in, req.uop);
      out.io_lsu_resp_0_bits_data = load_data(req, t.s2_data_word, t.s2_sc) | t.s2_sc_fail;
      out.io_lsu_resp_0_bits_is_hella = req.is_hella;
      BoomNonBlockingDCache_glue_io::store_io_lsu_resp_0_bits_uop(out, req.uop);
    } else {
      boom::MicroOp uop;
      BoomNonBlockingDCache_glue_io::load_mshrs__io_resp_bits_uop(in, uop);
      out.io_lsu_resp_0_valid = in.mshrs__io_resp_valid && survives(in, uop);
      out.io_lsu_resp_0_bits_data = in.mshrs__io_resp_bits_data;
      out.io_lsu_resp_0_bits_is_hella = in.mshrs__io_resp_bits_is_hella;
      BoomNonBlockingDCache_glue_io::store_io_lsu_resp_0_bits_uop(out, uop);
    }
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    writeback_next(in, q, t, d);
    probe_next(in, q, t, d);
    arrays_next(in, q, t, d);
    request_pipeline_next(in, q, t, d);
    reservation_next(in, q, t, d);
    replacer_next(q, in.reset, t.req_valid && in.mshrs__io_req_0_ready, d);
    tilelink_next(in, q, t, d);
    store_pipeline_next(q, t, d);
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
static_assert(std::is_same_v<BoomNonBlockingDCache_glue::In, BoomNonBlockingDCache_glue_In> && std::is_same_v<BoomNonBlockingDCache_glue::Out, BoomNonBlockingDCache_glue_Out> && BoomNonBlockingDCache_glue::kFrameV3, "BoomNonBlockingDCache_glue: the generated frame was changed");
