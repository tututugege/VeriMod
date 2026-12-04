// PTW model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module PTW, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/PTW_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/PTW_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/PTW_io.h"
struct PTW {
  using In = PTW_In; using Out = PTW_Out; using Care = PTW_Care; using Out_S = PTW_Out_S;
  using In_0 = PTW_In_0; using Out_0 = PTW_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
    uint8_t state = 0;
    uint8_t l2_refill = 0;
    uint8_t resp_valid_0 = 0;
    uint8_t resp_valid_1 = 0;
    uint8_t invalidated = 0;
    uint8_t count = 0;
    uint8_t resp_ae_ptw = 0;
    uint8_t resp_ae_final = 0;
    uint8_t resp_pf = 0;
    uint8_t resp_gf = 0;
    uint8_t resp_hr = 0;
    uint8_t resp_hw = 0;
    uint8_t resp_hx = 0;
    uint32_t r_req_addr = 0;
    uint8_t r_req_need_gpa = 0;
    uint8_t r_req_dest = 0;
    uint64_t r_pte_ppn = 0;
    uint8_t r_pte_d = 0;
    uint8_t r_pte_a = 0;
    uint8_t r_pte_g = 0;
    uint8_t r_pte_u = 0;
    uint8_t r_pte_x = 0;
    uint8_t r_pte_w = 0;
    uint8_t r_pte_r = 0;
    uint8_t r_pte_v = 0;
    uint8_t stage2 = 0;
    uint8_t mem_resp_valid = 0;
    uint64_t mem_resp_data = 0;
    uint8_t pte_plru = 0;
    boom_cfg::uint_for_t<boom_cfg::kNPTECacheEntries> pte_valid = 0;
    llmcpp::DArr<uint32_t, boom_cfg::kNPTECacheEntries> pte_tags;
    llmcpp::DArr<uint32_t, boom_cfg::kNPTECacheEntries> pte_data;
    uint8_t pte_hit = 0;
    llmcpp::DArr<uint64_t, (boom_cfg::kNL2TLBEntries / boom_cfg::kNL2TLBWays + 63) / 64> l2_g;
    llmcpp::DArr<uint64_t, (boom_cfg::kNL2TLBEntries / boom_cfg::kNL2TLBWays + 63) / 64> l2_valid;
    llmcpp::Sram<uint64_t, boom_cfg::kNL2TLBEntries / boom_cfg::kNL2TLBWays, 1, struct PTW_L2TlbRamTag> l2_ram;
    uint16_t l2_raddr_d0 = 0;
    uint8_t s1_valid = 0;
    uint8_t s2_valid = 0;
    uint64_t r_2 = 0;
    uint8_t s2_valid_vec = 0;
    uint8_t s2_g_vec = 0;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    uint32_t pte_addr = 0;
    uint8_t s2_hit_vec = 0;
    uint8_t l2_hit = 0;
    uint8_t l2_error = 0;
    uint8_t arb_out_ready = 0;
    uint8_t homogeneous = 0;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
  // Models freechips.rocketchip.rocket.PTW (with Arbiter3_Valid_PTWReq, l2_tlb_ram_512x45, PMPHomogeneityChecker).
  // ph_state: outputs from state (mem_req, mem_s1_kill, req_0_ready, resp_valid/bits, perf.l2miss).
  // ph_0: requestor_1_req_ready (depends on requestor_0_req_valid) and resp_bits_homogeneous (PMA + PMP).
  // ph_next: state transitions, PTE cache lookup/refill/PLRU, L2 TLB lookup/refill/sfence, memory response handling.
  static constexpr int kPgLevels = boom_cfg::kPgLevels;
  static constexpr int kPgIdxBits = 12;
  static constexpr int kPgLevelBits = 9;
  static constexpr int kVpnBits = kPgLevels * kPgLevelBits;
  static constexpr int kPAddrBits = 32;
  static constexpr int kPPNBits = kPAddrBits - kPgIdxBits;
  static constexpr int kNPTECache = boom_cfg::kNPTECacheEntries;
  static constexpr int kNL2TLBSets = boom_cfg::kNL2TLBEntries / boom_cfg::kNL2TLBWays;
  static constexpr int kL2IdxBits = chisel::log2ceil(kNL2TLBSets);
  static constexpr int kL2TagBits = kVpnBits - kL2IdxBits;
  static constexpr int kNL2ValidWords = (kNL2TLBSets + 63) / 64;

