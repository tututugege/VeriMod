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
      static constexpr int kVpnBits = boom_cfg::kPgLevels * kPgLevelBits;
      static constexpr int kPpnBits = 20;
      static constexpr int kNSectors = 4;
      static constexpr int kSectorBits = chisel::log2ceil(kNSectors);
      static constexpr int kNumSectoredEntries = boom_cfg::kNTLBWays / kNSectors;
      static constexpr int kNumSuperpageEntries = 4;
      static constexpr bool kPageGranularityPMPs = boom_cfg::kPmpGranularity >= (1 << kPgIdxBits);
      static constexpr bool kHasSpecialEntry = !kPageGranularityPMPs;
      static constexpr int kNumOrdinaryEntries = kNumSectoredEntries + kNumSuperpageEntries;
      static constexpr int kSpecialIdx = kNumOrdinaryEntries;
      static constexpr int kBypassIdx = kNumOrdinaryEntries + (kHasSpecialEntry ? 1 : 0);
      static constexpr uint8_t kSReady = 0, kSRequest = 1, kSWait = 2, kSWaitInvalidate = 3;

      // tlb.scala:31 EntryData (px and fragmented_superpage omitted: px reaches no output, fragmented_superpage is constant 0)
      struct EntryData {
        uint32_t ppn{};
        bool u{}, g{}, ae{}, sw{}, sx{}, sr{}, pw{}, pr{}, pal{}, paa{}, eff{}, c{};
      };
      struct SuperpageEntry {
        uint32_t tag{};
        uint8_t level{};
        EntryData data{};
      };

      // tlb.scala:116-127 TLB storage (valid bits packed as bitmasks; arrays via DArr)
      boom_cfg::uint_for_t<kNumSectoredEntries * kNSectors> sectored_valid{};
      llmcpp::DArr<uint32_t, kNumSectoredEntries> sectored_tag{};
      llmcpp::DArr<EntryData, kNumSectoredEntries * kNSectors> sectored_data{};

      boom_cfg::uint_for_t<kNumSuperpageEntries> superpage_valid{};
      llmcpp::DArr<SuperpageEntry, kNumSuperpageEntries> superpage_entries{};

      bool special_valid{};
      uint8_t special_level{};
      uint32_t special_tag{};
      EntryData special_data{};

      // tlb.scala:123-129 Miss FSM & refill metadata
      uint8_t state{};
      uint32_t r_refill_tag{};
      uint8_t r_superpage_repl_addr{};
      uint8_t r_sectored_repl_addr{};
      uint8_t r_sectored_hit_addr{};
      bool r_sectored_hit{};

      // tlb.scala:290-291 PseudoLRU replacement state (state_reg, state_reg_1)
      uint8_t sectored_plru_state{};
      uint8_t superpage_plru_state{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint32_t vpn{};
      uint8_t sector_hits{};
      uint8_t superpage_hits{};
      bool special_hit_novm{};
      bool vm_enabled{};
      bool tlb_miss{};
      bool multiple_hits{};
      bool refill_c{}, refill_pr{}, refill_pw{}, refill_pal{}, refill_paa{}, refill_eff{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models boom.v3.lsu.NBDTLB (tlb.scala) and freechips.rocketchip.rocket.PMPChecker_s3 (PMP.scala).
    // ph_state: FSM ready/PTW request outputs from Q.
    // ph_0: TLB lookup (sectored, superpage, special), PMA+PMP check (on bypass/special/refill), and TLBResp outputs.
    // ph_next: PTW refill, miss capture, FSM transitions, PLRU updates, and sfence/multipleHits/reset invalidation.

    struct PmaResult {
      bool legal{}, w_amo{}, c{}, eff{};
    };

    // tlb.scala:155-167 Physical memory attribute map (Chipyard MediumBoomV3Config TileLink manager regions)
    LLMCPP_HELPER PmaResult check_pma(uint32_t ppn) {
      if ((ppn >> 16) == 0x8u) return {true, true, true, false};                    // DRAM 0x80000000..0x8fffffff
      if (ppn >= 0x100000u) return {false, false, false, false};                    // Outside 32-bit physical space
      if (ppn >= 0x0c000u && ppn <= 0x0ffffu) return {true, true, false, true};     // PLIC 0x0c000000..0x0fffffff
      if (ppn >= 0x08000u && ppn <= 0x0800fu) return {true, true, true, false};     // Scratchpad/L2 0x08000000..0x0800ffff
      if (ppn >= 0x02000u && ppn <= 0x02010u) return {true, true, false, true};     // CLINT 0x02000000..0x02010fff
      if (ppn >= 0x00010u && ppn <= 0x0001fu) return {true, false, false, false};   // BootROM 0x00010000..0x0001ffff
      if (ppn == 0x00000u || ppn == 0x00001u || ppn == 0x00100u ||
          ppn == 0x00110u || ppn == 0x10020u) return {true, true, false, true};     // Debug / Error / Test / UART
      if (ppn == 0x00003u) return {true, true, false, false};                       // Zero / BootAddrReg region
      return {false, false, false, false};
    }

    // PMP.scala:111-162 Single PMP entry match and alignment check (lgMaxSize = 3, pmpGranularity = 4)
    LLMCPP_HELPER bool pmp_step(uint8_t cfg_a, bool cfg_l, bool cfg_r, bool cfg_w,
                                uint32_t pmp_addr, uint32_t pmp_mask, uint32_t prev_addr,
                                uint32_t addr, uint32_t lsb_mask, bool default_allow,
                                bool& out_r, bool& out_w) {
      if (cfg_a == 0u) return false;
      const uint32_t addr_hi = addr >> 3;
      const uint32_t addr_lo = addr & 7u;
      const uint32_t cur_hi = pmp_addr >> 1;
      const uint32_t cur_lo = (pmp_addr & 1u) << 2;
      bool aligned = false;
      if (cfg_a & 2u) {  // NA4 / NAPOT
        const uint32_t mask_hi = pmp_mask >> 3;
        const uint32_t mask_lo = pmp_mask & 7u;
        const bool msb_match = (((addr_hi ^ cur_hi) & ~mask_hi) == 0u);
        const bool lsb_match = (((addr_lo ^ cur_lo) & ~(mask_lo | lsb_mask)) == 0u);
        if (!(msb_match && lsb_match)) return false;
        aligned = ((lsb_mask & ~mask_lo) == 0u);
      } else {           // TOR
        const uint32_t prev_hi = prev_addr >> 1;
        const uint32_t prev_lo = (prev_addr & 1u) << 2;
        const bool below_lower = (addr_hi < prev_hi) || ((addr_hi == prev_hi) && ((addr_lo | lsb_mask) < prev_lo));
        const bool below_upper = (addr_hi < cur_hi) || ((addr_hi == cur_hi) && (addr_lo < cur_lo));
        if (!(!below_lower && below_upper)) return false;
        const bool straddles_lo = (addr_hi == prev_hi) && ((prev_addr & 1u) != 0u) && ((addr_lo & 4u) == 0u);
        const bool straddles_hi = (addr_hi == cur_hi) && ((pmp_addr & 1u) != 0u) && (((addr_lo | lsb_mask) & 4u) != 0u);
        aligned = !(straddles_lo || straddles_hi);
      }
      const bool ignore = default_allow && !cfg_l;
      out_r = aligned && (cfg_r || ignore);
      out_w = aligned && (cfg_w || ignore);
      return true;
    }

    // PMP.scala:126-164 PMPChecker_s3 over all kNPMPs=8 entries (pmp[0] highest priority)
    template <class InT>
    LLMCPP_HELPER void check_pmp(const InT& in, uint32_t addr, uint8_t size, uint8_t prv,
                                 bool& out_r, bool& out_w) {
      const bool default_allow = (prv > 1u);
      const uint32_t lsb_mask = ((1u << size) - 1u) & 7u;
      if (pmp_step(in.io_ptw_pmp_0_cfg_a, in.io_ptw_pmp_0_cfg_l, in.io_ptw_pmp_0_cfg_r, in.io_ptw_pmp_0_cfg_w,
                   in.io_ptw_pmp_0_addr, in.io_ptw_pmp_0_mask, 0u, addr, lsb_mask, default_allow, out_r, out_w)) return;
      if (pmp_step(in.io_ptw_pmp_1_cfg_a, in.io_ptw_pmp_1_cfg_l, in.io_ptw_pmp_1_cfg_r, in.io_ptw_pmp_1_cfg_w,
                   in.io_ptw_pmp_1_addr, in.io_ptw_pmp_1_mask, in.io_ptw_pmp_0_addr, addr, lsb_mask, default_allow, out_r, out_w)) return;
      if (pmp_step(in.io_ptw_pmp_2_cfg_a, in.io_ptw_pmp_2_cfg_l, in.io_ptw_pmp_2_cfg_r, in.io_ptw_pmp_2_cfg_w,
                   in.io_ptw_pmp_2_addr, in.io_ptw_pmp_2_mask, in.io_ptw_pmp_1_addr, addr, lsb_mask, default_allow, out_r, out_w)) return;
      if (pmp_step(in.io_ptw_pmp_3_cfg_a, in.io_ptw_pmp_3_cfg_l, in.io_ptw_pmp_3_cfg_r, in.io_ptw_pmp_3_cfg_w,
                   in.io_ptw_pmp_3_addr, in.io_ptw_pmp_3_mask, in.io_ptw_pmp_2_addr, addr, lsb_mask, default_allow, out_r, out_w)) return;
      if (pmp_step(in.io_ptw_pmp_4_cfg_a, in.io_ptw_pmp_4_cfg_l, in.io_ptw_pmp_4_cfg_r, in.io_ptw_pmp_4_cfg_w,
                   in.io_ptw_pmp_4_addr, in.io_ptw_pmp_4_mask, in.io_ptw_pmp_3_addr, addr, lsb_mask, default_allow, out_r, out_w)) return;
      if (pmp_step(in.io_ptw_pmp_5_cfg_a, in.io_ptw_pmp_5_cfg_l, in.io_ptw_pmp_5_cfg_r, in.io_ptw_pmp_5_cfg_w,
                   in.io_ptw_pmp_5_addr, in.io_ptw_pmp_5_mask, in.io_ptw_pmp_4_addr, addr, lsb_mask, default_allow, out_r, out_w)) return;
      if (pmp_step(in.io_ptw_pmp_6_cfg_a, in.io_ptw_pmp_6_cfg_l, in.io_ptw_pmp_6_cfg_r, in.io_ptw_pmp_6_cfg_w,
                   in.io_ptw_pmp_6_addr, in.io_ptw_pmp_6_mask, in.io_ptw_pmp_5_addr, addr, lsb_mask, default_allow, out_r, out_w)) return;
      if (pmp_step(in.io_ptw_pmp_7_cfg_a, in.io_ptw_pmp_7_cfg_l, in.io_ptw_pmp_7_cfg_r, in.io_ptw_pmp_7_cfg_w,
                   in.io_ptw_pmp_7_addr, in.io_ptw_pmp_7_mask, in.io_ptw_pmp_6_addr, addr, lsb_mask, default_allow, out_r, out_w)) return;
      out_r = default_allow;
      out_w = default_allow;
    }

    // tlb.scala:62-73 Superpage / special entry VPN tag match (Sv39: 3 levels of 9 bits)
    LLMCPP_HELPER bool superpage_match(uint32_t tag, uint8_t level, bool superpage_only, uint32_t vpn) {
      if ((tag >> 18) != (vpn >> 18)) return false;
      if ((level >= 1u) && (((tag >> 9) & 0x1FFu) != ((vpn >> 9) & 0x1FFu))) return false;
      if (!superpage_only && (level >= 2u) && ((tag & 0x1FFu) != (vpn & 0x1FFu))) return false;
      return true;
    }

    // tlb.scala:74-84 Superpage / special entry PPN assembly (bitwise OR of ignored VPN bits with stored PPN)
    LLMCPP_HELPER uint32_t superpage_ppn(uint32_t data_ppn, uint8_t level, bool superpage_only, uint32_t vpn) {
      const uint32_t hi = data_ppn & 0xC0000u;
      const uint32_t mid = ((level < 1u ? vpn : 0u) | data_ppn) & 0x3FE00u;
      const uint32_t lo = ((superpage_only || level < 2u ? vpn : 0u) | data_ppn) & 0x001FFu;
      return hi | mid | lo;
    }

    // tlb.scala:291,363 PseudoLRU(4) victim selection & access update
    LLMCPP_HELPER uint8_t plru4_way(uint8_t s) {
      const uint8_t root = (s >> 2) & 1u;
      const uint8_t child = root ? ((s >> 1) & 1u) : (s & 1u);
      return uint8_t((root << 1) | child);
    }
    LLMCPP_HELPER uint8_t plru4_access(uint8_t s, unsigned way) {
      const bool set_left_older = ((way >> 1) & 1u) == 0u;
      const uint8_t inv_lo = uint8_t((way & 1u) ^ 1u);
      const uint8_t b2 = set_left_older ? 1u : 0u;
      const uint8_t b1 = set_left_older ? ((s >> 1) & 1u) : inv_lo;
      const uint8_t b0 = set_left_older ? inv_lo : (s & 1u);
      return uint8_t((b2 << 2) | (b1 << 1) | b0);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 3 outputs:
    //   io_miss_rdy io_ptw_req_bits_bits_addr io_ptw_req_valid
    // tlb.scala:303,322,324
    out.io_miss_rdy = (q.state == Q::kSReady);
    out.io_ptw_req_valid = (q.state == Q::kSRequest);
    out.io_ptw_req_bits_bits_addr = q.r_refill_tag;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 10 outputs:
    //   io_ptw_req_bits_valid io_resp_0_ae_ld io_resp_0_ae_st io_resp_0_cacheable io_resp_0_ma_ld io_resp_0_ma_st
    //   io_resp_0_miss io_resp_0_paddr io_resp_0_pf_ld io_resp_0_pf_st
    // tlb.scala:131-141 Privilege, VM enable, VPN, and refill flag
    const uint8_t priv = in.io_ptw_status_dprv;
    const bool priv_s = (priv & 1u) != 0u;
    const bool priv_uses_vm = (priv <= 1u);
    const bool vm_enabled = boom_cfg::kUseVM && chisel::bit(in.io_ptw_ptbr_mode, 3) &&
                            priv_uses_vm && !in.io_req_0_bits_passthrough;
    const uint64_t vaddr = in.io_req_0_bits_vaddr;
    const uint32_t vpn = uint32_t((vaddr >> Q::kPgIdxBits) & chisel::low_mask(Q::kVpnBits));
    const uint32_t sidx = vpn & (Q::kNSectors - 1u);
    const bool do_refill = boom_cfg::kUseVM && in.io_ptw_resp_valid;

    // tlb.scala:160-164 Sectored, superpage, and special entry matching
    uint8_t sector_hits = 0u;
    uint8_t real_hits = 0u;
    for (int i = 0; i < Q::kNumSectoredEntries; ++i) {
      const uint8_t vmask = uint8_t((q.sectored_valid >> (i * Q::kNSectors)) & ((1u << Q::kNSectors) - 1u));
      if (vmask && (((q.sectored_tag[i] ^ vpn) >> Q::kSectorBits) == 0u)) {
        sector_hits |= uint8_t(1u << i);
        if (vm_enabled && chisel::bit(vmask, sidx)) real_hits |= uint8_t(1u << i);
      }
    }
    uint8_t superpage_hits = 0u;
    chisel::for_each_set(q.superpage_valid, [&](unsigned i) {
      const auto& e = q.superpage_entries[i];
      if (superpage_match(e.tag, e.level, true, vpn)) {
        superpage_hits |= uint8_t(1u << i);
        if (vm_enabled) real_hits |= uint8_t(1u << (Q::kNumSectoredEntries + i));
      }
    });
    const bool special_hit_novm = Q::kHasSpecialEntry && q.special_valid &&
                                  superpage_match(q.special_tag, q.special_level, false, vpn);
    if (vm_enabled && special_hit_novm) real_hits |= uint8_t(1u << Q::kSpecialIdx);

    const uint8_t hits = uint8_t(real_hits | (vm_enabled ? 0u : (1u << Q::kBypassIdx)));

    // tlb.scala:255-270 Virtual address check, misalignment, and memory op decoding
    const bool bad_va = vm_enabled && (chisel::bit(vaddr, 39) != chisel::bit(vaddr, 38));
    const bool misaligned = ((uint32_t(vaddr) & ((1u << in.io_req_0_bits_size) - 1u)) != 0u);
    const uint8_t cmd = in.io_req_0_bits_cmd;
    const bool cmd_lrsc = boom_cfg::kUseAtomics && (cmd == 6u || cmd == 7u);
    const bool cmd_amo_logical = boom_cfg::kUseAtomics && (cmd == 4u || (cmd >= 9u && cmd <= 11u));
    const bool cmd_amo_arith = boom_cfg::kUseAtomics && (cmd == 8u || (cmd >= 12u && cmd <= 15u));
    const bool cmd_amo = cmd_amo_logical || cmd_amo_arith;
    const bool cmd_read = (cmd == 0u || cmd == 16u || cmd == 6u || cmd == 7u || cmd_amo);
    const bool cmd_write = (cmd == 1u || cmd == 17u || cmd == 7u || cmd_amo);
    const bool cmd_write_perms = cmd_write || (boom_cfg::kHaveCFlush && cmd == 5u);

    // tlb.scala:143-159 Shared PMA + PMP check (needed only for refill, bypass, or special_entry hit)
    bool prot_r = false, prot_w = false, prot_al = false, prot_aa = false, prot_eff = false, cacheable = false;
    const bool need_phys_check = do_refill || ((hits & uint8_t((1u << Q::kSpecialIdx) | (1u << Q::kBypassIdx))) != 0u);
    if (need_phys_check) {
      const uint32_t mpu_ppn = do_refill
          ? uint32_t(in.io_ptw_resp_bits_pte_ppn & chisel::low_mask(Q::kPpnBits))
          : (vm_enabled && Q::kHasSpecialEntry
                 ? superpage_ppn(q.special_data.ppn, q.special_level, false, vpn)
                 : uint32_t(vaddr >> Q::kPgIdxBits));
      const uint32_t mpu_physaddr = ((mpu_ppn & uint32_t(chisel::low_mask(Q::kPpnBits))) << Q::kPgIdxBits) |
                                    uint32_t(vaddr & chisel::low_mask(Q::kPgIdxBits));
      const uint8_t mpu_priv = (boom_cfg::kUseVM && (do_refill || in.io_req_0_bits_passthrough))
          ? 1u
          : uint8_t((in.io_ptw_status_debug << 2) | priv);
      bool pmp_r = false, pmp_w = false;
      check_pmp(in, mpu_physaddr, in.io_req_0_bits_size, uint8_t(mpu_priv & 3u), pmp_r, pmp_w);
      const PmaResult pma = check_pma(mpu_ppn);
      const bool deny_debug = ((mpu_priv & 4u) == 0u) && (mpu_ppn == 0u);
      prot_r = pma.legal && !deny_debug && pmp_r;
      prot_w = pma.legal && pma.w_amo && !deny_debug && pmp_w;
      prot_al = pma.legal && pma.w_amo;
      prot_aa = pma.legal && pma.w_amo;
      prot_eff = pma.eff;
      cacheable = pma.c;
    }

    // tlb.scala:165,184-219,272-320 PPN Mux1H and permission/fault arrays over hitting entries
    uint32_t resp_ppn = 0u;
    bool pf_ld = bad_va && cmd_read;
    bool pf_st = bad_va && cmd_write_perms;
    bool ae_ld = false, ae_st = false, ma_ld = false, ma_st = false, resp_cacheable = false;

    chisel::for_each_set(hits, [&](unsigned k) {
      if (k == Q::kBypassIdx) {
        resp_ppn |= (vpn & uint32_t(chisel::low_mask(Q::kPpnBits)));
        const bool eff = prot_eff;
        const bool c = cacheable;
        const bool lrsc_ok = (!boom_cfg::kUseAtomicsOnlyForIO) && c;
        const bool ae = (misaligned && eff) || (cmd_lrsc && !lrsc_ok);
        if (cmd_read && (ae || !prot_r)) ae_ld = true;
        if ((cmd_write_perms && (ae || !prot_w)) ||
            (cmd_amo_logical && !(prot_al || c)) ||
            (cmd_amo_arith && !(prot_aa || c))) ae_st = true;
        if (misaligned && cmd_read && !eff) ma_ld = true;
        if (misaligned && cmd_write && !eff) ma_st = true;
        if (c) resp_cacheable = true;
      } else {
        const bool is_special = (k == Q::kSpecialIdx);
        const Q::EntryData& ed = (k < Q::kNumSectoredEntries)
            ? q.sectored_data[k * Q::kNSectors + sidx]
            : (is_special ? q.special_data : q.superpage_entries[k - Q::kNumSectoredEntries].data);
        if (k < Q::kNumSectoredEntries) {
          resp_ppn |= ed.ppn;
        } else if (is_special) {
          resp_ppn |= superpage_ppn(ed.ppn, q.special_level, false, vpn);
        } else {
          resp_ppn |= superpage_ppn(ed.ppn, q.superpage_entries[k - Q::kNumSectoredEntries].level, true, vpn);
        }
        const bool priv_ok = ed.u ? (!priv_s || in.io_ptw_status_sum) : priv_s;
        const bool r_ok = priv_ok && (ed.sr || (in.io_ptw_status_mxr && ed.sx));
        const bool w_ok = priv_ok && ed.sw;
        if (cmd_read && !(r_ok || ed.ae)) pf_ld = true;
        if (cmd_write_perms && !(w_ok || ed.ae)) pf_st = true;

        const bool eff = is_special ? prot_eff : ed.eff;
        const bool c = is_special ? cacheable : ed.c;
        const bool pr = (is_special ? prot_r : ed.pr) && !ed.ae;
        const bool pw = (is_special ? prot_w : ed.pw) && !ed.ae;
        const bool pal = is_special ? prot_al : ed.pal;
        const bool paa = is_special ? prot_aa : ed.paa;
        const bool ae_valid = !is_special || !do_refill;
        const bool lrsc_ok = (!boom_cfg::kUseAtomicsOnlyForIO) && c;
        const bool ae = (misaligned && eff) || (cmd_lrsc && !lrsc_ok);
        if (ae_valid) {
          if (cmd_read && (ae || !pr)) ae_ld = true;
          if ((cmd_write_perms && (ae || !pw)) ||
              (cmd_amo_logical && !(pal || c)) ||
              (cmd_amo_arith && !(paa || c))) ae_st = true;
        }
        if (misaligned && cmd_read && !eff) ma_ld = true;
        if (misaligned && cmd_write && !eff) ma_st = true;
        if (c) resp_cacheable = true;
      }
    });

    const bool tlb_hit = (real_hits != 0u);
    const bool tlb_miss = vm_enabled && !bad_va && !tlb_hit;
    const bool multiple_hits = ((real_hits & uint8_t(real_hits - 1u)) != 0u);

    // Save per-cycle values for ph_next
    t.vpn = vpn;
    t.sector_hits = sector_hits;
    t.superpage_hits = superpage_hits;
    t.special_hit_novm = special_hit_novm;
    t.vm_enabled = vm_enabled;
    t.tlb_miss = tlb_miss;
    t.multiple_hits = multiple_hits;
    t.refill_c = cacheable;
    t.refill_pr = prot_r;
    t.refill_pw = prot_w;
    t.refill_pal = prot_al;
    t.refill_paa = prot_aa;
    t.refill_eff = prot_eff;

    // tlb.scala:305-323 Phase-0 outputs
    out.io_ptw_req_bits_valid = !in.io_kill;
    out.io_resp_0_miss = do_refill || tlb_miss || multiple_hits;
    out.io_resp_0_paddr = (resp_ppn << Q::kPgIdxBits) | uint32_t(vaddr & chisel::low_mask(Q::kPgIdxBits));
    out.io_resp_0_pf_ld = pf_ld;
    out.io_resp_0_pf_st = pf_st;
    out.io_resp_0_ae_ld = ae_ld;
    out.io_resp_0_ae_st = ae_st;
    out.io_resp_0_ma_ld = ma_ld;
    out.io_resp_0_ma_st = ma_st;
    out.io_resp_0_cacheable = resp_cacheable;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (boom_cfg::kUseVM) {
      // tlb.scala:168-206 PTW refill into special / superpage / sectored entries
      if (in.io_ptw_resp_valid) {
        const bool pte_leaf = in.io_ptw_resp_bits_pte_v &&
            (in.io_ptw_resp_bits_pte_r || (in.io_ptw_resp_bits_pte_x && !in.io_ptw_resp_bits_pte_w));
        Q::EntryData ne{};
        ne.ppn = uint32_t(in.io_ptw_resp_bits_pte_ppn & chisel::low_mask(Q::kPpnBits));
        ne.u = in.io_ptw_resp_bits_pte_u;
        ne.g = in.io_ptw_resp_bits_pte_g;
        ne.ae = in.io_ptw_resp_bits_ae_final;
        ne.sr = pte_leaf && in.io_ptw_resp_bits_pte_a && in.io_ptw_resp_bits_pte_r;
        ne.sw = pte_leaf && in.io_ptw_resp_bits_pte_a && in.io_ptw_resp_bits_pte_w && in.io_ptw_resp_bits_pte_d;
        ne.sx = pte_leaf && in.io_ptw_resp_bits_pte_a && in.io_ptw_resp_bits_pte_x;
        ne.pr = t.refill_pr;
        ne.pw = t.refill_pw;
        ne.pal = t.refill_pal;
        ne.paa = t.refill_paa;
        ne.eff = t.refill_eff;
        ne.c = t.refill_c;

        if (Q::kHasSpecialEntry && !in.io_ptw_resp_bits_homogeneous) {
          d.special_tag = q.r_refill_tag;
          d.special_level = in.io_ptw_resp_bits_level;
          d.special_data = ne;
          d.special_valid = true;
        } else if (in.io_ptw_resp_bits_level < (boom_cfg::kPgLevels - 1)) {
          const unsigned idx = q.r_superpage_repl_addr;
          auto& se = d.superpage_entries.at(idx);
          se.tag = q.r_refill_tag;
          se.level = uint8_t(in.io_ptw_resp_bits_level & 1u);
          se.data = ne;
          d.superpage_valid |= uint8_t(1u << idx);
        } else {
          const unsigned waddr = q.r_sectored_hit ? q.r_sectored_hit_addr : q.r_sectored_repl_addr;
          const unsigned sidx = q.r_refill_tag & (Q::kNSectors - 1u);
          if (!q.r_sectored_hit) {
            d.sectored_valid &= uint8_t(~(((1u << Q::kNSectors) - 1u) << (waddr * Q::kNSectors)));
          }
          d.sectored_tag.at(waddr) = q.r_refill_tag;
          d.sectored_data.at(waddr * Q::kNSectors + sidx) = ne;
          d.sectored_valid |= uint8_t(1u << (waddr * Q::kNSectors + sidx));
        }
      }

      // tlb.scala:346-359 SFENCE invalidation (evaluates match/global against old Q; overrides refill valids)
      if (in.io_sfence_valid) {
        if (in.io_sfence_bits_rs1) {
          const unsigned sidx = t.vpn & (Q::kNSectors - 1u);
          for (int i = 0; i < Q::kNumSectoredEntries; ++i) {
            if (((q.sectored_tag[i] ^ t.vpn) >> Q::kSectorBits) == 0u) {
              d.sectored_valid &= uint8_t(~(1u << (i * Q::kNSectors + sidx)));
            }
          }
          d.superpage_valid &= uint8_t(~t.superpage_hits);
          if (t.special_hit_novm) d.special_valid = false;
        } else if (in.io_sfence_bits_rs2) {
          for (int i = 0; i < Q::kNumSectoredEntries * Q::kNSectors; ++i) {
            if (!q.sectored_data[i].g) d.sectored_valid &= uint8_t(~(1u << i));
          }
          for (int i = 0; i < Q::kNumSuperpageEntries; ++i) {
            if (!q.superpage_entries[i].data.g) d.superpage_valid &= uint8_t(~(1u << i));
          }
          if (!q.special_data.g) d.special_valid = false;
        } else {
          d.sectored_valid = 0u;
          d.superpage_valid = 0u;
          d.special_valid = false;
        }
      }

      // tlb.scala:356-358 Multiple hits or reset invalidates all entries
      if (t.multiple_hits || in.reset) {
        d.sectored_valid = 0u;
        d.superpage_valid = 0u;
        d.special_valid = false;
      }

      // tlb.scala:328-336 Capture miss metadata (unreset registers)
      const bool req_miss_fire = in.io_req_0_valid && t.tlb_miss && (q.state == Q::kSReady);
      if (req_miss_fire) {
        d.r_refill_tag = t.vpn;
        const bool all_sp_valid = (q.superpage_valid == uint8_t((1u << Q::kNumSuperpageEntries) - 1u));
        d.r_superpage_repl_addr = all_sp_valid
            ? plru4_way(q.superpage_plru_state)
            : uint8_t(chisel::PriorityEncoder<Q::kNumSuperpageEntries>(~uint64_t(q.superpage_valid)));
        uint8_t sec_valids = 0u;
        for (int i = 0; i < Q::kNumSectoredEntries; ++i) {
          if ((q.sectored_valid >> (i * Q::kNSectors)) & ((1u << Q::kNSectors) - 1u)) {
            sec_valids |= uint8_t(1u << i);
          }
        }
        const bool all_sec_valid = (sec_valids == uint8_t((1u << Q::kNumSectoredEntries) - 1u));
        d.r_sectored_repl_addr = all_sec_valid
            ? q.sectored_plru_state
            : uint8_t(chisel::PriorityEncoder<Q::kNumSectoredEntries>(~uint64_t(sec_valids)));
        d.r_sectored_hit_addr = uint8_t(chisel::OHToUInt<Q::kNumSectoredEntries>(t.sector_hits));
        d.r_sectored_hit = (t.sector_hits != 0u);
      }

      // tlb.scala:290-296,328-344 FSM state & PseudoLRU updates
      if (in.reset) {
        d.state = Q::kSReady;
        d.sectored_plru_state = 0u;
        d.superpage_plru_state = 0u;
      } else {
        if (in.io_ptw_resp_valid) {
          d.state = Q::kSReady;
        } else if (q.state == Q::kSWait && in.io_sfence_valid) {
          d.state = Q::kSWaitInvalidate;
        } else if (q.state == Q::kSRequest) {
          if (in.io_kill) d.state = Q::kSReady;
          else if (in.io_ptw_req_ready) d.state = in.io_sfence_valid ? Q::kSWaitInvalidate : Q::kSWait;
          else if (in.io_sfence_valid) d.state = Q::kSReady;
        } else if (req_miss_fire) {
          d.state = Q::kSRequest;
        }

        if (in.io_req_0_valid && t.vm_enabled) {
          if (t.sector_hits != 0u) {
            const unsigned way = chisel::OHToUInt<Q::kNumSectoredEntries>(t.sector_hits);
            d.sectored_plru_state = uint8_t((way ^ 1u) & 1u);
          }
          if (t.superpage_hits != 0u) {
            const unsigned way = chisel::OHToUInt<Q::kNumSuperpageEntries>(t.superpage_hits);
            d.superpage_plru_state = plru4_access(q.superpage_plru_state, way);
          }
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
