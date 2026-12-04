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
      using LdqMask = boom_cfg::uint_for_t<boom_cfg::kNumLdqEntries>;
      using StqMask = boom_cfg::uint_for_t<boom_cfg::kNumStqEntries>;
      struct LdqPayload {
        boom::MicroOp uop{};
        uint64_t addr{};
        StqMask st_dep_mask{};
        uint8_t youngest_stq_idx{};
        uint8_t forward_stq_idx{};
      };
      struct StqPayload {
        boom::MicroOp uop{};
        uint64_t addr{};
        uint64_t data{};
      };

      // Queue storage & per-entry bitmasks
      llmcpp::DArr<LdqPayload, boom_cfg::kNumLdqEntries> ldq{};
      llmcpp::DArr<StqPayload, boom_cfg::kNumStqEntries> stq{};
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

      // Queue pointers
      uint8_t ldq_head{};
      uint8_t ldq_tail{};
      uint8_t stq_head{};
      uint8_t stq_tail{};
      uint8_t stq_commit_head{};
      uint8_t stq_execute_head{};

      // HellaCache shim state
      uint8_t hella_state{};
      uint64_t hella_req_addr{};
      uint32_t hella_paddr{};
      bool hella_xcpt_ae_ld{};
      bool hella_xcpt_any{};

      // Live store mask, load blocking, retry/wakeup indices
      StqMask live_store_mask{};
      LdqMask p1_block_load_mask{};
      LdqMask p2_block_load_mask{};
      uint8_t ldq_retry_idx{};
      uint8_t stq_retry_idx{};
      uint8_t ldq_wakeup_idx{};
      bool dtlb_miss_rdy_d1{};

      // Memory exception pipeline
      bool mem_xcpt_valid{};
      uint8_t mem_xcpt_cause{};
      uint16_t mem_xcpt_br_mask{};
      uint8_t mem_xcpt_rob_idx{};
      uint8_t mem_xcpt_ldq_idx{};
      uint8_t mem_xcpt_stq_idx{};
      bool mem_xcpt_uses_ldq{};
      uint64_t mem_xcpt_vaddr{};

      bool r_xcpt_valid{};
      uint16_t r_xcpt_uop_br_mask{};
      uint8_t r_xcpt_uop_rob_idx{};
      uint8_t r_xcpt_cause{};
      uint64_t r_xcpt_badvaddr{};

      // Exe -> Mem stage pipeline registers
      bool fired_load_incoming{};
      bool fired_stad_incoming{};
      bool fired_sta_incoming{};
      bool fired_std_incoming{};
      bool fired_stdf_incoming{};
      bool fired_sfence{};
      bool fired_release{};
      bool fired_load_retry{};
      bool fired_sta_retry{};
      bool fired_load_wakeup{};

      uint16_t mem_incoming_br_mask{};
      uint8_t mem_incoming_rob_idx{};
      uint8_t mem_incoming_ldq_idx{};
      uint8_t mem_incoming_stq_idx{};
      uint8_t mem_incoming_pdst{};
      bool mem_incoming_fp_val{};

      uint16_t mem_ldq_incoming_br_mask{};
      uint8_t mem_ldq_incoming_stq_idx{};
      uint8_t mem_ldq_incoming_mem_size{};
      StqMask mem_ldq_incoming_st_dep_mask{};

      bool mem_stq_incoming_valid{};
      uint16_t mem_stq_incoming_br_mask{};
      uint8_t mem_stq_incoming_rob_idx{};
      uint8_t mem_stq_incoming_stq_idx{};
      uint8_t mem_stq_incoming_mem_size{};
      bool mem_stq_incoming_is_amo{};
      bool mem_stq_incoming_addr_valid{};
      bool mem_stq_incoming_addr_is_virtual{};
      bool mem_stq_incoming_data_valid{};

      uint16_t mem_ldq_wakeup_br_mask{};
      uint8_t mem_ldq_wakeup_stq_idx{};
      uint8_t mem_ldq_wakeup_mem_size{};
      StqMask mem_ldq_wakeup_st_dep_mask{};

      uint16_t mem_ldq_retry_br_mask{};
      uint8_t mem_ldq_retry_stq_idx{};
      uint8_t mem_ldq_retry_mem_size{};
      StqMask mem_ldq_retry_st_dep_mask{};

      bool mem_stq_retry_valid{};
      uint16_t mem_stq_retry_br_mask{};
      uint8_t mem_stq_retry_rob_idx{};
      uint8_t mem_stq_retry_stq_idx{};
      uint8_t mem_stq_retry_mem_size{};
      bool mem_stq_retry_is_amo{};
      bool mem_stq_retry_data_valid{};

      uint16_t mem_stdf_br_mask{};
      uint8_t mem_stdf_rob_idx{};
      uint8_t mem_stdf_stq_idx{};

      bool mem_tlb_miss{};
      bool mem_tlb_uncacheable{};
      uint64_t mem_paddr{};
      uint32_t lcam_st_addr_d1{};
      uint32_t lcam_rel_addr_d1{};
      uint8_t lcam_ldq_idx_wakeup_d1{};
      uint8_t lcam_ldq_idx_retry_d1{};
      uint8_t lcam_stq_idx_retry_d1{};

      // ROB clr_bsy pipeline
      bool clr_bsy_valid{};
      uint8_t clr_bsy_rob_idx{};
      uint16_t clr_bsy_brmask{};
      bool stdf_clr_bsy_valid{};
      uint8_t stdf_clr_bsy_rob_idx{};
      uint16_t stdf_clr_bsy_brmask{};
      bool exc_d1{};
      bool exc_d2{};

      // LCAM / forwarding / speculative load wakeup
      LdqMask s1_executing_loads{};
      LdqMask nacking_loads_d1{};
      bool dmem_req_fire_d1{};
      bool wb_forward_valid{};
      uint8_t wb_forward_ldq_idx{};
      uint64_t wb_forward_ld_addr{};
      uint8_t wb_forward_stq_idx{};
      uint8_t store_blocked_counter{};
      bool block_load_wakeup_addr_conflict{};
      bool spec_ld_wakeup_valid_d1{};
      uint8_t spec_ld_wakeup_ldq_idx_d1{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      using LdqMask = boom_cfg::uint_for_t<boom_cfg::kNumLdqEntries>;
      using StqMask = boom_cfg::uint_for_t<boom_cfg::kNumStqEntries>;

      // Computed in ph_0
      bool clear_store{};
      bool store_needs_order{};
      bool can_fire_store_commit{};
      bool will_fire_load_incoming{};
      bool will_fire_stad_incoming{};
      bool will_fire_sta_incoming{};
      bool will_fire_std_incoming{};
      bool will_fire_sfence{};
      bool will_fire_release{};
      bool will_fire_hella_incoming{};
      bool will_fire_hella_wakeup{};
      bool will_fire_load_retry{};
      bool will_fire_sta_retry{};
      bool will_fire_load_wakeup{};
      bool will_fire_store_commit{};
      bool fp_stdata_ready{};
      LdqMask block_load_mask{};
      bool exe_tlb_valid{};
      uint64_t exe_tlb_vaddr{};
      uint16_t exe_tlb_uop_br_mask{};
      uint8_t exe_tlb_uop_rob_idx{};
      uint8_t exe_tlb_uop_ldq_idx{};
      uint8_t exe_tlb_uop_stq_idx{};
      uint8_t exe_tlb_uop_pdst{};
      bool exe_tlb_uop_uses_ldq{};
      bool exe_tlb_uop_uses_stq{};
      bool spec_ld_wakeup_valid{};

      // Computed in ph_1
      bool exe_tlb_miss{};
      bool exe_tlb_uncacheable{};
      uint64_t exe_tlb_paddr{};
      bool dmem_req_valid{};
      uint64_t dmem_req_addr{};
      bool dmem_req_fire{};
      LdqMask s0_executing_loads{};
      bool dmem_resp_fired{};
      bool wb_forward_live{};
      bool wb_forward_data_ready{};
      bool wb_forward_succeed{};
      bool iresp_valid{};
      bool fresp_valid{};
      LdqMask nacking_loads{};
      LdqMask failed_loads{};
      LdqMask s1_set_execute{};
      bool mem_forward_valid{};
      uint8_t mem_forward_ldq_idx{};
      uint64_t mem_forward_ld_addr{};
      uint8_t mem_forward_stq_idx{};
      bool ldst_addr_match_any{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models boom.v3.lsu.LSU (with NBDTLB cut out) + boom.v3.lsu.ForwardingAgeLogic.
    // - ph_state: state-only outputs (dispatch idx_0/full_0, clr_bsy bits, lxcpt bits, spec_ld_wakeup, hella ready/s2).
    // - ph_0: clr_bsy/lxcpt valids, fencei_rdy, perf_tlbMiss, arbitration (will_fire_*), dtlb req/sfence/kill, dmem req uop/data.
    // - ph_1: dispatch idx_1/full_1, dtlb resp -> dmem req valid/addr, dmem resp / wb_forward -> iresp/fresp & ld_miss, LCAM s1_kill.
    // - ph_next: enqueue, exe addr/data writes, LCAM order/observed/execute updates, nacks/resps, branch kill, commit, reset/xcpt.

    static constexpr int kMemWidth = 1;
    static constexpr int kCoreDataBytes = boom_cfg::kRowBits / 8;
    static constexpr int kPAddrBits = 32;
    static constexpr int kCorePAddrBits = 32;
    static constexpr int kCoreMaxAddrBits = 40;
    static constexpr int kCorePgIdxBits = 12;
    static constexpr int kBlockOffBits = 6;
    static constexpr int kLdqAddrSz = chisel::log2ceil(boom_cfg::kNumLdqEntries);
    static constexpr int kStqAddrSz = chisel::log2ceil(boom_cfg::kNumStqEntries);
    static constexpr int kRobAddrSz = chisel::log2ceil(boom_cfg::kNumRobEntries);

    static constexpr uint8_t kCauseMisalignedLoad = 4;
    static constexpr uint8_t kCauseLoadAccess = 5;
    static constexpr uint8_t kCauseMisalignedStore = 6;
    static constexpr uint8_t kCauseStoreAccess = 7;
    static constexpr uint8_t kCauseLoadPageFault = 13;
    static constexpr uint8_t kCauseStorePageFault = 15;

    static constexpr uint8_t kHReady = 0;
    static constexpr uint8_t kHS1 = 1;
    static constexpr uint8_t kHS2 = 2;
    static constexpr uint8_t kHS2Nack = 3;
    static constexpr uint8_t kHWait = 4;
    static constexpr uint8_t kHReplay = 5;
    static constexpr uint8_t kHDead = 6;

    // common/micro-op.scala: NullMicroOp (dst_rtype = RT_X, all other fields 0)
    LLMCPP_HELPER boom::MicroOp null_uop() {
      boom::MicroOp u{};
      u.dst_rtype = boom::RT_X;
      return u;
    }

    // util/util.scala: WrapInc
    template <int N>
    LLMCPP_HELPER uint8_t wrap_inc(uint8_t val) {
      constexpr uint8_t mask = (uint8_t)((1u << chisel::log2ceil(N)) - 1u);
      return (uint8_t)((val + 1u) & mask);
    }

    // util/util.scala: IsOlder
    LLMCPP_HELPER bool is_older(uint8_t i0, uint8_t i1, uint8_t head) {
      return ((i0 < i1) ^ (i0 < head) ^ (i1 < head));
    }

    // util/util.scala: IsKilledByBranch / GetNewBrMask
    LLMCPP_HELPER bool is_killed_by_branch(uint16_t mispredict_mask, uint16_t br_mask) {
      return (mispredict_mask & br_mask) != 0;
    }
    LLMCPP_HELPER uint16_t get_new_br_mask(uint16_t resolve_mask, uint16_t br_mask) {
      return (uint16_t)(br_mask & ~resolve_mask);
    }

    // util/util.scala: AgePriorityEncoder (N must be power of 2 <= 32)
    template <int N>
    LLMCPP_HELPER uint8_t age_priority_encoder(uint32_t valid_mask, uint8_t head) {
      uint8_t idx = (uint8_t)(N - 1);
      for (int i = N - 1; i >= 0; --i) {
        if ((valid_mask >> i) & 1u) idx = (uint8_t)i;
      }
      for (int i = N - 1; i >= 0; --i) {
        if (((valid_mask >> i) & 1u) && ((unsigned)i >= (unsigned)head)) idx = (uint8_t)i;
      }
      return idx;
    }

    // lsu.scala:1661 GenByteMask
    LLMCPP_HELPER uint8_t gen_byte_mask(uint64_t addr, uint8_t size) {
      if (size == 0) return (uint8_t)(1u << (addr & 7u));
      if (size == 1) return (uint8_t)(3u << (((addr >> 1) & 3u) << 1));
      if (size == 2) return (uint8_t)(((addr >> 2) & 1u) ? 0xF0u : 0x0Fu);
      return 0xFFu;
    }

    // rocket/AMOALU.scala:10 StoreGen.data (maxSize = 8)
    LLMCPP_HELPER uint64_t store_gen_data(uint8_t size, uint64_t dat) {
      if (size == 0) {
        uint64_t b = dat & 0xFFULL;
        b |= b << 8;
        b |= b << 16;
        return b | (b << 32);
      }
      if (size == 1) {
        uint64_t h = dat & 0xFFFFULL;
        h |= h << 16;
        return h | (h << 32);
      }
      if (size == 2) {
        uint64_t w = dat & 0xFFFFFFFFULL;
        return (w << 32) | w;
      }
      return dat;
    }

    // rocket/AMOALU.scala:35 LoadGen.data (zero = false, maxSize = 8)
    LLMCPP_HELPER uint64_t load_gen_data(uint8_t size, bool is_signed, uint64_t addr, uint64_t dat) {
      uint64_t res = dat;
      uint64_t s2 = ((addr >> 2) & 1u) ? ((res >> 32) & 0xFFFFFFFFULL) : (res & 0xFFFFFFFFULL);
      if (size == 2) {
        res = (is_signed && ((s2 >> 31) & 1u)) ? (0xFFFFFFFF00000000ULL | s2) : s2;
      } else {
        res = (res & 0xFFFFFFFF00000000ULL) | s2;
      }
      uint64_t s1 = ((addr >> 1) & 1u) ? ((res >> 16) & 0xFFFFULL) : (res & 0xFFFFULL);
      if (size == 1) {
        res = (is_signed && ((s1 >> 15) & 1u)) ? (0xFFFFFFFFFFFF0000ULL | s1) : s1;
      } else {
        res = (res & 0xFFFFFFFFFFFF0000ULL) | s1;
      }
      uint64_t s0 = (addr & 1u) ? ((res >> 8) & 0xFFULL) : (res & 0xFFULL);
      if (size == 0) {
        res = (is_signed && ((s0 >> 7) & 1u)) ? (0xFFFFFFFFFFFFFF00ULL | s0) : s0;
      } else {
        res = (res & 0xFFFFFFFFFFFFFF00ULL) | s0;
      }
      return res;
    }

    // lsu.scala:1679 ForwardingAgeLogic
    LLMCPP_HELPER uint8_t forwarding_age_logic(uint32_t addr_matches, uint8_t youngest_st_idx) {
      constexpr int N = boom_cfg::kNumStqEntries;
      uint8_t idx = 0;
      for (int i = 0; i < N; ++i) {
        if ((addr_matches >> i) & 1u) idx = (uint8_t)i;
      }
      for (int i = 0; i < N; ++i) {
        if (((addr_matches >> i) & 1u) && ((unsigned)i < (unsigned)youngest_st_idx)) idx = (uint8_t)i;
      }
      return idx;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 15 outputs:
    //   io_core_clr_bsy_0_bits io_core_clr_bsy_1_bits io_core_dis_ldq_idx_0 io_core_dis_stq_idx_0 io_core_ldq_full_0
    //   io_core_lxcpt_bits_badvaddr io_core_lxcpt_bits_cause io_core_lxcpt_bits_uop_br_mask
    //   io_core_lxcpt_bits_uop_rob_idx io_core_spec_ld_wakeup_0_bits io_core_spec_ld_wakeup_0_valid
    //   io_core_stq_full_0 io_hellacache_req_ready io_hellacache_s2_nack io_hellacache_s2_xcpt_ae_ld
    // lsu.scala:320 dispatch indices & full_0
    out.io_core_dis_ldq_idx_0 = q.ldq_tail;
    out.io_core_dis_stq_idx_0 = q.stq_tail;
    out.io_core_ldq_full_0 = wrap_inc<boom_cfg::kNumLdqEntries>(q.ldq_tail) == q.ldq_head;
    out.io_core_stq_full_0 = wrap_inc<boom_cfg::kNumStqEntries>(q.stq_tail) == q.stq_head;

    // lsu.scala:981 clr_bsy bits
    out.io_core_clr_bsy_0_bits = q.clr_bsy_rob_idx;
    out.io_core_clr_bsy_1_bits = q.stdf_clr_bsy_rob_idx;

    // lsu.scala:1254 lxcpt bits
    out.io_core_lxcpt_bits_badvaddr = q.r_xcpt_badvaddr;
    out.io_core_lxcpt_bits_cause = q.r_xcpt_cause;
    out.io_core_lxcpt_bits_uop_br_mask = q.r_xcpt_uop_br_mask;
    out.io_core_lxcpt_bits_uop_rob_idx = q.r_xcpt_uop_rob_idx;

    // lsu.scala:1265 spec_ld_wakeup
    t.spec_ld_wakeup_valid = boom_cfg::kEnableFastLoadUse &&
                             q.fired_load_incoming &&
                             !q.mem_incoming_fp_val &&
                             (q.mem_incoming_pdst != 0);
    out.io_core_spec_ld_wakeup_0_valid = t.spec_ld_wakeup_valid;
    out.io_core_spec_ld_wakeup_0_bits = q.mem_incoming_pdst;

    // lsu.scala:1532 hellacache state-only outputs
    out.io_hellacache_req_ready = (q.hella_state == kHReady);
    out.io_hellacache_s2_nack = (q.hella_state == kHS2Nack);
    out.io_hellacache_s2_xcpt_ae_ld = (q.hella_state == kHS2) && q.hella_xcpt_ae_ld;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 98 outputs:
    //   dtlb__io_kill dtlb__io_req_0_bits_cmd dtlb__io_req_0_bits_passthrough dtlb__io_req_0_bits_size
    //   dtlb__io_req_0_bits_vaddr dtlb__io_req_0_valid dtlb__io_sfence_bits_addr dtlb__io_sfence_bits_rs1
    //   dtlb__io_sfence_bits_rs2 dtlb__io_sfence_valid io_core_clr_bsy_0_valid io_core_clr_bsy_1_valid
    //   io_core_fencei_rdy io_core_fp_stdata_ready io_core_lxcpt_valid io_core_perf_tlbMiss io_dmem_release_ready
    //   io_dmem_req_bits_0_bits_data io_dmem_req_bits_0_bits_is_hella io_dmem_req_bits_0_bits_uop_bp_debug_if
    //   io_dmem_req_bits_0_bits_uop_bp_xcpt_if io_dmem_req_bits_0_bits_uop_br_mask
    //   io_dmem_req_bits_0_bits_uop_br_tag io_dmem_req_bits_0_bits_uop_bypassable
    //   io_dmem_req_bits_0_bits_uop_csr_addr io_dmem_req_bits_0_bits_uop_ctrl_br_type
    //   io_dmem_req_bits_0_bits_uop_ctrl_csr_cmd io_dmem_req_bits_0_bits_uop_ctrl_fcn_dw
    //   io_dmem_req_bits_0_bits_uop_ctrl_imm_sel io_dmem_req_bits_0_bits_uop_ctrl_is_load
    //   io_dmem_req_bits_0_bits_uop_ctrl_is_sta io_dmem_req_bits_0_bits_uop_ctrl_is_std
    //   io_dmem_req_bits_0_bits_uop_ctrl_op1_sel io_dmem_req_bits_0_bits_uop_ctrl_op2_sel
    //   io_dmem_req_bits_0_bits_uop_ctrl_op_fcn io_dmem_req_bits_0_bits_uop_debug_fsrc
    //   io_dmem_req_bits_0_bits_uop_debug_inst io_dmem_req_bits_0_bits_uop_debug_pc
    //   io_dmem_req_bits_0_bits_uop_debug_tsrc io_dmem_req_bits_0_bits_uop_dst_rtype
    //   io_dmem_req_bits_0_bits_uop_edge_inst io_dmem_req_bits_0_bits_uop_exc_cause
    //   io_dmem_req_bits_0_bits_uop_exception io_dmem_req_bits_0_bits_uop_flush_on_commit
    //   io_dmem_req_bits_0_bits_uop_fp_single io_dmem_req_bits_0_bits_uop_fp_val io_dmem_req_bits_0_bits_uop_frs3_en
    //   io_dmem_req_bits_0_bits_uop_ftq_idx io_dmem_req_bits_0_bits_uop_fu_code
    //   io_dmem_req_bits_0_bits_uop_imm_packed io_dmem_req_bits_0_bits_uop_inst io_dmem_req_bits_0_bits_uop_iq_type
    //   io_dmem_req_bits_0_bits_uop_is_amo io_dmem_req_bits_0_bits_uop_is_br io_dmem_req_bits_0_bits_uop_is_fence
    //   io_dmem_req_bits_0_bits_uop_is_fencei io_dmem_req_bits_0_bits_uop_is_jal io_dmem_req_bits_0_bits_uop_is_jalr
    //   io_dmem_req_bits_0_bits_uop_is_rvc io_dmem_req_bits_0_bits_uop_is_sfb
    //   io_dmem_req_bits_0_bits_uop_is_sys_pc2epc io_dmem_req_bits_0_bits_uop_is_unique
    //   io_dmem_req_bits_0_bits_uop_iw_p1_poisoned io_dmem_req_bits_0_bits_uop_iw_p2_poisoned
    //   io_dmem_req_bits_0_bits_uop_iw_state io_dmem_req_bits_0_bits_uop_ldq_idx io_dmem_req_bits_0_bits_uop_ldst
    //   io_dmem_req_bits_0_bits_uop_ldst_is_rs1 io_dmem_req_bits_0_bits_uop_ldst_val
    //   io_dmem_req_bits_0_bits_uop_lrs1 io_dmem_req_bits_0_bits_uop_lrs1_rtype io_dmem_req_bits_0_bits_uop_lrs2
    //   io_dmem_req_bits_0_bits_uop_lrs2_rtype io_dmem_req_bits_0_bits_uop_lrs3 io_dmem_req_bits_0_bits_uop_mem_cmd
    //   io_dmem_req_bits_0_bits_uop_mem_signed io_dmem_req_bits_0_bits_uop_mem_size
    //   io_dmem_req_bits_0_bits_uop_pc_lob io_dmem_req_bits_0_bits_uop_pdst io_dmem_req_bits_0_bits_uop_ppred
    //   io_dmem_req_bits_0_bits_uop_ppred_busy io_dmem_req_bits_0_bits_uop_prs1
    //   io_dmem_req_bits_0_bits_uop_prs1_busy io_dmem_req_bits_0_bits_uop_prs2 io_dmem_req_bits_0_bits_uop_prs2_busy
    //   io_dmem_req_bits_0_bits_uop_prs3 io_dmem_req_bits_0_bits_uop_prs3_busy io_dmem_req_bits_0_bits_uop_rob_idx
    //   io_dmem_req_bits_0_bits_uop_rxq_idx io_dmem_req_bits_0_bits_uop_stale_pdst
    //   io_dmem_req_bits_0_bits_uop_stq_idx io_dmem_req_bits_0_bits_uop_taken io_dmem_req_bits_0_bits_uop_uopc
    //   io_dmem_req_bits_0_bits_uop_uses_ldq io_dmem_req_bits_0_bits_uop_uses_stq
    //   io_dmem_req_bits_0_bits_uop_xcpt_ae_if io_dmem_req_bits_0_bits_uop_xcpt_ma_if
    //   io_dmem_req_bits_0_bits_uop_xcpt_pf_if
    //   inputs that become readable at this phase (323):
    //     dtlb__io_miss_rdy dtlb__io_ptw_req_bits_bits_addr dtlb__io_ptw_req_valid
    //     io_core_brupdate_b1_mispredict_mask io_core_brupdate_b1_resolve_mask io_core_brupdate_b2_mispredict
    //     io_core_brupdate_b2_uop_ldq_idx io_core_brupdate_b2_uop_stq_idx io_core_commit_load_at_rob_head
    //     io_core_commit_uops_0_uses_ldq io_core_commit_uops_0_uses_stq io_core_commit_uops_1_uses_ldq
    //     io_core_commit_uops_1_uses_stq io_core_dis_uops_0_bits_bp_debug_if io_core_dis_uops_0_bits_bp_xcpt_if
    //     io_core_dis_uops_0_bits_br_tag io_core_dis_uops_0_bits_bypassable io_core_dis_uops_0_bits_csr_addr
    //     io_core_dis_uops_0_bits_ctrl_br_type io_core_dis_uops_0_bits_ctrl_csr_cmd
    //     io_core_dis_uops_0_bits_ctrl_fcn_dw io_core_dis_uops_0_bits_ctrl_imm_sel
    //     io_core_dis_uops_0_bits_ctrl_is_load io_core_dis_uops_0_bits_ctrl_is_sta
    //     io_core_dis_uops_0_bits_ctrl_is_std io_core_dis_uops_0_bits_ctrl_op1_sel
    //     io_core_dis_uops_0_bits_ctrl_op2_sel io_core_dis_uops_0_bits_ctrl_op_fcn
    //     io_core_dis_uops_0_bits_debug_fsrc io_core_dis_uops_0_bits_debug_inst io_core_dis_uops_0_bits_debug_pc
    //     io_core_dis_uops_0_bits_debug_tsrc io_core_dis_uops_0_bits_dst_rtype io_core_dis_uops_0_bits_edge_inst
    //     io_core_dis_uops_0_bits_exc_cause io_core_dis_uops_0_bits_exception
    //     io_core_dis_uops_0_bits_flush_on_commit io_core_dis_uops_0_bits_fp_single io_core_dis_uops_0_bits_fp_val
    //     io_core_dis_uops_0_bits_frs3_en io_core_dis_uops_0_bits_ftq_idx io_core_dis_uops_0_bits_fu_code
    //     io_core_dis_uops_0_bits_imm_packed io_core_dis_uops_0_bits_inst io_core_dis_uops_0_bits_iq_type
    //     io_core_dis_uops_0_bits_is_amo io_core_dis_uops_0_bits_is_br io_core_dis_uops_0_bits_is_fence
    //     io_core_dis_uops_0_bits_is_fencei io_core_dis_uops_0_bits_is_jal io_core_dis_uops_0_bits_is_jalr
    //     io_core_dis_uops_0_bits_is_rvc io_core_dis_uops_0_bits_is_sfb io_core_dis_uops_0_bits_is_sys_pc2epc
    //     io_core_dis_uops_0_bits_is_unique io_core_dis_uops_0_bits_iw_p1_poisoned
    //     io_core_dis_uops_0_bits_iw_p2_poisoned io_core_dis_uops_0_bits_iw_state io_core_dis_uops_0_bits_ldq_idx
    //     io_core_dis_uops_0_bits_ldst io_core_dis_uops_0_bits_ldst_is_rs1 io_core_dis_uops_0_bits_ldst_val
    //     io_core_dis_uops_0_bits_lrs1 io_core_dis_uops_0_bits_lrs1_rtype io_core_dis_uops_0_bits_lrs2
    //     io_core_dis_uops_0_bits_lrs2_rtype io_core_dis_uops_0_bits_lrs3 io_core_dis_uops_0_bits_mem_cmd
    //     io_core_dis_uops_0_bits_mem_signed io_core_dis_uops_0_bits_mem_size io_core_dis_uops_0_bits_pc_lob
    //     io_core_dis_uops_0_bits_prs3 io_core_dis_uops_0_bits_rxq_idx io_core_dis_uops_0_bits_stq_idx
    //     io_core_dis_uops_0_bits_taken io_core_dis_uops_0_bits_uopc io_core_dis_uops_0_bits_uses_ldq
    //     io_core_dis_uops_0_bits_uses_stq io_core_dis_uops_0_bits_xcpt_ae_if io_core_dis_uops_0_bits_xcpt_ma_if
    //     io_core_dis_uops_0_bits_xcpt_pf_if io_core_dis_uops_1_bits_bp_debug_if io_core_dis_uops_1_bits_bp_xcpt_if
    //     io_core_dis_uops_1_bits_br_tag io_core_dis_uops_1_bits_bypassable io_core_dis_uops_1_bits_csr_addr
    //     io_core_dis_uops_1_bits_ctrl_br_type io_core_dis_uops_1_bits_ctrl_csr_cmd
    //     io_core_dis_uops_1_bits_ctrl_fcn_dw io_core_dis_uops_1_bits_ctrl_imm_sel
    //     io_core_dis_uops_1_bits_ctrl_is_load io_core_dis_uops_1_bits_ctrl_is_sta
    //     io_core_dis_uops_1_bits_ctrl_is_std io_core_dis_uops_1_bits_ctrl_op1_sel
    //     io_core_dis_uops_1_bits_ctrl_op2_sel io_core_dis_uops_1_bits_ctrl_op_fcn
    //     io_core_dis_uops_1_bits_debug_fsrc io_core_dis_uops_1_bits_debug_inst io_core_dis_uops_1_bits_debug_pc
    //     io_core_dis_uops_1_bits_debug_tsrc io_core_dis_uops_1_bits_dst_rtype io_core_dis_uops_1_bits_edge_inst
    //     io_core_dis_uops_1_bits_exc_cause io_core_dis_uops_1_bits_exception
    //     io_core_dis_uops_1_bits_flush_on_commit io_core_dis_uops_1_bits_fp_single io_core_dis_uops_1_bits_fp_val
    //     io_core_dis_uops_1_bits_frs3_en io_core_dis_uops_1_bits_ftq_idx io_core_dis_uops_1_bits_fu_code
    //     io_core_dis_uops_1_bits_imm_packed io_core_dis_uops_1_bits_inst io_core_dis_uops_1_bits_iq_type
    //     io_core_dis_uops_1_bits_is_amo io_core_dis_uops_1_bits_is_br io_core_dis_uops_1_bits_is_fence
    //     io_core_dis_uops_1_bits_is_fencei io_core_dis_uops_1_bits_is_jal io_core_dis_uops_1_bits_is_jalr
    //     io_core_dis_uops_1_bits_is_rvc io_core_dis_uops_1_bits_is_sfb io_core_dis_uops_1_bits_is_sys_pc2epc
    //     io_core_dis_uops_1_bits_is_unique io_core_dis_uops_1_bits_iw_p1_poisoned
    //     io_core_dis_uops_1_bits_iw_p2_poisoned io_core_dis_uops_1_bits_iw_state io_core_dis_uops_1_bits_ldst
    //     io_core_dis_uops_1_bits_ldst_is_rs1 io_core_dis_uops_1_bits_ldst_val io_core_dis_uops_1_bits_lrs1
    //     io_core_dis_uops_1_bits_lrs1_rtype io_core_dis_uops_1_bits_lrs2 io_core_dis_uops_1_bits_lrs2_rtype
    //     io_core_dis_uops_1_bits_lrs3 io_core_dis_uops_1_bits_mem_cmd io_core_dis_uops_1_bits_mem_signed
    //     io_core_dis_uops_1_bits_mem_size io_core_dis_uops_1_bits_pc_lob io_core_dis_uops_1_bits_rxq_idx
    //     io_core_dis_uops_1_bits_taken io_core_dis_uops_1_bits_uopc io_core_dis_uops_1_bits_uses_ldq
    //     io_core_dis_uops_1_bits_uses_stq io_core_dis_uops_1_bits_xcpt_ae_if io_core_dis_uops_1_bits_xcpt_ma_if
    //     io_core_dis_uops_1_bits_xcpt_pf_if io_core_exception io_core_exe_0_req_bits_addr
    //     io_core_exe_0_req_bits_data io_core_exe_0_req_bits_mxcpt_valid io_core_exe_0_req_bits_sfence_bits_addr
    //     io_core_exe_0_req_bits_sfence_bits_rs1 io_core_exe_0_req_bits_sfence_bits_rs2
    //     io_core_exe_0_req_bits_sfence_valid io_core_exe_0_req_bits_uop_bp_debug_if
    //     io_core_exe_0_req_bits_uop_bp_xcpt_if io_core_exe_0_req_bits_uop_br_mask io_core_exe_0_req_bits_uop_br_tag
    //     io_core_exe_0_req_bits_uop_bypassable io_core_exe_0_req_bits_uop_csr_addr
    //     io_core_exe_0_req_bits_uop_ctrl_br_type io_core_exe_0_req_bits_uop_ctrl_csr_cmd
    //     io_core_exe_0_req_bits_uop_ctrl_fcn_dw io_core_exe_0_req_bits_uop_ctrl_imm_sel
    //     io_core_exe_0_req_bits_uop_ctrl_is_load io_core_exe_0_req_bits_uop_ctrl_is_sta
    //     io_core_exe_0_req_bits_uop_ctrl_is_std io_core_exe_0_req_bits_uop_ctrl_op1_sel
    //     io_core_exe_0_req_bits_uop_ctrl_op2_sel io_core_exe_0_req_bits_uop_ctrl_op_fcn
    //     io_core_exe_0_req_bits_uop_debug_fsrc io_core_exe_0_req_bits_uop_debug_inst
    //     io_core_exe_0_req_bits_uop_debug_pc io_core_exe_0_req_bits_uop_debug_tsrc
    //     io_core_exe_0_req_bits_uop_dst_rtype io_core_exe_0_req_bits_uop_edge_inst
    //     io_core_exe_0_req_bits_uop_exc_cause io_core_exe_0_req_bits_uop_exception
    //     io_core_exe_0_req_bits_uop_flush_on_commit io_core_exe_0_req_bits_uop_fp_single
    //     io_core_exe_0_req_bits_uop_fp_val io_core_exe_0_req_bits_uop_frs3_en io_core_exe_0_req_bits_uop_ftq_idx
    //     io_core_exe_0_req_bits_uop_fu_code io_core_exe_0_req_bits_uop_imm_packed io_core_exe_0_req_bits_uop_inst
    //     io_core_exe_0_req_bits_uop_iq_type io_core_exe_0_req_bits_uop_is_amo io_core_exe_0_req_bits_uop_is_br
    //     io_core_exe_0_req_bits_uop_is_fence io_core_exe_0_req_bits_uop_is_fencei io_core_exe_0_req_bits_uop_is_jal
    //     io_core_exe_0_req_bits_uop_is_jalr io_core_exe_0_req_bits_uop_is_rvc io_core_exe_0_req_bits_uop_is_sfb
    //     io_core_exe_0_req_bits_uop_is_sys_pc2epc io_core_exe_0_req_bits_uop_is_unique
    //     io_core_exe_0_req_bits_uop_iw_state io_core_exe_0_req_bits_uop_ldq_idx io_core_exe_0_req_bits_uop_ldst
    //     io_core_exe_0_req_bits_uop_ldst_is_rs1 io_core_exe_0_req_bits_uop_ldst_val io_core_exe_0_req_bits_uop_lrs1
    //     io_core_exe_0_req_bits_uop_lrs1_rtype io_core_exe_0_req_bits_uop_lrs2
    //     io_core_exe_0_req_bits_uop_lrs2_rtype io_core_exe_0_req_bits_uop_lrs3 io_core_exe_0_req_bits_uop_mem_cmd
    //     io_core_exe_0_req_bits_uop_mem_signed io_core_exe_0_req_bits_uop_mem_size
    //     io_core_exe_0_req_bits_uop_pc_lob io_core_exe_0_req_bits_uop_pdst io_core_exe_0_req_bits_uop_ppred
    //     io_core_exe_0_req_bits_uop_ppred_busy io_core_exe_0_req_bits_uop_prs1 io_core_exe_0_req_bits_uop_prs1_busy
    //     io_core_exe_0_req_bits_uop_prs2 io_core_exe_0_req_bits_uop_prs2_busy io_core_exe_0_req_bits_uop_prs3
    //     io_core_exe_0_req_bits_uop_prs3_busy io_core_exe_0_req_bits_uop_rob_idx io_core_exe_0_req_bits_uop_rxq_idx
    //     io_core_exe_0_req_bits_uop_stale_pdst io_core_exe_0_req_bits_uop_stq_idx io_core_exe_0_req_bits_uop_taken
    //     io_core_exe_0_req_bits_uop_uopc io_core_exe_0_req_bits_uop_uses_ldq io_core_exe_0_req_bits_uop_uses_stq
    //     io_core_exe_0_req_bits_uop_xcpt_ae_if io_core_exe_0_req_bits_uop_xcpt_ma_if
    //     io_core_exe_0_req_bits_uop_xcpt_pf_if io_core_exe_0_req_valid io_core_fp_stdata_bits_uop_br_mask
    //     io_core_fp_stdata_bits_uop_rob_idx io_core_fp_stdata_bits_uop_stq_idx io_core_rob_head_idx
    //     io_dmem_nack_0_bits_is_hella io_dmem_nack_0_bits_uop_ldq_idx io_dmem_nack_0_bits_uop_stq_idx
    //     io_dmem_nack_0_bits_uop_uses_ldq io_dmem_nack_0_bits_uop_uses_stq io_dmem_ordered io_dmem_perf_release
    //     io_dmem_release_bits_address io_dmem_release_valid io_hellacache_req_bits_addr io_hellacache_req_valid
    //     io_hellacache_s1_kill io_ptw_pmp_0_addr io_ptw_pmp_0_cfg_a io_ptw_pmp_0_cfg_l io_ptw_pmp_0_cfg_r
    //     io_ptw_pmp_0_cfg_w io_ptw_pmp_0_cfg_x io_ptw_pmp_0_mask io_ptw_pmp_1_addr io_ptw_pmp_1_cfg_a
    //     io_ptw_pmp_1_cfg_l io_ptw_pmp_1_cfg_r io_ptw_pmp_1_cfg_w io_ptw_pmp_1_cfg_x io_ptw_pmp_1_mask
    //     io_ptw_pmp_2_addr io_ptw_pmp_2_cfg_a io_ptw_pmp_2_cfg_l io_ptw_pmp_2_cfg_r io_ptw_pmp_2_cfg_w
    //     io_ptw_pmp_2_cfg_x io_ptw_pmp_2_mask io_ptw_pmp_3_addr io_ptw_pmp_3_cfg_a io_ptw_pmp_3_cfg_l
    //     io_ptw_pmp_3_cfg_r io_ptw_pmp_3_cfg_w io_ptw_pmp_3_cfg_x io_ptw_pmp_3_mask io_ptw_pmp_4_addr
    //     io_ptw_pmp_4_cfg_a io_ptw_pmp_4_cfg_l io_ptw_pmp_4_cfg_r io_ptw_pmp_4_cfg_w io_ptw_pmp_4_cfg_x
    //     io_ptw_pmp_4_mask io_ptw_pmp_5_addr io_ptw_pmp_5_cfg_a io_ptw_pmp_5_cfg_l io_ptw_pmp_5_cfg_r
    //     io_ptw_pmp_5_cfg_w io_ptw_pmp_5_cfg_x io_ptw_pmp_5_mask io_ptw_pmp_6_addr io_ptw_pmp_6_cfg_a
    //     io_ptw_pmp_6_cfg_l io_ptw_pmp_6_cfg_r io_ptw_pmp_6_cfg_w io_ptw_pmp_6_cfg_x io_ptw_pmp_6_mask
    //     io_ptw_pmp_7_addr io_ptw_pmp_7_cfg_a io_ptw_pmp_7_cfg_l io_ptw_pmp_7_cfg_r io_ptw_pmp_7_cfg_w
    //     io_ptw_pmp_7_cfg_x io_ptw_pmp_7_mask io_ptw_ptbr_mode io_ptw_req_ready io_ptw_resp_bits_ae_final
    //     io_ptw_resp_bits_level io_ptw_resp_bits_pte_a io_ptw_resp_bits_pte_d io_ptw_resp_bits_pte_g
    //     io_ptw_resp_bits_pte_ppn io_ptw_resp_bits_pte_r io_ptw_resp_bits_pte_u io_ptw_resp_bits_pte_v
    //     io_ptw_resp_bits_pte_w io_ptw_resp_bits_pte_x io_ptw_resp_valid io_ptw_status_debug io_ptw_status_dprv
    //     io_ptw_status_mxr io_ptw_status_sum reset
    const uint16_t b1_misp = in.io_core_brupdate_b1_mispredict_mask;

    // lsu.scala:976,999,1259 clr_bsy and lxcpt valids
    const bool exc_ok = !in.io_core_exception && !q.exc_d1 && !q.exc_d2;
    out.io_core_clr_bsy_0_valid = q.clr_bsy_valid && !is_killed_by_branch(b1_misp, q.clr_bsy_brmask) && exc_ok;
    out.io_core_clr_bsy_1_valid = q.stdf_clr_bsy_valid && !is_killed_by_branch(b1_misp, q.stdf_clr_bsy_brmask) && exc_ok;
    out.io_core_lxcpt_valid = q.r_xcpt_valid && !in.io_core_exception && !is_killed_by_branch(b1_misp, q.r_xcpt_uop_br_mask);

    // lsu.scala:366,271 fencei_rdy & perf.tlbMiss
    out.io_core_fencei_rdy = (q.stq_valid == 0) && in.io_dmem_ordered;
    out.io_core_perf_tlbMiss = in.io_ptw_req_ready && in.dtlb__io_ptw_req_valid;

    // lsu.scala:1502 store_needs_order & clear_store (from q.stq_head)
    if (chisel::bit(q.stq_valid, q.stq_head) && chisel::bit(q.stq_committed, q.stq_head)) {
      const bool is_fence = q.stq.get(q.stq_head).uop.is_fence != 0;
      if (is_fence && !in.io_dmem_ordered) t.store_needs_order = true;
      t.clear_store = is_fence ? (in.io_dmem_ordered != 0) : chisel::bit(q.stq_succeeded, q.stq_head);
    }

    // lsu.scala:1185 block_load_wakeup
    const bool block_load_wakeup = q.block_load_wakeup_addr_conflict || (q.store_blocked_counter == 15);

    // lsu.scala:443-526 can_fire_*
    const bool exe_valid = in.io_core_exe_0_req_valid != 0;
    const bool is_load = in.io_core_exe_0_req_bits_uop_ctrl_is_load != 0;
    const bool is_sta  = in.io_core_exe_0_req_bits_uop_ctrl_is_sta != 0;
    const bool is_std  = in.io_core_exe_0_req_bits_uop_ctrl_is_std != 0;
    const bool sfence_val = in.io_core_exe_0_req_bits_sfence_valid != 0;

    const bool can_fire_load_incoming  = exe_valid && is_load;
    const bool can_fire_stad_incoming  = exe_valid && is_sta && is_std;
    const bool can_fire_sta_incoming   = exe_valid && is_sta && !is_std;
    const bool can_fire_std_incoming   = exe_valid && is_std && !is_sta;
    const bool can_fire_sfence         = exe_valid && sfence_val;
    const bool can_fire_release        = in.io_dmem_release_valid != 0;
    const bool can_fire_hella_incoming = (q.hella_state == kHS1);
    const bool can_fire_hella_wakeup   = (q.hella_state == kHReplay);

    const uint8_t lr_idx = q.ldq_retry_idx;
    const bool can_fire_load_retry =
        chisel::bit(q.ldq_valid, lr_idx) &&
        chisel::bit(q.ldq_addr_valid, lr_idx) &&
        chisel::bit(q.ldq_addr_is_virtual, lr_idx) &&
        !chisel::bit(q.p1_block_load_mask, lr_idx) &&
        !chisel::bit(q.p2_block_load_mask, lr_idx) &&
        q.dtlb_miss_rdy_d1 &&
        !t.store_needs_order &&
        !chisel::bit(q.ldq_order_fail, lr_idx);

    const uint8_t sr_idx = q.stq_retry_idx;
    const bool can_fire_sta_retry =
        chisel::bit(q.stq_valid, sr_idx) &&
        chisel::bit(q.stq_addr_valid, sr_idx) &&
        chisel::bit(q.stq_addr_is_virtual, sr_idx) &&
        q.dtlb_miss_rdy_d1;

    const uint8_t lw_idx = q.ldq_wakeup_idx;
    const auto& ld_lr = q.ldq.get(lr_idx);
    const auto& st_sr = q.stq.get(sr_idx);
    const auto& ld_lw = q.ldq.get(lw_idx);
    const bool can_fire_load_wakeup =
        chisel::bit(q.ldq_valid, lw_idx) &&
        chisel::bit(q.ldq_addr_valid, lw_idx) &&
        !chisel::bit(q.ldq_succeeded, lw_idx) &&
        !chisel::bit(q.ldq_addr_is_virtual, lw_idx) &&
        !chisel::bit(q.ldq_executed, lw_idx) &&
        !chisel::bit(q.ldq_order_fail, lw_idx) &&
        !chisel::bit(q.p1_block_load_mask, lw_idx) &&
        !chisel::bit(q.p2_block_load_mask, lw_idx) &&
        !t.store_needs_order &&
        !block_load_wakeup &&
        (!chisel::bit(q.ldq_addr_is_uncacheable, lw_idx) ||
         (in.io_core_commit_load_at_rob_head && (q.ldq_head == lw_idx) && (ld_lw.st_dep_mask == 0)));

    const uint8_t se_head = q.stq_execute_head;
    const auto& st_ce = q.stq.get(se_head);
    t.can_fire_store_commit =
        chisel::bit(q.stq_valid, se_head) &&
        !st_ce.uop.is_fence &&
        !q.mem_xcpt_valid &&
        !st_ce.uop.exception &&
        (chisel::bit(q.stq_committed, se_head) ||
         (st_ce.uop.is_amo &&
          chisel::bit(q.stq_addr_valid, se_head) &&
          !chisel::bit(q.stq_addr_is_virtual, se_head) &&
          chisel::bit(q.stq_data_valid, se_head)));

    // lsu.scala:532-575 arbitration
    bool tlb_avail  = true;
    bool dc_avail   = true;
    bool lcam_avail = true;
    bool rob_avail  = true;
    auto lsu_sched = [&](bool can_fire, bool uses_tlb, bool uses_dc, bool uses_lcam, bool uses_rob) -> bool {
      const bool wf = can_fire && (!uses_tlb || tlb_avail) && (!uses_lcam || lcam_avail) &&
                      (!uses_dc || dc_avail) && (!uses_rob || rob_avail);
      if (wf) {
        if (uses_tlb)  tlb_avail  = false;
        if (uses_lcam) lcam_avail = false;
        if (uses_dc)   dc_avail   = false;
        if (uses_rob)  rob_avail  = false;
      }
      return wf;
    };

    t.will_fire_load_incoming  = lsu_sched(can_fire_load_incoming , true , true , true , false);
    t.will_fire_stad_incoming  = lsu_sched(can_fire_stad_incoming , true , false, true , true);
    t.will_fire_sta_incoming   = lsu_sched(can_fire_sta_incoming  , true , false, true , true);
    t.will_fire_std_incoming   = lsu_sched(can_fire_std_incoming  , false, false, false, true);
    t.will_fire_sfence         = lsu_sched(can_fire_sfence        , true , false, false, true);
    t.will_fire_release        = lsu_sched(can_fire_release       , false, false, true , false);
    t.will_fire_hella_incoming = lsu_sched(can_fire_hella_incoming, true , true , false, false);
    t.will_fire_hella_wakeup   = lsu_sched(can_fire_hella_wakeup  , false, true , false, false);
    t.will_fire_load_retry     = lsu_sched(can_fire_load_retry    , true , true , true , false);
    t.will_fire_sta_retry      = lsu_sched(can_fire_sta_retry     , true , false, true , true);
    t.will_fire_load_wakeup    = lsu_sched(can_fire_load_wakeup   , false, true , true , false);
    t.will_fire_store_commit   = lsu_sched(t.can_fire_store_commit, false, true , false, false);

    out.io_dmem_release_ready = t.will_fire_release;
    t.fp_stdata_ready = !t.will_fire_std_incoming && !t.will_fire_stad_incoming;
    out.io_core_fp_stdata_ready = t.fp_stdata_ready;

    // lsu.scala:577-583 block_load_mask & exe_tlb_valid
    if (t.will_fire_load_wakeup) {
      t.block_load_mask = (Tmp::LdqMask)(1u << lw_idx);
    } else if (t.will_fire_load_incoming) {
      t.block_load_mask = (Tmp::LdqMask)(1u << in.io_core_exe_0_req_bits_uop_ldq_idx);
    } else if (t.will_fire_load_retry) {
      t.block_load_mask = (Tmp::LdqMask)(1u << lr_idx);
    }
    t.exe_tlb_valid = !tlb_avail;

    // lsu.scala:601-661 TLB access
    const bool exe_uop_from_req = t.will_fire_load_incoming || t.will_fire_stad_incoming ||
                                  t.will_fire_sta_incoming || t.will_fire_sfence;
    uint8_t exe_tlb_mem_size = 0;
    uint8_t exe_tlb_mem_cmd  = 0;
    if (exe_uop_from_req) {
      t.exe_tlb_uop_br_mask  = in.io_core_exe_0_req_bits_uop_br_mask;
      t.exe_tlb_uop_rob_idx  = in.io_core_exe_0_req_bits_uop_rob_idx;
      t.exe_tlb_uop_ldq_idx  = in.io_core_exe_0_req_bits_uop_ldq_idx;
      t.exe_tlb_uop_stq_idx  = in.io_core_exe_0_req_bits_uop_stq_idx;
      t.exe_tlb_uop_pdst     = in.io_core_exe_0_req_bits_uop_pdst;
      t.exe_tlb_uop_uses_ldq = in.io_core_exe_0_req_bits_uop_uses_ldq != 0;
      t.exe_tlb_uop_uses_stq = in.io_core_exe_0_req_bits_uop_uses_stq != 0;
      exe_tlb_mem_size       = in.io_core_exe_0_req_bits_uop_mem_size;
      exe_tlb_mem_cmd        = in.io_core_exe_0_req_bits_uop_mem_cmd;
    } else if (t.will_fire_load_retry) {
      const auto& u = ld_lr.uop;
      t.exe_tlb_uop_br_mask  = u.br_mask;
      t.exe_tlb_uop_rob_idx  = u.rob_idx;
      t.exe_tlb_uop_ldq_idx  = u.ldq_idx;
      t.exe_tlb_uop_stq_idx  = u.stq_idx;
      t.exe_tlb_uop_pdst     = u.pdst;
      t.exe_tlb_uop_uses_ldq = u.uses_ldq != 0;
      t.exe_tlb_uop_uses_stq = u.uses_stq != 0;
      exe_tlb_mem_size       = u.mem_size;
      exe_tlb_mem_cmd        = u.mem_cmd;
    } else if (t.will_fire_sta_retry) {
      const auto& u = st_sr.uop;
      t.exe_tlb_uop_br_mask  = u.br_mask;
      t.exe_tlb_uop_rob_idx  = u.rob_idx;
      t.exe_tlb_uop_ldq_idx  = u.ldq_idx;
      t.exe_tlb_uop_stq_idx  = u.stq_idx;
      t.exe_tlb_uop_pdst     = u.pdst;
      t.exe_tlb_uop_uses_ldq = u.uses_ldq != 0;
      t.exe_tlb_uop_uses_stq = u.uses_stq != 0;
      exe_tlb_mem_size       = u.mem_size;
      exe_tlb_mem_cmd        = u.mem_cmd;
    }

    if (t.will_fire_load_incoming || t.will_fire_stad_incoming || t.will_fire_sta_incoming) {
      t.exe_tlb_vaddr = in.io_core_exe_0_req_bits_addr;
    } else if (t.will_fire_sfence) {
      t.exe_tlb_vaddr = in.io_core_exe_0_req_bits_sfence_bits_addr;
    } else if (t.will_fire_load_retry) {
      t.exe_tlb_vaddr = ld_lr.addr;
    } else if (t.will_fire_sta_retry) {
      t.exe_tlb_vaddr = st_sr.addr;
    } else if (t.will_fire_hella_incoming) {
      t.exe_tlb_vaddr = q.hella_req_addr;
    } else {
      t.exe_tlb_vaddr = 0;
    }

    const bool exe_from_boom = exe_uop_from_req || t.will_fire_load_retry || t.will_fire_sta_retry;
    out.dtlb__io_req_0_valid            = t.exe_tlb_valid;
    out.dtlb__io_req_0_bits_vaddr       = t.exe_tlb_vaddr;
    out.dtlb__io_req_0_bits_size        = exe_from_boom ? exe_tlb_mem_size : (t.will_fire_hella_incoming ? 3u : 0u);
    out.dtlb__io_req_0_bits_cmd         = exe_from_boom ? exe_tlb_mem_cmd : 0u;
    out.dtlb__io_req_0_bits_passthrough = t.will_fire_hella_incoming;
    out.dtlb__io_kill                   = t.will_fire_hella_incoming && (in.io_hellacache_s1_kill != 0);
    out.dtlb__io_sfence_valid           = t.will_fire_sfence && sfence_val;
    out.dtlb__io_sfence_bits_rs1        = t.will_fire_sfence ? in.io_core_exe_0_req_bits_sfence_bits_rs1 : 0u;
    out.dtlb__io_sfence_bits_rs2        = t.will_fire_sfence ? in.io_core_exe_0_req_bits_sfence_bits_rs2 : 0u;
    out.dtlb__io_sfence_bits_addr       = t.will_fire_sfence ? in.io_core_exe_0_req_bits_sfence_bits_addr : 0ull;

    // lsu.scala:751-835 dmem_req uop, data, is_hella (valid & addr are ph_1)
    boom::MicroOp dmem_uop = null_uop();
    uint64_t dmem_data = 0;
    bool dmem_is_hella = false;
    if (t.will_fire_load_incoming) {
      LSU_glue_io::load_io_core_exe_0_req_bits_uop(in, dmem_uop);
    } else if (t.will_fire_load_retry) {
      dmem_uop = ld_lr.uop;
    } else if (t.will_fire_store_commit) {
      dmem_uop = st_ce.uop;
      dmem_data = store_gen_data(st_ce.uop.mem_size, st_ce.data);
    } else if (t.will_fire_load_wakeup) {
      dmem_uop = ld_lw.uop;
    } else if (t.will_fire_hella_incoming || t.will_fire_hella_wakeup) {
      dmem_uop.mem_cmd = 0;
      dmem_uop.mem_size = 3;
      dmem_is_hella = true;
    }
    LSU_glue_io::store_io_dmem_req_bits_0_bits_uop(out, dmem_uop);
    out.io_dmem_req_bits_0_bits_data = dmem_data;
    out.io_dmem_req_bits_0_bits_is_hella = dmem_is_hella;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 30 outputs:
    //   io_core_dis_ldq_idx_1 io_core_dis_stq_idx_1 io_core_exe_0_fresp_bits_data
    //   io_core_exe_0_fresp_bits_uop_br_mask io_core_exe_0_fresp_bits_uop_dst_rtype
    //   io_core_exe_0_fresp_bits_uop_fp_val io_core_exe_0_fresp_bits_uop_is_amo
    //   io_core_exe_0_fresp_bits_uop_mem_size io_core_exe_0_fresp_bits_uop_pdst io_core_exe_0_fresp_bits_uop_rob_idx
    //   io_core_exe_0_fresp_bits_uop_stq_idx io_core_exe_0_fresp_bits_uop_uopc io_core_exe_0_fresp_bits_uop_uses_stq
    //   io_core_exe_0_fresp_valid io_core_exe_0_iresp_bits_data io_core_exe_0_iresp_bits_uop_dst_rtype
    //   io_core_exe_0_iresp_bits_uop_is_amo io_core_exe_0_iresp_bits_uop_pdst io_core_exe_0_iresp_bits_uop_rob_idx
    //   io_core_exe_0_iresp_bits_uop_uses_stq io_core_exe_0_iresp_valid io_core_ld_miss io_core_ldq_full_1
    //   io_core_stq_full_1 io_dmem_force_order io_dmem_req_bits_0_bits_addr io_dmem_req_bits_0_valid
    //   io_dmem_req_valid io_dmem_s1_kill_0 io_hellacache_resp_valid
    //   inputs that become readable at this phase (39):
    //     dtlb__io_ptw_req_bits_valid dtlb__io_resp_0_ae_ld dtlb__io_resp_0_ae_st dtlb__io_resp_0_cacheable
    //     dtlb__io_resp_0_ma_ld dtlb__io_resp_0_ma_st dtlb__io_resp_0_miss dtlb__io_resp_0_paddr
    //     dtlb__io_resp_0_pf_ld dtlb__io_resp_0_pf_st io_core_commit_valids_0 io_core_commit_valids_1
    //     io_core_dis_uops_0_bits_br_mask io_core_dis_uops_0_bits_pdst io_core_dis_uops_0_bits_prs1
    //     io_core_dis_uops_0_bits_prs1_busy io_core_dis_uops_0_bits_prs2 io_core_dis_uops_0_bits_prs2_busy
    //     io_core_dis_uops_0_bits_prs3_busy io_core_dis_uops_0_bits_rob_idx io_core_dis_uops_0_bits_stale_pdst
    //     io_core_dis_uops_0_valid io_core_dis_uops_1_bits_br_mask io_core_dis_uops_1_bits_pdst
    //     io_core_dis_uops_1_bits_rob_idx io_core_fence_dmem io_core_fp_stdata_bits_data io_dmem_nack_0_valid
    //     io_dmem_perf_acquire io_dmem_req_ready io_dmem_resp_0_bits_data io_dmem_resp_0_bits_is_hella
    //     io_dmem_resp_0_bits_uop_is_amo io_dmem_resp_0_bits_uop_ldq_idx io_dmem_resp_0_bits_uop_stq_idx
    //     io_dmem_resp_0_bits_uop_uses_ldq io_dmem_resp_0_bits_uop_uses_stq io_dmem_resp_0_valid
    //     io_ptw_resp_bits_homogeneous
    // lsu.scala:320 dispatch slot 1 outputs (uses dis_uops_0 only)
    const bool dis_ld_val_0 = (in.io_core_dis_uops_0_valid != 0) &&
                              (in.io_core_dis_uops_0_bits_uses_ldq != 0) &&
                              (in.io_core_dis_uops_0_bits_exception == 0);
    const bool dis_st_val_0 = (in.io_core_dis_uops_0_valid != 0) &&
                              (in.io_core_dis_uops_0_bits_uses_stq != 0) &&
                              (in.io_core_dis_uops_0_bits_exception == 0);
    const uint8_t ld_enq_idx_1 = dis_ld_val_0 ? wrap_inc<boom_cfg::kNumLdqEntries>(q.ldq_tail) : q.ldq_tail;
    const uint8_t st_enq_idx_1 = dis_st_val_0 ? wrap_inc<boom_cfg::kNumStqEntries>(q.stq_tail) : q.stq_tail;
    out.io_core_dis_ldq_idx_1 = ld_enq_idx_1;
    out.io_core_dis_stq_idx_1 = st_enq_idx_1;
    out.io_core_ldq_full_1 = wrap_inc<boom_cfg::kNumLdqEntries>(ld_enq_idx_1) == q.ldq_head;
    out.io_core_stq_full_1 = wrap_inc<boom_cfg::kNumStqEntries>(st_enq_idx_1) == q.stq_head;

    // lsu.scala:365,1505 dmem.force_order
    out.io_dmem_force_order = t.store_needs_order || (in.io_core_fence_dmem != 0);

    // lsu.scala:714-718 TLB response & paddr
    t.exe_tlb_miss = t.exe_tlb_valid && (in.dtlb__io_resp_0_miss != 0);
    t.exe_tlb_uncacheable = (in.dtlb__io_resp_0_cacheable == 0);
    const uint64_t pg_mask = (1ull << kCorePgIdxBits) - 1ull;
    const uint64_t paddr_mask = (1ull << kPAddrBits) - 1ull;
    t.exe_tlb_paddr = (((uint64_t)in.dtlb__io_resp_0_paddr & ~pg_mask) | (t.exe_tlb_vaddr & pg_mask)) & paddr_mask;

    // lsu.scala:740-835 dmem_req valid & addr
    if (t.will_fire_load_incoming || t.will_fire_load_retry) {
      t.dmem_req_valid = !t.exe_tlb_miss && !t.exe_tlb_uncacheable;
      t.dmem_req_addr  = t.exe_tlb_paddr;
    } else if (t.will_fire_store_commit) {
      t.dmem_req_valid = true;
      t.dmem_req_addr  = q.stq.get(q.stq_execute_head).addr;
    } else if (t.will_fire_load_wakeup) {
      t.dmem_req_valid = true;
      t.dmem_req_addr  = q.ldq.get(q.ldq_wakeup_idx).addr;
    } else if (t.will_fire_hella_incoming) {
      t.dmem_req_valid = (in.io_hellacache_s1_kill == 0);
      t.dmem_req_addr  = t.exe_tlb_paddr;
    } else if (t.will_fire_hella_wakeup) {
      t.dmem_req_valid = true;
      t.dmem_req_addr  = q.hella_paddr;
    } else {
      t.dmem_req_valid = false;
      t.dmem_req_addr  = 0;
    }
    out.io_dmem_req_valid = t.dmem_req_valid;
    out.io_dmem_req_bits_0_valid = t.dmem_req_valid;
    out.io_dmem_req_bits_0_bits_addr = t.dmem_req_addr;

    t.dmem_req_fire = t.dmem_req_valid && (in.io_dmem_req_ready != 0);
    if (t.will_fire_load_incoming) {
      if (t.dmem_req_fire) t.s0_executing_loads |= (Tmp::LdqMask)(1u << in.io_core_exe_0_req_bits_uop_ldq_idx);
    } else if (t.will_fire_load_retry) {
      if (t.dmem_req_fire) t.s0_executing_loads |= (Tmp::LdqMask)(1u << q.ldq_retry_idx);
    } else if (t.will_fire_load_wakeup) {
      if (t.dmem_req_fire) t.s0_executing_loads |= (Tmp::LdqMask)(1u << q.ldq_wakeup_idx);
    }

    // lsu.scala:1571 hellacache resp_valid
    out.io_hellacache_resp_valid = (q.hella_state == kHWait) &&
                                   (in.io_dmem_resp_0_valid != 0) &&
                                   (in.io_dmem_resp_0_bits_is_hella != 0);

    // lsu.scala:1294-1311 nacking_loads (used in LCAM s1_kill)
    if ((in.io_dmem_nack_0_valid != 0) && (in.io_dmem_nack_0_bits_is_hella == 0) && (in.io_dmem_nack_0_bits_uop_uses_ldq != 0)) {
      t.nacking_loads = (Tmp::LdqMask)(1u << in.io_dmem_nack_0_bits_uop_ldq_idx);
    }

    // lsu.scala:1005-1180 LCAM search (s1_kill, failed_loads, mem_forward)
    const bool do_st_search = (q.fired_stad_incoming || q.fired_sta_incoming || q.fired_sta_retry) && !q.mem_tlb_miss;
    const bool do_ld_search = ((q.fired_load_incoming || q.fired_load_retry) && !q.mem_tlb_miss) || q.fired_load_wakeup;
    const bool do_rel_search = q.fired_release;

    uint64_t lcam_addr = q.mem_paddr;
    if (q.fired_stad_incoming || q.fired_sta_incoming || q.fired_sta_retry) {
      lcam_addr = q.lcam_st_addr_d1;
    } else if (q.fired_release) {
      lcam_addr = q.lcam_rel_addr_d1;
    }

    uint8_t lcam_mem_size = 0;
    uint8_t lcam_youngest_stq_idx = 0;
    uint16_t lcam_br_mask = 0;
    Tmp::StqMask lcam_st_dep_mask = 0;
    if (do_st_search) {
      if (q.fired_stad_incoming || q.fired_sta_incoming) {
        lcam_mem_size = q.mem_stq_incoming_mem_size;
        lcam_youngest_stq_idx = q.mem_stq_incoming_stq_idx;
        lcam_br_mask = q.mem_stq_incoming_br_mask;
      } else if (q.fired_sta_retry) {
        lcam_mem_size = q.mem_stq_retry_mem_size;
        lcam_youngest_stq_idx = q.mem_stq_retry_stq_idx;
        lcam_br_mask = q.mem_stq_retry_br_mask;
      }
    } else if (do_ld_search) {
      if (q.fired_load_incoming) {
        lcam_mem_size = q.mem_ldq_incoming_mem_size;
        lcam_youngest_stq_idx = q.mem_ldq_incoming_stq_idx;
        lcam_br_mask = q.mem_ldq_incoming_br_mask;
        lcam_st_dep_mask = q.mem_ldq_incoming_st_dep_mask;
      } else if (q.fired_load_retry) {
        lcam_mem_size = q.mem_ldq_retry_mem_size;
        lcam_youngest_stq_idx = q.mem_ldq_retry_stq_idx;
        lcam_br_mask = q.mem_ldq_retry_br_mask;
        lcam_st_dep_mask = q.mem_ldq_retry_st_dep_mask;
      } else if (q.fired_load_wakeup) {
        lcam_mem_size = q.mem_ldq_wakeup_mem_size;
        lcam_youngest_stq_idx = q.mem_ldq_wakeup_stq_idx;
        lcam_br_mask = q.mem_ldq_wakeup_br_mask;
        lcam_st_dep_mask = q.mem_ldq_wakeup_st_dep_mask;
      }
    }

    const uint8_t lcam_mask = gen_byte_mask(lcam_addr, lcam_mem_size);
    uint8_t lcam_ldq_idx = 0;
    if (q.fired_load_incoming) lcam_ldq_idx = q.mem_incoming_ldq_idx;
    else if (q.fired_load_wakeup) lcam_ldq_idx = q.lcam_ldq_idx_wakeup_d1;
    else if (q.fired_load_retry) lcam_ldq_idx = q.lcam_ldq_idx_retry_d1;

    uint8_t lcam_stq_idx = 0;
    if (q.fired_stad_incoming || q.fired_sta_incoming) lcam_stq_idx = q.mem_incoming_stq_idx;
    else if (q.fired_sta_retry) lcam_stq_idx = q.lcam_stq_idx_retry_d1;

    bool can_forward = (q.fired_load_incoming || q.fired_load_retry)
                         ? !q.mem_tlb_uncacheable
                         : !chisel::bit(q.ldq_addr_is_uncacheable, lcam_ldq_idx);

    t.s1_set_execute = q.s1_executing_loads;
    bool s1_kill = false;

    const Tmp::LdqMask ldq_active_addr = q.ldq_valid & q.ldq_addr_valid;
    LLMCPP_FOR_EACH_BIT(i, boom_cfg::kNumLdqEntries, ldq_active_addr) {
      const auto& le = q.ldq[i];
      const uint64_t l_addr = le.addr;
      const uint8_t l_mask = gen_byte_mask(l_addr, le.uop.mem_size);
      const bool block_match = (lcam_addr >> kBlockOffBits) == (l_addr >> kBlockOffBits);
      const bool dword_match = block_match && (((lcam_addr >> 3) & 7ull) == ((l_addr >> 3) & 7ull));
      const bool mask_overlap = (l_mask & lcam_mask) != 0;
      const bool l_is_virt = chisel::bit(q.ldq_addr_is_virtual, i);
      const bool l_exec_or_succ = chisel::bit(q.ldq_executed, i) || chisel::bit(q.ldq_succeeded, i);
      const bool l_is_fwd = q.wb_forward_valid && (q.wb_forward_ldq_idx == i);
      const uint8_t l_fwd_stq_idx = l_is_fwd ? q.wb_forward_stq_idx : le.forward_stq_idx;

      if (do_rel_search && block_match) {
        // observed handled in ph_next
      } else if (do_st_search && (l_exec_or_succ || l_is_fwd) && !l_is_virt &&
                 chisel::bit(le.st_dep_mask, lcam_stq_idx) && dword_match && mask_overlap) {
        const bool fwd_is_older = is_older(l_fwd_stq_idx, lcam_stq_idx, le.youngest_stq_idx);
        if (!chisel::bit(q.ldq_forward_std_val, i) || ((l_fwd_stq_idx != lcam_stq_idx) && fwd_is_older)) {
          t.failed_loads |= (Tmp::LdqMask)(1u << i);
        }
      } else if (do_ld_search && !l_is_virt && dword_match && mask_overlap) {
        const bool searcher_is_older = is_older(lcam_ldq_idx, (uint8_t)i, q.ldq_head);
        if (searcher_is_older) {
          if ((l_exec_or_succ || l_is_fwd) && !chisel::bit(q.s1_executing_loads, i) && chisel::bit(q.ldq_observed, i)) {
            t.failed_loads |= (Tmp::LdqMask)(1u << i);
          }
        } else if (lcam_ldq_idx != i) {
          const bool older_nacked = chisel::bit(t.nacking_loads, i) || chisel::bit(q.nacking_loads_d1, i);
          if (!l_exec_or_succ || older_nacked) {
            t.s1_set_execute &= (Tmp::LdqMask)~(1u << lcam_ldq_idx);
            s1_kill = q.dmem_req_fire_d1;
            can_forward = false;
          }
        }
      }
    }

    Tmp::StqMask ldst_addr_matches = 0;
    Tmp::StqMask ldst_fwd_matches = 0;
    if (do_ld_search) {
      const Tmp::StqMask dep_valid = q.stq_valid & lcam_st_dep_mask;
      LLMCPP_FOR_EACH_BIT(i, boom_cfg::kNumStqEntries, dep_valid) {
        const auto& se = q.stq[i];
        const bool dword_match = chisel::bit(q.stq_addr_valid, i) &&
                                 !chisel::bit(q.stq_addr_is_virtual, i) &&
                                 ((se.addr >> 3) & ((1ull << (kCorePAddrBits - 3)) - 1ull)) ==
                                 ((lcam_addr >> 3) & ((1ull << (kCorePAddrBits - 3)) - 1ull));
        const uint8_t write_mask = gen_byte_mask(se.addr, se.uop.mem_size);
        const bool is_fence_or_amo = (se.uop.is_fence != 0) || (se.uop.is_amo != 0);
        if (((lcam_mask & write_mask) == lcam_mask) && !is_fence_or_amo && dword_match && can_forward) {
          ldst_addr_matches |= (Tmp::StqMask)(1u << i);
          ldst_fwd_matches  |= (Tmp::StqMask)(1u << i);
          s1_kill = q.dmem_req_fire_d1;
          t.s1_set_execute &= (Tmp::LdqMask)~(1u << lcam_ldq_idx);
        } else if (((lcam_mask & write_mask) != 0) && dword_match) {
          ldst_addr_matches |= (Tmp::StqMask)(1u << i);
          s1_kill = q.dmem_req_fire_d1;
          t.s1_set_execute &= (Tmp::LdqMask)~(1u << lcam_ldq_idx);
        } else if (is_fence_or_amo) {
          ldst_addr_matches |= (Tmp::StqMask)(1u << i);
          s1_kill = q.dmem_req_fire_d1;
          t.s1_set_execute &= (Tmp::LdqMask)~(1u << lcam_ldq_idx);
        }
      }
    }
    out.io_dmem_s1_kill_0 = s1_kill;

    const uint8_t forwarding_idx = forwarding_age_logic(ldst_addr_matches, lcam_youngest_stq_idx);
    t.mem_forward_valid = chisel::bit(ldst_fwd_matches, forwarding_idx) &&
                          !is_killed_by_branch(in.io_core_brupdate_b1_mispredict_mask, lcam_br_mask) &&
                          !in.io_core_exception &&
                          !q.exc_d1;
    t.mem_forward_ldq_idx = lcam_ldq_idx;
    t.mem_forward_ld_addr = lcam_addr;
    t.mem_forward_stq_idx = forwarding_idx;
    t.ldst_addr_match_any = (ldst_addr_matches != 0);

    // lsu.scala:1313-1384 dmem.resp & wb_forward -> exe.0.{iresp,fresp}
    boom::MicroOp iresp_uop{};
    boom::MicroOp fresp_uop{};
    uint64_t iresp_data = 0;
    uint64_t fresp_data = 0;

    if (in.io_dmem_resp_0_valid != 0) {
      if (in.io_dmem_resp_0_bits_uop_uses_ldq != 0) {
        const auto& luop = q.ldq.get(in.io_dmem_resp_0_bits_uop_ldq_idx).uop;
        t.iresp_valid = (luop.dst_rtype == boom::RT_FIX);
        t.fresp_valid = (luop.dst_rtype == boom::RT_FLT);
        iresp_uop = luop;
        fresp_uop = luop;
        iresp_data = in.io_dmem_resp_0_bits_data;
        fresp_data = in.io_dmem_resp_0_bits_data;
        t.dmem_resp_fired = true;
      } else if (in.io_dmem_resp_0_bits_uop_uses_stq != 0) {
        if (in.io_dmem_resp_0_bits_uop_is_amo != 0) {
          const auto& suop = q.stq.get(in.io_dmem_resp_0_bits_uop_stq_idx).uop;
          t.iresp_valid = true;
          iresp_uop = suop;
          iresp_data = in.io_dmem_resp_0_bits_data;
          t.dmem_resp_fired = true;
        }
      }
    }

    if (!t.dmem_resp_fired && q.wb_forward_valid) {
      const auto& fuop = q.ldq.get(q.wb_forward_ldq_idx).uop;
      const auto& fst  = q.stq.get(q.wb_forward_stq_idx);
      t.wb_forward_data_ready = chisel::bit(q.stq_data_valid, q.wb_forward_stq_idx);
      t.wb_forward_live = !is_killed_by_branch(in.io_core_brupdate_b1_mispredict_mask, fuop.br_mask);
      t.wb_forward_succeed = t.wb_forward_data_ready && t.wb_forward_live;
      const uint64_t stgen_data = store_gen_data(fst.uop.mem_size, fst.data);
      const uint64_t ldgen_data = load_gen_data(fuop.mem_size, fuop.mem_signed != 0, q.wb_forward_ld_addr, stgen_data);
      t.iresp_valid = (fuop.dst_rtype == boom::RT_FIX) && t.wb_forward_succeed;
      t.fresp_valid = (fuop.dst_rtype == boom::RT_FLT) && t.wb_forward_succeed;
      iresp_uop = fuop;
      fresp_uop = fuop;
      iresp_data = ldgen_data;
      fresp_data = ldgen_data;
    }

    out.io_core_exe_0_iresp_valid = t.iresp_valid;
    out.io_core_exe_0_iresp_bits_data = iresp_data;
    LSU_glue_io::store_io_core_exe_0_iresp_bits_uop(out, iresp_uop);

    out.io_core_exe_0_fresp_valid = t.fresp_valid;
    out.io_core_exe_0_fresp_bits_data = (llmcpp::u128)fresp_data;
    LSU_glue_io::store_io_core_exe_0_fresp_bits_uop(out, fresp_uop);

    // lsu.scala:1391-1400 ld_miss
    const bool spec_ld_succeed = !q.spec_ld_wakeup_valid_d1 ||
                                 (t.iresp_valid && (iresp_uop.ldq_idx == q.spec_ld_wakeup_ldq_idx_d1));
    out.io_core_ld_miss = q.spec_ld_wakeup_valid_d1 && !spec_ld_succeed;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const uint16_t b1_misp = in.io_core_brupdate_b1_mispredict_mask;
    const uint16_t b1_res  = in.io_core_brupdate_b1_resolve_mask;

    // -------------------------------------------------------------
    // 1. clear_store clearing st_dep_mask & Enqueue (lsu.scala:228-362)
    // -------------------------------------------------------------
    if (t.clear_store) {
      const D::StqMask clr_mask = (D::StqMask)~(1u << q.stq_head);
      for (int i = 0; i < boom_cfg::kNumLdqEntries; ++i) {
        d.ldq.update(i, [clr_mask](auto& e) { e.st_dep_mask &= clr_mask; });
      }
    }

    D::StqMask next_live_store_mask = t.clear_store ? (D::StqMask)(q.live_store_mask & ~(1u << q.stq_head)) : q.live_store_mask;
    uint8_t ld_enq_idx = q.ldq_tail;
    uint8_t st_enq_idx = q.stq_tail;

    for (int w = 0; w < boom_cfg::kDecodeWidth; ++w) {
      const bool dis_val = (w == 0) ? (in.io_core_dis_uops_0_valid != 0) : (in.io_core_dis_uops_1_valid != 0);
      const bool dis_uses_ldq = (w == 0) ? (in.io_core_dis_uops_0_bits_uses_ldq != 0) : (in.io_core_dis_uops_1_bits_uses_ldq != 0);
      const bool dis_uses_stq = (w == 0) ? (in.io_core_dis_uops_0_bits_uses_stq != 0) : (in.io_core_dis_uops_1_bits_uses_stq != 0);
      const bool dis_xcpt     = (w == 0) ? (in.io_core_dis_uops_0_bits_exception != 0) : (in.io_core_dis_uops_1_bits_exception != 0);
      const bool dis_ld_val = dis_val && dis_uses_ldq && !dis_xcpt;
      const bool dis_st_val = dis_val && dis_uses_stq && !dis_xcpt;

      if (dis_ld_val) {
        boom::MicroOp u{};
        if (w == 0) LSU_glue_io::load_io_core_dis_uops_0_bits(in, u);
        else        LSU_glue_io::load_io_core_dis_uops_1_bits(in, u);
        d.ldq_valid           |= (D::LdqMask)(1u << ld_enq_idx);
        d.ldq_addr_valid      &= (D::LdqMask)~(1u << ld_enq_idx);
        d.ldq_executed        &= (D::LdqMask)~(1u << ld_enq_idx);
        d.ldq_succeeded       &= (D::LdqMask)~(1u << ld_enq_idx);
        d.ldq_order_fail      &= (D::LdqMask)~(1u << ld_enq_idx);
        d.ldq_observed        &= (D::LdqMask)~(1u << ld_enq_idx);
        d.ldq_forward_std_val &= (D::LdqMask)~(1u << ld_enq_idx);
        d.ldq.update(ld_enq_idx, [&](auto& e) {
          e.uop = u;
          e.youngest_stq_idx = st_enq_idx;
          e.st_dep_mask = next_live_store_mask;
        });
        ld_enq_idx = wrap_inc<boom_cfg::kNumLdqEntries>(ld_enq_idx);
      } else if (dis_st_val) {
        boom::MicroOp u{};
        if (w == 0) LSU_glue_io::load_io_core_dis_uops_0_bits(in, u);
        else        LSU_glue_io::load_io_core_dis_uops_1_bits(in, u);
        d.stq_valid      |= (D::StqMask)(1u << st_enq_idx);
        d.stq_addr_valid &= (D::StqMask)~(1u << st_enq_idx);
        d.stq_data_valid &= (D::StqMask)~(1u << st_enq_idx);
        d.stq_committed  &= (D::StqMask)~(1u << st_enq_idx);
        d.stq_succeeded  &= (D::StqMask)~(1u << st_enq_idx);
        d.stq.update(st_enq_idx, [&](auto& e) { e.uop = u; });
      }
      if (dis_st_val) {
        next_live_store_mask |= (D::StqMask)(1u << st_enq_idx);
        st_enq_idx = wrap_inc<boom_cfg::kNumStqEntries>(st_enq_idx);
      }
    }
    d.ldq_tail = ld_enq_idx;
    d.stq_tail = st_enq_idx;

    // -------------------------------------------------------------
    // 2. Exe TLB exceptions & mem_xcpt_valids (lsu.scala:663-736)
    // -------------------------------------------------------------
    const bool ma_ld = t.will_fire_load_incoming && (in.io_core_exe_0_req_bits_mxcpt_valid != 0);
    const bool ma_st = (t.will_fire_sta_incoming || t.will_fire_stad_incoming) && (in.io_core_exe_0_req_bits_mxcpt_valid != 0);
    const bool pf_ld = t.exe_tlb_valid && (in.dtlb__io_resp_0_pf_ld != 0) && t.exe_tlb_uop_uses_ldq && (in.dtlb__io_resp_0_miss == 0);
    const bool pf_st = t.exe_tlb_valid && (in.dtlb__io_resp_0_pf_st != 0) && t.exe_tlb_uop_uses_stq && (in.dtlb__io_resp_0_miss == 0);
    const bool ae_ld = t.exe_tlb_valid && (in.dtlb__io_resp_0_ae_ld != 0) && t.exe_tlb_uop_uses_ldq && (in.dtlb__io_resp_0_miss == 0);
    const bool ae_st = t.exe_tlb_valid && (in.dtlb__io_resp_0_ae_st != 0) && t.exe_tlb_uop_uses_stq && (in.dtlb__io_resp_0_miss == 0);

    d.mem_xcpt_valid = (pf_ld || pf_st || ae_ld || ae_st || ma_ld || ma_st) &&
                       (in.io_core_exception == 0) &&
                       !is_killed_by_branch(b1_misp, t.exe_tlb_uop_br_mask);
    d.mem_xcpt_br_mask  = get_new_br_mask(b1_res, t.exe_tlb_uop_br_mask);
    d.mem_xcpt_rob_idx  = t.exe_tlb_uop_rob_idx;
    d.mem_xcpt_ldq_idx  = t.exe_tlb_uop_ldq_idx;
    d.mem_xcpt_stq_idx  = t.exe_tlb_uop_stq_idx;
    d.mem_xcpt_uses_ldq = t.exe_tlb_uop_uses_ldq;
    d.mem_xcpt_cause    = ma_ld ? kCauseMisalignedLoad :
                          ma_st ? kCauseMisalignedStore :
                          pf_ld ? kCauseLoadPageFault :
                          pf_st ? kCauseStorePageFault :
                          ae_ld ? kCauseLoadAccess : kCauseStoreAccess;
    d.mem_xcpt_vaddr    = t.exe_tlb_vaddr;

    if (q.mem_xcpt_valid) {
      if (q.mem_xcpt_uses_ldq) {
        d.ldq.update(q.mem_xcpt_ldq_idx, [](auto& e) { e.uop.exception = 1; });
      } else {
        d.stq.update(q.mem_xcpt_stq_idx, [](auto& e) { e.uop.exception = 1; });
      }
    }

    // -------------------------------------------------------------
    // 3. Issue to memory & write addr/data into LDQ/STQ (lsu.scala:750-870)
    // -------------------------------------------------------------
    if (t.will_fire_store_commit) {
      if (t.dmem_req_fire) d.stq_execute_head = wrap_inc<boom_cfg::kNumStqEntries>(q.stq_execute_head);
      d.stq_succeeded &= (D::StqMask)~(1u << q.stq_execute_head);
    } else if (t.will_fire_hella_incoming) {
      d.hella_paddr = (uint32_t)t.exe_tlb_paddr;
    }

    if (t.will_fire_load_incoming || t.will_fire_load_retry) {
      const uint8_t lidx = t.will_fire_load_incoming ? in.io_core_exe_0_req_bits_uop_ldq_idx : q.ldq_retry_idx;
      const uint64_t addr = t.exe_tlb_miss ? t.exe_tlb_vaddr : t.exe_tlb_paddr;
      d.ldq_addr_valid |= (D::LdqMask)(1u << lidx);
      if (t.exe_tlb_miss) d.ldq_addr_is_virtual |= (D::LdqMask)(1u << lidx);
      else                d.ldq_addr_is_virtual &= (D::LdqMask)~(1u << lidx);
      if (t.exe_tlb_uncacheable && !t.exe_tlb_miss) d.ldq_addr_is_uncacheable |= (D::LdqMask)(1u << lidx);
      else                                          d.ldq_addr_is_uncacheable &= (D::LdqMask)~(1u << lidx);
      d.ldq.update(lidx, [&](auto& e) {
        e.addr = addr;
        e.uop.pdst = t.exe_tlb_uop_pdst;
      });
    }

    if (t.will_fire_sta_incoming || t.will_fire_stad_incoming || t.will_fire_sta_retry) {
      const uint8_t sidx = (t.will_fire_sta_incoming || t.will_fire_stad_incoming)
                           ? in.io_core_exe_0_req_bits_uop_stq_idx : q.stq_retry_idx;
      const uint64_t addr = t.exe_tlb_miss ? t.exe_tlb_vaddr : t.exe_tlb_paddr;
      if (!pf_st) d.stq_addr_valid |= (D::StqMask)(1u << sidx);
      else        d.stq_addr_valid &= (D::StqMask)~(1u << sidx);
      if (t.exe_tlb_miss) d.stq_addr_is_virtual |= (D::StqMask)(1u << sidx);
      else                d.stq_addr_is_virtual &= (D::StqMask)~(1u << sidx);
      d.stq.update(sidx, [&](auto& e) {
        e.addr = addr;
        e.uop.pdst = t.exe_tlb_uop_pdst;
      });
    }

    const bool fp_stdata_fire = (in.io_core_fp_stdata_valid != 0) && t.fp_stdata_ready;
    if (t.will_fire_std_incoming || t.will_fire_stad_incoming || fp_stdata_fire) {
      const bool from_exe = t.will_fire_std_incoming || t.will_fire_stad_incoming;
      const uint8_t sidx = from_exe ? in.io_core_exe_0_req_bits_uop_stq_idx : in.io_core_fp_stdata_bits_uop_stq_idx;
      const uint64_t sdata = from_exe ? in.io_core_exe_0_req_bits_data : in.io_core_fp_stdata_bits_data;
      d.stq_data_valid |= (D::StqMask)(1u << sidx);
      d.stq.update(sidx, [&](auto& e) { e.data = sdata; });
    }

    // -------------------------------------------------------------
    // 4. Exe -> Mem pipeline registers & clr_bsy (lsu.scala:875-990)
    // -------------------------------------------------------------
    d.p1_block_load_mask = t.block_load_mask;
    d.p2_block_load_mask = q.p1_block_load_mask;
    d.dtlb_miss_rdy_d1   = (in.dtlb__io_miss_rdy != 0);

    // AgePriorityEncoder for ldq_retry_idx, stq_retry_idx, ldq_wakeup_idx (reads Q + block_load_mask)
    const D::LdqMask ldq_blk = t.block_load_mask | q.p1_block_load_mask;
    const D::LdqMask ldq_retry_cand = q.ldq_addr_valid & q.ldq_addr_is_virtual & (D::LdqMask)~ldq_blk;
    d.ldq_retry_idx = age_priority_encoder<boom_cfg::kNumLdqEntries>(ldq_retry_cand, q.ldq_head);

    const D::StqMask stq_retry_cand = q.stq_addr_valid & q.stq_addr_is_virtual;
    d.stq_retry_idx = age_priority_encoder<boom_cfg::kNumStqEntries>(stq_retry_cand, q.stq_commit_head);

    const D::LdqMask ldq_wakeup_cand = q.ldq_addr_valid & (D::LdqMask)~q.ldq_executed &
                                       (D::LdqMask)~q.ldq_succeeded & (D::LdqMask)~q.ldq_addr_is_virtual &
                                       (D::LdqMask)~ldq_blk;
    d.ldq_wakeup_idx = age_priority_encoder<boom_cfg::kNumLdqEntries>(ldq_wakeup_cand, q.ldq_head);

    const bool exe_req_killed = is_killed_by_branch(b1_misp, in.io_core_exe_0_req_bits_uop_br_mask);
    const bool stdf_killed = is_killed_by_branch(b1_misp, in.io_core_fp_stdata_bits_uop_br_mask);
    const auto& ldq_ret_e = q.ldq.get(q.ldq_retry_idx);
    const auto& stq_ret_e = q.stq.get(q.stq_retry_idx);
    const auto& ldq_wak_e = q.ldq.get(q.ldq_wakeup_idx);

    d.fired_load_incoming = t.will_fire_load_incoming && !exe_req_killed;
    d.fired_stad_incoming = t.will_fire_stad_incoming && !exe_req_killed;
    d.fired_sta_incoming  = t.will_fire_sta_incoming  && !exe_req_killed;
    d.fired_std_incoming  = t.will_fire_std_incoming  && !exe_req_killed;
    d.fired_stdf_incoming = fp_stdata_fire && !stdf_killed;
    d.fired_sfence        = t.will_fire_sfence;
    d.fired_release       = t.will_fire_release;
    d.fired_load_retry    = t.will_fire_load_retry  && !is_killed_by_branch(b1_misp, ldq_ret_e.uop.br_mask);
    d.fired_sta_retry     = t.will_fire_sta_retry   && !is_killed_by_branch(b1_misp, stq_ret_e.uop.br_mask);
    d.fired_load_wakeup   = t.will_fire_load_wakeup && !is_killed_by_branch(b1_misp, ldq_wak_e.uop.br_mask);

    d.mem_incoming_br_mask = get_new_br_mask(b1_res, in.io_core_exe_0_req_bits_uop_br_mask);
    d.mem_incoming_rob_idx = in.io_core_exe_0_req_bits_uop_rob_idx;
    d.mem_incoming_ldq_idx = in.io_core_exe_0_req_bits_uop_ldq_idx;
    d.mem_incoming_stq_idx = in.io_core_exe_0_req_bits_uop_stq_idx;
    d.mem_incoming_pdst    = in.io_core_exe_0_req_bits_uop_pdst;
    d.mem_incoming_fp_val  = (in.io_core_exe_0_req_bits_uop_fp_val != 0);

    const uint8_t inc_ldq_idx = in.io_core_exe_0_req_bits_uop_ldq_idx;
    const auto& ldq_inc_e = q.ldq.get(inc_ldq_idx);
    d.mem_ldq_incoming_br_mask     = get_new_br_mask(b1_res, ldq_inc_e.uop.br_mask);
    d.mem_ldq_incoming_stq_idx     = ldq_inc_e.uop.stq_idx;
    d.mem_ldq_incoming_mem_size    = ldq_inc_e.uop.mem_size;
    d.mem_ldq_incoming_st_dep_mask = ldq_inc_e.st_dep_mask;

    const uint8_t inc_stq_idx = in.io_core_exe_0_req_bits_uop_stq_idx;
    const auto& stq_inc_e = q.stq.get(inc_stq_idx);
    d.mem_stq_incoming_valid           = chisel::bit(q.stq_valid, inc_stq_idx) && !is_killed_by_branch(b1_misp, stq_inc_e.uop.br_mask);
    d.mem_stq_incoming_br_mask         = get_new_br_mask(b1_res, stq_inc_e.uop.br_mask);
    d.mem_stq_incoming_rob_idx         = stq_inc_e.uop.rob_idx;
    d.mem_stq_incoming_stq_idx         = stq_inc_e.uop.stq_idx;
    d.mem_stq_incoming_mem_size        = stq_inc_e.uop.mem_size;
    d.mem_stq_incoming_is_amo          = (stq_inc_e.uop.is_amo != 0);
    d.mem_stq_incoming_addr_valid      = chisel::bit(q.stq_addr_valid, inc_stq_idx);
    d.mem_stq_incoming_addr_is_virtual = chisel::bit(q.stq_addr_is_virtual, inc_stq_idx);
    d.mem_stq_incoming_data_valid      = chisel::bit(q.stq_data_valid, inc_stq_idx);

    d.mem_ldq_wakeup_br_mask     = get_new_br_mask(b1_res, ldq_wak_e.uop.br_mask);
    d.mem_ldq_wakeup_stq_idx     = ldq_wak_e.uop.stq_idx;
    d.mem_ldq_wakeup_mem_size    = ldq_wak_e.uop.mem_size;
    d.mem_ldq_wakeup_st_dep_mask = ldq_wak_e.st_dep_mask;

    d.mem_ldq_retry_br_mask     = get_new_br_mask(b1_res, ldq_ret_e.uop.br_mask);
    d.mem_ldq_retry_stq_idx     = ldq_ret_e.uop.stq_idx;
    d.mem_ldq_retry_mem_size    = ldq_ret_e.uop.mem_size;
    d.mem_ldq_retry_st_dep_mask = ldq_ret_e.st_dep_mask;

    d.mem_stq_retry_valid      = chisel::bit(q.stq_valid, q.stq_retry_idx) && !is_killed_by_branch(b1_misp, stq_ret_e.uop.br_mask);
    d.mem_stq_retry_br_mask    = get_new_br_mask(b1_res, stq_ret_e.uop.br_mask);
    d.mem_stq_retry_rob_idx    = stq_ret_e.uop.rob_idx;
    d.mem_stq_retry_stq_idx    = stq_ret_e.uop.stq_idx;
    d.mem_stq_retry_mem_size   = stq_ret_e.uop.mem_size;
    d.mem_stq_retry_is_amo     = (stq_ret_e.uop.is_amo != 0);
    d.mem_stq_retry_data_valid = chisel::bit(q.stq_data_valid, q.stq_retry_idx);

    d.mem_stdf_br_mask = get_new_br_mask(b1_res, in.io_core_fp_stdata_bits_uop_br_mask);
    d.mem_stdf_rob_idx = in.io_core_fp_stdata_bits_uop_rob_idx;
    d.mem_stdf_stq_idx = in.io_core_fp_stdata_bits_uop_stq_idx;

    d.mem_tlb_miss        = t.exe_tlb_miss;
    d.mem_tlb_uncacheable = t.exe_tlb_uncacheable;
    d.mem_paddr           = t.dmem_req_addr;
    d.lcam_st_addr_d1     = (uint32_t)t.exe_tlb_paddr;
    d.lcam_rel_addr_d1    = in.io_dmem_release_bits_address;
    d.lcam_ldq_idx_wakeup_d1 = q.ldq_wakeup_idx;
    d.lcam_ldq_idx_retry_d1  = q.ldq_retry_idx;
    d.lcam_stq_idx_retry_d1  = q.stq_retry_idx;

    // clr_bsy pipeline
    d.exc_d1 = (in.io_core_exception != 0);
    d.exc_d2 = q.exc_d1;

    d.clr_bsy_valid = false;
    d.clr_bsy_rob_idx = 0;
    d.clr_bsy_brmask = 0;
    if (q.fired_stad_incoming) {
      d.clr_bsy_valid = q.mem_stq_incoming_valid && !q.mem_tlb_miss && !q.mem_stq_incoming_is_amo &&
                        !is_killed_by_branch(b1_misp, q.mem_stq_incoming_br_mask);
      d.clr_bsy_rob_idx = q.mem_stq_incoming_rob_idx;
      d.clr_bsy_brmask  = get_new_br_mask(b1_res, q.mem_stq_incoming_br_mask);
    } else if (q.fired_sta_incoming) {
      d.clr_bsy_valid = q.mem_stq_incoming_valid && q.mem_stq_incoming_data_valid && !q.mem_tlb_miss &&
                        !q.mem_stq_incoming_is_amo && !is_killed_by_branch(b1_misp, q.mem_stq_incoming_br_mask);
      d.clr_bsy_rob_idx = q.mem_stq_incoming_rob_idx;
      d.clr_bsy_brmask  = get_new_br_mask(b1_res, q.mem_stq_incoming_br_mask);
    } else if (q.fired_std_incoming) {
      d.clr_bsy_valid = q.mem_stq_incoming_valid && q.mem_stq_incoming_addr_valid &&
                        !q.mem_stq_incoming_addr_is_virtual && !q.mem_stq_incoming_is_amo &&
                        !is_killed_by_branch(b1_misp, q.mem_stq_incoming_br_mask);
      d.clr_bsy_rob_idx = q.mem_stq_incoming_rob_idx;
      d.clr_bsy_brmask  = get_new_br_mask(b1_res, q.mem_stq_incoming_br_mask);
    } else if (q.fired_sfence) {
      d.clr_bsy_valid   = true;
      d.clr_bsy_rob_idx = q.mem_incoming_rob_idx;
      d.clr_bsy_brmask  = get_new_br_mask(b1_res, q.mem_incoming_br_mask);
    } else if (q.fired_sta_retry) {
      d.clr_bsy_valid = q.mem_stq_retry_valid && q.mem_stq_retry_data_valid && !q.mem_tlb_miss &&
                        !q.mem_stq_retry_is_amo && !is_killed_by_branch(b1_misp, q.mem_stq_retry_br_mask);
      d.clr_bsy_rob_idx = q.mem_stq_retry_rob_idx;
      d.clr_bsy_brmask  = get_new_br_mask(b1_res, q.mem_stq_retry_br_mask);
    }

    d.stdf_clr_bsy_valid = false;
    d.stdf_clr_bsy_rob_idx = 0;
    d.stdf_clr_bsy_brmask = 0;
    if (q.fired_stdf_incoming) {
      const uint8_t s_idx = q.mem_stdf_stq_idx;
      d.stdf_clr_bsy_valid = chisel::bit(q.stq_valid, s_idx) && chisel::bit(q.stq_addr_valid, s_idx) &&
                             !chisel::bit(q.stq_addr_is_virtual, s_idx) && !q.stq.get(s_idx).uop.is_amo &&
                             !is_killed_by_branch(b1_misp, q.mem_stdf_br_mask);
      d.stdf_clr_bsy_rob_idx = q.mem_stdf_rob_idx;
      d.stdf_clr_bsy_brmask  = get_new_br_mask(b1_res, q.mem_stdf_br_mask);
    }

    if (in.reset) {
      d.clr_bsy_valid = false;
      d.stdf_clr_bsy_valid = false;
    }

    // -------------------------------------------------------------
    // 5. LCAM updates: observed, order_fail, executed, forwarding, r_xcpt (lsu.scala:1094-1275)
    // -------------------------------------------------------------
    if (q.fired_release) {
      const D::LdqMask ldq_active_addr = q.ldq_valid & q.ldq_addr_valid;
      LLMCPP_FOR_EACH_BIT(i, boom_cfg::kNumLdqEntries, ldq_active_addr) {
        if ((q.lcam_rel_addr_d1 >> kBlockOffBits) == (q.ldq[i].addr >> kBlockOffBits)) {
          d.ldq_observed |= (D::LdqMask)(1u << i);
        }
      }
    }
    d.ldq_order_fail |= t.failed_loads;
    d.ldq_executed   |= t.s1_set_execute;

    d.s1_executing_loads = t.s0_executing_loads;
    d.nacking_loads_d1   = t.nacking_loads;
    d.dmem_req_fire_d1   = t.dmem_req_fire;
    d.wb_forward_valid   = t.mem_forward_valid;
    d.wb_forward_ldq_idx = t.mem_forward_ldq_idx;
    d.wb_forward_ld_addr = t.mem_forward_ld_addr;
    d.wb_forward_stq_idx = t.mem_forward_stq_idx;

    d.block_load_wakeup_addr_conflict = t.ldst_addr_match_any && !t.mem_forward_valid;
    if (t.will_fire_store_commit || !t.can_fire_store_commit) {
      d.store_blocked_counter = 0;
    } else {
      d.store_blocked_counter = (q.store_blocked_counter == 15) ? 15u : (uint8_t)(q.store_blocked_counter + 1u);
    }

    // r_xcpt (lsu.scala:1214-1258)
    const uint8_t l_idx = age_priority_encoder<boom_cfg::kNumLdqEntries>(t.failed_loads, q.ldq_head);
    const bool ld_xcpt_valid = (t.failed_loads != 0);
    const auto& ld_xcpt_uop = q.ldq.get(l_idx).uop;
    const bool use_mem_xcpt = (q.mem_xcpt_valid && is_older(q.mem_xcpt_rob_idx, ld_xcpt_uop.rob_idx, in.io_core_rob_head_idx)) || !ld_xcpt_valid;
    const uint16_t xcpt_br_mask = use_mem_xcpt ? q.mem_xcpt_br_mask : ld_xcpt_uop.br_mask;
    const uint8_t  xcpt_rob_idx = use_mem_xcpt ? q.mem_xcpt_rob_idx : ld_xcpt_uop.rob_idx;

    if (in.reset) {
      d.r_xcpt_valid = false;
    } else {
      d.r_xcpt_valid = (ld_xcpt_valid || q.mem_xcpt_valid) &&
                       (in.io_core_exception == 0) &&
                       !is_killed_by_branch(b1_misp, xcpt_br_mask);
    }
    d.r_xcpt_uop_br_mask = get_new_br_mask(b1_res, xcpt_br_mask);
    d.r_xcpt_uop_rob_idx = xcpt_rob_idx;
    d.r_xcpt_cause       = use_mem_xcpt ? q.mem_xcpt_cause : (uint8_t)boom::MINI_EXCEPTION_MEM_ORDERING;
    d.r_xcpt_badvaddr    = q.mem_xcpt_vaddr;

    d.spec_ld_wakeup_valid_d1   = t.spec_ld_wakeup_valid;
    d.spec_ld_wakeup_ldq_idx_d1 = q.mem_incoming_ldq_idx;

    // -------------------------------------------------------------
    // 6. Memory nacks, responses, wb_forward state updates (lsu.scala:1291-1386)
    // -------------------------------------------------------------
    if ((in.io_dmem_nack_0_valid != 0) && (in.io_dmem_nack_0_bits_is_hella == 0)) {
      if (in.io_dmem_nack_0_bits_uop_uses_ldq != 0) {
        d.ldq_executed &= (D::LdqMask)~(1u << in.io_dmem_nack_0_bits_uop_ldq_idx);
      } else if (is_older(in.io_dmem_nack_0_bits_uop_stq_idx, q.stq_execute_head, q.stq_head)) {
        d.stq_execute_head = in.io_dmem_nack_0_bits_uop_stq_idx;
      }
    }

    if (in.io_dmem_resp_0_valid != 0) {
      if (in.io_dmem_resp_0_bits_uop_uses_ldq != 0) {
        const uint8_t lidx = in.io_dmem_resp_0_bits_uop_ldq_idx;
        if (t.iresp_valid || t.fresp_valid) d.ldq_succeeded |= (D::LdqMask)(1u << lidx);
        else                                d.ldq_succeeded &= (D::LdqMask)~(1u << lidx);
      } else if (in.io_dmem_resp_0_bits_uop_uses_stq != 0) {
        d.stq_succeeded |= (D::StqMask)(1u << in.io_dmem_resp_0_bits_uop_stq_idx);
      }
    }

    if (!t.dmem_resp_fired && q.wb_forward_valid && t.wb_forward_succeed) {
      const uint8_t f_idx = q.wb_forward_ldq_idx;
      d.ldq_succeeded       |= (D::LdqMask)(1u << f_idx);
      d.ldq_forward_std_val |= (D::LdqMask)(1u << f_idx);
      d.ldq.update(f_idx, [&](auto& e) { e.forward_stq_idx = q.wb_forward_stq_idx; });
    }

    // -------------------------------------------------------------
    // 7. Branch mispredict / resolve kill (lsu.scala:1406-1444)
    // -------------------------------------------------------------
    D::StqMask st_brkilled_mask = 0;
    LLMCPP_FOR_EACH_BIT(i, boom_cfg::kNumStqEntries, q.stq_valid) {
      const uint16_t bm = q.stq[i].uop.br_mask;
      d.stq.update(i, [&](auto& e) { e.uop.br_mask = get_new_br_mask(b1_res, bm); });
      if (is_killed_by_branch(b1_misp, bm)) {
        d.stq_valid      &= (D::StqMask)~(1u << i);
        d.stq_addr_valid &= (D::StqMask)~(1u << i);
        d.stq_data_valid &= (D::StqMask)~(1u << i);
        st_brkilled_mask |= (D::StqMask)(1u << i);
      }
    }

    LLMCPP_FOR_EACH_BIT(i, boom_cfg::kNumLdqEntries, q.ldq_valid) {
      const uint16_t bm = q.ldq[i].uop.br_mask;
      d.ldq.update(i, [&](auto& e) { e.uop.br_mask = get_new_br_mask(b1_res, bm); });
      if (is_killed_by_branch(b1_misp, bm)) {
        d.ldq_valid      &= (D::LdqMask)~(1u << i);
        d.ldq_addr_valid &= (D::LdqMask)~(1u << i);
      }
    }

    if ((in.io_core_brupdate_b2_mispredict != 0) && (in.io_core_exception == 0)) {
      d.stq_tail = in.io_core_brupdate_b2_uop_stq_idx;
      d.ldq_tail = in.io_core_brupdate_b2_uop_ldq_idx;
    }

    // -------------------------------------------------------------
    // 8. Commit dequeue & clear_store (lsu.scala:1450-1525)
    // -------------------------------------------------------------
    uint8_t temp_stq_commit_head = q.stq_commit_head;
    uint8_t temp_ldq_head        = q.ldq_head;
    for (int w = 0; w < boom_cfg::kDecodeWidth; ++w) {
      const bool cv = (w == 0) ? (in.io_core_commit_valids_0 != 0) : (in.io_core_commit_valids_1 != 0);
      const bool c_st = cv && ((w == 0) ? (in.io_core_commit_uops_0_uses_stq != 0) : (in.io_core_commit_uops_1_uses_stq != 0));
      const bool c_ld = cv && ((w == 0) ? (in.io_core_commit_uops_0_uses_ldq != 0) : (in.io_core_commit_uops_1_uses_ldq != 0));
      if (c_st) {
        d.stq_committed |= (D::StqMask)(1u << temp_stq_commit_head);
      } else if (c_ld) {
        d.ldq_valid           &= (D::LdqMask)~(1u << temp_ldq_head);
        d.ldq_addr_valid      &= (D::LdqMask)~(1u << temp_ldq_head);
        d.ldq_executed        &= (D::LdqMask)~(1u << temp_ldq_head);
        d.ldq_succeeded       &= (D::LdqMask)~(1u << temp_ldq_head);
        d.ldq_order_fail      &= (D::LdqMask)~(1u << temp_ldq_head);
        d.ldq_forward_std_val &= (D::LdqMask)~(1u << temp_ldq_head);
      }
      if (c_st) temp_stq_commit_head = wrap_inc<boom_cfg::kNumStqEntries>(temp_stq_commit_head);
      if (c_ld) temp_ldq_head        = wrap_inc<boom_cfg::kNumLdqEntries>(temp_ldq_head);
    }
    d.stq_commit_head = temp_stq_commit_head;
    d.ldq_head        = temp_ldq_head;

    if (t.clear_store) {
      d.stq_valid      &= (D::StqMask)~(1u << q.stq_head);
      d.stq_addr_valid &= (D::StqMask)~(1u << q.stq_head);
      d.stq_data_valid &= (D::StqMask)~(1u << q.stq_head);
      d.stq_succeeded  &= (D::StqMask)~(1u << q.stq_head);
      d.stq_committed  &= (D::StqMask)~(1u << q.stq_head);
      d.stq_head = wrap_inc<boom_cfg::kNumStqEntries>(q.stq_head);
      if (q.stq.get(q.stq_head).uop.is_fence) {
        d.stq_execute_head = wrap_inc<boom_cfg::kNumStqEntries>(q.stq_execute_head);
      }
    }

    // -------------------------------------------------------------
    // 9. HellaCache state machine (lsu.scala:1537-1595)
    // -------------------------------------------------------------
    if (in.reset) {
      d.hella_state = kHReady;
    } else {
      switch (q.hella_state) {
        case kHReady:
          if (in.io_hellacache_req_valid != 0) {
            d.hella_req_addr = in.io_hellacache_req_bits_addr;
            d.hella_state = kHS1;
          }
          break;
        case kHS1:
          d.hella_xcpt_ae_ld = (in.dtlb__io_resp_0_ae_ld != 0);
          d.hella_xcpt_any = (in.dtlb__io_resp_0_ma_ld != 0) || (in.dtlb__io_resp_0_ma_st != 0) ||
                             (in.dtlb__io_resp_0_pf_ld != 0) || (in.dtlb__io_resp_0_pf_st != 0) ||
                             (in.dtlb__io_resp_0_ae_ld != 0) || (in.dtlb__io_resp_0_ae_st != 0);
          if (in.io_hellacache_s1_kill != 0) {
            d.hella_state = (t.will_fire_hella_incoming && t.dmem_req_fire) ? kHDead : kHReady;
          } else if (t.will_fire_hella_incoming && t.dmem_req_fire) {
            d.hella_state = kHS2;
          } else {
            d.hella_state = kHS2Nack;
          }
          break;
        case kHS2Nack:
          d.hella_state = kHReady;
          break;
        case kHS2:
          d.hella_state = q.hella_xcpt_any ? kHDead : kHWait;
          break;
        case kHWait:
          if ((in.io_dmem_resp_0_valid != 0) && (in.io_dmem_resp_0_bits_is_hella != 0)) {
            d.hella_state = kHReady;
          } else if ((in.io_dmem_nack_0_valid != 0) && (in.io_dmem_nack_0_bits_is_hella != 0)) {
            d.hella_state = kHReplay;
          }
          break;
        case kHReplay:
          if (t.will_fire_hella_wakeup && t.dmem_req_fire) {
            d.hella_state = kHWait;
          }
          break;
        case kHDead:
          if ((in.io_dmem_resp_0_valid != 0) && (in.io_dmem_resp_0_bits_is_hella != 0)) {
            d.hella_state = kHReady;
          }
          break;
        default:
          break;
      }
    }

    // -------------------------------------------------------------
    // 10. Exception / Reset & live_store_mask (lsu.scala:1600-1652)
    // -------------------------------------------------------------
    D::StqMask st_exc_killed_mask = 0;
    if ((in.reset != 0) || (in.io_core_exception != 0)) {
      d.ldq_head = 0;
      d.ldq_tail = 0;
      if (in.reset != 0) {
        d.stq_head         = 0;
        d.stq_tail         = 0;
        d.stq_commit_head  = 0;
        d.stq_execute_head = 0;
        d.stq_valid        = 0;
        d.stq_addr_valid   = 0;
        d.stq_data_valid   = 0;
        const boom::MicroOp nu = null_uop();
        for (int i = 0; i < boom_cfg::kNumStqEntries; ++i) {
          d.stq.update(i, [&](auto& e) { e.uop = nu; });
        }
      } else {
        d.stq_tail = q.stq_commit_head;
        const D::StqMask uncomm_unsucc = (D::StqMask)(~q.stq_committed & ~q.stq_succeeded);
        d.stq_valid          &= (D::StqMask)~uncomm_unsucc;
        d.stq_addr_valid     &= (D::StqMask)~uncomm_unsucc;
        d.stq_data_valid     &= (D::StqMask)~uncomm_unsucc;
        st_exc_killed_mask = uncomm_unsucc;
      }
      d.ldq_valid      = 0;
      d.ldq_addr_valid = 0;
      d.ldq_executed   = 0;
    }

    d.live_store_mask = (in.reset != 0) ? (D::StqMask)0 :
                        (D::StqMask)(next_live_store_mask & ~st_brkilled_mask & ~st_exc_killed_mask);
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
