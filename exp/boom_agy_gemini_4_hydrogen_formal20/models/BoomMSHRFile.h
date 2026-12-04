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
  static constexpr unsigned kNMSHRs = boom_cfg::kNMSHRs;
  static constexpr unsigned kNIOMSHRs = 1;
  static constexpr unsigned kNSDQ = 17;
  static constexpr unsigned kNRPQ = 16;
  static constexpr unsigned kNRespQ = 4;
  static constexpr unsigned kNSets = boom_cfg::kNSets;
  static constexpr unsigned kNWays = boom_cfg::kNWays;
  static constexpr unsigned kRowBits = boom_cfg::kRowBits;
  static constexpr unsigned kRowBytes = kRowBits / 8;
  static constexpr unsigned kRowOffBits = chisel::log2ceil(kRowBytes);
  static constexpr unsigned kBlockBytes = 64;
  static constexpr unsigned kBlockOffBits = chisel::log2ceil(kBlockBytes);
  static constexpr unsigned kCacheDataBeats = kBlockBytes / kRowBytes;
  static constexpr unsigned kNLBEntries = kNMSHRs;
  static constexpr unsigned kIdxBits = chisel::log2ceil(kNSets);
  static constexpr unsigned kUntagBits = kBlockOffBits + kIdxBits;
  static constexpr unsigned kBrMaskMask = (1u << boom_cfg::kMaxBrCount) - 1u;

  enum MshrState : uint8_t {
    s_invalid = 0, s_refill_req = 1, s_refill_resp = 2, s_drain_rpq_loads = 3,
    s_meta_read = 4, s_meta_resp_1 = 5, s_meta_resp_2 = 6, s_meta_clear = 7,
    s_wb_meta_read = 8, s_wb_req = 9, s_wb_resp = 10, s_commit_line = 11,
    s_drain_rpq = 12, s_meta_write_req = 13, s_mem_finish_1 = 14, s_mem_finish_2 = 15,
    s_prefetched = 16, s_prefetch = 17
  };

  enum IoMshrState : uint8_t {
    io_s_idle = 0, io_s_mem_access = 1, io_s_mem_ack = 2, io_s_resp = 3
  };

  struct MshrRegs {
    uint8_t state = 0;
    uint8_t req_uop_mem_cmd = 0;
    uint64_t req_addr = 0;
    uint8_t req_old_meta_coh_state = 0;
    uint32_t req_old_meta_tag = 0;
    uint8_t req_way_en = 0;
    uint8_t req_needs_wb = 0;
    uint8_t new_coh_state = 0;
    uint16_t r_counter = 0;
    uint8_t grantack_valid = 0;
    uint8_t grantack_bits_sink = 0;
    uint8_t refill_ctr = 0;
    uint8_t commit_line = 0;
    uint8_t grant_had_data = 0;
    uint8_t finish_to_prefetch = 0;
    uint8_t meta_hazard = 0;
  };

  struct BkQueueCtrl {
    uint16_t valids = 0;
    uint8_t enq_ptr = 0;
    uint8_t deq_ptr = 0;
    uint8_t maybe_full = 0;
  };

  struct RpqRamEntry {
    uint64_t addr = 0;
    uint8_t is_hella = 0;
    uint8_t sdq_id = 0;
  };

  struct RespqRamEntry {
    uint64_t data = 0;
    uint8_t is_hella = 0;
  };

  struct RespqUopEntry {
    uint16_t br_mask = 0;
    uint8_t ldq_idx = 0;
    uint8_t stq_idx = 0;
    uint8_t is_amo = 0;
    uint8_t uses_ldq = 0;
    uint8_t uses_stq = 0;
  };

  // BoomMSHRFile top-level registers
  uint32_t sdq_val = 0;
  llmcpp::DArr<uint64_t, kNSDQ> sdq;
  llmcpp::DArr<uint64_t, kNLBEntries * kCacheDataBeats> lb;
  uint8_t mshr_head = 0;
  uint8_t mshr_alloc_idx_REG = 0;
  uint16_t beatsLeft = 0;
  uint8_t acq_state_mask = 0;
  uint8_t beatsLeft_1 = 0;
  uint8_t fin_state_mask = 0;

  // Per-MSHR registers & RPQs
  llmcpp::DArr<MshrRegs, kNMSHRs> mshrs;
  llmcpp::DArr<BkQueueCtrl, kNMSHRs> rpq_ctrl;
  llmcpp::DArr<RpqRamEntry, kNMSHRs * kNRPQ> rpq_ram;
  llmcpp::DArr<boom::MicroOp, kNMSHRs * kNRPQ> rpq_uops;

  // BoomIOMSHR registers (1 instance)
  boom::MicroOp io_req_uop{};
  uint64_t io_req_addr = 0;
  uint64_t io_req_data = 0;
  uint8_t io_req_is_hella = 0;
  uint64_t io_grant_word = 0;
  uint8_t io_state = 0;

  // Response BranchKillableQueue (4 entries)
  BkQueueCtrl respq_ctrl;
  llmcpp::DArr<RespqRamEntry, kNRespQ> respq_ram;
  llmcpp::DArr<RespqUopEntry, kNRespQ> respq_uops;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
  bool acq_idle = false;
  uint8_t acq_winner_mask = 0;
  uint8_t acq_valid = 0;
  uint8_t mmio_access_opcode = 0;
  uint8_t mmio_access_size = 0;
  bool fin_idle = false;
  uint8_t fin_winner_mask = 0;
  uint8_t fin_valid = 0;
  uint8_t mshr_pri_rdy_mask = 0;
  uint8_t mshr_meta_write_valid_mask = 0;
  uint8_t mshr_wb_req_valid_mask = 0;

  uint8_t idx_matches_mask = 0;
  uint8_t tag_matches_mask = 0;
  bool idx_match_0 = false;
  bool tag_match_0 = false;
  uint8_t mshr_meta_read_valid_mask = 0;
  uint8_t rpq_deq_valid_mask = 0;
  uint8_t rpq_empty_mask = 0;
  uint8_t drain_load_mask = 0;
  uint8_t mshr_replay_valid_mask = 0;
  uint8_t replay_winner = 0;
  bool replay_valid = false;
  uint8_t replay_uop_mem_cmd = 0;
  uint8_t replay_sdq_id = 0;
  uint8_t mshr_lb_read_valid_mask = 0;
  uint8_t mshr_lb_read_offset[Q::kNMSHRs]{};
  bool respq_deq_valid = false;
  bool respq_empty = false;

  bool cacheable = false;
  bool sdq_rdy = false;
  bool pri_rdy = false;
  uint8_t mshr_sec_rdy_mask = 0;
  uint8_t mshr_sec_val_mask = 0;
  bool req_0_ready = false;
  uint8_t mshr_grant_ready_mask = 0;
  uint8_t mshr_lb_write_valid_mask = 0;
  uint8_t mshr_lb_write_offset[Q::kNMSHRs]{};
  uint64_t lb_read_data = 0;
  uint8_t lb_read_ready_mask = 0;
  uint8_t mshr_refill_valid_mask = 0;
  uint8_t refill_valid = 0;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
  // Models boom.v3.lsu.{BoomMSHRFile, BoomMSHR, BoomIOMSHR} and boom.v3.util.BranchKillableQueue (mshrs.scala, util.scala).
  // ph_state: fence_rdy, TileLink Acquire/Finish arbiters, meta_write/wb_req arbiters, respq deq payload.
  // ph_0:     idx/tag/way match, block_hit/secondary_miss/probe_rdy, meta_read/replay arbiters, respq deq valid/br_mask.
  // ph_1:     cacheable/sdq/pri/sec req_0_ready, mem_grant_ready, line-buffer write/read arbitration, refill arbiter.
  // ph_next:  top-level arbiters/sdq/lb/head, per-MSHR FSM + RPQ update, BoomIOMSHR FSM, respq update.

  static constexpr unsigned kNMSHRs = Q::kNMSHRs;
  static constexpr unsigned kNIOMSHRs = Q::kNIOMSHRs;
  static constexpr unsigned kNSDQ = Q::kNSDQ;
  static constexpr unsigned kNRPQ = Q::kNRPQ;
  static constexpr unsigned kNRespQ = Q::kNRespQ;
  static constexpr unsigned kNSets = Q::kNSets;
  static constexpr unsigned kNWays = Q::kNWays;
  static constexpr unsigned kRowBits = Q::kRowBits;
  static constexpr unsigned kRowBytes = Q::kRowBytes;
  static constexpr unsigned kRowOffBits = Q::kRowOffBits;
  static constexpr unsigned kBlockBytes = Q::kBlockBytes;
  static constexpr unsigned kBlockOffBits = Q::kBlockOffBits;
  static constexpr unsigned kCacheDataBeats = Q::kCacheDataBeats;
  static constexpr unsigned kNLBEntries = Q::kNLBEntries;
  static constexpr unsigned kIdxBits = Q::kIdxBits;
  static constexpr unsigned kUntagBits = Q::kUntagBits;
  static constexpr unsigned kBrMaskMask = Q::kBrMaskMask;
  using MshrRegs = Q::MshrRegs;
  using BkQueueCtrl = Q::BkQueueCtrl;
  using RpqRamEntry = Q::RpqRamEntry;
  using RespqRamEntry = Q::RespqRamEntry;
  using RespqUopEntry = Q::RespqUopEntry;
  using enum Q::MshrState;
  using enum Q::IoMshrState;

  // mshrs.scala: MemoryOpConstants / ClientMetadata / LoadGen helpers
  LLMCPP_HELPER bool is_amo(uint8_t cmd) {
    return cmd == 4 || (cmd >= 8 && cmd <= 15);
  }
  LLMCPP_HELPER bool is_write(uint8_t cmd) {
    return cmd == 1 || cmd == 17 || cmd == 7 || is_amo(cmd);
  }
  LLMCPP_HELPER bool is_read(uint8_t cmd) {
    return cmd == 0 || cmd == 16 || cmd == 6 || cmd == 7 || is_amo(cmd);
  }
  LLMCPP_HELPER bool is_prefetch(uint8_t cmd) {
    return cmd == 2 || cmd == 3;
  }
  LLMCPP_HELPER bool needs_rw(uint8_t cmd) {
    return is_write(cmd) || cmd == 3 || cmd == 6;
  }
  LLMCPP_HELPER bool is_drain_load(uint8_t cmd) {
    return is_read(cmd) && !is_write(cmd) && cmd != 6;
  }

  LLMCPP_HELPER bool coh_is_hit(uint8_t cmd, uint8_t coh) {
    const uint8_t k = ((uint8_t)is_write(cmd) << 3) | ((uint8_t)needs_rw(cmd) << 2) | (coh & 3u);
    return k == 1 || k == 2 || k == 3 || k == 6 || k == 7 || k == 14 || k == 15;
  }

  LLMCPP_HELPER uint8_t coh_on_access_next(uint8_t cmd, uint8_t coh) {
    static constexpr uint8_t tbl[16] = {
      0, 1, 2, 3,
      1, 2, 2, 3,
      0, 0, 0, 0,
      1, 2, 3, 3
    };
    const uint8_t k = ((uint8_t)is_write(cmd) << 3) | ((uint8_t)needs_rw(cmd) << 2) | (coh & 3u);
    return tbl[k];
  }

  LLMCPP_HELPER uint8_t coh_on_grant(uint8_t cmd, uint8_t param) {
    const uint8_t k = ((uint8_t)is_write(cmd) << 3) | ((uint8_t)needs_rw(cmd) << 2) | (param & 3u);
    if (k == 12) return 3;
    if (k == 4 || k == 0) return 2;
    if (k == 1) return 1;
    return 0;
  }

  LLMCPP_HELPER uint8_t shrink_param(uint8_t coh) {
    if (coh == 3 || coh == 2) return 1;
    if (coh == 1) return 2;
    return 5;
  }

  LLMCPP_HELPER bool is_cacheable(uint64_t addr) {
    return (((addr >> 31) & 1u) != 0) || ((((addr >> 26) & 3u) == 2u) && (((addr >> 16) & 1u) == 0));
  }

  LLMCPP_HELPER uint8_t tl_mask(uint64_t addr, uint8_t size) {
    const uint8_t s = size & 3u;
    if (s == 0) return (uint8_t)(1u << (addr & 7u));
    if (s == 1) return (uint8_t)(3u << (addr & 6u));
    if (s == 2) return (uint8_t)(0xFu << (addr & 4u));
    return 0xFFu;
  }

  LLMCPP_HELPER uint64_t load_gen(uint8_t size, bool is_signed, uint64_t addr, uint64_t dat) {
    const uint64_t z32 = ((addr >> 2) & 1u) ? (dat >> 32) : (dat & 0xFFFFFFFFULL);
    const uint64_t z16 = ((addr >> 1) & 1u) ? (z32 >> 16) : (z32 & 0xFFFFULL);
    const uint64_t z8 = (addr & 1u) ? (z16 >> 8) : (z16 & 0xFFULL);
    const uint64_t r2 = ((uint64_t)((size == 2) ? ((is_signed && ((z32 >> 31) & 1u)) ? 0xFFFFFFFFULL : 0ULL) : (dat >> 32)) << 32) | z32;
    const uint64_t r1 = ((uint64_t)((size == 1) ? ((is_signed && ((z16 >> 15) & 1u)) ? 0xFFFFFFFFFFFFULL : 0ULL) : (r2 >> 16)) << 16) | z16;
    return ((uint64_t)((size == 0) ? ((is_signed && ((z8 >> 7) & 1u)) ? 0xFFFFFFFFFFFFFFULL : 0ULL) : (r1 >> 8)) << 8) | z8;
  }

  // mshrs.scala:440 BoomIOMSHR.io.mem_access combinational encode
  LLMCPP_HELPER void io_mshr_mem_access(const Q& q, uint8_t& opcode, uint8_t& param, uint8_t& size,
                                        uint8_t& source, uint32_t& address, uint8_t& mask, uint64_t& data) {
    const uint8_t cmd = q.io_req_uop.mem_cmd;
    const bool amo = is_amo(cmd);
    const bool rd = is_read(cmd);
    if (amo) {
      const bool arith = (cmd == 8 || cmd == 12 || cmd == 13 || cmd == 14 || cmd == 15);
      opcode = arith ? 2 : 3;
      switch (cmd) {
        case 15: param = 3; break;
        case 14: param = 2; break;
        case 13: param = 1; break;
        case 12: param = 0; break;
        case 8:  param = 4; break;
        case 11: param = 2; break;
        case 10: param = 1; break;
        case 9:  param = 0; break;
        case 4:  param = 3; break;
        default: param = 0; break;
      }
      source = 3;
      data = q.io_req_data;
    } else {
      opcode = rd ? 4 : 0;
      param = 0;
      source = 3;
      data = rd ? 0ULL : q.io_req_data;
    }
    size = q.io_req_uop.mem_size;
    address = (uint32_t)(q.io_req_addr & 0xFFFFFFFFULL);
    mask = tl_mask(q.io_req_addr, q.io_req_uop.mem_size);
  }

  LLMCPP_HELPER bool mshr_probe_rdy(const MshrRegs& m) {
    if (m.meta_hazard != 0) return false;
    return m.state == s_invalid || m.state == s_refill_req || m.state == s_refill_resp ||
           m.state == s_drain_rpq_loads || (m.state == s_meta_read && m.grantack_valid);
  }

  LLMCPP_HELPER bool mshr_sec_rdy(const MshrRegs& m, const BkQueueCtrl& ctrl, uint8_t in_cmd, bool is_probe) {
    const bool cmd_requires_second_acquire = needs_rw(in_cmd) && !needs_rw(m.req_uop_mem_cmd);
    const bool bad_state = (m.state == s_invalid || m.state == s_meta_write_req ||
                            m.state == s_mem_finish_1 || m.state == s_mem_finish_2);
    const bool rpq_full = (ctrl.enq_ptr == ctrl.deq_ptr) && ctrl.maybe_full;
    return !cmd_requires_second_acquire && !is_probe && !bad_state && !rpq_full;
  }

  // util.scala:236 AgePriorityEncoder over kNMSHRs
  LLMCPP_HELPER uint8_t age_priority_encoder_mshr(uint8_t ready_mask, uint8_t head) {
    uint32_t vec = 0;
    for (unsigned i = 0; i < kNMSHRs; ++i) {
      const bool rdy = (ready_mask >> i) & 1u;
      if (rdy && i >= head) vec |= (1u << i);
      if (rdy) vec |= (1u << (kNMSHRs + i));
    }
    return (uint8_t)(chisel::PriorityEncoder<2 * kNMSHRs>(vec) % kNMSHRs);
  }

  LLMCPP_HELPER uint8_t wrap_inc_mshr(uint8_t val) {
    return (uint8_t)((val + 1u) % kNMSHRs);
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
    // mshrs.scala:400,480 fence_rdy and MSHR priority ready
    uint8_t pri_rdy_mask = 0;
    uint8_t mw_valid_mask = 0;
    uint8_t wb_valid_mask = 0;
    uint8_t acq_req_mask = 0;
    uint8_t fin_req_mask = 0;
    for (unsigned i = 0; i < kNMSHRs; ++i) {
      const auto& m = q.mshrs[i];
      if (m.state == s_invalid || m.state == s_prefetch) pri_rdy_mask |= (1u << i);
      if (m.state == s_meta_clear || m.state == s_meta_write_req) mw_valid_mask |= (1u << i);
      if (m.state == s_wb_req) wb_valid_mask |= (1u << i);
      if (m.state == s_refill_req) acq_req_mask |= (1u << i);
      if (m.state == s_mem_finish_1 && m.grantack_valid) fin_req_mask |= (1u << i);
    }
    t.mshr_pri_rdy_mask = pri_rdy_mask;
    t.mshr_meta_write_valid_mask = mw_valid_mask;
    t.mshr_wb_req_valid_mask = wb_valid_mask;

    const bool all_mshr_pri_rdy = (pri_rdy_mask == ((1u << kNMSHRs) - 1u));
    out.io_fence_rdy = (all_mshr_pri_rdy && (q.io_state == io_s_idle)) ? 1 : 0;

    // mshrs.scala:424 TLArbiter.lowestFromSeq(io.mem_acquire)
    uint8_t mmio_op = 0, mmio_param = 0, mmio_sz = 0, mmio_src = 0, mmio_mask = 0;
    uint32_t mmio_addr = 0;
    uint64_t mmio_data = 0;
    io_mshr_mem_access(q, mmio_op, mmio_param, mmio_sz, mmio_src, mmio_addr, mmio_mask, mmio_data);
    t.mmio_access_opcode = mmio_op;
    t.mmio_access_size = mmio_sz;

    const uint8_t acq_valids = acq_req_mask | (uint8_t)((q.io_state == io_s_mem_access ? 1u : 0u) << kNMSHRs);
    const uint8_t acq_winner = (uint8_t)chisel::PriorityEncoderOH<kNMSHRs + kNIOMSHRs>(acq_valids);
    const bool acq_idle = (q.beatsLeft == 0);
    const uint8_t acq_mux = acq_idle ? acq_winner : q.acq_state_mask;
    t.acq_idle = acq_idle;
    t.acq_winner_mask = acq_winner;
    t.acq_valid = acq_idle ? (acq_valids != 0 ? 1 : 0) : ((q.acq_state_mask & acq_valids) != 0 ? 1 : 0);

    out.io_mem_acquire_valid = t.acq_valid;
    bool any_mshr_mux = false;
    uint8_t acq_param_or = 0, acq_src_or = 0;
    uint32_t acq_addr_or = 0;
    for (unsigned i = 0; i < kNMSHRs; ++i) {
      if ((acq_mux >> i) & 1u) {
        any_mshr_mux = true;
        const auto& m = q.mshrs[i];
        acq_param_or |= coh_on_access_next(m.req_uop_mem_cmd, m.new_coh_state);
        acq_src_or |= (uint8_t)i;
        acq_addr_or |= (uint32_t)(m.req_addr & ~0x3FULL & 0xFFFFFFFFULL);
      }
    }
    const bool mmio_mux = ((acq_mux >> kNMSHRs) & 1u) != 0;
    out.io_mem_acquire_bits_opcode = (any_mshr_mux ? 6u : 0u) | (mmio_mux ? mmio_op : 0u);
    out.io_mem_acquire_bits_param = acq_param_or | (mmio_mux ? mmio_param : 0u);
    out.io_mem_acquire_bits_size = (any_mshr_mux ? 6u : 0u) | (mmio_mux ? mmio_sz : 0u);
    out.io_mem_acquire_bits_source = acq_src_or | (mmio_mux ? mmio_src : 0u);
    out.io_mem_acquire_bits_address = acq_addr_or | (mmio_mux ? mmio_addr : 0u);
    out.io_mem_acquire_bits_mask = (any_mshr_mux ? 0xFFu : 0u) | (mmio_mux ? mmio_mask : 0u);
    out.io_mem_acquire_bits_data = mmio_mux ? mmio_data : 0ULL;

    // mshrs.scala:425 TLArbiter.lowestFromSeq(io.mem_finish)
    const uint8_t fin_winner = (uint8_t)chisel::PriorityEncoderOH<kNMSHRs>(fin_req_mask);
    const bool fin_idle = (q.beatsLeft_1 == 0);
    const uint8_t fin_mux = fin_idle ? fin_winner : q.fin_state_mask;
    t.fin_idle = fin_idle;
    t.fin_winner_mask = fin_winner;
    t.fin_valid = fin_idle ? (fin_req_mask != 0 ? 1 : 0) : ((q.fin_state_mask & fin_req_mask) != 0 ? 1 : 0);

    out.io_mem_finish_valid = t.fin_valid;
    uint8_t fin_sink_or = 0;
    for (unsigned i = 0; i < kNMSHRs; ++i) {
      if ((fin_mux >> i) & 1u) fin_sink_or |= q.mshrs[i].grantack_bits_sink;
    }
    out.io_mem_finish_bits_sink = fin_sink_or;

    // mshrs.scala:380 meta_write_arb (Arbiter2: winner is lowest valid, default last input)
    const unsigned mw_w = mw_valid_mask ? chisel::PriorityEncoder<kNMSHRs>(mw_valid_mask) : (kNMSHRs - 1);
    const auto& mw_m = q.mshrs[mw_w];
    out.io_meta_write_valid = mw_valid_mask != 0 ? 1 : 0;
    out.io_meta_write_bits_idx = (uint8_t)((mw_m.req_addr >> kBlockOffBits) & ((1u << kIdxBits) - 1u));
    out.io_meta_write_bits_way_en = mw_m.req_way_en;
    out.io_meta_write_bits_data_coh_state = (mw_m.state == s_meta_clear) ? 0 : mw_m.new_coh_state;
    out.io_meta_write_bits_data_tag = (uint32_t)((mw_m.req_addr >> kUntagBits) & 0xFFFFFULL);

    // mshrs.scala:382 wb_req_arb (Arbiter2)
    const unsigned wb_w = wb_valid_mask ? chisel::PriorityEncoder<kNMSHRs>(wb_valid_mask) : (kNMSHRs - 1);
    const auto& wb_m = q.mshrs[wb_w];
    out.io_wb_req_valid = wb_valid_mask != 0 ? 1 : 0;
    out.io_wb_req_bits_tag = wb_m.req_old_meta_tag;
    out.io_wb_req_bits_idx = (uint8_t)((wb_m.req_addr >> kBlockOffBits) & ((1u << kIdxBits) - 1u));
    out.io_wb_req_bits_param = shrink_param(wb_m.req_old_meta_coh_state);
    out.io_wb_req_bits_way_en = wb_m.req_way_en;
    out.io_wb_req_bits_voluntary = 1;

    // mshrs.scala:427 respq state-only deq payload
    const auto& rq_ram = q.respq_ram[q.respq_ctrl.deq_ptr];
    const auto& rq_uop = q.respq_uops[q.respq_ctrl.deq_ptr];
    out.io_resp_bits_data = rq_ram.data;
    out.io_resp_bits_is_hella = rq_ram.is_hella;
    out.io_resp_bits_uop_is_amo = rq_uop.is_amo;
    out.io_resp_bits_uop_ldq_idx = rq_uop.ldq_idx;
    out.io_resp_bits_uop_stq_idx = rq_uop.stq_idx;
    out.io_resp_bits_uop_uses_ldq = rq_uop.uses_ldq;
    out.io_resp_bits_uop_uses_stq = rq_uop.uses_stq;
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
    // mshrs.scala:356 idx/tag/way matches & probe_rdy
    const uint8_t req_in_idx = (uint8_t)((in.io_req_0_bits_addr >> kBlockOffBits) & ((1u << kIdxBits) - 1u));
    const uint32_t req_in_tag = (uint32_t)(in.io_req_0_bits_addr >> kUntagBits);
    const uint8_t req_in_way = in.io_req_0_bits_way_en;

    uint8_t idx_m = 0, tag_m = 0, way_m = 0;
    bool probe_ok = true;
    uint8_t mr_valid_mask = 0;
    uint8_t rpq_deq_val_mask = 0, rpq_emp_mask = 0, dl_mask = 0;
    uint8_t replay_val_mask = 0, lb_rd_val_mask = 0;

    for (unsigned i = 0; i < kNMSHRs; ++i) {
      const auto& m = q.mshrs[i];
      const uint8_t m_idx = (uint8_t)((m.req_addr >> kBlockOffBits) & ((1u << kIdxBits) - 1u));
      const uint32_t m_tag = (uint32_t)(m.req_addr >> kUntagBits);
      const bool active = (m.state != s_invalid);
      const bool way_val = active && (m.state != s_prefetch);
      const bool im = active && (m_idx == req_in_idx);
      const bool tm = active && (m_tag == req_in_tag);
      const bool wm = way_val && (m.req_way_en == req_in_way);
      if (im) idx_m |= (1u << i);
      if (tm) tag_m |= (1u << i);
      if (wm) way_m |= (1u << i);

      if (im && in.io_req_is_probe_0 && !mshr_probe_rdy(m)) probe_ok = false;

      // mshrs.scala:295 meta_read
      const uint8_t prober_idx = (uint8_t)((in.io_prober_state_bits >> kBlockOffBits) & ((1u << kIdxBits) - 1u));
      const bool mr_v = (m.state == s_meta_read) &&
                        (!in.io_prober_state_valid || !m.grantack_valid || (prober_idx != m_idx));
      if (mr_v) mr_valid_mask |= (1u << i);

      // BranchKillableQueue (rpq) combinational deq
      const auto& rc = q.rpq_ctrl[i];
      const bool rpq_empty = (rc.enq_ptr == rc.deq_ptr) && !rc.maybe_full;
      if (rpq_empty) rpq_emp_mask |= (1u << i);
      const unsigned rpq_slot = i * kNRPQ + rc.deq_ptr;
      const auto& deq_uop = q.rpq_uops[rpq_slot];
      const bool deq_entry_valid = ((rc.valids >> rc.deq_ptr) & 1u) != 0;
      const bool killed_br = (in.io_brupdate_b1_mispredict_mask & deq_uop.br_mask) != 0;
      const bool killed_fl = in.io_exception && deq_uop.uses_ldq;
      const bool rpq_deq_v = !rpq_empty && deq_entry_valid && !killed_br && !killed_fl;
      if (rpq_deq_v) rpq_deq_val_mask |= (1u << i);

      const bool dl = is_drain_load(deq_uop.mem_cmd);
      if (dl) dl_mask |= (1u << i);

      if (m.state == s_drain_rpq && rpq_deq_v) replay_val_mask |= (1u << i);

      if (m.state == s_drain_rpq_loads && rpq_deq_v && dl) {
        lb_rd_val_mask |= (1u << i);
        t.mshr_lb_read_offset[i] = (uint8_t)((q.rpq_ram[rpq_slot].addr >> kRowOffBits) & (kCacheDataBeats - 1u));
      } else if (m.state == s_commit_line) {
        lb_rd_val_mask |= (1u << i);
        t.mshr_lb_read_offset[i] = m.refill_ctr;
      }
    }

    t.idx_matches_mask = idx_m;
    t.tag_matches_mask = tag_m;
    t.idx_match_0 = (idx_m != 0);
    t.tag_match_0 = (idx_m & tag_m) != 0;
    const bool way_match_0 = (idx_m & way_m) != 0;

    out.io_block_hit_0 = (t.idx_match_0 && t.tag_match_0) ? 1 : 0;
    out.io_secondary_miss_0 = (t.idx_match_0 && way_match_0 && !t.tag_match_0) ? 1 : 0;
    out.io_probe_rdy = probe_ok ? 1 : 0;

    t.mshr_meta_read_valid_mask = mr_valid_mask;
    const unsigned mr_w = mr_valid_mask ? chisel::PriorityEncoder<kNMSHRs>(mr_valid_mask) : (kNMSHRs - 1);
    const auto& mr_m = q.mshrs[mr_w];
    out.io_meta_read_valid = mr_valid_mask != 0 ? 1 : 0;
    out.io_meta_read_bits_idx = (uint8_t)((mr_m.req_addr >> kBlockOffBits) & ((1u << kIdxBits) - 1u));
    out.io_meta_read_bits_way_en = mr_m.req_way_en;
    out.io_meta_read_bits_tag = (uint32_t)((mr_m.req_addr >> kUntagBits) & 0xFFFFFULL);

    t.rpq_deq_valid_mask = rpq_deq_val_mask;
    t.rpq_empty_mask = rpq_emp_mask;
    t.drain_load_mask = dl_mask;
    t.mshr_replay_valid_mask = replay_val_mask;
    t.mshr_lb_read_valid_mask = lb_rd_val_mask;

    // mshrs.scala:383 replay_arb + SDQ combinational read
    const unsigned rep_w = replay_val_mask ? chisel::PriorityEncoder<kNMSHRs>(replay_val_mask) : (kNMSHRs - 1);
    t.replay_winner = (uint8_t)rep_w;
    t.replay_valid = (replay_val_mask != 0);

    const unsigned rep_slot = rep_w * kNRPQ + q.rpq_ctrl[rep_w].deq_ptr;
    boom::MicroOp rep_uop = q.rpq_uops[rep_slot];
    rep_uop.br_mask &= (uint16_t)(~in.io_brupdate_b1_resolve_mask & kBrMaskMask);
    const auto& rep_ram = q.rpq_ram[rep_slot];
    t.replay_uop_mem_cmd = rep_uop.mem_cmd;
    t.replay_sdq_id = rep_ram.sdq_id;

    out.io_replay_valid = t.replay_valid ? 1 : 0;
    BoomMSHRFile_io::store_io_replay_bits_uop(out, rep_uop);
    out.io_replay_bits_addr = (q.mshrs[rep_w].req_addr & ~((uint64_t)kBlockBytes - 1ULL)) |
                              (rep_ram.addr & ((uint64_t)kBlockBytes - 1ULL));
    out.io_replay_bits_is_hella = rep_ram.is_hella;
    out.io_replay_bits_way_en = q.mshrs[rep_w].req_way_en;
    out.io_replay_bits_data = (rep_ram.sdq_id < kNSDQ) ? q.sdq[rep_ram.sdq_id] : 0ULL;

    // mshrs.scala:427 respq combinational deq valid & br_mask
    const bool rq_empty = (q.respq_ctrl.enq_ptr == q.respq_ctrl.deq_ptr) && !q.respq_ctrl.maybe_full;
    const auto& rq_uop = q.respq_uops[q.respq_ctrl.deq_ptr];
    const bool rq_entry_val = ((q.respq_ctrl.valids >> q.respq_ctrl.deq_ptr) & 1u) != 0;
    const bool rq_killed = ((in.io_brupdate_b1_mispredict_mask & rq_uop.br_mask) != 0) ||
                           (in.io_exception && rq_uop.uses_ldq);
    t.respq_empty = rq_empty;
    t.respq_deq_valid = !rq_empty && rq_entry_val && !rq_killed;
    out.io_resp_valid = t.respq_deq_valid ? 1 : 0;
    out.io_resp_bits_uop_br_mask = (uint16_t)(rq_uop.br_mask & (~in.io_brupdate_b1_resolve_mask) & kBrMaskMask);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 6 outputs:
    //   io_mem_grant_ready io_refill_bits_addr io_refill_bits_data io_refill_bits_way_en io_refill_valid
    //   io_req_0_ready
    //   inputs that become readable at this phase (3):
    //     io_mem_grant_valid io_meta_read_ready io_req_0_valid
    // mshrs.scala:322,400 cacheable, sdq_rdy, pri_rdy, sec_rdy, req_0_ready
    const bool cacheable = is_cacheable(in.io_req_0_bits_addr);
    const bool sdq_rdy = (q.sdq_val != ((1u << kNSDQ) - 1u));
    const unsigned alloc_idx = q.mshr_alloc_idx_REG % kNMSHRs;
    const bool pri_rdy = ((t.mshr_pri_rdy_mask >> alloc_idx) & 1u) != 0;
    t.cacheable = cacheable;
    t.sdq_rdy = sdq_rdy;
    t.pri_rdy = pri_rdy;

    uint8_t sec_rdy_m = 0, sec_val_m = 0;
    bool sec_rdy_any = false;
    for (unsigned i = 0; i < kNMSHRs; ++i) {
      const bool sr = mshr_sec_rdy(q.mshrs[i], q.rpq_ctrl[i], in.io_req_0_bits_uop_mem_cmd, in.io_req_is_probe_0);
      const bool sv = in.io_req_0_valid && sdq_rdy && t.tag_match_0 && (((t.idx_matches_mask >> i) & 1u) != 0) && cacheable;
      if (sr) sec_rdy_m |= (1u << i);
      if (sv) sec_val_m |= (1u << i);
      if (sr && sv) sec_rdy_any = true;
    }
    t.mshr_sec_rdy_mask = sec_rdy_m;
    t.mshr_sec_val_mask = sec_val_m;

    const bool mmio_rdy = (q.io_state == io_s_idle);
    t.req_0_ready = cacheable ? (sdq_rdy && (t.idx_match_0 ? (t.tag_match_0 && sec_rdy_any) : pri_rdy)) : mmio_rdy;
    out.io_req_0_ready = t.req_0_ready ? 1 : 0;

    // mshrs.scala:229,336 mem_grant_ready & line buffer write/read arbitration
    const bool grant_has_data = (in.io_mem_grant_bits_opcode & 1u) != 0;
    const uint16_t r_beats1 = grant_has_data
      ? (uint16_t)((~((0xFFFULL << in.io_mem_grant_bits_size) >> 3)) & 0x1FFULL)
      : 0;
    uint8_t lb_wr_val_m = 0;
    uint8_t grant_rdy_m = 0;
    for (unsigned i = 0; i < kNMSHRs; ++i) {
      const auto& m = q.mshrs[i];
      const bool my_grant = in.io_mem_grant_valid && (in.io_mem_grant_bits_source == i);
      const bool lb_wr_v = (m.state == s_refill_resp) && grant_has_data && my_grant;
      if (lb_wr_v) {
        lb_wr_val_m |= (1u << i);
        const uint16_t r_counter1 = (uint16_t)((m.r_counter - 1u) & 0x1FFu);
        t.mshr_lb_write_offset[i] = (uint8_t)((r_beats1 & ~r_counter1) & (kCacheDataBeats - 1u));
      }
      const bool lb_wr_rdy = (lb_wr_val_m & ((1u << i) - 1u)) == 0;
      if ((m.state == s_refill_resp) && (!grant_has_data || lb_wr_rdy)) {
        grant_rdy_m |= (1u << i);
      }
    }
    t.mshr_lb_write_valid_mask = lb_wr_val_m;
    t.mshr_grant_ready_mask = grant_rdy_m;

    const bool grant_is_mmio = (in.io_mem_grant_bits_source == (kNMSHRs + 1u));
    out.io_mem_grant_ready = (grant_is_mmio || ((in.io_mem_grant_bits_source < kNMSHRs) &&
                              (((grant_rdy_m >> in.io_mem_grant_bits_source) & 1u) != 0))) ? 1 : 0;

    // mshrs.scala:337 lb_read_arb & lb.read
    const bool lb_write_any = (lb_wr_val_m != 0);
    const bool lb_read_any = (t.mshr_lb_read_valid_mask != 0);
    uint8_t lb_rd_rdy_m = 0;
    for (unsigned i = 0; i < kNMSHRs; ++i) {
      const bool higher_rd = (t.mshr_lb_read_valid_mask & ((1u << i) - 1u)) != 0;
      if (!lb_write_any && !higher_rd) lb_rd_rdy_m |= (1u << i);
    }
    t.lb_read_ready_mask = lb_rd_rdy_m;

    const unsigned lb_rd_w = lb_read_any ? chisel::PriorityEncoder<kNMSHRs>(t.mshr_lb_read_valid_mask) : (kNMSHRs - 1);
    const uint8_t lb_rd_addr = (uint8_t)((lb_rd_w * kCacheDataBeats) | (t.mshr_lb_read_offset[lb_rd_w] & (kCacheDataBeats - 1u)));
    t.lb_read_data = (!lb_write_any && lb_read_any) ? q.lb[lb_rd_addr] : 0ULL;

    // mshrs.scala:318,384 refill_arb
    uint8_t ref_val_m = 0;
    for (unsigned i = 0; i < kNMSHRs; ++i) {
      if ((q.mshrs[i].state == s_commit_line) && (((t.mshr_lb_read_valid_mask >> i) & 1u) != 0) &&
          (((lb_rd_rdy_m >> i) & 1u) != 0)) {
        ref_val_m |= (1u << i);
      }
    }
    t.mshr_refill_valid_mask = ref_val_m;
    t.refill_valid = (ref_val_m != 0) ? 1 : 0;

    const unsigned ref_w = ref_val_m ? chisel::PriorityEncoder<kNMSHRs>(ref_val_m) : (kNMSHRs - 1);
    const auto& ref_m = q.mshrs[ref_w];
    out.io_refill_valid = t.refill_valid;
    out.io_refill_bits_way_en = ref_m.req_way_en;
    out.io_refill_bits_addr = (uint16_t)((((ref_m.req_addr >> kBlockOffBits) & ((1u << kIdxBits) - 1u)) << kBlockOffBits) |
                                         ((uint16_t)ref_m.refill_ctr << kRowOffBits));
    out.io_refill_bits_data = t.lb_read_data;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // Precompute handshakes across arbiters and queues
    const bool req_0_fire = in.io_req_0_valid && t.req_0_ready;
    const uint32_t sdq_alloc_id = chisel::PriorityEncoder<kNSDQ>(~q.sdq_val & ((1u << kNSDQ) - 1u));
    const bool pri_val = in.io_req_0_valid && t.sdq_rdy && t.cacheable && !t.idx_match_0;
    const unsigned alloc_idx = q.mshr_alloc_idx_REG % kNMSHRs;

    const uint8_t mw_winner = t.mshr_meta_write_valid_mask ? (uint8_t)chisel::PriorityEncoder<kNMSHRs>(t.mshr_meta_write_valid_mask) : (uint8_t)kNMSHRs;
    const uint8_t mr_winner = t.mshr_meta_read_valid_mask ? (uint8_t)chisel::PriorityEncoder<kNMSHRs>(t.mshr_meta_read_valid_mask) : (uint8_t)kNMSHRs;
    const uint8_t wb_winner = t.mshr_wb_req_valid_mask ? (uint8_t)chisel::PriorityEncoder<kNMSHRs>(t.mshr_wb_req_valid_mask) : (uint8_t)kNMSHRs;
    const uint8_t ref_winner = t.mshr_refill_valid_mask ? (uint8_t)chisel::PriorityEncoder<kNMSHRs>(t.mshr_refill_valid_mask) : (uint8_t)kNMSHRs;

    // 1. BoomMSHRFile top-level registers (sdq, lb, mshr_head, TLArbiters)
    const bool sdq_enq = req_0_fire && t.cacheable && is_write(in.io_req_0_bits_uop_mem_cmd);
    if (sdq_enq) {
      d.sdq.set((int)sdq_alloc_id, in.io_req_0_bits_data);
    }

    if (t.mshr_lb_write_valid_mask != 0) {
      const unsigned lb_wr_w = chisel::PriorityEncoder<kNMSHRs>(t.mshr_lb_write_valid_mask);
      const uint8_t lb_wr_addr = (uint8_t)((lb_wr_w * kCacheDataBeats) | (t.mshr_lb_write_offset[lb_wr_w] & (kCacheDataBeats - 1u)));
      d.lb.set(lb_wr_addr, in.io_mem_grant_bits_data);
    }

    if (in.reset) {
      d.sdq_val = 0;
      d.mshr_head = 0;
      d.beatsLeft = 0;
      d.acq_state_mask = 0;
      d.beatsLeft_1 = 0;
      d.fin_state_mask = 0;
    } else {
      const bool free_sdq = in.io_replay_ready && t.replay_valid && is_write(t.replay_uop_mem_cmd);
      if (t.replay_valid || sdq_enq) {
        const uint32_t clr_mask = free_sdq ? (1u << t.replay_sdq_id) : 0u;
        const uint32_t set_mask = sdq_enq ? (uint32_t)chisel::PriorityEncoderOH<kNSDQ>(~q.sdq_val & ((1u << kNSDQ) - 1u)) : 0u;
        d.sdq_val = ((q.sdq_val & ~clr_mask) | set_mask) & ((1u << kNSDQ) - 1u);
      }

      if (t.pri_rdy && pri_val) {
        d.mshr_head = wrap_inc_mshr(q.mshr_head);
      }

      const bool acq_fire = in.io_mem_acquire_ready && (t.acq_valid != 0);
      if (t.acq_idle && in.io_mem_acquire_ready) {
        const bool mmio_win = ((t.acq_winner_mask >> kNMSHRs) & 1u) != 0;
        if (mmio_win && ((t.mmio_access_opcode & 4u) == 0)) {
          d.beatsLeft = (uint16_t)((~((0xFFFULL << t.mmio_access_size) >> 3)) & 0x1FFULL);
        } else {
          d.beatsLeft = 0;
        }
      } else {
        d.beatsLeft = (uint16_t)((q.beatsLeft - (acq_fire ? 1u : 0u)) & 0x1FFu);
      }
      if (t.acq_idle) {
        d.acq_state_mask = t.acq_winner_mask;
      }

      const bool fin_fire = in.io_mem_finish_ready && (t.fin_valid != 0);
      d.beatsLeft_1 = ((!t.fin_idle || !in.io_mem_finish_ready) && (((q.beatsLeft_1 - (fin_fire ? 1u : 0u)) & 1u) != 0)) ? 1 : 0;
      if (t.fin_idle) {
        d.fin_state_mask = t.fin_winner_mask;
      }
    }

    // mshrs.scala:369 mshr_alloc_idx := RegNext(...) has no reset
    d.mshr_alloc_idx_REG = age_priority_encoder_mshr(t.mshr_pri_rdy_mask, q.mshr_head);

    // 2. Per-MSHR FSM + RPQ + resp_arb inputs
    uint8_t mshr_resp_valid_mask = 0;
    uint8_t mshr_resp_idx = 0;
    for (unsigned i = 0; i < kNMSHRs; ++i) {
      const auto& mq = q.mshrs[i];
      const auto& rcq = q.rpq_ctrl[i];
      const bool rpq_empty = ((t.rpq_empty_mask >> i) & 1u) != 0;
      const bool rpq_deq_valid = ((t.rpq_deq_valid_mask >> i) & 1u) != 0;
      const bool drain_load = ((t.drain_load_mask >> i) & 1u) != 0;
      const bool lb_rd_rdy = ((t.lb_read_ready_mask >> i) & 1u) != 0;
      const bool lb_rd_val = ((t.mshr_lb_read_valid_mask >> i) & 1u) != 0;

      const bool mshr_resp_v = (mq.state == s_drain_rpq_loads) && rpq_deq_valid && lb_rd_rdy && lb_rd_val && drain_load;
      if (mshr_resp_v) mshr_resp_valid_mask |= (1u << i);
    }

    const bool respq_full = (q.respq_ctrl.enq_ptr == q.respq_ctrl.deq_ptr) && q.respq_ctrl.maybe_full;
    const bool respq_enq_ready = !respq_full;
    const uint8_t io_resp_v = ((q.io_state == io_s_resp) && is_read(q.io_req_uop.mem_cmd)) ? 1u : 0u;
    const uint8_t resp_all_valids = mshr_resp_valid_mask | (uint8_t)(io_resp_v << kNMSHRs);
    const bool resp_arb_out_valid = (resp_all_valids != 0);
    const unsigned resp_winner = resp_arb_out_valid ? chisel::PriorityEncoder<kNMSHRs + kNIOMSHRs>(resp_all_valids) : 0;

    for (unsigned i = 0; i < kNMSHRs; ++i) {
      const auto& mq = q.mshrs[i];
      const auto& rcq = q.rpq_ctrl[i];
      const bool rpq_empty = ((t.rpq_empty_mask >> i) & 1u) != 0;
      const bool rpq_deq_valid = ((t.rpq_deq_valid_mask >> i) & 1u) != 0;
      const bool drain_load = ((t.drain_load_mask >> i) & 1u) != 0;
      const bool lb_rd_rdy = ((t.lb_read_ready_mask >> i) & 1u) != 0;
      const bool pri_rdy_i = ((t.mshr_pri_rdy_mask >> i) & 1u) != 0;
      const bool pri_val_i = (i == alloc_idx) && pri_val;
      const bool pri_fire_i = pri_val_i && pri_rdy_i;
      const bool sec_val_i = ((t.mshr_sec_val_mask >> i) & 1u) != 0;
      const bool sec_rdy_i = ((t.mshr_sec_rdy_mask >> i) & 1u) != 0;
      const bool sec_fire_i = sec_val_i && sec_rdy_i;
      const bool clear_prefetch_i = (in.io_clear_all && !in.io_req_0_valid) ||
                                    (in.io_req_0_valid && (((t.idx_matches_mask >> i) & 1u) != 0) && t.cacheable && !t.tag_match_0) ||
                                    (in.io_req_is_probe_0 && (((t.idx_matches_mask >> i) & 1u) != 0));

      const bool rpq_full = (rcq.enq_ptr == rcq.deq_ptr) && rcq.maybe_full;
      const bool rpq_enq_ready = !rpq_full;
      const bool rpq_enq_valid = (pri_fire_i || sec_fire_i) && !is_prefetch(in.io_req_0_bits_uop_mem_cmd);
      const bool rpq_enq_fire = rpq_enq_valid && rpq_enq_ready;

      const bool resp_in_ready_i = ((mshr_resp_valid_mask & ((1u << i) - 1u)) == 0) && respq_enq_ready;
      const bool replay_in_ready_i = ((t.mshr_replay_valid_mask & ((1u << i) - 1u)) == 0) && in.io_replay_ready;
      const bool rpq_deq_ready = (mq.state == s_drain_rpq_loads) ? (resp_in_ready_i && lb_rd_rdy && drain_load)
                               : (mq.state == s_drain_rpq) ? replay_in_ready_i
                               : false;
      const bool rpq_deq_fire = rpq_deq_ready && rpq_deq_valid;

      // Update RPQ (BranchKillableQueue, 16 entries)
      const bool rpq_deq_entry_valid = ((rcq.valids >> rcq.deq_ptr) & 1u) != 0;
      const bool rpq_do_enq = !rpq_full && rpq_enq_valid;
      const bool rpq_do_deq = (rpq_deq_ready || !rpq_deq_entry_valid) && !rpq_empty;
      const unsigned base = i * kNRPQ;

      uint16_t next_rpq_valids = rcq.valids;
      if (!in.reset) {
        LLMCPP_FOR_EACH_BIT(j, kNRPQ, rcq.valids) {
          const auto& u = q.rpq_uops[base + j];
          const bool killed = ((in.io_brupdate_b1_mispredict_mask & u.br_mask) != 0) ||
                              (in.io_exception && u.uses_ldq);
          if (killed) next_rpq_valids &= (uint16_t)~(1u << j);
          if (in.io_brupdate_b1_resolve_mask != 0 && (u.br_mask & in.io_brupdate_b1_resolve_mask) != 0) {
            d.rpq_uops.update(base + j, [&](auto& du) {
              du.br_mask &= (uint16_t)(~in.io_brupdate_b1_resolve_mask & kBrMaskMask);
            });
          }
        }
        if (rpq_do_deq) next_rpq_valids &= (uint16_t)~(1u << rcq.deq_ptr);
        if (rpq_do_enq) next_rpq_valids |= (uint16_t)(1u << rcq.enq_ptr);
      } else {
        next_rpq_valids = 0;
      }

      if (rpq_do_enq) {
        const unsigned eslot = base + rcq.enq_ptr;
        boom::MicroOp eu{};
        BoomMSHRFile_io::load_io_req_0_bits_uop(in, eu);
        eu.br_mask &= (uint16_t)(~in.io_brupdate_b1_resolve_mask & kBrMaskMask);
        d.rpq_uops.set(eslot, eu);
        RpqRamEntry er{};
        er.addr = in.io_req_0_bits_addr;
        er.is_hella = in.io_req_0_bits_is_hella;
        er.sdq_id = (uint8_t)sdq_alloc_id;
        d.rpq_ram.set(eslot, er);
      }

      if (in.reset) {
        d.rpq_ctrl.at(i) = BkQueueCtrl{};
      } else {
        d.rpq_ctrl.update(i, [&](auto& c) {
          c.valids = next_rpq_valids;
          if (rpq_do_enq) c.enq_ptr = (uint8_t)((rcq.enq_ptr + 1u) & (kNRPQ - 1u));
          if (rpq_do_deq) c.deq_ptr = (uint8_t)((rcq.deq_ptr + 1u) & (kNRPQ - 1u));
          if (rpq_do_enq != rpq_do_deq) c.maybe_full = rpq_do_enq ? 1 : 0;
        });
      }

      // Update MSHR state machine (mshrs.scala:147-340)
      const bool grant_my = in.io_mem_grant_valid && (in.io_mem_grant_bits_source == i);
      const bool grant_rdy = ((t.mshr_grant_ready_mask >> i) & 1u) != 0;
      const bool grant_fire = grant_my && grant_rdy;
      const bool grant_has_data = (in.io_mem_grant_bits_opcode & 1u) != 0;
      const uint16_t r_beats1 = grant_has_data
        ? (uint16_t)((~((0xFFFULL << in.io_mem_grant_bits_size) >> 3)) & 0x1FFULL)
        : 0;
      const uint16_t r_counter1 = (uint16_t)((mq.r_counter - 1u) & 0x1FFu);
      const bool refill_done = (mq.r_counter == 1 || r_beats1 == 0) && grant_fire;

      const bool meta_write_fire = in.io_meta_write_ready && (mw_winner == i);
      const bool meta_read_fire = in.io_meta_read_ready && (mr_winner == i);
      const bool wb_req_fire = in.io_wb_req_ready && (wb_winner == i);
      const bool refill_fire = in.io_refill_ready && (ref_winner == i);
      const bool acq_fire_i = in.io_mem_acquire_ready && (mq.state == s_refill_req) &&
                              (t.acq_idle ? (((t.acq_winner_mask >> i) & 1u) != 0) : (((q.acq_state_mask >> i) & 1u) != 0));
      const bool fin_fire_i = in.io_mem_finish_ready && (mq.state == s_mem_finish_1) && mq.grantack_valid &&
                              (t.fin_idle ? (((t.fin_winner_mask >> i) & 1u) != 0) : (((q.fin_state_mask >> i) & 1u) != 0));
      const bool replay_fire_i = in.io_replay_ready && t.replay_valid && (t.replay_winner == i);

      d.mshrs.update(i, [&](auto& md) {
        if (!in.reset) {
          if (meta_write_fire) md.meta_hazard = 1;
          else if (mq.meta_hazard != 0) md.meta_hazard = (uint8_t)((mq.meta_hazard + 1u) & 3u);

          if (grant_fire) {
            md.r_counter = (mq.r_counter == 0) ? r_beats1 : r_counter1;
          }
        } else {
          md.state = s_invalid;
          md.req_needs_wb = 0;
          md.new_coh_state = 0;
          md.r_counter = 0;
          md.meta_hazard = 0;
        }

        // Secondary miss merge (occurs outside reset in SV too, when sec_fire_i is true)
        const bool is_hit_again = coh_is_hit(in.io_req_0_bits_uop_mem_cmd, mq.new_coh_state) &&
                                  coh_is_hit(mq.req_uop_mem_cmd, mq.new_coh_state);
        if (sec_fire_i) {
          if (is_write(in.io_req_0_bits_uop_mem_cmd)) {
            md.req_uop_mem_cmd = in.io_req_0_bits_uop_mem_cmd;
          }
          if (!in.reset && is_hit_again) {
            const uint8_t dc_cmd = is_write(in.io_req_0_bits_uop_mem_cmd) ? in.io_req_0_bits_uop_mem_cmd : mq.req_uop_mem_cmd;
            md.new_coh_state = coh_on_access_next(dc_cmd, mq.new_coh_state);
          }
        }

        auto handle_pri = [&](uint8_t old_st) {
          md.grantack_valid = 0;
          md.refill_ctr = 0;
          md.req_uop_mem_cmd = in.io_req_0_bits_uop_mem_cmd;
          md.req_addr = in.io_req_0_bits_addr;
          md.req_old_meta_coh_state = in.io_req_0_bits_old_meta_coh_state;
          md.req_old_meta_tag = in.io_req_0_bits_old_meta_tag;
          md.req_way_en = in.io_req_0_bits_way_en;
          if (!in.reset) {
            md.req_needs_wb = (in.io_req_0_bits_old_meta_coh_state == 3) ? 1 : 0;
            if (in.io_req_0_bits_tag_match) {
              if (coh_is_hit(in.io_req_0_bits_uop_mem_cmd, in.io_req_0_bits_old_meta_coh_state)) {
                md.new_coh_state = coh_on_access_next(in.io_req_0_bits_uop_mem_cmd, in.io_req_0_bits_old_meta_coh_state);
                md.state = s_drain_rpq;
              } else {
                md.new_coh_state = in.io_req_0_bits_old_meta_coh_state;
                md.state = s_refill_req;
              }
            } else {
              md.new_coh_state = 0;
              md.state = s_refill_req;
            }
          } else {
            (void)old_st;
          }
        };

        if (mq.state == s_invalid) {
          md.grant_had_data = 0;
          if (pri_fire_i) {
            handle_pri(s_invalid);
          }
        } else if (mq.state == s_refill_req) {
          if (!in.reset && acq_fire_i) md.state = s_refill_resp;
        } else if (mq.state == s_refill_resp) {
          if (grant_fire) md.grant_had_data = grant_has_data ? 1 : 0;
          if (refill_done) {
            const uint8_t opc = in.io_mem_grant_bits_opcode;
            md.grantack_valid = ((opc & 4u) != 0 && (opc & 2u) == 0) ? 1 : 0;
            md.grantack_bits_sink = in.io_mem_grant_bits_sink;
            md.commit_line = 0;
            if (!in.reset) {
              md.state = mq.grant_had_data ? s_drain_rpq_loads : s_drain_rpq;
              md.new_coh_state = coh_on_grant(mq.req_uop_mem_cmd, in.io_mem_grant_bits_param);
            }
          }
        } else if (mq.state == s_drain_rpq_loads) {
          if (rpq_deq_fire) {
            md.commit_line = 1;
          } else if (rpq_empty && !mq.commit_line) {
            if (!rpq_enq_fire) {
              if (!in.reset) md.state = s_mem_finish_1;
              md.finish_to_prefetch = boom_cfg::kEnablePrefetching ? 1 : 0;
            }
          } else if (rpq_empty || (rpq_deq_valid && !drain_load)) {
            if (!in.reset) md.state = s_meta_read;
          }
        } else if (mq.state == s_meta_read) {
          if (!in.reset && meta_read_fire) md.state = s_meta_resp_1;
        } else if (mq.state == s_meta_resp_1) {
          if (!in.reset) md.state = s_meta_resp_2;
        } else if (mq.state == s_meta_resp_2) {
          if (!in.reset) {
            if (!in.io_meta_resp_valid) md.state = s_meta_read;
            else md.state = (in.io_meta_resp_bits_coh_state == 3) ? s_meta_clear : s_commit_line;
          }
        } else if (mq.state == s_meta_clear) {
          if (!in.reset && meta_write_fire) md.state = s_wb_req;
        } else if (mq.state == s_wb_req) {
          if (!in.reset && wb_req_fire) md.state = s_wb_resp;
        } else if (mq.state == s_wb_resp) {
          if (!in.reset && in.io_wb_resp) md.state = s_commit_line;
        } else if (mq.state == s_commit_line) {
          if (refill_fire) {
            md.refill_ctr = (uint8_t)((mq.refill_ctr + 1u) & (kCacheDataBeats - 1u));
            if (!in.reset && mq.refill_ctr == (kCacheDataBeats - 1u)) md.state = s_drain_rpq;
          }
        } else if (mq.state == s_drain_rpq) {
          if (!in.reset) {
            const auto& dq_uop = q.rpq_uops[base + rcq.deq_ptr];
            if (replay_fire_i && is_write(dq_uop.mem_cmd)) {
              md.new_coh_state = coh_on_access_next(dq_uop.mem_cmd, mq.new_coh_state);
            }
            if (rpq_empty && !rpq_enq_valid) md.state = s_meta_write_req;
          }
        } else if (mq.state == s_meta_write_req) {
          if (meta_write_fire) {
            if (!in.reset) md.state = s_mem_finish_1;
            md.finish_to_prefetch = 0;
          }
        } else if (mq.state == s_mem_finish_1) {
          if (fin_fire_i || !mq.grantack_valid) {
            md.grantack_valid = 0;
            if (!in.reset) md.state = s_mem_finish_2;
          }
        } else if (mq.state == s_mem_finish_2) {
          if (!in.reset) md.state = mq.finish_to_prefetch ? s_prefetch : s_invalid;
        } else if (mq.state == s_prefetch) {
          if ((sec_val_i && !sec_rdy_i) || clear_prefetch_i) {
            if (!in.reset) md.state = s_invalid;
          } else if (sec_fire_i) {
            if (!in.reset) {
              if (coh_is_hit(in.io_req_0_bits_uop_mem_cmd, mq.new_coh_state)) {
                md.new_coh_state = coh_on_access_next(in.io_req_0_bits_uop_mem_cmd, mq.new_coh_state);
                md.state = s_meta_read;
              } else {
                md.new_coh_state = 0;
                md.state = s_refill_req;
              }
            }
          } else if (pri_fire_i) {
            md.grant_had_data = 0;
            handle_pri(s_prefetch);
          }
        }
      });
    }

    // 3. BoomIOMSHR state machine (mshrs.scala:463-482)
    const bool mmio_req_fire = (q.io_state == io_s_idle) && (in.io_req_0_valid && !t.cacheable);
    const bool mmio_acq_fire = in.io_mem_acquire_ready && (q.io_state == io_s_mem_access) &&
                               (t.acq_idle ? (((t.acq_winner_mask >> kNMSHRs) & 1u) != 0) : (((q.acq_state_mask >> kNMSHRs) & 1u) != 0));
    const bool mmio_ack_valid = in.io_mem_grant_valid && (in.io_mem_grant_bits_source == (kNMSHRs + 1u));
    const bool mmio_resp_in_ready = (mshr_resp_valid_mask == 0) && respq_enq_ready;
    const bool mmio_send_resp = is_read(q.io_req_uop.mem_cmd);

    if (mmio_req_fire) {
      BoomMSHRFile_io::load_io_req_0_bits_uop(in, d.io_req_uop);
      d.io_req_addr = in.io_req_0_bits_addr;
      d.io_req_data = in.io_req_0_bits_data;
      d.io_req_is_hella = in.io_req_0_bits_is_hella;
    }
    if (q.io_state == io_s_mem_ack && mmio_ack_valid && mmio_send_resp) {
      d.io_grant_word = in.io_mem_grant_bits_data;
    }
    if (in.reset) {
      d.io_state = io_s_idle;
    } else if (q.io_state == io_s_resp && (!mmio_send_resp || mmio_resp_in_ready)) {
      d.io_state = io_s_idle;
    } else if (q.io_state == io_s_mem_ack && mmio_ack_valid) {
      d.io_state = io_s_resp;
    } else if (mmio_acq_fire) {
      d.io_state = io_s_mem_ack;
    } else if (mmio_req_fire) {
      d.io_state = io_s_mem_access;
    }

    // 4. Response BranchKillableQueue (4 entries)
    const bool rq_deq_entry_val = ((q.respq_ctrl.valids >> q.respq_ctrl.deq_ptr) & 1u) != 0;
    const bool rq_do_enq = !respq_full && resp_arb_out_valid;
    const bool rq_do_deq = (in.io_resp_ready || !rq_deq_entry_val) && !t.respq_empty;

    uint16_t next_rq_valids = q.respq_ctrl.valids;
    if (!in.reset) {
      LLMCPP_FOR_EACH_BIT(j, kNRespQ, q.respq_ctrl.valids) {
        const auto& u = q.respq_uops[j];
        const bool killed = ((in.io_brupdate_b1_mispredict_mask & u.br_mask) != 0) ||
                            (in.io_exception && u.uses_ldq);
        if (killed) next_rq_valids &= (uint16_t)~(1u << j);
        if (in.io_brupdate_b1_resolve_mask != 0 && (u.br_mask & in.io_brupdate_b1_resolve_mask) != 0) {
          d.respq_uops.update(j, [&](auto& du) {
            du.br_mask &= (uint16_t)(~in.io_brupdate_b1_resolve_mask & kBrMaskMask);
          });
        }
      }
      if (rq_do_deq) next_rq_valids &= (uint16_t)~(1u << q.respq_ctrl.deq_ptr);
      if (rq_do_enq) next_rq_valids |= (uint16_t)(1u << q.respq_ctrl.enq_ptr);
    } else {
      next_rq_valids = 0;
    }

    if (rq_do_enq) {
      RespqUopEntry ru{};
      RespqRamEntry rr{};
      if (resp_winner < kNMSHRs) {
        const unsigned mslot = resp_winner * kNRPQ + q.rpq_ctrl[resp_winner].deq_ptr;
        const auto& u = q.rpq_uops[mslot];
        const auto& rm = q.rpq_ram[mslot];
        ru.br_mask = (uint16_t)(u.br_mask & ~in.io_brupdate_b1_resolve_mask & kBrMaskMask);
        ru.ldq_idx = u.ldq_idx;
        ru.stq_idx = u.stq_idx;
        ru.is_amo = u.is_amo;
        ru.uses_ldq = u.uses_ldq;
        ru.uses_stq = u.uses_stq;
        const uint64_t rp_addr = (q.mshrs[resp_winner].req_addr & ~((uint64_t)kBlockBytes - 1ULL)) |
                                 (rm.addr & ((uint64_t)kBlockBytes - 1ULL));
        rr.data = load_gen(u.mem_size, u.mem_signed != 0, rp_addr, t.lb_read_data);
        rr.is_hella = rm.is_hella;
      } else {
        const auto& u = q.io_req_uop;
        ru.br_mask = (uint16_t)(u.br_mask & ~in.io_brupdate_b1_resolve_mask & kBrMaskMask);
        ru.ldq_idx = u.ldq_idx;
        ru.stq_idx = u.stq_idx;
        ru.is_amo = u.is_amo;
        ru.uses_ldq = u.uses_ldq;
        ru.uses_stq = u.uses_stq;
        rr.data = load_gen(u.mem_size, u.mem_signed != 0, q.io_req_addr, q.io_grant_word);
        rr.is_hella = q.io_req_is_hella;
      }
      ru.br_mask &= (uint16_t)(~in.io_brupdate_b1_resolve_mask & kBrMaskMask);
      d.respq_uops.set(q.respq_ctrl.enq_ptr, ru);
      d.respq_ram.set(q.respq_ctrl.enq_ptr, rr);
    }

    if (in.reset) {
      d.respq_ctrl = BkQueueCtrl{};
    } else {
      d.respq_ctrl.valids = next_rq_valids;
      if (rq_do_enq) d.respq_ctrl.enq_ptr = (uint8_t)((q.respq_ctrl.enq_ptr + 1u) & (kNRespQ - 1u));
      if (rq_do_deq) d.respq_ctrl.deq_ptr = (uint8_t)((q.respq_ctrl.deq_ptr + 1u) & (kNRespQ - 1u));
      if (rq_do_enq != rq_do_deq) d.respq_ctrl.maybe_full = rq_do_enq ? 1 : 0;
    }

    (void)mshr_resp_idx;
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