  enum State : uint8_t {
    s_ready = 0, s_req = 1, s_wait1 = 2, s_dummy1 = 3,
    s_wait2 = 4, s_wait3 = 5, s_dummy2 = 6, s_fragment_superpage = 7
  };

  // PTW.scala:270 pte_addr computation for Sv39 (paddrBits=32)
  LLMCPP_HELPER uint32_t compute_pte_addr(uint64_t r_pte_ppn, uint32_t r_req_addr, uint8_t count) {
    unsigned clamped = (count >= kPgLevels - 1) ? (kPgLevels - 1) : count;
    unsigned shift = (unsigned)(kPgLevels - 1 - clamped) * kPgLevelBits;
    uint32_t vpn_idx = (r_req_addr >> shift) & (uint32_t)chisel::low_mask(kPgLevelBits);
    uint64_t raw = (((r_pte_ppn & chisel::low_mask(kPPNBits)) << kPgLevelBits) | vpn_idx) << 3;
    return (uint32_t)(raw & chisel::low_mask(kPAddrBits));
  }

  // PTW.scala:509 TLBPageLookup PMA homogeneity for this SoC's memory map
  LLMCPP_HELPER bool pma_homogeneous(uint64_t ppn, uint8_t count) {
    bool lvl2_or_3 = (count >= kPgLevels - 1);
    bool lvl1 = (count == 1);
    bool superpage_ok = ((ppn >> 14) == 0x3ull) || ((ppn >> 16) == 0x8ull);
    if (lvl2_or_3) {
      return superpage_ok ||
             ((ppn >> 1) == 0ull) ||
             (ppn == 0x3ull) ||
             ((ppn >> 4) == 0x1ull) ||
             ((ppn & ~0x10ull) == 0x100ull) ||
             ((ppn >> 4) == 0x200ull) ||
             (ppn == 0x2010ull) ||
             ((ppn >> 4) == 0x800ull) ||
             (ppn == 0x10020ull);
    }
    return lvl1 && superpage_ok;
  }

  // PMP.scala:117 PMP homogeneous check for one PMP entry
  LLMCPP_HELPER bool pmp_homogeneous(uint64_t x, uint32_t pg_mask, int idx_bits,
                                     uint32_t pmp_addr, uint8_t cfg_a, uint32_t pmp_mask, uint32_t prev_addr) {
    uint64_t comparand = uint64_t(pmp_addr) << 2;
    if (cfg_a & 2u) {
      return ((pmp_mask >> (idx_bits - 1)) & 1u) || (((x ^ comparand) >> idx_bits) != 0);
    }
    if (cfg_a & 1u) {
      uint64_t prev_comparand = uint64_t(prev_addr) << 2;
      uint32_t x32 = uint32_t(x);
      bool begins_after_lower = (x >= prev_comparand);
      bool begins_after_upper = (x >= comparand);
      bool ends_before_lower = (x32 & pg_mask) < (uint32_t(prev_comparand) & pg_mask);
      bool ends_before_upper = (x32 & pg_mask) < (uint32_t(comparand) & pg_mask);
      return ends_before_lower || begins_after_upper || (begins_after_lower && ends_before_upper);
    }
    return true;
  }

  // PseudoLRU(8) victim selection
  LLMCPP_HELPER uint8_t plru8_way(uint8_t s) {
    uint8_t b2 = (s >> 6) & 1u;
    uint8_t b1 = b2 ? ((s >> 5) & 1u) : ((s >> 2) & 1u);
    uint8_t b0 = b2 ? (b1 ? ((s >> 4) & 1u) : ((s >> 3) & 1u))
                    : (b1 ? ((s >> 1) & 1u) : (s & 1u));
    return uint8_t((b2 << 2) | (b1 << 1) | b0);
  }

