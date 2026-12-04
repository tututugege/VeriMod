// ITLB model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module ITLB, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/ITLB_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/ITLB_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/ITLB_io.h"
struct ITLB {
  using In = ITLB_In; using Out = ITLB_Out; using Care = ITLB_Care; using Out_S = ITLB_Out_S;
  using In_0 = ITLB_In_0; using Out_0 = ITLB_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
  static constexpr int kPgLevels = boom_cfg::kPgLevels;
  static constexpr int kPgIdxBits = 12;
  static constexpr int kPgLevelBits = 9;
  static constexpr int kVAddrBits = kPgIdxBits + kPgLevels * kPgLevelBits;
  static constexpr int kVPNBits = kVAddrBits - kPgIdxBits;
  static constexpr int kPAddrBits = 32;
  static constexpr int kPPNBits = kPAddrBits - kPgIdxBits;
  static constexpr int kNPMPs = boom_cfg::kNPMPs;
  static constexpr int kPmpGranularity = boom_cfg::kPmpGranularity;
  static constexpr int kLgMaxSize = chisel::log2ceil(boom_cfg::kFetchWidth * (boom_cfg::kInstBits / 8));
  static constexpr int kNSectors = 4;
  static constexpr int kNSectoredWays = 32 / kNSectors;
  static constexpr int kNSuperpageEntries = 4;
  static constexpr bool kHasSpecialEntry = (kPmpGranularity < (1 << kPgIdxBits));
  static constexpr int kNEntries = kNSectoredWays + kNSuperpageEntries + (kHasSpecialEntry ? 1 : 0);

  enum State : uint8_t { kReady = 0, kRequest = 1, kWait = 2, kWaitInvalidate = 3 };

  struct TLBData {
    uint32_t ppn = 0;   // 20 bits
    uint8_t u = 0;
    uint8_t g = 0;
    uint8_t ae_ptw = 0;
    uint8_t ae_final = 0;
    uint8_t pf = 0;
    uint8_t gf = 0;
    uint8_t sx = 0;
    uint8_t px = 0;
  };
  struct SectoredEntry {
    uint32_t tag_vpn = 0;
    TLBData data[kNSectors]{};
  };
  struct SuperpageEntry {
    uint32_t tag_vpn = 0;
    uint8_t level = 0;
    TLBData data{};
  };

  llmcpp::DArr<SectoredEntry, kNSectoredWays> sectored{};
  llmcpp::DArr<SuperpageEntry, kNSuperpageEntries> superpage{};
  SuperpageEntry special{};
  uint32_t sectored_valid = 0;   // bit w*kNSectors + s
  uint8_t superpage_valid = 0;   // bit w
  uint8_t special_valid = 0;

  uint8_t state = 0;
  uint32_t r_refill_tag = 0;
  uint8_t r_superpage_repl_addr = 0;
  uint8_t r_sectored_repl_addr = 0;
  uint8_t r_sectored_hit_valid = 0;
  uint8_t r_sectored_hit_bits = 0;
  uint8_t r_need_gpa = 0;
  uint8_t sectored_plru = 0;     // 7 bits (PseudoLRU<8>)
  uint8_t superpage_plru = 0;    // 3 bits (PseudoLRU<4>)
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
  uint32_t vpn = 0;
  bool vm_enabled = false;
  bool bad_va = false;
  bool tlb_miss = false;
  bool multiple_hits = false;
  uint8_t prot_x = 0;
  uint16_t hits_vec = 0;       // [0..7] sectored, [8..11] superpage, [12] special
  uint8_t sector_hits = 0;     // 8 bits
  uint8_t superpage_hits = 0;  // 4 bits
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
  // Models Rocket TLB (ITLB) in generators/rocket-chip/src/main/scala/rocket/TLB.scala,
  // PMAChecker (PMA.scala) and PMPChecker_s3 (PMP.scala) for MediumBoomV3Config.
  // ph_state drives PTW request outputs from q; ph_0 performs lookup, PMP/PMA checks,
  // and response generation; ph_next updates FSM, PLRU, refill, sfence, and reset state.

