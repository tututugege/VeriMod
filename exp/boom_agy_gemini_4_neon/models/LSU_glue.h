// LSU_glue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module LSU__glue (the module LSU with its child units cut out; their ports are the child__port fields), cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/LSU_glue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/LSU_glue_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/LSU_glue_io.h"
struct LSU_glue {
  using In = LSU_glue_In; using Out = LSU_glue_Out; using Care = LSU_glue_Care; using Out_S = LSU_glue_Out_S;
  using In_0 = LSU_glue_In_0; using Out_0 = LSU_glue_Out_0;
  using In_1 = LSU_glue_In_1; using Out_1 = LSU_glue_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      static constexpr int kNumLdq = boom_cfg::kNumLdqEntries;
      static constexpr int kNumStq = boom_cfg::kNumStqEntries;
      using LdqMask = boom_cfg::uint_for_t<kNumLdq>;
      using StqMask = boom_cfg::uint_for_t<kNumStq>;
      using BrMask  = boom_cfg::uint_for_t<boom_cfg::kMaxBrCount>;

      struct LdqEntry {
        boom::MicroOp uop{};
        uint64_t addr{};          // 40 bits (coreMaxAddrBits)
        StqMask  st_dep_mask{};   // 16 bits
        uint8_t  youngest_stq_idx{};
        uint8_t  forward_stq_idx{};
      };
      struct StqEntry {
        boom::MicroOp uop{};
        uint64_t addr{};          // 40 bits
        uint64_t data{};          // 64 bits
      };
      struct MemLdqSnap {
        BrMask  br_mask{};
        StqMask st_dep_mask{};
        uint8_t stq_idx{};
        uint8_t mem_size{};
      };
      struct MemStqSnap {
        BrMask  br_mask{};
        uint8_t valid{};
        uint8_t addr_valid{};
        uint8_t addr_is_virtual{};
        uint8_t data_valid{};
        uint8_t rob_idx{};
        uint8_t mem_size{};
        uint8_t is_amo{};
        uint8_t stq_idx{};
      };

      // Load/Store Queue arrays (DArr for sparse copy) and per-entry flag bitmasks (speed rule A)
      llmcpp::DArr<LdqEntry, kNumLdq> ldq{};
      llmcpp::DArr<StqEntry, kNumStq> stq{};
      LdqMask ldq_valid{};
      LdqMask ldq_addr_valid{};
      LdqMask ldq_addr_is_virtual{};
      LdqMask ldq_addr_is_uncacheable{};
      LdqMask ldq_executed{};
      LdqMask ldq_succeeded{};
      LdqMask ldq_order_fail{};
      LdqMask ldq_observed{};
      LdqMask ldq_forward_std_val{};

      StqMask stq_valid{};
      StqMask stq_addr_valid{};
      StqMask stq_addr_is_virtual{};
      StqMask stq_data_valid{};
      StqMask stq_committed{};
      StqMask stq_succeeded{};

      // Queue pointers & live store mask (lsu.scala:142-148, 174)
      uint8_t ldq_head{};
      uint8_t ldq_tail{};
      uint8_t stq_head{};
      uint8_t stq_tail{};
      uint8_t stq_commit_head{};
      uint8_t stq_execute_head{};
      StqMask live_store_mask{};

      // HellaCache shim FSM (lsu.scala:162-167; PTW-only constant-folded fields omitted)
      uint8_t  hella_state{};
      uint64_t hella_req_addr{};
      uint32_t hella_paddr{};
      uint8_t  hella_xcpt_ae_ld{};
      uint8_t  hella_xcpt_any{};

      // Scheduling / wakeup / retry registers (lsu.scala:236-265)
      LdqMask p1_block_load_mask{};
      LdqMask p2_block_load_mask{};
      uint8_t ldq_retry_idx{};
      uint8_t stq_retry_idx{};
      uint8_t ldq_wakeup_idx{};
      uint8_t dtlb_miss_rdy{};

      // Mem-stage exception registers (lsu.scala:387-397)
      uint8_t  mem_xcpt_valid{};
      BrMask   mem_xcpt_uop_br_mask{};
      uint8_t  mem_xcpt_uop_rob_idx{};
      uint8_t  mem_xcpt_uop_ldq_idx{};
      uint8_t  mem_xcpt_uop_stq_idx{};
      uint8_t  mem_xcpt_uop_uses_ldq{};
      uint8_t  mem_xcpt_uop_uses_stq{};
      uint8_t  mem_xcpt_cause{};
      uint64_t mem_xcpt_vaddr{};

      // Execute -> Mem pipeline registers (lsu.scala:486-520)
      uint8_t    fired_load_incoming{};
      uint8_t    fired_stad_incoming{};
      uint8_t    fired_sta_incoming{};
      uint8_t    fired_std_incoming{};
      uint8_t    fired_stdf_incoming{};
      uint8_t    fired_sfence{};
      uint8_t    fired_release{};
      uint8_t    fired_load_retry{};
      uint8_t    fired_sta_retry{};
      uint8_t    fired_load_wakeup{};
      BrMask     mem_incoming_uop_br_mask{};
      uint8_t    mem_incoming_uop_rob_idx{};
      uint8_t    mem_incoming_uop_ldq_idx{};
      uint8_t    mem_incoming_uop_stq_idx{};
      uint8_t    mem_incoming_uop_pdst{};
      uint8_t    mem_incoming_uop_fp_val{};
      MemLdqSnap mem_ldq_incoming{};
      MemLdqSnap mem_ldq_wakeup{};
      MemLdqSnap mem_ldq_retry{};
      MemStqSnap mem_stq_incoming{};
      MemStqSnap mem_stq_retry{};
      BrMask     mem_stdf_uop_br_mask{};
      uint8_t    mem_stdf_uop_rob_idx{};
      uint8_t    mem_stdf_uop_stq_idx{};
      uint8_t    mem_tlb_miss{};
      uint8_t    mem_tlb_uncacheable{};
      uint64_t   mem_paddr{};
      uint32_t   lcam_tlb_paddr{};
      uint32_t   lcam_release_addr{};
      uint8_t    lcam_ldq_wakeup_idx{};
      uint8_t    lcam_ldq_retry_idx{};
      uint8_t    lcam_stq_retry_idx{};

      // ROB busy-clear & delayed exception pipeline (lsu.scala:522-575)
      uint8_t clr_bsy_valid{};
      uint8_t clr_bsy_rob_idx{};
      BrMask  clr_bsy_brmask{};
      uint8_t stdf_clr_bsy_valid{};
      uint8_t stdf_clr_bsy_rob_idx{};
      BrMask  stdf_clr_bsy_brmask{};
      uint8_t exc_d1{};
      uint8_t exc_d2{};

      // LCAM / forwarding / deadlock-avoidance / ordering-xcpt registers (lsu.scala:598-710)
      LdqMask  s1_executing_loads{};
      uint8_t  s1_dmem_req_fire{};
      LdqMask  prev_nacking_loads{};
      uint8_t  wb_forward_valid{};
      uint8_t  wb_forward_ldq_idx{};
      uint64_t wb_forward_ld_addr{};
      uint8_t  wb_forward_stq_idx{};
      uint8_t  prev_ldst_conflict_nofwd{};
      uint8_t  store_blocked_counter{};
      uint8_t  r_xcpt_valid{};
      BrMask   r_xcpt_uop_br_mask{};
      uint8_t  r_xcpt_uop_rob_idx{};
      uint8_t  r_xcpt_cause{};
      uint64_t r_xcpt_badvaddr{};

