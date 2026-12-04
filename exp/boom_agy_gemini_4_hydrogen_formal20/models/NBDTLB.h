// NBDTLB model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module NBDTLB, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/NBDTLB_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/NBDTLB_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/NBDTLB_io.h"
struct NBDTLB {
  using In = NBDTLB_In; using Out = NBDTLB_Out; using Care = NBDTLB_Care; using Out_S = NBDTLB_Out_S;
  using In_0 = NBDTLB_In_0; using Out_0 = NBDTLB_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
  static constexpr int kPgIdxBits = 12;
  static constexpr int kPgLevelBits = 9;
  static constexpr int kPgLevels = boom_cfg::kPgLevels;
  static constexpr int kVpnBits = kPgLevels * kPgLevelBits;
  static constexpr int kPpnBits = 20;
  static constexpr int kNSectors = 4;
  static constexpr int kLgNSectors = chisel::log2ceil(kNSectors);
  static constexpr int kNumSectoredEntries = 2;
  static constexpr int kNumSuperpageEntries = 4;
  static constexpr bool kPageGranularityPMPs = (boom_cfg::kPmpGranularity >= (1 << kPgIdxBits));
  static constexpr bool kHasSpecialEntry = !kPageGranularityPMPs;
  static constexpr int kNumOrdinaryEntries = kNumSectoredEntries + kNumSuperpageEntries;
  static constexpr int kNumAllEntries = kNumOrdinaryEntries + (kHasSpecialEntry ? 1 : 0);
  static constexpr int kNumPhysicalEntries = 1 + (kHasSpecialEntry ? 1 : 0);

  struct EntryData {
    uint32_t ppn{};   // 20 bits
    bool u{};
    bool g{};
    bool ae{};
    bool sw{};
    bool sx{};
    bool sr{};
    bool pw{};
    bool px{};
    bool pr{};
    bool pal{};
    bool paa{};
    bool eff{};
    bool c{};
  };

  struct SuperpageEntry {
    uint32_t tag{};   // 27 bits
    uint8_t level{};  // 2 bits
    EntryData data{};
  };

  llmcpp::DArr<uint32_t, kNumSectoredEntries> sectored_tag{};
  llmcpp::DArr<EntryData, kNumSectoredEntries * kNSectors> sectored_data{};
  uint8_t sectored_valid{};     // 4 valid bits per entry: bit (entry * kNSectors + sector)
  llmcpp::DArr<SuperpageEntry, kNumSuperpageEntries> superpage_entries{};
  uint8_t superpage_valid{};    // kNumSuperpageEntries-bit valid mask
  SuperpageEntry special_entry{};
  bool special_valid{};