  static constexpr int kPgLevels = Q::kPgLevels;
  static constexpr int kPgIdxBits = Q::kPgIdxBits;
  static constexpr int kPgLevelBits = Q::kPgLevelBits;
  static constexpr int kVAddrBits = Q::kVAddrBits;
  static constexpr int kVPNBits = Q::kVPNBits;
  static constexpr int kPAddrBits = Q::kPAddrBits;
  static constexpr int kPPNBits = Q::kPPNBits;
  static constexpr int kNPMPs = Q::kNPMPs;
  static constexpr int kPmpGranularity = Q::kPmpGranularity;
  static constexpr int kLgMaxSize = Q::kLgMaxSize;
  static constexpr int kNSectors = Q::kNSectors;
  static constexpr int kNSectoredWays = Q::kNSectoredWays;
  static constexpr int kNSuperpageEntries = Q::kNSuperpageEntries;
  static constexpr int kNEntries = Q::kNEntries;
  static constexpr uint8_t kReady = Q::kReady;
  static constexpr uint8_t kRequest = Q::kRequest;
  static constexpr uint8_t kWait = Q::kWait;
  static constexpr uint8_t kWaitInvalidate = Q::kWaitInvalidate;
  using TLBData = Q::TLBData;
  using SectoredEntry = Q::SectoredEntry;
  using SuperpageEntry = Q::SuperpageEntry;

  struct PmpCfg {
    uint32_t addr;
    uint32_t mask;
    uint8_t cfg_a;
    uint8_t cfg_l;
    uint8_t cfg_x;
  };

  LLMCPP_HELPER PmpCfg read_pmp(const In_0& in, unsigned idx) {
    switch (idx) {
      case 0: return {in.io_ptw_pmp_0_addr, in.io_ptw_pmp_0_mask, in.io_ptw_pmp_0_cfg_a, in.io_ptw_pmp_0_cfg_l, in.io_ptw_pmp_0_cfg_x};
      case 1: return {in.io_ptw_pmp_1_addr, in.io_ptw_pmp_1_mask, in.io_ptw_pmp_1_cfg_a, in.io_ptw_pmp_1_cfg_l, in.io_ptw_pmp_1_cfg_x};
      case 2: return {in.io_ptw_pmp_2_addr, in.io_ptw_pmp_2_mask, in.io_ptw_pmp_2_cfg_a, in.io_ptw_pmp_2_cfg_l, in.io_ptw_pmp_2_cfg_x};
      case 3: return {in.io_ptw_pmp_3_addr, in.io_ptw_pmp_3_mask, in.io_ptw_pmp_3_cfg_a, in.io_ptw_pmp_3_cfg_l, in.io_ptw_pmp_3_cfg_x};
      case 4: return {in.io_ptw_pmp_4_addr, in.io_ptw_pmp_4_mask, in.io_ptw_pmp_4_cfg_a, in.io_ptw_pmp_4_cfg_l, in.io_ptw_pmp_4_cfg_x};
      case 5: return {in.io_ptw_pmp_5_addr, in.io_ptw_pmp_5_mask, in.io_ptw_pmp_5_cfg_a, in.io_ptw_pmp_5_cfg_l, in.io_ptw_pmp_5_cfg_x};
      case 6: return {in.io_ptw_pmp_6_addr, in.io_ptw_pmp_6_mask, in.io_ptw_pmp_6_cfg_a, in.io_ptw_pmp_6_cfg_l, in.io_ptw_pmp_6_cfg_x};
      default: return {in.io_ptw_pmp_7_addr, in.io_ptw_pmp_7_mask, in.io_ptw_pmp_7_cfg_a, in.io_ptw_pmp_7_cfg_l, in.io_ptw_pmp_7_cfg_x};
    }
  }

