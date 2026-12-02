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
    enum State { s_ready, s_req, s_wait1, s_dummy1, s_wait2, s_wait3,
                 s_dummy2, s_fragment_superpage };
    static constexpr int pgIdxBits = 12, paddrBits = 32;
    static constexpr int pgLevelBits = 9, pteBytes = 8, ptePpnBits = 44;
    static constexpr int pgLevels = boom_cfg::kPgLevels;
    static constexpr int lastLevel = pgLevels - 1;
    static constexpr int ppnBits = paddrBits - pgIdxBits;
    static constexpr int vpnBits = pgLevels * pgLevelBits;
    static constexpr int pteCacheEntries = boom_cfg::kNPTECacheEntries;
    static constexpr int l2Sets = boom_cfg::kNL2TLBEntries / boom_cfg::kNL2TLBWays;
    static constexpr int l2IdxBits = chisel::log2ceil(l2Sets);
    static_assert(!boom_cfg::kUseHypervisor && boom_cfg::kNL2TLBWays == 1);

    struct PTE {
      uint64_t ppn{};
      unsigned flags{};
    };
    struct PTECacheEntry {
      uint32_t tag{}, ppn{};
    };
    using CacheMask = boom_cfg::uint_for_t<pteCacheEntries>;
    State state{};
    bool invalidated{}, l2_refill{};
    unsigned count{}, r_req_dest{}, resp_valid{};
    bool resp_ae_ptw{}, resp_ae_final{}, resp_pf{};
    bool resp_hr{}, resp_hw{}, resp_hx{};
    uint32_t r_req_addr{};
    bool r_req_need_gpa{};
    PTE r_pte{};
    bool mem_resp_valid{};
    uint64_t mem_resp_data{};

    CacheMask pte_cache_valid{}, pte_cache_plru{};
    llmcpp::DArr<PTECacheEntry, pteCacheEntries> pte_cache;

    llmcpp::BV<l2Sets> l2_valid{}, l2_global{};
    llmcpp::DArr<uint64_t, l2Sets> l2_tlb_ram;
    bool s1_valid{}, s2_valid{}, s2_valid_vec{}, s2_g_vec{};
    uint64_t s2_rdata{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    uint32_t pte_addr{};
    bool arb_ready{}, l2_hit_vec{}, l2_hit{}, homogeneous{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // PTW and its arbiter, identity barriers and L2 SRAM. ph_state exposes
    // registered walk/lookup results; ph_0 adds arbiter ready and PMA/PMP checks.
    // ph_next advances the walker, caches and SRAM pipeline. Hypervisor is absent.
    enum PTEBit { V, R, W, X, U, G, A, DBit };
    static constexpr unsigned rwx = (1u << R) | (1u << W) | (1u << X);
    static constexpr unsigned tableForbidden = rwx | (1u << U) | (1u << A) | (1u << DBit);
    static constexpr int pteFlagsBits = 8, ptePpnOffset = pteFlagsBits + 2;

    // PTW.scala:236 fixed priority; the third requestor is tied off.
    struct ArbRequest { bool fire, valid, need_gpa; unsigned dest; uint32_t addr; };
    LLMCPP_HELPER ArbRequest arb_request(const In& in, const Tmp& t) {
      if (in.io_requestor_0_req_valid)
        return {t.arb_ready, in.io_requestor_0_req_bits_valid != 0, false, 0,
                in.io_requestor_0_req_bits_bits_addr};
      return {t.arb_ready && in.io_requestor_1_req_valid, in.io_requestor_1_req_valid != 0,
              in.io_requestor_1_req_valid && in.io_requestor_1_req_bits_bits_need_gpa, 1,
              in.io_requestor_1_req_bits_bits_addr};
    }

    // PTW.scala:303 decode a registered memory response and check alignment.
    struct WalkPTE { Q::PTE pte; bool table, leaf, ae, pf; };
    LLMCPP_HELPER unsigned superpage_bits(unsigned count) {
      return count < Q::lastLevel ? (Q::lastLevel - count) * Q::pgLevelBits : 0;
    }
    LLMCPP_HELPER WalkPTE decode_pte(const Q& q) {
      const uint64_t raw = q.mem_resp_data;
      const uint64_t ppn = (raw >> ptePpnOffset) & chisel::low_mask(Q::ptePpnBits);
      unsigned flags = raw & chisel::low_mask(pteFlagsBits);
      if ((flags & rwx) && (ppn & chisel::low_mask(superpage_bits(q.count))))
        flags &= ~(1u << V);
      const bool valid = chisel::bit(flags, V);
      const bool reserved = (raw >> (ptePpnOffset + Q::ptePpnBits)) != 0;
      const bool leaf = valid && chisel::bit(flags, A) &&
        (chisel::bit(flags, R) || (chisel::bit(flags, X) && !chisel::bit(flags, W)));
      return {{ppn & chisel::low_mask(Q::ppnBits), flags},
              valid && !(flags & tableForbidden) && !reserved, leaf,
              valid && (ppn >> Q::ppnBits) != 0, valid && reserved};
    }

    // PTW.scala:319 PTE address from the current table base and VPN slice.
    LLMCPP_HELPER uint32_t pte_address(const Q& q) {
      const auto idx = (q.r_req_addr >> superpage_bits(q.count)) & chisel::low_mask(Q::pgLevelBits);
      return ((q.r_pte.ppn << Q::pgIdxBits) | (idx * Q::pteBytes)) & chisel::low_mask(Q::paddrBits);
    }

    // PTW.scala:348 non-leaf cache and binary-tree pseudo-LRU.
    LLMCPP_HELPER unsigned pte_cache_hits(const Q& q, const Tmp& t) {
      unsigned hits = 0;
      chisel::for_each_set(q.pte_cache_valid, [&](unsigned way) {
        if (q.pte_cache[way].tag == t.pte_addr) hits |= chisel::onehot(way);
      });
      return hits;
    }
    LLMCPP_HELPER unsigned plru_way(unsigned tree) {
      unsigned node = 1;
      while (node < Q::pteCacheEntries) node = 2 * node + chisel::bit(tree, node - 1);
      return node - Q::pteCacheEntries;
    }
    LLMCPP_HELPER unsigned plru_access(unsigned tree, unsigned way) {
      for (unsigned node = Q::pteCacheEntries + way; node > 1; node /= 2) {
        const auto mask = chisel::onehot(node / 2 - 1);
        tree = (node & 1) ? tree & ~mask : tree | mask;
      }
      return tree;
    }
    LLMCPP_HELPER void update_pte_cache(const In& in, const Q& q, const Tmp& t, D& d,
                                        unsigned hits, bool hit, bool traverse, uint32_t ppn) {
      if (q.mem_resp_valid && traverse && !hits && !q.invalidated) {
        const auto available = ~q.pte_cache_valid & chisel::low_mask(Q::pteCacheEntries);
        const auto way = available ? chisel::PriorityEncoder<Q::pteCacheEntries>(available)
                                   : plru_way(q.pte_cache_plru);
        d.pte_cache.at(way) = {t.pte_addr, ppn};
        d.pte_cache_valid = q.pte_cache_valid | chisel::onehot(way);
        d.pte_cache_plru = plru_access(q.pte_cache_plru, way);
      }
      if (hit) d.pte_cache_plru = plru_access(q.pte_cache_plru, chisel::OHToUInt<Q::pteCacheEntries>(hits));
      if (in.reset || (in.io_dpath_sfence_valid && !in.io_dpath_sfence_bits_rs1)) d.pte_cache_valid = 0;
      if (in.reset) d.pte_cache_plru = 0;
    }

    // PTW.scala:403 L2 lookup, parity, refill and SFENCE. For a single port,
    // r_req supplies the same index the SRAM latched on the request edge.
    static constexpr unsigned l2FlagsBits = 6;
    static constexpr unsigned l2TagOffset = Q::ppnBits + l2FlagsBits;
    static constexpr unsigned l2EntryBits = Q::vpnBits - Q::l2IdxBits + l2TagOffset;
    LLMCPP_HELPER unsigned l2_index(uint32_t vpn) {
      return vpn & chisel::low_mask(Q::l2IdxBits);
    }
    LLMCPP_HELPER bool l2_error(const Q& q) {
      return q.s2_valid_vec && (chisel::PopCount<l2EntryBits + 1>(q.s2_rdata) & 1);
    }
    LLMCPP_HELPER uint64_t l2_encode(const Q& q) {
      const auto flags = q.r_pte.flags;
      const auto permissions = ((flags >> R) & 0xf) | ((flags >> (A - 4)) & 0x30);
      const auto entry = (uint64_t{q.r_req_addr >> Q::l2IdxBits} << l2TagOffset) |
        ((q.r_pte.ppn & chisel::low_mask(Q::ppnBits)) << l2FlagsBits) | permissions;
      return entry | (uint64_t{chisel::PopCount<l2EntryBits>(entry) & 1u} << l2EntryBits);
    }
    LLMCPP_HELPER Q::PTE l2_decode(const Q& q, const Tmp& t) {
      if (!t.l2_hit_vec) return {0, 1u << V};
      const auto entry = q.s2_rdata;
      const unsigned flags = ((entry & 0xf) << R) | ((entry & 0x30) << (A - 4)) |
        chisel::Fill(1, q.s2_g_vec) << G | (1u << V);
      return {(entry >> l2FlagsBits) & chisel::low_mask(Q::ppnBits), flags};
    }
    LLMCPP_HELPER void update_l2(const In& in, const Q& q, D& d, const ArbRequest& req) {
      const auto idx = l2_index(q.r_req_addr);
      const bool write = q.l2_refill && !q.invalidated;
      if (write) {
        d.l2_tlb_ram.at(idx) = l2_encode(q);
        d.l2_global.set(idx, 1, chisel::bit(q.r_pte.flags, G));
      }
      if (in.reset || (q.s2_valid && l2_error(q))) {
        d.l2_valid = {};
      } else if (in.io_dpath_sfence_valid) {
        if (in.io_dpath_sfence_bits_rs1) {
          d.l2_valid.set(l2_index(in.io_dpath_sfence_bits_addr >> Q::pgIdxBits), 1, 0);
        } else if (in.io_dpath_sfence_bits_rs2) {
          for (int word = 0; word < llmcpp::BV<Q::l2Sets>::NW; ++word)
            d.l2_valid.w[word] = q.l2_valid.w[word] & q.l2_global.w[word];
        } else {
          d.l2_valid = {};
        }
      } else if (write) {
        d.l2_valid.set(idx, 1, 1);
      }
      d.s1_valid = req.fire && req.valid && !req.need_gpa;
      d.s2_valid = q.s1_valid;
      if (q.s1_valid) {
        d.s2_rdata = q.l2_tlb_ram[idx];
        d.s2_valid_vec = q.l2_valid.bit(idx);
        d.s2_g_vec = q.l2_global.bit(idx);
      }
    }

    // PTW.scala:538 TLBPageLookup's homogeneous regions for this tile's
    // address map. Each interval is expressed as [first, end) in PPNs.
    struct PMARange { uint64_t first, end; };
    static constexpr PMARange pmaBasePages[] = {
      {0x0, 0x2}, {0x3, 0x4}, {0x10, 0x11}, {0x100, 0x101}, {0x110, 0x111},
      {0x2000, 0x2011}, {0x8000, 0x8010}, {0xc000, 0x10000},
      {0x10020, 0x10021}, {0x80000, 0x90000}
    };
    LLMCPP_HELPER bool pma_homogeneous(const Q& q) {
      const auto ppn = q.r_pte.ppn;
      if (q.count < Q::lastLevel)
        return q.count == Q::lastLevel - 1 &&
          ((ppn >= 0xc000 && ppn < 0x10000) || (ppn >= 0x80000 && ppn < 0x90000));
      for (const auto& range : pmaBasePages)
        if (ppn >= range.first && ppn < range.end) return true;
      return false;
    }
    // PMP.scala:135 compare the entire page against every enabled region.
    struct PMP { unsigned mode; uint64_t addr, mask; };
    LLMCPP_HELPER bool pmp_homogeneous(const In_0& in, const Q& q) {
      const PMP pmps[boom_cfg::kNPMPs] = {
        {in.io_dpath_pmp_0_cfg_a, in.io_dpath_pmp_0_addr, in.io_dpath_pmp_0_mask},
        {in.io_dpath_pmp_1_cfg_a, in.io_dpath_pmp_1_addr, in.io_dpath_pmp_1_mask},
        {in.io_dpath_pmp_2_cfg_a, in.io_dpath_pmp_2_addr, in.io_dpath_pmp_2_mask},
        {in.io_dpath_pmp_3_cfg_a, in.io_dpath_pmp_3_addr, in.io_dpath_pmp_3_mask},
        {in.io_dpath_pmp_4_cfg_a, in.io_dpath_pmp_4_addr, in.io_dpath_pmp_4_mask},
        {in.io_dpath_pmp_5_cfg_a, in.io_dpath_pmp_5_addr, in.io_dpath_pmp_5_mask},
        {in.io_dpath_pmp_6_cfg_a, in.io_dpath_pmp_6_addr, in.io_dpath_pmp_6_mask},
        {in.io_dpath_pmp_7_cfg_a, in.io_dpath_pmp_7_addr, in.io_dpath_pmp_7_mask},
      };
      const auto pageBits = Q::pgIdxBits + superpage_bits(q.count);
      const auto pageMask = chisel::low_mask(Q::paddrBits) & ~chisel::low_mask(pageBits);
      const auto addr = q.r_pte.ppn << Q::pgIdxBits;
      uint64_t lower = 0;
      for (const auto& pmp : pmps) {
        const auto upper = (pmp.addr << 2) & ~(uint64_t{boom_cfg::kPmpGranularity} - 1);
        if (pmp.mode >= 2) {
          if (!chisel::bit(pmp.mask, pageBits - 1) && ((addr ^ upper) >> pageBits) == 0) return false;
        } else if (pmp.mode == 1) {
          const auto page = addr & pageMask;
          if (!(page < (lower & pageMask) || addr >= upper ||
                (addr >= lower && page < (upper & pageMask)))) return false;
        }
        lower = upper;
      }
      return true;
    }

    // PTW.scala:590 normal walk progression; the L2 and memory completions
    // below override the next state, but not an already asserted response.
    LLMCPP_HELPER void advance_walk(const In& in, const Q& q, const Tmp& t, D& d,
                                    const ArbRequest& req, bool cache_hit, bool l2_complete) {
      bool respond = l2_complete;
      switch (q.state) {
        case Q::s_ready:
          if (req.fire) {
            d.r_req_addr = req.addr;
            d.r_req_need_gpa = req.need_gpa;
            d.r_req_dest = req.dest;
            d.count = 0;
            d.state = req.valid ? Q::s_req : Q::s_ready;
            d.resp_ae_ptw = d.resp_ae_final = d.resp_pf = false;
            d.resp_hr = d.resp_hw = d.resp_hx = true;
          }
          break;
        case Q::s_req:
          if (cache_hit) d.count = q.count + 1;
          else if (in.io_mem_req_ready) d.state = Q::s_wait1;
          break;
        case Q::s_wait1:
          d.state = t.l2_hit ? Q::s_req : Q::s_wait2;
          break;
        case Q::s_wait2:
          if (in.io_mem_s2_xcpt_ae_ld) {
            d.resp_ae_ptw = true;
            d.state = Q::s_ready;
            respond = true;
          } else {
            d.state = Q::s_wait3;
          }
          break;
        case Q::s_fragment_superpage:
          d.state = Q::s_ready;
          respond = true;
          if (!t.homogeneous) d.count = Q::lastLevel;
          break;
        default: break;
      }
      if (l2_complete) {
        d.state = Q::s_ready;
        d.count = Q::lastLevel;
      }
      if (respond) d.resp_valid = chisel::UIntToOH<2>(q.r_req_dest);
    }

    // PTW.scala:679 PPN selection retains all flags on a root change or
    // superpage fragmentation. A cache pointer borrows the L2 decoder flags.
    LLMCPP_HELPER void update_walk_pte(const In& in, const Q& q, const Tmp& t, D& d,
                                       const ArbRequest& req, const WalkPTE& walk,
                                       unsigned hits, bool cache_hit, bool l2_complete) {
      if (l2_complete || cache_hit) {
        auto pte = l2_decode(q, t);
        if (!l2_complete) {
          pte.ppn = 0;
          chisel::for_each_set(hits, [&](unsigned way) { pte.ppn |= q.pte_cache[way].ppn; });
        }
        d.r_pte = pte;
      } else if (q.mem_resp_valid) {
        d.r_pte = walk.pte;
      } else if (q.state == Q::s_fragment_superpage && !t.homogeneous && q.count != Q::lastLevel) {
        const auto mask = chisel::low_mask(superpage_bits(q.count));
        d.r_pte.ppn = (q.r_pte.ppn & ~mask) | (q.r_req_addr & mask);
      } else if (req.fire) {
        d.r_pte.ppn = in.io_dpath_ptbr_ppn;
      }
    }

    // PTW.scala:705 a response either advances to the next table or
    // completes this walk, retaining the terminating PTE even on a fault.
    LLMCPP_HELPER void complete_mem_read(const Q& q, D& d, const WalkPTE& walk, bool traverse) {
      if (traverse) {
        d.state = Q::s_req;
        d.count = q.count + 1;
      } else {
        d.state = Q::s_ready;
        d.count = q.count;
        d.resp_valid = chisel::UIntToOH<2>(q.r_req_dest);
        d.resp_ae_ptw = walk.ae && walk.table && q.count < Q::lastLevel;
        d.resp_ae_final = walk.ae && walk.leaf;
        d.resp_pf = walk.pf;
        d.resp_hr = d.resp_hw = d.resp_hx = true;
        d.l2_refill = chisel::bit(walk.pte.flags, V) && !walk.ae && !walk.pf &&
          q.count == Q::lastLevel && !q.r_req_need_gpa;
      }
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
    t.pte_addr = pte_address(q);
    t.arb_ready = q.state == Q::s_ready && !q.l2_refill;
    const auto l2_tag = (q.s2_rdata >> l2TagOffset) & chisel::low_mask(Q::vpnBits - Q::l2IdxBits);
    t.l2_hit_vec = q.s2_valid_vec && (q.r_req_addr >> Q::l2IdxBits) == l2_tag;
    t.l2_hit = q.s2_valid && t.l2_hit_vec;
    out.io_dpath_perf_l2miss = q.s2_valid && !t.l2_hit_vec;
    out.io_mem_req_bits_addr = t.pte_addr;
    out.io_mem_req_valid = q.state == Q::s_req || q.state == Q::s_dummy1;
    out.io_mem_s1_kill = t.l2_hit || q.state != Q::s_wait1;
    out.io_requestor_0_req_ready = t.arb_ready;
    out.io_requestor_0_resp_valid = chisel::bit(q.resp_valid, 0);
    out.io_requestor_1_resp_valid = chisel::bit(q.resp_valid, 1);
    out.io_requestor_0_resp_bits_ae_final = out.io_requestor_1_resp_bits_ae_final = q.resp_ae_final;
    out.io_requestor_0_resp_bits_level = out.io_requestor_1_resp_bits_level = q.count;
    out.io_requestor_0_resp_bits_pte_ppn = out.io_requestor_1_resp_bits_pte_ppn = q.r_pte.ppn;
    const auto flags = q.r_pte.flags;
    out.io_requestor_0_resp_bits_pte_a = out.io_requestor_1_resp_bits_pte_a = chisel::bit(flags, A);
    out.io_requestor_0_resp_bits_pte_d = out.io_requestor_1_resp_bits_pte_d = chisel::bit(flags, DBit);
    out.io_requestor_0_resp_bits_pte_g = out.io_requestor_1_resp_bits_pte_g = chisel::bit(flags, G);
    out.io_requestor_0_resp_bits_pte_r = out.io_requestor_1_resp_bits_pte_r = chisel::bit(flags, R);
    out.io_requestor_0_resp_bits_pte_u = out.io_requestor_1_resp_bits_pte_u = chisel::bit(flags, U);
    out.io_requestor_0_resp_bits_pte_v = out.io_requestor_1_resp_bits_pte_v = chisel::bit(flags, V);
    out.io_requestor_0_resp_bits_pte_w = out.io_requestor_1_resp_bits_pte_w = chisel::bit(flags, W);
    out.io_requestor_0_resp_bits_pte_x = out.io_requestor_1_resp_bits_pte_x = chisel::bit(flags, X);
    out.io_requestor_1_resp_bits_ae_ptw = q.resp_ae_ptw;
    out.io_requestor_1_resp_bits_pf = q.resp_pf;
    out.io_requestor_1_resp_bits_gf = false;
    out.io_requestor_1_resp_bits_hr = q.resp_hr;
    out.io_requestor_1_resp_bits_hw = q.resp_hw;
    out.io_requestor_1_resp_bits_hx = q.resp_hx;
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
    out.io_requestor_1_req_ready = t.arb_ready && !in.io_requestor_0_req_valid;
    t.homogeneous = pma_homogeneous(q) && pmp_homogeneous(in, q);
    out.io_requestor_0_resp_bits_homogeneous = out.io_requestor_1_resp_bits_homogeneous =
      t.homogeneous || boom_cfg::kPmpGranularity >= (1 << Q::pgIdxBits);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    d.resp_valid = 0;
    d.l2_refill = false;
    d.mem_resp_valid = in.io_mem_resp_valid;
    d.mem_resp_data = in.io_mem_resp_bits_data;
    d.invalidated = in.io_dpath_sfence_valid || (q.invalidated && q.state != Q::s_ready);

    const auto req = arb_request(in, t);
    const bool l2_complete = t.l2_hit && !l2_error(q);
    const auto walk = q.mem_resp_valid ? decode_pte(q) : WalkPTE{};
    const bool traverse = walk.table && !walk.ae && q.count < Q::lastLevel;
    const bool can_hit = q.state == Q::s_req && q.count < Q::lastLevel;
    const unsigned hits = can_hit || traverse ? pte_cache_hits(q, t) : 0;
    const bool cache_hit = can_hit && hits;
    update_pte_cache(in, q, t, d, hits, cache_hit, traverse, walk.pte.ppn);
    update_l2(in, q, d, req);
    advance_walk(in, q, t, d, req, cache_hit, l2_complete);
    update_walk_pte(in, q, t, d, req, walk, hits, cache_hit, l2_complete);
    if (q.mem_resp_valid) complete_mem_read(q, d, walk, traverse);
    if (in.io_mem_s2_nack) d.state = Q::s_req;
    if (in.reset) d.state = Q::s_ready;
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
