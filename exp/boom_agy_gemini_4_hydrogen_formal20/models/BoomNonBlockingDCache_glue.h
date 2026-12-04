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
      static constexpr unsigned kBlockBytes = 64;
      static constexpr unsigned kWordBytes = 8;
      static constexpr unsigned kWordOffBits = chisel::log2ceil(kWordBytes);
      static constexpr unsigned kBlockOffBits = chisel::log2ceil(kBlockBytes);
      static constexpr unsigned kIdxBits = chisel::log2ceil(boom_cfg::kNSets);
      static constexpr unsigned kUntagBits = kBlockOffBits + kIdxBits;
      static constexpr unsigned kRefillCycles = kBlockBytes / kWordBytes;
      static constexpr unsigned kLrscCycles = 80;
      static constexpr unsigned kLrscBackoff = 3;
      static constexpr unsigned kMaxAddrBits = 40;
      static constexpr unsigned kTagBits = 20;

      struct MetaEntry {
        uint8_t coh[boom_cfg::kNWays]{};
        uint32_t tag[boom_cfg::kNWays]{};
      };

      template <int W> struct DataSramTag {};
      template <int N> struct DataSramVec {
        llmcpp::Sram<uint64_t, boom_cfg::kNSets * kRefillCycles, 1, DataSramTag<N - 1>> arr;
        std::conditional_t<(N > 1), DataSramVec<N - 1>, char> rest{};
        uint64_t read_way(unsigned w, uint32_t addr) const {
          if (w == (unsigned)(N - 1)) return arr.read(addr);
          if constexpr (N > 1) return rest.read_way(w, addr);
          return 0;
        }
        void write_way(unsigned w, uint32_t addr, uint64_t val) {
          if (w == (unsigned)(N - 1)) arr.write(addr, val);
          else if constexpr (N > 1) rest.write_way(w, addr, val);
        }
      };

      // Stage 1 pipeline registers
      boom::MicroOp s1_req_uop{};
      uint64_t s1_req_addr = 0;
      uint64_t s1_req_data = 0;
      uint8_t s1_req_is_hella = 0;
      uint8_t s1_valid = 0;
      uint8_t s1_send_resp_or_nack = 0;
      uint8_t s1_type = 0;
      uint8_t s1_mshr_meta_read_way_en = 0;
      uint8_t s1_replay_way_en = 0;
      uint8_t s1_wb_way_en = 0;

      // Stage 2 pipeline registers
      boom::MicroOp s2_req_uop{};
      uint64_t s2_req_addr = 0;
      uint64_t s2_req_data = 0;
      uint8_t s2_req_is_hella = 0;
      uint8_t s2_type = 0;
      uint8_t s2_valid = 0;
      uint8_t s2_tag_match_way = 0;
      llmcpp::DArr<uint8_t, boom_cfg::kNWays> s2_hit_state_coh;
      uint8_t s2_wb_idx_matches = 0;
      uint8_t s2_lr_reg = 0;
      uint8_t s2_sc_reg = 0;
      uint8_t s2_replaced_way_en_reg = 0;
      llmcpp::DArr<uint8_t, boom_cfg::kNWays> s2_repl_meta_coh;
      llmcpp::DArr<uint32_t, boom_cfg::kNWays> s2_repl_meta_tag;
      uint8_t s2_nack_hit = 0;
      uint8_t s2_send_resp_reg = 0;
      uint8_t s2_send_nack_reg = 0;
      llmcpp::DArr<uint8_t, boom_cfg::kNWays> mshrs_meta_resp_coh;

      // LR/SC reservation
      uint8_t lrsc_count = 0;
      uint64_t lrsc_addr = 0;

      // Store/AMO write & bypass pipeline (s3..s5)
      uint64_t s3_req_addr = 0;
      uint64_t s3_req_data = 0;
      uint8_t s3_valid = 0;
      uint8_t s3_way = 0;
      uint64_t s4_req_addr = 0;
      uint64_t s4_req_data = 0;
      uint8_t s4_valid = 0;
      uint64_t s5_req_addr = 0;
      uint64_t s5_req_data = 0;
      uint8_t s5_valid = 0;

      // TL-C arbiter & perf counters
      uint16_t beats_left = 0;
      uint8_t c_state_0 = 0;
      uint8_t c_state_1 = 0;
      uint16_t perf_rel_cnt = 0;
      uint16_t perf_acq_cnt = 0;

      // MaxPeriodFibonacciLFSR
      uint16_t lfsr_state = 0;

      // L1MetadataArray + tag_array_64x88
      llmcpp::DArr<MetaEntry, boom_cfg::kNSets> meta_arr;
      uint8_t meta_rst_cnt = 0;
      uint8_t meta_rw0_raddr_d0 = 0;
      uint8_t meta_rw0_en_d0 = 0;
      uint8_t meta_rw0_rmode_d0 = 0;

      // BoomDuplicatedDataArray + array_512x64
      DataSramVec<boom_cfg::kNWays> data_sram;
      llmcpp::DArr<uint64_t, boom_cfg::kNWays> data_resp_reg;
      uint16_t data_r0_addr = 0;
      uint8_t data_r0_en = 0;

      // BoomWritebackUnit
      uint32_t wb_req_tag = 0;
      uint8_t wb_req_idx = 0;
      uint8_t wb_req_param = 0;
      uint8_t wb_req_way_en = 0;
      uint8_t wb_req_voluntary = 0;
      uint8_t wb_state = 0;
      uint8_t wb_r1_data_req_fired = 0;
      uint8_t wb_r2_data_req_fired = 0;
      uint8_t wb_r1_data_req_cnt = 0;
      uint8_t wb_r2_data_req_cnt = 0;
      uint8_t wb_data_req_cnt = 0;
      llmcpp::DArr<uint64_t, kRefillCycles> wb_buffer;
      uint8_t wb_acked = 0;

      // BoomProbeUnit
      uint8_t prober_state = 0;
      uint8_t prober_req_param = 0;
      uint8_t prober_req_size = 0;
      uint8_t prober_req_source = 0;
      uint32_t prober_req_address = 0;
      uint8_t prober_way_en = 0;
      uint8_t prober_old_coh_state = 0;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // WritebackUnit combinational outputs (from q)
      bool wb_req_ready = false;
      bool wb_idx_valid = false;
      bool wb_meta_read_valid = false;
      bool wb_data_req_valid = false;
      uint16_t wb_data_req_addr = 0;
      bool wb_lsu_release_valid = false;
      bool wb_release_valid = false;
      uint8_t wb_release_opcode = 0;
      uint64_t wb_data_resp = 0;

      // ProbeUnit combinational outputs (from q)
      bool prober_req_ready = false;
      bool prober_meta_read_valid = false;
      uint8_t prober_meta_read_idx = 0;
      uint32_t prober_meta_read_tag = 0;
      bool prober_meta_write_valid = false;
      uint8_t prober_meta_write_idx = 0;
      uint8_t prober_meta_write_coh = 0;
      uint32_t prober_meta_write_tag = 0;
      bool prober_wb_req_valid = false;
      uint8_t prober_wb_req_param = 0;
      bool prober_mshr_wb_rdy = false;
      bool prober_lsu_release_valid = false;
      bool prober_rep_valid = false;
      bool prober_is_dirty = false;

      // TL-C arbiter combinational (from q)
      bool c_idle = false;
      bool c_winner_1 = false;
      bool auto_out_c_valid = false;
      uint16_t c_beats1 = 0;

      // Metadata/Data array ready & pipeline combinational
      bool meta_write_ready = false;
      bool meta_read_ready = false;
      bool lsu_req_ready = false;
      bool wb_data_req_ready = false;

      // Stage 2 combinational (ph_state -> ph_1 -> ph_2 -> ph_next)
      uint8_t s2_hit_state = 0;
      uint8_t s2_replaced_way_en = 0;
      uint64_t s2_data_word = 0;
      uint64_t amoalu_out = 0;
      bool s2_lr = false;
      bool s2_sc = false;
      bool s2_lrsc_addr_match = false;
      bool s2_sc_fail = false;

      bool s2_tag_match = false;
      bool s2_has_permission = false;
      bool s2_hit = false;
      bool s2_nack_victim = false;
      bool s2_nack_wb = false;
      bool mshrs_req_valid = false;

      bool s2_nack = false;
      bool replace = false;
      bool s2_send_resp = false;
      bool s2_send_nack = false;
      bool s2_store_failed = false;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models BoomNonBlockingDCacheModule (dcache.scala) + BoomWritebackUnit + BoomProbeUnit +
    // L1MetadataArray + BoomDuplicatedDataArray + AMOALU + MaxPeriodFibonacciLFSR + TLArbiter.lowest.
    // ph_state: all state-only outputs (wb, prober, tl_out.c, lsu_release, mshr req/meta_resp, nack bits).
    // ph_0: io_lsu_ordered, io_lsu_perf_release, mshrs__io_replay_ready, mshrs__io_req_0_bits_uop_br_mask.
    // ph_1: io_lsu_perf_acquire, io_lsu_req_ready, mshrs__io_mem_grant_valid, mshrs__io_meta_read_ready, mshrs__io_req_0_valid.
    // ph_2: auto_out_d_ready, io_lsu_resp_0_*, io_lsu_nack_0_valid, mshrs__io_resp_ready.
    // ph_next: updates pipeline s1..s5, SRAMs, meta array, wb, prober, lr/sc, LFSR, TL-C arbiter, perf counters.

    static constexpr uint8_t kM_XRD = 0;
    static constexpr uint8_t kM_XWR = 1;
    static constexpr uint8_t kM_PFR = 2;
    static constexpr uint8_t kM_PFW = 3;
    static constexpr uint8_t kM_XA_SWAP = 4;
    static constexpr uint8_t kM_FLUSH_ALL = 5;
    static constexpr uint8_t kM_XLR = 6;
    static constexpr uint8_t kM_XSC = 7;
    static constexpr uint8_t kM_XA_ADD = 8;
    static constexpr uint8_t kM_XA_XOR = 9;
    static constexpr uint8_t kM_XA_OR = 10;
    static constexpr uint8_t kM_XA_AND = 11;
    static constexpr uint8_t kM_XA_MIN = 12;
    static constexpr uint8_t kM_XA_MAX = 13;
    static constexpr uint8_t kM_XA_MINU = 14;
    static constexpr uint8_t kM_XA_MAXU = 15;
    static constexpr uint8_t kM_FLUSH = 16;
    static constexpr uint8_t kM_PWR = 17;

    static constexpr uint8_t kT_REPLAY = 0;
    static constexpr uint8_t kT_PROBE = 1;
    static constexpr uint8_t kT_WB = 2;
    static constexpr uint8_t kT_MSHR_META_READ = 3;
    static constexpr uint8_t kT_LSU = 4;
    static constexpr uint8_t kT_PREFETCH = 5;

    // dcache.scala / MemoryOpConstants
    LLMCPP_HELPER bool is_write_cmd(uint8_t cmd) {
      return cmd == kM_XWR || cmd == kM_PWR || cmd == kM_XSC || cmd == kM_XA_SWAP ||
             (cmd >= kM_XA_ADD && cmd <= kM_XA_MAXU);
    }

    LLMCPP_HELPER bool is_read_cmd(uint8_t cmd) {
      return cmd == kM_XRD || cmd == kM_FLUSH || cmd == kM_XLR || cmd == kM_XSC ||
             cmd == kM_XA_SWAP || (cmd >= kM_XA_ADD && cmd <= kM_XA_MAXU);
    }

    LLMCPP_HELPER bool is_prefetch_cmd(uint8_t cmd) {
      return cmd == kM_PFR || cmd == kM_PFW;
    }

    // ClientMetadata.onProbe(param) lookup indexed by {(param & 3) << 2 | (coh & 3)}
    struct ProbeResult { bool is_dirty; uint8_t report_param; uint8_t new_coh; };
    LLMCPP_HELPER ProbeResult on_probe(uint8_t param, uint8_t coh, bool tag_matches) {
      static constexpr uint8_t kRepParam[16] = {5, 4, 3, 3,  5, 4, 0, 0,  5, 2, 1, 1,  0, 0, 0, 0};
      static constexpr uint8_t kNewCoh[16]   = {0, 1, 2, 2,  0, 1, 1, 1,  0, 0, 0, 0,  0, 0, 0, 0};
      uint8_t reply_coh = tag_matches ? (coh & 3u) : 0u;
      unsigned idx = ((param & 3u) << 2) | reply_coh;
      bool dirty = tag_matches && (reply_coh == 3u) && (param <= 2u);
      return {dirty, kRepParam[idx], kNewCoh[idx]};
    }

    // ClientMetadata.onAccess(cmd): returns {has_permission, new_coh}
    struct AccessResult { bool has_perm; uint8_t new_coh; };
    LLMCPP_HELPER AccessResult on_access(uint8_t cmd, uint8_t coh) {
      bool wr = is_write_cmd(cmd);
      bool intent = wr || cmd == kM_PFW || cmd == kM_XLR;
      unsigned idx = (wr ? 8u : 0u) | (intent ? 4u : 0u) | (coh & 3u);
      static constexpr bool kPerm[16] = {
        false, true, true, true,
        false, false, true, true,
        false, false, false, false,
        false, false, true, true
      };
      static constexpr uint8_t kNew[16] = {
        0, 1, 2, 3,
        1, 2, 2, 3,
        0, 0, 0, 0,
        1, 2, 3, 3
      };
      return {kPerm[idx], kNew[idx]};
    }

    // AMOALU.scala: StoreGen.mask
    LLMCPP_HELPER uint8_t store_mask(uint64_t addr, uint8_t size) {
      uint8_t res = 1;
      for (unsigned i = 0; i < Q::kWordOffBits; ++i) {
        unsigned shift = 1u << i;
        uint8_t full = ((1u << shift) - 1u) & 0xFFu;
        uint8_t upper = (((addr >> i) & 1u) ? res : 0u) | ((size >= i + 1) ? full : 0u);
        uint8_t lower = ((addr >> i) & 1u) ? 0u : res;
        res = ((upper << shift) | lower) & 0xFFu;
      }
      return res;
    }

    // AMOALU.scala: AMO ALU datapath
    LLMCPP_HELPER uint64_t run_amoalu(uint8_t mask, uint8_t cmd, uint64_t lhs, uint64_t rhs) {
      bool is_max = (cmd == kM_XA_MAX || cmd == kM_XA_MAXU);
      bool is_min = (cmd == kM_XA_MIN || cmd == kM_XA_MINU);
      bool is_add = (cmd == kM_XA_ADD);
      bool logic_and = (cmd == kM_XA_OR || cmd == kM_XA_AND);
      bool logic_xor = (cmd == kM_XA_XOR || cmd == kM_XA_OR);

      uint64_t adder_mask = (mask & 8u) ? ~0ULL : 0xFFFFFFFF7FFFFFFFULL;
      uint64_t adder_out = (lhs & adder_mask) + (rhs & adder_mask);

      bool is_unsigned = (cmd & 2u) != 0;
      bool less = false;
      if (mask & 0x10u) {
        bool l_msb = (lhs >> 63) & 1u;
        bool r_msb = (rhs >> 63) & 1u;
        if (l_msb == r_msb) less = lhs < rhs;
        else less = is_unsigned ? r_msb : l_msb;
      } else {
        uint32_t l32 = lhs & 0xFFFFFFFFu;
        uint32_t r32 = rhs & 0xFFFFFFFFu;
        bool l_msb = (l32 >> 31) & 1u;
        bool r_msb = (r32 >> 31) & 1u;
        if (l_msb == r_msb) less = l32 < r32;
        else less = is_unsigned ? r_msb : l_msb;
      }

      uint64_t minmax = ((less ? is_min : is_max) ? lhs : rhs);
      uint64_t logic_out = (logic_and ? (lhs & rhs) : 0ULL) | (logic_xor ? (lhs ^ rhs) : 0ULL);
      uint64_t out = is_add ? adder_out : ((logic_and || logic_xor) ? logic_out : minmax);

      uint64_t wmask = 0;
      for (unsigned i = 0; i < Q::kWordBytes; ++i) {
        if ((mask >> i) & 1u) wmask |= (0xFFULL << (i * 8u));
      }
      return (wmask & out) | (~wmask & lhs);
    }

    // AMOALU.scala: LoadGen.data
    LLMCPP_HELPER uint64_t run_loadgen(uint8_t size, bool is_signed, uint64_t addr, uint64_t dat, bool zero, bool sc_fail) {
      uint32_t d32 = (addr & 4u) ? ((dat >> 32) & 0xFFFFFFFFu) : (dat & 0xFFFFFFFFu);
      uint16_t d16 = (addr & 2u) ? ((d32 >> 16) & 0xFFFFu) : (d32 & 0xFFFFu);
      uint8_t d8 = zero ? 0u : ((addr & 1u) ? ((d16 >> 8) & 0xFFu) : (d16 & 0xFFu));
      uint64_t res = 0;
      if (size == 0 || zero) {
        uint64_t ext = (is_signed && ((d8 >> 7) & 1u)) ? 0xFFFFFFFFFFFFFF00ULL : 0ULL;
        res = ext | d8;
      } else if (size == 1) {
        uint64_t ext = (is_signed && ((d16 >> 15) & 1u)) ? 0xFFFFFFFFFFFF0000ULL : 0ULL;
        res = ext | d16;
      } else if (size == 2) {
        uint64_t ext = (is_signed && ((d32 >> 31) & 1u)) ? 0xFFFFFFFF00000000ULL : 0ULL;
        res = ext | d32;
      } else {
        res = dat;
      }
      if (sc_fail) res |= 1ULL;
      return res;
    }

    // Store mshrs__io_req_0_bits_uop fields available in Out_S (all 78 except br_mask which is in Out_0)
    LLMCPP_HELPER void store_mshr_req_uop_state(Out_S& out, const boom::MicroOp& v) {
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
    // BoomWritebackUnit combinational outputs
    t.wb_req_ready = (q.wb_state == 0);
    t.wb_idx_valid = (q.wb_state != 0);
    t.wb_meta_read_valid = (q.wb_state == 1) && ((q.wb_data_req_cnt >> 3) == 0);
    t.wb_data_req_valid = t.wb_meta_read_valid;
    t.wb_data_req_addr = ((uint16_t)(q.wb_req_idx & 0x3Fu) << 6) | ((uint16_t)(q.wb_data_req_cnt & 7u) << 3);
    t.wb_lsu_release_valid = (q.wb_state == 2);
    t.wb_release_valid = (q.wb_state == 3) && ((q.wb_data_req_cnt >> 3) == 0);
    t.wb_release_opcode = q.wb_req_voluntary ? 7u : 5u;
    uint32_t wb_r_address = ((q.wb_req_tag & 0xFFFFFu) << 12) | ((uint32_t)(q.wb_req_idx & 0x3Fu) << 6);
    uint64_t wb_release_data = q.wb_buffer[q.wb_data_req_cnt & 7u];
    bool wb_resp = (q.wb_state == 1) && q.wb_r2_data_req_fired && (q.wb_r2_data_req_cnt == (Q::kRefillCycles - 1));

    // BoomProbeUnit combinational outputs
    ProbeResult pr = on_probe(q.prober_req_param, q.prober_old_coh_state, q.prober_way_en != 0);
    t.prober_is_dirty = pr.is_dirty;
    t.prober_req_ready = (q.prober_state == 0);
    t.prober_meta_read_valid = (q.prober_state == 1);
    t.prober_meta_read_idx = (q.prober_req_address >> Q::kBlockOffBits) & 0x3Fu;
    t.prober_meta_read_tag = (q.prober_req_address >> Q::kUntagBits) & 0xFFFFFu;
    t.prober_lsu_release_valid = (q.prober_state == 5);
    t.prober_rep_valid = (q.prober_state == 6);
    t.prober_wb_req_valid = (q.prober_state == 7);
    t.prober_wb_req_param = pr.report_param;
    t.prober_meta_write_valid = (q.prober_state == 9);
    t.prober_meta_write_idx = (q.prober_req_address >> Q::kBlockOffBits) & 0x3Fu;
    t.prober_meta_write_coh = pr.new_coh;
    t.prober_meta_write_tag = (q.prober_req_address >> Q::kUntagBits) & 0xFFFFFu;
    t.prober_mshr_wb_rdy = !(q.prober_state == 6 || q.prober_state == 7 || q.prober_state == 8 ||
                             q.prober_state == 9 || q.prober_state == 10);

    // TLArbiter.lowest(tl_out.c, wb.io.release, prober.io.rep)
    t.c_idle = (q.beats_left == 0);
    t.c_winner_1 = !t.wb_release_valid && t.prober_rep_valid;
    bool mux0 = t.c_idle ? t.wb_release_valid : (q.c_state_0 != 0);
    bool mux1 = t.c_idle ? t.c_winner_1 : (q.c_state_1 != 0);
    t.auto_out_c_valid = t.c_idle ? (t.wb_release_valid || t.prober_rep_valid)
                                  : ((q.c_state_0 && t.wb_release_valid) || (q.c_state_1 && t.prober_rep_valid));
    uint8_t c_opcode = (mux0 ? t.wb_release_opcode : 0u) | (mux1 ? 4u : 0u);
    uint8_t c_size = (mux0 ? 6u : 0u) | (mux1 ? (q.prober_req_size & 0xFu) : 0u);
    t.c_beats1 = (c_opcode & 1u) ? ((~(0xFFFu << c_size) >> 3) & 0x1FFu) : 0u;
    out.auto_out_c_valid = t.auto_out_c_valid;
    out.auto_out_c_bits_opcode = c_opcode;
    out.auto_out_c_bits_param = (mux0 ? (q.wb_req_param & 7u) : 0u) | (mux1 ? (pr.report_param & 7u) : 0u);
    out.auto_out_c_bits_size = c_size;
    out.auto_out_c_bits_source = (mux0 ? 2u : 0u) | (mux1 ? (q.prober_req_source & 3u) : 0u);
    out.auto_out_c_bits_address = (mux0 ? wb_r_address : 0u) | (mux1 ? q.prober_req_address : 0u);
    out.auto_out_c_bits_data = mux0 ? wb_release_data : 0ULL;

    // lsu_release_arb & TL-B ready
    out.io_lsu_release_valid = t.wb_lsu_release_valid || t.prober_lsu_release_valid;
    out.io_lsu_release_bits_address = t.wb_lsu_release_valid ? wb_r_address : q.prober_req_address;
    out.auto_out_b_ready = t.prober_req_ready && (q.lrsc_count <= Q::kLrscBackoff);

    // MSHR state-only ports
    t.meta_write_ready = (q.meta_rst_cnt >= boom_cfg::kNSets);
    out.mshrs__io_meta_write_ready = t.meta_write_ready;
    out.mshrs__io_refill_ready = (q.s3_valid == 0);
    out.mshrs__io_wb_req_ready = !t.prober_wb_req_valid && t.wb_req_ready;
    out.mshrs__io_wb_resp = wb_resp;
    out.mshrs__io_prober_state_valid = (q.prober_state != 0);
    out.mshrs__io_prober_state_bits = q.prober_req_address;
    out.mshrs__io_meta_resp_valid = !q.s2_nack_hit || t.prober_mshr_wb_rdy;
    uint8_t meta_resp_coh = 0;
    for (unsigned w = 0; w < boom_cfg::kNWays; ++w) {
      if ((q.s2_tag_match_way >> w) & 1u) meta_resp_coh |= q.mshrs_meta_resp_coh[w];
    }
    out.mshrs__io_meta_resp_bits_coh_state = meta_resp_coh & 3u;

    // Stage 2 state-only signals & MSHR req bits
    uint8_t hit_state = 0;
    for (unsigned w = 0; w < boom_cfg::kNWays; ++w) {
      if ((q.s2_tag_match_way >> w) & 1u) hit_state |= q.s2_hit_state_coh[w];
    }
    t.s2_hit_state = hit_state & 3u;
    t.s2_replaced_way_en = chisel::UIntToOH<boom_cfg::kNWays>(q.s2_replaced_way_en_reg);
    uint8_t repl_coh = 0;
    uint32_t repl_tag = 0;
    for (unsigned w = 0; w < boom_cfg::kNWays; ++w) {
      if ((t.s2_replaced_way_en >> w) & 1u) {
        repl_coh |= q.s2_repl_meta_coh[w];
        repl_tag |= q.s2_repl_meta_tag[w];
      }
    }
    bool tag_match = (q.s2_tag_match_way != 0);
    out.mshrs__io_req_0_bits_addr = q.s2_req_addr;
    out.mshrs__io_req_0_bits_data = q.s2_req_data;
    out.mshrs__io_req_0_bits_is_hella = q.s2_req_is_hella;
    out.mshrs__io_req_0_bits_tag_match = tag_match;
    out.mshrs__io_req_0_bits_old_meta_coh_state = tag_match ? t.s2_hit_state : (repl_coh & 3u);
    out.mshrs__io_req_0_bits_old_meta_tag = repl_tag & 0xFFFFFu;
    out.mshrs__io_req_0_bits_way_en = tag_match ? q.s2_tag_match_way : t.s2_replaced_way_en;
    out.mshrs__io_req_is_probe_0 = (q.s2_type == kT_PROBE) && (q.s2_valid != 0);
    store_mshr_req_uop_state(out, q.s2_req_uop);

    // LSU nack bits
    out.io_lsu_nack_0_bits_is_hella = q.s2_req_is_hella;
    BoomNonBlockingDCache_glue_io::store_io_lsu_nack_0_bits_uop(out, q.s2_req_uop);

    // Data resp mux, store->load bypass, AMOALU, LR/SC
    uint64_t wb_dresp = 0;
    for (unsigned w = 0; w < boom_cfg::kNWays; ++w) {
      if ((q.s2_tag_match_way >> w) & 1u) wb_dresp |= q.data_resp_reg[w];
    }
    t.wb_data_resp = wb_dresp;
    bool b3 = q.s3_valid && ((q.s2_req_addr >> Q::kWordOffBits) == (q.s3_req_addr >> Q::kWordOffBits));
    bool b4 = q.s4_valid && ((q.s2_req_addr >> Q::kWordOffBits) == (q.s4_req_addr >> Q::kWordOffBits));
    bool b5 = q.s5_valid && ((q.s2_req_addr >> Q::kWordOffBits) == (q.s5_req_addr >> Q::kWordOffBits));
    t.s2_data_word = b3 ? q.s3_req_data : (b4 ? q.s4_req_data : (b5 ? q.s5_req_data : t.wb_data_resp));
    t.amoalu_out = run_amoalu(store_mask(q.s2_req_addr, q.s2_req_uop.mem_size),
                              q.s2_req_uop.mem_cmd, t.s2_data_word, q.s2_req_data);
    t.s2_lr = (q.s2_req_uop.mem_cmd == kM_XLR) && (!q.s2_lr_reg || q.s2_type == kT_REPLAY);
    t.s2_sc = (q.s2_req_uop.mem_cmd == kM_XSC) && (!q.s2_sc_reg || q.s2_type == kT_REPLAY);
    t.s2_lrsc_addr_match = (q.lrsc_count > Q::kLrscBackoff) &&
                           (q.lrsc_addr == (q.s2_req_addr >> Q::kBlockOffBits));
    t.s2_sc_fail = t.s2_sc && !t.s2_lrsc_addr_match;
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
    t.meta_read_ready = t.meta_write_ready && !in.mshrs__io_meta_write_valid && !t.prober_meta_write_valid;
    out.io_lsu_ordered = in.mshrs__io_fence_rdy && !q.s1_valid && !q.s2_valid;
    out.io_lsu_perf_release = ((q.perf_rel_cnt == 1) || (t.c_beats1 == 0)) && in.auto_out_c_ready && t.auto_out_c_valid;
    out.mshrs__io_replay_ready = t.meta_read_ready;
    out.mshrs__io_req_0_bits_uop_br_mask = q.s2_req_uop.br_mask & ~in.io_lsu_brupdate_b1_resolve_mask;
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
    uint16_t acq_beats1 = (in.mshrs__io_mem_acquire_bits_opcode & 4u)
                            ? 0u
                            : ((~(0xFFFu << in.mshrs__io_mem_acquire_bits_size) >> 3) & 0x1FFu);
    out.io_lsu_perf_acquire = ((q.perf_acq_cnt == 1) || (acq_beats1 == 0)) &&
                              in.auto_out_a_ready && in.mshrs__io_mem_acquire_valid;

    bool mr_rdy_thru_wb = t.meta_read_ready && !in.mshrs__io_replay_valid &&
                          !t.prober_meta_read_valid && !t.wb_meta_read_valid;
    out.mshrs__io_meta_read_ready = mr_rdy_thru_wb;

    bool mr_in4_ready = mr_rdy_thru_wb && !in.mshrs__io_meta_read_valid;
    bool dr_in1_ready = !in.mshrs__io_replay_valid;
    bool dr_in2_ready = dr_in1_ready && !t.wb_data_req_valid;
    t.wb_data_req_ready = (t.meta_read_ready && !in.mshrs__io_replay_valid && !t.prober_meta_read_valid) && dr_in1_ready;
    t.lsu_req_ready = mr_in4_ready && dr_in2_ready;
    out.io_lsu_req_ready = t.lsu_req_ready;

    out.mshrs__io_mem_grant_valid = (in.auto_out_d_bits_source != boom_cfg::kNMSHRs) && in.auto_out_d_valid;

    // Stage 2 hit & MSHR request valid
    t.s2_tag_match = (q.s2_tag_match_way != 0);
    AccessResult acc = on_access(q.s2_req_uop.mem_cmd, t.s2_hit_state);
    t.s2_has_permission = acc.has_perm;
    t.s2_hit = (t.s2_tag_match && t.s2_has_permission &&
                (t.s2_hit_state == acc.new_coh) && !in.mshrs__io_block_hit_0) ||
               (q.s2_type == kT_REPLAY) || (q.s2_type == kT_WB);
    t.s2_nack_victim = q.s2_valid && t.s2_hit && in.mshrs__io_secondary_miss_0;
    t.s2_nack_wb = q.s2_valid && !t.s2_hit && q.s2_wb_idx_matches;

    bool cmd_ok = is_prefetch_cmd(q.s2_req_uop.mem_cmd) ||
                  is_read_cmd(q.s2_req_uop.mem_cmd) ||
                  is_write_cmd(q.s2_req_uop.mem_cmd);
    bool br_killed = (in.io_lsu_brupdate_b1_mispredict_mask & q.s2_req_uop.br_mask) != 0;
    bool xcpt_killed = in.io_lsu_exception && q.s2_req_uop.uses_ldq;
    t.mshrs_req_valid = q.s2_valid && !t.s2_hit && !q.s2_nack_hit && !t.s2_nack_victim &&
                        !t.s2_nack_wb && (q.s2_type == kT_LSU || q.s2_type == kT_PREFETCH) &&
                        !br_killed && !xcpt_killed && cmd_ok;
    out.mshrs__io_req_0_valid = t.mshrs_req_valid;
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
    out.auto_out_d_ready = (in.auto_out_d_bits_source == boom_cfg::kNMSHRs) || in.mshrs__io_mem_grant_ready;

    bool s2_nack_miss = q.s2_valid && !t.s2_hit && !in.mshrs__io_req_0_ready;
    t.s2_nack = (s2_nack_miss || q.s2_nack_hit || t.s2_nack_victim || t.s2_nack_wb) &&
                (q.s2_type != kT_REPLAY);
    t.replace = in.mshrs__io_req_0_ready && t.mshrs_req_valid;
    t.s2_send_resp = q.s2_send_resp_reg && !t.s2_nack &&
                     (t.s2_hit || (t.replace && is_write_cmd(q.s2_req_uop.mem_cmd) &&
                                   !is_read_cmd(q.s2_req_uop.mem_cmd)));
    t.s2_send_nack = q.s2_send_nack_reg && t.s2_nack;
    t.s2_store_failed = q.s2_valid && t.s2_send_nack && q.s2_req_uop.uses_stq;

    bool cache_resp_valid = q.s2_valid && t.s2_send_resp;
    out.mshrs__io_resp_ready = !cache_resp_valid;

    bool s2_br_killed = (in.io_lsu_brupdate_b1_mispredict_mask & q.s2_req_uop.br_mask) != 0;
    bool s2_xcpt_killed = in.io_lsu_exception && q.s2_req_uop.uses_ldq;
    out.io_lsu_nack_0_valid = q.s2_valid && t.s2_send_nack && !s2_xcpt_killed && !s2_br_killed;

    boom::MicroOp mshr_resp_uop{};
    BoomNonBlockingDCache_glue_io::load_mshrs__io_resp_bits_uop(in, mshr_resp_uop);
    bool resp_valid = cache_resp_valid ? true : (in.mshrs__io_resp_valid != 0);
    const boom::MicroOp& resp_uop = cache_resp_valid ? q.s2_req_uop : mshr_resp_uop;
    bool resp_br_killed = (in.io_lsu_brupdate_b1_mispredict_mask & resp_uop.br_mask) != 0;
    bool resp_xcpt_killed = in.io_lsu_exception && resp_uop.uses_ldq;
    out.io_lsu_resp_0_valid = resp_valid && !resp_xcpt_killed && !resp_br_killed;
    BoomNonBlockingDCache_glue_io::store_io_lsu_resp_0_bits_uop(out, resp_uop);
    out.io_lsu_resp_0_bits_is_hella = cache_resp_valid ? q.s2_req_is_hella : in.mshrs__io_resp_bits_is_hella;
    out.io_lsu_resp_0_bits_data = cache_resp_valid
        ? run_loadgen(q.s2_req_uop.mem_size, q.s2_req_uop.mem_signed, q.s2_req_addr,
                      t.s2_data_word, t.s2_sc, t.s2_sc_fail)
        : in.mshrs__io_resp_bits_data;
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // --- Stage 0 -> Stage 1 ---
    bool lsu_req_fire = t.lsu_req_ready && in.io_lsu_req_valid;
    bool replay_fire = t.meta_read_ready && in.mshrs__io_replay_valid;
    bool wb_fire = t.wb_data_req_ready && t.wb_meta_read_valid;
    bool prober_fire = t.meta_read_ready && !in.mshrs__io_replay_valid && t.prober_meta_read_valid;
    bool mshr_meta_read_fire = t.meta_read_ready && !in.mshrs__io_replay_valid &&
                               !t.prober_meta_read_valid && !t.wb_meta_read_valid &&
                               in.mshrs__io_meta_read_valid;
    bool any_other = wb_fire || prober_fire || mshr_meta_read_fire;

    boom::MicroOp s0_uop{};
    if (lsu_req_fire) {
      BoomNonBlockingDCache_glue_io::load_io_lsu_req_bits_0_bits_uop(in, s0_uop);
    } else if (any_other) {
      s0_uop.dst_rtype = boom::RT_X;
    } else {
      BoomNonBlockingDCache_glue_io::load_mshrs__io_replay_bits_uop(in, s0_uop);
    }
    d.s1_req_uop = s0_uop;
    d.s1_req_uop.br_mask = s0_uop.br_mask & ~in.io_lsu_brupdate_b1_resolve_mask;

    if (lsu_req_fire) {
      d.s1_req_addr = in.io_lsu_req_bits_0_bits_addr;
      d.s1_req_data = in.io_lsu_req_bits_0_bits_data;
      d.s1_req_is_hella = in.io_lsu_req_bits_0_bits_is_hella;
    } else if (wb_fire) {
      d.s1_req_addr = ((uint64_t)(q.wb_req_tag & 0xFFFFFu) << 12) | t.wb_data_req_addr;
      d.s1_req_data = 0;
      d.s1_req_is_hella = 0;
    } else if (prober_fire) {
      d.s1_req_addr = ((uint64_t)t.prober_meta_read_tag << 12) | ((uint64_t)t.prober_meta_read_idx << 6);
      d.s1_req_data = 0;
      d.s1_req_is_hella = 0;
    } else if (mshr_meta_read_fire) {
      d.s1_req_addr = ((uint64_t)in.mshrs__io_meta_read_bits_tag << 12) |
                      ((uint64_t)in.mshrs__io_meta_read_bits_idx << 6);
      d.s1_req_data = 0;
      d.s1_req_is_hella = 0;
    } else {
      d.s1_req_addr = in.mshrs__io_replay_bits_addr;
      d.s1_req_data = in.mshrs__io_replay_bits_data;
      d.s1_req_is_hella = in.mshrs__io_replay_bits_is_hella;
    }

    d.s1_send_resp_or_nack = lsu_req_fire
        ? in.io_lsu_req_bits_0_valid
        : (replay_fire && is_read_cmd(in.mshrs__io_replay_bits_uop_mem_cmd));
    d.s1_type = lsu_req_fire ? kT_LSU
              : (wb_fire ? kT_WB
              : (prober_fire ? kT_PROBE
              : (mshr_meta_read_fire ? kT_MSHR_META_READ : kT_REPLAY)));
    d.s1_mshr_meta_read_way_en = in.mshrs__io_meta_read_bits_way_en;
    d.s1_replay_way_en = in.mshrs__io_replay_bits_way_en;
    d.s1_wb_way_en = q.wb_req_way_en;

    bool s0_valid = lsu_req_fire ? (in.io_lsu_req_bits_0_valid != 0)
                                 : (replay_fire || wb_fire || prober_fire || mshr_meta_read_fire);
    if (in.reset) {
      d.s1_valid = 0;
    } else {
      bool s0_br_killed = (in.io_lsu_brupdate_b1_mispredict_mask & s0_uop.br_mask) != 0;
      bool s0_xcpt_killed = in.io_lsu_exception && s0_uop.uses_ldq;
      bool s0_st_killed = t.s2_store_failed && lsu_req_fire && s0_uop.uses_stq;
      d.s1_valid = s0_valid && !s0_br_killed && !s0_xcpt_killed && !s0_st_killed;
    }

    // --- Stage 1 -> Stage 2 ---
    d.s2_req_uop = q.s1_req_uop;
    d.s2_req_uop.br_mask = q.s1_req_uop.br_mask & ~in.io_lsu_brupdate_b1_resolve_mask;
    d.s2_req_addr = q.s1_req_addr;
    d.s2_req_data = q.s1_req_data;
    d.s2_req_is_hella = q.s1_req_is_hella;
    d.s2_type = q.s1_type;
    {
      bool s1_br_killed = (in.io_lsu_brupdate_b1_mispredict_mask & q.s1_req_uop.br_mask) != 0;
      bool s1_xcpt_killed = in.io_lsu_exception && q.s1_req_uop.uses_ldq;
      bool s1_st_killed = t.s2_store_failed && (q.s1_type == kT_LSU) && q.s1_req_uop.uses_stq;
      d.s2_valid = q.s1_valid && !in.io_lsu_s1_kill_0 && !s1_br_killed && !s1_xcpt_killed && !s1_st_killed;
    }

    // Metadata array read output (tag_array_64x88)
    Q::MetaEntry meta_resp{};
    if (q.meta_rw0_en_d0 && !q.meta_rw0_rmode_d0) {
      meta_resp = q.meta_arr[q.meta_rw0_raddr_d0 & 0x3Fu];
    }

    if (q.s1_type == kT_REPLAY) {
      d.s2_tag_match_way = q.s1_replay_way_en;
    } else if (q.s1_type == kT_WB) {
      d.s2_tag_match_way = q.s1_wb_way_en;
    } else if (q.s1_type == kT_MSHR_META_READ) {
      d.s2_tag_match_way = q.s1_mshr_meta_read_way_en;
    } else {
      uint8_t tm = 0;
      uint64_t s1_tag = q.s1_req_addr >> Q::kUntagBits;
      for (unsigned w = 0; w < boom_cfg::kNWays; ++w) {
        if ((uint64_t{meta_resp.tag[w]} == s1_tag) && (meta_resp.coh[w] != 0)) {
          tm |= (1u << w);
        }
      }
      d.s2_tag_match_way = tm;
    }
    for (unsigned w = 0; w < boom_cfg::kNWays; ++w) {
      d.s2_hit_state_coh.at(w) = meta_resp.coh[w];
      d.s2_repl_meta_coh.at(w) = meta_resp.coh[w];
      d.s2_repl_meta_tag.at(w) = meta_resp.tag[w];
      d.mshrs_meta_resp_coh.at(w) = meta_resp.coh[w];
    }

    d.s2_wb_idx_matches = (((q.s1_req_addr >> Q::kBlockOffBits) & 0x3Fu) == q.wb_req_idx) && t.wb_idx_valid;
    bool s1_nack = (((q.s1_req_addr >> Q::kBlockOffBits) & 0x3Fu) == t.prober_meta_write_idx) && !t.prober_req_ready;
    d.s2_lr_reg = s1_nack;
    d.s2_sc_reg = s1_nack;
    d.s2_nack_hit = s1_nack;
    d.s2_send_resp_reg = q.s1_send_resp_or_nack;
    d.s2_send_nack_reg = q.s1_send_resp_or_nack;
    d.s2_replaced_way_en_reg = q.lfsr_state & 3u;

    // --- Stage 2 -> Stage 3..5 ---
    d.s3_req_addr = q.s2_req_addr;
    d.s3_req_data = t.amoalu_out;
    d.s3_valid = q.s2_valid && t.s2_hit && is_write_cmd(q.s2_req_uop.mem_cmd) &&
                 !t.s2_sc_fail && !t.s2_send_nack;
    d.s3_way = q.s2_tag_match_way;
    d.s4_req_addr = q.s3_req_addr;
    d.s4_req_data = q.s3_req_data;
    d.s4_valid = q.s3_valid;
    d.s5_req_addr = q.s4_req_addr;
    d.s5_req_data = q.s4_req_data;
    d.s5_valid = q.s4_valid;

    // --- LR/SC ---
    bool lrsc_hit_exec = q.s2_valid && ((q.s2_type == kT_LSU && t.s2_hit && !t.s2_nack) ||
                                        (q.s2_type == kT_REPLAY && q.s2_req_uop.mem_cmd != kM_FLUSH_ALL));
    if (lrsc_hit_exec && t.s2_lr) {
      d.lrsc_addr = (q.s2_req_addr >> Q::kBlockOffBits) & 0x3FFFFFFFFULL;
    }
    if (in.reset) {
      d.lrsc_count = 0;
    } else if (q.s2_valid && (q.s2_type == kT_LSU) && !t.s2_hit &&
               !(t.s2_has_permission && t.s2_tag_match) && t.s2_lrsc_addr_match && !t.s2_nack) {
      d.lrsc_count = 0;
    } else if (lrsc_hit_exec) {
      if (q.lrsc_count != 0) d.lrsc_count = 0;
      else if (t.s2_lr) d.lrsc_count = Q::kLrscCycles - 1;
    } else if (q.lrsc_count != 0) {
      d.lrsc_count = q.lrsc_count - 1;
    }

    // --- LFSR ---
    if (in.reset) {
      d.lfsr_state = 1;
    } else if (t.replace) {
      uint16_t b = ((q.lfsr_state >> 10) ^ (q.lfsr_state >> 12) ^
                    (q.lfsr_state >> 13) ^ (q.lfsr_state >> 15)) & 1u;
      d.lfsr_state = ((q.lfsr_state << 1) & 0xFFFFu) | b;
    }

    // --- L1MetadataArray + tag_array_64x88 ---
    bool meta_rst = (q.meta_rst_cnt < boom_cfg::kNSets);
    bool meta_wr_valid = !meta_rst && (in.mshrs__io_meta_write_valid || t.prober_meta_write_valid);
    bool meta_wen = meta_rst || meta_wr_valid;
    uint8_t mw_idx = in.mshrs__io_meta_write_valid ? in.mshrs__io_meta_write_bits_idx : t.prober_meta_write_idx;
    uint8_t mw_way = in.mshrs__io_meta_write_valid ? in.mshrs__io_meta_write_bits_way_en : q.prober_way_en;
    uint8_t mw_coh = in.mshrs__io_meta_write_valid ? in.mshrs__io_meta_write_bits_data_coh_state : t.prober_meta_write_coh;
    uint32_t mw_tag = in.mshrs__io_meta_write_valid ? in.mshrs__io_meta_write_bits_data_tag : t.prober_meta_write_tag;

    bool mr_valid = in.mshrs__io_replay_valid || t.prober_meta_read_valid ||
                    t.wb_meta_read_valid || in.mshrs__io_meta_read_valid || in.io_lsu_req_valid;
    uint8_t mr_idx = in.mshrs__io_replay_valid ? ((in.mshrs__io_replay_bits_addr >> Q::kBlockOffBits) & 0x3Fu)
                   : (t.prober_meta_read_valid ? t.prober_meta_read_idx
                   : (t.wb_meta_read_valid ? (q.wb_req_idx & 0x3Fu)
                   : (in.mshrs__io_meta_read_valid ? in.mshrs__io_meta_read_bits_idx
                   : (in.io_lsu_req_valid ? ((in.io_lsu_req_bits_0_bits_addr >> Q::kBlockOffBits) & 0x3Fu) : 0u))));

    uint8_t rw0_addr = meta_wen ? (meta_rst ? (q.meta_rst_cnt & 0x3Fu) : mw_idx) : mr_idx;
    bool rw0_en = (!meta_wen && mr_valid) || meta_wen;
    d.meta_rw0_raddr_d0 = rw0_addr;
    d.meta_rw0_en_d0 = rw0_en;
    d.meta_rw0_rmode_d0 = meta_wen;
    if (rw0_en && meta_wen) {
      uint8_t wmask = meta_rst ? 0xFu : mw_way;
      uint8_t wcoh = meta_rst ? 0u : mw_coh;
      uint32_t wtag = meta_rst ? 0u : mw_tag;
      d.meta_arr.update(rw0_addr, [&](auto& entry) {
        for (unsigned w = 0; w < boom_cfg::kNWays; ++w) {
          if ((wmask >> w) & 1u) {
            entry.coh[w] = wcoh;
            entry.tag[w] = wtag;
          }
        }
      });
    }
    if (in.reset) {
      d.meta_rst_cnt = 0;
    } else if (meta_rst) {
      d.meta_rst_cnt = q.meta_rst_cnt + 1;
    }

    // --- BoomDuplicatedDataArray + array_512x64 ---
    for (unsigned w = 0; w < boom_cfg::kNWays; ++w) {
      d.data_resp_reg.at(w) = ((q.data_r0_en >> w) & 1u) ? q.data_sram.read_way(w, q.data_r0_addr) : 0ULL;
    }
    bool dr_out_valid = in.mshrs__io_replay_valid || t.wb_data_req_valid || in.io_lsu_req_valid;
    bool dr_bits_valid = in.mshrs__io_replay_valid || t.wb_data_req_valid || in.io_lsu_req_bits_0_valid;
    bool dr_valid = dr_out_valid && dr_bits_valid;
    uint8_t dr_way_en = in.mshrs__io_replay_valid ? in.mshrs__io_replay_bits_way_en
                      : (t.wb_data_req_valid ? q.wb_req_way_en : 0xFu);
    uint16_t dr_addr = (in.mshrs__io_replay_valid ? (in.mshrs__io_replay_bits_addr & 0xFFFu)
                      : (t.wb_data_req_valid ? t.wb_data_req_addr
                      : (in.io_lsu_req_bits_0_bits_addr & 0xFFFu))) >> Q::kWordOffBits;
    d.data_r0_en = dr_valid ? (dr_way_en & 0xFu) : 0u;
    d.data_r0_addr = dr_addr;

    bool dw_valid = q.s3_valid || in.mshrs__io_refill_valid;
    uint8_t dw_way_en = q.s3_valid ? q.s3_way : in.mshrs__io_refill_bits_way_en;
    uint16_t dw_addr = (q.s3_valid ? (q.s3_req_addr & 0xFFFu) : in.mshrs__io_refill_bits_addr) >> Q::kWordOffBits;
    uint64_t dw_data = q.s3_valid ? q.s3_req_data : in.mshrs__io_refill_bits_data;
    if (dw_valid) {
      for (unsigned w = 0; w < boom_cfg::kNWays; ++w) {
        if ((dw_way_en >> w) & 1u) {
          d.data_sram.write_way(w, dw_addr, dw_data);
        }
      }
    }

    // --- BoomWritebackUnit ---
    bool wb_arb_valid = t.prober_wb_req_valid || in.mshrs__io_wb_req_valid;
    bool wb_req_fire = t.wb_req_ready && wb_arb_valid;
    bool wb_read_fire = t.wb_data_req_ready && t.wb_data_req_valid;
    bool wb_lsu_rel_fire = in.io_lsu_release_ready && t.wb_lsu_release_valid;
    bool wb_rel_ready = in.auto_out_c_ready && (t.c_idle || (q.c_state_0 != 0));
    bool wb_rel_fire = wb_rel_ready && t.wb_release_valid;
    bool node_d_ready = (in.auto_out_d_bits_source == boom_cfg::kNMSHRs) || in.mshrs__io_mem_grant_ready;
    bool wb_mem_grant = node_d_ready && in.auto_out_d_valid && (in.auto_out_d_bits_source == boom_cfg::kNMSHRs);

    if (wb_req_fire) {
      if (t.prober_wb_req_valid) {
        d.wb_req_tag = t.prober_meta_write_tag;
        d.wb_req_idx = t.prober_meta_write_idx;
        d.wb_req_param = t.prober_wb_req_param;
        d.wb_req_way_en = q.prober_way_en;
        d.wb_req_voluntary = 0;
      } else {
        d.wb_req_tag = in.mshrs__io_wb_req_bits_tag;
        d.wb_req_idx = in.mshrs__io_wb_req_bits_idx;
        d.wb_req_param = in.mshrs__io_wb_req_bits_param;
        d.wb_req_way_en = in.mshrs__io_wb_req_bits_way_en;
        d.wb_req_voluntary = in.mshrs__io_wb_req_bits_voluntary;
      }
    }
    if (q.wb_state == 1) {
      d.wb_r1_data_req_cnt = wb_read_fire ? q.wb_data_req_cnt : 0u;
      d.wb_r2_data_req_cnt = q.wb_r1_data_req_cnt;
      if (q.wb_r2_data_req_fired) {
        d.wb_buffer.set(q.wb_r2_data_req_cnt & 7u, t.wb_data_resp);
      }
    }
    if (in.reset) {
      d.wb_state = 0;
      d.wb_r1_data_req_fired = 0;
      d.wb_r2_data_req_fired = 0;
      d.wb_data_req_cnt = 0;
      d.wb_acked = 0;
    } else {
      if (q.wb_state == 0) {
        if (wb_req_fire) {
          d.wb_state = 1;
          d.wb_data_req_cnt = 0;
        }
        d.wb_acked = !wb_req_fire && (q.wb_acked != 0);
      } else if (q.wb_state == 1) {
        d.wb_r1_data_req_fired = wb_read_fire;
        d.wb_r2_data_req_fired = q.wb_r1_data_req_fired;
        if (q.wb_r2_data_req_fired && (q.wb_r2_data_req_cnt == (Q::kRefillCycles - 1))) {
          d.wb_state = 2;
          d.wb_data_req_cnt = 0;
        } else if (wb_read_fire) {
          d.wb_data_req_cnt = (q.wb_data_req_cnt + 1) & 0xFu;
        }
      } else if (q.wb_state == 2) {
        if (wb_lsu_rel_fire) d.wb_state = 3;
      } else if (q.wb_state == 3) {
        if (wb_mem_grant) d.wb_acked = 1;
        if (wb_rel_fire) {
          d.wb_data_req_cnt = (q.wb_data_req_cnt + 1) & 0xFu;
          if (q.wb_data_req_cnt == (Q::kRefillCycles - 1)) {
            d.wb_state = q.wb_req_voluntary ? 4 : 0;
          }
        }
      } else if (q.wb_state == 4) {
        if (wb_mem_grant) d.wb_acked = 1;
        if (q.wb_acked) d.wb_state = 0;
      }
    }

    // --- BoomProbeUnit ---
    bool prober_req_valid = in.auto_out_b_valid && (q.lrsc_count <= Q::kLrscBackoff);
    bool prober_req_fire = t.prober_req_ready && prober_req_valid;
    if (prober_req_fire) {
      d.prober_req_param = in.auto_out_b_bits_param;
      d.prober_req_size = in.auto_out_b_bits_size;
      d.prober_req_source = in.auto_out_b_bits_source;
      d.prober_req_address = in.auto_out_b_bits_address;
    }
    if (q.prober_state == 3) {
      d.prober_way_en = q.s2_tag_match_way;
      d.prober_old_coh_state = t.s2_hit_state;
    }
    if (in.reset) {
      d.prober_state = 0;
    } else {
      bool meta_read_in1_ready = t.meta_read_ready && !in.mshrs__io_replay_valid;
      bool prober_wb_rdy = (t.prober_meta_write_idx != q.wb_req_idx) || !t.wb_idx_valid;
      bool lsu_rel_in1_ready = !t.wb_lsu_release_valid && in.io_lsu_release_ready;
      bool prober_rep_ready = in.auto_out_c_ready && (t.c_idle ? !t.wb_release_valid : (q.c_state_1 != 0));
      bool meta_wr_in1_ready = !in.mshrs__io_meta_write_valid && t.meta_write_ready;

      if (q.prober_state == 0) {
        if (prober_req_fire) d.prober_state = 1;
      } else if (q.prober_state == 1) {
        if (meta_read_in1_ready) d.prober_state = 2;
      } else if (q.prober_state == 2) {
        d.prober_state = 3;
      } else if (q.prober_state == 3) {
        d.prober_state = (in.mshrs__io_probe_rdy && prober_wb_rdy) ? 4 : 1;
      } else if (q.prober_state == 4) {
        d.prober_state = ((q.prober_way_en != 0) && t.prober_is_dirty) ? 7 : 5;
      } else if (q.prober_state == 5) {
        if (lsu_rel_in1_ready) d.prober_state = 6;
      } else if (q.prober_state == 6) {
        if (prober_rep_ready) d.prober_state = (q.prober_way_en != 0) ? 9 : 0;
      } else if (q.prober_state == 7) {
        if (t.wb_req_ready) d.prober_state = 8;
      } else if (q.prober_state == 8) {
        if (t.wb_req_ready) d.prober_state = 9;
      } else if (q.prober_state == 9) {
        if (meta_wr_in1_ready) d.prober_state = 10;
      } else if (q.prober_state == 10) {
        d.prober_state = 0;
      }
    }

    // --- TL-C arbiter & perf counters ---
    if (in.reset) {
      d.beats_left = 0;
      d.c_state_0 = 0;
      d.c_state_1 = 0;
      d.perf_rel_cnt = 0;
      d.perf_acq_cnt = 0;
    } else {
      bool out_c_fire = in.auto_out_c_ready && t.auto_out_c_valid;
      if (t.c_idle && in.auto_out_c_ready) {
        d.beats_left = (t.wb_release_valid && (t.wb_release_opcode & 1u)) ? 7u : 0u;
      } else {
        d.beats_left = (q.beats_left - (out_c_fire ? 1u : 0u)) & 0x1FFu;
      }
      if (t.c_idle) {
        d.c_state_0 = t.wb_release_valid;
        d.c_state_1 = t.c_winner_1;
      }
      if (out_c_fire) {
        d.perf_rel_cnt = (q.perf_rel_cnt == 0) ? t.c_beats1 : ((q.perf_rel_cnt - 1) & 0x1FFu);
      }
      if (in.auto_out_a_ready && in.mshrs__io_mem_acquire_valid) {
        uint16_t acq_beats1 = (in.mshrs__io_mem_acquire_bits_opcode & 4u)
                                ? 0u
                                : ((~(0xFFFu << in.mshrs__io_mem_acquire_bits_size) >> 3) & 0x1FFu);
        d.perf_acq_cnt = (q.perf_acq_cnt == 0) ? acq_beats1 : ((q.perf_acq_cnt - 1) & 0x1FFu);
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