  // PMP.scala / PMPChecker_s3.sv: size=3 (8-byte fetch) => lsbMask = 0b111
  LLMCPP_HELPER bool pmp_check_x(const In_0& in, uint32_t addr32, uint8_t prv2) {
    constexpr uint32_t lsb_mask = (1u << kLgMaxSize) - 1u;
    const bool prv_default = (prv2 & 2u) != 0;
    uint32_t prev_addr = 0;
    for (unsigned i = 0; i < (unsigned)kNPMPs; ++i) {
      const PmpCfg pmp = read_pmp(in, i);
      const bool napot = (pmp.cfg_a & 2u) != 0;
      const bool tor = !napot && ((pmp.cfg_a & 1u) != 0);
      bool hit = false;
      bool aligned = false;
      if (napot) {
        const uint32_t comparand = pmp.addr << 2;
        hit = (((addr32 ^ comparand) & ~(pmp.mask | lsb_mask)) == 0);
        aligned = ((lsb_mask & ~pmp.mask) == 0);
      } else if (tor) {
        const uint32_t upper = pmp.addr << 2;
        const uint32_t lower = prev_addr << 2;
        const bool lo_ok = (i == 0) || ((addr32 | lsb_mask) >= lower);
        const bool hi_ok = (addr32 < upper);
        hit = lo_ok && hi_ok;
        const bool straddle_lo = (i != 0) && ((addr32 >> kLgMaxSize) == (prev_addr >> 1)) && ((prev_addr & 1u) != 0) && (((addr32 >> 2) & 1u) == 0);
        const bool straddle_hi = ((addr32 >> kLgMaxSize) == (pmp.addr >> 1)) && ((pmp.addr & 1u) != 0);
        aligned = !(straddle_lo || straddle_hi);
      }
      if (hit) {
        const bool ignore = prv_default && (pmp.cfg_l == 0);
        return aligned && ((pmp.cfg_x != 0) || ignore);
      }
      prev_addr = pmp.addr;
    }
    return prv_default;
  }

  // PMA.scala / PMAChecker.sv: check legal_address and executable (io_resp_x) for 40-bit paddr
  LLMCPP_HELPER bool pma_check_x(uint64_t paddr) {
    const uint64_t p12 = paddr >> 12;
    const uint64_t p16 = paddr >> 16;
    const uint64_t p26 = paddr >> 26;
    const uint64_t p28 = paddr >> 28;
    const bool legal =
        (p12 == 0x0ULL) || (p12 == 0x1ULL) || (p12 == 0x3ULL) ||
        (p16 == 0x1ULL) || (p12 == 0x100ULL) || (p12 == 0x110ULL) ||
        (p16 == 0x200ULL) || (p12 == 0x2010ULL) || (p16 == 0x800ULL) ||
        (p26 == 0x3ULL) || (p12 == 0x10020ULL) || (p28 == 0x8ULL);
    if (!legal) return false;
    const bool exec =
        ((paddr & 0x9E113000ULL) == 0x00000000ULL) ||
        ((paddr & 0x9E113000ULL) == 0x00003000ULL) ||
        ((paddr & 0x9E110000ULL) == 0x00010000ULL) ||
        ((paddr & 0x9E110000ULL) == 0x08000000ULL) ||
        ((paddr & 0x90000000ULL) == 0x80000000ULL);
    return exec;
  }

  // TLB.scala:176 TLBEntry.hit (superpage = true)
  LLMCPP_HELPER bool superpage_match(const SuperpageEntry& e, uint32_t vpn, bool superpage_only) {
    const uint32_t diff = e.tag_vpn ^ vpn;
    for (int j = 0; j < kPgLevels; ++j) {
      const int base = (kPgLevels - 1 - j) * kPgLevelBits;
      const bool ignore = (e.level < (uint8_t)j) || (superpage_only && (j == kPgLevels - 1));
      if (!ignore && (((diff >> base) & (uint32_t)chisel::low_mask(kPgLevelBits)) != 0)) return false;
    }
    return true;
  }

  // TLB.scala:188 TLBEntry.ppn (superpage = true)
  LLMCPP_HELPER uint32_t superpage_ppn(const SuperpageEntry& e, uint32_t vpn, bool superpage_only) {
    const uint32_t mask_lvl = (uint32_t)chisel::low_mask(kPgLevelBits);
    uint32_t res = (e.data.ppn >> (kPgLevelBits * (kPgLevels - 1))) & (uint32_t)chisel::low_mask(kPPNBits - kPgLevelBits * (kPgLevels - 1));
    for (int j = 1; j < kPgLevels; ++j) {
      const int shift = (kPgLevels - 1 - j) * kPgLevelBits;
      const bool ignore = (e.level < (uint8_t)j) || (superpage_only && (j == kPgLevels - 1));
      const uint32_t v_chunk = ignore ? ((vpn >> shift) & mask_lvl) : 0u;
      const uint32_t p_chunk = (e.data.ppn >> shift) & mask_lvl;
      res = (res << kPgLevelBits) | (v_chunk | p_chunk);
    }
    return res & (uint32_t)chisel::low_mask(kPPNBits);
  }

