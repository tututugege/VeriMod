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
      static constexpr int kPgLevels = boom_cfg::kPgLevels;
      static constexpr int kPgIdxBits = 12;
      static constexpr int kPgLevelBits = 9;
      static constexpr int kPaddrBits = 32;
      static constexpr int kPpnBits = kPaddrBits - kPgIdxBits;
      static constexpr int kVpnBits = kPgLevels * kPgLevelBits;
      static constexpr int kNPTECacheEntries = boom_cfg::kNPTECacheEntries;
      static constexpr int kNL2TLBEntries = boom_cfg::kNL2TLBEntries;
      static constexpr int kNL2TLBWays = boom_cfg::kNL2TLBWays;
      static constexpr int kNL2TLBSets = kNL2TLBEntries / kNL2TLBWays;
      static constexpr int kL2IdxBits = chisel::log2ceil(kNL2TLBSets);
      static constexpr int kL2TagBits = kVpnBits - kL2IdxBits;
      static constexpr int kL2MaskWords = (kNL2TLBSets + 63) / 64;

      // FSM and response state (PTW.scala:271-304)
      uint8_t state{};
      uint8_t l2_refill{};
      uint8_t resp_valid{};
      uint8_t invalidated{};
      uint8_t count{};
      uint8_t resp_ae_ptw{};
      uint8_t resp_ae_final{};
      uint8_t resp_pf{};
      uint8_t resp_gf{};
      uint8_t resp_hr{};
      uint8_t resp_hw{};
      uint8_t resp_hx{};
      uint32_t r_req_addr{};
      uint8_t r_req_need_gpa{};
      uint8_t r_req_dest{};

      // Active PTE register (PTW.scala:296)
      uint64_t r_pte_ppn{};
      uint8_t r_pte_d{};
      uint8_t r_pte_a{};
      uint8_t r_pte_g{};
      uint8_t r_pte_u{};
      uint8_t r_pte_x{};
      uint8_t r_pte_w{};
      uint8_t r_pte_r{};
      uint8_t r_pte_v{};

      // Registered memory response (PTW.scala:309-310)
      uint8_t mem_resp_valid{};
      uint64_t mem_resp_data{};

      // Non-leaf PTE cache (PTW.scala:357-390)
      uint8_t pte_plru{};
      boom_cfg::uint_for_t<kNPTECacheEntries> pte_valid{};
      llmcpp::DArr<uint32_t, kNPTECacheEntries> pte_tags{};
      llmcpp::DArr<uint32_t, kNPTECacheEntries> pte_data{};

      // L2 TLB (1-way direct-mapped, parity-protected SRAM) (PTW.scala:404-508)
      llmcpp::DArr<uint64_t, kNL2TLBSets> l2_ram{};
      llmcpp::DArr<uint64_t, kL2MaskWords> l2_valid{};
      llmcpp::DArr<uint64_t, kL2MaskWords> l2_g{};
      uint64_t l2_s1_rdata{};
      uint8_t s1_valid{};
      uint8_t s2_valid{};
      uint64_t r_2{};
      uint8_t s2_valid_vec{};
      uint8_t s2_g_vec{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint32_t pte_addr{};
      bool arb_out_ready{};
      bool s2_hit_vec{};
      bool l2_hit{};
      bool l2_error{};
      bool homogeneous{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models Rocket-Chip PTW (PTW.scala), PMPHomogeneityChecker (PMP.scala), Arbiter3_Valid_PTWReq, and l2_tlb_ram_512x45.
    // - ph_state: computes pte_addr, L2 TLB hit/error, arbiter readiness, and all state-only requestor/mem/perf outputs.
    // - ph_0: computes PMA + PMP homogeneity and requestor 1 req_ready.
    // - ph_next: advances PTW FSM, PTE cache (PLRU + tags/data), L2 TLB SRAM/valid/g pipeline, and response registers.

    static constexpr uint8_t s_ready = 0;
    static constexpr uint8_t s_req = 1;
    static constexpr uint8_t s_wait1 = 2;
    static constexpr uint8_t s_dummy1 = 3;
    static constexpr uint8_t s_wait2 = 4;
    static constexpr uint8_t s_wait3 = 5;
    static constexpr uint8_t s_dummy2 = 6;
    static constexpr uint8_t s_fragment_superpage = 7;

    static constexpr bool kPageGranularityPMPs = (boom_cfg::kPmpGranularity >= (1 << Q::kPgIdxBits));

    // PTW.scala:337-346 VPN level index selection (Seq of size pgLevels=3 reflects last element for idx==3)
    LLMCPP_HELPER uint32_t pte_vpn_idx(uint32_t req_addr, uint8_t count) {
      if (count >= 2) return req_addr & 0x1ffu;
      if (count == 1) return (req_addr >> Q::kPgLevelBits) & 0x1ffu;
      return (req_addr >> (2 * Q::kPgLevelBits)) & 0x1ffu;
    }

    // PTW.scala:362 PseudoLRU(8) victim way selection from 7-bit tree state
    LLMCPP_HELPER uint8_t plru_way(uint8_t s) {
      bool b2 = chisel::bit(s, 6);
      bool b1 = b2 ? chisel::bit(s, 5) : chisel::bit(s, 2);
      bool b0 = b2 ? (b1 ? chisel::bit(s, 4) : chisel::bit(s, 3))
                   : (b1 ? chisel::bit(s, 1) : chisel::bit(s, 0));
      return uint8_t((b2 ? 4u : 0u) | (b1 ? 2u : 0u) | (b0 ? 1u : 0u));
    }

    // PTW.scala:381,384 PseudoLRU(8) access update pointing tree bits away from accessed way
    LLMCPP_HELPER uint8_t plru_access(uint8_t s, uint8_t way) {
      uint8_t ns = s;
      bool b2 = chisel::bit(way, 2);
      bool b1 = chisel::bit(way, 1);
      bool b0 = chisel::bit(way, 0);
      ns = uint8_t((ns & ~(1u << 6)) | ((b2 ? 0u : 1u) << 6));
      if (b2) {
        ns = uint8_t((ns & ~(1u << 5)) | ((b1 ? 0u : 1u) << 5));
        unsigned leaf = b1 ? 4u : 3u;
        ns = uint8_t((ns & ~(1u << leaf)) | ((b0 ? 0u : 1u) << leaf));
      } else {
        ns = uint8_t((ns & ~(1u << 2)) | ((b1 ? 0u : 1u) << 2));
        unsigned leaf = b1 ? 1u : 0u;
        ns = uint8_t((ns & ~(1u << leaf)) | ((b0 ? 0u : 1u) << leaf));
      }
      return ns;
    }

    // Bitset helpers over DArr<uint64_t, kL2MaskWords>
    LLMCPP_HELPER uint8_t bitset_get(const llmcpp::DArr<uint64_t, Q::kL2MaskWords>& arr, uint32_t idx) {
      return uint8_t((arr[idx >> 6] >> (idx & 63u)) & 1ull);
    }

    LLMCPP_HELPER void bitset_set(const llmcpp::DArr<uint64_t, Q::kL2MaskWords>& qarr,
                                  llmcpp::DArr<uint64_t, Q::kL2MaskWords>& darr, uint32_t idx, bool val) {
      uint32_t w = idx >> 6;
      uint64_t m = 1ull << (idx & 63u);
      uint64_t cur = qarr[w];
      uint64_t nxt = val ? (cur | m) : (cur & ~m);
      if (nxt != cur) darr.at(w) = nxt;
    }

    LLMCPP_HELPER void bitset_clear_all(const llmcpp::DArr<uint64_t, Q::kL2MaskWords>& qarr,
                                        llmcpp::DArr<uint64_t, Q::kL2MaskWords>& darr) {
      for (int w = 0; w < Q::kL2MaskWords; ++w) {
        if (qarr[w] != 0) darr.at(w) = 0;
      }
    }

    // PTW.scala:544-552 PMA page-level homogeneity lookup for the tile's memory map
    LLMCPP_HELPER bool pma_homogeneous(uint64_t ppn, uint8_t count) {
      const bool in_plic = (ppn >> 14) == 0x3ull;      // [0x0C00_0000, 0x1000_0000) 64 MiB
      const bool in_dram = (ppn >> 16) == 0x8ull;      // [0x8000_0000, 0x9000_0000) 256 MiB
      if (count >= 2) {
        return (ppn >> 1) == 0x0ull                    // [0x0000_0000, 0x0000_2000) Debug
            || ppn == 0x3ull                           // [0x0000_3000, 0x0000_4000) Error
            || (ppn >> 4) == 0x1ull                    // [0x0001_0000, 0x0002_0000) BootROM
            || (ppn & ~0x10ull) == 0x100ull            // [0x0010_0000, +4K), [0x0011_0000, +4K)
            || (ppn >> 4) == 0x200ull                  // [0x0200_0000, 0x0201_0000) CLINT
            || ppn == 0x2010ull                        // [0x0201_0000, 0x0201_1000) L2 Ctrl
            || (ppn >> 4) == 0x800ull                  // [0x0800_0000, 0x0801_0000) Scratchpad/Zero
            || in_plic
            || ppn == 0x10020ull                       // [0x1002_0000, 0x1002_1000) Serial
            || in_dram;
      }
      if (count == 1) {
        return in_plic || in_dram;
      }
      return false;
    }

    // PMP.scala:96-118,135-141 single-entry PMP homogeneity check
    LLMCPP_HELPER bool pmp_entry_homogeneous(uint64_t x, uint32_t x32_masked, uint32_t pg_mask,
                                             unsigned shift_bits, unsigned mask_bit,
                                             uint8_t cfg_a, uint32_t addr, uint32_t mask,
                                             uint64_t prev_comp) {
      const uint64_t comp = uint64_t(addr) << 2;
      if (chisel::bit(cfg_a, 1)) {  // NAPOT / NA4
        return chisel::bit(mask, mask_bit) || (((x ^ comp) >> shift_bits) != 0);
      }
      if (!chisel::bit(cfg_a, 0)) {  // OFF
        return true;
      }
      // TOR: [prev_comp, comp)
      const bool begins_after_lower = (x >= prev_comp);
      const bool begins_after_upper = (x >= comp);
      const bool ends_before_lower = x32_masked < (uint32_t(prev_comp) & pg_mask);
      const bool ends_before_upper = x32_masked < (uint32_t(comp) & pg_mask);
      return ends_before_lower || begins_after_upper || (begins_after_lower && ends_before_upper);
    }

    // PMP.scala:135-141 PMPHomogeneityChecker over all kNPMPs entries
    LLMCPP_HELPER bool pmp_homogeneous(const In_0& in, uint64_t r_pte_ppn, uint8_t count) {
      const uint64_t x = r_pte_ppn << Q::kPgIdxBits;
      const unsigned shift_bits = (count >= 2) ? 12u : (count == 1 ? 21u : 30u);
      const unsigned mask_bit = shift_bits - 1u;
      const uint32_t pg_mask = (count >= 2) ? 0xFFFFF000u : (count == 1 ? 0xFFE00000u : 0xC0000000u);
      const uint32_t x32_masked = uint32_t(x) & pg_mask;

      uint64_t prev = 0;
      if (!pmp_entry_homogeneous(x, x32_masked, pg_mask, shift_bits, mask_bit,
            in.io_dpath_pmp_0_cfg_a, in.io_dpath_pmp_0_addr, in.io_dpath_pmp_0_mask, prev)) return false;
      prev = uint64_t(in.io_dpath_pmp_0_addr) << 2;
      if (!pmp_entry_homogeneous(x, x32_masked, pg_mask, shift_bits, mask_bit,
            in.io_dpath_pmp_1_cfg_a, in.io_dpath_pmp_1_addr, in.io_dpath_pmp_1_mask, prev)) return false;
      prev = uint64_t(in.io_dpath_pmp_1_addr) << 2;
      if (!pmp_entry_homogeneous(x, x32_masked, pg_mask, shift_bits, mask_bit,
            in.io_dpath_pmp_2_cfg_a, in.io_dpath_pmp_2_addr, in.io_dpath_pmp_2_mask, prev)) return false;
      prev = uint64_t(in.io_dpath_pmp_2_addr) << 2;
      if (!pmp_entry_homogeneous(x, x32_masked, pg_mask, shift_bits, mask_bit,
            in.io_dpath_pmp_3_cfg_a, in.io_dpath_pmp_3_addr, in.io_dpath_pmp_3_mask, prev)) return false;
      prev = uint64_t(in.io_dpath_pmp_3_addr) << 2;
      if (!pmp_entry_homogeneous(x, x32_masked, pg_mask, shift_bits, mask_bit,
            in.io_dpath_pmp_4_cfg_a, in.io_dpath_pmp_4_addr, in.io_dpath_pmp_4_mask, prev)) return false;
      prev = uint64_t(in.io_dpath_pmp_4_addr) << 2;
      if (!pmp_entry_homogeneous(x, x32_masked, pg_mask, shift_bits, mask_bit,
            in.io_dpath_pmp_5_cfg_a, in.io_dpath_pmp_5_addr, in.io_dpath_pmp_5_mask, prev)) return false;
      prev = uint64_t(in.io_dpath_pmp_5_addr) << 2;
      if (!pmp_entry_homogeneous(x, x32_masked, pg_mask, shift_bits, mask_bit,
            in.io_dpath_pmp_6_cfg_a, in.io_dpath_pmp_6_addr, in.io_dpath_pmp_6_mask, prev)) return false;
      prev = uint64_t(in.io_dpath_pmp_6_addr) << 2;
      if (!pmp_entry_homogeneous(x, x32_masked, pg_mask, shift_bits, mask_bit,
            in.io_dpath_pmp_7_cfg_a, in.io_dpath_pmp_7_addr, in.io_dpath_pmp_7_mask, prev)) return false;
      return true;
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
    const uint32_t vpn_idx = pte_vpn_idx(q.r_req_addr, q.count);
    t.pte_addr = ((uint32_t(q.r_pte_ppn) & uint32_t(chisel::low_mask(Q::kPpnBits))) << Q::kPgIdxBits)
               | (vpn_idx << 3);

    // L2 TLB stage-2 hit and parity error (PTW.scala:476-483)
    const uint32_t r_tag = (q.r_req_addr >> Q::kL2IdxBits) & uint32_t(chisel::low_mask(Q::kL2TagBits));
    const uint32_t s2_tag = uint32_t((q.r_2 >> 26) & chisel::low_mask(Q::kL2TagBits));
    t.l2_error = (q.s2_valid_vec != 0) && ((chisel::PopCount<45>(q.r_2) & 1u) != 0);
    t.s2_hit_vec = (q.s2_valid_vec != 0) && (r_tag == s2_tag);
    t.l2_hit = (q.s2_valid != 0) && t.s2_hit_vec;
    t.arb_out_ready = (q.state == s_ready) && (q.l2_refill == 0);

    // Performance & memory request outputs (PTW.scala:482,520-538)
    out.io_dpath_perf_l2miss = (q.s2_valid && !t.s2_hit_vec) ? 1u : 0u;
    out.io_mem_req_valid = (q.state == s_req || q.state == s_dummy1) ? 1u : 0u;
    out.io_mem_req_bits_addr = uint64_t(t.pte_addr);
    out.io_mem_s1_kill = (t.l2_hit || q.state != s_wait1 || q.resp_gf) ? 1u : 0u;

    // Requestor 0 (DTLB)
    out.io_requestor_0_req_ready = t.arb_out_ready ? 1u : 0u;
    out.io_requestor_0_resp_valid = chisel::bit(q.resp_valid, 0) ? 1u : 0u;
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

    // Requestor 1 (ITLB)
    out.io_requestor_1_resp_valid = chisel::bit(q.resp_valid, 1) ? 1u : 0u;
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
    out.io_requestor_1_req_ready = (!in.io_requestor_0_req_valid && t.arb_out_ready) ? 1u : 0u;
    t.homogeneous = pma_homogeneous(q.r_pte_ppn, q.count) && pmp_homogeneous(in, q.r_pte_ppn, q.count);
    const uint8_t h = (t.homogeneous || kPageGranularityPMPs) ? 1u : 0u;
    out.io_requestor_0_resp_bits_homogeneous = h;
    out.io_requestor_1_resp_bits_homogeneous = h;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // 1. Arbiter outputs (Arbiter3_Valid_PTWReq)
    const bool r0_v = (in.io_requestor_0_req_valid != 0);
    const bool r1_v = (in.io_requestor_1_req_valid != 0);
    const bool arb_out_valid = r0_v || r1_v;
    const bool arb_fire = t.arb_out_ready && arb_out_valid;
    const bool arb_bits_valid = r0_v ? (in.io_requestor_0_req_bits_valid != 0) : r1_v;
    const uint32_t arb_addr = r0_v ? in.io_requestor_0_req_bits_bits_addr
                                   : (r1_v ? in.io_requestor_1_req_bits_bits_addr : 0u);
    const bool arb_need_gpa = (!r0_v && r1_v && (in.io_requestor_1_req_bits_bits_need_gpa != 0));
    const uint8_t arb_chosen = r0_v ? 0u : (r1_v ? 1u : 2u);

    // 2. Decode registered memory response as PTE (PTW.scala:318-336)
    const uint64_t mdata = q.mem_resp_data;
    const uint64_t raw_ppn = (mdata >> 10) & chisel::low_mask(44);
    const uint64_t pte_ppn = raw_ppn & chisel::low_mask(Q::kPpnBits);
    const uint32_t pte_rsv = uint32_t((mdata >> 54) & 0x3ffull);
    const bool pte_d = chisel::bit(mdata, 7);
    const bool pte_a = chisel::bit(mdata, 6);
    const bool pte_g = chisel::bit(mdata, 5);
    const bool pte_u = chisel::bit(mdata, 4);
    const bool pte_x = chisel::bit(mdata, 3);
    const bool pte_w = chisel::bit(mdata, 2);
    const bool pte_r = chisel::bit(mdata, 1);
    bool pte_v = chisel::bit(mdata, 0);
    if (pte_r || pte_w || pte_x) {
      if (q.count == 0 && ((raw_ppn >> Q::kPgLevelBits) & chisel::low_mask(Q::kPgLevelBits)) != 0) pte_v = false;
      if (q.count <= 1 && (raw_ppn & chisel::low_mask(Q::kPgLevelBits)) != 0) pte_v = false;
    }
    const bool invalid_paddr = (raw_ppn >> Q::kPpnBits) != 0;
    const bool pte_table = pte_v && !pte_r && !pte_w && !pte_x && !pte_d && !pte_a && !pte_u && (pte_rsv == 0);
    const bool pte_leaf = pte_v && (pte_r || (pte_x && !pte_w)) && pte_a;
    const bool traverse = pte_table && !invalid_paddr && (q.count < Q::kPgLevels - 1);

    // 3. PTE cache lookup (PTW.scala:357-390)
    uint8_t pte_hits = 0;
    uint32_t pte_cache_data = 0;
    chisel::for_each_set(q.pte_valid, [&](unsigned i) {
      if (q.pte_tags[i] == t.pte_addr) {
        pte_hits |= uint8_t(1u << i);
        pte_cache_data |= q.pte_data[i];
      }
    });
    const bool can_hit = (q.count < Q::kPgLevels - 1);
    const bool pte_cache_hit = (pte_hits != 0) && can_hit;
    const bool pte_refill = (q.mem_resp_valid != 0) && traverse && can_hit && (pte_hits == 0) && (q.invalidated == 0);
    uint8_t pte_repl_way = 0;
    if (pte_refill) {
      pte_repl_way = (q.pte_valid == chisel::low_mask(Q::kNPTECacheEntries))
                   ? plru_way(q.pte_plru)
                   : uint8_t(chisel::PriorityEncoder<Q::kNPTECacheEntries>(~uint64_t(q.pte_valid)));
      d.pte_tags.at(pte_repl_way) = t.pte_addr;
      d.pte_data.at(pte_repl_way) = uint32_t(pte_ppn);
    }

    // 4. L2 TLB pipeline & refill (PTW.scala:404-508)
    const uint32_t r_idx = q.r_req_addr & uint32_t(chisel::low_mask(Q::kL2IdxBits));
    const uint32_t r_tag = (q.r_req_addr >> Q::kL2IdxBits) & uint32_t(chisel::low_mask(Q::kL2TagBits));
    const bool l2_write_en = (q.l2_refill != 0) && (q.invalidated == 0);
    const bool s0_valid = (q.l2_refill == 0) && arb_fire;

    if (l2_write_en) {
      const uint64_t entry = (uint64_t(r_tag) << 26)
                           | ((q.r_pte_ppn & chisel::low_mask(Q::kPpnBits)) << 6)
                           | (uint64_t(q.r_pte_d) << 5)
                           | (uint64_t(q.r_pte_a) << 4)
                           | (uint64_t(q.r_pte_u) << 3)
                           | (uint64_t(q.r_pte_x) << 2)
                           | (uint64_t(q.r_pte_w) << 1)
                           | uint64_t(q.r_pte_r);
      const uint64_t parity = uint64_t(chisel::PopCount<44>(entry) & 1u);
      d.l2_ram.at(r_idx) = (parity << 44) | entry;
      bitset_set(q.l2_g, d.l2_g, r_idx, q.r_pte_g != 0);
    } else if (s0_valid) {
      d.l2_s1_rdata = q.l2_ram[arb_addr & uint32_t(chisel::low_mask(Q::kL2IdxBits))];
    }
    d.s1_valid = (s0_valid && !arb_need_gpa && arb_bits_valid) ? 1u : 0u;
    d.s2_valid = q.s1_valid;
    if (q.s1_valid) {
      d.r_2 = q.l2_s1_rdata;
      d.s2_valid_vec = bitset_get(q.l2_valid, r_idx);
      d.s2_g_vec = bitset_get(q.l2_g, r_idx);
    }

    // 5. FSM, count, response flags, and l2_refill (PTW.scala:595-759)
    uint8_t next_state = q.state;
    uint8_t next_resp_valid = 0;
    uint8_t next_l2_refill = 0;
    uint8_t next_count = q.count;
    uint8_t next_resp_ae_ptw = q.resp_ae_ptw;
    uint8_t next_resp_ae_final = q.resp_ae_final;
    uint8_t next_resp_pf = q.resp_pf;
    uint8_t next_resp_gf = q.resp_gf;
    uint8_t next_resp_hr = q.resp_hr;
    uint8_t next_resp_hw = q.resp_hw;
    uint8_t next_resp_hx = q.resp_hx;

    const uint8_t dest_mask = (q.r_req_dest < 2u) ? uint8_t(1u << q.r_req_dest) : 0u;

    switch (q.state) {
      case s_ready:
        if (arb_fire) {
          d.r_req_addr = arb_addr;
          d.r_req_need_gpa = arb_need_gpa ? 1u : 0u;
          d.r_req_dest = arb_chosen;
          next_state = arb_bits_valid ? s_req : s_ready;
          next_count = 0;
          next_resp_ae_ptw = 0;
          next_resp_ae_final = 0;
          next_resp_pf = 0;
          next_resp_gf = 0;
          next_resp_hr = 1;
          next_resp_hw = 1;
          next_resp_hx = 1;
        }
        break;
      case s_req:
        if (pte_cache_hit) {
          next_count = uint8_t((q.count + 1u) & 3u);
        } else {
          next_state = in.io_mem_req_ready ? s_wait1 : s_req;
        }
        if (q.resp_gf) {
          next_state = s_ready;
          next_resp_valid |= dest_mask;
        }
        break;
      case s_wait1:
        next_state = t.l2_hit ? s_req : s_wait2;
        break;
      case s_wait2:
        next_state = s_wait3;
        if (in.io_mem_s2_xcpt_ae_ld) {
          next_resp_ae_ptw = 1;
          next_state = s_ready;
          next_resp_valid |= dest_mask;
        }
        break;
      case s_fragment_superpage:
        next_state = s_ready;
        next_resp_valid |= dest_mask;
        if (!t.homogeneous) {
          next_count = Q::kPgLevels - 1;
        }
        break;
      default:
        break;
    }

    const bool l2_hit_ok = t.l2_hit && !t.l2_error && (q.resp_gf == 0);
    if (l2_hit_ok) {
      next_state = s_ready;
      next_resp_valid |= dest_mask;
      next_count = Q::kPgLevels - 1;
    }

    if (q.mem_resp_valid) {
      next_state = s_req;
      if (traverse) {
        next_count = uint8_t((q.count + 1u) & 3u);
      } else {
        const bool ae = pte_v && invalid_paddr;
        const bool pf = pte_v && (pte_rsv != 0);
        const bool success = pte_v && !ae && !pf;
        next_l2_refill = (success && (q.count == Q::kPgLevels - 1) && (q.r_req_need_gpa == 0)) ? 1u : 0u;
        next_count = q.count;
        if (success && kPageGranularityPMPs && (q.count != Q::kPgLevels - 1)) {
          next_state = s_fragment_superpage;
        } else {
          next_state = s_ready;
          next_resp_valid |= dest_mask;
        }
        next_resp_ae_ptw = (ae && (q.count < Q::kPgLevels - 1) && pte_table) ? 1u : 0u;
        next_resp_ae_final = (ae && pte_leaf) ? 1u : 0u;
        next_resp_pf = pf ? 1u : 0u;
        next_resp_gf = 0;
        next_resp_hr = 1;
        next_resp_hw = 1;
        next_resp_hx = 1;
      }
    }

    if (in.io_mem_s2_nack) {
      next_state = s_req;
    }

    d.resp_valid = next_resp_valid;
    d.l2_refill = next_l2_refill;
    d.count = next_count;
    d.resp_ae_ptw = next_resp_ae_ptw;
    d.resp_ae_final = next_resp_ae_final;
    d.resp_pf = next_resp_pf;
    d.resp_gf = next_resp_gf;
    d.resp_hr = next_resp_hr;
    d.resp_hw = next_resp_hw;
    d.resp_hx = next_resp_hx;

    // 6. r_pte update (PTW.scala:675-695)
    const bool s_req_pte_hit = (q.state == s_req) && pte_cache_hit;
    if (l2_hit_ok || s_req_pte_hit) {
      d.r_pte_ppn = l2_hit_ok ? ((q.r_2 >> 6) & chisel::low_mask(Q::kPpnBits)) : uint64_t(pte_cache_data);
      d.r_pte_d = chisel::bit(q.r_2, 5) ? 1u : 0u;
      d.r_pte_a = chisel::bit(q.r_2, 4) ? 1u : 0u;
      d.r_pte_g = q.s2_g_vec;
      d.r_pte_u = chisel::bit(q.r_2, 3) ? 1u : 0u;
      d.r_pte_x = chisel::bit(q.r_2, 2) ? 1u : 0u;
      d.r_pte_w = chisel::bit(q.r_2, 1) ? 1u : 0u;
      d.r_pte_r = chisel::bit(q.r_2, 0) ? 1u : 0u;
      d.r_pte_v = 1u;
    } else if (q.mem_resp_valid) {
      d.r_pte_ppn = pte_ppn;
      d.r_pte_d = pte_d ? 1u : 0u;
      d.r_pte_a = pte_a ? 1u : 0u;
      d.r_pte_g = pte_g ? 1u : 0u;
      d.r_pte_u = pte_u ? 1u : 0u;
      d.r_pte_x = pte_x ? 1u : 0u;
      d.r_pte_w = pte_w ? 1u : 0u;
      d.r_pte_r = pte_r ? 1u : 0u;
      d.r_pte_v = pte_v ? 1u : 0u;
    } else if (q.state == s_fragment_superpage && !t.homogeneous && q.count != Q::kPgLevels - 1) {
      if (q.count == 1) {
        d.r_pte_ppn = (q.r_pte_ppn & ~chisel::low_mask(Q::kPgLevelBits))
                    | (uint64_t(q.r_req_addr) & chisel::low_mask(Q::kPgLevelBits));
      } else {
        d.r_pte_ppn = (q.r_pte_ppn & ~chisel::low_mask(2 * Q::kPgLevelBits))
                    | (uint64_t(q.r_req_addr) & chisel::low_mask(2 * Q::kPgLevelBits));
      }
    } else if (arb_fire) {
      d.r_pte_ppn = in.io_dpath_ptbr_ppn;
    }

    // 7. Unreset pipeline registers (PTW.scala:309-310,516)
    d.invalidated = (in.io_dpath_sfence_valid || (q.invalidated && q.state != s_ready)) ? 1u : 0u;
    d.mem_resp_valid = in.io_mem_resp_valid;
    d.mem_resp_data = in.io_mem_resp_bits_data;

    // 8. Reset-controlled registers: state, pte_plru, pte_valid, l2_valid (PTW.scala:271,362-363,419)
    if (in.reset) {
      d.state = s_ready;
      d.pte_plru = 0;
      d.pte_valid = 0;
      bitset_clear_all(q.l2_valid, d.l2_valid);
    } else {
      d.state = next_state;
      if (s_req_pte_hit) {
        d.pte_plru = plru_access(q.pte_plru, uint8_t(chisel::OHToUInt<Q::kNPTECacheEntries>(pte_hits)));
      } else if (pte_refill) {
        d.pte_plru = plru_access(q.pte_plru, pte_repl_way);
      }
      if (in.io_dpath_sfence_valid && !in.io_dpath_sfence_bits_rs1) {
        d.pte_valid = 0;
      } else if (pte_refill) {
        d.pte_valid = q.pte_valid | uint8_t(1u << pte_repl_way);
      }
      if (q.s2_valid && t.l2_error) {
        bitset_clear_all(q.l2_valid, d.l2_valid);
      } else if (in.io_dpath_sfence_valid) {
        if (in.io_dpath_sfence_bits_rs1) {
          const uint32_t sf_idx = uint32_t((in.io_dpath_sfence_bits_addr >> Q::kPgIdxBits)
                                           & chisel::low_mask(Q::kL2IdxBits));
          bitset_set(q.l2_valid, d.l2_valid, sf_idx, false);
        } else if (in.io_dpath_sfence_bits_rs2) {
          for (int w = 0; w < Q::kL2MaskWords; ++w) {
            const uint64_t nv = q.l2_valid[w] & q.l2_g[w];
            if (nv != q.l2_valid[w]) d.l2_valid.at(w) = nv;
          }
        } else {
          bitset_clear_all(q.l2_valid, d.l2_valid);
        }
      } else if (l2_write_en) {
        bitset_set(q.l2_valid, d.l2_valid, r_idx, true);
      }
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