  // PseudoLRU(8) state update on access to `way`
  LLMCPP_HELPER uint8_t plru8_access(uint8_t s, uint8_t way) {
    uint8_t w2 = (way >> 2) & 1u, w1 = (way >> 1) & 1u, w0 = way & 1u;
    s = uint8_t((s & ~(1u << 6)) | ((w2 ^ 1u) << 6));
    if (w2) {
      s = uint8_t((s & ~(1u << 5)) | ((w1 ^ 1u) << 5));
      uint8_t lb = w1 ? 4u : 3u;
      s = uint8_t((s & ~(1u << lb)) | ((w0 ^ 1u) << lb));
    } else {
      s = uint8_t((s & ~(1u << 2)) | ((w1 ^ 1u) << 2));
      uint8_t lb = w1 ? 1u : 0u;
      s = uint8_t((s & ~(1u << lb)) | ((w0 ^ 1u) << lb));
    }
    return s;
  }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 35 outputs:
    //   io_dpath_perf_l2miss io_mem_req_bits_addr io_mem_req_valid io_mem_s1_kill io_requestor_0_req_ready
    //   io_requestor_0_resp_bits_ae_final io_requestor_0_resp_bits_level io_requestor_0_resp_bits_pte_a
    //   io_requestor_0_resp_bits_pte_d io_requestor_0_resp_bits_pte_g io_requestor_0_resp_bits_pte_ppn
    //   io_requestor_0_resp_bits_pte_r io_requestor_0_resp_bits_pte_u io_requestor_0_resp_bits_pte_v
    //   io_requestor_0_resp_bits_pte_w io_requestor_0_resp_bits_pte_x io_requestor_0_resp_valid
    //   io_requestor_1_resp_bits_ae_final io_requestor_1_resp_bits_ae_ptw io_requestor_1_resp_bits_gf
    //   io_requestor_1_resp_bits_hr io_requestor_1_resp_bits_hw io_requestor_1_resp_bits_hx
    //   io_requestor_1_resp_bits_level io_requestor_1_resp_bits_pf io_requestor_1_resp_bits_pte_a
    //   io_requestor_1_resp_bits_pte_d io_requestor_1_resp_bits_pte_g io_requestor_1_resp_bits_pte_ppn
    //   io_requestor_1_resp_bits_pte_r io_requestor_1_resp_bits_pte_u io_requestor_1_resp_bits_pte_v
    //   io_requestor_1_resp_bits_pte_w io_requestor_1_resp_bits_pte_x io_requestor_1_resp_valid
    t.pte_addr = compute_pte_addr(q.r_pte_ppn, q.r_req_addr, q.count);
    t.arb_out_ready = (q.state == s_ready) && !q.l2_refill;

    uint32_t r_tag = (q.r_req_addr >> kL2IdxBits) & (uint32_t)chisel::low_mask(kL2TagBits);
    t.l2_error = q.s2_valid_vec && (chisel::PopCount<45>(q.r_2) & 1u);
    t.s2_hit_vec = q.s2_valid_vec && (r_tag == ((q.r_2 >> 26) & chisel::low_mask(kL2TagBits)));
    t.l2_hit = q.s2_valid && t.s2_hit_vec;

    out.io_dpath_perf_l2miss = q.s2_valid && !t.s2_hit_vec;
    out.io_mem_req_bits_addr = t.pte_addr;
    out.io_mem_req_valid = (q.state == s_req) || (q.state == s_dummy1);
    out.io_mem_s1_kill = t.l2_hit || (q.state != s_wait1) || q.resp_gf;
    out.io_requestor_0_req_ready = t.arb_out_ready;

    out.io_requestor_0_resp_valid = q.resp_valid_0;
    out.io_requestor_0_resp_bits_ae_final = q.resp_ae_final;
    out.io_requestor_0_resp_bits_level = q.count;
    out.io_requestor_0_resp_bits_pte_ppn = q.r_pte_ppn;
    out.io_requestor_0_resp_bits_pte_d = q.r_pte_d;
    out.io_requestor_0_resp_bits_pte_a = q.r_pte_a;
    out.io_requestor_0_resp_bits_pte_g = q.r_pte_g;
    out.io_requestor_0_resp_bits_pte_u = q.r_pte_u;
    out.io_requestor_0_resp_bits_pte_x = q.r_pte_x;
    out.io_requestor_0_resp_bits_pte_w = q.r_pte_w;
    out.io_requestor_0_resp_bits_pte_r = q.r_pte_r;
    out.io_requestor_0_resp_bits_pte_v = q.r_pte_v;

