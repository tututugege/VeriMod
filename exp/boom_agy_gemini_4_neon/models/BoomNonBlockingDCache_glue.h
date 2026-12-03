// BoomNonBlockingDCache_glue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module BoomNonBlockingDCache__glue (the module BoomNonBlockingDCache with its child units cut out; their ports are the child__port fields), cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/BoomNonBlockingDCache_glue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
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
      static constexpr int kNSets = boom_cfg::kNSets;
      static constexpr int kNWays = boom_cfg::kNWays;
      static constexpr int kBlockBytes = 64;
      static constexpr int kRowBytes = boom_cfg::kRowBits / 8;
      static constexpr int kRefillCycles = kBlockBytes / kRowBytes;
      static constexpr int kDataArrayDepth = kNSets * kRefillCycles;

      struct MetaSet { uint32_t e[kNWays]{}; };
      struct DataRow { uint64_t way[kNWays]{}; };

      // L1MetadataArray + tag_array_64x88 (HellaCache.scala:L1MetadataArray)
      uint8_t meta_rst_cnt{};
      llmcpp::DArr<MetaSet, kNSets> tag_array{};
      uint8_t tag_raddr_d0{};
      uint8_t tag_ren_d0{};
      uint8_t tag_rmode_d0{};

      // BoomDuplicatedDataArray + 4x array_512x64 (dcache.scala:BoomDuplicatedDataArray)
      llmcpp::DArr<DataRow, kDataArrayDepth> data_array{};
      uint8_t data_r0_en_d0{};
      uint16_t data_r0_addr_d0{};
      DataRow data_resp_reg{};

      // BoomWritebackUnit (dcache.scala:BoomWritebackUnit)
      uint32_t wb_req_tag{};
      uint8_t wb_req_idx{};
      uint8_t wb_req_param{};
      uint8_t wb_req_way_en{};
      uint8_t wb_req_voluntary{};
      uint8_t wb_state{};
      uint8_t wb_r1_data_req_fired{};
      uint8_t wb_r2_data_req_fired{};
      uint8_t wb_r1_data_req_cnt{};
      uint8_t wb_r2_data_req_cnt{};
      uint8_t wb_data_req_cnt{};
      llmcpp::DArr<uint64_t, kRefillCycles> wb_buffer{};
      uint8_t wb_acked{};

      // BoomProbeUnit (dcache.scala:BoomProbeUnit)
      uint8_t pr_state{};
      uint8_t pr_req_param{};
      uint8_t pr_req_size{};
      uint8_t pr_req_source{};
      uint32_t pr_req_address{};
      uint8_t pr_way_en{};
      uint8_t pr_old_coh{};

      // MaxPeriodFibonacciLFSR (RandomReplacement)
      uint16_t lfsr_state{};

      // S1 pipeline registers (dcache.scala:BoomNonBlockingDCacheModule)
      boom::MicroOp s1_req_uop{};
      uint64_t s1_req_addr{};
      uint64_t s1_req_data{};
      uint8_t s1_req_is_hella{};
      uint8_t s1_valid{};
      uint8_t s1_send_resp_or_nack{};
      uint8_t s1_type{};
      uint8_t s1_mshr_meta_read_way_en{};
      uint8_t s1_replay_way_en{};
      uint8_t s1_wb_way_en{};

      // S2 pipeline registers
      boom::MicroOp s2_req_uop{};
      uint64_t s2_req_addr{};
      uint64_t s2_req_data{};
      uint8_t s2_req_is_hella{};
      uint8_t s2_valid{};
      uint8_t s2_type{};
      uint8_t s2_tag_match_way{};
      MetaSet s2_meta_resp{};
      uint8_t s2_wb_idx_matches{};
      uint8_t s2_nack_hit{};
      uint8_t s2_send_resp_or_nack{};
      uint8_t s2_replaced_way{};

      // LR/SC reservation state
      uint8_t lrsc_count{};
      uint64_t lrsc_addr{};

      // S3/S4/S5 store/AMO bypass & writeback pipeline
      uint64_t s3_req_addr{};
      uint64_t s3_req_data{};
      uint8_t s3_valid{};
      uint8_t s3_way{};
      uint64_t s4_req_addr{};
      uint64_t s4_req_data{};
      uint8_t s4_valid{};
      uint64_t s5_req_addr{};
      uint64_t s5_req_data{};
      uint8_t s5_valid{};

      // TLArbiter.lowest (Channel C) and edge.done perf counters
      uint16_t beatsLeft{};
      uint8_t c_state_0{};
      uint8_t c_state_1{};
      uint16_t perf_release_cnt{};
      uint16_t perf_acquire_cnt{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // Computed in ph_state
      uint32_t wb_r_address{};
      uint16_t wb_data_req_addr{};
      uint64_t wb_release_data{};
      uint8_t wb_req_ready{};
      uint8_t wb_data_req_valid{};
      uint8_t wb_resp{};
      uint8_t wb_idx_valid{};
      uint8_t wb_lsu_release_valid{};
      uint8_t wb_release_valid{};
      uint8_t wb_release_opcode{};

      uint32_t pr_req_tag{};
      uint8_t pr_req_idx{};
      uint8_t pr_req_ready{};
      uint8_t pr_meta_read_valid{};
      uint8_t pr_meta_write_valid{};
      uint8_t pr_wb_req_valid{};
      uint8_t pr_lsu_release_valid{};
      uint8_t pr_rep_valid{};
      uint8_t pr_mshr_wb_rdy{};
      uint8_t pr_is_dirty{};
      uint8_t pr_report_param{};
      uint8_t pr_new_coh{};

      uint8_t lrsc_valid{};
      uint8_t meta_rst{};
      uint8_t meta_write_ready{};

      uint8_t c_idle{};
      uint8_t c_winner_1{};
      uint8_t c_mux0{};
      uint8_t c_mux1{};
      uint8_t c_valid{};
      uint8_t c_opcode{};
      uint8_t c_size{};
      uint16_t c_beats1{};

      uint64_t s2_data_muxed{};
      uint64_t s2_data_word{};
      uint64_t s2_cache_resp_data{};
      uint8_t s2_tag_match{};
      uint8_t s2_hit_state{};
      uint8_t s2_lr{};
      uint8_t s2_sc{};
      uint8_t s2_lrsc_addr_match{};
      uint8_t s2_sc_fail{};
      uint8_t s2_cmd_is_write{};
      uint8_t s2_cmd_is_read{};
      uint8_t s2_cmd_is_prefetch{};
      uint8_t s2_has_perm_and_match{};
      uint8_t s2_hit_no_block{};

      // Computed in ph_0
      uint8_t c_fire{};
      uint8_t meta_wen{};
      uint8_t meta_read_ready{};
      uint8_t s2_killed{};
      uint16_t a_beats1{};

      // Computed in ph_1
      uint8_t a_fire{};
      uint8_t meta_r_in1_rdy{};
      uint8_t meta_r_in2_rdy{};
      uint8_t meta_r_in3_rdy{};
      uint8_t data_r_in1_rdy{};
      uint8_t lsu_req_ready{};
      uint8_t d_is_wb{};
      uint8_t s2_hit{};
      uint8_t s2_nack_victim{};
      uint8_t s2_nack_wb{};
      uint8_t mshrs_req_valid{};

      // Computed in ph_2
      uint8_t d_ready{};
      uint8_t replace{};
      uint8_t s2_nack{};
      uint8_t s2_send_resp{};
      uint8_t s2_send_nack{};
      uint8_t s2_store_failed{};
      uint8_t cache_resp_valid{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models BoomNonBlockingDCacheModule (dcache.scala) with BoomWritebackUnit, BoomProbeUnit,
    // L1MetadataArray, BoomDuplicatedDataArray, MaxPeriodFibonacciLFSR, AMOALU, and TileLink arbiters
    // (BoomMSHRFile is cut out as child unit mshrs).
    //   ph_state: wb/prober/meta/TL-C/nack/mshr_req state outputs and S2 data/LR-SC/loadgen precompute.
    //   ph_0:     lsu_ordered, perf_release, meta read readiness (mshrs.replay.ready), mshr req br_mask.
    //   ph_1:     perf_acquire, meta/data read arbiters (lsu_req_ready, mshrs.meta_read.ready), TL-D grant, mshr req valid.
    //   ph_2:     TL-D ready, S2 nack/resp resolution, LSU resp/nack mux with uncached MSHR resp.
    //   ph_next:  S0->S1->S2->S3->S4->S5 pipelines, LR/SC, LFSR, TL-C arbiter/perf, meta & data SRAMs, wb & prober FSMs.

    static constexpr int kNSets = boom_cfg::kNSets;
    static constexpr int kNWays = boom_cfg::kNWays;
    static constexpr int kNMSHRs = boom_cfg::kNMSHRs;
    static constexpr int kBlockBytes = 64;
    static constexpr int kWordBytes = 8;
    static constexpr int kRowBytes = boom_cfg::kRowBits / 8;
    static constexpr int kRefillCycles = kBlockBytes / kRowBytes;
    static constexpr int kIdxBits = chisel::log2ceil(kNSets);
    static constexpr int kWayBits = chisel::log2ceil(kNWays);
    static constexpr int kWordOffBits = chisel::log2ceil(kWordBytes);
    static constexpr int kBlockOffBits = chisel::log2ceil(kBlockBytes);
    static constexpr int kUntagBits = kBlockOffBits + kIdxBits;
    static constexpr int kTagBits = 32 - kUntagBits;
    static constexpr uint32_t kIdxMask = uint32_t(chisel::low_mask(kIdxBits));
    static constexpr uint32_t kTagMask = uint32_t(chisel::low_mask(kTagBits));
    static constexpr uint8_t kWayMask = uint8_t(chisel::low_mask(kNWays));
    static constexpr uint16_t kBrMaskMask = uint16_t(chisel::low_mask(boom_cfg::kMaxBrCount));
    static constexpr uint8_t kLrscCycles = 80;
    static constexpr uint8_t kLrscBackoff = 3;

    // Request source tags (dcache.scala:354)
    static constexpr uint8_t kTypeReplay = 0;
    static constexpr uint8_t kTypeProbe = 1;
    static constexpr uint8_t kTypeWb = 2;
    static constexpr uint8_t kTypeMshrMetaRead = 3;
    static constexpr uint8_t kTypeLsu = 4;
    static constexpr uint8_t kTypePrefetch = 5;

    // BoomWritebackUnit states (dcache.scala:37)
    static constexpr uint8_t kWbInvalid = 0;
    static constexpr uint8_t kWbFillBuffer = 1;
    static constexpr uint8_t kWbLsuRelease = 2;
    static constexpr uint8_t kWbActive = 3;
    static constexpr uint8_t kWbGrant = 4;

    // BoomProbeUnit states (dcache.scala:145)
    static constexpr uint8_t kPrInvalid = 0;
    static constexpr uint8_t kPrMetaRead = 1;
    static constexpr uint8_t kPrMetaResp = 2;
    static constexpr uint8_t kPrMshrReq = 3;
    static constexpr uint8_t kPrMshrResp = 4;
    static constexpr uint8_t kPrLsuRelease = 5;
    static constexpr uint8_t kPrRelease = 6;
    static constexpr uint8_t kPrWbReq = 7;
    static constexpr uint8_t kPrWbResp = 8;
    static constexpr uint8_t kPrMetaWrite = 9;
    static constexpr uint8_t kPrMetaWriteResp = 10;

    // Rocket MemoryOpConstants
    static constexpr uint8_t kCmdPfr = 0x02;
    static constexpr uint8_t kCmdPfw = 0x03;
    static constexpr uint8_t kCmdFlushAll = 0x05;
    static constexpr uint8_t kCmdXlr = 0x06;
    static constexpr uint8_t kCmdXsc = 0x07;
    static constexpr uint8_t kCmdAmoAdd = 0x08;
    static constexpr uint8_t kCmdAmoXor = 0x09;
    static constexpr uint8_t kCmdAmoOr = 0x0A;
    static constexpr uint8_t kCmdAmoAnd = 0x0B;
    static constexpr uint8_t kCmdAmoMin = 0x0C;
    static constexpr uint8_t kCmdAmoMax = 0x0D;
    static constexpr uint8_t kCmdAmoMinU = 0x0E;
    static constexpr uint8_t kCmdAmoMaxU = 0x0F;

    LLMCPP_HELPER bool is_write_cmd(uint8_t cmd) {
      // M_XWR(1), M_XA_SWAP(4), M_XSC(7), M_XA_*(8..15), M_PWR(17)
      return cmd < 32 && ((0x2FF92u >> cmd) & 1u);
    }

    LLMCPP_HELPER bool is_read_cmd(uint8_t cmd) {
      // M_XRD(0), M_XA_SWAP(4), M_XLR(6), M_XSC(7), M_XA_*(8..15), M_HLVX(16)
      return cmd < 32 && ((0x1FFD1u >> cmd) & 1u);
    }

    LLMCPP_HELPER bool is_prefetch_cmd(uint8_t cmd) {
      return cmd == kCmdPfr || cmd == kCmdPfw;
    }

    // ClientMetadata.onProbe(req.param) (dcache.scala:159)
    struct ProbeResult { uint8_t is_dirty; uint8_t report_param; uint8_t new_coh; };
    LLMCPP_HELPER ProbeResult client_on_probe(uint8_t param, uint8_t coh) {
      // TileLink report params: TtoB=0, TtoN=1, BtoN=2, TtoT=3, BtoB=4, NtoN=5
      static constexpr uint8_t kReport[16] = {
        5, 4, 3, 3,  // toT (0): N, B, T, D
        5, 4, 0, 0,  // toB (1): N, B, T, D
        5, 2, 1, 1,  // toN (2): N, B, T, D
        0, 0, 0, 0   // unused (3)
      };
      static constexpr uint8_t kNewCoh[16] = {
        0, 1, 2, 2,  // toT (0)
        0, 1, 1, 1,  // toB (1)
        0, 0, 0, 0,  // toN (2)
        0, 0, 0, 0   // unused (3)
      };
      const unsigned idx = ((param & 3u) << 2) | (coh & 3u);
      const uint8_t dirty = (coh == 3u && param <= 2u) ? 1u : 0u;
      return {dirty, kReport[idx], kNewCoh[idx]};
    }

    // StoreGen(size, addr, 0, 8).mask (AMOALU.scala:17)
    LLMCPP_HELPER uint8_t store_gen_mask(uint8_t size, uint64_t addr) {
      const uint8_t m1 = uint8_t((((addr & 1u) || (size >= 1u)) ? 2u : 0u) | ((addr & 1u) ? 0u : 1u));
      const uint8_t m2 = uint8_t((((chisel::bit(addr, 1) ? m1 : 0u) | ((size >= 2u) ? 3u : 0u)) << 2)
                               | (chisel::bit(addr, 1) ? 0u : m1));
      const uint8_t m3 = uint8_t((((chisel::bit(addr, 2) ? m2 : 0u) | ((size >= 3u) ? 15u : 0u)) << 4)
                               | (chisel::bit(addr, 2) ? 0u : m2));
      return m3;
    }

    // LoadGen(size, signed, addr, word, zero, 8).data (AMOALU.scala:38)
    LLMCPP_HELPER uint64_t load_gen_data(uint8_t size, bool is_signed, uint64_t addr, uint64_t word, bool zero) {
      const uint32_t z0 = chisel::bit(addr, 2) ? uint32_t(word >> 32) : uint32_t(word);
      const uint16_t z1 = chisel::bit(addr, 1) ? uint16_t(z0 >> 16) : uint16_t(z0);
      const uint8_t z2 = zero ? uint8_t(0) : (chisel::bit(addr, 0) ? uint8_t(z1 >> 8) : uint8_t(z1));
      if (size == 0u || zero) {
        return ((is_signed && (z2 & 0x80u)) ? 0xFFFFFFFFFFFFFF00ull : 0ull) | uint64_t(z2);
      }
      if (size == 1u) {
        return ((is_signed && (z1 & 0x8000u)) ? 0xFFFFFFFFFFFF0000ull : 0ull)
             | uint64_t(z1 & 0xFF00u) | uint64_t(z2);
      }
      const uint64_t top32 = (size == 2u)
          ? ((is_signed && (z0 & 0x80000000u)) ? 0xFFFFFFFF00000000ull : 0ull)
          : (word & 0xFFFFFFFF00000000ull);
      return top32 | uint64_t(z0 & 0xFFFF0000u) | uint64_t(z1 & 0xFF00u) | uint64_t(z2);
    }

    // AMOALU(64) (AMOALU.scala:55)
    LLMCPP_HELPER uint64_t amo_alu(uint8_t mask, uint8_t cmd, uint64_t lhs, uint64_t rhs) {
      const bool is_add = (cmd == kCmdAmoAdd);
      const bool is_and = (cmd == kCmdAmoOr || cmd == kCmdAmoAnd);
      const bool is_xor = (cmd == kCmdAmoXor || cmd == kCmdAmoOr);
      const bool is_min = (cmd == kCmdAmoMin || cmd == kCmdAmoMinU);
      const bool is_max = (cmd == kCmdAmoMax || cmd == kCmdAmoMaxU);
      const uint64_t adder_mask = chisel::bit(mask, 3) ? ~0ull : ~(1ull << 31);
      const uint64_t adder_out = (lhs & adder_mask) + (rhs & adder_mask);
      const bool is_unsigned = chisel::bit(cmd, 1);
      bool less;
      if (chisel::bit(mask, 4)) {
        less = is_unsigned ? (lhs < rhs) : (int64_t(lhs) < int64_t(rhs));
      } else {
        const uint32_t l32 = uint32_t(lhs), r32 = uint32_t(rhs);
        less = is_unsigned ? (l32 < r32) : (int32_t(l32) < int32_t(r32));
      }
      const uint64_t minmax = (less ? is_min : is_max) ? lhs : rhs;
      const uint64_t logic = (is_and ? (lhs & rhs) : 0ull) | (is_xor ? (lhs ^ rhs) : 0ull);
      const uint64_t out_unmasked = is_add ? adder_out : ((is_and || is_xor) ? logic : minmax);
      uint64_t wmask = 0;
      for (int i = 0; i < 8; i++) {
        if (chisel::bit(mask, i)) wmask |= 0xFFull << (i * 8);
      }
      return (wmask & out_unmasked) | (~wmask & lhs);
    }

    // One-hot muxes over nWays
    LLMCPP_HELPER uint8_t mux1h_meta_coh(uint8_t way_en, const Q::MetaSet& m) {
      uint8_t r = 0;
      for (int w = 0; w < kNWays; w++) {
        if (chisel::bit(way_en, w)) r |= uint8_t((m.e[w] >> kTagBits) & 3u);
      }
      return r;
    }

    LLMCPP_HELPER uint32_t mux1h_meta_tag(uint8_t way_en, const Q::MetaSet& m) {
      uint32_t r = 0;
      for (int w = 0; w < kNWays; w++) {
        if (chisel::bit(way_en, w)) r |= (m.e[w] & kTagMask);
      }
      return r;
    }

    LLMCPP_HELPER uint64_t mux1h_data(uint8_t way_en, const Q::DataRow& d) {
      uint64_t r = 0;
      for (int w = 0; w < kNWays; w++) {
        if (chisel::bit(way_en, w)) r |= d.way[w];
      }
      return r;
    }

    // TileLink beats1 decode for 64-bit beat width: ~((0xFFF << size) >> 3)[8:0]
    LLMCPP_HELPER uint16_t tl_beats1_decode(uint8_t size) {
      return uint16_t((~((0xFFFull << (size & 0xFu)) >> kWordOffBits)) & 0x1FFu);
    }

    // Store the 78 state-only uop fields of mshrs.io.req(0).bits.uop (br_mask is written in ph_0)
    LLMCPP_HELPER void store_mshrs_req_uop_state(Out_S& out, const boom::MicroOp& v) {
      out.mshrs__io_req_0_bits_uop_uopc = v.uopc;
      out.mshrs__io_req_0_bits_uop_inst = v.inst;
      out.mshrs__io_req_0_bits_uop_debug_inst = v.debug_inst;
      out.mshrs__io_req_0_bits_uop_is_rvc = v.is_rvc;
      out.mshrs__io_req_0_bits_uop_debug_pc = v.debug_pc;
      out.mshrs__io_req_0_bits_uop_iq_type = v.iq_type;
      out.mshrs__io_req_0_bits_uop_fu_code = v.fu_code;
      out.mshrs__io_req_0_bits_uop_ctrl_br_type = v.ctrl_br_type;
      out.mshrs__io_req_0_bits_uop_ctrl_op1_sel = v.ctrl_op1_sel;
      out.mshrs__io_req_0_bits_uop_ctrl_op2_sel = v.ctrl_op2_sel;
      out.mshrs__io_req_0_bits_uop_ctrl_imm_sel = v.ctrl_imm_sel;
      out.mshrs__io_req_0_bits_uop_ctrl_op_fcn = v.ctrl_op_fcn;
      out.mshrs__io_req_0_bits_uop_ctrl_fcn_dw = v.ctrl_fcn_dw;
      out.mshrs__io_req_0_bits_uop_ctrl_csr_cmd = v.ctrl_csr_cmd;
      out.mshrs__io_req_0_bits_uop_ctrl_is_load = v.ctrl_is_load;
      out.mshrs__io_req_0_bits_uop_ctrl_is_sta = v.ctrl_is_sta;
      out.mshrs__io_req_0_bits_uop_ctrl_is_std = v.ctrl_is_std;
      out.mshrs__io_req_0_bits_uop_iw_state = v.iw_state;
      out.mshrs__io_req_0_bits_uop_iw_p1_poisoned = v.iw_p1_poisoned;
      out.mshrs__io_req_0_bits_uop_iw_p2_poisoned = v.iw_p2_poisoned;
      out.mshrs__io_req_0_bits_uop_is_br = v.is_br;
      out.mshrs__io_req_0_bits_uop_is_jalr = v.is_jalr;
      out.mshrs__io_req_0_bits_uop_is_jal = v.is_jal;
      out.mshrs__io_req_0_bits_uop_is_sfb = v.is_sfb;
      out.mshrs__io_req_0_bits_uop_br_tag = v.br_tag;
      out.mshrs__io_req_0_bits_uop_ftq_idx = v.ftq_idx;
      out.mshrs__io_req_0_bits_uop_edge_inst = v.edge_inst;
      out.mshrs__io_req_0_bits_uop_pc_lob = v.pc_lob;
      out.mshrs__io_req_0_bits_uop_taken = v.taken;
      out.mshrs__io_req_0_bits_uop_imm_packed = v.imm_packed;
      out.mshrs__io_req_0_bits_uop_csr_addr = v.csr_addr;
      out.mshrs__io_req_0_bits_uop_rob_idx = v.rob_idx;
      out.mshrs__io_req_0_bits_uop_ldq_idx = v.ldq_idx;
      out.mshrs__io_req_0_bits_uop_stq_idx = v.stq_idx;
      out.mshrs__io_req_0_bits_uop_rxq_idx = v.rxq_idx;
      out.mshrs__io_req_0_bits_uop_pdst = v.pdst;
      out.mshrs__io_req_0_bits_uop_prs1 = v.prs1;
      out.mshrs__io_req_0_bits_uop_prs2 = v.prs2;
      out.mshrs__io_req_0_bits_uop_prs3 = v.prs3;
      out.mshrs__io_req_0_bits_uop_ppred = v.ppred;
      out.mshrs__io_req_0_bits_uop_prs1_busy = v.prs1_busy;
      out.mshrs__io_req_0_bits_uop_prs2_busy = v.prs2_busy;
      out.mshrs__io_req_0_bits_uop_prs3_busy = v.prs3_busy;
      out.mshrs__io_req_0_bits_uop_ppred_busy = v.ppred_busy;
      out.mshrs__io_req_0_bits_uop_stale_pdst = v.stale_pdst;
      out.mshrs__io_req_0_bits_uop_exception = v.exception;
      out.mshrs__io_req_0_bits_uop_exc_cause = v.exc_cause;
      out.mshrs__io_req_0_bits_uop_bypassable = v.bypassable;
      out.mshrs__io_req_0_bits_uop_mem_cmd = v.mem_cmd;
      out.mshrs__io_req_0_bits_uop_mem_size = v.mem_size;
      out.mshrs__io_req_0_bits_uop_mem_signed = v.mem_signed;
      out.mshrs__io_req_0_bits_uop_is_fence = v.is_fence;
      out.mshrs__io_req_0_bits_uop_is_fencei = v.is_fencei;
      out.mshrs__io_req_0_bits_uop_is_amo = v.is_amo;
      out.mshrs__io_req_0_bits_uop_uses_ldq = v.uses_ldq;
      out.mshrs__io_req_0_bits_uop_uses_stq = v.uses_stq;
      out.mshrs__io_req_0_bits_uop_is_sys_pc2epc = v.is_sys_pc2epc;
      out.mshrs__io_req_0_bits_uop_is_unique = v.is_unique;
      out.mshrs__io_req_0_bits_uop_flush_on_commit = v.flush_on_commit;
      out.mshrs__io_req_0_bits_uop_ldst_is_rs1 = v.ldst_is_rs1;
      out.mshrs__io_req_0_bits_uop_ldst = v.ldst;
      out.mshrs__io_req_0_bits_uop_lrs1 = v.lrs1;
      out.mshrs__io_req_0_bits_uop_lrs2 = v.lrs2;
      out.mshrs__io_req_0_bits_uop_lrs3 = v.lrs3;
      out.mshrs__io_req_0_bits_uop_ldst_val = v.ldst_val;
      out.mshrs__io_req_0_bits_uop_dst_rtype = v.dst_rtype;
      out.mshrs__io_req_0_bits_uop_lrs1_rtype = v.lrs1_rtype;
      out.mshrs__io_req_0_bits_uop_lrs2_rtype = v.lrs2_rtype;
      out.mshrs__io_req_0_bits_uop_frs3_en = v.frs3_en;
      out.mshrs__io_req_0_bits_uop_fp_val = v.fp_val;
      out.mshrs__io_req_0_bits_uop_fp_single = v.fp_single;
      out.mshrs__io_req_0_bits_uop_xcpt_pf_if = v.xcpt_pf_if;
      out.mshrs__io_req_0_bits_uop_xcpt_ae_if = v.xcpt_ae_if;
      out.mshrs__io_req_0_bits_uop_xcpt_ma_if = v.xcpt_ma_if;
      out.mshrs__io_req_0_bits_uop_bp_debug_if = v.bp_debug_if;
      out.mshrs__io_req_0_bits_uop_bp_xcpt_if = v.bp_xcpt_if;
      out.mshrs__io_req_0_bits_uop_debug_fsrc = v.debug_fsrc;
      out.mshrs__io_req_0_bits_uop_debug_tsrc = v.debug_tsrc;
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

    // BoomWritebackUnit combinational outputs (dcache.scala:47)
    t.wb_req_ready = (q.wb_state == kWbInvalid);
    t.wb_data_req_valid = (q.wb_state == kWbFillBuffer) && (q.wb_data_req_cnt < kRefillCycles);
    t.wb_resp = (q.wb_state == kWbFillBuffer) && q.wb_r2_data_req_fired && (q.wb_r2_data_req_cnt == kRefillCycles - 1);
    t.wb_idx_valid = (q.wb_state != kWbInvalid);
    t.wb_r_address = ((q.wb_req_tag & kTagMask) << kUntagBits) | (uint32_t(q.wb_req_idx & kIdxMask) << kBlockOffBits);
    t.wb_data_req_addr = uint16_t(((uint16_t(q.wb_req_idx & kIdxMask) << kBlockOffBits)
                                 | (uint16_t(q.wb_data_req_cnt & (kRefillCycles - 1)) << kWordOffBits)));
    t.wb_lsu_release_valid = (q.wb_state == kWbLsuRelease);
    t.wb_release_valid = (q.wb_state == kWbActive) && (q.wb_data_req_cnt < kRefillCycles);
    t.wb_release_opcode = q.wb_req_voluntary ? 7u : 5u;  // ReleaseData=7, ProbeAckData=5
    t.wb_release_data = q.wb_buffer[q.wb_data_req_cnt & (kRefillCycles - 1)];

    // BoomProbeUnit combinational outputs (dcache.scala:150)
    t.pr_req_idx = uint8_t((q.pr_req_address >> kBlockOffBits) & kIdxMask);
    t.pr_req_tag = (q.pr_req_address >> kUntagBits) & kTagMask;
    t.pr_req_ready = (q.pr_state == kPrInvalid);
    t.pr_meta_read_valid = (q.pr_state == kPrMetaRead);
    t.pr_meta_write_valid = (q.pr_state == kPrMetaWrite);
    t.pr_wb_req_valid = (q.pr_state == kPrWbReq);
    t.pr_lsu_release_valid = (q.pr_state == kPrLsuRelease);
    t.pr_rep_valid = (q.pr_state == kPrRelease);
    t.pr_mshr_wb_rdy = !(q.pr_state == kPrRelease || q.pr_state == kPrWbReq || q.pr_state == kPrWbResp
                      || q.pr_state == kPrMetaWrite || q.pr_state == kPrMetaWriteResp);
    const uint8_t pr_reply_coh = (q.pr_way_en != 0) ? q.pr_old_coh : 0u;
    const ProbeResult pr_res = client_on_probe(q.pr_req_param, pr_reply_coh);
    t.pr_is_dirty = pr_res.is_dirty;
    t.pr_report_param = pr_res.report_param;
    t.pr_new_coh = pr_res.new_coh;

    // LR/SC & Metadata reset state
    t.lrsc_valid = (q.lrsc_count > kLrscBackoff);
    t.meta_rst = (q.meta_rst_cnt < kNSets);
    t.meta_write_ready = !t.meta_rst;

    // TLArbiter.lowest for Channel C (dcache.scala:674)
    t.c_idle = (q.beatsLeft == 0);
    t.c_winner_1 = !t.wb_release_valid && t.pr_rep_valid;
    t.c_mux0 = t.c_idle ? t.wb_release_valid : q.c_state_0;
    t.c_mux1 = t.c_idle ? t.c_winner_1 : q.c_state_1;
    t.c_valid = t.c_idle ? (t.wb_release_valid || t.pr_rep_valid)
                         : ((q.c_state_0 && t.wb_release_valid) || (q.c_state_1 && t.pr_rep_valid));
    t.c_opcode = uint8_t((t.c_mux0 ? t.wb_release_opcode : 0u) | (t.c_mux1 ? 4u : 0u));
    t.c_size = uint8_t((t.c_mux0 ? uint8_t(kBlockOffBits) : 0u) | (t.c_mux1 ? q.pr_req_size : 0u));
    t.c_beats1 = (t.c_opcode & 1u) ? tl_beats1_decode(t.c_size) : 0u;

    out.auto_out_b_ready = t.pr_req_ready && !t.lrsc_valid;
    out.auto_out_c_valid = t.c_valid;
    out.auto_out_c_bits_opcode = t.c_opcode;
    out.auto_out_c_bits_param = uint8_t((t.c_mux0 ? q.wb_req_param : 0u) | (t.c_mux1 ? t.pr_report_param : 0u));
    out.auto_out_c_bits_size = t.c_size;
    out.auto_out_c_bits_source = uint8_t((t.c_mux0 ? uint8_t(kNMSHRs) : 0u) | (t.c_mux1 ? q.pr_req_source : 0u));
    out.auto_out_c_bits_address = (t.c_mux0 ? t.wb_r_address : 0u) | (t.c_mux1 ? q.pr_req_address : 0u);
    out.auto_out_c_bits_data = t.c_mux0 ? t.wb_release_data : 0ull;

    // lsu_release_arb (dcache.scala:669)
    out.io_lsu_release_valid = t.wb_lsu_release_valid || t.pr_lsu_release_valid;
    out.io_lsu_release_bits_address = t.wb_lsu_release_valid ? t.wb_r_address : q.pr_req_address;

    // S2 metadata, tag match, replacement, and data bypass/loadgen (dcache.scala:516)
    t.s2_tag_match = (q.s2_tag_match_way != 0);
    t.s2_hit_state = mux1h_meta_coh(q.s2_tag_match_way, q.s2_meta_resp);
    const uint8_t s2_replaced_way_en = uint8_t(chisel::UIntToOH<kNWays>(q.s2_replaced_way));
    const uint8_t s2_repl_coh = mux1h_meta_coh(s2_replaced_way_en, q.s2_meta_resp);
    const uint32_t s2_repl_tag = mux1h_meta_tag(s2_replaced_way_en, q.s2_meta_resp);

    t.s2_data_muxed = mux1h_data(q.s2_tag_match_way, q.data_resp_reg);
    const uint64_t s2_word_addr = q.s2_req_addr >> kWordOffBits;
    t.s2_data_word = (q.s3_valid && s2_word_addr == (q.s3_req_addr >> kWordOffBits)) ? q.s3_req_data
                   : (q.s4_valid && s2_word_addr == (q.s4_req_addr >> kWordOffBits)) ? q.s4_req_data
                   : (q.s5_valid && s2_word_addr == (q.s5_req_addr >> kWordOffBits)) ? q.s5_req_data
                   : t.s2_data_muxed;

    t.s2_lr = (q.s2_req_uop.mem_cmd == kCmdXlr) && (!q.s2_nack_hit || q.s2_type == kTypeReplay);
    t.s2_sc = (q.s2_req_uop.mem_cmd == kCmdXsc) && (!q.s2_nack_hit || q.s2_type == kTypeReplay);
    t.s2_lrsc_addr_match = t.lrsc_valid && (q.lrsc_addr == (q.s2_req_addr >> kBlockOffBits));
    t.s2_sc_fail = t.s2_sc && !t.s2_lrsc_addr_match;
    t.s2_cache_resp_data = load_gen_data(q.s2_req_uop.mem_size, q.s2_req_uop.mem_signed != 0,
                                         q.s2_req_addr, t.s2_data_word, t.s2_sc != 0)
                         | uint64_t(t.s2_sc_fail);

    t.s2_cmd_is_write = is_write_cmd(q.s2_req_uop.mem_cmd);
    t.s2_cmd_is_read = is_read_cmd(q.s2_req_uop.mem_cmd);
    t.s2_cmd_is_prefetch = is_prefetch_cmd(q.s2_req_uop.mem_cmd);
    const bool s2_write_intent = t.s2_cmd_is_write || q.s2_req_uop.mem_cmd == kCmdPfw || q.s2_req_uop.mem_cmd == kCmdXlr;
    t.s2_has_perm_and_match = t.s2_tag_match && (s2_write_intent ? (t.s2_hit_state >= 2u) : (t.s2_hit_state >= 1u));
    t.s2_hit_no_block = t.s2_has_perm_and_match && (!t.s2_cmd_is_write || t.s2_hit_state == 3u);

    // MSHR / LSU state-only outputs
    out.mshrs__io_meta_write_ready = t.meta_write_ready;
    out.mshrs__io_refill_ready = !q.s3_valid;
    out.mshrs__io_wb_req_ready = !t.pr_wb_req_valid && t.wb_req_ready;
    out.mshrs__io_wb_resp = t.wb_resp;
    out.mshrs__io_prober_state_valid = (q.pr_state != kPrInvalid);
    out.mshrs__io_prober_state_bits = uint64_t(q.pr_req_address);
    out.mshrs__io_meta_resp_valid = !q.s2_nack_hit || t.pr_mshr_wb_rdy;
    out.mshrs__io_meta_resp_bits_coh_state = t.s2_hit_state;

    out.mshrs__io_req_0_bits_addr = q.s2_req_addr;
    out.mshrs__io_req_0_bits_data = q.s2_req_data;
    out.mshrs__io_req_0_bits_is_hella = q.s2_req_is_hella;
    out.mshrs__io_req_0_bits_tag_match = t.s2_tag_match;
    out.mshrs__io_req_0_bits_old_meta_coh_state = t.s2_tag_match ? t.s2_hit_state : s2_repl_coh;
    out.mshrs__io_req_0_bits_old_meta_tag = s2_repl_tag;
    out.mshrs__io_req_0_bits_way_en = t.s2_tag_match ? q.s2_tag_match_way : s2_replaced_way_en;
    out.mshrs__io_req_is_probe_0 = (q.s2_type == kTypeProbe) && q.s2_valid;
    store_mshrs_req_uop_state(out, q.s2_req_uop);

    out.io_lsu_nack_0_bits_is_hella = q.s2_req_is_hella;
    BoomNonBlockingDCache_glue_io::store_io_lsu_nack_0_bits_uop(out, q.s2_req_uop);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   io_lsu_ordered io_lsu_perf_release mshrs__io_replay_ready mshrs__io_req_0_bits_uop_br_mask
    t.c_fire = in.auto_out_c_ready && t.c_valid;
    t.meta_wen = t.meta_rst || in.mshrs__io_meta_write_valid || t.pr_meta_write_valid;
    t.meta_read_ready = !t.meta_wen;
    t.s2_killed = ((in.io_lsu_brupdate_b1_mispredict_mask & q.s2_req_uop.br_mask) != 0)
                || (in.io_lsu_exception && q.s2_req_uop.uses_ldq);
    t.a_beats1 = (in.mshrs__io_mem_acquire_bits_opcode & 4u)
                   ? 0u : tl_beats1_decode(in.mshrs__io_mem_acquire_bits_size);

    out.io_lsu_ordered = in.mshrs__io_fence_rdy && !q.s1_valid && !q.s2_valid;
    out.io_lsu_perf_release = ((q.perf_release_cnt == 1u) || (t.c_beats1 == 0u)) && t.c_fire;
    out.mshrs__io_replay_ready = t.meta_read_ready;
    out.mshrs__io_req_0_bits_uop_br_mask = uint16_t(q.s2_req_uop.br_mask & (~in.io_lsu_brupdate_b1_resolve_mask & kBrMaskMask));
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 5 outputs:
    //   io_lsu_perf_acquire io_lsu_req_ready mshrs__io_mem_grant_valid mshrs__io_meta_read_ready
    //   mshrs__io_req_0_valid
    t.a_fire = in.auto_out_a_ready && in.mshrs__io_mem_acquire_valid;

    // metaReadArb (0: replay, 1: prober, 2: wb, 3: mshr_meta_read, 4: lsu) & dataReadArb (0: replay, 1: wb, 2: lsu)
    const bool no_replay = !in.mshrs__io_replay_valid;
    const bool no_pr = no_replay && !t.pr_meta_read_valid;
    const bool no_wb = no_pr && !t.wb_data_req_valid;
    const bool no_mr = no_wb && !in.mshrs__io_meta_read_valid;
    t.meta_r_in1_rdy = no_replay && t.meta_read_ready;
    t.meta_r_in2_rdy = no_pr && t.meta_read_ready;
    t.meta_r_in3_rdy = no_wb && t.meta_read_ready;
    const bool meta_r_in4_rdy = no_mr && t.meta_read_ready;
    t.data_r_in1_rdy = no_replay;
    const bool data_r_in2_rdy = no_replay && !t.wb_data_req_valid;
    t.lsu_req_ready = meta_r_in4_rdy && data_r_in2_rdy;

    t.d_is_wb = (in.auto_out_d_bits_source == kNMSHRs);

    // S2 hit, victim/wb nacks, and MSHR miss request (dcache.scala:520, 608)
    t.s2_hit = (t.s2_hit_no_block && !in.mshrs__io_block_hit_0)
             || (q.s2_type == kTypeReplay) || (q.s2_type == kTypeWb);
    t.s2_nack_victim = q.s2_valid && t.s2_hit && in.mshrs__io_secondary_miss_0;
    t.s2_nack_wb = q.s2_valid && !t.s2_hit && q.s2_wb_idx_matches;
    t.mshrs_req_valid = q.s2_valid && !t.s2_hit && !q.s2_nack_hit && !t.s2_nack_victim && !t.s2_nack_wb
                      && (q.s2_type == kTypeLsu || q.s2_type == kTypePrefetch)
                      && !t.s2_killed
                      && (t.s2_cmd_is_prefetch || t.s2_cmd_is_read || t.s2_cmd_is_write);

    out.io_lsu_perf_acquire = ((q.perf_acquire_cnt == 1u) || (t.a_beats1 == 0u)) && t.a_fire;
    out.io_lsu_req_ready = t.lsu_req_ready;
    out.mshrs__io_mem_grant_valid = !t.d_is_wb && in.auto_out_d_valid;
    out.mshrs__io_meta_read_ready = t.meta_r_in3_rdy;
    out.mshrs__io_req_0_valid = t.mshrs_req_valid;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 11 outputs:
    //   auto_out_d_ready io_lsu_nack_0_valid io_lsu_resp_0_bits_data io_lsu_resp_0_bits_is_hella
    //   io_lsu_resp_0_bits_uop_is_amo io_lsu_resp_0_bits_uop_ldq_idx io_lsu_resp_0_bits_uop_stq_idx
    //   io_lsu_resp_0_bits_uop_uses_ldq io_lsu_resp_0_bits_uop_uses_stq io_lsu_resp_0_valid mshrs__io_resp_ready
    t.d_ready = t.d_is_wb || in.mshrs__io_mem_grant_ready;
    t.replace = in.mshrs__io_req_0_ready && t.mshrs_req_valid;

    const bool s2_nack_miss = q.s2_valid && !t.s2_hit && !in.mshrs__io_req_0_ready;
    t.s2_nack = (s2_nack_miss || q.s2_nack_hit || t.s2_nack_victim || t.s2_nack_wb) && (q.s2_type != kTypeReplay);
    t.s2_send_resp = q.s2_send_resp_or_nack && !t.s2_nack
                   && (t.s2_hit || (t.replace && t.s2_cmd_is_write && !t.s2_cmd_is_read));
    t.s2_send_nack = q.s2_send_resp_or_nack && t.s2_nack;
    t.s2_store_failed = q.s2_valid && t.s2_send_nack && q.s2_req_uop.uses_stq;
    t.cache_resp_valid = q.s2_valid && t.s2_send_resp;

    out.auto_out_d_ready = t.d_ready;
    out.io_lsu_nack_0_valid = q.s2_valid && t.s2_send_nack && !t.s2_killed;
    out.mshrs__io_resp_ready = !t.cache_resp_valid;

    // Mux between cache hit response and uncached MSHR response (dcache.scala:689)
    bool resp_valid;
    uint8_t resp_uses_ldq;
    uint16_t resp_br_mask;
    if (t.cache_resp_valid) {
      resp_valid = true;
      resp_uses_ldq = q.s2_req_uop.uses_ldq;
      resp_br_mask = q.s2_req_uop.br_mask;
      out.io_lsu_resp_0_bits_data = t.s2_cache_resp_data;
      out.io_lsu_resp_0_bits_is_hella = q.s2_req_is_hella;
      BoomNonBlockingDCache_glue_io::store_io_lsu_resp_0_bits_uop(out, q.s2_req_uop);
    } else {
      resp_valid = in.mshrs__io_resp_valid != 0;
      resp_uses_ldq = in.mshrs__io_resp_bits_uop_uses_ldq;
      resp_br_mask = in.mshrs__io_resp_bits_uop_br_mask;
      out.io_lsu_resp_0_bits_data = in.mshrs__io_resp_bits_data;
      out.io_lsu_resp_0_bits_is_hella = in.mshrs__io_resp_bits_is_hella;
      out.io_lsu_resp_0_bits_uop_ldq_idx = in.mshrs__io_resp_bits_uop_ldq_idx;
      out.io_lsu_resp_0_bits_uop_stq_idx = in.mshrs__io_resp_bits_uop_stq_idx;
      out.io_lsu_resp_0_bits_uop_is_amo = in.mshrs__io_resp_bits_uop_is_amo;
      out.io_lsu_resp_0_bits_uop_uses_ldq = in.mshrs__io_resp_bits_uop_uses_ldq;
      out.io_lsu_resp_0_bits_uop_uses_stq = in.mshrs__io_resp_bits_uop_uses_stq;
    }
    out.io_lsu_resp_0_valid = resp_valid
                           && !(in.io_lsu_exception && resp_uses_ldq)
                           && ((in.io_lsu_brupdate_b1_mispredict_mask & resp_br_mask) == 0);
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const uint16_t keep_br_mask = uint16_t(~in.io_lsu_brupdate_b1_resolve_mask & kBrMaskMask);

    // S0 request arbitration & S0 -> S1 pipeline (dcache.scala:466)
    const bool lsu_req_fire = t.lsu_req_ready && in.io_lsu_req_valid;
    const bool replay_fire = t.meta_read_ready && in.mshrs__io_replay_valid;
    const bool prober_fire = t.meta_r_in1_rdy && t.pr_meta_read_valid;
    const bool wb_data_req_ready = t.meta_r_in2_rdy && t.data_r_in1_rdy;
    const bool wb_fire = wb_data_req_ready && t.wb_data_req_valid;
    const bool mshr_meta_read_fire = t.meta_r_in3_rdy && in.mshrs__io_meta_read_valid;

    bool s0_valid;
    bool s0_send_resp_or_nack;
    uint16_t s0_br_mask = 0;
    uint8_t s0_uses_ldq = 0;
    uint8_t s0_uses_stq = 0;
    if (lsu_req_fire) {
      s0_valid = in.io_lsu_req_bits_0_valid != 0;
      s0_send_resp_or_nack = s0_valid;
      BoomNonBlockingDCache_glue_io::load_io_lsu_req_bits_0_bits_uop(in, d.s1_req_uop);
      s0_br_mask = d.s1_req_uop.br_mask;
      s0_uses_ldq = d.s1_req_uop.uses_ldq;
      s0_uses_stq = d.s1_req_uop.uses_stq;
      d.s1_req_addr = in.io_lsu_req_bits_0_bits_addr;
      d.s1_req_data = in.io_lsu_req_bits_0_bits_data;
      d.s1_req_is_hella = in.io_lsu_req_bits_0_bits_is_hella;
      d.s1_type = kTypeLsu;
    } else if (wb_fire || prober_fire || mshr_meta_read_fire) {
      s0_valid = true;
      s0_send_resp_or_nack = false;
      d.s1_req_uop = boom::MicroOp{};
      d.s1_req_uop.dst_rtype = boom::RT_X;
      d.s1_req_data = 0;
      d.s1_req_is_hella = 0;
      if (wb_fire) {
        d.s1_req_addr = (uint64_t(q.wb_req_tag & kTagMask) << kUntagBits) | uint64_t(t.wb_data_req_addr);
        d.s1_type = kTypeWb;
      } else if (prober_fire) {
        d.s1_req_addr = uint64_t(q.pr_req_address & ~uint32_t(kBlockBytes - 1));
        d.s1_type = kTypeProbe;
      } else {
        d.s1_req_addr = (uint64_t(in.mshrs__io_meta_read_bits_tag & kTagMask) << kUntagBits)
                      | (uint64_t(in.mshrs__io_meta_read_bits_idx & kIdxMask) << kBlockOffBits);
        d.s1_type = kTypeMshrMetaRead;
      }
    } else {
      s0_valid = replay_fire;
      s0_send_resp_or_nack = replay_fire && is_read_cmd(in.mshrs__io_replay_bits_uop_mem_cmd);
      BoomNonBlockingDCache_glue_io::load_mshrs__io_replay_bits_uop(in, d.s1_req_uop);
      s0_br_mask = d.s1_req_uop.br_mask;
      s0_uses_ldq = d.s1_req_uop.uses_ldq;
      s0_uses_stq = d.s1_req_uop.uses_stq;
      d.s1_req_addr = in.mshrs__io_replay_bits_addr;
      d.s1_req_data = in.mshrs__io_replay_bits_data;
      d.s1_req_is_hella = in.mshrs__io_replay_bits_is_hella;
      d.s1_type = kTypeReplay;
    }
    d.s1_req_uop.br_mask = uint16_t(s0_br_mask & keep_br_mask);
    d.s1_send_resp_or_nack = s0_send_resp_or_nack;
    d.s1_mshr_meta_read_way_en = in.mshrs__io_meta_read_bits_way_en;
    d.s1_replay_way_en = in.mshrs__io_replay_bits_way_en;
    d.s1_wb_way_en = q.wb_req_way_en;
    if (in.reset) {
      d.s1_valid = 0;
    } else {
      d.s1_valid = s0_valid
                 && ((in.io_lsu_brupdate_b1_mispredict_mask & s0_br_mask) == 0)
                 && !(in.io_lsu_exception && s0_uses_ldq)
                 && !(t.s2_store_failed && lsu_req_fire && s0_uses_stq);
    }

    // Read current L1MetadataArray output (1-cycle SyncReadMem latency)
    Q::MetaSet cur_meta_resp{};
    if (q.tag_ren_d0 && !q.tag_rmode_d0) {
      cur_meta_resp = q.tag_array[q.tag_raddr_d0 & kIdxMask];
    }

    // S1 -> S2 pipeline (dcache.scala:506)
    d.s2_req_uop = q.s1_req_uop;
    d.s2_req_uop.br_mask = uint16_t(q.s1_req_uop.br_mask & keep_br_mask);
    d.s2_req_addr = q.s1_req_addr;
    d.s2_req_data = q.s1_req_data;
    d.s2_req_is_hella = q.s1_req_is_hella;
    d.s2_type = q.s1_type;
    d.s2_valid = q.s1_valid && !in.io_lsu_s1_kill_0
               && ((in.io_lsu_brupdate_b1_mispredict_mask & q.s1_req_uop.br_mask) == 0)
               && !(in.io_lsu_exception && q.s1_req_uop.uses_ldq)
               && !(t.s2_store_failed && (q.s1_type == kTypeLsu) && q.s1_req_uop.uses_stq);

    if (q.s1_type == kTypeReplay) {
      d.s2_tag_match_way = q.s1_replay_way_en;
    } else if (q.s1_type == kTypeWb) {
      d.s2_tag_match_way = q.s1_wb_way_en;
    } else if (q.s1_type == kTypeMshrMetaRead) {
      d.s2_tag_match_way = q.s1_mshr_meta_read_way_en;
    } else {
      const uint64_t s1_tag_full = q.s1_req_addr >> kUntagBits;
      uint8_t match_way = 0;
      for (int w = 0; w < kNWays; w++) {
        const uint32_t entry = cur_meta_resp.e[w];
        const uint32_t tag = entry & kTagMask;
        const uint32_t coh = (entry >> kTagBits) & 3u;
        if ((uint64_t(tag) == s1_tag_full) && (coh != 0u)) {
          match_way |= uint8_t(1u << w);
        }
      }
      d.s2_tag_match_way = match_way;
    }
    d.s2_meta_resp = cur_meta_resp;
    const uint8_t s1_idx = uint8_t((q.s1_req_addr >> kBlockOffBits) & kIdxMask);
    d.s2_nack_hit = (s1_idx == t.pr_req_idx) && !t.pr_req_ready;
    d.s2_wb_idx_matches = (s1_idx == q.wb_req_idx) && t.wb_idx_valid;
    d.s2_send_resp_or_nack = q.s1_send_resp_or_nack;
    d.s2_replaced_way = uint8_t(q.lfsr_state & chisel::low_mask(kWayBits));

    // S2 -> S3 -> S4 -> S5 store/AMO bypass & writeback pipeline (dcache.scala:713)
    const uint8_t amo_mask = store_gen_mask(q.s2_req_uop.mem_size, q.s2_req_addr);
    const uint64_t amo_out = amo_alu(amo_mask, q.s2_req_uop.mem_cmd, t.s2_data_word, q.s2_req_data);
    d.s3_req_addr = q.s2_req_addr;
    d.s3_req_data = amo_out;
    d.s3_valid = q.s2_valid && t.s2_hit && t.s2_cmd_is_write && !t.s2_sc_fail && !t.s2_send_nack;
    d.s3_way = q.s2_tag_match_way;
    d.s4_req_addr = q.s3_req_addr;
    d.s4_req_data = q.s3_req_data;
    d.s4_valid = q.s3_valid;
    d.s5_req_addr = q.s4_req_addr;
    d.s5_req_data = q.s4_req_data;
    d.s5_valid = q.s4_valid;

    // LR/SC state update (dcache.scala:544)
    const bool lrsc_hit_cond = q.s2_valid
        && ((q.s2_type == kTypeLsu && t.s2_hit && !t.s2_nack)
         || (q.s2_type == kTypeReplay && q.s2_req_uop.mem_cmd != kCmdFlushAll));
    if (lrsc_hit_cond && t.s2_lr) {
      d.lrsc_addr = q.s2_req_addr >> kBlockOffBits;
    }
    if (in.reset) {
      d.lrsc_count = 0;
    } else if (q.s2_valid && q.s2_type == kTypeLsu && !t.s2_hit
            && !t.s2_has_perm_and_match && t.s2_lrsc_addr_match && !t.s2_nack) {
      d.lrsc_count = 0;
    } else if (lrsc_hit_cond) {
      if (q.lrsc_count != 0) {
        d.lrsc_count = 0;
      } else if (t.s2_lr) {
        d.lrsc_count = kLrscCycles - 1;
      }
    } else if (q.lrsc_count != 0) {
      d.lrsc_count = uint8_t(q.lrsc_count - 1);
    }

    // TLArbiter.lowest (Channel C) and perf counters (dcache.scala:674)
    if (in.reset) {
      d.beatsLeft = 0;
      d.c_state_0 = 0;
      d.c_state_1 = 0;
      d.perf_release_cnt = 0;
      d.perf_acquire_cnt = 0;
    } else {
      if (t.c_idle && in.auto_out_c_ready) {
        d.beatsLeft = (t.wb_release_valid && (t.wb_release_opcode & 1u)) ? uint16_t(kRefillCycles - 1) : 0u;
      } else if (t.c_fire) {
        d.beatsLeft = uint16_t((q.beatsLeft - 1u) & 0x1FFu);
      }
      if (t.c_idle) {
        d.c_state_0 = t.wb_release_valid;
        d.c_state_1 = t.c_winner_1;
      }
      if (t.c_fire) {
        d.perf_release_cnt = (q.perf_release_cnt == 0u) ? t.c_beats1 : uint16_t((q.perf_release_cnt - 1u) & 0x1FFu);
      }
      if (t.a_fire) {
        d.perf_acquire_cnt = (q.perf_acquire_cnt == 0u) ? t.a_beats1 : uint16_t((q.perf_acquire_cnt - 1u) & 0x1FFu);
      }
    }

    // MaxPeriodFibonacciLFSR (RandomReplacement)
    if (in.reset) {
      d.lfsr_state = 1u;
    } else if (t.replace) {
      const uint16_t fb = uint16_t(((q.lfsr_state >> 10) ^ (q.lfsr_state >> 12)
                                  ^ (q.lfsr_state >> 13) ^ (q.lfsr_state >> 15)) & 1u);
      d.lfsr_state = uint16_t(((q.lfsr_state << 1) | fb) & 0xFFFFu);
    }

    // L1MetadataArray + tag_array_64x88 update (HellaCache.scala:291)
    const uint8_t mw_idx = in.mshrs__io_meta_write_valid ? in.mshrs__io_meta_write_bits_idx : t.pr_req_idx;
    const uint8_t mw_way_en = in.mshrs__io_meta_write_valid ? in.mshrs__io_meta_write_bits_way_en : q.pr_way_en;
    const uint8_t mw_coh = in.mshrs__io_meta_write_valid ? in.mshrs__io_meta_write_bits_data_coh_state : t.pr_new_coh;
    const uint32_t mw_tag = in.mshrs__io_meta_write_valid ? in.mshrs__io_meta_write_bits_data_tag : t.pr_req_tag;

    const bool mr_valid = in.mshrs__io_replay_valid || t.pr_meta_read_valid || t.wb_data_req_valid
                       || in.mshrs__io_meta_read_valid || in.io_lsu_req_valid;
    const uint8_t mr_idx = in.mshrs__io_replay_valid ? uint8_t((in.mshrs__io_replay_bits_addr >> kBlockOffBits) & kIdxMask)
                         : t.pr_meta_read_valid      ? t.pr_req_idx
                         : t.wb_data_req_valid       ? q.wb_req_idx
                         : in.mshrs__io_meta_read_valid ? in.mshrs__io_meta_read_bits_idx
                         : in.io_lsu_req_valid       ? uint8_t((in.io_lsu_req_bits_0_bits_addr >> kBlockOffBits) & kIdxMask)
                         : 0u;

    const uint8_t tag_rw_addr = t.meta_wen ? (t.meta_rst ? uint8_t(q.meta_rst_cnt & kIdxMask) : mw_idx) : mr_idx;
    const bool tag_rw_en = t.meta_wen || mr_valid;
    const uint8_t tag_rw_wmask = t.meta_rst ? kWayMask : mw_way_en;
    const uint32_t tag_rw_wdata = t.meta_rst ? 0u : ((uint32_t(mw_coh & 3u) << kTagBits) | (mw_tag & kTagMask));
    d.tag_raddr_d0 = tag_rw_addr;
    d.tag_ren_d0 = tag_rw_en;
    d.tag_rmode_d0 = t.meta_wen;
    if (tag_rw_en && t.meta_wen && tag_rw_wmask) {
      auto& set_ref = d.tag_array.at(tag_rw_addr & kIdxMask);
      chisel::for_each_set(tag_rw_wmask & kWayMask, [&](unsigned w) { set_ref.e[w] = tag_rw_wdata; });
    }
    if (in.reset) {
      d.meta_rst_cnt = 0;
    } else if (t.meta_rst) {
      d.meta_rst_cnt = uint8_t(q.meta_rst_cnt + 1u);
    }

    // BoomDuplicatedDataArray + 4x array_512x64 update (dcache.scala:247)
    // Stage 2: capture current SRAM read outputs (before same-edge writes)
    if (q.data_r0_en_d0) {
      const auto& row_ref = q.data_array[q.data_r0_addr_d0];
      for (int w = 0; w < kNWays; w++) {
        d.data_resp_reg.way[w] = chisel::bit(q.data_r0_en_d0, w) ? row_ref.way[w] : 0ull;
      }
    } else {
      d.data_resp_reg = Q::DataRow{};
    }
    // Stage 1: latch read address & per-way enables from dataReadArb
    const bool dr_valid = in.mshrs__io_replay_valid || t.wb_data_req_valid || in.io_lsu_req_valid;
    const bool dr_bits_valid = in.mshrs__io_replay_valid || t.wb_data_req_valid || in.io_lsu_req_bits_0_valid;
    const uint8_t dr_way_en = in.mshrs__io_replay_valid ? in.mshrs__io_replay_bits_way_en
                            : t.wb_data_req_valid       ? q.wb_req_way_en
                            : kWayMask;
    const uint16_t dr_addr = in.mshrs__io_replay_valid ? uint16_t(in.mshrs__io_replay_bits_addr & 0xFFFu)
                           : t.wb_data_req_valid       ? t.wb_data_req_addr
                           : uint16_t(in.io_lsu_req_bits_0_bits_addr & 0xFFFu);
    d.data_r0_en_d0 = (dr_valid && dr_bits_valid) ? (dr_way_en & kWayMask) : 0u;
    d.data_r0_addr_d0 = uint16_t((dr_addr >> kWordOffBits) & (Q::kDataArrayDepth - 1));
    // Data array write from dataWriteArb (0: pipeline S3, 1: MSHR refill)
    const bool dw_valid = q.s3_valid || in.mshrs__io_refill_valid;
    const uint8_t dw_way_en = q.s3_valid ? q.s3_way : in.mshrs__io_refill_bits_way_en;
    const uint16_t dw_addr = q.s3_valid ? uint16_t(q.s3_req_addr & 0xFFFu) : in.mshrs__io_refill_bits_addr;
    const uint64_t dw_data = q.s3_valid ? q.s3_req_data : in.mshrs__io_refill_bits_data;
    if (dw_valid && (dw_way_en & kWayMask)) {
      auto& wrow = d.data_array.at((dw_addr >> kWordOffBits) & (Q::kDataArrayDepth - 1));
      chisel::for_each_set(dw_way_en & kWayMask, [&](unsigned w) { wrow.way[w] = dw_data; });
    }

    // BoomWritebackUnit next state (dcache.scala:73)
    const bool wb_arb_valid = t.pr_wb_req_valid || in.mshrs__io_wb_req_valid;
    const bool wb_req_fire = t.wb_req_ready && wb_arb_valid;
    const bool wb_mem_grant = t.d_ready && in.auto_out_d_valid && t.d_is_wb;
    const bool wb_release_ready = in.auto_out_c_ready && (t.c_idle || q.c_state_0);
    const bool wb_release_fire = wb_release_ready && t.wb_release_valid;
    if (wb_req_fire) {
      d.wb_req_tag = t.pr_wb_req_valid ? t.pr_req_tag : in.mshrs__io_wb_req_bits_tag;
      d.wb_req_idx = t.pr_wb_req_valid ? t.pr_req_idx : in.mshrs__io_wb_req_bits_idx;
      d.wb_req_param = t.pr_wb_req_valid ? t.pr_report_param : in.mshrs__io_wb_req_bits_param;
      d.wb_req_way_en = t.pr_wb_req_valid ? q.pr_way_en : in.mshrs__io_wb_req_bits_way_en;
      d.wb_req_voluntary = t.pr_wb_req_valid ? 0u : in.mshrs__io_wb_req_bits_voluntary;
    }
    if (q.wb_state == kWbFillBuffer) {
      d.wb_r1_data_req_cnt = wb_fire ? q.wb_data_req_cnt : 0u;
      d.wb_r2_data_req_cnt = q.wb_r1_data_req_cnt;
      if (q.wb_r2_data_req_fired) {
        d.wb_buffer.at(q.wb_r2_data_req_cnt & (kRefillCycles - 1)) = t.s2_data_muxed;
      }
    }
    if (in.reset) {
      d.wb_state = kWbInvalid;
      d.wb_r1_data_req_fired = 0;
      d.wb_r2_data_req_fired = 0;
      d.wb_data_req_cnt = 0;
      d.wb_acked = 0;
    } else {
      if (q.wb_state == kWbInvalid) {
        if (wb_req_fire) {
          d.wb_state = kWbFillBuffer;
          d.wb_data_req_cnt = 0;
          d.wb_acked = 0;
        }
      } else if (q.wb_state == kWbFillBuffer) {
        d.wb_r1_data_req_fired = wb_fire;
        d.wb_r2_data_req_fired = q.wb_r1_data_req_fired;
        if (q.wb_r2_data_req_fired && q.wb_r2_data_req_cnt == kRefillCycles - 1) {
          d.wb_state = kWbLsuRelease;
          d.wb_data_req_cnt = 0;
        } else if (wb_fire) {
          d.wb_data_req_cnt = uint8_t((q.wb_data_req_cnt + 1u) & 0xFu);
        }
      } else if (q.wb_state == kWbLsuRelease) {
        if (in.io_lsu_release_ready) d.wb_state = kWbActive;
      } else if (q.wb_state == kWbActive) {
        if (wb_mem_grant) d.wb_acked = 1;
        if (wb_release_fire) {
          d.wb_data_req_cnt = uint8_t((q.wb_data_req_cnt + 1u) & 0xFu);
          if (q.wb_data_req_cnt == kRefillCycles - 1) {
            d.wb_state = q.wb_req_voluntary ? kWbGrant : kWbInvalid;
          }
        }
      } else if (q.wb_state == kWbGrant) {
        if (wb_mem_grant) d.wb_acked = 1;
        if (q.wb_acked) d.wb_state = kWbInvalid;
      }
    }

    // BoomProbeUnit next state (dcache.scala:191)
    const bool pr_req_fire = t.pr_req_ready && in.auto_out_b_valid && !t.lrsc_valid;
    const bool pr_rep_ready = in.auto_out_c_ready && (t.c_idle ? !t.wb_release_valid : (q.c_state_1 != 0));
    const bool pr_meta_write_ready = !in.mshrs__io_meta_write_valid && t.meta_write_ready;
    const bool pr_wb_rdy = (t.pr_req_idx != q.wb_req_idx) || !t.wb_idx_valid;
    const bool pr_lsu_release_ready = !t.wb_lsu_release_valid && in.io_lsu_release_ready;
    if (pr_req_fire) {
      d.pr_req_param = in.auto_out_b_bits_param;
      d.pr_req_size = in.auto_out_b_bits_size;
      d.pr_req_source = in.auto_out_b_bits_source;
      d.pr_req_address = in.auto_out_b_bits_address;
    }
    if (q.pr_state == kPrMshrReq) {
      d.pr_way_en = q.s2_tag_match_way;
      d.pr_old_coh = t.s2_hit_state;
    }
    if (in.reset) {
      d.pr_state = kPrInvalid;
    } else {
      switch (q.pr_state) {
        case kPrInvalid:       if (pr_req_fire) d.pr_state = kPrMetaRead; break;
        case kPrMetaRead:      if (prober_fire) d.pr_state = kPrMetaResp; break;
        case kPrMetaResp:      d.pr_state = kPrMshrReq; break;
        case kPrMshrReq:       d.pr_state = (in.mshrs__io_probe_rdy && pr_wb_rdy) ? kPrMshrResp : kPrMetaRead; break;
        case kPrMshrResp:      d.pr_state = (q.pr_way_en != 0 && t.pr_is_dirty) ? kPrWbReq : kPrLsuRelease; break;
        case kPrLsuRelease:    if (pr_lsu_release_ready) d.pr_state = kPrRelease; break;
        case kPrRelease:       if (pr_rep_ready) d.pr_state = (q.pr_way_en != 0) ? kPrMetaWrite : kPrInvalid; break;
        case kPrWbReq:         if (t.wb_req_ready) d.pr_state = kPrWbResp; break;
        case kPrWbResp:        if (t.wb_req_ready) d.pr_state = kPrMetaWrite; break;
        case kPrMetaWrite:     if (pr_meta_write_ready) d.pr_state = kPrMetaWriteResp; break;
        case kPrMetaWriteResp: d.pr_state = kPrInvalid; break;
        default: break;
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
static_assert(std::is_same_v<BoomNonBlockingDCache_glue::In, BoomNonBlockingDCache_glue_In> && std::is_same_v<BoomNonBlockingDCache_glue::Out, BoomNonBlockingDCache_glue_Out> && BoomNonBlockingDCache_glue::kFrameV3, "BoomNonBlockingDCache_glue: the generated frame was changed");
