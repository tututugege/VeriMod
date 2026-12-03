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
      // Architecture & TLBConfig parameters (TLB.scala, MediumBoomV3Config)
      static constexpr int kPgLevels = boom_cfg::kPgLevels;
      static constexpr int kPgIdxBits = 12;
      static constexpr int kPgLevelBits = 9;
      static constexpr int kVpnBits = kPgLevels * kPgLevelBits;
      static constexpr int kPaddrBits = 32;
      static constexpr int kPpnBits = kPaddrBits - kPgIdxBits;
      static constexpr int kNSectors = 4;
      static constexpr int kLgNSectors = chisel::log2ceil(kNSectors);
      static constexpr int kNSectoredWays = boom_cfg::kNTLBWays;
      static constexpr int kNSuperpages = 4;
      static constexpr int kNPMPs = boom_cfg::kNPMPs;
      static constexpr int kPmpGranularity = boom_cfg::kPmpGranularity;
      static constexpr bool kPageGranularityPMPs = kPmpGranularity >= (1 << kPgIdxBits);
      static constexpr int kLgMaxSize = chisel::log2ceil(boom_cfg::kFetchWidth * (boom_cfg::kInstBits / 8));
      static constexpr int kNOrdinary = kNSectoredWays + kNSuperpages;
      static constexpr int kNAll = kNOrdinary + (kPageGranularityPMPs ? 0 : 1);

      // Refill FSM states (TLB.scala:291)
      static constexpr uint8_t kSReady = 0;
      static constexpr uint8_t kSRequest = 1;
      static constexpr uint8_t kSWait = 2;
      static constexpr uint8_t kSWaitInvalidate = 3;

      // Packed TLBEntryData permission/exception flags (only fields observable by ITLB outputs or sfence)
      static constexpr uint8_t kFlagU = 1u << 0;
      static constexpr uint8_t kFlagG = 1u << 1;
      static constexpr uint8_t kFlagAePtw = 1u << 2;
      static constexpr uint8_t kFlagAeFinal = 1u << 3;
      static constexpr uint8_t kFlagPf = 1u << 4;
      static constexpr uint8_t kFlagGf = 1u << 5;
      static constexpr uint8_t kFlagSx = 1u << 6;
      static constexpr uint8_t kFlagPx = 1u << 7;

      struct EntryData {
        uint32_t ppn;
        uint8_t flags;
      };
      struct SuperEntry {
        uint32_t tag_vpn;
        uint8_t level;
        EntryData data;
      };

      // Sectored entries (1 set x kNSectoredWays x kNSectors), valid as a flat bitmask (TLB.scala:279)
      boom_cfg::uint_for_t<kNSectoredWays * kNSectors> sectored_valid{};
      llmcpp::DArr<uint32_t, kNSectoredWays> sectored_tag_vpn;
      llmcpp::DArr<EntryData, kNSectoredWays * kNSectors> sectored_data;

      // Fully-associative superpage entries (TLB.scala:281)
      boom_cfg::uint_for_t<kNSuperpages> superpage_valid{};
      llmcpp::DArr<SuperEntry, kNSuperpages> superpage_entries;

      // Special entry for sub-page PMP granularity (TLB.scala:286)
      bool special_valid{};
      uint8_t special_level{};
      uint32_t special_tag_vpn{};
      EntryData special_data{};

      // Refill FSM & latched request metadata (TLB.scala:292-300)
      uint8_t state{};
      uint32_t r_refill_tag{};
      uint8_t r_superpage_repl_addr{};
      uint8_t r_sectored_repl_addr{};
      bool r_sectored_hit_valid{};
      uint8_t r_sectored_hit_bits{};
      bool r_need_gpa{};

      // Tree-PLRU state: 7 bits for 8-way sectored, 3 bits for 4-way superpage (TLB.scala:468-469)
      uint8_t sectored_plru_state{};
      uint8_t superpage_plru_state{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint32_t vpn{};
      bool vm_enabled{};
      bool do_refill{};
      bool prot_x{};
      bool tlb_miss{};
      bool multiple_hits{};
      uint8_t sector_hits{};
      uint8_t superpage_hits{};
      uint16_t real_hits{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models Rocket-Chip ITLB (TLB.scala: TLB(instruction=true), TLBEntry, PMAChecker, PMPChecker_s3).
    // - ph_state: drives PTW request valid/addr/need_gpa purely from FSM and refill-tag registers.
    // - ph_0: performs parallel lookup across sectored, superpage, and special entries, evaluates PMA/PMP
    //         execute protection when needed, and produces miss, paddr, pf.inst, and ae.inst.
    // - ph_next: handles PTW refills, SFENCE invalidations, multiple-hit/reset flushes, refill FSM
    //            transitions, and tree-PLRU updates.

    // TLB.scala:148 sectorTagMatch (hypervisor disabled -> tag_v always 0)
    LLMCPP_HELPER bool sector_tag_match(uint32_t tag_vpn, uint32_t vpn) {
      return ((tag_vpn ^ vpn) >> Q::kLgNSectors) == 0u;
    }

    // TLB.scala:150 superpage / special_entry hit check
    LLMCPP_HELPER bool super_hit(uint32_t tag_vpn, uint8_t level, uint32_t vpn, bool superpage_only) {
      const uint32_t diff = tag_vpn ^ vpn;
      for (int j = 0; j < Q::kPgLevels; ++j) {
        const bool ignore = (level < j) || (superpage_only && j == Q::kPgLevels - 1);
        if (!ignore) {
          const int shift = (Q::kPgLevels - 1 - j) * Q::kPgLevelBits;
          if (((diff >> shift) & chisel::low_mask(Q::kPgLevelBits)) != 0u) return false;
        }
      }
      return true;
    }

    // TLB.scala:164 superpage / special_entry PPN assembly
    LLMCPP_HELPER uint32_t super_ppn(uint8_t level, uint32_t entry_ppn, uint32_t vpn, bool superpage_only) {
      uint32_t res = entry_ppn;
      for (int j = 1; j < Q::kPgLevels; ++j) {
        const bool ignore = (level < j) || (superpage_only && j == Q::kPgLevels - 1);
        if (ignore) {
          const int shift = (Q::kPgLevels - 1 - j) * Q::kPgLevelBits;
          res |= (vpn & (chisel::low_mask(Q::kPgLevelBits) << shift));
        }
      }
      return res & chisel::low_mask(Q::kPpnBits);
    }

    // PMA.scala:38 executable address ranges of MediumBoomV3Config SoC memory map (paddr[39:12] = 28-bit ppn)
    LLMCPP_HELPER bool eval_pma_x(uint32_t mpu_ppn) {
      if ((mpu_ppn >> 16) == 0x8u) return true;     // DRAM       [0x8000_0000, 0x9000_0000)
      if ((mpu_ppn >> 4) == 0x1u) return true;      // BootROM    [0x0001_0000, 0x0002_0000)
      if ((mpu_ppn >> 4) == 0x800u) return true;    // Scratchpad [0x0800_0000, 0x0801_0000)
      return (mpu_ppn == 0x0u) || (mpu_ppn == 0x3u); // Debug [0x0, 0x1000) or Error [0x3000, 0x4000)
    }

    // PMP.scala:111-125 single PMP entry match & alignment check (lgSize = lgMaxSize = kLgMaxSize)
    LLMCPP_HELPER bool pmp_check_entry(uint32_t addr, uint8_t cfg_a, uint8_t cfg_l, uint8_t cfg_x,
                                       uint32_t pmp_addr, uint32_t pmp_mask, uint32_t prev_pmp_addr,
                                       bool default_allow, bool& out_x) {
      if (cfg_a == 0u) return false;
      constexpr uint32_t lsb_mask = chisel::low_mask(Q::kLgMaxSize);
      const uint32_t comparand = pmp_addr << 2;
      const uint32_t prev_comparand = prev_pmp_addr << 2;
      const bool napot = ((cfg_a >> 1) & 1u) != 0u;
      bool hit = false;
      bool aligned = true;
      if (napot) {
        const uint32_t addr_hi = addr >> Q::kLgMaxSize;
        const uint32_t comp_hi = comparand >> Q::kLgMaxSize;
        const uint32_t mask_hi = pmp_mask >> Q::kLgMaxSize;
        const bool msb_match = (((addr_hi ^ comp_hi) & ~mask_hi) == 0u);
        const uint32_t eff_lsb_mask = (pmp_mask | lsb_mask) & lsb_mask;
        const bool lsb_match = ((((addr ^ comparand) & lsb_mask) & ~eff_lsb_mask) == 0u);
        hit = msb_match && lsb_match;
        aligned = ((lsb_mask & ~(pmp_mask & lsb_mask)) == 0u);
      } else {
        // TOR (cfg_a == 1)
        const bool lower_ok = !((addr | lsb_mask) < prev_comparand);
        const bool upper_ok = addr < comparand;
        hit = lower_ok && upper_ok;
        const bool straddle_lo = ((addr >> Q::kLgMaxSize) == (prev_comparand >> Q::kLgMaxSize)) &&
                                 (((prev_comparand & lsb_mask) & ~(addr & lsb_mask)) != 0u);
        const bool straddle_hi = ((addr >> Q::kLgMaxSize) == (comparand >> Q::kLgMaxSize)) &&
                                 (((comparand & lsb_mask) & ((addr & lsb_mask) | lsb_mask)) != 0u);
        aligned = !(straddle_lo || straddle_hi);
      }
      if (!hit) return false;
      const bool ignore = default_allow && (cfg_l == 0u);
      out_x = aligned && ((cfg_x != 0u) || ignore);
      return true;
    }

    // PMP.scala:145 PMPChecker priority scan over kNPMPs entries (entry 0 highest priority)
    LLMCPP_HELPER bool eval_pmp_x(const In_0& in, uint32_t addr, uint8_t prv) {
      const bool default_allow = ((prv >> 1) & 1u) != 0u;
      bool x = default_allow;
      if (pmp_check_entry(addr, in.io_ptw_pmp_0_cfg_a, in.io_ptw_pmp_0_cfg_l, in.io_ptw_pmp_0_cfg_x,
                          in.io_ptw_pmp_0_addr, in.io_ptw_pmp_0_mask, 0u, default_allow, x)) return x;
      if (pmp_check_entry(addr, in.io_ptw_pmp_1_cfg_a, in.io_ptw_pmp_1_cfg_l, in.io_ptw_pmp_1_cfg_x,
                          in.io_ptw_pmp_1_addr, in.io_ptw_pmp_1_mask, in.io_ptw_pmp_0_addr, default_allow, x)) return x;
      if (pmp_check_entry(addr, in.io_ptw_pmp_2_cfg_a, in.io_ptw_pmp_2_cfg_l, in.io_ptw_pmp_2_cfg_x,
                          in.io_ptw_pmp_2_addr, in.io_ptw_pmp_2_mask, in.io_ptw_pmp_1_addr, default_allow, x)) return x;
      if (pmp_check_entry(addr, in.io_ptw_pmp_3_cfg_a, in.io_ptw_pmp_3_cfg_l, in.io_ptw_pmp_3_cfg_x,
                          in.io_ptw_pmp_3_addr, in.io_ptw_pmp_3_mask, in.io_ptw_pmp_2_addr, default_allow, x)) return x;
      if (pmp_check_entry(addr, in.io_ptw_pmp_4_cfg_a, in.io_ptw_pmp_4_cfg_l, in.io_ptw_pmp_4_cfg_x,
                          in.io_ptw_pmp_4_addr, in.io_ptw_pmp_4_mask, in.io_ptw_pmp_3_addr, default_allow, x)) return x;
      if (pmp_check_entry(addr, in.io_ptw_pmp_5_cfg_a, in.io_ptw_pmp_5_cfg_l, in.io_ptw_pmp_5_cfg_x,
                          in.io_ptw_pmp_5_addr, in.io_ptw_pmp_5_mask, in.io_ptw_pmp_4_addr, default_allow, x)) return x;
      if (pmp_check_entry(addr, in.io_ptw_pmp_6_cfg_a, in.io_ptw_pmp_6_cfg_l, in.io_ptw_pmp_6_cfg_x,
                          in.io_ptw_pmp_6_addr, in.io_ptw_pmp_6_mask, in.io_ptw_pmp_5_addr, default_allow, x)) return x;
      if (pmp_check_entry(addr, in.io_ptw_pmp_7_cfg_a, in.io_ptw_pmp_7_cfg_l, in.io_ptw_pmp_7_cfg_x,
                          in.io_ptw_pmp_7_addr, in.io_ptw_pmp_7_mask, in.io_ptw_pmp_6_addr, default_allow, x)) return x;
      return default_allow;
    }

    // TLB.scala:320-342 shared MPU (PMA + debug deny + PMP) execute permission check
    LLMCPP_HELPER bool eval_prot_x(const In_0& in, const Q& q, uint32_t vpn, bool vm_enabled, bool do_refill) {
      uint32_t mpu_ppn = 0u;
      if (do_refill) {
        mpu_ppn = in.io_ptw_resp_bits_pte_ppn & chisel::low_mask(Q::kPpnBits);
      } else if (vm_enabled && !Q::kPageGranularityPMPs) {
        mpu_ppn = super_ppn(q.special_level, q.special_data.ppn, vpn, false);
      } else {
        mpu_ppn = (in.io_req_bits_vaddr >> Q::kPgIdxBits) & chisel::low_mask(Q::kVpnBits + 1);
      }
      const uint8_t mpu_priv = do_refill ? 1u : ((in.io_ptw_status_debug << 2) | in.io_req_bits_prv);
      const bool deny_debug = ((mpu_priv >> 2) == 0u) && (mpu_ppn == 0u);
      if (deny_debug || !eval_pma_x(mpu_ppn)) return false;
      const uint32_t pmp_addr = ((mpu_ppn & chisel::low_mask(Q::kPpnBits)) << Q::kPgIdxBits) |
                                (in.io_req_bits_vaddr & chisel::low_mask(Q::kPgIdxBits));
      return eval_pmp_x(in, pmp_addr, mpu_priv & 3u);
    }

    // Tree-PLRU victim way selection (Replacement.scala PseudoLRU.way)
    template <int N>
    LLMCPP_HELPER uint8_t plru_way(uint8_t s) {
      if constexpr (N == 2) {
        return s & 1u;
      } else {
        constexpr int half = N / 2;
        constexpr int half_bits = half - 1;
        const uint8_t root = (s >> (N - 2)) & 1u;
        const uint8_t sub = root ? (s >> half_bits) : s;
        return (root << (chisel::log2ceil(N) - 1)) | plru_way<half>(sub);
      }
    }

    // Tree-PLRU state update on access (Replacement.scala PseudoLRU.access)
    template <int N>
    LLMCPP_HELPER uint8_t plru_next(uint8_t s, uint8_t touch_way) {
      if constexpr (N == 2) {
        return (touch_way & 1u) ^ 1u;
      } else {
        constexpr int half = N / 2;
        constexpr int half_bits = half - 1;
        constexpr uint8_t sub_mask = chisel::low_mask(half_bits);
        const uint8_t touch_right = (touch_way >> (chisel::log2ceil(N) - 1)) & 1u;
        const uint8_t new_root = touch_right ^ 1u;
        uint8_t right_sub = (s >> half_bits) & sub_mask;
        uint8_t left_sub = s & sub_mask;
        if (touch_right) {
          right_sub = plru_next<half>(right_sub, touch_way & (half - 1));
        } else {
          left_sub = plru_next<half>(left_sub, touch_way & (half - 1));
        }
        return (new_root << (N - 2)) | (right_sub << half_bits) | left_sub;
      }
    }

    // TLB.scala:560 replacementEntry: first invalid entry if any, else PLRU victim
    template <int N>
    LLMCPP_HELPER uint8_t replacement_entry(uint32_t valid_mask, uint8_t plru_victim) {
      constexpr uint32_t all_valid = chisel::low_mask(N);
      if ((valid_mask & all_valid) == all_valid) return plru_victim;
      return chisel::PriorityEncoder<N>(~valid_mask);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 3 outputs:
    //   io_ptw_req_bits_bits_addr io_ptw_req_bits_bits_need_gpa io_ptw_req_valid
    // TLB.scala:499-504
    out.io_ptw_req_valid = (q.state == Q::kSRequest) ? 1u : 0u;
    out.io_ptw_req_bits_bits_addr = q.r_refill_tag;
    out.io_ptw_req_bits_bits_need_gpa = q.r_need_gpa ? 1u : 0u;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   io_resp_ae_inst io_resp_miss io_resp_paddr io_resp_pf_inst
    // TLB.scala:305-315 VM enable and address decomposition
    const uint32_t vpn = (in.io_req_bits_vaddr >> Q::kPgIdxBits) & chisel::low_mask(Q::kVpnBits);
    const uint32_t pg_off = in.io_req_bits_vaddr & chisel::low_mask(Q::kPgIdxBits);
    const uint8_t priv = in.io_req_bits_prv;
    const bool priv_s = (priv & 1u) != 0u;
    const bool vm_enabled = boom_cfg::kUseVM && chisel::bit(in.io_ptw_ptbr_mode, 3) && (priv <= 1u);
    const bool do_refill = boom_cfg::kUseVM && (in.io_ptw_resp_valid != 0u);

    t.vpn = vpn;
    t.vm_enabled = vm_enabled;
    t.do_refill = do_refill;

    // Fast path when VM is disabled: bypass vaddr as paddr and check physical MPU only
    if (!vm_enabled) {
      const bool prot_x = eval_prot_x(in, q, vpn, false, do_refill);
      t.prot_x = prot_x;
      out.io_resp_miss = do_refill ? 1u : 0u;
      out.io_resp_paddr = in.io_req_bits_vaddr & chisel::low_mask(Q::kPaddrBits);
      out.io_resp_pf_inst = 0u;
      out.io_resp_ae_inst = prot_x ? 0u : 1u;
      return;
    }

    // TLB.scala:344-348 hit checks across sectored, superpage, and special entries
    const uint32_t sec = vpn & chisel::low_mask(Q::kLgNSectors);
    uint8_t sector_hits = 0u;
    uint16_t real_hits = 0u;
    if (q.sectored_valid != 0u) {
      for (int w = 0; w < Q::kNSectoredWays; ++w) {
        const uint8_t w_valid = (q.sectored_valid >> (w * Q::kNSectors)) & chisel::low_mask(Q::kNSectors);
        if (w_valid != 0u && sector_tag_match(q.sectored_tag_vpn[w], vpn)) {
          sector_hits |= (1u << w);
          if ((w_valid >> sec) & 1u) real_hits |= (1u << w);
        }
      }
    }

    uint8_t superpage_hits = 0u;
    chisel::for_each_set(q.superpage_valid, [&](unsigned i) {
      const auto& e = q.superpage_entries[i];
      if (super_hit(e.tag_vpn, e.level, vpn, true)) {
        superpage_hits |= (1u << i);
        real_hits |= (1u << (Q::kNSectoredWays + i));
      }
    });

    bool special_hit = false;
    if (!Q::kPageGranularityPMPs && q.special_valid &&
        super_hit(q.special_tag_vpn, q.special_level, vpn, false)) {
      special_hit = true;
      real_hits |= (1u << Q::kNOrdinary);
    }

    // Evaluate shared PMA/PMP execute permission only when needed (refill or special_entry hit)
    bool prot_x = false;
    if (do_refill || special_hit) {
      prot_x = eval_prot_x(in, q, vpn, true, do_refill);
    }

    // TLB.scala:435 canonical Sv39 address check (vaddr[39:38] must be 00 or 11)
    const uint32_t top2 = (in.io_req_bits_vaddr >> (Q::kPgIdxBits + Q::kVpnBits - 1)) & 3u;
    const bool bad_va = (top2 != 0u) && (top2 != 3u);
    const bool multiple_hits = (real_hits & (real_hits - 1u)) != 0u;
    const bool tlb_miss = !bad_va && (real_hits == 0u);

    t.prot_x = prot_x;
    t.sector_hits = sector_hits;
    t.superpage_hits = superpage_hits;
    t.real_hits = real_hits;
    t.tlb_miss = tlb_miss;
    t.multiple_hits = multiple_hits;

    // TLB.scala:380-494 parallel Mux1H PPN and permission/exception reduction over hitting entries
    uint32_t ppn = 0u;
    bool pf_inst = bad_va;
    bool ae_inst = false;
    chisel::for_each_set(real_hits, [&](unsigned idx) {
      uint32_t e_ppn = 0u;
      uint8_t flags = 0u;
      bool is_special = false;
      if (idx < Q::kNSectoredWays) {
        const auto& d_e = q.sectored_data[idx * Q::kNSectors + sec];
        e_ppn = d_e.ppn;
        flags = d_e.flags;
      } else if (idx < Q::kNOrdinary) {
        const auto& s_e = q.superpage_entries[idx - Q::kNSectoredWays];
        e_ppn = super_ppn(s_e.level, s_e.data.ppn, vpn, true);
        flags = s_e.data.flags;
      } else {
        e_ppn = super_ppn(q.special_level, q.special_data.ppn, vpn, false);
        flags = q.special_data.flags;
        is_special = true;
      }
      ppn |= e_ppn;
      const bool u = (flags & Q::kFlagU) != 0u;
      const bool ae_ptw = (flags & Q::kFlagAePtw) != 0u;
      const bool ae_final = (flags & Q::kFlagAeFinal) != 0u;
      const bool pf = (flags & Q::kFlagPf) != 0u;
      const bool gf = (flags & Q::kFlagGf) != 0u;
      const bool sx = (flags & Q::kFlagSx) != 0u;
      const bool px = is_special ? prot_x : ((flags & Q::kFlagPx) != 0u);
      const bool priv_x_ok = priv_s ? !u : u;
      const bool x_ok = priv_x_ok && sx;
      if (((!x_ok && !ae_ptw) || pf) && !gf) pf_inst = true;
      if (!px || ae_ptw || ae_final) ae_inst = true;
    });

    out.io_resp_miss = (do_refill || tlb_miss || multiple_hits) ? 1u : 0u;
    out.io_resp_paddr = ((ppn & chisel::low_mask(Q::kPpnBits)) << Q::kPgIdxBits) | pg_off;
    out.io_resp_pf_inst = pf_inst ? 1u : 0u;
    out.io_resp_ae_inst = ae_inst ? 1u : 0u;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool sfence = in.io_sfence_valid != 0u;

    // 1. PTW refill (TLB.scala:350-388)
    if (t.do_refill) {
      const bool pte_leaf = (in.io_ptw_resp_bits_pte_v != 0u) &&
                            ((in.io_ptw_resp_bits_pte_r != 0u) ||
                             ((in.io_ptw_resp_bits_pte_x != 0u) && (in.io_ptw_resp_bits_pte_w == 0u))) &&
                            (in.io_ptw_resp_bits_pte_a != 0u);
      const bool new_g = (in.io_ptw_resp_bits_pte_g != 0u) && (in.io_ptw_resp_bits_pte_v != 0u);
      const bool new_sx = pte_leaf && (in.io_ptw_resp_bits_pte_x != 0u);
      uint8_t flags = 0u;
      if (in.io_ptw_resp_bits_pte_u != 0u) flags |= Q::kFlagU;
      if (new_g) flags |= Q::kFlagG;
      if (in.io_ptw_resp_bits_ae_ptw != 0u) flags |= Q::kFlagAePtw;
      if (in.io_ptw_resp_bits_ae_final != 0u) flags |= Q::kFlagAeFinal;
      if (in.io_ptw_resp_bits_pf != 0u) flags |= Q::kFlagPf;
      if (in.io_ptw_resp_bits_gf != 0u) flags |= Q::kFlagGf;
      if (new_sx) flags |= Q::kFlagSx;
      if (t.prot_x) flags |= Q::kFlagPx;

      const Q::EntryData new_entry{
          uint32_t(in.io_ptw_resp_bits_pte_ppn & chisel::low_mask(Q::kPpnBits)),
          flags};
      const bool invalidate_refill = (q.state == Q::kSRequest) || (q.state == Q::kSWaitInvalidate) || sfence;

      if (!Q::kPageGranularityPMPs && (in.io_ptw_resp_bits_homogeneous == 0u)) {
        // Special entry refill (TLB.scala:373 does not gate on invalidate_refill)
        d.special_tag_vpn = q.r_refill_tag;
        d.special_level = in.io_ptw_resp_bits_level;
        d.special_data = new_entry;
        d.special_valid = true;
      } else if (in.io_ptw_resp_bits_level < (Q::kPgLevels - 1)) {
        // Superpage refill (TLB.scala:375)
        const uint8_t w = q.r_superpage_repl_addr;
        auto& dst = d.superpage_entries.at(w);
        dst.tag_vpn = q.r_refill_tag;
        dst.level = in.io_ptw_resp_bits_level & chisel::low_mask(chisel::log2ceil(Q::kPgLevels - 1));
        dst.data = new_entry;
        if (invalidate_refill) {
          d.superpage_valid &= ~(1u << w);
        } else {
          d.superpage_valid |= (1u << w);
        }
      } else {
        // Sectored refill (TLB.scala:381)
        const uint8_t w = q.r_sectored_hit_valid ? q.r_sectored_hit_bits : q.r_sectored_repl_addr;
        const uint32_t sec = q.r_refill_tag & chisel::low_mask(Q::kLgNSectors);
        d.sectored_tag_vpn.at(w) = q.r_refill_tag;
        d.sectored_data.at(w * Q::kNSectors + sec) = new_entry;
        const uint32_t way_mask = chisel::low_mask(Q::kNSectors) << (w * Q::kNSectors);
        if (invalidate_refill) {
          d.sectored_valid &= ~way_mask;
        } else {
          if (!q.r_sectored_hit_valid) d.sectored_valid &= ~way_mask;
          d.sectored_valid |= (1u << (w * Q::kNSectors + sec));
        }
      }
    }

    // 2. SFENCE invalidation (TLB.scala:539-547; conditions read pre-cycle q registers)
    if (sfence) {
      if (in.io_sfence_bits_rs1 != 0u) {
        const uint32_t sec = t.vpn & chisel::low_mask(Q::kLgNSectors);
        for (int w = 0; w < Q::kNSectoredWays; ++w) {
          if (sector_tag_match(q.sectored_tag_vpn[w], t.vpn)) {
            d.sectored_valid &= ~(1u << (w * Q::kNSectors + sec));
          }
        }
        chisel::for_each_set(q.superpage_valid, [&](unsigned i) {
          const auto& e = q.superpage_entries[i];
          if (super_hit(e.tag_vpn, e.level, t.vpn, true)) {
            d.superpage_valid &= ~(1u << i);
          }
        });
        if (!Q::kPageGranularityPMPs && q.special_valid &&
            super_hit(q.special_tag_vpn, q.special_level, t.vpn, false)) {
          d.special_valid = false;
        }
      } else if (in.io_sfence_bits_rs2 != 0u) {
        chisel::for_each_set(d.sectored_valid, [&](unsigned idx) {
          if ((q.sectored_data[idx].flags & Q::kFlagG) == 0u) {
            d.sectored_valid &= ~(1u << idx);
          }
        });
        chisel::for_each_set(d.superpage_valid, [&](unsigned i) {
          if ((q.superpage_entries[i].data.flags & Q::kFlagG) == 0u) {
            d.superpage_valid &= ~(1u << i);
          }
        });
        if (!Q::kPageGranularityPMPs && (q.special_data.flags & Q::kFlagG) == 0u) {
          d.special_valid = false;
        }
      } else {
        d.sectored_valid = 0u;
        d.superpage_valid = 0u;
        d.special_valid = false;
      }
    }

    // 3. Multiple-hit or reset flush (TLB.scala:552; highest priority on entry valids)
    if (t.multiple_hits || (in.reset != 0u)) {
      d.sectored_valid = 0u;
      d.superpage_valid = 0u;
      d.special_valid = false;
    }

    // 4. Latched miss metadata (TLB.scala:511-521; unreset)
    const bool req_fire = (q.state == Q::kSReady) && (in.io_req_valid != 0u);
    if (req_fire && t.tlb_miss) {
      uint32_t sectored_way_valids = 0u;
      for (int w = 0; w < Q::kNSectoredWays; ++w) {
        if (((q.sectored_valid >> (w * Q::kNSectors)) & chisel::low_mask(Q::kNSectors)) != 0u) {
          sectored_way_valids |= (1u << w);
        }
      }
      d.r_refill_tag = t.vpn;
      d.r_need_gpa = (t.real_hits != 0u);
      d.r_superpage_repl_addr = replacement_entry<Q::kNSuperpages>(
          q.superpage_valid, plru_way<Q::kNSuperpages>(q.superpage_plru_state));
      d.r_sectored_repl_addr = replacement_entry<Q::kNSectoredWays>(
          sectored_way_valids, plru_way<Q::kNSectoredWays>(q.sectored_plru_state));
      d.r_sectored_hit_valid = (t.sector_hits != 0u);
      d.r_sectored_hit_bits = chisel::OHToUInt<Q::kNSectoredWays>(t.sector_hits);
    }

    // 5. Refill FSM and PLRU updates (TLB.scala:470-474, 511-536)
    if (in.reset != 0u) {
      d.state = Q::kSReady;
      d.sectored_plru_state = 0u;
      d.superpage_plru_state = 0u;
    } else {
      if (in.io_ptw_resp_valid != 0u) {
        d.state = Q::kSReady;
      } else if (q.state == Q::kSWait && sfence) {
        d.state = Q::kSWaitInvalidate;
      } else if (q.state == Q::kSRequest) {
        if (in.io_ptw_req_ready != 0u) {
          d.state = sfence ? Q::kSWaitInvalidate : Q::kSWait;
        } else if (sfence) {
          d.state = Q::kSReady;
        }
      } else if (req_fire && t.tlb_miss) {
        d.state = Q::kSRequest;
      }

      if ((in.io_req_valid != 0u) && t.vm_enabled) {
        if (t.sector_hits != 0u) {
          d.sectored_plru_state = plru_next<Q::kNSectoredWays>(
              q.sectored_plru_state, chisel::OHToUInt<Q::kNSectoredWays>(t.sector_hits));
        }
        if (t.superpage_hits != 0u) {
          d.superpage_plru_state = plru_next<Q::kNSuperpages>(
              q.superpage_plru_state, chisel::OHToUInt<Q::kNSuperpages>(t.superpage_hits));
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