    out.io_requestor_1_resp_valid = q.resp_valid_1;
    out.io_requestor_1_resp_bits_ae_ptw = q.resp_ae_ptw;
    out.io_requestor_1_resp_bits_ae_final = q.resp_ae_final;
    out.io_requestor_1_resp_bits_pf = q.resp_pf;
    out.io_requestor_1_resp_bits_gf = q.resp_gf;
    out.io_requestor_1_resp_bits_hr = q.resp_hr;
    out.io_requestor_1_resp_bits_hw = q.resp_hw;
    out.io_requestor_1_resp_bits_hx = q.resp_hx;
    out.io_requestor_1_resp_bits_level = q.count;
    out.io_requestor_1_resp_bits_pte_ppn = q.r_pte_ppn;
    out.io_requestor_1_resp_bits_pte_d = q.r_pte_d;
    out.io_requestor_1_resp_bits_pte_a = q.r_pte_a;
    out.io_requestor_1_resp_bits_pte_g = q.r_pte_g;
    out.io_requestor_1_resp_bits_pte_u = q.r_pte_u;
    out.io_requestor_1_resp_bits_pte_x = q.r_pte_x;
    out.io_requestor_1_resp_bits_pte_w = q.r_pte_w;
    out.io_requestor_1_resp_bits_pte_r = q.r_pte_r;
    out.io_requestor_1_resp_bits_pte_v = q.r_pte_v;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 3 outputs:
    //   io_requestor_0_resp_bits_homogeneous io_requestor_1_req_ready io_requestor_1_resp_bits_homogeneous
    //   inputs that become readable at this phase (76):
    //     io_dpath_pmp_0_addr io_dpath_pmp_0_cfg_a io_dpath_pmp_0_cfg_l io_dpath_pmp_0_cfg_r io_dpath_pmp_0_cfg_w
    //     io_dpath_pmp_0_cfg_x io_dpath_pmp_0_mask io_dpath_pmp_1_addr io_dpath_pmp_1_cfg_a io_dpath_pmp_1_cfg_l
    //     io_dpath_pmp_1_cfg_r io_dpath_pmp_1_cfg_w io_dpath_pmp_1_cfg_x io_dpath_pmp_1_mask io_dpath_pmp_2_addr
    //     io_dpath_pmp_2_cfg_a io_dpath_pmp_2_cfg_l io_dpath_pmp_2_cfg_r io_dpath_pmp_2_cfg_w io_dpath_pmp_2_cfg_x
    //     io_dpath_pmp_2_mask io_dpath_pmp_3_addr io_dpath_pmp_3_cfg_a io_dpath_pmp_3_cfg_l io_dpath_pmp_3_cfg_r
    //     io_dpath_pmp_3_cfg_w io_dpath_pmp_3_cfg_x io_dpath_pmp_3_mask io_dpath_pmp_4_addr io_dpath_pmp_4_cfg_a
    //     io_dpath_pmp_4_cfg_l io_dpath_pmp_4_cfg_r io_dpath_pmp_4_cfg_w io_dpath_pmp_4_cfg_x io_dpath_pmp_4_mask
    //     io_dpath_pmp_5_addr io_dpath_pmp_5_cfg_a io_dpath_pmp_5_cfg_l io_dpath_pmp_5_cfg_r io_dpath_pmp_5_cfg_w
    //     io_dpath_pmp_5_cfg_x io_dpath_pmp_5_mask io_dpath_pmp_6_addr io_dpath_pmp_6_cfg_a io_dpath_pmp_6_cfg_l
    //     io_dpath_pmp_6_cfg_r io_dpath_pmp_6_cfg_w io_dpath_pmp_6_cfg_x io_dpath_pmp_6_mask io_dpath_pmp_7_addr
    //     io_dpath_pmp_7_cfg_a io_dpath_pmp_7_cfg_l io_dpath_pmp_7_cfg_r io_dpath_pmp_7_cfg_w io_dpath_pmp_7_cfg_x
    //     io_dpath_pmp_7_mask io_dpath_ptbr_mode io_dpath_ptbr_ppn io_dpath_sfence_bits_addr
    //     io_dpath_sfence_bits_rs1 io_dpath_sfence_bits_rs2 io_dpath_sfence_valid io_dpath_status_debug
    //     io_dpath_status_dprv io_dpath_status_mxr io_dpath_status_prv io_dpath_status_sum io_mem_req_ready
    //     io_mem_s2_nack io_mem_s2_xcpt_ae_ld io_requestor_0_req_bits_bits_addr io_requestor_0_req_valid
    //     io_requestor_1_req_bits_bits_addr io_requestor_1_req_bits_bits_need_gpa io_requestor_1_req_valid reset
    out.io_requestor_1_req_ready = !in.io_requestor_0_req_valid && t.arb_out_ready;

