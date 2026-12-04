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
      // TLB.scala:335. The frontend has one 32-slot set; TLBConfig groups slots in fours.
      static constexpr unsigned nWays = 32, nSectors = 4, nSuperpageEntries = 4;
      static constexpr unsigned sectorWays = nWays / nSectors;
      static constexpr unsigned pgIdxBits = 12, pgLevelBits = 9;
      static constexpr unsigned vpnBits = boom_cfg::kPgLevels * pgLevelBits;
      static constexpr unsigned ppnBits = 32 - pgIdxBits;
      static constexpr bool hasSpecial = boom_cfg::kPmpGranularity < (1u << pgIdxBits);
      enum State : uint8_t { s_ready, s_request, s_wait, s_wait_invalidate };

      struct EntryData {
        uint32_t ppn{};
        bool u{}, g{}, sx{}, px{}, ae_ptw{}, ae_final{}, pf{}, gf{};
      };
      struct PageEntry {
        uint32_t tag_vpn{};
        uint8_t level{};
        EntryData data;
      };

      llmcpp::DArr<uint32_t, sectorWays> sectored_tags;
      llmcpp::DArr<EntryData, nWays> sectored_entries;
      llmcpp::DArr<PageEntry, nSuperpageEntries> superpage_entries;
      PageEntry special_entry;
      boom_cfg::uint_for_t<nWays> sectored_valid{};
      boom_cfg::uint_for_t<sectorWays> sector_valid{};
      boom_cfg::uint_for_t<nSuperpageEntries> superpage_valid{};
      bool special_valid{};
      boom_cfg::uint_for_t<sectorWays - 1> sectored_plru{};
      boom_cfg::uint_for_t<nSuperpageEntries - 1> superpage_plru{};

      State state{};
      uint32_t r_refill_tag{};
      uint8_t r_superpage_repl_addr{}, r_sectored_repl_addr{};
      bool r_sectored_hit_valid{}, r_need_gpa{};
      uint8_t r_sectored_hit_bits{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint32_t vpn{};
      unsigned sector_hits{}, superpage_hits{};
      bool vm_enabled{}, tlb_miss{}, multipleHits{}, prot_x{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Rocket TLB (instruction instance), with PMAChecker and PMPChecker.
    // ph_state exposes the PTW request; ph_0 translates and checks fetches;
    // ph_next updates the walk FSM, replacement state and cached translations.
    // OptimizationBarrier_TLBEntryData is an identity. Only fields that feed
    // instruction faults, address translation, or invalidation are retained.
    static constexpr unsigned sectorBits = chisel::log2ceil(Q::nSectors);
    static constexpr unsigned pageLevels = boom_cfg::kPgLevels;
    static constexpr unsigned lastLevel = pageLevels - 1;
    static constexpr unsigned pgOffsetMask = chisel::low_mask(Q::pgIdxBits);
    static constexpr unsigned ppnMask = chisel::low_mask(Q::ppnBits);
    static constexpr unsigned prvS = 1;

    // TLB.scala:176,192: compare VPN prefixes and merge the untranslated VPN
    // groups into the PPN. Superpage-only entries always ignore the last group.
    LLMCPP_HELPER unsigned ignored_vpn_bits(unsigned level, bool superpageOnly) {
      const unsigned tail = level < lastLevel ? lastLevel - level : 0;
      return Q::pgLevelBits * (superpageOnly && !tail ? 1 : tail);
    }
    LLMCPP_HELPER bool page_hit(const Q::PageEntry& entry, unsigned vpn, bool superpageOnly) {
      return ((entry.tag_vpn ^ vpn) >> ignored_vpn_bits(entry.level, superpageOnly)) == 0;
    }
    LLMCPP_HELPER unsigned page_ppn(const Q::PageEntry& entry, unsigned vpn, bool superpageOnly) {
      return entry.data.ppn | (vpn & chisel::low_mask(ignored_vpn_bits(entry.level, superpageOnly)) & ppnMask);
    }

    // TLB.scala:233: address/global invalidation uses the OLD entries even
    // when a PTW response also writes an entry. Fragmentation is tied off.
    LLMCPP_HELPER void sfence(const In& in, const Q& q, unsigned vpn,
                            uint64_t& sectors, unsigned& superpages, bool& special) {
      if (in.io_sfence_bits_rs1) {
        const unsigned sector = vpn & (Q::nSectors - 1);
        chisel::for_each_set_at<__LINE__>(q.sector_valid, [&](unsigned way) {
          if ((q.sectored_tags[way] >> sectorBits) == (vpn >> sectorBits))
            sectors &= ~chisel::onehot(way * Q::nSectors + sector);
        });
        chisel::for_each_set_at<__LINE__>(q.superpage_valid, [&](unsigned way) {
          if (page_hit(q.superpage_entries[way], vpn, true)) superpages &= ~chisel::onehot(way);
        });
        if (q.special_valid && page_hit(q.special_entry, vpn, false)) special = false;
      } else if (in.io_sfence_bits_rs2) {
        chisel::for_each_set_at<__LINE__>(q.sectored_valid, [&](unsigned idx) {
          if (!q.sectored_entries[idx].g) sectors &= ~chisel::onehot(idx);
        });
        chisel::for_each_set_at<__LINE__>(q.superpage_valid, [&](unsigned way) {
          if (!q.superpage_entries[way].data.g) superpages &= ~chisel::onehot(way);
        });
        special &= q.special_entry.data.g;
      } else {
        sectors = superpages = 0;
        special = false;
      }
    }

    // PMA.scala:40: executable managers in the elaborated SoC address map:
    // debug, ROM regions, and main memory. Other managers do not support fetch.
    LLMCPP_HELPER bool pma_x(uint64_t addr) {
      return addr < 0x1000 || (addr >> 12) == 0x3 || (addr >> 16) == 0x1 ||
             (addr >> 16) == 0x800 || (addr >> 28) == 0x8;
    }

    // PMP.scala:79,148,196: lowest matching PMP wins. TOR compares the start
    // and the last byte of the naturally aligned access block against bounds.
    LLMCPP_HELPER bool pmp_x(const In_0& in, uint32_t addr, unsigned priv) {
      constexpr unsigned lgAlign = 2;
      constexpr unsigned lgSize = chisel::log2ceil(boom_cfg::kFetchWidth * boom_cfg::kInstBits / 8);
      constexpr uint32_t sizeMask = chisel::low_mask(lgSize);
      constexpr uint32_t granMask = boom_cfg::kPmpGranularity - 1;
      const bool allow_default = boom_cfg::kNPMPs == 0 || priv > prvS;
      uint32_t lower = 0;
      struct PMPPort {
        uint32_t addr, mask;
        uint8_t mode, locked, execute;
      };
      const PMPPort pmps[] = {
        {in.io_ptw_pmp_0_addr, in.io_ptw_pmp_0_mask, in.io_ptw_pmp_0_cfg_a, in.io_ptw_pmp_0_cfg_l, in.io_ptw_pmp_0_cfg_x},
        {in.io_ptw_pmp_1_addr, in.io_ptw_pmp_1_mask, in.io_ptw_pmp_1_cfg_a, in.io_ptw_pmp_1_cfg_l, in.io_ptw_pmp_1_cfg_x},
        {in.io_ptw_pmp_2_addr, in.io_ptw_pmp_2_mask, in.io_ptw_pmp_2_cfg_a, in.io_ptw_pmp_2_cfg_l, in.io_ptw_pmp_2_cfg_x},
        {in.io_ptw_pmp_3_addr, in.io_ptw_pmp_3_mask, in.io_ptw_pmp_3_cfg_a, in.io_ptw_pmp_3_cfg_l, in.io_ptw_pmp_3_cfg_x},
        {in.io_ptw_pmp_4_addr, in.io_ptw_pmp_4_mask, in.io_ptw_pmp_4_cfg_a, in.io_ptw_pmp_4_cfg_l, in.io_ptw_pmp_4_cfg_x},
        {in.io_ptw_pmp_5_addr, in.io_ptw_pmp_5_mask, in.io_ptw_pmp_5_cfg_a, in.io_ptw_pmp_5_cfg_l, in.io_ptw_pmp_5_cfg_x},
        {in.io_ptw_pmp_6_addr, in.io_ptw_pmp_6_mask, in.io_ptw_pmp_6_cfg_a, in.io_ptw_pmp_6_cfg_l, in.io_ptw_pmp_6_cfg_x},
        {in.io_ptw_pmp_7_addr, in.io_ptw_pmp_7_mask, in.io_ptw_pmp_7_cfg_a, in.io_ptw_pmp_7_cfg_l, in.io_ptw_pmp_7_cfg_x},
      };
      for (unsigned idx = 0; idx < boom_cfg::kNPMPs; ++idx) {
        const auto& pmp = pmps[idx];
        const uint32_t upper = (pmp.addr << lgAlign) & ~granMask;
        bool hit = false, aligned = true;
        if (chisel::bit(pmp.mode, 1)) {
          hit = ((addr ^ upper) & ~(pmp.mask | sizeMask)) == 0;
          aligned = (sizeMask & ~pmp.mask) == 0;
        } else if (pmp.mode) {
          hit = (addr | sizeMask) >= lower && addr < upper;
          aligned = addr >= lower && (addr | sizeMask) < upper;
        }
        if (hit) return aligned && (pmp.execute || (allow_default && !pmp.locked));
        lower = upper;
      }
      return allow_default;
    }

    // TLB.scala:406: share the execute check across bypass, refill and the
    // special entry. PMA sees the full bypass VA; PMP sees only paddrBits.
    LLMCPP_HELPER bool prot_x(const In_0& in, const Q& q, const Tmp& t) {
      const uint64_t addr = in.io_req_bits_vaddr;
      const uint64_t ppn = in.io_ptw_resp_valid ? in.io_ptw_resp_bits_pte_ppn & ppnMask
                         : t.vm_enabled && Q::hasSpecial ? page_ppn(q.special_entry, t.vpn, false)
                         : addr >> Q::pgIdxBits;
      const bool debug = !in.io_ptw_resp_valid && in.io_ptw_status_debug;
      const unsigned priv = in.io_ptw_resp_valid ? prvS : in.io_req_bits_prv;
      const uint64_t physaddr = (ppn << Q::pgIdxBits) | (addr & pgOffsetMask);
      const uint32_t pmp_addr = physaddr;
      return (debug || ppn != 0) && pma_x(physaddr) && pmp_x(in, pmp_addr, priv);
    }

    // TLB.scala:446: PTW response data, reduced to observed instruction fields.
    LLMCPP_HELPER Q::EntryData refill_data(const In& in, bool px) {
      const bool leaf = in.io_ptw_resp_bits_pte_v && in.io_ptw_resp_bits_pte_a &&
        (in.io_ptw_resp_bits_pte_r || (in.io_ptw_resp_bits_pte_x && !in.io_ptw_resp_bits_pte_w));
      const uint32_t ppn = in.io_ptw_resp_bits_pte_ppn & ppnMask;
      return {ppn, in.io_ptw_resp_bits_pte_u != 0,
              in.io_ptw_resp_bits_pte_g && in.io_ptw_resp_bits_pte_v,
              leaf && in.io_ptw_resp_bits_pte_x, px,
              in.io_ptw_resp_bits_ae_ptw != 0, in.io_ptw_resp_bits_ae_final != 0,
              in.io_ptw_resp_bits_pf != 0, in.io_ptw_resp_bits_gf != 0};
    }

    // TLB.scala:513: instruction permission and fault bits for a selected hit.
    LLMCPP_HELPER void fetch_faults(const Q::EntryData& data, bool priv_s, bool px, Out_0& out) {
      const bool x = priv_s != data.u && data.sx;
      out.io_resp_pf_inst |= ((!x && !data.ae_ptw) || data.pf) && !data.gf;
      out.io_resp_ae_inst |= !px || data.ae_ptw || data.ae_final;
    }

    // TLB.scala:615: tree PLRU, with a bit at each internal node pointing
    // toward the older subtree. Accesses turn each bit away from the hit.
    template <unsigned Ways>
    LLMCPP_HELPER unsigned plru_access(unsigned tree, unsigned way) {
      unsigned node = 0;
      for (unsigned depth = chisel::log2ceil(Ways); depth; --depth) {
        const bool right = chisel::bit(way, depth - 1);
        const unsigned mask = chisel::onehot(node);
        tree = right ? tree & ~mask : tree | mask;
        node = node * 2 + 1 + right;
      }
      return tree;
    }

    // TLB.scala:755: invalid entries take priority over the PLRU victim.
    template <unsigned Ways>
    LLMCPP_HELPER unsigned replacementEntry(unsigned valid, unsigned tree) {
      const unsigned free = ~valid & chisel::low_mask(Ways);
      if (free) return chisel::PriorityEncoder<Ways>(free);
      unsigned node = 0;
      while (node < Ways - 1) node = 2 * node + 1 + chisel::bit(tree, node);
      return node - (Ways - 1);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 3 outputs:
    //   io_ptw_req_bits_bits_addr io_ptw_req_bits_bits_need_gpa io_ptw_req_valid
    out.io_ptw_req_valid = q.state == Q::s_request;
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
    const uint64_t addr = in.io_req_bits_vaddr;
    const unsigned priv = in.io_req_bits_prv;
    t.vpn = (addr >> Q::pgIdxBits) & chisel::low_mask(Q::vpnBits);
    t.vm_enabled = boom_cfg::kUseVM && chisel::bit(in.io_ptw_ptbr_mode, 3) && priv <= prvS;
    const bool bad_va = t.vm_enabled &&
      chisel::bit(addr, Q::pgIdxBits + Q::vpnBits) != chisel::bit(t.vpn, Q::vpnBits - 1);

    out.io_resp_pf_inst = bad_va;
    out.io_resp_ae_inst = false;
    unsigned ppn = 0;
    unsigned hit_count = 0;
    if (!t.vm_enabled || in.io_ptw_resp_valid) t.prot_x = prot_x(in, q, t);
    if (!t.vm_enabled) {
      ppn = t.vpn & ppnMask;
      out.io_resp_ae_inst = !t.prot_x;
    } else {
      // TLB.scala:438,499: sector tag matches also guide replacement even
      // when the particular sector addressed by this request is invalid.
      const unsigned sector = t.vpn & (Q::nSectors - 1);
      const bool priv_s = chisel::bit(priv, 0);
      chisel::for_each_set_at<__LINE__>(q.sector_valid, [&](unsigned way) {
        if ((q.sectored_tags[way] >> sectorBits) != (t.vpn >> sectorBits)) return;
        t.sector_hits |= chisel::onehot(way);
        const unsigned idx = way * Q::nSectors + sector;
        if (!chisel::bit(q.sectored_valid, idx)) return;
        const auto& data = q.sectored_entries[idx];
        ppn |= data.ppn;
        fetch_faults(data, priv_s, data.px, out);
        ++hit_count;
      });
      chisel::for_each_set_at<__LINE__>(q.superpage_valid, [&](unsigned way) {
        const auto& entry = q.superpage_entries[way];
        if (!page_hit(entry, t.vpn, true)) return;
        t.superpage_hits |= chisel::onehot(way);
        ppn |= page_ppn(entry, t.vpn, true);
        fetch_faults(entry.data, priv_s, entry.data.px, out);
        ++hit_count;
      });
      if (Q::hasSpecial && q.special_valid && page_hit(q.special_entry, t.vpn, false)) {
        if (!in.io_ptw_resp_valid) t.prot_x = prot_x(in, q, t);
        ppn |= page_ppn(q.special_entry, t.vpn, false);
        fetch_faults(q.special_entry.data, priv_s, t.prot_x, out);
        ++hit_count;
      }
    }
    t.tlb_miss = t.vm_enabled && !bad_va && hit_count == 0;
    t.multipleHits = hit_count > 1;
    out.io_resp_miss = in.io_ptw_resp_valid || t.tlb_miss || t.multipleHits;
    out.io_resp_paddr = (ppn << Q::pgIdxBits) | (addr & pgOffsetMask);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // TLB.scala:675: latch the victim and sector hit when starting a walk.
    if (q.state == Q::s_ready && in.io_req_valid && t.tlb_miss) {
      d.state = Q::s_request;
      d.r_refill_tag = t.vpn;
      d.r_superpage_repl_addr = replacementEntry<Q::nSuperpageEntries>(q.superpage_valid, q.superpage_plru);
      d.r_sectored_repl_addr = replacementEntry<Q::sectorWays>(q.sector_valid, q.sectored_plru);
      d.r_sectored_hit_valid = t.sector_hits != 0;
      d.r_sectored_hit_bits = chisel::OHToUInt<Q::sectorWays>(t.sector_hits);
      d.r_need_gpa = false;  // No guest-stage lookup in this configuration.
    }
    if (q.state == Q::s_request) {
      if (in.io_ptw_req_ready) d.state = in.io_sfence_valid ? Q::s_wait_invalidate : Q::s_wait;
      else if (in.io_sfence_valid) d.state = Q::s_ready;
    } else if (q.state == Q::s_wait && in.io_sfence_valid) {
      d.state = Q::s_wait_invalidate;
    }
    if (in.io_ptw_resp_valid || in.reset) d.state = Q::s_ready;

    if (in.reset) {
      d.sectored_plru = d.superpage_plru = 0;
    } else if (in.io_req_valid && t.vm_enabled) {
      if (t.sector_hits) d.sectored_plru = plru_access<Q::sectorWays>(
        q.sectored_plru, chisel::OHToUInt<Q::sectorWays>(t.sector_hits));
      if (t.superpage_hits) d.superpage_plru = plru_access<Q::nSuperpageEntries>(
        q.superpage_plru, chisel::OHToUInt<Q::nSuperpageEntries>(t.superpage_hits));
    }

    // TLB.scala:446,717: refill writes payloads even when validity is subsequently cleared.
    if (!in.io_ptw_resp_valid && !in.io_sfence_valid && !t.multipleHits && !in.reset) return;
    uint64_t sectors = q.sectored_valid;
    unsigned superpages = q.superpage_valid;
    bool special = q.special_valid;
    if (in.io_ptw_resp_valid) {
      const auto data = refill_data(in, t.prot_x);
      const unsigned level = in.io_ptw_resp_bits_level;
      const bool invalidate_refill = q.state == Q::s_request || q.state == Q::s_wait_invalidate || in.io_sfence_valid;
      if (Q::hasSpecial && !in.io_ptw_resp_bits_homogeneous) {
        d.special_entry = {q.r_refill_tag, in.io_ptw_resp_bits_level, data};
        special = true;
      } else if (level < lastLevel) {
        const unsigned way = q.r_superpage_repl_addr;
        d.superpage_entries.at(way) = {q.r_refill_tag, in.io_ptw_resp_bits_level, data};
        if (invalidate_refill) superpages &= ~chisel::onehot(way);
        else superpages |= chisel::onehot(way);
      } else {
        const unsigned way = q.r_sectored_hit_valid ? q.r_sectored_hit_bits : q.r_sectored_repl_addr;
        const unsigned base = way * Q::nSectors;
        const unsigned idx = base + (q.r_refill_tag & (Q::nSectors - 1));
        d.sectored_tags.at(way) = q.r_refill_tag;
        d.sectored_entries.at(idx) = data;
        if (!q.r_sectored_hit_valid || invalidate_refill) sectors &= ~(chisel::low_mask(Q::nSectors) << base);
        if (!invalidate_refill) sectors |= chisel::onehot(idx);
      }
    }
    if (in.io_sfence_valid) sfence(in, q, t.vpn, sectors, superpages, special);
    if (t.multipleHits || in.reset) {
      sectors = superpages = 0;
      special = false;
    }
    unsigned sector_valid = 0;
    for (unsigned way = 0; way < Q::sectorWays; ++way) {
      if ((sectors >> (way * Q::nSectors)) & chisel::low_mask(Q::nSectors))
        sector_valid |= chisel::onehot(way);
    }
    d.sectored_valid = sectors;
    d.sector_valid = sector_valid;
    d.superpage_valid = superpages;
    d.special_valid = special;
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
