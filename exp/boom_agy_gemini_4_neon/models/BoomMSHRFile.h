// BoomMSHRFile model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module BoomMSHRFile, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/BoomMSHRFile_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/BoomMSHRFile_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/BoomMSHRFile_io.h"
struct BoomMSHRFile {
  using In = BoomMSHRFile_In; using Out = BoomMSHRFile_Out; using Care = BoomMSHRFile_Care; using Out_S = BoomMSHRFile_Out_S;
  using In_0 = BoomMSHRFile_In_0; using Out_0 = BoomMSHRFile_Out_0;
  using In_1 = BoomMSHRFile_In_1; using Out_1 = BoomMSHRFile_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      static constexpr int kNMSHRs = boom_cfg::kNMSHRs;
      static constexpr int kNIOMSHRs = 1;
      static constexpr int kNSets = boom_cfg::kNSets;
      static constexpr int kNWays = boom_cfg::kNWays;
      static constexpr int kRowBits = boom_cfg::kRowBits;
      static constexpr int kCacheBlockBytes = 64;
      static constexpr int kLgCacheBlockBytes = chisel::log2ceil(kCacheBlockBytes);
      static constexpr int kBlockOffBits = kLgCacheBlockBytes;
      static constexpr int kRowOffBits = chisel::log2ceil(kRowBits / 8);
      static constexpr int kIdxBits = chisel::log2ceil(kNSets);
      static constexpr int kUntagBits = kBlockOffBits + kIdxBits;
      static constexpr int kCacheDataBeats = kCacheBlockBytes / (kRowBits / 8);
      static constexpr int kLBSize = kNMSHRs * kCacheDataBeats;
      static constexpr int kNRPQ = 16;
      static constexpr int kNSDQ = 17;
      static constexpr int kNRespQ = 4;
      static constexpr int kMaxBrCount = boom_cfg::kMaxBrCount;
      static constexpr uint16_t kBrMaskAll = (1u << kMaxBrCount) - 1u;
      static constexpr bool kEnablePrefetching = boom_cfg::kEnablePrefetching;

      // BoomMSHR state + its BranchKillableQueue (rpq) control registers
      struct MshrState {
        uint8_t state{};               // 5b (reset 0)
        uint8_t new_coh{};             // 2b (reset 0)
        uint16_t r_counter{};          // 9b (reset 0)
        uint8_t meta_hazard{};         // 2b (reset 0)
        uint8_t req_mem_cmd{};         // 5b (unreset)
        uint64_t req_addr{};           // 40b (unreset)
        uint8_t req_old_coh{};         // 2b (unreset)
        uint32_t req_old_tag{};        // 20b (unreset)
        uint8_t req_way_en{};          // 4b (unreset)
        uint8_t grantack_valid{};      // 1b (unreset)
        uint8_t grantack_sink{};       // 3b (unreset)
        uint8_t refill_ctr{};          // 3b (unreset)
        uint8_t commit_line{};         // 1b (unreset)
        uint8_t grant_had_data{};      // 1b (unreset)
        uint8_t finish_to_prefetch{};  // 1b (unreset)
        // rpq (BranchKillableQueue, kNRPQ entries)
        boom_cfg::uint_for_t<kNRPQ> rpq_valids{};  // bitmask (reset 0)
        uint8_t rpq_enq_ptr{};         // 4b (reset 0)
        uint8_t rpq_deq_ptr{};         // 4b (reset 0)
        uint8_t rpq_maybe_full{};      // 1b (reset 0)
      };
      struct RpqRamEntry {
        uint64_t addr{};               // 40b
        uint8_t is_hella{};            // 1b
        uint8_t sdq_id{};              // 5b
      };
      // BoomIOMSHR state (mshrs.scala:BoomIOMSHR)
      struct IoMshrState {
        uint8_t state{};               // 2b (reset 0)
        uint64_t req_addr{};           // 40b
        uint64_t req_data{};           // 64b
        uint8_t req_is_hella{};        // 1b
        uint16_t req_uop_br_mask{};    // 12b
        uint8_t req_uop_ldq_idx{};     // 4b
        uint8_t req_uop_stq_idx{};     // 4b
        uint8_t req_uop_mem_cmd{};     // 5b
        uint8_t req_uop_mem_size{};    // 2b
        uint8_t req_uop_mem_signed{};  // 1b
        uint8_t req_uop_is_amo{};      // 1b
        uint8_t req_uop_uses_ldq{};    // 1b
        uint8_t req_uop_uses_stq{};    // 1b
        uint64_t grant_word{};         // 64b
      };
      // respq (BranchKillableQueue_2, kNRespQ entries)
      struct RespQEntry {
        uint64_t data{};               // 64b
        uint8_t is_hella{};            // 1b
        uint16_t br_mask{};            // 12b
        uint8_t ldq_idx{};             // 4b
        uint8_t stq_idx{};             // 4b
        uint8_t is_amo{};              // 1b
        uint8_t uses_ldq{};            // 1b
        uint8_t uses_stq{};            // 1b
      };

      llmcpp::DArr<MshrState, kNMSHRs> mshrs;
      llmcpp::DArr<RpqRamEntry, kNMSHRs * kNRPQ> rpq_ram;
      llmcpp::DArr<boom::MicroOp, kNMSHRs * kNRPQ> rpq_uop;
      llmcpp::DArr<IoMshrState, kNIOMSHRs> mmios;
      llmcpp::DArr<RespQEntry, kNRespQ> respq;
      llmcpp::DArr<uint64_t, kNSDQ> sdq;
      llmcpp::DArr<uint64_t, kLBSize> lb;

      boom_cfg::uint_for_t<kNRespQ> respq_valids{};
      uint8_t respq_enq_ptr{};
      uint8_t respq_deq_ptr{};
      uint8_t respq_maybe_full{};

      boom_cfg::uint_for_t<kNSDQ> sdq_val{};
      uint8_t mshr_head{};
      uint8_t mshr_alloc_idx{};        // unreset RegNext
      uint16_t acq_beats_left{};       // 9b
      uint8_t acq_state{};             // kNMSHRs + kNIOMSHRs bits
      uint8_t fin_beats_left{};        // 1b
      uint8_t fin_state{};             // kNMSHRs bits
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // ph_state -> ph_0/ph_1/ph_next
      uint8_t mshr_pri_rdy_mask{};
      uint8_t mshr_acq_valid_mask{};
      uint8_t mshr_fin_valid_mask{};
      uint8_t mshr_meta_wr_valid_mask{};
      uint8_t mshr_wb_valid_mask{};
      uint8_t mshr_rpq_empty_mask{};
      uint8_t mshr_rpq_full_mask{};
      uint8_t mmio_req_rdy_mask{};
      uint8_t mmio_acq_valid_mask{};
      uint8_t mmio_resp_valid_mask{};
      uint8_t mmio_acq_opcode[Q::kNIOMSHRs]{};
      uint8_t mmio_acq_size[Q::kNIOMSHRs]{};
      uint8_t pri_rdy{};
      uint8_t sdq_rdy{};
      uint8_t respq_empty{};
      uint8_t respq_full{};
      uint8_t acq_idle{};
      uint8_t acq_winner{};
      uint8_t acq_mux_state{};
      uint8_t acq_valid{};
      uint8_t fin_idle{};
      uint8_t fin_winner{};
      uint8_t fin_mux_state{};
      uint8_t fin_valid{};

      // ph_0 -> ph_1/ph_next
      uint8_t idx_matches{};
      uint8_t idx_match{};
      uint8_t tag_match{};
      uint8_t cacheable{};
      uint8_t mshr_sec_rdy_mask{};
      uint8_t mshr_meta_rd_valid_mask{};
      uint8_t mshr_rpq_deq_valid_mask{};
      uint8_t mshr_drain_load_mask{};
      uint8_t mshr_replay_valid_mask{};
      uint8_t mshr_lb_read_valid_mask{};
      uint16_t mshr_rpq_deq_br_mask[Q::kNMSHRs]{};
      uint8_t replay_valid{};
      uint8_t replay_sdq_id{};
      uint8_t replay_mem_cmd{};
      uint64_t lb_mem_data{};