  uint8_t state{};              // 2-bit FSM: 0=s_ready, 1=s_request, 2=s_wait, 3=s_wait_invalidate
  uint32_t r_refill_tag{};      // 27 bits
  uint8_t r_superpage_repl_addr{};
  uint8_t r_sectored_repl_addr{};
  uint8_t r_sectored_hit_addr{};
  bool r_sectored_hit{};
  uint8_t sectored_plru{};      // 1-bit PseudoLRU(2)
  uint8_t superpage_plru{};     // 3-bit PseudoLRU(4)
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
  bool vm_enabled{};
  uint32_t vpn{};               // 27 bits
  uint8_t sector_hits{};        // 2 bits
  uint8_t superpage_hits{};     // 4 bits
  bool special_hit{};
  bool tlb_miss{};
  bool multiple_hits{};
  Q::EntryData new_entry{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// Models boom.v3.lsu.NBDTLB and PMPChecker_s3 (tlb.scala, PMP.scala).
// ph_state outputs miss_rdy and latched PTW request valid/addr from q;
// ph_0 performs TLB lookup, PMP/PMA permission checks, and builds resp_0 + refill EntryData in Tmp;
// ph_next updates TLB entries on refill/sfence/multipleHits/reset, FSM state, and PLRU bits.

static constexpr uint8_t kStateReady = 0;
static constexpr uint8_t kStateRequest = 1;
static constexpr uint8_t kStateWait = 2;
static constexpr uint8_t kStateWaitInvalidate = 3;

static constexpr uint8_t kPrvS = 1;

// tlb.scala:73 Entry.sectorTagMatch / hit / ppn
LLMCPP_HELPER bool sector_tag_match(uint32_t tag, uint32_t vpn) {
  return ((tag ^ vpn) >> Q::kLgNSectors) == 0u;
}

LLMCPP_HELPER bool superpage_hit(const Q::SuperpageEntry& e, bool valid, uint32_t vpn, bool superpage_only) {
  if (!valid) return false;
  bool match = true;
  for (int j = 0; j < Q::kPgLevels; ++j) {
    const int base = Q::kVpnBits - (j + 1) * Q::kPgLevelBits;
    const bool ignore = (e.level < (unsigned)j) || (superpage_only && j == Q::kPgLevels - 1);
    const uint32_t mask = (uint32_t)chisel::low_mask(Q::kPgLevelBits);
    if (!ignore && (((e.tag >> base) & mask) != ((vpn >> base) & mask))) match = false;
  }
  return match;
}

LLMCPP_HELPER uint32_t superpage_ppn(const Q::SuperpageEntry& e, uint32_t vpn, bool superpage_only) {
  const uint32_t lvl_mask = (uint32_t)chisel::low_mask(Q::kPgLevelBits);
  uint32_t res = e.data.ppn >> (Q::kPgLevelBits * (Q::kPgLevels - 1));
  for (int j = 1; j < Q::kPgLevels; ++j) {
    const int base = Q::kVpnBits - (j + 1) * Q::kPgLevelBits;
    const bool ignore = (e.level < (unsigned)j) || (superpage_only && j == Q::kPgLevels - 1);
    const uint32_t slice = (((ignore ? vpn : 0u) | e.data.ppn) >> base) & lvl_mask;
    res = (res << Q::kPgLevelBits) | slice;
  }
  return res & (uint32_t)chisel::low_mask(Q::kPpnBits);
}

// PMP.scala:129 PMPChecker.pmp_step (applied from highest index down to 0)
LLMCPP_HELPER void pmp_step(
    uint32_t addr, uint8_t size, bool default_priv, uint32_t prev_addr,
    bool cfg_l, uint8_t cfg_a, bool cfg_r, bool cfg_w, bool cfg_x, uint32_t pmp_addr, uint32_t pmp_mask,
    bool& r, bool& w, bool& x) {
  const uint32_t lsb_mask = (1u << size) - 1u;
  const uint32_t comp = pmp_addr << 2;
  const uint32_t prev_comp = prev_addr << 2;
  const bool napot = (cfg_a & 2u) != 0u;
  const bool tor = !napot && ((cfg_a & 1u) != 0u);
  const bool hit = napot
      ? (((addr ^ comp) & ~(pmp_mask | lsb_mask)) == 0u)
      : (tor && ((addr | lsb_mask) >= prev_comp) && (addr < comp));
  if (hit) {
    const bool ignore = default_priv && !cfg_l;
    bool aligned = false;
    if (napot) {
      aligned = (lsb_mask & ~pmp_mask) == 0u;
    } else {
      const bool straddle_lo = ((addr >> 3) == (prev_comp >> 3)) && ((prev_comp & ~addr & 7u) != 0u);
      const bool straddle_hi = ((addr >> 3) == (comp >> 3)) && ((comp & (addr | lsb_mask) & 7u) != 0u);
      aligned = !(straddle_lo || straddle_hi);
    }
    r = aligned && (cfg_r || ignore);
    w = aligned && (cfg_w || ignore);
    x = aligned && (cfg_x || ignore);
  }
}

// tlb.scala:116 TileLink edge manager address-map properties on 28-bit mpu_ppn
LLMCPP_HELPER bool tl_legal_address(uint32_t p) {
  if ((p >> 20) != 0u) return false;
  const uint32_t lo20 = p & 0xFFFFFu;
  if (lo20 == 0x0u || lo20 == 0x1u || lo20 == 0x3u) return true;
  if ((lo20 >> 5) == 0u && ((lo20 >> 4) & 1u)) return true;          // 0x00010..0x0001f (BootROM)
  if (lo20 == 0x100u || lo20 == 0x110u) return true;
  if ((lo20 & 0xFFFF0u) == 0x02000u) return true;                    // 0x02000..0x0200f (CLINT)
  if (lo20 == 0x02010u) return true;
  if ((lo20 & 0xFFFF0u) == 0x08000u) return true;                    // 0x08000..0x0800f
  if ((lo20 & 0xFC000u) == 0x0C000u) return true;                    // 0x0c000..0x0ffff (PLIC)
  if (lo20 == 0x10020u) return true;
  if ((lo20 & 0xF0000u) == 0x80000u) return true;                    // 0x80000..0x8ffff (DRAM)
  return false;
}

LLMCPP_HELPER void tl_fast_check(
    uint32_t mpu_ppn, bool& cacheable, bool& supports_put_full, bool& supports_exec, bool& supports_eff) {
  const bool legal = tl_legal_address(mpu_ppn);
  const uint32_t p = mpu_ppn & 0xFFFFFu;
  const bool b19 = (p >> 19) & 1u, b16 = (p >> 16) & 1u, b15 = (p >> 15) & 1u, b14 = (p >> 14) & 1u;
  const bool b13 = (p >> 13) & 1u, b8 = (p >> 8) & 1u, b4 = (p >> 4) & 1u, b1 = (p >> 1) & 1u, b0 = p & 1u;

  cacheable = legal && (((!b19) && b15 && (!b14) && (!b4)) || b19);

  const bool put_ok =
      (!b19 && !b16 && !b15 && !b8 && !b4) ||
      (!b19 && !b16 && !b15 && !b13 && b8 && !b0) ||
      (!b19 && !b16 && !b15 && b13 && !b8 && b4 && !b0) ||
      (!b19 && !b16 && b15) ||
      (!b19 && b16 && !b15 && !b13 && !b8 && !b4 && !b0) ||
      (b19 && !b16);
  supports_put_full = legal && put_ok;

  const bool exec_ok =
      (!b19 && !b16 && !b15 && !b14 && !b13 && !b8 && !b4 && !b1 && !b0) ||
      (!b19 && !b16 && !b15 && !b14 && !b13 && !b8 && !b4 && b1 && b0) ||
      (!b19 && !b16 && !b15 && !b14 && !b13 && !b8 && b4) ||
      (!b19 && !b16 && b15 && !b14 && !b13 && !b8 && !b4) ||
      (b19 && !b16);
  supports_exec = legal && exec_ok;

  const bool eff_ok =
      (!b19 && !b16 && !b15 && !b14 && !b13 && !b8 && !b4 && !b1) ||
      (!b19 && !b16 && !b15 && !b14 && !b13 && b8 && !b1 && !b0) ||
      (!b19 && !b16 && !b15 && !b14 && b13 && !b8 && !b4) ||
      (!b19 && !b16 && !b15 && !b14 && b13 && !b8 && b4 && !b1 && !b0) ||
      (!b19 && !b16 && b15 && b14) ||
      (!b19 && b16 && !b15 && !b14 && !b13 && !b8 && !b4 && !b1 && !b0);
  supports_eff = legal && eff_ok;
}

// tlb.scala:279 replacementEntry
LLMCPP_HELPER uint8_t replacement_entry_2(uint8_t valids_mask, uint8_t plru_way) {
  if ((valids_mask & 0x3u) == 0x3u) return plru_way & 1u;
  return (uint8_t)chisel::PriorityEncoder<2>(~valids_mask & 0x3u);
}

LLMCPP_HELPER uint8_t replacement_entry_4(uint8_t valids_mask, uint8_t plru_state) {
  if ((valids_mask & 0xFu) == 0xFu) {
    const uint8_t msb = (plru_state >> 2) & 1u;
    const uint8_t lsb = msb ? ((plru_state >> 1) & 1u) : (plru_state & 1u);
    return (uint8_t)((msb << 1) | lsb);
  }
  return (uint8_t)chisel::PriorityEncoder<4>(~valids_mask & 0xFu);
}

LLMCPP_HELPER uint8_t plru4_next(uint8_t old_state, uint8_t way) {
  const uint8_t set_left_older = ((way >> 1) & 1u) == 0u ? 1u : 0u;
  const uint8_t bit0_inv = (way & 1u) ^ 1u;
  const uint8_t b1 = set_left_older ? ((old_state >> 1) & 1u) : bit0_inv;
  const uint8_t b0 = set_left_older ? bit0_inv : (old_state & 1u);
  return (uint8_t)((set_left_older << 2) | (b1 << 1) | b0);
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 3 outputs:
    //   io_miss_rdy io_ptw_req_bits_bits_addr io_ptw_req_valid
  out.io_miss_rdy = (q.state == kStateReady) ? 1u : 0u;
  out.io_ptw_req_valid = (q.state == kStateRequest) ? 1u : 0u;
  out.io_ptw_req_bits_bits_addr = q.r_refill_tag & (uint32_t)chisel::low_mask(Q::kVpnBits);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 10 outputs:
    //   io_ptw_req_bits_valid io_resp_0_ae_ld io_resp_0_ae_st io_resp_0_cacheable io_resp_0_ma_ld io_resp_0_ma_st
    //   io_resp_0_miss io_resp_0_paddr io_resp_0_pf_ld io_resp_0_pf_st
    //   inputs that become readable at this phase (86):
    //     io_kill io_ptw_pmp_0_addr io_ptw_pmp_0_cfg_a io_ptw_pmp_0_cfg_l io_ptw_pmp_0_cfg_r io_ptw_pmp_0_cfg_w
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
    //     io_ptw_pmp_7_mask io_ptw_ptbr_mode io_ptw_req_ready io_ptw_resp_bits_ae_final io_ptw_resp_bits_homogeneous
    //     io_ptw_resp_bits_level io_ptw_resp_bits_pte_a io_ptw_resp_bits_pte_d io_ptw_resp_bits_pte_g
    //     io_ptw_resp_bits_pte_ppn io_ptw_resp_bits_pte_r io_ptw_resp_bits_pte_u io_ptw_resp_bits_pte_v
    //     io_ptw_resp_bits_pte_w io_ptw_resp_bits_pte_x io_ptw_resp_valid io_ptw_status_debug io_ptw_status_dprv
    //     io_ptw_status_mxr io_ptw_status_sum io_req_0_bits_cmd io_req_0_bits_passthrough io_req_0_bits_size
    //     io_req_0_bits_vaddr io_req_0_valid io_sfence_bits_addr io_sfence_bits_rs1 io_sfence_bits_rs2
    //     io_sfence_valid reset
  // tlb.scala:98 vm_enabled, vpn, mpu_ppn
  const uint8_t priv = in.io_ptw_status_dprv & 3u;
  const bool priv_s = (priv & 1u) != 0u;
  const bool priv_uses_vm = priv <= kPrvS;
  const bool vm_enabled = boom_cfg::kUseVM && ((in.io_ptw_ptbr_mode >> 3) & 1u) && priv_uses_vm && !in.io_req_0_bits_passthrough;
  const uint32_t vpn = (uint32_t)((in.io_req_0_bits_vaddr >> Q::kPgIdxBits) & chisel::low_mask(Q::kVpnBits));
  const uint8_t sector_idx = (uint8_t)(vpn & chisel::low_mask(Q::kLgNSectors));
  const bool do_refill = boom_cfg::kUseVM && in.io_ptw_resp_valid;

  t.vm_enabled = vm_enabled;
  t.vpn = vpn;

  // tlb.scala:107 MPU / PMP check
  uint32_t mpu_ppn = 0;
  if (do_refill) {
    mpu_ppn = (uint32_t)(in.io_ptw_resp_bits_pte_ppn & chisel::low_mask(Q::kPpnBits));
  } else if (vm_enabled && Q::kHasSpecialEntry) {
    mpu_ppn = superpage_ppn(q.special_entry, vpn, false);
  } else {
    mpu_ppn = (uint32_t)((in.io_req_0_bits_vaddr >> Q::kPgIdxBits) & chisel::low_mask(28));
  }
  const uint32_t mpu_physaddr32 = ((mpu_ppn & (uint32_t)chisel::low_mask(Q::kPpnBits)) << Q::kPgIdxBits) |
                                  (uint32_t)(in.io_req_0_bits_vaddr & chisel::low_mask(Q::kPgIdxBits));
  const uint8_t mpu_priv = (boom_cfg::kUseVM && (do_refill || in.io_req_0_bits_passthrough))
                               ? kPrvS
                               : (uint8_t)(((in.io_ptw_status_debug & 1u) << 2) | priv);
  const bool pmp_default_priv = ((mpu_priv >> 1) & 1u) != 0u;
  bool pmp_r = pmp_default_priv, pmp_w = pmp_default_priv, pmp_x = pmp_default_priv;
  pmp_step(mpu_physaddr32, in.io_req_0_bits_size, pmp_default_priv, in.io_ptw_pmp_6_addr, in.io_ptw_pmp_7_cfg_l, in.io_ptw_pmp_7_cfg_a, in.io_ptw_pmp_7_cfg_r, in.io_ptw_pmp_7_cfg_w, in.io_ptw_pmp_7_cfg_x, in.io_ptw_pmp_7_addr, in.io_ptw_pmp_7_mask, pmp_r, pmp_w, pmp_x);
  pmp_step(mpu_physaddr32, in.io_req_0_bits_size, pmp_default_priv, in.io_ptw_pmp_5_addr, in.io_ptw_pmp_6_cfg_l, in.io_ptw_pmp_6_cfg_a, in.io_ptw_pmp_6_cfg_r, in.io_ptw_pmp_6_cfg_w, in.io_ptw_pmp_6_cfg_x, in.io_ptw_pmp_6_addr, in.io_ptw_pmp_6_mask, pmp_r, pmp_w, pmp_x);
  pmp_step(mpu_physaddr32, in.io_req_0_bits_size, pmp_default_priv, in.io_ptw_pmp_4_addr, in.io_ptw_pmp_5_cfg_l, in.io_ptw_pmp_5_cfg_a, in.io_ptw_pmp_5_cfg_r, in.io_ptw_pmp_5_cfg_w, in.io_ptw_pmp_5_cfg_x, in.io_ptw_pmp_5_addr, in.io_ptw_pmp_5_mask, pmp_r, pmp_w, pmp_x);
  pmp_step(mpu_physaddr32, in.io_req_0_bits_size, pmp_default_priv, in.io_ptw_pmp_3_addr, in.io_ptw_pmp_4_cfg_l, in.io_ptw_pmp_4_cfg_a, in.io_ptw_pmp_4_cfg_r, in.io_ptw_pmp_4_cfg_w, in.io_ptw_pmp_4_cfg_x, in.io_ptw_pmp_4_addr, in.io_ptw_pmp_4_mask, pmp_r, pmp_w, pmp_x);
  pmp_step(mpu_physaddr32, in.io_req_0_bits_size, pmp_default_priv, in.io_ptw_pmp_2_addr, in.io_ptw_pmp_3_cfg_l, in.io_ptw_pmp_3_cfg_a, in.io_ptw_pmp_3_cfg_r, in.io_ptw_pmp_3_cfg_w, in.io_ptw_pmp_3_cfg_x, in.io_ptw_pmp_3_addr, in.io_ptw_pmp_3_mask, pmp_r, pmp_w, pmp_x);
  pmp_step(mpu_physaddr32, in.io_req_0_bits_size, pmp_default_priv, in.io_ptw_pmp_1_addr, in.io_ptw_pmp_2_cfg_l, in.io_ptw_pmp_2_cfg_a, in.io_ptw_pmp_2_cfg_r, in.io_ptw_pmp_2_cfg_w, in.io_ptw_pmp_2_cfg_x, in.io_ptw_pmp_2_addr, in.io_ptw_pmp_2_mask, pmp_r, pmp_w, pmp_x);
  pmp_step(mpu_physaddr32, in.io_req_0_bits_size, pmp_default_priv, in.io_ptw_pmp_0_addr, in.io_ptw_pmp_1_cfg_l, in.io_ptw_pmp_1_cfg_a, in.io_ptw_pmp_1_cfg_r, in.io_ptw_pmp_1_cfg_w, in.io_ptw_pmp_1_cfg_x, in.io_ptw_pmp_1_addr, in.io_ptw_pmp_1_mask, pmp_r, pmp_w, pmp_x);
  pmp_step(mpu_physaddr32, in.io_req_0_bits_size, pmp_default_priv, 0u,                   in.io_ptw_pmp_0_cfg_l, in.io_ptw_pmp_0_cfg_a, in.io_ptw_pmp_0_cfg_r, in.io_ptw_pmp_0_cfg_w, in.io_ptw_pmp_0_cfg_x, in.io_ptw_pmp_0_addr, in.io_ptw_pmp_0_mask, pmp_r, pmp_w, pmp_x);

  bool cacheable = false, supports_put_full = false, supports_exec = false, supports_eff = false;
  tl_fast_check(mpu_ppn, cacheable, supports_put_full, supports_exec, supports_eff);
  const bool legal = tl_legal_address(mpu_ppn);
  const bool deny_debug = (((mpu_priv >> 2) & 1u) == 0u) && (mpu_ppn == 0u);
  const bool prot_r = legal && !deny_debug && pmp_r;
  const bool prot_w = supports_put_full && !deny_debug && pmp_w;
  const bool prot_x = supports_exec && !deny_debug && pmp_x;
  const bool prot_al = supports_put_full;
  const bool prot_aa = supports_put_full;
  const bool prot_eff = supports_eff;

  // Refill EntryData saved in Tmp for ph_next
  const bool pte_ok = in.io_ptw_resp_bits_pte_v &&
                      (in.io_ptw_resp_bits_pte_r || (in.io_ptw_resp_bits_pte_x && !in.io_ptw_resp_bits_pte_w)) &&
                      in.io_ptw_resp_bits_pte_a;
  t.new_entry.ppn = (uint32_t)(in.io_ptw_resp_bits_pte_ppn & chisel::low_mask(Q::kPpnBits));
  t.new_entry.u = in.io_ptw_resp_bits_pte_u != 0;
  t.new_entry.g = in.io_ptw_resp_bits_pte_g != 0;
  t.new_entry.ae = in.io_ptw_resp_bits_ae_final != 0;
  t.new_entry.sr = pte_ok && in.io_ptw_resp_bits_pte_r;
  t.new_entry.sw = pte_ok && in.io_ptw_resp_bits_pte_w && in.io_ptw_resp_bits_pte_d;
  t.new_entry.sx = pte_ok && in.io_ptw_resp_bits_pte_x;
  t.new_entry.pr = prot_r;
  t.new_entry.pw = prot_w;
  t.new_entry.px = prot_x;
  t.new_entry.pal = prot_al;
  t.new_entry.paa = prot_aa;
  t.new_entry.eff = prot_eff;
  t.new_entry.c = cacheable;

  // tlb.scala:120 Hits & PPN lookup across all 7 entries + physical bypass (bit 7)
  uint8_t sector_hits = 0;
  uint8_t superpage_hits = 0;
  uint8_t real_hits = 0;
  uint32_t ppn_or = 0;

  for (int i = 0; i < Q::kNumSectoredEntries; ++i) {
    const uint8_t vmask = (q.sectored_valid >> (i * Q::kNSectors)) & (uint8_t)chisel::low_mask(Q::kNSectors);
    const bool tag_match = sector_tag_match(q.sectored_tag[i], vpn);
    if (vmask && tag_match) sector_hits |= (uint8_t)(1u << i);
    const bool h = vm_enabled && ((vmask >> sector_idx) & 1u) && tag_match;
    if (h) {
      real_hits |= (uint8_t)(1u << i);
      ppn_or |= q.sectored_data[i * Q::kNSectors + sector_idx].ppn;
    }
  }
  for (int i = 0; i < Q::kNumSuperpageEntries; ++i) {
    const bool v = ((q.superpage_valid >> i) & 1u) != 0u;
    const bool sp_h = superpage_hit(q.superpage_entries[i], v, vpn, true);
    if (sp_h) superpage_hits |= (uint8_t)(1u << i);
    if (vm_enabled && sp_h) {
      real_hits |= (uint8_t)(1u << (Q::kNumSectoredEntries + i));
      ppn_or |= superpage_ppn(q.superpage_entries[i], vpn, true);
    }
  }
  const bool special_hit = vm_enabled && superpage_hit(q.special_entry, q.special_valid, vpn, false);
  if (special_hit) {
    real_hits |= (uint8_t)(1u << Q::kNumOrdinaryEntries);
    ppn_or |= superpage_ppn(q.special_entry, vpn, false);
  }
  if (!vm_enabled) {
    ppn_or |= (uint32_t)((in.io_req_0_bits_vaddr >> Q::kPgIdxBits) & chisel::low_mask(Q::kPpnBits));
  }

  const uint8_t hits = (uint8_t)(real_hits | ((vm_enabled ? 0u : 1u) << Q::kNumAllEntries));
  const bool bad_va = vm_enabled && (((in.io_req_0_bits_vaddr >> 38) & 1u) != ((in.io_req_0_bits_vaddr >> 39) & 1u));
  const bool tlb_hit = real_hits != 0u;
  const bool tlb_miss = vm_enabled && !bad_va && !tlb_hit;
  const bool multiple_hits = chisel::PopCount<Q::kNumAllEntries>(real_hits) >= 2u;

  t.sector_hits = sector_hits;
  t.superpage_hits = superpage_hits;
  t.special_hit = special_hit;
  t.tlb_miss = tlb_miss;
  t.multiple_hits = multiple_hits;

  // tlb.scala:168 Permission bit arrays (8 bits: 0..5 ordinary, 6 special, 7 physical)
  uint8_t ptw_ae_array = 0;
  uint8_t u_bits = 0, sr_bits = 0, sw_bits = 0, sx_bits = 0;
  uint8_t pr_norm = 0, pw_norm = 0, eff_norm = 0, c_norm = 0, paa_norm = 0, pal_norm = 0;

  for (int i = 0; i < Q::kNumSectoredEntries; ++i) {
    const Q::EntryData& e = q.sectored_data[i * Q::kNSectors + sector_idx];
    if (e.ae) ptw_ae_array |= (uint8_t)(1u << i);
    if (e.u)  u_bits  |= (uint8_t)(1u << i);
    if (e.sr) sr_bits |= (uint8_t)(1u << i);
    if (e.sw) sw_bits |= (uint8_t)(1u << i);
    if (e.sx) sx_bits |= (uint8_t)(1u << i);
    if (e.pr) pr_norm |= (uint8_t)(1u << i);
    if (e.pw) pw_norm |= (uint8_t)(1u << i);
    if (e.eff) eff_norm |= (uint8_t)(1u << i);
    if (e.c)  c_norm  |= (uint8_t)(1u << i);
    if (e.paa) paa_norm |= (uint8_t)(1u << i);
    if (e.pal) pal_norm |= (uint8_t)(1u << i);
  }
  for (int i = 0; i < Q::kNumSuperpageEntries; ++i) {
    const Q::EntryData& e = q.superpage_entries[i].data;
    const int bit = Q::kNumSectoredEntries + i;
    if (e.ae) ptw_ae_array |= (uint8_t)(1u << bit);
    if (e.u)  u_bits  |= (uint8_t)(1u << bit);
    if (e.sr) sr_bits |= (uint8_t)(1u << bit);
    if (e.sw) sw_bits |= (uint8_t)(1u << bit);
    if (e.sx) sx_bits |= (uint8_t)(1u << bit);
    if (e.pr) pr_norm |= (uint8_t)(1u << bit);
    if (e.pw) pw_norm |= (uint8_t)(1u << bit);
    if (e.eff) eff_norm |= (uint8_t)(1u << bit);
    if (e.c)  c_norm  |= (uint8_t)(1u << bit);
    if (e.paa) paa_norm |= (uint8_t)(1u << bit);
    if (e.pal) pal_norm |= (uint8_t)(1u << bit);
  }
  if (q.special_entry.data.ae) ptw_ae_array |= (uint8_t)(1u << Q::kNumOrdinaryEntries);
  if (q.special_entry.data.u)  u_bits  |= (uint8_t)(1u << Q::kNumOrdinaryEntries);
  if (q.special_entry.data.sr) sr_bits |= (uint8_t)(1u << Q::kNumOrdinaryEntries);
  if (q.special_entry.data.sw) sw_bits |= (uint8_t)(1u << Q::kNumOrdinaryEntries);
  if (q.special_entry.data.sx) sx_bits |= (uint8_t)(1u << Q::kNumOrdinaryEntries);

  const uint8_t all_mask = (uint8_t)chisel::low_mask(Q::kNumAllEntries);
  const uint8_t priv_rw_ok = (((!priv_s || in.io_ptw_status_sum) ? u_bits : 0u) |
                              (priv_s ? (uint8_t)(~u_bits & all_mask) : 0u));
  const uint8_t phys_bit_hi = (uint8_t)(1u << Q::kNumAllEntries);
  const uint8_t phys_bits_2 = (uint8_t)(0x3u << Q::kNumOrdinaryEntries);
  const uint8_t r_array = (uint8_t)(phys_bit_hi | (priv_rw_ok & (sr_bits | (in.io_ptw_status_mxr ? sx_bits : 0u))));
  const uint8_t w_array = (uint8_t)(phys_bit_hi | (priv_rw_ok & sw_bits));
  const uint8_t pr_array = (uint8_t)((pr_norm | (prot_r ? phys_bits_2 : 0u)) & ~ptw_ae_array);
  const uint8_t pw_array = (uint8_t)((pw_norm | (prot_w ? phys_bits_2 : 0u)) & ~ptw_ae_array);
  const uint8_t eff_array = (uint8_t)(eff_norm | (prot_eff ? phys_bits_2 : 0u));
  const uint8_t c_array = (uint8_t)(c_norm | (cacheable ? phys_bits_2 : 0u));
  const uint8_t paa_array = (uint8_t)(paa_norm | (prot_aa ? phys_bits_2 : 0u));
  const uint8_t pal_array = (uint8_t)(pal_norm | (prot_al ? phys_bits_2 : 0u));
  const uint8_t paa_if_cached = (uint8_t)(paa_array | c_array);
  const uint8_t pal_if_cached = (uint8_t)(pal_array | c_array);
  const uint8_t lrsc_allowed = boom_cfg::kUseAtomicsOnlyForIO ? 0u : c_array;

  // tlb.scala:191 Misalignment, cmd decode, fault arrays
  const bool misaligned = (in.io_req_0_bits_vaddr & ((1u << in.io_req_0_bits_size) - 1u) & 0xFu) != 0u;
  const uint8_t cmd = in.io_req_0_bits_cmd;
  const bool cmd_lrsc = boom_cfg::kUseAtomics && (cmd == 6u || cmd == 7u);
  const bool cmd_amo_logical = boom_cfg::kUseAtomics && (cmd == 4u || cmd == 9u || cmd == 10u || cmd == 11u);
  const bool cmd_amo_arith = boom_cfg::kUseAtomics && (cmd == 8u || cmd == 12u || cmd == 13u || cmd == 14u || cmd == 15u);
  const bool cmd_read = (cmd == 0u || cmd == 0x10u || cmd_lrsc || cmd_amo_logical || cmd_amo_arith);
  const bool cmd_write = (cmd == 1u || cmd == 0x11u || cmd == 7u || cmd_amo_logical || cmd_amo_arith);
  const bool cmd_write_perms = cmd_write;

  const uint8_t ae_array = (uint8_t)((misaligned ? eff_array : 0u) | (cmd_lrsc ? (uint8_t)(~lrsc_allowed) : 0u));
  const uint8_t ae_valid_array = (uint8_t)(phys_bit_hi | ((do_refill ? 0u : 1u) << Q::kNumOrdinaryEntries) | (uint8_t)chisel::low_mask(Q::kNumOrdinaryEntries));
  const uint8_t ae_ld_array = cmd_read ? (uint8_t)(ae_array | (uint8_t)(~pr_array)) : 0u;
  const uint8_t ae_st_array = (uint8_t)((cmd_write_perms ? (uint8_t)(ae_array | (uint8_t)(~pw_array)) : 0u) |
                                        (cmd_amo_logical ? (uint8_t)(~pal_if_cached) : 0u) |
                                        (cmd_amo_arith ? (uint8_t)(~paa_if_cached) : 0u));
  const uint8_t ma_ld_array = (misaligned && cmd_read) ? (uint8_t)(~eff_array) : 0u;
  const uint8_t ma_st_array = (misaligned && cmd_write) ? (uint8_t)(~eff_array) : 0u;
  const uint8_t pf_ld_array = cmd_read ? (uint8_t)(~(r_array | ptw_ae_array)) : 0u;
  const uint8_t pf_st_array = cmd_write_perms ? (uint8_t)(~(w_array | ptw_ae_array)) : 0u;

  out.io_ptw_req_bits_valid = in.io_kill ? 0u : 1u;
  out.io_resp_0_pf_ld = ((bad_va && cmd_read) || ((pf_ld_array & hits) != 0u)) ? 1u : 0u;
  out.io_resp_0_pf_st = ((bad_va && cmd_write_perms) || ((pf_st_array & hits) != 0u)) ? 1u : 0u;
  out.io_resp_0_ae_ld = ((ae_valid_array & ae_ld_array & hits) != 0u) ? 1u : 0u;
  out.io_resp_0_ae_st = ((ae_valid_array & ae_st_array & hits) != 0u) ? 1u : 0u;
  out.io_resp_0_ma_ld = ((ma_ld_array & hits) != 0u) ? 1u : 0u;
  out.io_resp_0_ma_st = ((ma_st_array & hits) != 0u) ? 1u : 0u;
  out.io_resp_0_cacheable = ((c_array & hits) != 0u) ? 1u : 0u;
  out.io_resp_0_miss = (do_refill || tlb_miss || multiple_hits) ? 1u : 0u;
  out.io_resp_0_paddr = (ppn_or << Q::kPgIdxBits) | (uint32_t)(in.io_req_0_bits_vaddr & chisel::low_mask(Q::kPgIdxBits));
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
  // 1. Refill (tlb.scala:124)
  if (boom_cfg::kUseVM && in.io_ptw_resp_valid) {
    if (Q::kHasSpecialEntry && !in.io_ptw_resp_bits_homogeneous) {
      d.special_entry.tag = q.r_refill_tag;
      d.special_entry.level = in.io_ptw_resp_bits_level & 3u;
      d.special_entry.data = t.new_entry;
      d.special_valid = true;
    } else if (in.io_ptw_resp_bits_level < (Q::kPgLevels - 1)) {
      const uint8_t idx = q.r_superpage_repl_addr & 3u;
      d.superpage_entries.update(idx, [&](auto& e) {
        e.tag = q.r_refill_tag;
        e.level = in.io_ptw_resp_bits_level & 1u;
        e.data = t.new_entry;
      });
      d.superpage_valid |= (uint8_t)(1u << idx);
    } else {
      const uint8_t waddr = q.r_sectored_hit ? q.r_sectored_hit_addr : q.r_sectored_repl_addr;
      const uint8_t sec = (uint8_t)(q.r_refill_tag & chisel::low_mask(Q::kLgNSectors));
      d.sectored_tag.set(waddr, q.r_refill_tag);
      d.sectored_data.set(waddr * Q::kNSectors + sec, t.new_entry);
      const uint8_t sec_mask = (uint8_t)(chisel::low_mask(Q::kNSectors) << (waddr * Q::kNSectors));
      if (!q.r_sectored_hit) d.sectored_valid &= (uint8_t)(~sec_mask);
      d.sectored_valid |= (uint8_t)(1u << (waddr * Q::kNSectors + sec));
    }
  }

  // 2. sfence invalidation (tlb.scala:271, checks q state prior to refill)
  if (boom_cfg::kUseVM && in.io_sfence_valid) {
    if (in.io_sfence_bits_rs1) {
      const uint8_t sec_idx = (uint8_t)(t.vpn & chisel::low_mask(Q::kLgNSectors));
      for (int i = 0; i < Q::kNumSectoredEntries; ++i) {
        if (sector_tag_match(q.sectored_tag[i], t.vpn)) {
          d.sectored_valid &= (uint8_t)(~(1u << (i * Q::kNSectors + sec_idx)));
        }
      }
      for (int i = 0; i < Q::kNumSuperpageEntries; ++i) {
        const bool q_v = ((q.superpage_valid >> i) & 1u) != 0u;
        if (superpage_hit(q.superpage_entries[i], q_v, t.vpn, true)) {
          d.superpage_valid &= (uint8_t)(~(1u << i));
        }
      }
      if (superpage_hit(q.special_entry, q.special_valid, t.vpn, false)) {
        d.special_valid = false;
      }
    } else if (in.io_sfence_bits_rs2) {
      for (int i = 0; i < Q::kNumSectoredEntries; ++i) {
        for (int s = 0; s < Q::kNSectors; ++s) {
          if (!q.sectored_data[i * Q::kNSectors + s].g) {
            d.sectored_valid &= (uint8_t)(~(1u << (i * Q::kNSectors + s)));
          }
        }
      }
      for (int i = 0; i < Q::kNumSuperpageEntries; ++i) {
        if (!q.superpage_entries[i].data.g) {
          d.superpage_valid &= (uint8_t)(~(1u << i));
        }
      }
      if (!q.special_entry.data.g) {
        d.special_valid = false;
      }
    } else {
      d.sectored_valid = 0;
      d.superpage_valid = 0;
      d.special_valid = false;
    }
  }

  // 3. multipleHits or reset clears all valid bits (tlb.scala:278)
  if (boom_cfg::kUseVM && (t.multiple_hits || in.reset)) {
    d.sectored_valid = 0;
    d.superpage_valid = 0;
    d.special_valid = false;
  }

  // 4. Latch refill metadata on miss (outside reset, matches NBDTLB.sv:512)
  const bool start_miss = boom_cfg::kUseVM && in.io_req_0_valid && t.tlb_miss && (q.state == kStateReady);
  if (start_miss) {
    uint8_t sectored_valids = 0;
    for (int i = 0; i < Q::kNumSectoredEntries; ++i) {
      if ((q.sectored_valid >> (i * Q::kNSectors)) & (uint8_t)chisel::low_mask(Q::kNSectors)) {
        sectored_valids |= (uint8_t)(1u << i);
      }
    }
    d.r_refill_tag = t.vpn;
    d.r_superpage_repl_addr = replacement_entry_4(q.superpage_valid, q.superpage_plru);
    d.r_sectored_repl_addr = replacement_entry_2(sectored_valids, q.sectored_plru);
    d.r_sectored_hit_addr = (uint8_t)chisel::OHToUInt<Q::kNumSectoredEntries>(t.sector_hits);
    d.r_sectored_hit = (t.sector_hits != 0u);
  }

  // 5. FSM state & PLRU updates (reset clears state, sectored_plru, superpage_plru)
  if (in.reset) {
    d.state = kStateReady;
    d.sectored_plru = 0;
    d.superpage_plru = 0;
  } else if (boom_cfg::kUseVM) {
    if (in.io_ptw_resp_valid) {
      d.state = kStateReady;
    } else if (q.state == kStateWait && in.io_sfence_valid) {
      d.state = kStateWaitInvalidate;
    } else if (q.state == kStateRequest) {
      if (in.io_kill) d.state = kStateReady;
      else if (in.io_ptw_req_ready) d.state = in.io_sfence_valid ? kStateWaitInvalidate : kStateWait;
      else if (in.io_sfence_valid) d.state = kStateReady;
    } else if (start_miss) {
      d.state = kStateRequest;
    }

    if (in.io_req_0_valid && t.vm_enabled) {
      if (t.sector_hits != 0u) {
        d.sectored_plru = (uint8_t)(chisel::OHToUInt<Q::kNumSectoredEntries>(t.sector_hits) ^ 1u);
      }
      if (t.superpage_hits != 0u) {
        const uint8_t way = (uint8_t)chisel::OHToUInt<Q::kNumSuperpageEntries>(t.superpage_hits);
        d.superpage_plru = plru4_next(q.superpage_plru, way);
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
static_assert(std::is_same_v<NBDTLB::In, NBDTLB_In> && std::is_same_v<NBDTLB::Out, NBDTLB_Out> && NBDTLB::kFrameV3, "NBDTLB: the generated frame was changed");