    unsigned clamped = (q.count >= kPgLevels - 1) ? (kPgLevels - 1) : q.count;
    int idx_bits = kPgIdxBits + (kPgLevels - 1 - (int)clamped) * kPgLevelBits;
    uint32_t pg_mask = ~uint32_t(chisel::low_mask(idx_bits));
    uint64_t x = q.r_pte_ppn << kPgIdxBits;

    bool h = pma_homogeneous(q.r_pte_ppn, q.count);
    uint32_t prev_addr = 0;
    auto check_pmp = [&](uint32_t addr, uint8_t cfg_a, uint32_t mask) {
      h = h && pmp_homogeneous(x, pg_mask, idx_bits, addr, cfg_a, mask, prev_addr);
      prev_addr = addr;
    };
    check_pmp(in.io_dpath_pmp_0_addr, in.io_dpath_pmp_0_cfg_a, in.io_dpath_pmp_0_mask);
    check_pmp(in.io_dpath_pmp_1_addr, in.io_dpath_pmp_1_cfg_a, in.io_dpath_pmp_1_mask);
    check_pmp(in.io_dpath_pmp_2_addr, in.io_dpath_pmp_2_cfg_a, in.io_dpath_pmp_2_mask);
    check_pmp(in.io_dpath_pmp_3_addr, in.io_dpath_pmp_3_cfg_a, in.io_dpath_pmp_3_mask);
    check_pmp(in.io_dpath_pmp_4_addr, in.io_dpath_pmp_4_cfg_a, in.io_dpath_pmp_4_mask);
    check_pmp(in.io_dpath_pmp_5_addr, in.io_dpath_pmp_5_cfg_a, in.io_dpath_pmp_5_mask);
    check_pmp(in.io_dpath_pmp_6_addr, in.io_dpath_pmp_6_cfg_a, in.io_dpath_pmp_6_mask);
    check_pmp(in.io_dpath_pmp_7_addr, in.io_dpath_pmp_7_cfg_a, in.io_dpath_pmp_7_mask);

    t.homogeneous = h ? 1 : 0;
    out.io_requestor_0_resp_bits_homogeneous = t.homogeneous;
    out.io_requestor_1_resp_bits_homogeneous = t.homogeneous;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // Arbiter3_Valid_PTWReq (requestor 2 tied off)
    bool arb_out_valid = in.io_requestor_0_req_valid || in.io_requestor_1_req_valid;
    bool arb_fire = t.arb_out_ready && arb_out_valid;
    bool arb_bits_valid = in.io_requestor_0_req_valid ? in.io_requestor_0_req_bits_valid : in.io_requestor_1_req_valid;
    uint32_t arb_bits_addr = in.io_requestor_0_req_valid ? in.io_requestor_0_req_bits_bits_addr
                           : (in.io_requestor_1_req_valid ? in.io_requestor_1_req_bits_bits_addr : 0u);
    bool arb_bits_need_gpa = !in.io_requestor_0_req_valid && in.io_requestor_1_req_valid && in.io_requestor_1_req_bits_bits_need_gpa;
    uint8_t arb_chosen = in.io_requestor_0_req_valid ? 0u : (in.io_requestor_1_req_valid ? 1u : 2u);

