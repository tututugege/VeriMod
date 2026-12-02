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
    static constexpr unsigned kLdq = boom_cfg::kNumLdqEntries, kStq = boom_cfg::kNumStqEntries;
    using LMask = boom_cfg::uint_for_t<kLdq>;
    using SMask = boom_cfg::uint_for_t<kStq>;
    enum HellaState { h_ready, h_s1, h_s2, h_s2_nack, h_wait, h_replay, h_dead };
    enum Op { load_incoming, stad_incoming, sta_incoming, std_incoming, sfence, release,
              hella_incoming, hella_wakeup, load_retry, sta_retry, load_wakeup, store_commit };
    struct LDQEntry {
      boom::MicroOp uop;
      uint64_t addr{};
      SMask st_dep_mask{};
      unsigned youngest_stq_idx{}, forward_stq_idx{};
    };
    struct STQEntry {
      boom::MicroOp uop;
      uint64_t addr{}, data{};
    };
    struct BusyClear { bool valid{}; unsigned rob_idx{}, br_mask{}; };
    struct MemStage {
      unsigned fired{}, ldq_idx{}, stq_idx{}, st_dep_mask{};
      bool tlb_miss{}, tlb_uncacheable{}, dmem_req_fire{};
      uint64_t lcam_addr{};
      unsigned incoming_pdst{}, incoming_ldq_idx{};
      bool incoming_fp{};
      unsigned lcam_size{}, lcam_stq_tag{}, lcam_br_mask{};
      BusyClear busy{}, stdf{};
      unsigned stdf_stq_idx{};
    };
    llmcpp::DArr<LDQEntry, kLdq> ldq;
    llmcpp::DArr<STQEntry, kStq> stq;
    LMask ldq_valid{}, ldq_addr_valid{}, executed{}, ld_succeeded{}, order_fail{}, observed{}, forward_std_val{};
    LMask ldq_addr_virtual{}, ldq_addr_uncacheable{};
    SMask stq_valid{}, stq_addr_valid{}, stq_addr_virtual{}, stq_data_valid{}, committed{}, st_succeeded{};
    unsigned ldq_head{}, ldq_tail{}, stq_head{}, stq_tail{}, stq_commit_head{}, stq_execute_head{};
    SMask live_store_mask{};
    LMask p1_block_load_mask{}, p2_block_load_mask{}, s1_executing_loads{}, prev_nacking_loads{};
    unsigned ldq_retry_idx{}, stq_retry_idx{}, ldq_wakeup_idx{};
    bool miss_rdy{}, block_load_wakeup{};
    unsigned store_blocked_counter{};
    MemStage mem{};
    BusyClear clr_bsy{}, stdf_clr_bsy{};
    bool prev_exception{}, prev2_exception{};
    bool spec_ld_wakeup{};
    unsigned spec_ld_idx{};
    bool wb_forward_valid{};
    unsigned wb_forward_ldq_idx{}, wb_forward_stq_idx{};
    uint64_t wb_forward_ld_addr{};
    bool mem_xcpt_valid{}, r_xcpt_valid{};
    unsigned mem_xcpt_cause{}, r_xcpt_cause{};
    unsigned mem_xcpt_rob_idx{}, r_xcpt_rob_idx{}, mem_xcpt_idx{};
    unsigned mem_xcpt_br_mask{}, r_xcpt_br_mask{};
    bool mem_xcpt_uses_ldq{};
    uint64_t mem_xcpt_vaddr{}, r_xcpt_badvaddr{};
    HellaState hella_state{};
    uint64_t hella_req_addr{};
    uint32_t hella_paddr{};
    bool hella_xcpt_ae_ld{}, hella_xcpt_any{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    boom::MicroOp exe_req, null_uop;
    const boom::MicroOp* exe_tlb_uop{};
    unsigned will_fire{}, ldq_idx{}, stq_idx{};
    bool tlb_valid{}, can_fire_store_commit{}, fp_stdata_ready{};
    bool store_needs_order{}, clear_store{}, spec_ld_wakeup{};
    uint64_t exe_tlb_vaddr{}, dmem_addr{};
    uint32_t exe_tlb_paddr{};
    bool tlb_miss{}, tlb_uncacheable{}, pf_st{}, dmem_req_fire{};
    bool mem_xcpt_valid{};
    unsigned mem_xcpt_cause{};
    Q::LMask block_load_mask{}, failed_loads{}, s1_set_execute{}, nacking_loads{}, observed_loads{};
    Q::SMask ldst_addr_matches{};
    bool mem_forward_valid{}, s1_kill{};
    unsigned mem_forward_stq_idx{}, ld_enq_idx_1{}, st_enq_idx_1{};
    bool forwarded{}, ld_resp{}, st_resp{}, ld_resp_succeeded{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // LSU and ForwardingAgeLogic (single memory lane). Phase 0 schedules requests;
    // phase 1 consumes TLB/cache results and searches the queues; next clocks the pipeline.
    template<unsigned N> LLMCPP_HELPER unsigned wrap_inc(unsigned idx) {
      return idx + 1 == N ? 0 : idx + 1;
    }
    template<unsigned N> LLMCPP_HELPER unsigned age_priority(uint64_t mask, unsigned head) {
      const auto at_or_after_head = mask & ~chisel::low_mask(head);
      return chisel::PriorityEncoder<N>(at_or_after_head ? at_or_after_head : mask);
    }
    LLMCPP_HELPER bool is_older(unsigned lhs, unsigned rhs, unsigned head) {
      return (lhs < rhs) ^ (lhs < head) ^ (rhs < head);
    }
    LLMCPP_HELPER bool fired(unsigned ops, Q::Op op) { return chisel::bit(ops, op); }
    LLMCPP_HELPER bool store_addr(unsigned ops) {
      return fired(ops, Q::sta_incoming) || fired(ops, Q::stad_incoming) || fired(ops, Q::sta_retry);
    }
    LLMCPP_HELPER bool load_addr(unsigned ops) {
      return fired(ops, Q::load_incoming) || fired(ops, Q::load_retry);
    }
    static constexpr unsigned kPageOffset = 12, kBlockOffset = 6, kWordOffset = 3;
    static constexpr unsigned kPAddrWidth = 32; // physical address width of the cut TLB

    // lsu.scala:272 Decode and store-head retirement. Lane 0's allocation moves lane 1's tag.
    LLMCPP_HELPER void dispatch_indices(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
      const bool dispatch = in.io_core_dis_uops_0_valid && !in.io_core_dis_uops_0_bits_exception;
      t.ld_enq_idx_1 = dispatch && in.io_core_dis_uops_0_bits_uses_ldq ? wrap_inc<Q::kLdq>(q.ldq_tail) : q.ldq_tail;
      t.st_enq_idx_1 = dispatch && in.io_core_dis_uops_0_bits_uses_stq ? wrap_inc<Q::kStq>(q.stq_tail) : q.stq_tail;
      out.io_core_dis_ldq_idx_1 = t.ld_enq_idx_1;
      out.io_core_dis_stq_idx_1 = t.st_enq_idx_1;
      out.io_core_ldq_full_1 = wrap_inc<Q::kLdq>(t.ld_enq_idx_1) == q.ldq_head;
      out.io_core_stq_full_1 = wrap_inc<Q::kStq>(t.st_enq_idx_1) == q.stq_head;
    }

    // lsu.scala:376 Allocate the single lane's independently arbitrated resources.
    LLMCPP_HELPER void schedule(const In_0& in, const Q& q, Tmp& t) {
      const auto& head = q.stq[q.stq_head];
      const bool head_committed = chisel::bit(q.stq_valid & q.committed, q.stq_head);
      t.store_needs_order = head_committed && head.uop.is_fence && !in.io_dmem_ordered;
      t.clear_store = head_committed && (head.uop.is_fence ? in.io_dmem_ordered : chisel::bit(q.st_succeeded, q.stq_head));

      if (in.io_core_exe_0_req_valid || in.io_core_exe_0_req_bits_uop_pdst)
        LSU_glue_io::load_io_core_exe_0_req_bits_uop(in, t.exe_req);
      const auto& exe = t.exe_req;
      const bool req = in.io_core_exe_0_req_valid;
      const auto blocked = q.p1_block_load_mask | q.p2_block_load_mask;
      const auto retry_loads = q.ldq_valid & q.ldq_addr_valid & q.ldq_addr_virtual & ~blocked & ~q.order_fail;
      const auto wake_loads = q.ldq_valid & q.ldq_addr_valid &
          ~(q.ld_succeeded | q.ldq_addr_virtual | q.executed | q.order_fail | blocked);
      const auto execute = q.stq_execute_head;
      const auto& store = q.stq[execute].uop;
      t.can_fire_store_commit = chisel::bit(q.stq_valid, execute) && !store.is_fence &&
          !q.mem_xcpt_valid && !store.exception &&
          (chisel::bit(q.committed, execute) || (store.is_amo &&
           chisel::bit(q.stq_addr_valid & q.stq_data_valid & ~q.stq_addr_virtual, execute)));

      enum Resource { Tlb = 1, Cache = 2, Cam = 4, Rob = 8 };
      unsigned busy = 0;
      const auto issue = [&](Q::Op op, bool can_fire, unsigned resources) {
        if (!can_fire || (busy & resources)) return;
        busy |= resources;
        t.will_fire |= chisel::onehot(op);
      };
      issue(Q::load_incoming, req && exe.ctrl_is_load, Tlb | Cache | Cam);
      issue(Q::stad_incoming, req && exe.ctrl_is_sta && exe.ctrl_is_std, Tlb | Cam | Rob);
      issue(Q::sta_incoming, req && exe.ctrl_is_sta && !exe.ctrl_is_std, Tlb | Cam | Rob);
      issue(Q::std_incoming, req && exe.ctrl_is_std && !exe.ctrl_is_sta, Rob);
      issue(Q::sfence, req && in.io_core_exe_0_req_bits_sfence_valid, Tlb | Rob);
      issue(Q::release, in.io_dmem_release_valid, Cam);
      issue(Q::hella_incoming, q.hella_state == Q::h_s1, Tlb | Cache);
      issue(Q::hella_wakeup, q.hella_state == Q::h_replay, Cache);
      issue(Q::load_retry, q.miss_rdy && !t.store_needs_order && chisel::bit(retry_loads, q.ldq_retry_idx), Tlb | Cache | Cam);
      issue(Q::sta_retry, q.miss_rdy && chisel::bit(q.stq_valid & q.stq_addr_valid & q.stq_addr_virtual, q.stq_retry_idx), Tlb | Cam | Rob);
      issue(Q::load_wakeup, !t.store_needs_order && !q.block_load_wakeup && q.store_blocked_counter != 15 &&
          chisel::bit(wake_loads, q.ldq_wakeup_idx) &&
          (!chisel::bit(q.ldq_addr_uncacheable, q.ldq_wakeup_idx) ||
           (in.io_core_commit_load_at_rob_head && q.ldq_wakeup_idx == q.ldq_head && !q.ldq[q.ldq_wakeup_idx].st_dep_mask)), Cache | Cam);
      issue(Q::store_commit, t.can_fire_store_commit, Cache);
      t.tlb_valid = busy & Tlb;
      t.fp_stdata_ready = !fired(t.will_fire, Q::std_incoming) && !fired(t.will_fire, Q::stad_incoming);
      t.ldq_idx = fired(t.will_fire, Q::load_retry) ? q.ldq_retry_idx :
                  fired(t.will_fire, Q::load_wakeup) ? q.ldq_wakeup_idx : exe.ldq_idx;
      t.stq_idx = fired(t.will_fire, Q::sta_retry) ? q.stq_retry_idx : exe.stq_idx;
      if (load_addr(t.will_fire) || fired(t.will_fire, Q::load_wakeup))
        t.block_load_mask = chisel::onehot(t.ldq_idx);
    }

    // lsu.scala:601 Translation request and the uop/data portions of the cache request.
    LLMCPP_HELPER void exe_request(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
      const auto ops = t.will_fire;
      const bool hella = fired(ops, Q::hella_incoming);
      const bool fence = fired(ops, Q::sfence);
      t.null_uop.dst_rtype = boom::RT_X;
      t.exe_tlb_uop = &t.null_uop;
      if (fired(ops, Q::load_retry)) {
        t.exe_tlb_uop = &q.ldq[q.ldq_retry_idx].uop;
        t.exe_tlb_vaddr = q.ldq[q.ldq_retry_idx].addr;
      } else if (fired(ops, Q::sta_retry)) {
        t.exe_tlb_uop = &q.stq[q.stq_retry_idx].uop;
        t.exe_tlb_vaddr = q.stq[q.stq_retry_idx].addr;
      } else if (load_addr(ops) || store_addr(ops) || fence) {
        t.exe_tlb_uop = &t.exe_req;
        t.exe_tlb_vaddr = fence ? in.io_core_exe_0_req_bits_sfence_bits_addr : in.io_core_exe_0_req_bits_addr;
      } else if (hella) {
        t.exe_tlb_vaddr = q.hella_req_addr;
      }
      out.dtlb__io_req_0_valid = t.tlb_valid;
      out.dtlb__io_req_0_bits_vaddr = t.exe_tlb_vaddr;
      out.dtlb__io_req_0_bits_passthrough = hella; // the surviving Hella client issues physical doubleword reads
      out.dtlb__io_req_0_bits_size = hella ? kWordOffset : t.exe_tlb_uop->mem_size;
      out.dtlb__io_req_0_bits_cmd = t.exe_tlb_uop->mem_cmd;
      out.dtlb__io_kill = hella && in.io_hellacache_s1_kill;
      out.dtlb__io_sfence_valid = fence;
      out.dtlb__io_sfence_bits_rs1 = fence && in.io_core_exe_0_req_bits_sfence_bits_rs1;
      out.dtlb__io_sfence_bits_rs2 = fence && in.io_core_exe_0_req_bits_sfence_bits_rs2;
      out.dtlb__io_sfence_bits_addr = fence ? in.io_core_exe_0_req_bits_sfence_bits_addr : 0;

      const bool hella_cache = hella || fired(ops, Q::hella_wakeup);
      const boom::MicroOp* cache_uop = &t.null_uop;
      if (load_addr(ops)) cache_uop = t.exe_tlb_uop;
      else if (fired(ops, Q::store_commit)) cache_uop = &q.stq[q.stq_execute_head].uop;
      else if (fired(ops, Q::load_wakeup)) cache_uop = &q.ldq[q.ldq_wakeup_idx].uop;
      LSU_glue_io::store_io_dmem_req_bits_0_bits_uop(out, *cache_uop);
      if (hella_cache) out.io_dmem_req_bits_0_bits_uop_mem_size = kWordOffset;
      out.io_dmem_req_bits_0_bits_is_hella = hella_cache;
      out.io_dmem_req_bits_0_bits_data = fired(ops, Q::store_commit) ?
          store_data(cache_uop->mem_size, q.stq[q.stq_execute_head].data) : 0;
    }

    // lsu.scala:663 Translation exceptions and the address/valid portion of the cache request.
    LLMCPP_HELPER void translated_request(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
      const auto ops = t.will_fire;
      const auto& uop = *t.exe_tlb_uop;
      t.tlb_miss = t.tlb_valid && in.dtlb__io_resp_0_miss;
      t.tlb_uncacheable = !in.dtlb__io_resp_0_cacheable;
      t.exe_tlb_paddr = (in.dtlb__io_resp_0_paddr & ~chisel::low_mask(kPageOffset)) |
          (t.exe_tlb_vaddr & chisel::low_mask(kPageOffset));
      const bool translated = t.tlb_valid && !in.dtlb__io_resp_0_miss;
      const bool ma_ld = fired(ops, Q::load_incoming) && in.io_core_exe_0_req_bits_mxcpt_valid;
      const bool ma_st = (fired(ops, Q::sta_incoming) || fired(ops, Q::stad_incoming)) && in.io_core_exe_0_req_bits_mxcpt_valid;
      const bool pf_ld = translated && uop.uses_ldq && in.dtlb__io_resp_0_pf_ld;
      t.pf_st = translated && uop.uses_stq && in.dtlb__io_resp_0_pf_st;
      const bool ae_ld = translated && uop.uses_ldq && in.dtlb__io_resp_0_ae_ld;
      const bool ae_st = translated && uop.uses_stq && in.dtlb__io_resp_0_ae_st;
      t.mem_xcpt_valid = (ma_ld || ma_st || pf_ld || t.pf_st || ae_ld || ae_st) &&
          !in.io_core_exception && !(uop.br_mask & in.io_core_brupdate_b1_mispredict_mask);
      t.mem_xcpt_cause = ma_ld ? 4 : ma_st ? 6 : pf_ld ? 13 : t.pf_st ? 15 : ae_ld ? 5 : 7;
      bool valid = false;
      if (load_addr(ops)) {
        valid = !t.tlb_miss && !t.tlb_uncacheable;
        t.dmem_addr = t.exe_tlb_paddr;
      } else if (fired(ops, Q::store_commit)) {
        valid = true;
        t.dmem_addr = q.stq[q.stq_execute_head].addr;
      } else if (fired(ops, Q::load_wakeup)) {
        valid = true;
        t.dmem_addr = q.ldq[q.ldq_wakeup_idx].addr;
      } else if (fired(ops, Q::hella_incoming)) {
        valid = !in.io_hellacache_s1_kill;
        t.dmem_addr = t.exe_tlb_paddr;
      } else if (fired(ops, Q::hella_wakeup)) {
        valid = true;
        t.dmem_addr = q.hella_paddr;
      }
      out.io_dmem_req_valid = out.io_dmem_req_bits_0_valid = valid;
      out.io_dmem_req_bits_0_bits_addr = t.dmem_addr;
      t.dmem_req_fire = valid && in.io_dmem_req_ready;
    }

    // lsu.scala:1021 Search for ordering violations and store-to-load forwarding.
    LLMCPP_HELPER unsigned byte_mask(uint64_t addr, unsigned size) {
      const unsigned bytes = 1u << size;
      const unsigned byte_offset = (addr & chisel::low_mask(kWordOffset)) & ~(bytes - 1);
      return chisel::low_mask(bytes) << byte_offset;
    }
    // lsu.scala:1684 ForwardingAgeLogic: youngest match before the tail, wrapping if necessary.
    LLMCPP_HELPER unsigned forwarding_age_logic(Q::SMask matches, unsigned tail) {
      const auto before_tail = matches & chisel::low_mask(tail);
      const auto candidates = before_tail ? before_tail : matches;
      if (!candidates) return 0;
      return Q::kStq - 1 - chisel::lowest_set(chisel::Reverse<Q::kStq>(candidates));
    }
    LLMCPP_HELPER void search_queues(const In_1& in, const Q& q, Tmp& t) {
      const auto& mem = q.mem;
      const bool do_st_search = store_addr(mem.fired) && !mem.tlb_miss;
      const bool do_ld_search = (load_addr(mem.fired) && !mem.tlb_miss) || fired(mem.fired, Q::load_wakeup);
      const bool do_release_search = fired(mem.fired, Q::release);
      t.s1_set_execute = q.s1_executing_loads;
      if (in.io_dmem_nack_0_valid && !in.io_dmem_nack_0_bits_is_hella && in.io_dmem_nack_0_bits_uop_uses_ldq)
        t.nacking_loads = chisel::onehot(in.io_dmem_nack_0_bits_uop_ldq_idx);
      if (!(do_st_search || do_ld_search || do_release_search)) return;

      const auto addr = mem.lcam_addr;
      const auto mask = byte_mask(addr, mem.lcam_size);
      bool can_forward = load_addr(mem.fired) ? !mem.tlb_uncacheable : !chisel::bit(q.ldq_addr_uncacheable, mem.ldq_idx);
      const auto kill_load = [&] {
        t.s1_set_execute &= ~chisel::onehot(mem.ldq_idx);
        t.s1_kill = mem.dmem_req_fire;
      };
      chisel::for_each_set(q.ldq_valid & q.ldq_addr_valid, [&](unsigned idx) {
        const auto& entry = q.ldq[idx];
        const auto slot = chisel::onehot(idx);
        if (do_release_search) {
          if ((addr >> kBlockOffset) == (entry.addr >> kBlockOffset)) t.observed_loads |= slot;
          return;
        }
        if (chisel::bit(q.ldq_addr_virtual, idx) || (addr >> kWordOffset) != (entry.addr >> kWordOffset) ||
            !(mask & byte_mask(entry.addr, entry.uop.mem_size))) return;
        const bool forwarding = q.wb_forward_valid && q.wb_forward_ldq_idx == idx;
        const bool done = (q.executed | q.ld_succeeded) & slot;
        if (do_st_search) {
          if (!(done || forwarding) || !chisel::bit(entry.st_dep_mask, mem.stq_idx)) return;
          const auto source = forwarding ? q.wb_forward_stq_idx : entry.forward_stq_idx;
          if (!(q.forward_std_val & slot) ||
              (source != mem.stq_idx && is_older(source, mem.stq_idx, entry.youngest_stq_idx))) t.failed_loads |= slot;
        } else if (is_older(mem.ldq_idx, idx, q.ldq_head)) {
          if ((done || forwarding) && !(q.s1_executing_loads & slot) && (q.observed & slot)) t.failed_loads |= slot;
        } else if (mem.ldq_idx != idx && (!done || ((t.nacking_loads | q.prev_nacking_loads) & slot))) {
          kill_load();
          can_forward = false;
        }
      });
      if (!do_ld_search) return;

      Q::SMask ldst_forward_matches = 0;
      chisel::for_each_set(q.stq_valid & mem.st_dep_mask, [&](unsigned idx) {
        const auto& entry = q.stq[idx];
        const bool barrier = entry.uop.is_fence || entry.uop.is_amo;
        const bool same_word = chisel::bit(q.stq_addr_valid & ~q.stq_addr_virtual, idx) &&
            (entry.addr & chisel::low_mask(kPAddrWidth)) >> kWordOffset == (addr & chisel::low_mask(kPAddrWidth)) >> kWordOffset;
        const auto overlap = same_word ? mask & byte_mask(entry.addr, entry.uop.mem_size) : 0;
        if (overlap || barrier) t.ldst_addr_matches |= chisel::onehot(idx);
        if (!barrier && can_forward && overlap == mask) ldst_forward_matches |= chisel::onehot(idx);
      });
      if (t.ldst_addr_matches) kill_load();
      t.mem_forward_stq_idx = forwarding_age_logic(t.ldst_addr_matches, mem.lcam_stq_tag);
      t.mem_forward_valid = chisel::bit(ldst_forward_matches, t.mem_forward_stq_idx) &&
          !(mem.lcam_br_mask & in.io_core_brupdate_b1_mispredict_mask) && !in.io_core_exception && !q.prev_exception;
    }

    // lsu.scala:1288 Cache responses take priority over the registered forwarding path.
    LLMCPP_HELPER uint64_t store_data(unsigned size, uint64_t data) {
      const unsigned bits = 8u << size;
      uint64_t word = data & chisel::low_mask(bits);
      for (unsigned filled = bits; filled < 64; filled *= 2) word |= word << filled;
      return word;
    }
    LLMCPP_HELPER uint64_t forwarded_data(const Q::STQEntry& store, const boom::MicroOp& load, uint64_t addr) {
      const unsigned bytes = 1u << load.mem_size;
      const unsigned shift = 8 * ((addr & chisel::low_mask(kWordOffset)) & ~(bytes - 1));
      const auto mask = chisel::low_mask(bytes * 8);
      const auto data = (store_data(store.uop.mem_size, store.data) >> shift) & mask;
      return load.mem_signed && chisel::bit(data, bytes * 8 - 1) ? data | ~mask : data;
    }
    LLMCPP_HELPER void writeback(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
      const auto ld_idx = in.io_dmem_resp_0_bits_uop_ldq_idx;
      const auto st_idx = in.io_dmem_resp_0_bits_uop_stq_idx;
      t.ld_resp = in.io_dmem_resp_0_valid && in.io_dmem_resp_0_bits_uop_uses_ldq;
      t.st_resp = in.io_dmem_resp_0_valid && !t.ld_resp && in.io_dmem_resp_0_bits_uop_uses_stq;
      const bool amo_resp = t.st_resp && in.io_dmem_resp_0_bits_uop_is_amo;
      const auto& uop = t.ld_resp ? q.ldq[ld_idx].uop : amo_resp ? q.stq[st_idx].uop : q.ldq[q.wb_forward_ldq_idx].uop;
      const auto& store = q.stq[q.wb_forward_stq_idx];
      t.forwarded = !t.ld_resp && !amo_resp && q.wb_forward_valid &&
          chisel::bit(q.stq_data_valid, q.wb_forward_stq_idx) && !(uop.br_mask & in.io_core_brupdate_b1_mispredict_mask);
      const bool load_resp = t.ld_resp || t.forwarded;
      const bool iresp = amo_resp || (load_resp && uop.dst_rtype == boom::RT_FIX);
      const bool fresp = load_resp && uop.dst_rtype == boom::RT_FLT;
      t.ld_resp_succeeded = t.ld_resp && (iresp || fresp);
      out.io_core_exe_0_iresp_valid = iresp;
      out.io_core_exe_0_fresp_valid = fresp;
      const auto data = t.forwarded ? forwarded_data(store, uop, q.wb_forward_ld_addr) : in.io_dmem_resp_0_bits_data;
      // Invalid writeback payloads are don't-care in the RTL.
      out.io_core_exe_0_iresp_bits_data = data;
      out.io_core_exe_0_fresp_bits_data = data;
      LSU_glue_io::store_io_core_exe_0_iresp_bits_uop(out, uop);
      LSU_glue_io::store_io_core_exe_0_fresp_bits_uop(out, uop);
      out.io_core_ld_miss = q.spec_ld_wakeup && !(iresp && uop.ldq_idx == q.spec_ld_idx);
    }

    // lsu.scala:272 Allocate in dispatch order, including same-cycle older stores in a load's mask.
    LLMCPP_HELPER void enqueue(const In& in, const Q& q, const Tmp& t, D& d) {
      const auto head_bit = chisel::onehot(q.stq_head);
      auto live_stores = q.live_store_mask;
      if (t.clear_store) {
        live_stores &= ~head_bit;
        chisel::for_each_set(q.ldq_valid, [&](unsigned idx) {
          const auto deps = q.ldq[idx].st_dep_mask;
          if (deps & head_bit) d.ldq.at(idx).st_dep_mask = deps & ~head_bit;
        });
      }
      const auto allocate = [&](bool is_load, bool is_store, unsigned ld_idx, unsigned st_idx, auto load_uop) {
        if (is_load) {
          auto& entry = d.ldq.at(ld_idx);
          load_uop(entry.uop);
          entry.youngest_stq_idx = st_idx;
          entry.st_dep_mask = live_stores;
          const auto slot = chisel::onehot(ld_idx);
          d.ldq_valid |= slot;
          d.ldq_addr_valid &= ~slot;
          d.executed &= ~slot;
          d.ld_succeeded &= ~slot;
          d.order_fail &= ~slot;
          d.observed &= ~slot;
          d.forward_std_val &= ~slot;
        } else if (is_store) {
          auto& entry = d.stq.at(st_idx);
          load_uop(entry.uop);
          const auto slot = chisel::onehot(st_idx);
          d.stq_valid |= slot;
          d.stq_addr_valid &= ~slot;
          d.stq_data_valid &= ~slot;
          d.committed &= ~slot;
          d.st_succeeded &= ~slot;
        }
        if (is_store) live_stores |= chisel::onehot(st_idx);
      };
      const bool dispatch_0 = in.io_core_dis_uops_0_valid && !in.io_core_dis_uops_0_bits_exception;
      const bool dispatch_1 = in.io_core_dis_uops_1_valid && !in.io_core_dis_uops_1_bits_exception;
      const bool load_1 = dispatch_1 && in.io_core_dis_uops_1_bits_uses_ldq;
      const bool store_1 = dispatch_1 && in.io_core_dis_uops_1_bits_uses_stq;
      allocate(dispatch_0 && in.io_core_dis_uops_0_bits_uses_ldq, dispatch_0 && in.io_core_dis_uops_0_bits_uses_stq,
          q.ldq_tail, q.stq_tail, [&](boom::MicroOp& uop) { LSU_glue_io::load_io_core_dis_uops_0_bits(in, uop); });
      allocate(load_1, store_1, t.ld_enq_idx_1, t.st_enq_idx_1,
          [&](boom::MicroOp& uop) { LSU_glue_io::load_io_core_dis_uops_1_bits(in, uop); });
      d.ldq_tail = load_1 ? wrap_inc<Q::kLdq>(t.ld_enq_idx_1) : t.ld_enq_idx_1;
      d.stq_tail = store_1 ? wrap_inc<Q::kStq>(t.st_enq_idx_1) : t.st_enq_idx_1;
      d.live_store_mask = live_stores;
    }

    // lsu.scala:420 Register the next retry/wakeup selections from the current queue contents.
    LLMCPP_HELPER void select_waiting(const In& in, const Q& q, const Tmp& t, D& d) {
      const auto blocked = q.p1_block_load_mask | t.block_load_mask;
      d.ldq_retry_idx = age_priority<Q::kLdq>(q.ldq_addr_valid & q.ldq_addr_virtual & ~blocked, q.ldq_head);
      d.ldq_wakeup_idx = age_priority<Q::kLdq>(q.ldq_addr_valid & ~(q.executed | q.ld_succeeded | q.ldq_addr_virtual | blocked), q.ldq_head);
      d.stq_retry_idx = age_priority<Q::kStq>(q.stq_addr_valid & q.stq_addr_virtual, q.stq_commit_head);
      d.p1_block_load_mask = t.block_load_mask;
      d.p2_block_load_mask = q.p1_block_load_mask;
      d.miss_rdy = in.dtlb__io_miss_rdy;
      d.block_load_wakeup = t.ldst_addr_matches && !t.mem_forward_valid;
      if (fired(t.will_fire, Q::store_commit) || !t.can_fire_store_commit) d.store_blocked_counter = 0;
      else if (q.store_blocked_counter < 15) d.store_blocked_counter = q.store_blocked_counter + 1;
    }

    // lsu.scala:717 Record address translations, store data, and new memory requests.
    LLMCPP_HELPER void update_execution(const In& in, const Q& q, const Tmp& t, D& d) {
      const auto ops = t.will_fire;
      const auto& tlb_uop = *t.exe_tlb_uop;
      if (q.mem_xcpt_valid) {
        if (q.mem_xcpt_uses_ldq) d.ldq.at(q.mem_xcpt_idx).uop.exception = true;
        else d.stq.at(q.mem_xcpt_idx).uop.exception = true;
      }
      const uint64_t addr = t.tlb_miss ? t.exe_tlb_vaddr : t.exe_tlb_paddr;
      const auto ld_slot = chisel::onehot(t.ldq_idx);
      if (load_addr(ops)) {
        auto& entry = d.ldq.at(t.ldq_idx);
        entry.addr = addr;
        entry.uop.pdst = tlb_uop.pdst;
        d.ldq_addr_valid |= ld_slot;
        d.ldq_addr_virtual = (d.ldq_addr_virtual & ~ld_slot) | (t.tlb_miss ? ld_slot : 0);
        d.ldq_addr_uncacheable = (d.ldq_addr_uncacheable & ~ld_slot) | (!t.tlb_miss && t.tlb_uncacheable ? ld_slot : 0);
      }
      if (store_addr(ops)) {
        const auto slot = chisel::onehot(t.stq_idx);
        auto& entry = d.stq.at(t.stq_idx);
        entry.addr = addr;
        entry.uop.pdst = tlb_uop.pdst;
        d.stq_addr_valid = (d.stq_addr_valid & ~slot) | (t.pf_st ? 0 : slot);
        d.stq_addr_virtual = (d.stq_addr_virtual & ~slot) | (t.tlb_miss ? slot : 0);
      }
      const bool int_data = fired(ops, Q::std_incoming) || fired(ops, Q::stad_incoming);
      if (int_data || (t.fp_stdata_ready && in.io_core_fp_stdata_valid)) {
        const auto idx = int_data ? t.exe_req.stq_idx : in.io_core_fp_stdata_bits_uop_stq_idx;
        d.stq_data_valid |= chisel::onehot(idx);
        d.stq.at(idx).data = int_data ? in.io_core_exe_0_req_bits_data : in.io_core_fp_stdata_bits_data;
      }
      if (fired(ops, Q::store_commit)) {
        d.st_succeeded &= ~chisel::onehot(q.stq_execute_head);
        if (t.dmem_req_fire) d.stq_execute_head = wrap_inc<Q::kStq>(q.stq_execute_head);
      }
      d.s1_executing_loads = t.dmem_req_fire && (load_addr(ops) || fired(ops, Q::load_wakeup)) ? ld_slot : 0;
    }

    // lsu.scala:898 Pipeline snapshots for busy-clear, CAM search, and speculative wakeup.
    LLMCPP_HELPER void clock_mem_stage(const In& in, const Q& q, const Tmp& t, D& d) {
      const auto kill = in.io_core_brupdate_b1_mispredict_mask;
      const unsigned resolve = in.io_core_brupdate_b1_resolve_mask;
      const auto& exe = t.exe_req;
      auto& mem = d.mem;
      mem.fired = t.will_fire;
      if (exe.br_mask & kill)
        mem.fired &= ~(chisel::onehot(Q::load_incoming) | chisel::onehot(Q::stad_incoming) |
                       chisel::onehot(Q::sta_incoming) | chisel::onehot(Q::std_incoming));
      if (q.ldq[q.ldq_retry_idx].uop.br_mask & kill) mem.fired &= ~chisel::onehot(Q::load_retry);
      if (q.ldq[q.ldq_wakeup_idx].uop.br_mask & kill) mem.fired &= ~chisel::onehot(Q::load_wakeup);
      if (q.stq[q.stq_retry_idx].uop.br_mask & kill) mem.fired &= ~chisel::onehot(Q::sta_retry);

      mem.incoming_pdst = in.io_core_exe_0_req_bits_uop_pdst;
      mem.incoming_ldq_idx = in.io_core_exe_0_req_bits_uop_ldq_idx;
      mem.incoming_fp = in.io_core_exe_0_req_bits_uop_fp_val;
      mem.tlb_miss = t.tlb_miss;
      mem.tlb_uncacheable = t.tlb_uncacheable;
      mem.dmem_req_fire = t.dmem_req_fire;
      mem.ldq_idx = t.ldq_idx;
      mem.stq_idx = t.stq_idx;
      mem.lcam_addr = store_addr(mem.fired) ? t.exe_tlb_paddr :
          fired(mem.fired, Q::release) ? in.io_dmem_release_bits_address : t.dmem_addr;
      const bool do_store_search = store_addr(mem.fired) && !t.tlb_miss;
      const bool do_load_search = (load_addr(mem.fired) && !t.tlb_miss) || fired(mem.fired, Q::load_wakeup);
      mem.st_dep_mask = 0;
      const boom::MicroOp* lcam_uop = &t.null_uop;
      if (do_store_search) lcam_uop = &q.stq[t.stq_idx].uop;
      if (do_load_search) {
        const auto& entry = q.ldq[t.ldq_idx];
        lcam_uop = &entry.uop;
        mem.st_dep_mask = entry.st_dep_mask;
      }
      mem.lcam_size = lcam_uop->mem_size;
      mem.lcam_stq_tag = lcam_uop->stq_idx;
      mem.lcam_br_mask = lcam_uop->br_mask & ~resolve;

      mem.busy = {};
      if (store_addr(mem.fired) || fired(mem.fired, Q::std_incoming)) {
        const auto idx = t.stq_idx;
        const auto& uop = q.stq[idx].uop;
        const bool have_other_half = fired(mem.fired, Q::stad_incoming) ||
            (fired(mem.fired, Q::std_incoming) ? chisel::bit(q.stq_addr_valid & ~q.stq_addr_virtual, idx) :
             !t.tlb_miss && chisel::bit(q.stq_data_valid, idx));
        mem.busy = {chisel::bit(q.stq_valid, idx) && !uop.is_amo && have_other_half &&
            (!fired(mem.fired, Q::stad_incoming) || !t.tlb_miss), uop.rob_idx, uop.br_mask & ~resolve};
      } else if (fired(mem.fired, Q::sfence)) {
        mem.busy = {true, exe.rob_idx, exe.br_mask & ~resolve};
      }
      mem.stdf = {t.fp_stdata_ready && in.io_core_fp_stdata_valid && !(in.io_core_fp_stdata_bits_uop_br_mask & kill),
          in.io_core_fp_stdata_bits_uop_rob_idx, in.io_core_fp_stdata_bits_uop_br_mask & ~resolve};
      mem.stdf_stq_idx = in.io_core_fp_stdata_bits_uop_stq_idx;
    }

    // lsu.scala:938 Busy-clear uses the prior cycle's queue snapshot, except FP data which checks the live STQ.
    LLMCPP_HELPER void clock_busy_clear(const In& in, const Q& q, D& d) {
      const auto kill = in.io_core_brupdate_b1_mispredict_mask;
      const unsigned resolve = in.io_core_brupdate_b1_resolve_mask;
      const auto& mem = q.mem;
      d.clr_bsy = {mem.busy.valid && (fired(mem.fired, Q::sfence) || !(mem.busy.br_mask & kill)) && !in.reset,
          mem.busy.rob_idx, mem.busy.br_mask & ~resolve};
      d.stdf_clr_bsy = {};
      if (mem.stdf.valid) {
        const auto idx = mem.stdf_stq_idx;
        d.stdf_clr_bsy = {chisel::bit(q.stq_valid & q.stq_addr_valid & ~q.stq_addr_virtual, idx) &&
           !q.stq[idx].uop.is_amo && !(mem.stdf.br_mask & kill) && !in.reset, mem.stdf.rob_idx, mem.stdf.br_mask & ~resolve};
      }
    }

    // lsu.scala:1242 Select the oldest ordering failure and arbitrate with the translation exception.
    LLMCPP_HELPER void clock_exception(const In& in, const Q& q, const Tmp& t, D& d) {
      const auto& uop = *t.exe_tlb_uop;
      d.mem_xcpt_valid = t.mem_xcpt_valid;
      d.mem_xcpt_cause = t.mem_xcpt_cause;
      d.mem_xcpt_vaddr = t.exe_tlb_vaddr;
      d.mem_xcpt_rob_idx = uop.rob_idx;
      d.mem_xcpt_br_mask = uop.br_mask & ~in.io_core_brupdate_b1_resolve_mask;
      d.mem_xcpt_uses_ldq = uop.uses_ldq;
      d.mem_xcpt_idx = uop.uses_ldq ? uop.ldq_idx : uop.stq_idx;
      const auto& failed = q.ldq[age_priority<Q::kLdq>(t.failed_loads, q.ldq_head)].uop;
      const bool use_mem = !t.failed_loads || (q.mem_xcpt_valid &&
          is_older(q.mem_xcpt_rob_idx, failed.rob_idx, in.io_core_rob_head_idx));
      const auto br_mask = use_mem ? q.mem_xcpt_br_mask : failed.br_mask;
      d.r_xcpt_valid = !in.reset && (t.failed_loads || q.mem_xcpt_valid) && !in.io_core_exception &&
          !(br_mask & in.io_core_brupdate_b1_mispredict_mask);
      d.r_xcpt_rob_idx = use_mem ? q.mem_xcpt_rob_idx : failed.rob_idx;
      d.r_xcpt_br_mask = br_mask & ~in.io_core_brupdate_b1_resolve_mask;
      d.r_xcpt_cause = use_mem ? q.mem_xcpt_cause : boom::MINI_EXCEPTION_MEM_ORDERING;
      d.r_xcpt_badvaddr = q.mem_xcpt_vaddr;
    }

    // lsu.scala:1288 Cache search effects, nacks, and completed loads and stores.
    LLMCPP_HELPER void clock_writeback(const In& in, const Q& q, const Tmp& t, D& d) {
      d.observed |= t.observed_loads;
      d.order_fail |= t.failed_loads;
      d.executed = (d.executed | t.s1_set_execute) & ~t.nacking_loads;
      d.prev_nacking_loads = t.nacking_loads;
      d.wb_forward_valid = t.mem_forward_valid;
      d.wb_forward_ldq_idx = q.mem.ldq_idx;
      d.wb_forward_stq_idx = t.mem_forward_stq_idx;
      d.wb_forward_ld_addr = q.mem.lcam_addr;
      d.spec_ld_wakeup = t.spec_ld_wakeup;
      d.spec_ld_idx = q.mem.incoming_ldq_idx;
      if (in.io_dmem_nack_0_valid && !in.io_dmem_nack_0_bits_is_hella && !in.io_dmem_nack_0_bits_uop_uses_ldq &&
          is_older(in.io_dmem_nack_0_bits_uop_stq_idx, q.stq_execute_head, q.stq_head))
        d.stq_execute_head = in.io_dmem_nack_0_bits_uop_stq_idx;
      if (t.ld_resp) {
        const auto slot = chisel::onehot(in.io_dmem_resp_0_bits_uop_ldq_idx);
        d.ld_succeeded = (d.ld_succeeded & ~slot) | (t.ld_resp_succeeded ? slot : 0);
      }
      if (t.st_resp) d.st_succeeded |= chisel::onehot(in.io_dmem_resp_0_bits_uop_stq_idx);
      if (t.forwarded) {
        const auto slot = chisel::onehot(q.wb_forward_ldq_idx);
        d.ld_succeeded |= slot;
        d.forward_std_val |= slot;
        d.ldq.at(q.wb_forward_ldq_idx).forward_stq_idx = q.wb_forward_stq_idx;
      }
    }

    // lsu.scala:1407 Resolve branch tags and discard wrong-path entries.
    LLMCPP_HELPER void resolve_branches(const In& in, const Q& q, D& d) {
      const auto resolve = in.io_core_brupdate_b1_resolve_mask;
      const auto mispredict = in.io_core_brupdate_b1_mispredict_mask;
      if (resolve || mispredict) {
        chisel::for_each_set(q.stq_valid, [&](unsigned idx) {
          const auto br_mask = q.stq[idx].uop.br_mask;
          if (br_mask & resolve) d.stq.at(idx).uop.br_mask = br_mask & ~resolve;
          if (br_mask & mispredict) {
            const auto keep = ~chisel::onehot(idx);
            d.stq_valid &= keep;
            d.stq_addr_valid &= keep;
            d.stq_data_valid &= keep;
            d.live_store_mask &= keep;
          }
        });
        chisel::for_each_set(q.ldq_valid, [&](unsigned idx) {
          const auto br_mask = q.ldq[idx].uop.br_mask;
          if (br_mask & resolve) d.ldq.at(idx).uop.br_mask = br_mask & ~resolve;
          if (br_mask & mispredict) {
            const auto keep = ~chisel::onehot(idx);
            d.ldq_valid &= keep;
            d.ldq_addr_valid &= keep;
          }
        });
      }
      if (in.io_core_brupdate_b2_mispredict && !in.io_core_exception) {
        d.ldq_tail = in.io_core_brupdate_b2_uop_ldq_idx;
        d.stq_tail = in.io_core_brupdate_b2_uop_stq_idx;
      }
    }

    // lsu.scala:1454 Commit in decode order; release the store head only after it completes.
    LLMCPP_HELPER void retire(const In& in, const Q& q, const Tmp& t, D& d) {
      unsigned commit_head = q.stq_commit_head, ldq_head = q.ldq_head;
      const auto commit = [&](bool valid, bool store, bool load) {
        if (!valid) return;
        if (store) {
          d.committed |= chisel::onehot(commit_head);
          commit_head = wrap_inc<Q::kStq>(commit_head);
        } else if (load) {
          const auto keep = ~chisel::onehot(ldq_head);
          d.ldq_valid &= keep;
          d.ldq_addr_valid &= keep;
          d.executed &= keep;
          d.ld_succeeded &= keep;
          d.order_fail &= keep;
          d.forward_std_val &= keep;
        }
        if (load) ldq_head = wrap_inc<Q::kLdq>(ldq_head);
      };
      commit(in.io_core_commit_valids_0, in.io_core_commit_uops_0_uses_stq, in.io_core_commit_uops_0_uses_ldq);
      commit(in.io_core_commit_valids_1, in.io_core_commit_uops_1_uses_stq, in.io_core_commit_uops_1_uses_ldq);
      d.stq_commit_head = commit_head;
      d.ldq_head = ldq_head;
      if (t.clear_store) {
        const auto keep = ~chisel::onehot(q.stq_head);
        d.stq_valid &= keep;
        d.stq_addr_valid &= keep;
        d.stq_data_valid &= keep;
        d.st_succeeded &= keep;
        d.committed &= keep;
        d.stq_head = wrap_inc<Q::kStq>(q.stq_head);
        if (q.stq[q.stq_head].uop.is_fence) d.stq_execute_head = wrap_inc<Q::kStq>(q.stq_execute_head);
      }
    }

    // lsu.scala:1530 HellaCache shim for the physical read client.
    LLMCPP_HELPER void clock_hella(const In& in, const Q& q, const Tmp& t, D& d) {
      const bool response = in.io_dmem_resp_0_valid && in.io_dmem_resp_0_bits_is_hella;
      const bool nack = in.io_dmem_nack_0_valid && in.io_dmem_nack_0_bits_is_hella;
      switch (q.hella_state) {
      case Q::h_ready:
        if (in.io_hellacache_req_valid) {
          d.hella_req_addr = in.io_hellacache_req_bits_addr;
          d.hella_state = Q::h_s1;
        }
        break;
      case Q::h_s1: {
        const bool issued = fired(t.will_fire, Q::hella_incoming);
        const bool accepted = issued && t.dmem_req_fire;
        if (issued) d.hella_paddr = t.exe_tlb_paddr;
        d.hella_xcpt_ae_ld = in.dtlb__io_resp_0_ae_ld;
        d.hella_xcpt_any = in.dtlb__io_resp_0_ae_ld || in.dtlb__io_resp_0_ae_st || in.dtlb__io_resp_0_ma_ld ||
            in.dtlb__io_resp_0_ma_st || in.dtlb__io_resp_0_pf_ld || in.dtlb__io_resp_0_pf_st;
        d.hella_state = in.io_hellacache_s1_kill ? (accepted ? Q::h_dead : Q::h_ready) :
            (accepted ? Q::h_s2 : Q::h_s2_nack);
        break;
      }
      case Q::h_s2_nack: d.hella_state = Q::h_ready; break;
      case Q::h_s2: d.hella_state = q.hella_xcpt_any ? Q::h_dead : Q::h_wait; break;
      case Q::h_wait:
        if (response) d.hella_state = Q::h_ready;
        else if (nack) d.hella_state = Q::h_replay;
        break;
      case Q::h_replay:
        if (fired(t.will_fire, Q::hella_wakeup) && t.dmem_req_fire) d.hella_state = Q::h_wait;
        break;
      case Q::h_dead:
        if (response) d.hella_state = Q::h_ready;
        break;
      }
      if (in.reset) d.hella_state = Q::h_ready;
    }

    // lsu.scala:1604 Reset or trap cleanup. Committed stores survive a trap.
    LLMCPP_HELPER void flush(const In& in, const Q& q, D& d) {
      if (!(in.reset || in.io_core_exception)) return;
      d.ldq_head = d.ldq_tail = 0;
      d.ldq_valid = d.ldq_addr_valid = d.executed = 0;
      if (in.reset) {
        d.stq_head = d.stq_tail = d.stq_commit_head = d.stq_execute_head = 0;
        d.stq_valid = d.stq_addr_valid = d.stq_data_valid = d.live_store_mask = 0;
        for (unsigned idx = 0; idx < Q::kStq; ++idx) {
          auto& uop = d.stq.at(idx).uop;
          uop = {};
          uop.dst_rtype = boom::RT_X;
        }
      } else {
        d.stq_tail = q.stq_commit_head;
        const auto keep = q.committed | q.st_succeeded;
        d.stq_valid &= keep;
        d.stq_addr_valid &= keep;
        d.stq_data_valid &= keep;
        d.live_store_mask &= keep;
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 15 outputs:
    //   io_core_clr_bsy_0_bits io_core_clr_bsy_1_bits io_core_dis_ldq_idx_0 io_core_dis_stq_idx_0 io_core_ldq_full_0
    //   io_core_lxcpt_bits_badvaddr io_core_lxcpt_bits_cause io_core_lxcpt_bits_uop_br_mask
    //   io_core_lxcpt_bits_uop_rob_idx io_core_spec_ld_wakeup_0_bits io_core_spec_ld_wakeup_0_valid
    //   io_core_stq_full_0 io_hellacache_req_ready io_hellacache_s2_nack io_hellacache_s2_xcpt_ae_ld
    out.io_core_clr_bsy_0_bits = q.clr_bsy.rob_idx;
    out.io_core_clr_bsy_1_bits = q.stdf_clr_bsy.rob_idx;
    out.io_core_dis_ldq_idx_0 = q.ldq_tail;
    out.io_core_dis_stq_idx_0 = q.stq_tail;
    out.io_core_ldq_full_0 = wrap_inc<Q::kLdq>(q.ldq_tail) == q.ldq_head;
    out.io_core_stq_full_0 = wrap_inc<Q::kStq>(q.stq_tail) == q.stq_head;
    out.io_core_lxcpt_bits_badvaddr = q.r_xcpt_badvaddr;
    out.io_core_lxcpt_bits_cause = q.r_xcpt_cause;
    out.io_core_lxcpt_bits_uop_br_mask = q.r_xcpt_br_mask;
    out.io_core_lxcpt_bits_uop_rob_idx = q.r_xcpt_rob_idx;
    t.spec_ld_wakeup = boom_cfg::kEnableFastLoadUse &&
        fired(q.mem.fired, Q::load_incoming) && !q.mem.incoming_fp && q.mem.incoming_pdst;
    out.io_core_spec_ld_wakeup_0_valid = t.spec_ld_wakeup;
    out.io_core_spec_ld_wakeup_0_bits = q.mem.incoming_pdst;
    out.io_hellacache_req_ready = q.hella_state == Q::h_ready;
    out.io_hellacache_s2_nack = q.hella_state == Q::h_s2_nack;
    out.io_hellacache_s2_xcpt_ae_ld = q.hella_state == Q::h_s2 && q.hella_xcpt_ae_ld;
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
    schedule(in, q, t);
    exe_request(in, q, t, out);
    const auto kill = in.io_core_brupdate_b1_mispredict_mask;
    const bool busy_live = !in.io_core_exception && !q.prev_exception && !q.prev2_exception;
    out.io_core_clr_bsy_0_valid = q.clr_bsy.valid && busy_live && !(q.clr_bsy.br_mask & kill);
    out.io_core_clr_bsy_1_valid = q.stdf_clr_bsy.valid && busy_live && !(q.stdf_clr_bsy.br_mask & kill);
    out.io_core_lxcpt_valid = q.r_xcpt_valid && !in.io_core_exception && !(q.r_xcpt_br_mask & kill);
    out.io_core_fp_stdata_ready = t.fp_stdata_ready;
    out.io_core_fencei_rdy = !q.stq_valid && in.io_dmem_ordered;
    out.io_core_perf_tlbMiss = in.io_ptw_req_ready && in.dtlb__io_ptw_req_valid;
    out.io_dmem_release_ready = fired(t.will_fire, Q::release);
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
    dispatch_indices(in, q, t, out);
    translated_request(in, q, t, out);
    search_queues(in, q, t);
    writeback(in, q, t, out);
    out.io_dmem_force_order = in.io_core_fence_dmem || t.store_needs_order;
    out.io_dmem_s1_kill_0 = t.s1_kill;
    out.io_hellacache_resp_valid = q.hella_state == Q::h_wait && in.io_dmem_resp_0_valid && in.io_dmem_resp_0_bits_is_hella;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    enqueue(in, q, t, d);
    select_waiting(in, q, t, d);
    update_execution(in, q, t, d);
    clock_mem_stage(in, q, t, d);
    clock_busy_clear(in, q, d);
    clock_exception(in, q, t, d);
    clock_writeback(in, q, t, d);
    resolve_branches(in, q, d);
    retire(in, q, t, d);
    clock_hella(in, q, t, d);
    flush(in, q, d);
    d.prev_exception = in.io_core_exception;
    d.prev2_exception = q.prev_exception;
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