  // PseudoLRU.scala: tree-based PLRU victim selection and access update
  template <int Ways>
  LLMCPP_HELPER uint8_t plru_way(uint8_t state) {
    constexpr int K = chisel::log2ceil(Ways);
    unsigned lo = 0;
    unsigned len = (1u << K) - 1u;
    uint8_t res = 0;
    for (int lvl = 0; lvl < K; ++lvl) {
      const unsigned root = lo + len - 1u;
      const unsigned sub_len = (len - 1u) >> 1;
      const uint8_t b = (state >> root) & 1u;
      res = (uint8_t)((res << 1) | b);
      if (b) lo += sub_len;
      len = sub_len;
    }
    return res;
  }

  template <int Ways>
  LLMCPP_HELPER uint8_t plru_access(uint8_t state, unsigned way) {
    constexpr int K = chisel::log2ceil(Ways);
    unsigned lo = 0;
    unsigned len = (1u << K) - 1u;
    uint8_t next = state;
    for (int lvl = 0; lvl < K; ++lvl) {
      const unsigned root = lo + len - 1u;
      const unsigned sub_len = (len - 1u) >> 1;
      const unsigned wbit = (way >> (K - 1 - lvl)) & 1u;
      if (wbit) {
        next &= (uint8_t)~(1u << root);
        lo += sub_len;
      } else {
        next |= (uint8_t)(1u << root);
      }
      len = sub_len;
    }
    return next;
  }