      // Speculative load wakeup check registers (lsu.scala:713-720, 825-835)
      uint8_t spec_ld_wakeup_d1{};
      uint8_t spec_ld_wakeup_ldq_idx_d1{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      using LdqMask = Q::LdqMask;
      using StqMask = Q::StqMask;
      using BrMask  = Q::BrMask;

      // Computed in ph_state
      bool spec_ld_wakeup_valid{};

      // Computed in ph_0
      bool     store_needs_order{};
      bool     clear_store{};
      bool     can_fire_store_commit{};
      bool     wf_load_incoming{};
      bool     wf_stad_incoming{};
      bool     wf_sta_incoming{};
      bool     wf_std_incoming{};
      bool     wf_sfence{};
      bool     wf_release{};
      bool     wf_hella_incoming{};
      bool     wf_hella_wakeup{};
      bool     wf_load_retry{};
      bool     wf_sta_retry{};
      bool     wf_load_wakeup{};
      bool     wf_store_commit{};
      bool     exe_tlb_valid{};
      uint64_t exe_tlb_vaddr{};
      BrMask   exe_tlb_uop_br_mask{};
      uint8_t  exe_tlb_uop_rob_idx{};
      uint8_t  exe_tlb_uop_ldq_idx{};
      uint8_t  exe_tlb_uop_stq_idx{};
      uint8_t  exe_tlb_uop_pdst{};
      uint8_t  exe_tlb_uop_uses_ldq{};
      uint8_t  exe_tlb_uop_uses_stq{};

      // Computed in ph_1
      bool     dis_ld_0{};
      bool     dis_st_0{};
      uint8_t  ld_enq_1{};
      uint8_t  st_enq_1{};
      bool     exe_tlb_miss{};
      bool     exe_tlb_uncacheable{};
      uint64_t exe_tlb_paddr{};
      uint64_t dmem_req_addr{};
      bool     dmem_req_fire{};
      LdqMask  nacking_loads{};
      LdqMask  observed_set{};
      LdqMask  failed_loads{};
      LdqMask  s1_set_execute{};
      StqMask  ldst_addr_matches{};
      StqMask  ldst_forward_matches{};
      uint64_t lcam_addr{};
      uint8_t  lcam_ldq_idx{};
      uint8_t  lcam_uop_stq_idx{};
      BrMask   lcam_uop_br_mask{};
      bool     dmem_resp_ld_succ{};
      bool     wb_fwd_succeed{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models BOOM v3 LSU (lsu.scala: LSU + ForwardingAgeLogic, dtlb cut out as child).
    // - ph_state: queue head/tail indices, full flags, clr_bsy/lxcpt/spec_ld_wakeup/hellacache state outputs.
    // - ph_0: scheduling arbiter (lsu_sched), DTLB request, dmem_req uop/data, release/fp_stdata ready, clr_bsy/lxcpt valid.
    // - ph_1: dispatch way-1 indices, DTLB resp -> dmem_req valid/addr, LCAM search -> s1_kill, writeback resp & ld_miss.
    // - ph_next: LDQ/STQ updates (exact Chisel last-connect order), pipeline regs, HellaCache FSM, reset/exception.

    static constexpr int kNumLdq = boom_cfg::kNumLdqEntries;
    static constexpr int kNumStq = boom_cfg::kNumStqEntries;
    static constexpr int kCorePgIdxBits = 12;
    static constexpr int kBlockOffBits = 6;
    static constexpr uint64_t kPAddrDwordMask = 0xFFFFFFF8ull;   // corePAddrBits=32, [31:3]
    static constexpr uint64_t kBlockAddrMask  = ~((1ull << kBlockOffBits) - 1ull);
    static constexpr uint64_t kDwordAddrMask  = ~7ull;
    static constexpr uint16_t kBrMaskBits     = uint16_t(chisel::low_mask(boom_cfg::kMaxBrCount));

    static constexpr uint8_t kHReady = 0, kHS1 = 1, kHS2 = 2, kHS2Nack = 3, kHWait = 4, kHReplay = 5, kHDead = 6;
    static constexpr uint8_t kCauseMisalignedLoad  = 4;
    static constexpr uint8_t kCauseLoadAccess      = 5;
    static constexpr uint8_t kCauseMisalignedStore = 6;
    static constexpr uint8_t kCauseStoreAccess     = 7;
    static constexpr uint8_t kCauseLoadPageFault   = 13;
    static constexpr uint8_t kCauseStorePageFault  = 15;

    // util.scala: WrapInc, IsOlder, IsKilledByBranch, GetNewBrMask, AgePriorityEncoder
    template <int N>
    LLMCPP_HELPER uint8_t wrap_inc(uint8_t idx) {
      return (idx == uint8_t(N - 1)) ? uint8_t(0) : uint8_t(idx + 1);
    }
    LLMCPP_HELPER bool is_older(uint8_t i0, uint8_t i1, uint8_t head) {
      return ((i0 < i1) ^ (i0 < head) ^ (i1 < head)) != 0;
    }
    LLMCPP_HELPER bool is_killed_by_branch(uint16_t mispredict_mask, uint16_t br_mask) {
      return (mispredict_mask & br_mask) != 0;
    }
    LLMCPP_HELPER uint16_t get_new_br_mask(uint16_t resolve_mask, uint16_t br_mask) {
      return uint16_t((br_mask & ~resolve_mask) & kBrMaskBits);
    }
    template <int N>
    LLMCPP_HELPER uint8_t age_priority_encoder(uint64_t mask, uint8_t head) {
      const uint64_t m = mask & chisel::low_mask(N);
      const uint64_t hi = m & (~0ull << head);
      if (hi) return uint8_t(chisel::lowest_set(hi));
      if (m)  return uint8_t(chisel::lowest_set(m));
      return uint8_t(N - 1);
    }
    template <typename M>
    LLMCPP_HELPER void set_bit(M& mask, uint8_t idx, bool val) {
      const M b = M(chisel::onehot(idx));
      if (val) mask = M(mask | b);
      else     mask = M(mask & ~b);
    }

    // lsu.scala:847 GenByteMask
    LLMCPP_HELPER uint8_t gen_byte_mask(uint64_t addr, uint8_t size) {
      const uint8_t a = uint8_t(addr & 7u);
      switch (size & 3u) {
        case 0:  return uint8_t(1u << a);
        case 1:  return uint8_t(3u << (a & 6u));
        case 2:  return (a & 4u) ? uint8_t(0xF0u) : uint8_t(0x0Fu);
        default: return uint8_t(0xFFu);
      }
    }

    // rocket StoreGen (coreDataBytes=8): replicate lane by mem_size
    LLMCPP_HELPER uint64_t store_gen_data(uint8_t size, uint64_t data) {
      switch (size & 3u) {
        case 0:  return (data & 0xFFull) * 0x0101010101010101ull;
        case 1:  return (data & 0xFFFFull) * 0x0001000100010001ull;
        case 2:  return (data & 0xFFFFFFFFull) * 0x0000000100000001ull;
        default: return data;
      }
    }

    // rocket LoadGen (zero=false, coreDataBytes=8)
    LLMCPP_HELPER uint64_t load_gen_data(uint8_t size, bool is_signed, uint64_t addr, uint64_t data) {
      const uint32_t w = uint32_t((addr & 4u) ? (data >> 32) : data);
      const uint16_t h = uint16_t((addr & 2u) ? (w >> 16) : w);
      const uint8_t  b = uint8_t((addr & 1u) ? (h >> 8) : h);
      if (size == 0) return uint64_t(b) | ((is_signed && (b & 0x80u)) ? 0xFFFFFFFFFFFFFF00ull : 0ull);
      if (size == 1) return (uint64_t(h & 0xFF00u) | b) | ((is_signed && (h & 0x8000u)) ? 0xFFFFFFFFFFFF0000ull : 0ull);
      if (size == 2) return (uint64_t(w & 0xFFFF0000u) | uint64_t(h & 0xFF00u) | b) |
                            ((is_signed && (w & 0x80000000u)) ? 0xFFFFFFFF00000000ull : 0ull);
      return (data & 0xFFFFFFFF00000000ull) | uint64_t(w & 0xFFFF0000u) | uint64_t(h & 0xFF00u) | b;
    }

    // lsu.scala:862 ForwardingAgeLogic (highest set bit in Cat(matches & (i < youngest), matches))
    template <int N>
    LLMCPP_HELPER uint8_t forwarding_age_logic(uint64_t addr_matches, uint8_t youngest_st_idx) {
      const uint64_t m = addr_matches & chisel::low_mask(N);
      const uint64_t upper = m & chisel::low_mask(youngest_st_idx);
      const uint64_t pick = upper ? upper : m;
      if (!pick) return 0;
      return uint8_t(63 - __builtin_clzll(pick));
    }

    // micro-op.scala: NullMicroOp (all zero except dst_rtype = RT_X)
    LLMCPP_HELPER boom::MicroOp null_micro_op() {
      boom::MicroOp u{};
      u.dst_rtype = boom::RT_X;
      return u;
    }

    // lsu.scala:499 snapshot helpers for mem_ldq_* / mem_stq_*
    LLMCPP_HELPER Q::MemLdqSnap snap_ldq(const Q& q, uint8_t idx, uint16_t resolve_mask) {
      const auto& e = q.ldq[idx];
      Q::MemLdqSnap s{};
      s.br_mask     = get_new_br_mask(resolve_mask, e.uop.br_mask);
      s.st_dep_mask = e.st_dep_mask;
      s.stq_idx     = e.uop.stq_idx;
      s.mem_size    = e.uop.mem_size;
      return s;
    }
    LLMCPP_HELPER Q::MemStqSnap snap_stq(const Q& q, uint8_t idx, uint16_t mispredict_mask, uint16_t resolve_mask) {
      const auto& e = q.stq[idx];
      Q::MemStqSnap s{};
      s.valid           = chisel::bit(q.stq_valid, idx) && !is_killed_by_branch(mispredict_mask, e.uop.br_mask);
      s.addr_valid      = chisel::bit(q.stq_addr_valid, idx);
      s.addr_is_virtual = chisel::bit(q.stq_addr_is_virtual, idx);
      s.data_valid      = chisel::bit(q.stq_data_valid, idx);
      s.br_mask         = get_new_br_mask(resolve_mask, e.uop.br_mask);
      s.rob_idx         = e.uop.rob_idx;
      s.mem_size        = e.uop.mem_size;
      s.is_amo          = e.uop.is_amo;
      s.stq_idx         = e.uop.stq_idx;
      return s;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 15 outputs:
    //   io_core_clr_bsy_0_bits io_core_clr_bsy_1_bits io_core_dis_ldq_idx_0 io_core_dis_stq_idx_0 io_core_ldq_full_0
    //   io_core_lxcpt_bits_badvaddr io_core_lxcpt_bits_cause io_core_lxcpt_bits_uop_br_mask
    //   io_core_lxcpt_bits_uop_rob_idx io_core_spec_ld_wakeup_0_bits io_core_spec_ld_wakeup_0_valid
    //   io_core_stq_full_0 io_hellacache_req_ready io_hellacache_s2_nack io_hellacache_s2_xcpt_ae_ld
    // lsu.scala:191-196 Dispatch way 0 indices and full flags
    out.io_core_dis_ldq_idx_0 = q.ldq_tail;
    out.io_core_dis_stq_idx_0 = q.stq_tail;
    out.io_core_ldq_full_0    = (wrap_inc<kNumLdq>(q.ldq_tail) == q.ldq_head);
    out.io_core_stq_full_0    = (wrap_inc<kNumStq>(q.stq_tail) == q.stq_head);

    // lsu.scala:560, 577 ROB busy clear payload
    out.io_core_clr_bsy_0_bits = q.clr_bsy_rob_idx;
    out.io_core_clr_bsy_1_bits = q.stdf_clr_bsy_rob_idx;

    // lsu.scala:710 Exception payload
    out.io_core_lxcpt_bits_uop_br_mask = q.r_xcpt_uop_br_mask;
    out.io_core_lxcpt_bits_uop_rob_idx = q.r_xcpt_uop_rob_idx;
    out.io_core_lxcpt_bits_cause       = q.r_xcpt_cause;
    out.io_core_lxcpt_bits_badvaddr    = q.r_xcpt_badvaddr;

    // lsu.scala:714-719 Speculative load wakeup
    const bool spec_wakeup = boom_cfg::kEnableFastLoadUse && q.fired_load_incoming &&
                             !q.mem_incoming_uop_fp_val && (q.mem_incoming_uop_pdst != 0);
    t.spec_ld_wakeup_valid          = spec_wakeup;
    out.io_core_spec_ld_wakeup_0_valid = spec_wakeup;
    out.io_core_spec_ld_wakeup_0_bits  = q.mem_incoming_uop_pdst;

    // lsu.scala:740-776 HellaCache state-only outputs
    out.io_hellacache_req_ready    = (q.hella_state == kHReady);
    out.io_hellacache_s2_nack      = (q.hella_state == kHS2Nack);
    out.io_hellacache_s2_xcpt_ae_ld = (q.hella_state == kHS2) && (q.hella_xcpt_ae_ld != 0);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 98 outputs:
    // lsu.scala:172, 232, 717-724 Store head ordering & clear_store
    const bool stq_head_vc = chisel::bit(q.stq_valid & q.stq_committed, q.stq_head);
    const bool stq_head_fence = (q.stq[q.stq_head].uop.is_fence != 0);
    t.store_needs_order = stq_head_vc && stq_head_fence && !in.io_dmem_ordered;
    t.clear_store = stq_head_vc && (stq_head_fence ? (in.io_dmem_ordered != 0) : chisel::bit(q.stq_succeeded, q.stq_head));

    // lsu.scala:675-692 Deadlock avoidance for 1-wide LSU
    const bool block_load_wakeup = (q.prev_ldst_conflict_nofwd != 0) || (q.store_blocked_counter == 15);

    // lsu.scala:267-318 Can-fire conditions (memWidth = 1)
    const bool exe_v = (in.io_core_exe_0_req_valid != 0);
    const bool can_load_in  = exe_v && in.io_core_exe_0_req_bits_uop_ctrl_is_load;
    const bool can_stad_in  = exe_v && in.io_core_exe_0_req_bits_uop_ctrl_is_sta && in.io_core_exe_0_req_bits_uop_ctrl_is_std;
    const bool can_sta_in   = exe_v && in.io_core_exe_0_req_bits_uop_ctrl_is_sta && !in.io_core_exe_0_req_bits_uop_ctrl_is_std;
    const bool can_std_in   = exe_v && in.io_core_exe_0_req_bits_uop_ctrl_is_std && !in.io_core_exe_0_req_bits_uop_ctrl_is_sta;
    const bool can_sfence   = exe_v && in.io_core_exe_0_req_bits_sfence_valid;
    const bool can_release  = (in.io_dmem_release_valid != 0);
    const bool can_hella_in = (q.hella_state == kHS1);
    const bool can_hella_wu = (q.hella_state == kHReplay);

    const uint8_t r_idx = q.ldq_retry_idx;
    const bool can_load_retry =
        chisel::bit(q.ldq_valid & q.ldq_addr_valid & q.ldq_addr_is_virtual &
                    ~q.p1_block_load_mask & ~q.p2_block_load_mask & ~q.ldq_order_fail, r_idx) &&
        q.dtlb_miss_rdy && !t.store_needs_order;

    const uint8_t sr_idx = q.stq_retry_idx;
    const bool can_sta_retry =
        chisel::bit(q.stq_valid & q.stq_addr_valid & q.stq_addr_is_virtual, sr_idx) &&
        q.dtlb_miss_rdy;

    const uint8_t w_idx = q.ldq_wakeup_idx;
    const bool can_load_wakeup =
        chisel::bit(q.ldq_valid & q.ldq_addr_valid & ~q.ldq_succeeded & ~q.ldq_addr_is_virtual &
                    ~q.ldq_executed & ~q.ldq_order_fail & ~q.p1_block_load_mask & ~q.p2_block_load_mask, w_idx) &&
        !t.store_needs_order && !block_load_wakeup &&
        (!chisel::bit(q.ldq_addr_is_uncacheable, w_idx) ||
         (in.io_core_commit_load_at_rob_head && q.ldq_head == w_idx && q.ldq[w_idx].st_dep_mask == 0));

    const uint8_t sc_idx = q.stq_execute_head;
    const auto& sc_e = q.stq[sc_idx];
    const bool can_store_commit =
        chisel::bit(q.stq_valid, sc_idx) &&
        !sc_e.uop.is_fence && !q.mem_xcpt_valid && !sc_e.uop.exception &&
        (chisel::bit(q.stq_committed, sc_idx) ||
         (sc_e.uop.is_amo && chisel::bit(q.stq_addr_valid & ~q.stq_addr_is_virtual & q.stq_data_valid, sc_idx)));
    t.can_fire_store_commit = can_store_commit;

    // lsu.scala:322-358 Resource arbiter (priority order)
    bool tlb_avail = true, dc_avail = true, lcam_avail = true, rob_avail = true;
    auto lsu_sched = [&](bool can, bool u_tlb, bool u_dc, bool u_lcam, bool u_rob) -> bool {
      const bool wf = can && (!u_tlb || tlb_avail) && (!u_lcam || lcam_avail) &&
                      (!u_dc || dc_avail) && (!u_rob || rob_avail);
      if (wf) {
        if (u_tlb)  tlb_avail  = false;
        if (u_lcam) lcam_avail = false;
        if (u_dc)   dc_avail   = false;
        if (u_rob)  rob_avail  = false;
      }
      return wf;
    };
    t.wf_load_incoming  = lsu_sched(can_load_in,      true,  true,  true,  false);
    t.wf_stad_incoming  = lsu_sched(can_stad_in,      true,  false, true,  true);
    t.wf_sta_incoming   = lsu_sched(can_sta_in,       true,  false, true,  true);
    t.wf_std_incoming   = lsu_sched(can_std_in,       false, false, false, true);
    t.wf_sfence         = lsu_sched(can_sfence,       true,  false, false, true);
    t.wf_release        = lsu_sched(can_release,      false, false, true,  false);
    t.wf_hella_incoming = lsu_sched(can_hella_in,     true,  true,  false, false);
    t.wf_hella_wakeup   = lsu_sched(can_hella_wu,     false, true,  false, false);
    t.wf_load_retry     = lsu_sched(can_load_retry,   true,  true,  true,  false);
    t.wf_sta_retry      = lsu_sched(can_sta_retry,    true,  false, true,  true);
    t.wf_load_wakeup    = lsu_sched(can_load_wakeup,  false, true,  true,  false);
    t.wf_store_commit   = lsu_sched(can_store_commit, false, true,  false, false);
    t.exe_tlb_valid = !tlb_avail;

    // lsu.scala:385-450 DTLB request mux
    const bool tlb_from_exe = t.wf_load_incoming || t.wf_stad_incoming || t.wf_sta_incoming || t.wf_sfence;
    uint64_t tlb_vaddr = 0;
    if (t.wf_load_incoming || t.wf_stad_incoming || t.wf_sta_incoming) tlb_vaddr = in.io_core_exe_0_req_bits_addr;
    else if (t.wf_sfence)         tlb_vaddr = in.io_core_exe_0_req_bits_sfence_bits_addr;
    else if (t.wf_load_retry)     tlb_vaddr = q.ldq[r_idx].addr;
    else if (t.wf_sta_retry)      tlb_vaddr = q.stq[sr_idx].addr;
    else if (t.wf_hella_incoming) tlb_vaddr = q.hella_req_addr;
    t.exe_tlb_vaddr = tlb_vaddr;

    uint8_t tlb_size = 0, tlb_cmd = 0;
    if (tlb_from_exe) {
      tlb_size = in.io_core_exe_0_req_bits_uop_mem_size;
      tlb_cmd  = in.io_core_exe_0_req_bits_uop_mem_cmd;
      t.exe_tlb_uop_br_mask  = in.io_core_exe_0_req_bits_uop_br_mask;
      t.exe_tlb_uop_rob_idx  = in.io_core_exe_0_req_bits_uop_rob_idx;
      t.exe_tlb_uop_ldq_idx  = in.io_core_exe_0_req_bits_uop_ldq_idx;
      t.exe_tlb_uop_stq_idx  = in.io_core_exe_0_req_bits_uop_stq_idx;
      t.exe_tlb_uop_pdst     = in.io_core_exe_0_req_bits_uop_pdst;
      t.exe_tlb_uop_uses_ldq = in.io_core_exe_0_req_bits_uop_uses_ldq;
      t.exe_tlb_uop_uses_stq = in.io_core_exe_0_req_bits_uop_uses_stq;
    } else if (t.wf_load_retry) {
      const auto& u = q.ldq[r_idx].uop;
      tlb_size = u.mem_size; tlb_cmd = u.mem_cmd;
      t.exe_tlb_uop_br_mask  = u.br_mask;  t.exe_tlb_uop_rob_idx  = u.rob_idx;
      t.exe_tlb_uop_ldq_idx  = u.ldq_idx;  t.exe_tlb_uop_stq_idx  = u.stq_idx;
      t.exe_tlb_uop_pdst     = u.pdst;
      t.exe_tlb_uop_uses_ldq = u.uses_ldq; t.exe_tlb_uop_uses_stq = u.uses_stq;
    } else if (t.wf_sta_retry) {
      const auto& u = q.stq[sr_idx].uop;
      tlb_size = u.mem_size; tlb_cmd = u.mem_cmd;
      t.exe_tlb_uop_br_mask  = u.br_mask;  t.exe_tlb_uop_rob_idx  = u.rob_idx;
      t.exe_tlb_uop_ldq_idx  = u.ldq_idx;  t.exe_tlb_uop_stq_idx  = u.stq_idx;
      t.exe_tlb_uop_pdst     = u.pdst;
      t.exe_tlb_uop_uses_ldq = u.uses_ldq; t.exe_tlb_uop_uses_stq = u.uses_stq;
    } else if (t.wf_hella_incoming) {
      tlb_size = 3;   // PTW hella_req.size = 3 (8B), cmd = 0 (M_XRD), phys = 1
    }

    out.dtlb__io_req_0_valid            = t.exe_tlb_valid;
    out.dtlb__io_req_0_bits_vaddr       = tlb_vaddr;
    out.dtlb__io_req_0_bits_passthrough = t.wf_hella_incoming;
    out.dtlb__io_req_0_bits_size        = tlb_size;
    out.dtlb__io_req_0_bits_cmd         = tlb_cmd;
    out.dtlb__io_kill                   = t.wf_hella_incoming && (in.io_hellacache_s1_kill != 0);
    out.dtlb__io_sfence_valid           = t.wf_sfence;
    out.dtlb__io_sfence_bits_rs1        = t.wf_sfence ? in.io_core_exe_0_req_bits_sfence_bits_rs1 : uint8_t(0);
    out.dtlb__io_sfence_bits_rs2        = t.wf_sfence ? in.io_core_exe_0_req_bits_sfence_bits_rs2 : uint8_t(0);
    out.dtlb__io_sfence_bits_addr       = t.wf_sfence ? in.io_core_exe_0_req_bits_sfence_bits_addr : uint64_t(0);

    // Misc phase-0 outputs (lsu.scala:169, 232, 275, 535, 558, 576, 709)
    out.io_core_perf_tlbMiss    = in.dtlb__io_ptw_req_valid && in.io_ptw_req_ready;
    out.io_core_fencei_rdy      = (q.stq_valid == 0) && (in.io_dmem_ordered != 0);
    out.io_dmem_release_ready   = t.wf_release;
    out.io_core_fp_stdata_ready = !t.wf_std_incoming && !t.wf_stad_incoming;

    const bool exc_clear = !in.io_core_exception && !q.exc_d1 && !q.exc_d2;
    out.io_core_clr_bsy_0_valid = q.clr_bsy_valid && exc_clear &&
                                  !is_killed_by_branch(in.io_core_brupdate_b1_mispredict_mask, q.clr_bsy_brmask);
    out.io_core_clr_bsy_1_valid = q.stdf_clr_bsy_valid && exc_clear &&
                                  !is_killed_by_branch(in.io_core_brupdate_b1_mispredict_mask, q.stdf_clr_bsy_brmask);
    out.io_core_lxcpt_valid     = q.r_xcpt_valid && !in.io_core_exception &&
                                  !is_killed_by_branch(in.io_core_brupdate_b1_mispredict_mask, q.r_xcpt_uop_br_mask);

    // lsu.scala:440-505 DMEM request uop/data/is_hella (valid/addr are in ph_1 after DTLB resp)
    out.io_dmem_req_bits_0_bits_is_hella = t.wf_hella_incoming || t.wf_hella_wakeup;
    out.io_dmem_req_bits_0_bits_data =
        t.wf_store_commit ? store_gen_data(sc_e.uop.mem_size, sc_e.data) : uint64_t(0);
    if (t.wf_load_incoming) {
      boom::MicroOp u{};
      LSU_glue_io::load_io_core_exe_0_req_bits_uop(in, u);
      LSU_glue_io::store_io_dmem_req_bits_0_bits_uop(out, u);
    } else if (t.wf_load_retry) {
      LSU_glue_io::store_io_dmem_req_bits_0_bits_uop(out, q.ldq[r_idx].uop);
    } else if (t.wf_store_commit) {
      LSU_glue_io::store_io_dmem_req_bits_0_bits_uop(out, sc_e.uop);
    } else if (t.wf_load_wakeup) {
      LSU_glue_io::store_io_dmem_req_bits_0_bits_uop(out, q.ldq[w_idx].uop);
    } else {
      LSU_glue_io::store_io_dmem_req_bits_0_bits_uop(out, null_micro_op());
      if (t.wf_hella_incoming || t.wf_hella_wakeup) {
        out.io_dmem_req_bits_0_bits_uop_mem_size = 3;
      }
    }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 30 outputs:
    // lsu.scala:191-225 Dispatch way 1 indices & full flags
    t.dis_ld_0 = in.io_core_dis_uops_0_valid && in.io_core_dis_uops_0_bits_uses_ldq && !in.io_core_dis_uops_0_bits_exception;
    t.dis_st_0 = in.io_core_dis_uops_0_valid && in.io_core_dis_uops_0_bits_uses_stq && !in.io_core_dis_uops_0_bits_exception;
    t.ld_enq_1 = t.dis_ld_0 ? wrap_inc<kNumLdq>(q.ldq_tail) : q.ldq_tail;
    t.st_enq_1 = t.dis_st_0 ? wrap_inc<kNumStq>(q.stq_tail) : q.stq_tail;
    out.io_core_dis_ldq_idx_1 = t.ld_enq_1;
    out.io_core_dis_stq_idx_1 = t.st_enq_1;
    out.io_core_ldq_full_1    = (wrap_inc<kNumLdq>(t.ld_enq_1) == q.ldq_head);
    out.io_core_stq_full_1    = (wrap_inc<kNumStq>(t.st_enq_1) == q.stq_head);

    // lsu.scala:231, 718 DMEM force_order
    out.io_dmem_force_order = t.store_needs_order || (in.io_core_fence_dmem != 0);

    // lsu.scala:421-425, 450-505 DTLB response -> DMEM req valid & addr
    t.exe_tlb_miss        = t.exe_tlb_valid && (in.dtlb__io_resp_0_miss != 0);
    t.exe_tlb_uncacheable = !in.dtlb__io_resp_0_cacheable;
    t.exe_tlb_paddr       = uint64_t(in.dtlb__io_resp_0_paddr & ~((1u << kCorePgIdxBits) - 1u)) |
                            (t.exe_tlb_vaddr & ((1ull << kCorePgIdxBits) - 1ull));

    bool dmem_req_v = false;
    uint64_t dmem_req_addr = 0;
    if (t.wf_load_incoming || t.wf_load_retry) {
      dmem_req_v    = !t.exe_tlb_miss && !t.exe_tlb_uncacheable;
      dmem_req_addr = t.exe_tlb_paddr;
    } else if (t.wf_store_commit) {
      dmem_req_v    = true;
      dmem_req_addr = q.stq[q.stq_execute_head].addr;
    } else if (t.wf_load_wakeup) {
      dmem_req_v    = true;
      dmem_req_addr = q.ldq[q.ldq_wakeup_idx].addr;
    } else if (t.wf_hella_incoming) {
      dmem_req_v    = !in.io_hellacache_s1_kill;
      dmem_req_addr = t.exe_tlb_paddr;
    } else if (t.wf_hella_wakeup) {
      dmem_req_v    = true;
      dmem_req_addr = uint64_t(q.hella_paddr);
    }
    t.dmem_req_addr = dmem_req_addr;
    t.dmem_req_fire = dmem_req_v && (in.io_dmem_req_ready != 0);
    out.io_dmem_req_bits_0_valid     = dmem_req_v;
    out.io_dmem_req_valid            = dmem_req_v;
    out.io_dmem_req_bits_0_bits_addr = dmem_req_addr;

    // lsu.scala:770 HellaCache response valid
    out.io_hellacache_resp_valid =
        (q.hella_state == kHWait) && in.io_dmem_resp_0_valid && in.io_dmem_resp_0_bits_is_hella;

    // lsu.scala:583-674 LCAM searches (LD-LD, ST-LD ordering & LD-ST forwarding) -> s1_kill
    Q::LdqMask nacking_loads = 0;
    if (in.io_dmem_nack_0_valid && !in.io_dmem_nack_0_bits_is_hella && in.io_dmem_nack_0_bits_uop_uses_ldq) {
      nacking_loads = Q::LdqMask(chisel::onehot(in.io_dmem_nack_0_bits_uop_ldq_idx));
    }
    t.nacking_loads = nacking_loads;

    const bool do_st_search  = (q.fired_stad_incoming || q.fired_sta_incoming || q.fired_sta_retry) && !q.mem_tlb_miss;
    const bool do_ld_search  = ((q.fired_load_incoming || q.fired_load_retry) && !q.mem_tlb_miss) || q.fired_load_wakeup;
    const bool do_rel_search = (q.fired_release != 0);

    const uint64_t lcam_addr =
        (q.fired_stad_incoming || q.fired_sta_incoming || q.fired_sta_retry) ? uint64_t(q.lcam_tlb_paddr) :
        q.fired_release ? uint64_t(q.lcam_release_addr) : q.mem_paddr;
    const uint8_t lcam_ldq_idx =
        q.fired_load_incoming ? q.mem_incoming_uop_ldq_idx :
        q.fired_load_wakeup   ? q.lcam_ldq_wakeup_idx :
        q.fired_load_retry    ? q.lcam_ldq_retry_idx : uint8_t(0);
    const uint8_t lcam_stq_idx =
        (q.fired_stad_incoming || q.fired_sta_incoming) ? q.mem_incoming_uop_stq_idx :
        q.fired_sta_retry ? q.lcam_stq_retry_idx : uint8_t(0);

    Q::MemLdqSnap mem_ldq_e{};
    if (q.fired_load_incoming)      mem_ldq_e = q.mem_ldq_incoming;
    else if (q.fired_load_retry)    mem_ldq_e = q.mem_ldq_retry;
    else if (q.fired_load_wakeup)   mem_ldq_e = q.mem_ldq_wakeup;

    Q::MemStqSnap mem_stq_e{};
    if (q.fired_stad_incoming || q.fired_sta_incoming) mem_stq_e = q.mem_stq_incoming;
    else if (q.fired_sta_retry)                        mem_stq_e = q.mem_stq_retry;

    const uint8_t  lcam_uop_mem_size = do_st_search ? mem_stq_e.mem_size : (do_ld_search ? mem_ldq_e.mem_size : uint8_t(0));
    const uint8_t  lcam_uop_stq_idx  = do_st_search ? mem_stq_e.stq_idx  : (do_ld_search ? mem_ldq_e.stq_idx  : uint8_t(0));
    const uint16_t lcam_uop_br_mask  = do_st_search ? mem_stq_e.br_mask  : (do_ld_search ? mem_ldq_e.br_mask  : uint16_t(0));
    const uint8_t  lcam_mask         = gen_byte_mask(lcam_addr, lcam_uop_mem_size);
    const Q::StqMask lcam_st_dep     = mem_ldq_e.st_dep_mask;

    t.lcam_addr        = lcam_addr;
    t.lcam_ldq_idx     = lcam_ldq_idx;
    t.lcam_uop_stq_idx = lcam_uop_stq_idx;
    t.lcam_uop_br_mask = lcam_uop_br_mask;

    bool can_forward = (q.fired_load_incoming || q.fired_load_retry)
        ? !q.mem_tlb_uncacheable
        : !chisel::bit(q.ldq_addr_is_uncacheable, lcam_ldq_idx);

    Q::LdqMask s1_set_execute = q.s1_executing_loads;
    Q::LdqMask observed_set = 0;
    Q::LdqMask failed_loads = 0;
    bool s1_kill = false;

    if (do_rel_search) {
      const uint64_t rel_blk = lcam_addr & kBlockAddrMask;
      chisel::for_each_set(q.ldq_valid & q.ldq_addr_valid, [&](unsigned i) {
        if ((q.ldq[i].addr & kBlockAddrMask) == rel_blk) {
          observed_set = Q::LdqMask(observed_set | chisel::onehot(i));
        }
      });
    } else if (do_st_search) {
      const uint64_t st_dw = lcam_addr & kDwordAddrMask;
      const Q::LdqMask active_ld = q.ldq_valid & q.ldq_addr_valid & ~q.ldq_addr_is_virtual;
      chisel::for_each_set(active_ld, [&](unsigned i) {
        const bool l_is_fwd = q.wb_forward_valid && (q.wb_forward_ldq_idx == i);
        if (!chisel::bit(q.ldq_executed | q.ldq_succeeded, i) && !l_is_fwd) return;
        const auto& le = q.ldq[i];
        if (!chisel::bit(le.st_dep_mask, lcam_stq_idx)) return;
        if ((le.addr & kDwordAddrMask) != st_dw) return;
        if ((gen_byte_mask(le.addr, le.uop.mem_size) & lcam_mask) == 0) return;
        const uint8_t l_fwd_stq = l_is_fwd ? q.wb_forward_stq_idx : le.forward_stq_idx;
        const bool fwd_older = is_older(l_fwd_stq, lcam_stq_idx, le.youngest_stq_idx);
        if (!chisel::bit(q.ldq_forward_std_val, i) || ((l_fwd_stq != lcam_stq_idx) && fwd_older)) {
          failed_loads = Q::LdqMask(failed_loads | chisel::onehot(i));
        }
      });
    } else if (do_ld_search) {
      const uint64_t ld_dw = lcam_addr & kDwordAddrMask;
      const Q::LdqMask active_ld = q.ldq_valid & q.ldq_addr_valid & ~q.ldq_addr_is_virtual;
      const Q::LdqMask nacked_any = Q::LdqMask(nacking_loads | q.prev_nacking_loads);
      chisel::for_each_set(active_ld, [&](unsigned i) {
        const auto& le = q.ldq[i];
        if ((le.addr & kDwordAddrMask) != ld_dw) return;
        if ((gen_byte_mask(le.addr, le.uop.mem_size) & lcam_mask) == 0) return;
        if (is_older(lcam_ldq_idx, uint8_t(i), q.ldq_head)) {
          const bool l_is_fwd = q.wb_forward_valid && (q.wb_forward_ldq_idx == i);
          if ((chisel::bit(q.ldq_executed | q.ldq_succeeded, i) || l_is_fwd) &&
              !chisel::bit(q.s1_executing_loads, i) && chisel::bit(q.ldq_observed, i)) {
            failed_loads = Q::LdqMask(failed_loads | chisel::onehot(i));
          }
        } else if (lcam_ldq_idx != i) {
          if (!chisel::bit(q.ldq_executed | q.ldq_succeeded, i) || chisel::bit(nacked_any, i)) {
            s1_set_execute = Q::LdqMask(s1_set_execute & ~chisel::onehot(lcam_ldq_idx));
            s1_kill = (q.s1_dmem_req_fire != 0);
            can_forward = false;
          }
        }
      });
    }

    // lsu.scala:645-672 LD-ST CAM search
    Q::StqMask ldst_addr_matches = 0;
    Q::StqMask ldst_fwd_matches  = 0;
    if (do_ld_search) {
      const uint64_t ld_paddr_dw = lcam_addr & kPAddrDwordMask;
      chisel::for_each_set(q.stq_valid & lcam_st_dep, [&](unsigned i) {
        const auto& se = q.stq[i];
        const bool dw_match = chisel::bit(q.stq_addr_valid & ~q.stq_addr_is_virtual, i) &&
                              ((se.addr & kPAddrDwordMask) == ld_paddr_dw);
        const uint8_t wmask = gen_byte_mask(se.addr, se.uop.mem_size);
        const uint8_t ov = lcam_mask & wmask;
        if ((ov == lcam_mask) && !se.uop.is_fence && !se.uop.is_amo && dw_match && can_forward) {
          ldst_addr_matches = Q::StqMask(ldst_addr_matches | chisel::onehot(i));
          ldst_fwd_matches  = Q::StqMask(ldst_fwd_matches  | chisel::onehot(i));
          s1_kill = (q.s1_dmem_req_fire != 0);
          s1_set_execute = Q::LdqMask(s1_set_execute & ~chisel::onehot(lcam_ldq_idx));
        } else if ((ov != 0) && dw_match) {
          ldst_addr_matches = Q::StqMask(ldst_addr_matches | chisel::onehot(i));
          s1_kill = (q.s1_dmem_req_fire != 0);
          s1_set_execute = Q::LdqMask(s1_set_execute & ~chisel::onehot(lcam_ldq_idx));
        } else if (se.uop.is_fence || se.uop.is_amo) {
          ldst_addr_matches = Q::StqMask(ldst_addr_matches | chisel::onehot(i));
          s1_kill = (q.s1_dmem_req_fire != 0);
          s1_set_execute = Q::LdqMask(s1_set_execute & ~chisel::onehot(lcam_ldq_idx));
        }
      });
    }
    t.observed_set         = observed_set;
    t.failed_loads         = failed_loads;
    t.s1_set_execute       = s1_set_execute;
    t.ldst_addr_matches    = ldst_addr_matches;
    t.ldst_forward_matches = ldst_fwd_matches;
    out.io_dmem_s1_kill_0  = s1_kill;

    // lsu.scala:725-835 Writeback (DMEM response & ST->LD forwarding) + ld_miss
    bool iresp_valid = false, fresp_valid = false;
    bool dmem_resp_fired = false;
    uint8_t iresp_ldq_idx = 0;

    // Payloads are dc when valid=0 (gen/LSU_glue_dc.h), zero-init for cleanliness
    const boom::MicroOp zero_uop{};
    LSU_glue_io::store_io_core_exe_0_iresp_bits_uop(out, zero_uop);
    LSU_glue_io::store_io_core_exe_0_fresp_bits_uop(out, zero_uop);
    out.io_core_exe_0_iresp_bits_data = 0;
    out.io_core_exe_0_fresp_bits_data = 0;

    if (in.io_dmem_resp_0_valid && in.io_dmem_resp_0_bits_uop_uses_ldq) {
      const auto& u = q.ldq[in.io_dmem_resp_0_bits_uop_ldq_idx].uop;
      iresp_valid = (u.dst_rtype == boom::RT_FIX);
      fresp_valid = (u.dst_rtype == boom::RT_FLT);
      dmem_resp_fired = true;
      t.dmem_resp_ld_succ = iresp_valid || fresp_valid;
      iresp_ldq_idx = u.ldq_idx;
      LSU_glue_io::store_io_core_exe_0_iresp_bits_uop(out, u);
      LSU_glue_io::store_io_core_exe_0_fresp_bits_uop(out, u);
      out.io_core_exe_0_iresp_bits_data = in.io_dmem_resp_0_bits_data;
      out.io_core_exe_0_fresp_bits_data = llmcpp::u128(in.io_dmem_resp_0_bits_data);
    } else if (in.io_dmem_resp_0_valid && in.io_dmem_resp_0_bits_uop_uses_stq && in.io_dmem_resp_0_bits_uop_is_amo) {
      const auto& u = q.stq[in.io_dmem_resp_0_bits_uop_stq_idx].uop;
      iresp_valid = true;
      dmem_resp_fired = true;
      iresp_ldq_idx = u.ldq_idx;
      LSU_glue_io::store_io_core_exe_0_iresp_bits_uop(out, u);
      out.io_core_exe_0_iresp_bits_data = in.io_dmem_resp_0_bits_data;
    }

    if (!dmem_resp_fired && q.wb_forward_valid) {
      const uint8_t f_idx = q.wb_forward_ldq_idx;
      const uint8_t s_idx = q.wb_forward_stq_idx;
      const auto& fu = q.ldq[f_idx].uop;
      const auto& se = q.stq[s_idx];
      const bool data_ready = chisel::bit(q.stq_data_valid, s_idx);
      const bool live = !is_killed_by_branch(in.io_core_brupdate_b1_mispredict_mask, fu.br_mask);
      const uint64_t ld_data = load_gen_data(
          fu.mem_size, fu.mem_signed != 0, q.wb_forward_ld_addr,
          store_gen_data(se.uop.mem_size, se.data));
      t.wb_fwd_succeed = data_ready && live;
      iresp_valid = (fu.dst_rtype == boom::RT_FIX) && t.wb_fwd_succeed;
      fresp_valid = (fu.dst_rtype == boom::RT_FLT) && t.wb_fwd_succeed;
      iresp_ldq_idx = fu.ldq_idx;
      LSU_glue_io::store_io_core_exe_0_iresp_bits_uop(out, fu);
      LSU_glue_io::store_io_core_exe_0_fresp_bits_uop(out, fu);
      out.io_core_exe_0_iresp_bits_data = ld_data;
      out.io_core_exe_0_fresp_bits_data = llmcpp::u128(ld_data);
    }

    out.io_core_exe_0_iresp_valid = iresp_valid;
    out.io_core_exe_0_fresp_valid = fresp_valid;
    out.io_core_ld_miss = q.spec_ld_wakeup_d1 &&
                          !(iresp_valid && (iresp_ldq_idx == q.spec_ld_wakeup_ldq_idx_d1));
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const uint16_t mispred_mask = in.io_core_brupdate_b1_mispredict_mask;
    const uint16_t resolve_mask = in.io_core_brupdate_b1_resolve_mask;

    // ------------------------------------------------------------------
    // 1. LDQ/STQ updates in exact lsu.scala Chisel last-connect order
    // ------------------------------------------------------------------
    Q::LdqMask ldq_v   = q.ldq_valid;
    Q::LdqMask ldq_av  = q.ldq_addr_valid;
    Q::LdqMask ldq_avt = q.ldq_addr_is_virtual;
    Q::LdqMask ldq_auc = q.ldq_addr_is_uncacheable;
    Q::LdqMask ldq_ex  = q.ldq_executed;
    Q::LdqMask ldq_su  = q.ldq_succeeded;
    Q::LdqMask ldq_of  = q.ldq_order_fail;
    Q::LdqMask ldq_ob  = q.ldq_observed;
    Q::LdqMask ldq_fv  = q.ldq_forward_std_val;

    Q::StqMask stq_v   = q.stq_valid;
    Q::StqMask stq_av  = q.stq_addr_valid;
    Q::StqMask stq_avt = q.stq_addr_is_virtual;
    Q::StqMask stq_dv  = q.stq_data_valid;
    Q::StqMask stq_cm  = q.stq_committed;
    Q::StqMask stq_su  = q.stq_succeeded;

    // lsu.scala:175 Clear stq_head bit from all LDQ st_dep_masks on clear_store
    Q::StqMask next_live_st = q.live_store_mask;
    if (t.clear_store) {
      const Q::StqMask clr_bit = Q::StqMask(chisel::onehot(q.stq_head));
      next_live_st = Q::StqMask(next_live_st & ~clr_bit);
      for (int i = 0; i < kNumLdq; ++i) {
        if (q.ldq[i].st_dep_mask & clr_bit) {
          d.ldq.at(i).st_dep_mask = Q::StqMask(q.ldq[i].st_dep_mask & ~clr_bit);
        }
      }
    }

    // lsu.scala:191-228 Dispatch enqueue (ways 0 and 1)
    if (t.dis_ld_0) {
      const uint8_t idx = q.ldq_tail;
      auto& e = d.ldq.at(idx);
      e.uop = boom::MicroOp{};
      LSU_glue_io::load_io_core_dis_uops_0_bits(in, e.uop);
      e.youngest_stq_idx = q.stq_tail;
      e.st_dep_mask = next_live_st;
      set_bit(ldq_v, idx, true);
      set_bit(ldq_av, idx, false);
      set_bit(ldq_ex, idx, false);
      set_bit(ldq_su, idx, false);
      set_bit(ldq_of, idx, false);
      set_bit(ldq_ob, idx, false);
      set_bit(ldq_fv, idx, false);
    } else if (t.dis_st_0) {
      const uint8_t idx = q.stq_tail;
      auto& e = d.stq.at(idx);
      e.uop = boom::MicroOp{};
      LSU_glue_io::load_io_core_dis_uops_0_bits(in, e.uop);
      set_bit(stq_v, idx, true);
      set_bit(stq_av, idx, false);
      set_bit(stq_dv, idx, false);
      set_bit(stq_cm, idx, false);
      set_bit(stq_su, idx, false);
    }
    if (t.dis_st_0) next_live_st = Q::StqMask(next_live_st | chisel::onehot(q.stq_tail));

    const bool dis_ld_1 = in.io_core_dis_uops_1_valid && in.io_core_dis_uops_1_bits_uses_ldq && !in.io_core_dis_uops_1_bits_exception;
    const bool dis_st_1 = in.io_core_dis_uops_1_valid && in.io_core_dis_uops_1_bits_uses_stq && !in.io_core_dis_uops_1_bits_exception;
    if (dis_ld_1) {
      const uint8_t idx = t.ld_enq_1;
      auto& e = d.ldq.at(idx);
      e.uop = boom::MicroOp{};
      LSU_glue_io::load_io_core_dis_uops_1_bits(in, e.uop);
      e.youngest_stq_idx = t.st_enq_1;
      e.st_dep_mask = next_live_st;
      set_bit(ldq_v, idx, true);
      set_bit(ldq_av, idx, false);
      set_bit(ldq_ex, idx, false);
      set_bit(ldq_su, idx, false);
      set_bit(ldq_of, idx, false);
      set_bit(ldq_ob, idx, false);
      set_bit(ldq_fv, idx, false);
    } else if (dis_st_1) {
      const uint8_t idx = t.st_enq_1;
      auto& e = d.stq.at(idx);
      e.uop = boom::MicroOp{};
      LSU_glue_io::load_io_core_dis_uops_1_bits(in, e.uop);
      set_bit(stq_v, idx, true);
      set_bit(stq_av, idx, false);
      set_bit(stq_dv, idx, false);
      set_bit(stq_cm, idx, false);
      set_bit(stq_su, idx, false);
    }
    if (dis_st_1) next_live_st = Q::StqMask(next_live_st | chisel::onehot(t.st_enq_1));

    d.ldq_tail = dis_ld_1 ? wrap_inc<kNumLdq>(t.ld_enq_1) : t.ld_enq_1;
    d.stq_tail = dis_st_1 ? wrap_inc<kNumStq>(t.st_enq_1) : t.st_enq_1;

    // lsu.scala:427-440 Memory exception marks uop.exception in LDQ/STQ
    if (q.mem_xcpt_valid) {
      if (q.mem_xcpt_uop_uses_ldq) d.ldq.at(q.mem_xcpt_uop_ldq_idx).uop.exception = 1;
      else                         d.stq.at(q.mem_xcpt_uop_stq_idx).uop.exception = 1;
    }

    // lsu.scala:475-486 Store commit advances stq_execute_head & clears succeeded
    if (t.wf_store_commit) {
      if (t.dmem_req_fire) d.stq_execute_head = wrap_inc<kNumStq>(q.stq_execute_head);
      set_bit(stq_su, q.stq_execute_head, false);
    }

    // lsu.scala:382-388 TLB exception detection (used for mem_xcpt and stq.addr.valid)
    const bool ma_ld = t.wf_load_incoming && in.io_core_exe_0_req_bits_mxcpt_valid;
    const bool ma_st = (t.wf_sta_incoming || t.wf_stad_incoming) && in.io_core_exe_0_req_bits_mxcpt_valid;
    const bool tlb_hit = t.exe_tlb_valid && !in.dtlb__io_resp_0_miss;
    const bool pf_ld = tlb_hit && in.dtlb__io_resp_0_pf_ld && t.exe_tlb_uop_uses_ldq;
    const bool pf_st = tlb_hit && in.dtlb__io_resp_0_pf_st && t.exe_tlb_uop_uses_stq;
    const bool ae_ld = tlb_hit && in.dtlb__io_resp_0_ae_ld && t.exe_tlb_uop_uses_ldq;
    const bool ae_st = tlb_hit && in.dtlb__io_resp_0_ae_st && t.exe_tlb_uop_uses_stq;

    // lsu.scala:510-536 Write translated addr into LDQ / STQ
    if (t.wf_load_incoming || t.wf_load_retry) {
      const uint8_t idx = t.wf_load_incoming ? in.io_core_exe_0_req_bits_uop_ldq_idx : q.ldq_retry_idx;
      auto& e = d.ldq.at(idx);
      e.addr     = t.exe_tlb_miss ? t.exe_tlb_vaddr : t.exe_tlb_paddr;
      e.uop.pdst = t.exe_tlb_uop_pdst;
      set_bit(ldq_av,  idx, true);
      set_bit(ldq_avt, idx, t.exe_tlb_miss);
      set_bit(ldq_auc, idx, t.exe_tlb_uncacheable && !t.exe_tlb_miss);
    }
    if (t.wf_sta_incoming || t.wf_stad_incoming || t.wf_sta_retry) {
      const uint8_t idx = (t.wf_sta_incoming || t.wf_stad_incoming) ? in.io_core_exe_0_req_bits_uop_stq_idx : q.stq_retry_idx;
      auto& e = d.stq.at(idx);
      e.addr     = t.exe_tlb_miss ? t.exe_tlb_vaddr : t.exe_tlb_paddr;
      e.uop.pdst = t.exe_tlb_uop_pdst;
      set_bit(stq_av,  idx, !pf_st);
      set_bit(stq_avt, idx, t.exe_tlb_miss);
    }

    // lsu.scala:539-550 Write store data into STQ (int or fp)
    const bool fp_stdata_fire = in.io_core_fp_stdata_valid && !t.wf_std_incoming && !t.wf_stad_incoming;
    if (t.wf_std_incoming || t.wf_stad_incoming || fp_stdata_fire) {
      const bool from_exe = t.wf_std_incoming || t.wf_stad_incoming;
      const uint8_t sidx = from_exe ? in.io_core_exe_0_req_bits_uop_stq_idx : in.io_core_fp_stdata_bits_uop_stq_idx;
      set_bit(stq_dv, sidx, true);
      d.stq.at(sidx).data = from_exe ? in.io_core_exe_0_req_bits_data : in.io_core_fp_stdata_bits_data;
    }

    // lsu.scala:604-677 LCAM observed, order_fail, and executed bit updates
    ldq_ob = Q::LdqMask(ldq_ob | t.observed_set);
    ldq_of = Q::LdqMask(ldq_of | t.failed_loads);
    ldq_ex = Q::LdqMask(ldq_ex | t.s1_set_execute);

    // lsu.scala:740-810 DMEM nack, DMEM resp, and WB forwarding updates
    if (in.io_dmem_nack_0_valid && !in.io_dmem_nack_0_bits_is_hella) {
      if (in.io_dmem_nack_0_bits_uop_uses_ldq) {
        ldq_ex = Q::LdqMask(ldq_ex & ~t.nacking_loads);
      } else if (is_older(in.io_dmem_nack_0_bits_uop_stq_idx, q.stq_execute_head, q.stq_head)) {
        d.stq_execute_head = in.io_dmem_nack_0_bits_uop_stq_idx;
      }
    }
    if (in.io_dmem_resp_0_valid) {
      if (in.io_dmem_resp_0_bits_uop_uses_ldq) {
        set_bit(ldq_su, in.io_dmem_resp_0_bits_uop_ldq_idx, t.dmem_resp_ld_succ);
      } else if (in.io_dmem_resp_0_bits_uop_uses_stq) {
        set_bit(stq_su, in.io_dmem_resp_0_bits_uop_stq_idx, true);
      }
    }
    if (t.wb_fwd_succeed) {
      const uint8_t f_idx = q.wb_forward_ldq_idx;
      set_bit(ldq_su, f_idx, true);
      set_bit(ldq_fv, f_idx, true);
      d.ldq.at(f_idx).forward_stq_idx = q.wb_forward_stq_idx;
    }

    // lsu.scala:840-874 Kill speculated STQ/LDQ entries & update br_masks
    Q::StqMask st_brkilled = 0;
    if (resolve_mask || mispred_mask) {
      chisel::for_each_set(q.stq_valid, [&](unsigned i) {
        const uint16_t bm = q.stq[i].uop.br_mask;
        if (bm & resolve_mask) d.stq.at(i).uop.br_mask = get_new_br_mask(resolve_mask, bm);
        if (is_killed_by_branch(mispred_mask, bm)) {
          set_bit(stq_v,  uint8_t(i), false);
          set_bit(stq_av, uint8_t(i), false);
          set_bit(stq_dv, uint8_t(i), false);
          st_brkilled = Q::StqMask(st_brkilled | chisel::onehot(i));
        }
      });
      chisel::for_each_set(q.ldq_valid, [&](unsigned i) {
        const uint16_t bm = q.ldq[i].uop.br_mask;
        if (bm & resolve_mask) d.ldq.at(i).uop.br_mask = get_new_br_mask(resolve_mask, bm);
        if (is_killed_by_branch(mispred_mask, bm)) {
          set_bit(ldq_v,  uint8_t(i), false);
          set_bit(ldq_av, uint8_t(i), false);
        }
      });
    }
    if (in.io_core_brupdate_b2_mispredict && !in.io_core_exception) {
      d.stq_tail = in.io_core_brupdate_b2_uop_stq_idx;
      d.ldq_tail = in.io_core_brupdate_b2_uop_ldq_idx;
    }

    // lsu.scala:885-925 Commit dequeue (coreWidth = 2)
    uint8_t tmp_st_ch = q.stq_commit_head;
    uint8_t tmp_ld_h  = q.ldq_head;
    const uint8_t c_val[2] = {in.io_core_commit_valids_0, in.io_core_commit_valids_1};
    const uint8_t c_st[2]  = {in.io_core_commit_uops_0_uses_stq, in.io_core_commit_uops_1_uses_stq};
    const uint8_t c_ld[2]  = {in.io_core_commit_uops_0_uses_ldq, in.io_core_commit_uops_1_uses_ldq};
    for (int w = 0; w < boom_cfg::kDecodeWidth; ++w) {
      const bool commit_st = c_val[w] && c_st[w];
      const bool commit_ld = c_val[w] && c_ld[w];
      if (commit_st) {
        set_bit(stq_cm, tmp_st_ch, true);
        tmp_st_ch = wrap_inc<kNumStq>(tmp_st_ch);
      } else if (commit_ld) {
        set_bit(ldq_v,  tmp_ld_h, false);
        set_bit(ldq_av, tmp_ld_h, false);
        set_bit(ldq_ex, tmp_ld_h, false);
        set_bit(ldq_su, tmp_ld_h, false);
        set_bit(ldq_of, tmp_ld_h, false);
        set_bit(ldq_fv, tmp_ld_h, false);
      }
      if (commit_ld) tmp_ld_h = wrap_inc<kNumLdq>(tmp_ld_h);
    }
    d.stq_commit_head = tmp_st_ch;
    d.ldq_head        = tmp_ld_h;

    // lsu.scala:936-950 Clear committed & completed store at stq_head
    if (t.clear_store) {
      set_bit(stq_v,  q.stq_head, false);
      set_bit(stq_av, q.stq_head, false);
      set_bit(stq_dv, q.stq_head, false);
      set_bit(stq_su, q.stq_head, false);
      set_bit(stq_cm, q.stq_head, false);
      d.stq_head = wrap_inc<kNumStq>(q.stq_head);
      if (q.stq[q.stq_head].uop.is_fence) {
        d.stq_execute_head = wrap_inc<kNumStq>(q.stq_execute_head);
      }
    }

    // lsu.scala:1005-1055 Reset & Exception flush
    Q::StqMask st_exc_killed = 0;
    if (in.reset || in.io_core_exception) {
      d.ldq_head = 0;
      d.ldq_tail = 0;
      ldq_v  = 0;
      ldq_av = 0;
      ldq_ex = 0;
      if (in.reset) {
        d.stq_head = 0;
        d.stq_tail = 0;
        d.stq_commit_head  = 0;
        d.stq_execute_head = 0;
        stq_v  = 0;
        stq_av = 0;
        stq_dv = 0;
        const boom::MicroOp nu = null_micro_op();
        for (int i = 0; i < kNumStq; ++i) d.stq.at(i).uop = nu;
      } else {
        d.stq_tail = q.stq_commit_head;
        st_exc_killed = Q::StqMask((~q.stq_committed & ~q.stq_succeeded) & chisel::low_mask(kNumStq));
        stq_v  = Q::StqMask(stq_v  & ~st_exc_killed);
        stq_av = Q::StqMask(stq_av & ~st_exc_killed);
        stq_dv = Q::StqMask(stq_dv & ~st_exc_killed);
      }
    }

    d.ldq_valid               = ldq_v;
    d.ldq_addr_valid          = ldq_av;
    d.ldq_addr_is_virtual     = ldq_avt;
    d.ldq_addr_is_uncacheable = ldq_auc;
    d.ldq_executed            = ldq_ex;
    d.ldq_succeeded           = ldq_su;
    d.ldq_order_fail          = ldq_of;
    d.ldq_observed            = ldq_ob;
    d.ldq_forward_std_val     = ldq_fv;

    d.stq_valid           = stq_v;
    d.stq_addr_valid      = stq_av;
    d.stq_addr_is_virtual = stq_avt;
    d.stq_data_valid      = stq_dv;
    d.stq_committed       = stq_cm;
    d.stq_succeeded       = stq_su;

    d.live_store_mask = in.reset ? Q::StqMask(0)
                                 : Q::StqMask(next_live_st & ~st_brkilled & ~st_exc_killed);

    // ------------------------------------------------------------------
    // 2. Scheduling, pipeline, forwarding, exception, and HellaCache regs
    // ------------------------------------------------------------------
    Q::LdqMask block_load_mask = 0;
    if (t.wf_load_wakeup)        block_load_mask = Q::LdqMask(chisel::onehot(q.ldq_wakeup_idx));
    else if (t.wf_load_incoming) block_load_mask = Q::LdqMask(chisel::onehot(in.io_core_exe_0_req_bits_uop_ldq_idx));
    else if (t.wf_load_retry)    block_load_mask = Q::LdqMask(chisel::onehot(q.ldq_retry_idx));
    d.p1_block_load_mask = block_load_mask;
    d.p2_block_load_mask = q.p1_block_load_mask;

    const Q::LdqMask blocked = Q::LdqMask(block_load_mask | q.p1_block_load_mask);
    d.ldq_retry_idx  = age_priority_encoder<kNumLdq>(q.ldq_addr_valid & q.ldq_addr_is_virtual & ~blocked, q.ldq_head);
    d.stq_retry_idx  = age_priority_encoder<kNumStq>(q.stq_addr_valid & q.stq_addr_is_virtual, q.stq_commit_head);
    d.ldq_wakeup_idx = age_priority_encoder<kNumLdq>(
        q.ldq_addr_valid & ~q.ldq_executed & ~q.ldq_succeeded & ~q.ldq_addr_is_virtual & ~blocked, q.ldq_head);
    d.dtlb_miss_rdy = in.dtlb__io_miss_rdy;

    // Mem-stage exception regs (lsu.scala:387-397)
    d.mem_xcpt_valid = (pf_ld || pf_st || ae_ld || ae_st || ma_ld || ma_st) &&
                       !in.io_core_exception &&
                       !is_killed_by_branch(mispred_mask, t.exe_tlb_uop_br_mask);
    d.mem_xcpt_uop_br_mask  = get_new_br_mask(resolve_mask, t.exe_tlb_uop_br_mask);
    d.mem_xcpt_uop_rob_idx  = t.exe_tlb_uop_rob_idx;
    d.mem_xcpt_uop_ldq_idx  = t.exe_tlb_uop_ldq_idx;
    d.mem_xcpt_uop_stq_idx  = t.exe_tlb_uop_stq_idx;
    d.mem_xcpt_uop_uses_ldq = t.exe_tlb_uop_uses_ldq;
    d.mem_xcpt_uop_uses_stq = t.exe_tlb_uop_uses_stq;
    d.mem_xcpt_cause = ma_ld ? kCauseMisalignedLoad :
                       ma_st ? kCauseMisalignedStore :
                       pf_ld ? kCauseLoadPageFault :
                       pf_st ? kCauseStorePageFault :
                       ae_ld ? kCauseLoadAccess : kCauseStoreAccess;
    d.mem_xcpt_vaddr = t.exe_tlb_vaddr;

    // Executing loads s0 -> s1 (lsu.scala:456-490)
    Q::LdqMask s0_exec = 0;
    if (t.dmem_req_fire) {
      if (t.wf_load_incoming)    s0_exec = Q::LdqMask(chisel::onehot(in.io_core_exe_0_req_bits_uop_ldq_idx));
      else if (t.wf_load_retry)  s0_exec = Q::LdqMask(chisel::onehot(q.ldq_retry_idx));
      else if (t.wf_load_wakeup) s0_exec = Q::LdqMask(chisel::onehot(q.ldq_wakeup_idx));
    }
    d.s1_executing_loads = s0_exec;
    d.s1_dmem_req_fire   = t.dmem_req_fire;
    d.prev_nacking_loads = t.nacking_loads;

    // Execute -> Mem pipeline regs (lsu.scala:555-580)
    const bool exe_killed  = is_killed_by_branch(mispred_mask, in.io_core_exe_0_req_bits_uop_br_mask);
    const bool stdf_killed = is_killed_by_branch(mispred_mask, in.io_core_fp_stdata_bits_uop_br_mask);
    d.fired_load_incoming = t.wf_load_incoming && !exe_killed;
    d.fired_stad_incoming = t.wf_stad_incoming && !exe_killed;
    d.fired_sta_incoming  = t.wf_sta_incoming  && !exe_killed;
    d.fired_std_incoming  = t.wf_std_incoming  && !exe_killed;
    d.fired_stdf_incoming = fp_stdata_fire     && !stdf_killed;
    d.fired_sfence        = t.wf_sfence;
    d.fired_release       = t.wf_release;
    d.fired_load_retry    = t.wf_load_retry  && !is_killed_by_branch(mispred_mask, q.ldq[q.ldq_retry_idx].uop.br_mask);
    d.fired_sta_retry     = t.wf_sta_retry   && !is_killed_by_branch(mispred_mask, q.stq[q.stq_retry_idx].uop.br_mask);
    d.fired_load_wakeup   = t.wf_load_wakeup && !is_killed_by_branch(mispred_mask, q.ldq[q.ldq_wakeup_idx].uop.br_mask);

    d.mem_incoming_uop_br_mask = get_new_br_mask(resolve_mask, in.io_core_exe_0_req_bits_uop_br_mask);
    d.mem_incoming_uop_rob_idx = in.io_core_exe_0_req_bits_uop_rob_idx;
    d.mem_incoming_uop_ldq_idx = in.io_core_exe_0_req_bits_uop_ldq_idx;
    d.mem_incoming_uop_stq_idx = in.io_core_exe_0_req_bits_uop_stq_idx;
    d.mem_incoming_uop_pdst    = in.io_core_exe_0_req_bits_uop_pdst;
    d.mem_incoming_uop_fp_val  = in.io_core_exe_0_req_bits_uop_fp_val;

    d.mem_ldq_incoming = snap_ldq(q, in.io_core_exe_0_req_bits_uop_ldq_idx, resolve_mask);
    d.mem_ldq_wakeup   = snap_ldq(q, q.ldq_wakeup_idx, resolve_mask);
    d.mem_ldq_retry    = snap_ldq(q, q.ldq_retry_idx, resolve_mask);
    d.mem_stq_incoming = snap_stq(q, in.io_core_exe_0_req_bits_uop_stq_idx, mispred_mask, resolve_mask);
    d.mem_stq_retry    = snap_stq(q, q.stq_retry_idx, mispred_mask, resolve_mask);

    d.mem_stdf_uop_br_mask = get_new_br_mask(resolve_mask, in.io_core_fp_stdata_bits_uop_br_mask);
    d.mem_stdf_uop_rob_idx = in.io_core_fp_stdata_bits_uop_rob_idx;
    d.mem_stdf_uop_stq_idx = in.io_core_fp_stdata_bits_uop_stq_idx;

    d.mem_tlb_miss        = t.exe_tlb_miss;
    d.mem_tlb_uncacheable = t.exe_tlb_uncacheable;
    d.mem_paddr           = t.dmem_req_addr;
    d.lcam_tlb_paddr      = uint32_t(t.exe_tlb_paddr);
    d.lcam_release_addr   = in.io_dmem_release_bits_address;
    d.lcam_ldq_wakeup_idx = q.ldq_wakeup_idx;
    d.lcam_ldq_retry_idx  = q.ldq_retry_idx;
    d.lcam_stq_retry_idx  = q.stq_retry_idx;

    // ROB clr_bsy regs (lsu.scala:522-578)
    bool cb_v = false;
    uint8_t cb_rob = 0;
    uint16_t cb_br = 0;
    if (q.fired_stad_incoming) {
      cb_v   = q.mem_stq_incoming.valid && !q.mem_tlb_miss && !q.mem_stq_incoming.is_amo &&
               !is_killed_by_branch(mispred_mask, q.mem_stq_incoming.br_mask);
      cb_rob = q.mem_stq_incoming.rob_idx;
      cb_br  = get_new_br_mask(resolve_mask, q.mem_stq_incoming.br_mask);
    } else if (q.fired_sta_incoming) {
      cb_v   = q.mem_stq_incoming.valid && q.mem_stq_incoming.data_valid && !q.mem_tlb_miss &&
               !q.mem_stq_incoming.is_amo && !is_killed_by_branch(mispred_mask, q.mem_stq_incoming.br_mask);
      cb_rob = q.mem_stq_incoming.rob_idx;
      cb_br  = get_new_br_mask(resolve_mask, q.mem_stq_incoming.br_mask);
    } else if (q.fired_std_incoming) {
      cb_v   = q.mem_stq_incoming.valid && q.mem_stq_incoming.addr_valid && !q.mem_stq_incoming.addr_is_virtual &&
               !q.mem_stq_incoming.is_amo && !is_killed_by_branch(mispred_mask, q.mem_stq_incoming.br_mask);
      cb_rob = q.mem_stq_incoming.rob_idx;
      cb_br  = get_new_br_mask(resolve_mask, q.mem_stq_incoming.br_mask);
    } else if (q.fired_sfence) {
      cb_v   = true;
      cb_rob = q.mem_incoming_uop_rob_idx;
      cb_br  = get_new_br_mask(resolve_mask, q.mem_incoming_uop_br_mask);
    } else if (q.fired_sta_retry) {
      cb_v   = q.mem_stq_retry.valid && q.mem_stq_retry.data_valid && !q.mem_tlb_miss &&
               !q.mem_stq_retry.is_amo && !is_killed_by_branch(mispred_mask, q.mem_stq_retry.br_mask);
      cb_rob = q.mem_stq_retry.rob_idx;
      cb_br  = get_new_br_mask(resolve_mask, q.mem_stq_retry.br_mask);
    }
    d.clr_bsy_valid   = in.reset ? uint8_t(0) : uint8_t(cb_v);
    d.clr_bsy_rob_idx = cb_rob;
    d.clr_bsy_brmask  = cb_br;

    bool scb_v = false;
    uint8_t scb_rob = 0;
    uint16_t scb_br = 0;
    if (q.fired_stdf_incoming) {
      const uint8_t s_idx = q.mem_stdf_uop_stq_idx;
      scb_v   = chisel::bit(q.stq_valid & q.stq_addr_valid & ~q.stq_addr_is_virtual, s_idx) &&
                !q.stq[s_idx].uop.is_amo &&
                !is_killed_by_branch(mispred_mask, q.mem_stdf_uop_br_mask);
      scb_rob = q.mem_stdf_uop_rob_idx;
      scb_br  = get_new_br_mask(resolve_mask, q.mem_stdf_uop_br_mask);
    }
    d.stdf_clr_bsy_valid   = in.reset ? uint8_t(0) : uint8_t(scb_v);
    d.stdf_clr_bsy_rob_idx = scb_rob;
    d.stdf_clr_bsy_brmask  = scb_br;

    d.exc_d1 = in.io_core_exception;
    d.exc_d2 = q.exc_d1;

    // Forwarding age select & wb_forward regs (lsu.scala:675-695)
    const uint8_t fwd_idx = forwarding_age_logic<kNumStq>(t.ldst_addr_matches, t.lcam_uop_stq_idx);
    const bool mem_fwd_valid =
        chisel::bit(t.ldst_forward_matches, fwd_idx) &&
        !is_killed_by_branch(mispred_mask, t.lcam_uop_br_mask) &&
        !in.io_core_exception && !q.exc_d1;
    d.wb_forward_valid   = mem_fwd_valid;
    d.wb_forward_ldq_idx = t.lcam_ldq_idx;
    d.wb_forward_ld_addr = t.lcam_addr;
    d.wb_forward_stq_idx = fwd_idx;
    d.prev_ldst_conflict_nofwd = (t.ldst_addr_matches != 0) && !mem_fwd_valid;

    if (t.wf_store_commit || !t.can_fire_store_commit) {
      d.store_blocked_counter = 0;
    } else {
      d.store_blocked_counter = (q.store_blocked_counter == 15) ? uint8_t(15) : uint8_t(q.store_blocked_counter + 1);
    }

    // Ordering / mem exception arbitration (lsu.scala:695-712)
    const uint8_t l_idx = age_priority_encoder<kNumLdq>(t.failed_loads, q.ldq_head);
    const bool ld_xcpt_v = (t.failed_loads != 0);
    const auto& ld_xcpt_u = q.ldq[l_idx].uop;
    const bool use_mem_xcpt =
        (q.mem_xcpt_valid && is_older(q.mem_xcpt_uop_rob_idx, ld_xcpt_u.rob_idx, in.io_core_rob_head_idx)) ||
        !ld_xcpt_v;
    const uint16_t xcpt_br  = use_mem_xcpt ? q.mem_xcpt_uop_br_mask : ld_xcpt_u.br_mask;
    const uint8_t  xcpt_rob = use_mem_xcpt ? q.mem_xcpt_uop_rob_idx : ld_xcpt_u.rob_idx;
    d.r_xcpt_valid = in.reset ? uint8_t(0)
        : uint8_t((ld_xcpt_v || q.mem_xcpt_valid) && !in.io_core_exception &&
                  !is_killed_by_branch(mispred_mask, xcpt_br));
    d.r_xcpt_uop_br_mask = get_new_br_mask(resolve_mask, xcpt_br);
    d.r_xcpt_uop_rob_idx = xcpt_rob;
    d.r_xcpt_cause       = use_mem_xcpt ? q.mem_xcpt_cause : uint8_t(boom::MINI_EXCEPTION_MEM_ORDERING);
    d.r_xcpt_badvaddr    = q.mem_xcpt_vaddr;

    // Speculative load wakeup delay regs (lsu.scala:825-835)
    d.spec_ld_wakeup_d1         = t.spec_ld_wakeup_valid;
    d.spec_ld_wakeup_ldq_idx_d1 = q.mem_incoming_uop_ldq_idx;

    // HellaCache shim FSM (lsu.scala:740-790)
    if (t.wf_hella_incoming) d.hella_paddr = uint32_t(t.exe_tlb_paddr);
    if (q.hella_state == kHReady && in.io_hellacache_req_valid) {
      d.hella_req_addr = in.io_hellacache_req_bits_addr;
    } else if (q.hella_state == kHS1) {
      d.hella_xcpt_ae_ld = in.dtlb__io_resp_0_ae_ld;
      d.hella_xcpt_any   = (in.dtlb__io_resp_0_ma_ld || in.dtlb__io_resp_0_ma_st ||
                            in.dtlb__io_resp_0_pf_ld || in.dtlb__io_resp_0_pf_st ||
                            in.dtlb__io_resp_0_ae_ld || in.dtlb__io_resp_0_ae_st);
    }
    if (in.reset) {
      d.hella_state = kHReady;
    } else {
      switch (q.hella_state) {
        case kHReady:
          if (in.io_hellacache_req_valid) d.hella_state = kHS1;
          break;
        case kHS1: {
          const bool fired = t.wf_hella_incoming && t.dmem_req_fire;
          if (in.io_hellacache_s1_kill) d.hella_state = fired ? kHDead : kHReady;
          else                          d.hella_state = fired ? kHS2   : kHS2Nack;
          break;
        }
        case kHS2Nack:
          d.hella_state = kHReady;
          break;
        case kHS2:
          d.hella_state = q.hella_xcpt_any ? kHDead : kHWait;
          break;
        case kHWait:
          if (in.io_dmem_resp_0_valid && in.io_dmem_resp_0_bits_is_hella)      d.hella_state = kHReady;
          else if (in.io_dmem_nack_0_valid && in.io_dmem_nack_0_bits_is_hella) d.hella_state = kHReplay;
          break;
        case kHReplay:
          if (t.wf_hella_wakeup && t.dmem_req_fire) d.hella_state = kHWait;
          break;
        case kHDead:
          if (in.io_dmem_resp_0_valid && in.io_dmem_resp_0_bits_is_hella) d.hella_state = kHReady;
          break;
        default: break;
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
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<LSU_glue::In, LSU_glue_In> && std::is_same_v<LSU_glue::Out, LSU_glue_Out> && LSU_glue::kFrameV3, "LSU_glue: the generated frame was changed");