    // Decode PTE from q.mem_resp_data (PTW.scala:254)
    uint64_t mdata = q.mem_resp_data;
    bool m_v = chisel::bit(mdata, 0);
    bool m_r = chisel::bit(mdata, 1);
    bool m_w = chisel::bit(mdata, 2);
    bool m_x = chisel::bit(mdata, 3);
    bool m_u = chisel::bit(mdata, 4);
    bool m_g = chisel::bit(mdata, 5);
    bool m_a = chisel::bit(mdata, 6);
    bool m_d = chisel::bit(mdata, 7);
    uint64_t m_ppn_full = (mdata >> 10) & chisel::low_mask(44);
    uint32_t m_ppn = uint32_t(m_ppn_full & chisel::low_mask(kPPNBits));
    bool m_rsv_nonzero = (mdata >> 54) != 0;
    bool bad_superpage_ppn = (m_r || m_w || m_x) &&
                             (((q.count < 2) && ((m_ppn_full & 0x1FFull) != 0)) ||
                              ((q.count == 0) && (((m_ppn_full >> 9) & 0x1FFull) != 0)));
    bool pte_v = m_v && !bad_superpage_ppn;
    bool pte_table = pte_v && !m_r && !m_w && !m_x && !m_d && !m_a && !m_u && !m_rsv_nonzero;
    bool pte_leaf = pte_v && (m_r || (m_x && !m_w)) && m_a;
    bool invalid_paddr = (m_ppn_full >> kPPNBits) != 0;
    bool traverse = pte_table && !invalid_paddr && (q.count < kPgLevels - 1);

    // PTECache lookup (PTW.scala:338)
    uint8_t pte_hits = 0;
    uint32_t pte_cache_data = 0;
    for (int i = 0; i < kNPTECache; ++i) {
      if (chisel::bit(q.pte_valid, i) && (q.pte_tags[i] == t.pte_addr)) {
        pte_hits |= uint8_t(1u << i);
        pte_cache_data |= q.pte_data[i];
      }
    }
    bool pte_cache_hit = (pte_hits != 0) && (q.count < kPgLevels - 1);
    bool pte_cache_refill = q.mem_resp_valid && traverse && (pte_hits == 0) && !q.invalidated;
    uint8_t pte_victim = (q.pte_valid == chisel::low_mask(kNPTECache))
                       ? plru8_way(q.pte_plru)
                       : uint8_t(chisel::PriorityEncoder<kNPTECache>(~uint64_t(q.pte_valid)));

    // L2 TLB signals
    bool l2_hit_ok = t.l2_hit && !t.l2_error && !q.resp_gf;
    bool l2_refill_en = q.l2_refill && !q.invalidated;
    uint32_t r_idx = q.r_req_addr & (uint32_t)chisel::low_mask(kL2IdxBits);
    uint32_t r_tag = (q.r_req_addr >> kL2IdxBits) & (uint32_t)chisel::low_mask(kL2TagBits);

    // Next FSM state (PTW.scala:618)
    uint8_t next_state = q.state;
    if (in.io_mem_s2_nack) {
      next_state = s_req;
    } else if (q.mem_resp_valid) {
      next_state = traverse ? s_req : s_ready;
    } else if (l2_hit_ok) {
      next_state = s_ready;
    } else {
      switch (q.state) {
        case s_ready: next_state = arb_fire ? (arb_bits_valid ? s_req : s_ready) : s_ready; break;
        case s_req:   next_state = q.resp_gf ? s_ready : (pte_cache_hit ? s_req : (in.io_mem_req_ready ? s_wait1 : s_req)); break;
        case s_wait1: next_state = t.l2_hit ? s_req : s_wait2; break;
        case s_wait2: next_state = in.io_mem_s2_xcpt_ae_ld ? s_ready : s_wait3; break;
        case s_fragment_superpage: next_state = s_ready; break;
        default: break;
      }
    }