  // TLB.scala:631 replacementEntry
  template <int Ways>
  LLMCPP_HELPER uint8_t replacement_entry(uint8_t valids, uint8_t alt) {
    const uint8_t mask = (uint8_t)chisel::low_mask(Ways);
    if ((valids & mask) == mask) return alt;
    return (uint8_t)chisel::PriorityEncoder<Ways>((uint64_t)(~valids & mask));
  }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 3 outputs:
    //   io_ptw_req_bits_bits_addr io_ptw_req_bits_bits_need_gpa io_ptw_req_valid
    out.io_ptw_req_valid = (q.state == kRequest) ? 1 : 0;
    out.io_ptw_req_bits_bits_addr = q.r_refill_tag;
    out.io_ptw_req_bits_bits_need_gpa = q.r_need_gpa;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   io_resp_ae_inst io_resp_miss io_resp_paddr io_resp_pf_inst
    //   inputs that become readable at this phase (85):
    //     io_ptw_pmp_0_addr io_ptw_pmp_0_cfg_a io_ptw_pmp_0_cfg_l io_ptw_pmp_0_cfg_r io_ptw_pmp_0_cfg_w
    //     io_ptw_pmp_0_cfg_x io_ptw_pmp_0_mask io_ptw_pmp_1_addr io_ptw_pmp_1_cfg_a io_ptw_pmp_1_cfg_l
    //     io_ptw_pmp_1_cfg_r io_ptw_pmp_1_cfg_w io_ptw_pmp_1_cfg_x io_ptw_pmp_1_mask io_ptw_pmp_2_addr
    //     io_ptw_pmp_2_cfg_a io_ptw_pmp_2_cfg_l io_ptw_pmp_2_cfg_r io_ptw_pmp_2_cfg_w io_ptw_pmp_2_cfg_x
    //     io_ptw_pmp_2_mask io_ptw_pmp_3_addr io_ptw_pmp_3_cfg_a io_ptw_pmp_3_cfg_l io_ptw_pmp_3_cfg_r
    //     io_ptw_pmp_3_cfg_w io_ptw_pmp_3_cfg_x io_ptw_pmp_3_mask io_ptw_pmp_4_addr io_ptw_pmp_4_cfg_a
    //     io_ptw_pmp_4_cfg_l io_ptw_pmp_4_cfg_r io_ptw_pmp_4_cfg_w io_ptw_pmp_4_cfg_x io_ptw_pmp_4_mask
    //     io_ptw_pmp_5_addr io_ptw_pmp_5_cfg_a io_ptw_pmp_5_cfg_l io_ptw_pmp_5_cfg_r io_ptw_pmp_5_cfg_w
    //     io_ptw_pmp_5_cfg_x io_ptw_pmp_5_mask io_ptw_pmp_6_addr io_ptw_pmp_6_cfg_a io_ptw_pmp_6_cfg_l
    //     io_ptw_pmp_6_cfg_r io_ptw_pmp_6_cfg_w io_ptw_pmp_6_cfg_x io_ptw_pmp_6_mask io_ptw_pmp_7_addr
    //     io_ptw_pmp_7_cfg_a io_ptw_pmp_7_cfg_l io_ptw_pmp_7_cfg_r io_ptw_pmp_7_cfg_w io_ptw_pmp_7_cfg_x
    //     io_ptw_pmp_7_mask io_ptw_ptbr_mode io_ptw_req_ready io_ptw_resp_bits_ae_final io_ptw_resp_bits_ae_ptw
    //     io_ptw_resp_bits_gf io_ptw_resp_bits_homogeneous io_ptw_resp_bits_hr io_ptw_resp_bits_hw
    //     io_ptw_resp_bits_hx io_ptw_resp_bits_level io_ptw_resp_bits_pf io_ptw_resp_bits_pte_a
    //     io_ptw_resp_bits_pte_d io_ptw_resp_bits_pte_g io_ptw_resp_bits_pte_ppn io_ptw_resp_bits_pte_r
    //     io_ptw_resp_bits_pte_u io_ptw_resp_bits_pte_v io_ptw_resp_bits_pte_w io_ptw_resp_bits_pte_x
    //     io_ptw_resp_valid io_ptw_status_debug io_req_bits_prv io_req_bits_vaddr io_sfence_bits_addr
    //     io_sfence_bits_rs1 io_sfence_bits_rs2 io_sfence_valid reset
    const uint32_t vpn = (uint32_t)((in.io_req_bits_vaddr >> kPgIdxBits) & chisel::low_mask(kVPNBits));
    const uint8_t priv = in.io_req_bits_prv;
    const bool priv_s = (priv & 1u) != 0;
    const bool priv_uses_vm = (priv <= 1u);
    const bool stage1_en = ((in.io_ptw_ptbr_mode >> 3) & 1u) != 0;
    const bool vm_enabled = stage1_en && priv_uses_vm;
    const bool do_refill = (in.io_ptw_resp_valid != 0);

    // TLB.scala:405 PMP/PMA physical address & privilege calculation
    const uint32_t special_ppn_val = superpage_ppn(q.special, vpn, false);
    const uint32_t mpu_ppn = do_refill
        ? (uint32_t)(in.io_ptw_resp_bits_pte_ppn & chisel::low_mask(kPPNBits))
        : (vm_enabled ? special_ppn_val : (uint32_t)((in.io_req_bits_vaddr >> kPgIdxBits) & chisel::low_mask(28)));
    const uint64_t mpu_physaddr = ((uint64_t)mpu_ppn << kPgIdxBits) | (in.io_req_bits_vaddr & chisel::low_mask(kPgIdxBits));
    const uint8_t mpu_priv = do_refill ? 1u : (uint8_t)((in.io_ptw_status_debug << 2) | priv);
    const bool deny_debug = ((mpu_priv & 4u) == 0) && (mpu_ppn == 0);
    const bool pma_x = pma_check_x(mpu_physaddr);
    const bool pmp_x = pmp_check_x(in, (uint32_t)(mpu_physaddr & 0xFFFFFFFFULL), mpu_priv & 3u);
    const uint8_t prot_x = (pma_x && !deny_debug && pmp_x) ? 1 : 0;