      // ph_1 -> ph_next
      uint8_t pri_val{};
      uint8_t mshr_sec_val_mask{};
      uint8_t req_ready{};
      uint8_t mshr_grant_valid_mask{};
      uint8_t mshr_grant_ready_mask{};
      uint8_t mshr_lb_write_valid_mask{};
      uint8_t mshr_lb_read_ready_mask{};
      uint8_t mshr_refill_valid_mask{};
      uint64_t lb_read_data{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models BoomMSHRFile, BoomMSHR, BoomIOMSHR, BranchKillableQueue (rpq, respq), and TLArbiters (mshrs.scala, util.scala).
    // ph_state: fence_rdy, mem_acquire, mem_finish, meta_write, wb_req, resp payload (state-only).
    // ph_0: block_hit, secondary_miss, probe_rdy, meta_read, replay, resp valid & br_mask, line-buffer read prep.
    // ph_1: mem_grant_ready, refill, req_0_ready (combinational from grant_valid / req_valid).
    // ph_next: LB/SDQ writes, respq, MSHR FSMs & RPQs, IOMSHR FSM, round-robin head & TLArbiter state.

    // BoomMSHR FSM states (mshrs.scala:98)
    static constexpr uint8_t s_invalid = 0;
    static constexpr uint8_t s_refill_req = 1;
    static constexpr uint8_t s_refill_resp = 2;
    static constexpr uint8_t s_drain_rpq_loads = 3;
    static constexpr uint8_t s_meta_read = 4;
    static constexpr uint8_t s_meta_resp_1 = 5;
    static constexpr uint8_t s_meta_resp_2 = 6;
    static constexpr uint8_t s_meta_clear = 7;
    static constexpr uint8_t s_wb_meta_read = 8;
    static constexpr uint8_t s_wb_req = 9;
    static constexpr uint8_t s_wb_resp = 10;
    static constexpr uint8_t s_commit_line = 11;
    static constexpr uint8_t s_drain_rpq = 12;
    static constexpr uint8_t s_meta_write_req = 13;
    static constexpr uint8_t s_mem_finish_1 = 14;
    static constexpr uint8_t s_mem_finish_2 = 15;
    static constexpr uint8_t s_prefetched = 16;
    static constexpr uint8_t s_prefetch = 17;

    // BoomIOMSHR FSM states (mshrs.scala:337)
    static constexpr uint8_t io_idle = 0;
    static constexpr uint8_t io_mem_access = 1;
    static constexpr uint8_t io_mem_ack = 2;
    static constexpr uint8_t io_resp = 3;

    // Rocket MemoryOpConstants predicates (5-bit mem_cmd)
    LLMCPP_HELPER bool is_amo(uint8_t cmd) { return ((0xFF10u >> (cmd & 31u)) & 1u) != 0; }
    LLMCPP_HELPER bool is_write(uint8_t cmd) { return ((0x2FF92u >> (cmd & 31u)) & 1u) != 0; }
    LLMCPP_HELPER bool is_intent(uint8_t cmd) { return ((0x2FFDAu >> (cmd & 31u)) & 1u) != 0; }
    LLMCPP_HELPER bool is_read(uint8_t cmd) { return ((0x1FFD1u >> (cmd & 31u)) & 1u) != 0; }
    LLMCPP_HELPER bool is_prefetch(uint8_t cmd) { return ((0x000Cu >> (cmd & 31u)) & 1u) != 0; }
    LLMCPP_HELPER bool is_drain_load(uint8_t cmd) { return ((0x10001u >> (cmd & 31u)) & 1u) != 0; }

    // Rocket ClientMetadata transitions (Metadata.scala)
    struct CohAccessRes { bool is_hit; uint8_t val; };
    LLMCPP_HELPER CohAccessRes coh_on_access(uint8_t cmd, uint8_t coh) {
      static constexpr uint8_t kVal[16] = {
        0, 1, 2, 3,  // Read:   N->NtoB, B->B, T->T, D->D
        1, 2, 2, 3,  // Intent: N->NtoT, B->BtoT, T->T, D->D
        0, 0, 0, 0,  // unused
        1, 2, 3, 3   // Write:  N->NtoT, B->BtoT, T->D, D->D
      };
      static constexpr uint16_t kHitMask = 0xC0CEu;  // bits 1,2,3,6,7,14,15
      const uint8_t key = ((is_write(cmd) ? 8u : 0u) | (is_intent(cmd) ? 4u : 0u) | (coh & 3u));
      return { ((kHitMask >> key) & 1u) != 0, kVal[key] };
    }
    LLMCPP_HELPER uint8_t coh_on_grant(uint8_t cmd, uint8_t grant_param) {
      const uint8_t key = ((is_write(cmd) ? 8u : 0u) | (is_intent(cmd) ? 4u : 0u) | (grant_param & 3u));
      if (key == 12u) return 3u;
      if (key == 4u || key == 0u) return 2u;
      return (key == 1u) ? 1u : 0u;
    }
    LLMCPP_HELPER uint8_t coh_shrink_param(uint8_t coh) {
      if (coh == 3u || coh == 2u) return 1u;  // TtoN
      if (coh == 1u) return 2u;               // BtoN
      return 5u;                              // NtoN
    }

    // LoadGen (Rocket HellaCache, 8-byte word) — exact hierarchical byte/half/word sign-ext
    LLMCPP_HELPER uint64_t load_gen(uint8_t mem_size, uint8_t mem_signed, uint8_t addr_lo3, uint64_t data) {
      const uint32_t w32 = ((addr_lo3 >> 2) & 1u) ? uint32_t(data >> 32) : uint32_t(data);
      const uint16_t w16 = ((addr_lo3 >> 1) & 1u) ? uint16_t(w32 >> 16) : uint16_t(w32);
      const uint8_t  w8  = (addr_lo3 & 1u)        ? uint8_t(w16 >> 8)   : uint8_t(w16);
      const uint64_t hi32 = (mem_size == 2u) ? ((mem_signed && ((w32 >> 31) & 1u)) ? 0xFFFFFFFFull : 0ull) : (data >> 32);
      const uint64_t r32  = (hi32 << 32) | uint64_t(w32);
      const uint64_t hi48 = (mem_size == 1u) ? ((mem_signed && ((w16 >> 15) & 1u)) ? 0xFFFFFFFFFFFFull : 0ull) : (r32 >> 16);
      const uint64_t r16  = (hi48 << 16) | uint64_t(w16);
      const uint64_t hi56 = (mem_size == 0u) ? ((mem_signed && ((w8 >> 7) & 1u)) ? 0xFFFFFFFFFFFFFFull : 0ull) : (r16 >> 8);
      return (hi56 << 8) | uint64_t(w8);
    }

    // TileLink A-channel mask for 8-byte bus (BoomIOMSHR)
    LLMCPP_HELPER uint8_t tl_mask8(uint8_t addr_lo3, uint8_t size) {
      const unsigned nbytes = 1u << (size & 3u);
      const unsigned aligned = unsigned(addr_lo3 & 7u) & ~(nbytes - 1u);
      return uint8_t(((1u << nbytes) - 1u) << aligned);
    }

    // BoomIOMSHR A-channel encoding (mshrs.scala:344-366)
    struct IoAcqBits {
      uint8_t opcode, param, size, source, mask;
      uint32_t address;
      uint64_t data;
    };
    LLMCPP_HELPER IoAcqBits io_mshr_acq_bits(const Q::IoMshrState& mm, int idx) {
      const uint8_t cmd = mm.req_uop_mem_cmd;
      const uint8_t sz = mm.req_uop_mem_size & 3u;
      const uint8_t msk = tl_mask8(uint8_t(mm.req_addr & 7u), sz);
      const uint32_t addr32 = uint32_t(mm.req_addr & 0xFFFFFFFFull);
      const uint8_t src = uint8_t(Q::kNMSHRs + 1 + idx);
      if (is_amo(cmd)) {
        uint8_t op = 0, par = 0;
        switch (cmd) {
          case 4:  op = 3; par = 3; break;  // M_XA_SWAP -> Logical SWAP
          case 9:  op = 3; par = 0; break;  // M_XA_XOR  -> Logical XOR
          case 10: op = 3; par = 1; break;  // M_XA_OR   -> Logical OR
          case 11: op = 3; par = 2; break;  // M_XA_AND  -> Logical AND
          case 8:  op = 2; par = 4; break;  // M_XA_ADD  -> Arithmetic ADD
          case 12: op = 2; par = 0; break;  // M_XA_MIN  -> Arithmetic MIN
          case 13: op = 2; par = 1; break;  // M_XA_MAX  -> Arithmetic MAX
          case 14: op = 2; par = 2; break;  // M_XA_MINU -> Arithmetic MINU
          case 15: op = 2; par = 3; break;  // M_XA_MAXU -> Arithmetic MAXU
          default: op = 0; par = 0; break;
        }
        return { op, par, sz, src, msk, addr32, mm.req_data };
      }
      if (is_read(cmd)) {
        return { 4u, 0u, sz, src, msk, addr32, 0ull };  // Get
      }
      return { 0u, 0u, sz, src, msk, addr32, mm.req_data };  // PutFullData
    }

    // AgePriorityEncoder (util.scala:305)
    template <int N>
    LLMCPP_HELPER uint8_t age_priority_encoder(uint64_t in_mask, uint8_t head) {
      constexpr int W = chisel::log2ceil(N);
      constexpr int NP = 1 << W;
      uint64_t hi = 0;
      for (int i = 0; i < N; i++) {
        if (chisel::bit(in_mask, i) && i >= int(head)) hi |= chisel::onehot(i);
      }
      const uint64_t temp = hi | ((in_mask & chisel::low_mask(N)) << NP);
      return uint8_t(chisel::PriorityEncoder<NP + N>(temp) & chisel::low_mask(W));
    }

    // SoC cacheability check: edge.manager.supportsAcquireBFast(addr, lgCacheBlockBytes) (mshrs.scala:440)
    LLMCPP_HELPER bool is_cacheable_addr(uint64_t addr) {
      const bool b31 = chisel::bit(addr, 31);
      const uint8_t b27_26 = uint8_t((addr >> 26) & 3u);
      const bool b16 = chisel::bit(addr, 16);
      return b31 || (b27_26 == 2u && !b16);
    }

    // TileLink D-channel beat count minus 1 (edge.addr_inc in BoomMSHR)
    LLMCPP_HELPER uint16_t tl_grant_beats1(uint8_t opcode, uint8_t size) {
      if ((opcode & 1u) == 0u) return 0u;
      return uint16_t((~((0xFFFull << (size & 15u)) >> 3)) & 0x1FFu);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 29 outputs:
    //   io_fence_rdy io_mem_acquire_bits_address io_mem_acquire_bits_data io_mem_acquire_bits_mask
    //   io_mem_acquire_bits_opcode io_mem_acquire_bits_param io_mem_acquire_bits_size io_mem_acquire_bits_source
    //   io_mem_acquire_valid io_mem_finish_bits_sink io_mem_finish_valid io_meta_write_bits_data_coh_state
    //   io_meta_write_bits_data_tag io_meta_write_bits_idx io_meta_write_bits_way_en io_meta_write_valid
    //   io_resp_bits_data io_resp_bits_is_hella io_resp_bits_uop_is_amo io_resp_bits_uop_ldq_idx
    //   io_resp_bits_uop_stq_idx io_resp_bits_uop_uses_ldq io_resp_bits_uop_uses_stq io_wb_req_bits_idx
    //   io_wb_req_bits_param io_wb_req_bits_tag io_wb_req_bits_voluntary io_wb_req_bits_way_en io_wb_req_valid
    uint8_t mshr_pri_rdy = 0, mshr_acq_v = 0, mshr_fin_v = 0, mshr_mw_v = 0, mshr_wb_v = 0;
    uint8_t mshr_rpq_e = 0, mshr_rpq_f = 0;
    uint8_t mshr_acq_param[Q::kNMSHRs]{};
    uint32_t mshr_acq_addr[Q::kNMSHRs]{};
    uint8_t mshr_mw_coh[Q::kNMSHRs]{};

    for (int i = 0; i < Q::kNMSHRs; i++) {
      const auto& m = q.mshrs[i];
      if (m.state == s_invalid || m.state == s_prefetch) mshr_pri_rdy |= uint8_t(1u << i);
      if (m.state == s_refill_req) mshr_acq_v |= uint8_t(1u << i);
      mshr_acq_param[i] = coh_on_access(m.req_mem_cmd, m.new_coh).val;
      mshr_acq_addr[i] = uint32_t(m.req_addr & 0xFFFFFFC0ull);
      if (m.state == s_mem_finish_1 && m.grantack_valid) mshr_fin_v |= uint8_t(1u << i);
      if (m.state == s_meta_clear || m.state == s_meta_write_req) mshr_mw_v |= uint8_t(1u << i);
      mshr_mw_coh[i] = (m.state == s_meta_clear) ? 0u : m.new_coh;
      if (m.state == s_wb_req) mshr_wb_v |= uint8_t(1u << i);
      const bool ptr_match = (m.rpq_enq_ptr == m.rpq_deq_ptr);
      if (ptr_match && !m.rpq_maybe_full) mshr_rpq_e |= uint8_t(1u << i);
      if (ptr_match && m.rpq_maybe_full) mshr_rpq_f |= uint8_t(1u << i);
    }

    uint8_t mmio_rdy = 0, mmio_acq_v = 0, mmio_resp_v = 0;
    IoAcqBits mmio_acq[Q::kNIOMSHRs]{};
    for (int j = 0; j < Q::kNIOMSHRs; j++) {
      const auto& mm = q.mmios[j];
      if (mm.state == io_idle) mmio_rdy |= uint8_t(1u << j);
      if (mm.state == io_mem_access) mmio_acq_v |= uint8_t(1u << j);
      if (mm.state == io_resp && is_read(mm.req_uop_mem_cmd)) mmio_resp_v |= uint8_t(1u << j);
      mmio_acq[j] = io_mshr_acq_bits(mm, j);
      t.mmio_acq_opcode[j] = mmio_acq[j].opcode;
      t.mmio_acq_size[j] = mmio_acq[j].size;
    }

    t.mshr_pri_rdy_mask = mshr_pri_rdy;
    t.mshr_acq_valid_mask = mshr_acq_v;
    t.mshr_fin_valid_mask = mshr_fin_v;
    t.mshr_meta_wr_valid_mask = mshr_mw_v;
    t.mshr_wb_valid_mask = mshr_wb_v;
    t.mshr_rpq_empty_mask = mshr_rpq_e;
    t.mshr_rpq_full_mask = mshr_rpq_f;
    t.mmio_req_rdy_mask = mmio_rdy;
    t.mmio_acq_valid_mask = mmio_acq_v;
    t.mmio_resp_valid_mask = mmio_resp_v;
    t.pri_rdy = chisel::bit(mshr_pri_rdy, q.mshr_alloc_idx) ? 1u : 0u;
    t.sdq_rdy = (q.sdq_val != chisel::low_mask(Q::kNSDQ)) ? 1u : 0u;

    const bool rq_ptr_match = (q.respq_enq_ptr == q.respq_deq_ptr);
    t.respq_empty = (rq_ptr_match && !q.respq_maybe_full) ? 1u : 0u;
    t.respq_full = (rq_ptr_match && q.respq_maybe_full) ? 1u : 0u;

    // fence_rdy: all MSHRs and IOMSHRs idle/ready (mshrs.scala:558,595)
    out.io_fence_rdy = (mshr_pri_rdy == chisel::low_mask(Q::kNMSHRs) && mmio_rdy == chisel::low_mask(Q::kNIOMSHRs)) ? 1u : 0u;

    // TLArbiter.lowestFromSeq for mem_acquire (mshrs.scala:603)
    const uint8_t acq_valids = mshr_acq_v | uint8_t(mmio_acq_v << Q::kNMSHRs);
    const bool acq_idle = (q.acq_beats_left == 0u);
    const uint8_t acq_winner = uint8_t(chisel::PriorityEncoderOH<Q::kNMSHRs + Q::kNIOMSHRs>(acq_valids));
    const uint8_t acq_mux = acq_idle ? acq_winner : q.acq_state;
    const bool acq_v = acq_idle ? (acq_valids != 0u) : ((q.acq_state & acq_valids) != 0u);
    t.acq_idle = acq_idle ? 1u : 0u;
    t.acq_winner = acq_winner;
    t.acq_mux_state = acq_mux;
    t.acq_valid = acq_v ? 1u : 0u;

    uint8_t a_op = 0, a_par = 0, a_sz = 0, a_src = 0, a_msk = 0;
    uint32_t a_addr = 0;
    uint64_t a_data = 0;
    for (int i = 0; i < Q::kNMSHRs; i++) {
      if (chisel::bit(acq_mux, i)) {
        a_op |= 6u;                                // AcquireBlock
        a_par |= mshr_acq_param[i];
        a_sz |= uint8_t(Q::kLgCacheBlockBytes);
        a_src |= uint8_t(i);
        a_addr |= mshr_acq_addr[i];
        a_msk |= 0xFFu;
      }
    }
    for (int j = 0; j < Q::kNIOMSHRs; j++) {
      if (chisel::bit(acq_mux, Q::kNMSHRs + j)) {
        a_op |= mmio_acq[j].opcode;
        a_par |= mmio_acq[j].param;
        a_sz |= mmio_acq[j].size;
        a_src |= mmio_acq[j].source;
        a_addr |= mmio_acq[j].address;
        a_msk |= mmio_acq[j].mask;
        a_data |= mmio_acq[j].data;
      }
    }
    out.io_mem_acquire_valid = acq_v ? 1u : 0u;
    out.io_mem_acquire_bits_opcode = a_op;
    out.io_mem_acquire_bits_param = a_par;
    out.io_mem_acquire_bits_size = a_sz;
    out.io_mem_acquire_bits_source = a_src;
    out.io_mem_acquire_bits_address = a_addr;
    out.io_mem_acquire_bits_mask = a_msk;
    out.io_mem_acquire_bits_data = a_data;

    // TLArbiter.lowestFromSeq for mem_finish (mshrs.scala:604)
    const bool fin_idle = (q.fin_beats_left == 0u);
    const uint8_t fin_winner = uint8_t(chisel::PriorityEncoderOH<Q::kNMSHRs>(mshr_fin_v));
    const uint8_t fin_mux = fin_idle ? fin_winner : q.fin_state;
    const bool fin_v = fin_idle ? (mshr_fin_v != 0u) : ((q.fin_state & mshr_fin_v) != 0u);
    t.fin_idle = fin_idle ? 1u : 0u;
    t.fin_winner = fin_winner;
    t.fin_mux_state = fin_mux;
    t.fin_valid = fin_v ? 1u : 0u;

    uint8_t fin_sink = 0;
    for (int i = 0; i < Q::kNMSHRs; i++) {
      if (chisel::bit(fin_mux, i)) fin_sink |= q.mshrs[i].grantack_sink;
    }
    out.io_mem_finish_valid = fin_v ? 1u : 0u;
    out.io_mem_finish_bits_sink = fin_sink;

    // meta_write_arb (Arbiter2_L1MetaWriteReq)
    const unsigned mw_sel = chisel::PriorityEncoder<Q::kNMSHRs>(mshr_mw_v);
    const auto& mw_m = q.mshrs[mw_sel];
    out.io_meta_write_valid = (mshr_mw_v != 0u) ? 1u : 0u;
    out.io_meta_write_bits_idx = uint8_t((mw_m.req_addr >> Q::kBlockOffBits) & chisel::low_mask(Q::kIdxBits));
    out.io_meta_write_bits_way_en = mw_m.req_way_en;
    out.io_meta_write_bits_data_coh_state = mshr_mw_coh[mw_sel];
    out.io_meta_write_bits_data_tag = uint32_t((mw_m.req_addr >> Q::kUntagBits) & chisel::low_mask(20));

    // wb_req_arb (Arbiter2_WritebackReq)
    const unsigned wb_sel = chisel::PriorityEncoder<Q::kNMSHRs>(mshr_wb_v);
    const auto& wb_m = q.mshrs[wb_sel];
    out.io_wb_req_valid = (mshr_wb_v != 0u) ? 1u : 0u;
    out.io_wb_req_bits_tag = wb_m.req_old_tag;
    out.io_wb_req_bits_idx = uint8_t((wb_m.req_addr >> Q::kBlockOffBits) & chisel::low_mask(Q::kIdxBits));
    out.io_wb_req_bits_param = coh_shrink_param(wb_m.req_old_coh);
    out.io_wb_req_bits_way_en = wb_m.req_way_en;
    out.io_wb_req_bits_voluntary = 1u;

    // respq state-only payload outputs (BranchKillableQueue_2)
    const auto& rq = q.respq[q.respq_deq_ptr];
    out.io_resp_bits_data = rq.data;
    out.io_resp_bits_is_hella = rq.is_hella;
    out.io_resp_bits_uop_is_amo = rq.is_amo;
    out.io_resp_bits_uop_ldq_idx = rq.ldq_idx;
    out.io_resp_bits_uop_stq_idx = rq.stq_idx;
    out.io_resp_bits_uop_uses_ldq = rq.uses_ldq;
    out.io_resp_bits_uop_uses_stq = rq.uses_stq;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 93 outputs:
    //   io_block_hit_0 io_meta_read_bits_idx io_meta_read_bits_tag io_meta_read_bits_way_en io_meta_read_valid
    //   io_probe_rdy io_replay_bits_addr io_replay_bits_data io_replay_bits_is_hella io_replay_bits_uop_bp_debug_if
    //   io_replay_bits_uop_bp_xcpt_if io_replay_bits_uop_br_mask io_replay_bits_uop_br_tag
    //   io_replay_bits_uop_bypassable io_replay_bits_uop_csr_addr io_replay_bits_uop_ctrl_br_type
    //   io_replay_bits_uop_ctrl_csr_cmd io_replay_bits_uop_ctrl_fcn_dw io_replay_bits_uop_ctrl_imm_sel
    //   io_replay_bits_uop_ctrl_is_load io_replay_bits_uop_ctrl_is_sta io_replay_bits_uop_ctrl_is_std
    //   io_replay_bits_uop_ctrl_op1_sel io_replay_bits_uop_ctrl_op2_sel io_replay_bits_uop_ctrl_op_fcn
    //   io_replay_bits_uop_debug_fsrc io_replay_bits_uop_debug_inst io_replay_bits_uop_debug_pc
    //   io_replay_bits_uop_debug_tsrc io_replay_bits_uop_dst_rtype io_replay_bits_uop_edge_inst
    //   io_replay_bits_uop_exc_cause io_replay_bits_uop_exception io_replay_bits_uop_flush_on_commit
    //   io_replay_bits_uop_fp_single io_replay_bits_uop_fp_val io_replay_bits_uop_frs3_en io_replay_bits_uop_ftq_idx
    //   io_replay_bits_uop_fu_code io_replay_bits_uop_imm_packed io_replay_bits_uop_inst io_replay_bits_uop_iq_type
    //   io_replay_bits_uop_is_amo io_replay_bits_uop_is_br io_replay_bits_uop_is_fence io_replay_bits_uop_is_fencei
    //   io_replay_bits_uop_is_jal io_replay_bits_uop_is_jalr io_replay_bits_uop_is_rvc io_replay_bits_uop_is_sfb
    //   io_replay_bits_uop_is_sys_pc2epc io_replay_bits_uop_is_unique io_replay_bits_uop_iw_p1_poisoned
    //   io_replay_bits_uop_iw_p2_poisoned io_replay_bits_uop_iw_state io_replay_bits_uop_ldq_idx
    //   io_replay_bits_uop_ldst io_replay_bits_uop_ldst_is_rs1 io_replay_bits_uop_ldst_val io_replay_bits_uop_lrs1
    //   io_replay_bits_uop_lrs1_rtype io_replay_bits_uop_lrs2 io_replay_bits_uop_lrs2_rtype io_replay_bits_uop_lrs3
    //   io_replay_bits_uop_mem_cmd io_replay_bits_uop_mem_signed io_replay_bits_uop_mem_size
    //   io_replay_bits_uop_pc_lob io_replay_bits_uop_pdst io_replay_bits_uop_ppred io_replay_bits_uop_ppred_busy
    //   io_replay_bits_uop_prs1 io_replay_bits_uop_prs1_busy io_replay_bits_uop_prs2 io_replay_bits_uop_prs2_busy
    //   io_replay_bits_uop_prs3 io_replay_bits_uop_prs3_busy io_replay_bits_uop_rob_idx io_replay_bits_uop_rxq_idx
    //   io_replay_bits_uop_stale_pdst io_replay_bits_uop_stq_idx io_replay_bits_uop_taken io_replay_bits_uop_uopc
    //   io_replay_bits_uop_uses_ldq io_replay_bits_uop_uses_stq io_replay_bits_uop_xcpt_ae_if
    //   io_replay_bits_uop_xcpt_ma_if io_replay_bits_uop_xcpt_pf_if io_replay_bits_way_en io_replay_valid
    //   io_resp_bits_uop_br_mask io_resp_valid io_secondary_miss_0
    //   inputs that become readable at this phase (108):
    //     io_brupdate_b1_mispredict_mask io_brupdate_b1_resolve_mask io_exception io_mem_acquire_ready
    //     io_mem_finish_ready io_mem_grant_bits_data io_mem_grant_bits_opcode io_mem_grant_bits_param
    //     io_mem_grant_bits_sink io_mem_grant_bits_size io_mem_grant_bits_source io_meta_resp_bits_coh_state
    //     io_meta_resp_valid io_meta_write_ready io_prober_state_bits io_prober_state_valid io_refill_ready
    //     io_replay_ready io_req_0_bits_addr io_req_0_bits_data io_req_0_bits_is_hella
    //     io_req_0_bits_old_meta_coh_state io_req_0_bits_old_meta_tag io_req_0_bits_tag_match
    //     io_req_0_bits_uop_bp_debug_if io_req_0_bits_uop_bp_xcpt_if io_req_0_bits_uop_br_mask
    //     io_req_0_bits_uop_br_tag io_req_0_bits_uop_bypassable io_req_0_bits_uop_csr_addr
    //     io_req_0_bits_uop_ctrl_br_type io_req_0_bits_uop_ctrl_csr_cmd io_req_0_bits_uop_ctrl_fcn_dw
    //     io_req_0_bits_uop_ctrl_imm_sel io_req_0_bits_uop_ctrl_is_load io_req_0_bits_uop_ctrl_is_sta
    //     io_req_0_bits_uop_ctrl_is_std io_req_0_bits_uop_ctrl_op1_sel io_req_0_bits_uop_ctrl_op2_sel
    //     io_req_0_bits_uop_ctrl_op_fcn io_req_0_bits_uop_debug_fsrc io_req_0_bits_uop_debug_inst
    //     io_req_0_bits_uop_debug_pc io_req_0_bits_uop_debug_tsrc io_req_0_bits_uop_dst_rtype
    //     io_req_0_bits_uop_edge_inst io_req_0_bits_uop_exc_cause io_req_0_bits_uop_exception
    //     io_req_0_bits_uop_flush_on_commit io_req_0_bits_uop_fp_single io_req_0_bits_uop_fp_val
    //     io_req_0_bits_uop_frs3_en io_req_0_bits_uop_ftq_idx io_req_0_bits_uop_fu_code io_req_0_bits_uop_imm_packed
    //     io_req_0_bits_uop_inst io_req_0_bits_uop_iq_type io_req_0_bits_uop_is_amo io_req_0_bits_uop_is_br
    //     io_req_0_bits_uop_is_fence io_req_0_bits_uop_is_fencei io_req_0_bits_uop_is_jal io_req_0_bits_uop_is_jalr
    //     io_req_0_bits_uop_is_rvc io_req_0_bits_uop_is_sfb io_req_0_bits_uop_is_sys_pc2epc
    //     io_req_0_bits_uop_is_unique io_req_0_bits_uop_iw_p1_poisoned io_req_0_bits_uop_iw_p2_poisoned
    //     io_req_0_bits_uop_iw_state io_req_0_bits_uop_ldq_idx io_req_0_bits_uop_ldst io_req_0_bits_uop_ldst_is_rs1
    //     io_req_0_bits_uop_ldst_val io_req_0_bits_uop_lrs1 io_req_0_bits_uop_lrs1_rtype io_req_0_bits_uop_lrs2
    //     io_req_0_bits_uop_lrs2_rtype io_req_0_bits_uop_lrs3 io_req_0_bits_uop_mem_cmd io_req_0_bits_uop_mem_signed
    //     io_req_0_bits_uop_mem_size io_req_0_bits_uop_pc_lob io_req_0_bits_uop_pdst io_req_0_bits_uop_ppred
    //     io_req_0_bits_uop_ppred_busy io_req_0_bits_uop_prs1 io_req_0_bits_uop_prs1_busy io_req_0_bits_uop_prs2
    //     io_req_0_bits_uop_prs2_busy io_req_0_bits_uop_prs3 io_req_0_bits_uop_prs3_busy io_req_0_bits_uop_rob_idx
    //     io_req_0_bits_uop_rxq_idx io_req_0_bits_uop_stale_pdst io_req_0_bits_uop_stq_idx io_req_0_bits_uop_taken
    //     io_req_0_bits_uop_uopc io_req_0_bits_uop_uses_ldq io_req_0_bits_uop_uses_stq io_req_0_bits_uop_xcpt_ae_if
    //     io_req_0_bits_uop_xcpt_ma_if io_req_0_bits_uop_xcpt_pf_if io_req_0_bits_way_en io_req_is_probe_0
    //     io_wb_req_ready io_wb_resp reset
    const uint8_t req_in_idx = uint8_t((in.io_req_0_bits_addr >> Q::kBlockOffBits) & chisel::low_mask(Q::kIdxBits));
    const uint32_t req_in_tag = uint32_t((in.io_req_0_bits_addr >> Q::kUntagBits) & chisel::low_mask(28));
    const uint8_t prober_idx = uint8_t((in.io_prober_state_bits >> Q::kBlockOffBits) & chisel::low_mask(Q::kIdxBits));
    const uint16_t misp_mask = in.io_brupdate_b1_mispredict_mask;
    const uint16_t res_mask = in.io_brupdate_b1_resolve_mask;
    const bool exc = in.io_exception != 0u;
    const bool in_is_intent = is_intent(in.io_req_0_bits_uop_mem_cmd);

    uint8_t idx_matches = 0;
    bool tag_match = false, way_match = false;
    bool probe_rdy = true;
    uint8_t sec_rdy_mask = 0, mr_v = 0, rpq_deq_v = 0, drain_ld = 0, rep_v = 0, lb_rd_v = 0;
    uint8_t lb_rd_off[Q::kNMSHRs]{};

    for (int i = 0; i < Q::kNMSHRs; i++) {
      const auto& m = q.mshrs[i];
      const uint8_t m_idx = uint8_t((m.req_addr >> Q::kBlockOffBits) & chisel::low_mask(Q::kIdxBits));
      const uint32_t m_tag = uint32_t((m.req_addr >> Q::kUntagBits) & chisel::low_mask(28));

      // idx / tag / way match (mshrs.scala:493-496)
      const bool valid_it = (m.state != s_invalid);
      const bool valid_w = (m.state != s_invalid && m.state != s_prefetch);
      const bool im = valid_it && (m_idx == req_in_idx);
      const bool tm = valid_it && (m_tag == req_in_tag);
      const bool wm = valid_w && (m.req_way_en == in.io_req_0_bits_way_en);
      if (im) {
        idx_matches |= uint8_t(1u << i);
        if (tm) tag_match = true;
        if (wm) way_match = true;
      }

      // probe_rdy (mshrs.scala:129,561)
      const bool m_probe_rdy = (m.meta_hazard == 0u) &&
        (m.state == s_invalid || m.state == s_refill_req || m.state == s_refill_resp ||
         m.state == s_drain_rpq_loads || (m.state == s_meta_read && m.grantack_valid != 0u));
      if (!m_probe_rdy && im && in.io_req_is_probe_0) probe_rdy = false;

      // sec_rdy (mshrs.scala:109-111,138)
      const bool cmd_req_second = in_is_intent && !is_intent(m.req_mem_cmd);
      const bool sec_state_ok = (m.state != s_invalid && m.state != s_meta_write_req &&
                                 m.state != s_mem_finish_1 && m.state != s_mem_finish_2);
      if (!cmd_req_second && !in.io_req_is_probe_0 && sec_state_ok && !chisel::bit(t.mshr_rpq_full_mask, i)) {
        sec_rdy_mask |= uint8_t(1u << i);
      }

      // meta_read.valid (mshrs.scala:236)
      if (m.state == s_meta_read && (!in.io_prober_state_valid || !m.grantack_valid || prober_idx != m_idx)) {
        mr_v |= uint8_t(1u << i);
      }

      // rpq.deq (BranchKillableQueue, util.scala:405-410)
      const int deq_slot = i * Q::kNRPQ + m.rpq_deq_ptr;
      const auto& deq_uop = q.rpq_uop[deq_slot];
      const auto& deq_ram = q.rpq_ram[deq_slot];
      const bool deq_v = !chisel::bit(t.mshr_rpq_empty_mask, i) &&
                         chisel::bit(m.rpq_valids, m.rpq_deq_ptr) &&
                         ((misp_mask & deq_uop.br_mask) == 0u) &&
                         !(exc && deq_uop.uses_ldq);
      const bool dload = is_drain_load(deq_uop.mem_cmd);
      if (deq_v) rpq_deq_v |= uint8_t(1u << i);
      if (dload) drain_ld |= uint8_t(1u << i);
      t.mshr_rpq_deq_br_mask[i] = uint16_t((deq_uop.br_mask & ~res_mask) & Q::kBrMaskAll);

      // replay.valid (mshrs.scala:281)
      if (m.state == s_drain_rpq && deq_v) rep_v |= uint8_t(1u << i);

      // lb_read req (mshrs.scala:214-217,267-269)
      if (m.state == s_drain_rpq_loads) {
        if (deq_v && dload) lb_rd_v |= uint8_t(1u << i);
        lb_rd_off[i] = uint8_t((deq_ram.addr >> Q::kRowOffBits) & 7u);
      } else {
        if (m.state == s_commit_line) lb_rd_v |= uint8_t(1u << i);
        lb_rd_off[i] = m.refill_ctr;
      }
    }

    const bool idx_match = (idx_matches != 0u);
    t.idx_matches = idx_matches;
    t.idx_match = idx_match ? 1u : 0u;
    t.tag_match = tag_match ? 1u : 0u;
    t.cacheable = is_cacheable_addr(in.io_req_0_bits_addr) ? 1u : 0u;
    t.mshr_sec_rdy_mask = sec_rdy_mask;
    t.mshr_meta_rd_valid_mask = mr_v;
    t.mshr_rpq_deq_valid_mask = rpq_deq_v;
    t.mshr_drain_load_mask = drain_ld;
    t.mshr_replay_valid_mask = rep_v;
    t.mshr_lb_read_valid_mask = lb_rd_v;

    // Pre-read lb_16x64 for lb_read_arb winner (gated in ph_1 by !lb_write_arb.out.valid)
    const unsigned lb_rd_sel = chisel::PriorityEncoder<Q::kNMSHRs>(lb_rd_v);
    const unsigned lb_rd_addr = (lb_rd_sel << 3) | lb_rd_off[lb_rd_sel];
    t.lb_mem_data = q.lb[lb_rd_addr];

    out.io_block_hit_0 = (idx_match && tag_match) ? 1u : 0u;
    out.io_secondary_miss_0 = (idx_match && way_match && !tag_match) ? 1u : 0u;
    out.io_probe_rdy = probe_rdy ? 1u : 0u;

    // meta_read_arb (Arbiter2_L1MetaReadReq)
    const unsigned mr_sel = chisel::PriorityEncoder<Q::kNMSHRs>(mr_v);
    const auto& mr_m = q.mshrs[mr_sel];
    out.io_meta_read_valid = (mr_v != 0u) ? 1u : 0u;
    out.io_meta_read_bits_idx = uint8_t((mr_m.req_addr >> Q::kBlockOffBits) & chisel::low_mask(Q::kIdxBits));
    out.io_meta_read_bits_tag = uint32_t((mr_m.req_addr >> Q::kUntagBits) & chisel::low_mask(20));
    out.io_meta_read_bits_way_en = mr_m.req_way_en;

    // replay_arb (Arbiter2_BoomDCacheReqInternal) + SDQ read (mshrs.scala:625-626)
    const unsigned rep_sel = chisel::PriorityEncoder<Q::kNMSHRs>(rep_v);
    const auto& rep_m = q.mshrs[rep_sel];
    const int rep_slot = int(rep_sel) * Q::kNRPQ + rep_m.rpq_deq_ptr;
    const auto& rep_uop = q.rpq_uop[rep_slot];
    const auto& rep_ram = q.rpq_ram[rep_slot];
    t.replay_valid = (rep_v != 0u) ? 1u : 0u;
    t.replay_sdq_id = rep_ram.sdq_id;
    t.replay_mem_cmd = rep_uop.mem_cmd;

    out.io_replay_valid = t.replay_valid;
    BoomMSHRFile_io::store_io_replay_bits_uop(out, rep_uop);
    out.io_replay_bits_uop_br_mask = t.mshr_rpq_deq_br_mask[rep_sel];
    out.io_replay_bits_addr = (rep_m.req_addr & 0xFFFFFFFFC0ull) | (rep_ram.addr & 0x3Full);
    out.io_replay_bits_way_en = rep_m.req_way_en;
    out.io_replay_bits_is_hella = rep_ram.is_hella;
    out.io_replay_bits_data = (rep_ram.sdq_id < Q::kNSDQ) ? q.sdq[rep_ram.sdq_id] : 0ull;

    // respq phase-0 outputs: valid & resolved br_mask (BranchKillableQueue_2)
    const auto& rq = q.respq[q.respq_deq_ptr];
    out.io_resp_valid = (!t.respq_empty && chisel::bit(q.respq_valids, q.respq_deq_ptr) &&
                         ((misp_mask & rq.br_mask) == 0u) && !(exc && rq.uses_ldq)) ? 1u : 0u;
    out.io_resp_bits_uop_br_mask = uint16_t((rq.br_mask & ~res_mask) & Q::kBrMaskAll);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 6 outputs:
    //   io_mem_grant_ready io_refill_bits_addr io_refill_bits_data io_refill_bits_way_en io_refill_valid
    //   io_req_0_ready
    //   inputs that become readable at this phase (3):
    //     io_mem_grant_valid io_meta_read_ready io_req_0_valid
    const bool grant_has_data = (in.io_mem_grant_bits_opcode & 1u) != 0u;
    const uint8_t grant_src = in.io_mem_grant_bits_source;

    // mem_grant demux & lb_write_arb (mshrs.scala:180-191,548-552)
    uint8_t mg_v = 0, lb_wr_v = 0;
    for (int i = 0; i < Q::kNMSHRs; i++) {
      if (in.io_mem_grant_valid && grant_src == uint8_t(i)) {
        mg_v |= uint8_t(1u << i);
        if (q.mshrs[i].state == s_refill_resp && grant_has_data) {
          lb_wr_v |= uint8_t(1u << i);
        }
      }
    }
    uint8_t mg_r = 0;
    for (int i = 0; i < Q::kNMSHRs; i++) {
      const bool lb_wr_rdy = ((lb_wr_v & ((1u << i) - 1u)) == 0u);
      if (q.mshrs[i].state == s_refill_resp && (!grant_has_data || lb_wr_rdy)) {
        mg_r |= uint8_t(1u << i);
      }
    }
    bool grant_ready = false;
    if (grant_src < Q::kNMSHRs) {
      grant_ready = chisel::bit(mg_r, grant_src);
    } else if (grant_src >= Q::kNMSHRs + 1 && grant_src < Q::kNMSHRs + 1 + Q::kNIOMSHRs) {
      grant_ready = true;
    }
    out.io_mem_grant_ready = grant_ready ? 1u : 0u;

    // lb_read_arb & lb_read_data & refill_arb (mshrs.scala:461-468,267-274)
    const bool lb_rd_arb_rdy = (lb_wr_v == 0u);
    uint8_t lb_rd_r = 0, ref_v = 0;
    for (int i = 0; i < Q::kNMSHRs; i++) {
      const bool rdy = lb_rd_arb_rdy && ((t.mshr_lb_read_valid_mask & ((1u << i) - 1u)) == 0u);
      if (rdy) lb_rd_r |= uint8_t(1u << i);
      if (q.mshrs[i].state == s_commit_line && rdy && chisel::bit(t.mshr_lb_read_valid_mask, i)) {
        ref_v |= uint8_t(1u << i);
      }
    }
    const uint64_t lb_rdata = (lb_rd_arb_rdy && t.mshr_lb_read_valid_mask != 0u) ? t.lb_mem_data : 0ull;

    const unsigned ref_sel = chisel::PriorityEncoder<Q::kNMSHRs>(ref_v);
    const auto& ref_m = q.mshrs[ref_sel];
    out.io_refill_valid = (ref_v != 0u) ? 1u : 0u;
    out.io_refill_bits_way_en = ref_m.req_way_en;
    out.io_refill_bits_addr = uint16_t(((ref_m.req_addr & 0xFC0ull) | (uint64_t(ref_m.refill_ctr) << 3)) & 0xFFFull);
    out.io_refill_bits_data = lb_rdata;

    // pri_val, sec_val, io_req_0_ready (mshrs.scala:488,505,554,613-614)
    const bool pri_val = in.io_req_0_valid && t.sdq_rdy && t.cacheable && !t.idx_match;
    const uint8_t sec_val_mask = (in.io_req_0_valid && t.sdq_rdy && t.tag_match && t.cacheable) ? t.idx_matches : 0u;
    const bool any_sec_fire = ((t.mshr_sec_rdy_mask & sec_val_mask) != 0u);
    const bool mmio_rdy = (t.mmio_req_rdy_mask != 0u);
    const bool req_rdy = t.cacheable
      ? (t.sdq_rdy != 0u && (t.idx_match ? (t.tag_match != 0u && any_sec_fire) : (t.pri_rdy != 0u)))
      : mmio_rdy;
    out.io_req_0_ready = req_rdy ? 1u : 0u;

    t.pri_val = pri_val ? 1u : 0u;
    t.mshr_sec_val_mask = sec_val_mask;
    t.req_ready = req_rdy ? 1u : 0u;
    t.mshr_grant_valid_mask = mg_v;
    t.mshr_grant_ready_mask = mg_r;
    t.mshr_lb_write_valid_mask = lb_wr_v;
    t.mshr_lb_read_ready_mask = lb_rd_r;
    t.mshr_refill_valid_mask = ref_v;
    t.lb_read_data = lb_rdata;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool rst = in.reset != 0u;
    const uint16_t misp_mask = in.io_brupdate_b1_mispredict_mask;
    const uint16_t res_mask = in.io_brupdate_b1_resolve_mask;
    const bool exc = in.io_exception != 0u;
    const bool grant_has_data = (in.io_mem_grant_bits_opcode & 1u) != 0u;
    const uint16_t grant_beats1 = tl_grant_beats1(in.io_mem_grant_bits_opcode, in.io_mem_grant_bits_size);
    const uint8_t sdq_alloc_id = uint8_t(chisel::PriorityEncoder<Q::kNSDQ>(~uint64_t(q.sdq_val)));

    // 1. LineBuffer write (lb_16x64, not reset-gated)
    if (t.mshr_lb_write_valid_mask != 0u) {
      const unsigned sel = chisel::PriorityEncoder<Q::kNMSHRs>(t.mshr_lb_write_valid_mask);
      const uint16_t r_ctr1 = uint16_t((q.mshrs[sel].r_counter - 1u) & 0x1FFu);
      const uint8_t lb_off = uint8_t((grant_beats1 & ~r_ctr1) & 7u);
      d.lb.at((sel << 3) | lb_off) = in.io_mem_grant_bits_data;
    }

    // 2. SDQ write (not reset-gated) and sdq_val update (mshrs.scala:444-452,624-631)
    const bool sdq_enq = (t.req_ready != 0u) && (in.io_req_0_valid != 0u) && (t.cacheable != 0u) &&
                         is_write(in.io_req_0_bits_uop_mem_cmd);
    if (sdq_enq) {
      d.sdq.at(sdq_alloc_id) = in.io_req_0_bits_data;
    }
    if (rst) {
      d.sdq_val = 0u;
    } else if (t.replay_valid || sdq_enq) {
      const bool free_sdq = (in.io_replay_ready != 0u) && (t.replay_valid != 0u) && is_write(t.replay_mem_cmd);
      const uint32_t clr = free_sdq ? uint32_t(chisel::UIntToOH<Q::kNSDQ>(t.replay_sdq_id)) : 0u;
      const uint32_t set = sdq_enq ? uint32_t(chisel::PriorityEncoderOH<Q::kNSDQ>(~uint64_t(q.sdq_val))) : 0u;
      d.sdq_val = uint32_t(((q.sdq_val & ~clr) | set) & chisel::low_mask(Q::kNSDQ));
    }

    // 3. resp_arb (Arbiter3_BoomDCacheResp) & respq (BranchKillableQueue_2)
    uint8_t resp_v = 0;
    for (int i = 0; i < Q::kNMSHRs; i++) {
      if (q.mshrs[i].state == s_drain_rpq_loads &&
          chisel::bit(t.mshr_rpq_deq_valid_mask, i) &&
          chisel::bit(t.mshr_lb_read_valid_mask, i) &&
          chisel::bit(t.mshr_lb_read_ready_mask, i) &&
          chisel::bit(t.mshr_drain_load_mask, i)) {
        resp_v |= uint8_t(1u << i);
      }
    }
    resp_v |= uint8_t(t.mmio_resp_valid_mask << Q::kNMSHRs);

    uint8_t resp_arb_in_rdy = 0;
    for (int k = 0; k < Q::kNMSHRs + Q::kNIOMSHRs; k++) {
      if (!t.respq_full && ((resp_v & ((1u << k) - 1u)) == 0u)) {
        resp_arb_in_rdy |= uint8_t(1u << k);
      }
    }
    const bool respq_do_enq = !t.respq_full && (resp_v != 0u);
    const bool respq_do_deq = (in.io_resp_ready || !chisel::bit(q.respq_valids, q.respq_deq_ptr)) && !t.respq_empty;

    if (rst) {
      d.respq_valids = 0u;
      d.respq_enq_ptr = 0u;
      d.respq_deq_ptr = 0u;
      d.respq_maybe_full = 0u;
    } else {
      boom_cfg::uint_for_t<Q::kNRespQ> nv = q.respq_valids;
      chisel::for_each_set(q.respq_valids, [&](unsigned k) {
        const auto& e = q.respq[k];
        if (((misp_mask & e.br_mask) != 0u) || (exc && e.uses_ldq)) {
          nv &= ~(1u << k);
        }
      });
      if (respq_do_enq) {
        nv |= (1u << q.respq_enq_ptr);
        d.respq_enq_ptr = uint8_t((q.respq_enq_ptr + 1u) & (Q::kNRespQ - 1u));
      }
      if (respq_do_deq) {
        nv &= ~(1u << q.respq_deq_ptr);
        d.respq_deq_ptr = uint8_t((q.respq_deq_ptr + 1u) & (Q::kNRespQ - 1u));
      }
      d.respq_valids = nv;
      if (respq_do_enq != respq_do_deq) {
        d.respq_maybe_full = respq_do_enq ? 1u : 0u;
      }
    }
    // Unreset respq entries: br_mask resolve + enq write (BranchKillableQueue_2.sv:224-260)
    if (res_mask != 0u && q.respq_valids != 0u) {
      chisel::for_each_set(q.respq_valids, [&](unsigned k) {
        if (!(respq_do_enq && k == q.respq_enq_ptr)) {
          const uint16_t old_m = q.respq[k].br_mask;
          if ((old_m & res_mask) != 0u) {
            d.respq.at(k).br_mask = uint16_t((old_m & ~res_mask) & Q::kBrMaskAll);
          }
        }
      });
    }
    if (respq_do_enq) {
      const unsigned rsel = chisel::PriorityEncoder<Q::kNMSHRs + Q::kNIOMSHRs>(resp_v);
      auto& dst = d.respq.at(q.respq_enq_ptr);
      if (rsel < Q::kNMSHRs) {
        const int slot = int(rsel) * Q::kNRPQ + q.mshrs[rsel].rpq_deq_ptr;
        const auto& u = q.rpq_uop[slot];
        const auto& r = q.rpq_ram[slot];
        dst.data = load_gen(u.mem_size, u.mem_signed, uint8_t(r.addr & 7u), t.lb_read_data);
        dst.is_hella = r.is_hella;
        dst.br_mask = uint16_t((t.mshr_rpq_deq_br_mask[rsel] & ~res_mask) & Q::kBrMaskAll);
        dst.ldq_idx = u.ldq_idx;
        dst.stq_idx = u.stq_idx;
        dst.is_amo = u.is_amo;
        dst.uses_ldq = u.uses_ldq;
        dst.uses_stq = u.uses_stq;
      } else {
        const auto& mm = q.mmios[rsel - Q::kNMSHRs];
        dst.data = load_gen(mm.req_uop_mem_size, mm.req_uop_mem_signed, uint8_t(mm.req_addr & 7u), mm.grant_word);
        dst.is_hella = mm.req_is_hella;
        dst.br_mask = uint16_t((mm.req_uop_br_mask & ~res_mask) & Q::kBrMaskAll);
        dst.ldq_idx = mm.req_uop_ldq_idx;
        dst.stq_idx = mm.req_uop_stq_idx;
        dst.is_amo = mm.req_uop_is_amo;
        dst.uses_ldq = mm.req_uop_uses_ldq;
        dst.uses_stq = mm.req_uop_uses_stq;
      }
    }

    // 4. Per-MSHR FSM and RPQ updates (mshrs.scala:113-312)
    for (int i = 0; i < Q::kNMSHRs; i++) {
      const auto& m = q.mshrs[i];
      const bool pri_val_i = (q.mshr_alloc_idx == uint8_t(i)) && (t.pri_val != 0u);
      const bool pri_fire = pri_val_i && chisel::bit(t.mshr_pri_rdy_mask, i);
      const bool sec_val_i = chisel::bit(t.mshr_sec_val_mask, i);
      const bool sec_rdy_i = chisel::bit(t.mshr_sec_rdy_mask, i);
      const bool sec_fire = sec_val_i && sec_rdy_i;
      const bool clear_pf = (in.io_clear_all && !in.io_req_0_valid) ||
                            (in.io_req_0_valid && chisel::bit(t.idx_matches, i) && t.cacheable && !t.tag_match) ||
                            (in.io_req_is_probe_0 && chisel::bit(t.idx_matches, i));

      const bool acq_fire = chisel::bit(t.mshr_acq_valid_mask, i) && (in.io_mem_acquire_ready != 0u) &&
                            chisel::bit(t.acq_mux_state, i);
      const bool fin_fire = chisel::bit(t.mshr_fin_valid_mask, i) && (in.io_mem_finish_ready != 0u) &&
                            chisel::bit(t.fin_mux_state, i);
      const bool mw_rdy = (in.io_meta_write_ready != 0u) && ((t.mshr_meta_wr_valid_mask & ((1u << i) - 1u)) == 0u);
      const bool mw_fire = chisel::bit(t.mshr_meta_wr_valid_mask, i) && mw_rdy;
      const bool mr_rdy = (in.io_meta_read_ready != 0u) && ((t.mshr_meta_rd_valid_mask & ((1u << i) - 1u)) == 0u);
      const bool mr_fire = chisel::bit(t.mshr_meta_rd_valid_mask, i) && mr_rdy;
      const bool wb_rdy = (in.io_wb_req_ready != 0u) && ((t.mshr_wb_valid_mask & ((1u << i) - 1u)) == 0u);
      const bool wb_fire = chisel::bit(t.mshr_wb_valid_mask, i) && wb_rdy;
      const bool ref_rdy = (in.io_refill_ready != 0u) && ((t.mshr_refill_valid_mask & ((1u << i) - 1u)) == 0u);
      const bool ref_fire = chisel::bit(t.mshr_refill_valid_mask, i) && ref_rdy;
      const bool rep_rdy = (in.io_replay_ready != 0u) && ((t.mshr_replay_valid_mask & ((1u << i) - 1u)) == 0u);
      const bool rep_fire = chisel::bit(t.mshr_replay_valid_mask, i) && rep_rdy;
      const bool grant_fire = chisel::bit(t.mshr_grant_valid_mask, i) && chisel::bit(t.mshr_grant_ready_mask, i);
      const bool refill_done = ((m.r_counter == 1u) || (grant_beats1 == 0u)) && grant_fire;

      const bool rpq_empty = chisel::bit(t.mshr_rpq_empty_mask, i);
      const bool rpq_full = chisel::bit(t.mshr_rpq_full_mask, i);
      const bool rpq_deq_v = chisel::bit(t.mshr_rpq_deq_valid_mask, i);
      const bool drain_ld = chisel::bit(t.mshr_drain_load_mask, i);
      const bool rpq_enq_v = (pri_fire || sec_fire) && !is_prefetch(in.io_req_0_bits_uop_mem_cmd);
      const bool rpq_do_enq = rpq_enq_v && !rpq_full;
      const bool rpq_deq_rdy = (m.state == s_drain_rpq_loads)
        ? (chisel::bit(resp_arb_in_rdy, i) && chisel::bit(t.mshr_lb_read_ready_mask, i) && drain_ld)
        : ((m.state == s_drain_rpq) ? rep_rdy : false);
      const bool rpq_deq_fire = rpq_deq_v && rpq_deq_rdy;
      const bool rpq_do_deq = (rpq_deq_rdy || !chisel::bit(m.rpq_valids, m.rpq_deq_ptr)) && !rpq_empty;

      // 4a. RPQ sequential update (BranchKillableQueue, kNRPQ entries)
      const int base = i * Q::kNRPQ;
      if (rst) {
        if (m.rpq_valids != 0u) d.mshrs.at(i).rpq_valids = 0u;
        if (m.rpq_enq_ptr != 0u) d.mshrs.at(i).rpq_enq_ptr = 0u;
        if (m.rpq_deq_ptr != 0u) d.mshrs.at(i).rpq_deq_ptr = 0u;
        if (m.rpq_maybe_full != 0u) d.mshrs.at(i).rpq_maybe_full = 0u;
      } else {
        boom_cfg::uint_for_t<Q::kNRPQ> nv = m.rpq_valids;
        chisel::for_each_set(m.rpq_valids, [&](unsigned k) {
          const auto& u = q.rpq_uop[base + k];
          if (((misp_mask & u.br_mask) != 0u) || (exc && u.uses_ldq)) {
            nv &= ~(1u << k);
          }
        });
        if (rpq_do_enq) {
          nv |= (1u << m.rpq_enq_ptr);
          d.mshrs.at(i).rpq_enq_ptr = uint8_t((m.rpq_enq_ptr + 1u) & (Q::kNRPQ - 1u));
        }
        if (rpq_do_deq) {
          nv &= ~(1u << m.rpq_deq_ptr);
          d.mshrs.at(i).rpq_deq_ptr = uint8_t((m.rpq_deq_ptr + 1u) & (Q::kNRPQ - 1u));
        }
        if (nv != m.rpq_valids) d.mshrs.at(i).rpq_valids = nv;
        if (rpq_do_enq != rpq_do_deq) d.mshrs.at(i).rpq_maybe_full = rpq_do_enq ? 1u : 0u;
      }
      if (res_mask != 0u && m.rpq_valids != 0u) {
        chisel::for_each_set(m.rpq_valids, [&](unsigned k) {
          if (!(rpq_do_enq && k == m.rpq_enq_ptr)) {
            const uint16_t old_m = q.rpq_uop[base + k].br_mask;
            if ((old_m & res_mask) != 0u) {
              d.rpq_uop.at(base + k).br_mask = uint16_t((old_m & ~res_mask) & Q::kBrMaskAll);
            }
          }
        });
      }
      if (rpq_do_enq) {
        const int enq_slot = base + m.rpq_enq_ptr;
        auto& ram_dst = d.rpq_ram.at(enq_slot);
        ram_dst.addr = in.io_req_0_bits_addr;
        ram_dst.is_hella = in.io_req_0_bits_is_hella;
        ram_dst.sdq_id = sdq_alloc_id;
        auto& uop_dst = d.rpq_uop.at(enq_slot);
        BoomMSHRFile_io::load_io_req_0_bits_uop(in, uop_dst);
        uop_dst.br_mask = uint16_t((in.io_req_0_bits_uop_br_mask & ~res_mask) & Q::kBrMaskAll);
      }

      // 4b. BoomMSHR secondary-miss helper values
      const uint8_t in_cmd = in.io_req_0_bits_uop_mem_cmd;
      const auto r1 = coh_on_access(m.req_mem_cmd, m.new_coh);
      const auto r2 = coh_on_access(in_cmd, m.new_coh);
      const bool is_hit_again = r1.is_hit && r2.is_hit;
      const bool in_dirties = is_write(in_cmd);
      const uint8_t dirtier_coh = in_dirties ? r2.val : r1.val;
      const bool pri_in_prefetch = (m.state == s_prefetch) && !((sec_val_i && !sec_rdy_i) || clear_pf) && !sec_fire && pri_fire;
      const bool do_handle_pri = (m.state == s_invalid && pri_fire) || pri_in_prefetch;

      // 4c. BoomMSHR unreset registers (updated even when rst == true, matching BoomMSHR.sv:796-845)
      if (do_handle_pri || (sec_fire && in_dirties)) {
        d.mshrs.at(i).req_mem_cmd = in_cmd;
      }
      if (do_handle_pri) {
        auto& dm = d.mshrs.at(i);
        dm.req_addr = in.io_req_0_bits_addr;
        dm.req_old_coh = in.io_req_0_bits_old_meta_coh_state;
        dm.req_old_tag = in.io_req_0_bits_old_meta_tag;
        dm.req_way_en = in.io_req_0_bits_way_en;
        dm.grantack_valid = 0u;
        dm.refill_ctr = 0u;
      }
      if (m.state == s_invalid || pri_in_prefetch) {
        if (m.grant_had_data != 0u) d.mshrs.at(i).grant_had_data = 0u;
      } else if (m.state == s_refill_resp) {
        if (grant_fire) d.mshrs.at(i).grant_had_data = grant_has_data ? 1u : 0u;
        if (refill_done) {
          auto& dm = d.mshrs.at(i);
          const uint8_t op = in.io_mem_grant_bits_opcode;
          dm.grantack_valid = (((op >> 2) & 1u) && !((op >> 1) & 1u)) ? 1u : 0u;
          dm.grantack_sink = in.io_mem_grant_bits_sink;
          dm.commit_line = 0u;
        }
      } else if (m.state == s_drain_rpq_loads) {
        if (rpq_deq_fire) {
          d.mshrs.at(i).commit_line = 1u;
        } else if (rpq_empty && !m.commit_line && !rpq_do_enq) {
          d.mshrs.at(i).finish_to_prefetch = Q::kEnablePrefetching ? 1u : 0u;
        }
      } else if (m.state == s_commit_line) {
        if (ref_fire) d.mshrs.at(i).refill_ctr = uint8_t((m.refill_ctr + 1u) & 7u);
      } else if (m.state == s_meta_write_req) {
        if (mw_fire) d.mshrs.at(i).finish_to_prefetch = 0u;
      } else if (m.state == s_mem_finish_1) {
        if (fin_fire || !m.grantack_valid) d.mshrs.at(i).grantack_valid = 0u;
      }

      // 4d. BoomMSHR reset registers (BoomMSHR.sv:676-795)
      if (rst) {
        auto& dm = d.mshrs.at(i);
        dm.state = s_invalid;
        dm.new_coh = 0u;
        dm.r_counter = 0u;
        dm.meta_hazard = 0u;
      } else {
        uint8_t next_state = m.state;
        uint8_t next_coh = m.new_coh;
        if (sec_fire && is_hit_again) next_coh = dirtier_coh;

        switch (m.state) {
          case s_invalid:
            if (pri_fire) {
              if (in.io_req_0_bits_tag_match) {
                const auto r = coh_on_access(in_cmd, in.io_req_0_bits_old_meta_coh_state);
                if (r.is_hit) { next_coh = r.val; next_state = s_drain_rpq; }
                else { next_coh = in.io_req_0_bits_old_meta_coh_state; next_state = s_refill_req; }
              } else {
                next_coh = 0u; next_state = s_refill_req;
              }
            }
            break;
          case s_refill_req:
            if (acq_fire) next_state = s_refill_resp;
            break;
          case s_refill_resp:
            if (refill_done) {
              next_state = m.grant_had_data ? s_drain_rpq_loads : s_drain_rpq;
              next_coh = coh_on_grant(m.req_mem_cmd, in.io_mem_grant_bits_param);
            }
            break;
          case s_drain_rpq_loads:
            if (!rpq_deq_fire) {
              if (rpq_empty && !m.commit_line) {
                if (!rpq_do_enq) next_state = s_mem_finish_1;
              } else if (rpq_empty || (rpq_deq_v && !drain_ld)) {
                next_state = s_meta_read;
              }
            }
            break;
          case s_meta_read:
            if (mr_fire) next_state = s_meta_resp_1;
            break;
          case s_meta_resp_1:
            next_state = s_meta_resp_2;
            break;
          case s_meta_resp_2:
            next_state = !in.io_meta_resp_valid ? s_meta_read
                       : (in.io_meta_resp_bits_coh_state == 3u ? s_meta_clear : s_commit_line);
            break;
          case s_meta_clear:
            if (mw_fire) next_state = s_wb_req;
            break;
          case s_wb_req:
            if (wb_fire) next_state = s_wb_resp;
            break;
          case s_wb_resp:
            if (in.io_wb_resp) next_state = s_commit_line;
            break;
          case s_commit_line:
            if (ref_fire && m.refill_ctr == uint8_t(Q::kCacheDataBeats - 1)) next_state = s_drain_rpq;
            break;
          case s_drain_rpq: {
            const uint8_t deq_cmd = q.rpq_uop[base + m.rpq_deq_ptr].mem_cmd;
            if (rep_fire && is_write(deq_cmd)) {
              next_coh = coh_on_access(deq_cmd, m.new_coh).val;
            }
            if (rpq_empty && !rpq_enq_v) next_state = s_meta_write_req;
            break;
          }
          case s_meta_write_req:
            if (mw_fire) next_state = s_mem_finish_1;
            break;
          case s_mem_finish_1:
            if (fin_fire || !m.grantack_valid) next_state = s_mem_finish_2;
            break;
          case s_mem_finish_2:
            next_state = m.finish_to_prefetch ? s_prefetch : s_invalid;
            break;
          case s_prefetch:
            if ((sec_val_i && !sec_rdy_i) || clear_pf) {
              next_state = s_invalid;
            } else if (sec_fire) {
              if (r2.is_hit) { next_coh = r2.val; next_state = s_meta_read; }
              else { next_coh = 0u; next_state = s_refill_req; }
            } else if (pri_fire) {
              if (in.io_req_0_bits_tag_match) {
                const auto r = coh_on_access(in_cmd, in.io_req_0_bits_old_meta_coh_state);
                if (r.is_hit) { next_coh = r.val; next_state = s_drain_rpq; }
                else { next_coh = in.io_req_0_bits_old_meta_coh_state; next_state = s_refill_req; }
              } else {
                next_coh = 0u; next_state = s_refill_req;
              }
            }
            break;
          default: break;
        }

        if (next_state != m.state) d.mshrs.at(i).state = next_state;
        if (next_coh != m.new_coh) d.mshrs.at(i).new_coh = next_coh;
        if (grant_fire) {
          d.mshrs.at(i).r_counter = (m.r_counter == 0u) ? grant_beats1 : uint16_t((m.r_counter - 1u) & 0x1FFu);
        }
        if (mw_fire) {
          d.mshrs.at(i).meta_hazard = 1u;
        } else if (m.meta_hazard != 0u) {
          d.mshrs.at(i).meta_hazard = uint8_t((m.meta_hazard + 1u) & 3u);
        }
      }
    }

    // 5. BoomIOMSHR updates (mshrs.scala:375-394)
    for (int j = 0; j < Q::kNIOMSHRs; j++) {
      const auto& mm = q.mmios[j];
      const bool mmio_arb_rdy = (in.io_req_0_valid && !t.cacheable) && ((t.mmio_req_rdy_mask & ((1u << j) - 1u)) == 0u);
      const bool req_fire = mmio_arb_rdy && chisel::bit(t.mmio_req_rdy_mask, j);
      const bool acq_fire = chisel::bit(t.mmio_acq_valid_mask, j) && (in.io_mem_acquire_ready != 0u) &&
                            chisel::bit(t.acq_mux_state, Q::kNMSHRs + j);
      const bool ack_v = (in.io_mem_grant_valid != 0u) && (in.io_mem_grant_bits_source == uint8_t(Q::kNMSHRs + 1 + j));
      const bool resp_fire = chisel::bit(t.mmio_resp_valid_mask, j) && chisel::bit(resp_arb_in_rdy, Q::kNMSHRs + j);

      if (rst) {
        if (mm.state != io_idle) d.mmios.at(j).state = io_idle;
      } else {
        if (req_fire) {
          auto& dm = d.mmios.at(j);
          dm.req_addr = in.io_req_0_bits_addr;
          dm.req_data = in.io_req_0_bits_data;
          dm.req_is_hella = in.io_req_0_bits_is_hella;
          dm.req_uop_br_mask = in.io_req_0_bits_uop_br_mask;
          dm.req_uop_ldq_idx = in.io_req_0_bits_uop_ldq_idx;
          dm.req_uop_stq_idx = in.io_req_0_bits_uop_stq_idx;
          dm.req_uop_mem_cmd = in.io_req_0_bits_uop_mem_cmd;
          dm.req_uop_mem_size = in.io_req_0_bits_uop_mem_size;
          dm.req_uop_mem_signed = in.io_req_0_bits_uop_mem_signed;
          dm.req_uop_is_amo = in.io_req_0_bits_uop_is_amo;
          dm.req_uop_uses_ldq = in.io_req_0_bits_uop_uses_ldq;
          dm.req_uop_uses_stq = in.io_req_0_bits_uop_uses_stq;
          dm.state = io_mem_access;
        }
        if (acq_fire) {
          d.mmios.at(j).state = io_mem_ack;
        }
        if (mm.state == io_mem_ack && ack_v) {
          d.mmios.at(j).state = io_resp;
          if (is_read(mm.req_uop_mem_cmd)) {
            d.mmios.at(j).grant_word = in.io_mem_grant_bits_data;
          }
        }
        if (mm.state == io_resp && (!is_read(mm.req_uop_mem_cmd) || resp_fire)) {
          d.mmios.at(j).state = io_idle;
        }
      }
    }

    // 6. Top-level BoomMSHRFile control registers (mshrs.scala:569-571, TLArbiters)
    if (rst) {
      d.mshr_head = 0u;
      d.acq_beats_left = 0u;
      d.acq_state = 0u;
      d.fin_beats_left = 0u;
      d.fin_state = 0u;
    } else {
      if (t.pri_rdy && t.pri_val) {
        d.mshr_head = uint8_t((q.mshr_head + 1u) % Q::kNMSHRs);
      }
      if (t.acq_idle && in.io_mem_acquire_ready) {
        uint16_t nb = 0u;
        for (int j = 0; j < Q::kNIOMSHRs; j++) {
          if (chisel::bit(t.acq_winner, Q::kNMSHRs + j) && ((t.mmio_acq_opcode[j] & 4u) == 0u)) {
            nb |= uint16_t((~((0xFFFull << t.mmio_acq_size[j]) >> 3)) & 0x1FFu);
          }
        }
        d.acq_beats_left = nb;
      } else if (in.io_mem_acquire_ready && t.acq_valid) {
        d.acq_beats_left = uint16_t((q.acq_beats_left - 1u) & 0x1FFu);
      }
      if (t.acq_idle) {
        d.acq_state = t.acq_winner;
      }
      if (t.fin_idle && in.io_mem_finish_ready) {
        d.fin_beats_left = 0u;
      } else if (in.io_mem_finish_ready && t.fin_valid) {
        d.fin_beats_left = uint8_t((q.fin_beats_left - 1u) & 1u);
      }
      if (t.fin_idle) {
        d.fin_state = t.fin_winner;
      }
    }
    // Unreset RegNext(AgePriorityEncoder(...)) (mshrs.scala:570)
    d.mshr_alloc_idx = age_priority_encoder<Q::kNMSHRs>(t.mshr_pri_rdy_mask, q.mshr_head);
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    ph_1(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<BoomMSHRFile::In, BoomMSHRFile_In> && std::is_same_v<BoomMSHRFile::Out, BoomMSHRFile_Out> && BoomMSHRFile::kFrameV3, "BoomMSHRFile: the generated frame was changed");