    if (in.reset) {
      d.state = s_ready;
      d.pte_plru = 0;
      d.pte_valid = 0;
      for (int i = 0; i < kNL2ValidWords; ++i) d.l2_valid.at(i) = 0;
    } else {
      d.state = next_state;
      if (pte_cache_hit && (q.state == s_req)) {
        d.pte_plru = plru8_access(q.pte_plru, uint8_t(chisel::OHToUInt<kNPTECache>(pte_hits)));
      } else if (pte_cache_refill) {
        d.pte_plru = plru8_access(q.pte_plru, pte_victim);
      }

      if (in.io_dpath_sfence_valid && !in.io_dpath_sfence_bits_rs1) {
        d.pte_valid = 0;
      } else if (pte_cache_refill) {
        d.pte_valid = uint8_t(q.pte_valid | (1u << pte_victim));
      }

      if (q.s2_valid && t.l2_error) {
        for (int i = 0; i < kNL2ValidWords; ++i) d.l2_valid.at(i) = 0;
      } else if (in.io_dpath_sfence_valid) {
        if (in.io_dpath_sfence_bits_rs1) {
          uint32_t sf_idx = uint32_t((in.io_dpath_sfence_bits_addr >> kPgIdxBits) & chisel::low_mask(kL2IdxBits));
          d.l2_valid.update(sf_idx >> 6, [&](uint64_t& w) { w &= ~(1ull << (sf_idx & 63u)); });
        } else if (in.io_dpath_sfence_bits_rs2) {
          for (int i = 0; i < kNL2ValidWords; ++i) d.l2_valid.at(i) = q.l2_valid[i] & q.l2_g[i];
        } else {
          for (int i = 0; i < kNL2ValidWords; ++i) d.l2_valid.at(i) = 0;
        }
      } else if (l2_refill_en) {
        d.l2_valid.update(r_idx >> 6, [&](uint64_t& w) { w |= (1ull << (r_idx & 63u)); });
      }
    }

    // PTE cache tag/data update (outside reset in RTL)
    if (pte_cache_refill) {
      d.pte_tags.set(pte_victim, t.pte_addr);
      d.pte_data.set(pte_victim, m_ppn);
    }

    // Response valids (1-cycle pulse)
    bool resp_from_state = (q.state != s_ready) &&
                           (((q.state == s_req) && q.resp_gf) ||
                            ((q.state == s_wait2) && in.io_mem_s2_xcpt_ae_ld) ||
                            (q.state == s_fragment_superpage));
    bool set_resp = l2_hit_ok || resp_from_state || (q.mem_resp_valid && !traverse);
    d.resp_valid_0 = set_resp && (q.r_req_dest == 0);
    d.resp_valid_1 = set_resp && (q.r_req_dest == 1);

    d.invalidated = in.io_dpath_sfence_valid || (q.invalidated && (q.state != s_ready));

    // count
    if (q.mem_resp_valid) {
      if (traverse) d.count = (q.count + 1u) & 3u;
    } else if (l2_hit_ok) {
      d.count = 2;
    } else if (q.state == s_ready) {
      if (arb_fire) d.count = 0;
    } else if (q.state == s_req) {
      if (pte_cache_hit) d.count = (q.count + 1u) & 3u;
    } else if ((q.state == s_fragment_superpage) && !t.homogeneous) {
      d.count = 2;
    }

    // resp_* exception/perm flags and l2_refill
    bool gf = false;
    if (q.mem_resp_valid && !traverse) {
      bool ae = pte_v && invalid_paddr;
      bool pf = pte_v && m_rsv_nonzero;
      bool ur = pte_leaf && m_r && m_u;
      bool uw = pte_leaf && m_w && m_d && m_u;
      bool ux = pte_leaf && m_x && m_u;
      gf = q.stage2 && !ur;

      d.resp_ae_ptw = ae && (q.count < kPgLevels - 1) && pte_table;
      d.resp_ae_final = ae && pte_leaf;
      d.resp_pf = pf && !q.stage2;
      d.resp_gf = gf || (pf && q.stage2);
      d.resp_hr = !q.stage2 || (!pf && !gf && ur);
      d.resp_hw = !q.stage2 || (!pf && !gf && uw);
      d.resp_hx = !q.stage2 || (!pf && !gf && ux);
    } else {
      if (q.state == s_ready) {
        if (arb_fire) {
          d.resp_ae_ptw = 0;
          d.resp_ae_final = 0;
          d.resp_pf = 0;
          d.resp_gf = 0;
          d.resp_hr = 1;
          d.resp_hw = 1;
          d.resp_hx = 1;
        }
      } else if (q.state == s_wait2) {
        if (in.io_mem_s2_xcpt_ae_ld) d.resp_ae_ptw = 1;
      }
    }

    d.l2_refill = q.mem_resp_valid && !traverse && pte_v && !invalid_paddr && !m_rsv_nonzero &&
                  !gf && (q.count == kPgLevels - 1) && !q.r_req_need_gpa;