    // TLB.scala:435 hit check across sectored, superpage, and special entries
    const uint32_t sector_idx = vpn & (uint32_t)(kNSectors - 1);
    uint8_t sector_hits = 0;
    uint16_t hits_vec = 0;
    uint32_t ppn_out = 0;
    bool pf_inst = false;
    bool ae_inst = false;

    for (unsigned w = 0; w < (unsigned)kNSectoredWays; ++w) {
      const uint8_t valids4 = (uint8_t)((q.sectored_valid >> (w * kNSectors)) & 0xFu);
      const bool tag_match = (((q.sectored[w].tag_vpn ^ vpn) >> 2) == 0);
      if ((valids4 != 0) && tag_match) sector_hits |= (uint8_t)(1u << w);
      const bool hit_w = vm_enabled && (((valids4 >> sector_idx) & 1u) != 0) && tag_match;
      if (hit_w) {
        hits_vec |= (uint16_t)(1u << w);
        const TLBData& d = q.sectored[w].data[sector_idx];
        ppn_out |= d.ppn;
        const bool priv_x_ok = priv_s ? (d.u == 0) : (d.u != 0);
        const bool x_ok = priv_x_ok && (d.sx != 0);
        if (((!x_ok && (d.ae_ptw == 0)) || (d.pf != 0)) && (d.gf == 0)) pf_inst = true;
        if (!((d.px != 0) && (d.ae_ptw == 0) && (d.ae_final == 0))) ae_inst = true;
      }
    }

    uint8_t superpage_hits = 0;
    for (unsigned w = 0; w < (unsigned)kNSuperpageEntries; ++w) {
      const bool s_hit = (((q.superpage_valid >> w) & 1u) != 0) && superpage_match(q.superpage[w], vpn, true);
      if (s_hit) superpage_hits |= (uint8_t)(1u << w);
      if (vm_enabled && s_hit) {
        hits_vec |= (uint16_t)(1u << (kNSectoredWays + w));
        const TLBData& d = q.superpage[w].data;
        ppn_out |= superpage_ppn(q.superpage[w], vpn, true);
        const bool priv_x_ok = priv_s ? (d.u == 0) : (d.u != 0);
        const bool x_ok = priv_x_ok && (d.sx != 0);
        if (((!x_ok && (d.ae_ptw == 0)) || (d.pf != 0)) && (d.gf == 0)) pf_inst = true;
        if (!((d.px != 0) && (d.ae_ptw == 0) && (d.ae_final == 0))) ae_inst = true;
      }
    }

    if (vm_enabled && (q.special_valid != 0) && superpage_match(q.special, vpn, false)) {
      hits_vec |= (uint16_t)(1u << (kNSectoredWays + kNSuperpageEntries));
      const TLBData& d = q.special.data;
      ppn_out |= special_ppn_val;
      const bool priv_x_ok = priv_s ? (d.u == 0) : (d.u != 0);
      const bool x_ok = priv_x_ok && (d.sx != 0);
      if (((!x_ok && (d.ae_ptw == 0)) || (d.pf != 0)) && (d.gf == 0)) pf_inst = true;
      if (!((prot_x != 0) && (d.ae_ptw == 0) && (d.ae_final == 0))) ae_inst = true;
    }

    if (!vm_enabled) {
      ppn_out |= (uint32_t)((in.io_req_bits_vaddr >> kPgIdxBits) & chisel::low_mask(kPPNBits));
      if (prot_x == 0) ae_inst = true;
    }

    const uint64_t top2 = (in.io_req_bits_vaddr >> (kVAddrBits - 1)) & 3ULL;
    const bool bad_va = vm_enabled && (top2 != 0 && top2 != 3);
    const bool tlb_miss = vm_enabled && !bad_va && (hits_vec == 0);
    const bool multiple_hits = chisel::PopCount<kNEntries>(hits_vec) >= 2u;

    t.vpn = vpn;
    t.vm_enabled = vm_enabled;
    t.bad_va = bad_va;
    t.tlb_miss = tlb_miss;
    t.multiple_hits = multiple_hits;
    t.prot_x = prot_x;
    t.hits_vec = hits_vec;
    t.sector_hits = sector_hits;
    t.superpage_hits = superpage_hits;

