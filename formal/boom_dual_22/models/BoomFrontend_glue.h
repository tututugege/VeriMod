// BoomFrontend_glue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module BoomFrontend__glue (the module BoomFrontend with its child units cut out; their ports are the child__port fields), cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/BoomFrontend_glue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "llmcpp_dual.h"
#include "gen/BoomFrontend_glue_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/BoomFrontend_glue_io.h"
struct BoomFrontend_glue {
  using In = BoomFrontend_glue_In; using Out = BoomFrontend_glue_Out; using Care = BoomFrontend_glue_Care; using Out_S = BoomFrontend_glue_Out_S;
  using In_0 = BoomFrontend_glue_In_0; using Out_0 = BoomFrontend_glue_Out_0;
  using In_1 = BoomFrontend_glue_In_1; using Out_1 = BoomFrontend_glue_Out_1;
  using In_2 = BoomFrontend_glue_In_2; using Out_2 = BoomFrontend_glue_Out_2;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
  enum : int {
    kFetchWidth = 4,
    kInstBits = 16,
    kInstBytes = 2,
    kFetchBytes = 8,
    kDecodeWidth = 2,
    kBufferEntries = 16,
    kSets = 64,
    kWays = 4,
    kBlockBytes = 64,
    kRefillCycles = 8,
    kVaddrBits = 40,
    kNumRasEntries = 32,
    kDataRows = 512
  };
  struct TagICacheData0 {};
  struct TagICacheData1 {};
  struct TagICacheData2 {};
  struct TagICacheData3 {};
  struct TagICacheTag {};
  struct TagBtbc {};
  struct TagRas {};
  struct TagFbUop {};
  static inline uint64_t pcMask() { return 0xffffffffffull; }
    struct GlobalHistory {
      uint64_t old_history{};
      bool current_saw_branch_not_taken{}, new_saw_branch_not_taken{}, new_saw_branch_taken{};
      unsigned ras_idx{};
    };
    struct TlbResp { uint32_t paddr{}; bool pf{}, ae{}; };
    struct FetchStage {
      uint64_t pc{};
      GlobalHistory ghist{};
      bool valid{}, replay{};
    };
    struct FrontendResp {
      uint64_t pc{}, data{};
      GlobalHistory ghist{};
      unsigned mask{}, fsrc{};
      bool pf{}, ae{};
    };
    struct Prediction {
      unsigned br{}, jal{}, taken{}, valid{};
      uint64_t target[kFetchWidth]{};
      llmcpp::u128 meta{};
    };
    struct FetchBundle {
      uint64_t pc{}, ras_top{};
      GlobalHistory ghist{};
      llmcpp::u128 meta{};
      uint32_t insts[kFetchWidth]{}, exp_insts[kFetchWidth]{};
      unsigned mask{}, br_mask{}, sfbs{}, cfi_idx{}, cfi_type{}, fsrc{};
      bool edge_inst{}, cfi_valid{}, cfi_is_call{}, cfi_is_ret{}, pf{}, ae{};
    };
    struct BtbCorrection { uint64_t pc{}, history{}; llmcpp::u128 meta{}; unsigned mispredicts{}; };
    struct FbUop {
      uint64_t debug_pc;
      uint32_t inst, debug_inst;
      uint8_t ftq_idx, pc_lob, debug_fsrc;
      bool is_rvc, is_sfb, edge_inst, taken, xcpt_pf_if, xcpt_ae_if, bp_debug_if, bp_xcpt_if;
    };
    struct ICache {
      llmcpp::Sram<uint64_t, kDataRows, 1, TagICacheData0> data_w0;
      llmcpp::Sram<uint64_t, kDataRows, 1, TagICacheData1> data_w1;
      llmcpp::Sram<uint64_t, kDataRows, 1, TagICacheData2> data_w2;
      llmcpp::Sram<uint64_t, kDataRows, 1, TagICacheData3> data_w3;
      llmcpp::Sram<llmcpp::u128, kSets, 1, TagICacheTag> tag_raw;
      llmcpp::BV<256> vb_array;
      unsigned data_read_row{};
      uint16_t repl_lfsr{};
      uint32_t refill_paddr{};
      unsigned refill_counter{}, s2_tag_hit{};
      uint64_t s2_data{};
      bool read_valid{}, s1_valid{}, s2_valid{}, invalidated{}, refill_valid{}, prev_refill_valid{};
    } icache;
    bool prev_reset{}, s1_is_sfence{}, sfence_valid{}, sfence_rs1{}, sfence_rs2{};
    uint64_t sfence_addr{};
    FetchStage s1{}, s2{};
    TlbResp s1_replay_resp{}, s2_tlb_resp{};
    bool s2_tlb_miss{};
    FrontendResp f3{};
    Prediction f3_bpd_resp{};
    FetchBundle f4{};
    bool f3_full{}, f3_bpd_full{}, f4_full{}, prev_f3_ready{};
    uint16_t f3_prev_half{};
    bool f3_prev_is_half{};
    llmcpp::SmallTab<uint64_t, kNumRasEntries, TagRas> ras;
    unsigned ras_read_idx{};
    uint64_t ras_read_addr{};
    llmcpp::Sram<BtbCorrection, 2, 1, TagBtbc> f4_btb_corrections;
    unsigned correction_head{}, correction_tail{}, correction_count{};
    llmcpp::SmallTab<FbUop, kBufferEntries, TagFbUop> fb_uop_ram;
    unsigned fb_head{}, fb_tail{};
    bool fb_initialized{}, fb_maybe_full{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    Q::FetchStage s0{};
    Q::GlobalHistory s2_ghist{}, f3_enq_ghist{};
    Q::TlbResp s1_tlb_resp{};
    Q::Prediction f3_bpd_in{};
    Q::FetchBundle f4_enq{};
    unsigned fb_slots{}, f3_btb_mispredicts{}, f3_ras_write_idx{};
    uint64_t f3_ras_write_addr{}, f3_target{};
    Q::GlobalHistory f3_predicted_ghist{};
    bool fb_ready{}, fb_enq{}, f1_clear{}, f2_clear{}, flush{};
    bool f3_ready{}, f3_enq{}, f3_fire{}, f3_bpd_enq{}, f4_ready{}, f4_enq_valid{}, f4_deq{};
    unsigned f3_fsrc{};
    bool s1_tlb_miss{}, f3_end_half{}, f3_ras_write{};
    bool icache_acquire{}, icache_resp_valid{}, icache_miss{}, s2_xcpt{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
  // BoomFrontendModule and its local ICache, RAS, queues and FetchBuffer.
  // State exposes registered payloads; phase 0 arbitrates updates and decodes F3.
  // Phase 1 resolves pipeline handshakes and history; phase 2 supplies the final redirect PC.
  using History = Q::GlobalHistory;
  enum : int {
    kFetchWidth = 4, kFetchBytes = 8u, kInstBytes = 2u, kDecodeWidth = 2u,
    kEntries = 16u, kBlockBytes = 64u, kSets = 64u, kWays = 4u, kRefillCycles = 8u
  };

  // frontend.scala:74 GlobalHistory.update (one bank).
  LLMCPP_HELPER History update_history(const History& hist, unsigned branches, unsigned idx,
                                      bool taken, bool is_br, bool valid, bool call, bool ret) {
    const bool taken_branch = valid && taken && is_br;
    const unsigned before = valid ? chisel::low_mask(idx + !taken_branch) : chisel::low_mask(kFetchWidth);
    const bool shift = taken_branch || (branches & before) || hist.current_saw_branch_not_taken;
    const uint64_t old = shift ? ((hist.old_history << 1) | taken_branch) : hist.old_history;
    const unsigned ras_idx = (hist.ras_idx + (valid && call ? 1 : valid && ret ? 32u - 1 : 0))
                             % 32u;
    return {old & ~0ull, false, false, false, ras_idx};
  }

  LLMCPP_HELPER bool matches_history(const History& lhs, const History& rhs) {
    return !true ||
      (lhs.old_history == rhs.old_history && lhs.new_saw_branch_not_taken == rhs.new_saw_branch_not_taken &&
       lhs.new_saw_branch_taken == rhs.new_saw_branch_taken);
  }

  LLMCPP_HELPER uint64_t fetch_align(uint64_t pc) { return pc & ~(uint64_t{kFetchBytes} - 1); }
  LLMCPP_HELPER uint64_t next_fetch(uint64_t pc) { return (fetch_align(pc) + kFetchBytes) & 0xffffffffffull; }
  LLMCPP_HELPER unsigned fetch_mask(uint64_t pc) {
    return (chisel::low_mask(kFetchWidth) << ((pc / kInstBytes) % kFetchWidth)) & chisel::low_mask(kFetchWidth);
  }

  // frontend.scala:428 F1 and F2 predictor outputs share the same redirect rule.
  struct PredictedFetch { uint64_t target{}; History ghist{}; bool history_shift{}; };
  LLMCPP_HELPER PredictedFetch predict_fetch(const Q::FetchStage& stage, const Q::Prediction& pred) {
    const unsigned mask = fetch_mask(stage.pc);
    const unsigned redirects = stage.valid && true
      ? mask & pred.valid & (pred.jal | (pred.br & pred.taken)) : 0;
    const unsigned idx = chisel::PriorityEncoder<kFetchWidth>(redirects);
    const unsigned branches = mask & pred.valid & pred.br;
    const bool taken = redirects && chisel::bit(pred.taken, idx);
    const bool is_br = chisel::bit(pred.br, idx);
    const bool shift = (taken && is_br) || stage.ghist.current_saw_branch_not_taken ||
      (branches & (redirects ? chisel::low_mask(idx + !(taken && is_br)) : chisel::low_mask(kFetchWidth)));
    return {redirects ? pred.target[idx] : next_fetch(stage.pc),
            update_history(stage.ghist, branches, idx, taken, is_br, redirects != 0, false, false), shift};
  }

  // RVC.scala:17 RVCDecoder, RV64 with the frontend's standard MV expansion.
  LLMCPP_HELPER uint32_t expand_rvc(uint32_t inst) {
    const unsigned quadrant = inst & 3;
    if (!true || quadrant == 3) return inst;
    const auto bits = [inst](unsigned off, unsigned n) { return (inst >> off) & chisel::low_mask(n); };
    const unsigned funct = bits(13, 3), rd = bits(7, 5), rs2 = bits(2, 5);
    const unsigned r1p = 8 + bits(7, 3), r2p = 8 + bits(2, 3);
    const unsigned sign = bits(12, 1), imm = chisel::Fill(7, sign) << 5 | rs2;
    const auto itype = [](unsigned opcode, unsigned dest, unsigned f3, unsigned src, unsigned immediate) {
      return opcode | (dest << 7) | (f3 << 12) | (src << 15) | ((immediate & 0xfff) << 20);
    };
    const auto stype = [](unsigned opcode, unsigned f3, unsigned src, unsigned value, unsigned immediate) {
      return opcode | ((immediate & 31) << 7) | (f3 << 12) | (src << 15) | (value << 20) | ((immediate >> 5) << 25);
    };
    if (quadrant == 0) {
      const unsigned lw = (bits(5,1) << 6) | (bits(10,3) << 3) | (bits(6,1) << 2);
      const unsigned ld = (bits(5,2) << 6) | (bits(10,3) << 3);
      switch (funct) {
        case 0: return itype(bits(5,8) ? 0x13 : 0x1f, r2p, 0, 2,
                     (bits(7,4) << 6) | (bits(11,2) << 4) | (bits(5,1) << 3) | (bits(6,1) << 2));
        case 1: return itype(0x07, r2p, 3, r1p, ld);
        case 2: return itype(0x03, r2p, 2, r1p, lw);
        case 3: return itype(0x03, r2p, 3, r1p, ld);
        case 4: return stype(0x3f, 2, r1p, r2p, lw);
        case 5: return stype(0x27, 3, r1p, r2p, ld);
        case 6: return stype(0x23, 2, r1p, r2p, lw);
        default: return stype(0x23, 3, r1p, r2p, ld);
      }
    }
    if (quadrant == 1) {
      switch (funct) {
        case 0: return itype(0x13, rd, 0, rd, imm);
        case 1: return itype(rd ? 0x1b : 0x1f, rd, 0, rd, imm);
        case 2: return itype(0x13, rd, 0, 0, imm);
        case 3:
          if (rd == 0 || rd == 2) return itype(imm ? 0x13 : 0x1f, rd, 0, rd,
                   (chisel::Fill(3, sign) << 9) | (bits(3,2) << 7) | (bits(5,1) << 6) |
                   (bits(2,1) << 5) | (bits(6,1) << 4));
          return (chisel::Fill(15, sign) << 17) | (rs2 << 12) | (rd << 7) | (imm ? 0x37 : 0x3f);
        case 4:
          switch (bits(10,2)) {
            case 0: return itype(0x13, r1p, 5, r1p, (sign << 5) | rs2);
            case 1: return itype(0x13, r1p, 5, r1p, 0x400 | (sign << 5) | rs2);
            case 2: return itype(0x13, r1p, 7, r1p, imm);
            default: {
              constexpr unsigned funct3[] = {0, 4, 6, 7, 0, 0, 2, 3};
              const unsigned sub = bits(5,2);
              return itype(sign ? 0x3b : 0x33, r1p, funct3[(sign << 2) | sub], r1p,
                           r2p | (sub == 0 ? 0x400 : 0));
            }
          }
        case 5: return (sign << 31) | (chisel::Fill(8,sign) << 12) | (sign << 20) |
                   (bits(8,1) << 30) | (bits(9,2) << 28) | (bits(6,1) << 27) |
                   (bits(7,1) << 26) | (bits(2,1) << 25) | (bits(11,1) << 24) | (bits(3,3) << 21) | 0x6f;
        default: return (sign << 31) | (chisel::Fill(3,sign) << 28) | (bits(5,2) << 26) |
                   (bits(2,1) << 25) | (r1p << 15) | ((funct & 1) << 12) |
                   (bits(10,2) << 10) | (bits(3,2) << 8) | (sign << 7) | 0x63;
      }
    }
    const unsigned ldsp = (bits(2,3) << 6) | (sign << 5) | (bits(5,2) << 3);
    const unsigned sdsp = (bits(7,3) << 6) | (bits(10,3) << 3);
    switch (funct) {
      case 0: return itype(0x13, rd, 1, rd, (sign << 5) | rs2);
      case 1: return itype(0x07, rd, 3, 2, ldsp);
      case 2: return itype(rd ? 0x03 : 0x1f, rd, 2, 2, (bits(2,2) << 6) | (sign << 5) | (bits(4,3) << 2));
      case 3: return itype(rd ? 0x03 : 0x1f, rd, 3, 2, ldsp);
      case 4:
        if (rs2) return itype(0x33, rd, 0, sign ? rd : 0, rs2);
        if (rd) return itype(0x67, sign, 0, rd, 0);
        return sign ? 0x00100073 : 0x1f;
      case 5: return stype(0x27, 3, 2, rs2, sdsp);
      case 6: return stype(0x23, 2, 2, rs2, (bits(7,2) << 6) | (bits(9,4) << 2));
      default: return stype(0x23, 3, 2, rs2, sdsp);
    }
  }

  // decode.scala BranchDecode: only outputs that survive in the frontend are needed.
  struct BranchSignals { unsigned cfi_type{}, sfb_offset{}; uint64_t target{}; bool call{}, ret{}; };
  LLMCPP_HELPER BranchSignals branch_decode(uint32_t inst, uint64_t pc) {
    const unsigned op = inst & 127, funct = (inst >> 12) & 7, rd = (inst >> 7) & 31;
    const unsigned rs1 = (inst >> 15) & 31;
    if (op == 0x67 && funct == 0) return {boom::CFI_JALR, 0, 0, rd == 1, rd == 0 && (rs1 & ~4u) == 1};
    if (op == 0x6f) {
      const uint64_t offset = ((inst >> 20) & 0x7fe) | ((inst >> 9) & 0x800) | (inst & 0xff000);
      return {boom::CFI_JAL, 0, (pc + offset - (chisel::bit(inst, 31) ? 0x100000 : 0)) & 0xffffffffffull, rd == 1, false};
    }
    if (op == 0x63 && funct != 2 && funct != 3) {
      const unsigned offset = ((inst >> 7) & 0x1e) | ((inst >> 20) & 0x7e0) | ((inst << 4) & 0x800);
      const bool sign = chisel::bit(inst, 31);
      return {boom::CFI_BR, !sign && offset < kBlockBytes ? offset : 0,
              (pc + offset - (sign ? 0x1000 : 0)) & 0xffffffffffull, false, false};
    }
    return {};
  }

  // frontend.scala:562 F3 stitches split instructions before decoding the packet.
  LLMCPP_HELPER void decode_f3(const Q& q, Tmp& t) {
    if (!q.f3_full) return;
    const auto& resp = q.f3;
    const auto& pred = q.f3_bpd_full ? q.f3_bpd_resp : t.f3_bpd_in;
    auto& bundle = t.f4_enq;
    bundle.pc = resp.pc;
    bundle.ghist = resp.ghist;
    bundle.ras_top = q.ras_read_addr;
    bundle.meta = pred.meta;
    bundle.edge_inst = q.f3_prev_is_half;
    bundle.pf = resp.pf;
    bundle.ae = resp.ae;
    bundle.fsrc = resp.fsrc;
    bundle.cfi_idx = kFetchWidth - 1;
    t.f3_target = next_fetch(resp.pc);
    const uint64_t aligned_pc = fetch_align(resp.pc);
    bool covered = false;
    for (unsigned lane = 0; lane < kFetchWidth; ++lane) {
      const bool edge = lane == 0 && bundle.edge_inst;
      const uint32_t raw = edge ? (resp.data << 16u) | q.f3_prev_half
                                : resp.data >> (lane * 16u);
      const bool compressed = (raw & 3) != 3;
      const bool complete = !covered && (lane + 1 != kFetchWidth || compressed);
      const bool valid = complete && chisel::bit(resp.mask, lane) && !bundle.cfi_valid;
      const uint32_t expanded = expand_rvc(raw);
      bundle.insts[lane] = raw;
      bundle.exp_insts[lane] = expanded;
      const unsigned lane_offset = lane * kInstBytes;
      const auto br = branch_decode(expanded, (aligned_pc + lane_offset - (edge ? kInstBytes : 0)) & 0xffffffffffull);
      const unsigned lane_bit = chisel::onehot(lane);
      if (complete && br.cfi_type == boom::CFI_JAL && (pred.valid & lane_bit) && pred.target[lane] != br.target)
        t.f3_btb_mispredicts |= lane_bit;
      if (valid) {
        bundle.mask |= lane_bit;
        if (br.cfi_type == boom::CFI_BR) bundle.br_mask |= lane_bit;
        const unsigned dest = lane_offset + br.sfb_offset - (edge ? kInstBytes : 0);
        if (br.sfb_offset && dest <= 2 * kFetchBytes) bundle.sfbs |= lane_bit;
      }
      const bool redirect = valid && (br.cfi_type == boom::CFI_JAL || br.cfi_type == boom::CFI_JALR ||
        (br.cfi_type == boom::CFI_BR && true && (pred.taken & lane_bit)));
      if (redirect || (!bundle.cfi_valid && lane + 1 == kFetchWidth)) {
        bundle.cfi_idx = lane;
        bundle.cfi_type = br.cfi_type;
        bundle.cfi_is_call = br.call;
        bundle.cfi_is_ret = br.ret;
      }
      if (redirect) {
        bundle.cfi_valid = true;
        t.f3_target = br.ret ? q.ras_read_addr : br.cfi_type == boom::CFI_JALR ? pred.target[lane] : br.target;
        t.f3_ras_write = br.call;
        t.f3_ras_write_idx = (resp.ghist.ras_idx + 1) % 32u;
        t.f3_ras_write_addr = (aligned_pc + lane_offset + (compressed || edge ? kInstBytes : 2 * kInstBytes)) & 0xffffffffffull;
      }
      if (lane + 1 == kFetchWidth) t.f3_end_half = !covered && !compressed;
      covered = valid && !compressed && !edge;
    }
    t.f3_predicted_ghist = update_history(resp.ghist, bundle.br_mask, bundle.cfi_idx, bundle.cfi_valid,
      chisel::bit(bundle.br_mask, bundle.cfi_idx), bundle.cfi_valid, bundle.cfi_is_call, bundle.cfi_is_ret);
  }

  // frontend.scala:868 F4 backpressure and frontend.scala:920 predictor update arbiter.
  LLMCPP_HELPER void arbitrate_update(const In_0& in, const Q& q, Out_0& out) {
    const bool from_ftq = in.ftq__io_bpdupdate_valid;
    const auto repair = q.f4_btb_corrections[q.correction_head & 1u];
    out.bpd__io_update_valid = from_ftq || q.correction_count;
    out.bpd__io_update_bits_btb_mispredicts = from_ftq ? 0 : repair.mispredicts;
    out.bpd__io_update_bits_ghist_old_history = from_ftq ? in.ftq__io_bpdupdate_bits_ghist_old_history : repair.history;
    out.bpd__io_update_bits_pc = from_ftq ? in.ftq__io_bpdupdate_bits_pc : repair.pc;
    out.bpd__io_update_bits_meta_0 = from_ftq ? in.ftq__io_bpdupdate_bits_meta_0 : repair.meta;
    out.bpd__io_update_bits_br_mask = from_ftq ? in.ftq__io_bpdupdate_bits_br_mask : 0;
    out.bpd__io_update_bits_cfi_idx_bits = from_ftq ? in.ftq__io_bpdupdate_bits_cfi_idx_bits : 0;
    out.bpd__io_update_bits_cfi_idx_valid = from_ftq && in.ftq__io_bpdupdate_bits_cfi_idx_valid;
    out.bpd__io_update_bits_cfi_is_br = from_ftq && in.ftq__io_bpdupdate_bits_cfi_is_br;
    out.bpd__io_update_bits_cfi_is_jal = from_ftq && in.ftq__io_bpdupdate_bits_cfi_is_jal;
    out.bpd__io_update_bits_cfi_mispredicted = from_ftq && in.ftq__io_bpdupdate_bits_cfi_mispredicted;
    out.bpd__io_update_bits_cfi_taken = from_ftq && in.ftq__io_bpdupdate_bits_cfi_taken;
    out.bpd__io_update_bits_is_mispredict_update = from_ftq && in.ftq__io_bpdupdate_bits_is_mispredict_update;
    out.bpd__io_update_bits_is_repair_update = from_ftq && in.ftq__io_bpdupdate_bits_is_repair_update;
    out.bpd__io_update_bits_target = from_ftq ? in.ftq__io_bpdupdate_bits_target : 0;
  }

  // frontend.scala:388–949 Apply redirect priorities in pipeline order, then fence/core overrides.
  LLMCPP_HELPER void select_fetch(const In_1& in, const Q& q, Tmp& t,
                                 const Q::Prediction& f1_pred, const Q::Prediction& f2_pred) {
    t.s1_tlb_miss = !q.s1.replay && in.tlb__io_resp_miss;
    t.s1_tlb_resp = q.s1.replay ? q.s1_replay_resp : Q::TlbResp{
      in.tlb__io_resp_paddr, in.tlb__io_resp_pf_inst != 0, in.tlb__io_resp_ae_inst != 0};
    const bool s2_fault = q.s2_tlb_resp.ae || q.s2_tlb_resp.pf;
    t.s2_ghist = q.s1.ghist;
    t.f3_enq_ghist = q.s2.ghist;
    unsigned f3_fsrc = boom::BSRC_1;
    if (q.prev_reset && !in.reset) t.s0 = {0x10000, {}, true, false}; // Tile's tied reset vector.
    if (q.s1.valid && !t.s1_tlb_miss) {
      const auto pred = predict_fetch(q.s1, f1_pred);
      t.s0 = {pred.target, pred.ghist, !(t.s1_tlb_resp.ae || t.s1_tlb_resp.pf), false};
    }
    if (q.s2.valid) {
      if (!t.icache_resp_valid || !t.f3_ready) {
        t.s0 = {q.s2.pc, q.s2.ghist, !s2_fault || q.s2.replay || q.s2_tlb_miss, t.icache_resp_valid};
        t.f1_clear = true;
      } else {
        const auto pred = predict_fetch(q.s2, f2_pred);
        if (q.s1.valid && q.s1.pc == pred.target && matches_history(q.s1.ghist, pred.ghist)) {
          t.s2_ghist = pred.ghist;
          // These fields are held by the elaborated F2 enables when the repair does not change them.
          if (!pred.history_shift) t.s2_ghist.old_history = q.s2.ghist.old_history;
          t.s2_ghist.ras_idx = q.s2.ghist.ras_idx;
        } else {
          t.s0 = {pred.target, pred.ghist, !s2_fault || q.s2.replay, false};
          t.f1_clear = true;
          f3_fsrc = boom::BSRC_2;
        }
      }
    }
    if (t.f3_fire) {
      const auto& hist = t.f3_predicted_ghist;
      if (q.s2.valid && q.s2.pc == t.f3_target && matches_history(q.s2.ghist, hist)) {
        t.f3_enq_ghist = hist;
      } else if (!q.s2.valid && q.s1.valid && q.s1.pc == t.f3_target && matches_history(q.s1.ghist, hist)) {
        t.s2_ghist = hist;
      } else {
        t.f1_clear = t.f2_clear = true;
        t.s0 = {t.f3_target, hist, !(q.f3.ae || q.f3.pf), false};
        t.f4_enq.fsrc = boom::BSRC_3;
      }
    }
    if (t.flush) {
      t.f1_clear = t.f2_clear = true;
      t.s0.replay = false;
      if (in.io_cpu_sfence_valid) {
        t.s0.pc = in.io_cpu_sfence_bits_addr;
        t.s0.valid = false;
      } else {
        t.s0.valid = in.io_cpu_redirect_val;
        t.s0.ghist = {in.io_cpu_redirect_ghist_old_history,
                      in.io_cpu_redirect_ghist_current_saw_branch_not_taken != 0,
                      in.io_cpu_redirect_ghist_new_saw_branch_not_taken != 0,
                      in.io_cpu_redirect_ghist_new_saw_branch_taken != 0, in.io_cpu_redirect_ghist_ras_idx};
      }
    }
    t.f3_enq = t.f3_ready && q.s2.valid && !t.f2_clear &&
      (t.icache_resp_valid || (s2_fault && !q.s2_tlb_miss));
    t.f3_fsrc = f3_fsrc;
  }

  // icache.scala:134 Tag lookup, single-bank data array, and TileLink refills.
  LLMCPP_HELPER void step_icache(const In& in, const Q::ICache& q, const Tmp& t, Q::ICache& d) {
    const bool refill_beat = in.auto_icache_master_out_d_valid && chisel::bit(in.auto_icache_master_out_d_bits_opcode, 0);
    const unsigned beats_minus_one = chisel::bit(in.auto_icache_master_out_d_bits_opcode, 0)
      ? (((1ull << in.auto_icache_master_out_d_bits_size) - 1) / kFetchBytes) % (kSets * kRefillCycles) : 0;
    const bool refill_done = refill_beat && (q.refill_counter == 1 || !beats_minus_one);
    const unsigned way = q.repl_lfsr % kWays;
    const unsigned refill_set = (q.refill_paddr / kBlockBytes) % kSets;
    const unsigned refill_row = (refill_set * kRefillCycles | (beats_minus_one & ~(q.refill_counter - 1))) %
                                (kSets * kRefillCycles);
    const unsigned fetch_row = (t.s0.pc / kFetchBytes) % (kSets * kRefillCycles);
    const bool fetch = t.s0.valid && !refill_beat;
    d.s1_valid = fetch;
    d.s2_valid = q.s1_valid && !in.tlb__io_resp_miss && !t.f1_clear;
    if (q.s1_valid && !(q.refill_valid || t.icache_miss)) d.refill_paddr = t.s1_tlb_resp.paddr;
    d.invalidated = q.refill_valid && (in.io_cpu_flush_icache || q.invalidated);
    d.prev_refill_valid = q.refill_valid;
    d.refill_valid = !in.reset && !refill_done && (t.icache_acquire || q.refill_valid);
    if (in.reset) {
      d.repl_lfsr = 1;
      d.refill_counter = 0;
    } else {
      if (t.icache_acquire) {
        const bool feedback = chisel::bit(q.repl_lfsr, 10) ^ chisel::bit(q.repl_lfsr, 12) ^
                              chisel::bit(q.repl_lfsr, 13) ^ chisel::bit(q.repl_lfsr, 15);
        d.repl_lfsr = (q.repl_lfsr << 1) | feedback;
      }
      if (in.auto_icache_master_out_d_valid)
        d.refill_counter = q.refill_counter ? q.refill_counter - 1 : beats_minus_one;
    }
    if (in.reset || in.io_cpu_flush_icache) {
      d.vb_array.w[0] = 0; d.vb_array.w[1] = 0; d.vb_array.w[2] = 0; d.vb_array.w[3] = 0;
    } else if (refill_beat) {
      const uint64_t bmask = 1ull << (refill_set & 63u);
      const bool vbit = refill_done && !q.invalidated;
      if (way == 0u) d.vb_array.w[0] = vbit ? (q.vb_array.w[0] | bmask) : (q.vb_array.w[0] & ~bmask);
      if (way == 1u) d.vb_array.w[1] = vbit ? (q.vb_array.w[1] | bmask) : (q.vb_array.w[1] & ~bmask);
      if (way == 2u) d.vb_array.w[2] = vbit ? (q.vb_array.w[2] | bmask) : (q.vb_array.w[2] & ~bmask);
      if (way == 3u) d.vb_array.w[3] = vbit ? (q.vb_array.w[3] | bmask) : (q.vb_array.w[3] & ~bmask);
    }
    if (refill_done) {
      const unsigned rset = refill_set & 63u;
      const llmcpp::u128 tval = llmcpp::u128((q.refill_paddr >> 12) & 0xfffffu);
      const llmcpp::u128 tmask = llmcpp::u128(0xfffffull);
      llmcpp::u128 cur = q.tag_raw[rset];
      if (way == 0u) cur = (cur & ~(tmask << 0))  | (tval << 0);
      if (way == 1u) cur = (cur & ~(tmask << 20)) | (tval << 20);
      if (way == 2u) cur = (cur & ~(tmask << 40)) | (tval << 40);
      if (way == 3u) cur = (cur & ~(tmask << 60)) | (tval << 60);
      d.tag_raw.write(rset, cur);
    }
    if (refill_beat && !q.invalidated) {
      const unsigned rrow = refill_row & 511u;
      if (way == 0u) d.data_w0.write(rrow, in.auto_icache_master_out_d_bits_data);
      if (way == 1u) d.data_w1.write(rrow, in.auto_icache_master_out_d_bits_data);
      if (way == 2u) d.data_w2.write(rrow, in.auto_icache_master_out_d_bits_data);
      if (way == 3u) d.data_w3.write(rrow, in.auto_icache_master_out_d_bits_data);
    }
    if (fetch) d.data_read_row = fetch_row;
    d.read_valid = fetch;
    const auto pa = t.s1_tlb_resp.paddr;
    const unsigned set = (pa >> 6) & 63u, tag = (pa >> 12) & 0xfffffu;
    d.s2_tag_hit = 0;
    d.s2_data = 0;
    if (q.read_valid) {
      const unsigned old_rrow = q.data_read_row & 511u;
      const llmcpp::u128 old_tags = q.tag_raw[old_rrow >> 3];
      const uint64_t old_d[4] = {
        q.data_w0[old_rrow], q.data_w1[old_rrow],
        q.data_w2[old_rrow], q.data_w3[old_rrow]
      };
      for (unsigned i = 0u; i < 4u; ++i) {
        const uint32_t ti = uint32_t((old_tags >> (20u * i)) & 0xfffffull);
        if (((q.vb_array.w[i] >> set) & 1ull) && ti == tag) {
          d.s2_tag_hit |= (1u << i);
          d.s2_data |= old_d[i];
        }
      }
    }
  }

  // fetch-buffer.scala:89 Enqueue valid lanes into the circular micro-op RAM.
  LLMCPP_HELPER void step_fetch_buffer(const In& in, const Q& q, const Tmp& t, D& d) {
    const auto& bundle = q.f4;
    unsigned tail = q.fb_tail;
    if (q.fb_initialized && t.fb_enq && t.fb_ready) {
      const auto base_pc = fetch_align(bundle.pc);
      const unsigned en0 = (bundle.mask >> 0) & 1u;
      const unsigned en1 = (bundle.mask >> 1) & 1u;
      const unsigned en2 = (bundle.mask >> 2) & 1u;
      const unsigned en3 = (bundle.mask >> 3) & 1u;
      const unsigned idx[4] = {
        (q.fb_tail) & 15u,
        (q.fb_tail + en0) & 15u,
        (q.fb_tail + en0 + en1) & 15u,
        (q.fb_tail + en0 + en1 + en2) & 15u
      };
      const unsigned ens[4] = { en0, en1, en2, en3 };
      for (unsigned lane = 0u; lane < 4u; ++lane) {
        if (ens[lane]) {
          Q::FbUop uop{};
          const auto pc = base_pc + lane * 2u;
          const bool edge = (lane == 0u) && bundle.edge_inst;
          uop.debug_pc = (pc - (edge ? 2u : 0u)) & 0xffffffffffull;
          uop.pc_lob = uint8_t(pc & 63u);
          uop.edge_inst = edge;
          uop.debug_inst = bundle.insts[lane];
          uop.inst = bundle.exp_insts[lane];
          uop.is_rvc = (uop.debug_inst & 3u) != 3u;
          uop.ftq_idx = uint8_t(in.ftq__io_enq_idx & 31u);
          uop.taken = bundle.cfi_valid && lane == bundle.cfi_idx;
          uop.xcpt_pf_if = bundle.pf;
          uop.xcpt_ae_if = bundle.ae;
          uop.debug_fsrc = uint8_t(bundle.fsrc & 3u);
          d.fb_uop_ram.set(idx[lane], uop);
        }
      }
      d.fb_tail = (q.fb_tail + en0 + en1 + en2 + en3) & 15u;
      if (bundle.mask) d.fb_maybe_full = true;
    }
    if (q.fb_initialized && in.io_cpu_fetchpacket_ready && t.fb_slots == kDecodeWidth) {
      d.fb_head = (q.fb_head + kDecodeWidth) % kEntries;
      d.fb_maybe_full = false;
    }
    if (in.reset || t.flush) {
      d.fb_initialized = true;
      d.fb_head = d.fb_tail = 0;
      d.fb_maybe_full = false;
    }
  }

  template <unsigned Stage, class Input>
  LLMCPP_HELPER Q::Prediction load_prediction(const Input& in) {
    Q::Prediction pred;
    const auto lane = [&](unsigned i, bool br, bool jal, bool taken, bool valid, uint64_t target) {
      const unsigned mask = chisel::onehot(i);
      if (br) pred.br |= mask;
      if (jal) pred.jal |= mask;
      if (taken) pred.taken |= mask;
      if (valid) pred.valid |= mask;
      pred.target[i] = target;
    };
    if constexpr (Stage == 1) {
      lane(0, in.bpd__io_resp_f1_preds_0_is_br, in.bpd__io_resp_f1_preds_0_is_jal,
           in.bpd__io_resp_f1_preds_0_taken, in.bpd__io_resp_f1_preds_0_predicted_pc_valid,
           in.bpd__io_resp_f1_preds_0_predicted_pc_bits);
      lane(1, in.bpd__io_resp_f1_preds_1_is_br, in.bpd__io_resp_f1_preds_1_is_jal,
           in.bpd__io_resp_f1_preds_1_taken, in.bpd__io_resp_f1_preds_1_predicted_pc_valid,
           in.bpd__io_resp_f1_preds_1_predicted_pc_bits);
      lane(2, in.bpd__io_resp_f1_preds_2_is_br, in.bpd__io_resp_f1_preds_2_is_jal,
           in.bpd__io_resp_f1_preds_2_taken, in.bpd__io_resp_f1_preds_2_predicted_pc_valid,
           in.bpd__io_resp_f1_preds_2_predicted_pc_bits);
      lane(3, in.bpd__io_resp_f1_preds_3_is_br, in.bpd__io_resp_f1_preds_3_is_jal,
           in.bpd__io_resp_f1_preds_3_taken, in.bpd__io_resp_f1_preds_3_predicted_pc_valid,
           in.bpd__io_resp_f1_preds_3_predicted_pc_bits);
    }
    if constexpr (Stage == 2) {
      lane(0, in.bpd__io_resp_f2_preds_0_is_br, in.bpd__io_resp_f2_preds_0_is_jal,
           in.bpd__io_resp_f2_preds_0_taken, in.bpd__io_resp_f2_preds_0_predicted_pc_valid,
           in.bpd__io_resp_f2_preds_0_predicted_pc_bits);
      lane(1, in.bpd__io_resp_f2_preds_1_is_br, in.bpd__io_resp_f2_preds_1_is_jal,
           in.bpd__io_resp_f2_preds_1_taken, in.bpd__io_resp_f2_preds_1_predicted_pc_valid,
           in.bpd__io_resp_f2_preds_1_predicted_pc_bits);
      lane(2, in.bpd__io_resp_f2_preds_2_is_br, in.bpd__io_resp_f2_preds_2_is_jal,
           in.bpd__io_resp_f2_preds_2_taken, in.bpd__io_resp_f2_preds_2_predicted_pc_valid,
           in.bpd__io_resp_f2_preds_2_predicted_pc_bits);
      lane(3, in.bpd__io_resp_f2_preds_3_is_br, in.bpd__io_resp_f2_preds_3_is_jal,
           in.bpd__io_resp_f2_preds_3_taken, in.bpd__io_resp_f2_preds_3_predicted_pc_valid,
           in.bpd__io_resp_f2_preds_3_predicted_pc_bits);
    }
    if constexpr (Stage == 3) {
      lane(0, in.bpd__io_resp_f3_preds_0_is_br, in.bpd__io_resp_f3_preds_0_is_jal,
           in.bpd__io_resp_f3_preds_0_taken, in.bpd__io_resp_f3_preds_0_predicted_pc_valid,
           in.bpd__io_resp_f3_preds_0_predicted_pc_bits);
      lane(1, in.bpd__io_resp_f3_preds_1_is_br, in.bpd__io_resp_f3_preds_1_is_jal,
           in.bpd__io_resp_f3_preds_1_taken, in.bpd__io_resp_f3_preds_1_predicted_pc_valid,
           in.bpd__io_resp_f3_preds_1_predicted_pc_bits);
      lane(2, in.bpd__io_resp_f3_preds_2_is_br, in.bpd__io_resp_f3_preds_2_is_jal,
           in.bpd__io_resp_f3_preds_2_taken, in.bpd__io_resp_f3_preds_2_predicted_pc_valid,
           in.bpd__io_resp_f3_preds_2_predicted_pc_bits);
      lane(3, in.bpd__io_resp_f3_preds_3_is_br, in.bpd__io_resp_f3_preds_3_is_jal,
           in.bpd__io_resp_f3_preds_3_taken, in.bpd__io_resp_f3_preds_3_predicted_pc_valid,
           in.bpd__io_resp_f3_preds_3_predicted_pc_bits);
      pred.meta = in.bpd__io_resp_f3_meta_0;
    }
    return pred;
  }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 51 outputs:
    //   auto_icache_master_out_a_bits_address auto_icache_master_out_a_valid ftq__io_enq_bits_bpd_meta_0
    //   ftq__io_enq_bits_br_mask ftq__io_enq_bits_cfi_idx_bits ftq__io_enq_bits_cfi_idx_valid
    //   ftq__io_enq_bits_cfi_is_call ftq__io_enq_bits_cfi_is_ret ftq__io_enq_bits_cfi_type
    //   ftq__io_enq_bits_ghist_current_saw_branch_not_taken ftq__io_enq_bits_ghist_new_saw_branch_not_taken
    //   ftq__io_enq_bits_ghist_new_saw_branch_taken ftq__io_enq_bits_ghist_old_history
    //   ftq__io_enq_bits_ghist_ras_idx ftq__io_enq_bits_mask ftq__io_enq_bits_pc ftq__io_enq_bits_ras_top
    //   io_cpu_fetchpacket_bits_uops_0_bits_bp_debug_if io_cpu_fetchpacket_bits_uops_0_bits_bp_xcpt_if
    //   io_cpu_fetchpacket_bits_uops_0_bits_debug_fsrc io_cpu_fetchpacket_bits_uops_0_bits_debug_inst
    //   io_cpu_fetchpacket_bits_uops_0_bits_debug_pc io_cpu_fetchpacket_bits_uops_0_bits_edge_inst
    //   io_cpu_fetchpacket_bits_uops_0_bits_ftq_idx io_cpu_fetchpacket_bits_uops_0_bits_inst
    //   io_cpu_fetchpacket_bits_uops_0_bits_is_rvc io_cpu_fetchpacket_bits_uops_0_bits_is_sfb
    //   io_cpu_fetchpacket_bits_uops_0_bits_pc_lob io_cpu_fetchpacket_bits_uops_0_bits_taken
    //   io_cpu_fetchpacket_bits_uops_0_bits_xcpt_ae_if io_cpu_fetchpacket_bits_uops_0_bits_xcpt_pf_if
    //   io_cpu_fetchpacket_bits_uops_1_bits_bp_debug_if io_cpu_fetchpacket_bits_uops_1_bits_bp_xcpt_if
    //   io_cpu_fetchpacket_bits_uops_1_bits_debug_fsrc io_cpu_fetchpacket_bits_uops_1_bits_debug_inst
    //   io_cpu_fetchpacket_bits_uops_1_bits_debug_pc io_cpu_fetchpacket_bits_uops_1_bits_edge_inst
    //   io_cpu_fetchpacket_bits_uops_1_bits_ftq_idx io_cpu_fetchpacket_bits_uops_1_bits_inst
    //   io_cpu_fetchpacket_bits_uops_1_bits_is_rvc io_cpu_fetchpacket_bits_uops_1_bits_is_sfb
    //   io_cpu_fetchpacket_bits_uops_1_bits_pc_lob io_cpu_fetchpacket_bits_uops_1_bits_taken
    //   io_cpu_fetchpacket_bits_uops_1_bits_xcpt_ae_if io_cpu_fetchpacket_bits_uops_1_bits_xcpt_pf_if
    //   io_cpu_fetchpacket_valid tlb__io_req_bits_vaddr tlb__io_sfence_bits_addr tlb__io_sfence_bits_rs1
    //   tlb__io_sfence_bits_rs2 tlb__io_sfence_valid
    const auto& cache = q.icache;
    t.s2_xcpt = q.s2.valid && !q.s2.replay && (q.s2_tlb_resp.ae || q.s2_tlb_resp.pf);
    t.icache_miss = cache.s2_valid && !cache.s2_tag_hit && !cache.prev_refill_valid;
    t.icache_resp_valid = cache.s2_valid && cache.s2_tag_hit;
    out.auto_icache_master_out_a_valid = t.icache_miss && !cache.refill_valid && !t.s2_xcpt;
    out.auto_icache_master_out_a_bits_address = cache.refill_paddr & ~(kBlockBytes - 1);
    const auto& bundle = q.f4;
    out.ftq__io_enq_bits_pc = bundle.pc;
    out.ftq__io_enq_bits_ras_top = bundle.ras_top;
    out.ftq__io_enq_bits_mask = bundle.mask;
    out.ftq__io_enq_bits_br_mask = bundle.br_mask;
    out.ftq__io_enq_bits_cfi_idx_bits = bundle.cfi_idx;
    out.ftq__io_enq_bits_cfi_idx_valid = bundle.cfi_valid;
    out.ftq__io_enq_bits_cfi_type = bundle.cfi_type;
    out.ftq__io_enq_bits_cfi_is_call = bundle.cfi_is_call;
    out.ftq__io_enq_bits_cfi_is_ret = bundle.cfi_is_ret;
    out.ftq__io_enq_bits_bpd_meta_0 = bundle.meta;
    out.ftq__io_enq_bits_ghist_old_history = bundle.ghist.old_history;
    out.ftq__io_enq_bits_ghist_current_saw_branch_not_taken = bundle.ghist.current_saw_branch_not_taken;
    out.ftq__io_enq_bits_ghist_new_saw_branch_not_taken = bundle.ghist.new_saw_branch_not_taken;
    out.ftq__io_enq_bits_ghist_new_saw_branch_taken = bundle.ghist.new_saw_branch_taken;
    out.ftq__io_enq_bits_ghist_ras_idx = bundle.ghist.ras_idx;
    const unsigned distance = (q.fb_tail + kEntries - q.fb_head) % kEntries;
    const unsigned occupied = distance || !q.fb_maybe_full ? distance : kEntries;
    t.fb_slots = !q.fb_initialized || occupied >= kDecodeWidth ? kDecodeWidth : occupied;
    t.fb_ready = kEntries - occupied >= kFetchWidth;
    out.io_cpu_fetchpacket_valid = t.fb_slots != 0;
    Q::FbUop u0{}, u1{};
    if (q.fb_initialized) {
      unsigned h0 = q.fb_head & 15u;
      unsigned h1 = (q.fb_head + 1u) & 15u;
      u0 = q.fb_uop_ram[h0];
      u1 = q.fb_uop_ram[h1];
    }
    out.io_cpu_fetchpacket_bits_uops_0_bits_bp_debug_if = u0.bp_debug_if;
    out.io_cpu_fetchpacket_bits_uops_0_bits_bp_xcpt_if = u0.bp_xcpt_if;
    out.io_cpu_fetchpacket_bits_uops_0_bits_debug_fsrc = u0.debug_fsrc;
    out.io_cpu_fetchpacket_bits_uops_0_bits_debug_inst = u0.debug_inst;
    out.io_cpu_fetchpacket_bits_uops_0_bits_debug_pc = u0.debug_pc;
    out.io_cpu_fetchpacket_bits_uops_0_bits_edge_inst = u0.edge_inst;
    out.io_cpu_fetchpacket_bits_uops_0_bits_ftq_idx = u0.ftq_idx;
    out.io_cpu_fetchpacket_bits_uops_0_bits_inst = u0.inst;
    out.io_cpu_fetchpacket_bits_uops_0_bits_is_rvc = u0.is_rvc;
    out.io_cpu_fetchpacket_bits_uops_0_bits_is_sfb = u0.is_sfb;
    out.io_cpu_fetchpacket_bits_uops_0_bits_pc_lob = u0.pc_lob;
    out.io_cpu_fetchpacket_bits_uops_0_bits_taken = u0.taken;
    out.io_cpu_fetchpacket_bits_uops_0_bits_xcpt_ae_if = u0.xcpt_ae_if;
    out.io_cpu_fetchpacket_bits_uops_0_bits_xcpt_pf_if = u0.xcpt_pf_if;
    out.io_cpu_fetchpacket_bits_uops_1_bits_bp_debug_if = u1.bp_debug_if;
    out.io_cpu_fetchpacket_bits_uops_1_bits_bp_xcpt_if = u1.bp_xcpt_if;
    out.io_cpu_fetchpacket_bits_uops_1_bits_debug_fsrc = u1.debug_fsrc;
    out.io_cpu_fetchpacket_bits_uops_1_bits_debug_inst = u1.debug_inst;
    out.io_cpu_fetchpacket_bits_uops_1_bits_debug_pc = u1.debug_pc;
    out.io_cpu_fetchpacket_bits_uops_1_bits_edge_inst = u1.edge_inst;
    out.io_cpu_fetchpacket_bits_uops_1_bits_ftq_idx = u1.ftq_idx;
    out.io_cpu_fetchpacket_bits_uops_1_bits_inst = u1.inst;
    out.io_cpu_fetchpacket_bits_uops_1_bits_is_rvc = u1.is_rvc;
    out.io_cpu_fetchpacket_bits_uops_1_bits_is_sfb = u1.is_sfb;
    out.io_cpu_fetchpacket_bits_uops_1_bits_pc_lob = u1.pc_lob;
    out.io_cpu_fetchpacket_bits_uops_1_bits_taken = u1.taken;
    out.io_cpu_fetchpacket_bits_uops_1_bits_xcpt_ae_if = u1.xcpt_ae_if;
    out.io_cpu_fetchpacket_bits_uops_1_bits_xcpt_pf_if = u1.xcpt_pf_if;
    out.tlb__io_req_bits_vaddr = q.s1.pc;
    out.tlb__io_sfence_bits_addr = q.sfence_addr;
    out.tlb__io_sfence_bits_rs1 = q.sfence_rs1;
    out.tlb__io_sfence_bits_rs2 = q.sfence_rs2;
    out.tlb__io_sfence_valid = q.sfence_valid;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 17 outputs:
    //   bpd__io_update_bits_br_mask bpd__io_update_bits_btb_mispredicts bpd__io_update_bits_cfi_idx_bits
    //   bpd__io_update_bits_cfi_idx_valid bpd__io_update_bits_cfi_is_br bpd__io_update_bits_cfi_is_jal
    //   bpd__io_update_bits_cfi_mispredicted bpd__io_update_bits_cfi_taken bpd__io_update_bits_ghist_old_history
    //   bpd__io_update_bits_is_mispredict_update bpd__io_update_bits_is_repair_update bpd__io_update_bits_meta_0
    //   bpd__io_update_bits_pc bpd__io_update_bits_target bpd__io_update_valid io_cpu_fetchpacket_bits_uops_0_valid
    //   io_cpu_fetchpacket_bits_uops_1_valid
    //   inputs that become readable at this phase (194):
    //     auto_icache_master_out_d_bits_data auto_icache_master_out_d_bits_opcode auto_icache_master_out_d_bits_size
    //     bpd__io_resp_f1_preds_0_is_br bpd__io_resp_f1_preds_0_is_jal bpd__io_resp_f1_preds_0_predicted_pc_bits
    //     bpd__io_resp_f1_preds_0_predicted_pc_valid bpd__io_resp_f1_preds_0_taken bpd__io_resp_f1_preds_1_is_br
    //     bpd__io_resp_f1_preds_1_is_jal bpd__io_resp_f1_preds_1_predicted_pc_bits
    //     bpd__io_resp_f1_preds_1_predicted_pc_valid bpd__io_resp_f1_preds_1_taken bpd__io_resp_f1_preds_2_is_br
    //     bpd__io_resp_f1_preds_2_is_jal bpd__io_resp_f1_preds_2_predicted_pc_bits
    //     bpd__io_resp_f1_preds_2_predicted_pc_valid bpd__io_resp_f1_preds_2_taken bpd__io_resp_f1_preds_3_is_br
    //     bpd__io_resp_f1_preds_3_is_jal bpd__io_resp_f1_preds_3_predicted_pc_bits
    //     bpd__io_resp_f1_preds_3_predicted_pc_valid bpd__io_resp_f1_preds_3_taken bpd__io_resp_f2_preds_0_is_br
    //     bpd__io_resp_f2_preds_0_is_jal bpd__io_resp_f2_preds_0_predicted_pc_bits
    //     bpd__io_resp_f2_preds_0_predicted_pc_valid bpd__io_resp_f2_preds_0_taken bpd__io_resp_f2_preds_1_is_br
    //     bpd__io_resp_f2_preds_1_is_jal bpd__io_resp_f2_preds_1_predicted_pc_bits
    //     bpd__io_resp_f2_preds_1_predicted_pc_valid bpd__io_resp_f2_preds_1_taken bpd__io_resp_f2_preds_2_is_br
    //     bpd__io_resp_f2_preds_2_is_jal bpd__io_resp_f2_preds_2_predicted_pc_bits
    //     bpd__io_resp_f2_preds_2_predicted_pc_valid bpd__io_resp_f2_preds_2_taken bpd__io_resp_f2_preds_3_is_br
    //     bpd__io_resp_f2_preds_3_is_jal bpd__io_resp_f2_preds_3_predicted_pc_bits
    //     bpd__io_resp_f2_preds_3_predicted_pc_valid bpd__io_resp_f2_preds_3_taken bpd__io_resp_f3_meta_0
    //     bpd__io_resp_f3_pc bpd__io_resp_f3_preds_0_is_br bpd__io_resp_f3_preds_0_is_jal
    //     bpd__io_resp_f3_preds_0_predicted_pc_bits bpd__io_resp_f3_preds_0_predicted_pc_valid
    //     bpd__io_resp_f3_preds_0_taken bpd__io_resp_f3_preds_1_is_br bpd__io_resp_f3_preds_1_is_jal
    //     bpd__io_resp_f3_preds_1_predicted_pc_bits bpd__io_resp_f3_preds_1_predicted_pc_valid
    //     bpd__io_resp_f3_preds_1_taken bpd__io_resp_f3_preds_2_is_br bpd__io_resp_f3_preds_2_is_jal
    //     bpd__io_resp_f3_preds_2_predicted_pc_bits bpd__io_resp_f3_preds_2_predicted_pc_valid
    //     bpd__io_resp_f3_preds_2_taken bpd__io_resp_f3_preds_3_is_br bpd__io_resp_f3_preds_3_is_jal
    //     bpd__io_resp_f3_preds_3_predicted_pc_bits bpd__io_resp_f3_preds_3_predicted_pc_valid
    //     bpd__io_resp_f3_preds_3_taken ftq__io_bpdupdate_bits_br_mask ftq__io_bpdupdate_bits_cfi_idx_bits
    //     ftq__io_bpdupdate_bits_cfi_idx_valid ftq__io_bpdupdate_bits_cfi_is_br ftq__io_bpdupdate_bits_cfi_is_jal
    //     ftq__io_bpdupdate_bits_cfi_mispredicted ftq__io_bpdupdate_bits_cfi_taken
    //     ftq__io_bpdupdate_bits_ghist_old_history ftq__io_bpdupdate_bits_is_mispredict_update
    //     ftq__io_bpdupdate_bits_is_repair_update ftq__io_bpdupdate_bits_meta_0 ftq__io_bpdupdate_bits_pc
    //     ftq__io_bpdupdate_bits_target ftq__io_bpdupdate_valid ftq__io_enq_idx ftq__io_enq_ready
    //     ftq__io_get_ftq_pc_0_com_pc ftq__io_get_ftq_pc_0_entry_cfi_idx_bits
    //     ftq__io_get_ftq_pc_0_entry_cfi_idx_valid ftq__io_get_ftq_pc_0_entry_ras_idx
    //     ftq__io_get_ftq_pc_0_entry_start_bank ftq__io_get_ftq_pc_0_next_pc ftq__io_get_ftq_pc_0_next_val
    //     ftq__io_get_ftq_pc_0_pc ftq__io_get_ftq_pc_1_entry_br_mask ftq__io_get_ftq_pc_1_entry_cfi_idx_bits
    //     ftq__io_get_ftq_pc_1_entry_cfi_is_call ftq__io_get_ftq_pc_1_entry_cfi_is_ret
    //     ftq__io_get_ftq_pc_1_entry_start_bank ftq__io_get_ftq_pc_1_ghist_current_saw_branch_not_taken
    //     ftq__io_get_ftq_pc_1_ghist_new_saw_branch_not_taken ftq__io_get_ftq_pc_1_ghist_new_saw_branch_taken
    //     ftq__io_get_ftq_pc_1_ghist_old_history ftq__io_get_ftq_pc_1_ghist_ras_idx ftq__io_get_ftq_pc_1_pc
    //     ftq__io_ras_update ftq__io_ras_update_idx ftq__io_ras_update_pc io_cpu_brupdate_b2_mispredict
    //     io_cpu_brupdate_b2_taken io_cpu_brupdate_b2_uop_ftq_idx io_cpu_brupdate_b2_uop_pc_lob
    //     io_cpu_redirect_ftq_idx io_cpu_redirect_val io_cpu_sfence_bits_addr io_cpu_sfence_bits_rs1
    //     io_cpu_sfence_bits_rs2 io_cpu_sfence_valid io_ptw_pmp_0_addr io_ptw_pmp_0_cfg_a io_ptw_pmp_0_cfg_l
    //     io_ptw_pmp_0_cfg_r io_ptw_pmp_0_cfg_w io_ptw_pmp_0_cfg_x io_ptw_pmp_0_mask io_ptw_pmp_1_addr
    //     io_ptw_pmp_1_cfg_a io_ptw_pmp_1_cfg_l io_ptw_pmp_1_cfg_r io_ptw_pmp_1_cfg_w io_ptw_pmp_1_cfg_x
    //     io_ptw_pmp_1_mask io_ptw_pmp_2_addr io_ptw_pmp_2_cfg_a io_ptw_pmp_2_cfg_l io_ptw_pmp_2_cfg_r
    //     io_ptw_pmp_2_cfg_w io_ptw_pmp_2_cfg_x io_ptw_pmp_2_mask io_ptw_pmp_3_addr io_ptw_pmp_3_cfg_a
    //     io_ptw_pmp_3_cfg_l io_ptw_pmp_3_cfg_r io_ptw_pmp_3_cfg_w io_ptw_pmp_3_cfg_x io_ptw_pmp_3_mask
    //     io_ptw_pmp_4_addr io_ptw_pmp_4_cfg_a io_ptw_pmp_4_cfg_l io_ptw_pmp_4_cfg_r io_ptw_pmp_4_cfg_w
    //     io_ptw_pmp_4_cfg_x io_ptw_pmp_4_mask io_ptw_pmp_5_addr io_ptw_pmp_5_cfg_a io_ptw_pmp_5_cfg_l
    //     io_ptw_pmp_5_cfg_r io_ptw_pmp_5_cfg_w io_ptw_pmp_5_cfg_x io_ptw_pmp_5_mask io_ptw_pmp_6_addr
    //     io_ptw_pmp_6_cfg_a io_ptw_pmp_6_cfg_l io_ptw_pmp_6_cfg_r io_ptw_pmp_6_cfg_w io_ptw_pmp_6_cfg_x
    //     io_ptw_pmp_6_mask io_ptw_pmp_7_addr io_ptw_pmp_7_cfg_a io_ptw_pmp_7_cfg_l io_ptw_pmp_7_cfg_r
    //     io_ptw_pmp_7_cfg_w io_ptw_pmp_7_cfg_x io_ptw_pmp_7_mask io_ptw_ptbr_mode io_ptw_resp_bits_ae_final
    //     io_ptw_resp_bits_ae_ptw io_ptw_resp_bits_gf io_ptw_resp_bits_hr io_ptw_resp_bits_hw io_ptw_resp_bits_hx
    //     io_ptw_resp_bits_level io_ptw_resp_bits_pf io_ptw_resp_bits_pte_a io_ptw_resp_bits_pte_d
    //     io_ptw_resp_bits_pte_g io_ptw_resp_bits_pte_ppn io_ptw_resp_bits_pte_r io_ptw_resp_bits_pte_u
    //     io_ptw_resp_bits_pte_v io_ptw_resp_bits_pte_w io_ptw_resp_bits_pte_x io_ptw_resp_valid io_ptw_status_debug
    //     io_ptw_status_prv reset tlb__io_ptw_req_bits_bits_addr tlb__io_ptw_req_bits_bits_need_gpa
    //     tlb__io_ptw_req_valid
    arbitrate_update(in, q, out);
    out.io_cpu_fetchpacket_bits_uops_0_valid = !in.reset && t.fb_slots > 0;
    out.io_cpu_fetchpacket_bits_uops_1_valid = !in.reset && t.fb_slots > 1;
    t.f3_bpd_in = load_prediction<3>(in);
    decode_f3(q, t);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 8 outputs:
    //   bpd__io_f0_req_bits_ghist_old_history bpd__io_f0_req_valid bpd__io_f3_fire ftq__io_deq_bits
    //   ftq__io_enq_valid io_cpu_perf_acquire io_cpu_perf_tlbMiss tlb__io_req_valid
    //   inputs that become readable at this phase (18):
    //     auto_icache_master_out_a_ready auto_icache_master_out_d_valid io_cpu_commit_bits io_cpu_commit_valid
    //     io_cpu_flush_icache io_cpu_get_pc_1_ftq_idx io_cpu_redirect_flush
    //     io_cpu_redirect_ghist_current_saw_branch_not_taken io_cpu_redirect_ghist_new_saw_branch_not_taken
    //     io_cpu_redirect_ghist_new_saw_branch_taken io_cpu_redirect_ghist_old_history io_cpu_redirect_ghist_ras_idx
    //     io_ptw_req_ready io_ptw_resp_bits_homogeneous tlb__io_resp_ae_inst tlb__io_resp_miss tlb__io_resp_paddr
    //     tlb__io_resp_pf_inst
    t.flush = in.io_cpu_sfence_valid || in.io_cpu_redirect_flush;
    t.f4_enq_valid = q.f3_full && !t.flush;
    const bool f4_delay = q.f4.sfbs && !q.f4.cfi_valid && !t.f4_enq_valid && !q.f4.pf && !q.f4.ae;
    t.fb_enq = q.f4_full && in.ftq__io_enq_ready && !f4_delay;
    t.f4_deq = t.fb_enq && t.fb_ready;
    t.f4_ready = !q.f4_full || t.f4_deq;
    t.f3_fire = q.f3_full && t.f4_ready;
    t.f3_ready = !q.f3_full || t.f4_ready;
    t.f3_bpd_enq = q.f3_full && q.prev_f3_ready && (!q.f3_bpd_full || t.f4_ready);
    select_fetch(in, q, t, load_prediction<1>(in), load_prediction<2>(in));
    t.icache_acquire = in.auto_icache_master_out_a_ready && t.icache_miss && !q.icache.refill_valid && !t.s2_xcpt;
    out.bpd__io_f0_req_bits_ghist_old_history = t.s0.ghist.old_history;
    out.bpd__io_f0_req_valid = t.s0.valid;
    out.bpd__io_f3_fire = t.f3_bpd_enq;
    out.ftq__io_deq_bits = in.io_cpu_commit_bits & 0x1fu;
    out.ftq__io_enq_valid = q.f4_full && t.fb_ready && !f4_delay;
    out.io_cpu_perf_acquire = t.icache_acquire;
    out.io_cpu_perf_tlbMiss = in.io_ptw_req_ready && in.tlb__io_ptw_req_valid;
    out.tlb__io_req_valid = (q.s1.valid && !q.s1.replay && !t.f1_clear) || q.s1_is_sfence;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 1 outputs:
    //   bpd__io_f0_req_bits_pc
    //   inputs that become readable at this phase (2):
    //     io_cpu_get_pc_0_ftq_idx io_cpu_redirect_pc
    if (in.io_cpu_redirect_flush && !in.io_cpu_sfence_valid) t.s0.pc = in.io_cpu_redirect_pc;
    out.bpd__io_f0_req_bits_pc = t.s0.pc;
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // d == q on entry; mutate d directly (no extra copy of Q)
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    step_icache(in, q.icache, t, d.icache);
    d.prev_reset = in.reset;
    d.s1 = t.s0;
    d.s1.valid = t.s0.valid && !in.reset;
    d.s1_is_sfence = in.io_cpu_sfence_valid;
    d.sfence_valid = in.io_cpu_sfence_valid;
    d.sfence_addr = in.io_cpu_sfence_bits_addr;
    d.sfence_rs1 = in.io_cpu_sfence_bits_rs1;
    d.sfence_rs2 = in.io_cpu_sfence_bits_rs2;
    d.s1_replay_resp = q.s2_tlb_resp;
    d.s2 = {q.s1.pc, t.s2_ghist, q.s1.valid && !t.f1_clear && !in.reset, q.s1.replay};
    d.s2_tlb_resp = t.s1_tlb_resp;
    d.s2_tlb_miss = t.s1_tlb_miss;

    const bool queue_reset = t.flush || in.reset;
    d.prev_f3_ready = t.f3_ready;
    d.f3_full = !queue_reset && (t.f3_enq || (q.f3_full && !t.f3_fire));
    if (t.f3_enq) {
      d.f3 = {q.s2.pc, t.s2_xcpt ? 0 : q.icache.s2_data, t.f3_enq_ghist,
              fetch_mask(q.s2.pc), t.f3_fsrc, q.s2_tlb_resp.pf, q.s2_tlb_resp.ae};
    }
    const bool save_pred = t.f3_bpd_enq && (q.f3_bpd_full || !t.f4_ready);
    if (save_pred) d.f3_bpd_resp = t.f3_bpd_in;
    d.f3_bpd_full = !queue_reset && (save_pred || (q.f3_bpd_full && !t.f4_ready));
    if (t.f3_fire) {
      d.f3_prev_half = q.f3.data >> ((kFetchWidth - 1) * 16u);
      d.f3_prev_is_half = t.f3_end_half && !t.f4_enq.cfi_valid;
    }
    if (queue_reset) d.f3_prev_is_half = false;

    const unsigned read_idx = t.f3_enq ? t.f3_enq_ghist.ras_idx : q.ras_read_idx;
    const bool ras_repair = true && in.ftq__io_ras_update;
    const bool ras_write = ras_repair || (t.f3_fire && t.f3_ras_write);
    const unsigned write_idx = ras_repair ? in.ftq__io_ras_update_idx : t.f3_ras_write_idx;
    const uint64_t write_addr = ras_repair ? in.ftq__io_ras_update_pc : t.f3_ras_write_addr;
    const unsigned wi = write_idx & 31u;
    const unsigned ri = read_idx & 31u;
    uint64_t rval = q.ras[ri];
    if (ras_write) d.ras.set(wi, write_addr);
    d.ras_read_idx = in.reset ? 0u : ri;
    d.ras_read_addr = (ras_write && wi == ri) ? write_addr : rval;

    const bool repair_push = true && t.f3_fire && t.f3_btb_mispredicts && q.correction_count < 2;
    const bool repair_pop = q.correction_count && !in.ftq__io_bpdupdate_valid;
    if (repair_push) {
      const auto& bundle = t.f4_enq;
      Q::BtbCorrection bc{bundle.pc, bundle.ghist.old_history, bundle.meta, t.f3_btb_mispredicts};
      d.f4_btb_corrections.write(q.correction_tail & 1u, bc);
      d.correction_tail = q.correction_tail ^ 1;
    }
    if (repair_pop) d.correction_head = q.correction_head ^ 1;
    d.correction_count = q.correction_count + repair_push - repair_pop;
    if (in.reset) d.correction_count = d.correction_head = d.correction_tail = 0;

    const bool f4_push = t.f4_ready && t.f4_enq_valid;
    if (f4_push) d.f4 = t.f4_enq;
    d.f4_full = !queue_reset && (f4_push || (q.f4_full && !t.f4_deq));
    step_fetch_buffer(in, q, t, d);
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    ph_1(in, q, t, out);
    ph_2(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<BoomFrontend_glue::In, BoomFrontend_glue_In> && std::is_same_v<BoomFrontend_glue::Out, BoomFrontend_glue_Out> && BoomFrontend_glue::kFrameV3, "BoomFrontend_glue: the generated frame was changed");