    if (arb_fire) {
      d.r_req_addr = arb_bits_addr;
      d.r_req_need_gpa = arb_bits_need_gpa ? 1 : 0;
      d.r_req_dest = arb_chosen;
    }

    // r_pte update (PTW.scala:680)
    bool use_l2_pte = l2_hit_ok || ((q.state == s_req) && pte_cache_hit);
    if (l2_hit_ok) {
      d.r_pte_ppn = (q.r_2 >> 6) & chisel::low_mask(kPPNBits);
    } else if ((q.state == s_req) && pte_cache_hit) {
      d.r_pte_ppn = pte_cache_data;
    } else if (q.mem_resp_valid) {
      d.r_pte_ppn = m_ppn;
    } else if ((q.state == s_fragment_superpage) && !t.homogeneous && (q.count != 2)) {
      d.r_pte_ppn = (q.count & 1u)
                  ? ((q.r_pte_ppn & ~0x1FFull) | (q.r_req_addr & 0x1FFull))
                  : ((q.r_pte_ppn & ~0x3FFFFull) | (q.r_req_addr & 0x3FFFFull));
    } else if (arb_fire) {
      d.r_pte_ppn = in.io_dpath_ptbr_ppn;
    }

    if (use_l2_pte) {
      d.r_pte_r = chisel::bit(q.r_2, 0);
      d.r_pte_w = chisel::bit(q.r_2, 1);
      d.r_pte_x = chisel::bit(q.r_2, 2);
      d.r_pte_u = chisel::bit(q.r_2, 3);
      d.r_pte_a = chisel::bit(q.r_2, 4);
      d.r_pte_d = chisel::bit(q.r_2, 5);
      d.r_pte_g = q.s2_g_vec;
      d.r_pte_v = 1;
    } else if (q.mem_resp_valid) {
      d.r_pte_r = m_r;
      d.r_pte_w = m_w;
      d.r_pte_x = m_x;
      d.r_pte_u = m_u;
      d.r_pte_g = m_g;
      d.r_pte_a = m_a;
      d.r_pte_d = m_d;
      d.r_pte_v = pte_v;
    }

    d.stage2 = !arb_fire && q.stage2;
    d.mem_resp_valid = in.io_mem_resp_valid;
    d.mem_resp_data = in.io_mem_resp_bits_data;
    d.pte_hit = (q.state == s_req) && pte_cache_hit;

    // L2 TLB SRAM write & read pipeline
    if (l2_refill_en) {
      uint64_t payload = (uint64_t(r_tag) << 26) |
                         ((q.r_pte_ppn & chisel::low_mask(kPPNBits)) << 6) |
                         (uint64_t(q.r_pte_d) << 5) | (uint64_t(q.r_pte_a) << 4) |
                         (uint64_t(q.r_pte_u) << 3) | (uint64_t(q.r_pte_x) << 2) |
                         (uint64_t(q.r_pte_w) << 1) | uint64_t(q.r_pte_r);
      uint64_t parity = chisel::PopCount<44>(payload) & 1ull;
      d.l2_ram.write(r_idx, (parity << 44) | payload);
      d.l2_g.update(r_idx >> 6, [&](uint64_t& w) {
        if (q.r_pte_g) w |= (1ull << (r_idx & 63u));
        else w &= ~(1ull << (r_idx & 63u));
      });
    }

    bool s0_valid = !q.l2_refill && arb_fire;
    if (s0_valid) {
      d.l2_raddr_d0 = uint16_t(arb_bits_addr & chisel::low_mask(kL2IdxBits));
    }
    d.s1_valid = s0_valid && !arb_bits_need_gpa && arb_bits_valid;
    d.s2_valid = q.s1_valid;
    if (q.s1_valid) {
      d.r_2 = q.l2_ram.read(q.l2_raddr_d0);
      d.s2_valid_vec = chisel::bit(q.l2_valid[r_idx >> 6], r_idx & 63u);
      d.s2_g_vec = chisel::bit(q.l2_g[r_idx >> 6], r_idx & 63u);
    }
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<PTW::In, PTW_In> && std::is_same_v<PTW::Out, PTW_Out> && PTW::kFrameV3, "PTW: the generated frame was changed");