    out.io_resp_miss = (do_refill || tlb_miss || multiple_hits) ? 1 : 0;
    out.io_resp_paddr = (ppn_out << kPgIdxBits) | (uint32_t)(in.io_req_bits_vaddr & chisel::low_mask(kPgIdxBits));
    out.io_resp_pf_inst = (bad_va || pf_inst) ? 1 : 0;
    out.io_resp_ae_inst = ae_inst ? 1 : 0;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool do_refill = (in.io_ptw_resp_valid != 0);
    const bool sfence = (in.io_sfence_valid != 0);
    const bool req_fire = (q.state == kReady) && (in.io_req_valid != 0);
    const bool invalidate_refill = (q.state == kRequest) || (q.state == kWaitInvalidate) || sfence;

    // 1. PTW refill (TLB.scala:440)
    if (do_refill) {
      const bool pte_v = (in.io_ptw_resp_bits_pte_v != 0);
      const bool pte_r = (in.io_ptw_resp_bits_pte_r != 0);
      const bool pte_w = (in.io_ptw_resp_bits_pte_w != 0);
      const bool pte_x = (in.io_ptw_resp_bits_pte_x != 0);
      const bool pte_a = (in.io_ptw_resp_bits_pte_a != 0);
      const bool pte_leaf_perm = pte_v && (pte_r || (pte_x && !pte_w)) && pte_a;
      TLBData new_entry{};
      new_entry.ppn = (uint32_t)(in.io_ptw_resp_bits_pte_ppn & chisel::low_mask(kPPNBits));
      new_entry.u = in.io_ptw_resp_bits_pte_u;
      new_entry.g = (in.io_ptw_resp_bits_pte_g & in.io_ptw_resp_bits_pte_v) ? 1 : 0;
      new_entry.ae_ptw = in.io_ptw_resp_bits_ae_ptw;
      new_entry.ae_final = in.io_ptw_resp_bits_ae_final;
      new_entry.pf = in.io_ptw_resp_bits_pf;
      new_entry.gf = in.io_ptw_resp_bits_gf;
      new_entry.sx = (pte_leaf_perm && pte_x) ? 1 : 0;
      new_entry.px = t.prot_x;

      if (in.io_ptw_resp_bits_homogeneous == 0) {
        d.special.tag_vpn = q.r_refill_tag;
        d.special.level = in.io_ptw_resp_bits_level;
        d.special.data = new_entry;
        d.special_valid = 1;
      } else if (in.io_ptw_resp_bits_level < (kPgLevels - 1)) {
        const unsigned w = q.r_superpage_repl_addr;
        const uint8_t lvl = in.io_ptw_resp_bits_level & 1u;
        d.superpage.update(w, [&](auto& e) {
          e.tag_vpn = q.r_refill_tag;
          e.level = lvl;
          e.data = new_entry;
        });
        if (invalidate_refill) {
          d.superpage_valid &= (uint8_t)~(1u << w);
        } else {
          d.superpage_valid |= (uint8_t)(1u << w);
        }
      } else {
        const unsigned w = (q.r_sectored_hit_valid != 0) ? q.r_sectored_hit_bits : q.r_sectored_repl_addr;
        const unsigned sidx = q.r_refill_tag & (unsigned)(kNSectors - 1);
        d.sectored.update(w, [&](auto& e) {
          e.tag_vpn = q.r_refill_tag;
          e.data[sidx] = new_entry;
        });
        uint32_t wmask = 0xFu << (w * kNSectors);
        uint32_t new_bits = (q.r_sectored_hit_valid != 0) ? (q.sectored_valid & wmask) : 0u;
        new_bits |= (1u << (w * kNSectors + sidx));
        if (invalidate_refill) new_bits = 0u;
        d.sectored_valid = (d.sectored_valid & ~wmask) | new_bits;
      }
    }

