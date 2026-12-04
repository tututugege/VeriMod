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
    static constexpr unsigned kPgIdxBits = 12, kPgLevelBits = 9;
    static constexpr unsigned kVPNBits = boom_cfg::kPgLevels * kPgLevelBits;
    static constexpr unsigned kPAddrBits = 32, kPPNBits = kPAddrBits - kPgIdxBits;
    // DCache nTLBSets and TLBConfig defaults in this tile.
    static constexpr unsigned kSets = 1, kSectors = 4, kSuperpages = 4;
    static constexpr unsigned kSectored = kSets * boom_cfg::kNTLBWays / kSectors;
    static constexpr unsigned kSectorSlots = kSectored * kSectors;
    static constexpr unsigned kMaxSize = chisel::log2ceil(boom_cfg::kRowBits / 8);
    static constexpr bool kSpecial = boom_cfg::kPmpGranularity < (1u << kPgIdxBits);
    enum State { s_ready, s_request, s_wait, s_wait_invalidate };
    struct Phys { bool pr{}, pw{}, amo{}, eff{}, c{}; };
    struct EntryData {
      uint32_t ppn{};
      bool u{}, g{}, ae{}, sw{}, sx{}, sr{};
      Phys phys{};
    };
    struct Page {
      uint32_t tag{};
      unsigned level{};
      EntryData data{};
    };
    State state{};
    uint32_t r_refill_tag{};
    unsigned r_superpage_repl_addr{}, r_sectored_repl_addr{}, r_sectored_hit_addr{};
    bool r_sectored_hit{};
    unsigned sectored_plru{}, superpage_plru{};
    boom_cfg::uint_for_t<kSectorSlots> sector_valid{};
    boom_cfg::uint_for_t<kSuperpages> superpage_valid{};
    bool special_valid{};
    llmcpp::DArr<uint32_t, kSectored> sector_tags;
    llmcpp::DArr<EntryData, kSectorSlots> sectored_entries;
    llmcpp::DArr<Page, kSuperpages> superpage_entries;
    Page special_entry;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    uint32_t vpn{};
    unsigned sector_hits{}, superpage_hits{}, sector_ways{};
    bool vm_enabled{}, tlb_miss{}, multipleHits{};
    Q::Phys phys{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // NBDTLB with transparent EntryData barriers and PMPChecker_s3. ph_state
    // exposes the PTW handshake; ph_0 translates; ph_next refills and fences.
    // tlb.scala:74 Entry.hit / Entry.ppn share the ignored lower VPN levels.
    LLMCPP_HELPER uint32_t page_mask(unsigned level, bool superpageOnly) {
      const unsigned last = boom_cfg::kPgLevels - 1;
      const unsigned used = superpageOnly ? (level < last ? level : last - 1) : (level < last ? level : last);
      return chisel::low_mask((last - used) * Q::kPgLevelBits);
    }

    // PMP.scala:58-114 PMP match, alignment and first-match priority.
    template<class Inputs>
    LLMCPP_HELPER unsigned pmp_permissions(const Inputs& in, uint32_t addr, bool machine) {
      struct PMP { uint32_t addr, mask; unsigned mode; bool locked; unsigned rw; };
      const PMP pmps[boom_cfg::kNPMPs] = {
        {in.io_ptw_pmp_0_addr, in.io_ptw_pmp_0_mask,
         in.io_ptw_pmp_0_cfg_a, in.io_ptw_pmp_0_cfg_l != 0,
         in.io_ptw_pmp_0_cfg_r | (2u * in.io_ptw_pmp_0_cfg_w)},
        {in.io_ptw_pmp_1_addr, in.io_ptw_pmp_1_mask,
         in.io_ptw_pmp_1_cfg_a, in.io_ptw_pmp_1_cfg_l != 0,
         in.io_ptw_pmp_1_cfg_r | (2u * in.io_ptw_pmp_1_cfg_w)},
        {in.io_ptw_pmp_2_addr, in.io_ptw_pmp_2_mask,
         in.io_ptw_pmp_2_cfg_a, in.io_ptw_pmp_2_cfg_l != 0,
         in.io_ptw_pmp_2_cfg_r | (2u * in.io_ptw_pmp_2_cfg_w)},
        {in.io_ptw_pmp_3_addr, in.io_ptw_pmp_3_mask,
         in.io_ptw_pmp_3_cfg_a, in.io_ptw_pmp_3_cfg_l != 0,
         in.io_ptw_pmp_3_cfg_r | (2u * in.io_ptw_pmp_3_cfg_w)},
        {in.io_ptw_pmp_4_addr, in.io_ptw_pmp_4_mask,
         in.io_ptw_pmp_4_cfg_a, in.io_ptw_pmp_4_cfg_l != 0,
         in.io_ptw_pmp_4_cfg_r | (2u * in.io_ptw_pmp_4_cfg_w)},
        {in.io_ptw_pmp_5_addr, in.io_ptw_pmp_5_mask,
         in.io_ptw_pmp_5_cfg_a, in.io_ptw_pmp_5_cfg_l != 0,
         in.io_ptw_pmp_5_cfg_r | (2u * in.io_ptw_pmp_5_cfg_w)},
        {in.io_ptw_pmp_6_addr, in.io_ptw_pmp_6_mask,
         in.io_ptw_pmp_6_cfg_a, in.io_ptw_pmp_6_cfg_l != 0,
         in.io_ptw_pmp_6_cfg_r | (2u * in.io_ptw_pmp_6_cfg_w)},
        {in.io_ptw_pmp_7_addr, in.io_ptw_pmp_7_mask,
         in.io_ptw_pmp_7_cfg_a, in.io_ptw_pmp_7_cfg_l != 0,
         in.io_ptw_pmp_7_cfg_r | (2u * in.io_ptw_pmp_7_cfg_w)},
      };
      constexpr unsigned rw = 3;
      constexpr unsigned access_mask = chisel::low_mask(Q::kMaxSize);
      constexpr unsigned gran_mask = boom_cfg::kPmpGranularity - 1;
      const unsigned size_mask = chisel::low_mask(in.io_req_0_bits_size);
      uint32_t lower = 0;
      for (const auto& pmp : pmps) {
        const uint32_t upper = (pmp.addr << 2) & ~gran_mask;
        bool hit = false, aligned = true;
        if (pmp.mode >= 2) {
          hit = ((addr ^ upper) & ~(pmp.mask | size_mask)) == 0;
          aligned = (size_mask & ~pmp.mask) == 0;
        } else if (pmp.mode == 1) {
          hit = (addr | size_mask) >= lower && addr < upper;
          const bool straddles_lower = (addr >> Q::kMaxSize) == (lower >> Q::kMaxSize) &&
              (lower & access_mask & ~addr) != 0;
          const bool straddles_upper = (addr >> Q::kMaxSize) == (upper >> Q::kMaxSize) &&
              (upper & access_mask & (addr | size_mask)) != 0;
          aligned = !straddles_lower && !straddles_upper;
        }
        if (hit) return !aligned ? 0 : machine && !pmp.locked ? rw : pmp.rw;
        lower = upper;
      }
      return machine || boom_cfg::kNPMPs == 0 ? rw : 0;
    }

    // tlb.scala:148-172 Physical Memory Attributes of this tile's managers.
    // The elaborated regions are page-granular; PMP additionally sees the offset.
    LLMCPP_HELPER Q::Phys physical_attrs(const In_0& in, uint64_t ppn, unsigned priv) {
      const bool debug_page = ppn == 0;
      const bool boot_rom = ppn >= 0x10 && ppn <= 0x1f;
      const bool clint = ppn >= 0x2000 && ppn <= 0x200f;
      const bool scratch = ppn >= 0x8000 && ppn <= 0x800f;
      const bool plic = ppn >= 0xc000 && ppn <= 0xffff;
      const bool dram = ppn >= 0x80000 && ppn <= 0x8ffff;
      const bool effects = ppn <= 1 || ppn == 0x100 || clint || ppn == 0x2010 || plic || ppn == 0x110 || ppn == 0x10020;
      const bool legal = effects || ppn == 3 || boot_rom || ppn == 0x110 || scratch || dram;
      const bool cacheable = scratch || dram;
      const bool writable = legal && !boot_rom;
      if (!legal || (debug_page && !chisel::bit(priv, 2))) return {false, false, writable, effects, cacheable};
      const uint32_t addr = (ppn << Q::kPgIdxBits) | (in.io_req_0_bits_vaddr & chisel::low_mask(Q::kPgIdxBits));
      const unsigned rw = pmp_permissions(in, addr, (priv & 3) > 1);
      return {chisel::bit(rw, 0), writable && chisel::bit(rw, 1), writable, effects, cacheable};
    }

    // tlb.scala:174-179 Sector, superpage and special entry hit masks.
    LLMCPP_HELPER unsigned lookup(const Q& q, Tmp& t, unsigned sector) {
      unsigned hits = 0;
      for (unsigned pending = q.sector_valid; pending;) {
        const unsigned way = chisel::lowest_set(pending) / Q::kSectors;
        pending &= ~(chisel::low_mask(Q::kSectors) << (way * Q::kSectors));
        t.sector_ways |= chisel::onehot(way);
        if ((q.sector_tags[way] ^ t.vpn) >> chisel::log2ceil(Q::kSectors)) continue;
        t.sector_hits |= chisel::onehot(way);
        if (chisel::bit(q.sector_valid, way * Q::kSectors + sector)) hits |= chisel::onehot(way);
      }
      chisel::for_each_set_at<__LINE__>(q.superpage_valid, [&](unsigned way) {
        const auto& page = q.superpage_entries[way];
        if (((page.tag ^ t.vpn) & ~page_mask(page.level, true)) == 0)
          t.superpage_hits |= chisel::onehot(way);
      });
      hits |= t.superpage_hits << Q::kSectored;
      if (Q::kSpecial && q.special_valid &&
          ((q.special_entry.tag ^ t.vpn) & ~page_mask(q.special_entry.level, false)) == 0)
        hits |= chisel::onehot(Q::kSectored + Q::kSuperpages);
      return hits;
    }

    // tlb.scala:185-220 PTW refill payload, with PTE leaf and accessed/dirty checks.
    LLMCPP_HELPER void refill_data(const In& in, Q::EntryData& data, const Q::Phys& phys) {
      const bool leaf = in.io_ptw_resp_bits_pte_v && in.io_ptw_resp_bits_pte_a &&
          (in.io_ptw_resp_bits_pte_r || (in.io_ptw_resp_bits_pte_x && !in.io_ptw_resp_bits_pte_w));
      data.ppn = in.io_ptw_resp_bits_pte_ppn & chisel::low_mask(Q::kPPNBits);
      data.u = in.io_ptw_resp_bits_pte_u;
      data.g = in.io_ptw_resp_bits_pte_g;
      data.ae = in.io_ptw_resp_bits_ae_final;
      data.sr = leaf && in.io_ptw_resp_bits_pte_r;
      data.sw = leaf && in.io_ptw_resp_bits_pte_w && in.io_ptw_resp_bits_pte_d;
      data.sx = leaf && in.io_ptw_resp_bits_pte_x;
      data.phys = phys;
    }

    // tlb.scala:249-278 MemoryOpCategories and per-hit access exceptions.
    enum MemCmd { M_XRD = 0, M_XWR = 1, M_XA_SWAP = 4, M_XLR = 6, M_XSC = 7,
                  M_XA_ADD = 8, M_XA_XOR = 9, M_XA_OR = 10, M_XA_AND = 11,
                  M_XA_MIN = 12, M_XA_MAXU = 15, M_XRD_T = 16, M_XWR_T = 17,
                  M_FLUSH_ALL = 21 };
    struct Access { bool read, write, write_perms, lrsc, amo, misaligned; };
    LLMCPP_HELPER Access decode_access(const In_0& in) {
      const unsigned cmd = in.io_req_0_bits_cmd;
      const bool amo = cmd == M_XA_SWAP || (cmd >= M_XA_ADD && cmd <= M_XA_MAXU);
      const bool read = cmd == M_XRD || cmd == M_XRD_T || cmd == M_XLR || cmd == M_XSC || amo;
      const bool write = cmd == M_XWR || cmd == M_XWR_T || cmd == M_XSC || amo;
      return {read, write, write || (boom_cfg::kHaveCFlush && cmd == M_FLUSH_ALL),
          boom_cfg::kUseAtomics && (cmd == M_XLR || cmd == M_XSC), boom_cfg::kUseAtomics && amo,
          (in.io_req_0_bits_vaddr & chisel::low_mask(in.io_req_0_bits_size)) != 0};
    }
    LLMCPP_HELPER void access_faults(const Access& cmd, const Q::Phys& phys, bool ae, bool ae_valid, Out_0& out) {
      const bool fault = (cmd.misaligned && phys.eff) ||
          (cmd.lrsc && (!phys.c || boom_cfg::kUseAtomicsOnlyForIO));
      out.io_resp_0_ae_ld |= ae_valid && cmd.read && (fault || ae || !phys.pr);
      out.io_resp_0_ae_st |= ae_valid && ((cmd.write_perms && (fault || ae || !phys.pw)) ||
          (cmd.amo && !(phys.amo || phys.c)));
      out.io_resp_0_ma_ld |= cmd.read && cmd.misaligned && !phys.eff;
      out.io_resp_0_ma_st |= cmd.write && cmd.misaligned && !phys.eff;
      out.io_resp_0_cacheable |= phys.c;
    }

    // tlb.scala:291-300 and :366 Tree PLRU and lowest-invalid replacement.
    template<unsigned Ways>
    LLMCPP_HELPER unsigned plru_access(unsigned tree, unsigned way) {
      unsigned node = Ways - 1;
      for (unsigned span = Ways / 2; span; span >>= 1) {
        const bool right = (way & span) != 0;
        node -= 1;
        if (right) tree &= ~chisel::onehot(node);
        else tree |= chisel::onehot(node);
        if (!right) node -= span - 1;
      }
      return tree;
    }
    template<unsigned Ways>
    LLMCPP_HELPER unsigned replacementEntry(unsigned valid, unsigned tree) {
      if (valid != chisel::low_mask(Ways)) return chisel::PriorityEncoder<Ways>(~valid);
      unsigned node = Ways - 1, way = 0;
      for (unsigned span = Ways / 2; span; span >>= 1) {
        if (chisel::bit(tree, --node)) {
          way |= span;
        } else {
          node -= span - 1;
        }
      }
      return way;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 3 outputs:
    //   io_miss_rdy io_ptw_req_bits_bits_addr io_ptw_req_valid
    out.io_miss_rdy = q.state == Q::s_ready;
    out.io_ptw_req_valid = q.state == Q::s_request;
    out.io_ptw_req_bits_bits_addr = q.r_refill_tag;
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
    const uint64_t vaddr = in.io_req_0_bits_vaddr;
    const uint64_t extended_vpn = vaddr >> Q::kPgIdxBits;
    t.vpn = extended_vpn & chisel::low_mask(Q::kVPNBits);
    const unsigned sector = t.vpn & (Q::kSectors - 1);
    const unsigned priv = in.io_ptw_status_dprv;
    t.vm_enabled = boom_cfg::kUseVM && chisel::bit(in.io_ptw_ptbr_mode, 3) &&
        priv <= 1 && !in.io_req_0_bits_passthrough;
    const unsigned va_sign = extended_vpn >> (Q::kVPNBits - 1);
    const bool bad_va = t.vm_enabled && va_sign != 0 && va_sign != 3;
    const unsigned hits = t.vm_enabled ? lookup(q, t, sector) : 0;
    t.tlb_miss = t.vm_enabled && !bad_va && !hits;
    t.multipleHits = (hits & (hits - 1)) != 0;
    const bool do_refill = boom_cfg::kUseVM && in.io_ptw_resp_valid;
    const unsigned special_index = Q::kSectored + Q::kSuperpages;
    const bool special_hit = chisel::bit(hits, special_index);
    uint32_t special_ppn = 0;
    if (special_hit)
      special_ppn = q.special_entry.data.ppn | (t.vpn & page_mask(q.special_entry.level, false));
    if (do_refill || !t.vm_enabled || special_hit) {
      const uint64_t mpu_ppn = do_refill ? in.io_ptw_resp_bits_pte_ppn & chisel::low_mask(Q::kPPNBits) :
          t.vm_enabled ? special_ppn : extended_vpn;
      const unsigned mpu_priv = do_refill || in.io_req_0_bits_passthrough ? 1 :
          priv | (in.io_ptw_status_debug ? 4 : 0);
      t.phys = physical_attrs(in, mpu_ppn, mpu_priv);
    }

    // tlb.scala:314-331 Mux1H translation and reduction across matching permissions.
    const auto cmd = decode_access(in);
    out.io_ptw_req_bits_valid = !in.io_kill;
    out.io_resp_0_miss = do_refill || t.tlb_miss || t.multipleHits;
    out.io_resp_0_pf_ld = bad_va && cmd.read;
    out.io_resp_0_pf_st = bad_va && cmd.write_perms;
    out.io_resp_0_ae_ld = out.io_resp_0_ae_st = false;
    out.io_resp_0_ma_ld = out.io_resp_0_ma_st = false;
    out.io_resp_0_cacheable = false;
    uint32_t ppn = 0;
    if (!t.vm_enabled) {
      ppn = t.vpn;
      access_faults(cmd, t.phys, false, true, out);
    }
    chisel::for_each_set_at<__LINE__>(hits, [&](unsigned way) {
      const bool special = way == special_index;
      const bool sectored = way < Q::kSectored;
      const auto& entry = sectored ? q.sectored_entries[way * Q::kSectors + sector] :
          special ? q.special_entry.data : q.superpage_entries[way - Q::kSectored].data;
      ppn |= sectored ? entry.ppn : special ? special_ppn :
          entry.ppn | (t.vpn & page_mask(q.superpage_entries[way - Q::kSectored].level, true));
      const bool priv_rw_ok = entry.u ? priv == 0 || in.io_ptw_status_sum : priv == 1;
      out.io_resp_0_pf_ld |= cmd.read && !entry.ae &&
          !(priv_rw_ok && (entry.sr || (entry.sx && in.io_ptw_status_mxr)));
      out.io_resp_0_pf_st |= cmd.write_perms && !entry.ae && !(priv_rw_ok && entry.sw);
      access_faults(cmd, special ? t.phys : entry.phys, entry.ae, !special || !do_refill, out);
    });
    out.io_resp_0_paddr = ((ppn & chisel::low_mask(Q::kPPNBits)) << Q::kPgIdxBits) |
        (vaddr & chisel::low_mask(Q::kPgIdxBits));
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // tlb.scala:291-300 Requests touch each replacement tree independently.
    if (in.reset) {
      d.sectored_plru = 0;
      d.superpage_plru = 0;
    } else if (in.io_req_0_valid && t.vm_enabled) {
      if (t.sector_hits) d.sectored_plru = plru_access<Q::kSectored>(q.sectored_plru,
          chisel::OHToUInt<Q::kSectored>(t.sector_hits));
      if (t.superpage_hits) d.superpage_plru = plru_access<Q::kSuperpages>(q.superpage_plru,
          chisel::OHToUInt<Q::kSuperpages>(t.superpage_hits));
    }

    // tlb.scala:319-344 Miss arbitration and PTW state machine.
    if (q.state == Q::s_ready && in.io_req_0_valid && t.tlb_miss) {
      d.state = Q::s_request;
      d.r_refill_tag = t.vpn;
      d.r_superpage_repl_addr = replacementEntry<Q::kSuperpages>(q.superpage_valid, q.superpage_plru);
      d.r_sectored_repl_addr = replacementEntry<Q::kSectored>(t.sector_ways, q.sectored_plru);
      d.r_sectored_hit_addr = chisel::OHToUInt<Q::kSectored>(t.sector_hits);
      d.r_sectored_hit = t.sector_hits != 0;
    }
    if (q.state == Q::s_request) {
      if (in.io_kill) d.state = Q::s_ready;
      else if (in.io_ptw_req_ready) d.state = in.io_sfence_valid ? Q::s_wait_invalidate : Q::s_wait;
      else if (in.io_sfence_valid) d.state = Q::s_ready;
    } else if (q.state == Q::s_wait && in.io_sfence_valid) {
      d.state = Q::s_wait_invalidate;
    }
    if (in.io_ptw_resp_valid || in.reset) d.state = Q::s_ready;

    unsigned sector_valid = q.sector_valid, superpage_valid = q.superpage_valid;
    bool special_valid = q.special_valid;
    if (in.io_ptw_resp_valid) {
      const unsigned level = in.io_ptw_resp_bits_level;
      if (Q::kSpecial && !in.io_ptw_resp_bits_homogeneous) {
        d.special_entry.tag = q.r_refill_tag;
        d.special_entry.level = level;
        refill_data(in, d.special_entry.data, t.phys);
        special_valid = true;
      } else if (level < boom_cfg::kPgLevels - 1) {
        const unsigned way = q.r_superpage_repl_addr;
        auto& page = d.superpage_entries.at(way);
        page.tag = q.r_refill_tag;
        page.level = level;
        refill_data(in, page.data, t.phys);
        superpage_valid |= chisel::onehot(way);
      } else {
        const unsigned way = q.r_sectored_hit ? q.r_sectored_hit_addr : q.r_sectored_repl_addr;
        const unsigned slot = way * Q::kSectors + (q.r_refill_tag & (Q::kSectors - 1));
        if (!q.r_sectored_hit) sector_valid &= ~(chisel::low_mask(Q::kSectors) << (way * Q::kSectors));
        d.sector_tags.at(way) = q.r_refill_tag;
        refill_data(in, d.sectored_entries.at(slot), t.phys);
        sector_valid |= chisel::onehot(slot);
      }
    }

    // tlb.scala:346-362 SFENCE tests the old tags, valid bits and global flags.
    // Fragmented-superpage is tied low in the elaborated EntryData payload.
    if (in.reset || t.multipleHits || (in.io_sfence_valid && !in.io_sfence_bits_rs1 && !in.io_sfence_bits_rs2)) {
      sector_valid = superpage_valid = 0;
      special_valid = false;
    } else if (in.io_sfence_valid && in.io_sfence_bits_rs1) {
      for (unsigned way = 0; way < Q::kSectored; ++way) {
        if (((q.sector_tags[way] ^ t.vpn) >> chisel::log2ceil(Q::kSectors)) == 0)
          sector_valid &= ~chisel::onehot(way * Q::kSectors + (t.vpn & (Q::kSectors - 1)));
      }
      chisel::for_each_set_at<__LINE__>(q.superpage_valid, [&](unsigned way) {
        const auto& page = q.superpage_entries[way];
        if (((page.tag ^ t.vpn) & ~page_mask(page.level, true)) == 0)
          superpage_valid &= ~chisel::onehot(way);
      });
      if (q.special_valid && ((q.special_entry.tag ^ t.vpn) & ~page_mask(q.special_entry.level, false)) == 0)
        special_valid = false;
    } else if (in.io_sfence_valid) {
      chisel::for_each_set_at<__LINE__>(sector_valid, [&](unsigned slot) {
        if (!q.sectored_entries[slot].g) sector_valid &= ~chisel::onehot(slot);
      });
      chisel::for_each_set_at<__LINE__>(superpage_valid, [&](unsigned way) {
        if (!q.superpage_entries[way].data.g) superpage_valid &= ~chisel::onehot(way);
      });
      special_valid &= q.special_entry.data.g;
    }
    d.sector_valid = sector_valid;
    d.superpage_valid = superpage_valid;
    d.special_valid = special_valid;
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