    // 2. Miss capture (unreset registers) (TLB.scala:582)
    if (req_fire && t.tlb_miss) {
      d.r_refill_tag = t.vpn;
      d.r_need_gpa = (t.hits_vec != 0) ? 1 : 0;
      d.r_superpage_repl_addr = replacement_entry<kNSuperpageEntries>(q.superpage_valid, plru_way<kNSuperpageEntries>(q.superpage_plru));
      uint8_t sec_valids = 0;
      for (unsigned w = 0; w < (unsigned)kNSectoredWays; ++w) {
        if (((q.sectored_valid >> (w * kNSectors)) & 0xFu) != 0) sec_valids |= (uint8_t)(1u << w);
      }
      d.r_sectored_repl_addr = replacement_entry<kNSectoredWays>(sec_valids, plru_way<kNSectoredWays>(q.sectored_plru));
      d.r_sectored_hit_valid = (t.sector_hits != 0) ? 1 : 0;
      d.r_sectored_hit_bits = (uint8_t)chisel::OHToUInt<kNSectoredWays>(t.sector_hits);
    }

    // 3. SFENCE invalidation (reads q, overrides d valid bits) (TLB.scala:610)
    if (sfence) {
      const bool rs1 = (in.io_sfence_bits_rs1 != 0);
      const bool rs2 = (in.io_sfence_bits_rs2 != 0);
      if (rs1) {
        const uint32_t sidx = t.vpn & (uint32_t)(kNSectors - 1);
        for (unsigned w = 0; w < (unsigned)kNSectoredWays; ++w) {
          if (((q.sectored[w].tag_vpn ^ t.vpn) >> 2) == 0) {
            d.sectored_valid &= ~(1u << (w * kNSectors + sidx));
          }
        }
        for (unsigned w = 0; w < (unsigned)kNSuperpageEntries; ++w) {
          if (superpage_match(q.superpage[w], t.vpn, true)) {
            d.superpage_valid &= (uint8_t)~(1u << w);
          }
        }
        if ((q.special_valid != 0) && superpage_match(q.special, t.vpn, false)) {
          d.special_valid = 0;
        }
      } else if (rs2) {
        for (unsigned w = 0; w < (unsigned)kNSectoredWays; ++w) {
          for (unsigned s = 0; s < (unsigned)kNSectors; ++s) {
            if (q.sectored[w].data[s].g == 0) d.sectored_valid &= ~(1u << (w * kNSectors + s));
          }
        }
        for (unsigned w = 0; w < (unsigned)kNSuperpageEntries; ++w) {
          if (q.superpage[w].data.g == 0) d.superpage_valid &= (uint8_t)~(1u << w);
        }
        if (q.special.data.g == 0) d.special_valid = 0;
      } else {
        d.sectored_valid = 0;
        d.superpage_valid = 0;
        d.special_valid = 0;
      }
    }

    // 4. Multiple hits or reset clears all valid bits (TLB.scala:621)
    if (t.multiple_hits || (in.reset != 0)) {
      d.sectored_valid = 0;
      d.superpage_valid = 0;
      d.special_valid = 0;
    }

    // 5. FSM state & PLRU updates (with synchronous reset) (TLB.scala:560, 580-608)
    if (in.reset != 0) {
      d.state = kReady;
      d.sectored_plru = 0;
      d.superpage_plru = 0;
    } else {
      if (do_refill) {
        d.state = kReady;
      } else if ((q.state == kWait) && sfence) {
        d.state = kWaitInvalidate;
      } else if (q.state == kRequest) {
        if (in.io_ptw_req_ready != 0) {
          d.state = sfence ? kWaitInvalidate : kWait;
        } else if (sfence) {
          d.state = kReady;
        }
      } else if (req_fire && t.tlb_miss) {
        d.state = kRequest;
      }

      if ((in.io_req_valid != 0) && t.vm_enabled) {
        if (t.sector_hits != 0) {
          d.sectored_plru = plru_access<kNSectoredWays>(q.sectored_plru, chisel::OHToUInt<kNSectoredWays>(t.sector_hits));
        }
        if (t.superpage_hits != 0) {
          d.superpage_plru = plru_access<kNSuperpageEntries>(q.superpage_plru, chisel::OHToUInt<kNSuperpageEntries>(t.superpage_hits));
        }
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
static_assert(std::is_same_v<ITLB::In, ITLB_In> && std::is_same_v<ITLB::Out, ITLB_Out> && ITLB::kFrameV3, "ITLB: the generated frame was changed");
