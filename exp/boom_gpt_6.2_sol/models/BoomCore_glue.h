// BoomCore_glue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module BoomCore__glue (the module BoomCore with its child units cut out; their ports are the child__port fields), cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/BoomCore_glue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/BoomCore_glue_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/BoomCore_glue_io.h"
struct BoomCore_glue {
  using In = BoomCore_glue_In; using Out = BoomCore_glue_Out; using Care = BoomCore_glue_Care; using Out_S = BoomCore_glue_Out_S;
  using In_0 = BoomCore_glue_In_0; using Out_0 = BoomCore_glue_Out_0;
  using In_1 = BoomCore_glue_In_1; using Out_1 = BoomCore_glue_Out_1;
  using In_2 = BoomCore_glue_In_2; using Out_2 = BoomCore_glue_Out_2;
  using In_3 = BoomCore_glue_In_3; using Out_3 = BoomCore_glue_Out_3;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
    static constexpr int kIntIssueWidth = boom_cfg::kIssueParams_issueWidth_1;
    static constexpr int kMemIssueWidth = boom_cfg::kIssueParams_issueWidth_0;
    static constexpr int kIssueWidth = kIntIssueWidth + kMemIssueWidth;
    struct BranchInfo {
      boom::MicroOp uop{};
      bool valid{}, mispredict{}, taken{};
      uint8_t cfi_type{}, pc_sel{};
      uint32_t target_offset{};
    };
    struct ExeReq {
      boom::MicroOp uop{};
      uint64_t rs1_data{}, rs2_data{};
    };
    llmcpp::DArr<BranchInfo, kIntIssueWidth> brinfos;
    BranchInfo b2{};
    uint64_t jalr_target{}, jalr_target_reg{}, evec{}, evec_delayed{};
    bool flush{}, flush_edge_inst{}, flush_is_rvc{};
    uint8_t flush_typ{}, flush_ftq_idx{}, flush_pc_lob{};
    bool exception{}, exception_edge_inst{};
    uint8_t exception_pc_lob{}, retire{};
    uint64_t cause{}, badvaddr{};
    bool sys_commit{}, jmp_pc_valid{}, loads_saturating{}, flush_icache{};
    uint16_t int_fu_mask0{}, int_fu_mask1{};
    uint8_t sys_commit_ftq_idx{}, jmp_pc_idx{}, saturating_loads_counter{};
    uint8_t dec_finished_mask{}, rrd_valids{}, exe_valids{};
    uint16_t branch_mask{};
    bool sfence_valid{}, sfence_rs1{}, sfence_rs2{};
    uint64_t sfence_addr{};
    uint8_t counter_inc{};
    llmcpp::DArr<boom::MicroOp, kIssueWidth> rrd_uops;
    llmcpp::DArr<ExeReq, kIssueWidth> exe_reqs;
    llmcpp::DArr<uint64_t, boom_cfg::kNumIntPhysRegisters> regfile;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    uint16_t resolve_mask{}, mispredict_mask{};
    unsigned oldest_mispredict{};
    bool has_mispredict{};
    uint64_t npc{}, branch_pc{};
    bool redirect_flush{}, dis_stall{}, xcpt_stall{}, ll_valid{};
    uint8_t dis_fire{}, dec_valids{}, dec_fire{}, branch_full{}, tag0{}, tag1{};
    uint8_t ll_dst_rtype{}, ll_pdst{};
    bool ll_store{};
    boom::MicroOp dec_uops[boom_cfg::kDecodeWidth]{};
    struct WritePort { uint64_t data{}; uint8_t addr{}; bool valid{}; };
    WritePort write_ports[Q::kIssueWidth]{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // BoomCore and its retained children: state exposes recovery and EXE;
    // phase 0 handles dispatch lane 0, phase 1 FTQ/CSR decode arbitration,
    // phase 2 dispatch lane 1 and wakeup payloads, phase 3 long-latency valid.
    static constexpr unsigned kBlockBytes = 64;
    static constexpr unsigned kBankBytes = boom_cfg::kFetchWidth * boom_cfg::kInstBits / 8;
    static constexpr unsigned kVaddrBits = 12 + 9 * boom_cfg::kPgLevels;
    static constexpr auto kVaddrMask = chisel::low_mask(kVaddrBits + 1);
    static constexpr unsigned FU_ALU = 1, FU_JMP = 2, FU_MEM = 4, FU_MUL = 8,
      FU_DIV = 16, FU_CSR = 32, FU_FPU = 64, FU_FDV = 128, FU_I2F = 256, FU_F2I = 512;
    static constexpr unsigned CSR_N = 0, CSR_R = 2, CSR_I = 4, CSR_W = 5, CSR_S = 6, CSR_C = 7;
    static constexpr unsigned M_XRD = 0, M_XWR = 1, M_XLR = 6, M_SFENCE = 20;

    // core.scala:145 Merge resolutions and choose the oldest mispredict.
    LLMCPP_HELPER void branch_masks(const Q& q, Tmp& t) {
      for (unsigned lane = 0; lane < Q::kIntIssueWidth; ++lane) {
        const auto& br = q.brinfos[lane];
        if (!br.valid) continue;
        const auto tag = chisel::UIntToOH<boom_cfg::kMaxBrCount>(br.uop.br_tag);
        t.resolve_mask |= tag;
        if (br.mispredict) t.mispredict_mask |= tag;
      }
    }
    LLMCPP_HELPER void oldest_branch(const In_0& in, const Q& q, Tmp& t) {
      for (unsigned lane = 0; lane < Q::kIntIssueWidth; ++lane) {
        const auto& br = q.brinfos[lane];
        const auto idx = br.uop.rob_idx;
        const auto old = q.brinfos[t.oldest_mispredict].uop.rob_idx;
        const auto head = in.rob__io_rob_head_idx;
        const bool older = (idx < old) ^ (idx < head) ^ (old < head);
        const bool miss = br.valid && br.mispredict;
        if (!t.has_mispredict || (miss && older)) t.oldest_mispredict = lane;
        t.has_mispredict |= miss;
      }
    }
    // core.scala:350 Frontend redirect, history, and commit.
    LLMCPP_HELPER void frontend(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
      const auto& br = q.b2;
      t.redirect_flush = q.flush || br.mispredict || in.rob__io_flush_frontend || t.mispredict_mask;
      const auto block_pc = in.io_ifu_get_pc_1_pc & ~(kBlockBytes - 1ull);
      t.branch_pc = block_pc | br.uop.pc_lob;
      t.npc = (t.branch_pc + (br.uop.is_rvc || br.uop.edge_inst ? 2 : 4)) & kVaddrMask;
      const bool branch = br.cfi_type == boom::CFI_BR;
      const bool same = branch && !br.taken && block_pc == (t.npc & ~(kBankBytes - 1ull));
      const auto cfi_idx = ((br.uop.pc_lob ^ (in.io_ifu_get_pc_1_entry_start_bank ? kBankBytes : 0)) >> 1)
        & (boom_cfg::kFetchWidth - 1);
      const bool taken = branch && br.taken;
      const bool not_taken = in.io_ifu_get_pc_1_ghist_current_saw_branch_not_taken ||
        (in.io_ifu_get_pc_1_entry_br_mask & chisel::low_mask(cfi_idx + !taken));
      const auto history = in.io_ifu_get_pc_1_ghist_old_history;
      const auto ras_idx = in.io_ifu_get_pc_1_ghist_ras_idx;
      const bool cfi_match = in.io_ifu_get_pc_1_entry_cfi_idx_bits == cfi_idx;
      const int ras_delta = !cfi_match || same ? 0 : in.io_ifu_get_pc_1_entry_cfi_is_call ? 1 :
        in.io_ifu_get_pc_1_entry_cfi_is_ret ? -1 : 0;
      out.io_ifu_redirect_ghist_old_history = q.flush ? 0 : same ? history :
        taken || not_taken ? (history << 1) | taken : history;
      out.io_ifu_redirect_ghist_current_saw_branch_not_taken = q.flush || same;
      out.io_ifu_redirect_ghist_new_saw_branch_not_taken = !q.flush && same && in.io_ifu_get_pc_1_ghist_new_saw_branch_not_taken;
      out.io_ifu_redirect_ghist_new_saw_branch_taken = !q.flush && same && in.io_ifu_get_pc_1_ghist_new_saw_branch_taken;
      out.io_ifu_redirect_ghist_ras_idx = q.flush ? in.io_ifu_get_pc_0_entry_ras_idx :
        (ras_idx + ras_delta) & (boom_cfg::kNumRasEntries - 1);
      out.io_ifu_get_pc_1_ftq_idx = q.brinfos[t.oldest_mispredict].uop.ftq_idx;
      out.io_ifu_redirect_flush = t.redirect_flush;
      out.io_ifu_commit_valid = q.sys_commit || in.rob__io_com_xcpt_valid ||
        in.rob__io_commit_valids_0 || in.rob__io_commit_valids_1;
      out.io_ifu_commit_bits = q.sys_commit ? q.sys_commit_ftq_idx : in.rob__io_com_xcpt_valid ?
        in.rob__io_com_xcpt_bits_ftq_idx : in.rob__io_commit_valids_1 ? in.rob__io_commit_uops_1_ftq_idx :
        in.rob__io_commit_uops_0_ftq_idx;
      out.io_ifu_flush_icache = q.flush_icache ||
        (in.rob__io_commit_arch_valids_0 && in.rob__io_commit_uops_0_is_fencei) ||
        (in.rob__io_commit_arch_valids_1 && in.rob__io_commit_uops_1_is_fencei);
    }
    LLMCPP_HELPER uint64_t sign_extend(uint64_t value, unsigned bits) {
      const auto sign = chisel::onehot(bits - 1);
      return (value ^ sign) - sign;
    }
    LLMCPP_HELPER uint64_t redirect_pc(const In_1& in, const Q& q, const Tmp& t) {
      if (q.flush) {
        if (q.flush_typ == 3) return q.evec_delayed;
        if (q.flush_typ & 1) return in.csr__io_evec;
        const auto pc = (in.io_ifu_get_pc_0_pc & ~(kBlockBytes - 1ull)) + q.flush_pc_lob - 2 * q.flush_edge_inst;
        return (pc + (q.flush_typ == 2 ? 0 : q.flush_is_rvc ? 2 : 4)) & kVaddrMask;
      }
      if (q.b2.pc_sel == boom::PC_PLUS4) return t.npc;
      if (q.b2.cfi_type == boom::CFI_JALR) return q.jalr_target;
      return (t.branch_pc + sign_extend(q.b2.target_offset, 21) - 2 * q.b2.uop.edge_inst) & kVaddrMask;
    }

    // decode.scala: BranchMaskGenerationLogic allocates lowest free tags before fire.
    LLMCPP_HELPER unsigned branch_tag(unsigned allocated) {
      const auto free = ~allocated & chisel::low_mask(boom_cfg::kMaxBrCount);
      return free ? chisel::PriorityEncoder<boom_cfg::kMaxBrCount>(free) : 0;
    }
    LLMCPP_HELPER bool allocate_brtag(const boom::MicroOp& uop) {
      return (uop.is_br && !uop.is_sfb) || uop.is_jalr;
    }

    // core.scala:555 Merge integer and FP rename results before dispatch.
    LLMCPP_HELPER void merge_rename(boom::MicroOp& uop, const boom::MicroOp& fp) {
      using namespace boom;
      uop.prs1_busy = uop.lrs1_rtype == RT_FLT ? fp.prs1_busy : uop.lrs1_rtype == RT_FIX && uop.prs1_busy;
      uop.prs2_busy = uop.lrs2_rtype == RT_FLT ? fp.prs2_busy : uop.lrs2_rtype == RT_FIX && uop.prs2_busy;
      uop.prs3_busy = fp.prs3_busy && uop.frs3_en;
      uop.prs1 = uop.lrs1_rtype == RT_FLT ? fp.prs1 : uop.lrs1_rtype == RT_FIX ? uop.prs1 : uop.lrs1;
      uop.prs2 = uop.lrs2_rtype == RT_FLT ? fp.prs2 : uop.prs2;
      uop.prs3 = fp.prs3;
      uop.pdst = uop.dst_rtype == RT_FLT ? fp.pdst : uop.dst_rtype == RT_FIX ? uop.pdst : 0;
      if (uop.dst_rtype == RT_FLT) uop.stale_pdst = fp.stale_pdst;
    }
    LLMCPP_HELPER bool wait_for_empty_pipeline(const In_0& in, bool unique, bool prior_valid) {
      return (unique || chisel::bit(in.csr__io_customCSRs_0_value, 3)) &&
        (!in.rob__io_empty || !in.io_lsu_fencei_rdy || prior_valid);
    }
    LLMCPP_HELPER bool dispatch_hazard(const In_0& in, const Q& q, const Tmp& t,
                                       bool stalls, bool queues_ready, bool drain, bool prior_unique) {
      return !in.rob__io_ready || stalls || !queues_ready || drain || prior_unique ||
        t.mispredict_mask || q.b2.mispredict || t.redirect_flush;
    }

    // core.scala:748 Issue wakeups; core.scala:934 CSR exchange.
    LLMCPP_HELPER bool fast_wakeup(bool valid, const boom::MicroOp& uop, bool miss) {
      return valid && uop.bypassable && uop.dst_rtype == boom::RT_FIX && uop.ldst_val &&
        !(miss && (uop.iw_p1_poisoned || uop.iw_p2_poisoned));
    }
    LLMCPP_HELPER bool needs_tval(uint64_t cause) {
      switch (cause) {
        case 1: case 3: case 4: case 5: case 6: case 7: case 12: case 13: case 15: return true;
        default: return false;
      }
    }
    LLMCPP_HELPER uint64_t encode_virtual_address(uint64_t addr, bool from_exception) {
      const auto high = addr >> kVaddrBits;
      const auto all_ones = chisel::low_mask(64 - kVaddrBits);
      const bool sign = chisel::bit(addr, kVaddrBits - 1);
      const bool top = from_exception ? ((high == 0 || high == all_ones) ? (high & 1) : !sign) :
        (sign ? high == all_ones : high != 0);
      return (addr & chisel::low_mask(kVaddrBits)) | (top ? chisel::onehot(kVaddrBits) : 0);
    }
    // functional-unit.scala: MemAddrCalcUnit, in the retained memory execution lane.
    LLMCPP_HELPER void mem_request(const Q& q, const Tmp& t, Out_S& out) {
      const auto& req = q.exe_reqs[0];
      auto uop = req.uop;
      const bool req_valid = chisel::bit(q.exe_valids, 0) && (uop.fu_code & FU_MEM);
      const auto addr = req.rs1_data + sign_extend(uop.imm_packed >> 8, 12);
      const bool misaligned = addr & chisel::low_mask(uop.mem_size);
      out.io_lsu_exe_0_req_valid = req_valid && !(uop.br_mask & t.mispredict_mask);
      out.io_lsu_exe_0_req_bits_addr = encode_virtual_address(addr, false);
      out.io_lsu_exe_0_req_bits_data = req.rs2_data;
      out.io_lsu_exe_0_req_bits_mxcpt_valid = req_valid && misaligned &&
        (uop.uopc == boom::uopLD || uop.uopc == boom::uopSTA || uop.uopc == boom::uopAMO_AG);
      out.io_lsu_exe_0_req_bits_sfence_valid = req_valid && uop.mem_cmd == M_SFENCE;
      out.io_lsu_exe_0_req_bits_sfence_bits_addr = req.rs1_data & chisel::low_mask(kVaddrBits);
      out.io_lsu_exe_0_req_bits_sfence_bits_rs1 = chisel::bit(uop.mem_size, 0);
      out.io_lsu_exe_0_req_bits_sfence_bits_rs2 = chisel::bit(uop.mem_size, 1);
      uop.br_mask &= ~t.resolve_mask;
      BoomCore_glue_io::store_io_lsu_exe_0_req_bits_uop(out, uop);
    }

    // decode.scala: XDecode, X64Decode, FDecode, FDivSqrtDecode.
    LLMCPP_HELPER void decode(boom::MicroOp& uop, bool interrupt, uint64_t interrupt_cause) {
      using namespace boom;
      const auto inst = uop.inst;
      const unsigned opcode = inst & 127, funct3 = (inst >> 12) & 7, funct7 = inst >> 25;
      const unsigned fmt = funct7 & 3;
      const bool word = opcode == 0x1b || opcode == 0x3b;
      const bool imm = opcode == 0x13 || opcode == 0x1b;
      unsigned imm_sel = IS_I;
      uop.ldst = (inst >> 7) & 31;
      uop.lrs1 = (inst >> 15) & 31;
      uop.lrs2 = (inst >> 20) & 31;
      uop.lrs3 = inst >> 27;
      uop.iq_type = IQT_INT;
      uop.dst_rtype = RT_X;
      uop.lrs1_rtype = RT_FIX;
      uop.lrs2_rtype = RT_FIX;
      bool legal = false;
      switch (opcode) {
        case 0x03: case 0x07:
          legal = opcode == 0x03 ? funct3 != 7 : funct3 == 2 || funct3 == 3;
          if (!legal) break;
          uop.uopc = uopLD; uop.fu_code = FU_MEM; uop.iq_type = IQT_MEM;
          uop.uses_ldq = true; uop.lrs2_rtype = RT_X;
          uop.fp_val = opcode == 0x07; uop.fp_single = uop.fp_val && funct3 == 2;
          uop.dst_rtype = uop.fp_val ? RT_FLT : RT_FIX;
          break;
        case 0x23: case 0x27:
          legal = opcode == 0x23 ? funct3 < 4 : funct3 == 2 || funct3 == 3;
          if (!legal) break;
          uop.uopc = uopSTA; imm_sel = IS_S; uop.mem_cmd = M_XWR; uop.uses_stq = true;
          uop.fp_val = opcode == 0x27; uop.fp_single = uop.fp_val && funct3 == 2;
          uop.iq_type = uop.fp_val ? IQT_MFP : IQT_MEM;
          uop.fu_code = FU_MEM | (uop.fp_val ? FU_F2I : 0);
          uop.lrs2_rtype = uop.fp_val ? RT_FLT : RT_FIX;
          break;
        case 0x13: case 0x1b: case 0x33: case 0x3b: {
          constexpr unsigned reg_ops[]{uopADD,uopSLL,uopSLT,uopSLTU,uopXOR,uopSRL,uopOR,uopAND};
          constexpr unsigned imm_ops[]{uopADDI,uopSLLI,uopSLTI,uopSLTIU,uopXORI,uopSRLI,uopORI,uopANDI};
          constexpr unsigned word_ops[]{uopADDW,uopSLLW,0,0,0,uopSRLW,0,0};
          constexpr unsigned word_imm_ops[]{uopADDIW,uopSLLIW,0,0,0,uopSRLIW,0,0};
          constexpr unsigned muldiv_ops[]{uopMUL,uopMULH,uopMULHSU,uopMULHU,uopDIV,uopDIVU,uopREM,uopREMU};
          constexpr unsigned muldiv_word_ops[]{uopMULW,0,0,0,uopDIVW,uopDIVUW,uopREMW,uopREMUW};
          unsigned op = 0;
          const bool shift_imm = imm && (funct3 == 1 || funct3 == 5);
          const auto upper = shift_imm && !word ? funct7 & ~1u : funct7;
          if (!imm && upper == 1) {
            op = word ? muldiv_word_ops[funct3] : muldiv_ops[funct3];
            uop.fu_code = funct3 < 4 ? FU_MUL : FU_DIV;
          } else {
            if ((!imm || shift_imm) && upper == 0x20 && (funct3 == 5 || (!imm && funct3 == 0))) {
              op = funct3 == 0 ? (word ? uopSUBW : uopSUB) : imm ? (word ? uopSRAIW : uopSRAI) : (word ? uopSRAW : uopSRA);
            } else if ((imm && !shift_imm) || upper == 0) {
              op = word ? (imm ? word_imm_ops[funct3] : word_ops[funct3]) : (imm ? imm_ops[funct3] : reg_ops[funct3]);
            }
            uop.fu_code = FU_ALU; uop.bypassable = op != 0;
          }
          legal = op != 0;
          if (!legal) { uop.fu_code = 0; break; }
          uop.uopc = op; uop.dst_rtype = RT_FIX;
          if (imm) uop.lrs2_rtype = RT_X;
          break;
        }
        case 0x37: case 0x17: case 0x6f: case 0x67:
          legal = opcode != 0x67 || funct3 == 0;
          if (!legal) break;
          uop.uopc = opcode == 0x37 ? uopLUI : opcode == 0x17 ? uopAUIPC : opcode == 0x6f ? uopJAL : uopJALR;
          uop.is_jal = opcode == 0x6f; uop.is_jalr = opcode == 0x67;
          imm_sel = uop.is_jal ? IS_J : uop.is_jalr ? IS_I : IS_U;
          uop.lrs1_rtype = uop.is_jalr ? RT_FIX : RT_X; uop.lrs2_rtype = RT_X;
          uop.dst_rtype = RT_FIX; uop.bypassable = opcode == 0x37;
          uop.fu_code = uop.bypassable ? FU_ALU : FU_JMP;
          break;
        case 0x63: {
          constexpr unsigned ops[]{uopBEQ,uopBNE,0,0,uopBLT,uopBGE,uopBLTU,uopBGEU};
          legal = ops[funct3] != 0;
          if (!legal) break;
          uop.uopc = ops[funct3]; uop.fu_code = FU_ALU; uop.is_br = true; imm_sel = IS_B;
          break;
        }
        case 0x0f:
          legal = funct3 <= 1;
          if (!legal) break;
          uop.is_fence = funct3 == 0; uop.is_fencei = funct3 == 1;
          uop.is_unique = uop.flush_on_commit = true;
          uop.uopc = uop.is_fence ? uopFENCE : uopNOP;
          uop.fu_code = uop.is_fence ? FU_MEM : 0;
          uop.uses_stq = uop.is_fence;
          uop.lrs1_rtype = uop.lrs2_rtype = RT_X;
          break;
        case 0x73:
          if (funct3 != 0 && funct3 != 4) {
            constexpr unsigned ops[]{0,uopCSRRW,uopCSRRS,uopCSRRC,0,uopCSRRWI,uopCSRRSI,uopCSRRCI};
            legal = true; uop.uopc = ops[funct3]; uop.fu_code = FU_CSR;
            uop.ctrl_csr_cmd = CSR_W + ((funct3 - 1) & 3);
            uop.lrs1_rtype = funct3 >= 5 ? RT_PAS : RT_FIX;
            uop.lrs2_rtype = RT_X; uop.dst_rtype = RT_FIX;
          } else if (funct3 == 0 && funct7 == 9 && uop.ldst == 0) {
            legal = true; uop.uopc = uopSFENCE; uop.fu_code = FU_MEM;
            uop.iq_type = IQT_MEM; uop.mem_cmd = M_SFENCE;
          } else if (inst == 0x00000073 || inst == 0x00100073 || inst == 0x10200073 ||
                     inst == 0x30200073 || inst == 0x7b200073 || inst == 0x10500073) {
            legal = true; uop.is_sys_pc2epc = inst <= 0x00100073;
            uop.uopc = inst == 0x10500073 ? uopWFI : uopERET;
            uop.fu_code = FU_CSR; uop.ctrl_csr_cmd = CSR_I;
            uop.lrs1_rtype = uop.lrs2_rtype = RT_X;
          }
          uop.is_unique = uop.flush_on_commit = legal;
          break;
        case 0x2f: {
          constexpr int commands[]{8,4,6,7,9,-1,-1,-1,10,-1,-1,-1,11,-1,-1,-1,12,-1,-1,-1,13,-1,-1,-1,14,-1,-1,-1,15,-1,-1,-1};
          const int cmd = commands[inst >> 27];
          legal = (funct3 == 2 || funct3 == 3) && cmd >= 0 && (cmd != M_XLR || uop.lrs2 == 0);
          if (!legal) break;
          uop.mem_cmd = cmd; uop.is_amo = cmd != M_XLR;
          uop.uses_ldq = !uop.is_amo; uop.uses_stq = uop.is_amo;
          uop.uopc = uop.is_amo ? uopAMO_AG : uopLD;
          uop.fu_code = FU_MEM; uop.iq_type = IQT_MEM; uop.dst_rtype = RT_FIX;
          uop.lrs2_rtype = uop.is_amo ? RT_FIX : RT_X;
          uop.is_unique = uop.flush_on_commit = true;
          break;
        }
        case 0x43: case 0x47: case 0x4b: case 0x4f: case 0x53: {
          if (fmt > 1) break;
          unsigned op = 0, fu = FU_FPU, src1 = RT_FLT, src2 = RT_FLT, dst = RT_FLT;
          if (opcode != 0x53) {
            constexpr unsigned ops[][2]{{uopFMADD_S,uopFMADD_D},{uopFMSUB_S,uopFMSUB_D},
              {uopFNMSUB_S,uopFNMSUB_D},{uopFNMADD_S,uopFNMADD_D}};
            op = ops[(opcode - 0x43) >> 2][fmt]; uop.frs3_en = true;
          } else {
            switch (funct7 >> 2) {
              case 0: op = fmt ? uopFADD_D : uopFADD_S; break;
              case 1: op = fmt ? uopFSUB_D : uopFSUB_S; break;
              case 2: op = fmt ? uopFMUL_D : uopFMUL_S; break;
              case 3: op = fmt ? uopFDIV_D : uopFDIV_S; fu = FU_FDV; break;
              case 4: if (funct3 <= 2) op = fmt ? uopFSGNJ_D : uopFSGNJ_S; break;
              case 5: if (funct3 <= 1) op = fmt ? uopFMINMAX_D : uopFMINMAX_S; break;
              case 8: if (uop.lrs2 == (fmt ^ 1)) op = fmt ? uopFCVT_D_S : uopFCVT_S_D;
                      src2 = RT_X; break;
              case 11: if (uop.lrs2 == 0) op = fmt ? uopFSQRT_D : uopFSQRT_S;
                       src2 = RT_X; fu = FU_FDV; break;
              case 20: if (funct3 <= 2) op = fmt ? uopCMPR_D : uopCMPR_S;
                       fu = FU_F2I; dst = RT_FIX; break;
              case 24: if (uop.lrs2 <= 3) op = fmt ? uopFCVT_X_D : uopFCVT_X_S;
                       fu = FU_F2I; dst = RT_FIX; src2 = RT_X; break;
              case 26: if (uop.lrs2 <= 3) op = fmt ? uopFCVT_D_X : uopFCVT_S_X;
                       fu = FU_I2F; src1 = RT_FIX; src2 = RT_X; break;
              case 28: if (uop.lrs2 == 0 && funct3 <= 1) op = funct3 ? (fmt ? uopFCLASS_D : uopFCLASS_S) :
                         (fmt ? uopFMV_X_D : uopFMV_X_W);
                       fu = FU_F2I; dst = RT_FIX; src2 = RT_X; break;
              case 30: if (uop.lrs2 == 0 && funct3 == 0) op = fmt ? uopFMV_D_X : uopFMV_W_X;
                       fu = FU_I2F; src1 = RT_FIX; src2 = RT_X; break;
            }
          }
          legal = op != 0;
          if (!legal) break;
          uop.uopc = op; uop.fu_code = fu; uop.iq_type = fu == FU_I2F ? IQT_INT : IQT_FP;
          uop.fp_val = true; uop.fp_single = !fmt;
          uop.dst_rtype = dst; uop.lrs1_rtype = src1; uop.lrs2_rtype = src2;
          break;
        }
      }
      uop.ldst_val = uop.dst_rtype != RT_X && (uop.dst_rtype != RT_FIX || uop.ldst != 0);
      const auto imm_low = imm_sel == IS_B || imm_sel == IS_S ? uop.ldst : uop.lrs2;
      uop.imm_packed = (funct7 << 13) | (imm_low << 8) | ((inst >> 12) & 255);
      uop.mem_size = uop.mem_cmd == M_SFENCE ? (uop.lrs2 != 0 ? 2 : 0) | (uop.lrs1 != 0) : funct3 & 3;
      uop.mem_signed = !chisel::bit(funct3, 2);
      const bool irq = interrupt && !uop.is_sfb;
      uop.exception = !legal || irq || uop.bp_debug_if || uop.bp_xcpt_if || uop.xcpt_pf_if || uop.xcpt_ae_if;
      uop.exc_cause = irq ? interrupt_cause : uop.bp_debug_if ? 14 : uop.bp_xcpt_if ? 3 :
        uop.xcpt_pf_if ? 12 : uop.xcpt_ae_if ? 1 : 2;
    }
    LLMCPP_HELPER void csr_decode(boom::MicroOp& uop, bool fp_illegal, bool read_illegal,
                                 bool write_illegal, bool system_illegal, bool write_flush) {
      const bool csr_en = uop.ctrl_csr_cmd >= CSR_W;
      const bool csr_ren = uop.ctrl_csr_cmd >= CSR_S && uop.lrs1 == 0;
      uop.exception |= (uop.fp_val && fp_illegal) || (csr_en && (read_illegal || (!csr_ren && write_illegal))) ||
        ((uop.uopc == boom::uopSFENCE || uop.ctrl_csr_cmd == CSR_I) && system_illegal);
      uop.flush_on_commit |= csr_en && !csr_ren && write_flush;
    }

    // func-unit-decode.scala:55 RegisterReadDecode control tables.
    struct ReadCtrl { uint8_t br, op1, op2, imm, fcn, dw, csr; };
    static constexpr ReadCtrl kDefaultReadCtrl{0, 0, boom::OP2_IMM, 0, 0, 1, CSR_N};
    LLMCPP_HELPER ReadCtrl read_control(unsigned lane, unsigned uopc) {
      using namespace boom;
      const bool mem = lane == 0, jmp = lane == Q::kMemIssueWidth;
      const uint8_t branch_op2 = jmp || mem ? OP2_RS2 : OP2_ZERO;
      switch (uopc) {
        case uopLUI: return {BR_N, OP1_ZERO, OP2_IMM, IS_U, 0, 1, CSR_N};
        case uopADDI: return {BR_N, OP1_RS1, OP2_IMM, IS_I, 0, 1, CSR_N};
        case uopANDI: return {BR_N, OP1_RS1, OP2_IMM, IS_I, 7, 1, CSR_N};
        case uopORI: return {BR_N, OP1_RS1, OP2_IMM, IS_I, 6, 1, CSR_N};
        case uopXORI: return {BR_N, OP1_RS1, OP2_IMM, IS_I, 4, 1, CSR_N};
        case uopSLTI: return {BR_N, OP1_RS1, OP2_IMM, IS_I, 12, 1, CSR_N};
        case uopSLTIU: return {BR_N, OP1_RS1, OP2_IMM, IS_I, 14, 1, CSR_N};
        case uopSLLI: return {BR_N, OP1_RS1, OP2_IMM, IS_I, 1, 1, CSR_N};
        case uopSRAI: return {BR_N, OP1_RS1, OP2_IMM, IS_I, 11, 1, CSR_N};
        case uopSRLI: return {BR_N, OP1_RS1, OP2_IMM, IS_I, 5, 1, CSR_N};
        case uopADDIW: return {BR_N, OP1_RS1, OP2_IMM, IS_I, 0, 0, CSR_N};
        case uopSLLIW: return {BR_N, OP1_RS1, OP2_IMM, IS_I, 1, 0, CSR_N};
        case uopSRAIW: return {BR_N, OP1_RS1, OP2_IMM, IS_I, 11, 0, CSR_N};
        case uopSRLIW: return {BR_N, OP1_RS1, OP2_IMM, IS_I, 5, 0, CSR_N};
        case uopADD: return {BR_N, OP1_RS1, OP2_RS2, 0, 0, 1, CSR_N};
        case uopSLL: return {BR_N, OP1_RS1, OP2_RS2, 0, 1, 1, CSR_N};
        case uopSUB: return {BR_N, OP1_RS1, OP2_RS2, 0, 10, 1, CSR_N};
        case uopSLT: return {BR_N, OP1_RS1, OP2_RS2, 0, 12, 1, CSR_N};
        case uopSLTU: return {BR_N, OP1_RS1, OP2_RS2, 0, 14, 1, CSR_N};
        case uopAND: return {BR_N, OP1_RS1, OP2_RS2, 0, 7, 1, CSR_N};
        case uopOR: return {BR_N, OP1_RS1, OP2_RS2, 0, 6, 1, CSR_N};
        case uopXOR: return {BR_N, OP1_RS1, OP2_RS2, 0, 4, 1, CSR_N};
        case uopSRA: return {BR_N, OP1_RS1, OP2_RS2, 0, 11, 1, CSR_N};
        case uopSRL: return {BR_N, OP1_RS1, OP2_RS2, 0, 5, 1, CSR_N};
        case uopADDW: return {BR_N, OP1_RS1, OP2_RS2, 0, 0, 0, CSR_N};
        case uopSUBW: return {BR_N, OP1_RS1, OP2_RS2, 0, 10, 0, CSR_N};
        case uopSLLW: return {BR_N, OP1_RS1, OP2_RS2, 0, 1, 0, CSR_N};
        case uopSRAW: return {BR_N, OP1_RS1, OP2_RS2, 0, 11, 0, CSR_N};
        case uopSRLW: return {BR_N, OP1_RS1, OP2_RS2, 0, 5, 0, CSR_N};
        case uopBEQ: return {BR_EQ, 0, branch_op2, IS_B, 10, 1, CSR_N};
        case uopBNE: return {BR_NE, 0, branch_op2, IS_B, 10, 1, CSR_N};
        case uopBGE: return {BR_GE, 0, branch_op2, IS_B, 12, 1, CSR_N};
        case uopBGEU: return {BR_GEU, 0, branch_op2, IS_B, 14, 1, CSR_N};
        case uopBLT: return {BR_LT, 0, branch_op2, IS_B, 12, 1, CSR_N};
        case uopBLTU: return {BR_LTU, 0, branch_op2, IS_B, 14, 1, CSR_N};
        case uopJAL: return jmp ? ReadCtrl{BR_J, OP1_PC, OP2_NEXT, IS_J, 0, 1, CSR_N} : kDefaultReadCtrl;
        case uopJALR: return jmp ? ReadCtrl{BR_JR, OP1_PC, OP2_NEXT, IS_I, 0, 1, CSR_N} : kDefaultReadCtrl;
        case uopAUIPC: return jmp ? ReadCtrl{BR_N, OP1_PC, OP2_IMM, IS_U, 0, 1, CSR_N} : kDefaultReadCtrl;
        case uopLD: return mem ? ReadCtrl{BR_N, OP1_RS1, OP2_IMM, IS_I, 0, 1, CSR_N} : kDefaultReadCtrl;
        case uopSTA: return mem ? ReadCtrl{BR_N, OP1_RS1, OP2_IMM, IS_S, 0, 1, CSR_N} : kDefaultReadCtrl;
        case uopSTD: return mem ? ReadCtrl{BR_N, OP1_RS1, OP2_RS2, IS_S, 31, 1, CSR_N} : kDefaultReadCtrl;
        case uopSFENCE: return mem ? ReadCtrl{BR_N, OP1_RS1, OP2_RS2, 0, 0, 1, CSR_N} : kDefaultReadCtrl;
        case uopAMO_AG: return mem ? ReadCtrl{BR_N, OP1_RS1, OP2_ZERO, 0, 0, 1, CSR_N} : kDefaultReadCtrl;
        case uopMUL: return !mem ? ReadCtrl{BR_N, OP1_RS1, OP2_RS2, 0, 0, 1, CSR_N} : kDefaultReadCtrl;
        case uopMULH: return !mem ? ReadCtrl{BR_N, OP1_RS1, OP2_RS2, 0, 1, 1, CSR_N} : kDefaultReadCtrl;
        case uopMULHU: return !mem ? ReadCtrl{BR_N, OP1_RS1, OP2_RS2, 0, 3, 1, CSR_N} : kDefaultReadCtrl;
        case uopMULHSU: return !mem ? ReadCtrl{BR_N, OP1_RS1, OP2_RS2, 0, 2, 1, CSR_N} : kDefaultReadCtrl;
        case uopMULW: return !mem ? ReadCtrl{BR_N, OP1_RS1, OP2_RS2, 0, 0, 0, CSR_N} : kDefaultReadCtrl;
        case uopDIV: return !mem ? ReadCtrl{BR_N, OP1_RS1, OP2_RS2, 0, 4, 1, CSR_N} : kDefaultReadCtrl;
        case uopDIVU: return !mem ? ReadCtrl{BR_N, OP1_RS1, OP2_RS2, 0, 5, 1, CSR_N} : kDefaultReadCtrl;
        case uopREM: return !mem ? ReadCtrl{BR_N, OP1_RS1, OP2_RS2, 0, 6, 1, CSR_N} : kDefaultReadCtrl;
        case uopREMU: return !mem ? ReadCtrl{BR_N, OP1_RS1, OP2_RS2, 0, 7, 1, CSR_N} : kDefaultReadCtrl;
        case uopDIVW: return !mem ? ReadCtrl{BR_N, OP1_RS1, OP2_RS2, 0, 4, 0, CSR_N} : kDefaultReadCtrl;
        case uopDIVUW: return !mem ? ReadCtrl{BR_N, OP1_RS1, OP2_RS2, 0, 5, 0, CSR_N} : kDefaultReadCtrl;
        case uopREMW: return !mem ? ReadCtrl{BR_N, OP1_RS1, OP2_RS2, 0, 6, 0, CSR_N} : kDefaultReadCtrl;
        case uopREMUW: return !mem ? ReadCtrl{BR_N, OP1_RS1, OP2_RS2, 0, 7, 0, CSR_N} : kDefaultReadCtrl;
        case uopCSRRW: return !mem && !jmp ? ReadCtrl{BR_N, OP1_RS1, OP2_ZERO, IS_I, 0, 1, CSR_W} : kDefaultReadCtrl;
        case uopCSRRS: return !mem && !jmp ? ReadCtrl{BR_N, OP1_RS1, OP2_ZERO, IS_I, 0, 1, CSR_S} : kDefaultReadCtrl;
        case uopCSRRC: return !mem && !jmp ? ReadCtrl{BR_N, OP1_RS1, OP2_ZERO, IS_I, 0, 1, CSR_C} : kDefaultReadCtrl;
        case uopCSRRWI: return !mem && !jmp ? ReadCtrl{BR_N, OP1_ZERO, OP2_IMMC, IS_I, 0, 1, CSR_W} : kDefaultReadCtrl;
        case uopCSRRSI: return !mem && !jmp ? ReadCtrl{BR_N, OP1_ZERO, OP2_IMMC, IS_I, 0, 1, CSR_S} : kDefaultReadCtrl;
        case uopCSRRCI: return !mem && !jmp ? ReadCtrl{BR_N, OP1_ZERO, OP2_IMMC, IS_I, 0, 1, CSR_C} : kDefaultReadCtrl;
        case uopWFI: return !mem && !jmp ? ReadCtrl{BR_N, OP1_ZERO, OP2_IMMC, IS_I, 0, 1, CSR_I} : kDefaultReadCtrl;
        case uopERET: return !mem && !jmp ? ReadCtrl{BR_N, OP1_ZERO, OP2_IMMC, IS_I, 0, 1, CSR_I} : kDefaultReadCtrl;
        case uopFMV_W_X: return jmp ? ReadCtrl{BR_N, 0, 0, 0, 0, 1, CSR_N} : kDefaultReadCtrl;
        case uopFMV_D_X: return jmp ? ReadCtrl{BR_N, 0, 0, 0, 0, 1, CSR_N} : kDefaultReadCtrl;
        case uopFCVT_S_X: return jmp ? ReadCtrl{BR_N, 0, 0, 0, 0, 1, CSR_N} : kDefaultReadCtrl;
        case uopFCVT_D_X: return jmp ? ReadCtrl{BR_N, 0, 0, 0, 0, 1, CSR_N} : kDefaultReadCtrl;
        default: return kDefaultReadCtrl;
      }
    }
    LLMCPP_HELPER void register_read_decode(unsigned lane, boom::MicroOp& uop) {
      using namespace boom;
      const auto c = read_control(lane, uop.uopc);
      uop.ctrl_br_type = c.br;
      uop.ctrl_op1_sel = c.op1;
      uop.ctrl_op2_sel = c.op2;
      uop.ctrl_imm_sel = c.imm;
      if (lane == Q::kMemIssueWidth && uop.uopc >= uopSUB && uop.uopc <= uopSRL)
        uop.ctrl_imm_sel = IS_B;
      uop.ctrl_op_fcn = c.fcn;
      if (lane == Q::kMemIssueWidth && (uop.uopc == uopFMV_W_X || uop.uopc == uopFMV_D_X ||
          uop.uopc == uopFCVT_S_X || uop.uopc == uopFCVT_D_X)) uop.ctrl_op_fcn = 31;
      uop.ctrl_fcn_dw = c.dw;
      uop.ctrl_is_load = uop.uopc == uopLD;
      uop.ctrl_is_sta = uop.uopc == uopSTA || uop.uopc == uopAMO_AG;
      uop.ctrl_is_std = uop.uopc == uopSTD || (uop.ctrl_is_sta && uop.lrs2_rtype == RT_FIX);
      if (uop.uopc == uopAMO_AG || (uop.ctrl_is_load && uop.mem_cmd == M_XLR)) uop.imm_packed = 0;
      uop.ctrl_csr_cmd = c.csr >= CSR_S && !uop.prs1 ? CSR_R : c.csr;
    }
    // register-read.scala:98 Register file reads and execute bypass priority.
    struct Bypass { uint64_t data; uint8_t pdst; bool valid; };
    LLMCPP_HELPER uint64_t read_operand(const Q& q, const Tmp& t, const Bypass (&bypasses)[boom_cfg::kImulLatency + 1],
                                       unsigned addr, unsigned rtype) {
      if (!addr) return 0;
      if (rtype == boom::RT_FIX) {
        for (const auto& bypass : bypasses)
          if (bypass.valid && bypass.pdst == addr) return bypass.data;
      }
      uint64_t data = 0;
      bool matched = false;
      for (const auto& wp : t.write_ports) {
        if (wp.valid && wp.addr == addr) { data |= wp.data; matched = true; }
      }
      return matched ? data : addr < boom_cfg::kNumIntPhysRegisters ? q.regfile[addr] : 0;
    }
    LLMCPP_HELPER void load_dispatch_lane1_early(const In_0& in, boom::MicroOp& uop) {
      uop.bp_debug_if = in.rename_stage__io_ren2_uops_1_bp_debug_if;
      uop.bp_xcpt_if = in.rename_stage__io_ren2_uops_1_bp_xcpt_if;
      uop.br_mask = in.rename_stage__io_ren2_uops_1_br_mask;
      uop.br_tag = in.rename_stage__io_ren2_uops_1_br_tag;
      uop.bypassable = in.rename_stage__io_ren2_uops_1_bypassable;
      uop.csr_addr = in.rename_stage__io_ren2_uops_1_csr_addr;
      uop.ctrl_br_type = in.rename_stage__io_ren2_uops_1_ctrl_br_type;
      uop.ctrl_csr_cmd = in.rename_stage__io_ren2_uops_1_ctrl_csr_cmd;
      uop.ctrl_fcn_dw = in.rename_stage__io_ren2_uops_1_ctrl_fcn_dw;
      uop.ctrl_imm_sel = in.rename_stage__io_ren2_uops_1_ctrl_imm_sel;
      uop.ctrl_is_load = in.rename_stage__io_ren2_uops_1_ctrl_is_load;
      uop.ctrl_is_sta = in.rename_stage__io_ren2_uops_1_ctrl_is_sta;
      uop.ctrl_is_std = in.rename_stage__io_ren2_uops_1_ctrl_is_std;
      uop.ctrl_op1_sel = in.rename_stage__io_ren2_uops_1_ctrl_op1_sel;
      uop.ctrl_op2_sel = in.rename_stage__io_ren2_uops_1_ctrl_op2_sel;
      uop.ctrl_op_fcn = in.rename_stage__io_ren2_uops_1_ctrl_op_fcn;
      uop.debug_fsrc = in.rename_stage__io_ren2_uops_1_debug_fsrc;
      uop.debug_inst = in.rename_stage__io_ren2_uops_1_debug_inst;
      uop.debug_pc = in.rename_stage__io_ren2_uops_1_debug_pc;
      uop.debug_tsrc = in.rename_stage__io_ren2_uops_1_debug_tsrc;
      uop.dst_rtype = in.rename_stage__io_ren2_uops_1_dst_rtype;
      uop.edge_inst = in.rename_stage__io_ren2_uops_1_edge_inst;
      uop.exc_cause = in.rename_stage__io_ren2_uops_1_exc_cause;
      uop.exception = in.rename_stage__io_ren2_uops_1_exception;
      uop.flush_on_commit = in.rename_stage__io_ren2_uops_1_flush_on_commit;
      uop.fp_single = in.rename_stage__io_ren2_uops_1_fp_single;
      uop.fp_val = in.rename_stage__io_ren2_uops_1_fp_val;
      uop.frs3_en = in.rename_stage__io_ren2_uops_1_frs3_en;
      uop.ftq_idx = in.rename_stage__io_ren2_uops_1_ftq_idx;
      uop.fu_code = in.rename_stage__io_ren2_uops_1_fu_code;
      uop.imm_packed = in.rename_stage__io_ren2_uops_1_imm_packed;
      uop.inst = in.rename_stage__io_ren2_uops_1_inst;
      uop.iq_type = in.rename_stage__io_ren2_uops_1_iq_type;
      uop.is_amo = in.rename_stage__io_ren2_uops_1_is_amo;
      uop.is_br = in.rename_stage__io_ren2_uops_1_is_br;
      uop.is_fence = in.rename_stage__io_ren2_uops_1_is_fence;
      uop.is_fencei = in.rename_stage__io_ren2_uops_1_is_fencei;
      uop.is_jal = in.rename_stage__io_ren2_uops_1_is_jal;
      uop.is_jalr = in.rename_stage__io_ren2_uops_1_is_jalr;
      uop.is_rvc = in.rename_stage__io_ren2_uops_1_is_rvc;
      uop.is_sfb = in.rename_stage__io_ren2_uops_1_is_sfb;
      uop.is_sys_pc2epc = in.rename_stage__io_ren2_uops_1_is_sys_pc2epc;
      uop.is_unique = in.rename_stage__io_ren2_uops_1_is_unique;
      uop.iw_p1_poisoned = in.rename_stage__io_ren2_uops_1_iw_p1_poisoned;
      uop.iw_p2_poisoned = in.rename_stage__io_ren2_uops_1_iw_p2_poisoned;
      uop.iw_state = in.rename_stage__io_ren2_uops_1_iw_state;
      uop.ldst = in.rename_stage__io_ren2_uops_1_ldst;
      uop.ldst_is_rs1 = in.rename_stage__io_ren2_uops_1_ldst_is_rs1;
      uop.ldst_val = in.rename_stage__io_ren2_uops_1_ldst_val;
      uop.lrs1 = in.rename_stage__io_ren2_uops_1_lrs1;
      uop.lrs1_rtype = in.rename_stage__io_ren2_uops_1_lrs1_rtype;
      uop.lrs2 = in.rename_stage__io_ren2_uops_1_lrs2;
      uop.lrs2_rtype = in.rename_stage__io_ren2_uops_1_lrs2_rtype;
      uop.lrs3 = in.rename_stage__io_ren2_uops_1_lrs3;
      uop.mem_cmd = in.rename_stage__io_ren2_uops_1_mem_cmd;
      uop.mem_signed = in.rename_stage__io_ren2_uops_1_mem_signed;
      uop.mem_size = in.rename_stage__io_ren2_uops_1_mem_size;
      uop.pc_lob = in.rename_stage__io_ren2_uops_1_pc_lob;
      uop.pdst = in.rename_stage__io_ren2_uops_1_pdst;
      uop.rxq_idx = in.rename_stage__io_ren2_uops_1_rxq_idx;
      uop.taken = in.rename_stage__io_ren2_uops_1_taken;
      uop.uopc = in.rename_stage__io_ren2_uops_1_uopc;
      uop.uses_ldq = in.rename_stage__io_ren2_uops_1_uses_ldq;
      uop.uses_stq = in.rename_stage__io_ren2_uops_1_uses_stq;
      uop.xcpt_ae_if = in.rename_stage__io_ren2_uops_1_xcpt_ae_if;
      uop.xcpt_ma_if = in.rename_stage__io_ren2_uops_1_xcpt_ma_if;
      uop.xcpt_pf_if = in.rename_stage__io_ren2_uops_1_xcpt_pf_if;
    }
    // core.scala:215 Hardware performance event sets and counter selection.
    LLMCPP_HELPER uint8_t perf_events(const In& in, const Q& q) {
      const unsigned memory = in.io_ifu_perf_acquire | (in.io_lsu_perf_acquire << 1) |
        (in.io_lsu_perf_release << 2) | (in.io_ifu_perf_tlbMiss << 3) |
        (in.io_lsu_perf_tlbMiss << 4) | (in.io_ptw_perf_l2miss << 5);
      const unsigned control = (q.b2.mispredict << 1) |
        ((q.b2.mispredict && q.b2.cfi_type == boom::CFI_JALR) << 2) | (in.rob__io_flush_valid << 3);
      const uint64_t selectors[boom_cfg::kNPerfCounters]{in.csr__io_counters_0_eventSel,
        in.csr__io_counters_1_eventSel, in.csr__io_counters_2_eventSel, in.csr__io_counters_3_eventSel,
        in.csr__io_counters_4_eventSel, in.csr__io_counters_5_eventSel};
      unsigned inc = 0;
      for (unsigned slot = 0; slot < boom_cfg::kNPerfCounters; ++slot) {
        const auto select = selectors[slot];
        const auto set = select & 3;
        const unsigned hits = set == 0 ? in.rob__io_com_xcpt_valid : set == 1 ? control : memory;
        if ((select >> 8) & hits) inc |= chisel::onehot(slot);
      }
      return inc;
    }
    LLMCPP_HELPER void register_read_next(const In& in, const Q& q, const Tmp& t, D& d) {
      using namespace boom;
      const uint64_t data0 = in.alu_exe_unit__io_bypass_0_bits_data;
      const uint64_t data1 = in.alu_exe_unit__io_bypass_1_bits_data;
      const uint64_t data2 = in.alu_exe_unit__io_bypass_2_bits_data;
      const uint64_t data3 = in.alu_exe_unit_1__io_bypass_0_bits_data;
      const Bypass bypasses[boom_cfg::kImulLatency + 1]{
        {data0, in.alu_exe_unit__io_bypass_0_bits_uop_pdst,
          in.alu_exe_unit__io_bypass_0_valid && in.alu_exe_unit__io_bypass_0_bits_uop_dst_rtype == RT_FIX},
        {data1, in.alu_exe_unit__io_bypass_1_bits_uop_pdst,
          in.alu_exe_unit__io_bypass_1_valid && in.alu_exe_unit__io_bypass_1_bits_uop_dst_rtype == RT_FIX},
        {data2, in.alu_exe_unit__io_bypass_2_bits_uop_pdst,
          in.alu_exe_unit__io_bypass_2_valid && in.alu_exe_unit__io_bypass_2_bits_uop_dst_rtype == RT_FIX},
        {data3, in.alu_exe_unit_1__io_bypass_0_bits_uop_pdst,
          in.alu_exe_unit_1__io_bypass_0_valid && in.alu_exe_unit_1__io_bypass_0_bits_uop_dst_rtype == RT_FIX}};
      d.exe_valids = 0;
      for (unsigned lane = 0; lane < Q::kIssueWidth; ++lane) {
        const auto& rrd = q.rrd_uops[lane];
        const bool kill = q.flush || (rrd.br_mask & t.mispredict_mask);
        auto& req = d.exe_reqs.at(lane);
        if (kill) { req.uop = {}; req.uop.dst_rtype = RT_X; }
        else req.uop = rrd;
        req.uop.br_mask = rrd.br_mask & ~t.resolve_mask;
        req.rs1_data = read_operand(q, t, bypasses, rrd.prs1, rrd.lrs1_rtype);
        req.rs2_data = read_operand(q, t, bypasses, rrd.prs2, rrd.lrs2_rtype);
        if (!in.reset && !kill && chisel::bit(q.rrd_valids, lane)) d.exe_valids |= chisel::onehot(lane);
      }
      d.rrd_valids = 0;
      auto issue = [&](unsigned lane, bool valid, auto load_uop) {
        auto& uop = d.rrd_uops.at(lane);
        load_uop(uop);
        if (valid && !(uop.br_mask & t.mispredict_mask) &&
            !(in.io_lsu_ld_miss && (uop.iw_p1_poisoned || uop.iw_p2_poisoned))) d.rrd_valids |= chisel::onehot(lane);
        uop.br_mask &= ~t.resolve_mask;
        register_read_decode(lane, uop);
      };
      issue(0, in.mem_issue_unit__io_iss_valids_0, [&](auto& uop) {
        BoomCore_glue_io::load_mem_issue_unit__io_iss_uops_0(in, uop);
      });
      issue(Q::kMemIssueWidth, in.int_issue_unit__io_iss_valids_0, [&](auto& uop) {
        BoomCore_glue_io::load_int_issue_unit__io_iss_uops_0(in, uop);
      });
      issue(Q::kMemIssueWidth + 1, in.int_issue_unit__io_iss_valids_1, [&](auto& uop) {
        BoomCore_glue_io::load_int_issue_unit__io_iss_uops_1(in, uop);
      });
      for (const auto& wp : t.write_ports)
        if (wp.valid && wp.addr < boom_cfg::kNumIntPhysRegisters) d.regfile.at(wp.addr) = wp.data;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 256 outputs:
    //   FpPipeline__io_brupdate_b1_mispredict_mask FpPipeline__io_brupdate_b1_resolve_mask
    //   FpPipeline__io_flush_pipeline alu_exe_unit__io_brupdate_b1_mispredict_mask
    //   alu_exe_unit__io_brupdate_b1_resolve_mask alu_exe_unit__io_req_bits_kill alu_exe_unit__io_req_bits_rs1_data
    //   alu_exe_unit__io_req_bits_rs2_data alu_exe_unit__io_req_bits_uop_bp_debug_if
    //   alu_exe_unit__io_req_bits_uop_bp_xcpt_if alu_exe_unit__io_req_bits_uop_br_mask
    //   alu_exe_unit__io_req_bits_uop_br_tag alu_exe_unit__io_req_bits_uop_bypassable
    //   alu_exe_unit__io_req_bits_uop_csr_addr alu_exe_unit__io_req_bits_uop_ctrl_br_type
    //   alu_exe_unit__io_req_bits_uop_ctrl_csr_cmd alu_exe_unit__io_req_bits_uop_ctrl_fcn_dw
    //   alu_exe_unit__io_req_bits_uop_ctrl_imm_sel alu_exe_unit__io_req_bits_uop_ctrl_is_load
    //   alu_exe_unit__io_req_bits_uop_ctrl_is_sta alu_exe_unit__io_req_bits_uop_ctrl_is_std
    //   alu_exe_unit__io_req_bits_uop_ctrl_op1_sel alu_exe_unit__io_req_bits_uop_ctrl_op2_sel
    //   alu_exe_unit__io_req_bits_uop_ctrl_op_fcn alu_exe_unit__io_req_bits_uop_debug_fsrc
    //   alu_exe_unit__io_req_bits_uop_debug_inst alu_exe_unit__io_req_bits_uop_debug_pc
    //   alu_exe_unit__io_req_bits_uop_debug_tsrc alu_exe_unit__io_req_bits_uop_dst_rtype
    //   alu_exe_unit__io_req_bits_uop_edge_inst alu_exe_unit__io_req_bits_uop_exc_cause
    //   alu_exe_unit__io_req_bits_uop_exception alu_exe_unit__io_req_bits_uop_flush_on_commit
    //   alu_exe_unit__io_req_bits_uop_fp_single alu_exe_unit__io_req_bits_uop_fp_val
    //   alu_exe_unit__io_req_bits_uop_frs3_en alu_exe_unit__io_req_bits_uop_ftq_idx
    //   alu_exe_unit__io_req_bits_uop_fu_code alu_exe_unit__io_req_bits_uop_imm_packed
    //   alu_exe_unit__io_req_bits_uop_inst alu_exe_unit__io_req_bits_uop_iq_type
    //   alu_exe_unit__io_req_bits_uop_is_amo alu_exe_unit__io_req_bits_uop_is_br
    //   alu_exe_unit__io_req_bits_uop_is_fence alu_exe_unit__io_req_bits_uop_is_fencei
    //   alu_exe_unit__io_req_bits_uop_is_jal alu_exe_unit__io_req_bits_uop_is_jalr
    //   alu_exe_unit__io_req_bits_uop_is_rvc alu_exe_unit__io_req_bits_uop_is_sfb
    //   alu_exe_unit__io_req_bits_uop_is_sys_pc2epc alu_exe_unit__io_req_bits_uop_is_unique
    //   alu_exe_unit__io_req_bits_uop_iw_state alu_exe_unit__io_req_bits_uop_ldq_idx
    //   alu_exe_unit__io_req_bits_uop_ldst alu_exe_unit__io_req_bits_uop_ldst_is_rs1
    //   alu_exe_unit__io_req_bits_uop_ldst_val alu_exe_unit__io_req_bits_uop_lrs1
    //   alu_exe_unit__io_req_bits_uop_lrs1_rtype alu_exe_unit__io_req_bits_uop_lrs2
    //   alu_exe_unit__io_req_bits_uop_lrs2_rtype alu_exe_unit__io_req_bits_uop_lrs3
    //   alu_exe_unit__io_req_bits_uop_mem_cmd alu_exe_unit__io_req_bits_uop_mem_signed
    //   alu_exe_unit__io_req_bits_uop_mem_size alu_exe_unit__io_req_bits_uop_pc_lob
    //   alu_exe_unit__io_req_bits_uop_pdst alu_exe_unit__io_req_bits_uop_ppred
    //   alu_exe_unit__io_req_bits_uop_ppred_busy alu_exe_unit__io_req_bits_uop_prs1
    //   alu_exe_unit__io_req_bits_uop_prs1_busy alu_exe_unit__io_req_bits_uop_prs2
    //   alu_exe_unit__io_req_bits_uop_prs2_busy alu_exe_unit__io_req_bits_uop_prs3
    //   alu_exe_unit__io_req_bits_uop_prs3_busy alu_exe_unit__io_req_bits_uop_rob_idx
    //   alu_exe_unit__io_req_bits_uop_rxq_idx alu_exe_unit__io_req_bits_uop_stale_pdst
    //   alu_exe_unit__io_req_bits_uop_stq_idx alu_exe_unit__io_req_bits_uop_taken alu_exe_unit__io_req_bits_uop_uopc
    //   alu_exe_unit__io_req_bits_uop_uses_ldq alu_exe_unit__io_req_bits_uop_uses_stq
    //   alu_exe_unit__io_req_bits_uop_xcpt_ae_if alu_exe_unit__io_req_bits_uop_xcpt_ma_if
    //   alu_exe_unit__io_req_bits_uop_xcpt_pf_if alu_exe_unit__io_req_valid
    //   alu_exe_unit_1__io_brupdate_b1_mispredict_mask alu_exe_unit_1__io_brupdate_b1_resolve_mask
    //   alu_exe_unit_1__io_req_bits_kill alu_exe_unit_1__io_req_bits_rs1_data alu_exe_unit_1__io_req_bits_rs2_data
    //   alu_exe_unit_1__io_req_bits_uop_br_mask alu_exe_unit_1__io_req_bits_uop_br_tag
    //   alu_exe_unit_1__io_req_bits_uop_bypassable alu_exe_unit_1__io_req_bits_uop_ctrl_br_type
    //   alu_exe_unit_1__io_req_bits_uop_ctrl_csr_cmd alu_exe_unit_1__io_req_bits_uop_ctrl_fcn_dw
    //   alu_exe_unit_1__io_req_bits_uop_ctrl_imm_sel alu_exe_unit_1__io_req_bits_uop_ctrl_op1_sel
    //   alu_exe_unit_1__io_req_bits_uop_ctrl_op2_sel alu_exe_unit_1__io_req_bits_uop_ctrl_op_fcn
    //   alu_exe_unit_1__io_req_bits_uop_dst_rtype alu_exe_unit_1__io_req_bits_uop_edge_inst
    //   alu_exe_unit_1__io_req_bits_uop_ftq_idx alu_exe_unit_1__io_req_bits_uop_fu_code
    //   alu_exe_unit_1__io_req_bits_uop_imm_packed alu_exe_unit_1__io_req_bits_uop_is_amo
    //   alu_exe_unit_1__io_req_bits_uop_is_br alu_exe_unit_1__io_req_bits_uop_is_jal
    //   alu_exe_unit_1__io_req_bits_uop_is_jalr alu_exe_unit_1__io_req_bits_uop_is_rvc
    //   alu_exe_unit_1__io_req_bits_uop_is_sfb alu_exe_unit_1__io_req_bits_uop_ldq_idx
    //   alu_exe_unit_1__io_req_bits_uop_pc_lob alu_exe_unit_1__io_req_bits_uop_pdst
    //   alu_exe_unit_1__io_req_bits_uop_prs1 alu_exe_unit_1__io_req_bits_uop_rob_idx
    //   alu_exe_unit_1__io_req_bits_uop_stq_idx alu_exe_unit_1__io_req_bits_uop_taken
    //   alu_exe_unit_1__io_req_bits_uop_uopc alu_exe_unit_1__io_req_bits_uop_uses_stq alu_exe_unit_1__io_req_valid
    //   csr__io_cause csr__io_counters_0_inc csr__io_counters_1_inc csr__io_counters_2_inc csr__io_counters_3_inc
    //   csr__io_counters_4_inc csr__io_counters_5_inc csr__io_exception csr__io_retire csr__io_tval
    //   fp_rename_stage__io_brupdate_b2_mispredict fp_rename_stage__io_brupdate_b2_uop_br_tag
    //   fp_rename_stage__io_dec_uops_0_br_tag int_issue_unit__io_brupdate_b1_mispredict_mask
    //   int_issue_unit__io_brupdate_b1_resolve_mask int_issue_unit__io_flush_pipeline io_ifu_brupdate_b2_mispredict
    //   io_ifu_brupdate_b2_taken io_ifu_brupdate_b2_uop_ftq_idx io_ifu_brupdate_b2_uop_pc_lob
    //   io_ifu_redirect_ftq_idx io_ifu_redirect_val io_ifu_sfence_bits_addr io_ifu_sfence_bits_rs1
    //   io_ifu_sfence_bits_rs2 io_ifu_sfence_valid io_lsu_brupdate_b1_mispredict_mask
    //   io_lsu_brupdate_b1_resolve_mask io_lsu_brupdate_b2_mispredict io_lsu_brupdate_b2_uop_ldq_idx
    //   io_lsu_brupdate_b2_uop_stq_idx io_lsu_exception io_lsu_exe_0_req_bits_addr io_lsu_exe_0_req_bits_data
    //   io_lsu_exe_0_req_bits_mxcpt_valid io_lsu_exe_0_req_bits_sfence_bits_addr
    //   io_lsu_exe_0_req_bits_sfence_bits_rs1 io_lsu_exe_0_req_bits_sfence_bits_rs2
    //   io_lsu_exe_0_req_bits_sfence_valid io_lsu_exe_0_req_bits_uop_bp_debug_if
    //   io_lsu_exe_0_req_bits_uop_bp_xcpt_if io_lsu_exe_0_req_bits_uop_br_mask io_lsu_exe_0_req_bits_uop_br_tag
    //   io_lsu_exe_0_req_bits_uop_bypassable io_lsu_exe_0_req_bits_uop_csr_addr
    //   io_lsu_exe_0_req_bits_uop_ctrl_br_type io_lsu_exe_0_req_bits_uop_ctrl_csr_cmd
    //   io_lsu_exe_0_req_bits_uop_ctrl_fcn_dw io_lsu_exe_0_req_bits_uop_ctrl_imm_sel
    //   io_lsu_exe_0_req_bits_uop_ctrl_is_load io_lsu_exe_0_req_bits_uop_ctrl_is_sta
    //   io_lsu_exe_0_req_bits_uop_ctrl_is_std io_lsu_exe_0_req_bits_uop_ctrl_op1_sel
    //   io_lsu_exe_0_req_bits_uop_ctrl_op2_sel io_lsu_exe_0_req_bits_uop_ctrl_op_fcn
    //   io_lsu_exe_0_req_bits_uop_debug_fsrc io_lsu_exe_0_req_bits_uop_debug_inst io_lsu_exe_0_req_bits_uop_debug_pc
    //   io_lsu_exe_0_req_bits_uop_debug_tsrc io_lsu_exe_0_req_bits_uop_dst_rtype io_lsu_exe_0_req_bits_uop_edge_inst
    //   io_lsu_exe_0_req_bits_uop_exc_cause io_lsu_exe_0_req_bits_uop_exception
    //   io_lsu_exe_0_req_bits_uop_flush_on_commit io_lsu_exe_0_req_bits_uop_fp_single
    //   io_lsu_exe_0_req_bits_uop_fp_val io_lsu_exe_0_req_bits_uop_frs3_en io_lsu_exe_0_req_bits_uop_ftq_idx
    //   io_lsu_exe_0_req_bits_uop_fu_code io_lsu_exe_0_req_bits_uop_imm_packed io_lsu_exe_0_req_bits_uop_inst
    //   io_lsu_exe_0_req_bits_uop_iq_type io_lsu_exe_0_req_bits_uop_is_amo io_lsu_exe_0_req_bits_uop_is_br
    //   io_lsu_exe_0_req_bits_uop_is_fence io_lsu_exe_0_req_bits_uop_is_fencei io_lsu_exe_0_req_bits_uop_is_jal
    //   io_lsu_exe_0_req_bits_uop_is_jalr io_lsu_exe_0_req_bits_uop_is_rvc io_lsu_exe_0_req_bits_uop_is_sfb
    //   io_lsu_exe_0_req_bits_uop_is_sys_pc2epc io_lsu_exe_0_req_bits_uop_is_unique
    //   io_lsu_exe_0_req_bits_uop_iw_state io_lsu_exe_0_req_bits_uop_ldq_idx io_lsu_exe_0_req_bits_uop_ldst
    //   io_lsu_exe_0_req_bits_uop_ldst_is_rs1 io_lsu_exe_0_req_bits_uop_ldst_val io_lsu_exe_0_req_bits_uop_lrs1
    //   io_lsu_exe_0_req_bits_uop_lrs1_rtype io_lsu_exe_0_req_bits_uop_lrs2 io_lsu_exe_0_req_bits_uop_lrs2_rtype
    //   io_lsu_exe_0_req_bits_uop_lrs3 io_lsu_exe_0_req_bits_uop_mem_cmd io_lsu_exe_0_req_bits_uop_mem_signed
    //   io_lsu_exe_0_req_bits_uop_mem_size io_lsu_exe_0_req_bits_uop_pc_lob io_lsu_exe_0_req_bits_uop_pdst
    //   io_lsu_exe_0_req_bits_uop_ppred io_lsu_exe_0_req_bits_uop_ppred_busy io_lsu_exe_0_req_bits_uop_prs1
    //   io_lsu_exe_0_req_bits_uop_prs1_busy io_lsu_exe_0_req_bits_uop_prs2 io_lsu_exe_0_req_bits_uop_prs2_busy
    //   io_lsu_exe_0_req_bits_uop_prs3 io_lsu_exe_0_req_bits_uop_prs3_busy io_lsu_exe_0_req_bits_uop_rob_idx
    //   io_lsu_exe_0_req_bits_uop_rxq_idx io_lsu_exe_0_req_bits_uop_stale_pdst io_lsu_exe_0_req_bits_uop_stq_idx
    //   io_lsu_exe_0_req_bits_uop_taken io_lsu_exe_0_req_bits_uop_uopc io_lsu_exe_0_req_bits_uop_uses_ldq
    //   io_lsu_exe_0_req_bits_uop_uses_stq io_lsu_exe_0_req_bits_uop_xcpt_ae_if io_lsu_exe_0_req_bits_uop_xcpt_ma_if
    //   io_lsu_exe_0_req_bits_uop_xcpt_pf_if io_lsu_exe_0_req_valid io_ptw_sfence_bits_addr io_ptw_sfence_bits_rs1
    //   io_ptw_sfence_bits_rs2 io_ptw_sfence_valid mem_issue_unit__io_brupdate_b1_mispredict_mask
    //   mem_issue_unit__io_brupdate_b1_resolve_mask mem_issue_unit__io_flush_pipeline mem_issue_unit__io_fu_types_0
    //   rename_stage__io_brupdate_b1_resolve_mask rename_stage__io_brupdate_b2_mispredict
    //   rename_stage__io_brupdate_b2_uop_br_tag rename_stage__io_dec_uops_0_br_mask
    //   rename_stage__io_dec_uops_0_br_tag rob__io_brupdate_b1_mispredict_mask rob__io_brupdate_b1_resolve_mask
    //   rob__io_brupdate_b2_mispredict rob__io_brupdate_b2_uop_rob_idx
    branch_masks(q, t);
    out.FpPipeline__io_brupdate_b1_resolve_mask =
      out.alu_exe_unit__io_brupdate_b1_resolve_mask =
      out.alu_exe_unit_1__io_brupdate_b1_resolve_mask =
      out.int_issue_unit__io_brupdate_b1_resolve_mask =
      out.mem_issue_unit__io_brupdate_b1_resolve_mask =
      out.rob__io_brupdate_b1_resolve_mask = t.resolve_mask;
    out.FpPipeline__io_brupdate_b1_mispredict_mask =
      out.alu_exe_unit__io_brupdate_b1_mispredict_mask =
      out.alu_exe_unit_1__io_brupdate_b1_mispredict_mask =
      out.int_issue_unit__io_brupdate_b1_mispredict_mask =
      out.mem_issue_unit__io_brupdate_b1_mispredict_mask =
      out.rob__io_brupdate_b1_mispredict_mask = t.mispredict_mask;
    out.io_lsu_brupdate_b1_resolve_mask = out.rename_stage__io_brupdate_b1_resolve_mask = t.resolve_mask;
    out.io_lsu_brupdate_b1_mispredict_mask = t.mispredict_mask;
    out.io_ifu_brupdate_b2_mispredict = out.io_lsu_brupdate_b2_mispredict =
      out.fp_rename_stage__io_brupdate_b2_mispredict = out.rename_stage__io_brupdate_b2_mispredict = out.rob__io_brupdate_b2_mispredict = q.b2.mispredict;
    out.io_ifu_brupdate_b2_taken = q.b2.taken;
    out.io_ifu_brupdate_b2_uop_ftq_idx = q.b2.uop.ftq_idx;
    out.io_ifu_brupdate_b2_uop_pc_lob = q.b2.uop.pc_lob;
    out.io_lsu_brupdate_b2_uop_ldq_idx = q.b2.uop.ldq_idx;
    out.io_lsu_brupdate_b2_uop_stq_idx = q.b2.uop.stq_idx;
    out.fp_rename_stage__io_brupdate_b2_uop_br_tag = out.rename_stage__io_brupdate_b2_uop_br_tag = q.b2.uop.br_tag;
    out.rob__io_brupdate_b2_uop_rob_idx = q.b2.uop.rob_idx;
    out.io_ifu_redirect_val = q.flush || q.b2.mispredict;
    out.io_ifu_redirect_ftq_idx = q.flush ? q.flush_ftq_idx : q.b2.uop.ftq_idx;
    out.io_ifu_sfence_valid = out.io_ptw_sfence_valid = q.sfence_valid;
    out.io_ifu_sfence_bits_rs1 = out.io_ptw_sfence_bits_rs1 = q.sfence_rs1;
    out.io_ifu_sfence_bits_rs2 = out.io_ptw_sfence_bits_rs2 = q.sfence_rs2;
    out.io_ifu_sfence_bits_addr = out.io_ptw_sfence_bits_addr = q.sfence_addr;
    out.FpPipeline__io_flush_pipeline = out.mem_issue_unit__io_flush_pipeline =
      out.int_issue_unit__io_flush_pipeline = out.io_lsu_exception = q.flush;
    out.csr__io_retire = q.retire;
    out.csr__io_exception = q.exception;
    out.csr__io_cause = q.cause;
    out.csr__io_tval = q.exception && needs_tval(q.cause) ? q.badvaddr : 0;
    out.csr__io_counters_0_inc = chisel::bit(q.counter_inc, 0);
    out.csr__io_counters_1_inc = chisel::bit(q.counter_inc, 1);
    out.csr__io_counters_2_inc = chisel::bit(q.counter_inc, 2);
    out.csr__io_counters_3_inc = chisel::bit(q.counter_inc, 3);
    out.csr__io_counters_4_inc = chisel::bit(q.counter_inc, 4);
    out.csr__io_counters_5_inc = chisel::bit(q.counter_inc, 5);
    out.mem_issue_unit__io_fu_types_0 = q.loads_saturating && q.saturating_loads_counter == 31 ? 0 : FU_MEM;
    t.tag0 = branch_tag(q.branch_mask);
    out.fp_rename_stage__io_dec_uops_0_br_tag = out.rename_stage__io_dec_uops_0_br_tag = t.tag0;
    out.rename_stage__io_dec_uops_0_br_mask = q.branch_mask & ~t.resolve_mask;
    mem_request(q, t, out);
    const auto& jmp_req = q.exe_reqs[Q::kMemIssueWidth];
    out.alu_exe_unit__io_req_valid = chisel::bit(q.exe_valids, Q::kMemIssueWidth);
    out.alu_exe_unit__io_req_bits_kill = q.flush;
    out.alu_exe_unit__io_req_bits_rs1_data = jmp_req.rs1_data;
    out.alu_exe_unit__io_req_bits_rs2_data = jmp_req.rs2_data;
    BoomCore_glue_io::store_alu_exe_unit__io_req_bits_uop(out, jmp_req.uop);
    const auto& csr_req = q.exe_reqs[Q::kMemIssueWidth + 1];
    out.alu_exe_unit_1__io_req_valid = chisel::bit(q.exe_valids, Q::kMemIssueWidth + 1);
    out.alu_exe_unit_1__io_req_bits_kill = q.flush;
    out.alu_exe_unit_1__io_req_bits_rs1_data = csr_req.rs1_data;
    out.alu_exe_unit_1__io_req_bits_rs2_data = csr_req.rs2_data;
    BoomCore_glue_io::store_alu_exe_unit_1__io_req_bits_uop(out, csr_req.uop);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 519 outputs:
    //   FpPipeline__io_dis_uops_0_bits_bp_debug_if FpPipeline__io_dis_uops_0_bits_bp_xcpt_if
    //   FpPipeline__io_dis_uops_0_bits_br_mask FpPipeline__io_dis_uops_0_bits_br_tag
    //   FpPipeline__io_dis_uops_0_bits_bypassable FpPipeline__io_dis_uops_0_bits_csr_addr
    //   FpPipeline__io_dis_uops_0_bits_debug_fsrc FpPipeline__io_dis_uops_0_bits_debug_inst
    //   FpPipeline__io_dis_uops_0_bits_debug_pc FpPipeline__io_dis_uops_0_bits_debug_tsrc
    //   FpPipeline__io_dis_uops_0_bits_dst_rtype FpPipeline__io_dis_uops_0_bits_edge_inst
    //   FpPipeline__io_dis_uops_0_bits_exc_cause FpPipeline__io_dis_uops_0_bits_exception
    //   FpPipeline__io_dis_uops_0_bits_flush_on_commit FpPipeline__io_dis_uops_0_bits_fp_single
    //   FpPipeline__io_dis_uops_0_bits_fp_val FpPipeline__io_dis_uops_0_bits_frs3_en
    //   FpPipeline__io_dis_uops_0_bits_ftq_idx FpPipeline__io_dis_uops_0_bits_fu_code
    //   FpPipeline__io_dis_uops_0_bits_imm_packed FpPipeline__io_dis_uops_0_bits_inst
    //   FpPipeline__io_dis_uops_0_bits_iq_type FpPipeline__io_dis_uops_0_bits_is_amo
    //   FpPipeline__io_dis_uops_0_bits_is_br FpPipeline__io_dis_uops_0_bits_is_fence
    //   FpPipeline__io_dis_uops_0_bits_is_fencei FpPipeline__io_dis_uops_0_bits_is_jal
    //   FpPipeline__io_dis_uops_0_bits_is_jalr FpPipeline__io_dis_uops_0_bits_is_rvc
    //   FpPipeline__io_dis_uops_0_bits_is_sfb FpPipeline__io_dis_uops_0_bits_is_sys_pc2epc
    //   FpPipeline__io_dis_uops_0_bits_is_unique FpPipeline__io_dis_uops_0_bits_ldq_idx
    //   FpPipeline__io_dis_uops_0_bits_ldst FpPipeline__io_dis_uops_0_bits_ldst_is_rs1
    //   FpPipeline__io_dis_uops_0_bits_ldst_val FpPipeline__io_dis_uops_0_bits_lrs1
    //   FpPipeline__io_dis_uops_0_bits_lrs1_rtype FpPipeline__io_dis_uops_0_bits_lrs2
    //   FpPipeline__io_dis_uops_0_bits_lrs2_rtype FpPipeline__io_dis_uops_0_bits_lrs3
    //   FpPipeline__io_dis_uops_0_bits_mem_cmd FpPipeline__io_dis_uops_0_bits_mem_signed
    //   FpPipeline__io_dis_uops_0_bits_mem_size FpPipeline__io_dis_uops_0_bits_pc_lob
    //   FpPipeline__io_dis_uops_0_bits_pdst FpPipeline__io_dis_uops_0_bits_prs1
    //   FpPipeline__io_dis_uops_0_bits_prs1_busy FpPipeline__io_dis_uops_0_bits_prs2
    //   FpPipeline__io_dis_uops_0_bits_prs2_busy FpPipeline__io_dis_uops_0_bits_prs3
    //   FpPipeline__io_dis_uops_0_bits_prs3_busy FpPipeline__io_dis_uops_0_bits_rob_idx
    //   FpPipeline__io_dis_uops_0_bits_rxq_idx FpPipeline__io_dis_uops_0_bits_stale_pdst
    //   FpPipeline__io_dis_uops_0_bits_stq_idx FpPipeline__io_dis_uops_0_bits_taken
    //   FpPipeline__io_dis_uops_0_bits_uopc FpPipeline__io_dis_uops_0_bits_uses_ldq
    //   FpPipeline__io_dis_uops_0_bits_uses_stq FpPipeline__io_dis_uops_0_bits_xcpt_ae_if
    //   FpPipeline__io_dis_uops_0_bits_xcpt_ma_if FpPipeline__io_dis_uops_0_bits_xcpt_pf_if
    //   FpPipeline__io_dis_uops_0_valid FpPipeline__io_dis_uops_1_bits_bp_debug_if
    //   FpPipeline__io_dis_uops_1_bits_bp_xcpt_if FpPipeline__io_dis_uops_1_bits_br_mask
    //   FpPipeline__io_dis_uops_1_bits_br_tag FpPipeline__io_dis_uops_1_bits_bypassable
    //   FpPipeline__io_dis_uops_1_bits_csr_addr FpPipeline__io_dis_uops_1_bits_debug_fsrc
    //   FpPipeline__io_dis_uops_1_bits_debug_inst FpPipeline__io_dis_uops_1_bits_debug_pc
    //   FpPipeline__io_dis_uops_1_bits_debug_tsrc FpPipeline__io_dis_uops_1_bits_dst_rtype
    //   FpPipeline__io_dis_uops_1_bits_edge_inst FpPipeline__io_dis_uops_1_bits_exc_cause
    //   FpPipeline__io_dis_uops_1_bits_exception FpPipeline__io_dis_uops_1_bits_flush_on_commit
    //   FpPipeline__io_dis_uops_1_bits_fp_single FpPipeline__io_dis_uops_1_bits_fp_val
    //   FpPipeline__io_dis_uops_1_bits_frs3_en FpPipeline__io_dis_uops_1_bits_ftq_idx
    //   FpPipeline__io_dis_uops_1_bits_fu_code FpPipeline__io_dis_uops_1_bits_imm_packed
    //   FpPipeline__io_dis_uops_1_bits_inst FpPipeline__io_dis_uops_1_bits_iq_type
    //   FpPipeline__io_dis_uops_1_bits_is_amo FpPipeline__io_dis_uops_1_bits_is_br
    //   FpPipeline__io_dis_uops_1_bits_is_fence FpPipeline__io_dis_uops_1_bits_is_fencei
    //   FpPipeline__io_dis_uops_1_bits_is_jal FpPipeline__io_dis_uops_1_bits_is_jalr
    //   FpPipeline__io_dis_uops_1_bits_is_rvc FpPipeline__io_dis_uops_1_bits_is_sfb
    //   FpPipeline__io_dis_uops_1_bits_is_sys_pc2epc FpPipeline__io_dis_uops_1_bits_is_unique
    //   FpPipeline__io_dis_uops_1_bits_ldst FpPipeline__io_dis_uops_1_bits_ldst_is_rs1
    //   FpPipeline__io_dis_uops_1_bits_ldst_val FpPipeline__io_dis_uops_1_bits_lrs1
    //   FpPipeline__io_dis_uops_1_bits_lrs1_rtype FpPipeline__io_dis_uops_1_bits_lrs2
    //   FpPipeline__io_dis_uops_1_bits_lrs2_rtype FpPipeline__io_dis_uops_1_bits_lrs3
    //   FpPipeline__io_dis_uops_1_bits_mem_cmd FpPipeline__io_dis_uops_1_bits_mem_signed
    //   FpPipeline__io_dis_uops_1_bits_mem_size FpPipeline__io_dis_uops_1_bits_pc_lob
    //   FpPipeline__io_dis_uops_1_bits_pdst FpPipeline__io_dis_uops_1_bits_rob_idx
    //   FpPipeline__io_dis_uops_1_bits_rxq_idx FpPipeline__io_dis_uops_1_bits_taken
    //   FpPipeline__io_dis_uops_1_bits_uopc FpPipeline__io_dis_uops_1_bits_uses_ldq
    //   FpPipeline__io_dis_uops_1_bits_uses_stq FpPipeline__io_dis_uops_1_bits_xcpt_ae_if
    //   FpPipeline__io_dis_uops_1_bits_xcpt_ma_if FpPipeline__io_dis_uops_1_bits_xcpt_pf_if csr__io_decode_0_inst
    //   csr__io_decode_1_inst csr__io_pc csr__io_rw_cmd csr__io_rw_wdata fp_rename_stage__io_dec_uops_0_dst_rtype
    //   fp_rename_stage__io_dec_uops_0_frs3_en fp_rename_stage__io_dec_uops_0_is_br
    //   fp_rename_stage__io_dec_uops_0_is_jalr fp_rename_stage__io_dec_uops_0_is_sfb
    //   fp_rename_stage__io_dec_uops_0_ldst fp_rename_stage__io_dec_uops_0_ldst_val
    //   fp_rename_stage__io_dec_uops_0_lrs1 fp_rename_stage__io_dec_uops_0_lrs1_rtype
    //   fp_rename_stage__io_dec_uops_0_lrs2 fp_rename_stage__io_dec_uops_0_lrs2_rtype
    //   fp_rename_stage__io_dec_uops_0_lrs3 fp_rename_stage__io_dec_uops_1_br_tag
    //   fp_rename_stage__io_dec_uops_1_dst_rtype fp_rename_stage__io_dec_uops_1_frs3_en
    //   fp_rename_stage__io_dec_uops_1_is_br fp_rename_stage__io_dec_uops_1_is_jalr
    //   fp_rename_stage__io_dec_uops_1_is_sfb fp_rename_stage__io_dec_uops_1_ldst
    //   fp_rename_stage__io_dec_uops_1_ldst_val fp_rename_stage__io_dec_uops_1_lrs1
    //   fp_rename_stage__io_dec_uops_1_lrs1_rtype fp_rename_stage__io_dec_uops_1_lrs2
    //   fp_rename_stage__io_dec_uops_1_lrs2_rtype fp_rename_stage__io_dec_uops_1_lrs3 fp_rename_stage__io_dis_fire_0
    //   fp_rename_stage__io_kill int_issue_unit__io_dis_uops_0_bits_bp_debug_if
    //   int_issue_unit__io_dis_uops_0_bits_bp_xcpt_if int_issue_unit__io_dis_uops_0_bits_br_mask
    //   int_issue_unit__io_dis_uops_0_bits_br_tag int_issue_unit__io_dis_uops_0_bits_bypassable
    //   int_issue_unit__io_dis_uops_0_bits_csr_addr int_issue_unit__io_dis_uops_0_bits_debug_fsrc
    //   int_issue_unit__io_dis_uops_0_bits_debug_inst int_issue_unit__io_dis_uops_0_bits_debug_pc
    //   int_issue_unit__io_dis_uops_0_bits_debug_tsrc int_issue_unit__io_dis_uops_0_bits_dst_rtype
    //   int_issue_unit__io_dis_uops_0_bits_edge_inst int_issue_unit__io_dis_uops_0_bits_exc_cause
    //   int_issue_unit__io_dis_uops_0_bits_exception int_issue_unit__io_dis_uops_0_bits_flush_on_commit
    //   int_issue_unit__io_dis_uops_0_bits_fp_single int_issue_unit__io_dis_uops_0_bits_fp_val
    //   int_issue_unit__io_dis_uops_0_bits_frs3_en int_issue_unit__io_dis_uops_0_bits_ftq_idx
    //   int_issue_unit__io_dis_uops_0_bits_fu_code int_issue_unit__io_dis_uops_0_bits_imm_packed
    //   int_issue_unit__io_dis_uops_0_bits_inst int_issue_unit__io_dis_uops_0_bits_iq_type
    //   int_issue_unit__io_dis_uops_0_bits_is_amo int_issue_unit__io_dis_uops_0_bits_is_br
    //   int_issue_unit__io_dis_uops_0_bits_is_fence int_issue_unit__io_dis_uops_0_bits_is_fencei
    //   int_issue_unit__io_dis_uops_0_bits_is_jal int_issue_unit__io_dis_uops_0_bits_is_jalr
    //   int_issue_unit__io_dis_uops_0_bits_is_rvc int_issue_unit__io_dis_uops_0_bits_is_sfb
    //   int_issue_unit__io_dis_uops_0_bits_is_sys_pc2epc int_issue_unit__io_dis_uops_0_bits_is_unique
    //   int_issue_unit__io_dis_uops_0_bits_ldq_idx int_issue_unit__io_dis_uops_0_bits_ldst
    //   int_issue_unit__io_dis_uops_0_bits_ldst_is_rs1 int_issue_unit__io_dis_uops_0_bits_ldst_val
    //   int_issue_unit__io_dis_uops_0_bits_lrs1 int_issue_unit__io_dis_uops_0_bits_lrs1_rtype
    //   int_issue_unit__io_dis_uops_0_bits_lrs2 int_issue_unit__io_dis_uops_0_bits_lrs2_rtype
    //   int_issue_unit__io_dis_uops_0_bits_lrs3 int_issue_unit__io_dis_uops_0_bits_mem_cmd
    //   int_issue_unit__io_dis_uops_0_bits_mem_signed int_issue_unit__io_dis_uops_0_bits_mem_size
    //   int_issue_unit__io_dis_uops_0_bits_pc_lob int_issue_unit__io_dis_uops_0_bits_pdst
    //   int_issue_unit__io_dis_uops_0_bits_prs1 int_issue_unit__io_dis_uops_0_bits_prs1_busy
    //   int_issue_unit__io_dis_uops_0_bits_prs2 int_issue_unit__io_dis_uops_0_bits_prs2_busy
    //   int_issue_unit__io_dis_uops_0_bits_prs3 int_issue_unit__io_dis_uops_0_bits_rob_idx
    //   int_issue_unit__io_dis_uops_0_bits_rxq_idx int_issue_unit__io_dis_uops_0_bits_stale_pdst
    //   int_issue_unit__io_dis_uops_0_bits_stq_idx int_issue_unit__io_dis_uops_0_bits_taken
    //   int_issue_unit__io_dis_uops_0_bits_uopc int_issue_unit__io_dis_uops_0_bits_uses_ldq
    //   int_issue_unit__io_dis_uops_0_bits_uses_stq int_issue_unit__io_dis_uops_0_bits_xcpt_ae_if
    //   int_issue_unit__io_dis_uops_0_bits_xcpt_ma_if int_issue_unit__io_dis_uops_0_bits_xcpt_pf_if
    //   int_issue_unit__io_dis_uops_0_valid int_issue_unit__io_dis_uops_1_bits_bp_debug_if
    //   int_issue_unit__io_dis_uops_1_bits_bp_xcpt_if int_issue_unit__io_dis_uops_1_bits_br_mask
    //   int_issue_unit__io_dis_uops_1_bits_br_tag int_issue_unit__io_dis_uops_1_bits_bypassable
    //   int_issue_unit__io_dis_uops_1_bits_csr_addr int_issue_unit__io_dis_uops_1_bits_debug_fsrc
    //   int_issue_unit__io_dis_uops_1_bits_debug_inst int_issue_unit__io_dis_uops_1_bits_debug_pc
    //   int_issue_unit__io_dis_uops_1_bits_debug_tsrc int_issue_unit__io_dis_uops_1_bits_dst_rtype
    //   int_issue_unit__io_dis_uops_1_bits_edge_inst int_issue_unit__io_dis_uops_1_bits_exc_cause
    //   int_issue_unit__io_dis_uops_1_bits_exception int_issue_unit__io_dis_uops_1_bits_flush_on_commit
    //   int_issue_unit__io_dis_uops_1_bits_fp_single int_issue_unit__io_dis_uops_1_bits_fp_val
    //   int_issue_unit__io_dis_uops_1_bits_frs3_en int_issue_unit__io_dis_uops_1_bits_ftq_idx
    //   int_issue_unit__io_dis_uops_1_bits_fu_code int_issue_unit__io_dis_uops_1_bits_imm_packed
    //   int_issue_unit__io_dis_uops_1_bits_inst int_issue_unit__io_dis_uops_1_bits_iq_type
    //   int_issue_unit__io_dis_uops_1_bits_is_amo int_issue_unit__io_dis_uops_1_bits_is_br
    //   int_issue_unit__io_dis_uops_1_bits_is_fence int_issue_unit__io_dis_uops_1_bits_is_fencei
    //   int_issue_unit__io_dis_uops_1_bits_is_jal int_issue_unit__io_dis_uops_1_bits_is_jalr
    //   int_issue_unit__io_dis_uops_1_bits_is_rvc int_issue_unit__io_dis_uops_1_bits_is_sfb
    //   int_issue_unit__io_dis_uops_1_bits_is_sys_pc2epc int_issue_unit__io_dis_uops_1_bits_is_unique
    //   int_issue_unit__io_dis_uops_1_bits_ldst int_issue_unit__io_dis_uops_1_bits_ldst_is_rs1
    //   int_issue_unit__io_dis_uops_1_bits_ldst_val int_issue_unit__io_dis_uops_1_bits_lrs1
    //   int_issue_unit__io_dis_uops_1_bits_lrs1_rtype int_issue_unit__io_dis_uops_1_bits_lrs2
    //   int_issue_unit__io_dis_uops_1_bits_lrs2_rtype int_issue_unit__io_dis_uops_1_bits_lrs3
    //   int_issue_unit__io_dis_uops_1_bits_mem_cmd int_issue_unit__io_dis_uops_1_bits_mem_signed
    //   int_issue_unit__io_dis_uops_1_bits_mem_size int_issue_unit__io_dis_uops_1_bits_pc_lob
    //   int_issue_unit__io_dis_uops_1_bits_pdst int_issue_unit__io_dis_uops_1_bits_rob_idx
    //   int_issue_unit__io_dis_uops_1_bits_rxq_idx int_issue_unit__io_dis_uops_1_bits_taken
    //   int_issue_unit__io_dis_uops_1_bits_uopc int_issue_unit__io_dis_uops_1_bits_uses_ldq
    //   int_issue_unit__io_dis_uops_1_bits_uses_stq int_issue_unit__io_dis_uops_1_bits_xcpt_ae_if
    //   int_issue_unit__io_dis_uops_1_bits_xcpt_ma_if int_issue_unit__io_dis_uops_1_bits_xcpt_pf_if
    //   int_issue_unit__io_fu_types_0 int_issue_unit__io_fu_types_1 int_issue_unit__io_wakeup_ports_2_valid
    //   int_issue_unit__io_wakeup_ports_4_valid io_ifu_commit_bits io_ifu_commit_valid io_ifu_flush_icache
    //   io_ifu_get_pc_1_ftq_idx io_ifu_redirect_flush io_ifu_redirect_ghist_current_saw_branch_not_taken
    //   io_ifu_redirect_ghist_new_saw_branch_not_taken io_ifu_redirect_ghist_new_saw_branch_taken
    //   io_ifu_redirect_ghist_old_history io_ifu_redirect_ghist_ras_idx io_lsu_dis_uops_0_bits_pdst
    //   io_lsu_dis_uops_0_bits_prs1 io_lsu_dis_uops_0_bits_prs1_busy io_lsu_dis_uops_0_bits_prs2
    //   io_lsu_dis_uops_0_bits_prs2_busy io_lsu_dis_uops_0_bits_prs3_busy io_lsu_dis_uops_0_bits_rob_idx
    //   io_lsu_dis_uops_0_bits_stale_pdst io_lsu_dis_uops_0_valid io_lsu_dis_uops_1_bits_pdst
    //   io_lsu_dis_uops_1_bits_rob_idx io_lsu_fence_dmem mem_issue_unit__io_dis_uops_0_bits_bp_debug_if
    //   mem_issue_unit__io_dis_uops_0_bits_bp_xcpt_if mem_issue_unit__io_dis_uops_0_bits_br_mask
    //   mem_issue_unit__io_dis_uops_0_bits_br_tag mem_issue_unit__io_dis_uops_0_bits_bypassable
    //   mem_issue_unit__io_dis_uops_0_bits_csr_addr mem_issue_unit__io_dis_uops_0_bits_debug_fsrc
    //   mem_issue_unit__io_dis_uops_0_bits_debug_inst mem_issue_unit__io_dis_uops_0_bits_debug_pc
    //   mem_issue_unit__io_dis_uops_0_bits_debug_tsrc mem_issue_unit__io_dis_uops_0_bits_dst_rtype
    //   mem_issue_unit__io_dis_uops_0_bits_edge_inst mem_issue_unit__io_dis_uops_0_bits_exc_cause
    //   mem_issue_unit__io_dis_uops_0_bits_exception mem_issue_unit__io_dis_uops_0_bits_flush_on_commit
    //   mem_issue_unit__io_dis_uops_0_bits_fp_single mem_issue_unit__io_dis_uops_0_bits_fp_val
    //   mem_issue_unit__io_dis_uops_0_bits_frs3_en mem_issue_unit__io_dis_uops_0_bits_ftq_idx
    //   mem_issue_unit__io_dis_uops_0_bits_fu_code mem_issue_unit__io_dis_uops_0_bits_imm_packed
    //   mem_issue_unit__io_dis_uops_0_bits_inst mem_issue_unit__io_dis_uops_0_bits_iq_type
    //   mem_issue_unit__io_dis_uops_0_bits_is_amo mem_issue_unit__io_dis_uops_0_bits_is_br
    //   mem_issue_unit__io_dis_uops_0_bits_is_fence mem_issue_unit__io_dis_uops_0_bits_is_fencei
    //   mem_issue_unit__io_dis_uops_0_bits_is_jal mem_issue_unit__io_dis_uops_0_bits_is_jalr
    //   mem_issue_unit__io_dis_uops_0_bits_is_rvc mem_issue_unit__io_dis_uops_0_bits_is_sfb
    //   mem_issue_unit__io_dis_uops_0_bits_is_sys_pc2epc mem_issue_unit__io_dis_uops_0_bits_is_unique
    //   mem_issue_unit__io_dis_uops_0_bits_ldq_idx mem_issue_unit__io_dis_uops_0_bits_ldst
    //   mem_issue_unit__io_dis_uops_0_bits_ldst_is_rs1 mem_issue_unit__io_dis_uops_0_bits_ldst_val
    //   mem_issue_unit__io_dis_uops_0_bits_lrs1 mem_issue_unit__io_dis_uops_0_bits_lrs1_rtype
    //   mem_issue_unit__io_dis_uops_0_bits_lrs2 mem_issue_unit__io_dis_uops_0_bits_lrs2_rtype
    //   mem_issue_unit__io_dis_uops_0_bits_lrs3 mem_issue_unit__io_dis_uops_0_bits_mem_cmd
    //   mem_issue_unit__io_dis_uops_0_bits_mem_signed mem_issue_unit__io_dis_uops_0_bits_mem_size
    //   mem_issue_unit__io_dis_uops_0_bits_pc_lob mem_issue_unit__io_dis_uops_0_bits_pdst
    //   mem_issue_unit__io_dis_uops_0_bits_prs1 mem_issue_unit__io_dis_uops_0_bits_prs1_busy
    //   mem_issue_unit__io_dis_uops_0_bits_prs2 mem_issue_unit__io_dis_uops_0_bits_prs2_busy
    //   mem_issue_unit__io_dis_uops_0_bits_prs3 mem_issue_unit__io_dis_uops_0_bits_rob_idx
    //   mem_issue_unit__io_dis_uops_0_bits_rxq_idx mem_issue_unit__io_dis_uops_0_bits_stale_pdst
    //   mem_issue_unit__io_dis_uops_0_bits_stq_idx mem_issue_unit__io_dis_uops_0_bits_taken
    //   mem_issue_unit__io_dis_uops_0_bits_uopc mem_issue_unit__io_dis_uops_0_bits_uses_ldq
    //   mem_issue_unit__io_dis_uops_0_bits_uses_stq mem_issue_unit__io_dis_uops_0_bits_xcpt_ae_if
    //   mem_issue_unit__io_dis_uops_0_bits_xcpt_ma_if mem_issue_unit__io_dis_uops_0_bits_xcpt_pf_if
    //   mem_issue_unit__io_dis_uops_0_valid mem_issue_unit__io_dis_uops_1_bits_bp_debug_if
    //   mem_issue_unit__io_dis_uops_1_bits_bp_xcpt_if mem_issue_unit__io_dis_uops_1_bits_br_mask
    //   mem_issue_unit__io_dis_uops_1_bits_br_tag mem_issue_unit__io_dis_uops_1_bits_bypassable
    //   mem_issue_unit__io_dis_uops_1_bits_csr_addr mem_issue_unit__io_dis_uops_1_bits_debug_fsrc
    //   mem_issue_unit__io_dis_uops_1_bits_debug_inst mem_issue_unit__io_dis_uops_1_bits_debug_pc
    //   mem_issue_unit__io_dis_uops_1_bits_debug_tsrc mem_issue_unit__io_dis_uops_1_bits_dst_rtype
    //   mem_issue_unit__io_dis_uops_1_bits_edge_inst mem_issue_unit__io_dis_uops_1_bits_exc_cause
    //   mem_issue_unit__io_dis_uops_1_bits_exception mem_issue_unit__io_dis_uops_1_bits_flush_on_commit
    //   mem_issue_unit__io_dis_uops_1_bits_fp_single mem_issue_unit__io_dis_uops_1_bits_fp_val
    //   mem_issue_unit__io_dis_uops_1_bits_frs3_en mem_issue_unit__io_dis_uops_1_bits_ftq_idx
    //   mem_issue_unit__io_dis_uops_1_bits_fu_code mem_issue_unit__io_dis_uops_1_bits_imm_packed
    //   mem_issue_unit__io_dis_uops_1_bits_inst mem_issue_unit__io_dis_uops_1_bits_iq_type
    //   mem_issue_unit__io_dis_uops_1_bits_is_amo mem_issue_unit__io_dis_uops_1_bits_is_br
    //   mem_issue_unit__io_dis_uops_1_bits_is_fence mem_issue_unit__io_dis_uops_1_bits_is_fencei
    //   mem_issue_unit__io_dis_uops_1_bits_is_jal mem_issue_unit__io_dis_uops_1_bits_is_jalr
    //   mem_issue_unit__io_dis_uops_1_bits_is_rvc mem_issue_unit__io_dis_uops_1_bits_is_sfb
    //   mem_issue_unit__io_dis_uops_1_bits_is_sys_pc2epc mem_issue_unit__io_dis_uops_1_bits_is_unique
    //   mem_issue_unit__io_dis_uops_1_bits_ldst mem_issue_unit__io_dis_uops_1_bits_ldst_is_rs1
    //   mem_issue_unit__io_dis_uops_1_bits_ldst_val mem_issue_unit__io_dis_uops_1_bits_lrs1
    //   mem_issue_unit__io_dis_uops_1_bits_lrs1_rtype mem_issue_unit__io_dis_uops_1_bits_lrs2
    //   mem_issue_unit__io_dis_uops_1_bits_lrs2_rtype mem_issue_unit__io_dis_uops_1_bits_lrs3
    //   mem_issue_unit__io_dis_uops_1_bits_mem_cmd mem_issue_unit__io_dis_uops_1_bits_mem_signed
    //   mem_issue_unit__io_dis_uops_1_bits_mem_size mem_issue_unit__io_dis_uops_1_bits_pc_lob
    //   mem_issue_unit__io_dis_uops_1_bits_pdst mem_issue_unit__io_dis_uops_1_bits_rob_idx
    //   mem_issue_unit__io_dis_uops_1_bits_rxq_idx mem_issue_unit__io_dis_uops_1_bits_taken
    //   mem_issue_unit__io_dis_uops_1_bits_uopc mem_issue_unit__io_dis_uops_1_bits_uses_ldq
    //   mem_issue_unit__io_dis_uops_1_bits_uses_stq mem_issue_unit__io_dis_uops_1_bits_xcpt_ae_if
    //   mem_issue_unit__io_dis_uops_1_bits_xcpt_ma_if mem_issue_unit__io_dis_uops_1_bits_xcpt_pf_if
    //   mem_issue_unit__io_wakeup_ports_2_valid mem_issue_unit__io_wakeup_ports_4_valid
    //   rename_stage__io_dec_uops_0_bp_debug_if rename_stage__io_dec_uops_0_bp_xcpt_if
    //   rename_stage__io_dec_uops_0_bypassable rename_stage__io_dec_uops_0_debug_fsrc
    //   rename_stage__io_dec_uops_0_debug_inst rename_stage__io_dec_uops_0_debug_pc
    //   rename_stage__io_dec_uops_0_dst_rtype rename_stage__io_dec_uops_0_edge_inst
    //   rename_stage__io_dec_uops_0_exc_cause rename_stage__io_dec_uops_0_fp_single
    //   rename_stage__io_dec_uops_0_fp_val rename_stage__io_dec_uops_0_frs3_en rename_stage__io_dec_uops_0_ftq_idx
    //   rename_stage__io_dec_uops_0_fu_code rename_stage__io_dec_uops_0_imm_packed rename_stage__io_dec_uops_0_inst
    //   rename_stage__io_dec_uops_0_iq_type rename_stage__io_dec_uops_0_is_amo rename_stage__io_dec_uops_0_is_br
    //   rename_stage__io_dec_uops_0_is_fence rename_stage__io_dec_uops_0_is_fencei
    //   rename_stage__io_dec_uops_0_is_jal rename_stage__io_dec_uops_0_is_jalr rename_stage__io_dec_uops_0_is_rvc
    //   rename_stage__io_dec_uops_0_is_sfb rename_stage__io_dec_uops_0_is_sys_pc2epc
    //   rename_stage__io_dec_uops_0_is_unique rename_stage__io_dec_uops_0_ldst rename_stage__io_dec_uops_0_ldst_val
    //   rename_stage__io_dec_uops_0_lrs1 rename_stage__io_dec_uops_0_lrs1_rtype rename_stage__io_dec_uops_0_lrs2
    //   rename_stage__io_dec_uops_0_lrs2_rtype rename_stage__io_dec_uops_0_lrs3 rename_stage__io_dec_uops_0_mem_cmd
    //   rename_stage__io_dec_uops_0_mem_signed rename_stage__io_dec_uops_0_mem_size
    //   rename_stage__io_dec_uops_0_pc_lob rename_stage__io_dec_uops_0_taken rename_stage__io_dec_uops_0_uopc
    //   rename_stage__io_dec_uops_0_uses_ldq rename_stage__io_dec_uops_0_uses_stq
    //   rename_stage__io_dec_uops_0_xcpt_ae_if rename_stage__io_dec_uops_0_xcpt_pf_if
    //   rename_stage__io_dec_uops_1_bp_debug_if rename_stage__io_dec_uops_1_bp_xcpt_if
    //   rename_stage__io_dec_uops_1_br_tag rename_stage__io_dec_uops_1_bypassable
    //   rename_stage__io_dec_uops_1_debug_fsrc rename_stage__io_dec_uops_1_debug_inst
    //   rename_stage__io_dec_uops_1_debug_pc rename_stage__io_dec_uops_1_dst_rtype
    //   rename_stage__io_dec_uops_1_edge_inst rename_stage__io_dec_uops_1_exc_cause
    //   rename_stage__io_dec_uops_1_fp_single rename_stage__io_dec_uops_1_fp_val rename_stage__io_dec_uops_1_frs3_en
    //   rename_stage__io_dec_uops_1_ftq_idx rename_stage__io_dec_uops_1_fu_code
    //   rename_stage__io_dec_uops_1_imm_packed rename_stage__io_dec_uops_1_inst rename_stage__io_dec_uops_1_iq_type
    //   rename_stage__io_dec_uops_1_is_amo rename_stage__io_dec_uops_1_is_br rename_stage__io_dec_uops_1_is_fence
    //   rename_stage__io_dec_uops_1_is_fencei rename_stage__io_dec_uops_1_is_jal rename_stage__io_dec_uops_1_is_jalr
    //   rename_stage__io_dec_uops_1_is_rvc rename_stage__io_dec_uops_1_is_sfb
    //   rename_stage__io_dec_uops_1_is_sys_pc2epc rename_stage__io_dec_uops_1_is_unique
    //   rename_stage__io_dec_uops_1_ldst rename_stage__io_dec_uops_1_ldst_val rename_stage__io_dec_uops_1_lrs1
    //   rename_stage__io_dec_uops_1_lrs1_rtype rename_stage__io_dec_uops_1_lrs2
    //   rename_stage__io_dec_uops_1_lrs2_rtype rename_stage__io_dec_uops_1_lrs3 rename_stage__io_dec_uops_1_mem_cmd
    //   rename_stage__io_dec_uops_1_mem_signed rename_stage__io_dec_uops_1_mem_size
    //   rename_stage__io_dec_uops_1_pc_lob rename_stage__io_dec_uops_1_taken rename_stage__io_dec_uops_1_uopc
    //   rename_stage__io_dec_uops_1_uses_ldq rename_stage__io_dec_uops_1_uses_stq
    //   rename_stage__io_dec_uops_1_xcpt_ae_if rename_stage__io_dec_uops_1_xcpt_pf_if rename_stage__io_dis_fire_0
    //   rename_stage__io_kill rename_stage__io_wakeups_2_valid rename_stage__io_wakeups_4_valid
    //   rob__io_enq_uops_0_pdst rob__io_enq_uops_0_rob_idx rob__io_enq_uops_0_stale_pdst rob__io_enq_uops_1_pdst
    //   rob__io_enq_uops_1_rob_idx rob__io_enq_valids_0 rob__io_wb_resps_1_valid rob__io_wb_resps_2_valid
    //   inputs that become readable at this phase (536):
    //     FpPipeline__io_dis_uops_0_ready FpPipeline__io_dis_uops_1_ready FpPipeline__io_to_int_bits_predicated
    //     FpPipeline__io_to_int_bits_uop_dst_rtype FpPipeline__io_to_int_bits_uop_is_amo
    //     FpPipeline__io_to_int_bits_uop_pdst FpPipeline__io_to_int_bits_uop_rob_idx
    //     FpPipeline__io_to_int_bits_uop_uses_stq FpPipeline__io_to_sdq_bits_uop_br_mask
    //     FpPipeline__io_to_sdq_bits_uop_rob_idx FpPipeline__io_to_sdq_bits_uop_stq_idx
    //     FpPipeline__io_wakeups_1_bits_fflags_bits_flags FpPipeline__io_wakeups_1_bits_fflags_bits_uop_rob_idx
    //     FpPipeline__io_wakeups_1_bits_fflags_valid FpPipeline__io_wakeups_1_bits_uop_dst_rtype
    //     FpPipeline__io_wakeups_1_bits_uop_fp_val FpPipeline__io_wakeups_1_bits_uop_pdst
    //     FpPipeline__io_wakeups_1_bits_uop_rob_idx alu_exe_unit__io_brinfo_cfi_type
    //     alu_exe_unit__io_brinfo_jalr_target alu_exe_unit__io_brinfo_mispredict alu_exe_unit__io_brinfo_pc_sel
    //     alu_exe_unit__io_brinfo_taken alu_exe_unit__io_brinfo_target_offset alu_exe_unit__io_brinfo_uop_br_mask
    //     alu_exe_unit__io_brinfo_uop_br_tag alu_exe_unit__io_brinfo_uop_edge_inst
    //     alu_exe_unit__io_brinfo_uop_ftq_idx alu_exe_unit__io_brinfo_uop_is_rvc alu_exe_unit__io_brinfo_uop_ldq_idx
    //     alu_exe_unit__io_brinfo_uop_pc_lob alu_exe_unit__io_brinfo_uop_rob_idx alu_exe_unit__io_brinfo_uop_stq_idx
    //     alu_exe_unit__io_brinfo_valid alu_exe_unit__io_bypass_0_bits_data
    //     alu_exe_unit__io_bypass_0_bits_uop_dst_rtype alu_exe_unit__io_bypass_0_bits_uop_pdst
    //     alu_exe_unit__io_bypass_0_valid alu_exe_unit__io_bypass_1_bits_data
    //     alu_exe_unit__io_bypass_1_bits_uop_dst_rtype alu_exe_unit__io_bypass_1_bits_uop_pdst
    //     alu_exe_unit__io_bypass_1_valid alu_exe_unit__io_bypass_2_bits_data
    //     alu_exe_unit__io_bypass_2_bits_uop_dst_rtype alu_exe_unit__io_bypass_2_bits_uop_pdst
    //     alu_exe_unit__io_bypass_2_valid alu_exe_unit__io_fu_types alu_exe_unit__io_iresp_bits_data
    //     alu_exe_unit__io_iresp_bits_uop_bypassable alu_exe_unit__io_iresp_bits_uop_dst_rtype
    //     alu_exe_unit__io_iresp_bits_uop_is_amo alu_exe_unit__io_iresp_bits_uop_pdst
    //     alu_exe_unit__io_iresp_bits_uop_rob_idx alu_exe_unit__io_iresp_bits_uop_uses_stq
    //     alu_exe_unit__io_iresp_valid alu_exe_unit__io_ll_fresp_bits_data
    //     alu_exe_unit__io_ll_fresp_bits_fflags_bits_flags alu_exe_unit__io_ll_fresp_bits_fflags_bits_uop_rob_idx
    //     alu_exe_unit__io_ll_fresp_bits_fflags_valid alu_exe_unit__io_ll_fresp_bits_predicated
    //     alu_exe_unit__io_ll_fresp_bits_uop_br_mask alu_exe_unit__io_ll_fresp_bits_uop_dst_rtype
    //     alu_exe_unit__io_ll_fresp_bits_uop_fp_val alu_exe_unit__io_ll_fresp_bits_uop_is_amo
    //     alu_exe_unit__io_ll_fresp_bits_uop_pdst alu_exe_unit__io_ll_fresp_bits_uop_rob_idx
    //     alu_exe_unit__io_ll_fresp_bits_uop_stq_idx alu_exe_unit__io_ll_fresp_bits_uop_uopc
    //     alu_exe_unit__io_ll_fresp_bits_uop_uses_stq alu_exe_unit__io_ll_fresp_valid
    //     alu_exe_unit_1__io_brinfo_cfi_type alu_exe_unit_1__io_brinfo_mispredict alu_exe_unit_1__io_brinfo_pc_sel
    //     alu_exe_unit_1__io_brinfo_taken alu_exe_unit_1__io_brinfo_target_offset
    //     alu_exe_unit_1__io_brinfo_uop_br_mask alu_exe_unit_1__io_brinfo_uop_br_tag
    //     alu_exe_unit_1__io_brinfo_uop_edge_inst alu_exe_unit_1__io_brinfo_uop_ftq_idx
    //     alu_exe_unit_1__io_brinfo_uop_is_rvc alu_exe_unit_1__io_brinfo_uop_ldq_idx
    //     alu_exe_unit_1__io_brinfo_uop_pc_lob alu_exe_unit_1__io_brinfo_uop_rob_idx
    //     alu_exe_unit_1__io_brinfo_uop_stq_idx alu_exe_unit_1__io_brinfo_valid
    //     alu_exe_unit_1__io_bypass_0_bits_data alu_exe_unit_1__io_bypass_0_bits_uop_dst_rtype
    //     alu_exe_unit_1__io_bypass_0_bits_uop_pdst alu_exe_unit_1__io_bypass_0_valid alu_exe_unit_1__io_fu_types
    //     alu_exe_unit_1__io_iresp_bits_data alu_exe_unit_1__io_iresp_bits_uop_bypassable
    //     alu_exe_unit_1__io_iresp_bits_uop_csr_addr alu_exe_unit_1__io_iresp_bits_uop_ctrl_csr_cmd
    //     alu_exe_unit_1__io_iresp_bits_uop_dst_rtype alu_exe_unit_1__io_iresp_bits_uop_is_amo
    //     alu_exe_unit_1__io_iresp_bits_uop_pdst alu_exe_unit_1__io_iresp_bits_uop_rob_idx
    //     alu_exe_unit_1__io_iresp_bits_uop_uses_stq alu_exe_unit_1__io_iresp_valid csr__io_counters_0_eventSel
    //     csr__io_counters_1_eventSel csr__io_counters_2_eventSel csr__io_counters_3_eventSel
    //     csr__io_counters_4_eventSel csr__io_counters_5_eventSel csr__io_csr_stall csr__io_customCSRs_0_value
    //     csr__io_decode_0_fp_illegal csr__io_decode_1_fp_illegal csr__io_fcsr_rm csr__io_interrupt
    //     csr__io_interrupt_cause csr__io_pmp_0_addr csr__io_pmp_0_cfg_a csr__io_pmp_0_cfg_l csr__io_pmp_0_cfg_r
    //     csr__io_pmp_0_cfg_w csr__io_pmp_0_cfg_x csr__io_pmp_0_mask csr__io_pmp_1_addr csr__io_pmp_1_cfg_a
    //     csr__io_pmp_1_cfg_l csr__io_pmp_1_cfg_r csr__io_pmp_1_cfg_w csr__io_pmp_1_cfg_x csr__io_pmp_1_mask
    //     csr__io_pmp_2_addr csr__io_pmp_2_cfg_a csr__io_pmp_2_cfg_l csr__io_pmp_2_cfg_r csr__io_pmp_2_cfg_w
    //     csr__io_pmp_2_cfg_x csr__io_pmp_2_mask csr__io_pmp_3_addr csr__io_pmp_3_cfg_a csr__io_pmp_3_cfg_l
    //     csr__io_pmp_3_cfg_r csr__io_pmp_3_cfg_w csr__io_pmp_3_cfg_x csr__io_pmp_3_mask csr__io_pmp_4_addr
    //     csr__io_pmp_4_cfg_a csr__io_pmp_4_cfg_l csr__io_pmp_4_cfg_r csr__io_pmp_4_cfg_w csr__io_pmp_4_cfg_x
    //     csr__io_pmp_4_mask csr__io_pmp_5_addr csr__io_pmp_5_cfg_a csr__io_pmp_5_cfg_l csr__io_pmp_5_cfg_r
    //     csr__io_pmp_5_cfg_w csr__io_pmp_5_cfg_x csr__io_pmp_5_mask csr__io_pmp_6_addr csr__io_pmp_6_cfg_a
    //     csr__io_pmp_6_cfg_l csr__io_pmp_6_cfg_r csr__io_pmp_6_cfg_w csr__io_pmp_6_cfg_x csr__io_pmp_6_mask
    //     csr__io_pmp_7_addr csr__io_pmp_7_cfg_a csr__io_pmp_7_cfg_l csr__io_pmp_7_cfg_r csr__io_pmp_7_cfg_w
    //     csr__io_pmp_7_cfg_x csr__io_pmp_7_mask csr__io_ptbr_mode csr__io_ptbr_ppn csr__io_rw_rdata
    //     csr__io_singleStep csr__io_status_debug csr__io_status_dprv csr__io_status_mxr csr__io_status_prv
    //     csr__io_status_sum fp_rename_stage__io_ren2_uops_0_pdst fp_rename_stage__io_ren2_uops_0_prs1
    //     fp_rename_stage__io_ren2_uops_0_prs1_busy fp_rename_stage__io_ren2_uops_0_prs2
    //     fp_rename_stage__io_ren2_uops_0_prs2_busy fp_rename_stage__io_ren2_uops_0_prs3
    //     fp_rename_stage__io_ren2_uops_0_prs3_busy fp_rename_stage__io_ren2_uops_0_stale_pdst
    //     fp_rename_stage__io_ren2_uops_1_pdst fp_rename_stage__io_ren_stalls_0 fp_rename_stage__io_ren_stalls_1
    //     int_issue_unit__io_dis_uops_0_ready int_issue_unit__io_dis_uops_1_ready io_hartid
    //     io_ifu_fetchpacket_bits_uops_0_bits_bp_debug_if io_ifu_fetchpacket_bits_uops_0_bits_bp_xcpt_if
    //     io_ifu_fetchpacket_bits_uops_0_bits_debug_fsrc io_ifu_fetchpacket_bits_uops_0_bits_debug_inst
    //     io_ifu_fetchpacket_bits_uops_0_bits_debug_pc io_ifu_fetchpacket_bits_uops_0_bits_edge_inst
    //     io_ifu_fetchpacket_bits_uops_0_bits_ftq_idx io_ifu_fetchpacket_bits_uops_0_bits_inst
    //     io_ifu_fetchpacket_bits_uops_0_bits_is_rvc io_ifu_fetchpacket_bits_uops_0_bits_is_sfb
    //     io_ifu_fetchpacket_bits_uops_0_bits_pc_lob io_ifu_fetchpacket_bits_uops_0_bits_taken
    //     io_ifu_fetchpacket_bits_uops_0_bits_xcpt_ae_if io_ifu_fetchpacket_bits_uops_0_bits_xcpt_pf_if
    //     io_ifu_fetchpacket_bits_uops_0_valid io_ifu_fetchpacket_bits_uops_1_bits_bp_debug_if
    //     io_ifu_fetchpacket_bits_uops_1_bits_bp_xcpt_if io_ifu_fetchpacket_bits_uops_1_bits_debug_fsrc
    //     io_ifu_fetchpacket_bits_uops_1_bits_debug_inst io_ifu_fetchpacket_bits_uops_1_bits_debug_pc
    //     io_ifu_fetchpacket_bits_uops_1_bits_edge_inst io_ifu_fetchpacket_bits_uops_1_bits_ftq_idx
    //     io_ifu_fetchpacket_bits_uops_1_bits_inst io_ifu_fetchpacket_bits_uops_1_bits_is_rvc
    //     io_ifu_fetchpacket_bits_uops_1_bits_is_sfb io_ifu_fetchpacket_bits_uops_1_bits_pc_lob
    //     io_ifu_fetchpacket_bits_uops_1_bits_taken io_ifu_fetchpacket_bits_uops_1_bits_xcpt_ae_if
    //     io_ifu_fetchpacket_bits_uops_1_bits_xcpt_pf_if io_ifu_fetchpacket_bits_uops_1_valid
    //     io_ifu_fetchpacket_valid io_ifu_get_pc_0_com_pc io_ifu_get_pc_0_entry_cfi_idx_bits
    //     io_ifu_get_pc_0_entry_cfi_idx_valid io_ifu_get_pc_0_entry_ras_idx io_ifu_get_pc_0_entry_start_bank
    //     io_ifu_get_pc_0_next_pc io_ifu_get_pc_0_next_val io_ifu_get_pc_0_pc io_ifu_get_pc_1_entry_br_mask
    //     io_ifu_get_pc_1_entry_cfi_idx_bits io_ifu_get_pc_1_entry_cfi_is_call io_ifu_get_pc_1_entry_cfi_is_ret
    //     io_ifu_get_pc_1_entry_start_bank io_ifu_get_pc_1_ghist_current_saw_branch_not_taken
    //     io_ifu_get_pc_1_ghist_new_saw_branch_not_taken io_ifu_get_pc_1_ghist_new_saw_branch_taken
    //     io_ifu_get_pc_1_ghist_old_history io_ifu_get_pc_1_ghist_ras_idx io_ifu_get_pc_1_pc io_interrupts_debug
    //     io_interrupts_meip io_interrupts_msip io_interrupts_mtip io_interrupts_seip io_lsu_clr_bsy_0_bits
    //     io_lsu_clr_bsy_0_valid io_lsu_clr_bsy_1_bits io_lsu_clr_bsy_1_valid io_lsu_dis_ldq_idx_0
    //     io_lsu_dis_stq_idx_0 io_lsu_fencei_rdy io_lsu_fp_stdata_ready io_lsu_ldq_full_0 io_lsu_lxcpt_bits_badvaddr
    //     io_lsu_lxcpt_bits_cause io_lsu_lxcpt_bits_uop_br_mask io_lsu_lxcpt_bits_uop_rob_idx io_lsu_lxcpt_valid
    //     io_lsu_perf_release io_lsu_perf_tlbMiss io_lsu_spec_ld_wakeup_0_bits io_lsu_spec_ld_wakeup_0_valid
    //     io_lsu_stq_full_0 io_ptw_perf_l2miss mem_issue_unit__io_dis_uops_0_ready
    //     mem_issue_unit__io_dis_uops_1_ready mem_issue_unit__io_iss_uops_0_bp_debug_if
    //     mem_issue_unit__io_iss_uops_0_bp_xcpt_if mem_issue_unit__io_iss_uops_0_br_mask
    //     mem_issue_unit__io_iss_uops_0_br_tag mem_issue_unit__io_iss_uops_0_bypassable
    //     mem_issue_unit__io_iss_uops_0_csr_addr mem_issue_unit__io_iss_uops_0_debug_fsrc
    //     mem_issue_unit__io_iss_uops_0_debug_inst mem_issue_unit__io_iss_uops_0_debug_pc
    //     mem_issue_unit__io_iss_uops_0_debug_tsrc mem_issue_unit__io_iss_uops_0_dst_rtype
    //     mem_issue_unit__io_iss_uops_0_edge_inst mem_issue_unit__io_iss_uops_0_exc_cause
    //     mem_issue_unit__io_iss_uops_0_exception mem_issue_unit__io_iss_uops_0_flush_on_commit
    //     mem_issue_unit__io_iss_uops_0_fp_single mem_issue_unit__io_iss_uops_0_fp_val
    //     mem_issue_unit__io_iss_uops_0_frs3_en mem_issue_unit__io_iss_uops_0_ftq_idx
    //     mem_issue_unit__io_iss_uops_0_fu_code mem_issue_unit__io_iss_uops_0_imm_packed
    //     mem_issue_unit__io_iss_uops_0_inst mem_issue_unit__io_iss_uops_0_iq_type
    //     mem_issue_unit__io_iss_uops_0_is_amo mem_issue_unit__io_iss_uops_0_is_br
    //     mem_issue_unit__io_iss_uops_0_is_fence mem_issue_unit__io_iss_uops_0_is_fencei
    //     mem_issue_unit__io_iss_uops_0_is_jal mem_issue_unit__io_iss_uops_0_is_jalr
    //     mem_issue_unit__io_iss_uops_0_is_rvc mem_issue_unit__io_iss_uops_0_is_sfb
    //     mem_issue_unit__io_iss_uops_0_is_sys_pc2epc mem_issue_unit__io_iss_uops_0_is_unique
    //     mem_issue_unit__io_iss_uops_0_iw_p1_poisoned mem_issue_unit__io_iss_uops_0_iw_p2_poisoned
    //     mem_issue_unit__io_iss_uops_0_iw_state mem_issue_unit__io_iss_uops_0_ldq_idx
    //     mem_issue_unit__io_iss_uops_0_ldst mem_issue_unit__io_iss_uops_0_ldst_is_rs1
    //     mem_issue_unit__io_iss_uops_0_ldst_val mem_issue_unit__io_iss_uops_0_lrs1
    //     mem_issue_unit__io_iss_uops_0_lrs1_rtype mem_issue_unit__io_iss_uops_0_lrs2
    //     mem_issue_unit__io_iss_uops_0_lrs2_rtype mem_issue_unit__io_iss_uops_0_lrs3
    //     mem_issue_unit__io_iss_uops_0_mem_cmd mem_issue_unit__io_iss_uops_0_mem_signed
    //     mem_issue_unit__io_iss_uops_0_mem_size mem_issue_unit__io_iss_uops_0_pc_lob
    //     mem_issue_unit__io_iss_uops_0_pdst mem_issue_unit__io_iss_uops_0_ppred
    //     mem_issue_unit__io_iss_uops_0_ppred_busy mem_issue_unit__io_iss_uops_0_prs1
    //     mem_issue_unit__io_iss_uops_0_prs1_busy mem_issue_unit__io_iss_uops_0_prs2
    //     mem_issue_unit__io_iss_uops_0_prs2_busy mem_issue_unit__io_iss_uops_0_prs3
    //     mem_issue_unit__io_iss_uops_0_prs3_busy mem_issue_unit__io_iss_uops_0_rob_idx
    //     mem_issue_unit__io_iss_uops_0_rxq_idx mem_issue_unit__io_iss_uops_0_stale_pdst
    //     mem_issue_unit__io_iss_uops_0_stq_idx mem_issue_unit__io_iss_uops_0_taken
    //     mem_issue_unit__io_iss_uops_0_uopc mem_issue_unit__io_iss_uops_0_uses_ldq
    //     mem_issue_unit__io_iss_uops_0_uses_stq mem_issue_unit__io_iss_uops_0_xcpt_ae_if
    //     mem_issue_unit__io_iss_uops_0_xcpt_ma_if mem_issue_unit__io_iss_uops_0_xcpt_pf_if
    //     mem_issue_unit__io_iss_valids_0 rename_stage__io_ren2_mask_0 rename_stage__io_ren2_mask_1
    //     rename_stage__io_ren2_uops_0_bp_debug_if rename_stage__io_ren2_uops_0_bp_xcpt_if
    //     rename_stage__io_ren2_uops_0_br_mask rename_stage__io_ren2_uops_0_br_tag
    //     rename_stage__io_ren2_uops_0_bypassable rename_stage__io_ren2_uops_0_csr_addr
    //     rename_stage__io_ren2_uops_0_ctrl_br_type rename_stage__io_ren2_uops_0_ctrl_csr_cmd
    //     rename_stage__io_ren2_uops_0_ctrl_fcn_dw rename_stage__io_ren2_uops_0_ctrl_imm_sel
    //     rename_stage__io_ren2_uops_0_ctrl_is_load rename_stage__io_ren2_uops_0_ctrl_is_sta
    //     rename_stage__io_ren2_uops_0_ctrl_is_std rename_stage__io_ren2_uops_0_ctrl_op1_sel
    //     rename_stage__io_ren2_uops_0_ctrl_op2_sel rename_stage__io_ren2_uops_0_ctrl_op_fcn
    //     rename_stage__io_ren2_uops_0_debug_fsrc rename_stage__io_ren2_uops_0_debug_inst
    //     rename_stage__io_ren2_uops_0_debug_pc rename_stage__io_ren2_uops_0_debug_tsrc
    //     rename_stage__io_ren2_uops_0_dst_rtype rename_stage__io_ren2_uops_0_edge_inst
    //     rename_stage__io_ren2_uops_0_exc_cause rename_stage__io_ren2_uops_0_exception
    //     rename_stage__io_ren2_uops_0_flush_on_commit rename_stage__io_ren2_uops_0_fp_single
    //     rename_stage__io_ren2_uops_0_fp_val rename_stage__io_ren2_uops_0_frs3_en
    //     rename_stage__io_ren2_uops_0_ftq_idx rename_stage__io_ren2_uops_0_fu_code
    //     rename_stage__io_ren2_uops_0_imm_packed rename_stage__io_ren2_uops_0_inst
    //     rename_stage__io_ren2_uops_0_iq_type rename_stage__io_ren2_uops_0_is_amo
    //     rename_stage__io_ren2_uops_0_is_br rename_stage__io_ren2_uops_0_is_fence
    //     rename_stage__io_ren2_uops_0_is_fencei rename_stage__io_ren2_uops_0_is_jal
    //     rename_stage__io_ren2_uops_0_is_jalr rename_stage__io_ren2_uops_0_is_rvc
    //     rename_stage__io_ren2_uops_0_is_sfb rename_stage__io_ren2_uops_0_is_sys_pc2epc
    //     rename_stage__io_ren2_uops_0_is_unique rename_stage__io_ren2_uops_0_iw_p1_poisoned
    //     rename_stage__io_ren2_uops_0_iw_p2_poisoned rename_stage__io_ren2_uops_0_iw_state
    //     rename_stage__io_ren2_uops_0_ldst rename_stage__io_ren2_uops_0_ldst_is_rs1
    //     rename_stage__io_ren2_uops_0_ldst_val rename_stage__io_ren2_uops_0_lrs1
    //     rename_stage__io_ren2_uops_0_lrs1_rtype rename_stage__io_ren2_uops_0_lrs2
    //     rename_stage__io_ren2_uops_0_lrs2_rtype rename_stage__io_ren2_uops_0_lrs3
    //     rename_stage__io_ren2_uops_0_mem_cmd rename_stage__io_ren2_uops_0_mem_signed
    //     rename_stage__io_ren2_uops_0_mem_size rename_stage__io_ren2_uops_0_pc_lob
    //     rename_stage__io_ren2_uops_0_pdst rename_stage__io_ren2_uops_0_prs1 rename_stage__io_ren2_uops_0_prs1_busy
    //     rename_stage__io_ren2_uops_0_prs2 rename_stage__io_ren2_uops_0_prs2_busy
    //     rename_stage__io_ren2_uops_0_rxq_idx rename_stage__io_ren2_uops_0_stale_pdst
    //     rename_stage__io_ren2_uops_0_taken rename_stage__io_ren2_uops_0_uopc rename_stage__io_ren2_uops_0_uses_ldq
    //     rename_stage__io_ren2_uops_0_uses_stq rename_stage__io_ren2_uops_0_xcpt_ae_if
    //     rename_stage__io_ren2_uops_0_xcpt_ma_if rename_stage__io_ren2_uops_0_xcpt_pf_if
    //     rename_stage__io_ren2_uops_1_bp_debug_if rename_stage__io_ren2_uops_1_bp_xcpt_if
    //     rename_stage__io_ren2_uops_1_br_mask rename_stage__io_ren2_uops_1_br_tag
    //     rename_stage__io_ren2_uops_1_bypassable rename_stage__io_ren2_uops_1_csr_addr
    //     rename_stage__io_ren2_uops_1_ctrl_br_type rename_stage__io_ren2_uops_1_ctrl_csr_cmd
    //     rename_stage__io_ren2_uops_1_ctrl_fcn_dw rename_stage__io_ren2_uops_1_ctrl_imm_sel
    //     rename_stage__io_ren2_uops_1_ctrl_is_load rename_stage__io_ren2_uops_1_ctrl_is_sta
    //     rename_stage__io_ren2_uops_1_ctrl_is_std rename_stage__io_ren2_uops_1_ctrl_op1_sel
    //     rename_stage__io_ren2_uops_1_ctrl_op2_sel rename_stage__io_ren2_uops_1_ctrl_op_fcn
    //     rename_stage__io_ren2_uops_1_debug_fsrc rename_stage__io_ren2_uops_1_debug_inst
    //     rename_stage__io_ren2_uops_1_debug_pc rename_stage__io_ren2_uops_1_debug_tsrc
    //     rename_stage__io_ren2_uops_1_dst_rtype rename_stage__io_ren2_uops_1_edge_inst
    //     rename_stage__io_ren2_uops_1_exc_cause rename_stage__io_ren2_uops_1_exception
    //     rename_stage__io_ren2_uops_1_flush_on_commit rename_stage__io_ren2_uops_1_fp_single
    //     rename_stage__io_ren2_uops_1_fp_val rename_stage__io_ren2_uops_1_frs3_en
    //     rename_stage__io_ren2_uops_1_ftq_idx rename_stage__io_ren2_uops_1_fu_code
    //     rename_stage__io_ren2_uops_1_imm_packed rename_stage__io_ren2_uops_1_inst
    //     rename_stage__io_ren2_uops_1_iq_type rename_stage__io_ren2_uops_1_is_amo
    //     rename_stage__io_ren2_uops_1_is_br rename_stage__io_ren2_uops_1_is_fence
    //     rename_stage__io_ren2_uops_1_is_fencei rename_stage__io_ren2_uops_1_is_jal
    //     rename_stage__io_ren2_uops_1_is_jalr rename_stage__io_ren2_uops_1_is_rvc
    //     rename_stage__io_ren2_uops_1_is_sfb rename_stage__io_ren2_uops_1_is_sys_pc2epc
    //     rename_stage__io_ren2_uops_1_is_unique rename_stage__io_ren2_uops_1_iw_p1_poisoned
    //     rename_stage__io_ren2_uops_1_iw_p2_poisoned rename_stage__io_ren2_uops_1_iw_state
    //     rename_stage__io_ren2_uops_1_ldst rename_stage__io_ren2_uops_1_ldst_is_rs1
    //     rename_stage__io_ren2_uops_1_ldst_val rename_stage__io_ren2_uops_1_lrs1
    //     rename_stage__io_ren2_uops_1_lrs1_rtype rename_stage__io_ren2_uops_1_lrs2
    //     rename_stage__io_ren2_uops_1_lrs2_rtype rename_stage__io_ren2_uops_1_lrs3
    //     rename_stage__io_ren2_uops_1_mem_cmd rename_stage__io_ren2_uops_1_mem_signed
    //     rename_stage__io_ren2_uops_1_mem_size rename_stage__io_ren2_uops_1_pc_lob
    //     rename_stage__io_ren2_uops_1_pdst rename_stage__io_ren2_uops_1_rxq_idx rename_stage__io_ren2_uops_1_taken
    //     rename_stage__io_ren2_uops_1_uopc rename_stage__io_ren2_uops_1_uses_ldq
    //     rename_stage__io_ren2_uops_1_uses_stq rename_stage__io_ren2_uops_1_xcpt_ae_if
    //     rename_stage__io_ren2_uops_1_xcpt_ma_if rename_stage__io_ren2_uops_1_xcpt_pf_if
    //     rename_stage__io_ren_stalls_0 rename_stage__io_ren_stalls_1 reset rob__io_com_load_is_at_rob_head
    //     rob__io_com_xcpt_bits_badvaddr rob__io_com_xcpt_bits_cause rob__io_com_xcpt_bits_edge_inst
    //     rob__io_com_xcpt_bits_ftq_idx rob__io_com_xcpt_bits_pc_lob rob__io_com_xcpt_valid
    //     rob__io_commit_arch_valids_0 rob__io_commit_arch_valids_1 rob__io_commit_fflags_bits
    //     rob__io_commit_fflags_valid rob__io_commit_rbk_valids_0 rob__io_commit_rbk_valids_1
    //     rob__io_commit_rollback rob__io_commit_uops_0_debug_fsrc rob__io_commit_uops_0_dst_rtype
    //     rob__io_commit_uops_0_ftq_idx rob__io_commit_uops_0_is_br rob__io_commit_uops_0_is_fencei
    //     rob__io_commit_uops_0_is_jal rob__io_commit_uops_0_is_jalr rob__io_commit_uops_0_ldst
    //     rob__io_commit_uops_0_ldst_val rob__io_commit_uops_0_pdst rob__io_commit_uops_0_stale_pdst
    //     rob__io_commit_uops_0_uses_ldq rob__io_commit_uops_0_uses_stq rob__io_commit_uops_1_debug_fsrc
    //     rob__io_commit_uops_1_dst_rtype rob__io_commit_uops_1_ftq_idx rob__io_commit_uops_1_is_br
    //     rob__io_commit_uops_1_is_fencei rob__io_commit_uops_1_is_jal rob__io_commit_uops_1_is_jalr
    //     rob__io_commit_uops_1_ldst rob__io_commit_uops_1_ldst_val rob__io_commit_uops_1_pdst
    //     rob__io_commit_uops_1_stale_pdst rob__io_commit_uops_1_uses_ldq rob__io_commit_uops_1_uses_stq
    //     rob__io_commit_valids_0 rob__io_commit_valids_1 rob__io_empty rob__io_flush_bits_edge_inst
    //     rob__io_flush_bits_flush_typ rob__io_flush_bits_ftq_idx rob__io_flush_bits_is_rvc
    //     rob__io_flush_bits_pc_lob rob__io_flush_frontend rob__io_flush_valid rob__io_ready rob__io_rob_head_idx
    //     rob__io_rob_tail_idx
    using namespace boom;
    oldest_branch(in, q, t);
    frontend(in, q, t, out);
    out.fp_rename_stage__io_kill = out.rename_stage__io_kill = t.redirect_flush;

    // core.scala:444 Decode and speculative branch-tag allocation.
    auto& dec0 = t.dec_uops[0];
    auto& dec1 = t.dec_uops[1];
    BoomCore_glue_io::load_io_ifu_fetchpacket_bits_uops_0_bits(in, dec0);
    BoomCore_glue_io::load_io_ifu_fetchpacket_bits_uops_1_bits(in, dec1);
    for (auto& uop : t.dec_uops) decode(uop, in.csr__io_interrupt, in.csr__io_interrupt_cause);
    out.csr__io_decode_0_inst = dec0.inst;
    out.csr__io_decode_1_inst = dec1.inst;
    if (in.io_ifu_fetchpacket_valid) {
      t.dec_valids = (in.io_ifu_fetchpacket_bits_uops_0_valid | (in.io_ifu_fetchpacket_bits_uops_1_valid << 1)) &
        ~q.dec_finished_mask;
    }
    const bool branch0 = !chisel::bit(q.dec_finished_mask, 0) && allocate_brtag(dec0);
    const bool branch1 = !chisel::bit(q.dec_finished_mask, 1) && allocate_brtag(dec1);
    const auto full_mask = chisel::low_mask(boom_cfg::kMaxBrCount);
    const auto allocated = q.branch_mask | (branch0 ? chisel::onehot(t.tag0) : 0);
    t.tag1 = branch_tag(allocated);
    t.branch_full = (branch0 && q.branch_mask == full_mask) | ((branch1 && allocated == full_mask) << 1);
    dec0.br_tag = t.tag0;
    dec1.br_tag = t.tag1;
    out.rename_stage__io_dec_uops_0_bp_debug_if = dec0.bp_debug_if;
    out.rename_stage__io_dec_uops_0_bp_xcpt_if = dec0.bp_xcpt_if;
    out.rename_stage__io_dec_uops_0_bypassable = dec0.bypassable;
    out.rename_stage__io_dec_uops_0_debug_fsrc = dec0.debug_fsrc;
    out.rename_stage__io_dec_uops_0_debug_inst = dec0.debug_inst;
    out.rename_stage__io_dec_uops_0_debug_pc = dec0.debug_pc;
    out.rename_stage__io_dec_uops_0_dst_rtype = dec0.dst_rtype;
    out.rename_stage__io_dec_uops_0_edge_inst = dec0.edge_inst;
    out.rename_stage__io_dec_uops_0_exc_cause = dec0.exc_cause;
    out.rename_stage__io_dec_uops_0_fp_single = dec0.fp_single;
    out.rename_stage__io_dec_uops_0_fp_val = dec0.fp_val;
    out.rename_stage__io_dec_uops_0_frs3_en = dec0.frs3_en;
    out.rename_stage__io_dec_uops_0_ftq_idx = dec0.ftq_idx;
    out.rename_stage__io_dec_uops_0_fu_code = dec0.fu_code;
    out.rename_stage__io_dec_uops_0_imm_packed = dec0.imm_packed;
    out.rename_stage__io_dec_uops_0_inst = dec0.inst;
    out.rename_stage__io_dec_uops_0_iq_type = dec0.iq_type;
    out.rename_stage__io_dec_uops_0_is_amo = dec0.is_amo;
    out.rename_stage__io_dec_uops_0_is_br = dec0.is_br;
    out.rename_stage__io_dec_uops_0_is_fence = dec0.is_fence;
    out.rename_stage__io_dec_uops_0_is_fencei = dec0.is_fencei;
    out.rename_stage__io_dec_uops_0_is_jal = dec0.is_jal;
    out.rename_stage__io_dec_uops_0_is_jalr = dec0.is_jalr;
    out.rename_stage__io_dec_uops_0_is_rvc = dec0.is_rvc;
    out.rename_stage__io_dec_uops_0_is_sfb = dec0.is_sfb;
    out.rename_stage__io_dec_uops_0_is_sys_pc2epc = dec0.is_sys_pc2epc;
    out.rename_stage__io_dec_uops_0_is_unique = dec0.is_unique;
    out.rename_stage__io_dec_uops_0_ldst = dec0.ldst;
    out.rename_stage__io_dec_uops_0_ldst_val = dec0.ldst_val;
    out.rename_stage__io_dec_uops_0_lrs1 = dec0.lrs1;
    out.rename_stage__io_dec_uops_0_lrs1_rtype = dec0.lrs1_rtype;
    out.rename_stage__io_dec_uops_0_lrs2 = dec0.lrs2;
    out.rename_stage__io_dec_uops_0_lrs2_rtype = dec0.lrs2_rtype;
    out.rename_stage__io_dec_uops_0_lrs3 = dec0.lrs3;
    out.rename_stage__io_dec_uops_0_mem_cmd = dec0.mem_cmd;
    out.rename_stage__io_dec_uops_0_mem_signed = dec0.mem_signed;
    out.rename_stage__io_dec_uops_0_mem_size = dec0.mem_size;
    out.rename_stage__io_dec_uops_0_pc_lob = dec0.pc_lob;
    out.rename_stage__io_dec_uops_0_taken = dec0.taken;
    out.rename_stage__io_dec_uops_0_uopc = dec0.uopc;
    out.rename_stage__io_dec_uops_0_uses_ldq = dec0.uses_ldq;
    out.rename_stage__io_dec_uops_0_uses_stq = dec0.uses_stq;
    out.rename_stage__io_dec_uops_0_xcpt_ae_if = dec0.xcpt_ae_if;
    out.rename_stage__io_dec_uops_0_xcpt_pf_if = dec0.xcpt_pf_if;
    out.rename_stage__io_dec_uops_1_bp_debug_if = dec1.bp_debug_if;
    out.rename_stage__io_dec_uops_1_bp_xcpt_if = dec1.bp_xcpt_if;
    out.rename_stage__io_dec_uops_1_br_tag = dec1.br_tag;
    out.rename_stage__io_dec_uops_1_bypassable = dec1.bypassable;
    out.rename_stage__io_dec_uops_1_debug_fsrc = dec1.debug_fsrc;
    out.rename_stage__io_dec_uops_1_debug_inst = dec1.debug_inst;
    out.rename_stage__io_dec_uops_1_debug_pc = dec1.debug_pc;
    out.rename_stage__io_dec_uops_1_dst_rtype = dec1.dst_rtype;
    out.rename_stage__io_dec_uops_1_edge_inst = dec1.edge_inst;
    out.rename_stage__io_dec_uops_1_exc_cause = dec1.exc_cause;
    out.rename_stage__io_dec_uops_1_fp_single = dec1.fp_single;
    out.rename_stage__io_dec_uops_1_fp_val = dec1.fp_val;
    out.rename_stage__io_dec_uops_1_frs3_en = dec1.frs3_en;
    out.rename_stage__io_dec_uops_1_ftq_idx = dec1.ftq_idx;
    out.rename_stage__io_dec_uops_1_fu_code = dec1.fu_code;
    out.rename_stage__io_dec_uops_1_imm_packed = dec1.imm_packed;
    out.rename_stage__io_dec_uops_1_inst = dec1.inst;
    out.rename_stage__io_dec_uops_1_iq_type = dec1.iq_type;
    out.rename_stage__io_dec_uops_1_is_amo = dec1.is_amo;
    out.rename_stage__io_dec_uops_1_is_br = dec1.is_br;
    out.rename_stage__io_dec_uops_1_is_fence = dec1.is_fence;
    out.rename_stage__io_dec_uops_1_is_fencei = dec1.is_fencei;
    out.rename_stage__io_dec_uops_1_is_jal = dec1.is_jal;
    out.rename_stage__io_dec_uops_1_is_jalr = dec1.is_jalr;
    out.rename_stage__io_dec_uops_1_is_rvc = dec1.is_rvc;
    out.rename_stage__io_dec_uops_1_is_sfb = dec1.is_sfb;
    out.rename_stage__io_dec_uops_1_is_sys_pc2epc = dec1.is_sys_pc2epc;
    out.rename_stage__io_dec_uops_1_is_unique = dec1.is_unique;
    out.rename_stage__io_dec_uops_1_ldst = dec1.ldst;
    out.rename_stage__io_dec_uops_1_ldst_val = dec1.ldst_val;
    out.rename_stage__io_dec_uops_1_lrs1 = dec1.lrs1;
    out.rename_stage__io_dec_uops_1_lrs1_rtype = dec1.lrs1_rtype;
    out.rename_stage__io_dec_uops_1_lrs2 = dec1.lrs2;
    out.rename_stage__io_dec_uops_1_lrs2_rtype = dec1.lrs2_rtype;
    out.rename_stage__io_dec_uops_1_lrs3 = dec1.lrs3;
    out.rename_stage__io_dec_uops_1_mem_cmd = dec1.mem_cmd;
    out.rename_stage__io_dec_uops_1_mem_signed = dec1.mem_signed;
    out.rename_stage__io_dec_uops_1_mem_size = dec1.mem_size;
    out.rename_stage__io_dec_uops_1_pc_lob = dec1.pc_lob;
    out.rename_stage__io_dec_uops_1_taken = dec1.taken;
    out.rename_stage__io_dec_uops_1_uopc = dec1.uopc;
    out.rename_stage__io_dec_uops_1_uses_ldq = dec1.uses_ldq;
    out.rename_stage__io_dec_uops_1_uses_stq = dec1.uses_stq;
    out.rename_stage__io_dec_uops_1_xcpt_ae_if = dec1.xcpt_ae_if;
    out.rename_stage__io_dec_uops_1_xcpt_pf_if = dec1.xcpt_pf_if;
    out.fp_rename_stage__io_dec_uops_0_dst_rtype = dec0.dst_rtype;
    out.fp_rename_stage__io_dec_uops_0_frs3_en = dec0.frs3_en;
    out.fp_rename_stage__io_dec_uops_0_is_br = dec0.is_br;
    out.fp_rename_stage__io_dec_uops_0_is_jalr = dec0.is_jalr;
    out.fp_rename_stage__io_dec_uops_0_is_sfb = dec0.is_sfb;
    out.fp_rename_stage__io_dec_uops_0_ldst = dec0.ldst;
    out.fp_rename_stage__io_dec_uops_0_ldst_val = dec0.ldst_val;
    out.fp_rename_stage__io_dec_uops_0_lrs1 = dec0.lrs1;
    out.fp_rename_stage__io_dec_uops_0_lrs1_rtype = dec0.lrs1_rtype;
    out.fp_rename_stage__io_dec_uops_0_lrs2 = dec0.lrs2;
    out.fp_rename_stage__io_dec_uops_0_lrs2_rtype = dec0.lrs2_rtype;
    out.fp_rename_stage__io_dec_uops_0_lrs3 = dec0.lrs3;
    out.fp_rename_stage__io_dec_uops_1_br_tag = dec1.br_tag;
    out.fp_rename_stage__io_dec_uops_1_dst_rtype = dec1.dst_rtype;
    out.fp_rename_stage__io_dec_uops_1_frs3_en = dec1.frs3_en;
    out.fp_rename_stage__io_dec_uops_1_is_br = dec1.is_br;
    out.fp_rename_stage__io_dec_uops_1_is_jalr = dec1.is_jalr;
    out.fp_rename_stage__io_dec_uops_1_is_sfb = dec1.is_sfb;
    out.fp_rename_stage__io_dec_uops_1_ldst = dec1.ldst;
    out.fp_rename_stage__io_dec_uops_1_ldst_val = dec1.ldst_val;
    out.fp_rename_stage__io_dec_uops_1_lrs1 = dec1.lrs1;
    out.fp_rename_stage__io_dec_uops_1_lrs1_rtype = dec1.lrs1_rtype;
    out.fp_rename_stage__io_dec_uops_1_lrs2 = dec1.lrs2;
    out.fp_rename_stage__io_dec_uops_1_lrs2_rtype = dec1.lrs2_rtype;
    out.fp_rename_stage__io_dec_uops_1_lrs3 = dec1.lrs3;

    // core.scala:599 Dispatch lane 0 and lane 1's early payload fields.
    MicroOp dis0{}, fp0{}, dis1{};
    BoomCore_glue_io::load_rename_stage__io_ren2_uops_0(in, dis0);
    BoomCore_glue_io::load_fp_rename_stage__io_ren2_uops_0(in, fp0);
    merge_rename(dis0, fp0);
    dis0.ldq_idx = in.io_lsu_dis_ldq_idx_0;
    dis0.stq_idx = in.io_lsu_dis_stq_idx_0;
    dis0.rob_idx = in.rob__io_rob_tail_idx & ~(boom_cfg::kDecodeWidth - 1);
    load_dispatch_lane1_early(in, dis1);
    dis1.rob_idx = dis0.rob_idx + 1;
    dis1.pdst = dis1.dst_rtype == RT_FLT ? in.fp_rename_stage__io_ren2_uops_1_pdst : dis1.dst_rtype == RT_FIX ? dis1.pdst : 0;
    const bool drain0 = wait_for_empty_pipeline(in, dis0.is_unique, false);
    const bool drain1 = wait_for_empty_pipeline(in, dis1.is_unique, in.rename_stage__io_ren2_mask_0);
    out.io_lsu_fence_dmem = (in.rename_stage__io_ren2_mask_0 && drain0) || (in.rename_stage__io_ren2_mask_1 && drain1);
    t.dis_stall = in.rename_stage__io_ren2_mask_0 && dispatch_hazard(in, q, t,
      in.rename_stage__io_ren_stalls_0 || in.fp_rename_stage__io_ren_stalls_0 ||
        (in.io_lsu_ldq_full_0 && dis0.uses_ldq) || (in.io_lsu_stq_full_0 && dis0.uses_stq),
      in.FpPipeline__io_dis_uops_0_ready && in.int_issue_unit__io_dis_uops_0_ready && in.mem_issue_unit__io_dis_uops_0_ready,
      drain0, false);
    const bool fire = in.rename_stage__io_ren2_mask_0 && !t.dis_stall;
    t.dis_fire = fire;
    out.fp_rename_stage__io_dis_fire_0 = out.rename_stage__io_dis_fire_0 = out.rob__io_enq_valids_0 = out.io_lsu_dis_uops_0_valid = fire;
    out.FpPipeline__io_dis_uops_0_valid = fire && (dis0.iq_type & IQT_FP);
    out.int_issue_unit__io_dis_uops_0_valid = fire && (dis0.iq_type & IQT_INT);
    out.mem_issue_unit__io_dis_uops_0_valid = fire && (dis0.iq_type & IQT_MEM);
    BoomCore_glue_io::store_FpPipeline__io_dis_uops_0_bits(out, dis0);
    BoomCore_glue_io::store_int_issue_unit__io_dis_uops_0_bits(out, dis0);
    BoomCore_glue_io::store_mem_issue_unit__io_dis_uops_0_bits(out, dis0);
    BoomCore_glue_io::store_io_lsu_dis_uops_0_bits(out, dis0);
    BoomCore_glue_io::store_rob__io_enq_uops_0(out, dis0);
    out.FpPipeline__io_dis_uops_1_bits_bp_debug_if = dis1.bp_debug_if;
    out.FpPipeline__io_dis_uops_1_bits_bp_xcpt_if = dis1.bp_xcpt_if;
    out.FpPipeline__io_dis_uops_1_bits_br_mask = dis1.br_mask;
    out.FpPipeline__io_dis_uops_1_bits_br_tag = dis1.br_tag;
    out.FpPipeline__io_dis_uops_1_bits_bypassable = dis1.bypassable;
    out.FpPipeline__io_dis_uops_1_bits_csr_addr = dis1.csr_addr;
    out.FpPipeline__io_dis_uops_1_bits_debug_fsrc = dis1.debug_fsrc;
    out.FpPipeline__io_dis_uops_1_bits_debug_inst = dis1.debug_inst;
    out.FpPipeline__io_dis_uops_1_bits_debug_pc = dis1.debug_pc;
    out.FpPipeline__io_dis_uops_1_bits_debug_tsrc = dis1.debug_tsrc;
    out.FpPipeline__io_dis_uops_1_bits_dst_rtype = dis1.dst_rtype;
    out.FpPipeline__io_dis_uops_1_bits_edge_inst = dis1.edge_inst;
    out.FpPipeline__io_dis_uops_1_bits_exc_cause = dis1.exc_cause;
    out.FpPipeline__io_dis_uops_1_bits_exception = dis1.exception;
    out.FpPipeline__io_dis_uops_1_bits_flush_on_commit = dis1.flush_on_commit;
    out.FpPipeline__io_dis_uops_1_bits_fp_single = dis1.fp_single;
    out.FpPipeline__io_dis_uops_1_bits_fp_val = dis1.fp_val;
    out.FpPipeline__io_dis_uops_1_bits_frs3_en = dis1.frs3_en;
    out.FpPipeline__io_dis_uops_1_bits_ftq_idx = dis1.ftq_idx;
    out.FpPipeline__io_dis_uops_1_bits_fu_code = dis1.fu_code;
    out.FpPipeline__io_dis_uops_1_bits_imm_packed = dis1.imm_packed;
    out.FpPipeline__io_dis_uops_1_bits_inst = dis1.inst;
    out.FpPipeline__io_dis_uops_1_bits_iq_type = dis1.iq_type;
    out.FpPipeline__io_dis_uops_1_bits_is_amo = dis1.is_amo;
    out.FpPipeline__io_dis_uops_1_bits_is_br = dis1.is_br;
    out.FpPipeline__io_dis_uops_1_bits_is_fence = dis1.is_fence;
    out.FpPipeline__io_dis_uops_1_bits_is_fencei = dis1.is_fencei;
    out.FpPipeline__io_dis_uops_1_bits_is_jal = dis1.is_jal;
    out.FpPipeline__io_dis_uops_1_bits_is_jalr = dis1.is_jalr;
    out.FpPipeline__io_dis_uops_1_bits_is_rvc = dis1.is_rvc;
    out.FpPipeline__io_dis_uops_1_bits_is_sfb = dis1.is_sfb;
    out.FpPipeline__io_dis_uops_1_bits_is_sys_pc2epc = dis1.is_sys_pc2epc;
    out.FpPipeline__io_dis_uops_1_bits_is_unique = dis1.is_unique;
    out.FpPipeline__io_dis_uops_1_bits_ldst = dis1.ldst;
    out.FpPipeline__io_dis_uops_1_bits_ldst_is_rs1 = dis1.ldst_is_rs1;
    out.FpPipeline__io_dis_uops_1_bits_ldst_val = dis1.ldst_val;
    out.FpPipeline__io_dis_uops_1_bits_lrs1 = dis1.lrs1;
    out.FpPipeline__io_dis_uops_1_bits_lrs1_rtype = dis1.lrs1_rtype;
    out.FpPipeline__io_dis_uops_1_bits_lrs2 = dis1.lrs2;
    out.FpPipeline__io_dis_uops_1_bits_lrs2_rtype = dis1.lrs2_rtype;
    out.FpPipeline__io_dis_uops_1_bits_lrs3 = dis1.lrs3;
    out.FpPipeline__io_dis_uops_1_bits_mem_cmd = dis1.mem_cmd;
    out.FpPipeline__io_dis_uops_1_bits_mem_signed = dis1.mem_signed;
    out.FpPipeline__io_dis_uops_1_bits_mem_size = dis1.mem_size;
    out.FpPipeline__io_dis_uops_1_bits_pc_lob = dis1.pc_lob;
    out.FpPipeline__io_dis_uops_1_bits_pdst = dis1.pdst;
    out.FpPipeline__io_dis_uops_1_bits_rob_idx = dis1.rob_idx;
    out.FpPipeline__io_dis_uops_1_bits_rxq_idx = dis1.rxq_idx;
    out.FpPipeline__io_dis_uops_1_bits_taken = dis1.taken;
    out.FpPipeline__io_dis_uops_1_bits_uopc = dis1.uopc;
    out.FpPipeline__io_dis_uops_1_bits_uses_ldq = dis1.uses_ldq;
    out.FpPipeline__io_dis_uops_1_bits_uses_stq = dis1.uses_stq;
    out.FpPipeline__io_dis_uops_1_bits_xcpt_ae_if = dis1.xcpt_ae_if;
    out.FpPipeline__io_dis_uops_1_bits_xcpt_ma_if = dis1.xcpt_ma_if;
    out.FpPipeline__io_dis_uops_1_bits_xcpt_pf_if = dis1.xcpt_pf_if;
    out.int_issue_unit__io_dis_uops_1_bits_bp_debug_if = dis1.bp_debug_if;
    out.int_issue_unit__io_dis_uops_1_bits_bp_xcpt_if = dis1.bp_xcpt_if;
    out.int_issue_unit__io_dis_uops_1_bits_br_mask = dis1.br_mask;
    out.int_issue_unit__io_dis_uops_1_bits_br_tag = dis1.br_tag;
    out.int_issue_unit__io_dis_uops_1_bits_bypassable = dis1.bypassable;
    out.int_issue_unit__io_dis_uops_1_bits_csr_addr = dis1.csr_addr;
    out.int_issue_unit__io_dis_uops_1_bits_debug_fsrc = dis1.debug_fsrc;
    out.int_issue_unit__io_dis_uops_1_bits_debug_inst = dis1.debug_inst;
    out.int_issue_unit__io_dis_uops_1_bits_debug_pc = dis1.debug_pc;
    out.int_issue_unit__io_dis_uops_1_bits_debug_tsrc = dis1.debug_tsrc;
    out.int_issue_unit__io_dis_uops_1_bits_dst_rtype = dis1.dst_rtype;
    out.int_issue_unit__io_dis_uops_1_bits_edge_inst = dis1.edge_inst;
    out.int_issue_unit__io_dis_uops_1_bits_exc_cause = dis1.exc_cause;
    out.int_issue_unit__io_dis_uops_1_bits_exception = dis1.exception;
    out.int_issue_unit__io_dis_uops_1_bits_flush_on_commit = dis1.flush_on_commit;
    out.int_issue_unit__io_dis_uops_1_bits_fp_single = dis1.fp_single;
    out.int_issue_unit__io_dis_uops_1_bits_fp_val = dis1.fp_val;
    out.int_issue_unit__io_dis_uops_1_bits_frs3_en = dis1.frs3_en;
    out.int_issue_unit__io_dis_uops_1_bits_ftq_idx = dis1.ftq_idx;
    out.int_issue_unit__io_dis_uops_1_bits_fu_code = dis1.fu_code;
    out.int_issue_unit__io_dis_uops_1_bits_imm_packed = dis1.imm_packed;
    out.int_issue_unit__io_dis_uops_1_bits_inst = dis1.inst;
    out.int_issue_unit__io_dis_uops_1_bits_iq_type = dis1.iq_type;
    out.int_issue_unit__io_dis_uops_1_bits_is_amo = dis1.is_amo;
    out.int_issue_unit__io_dis_uops_1_bits_is_br = dis1.is_br;
    out.int_issue_unit__io_dis_uops_1_bits_is_fence = dis1.is_fence;
    out.int_issue_unit__io_dis_uops_1_bits_is_fencei = dis1.is_fencei;
    out.int_issue_unit__io_dis_uops_1_bits_is_jal = dis1.is_jal;
    out.int_issue_unit__io_dis_uops_1_bits_is_jalr = dis1.is_jalr;
    out.int_issue_unit__io_dis_uops_1_bits_is_rvc = dis1.is_rvc;
    out.int_issue_unit__io_dis_uops_1_bits_is_sfb = dis1.is_sfb;
    out.int_issue_unit__io_dis_uops_1_bits_is_sys_pc2epc = dis1.is_sys_pc2epc;
    out.int_issue_unit__io_dis_uops_1_bits_is_unique = dis1.is_unique;
    out.int_issue_unit__io_dis_uops_1_bits_ldst = dis1.ldst;
    out.int_issue_unit__io_dis_uops_1_bits_ldst_is_rs1 = dis1.ldst_is_rs1;
    out.int_issue_unit__io_dis_uops_1_bits_ldst_val = dis1.ldst_val;
    out.int_issue_unit__io_dis_uops_1_bits_lrs1 = dis1.lrs1;
    out.int_issue_unit__io_dis_uops_1_bits_lrs1_rtype = dis1.lrs1_rtype;
    out.int_issue_unit__io_dis_uops_1_bits_lrs2 = dis1.lrs2;
    out.int_issue_unit__io_dis_uops_1_bits_lrs2_rtype = dis1.lrs2_rtype;
    out.int_issue_unit__io_dis_uops_1_bits_lrs3 = dis1.lrs3;
    out.int_issue_unit__io_dis_uops_1_bits_mem_cmd = dis1.mem_cmd;
    out.int_issue_unit__io_dis_uops_1_bits_mem_signed = dis1.mem_signed;
    out.int_issue_unit__io_dis_uops_1_bits_mem_size = dis1.mem_size;
    out.int_issue_unit__io_dis_uops_1_bits_pc_lob = dis1.pc_lob;
    out.int_issue_unit__io_dis_uops_1_bits_pdst = dis1.pdst;
    out.int_issue_unit__io_dis_uops_1_bits_rob_idx = dis1.rob_idx;
    out.int_issue_unit__io_dis_uops_1_bits_rxq_idx = dis1.rxq_idx;
    out.int_issue_unit__io_dis_uops_1_bits_taken = dis1.taken;
    out.int_issue_unit__io_dis_uops_1_bits_uopc = dis1.uopc;
    out.int_issue_unit__io_dis_uops_1_bits_uses_ldq = dis1.uses_ldq;
    out.int_issue_unit__io_dis_uops_1_bits_uses_stq = dis1.uses_stq;
    out.int_issue_unit__io_dis_uops_1_bits_xcpt_ae_if = dis1.xcpt_ae_if;
    out.int_issue_unit__io_dis_uops_1_bits_xcpt_ma_if = dis1.xcpt_ma_if;
    out.int_issue_unit__io_dis_uops_1_bits_xcpt_pf_if = dis1.xcpt_pf_if;
    out.mem_issue_unit__io_dis_uops_1_bits_bp_debug_if = dis1.bp_debug_if;
    out.mem_issue_unit__io_dis_uops_1_bits_bp_xcpt_if = dis1.bp_xcpt_if;
    out.mem_issue_unit__io_dis_uops_1_bits_br_mask = dis1.br_mask;
    out.mem_issue_unit__io_dis_uops_1_bits_br_tag = dis1.br_tag;
    out.mem_issue_unit__io_dis_uops_1_bits_bypassable = dis1.bypassable;
    out.mem_issue_unit__io_dis_uops_1_bits_csr_addr = dis1.csr_addr;
    out.mem_issue_unit__io_dis_uops_1_bits_debug_fsrc = dis1.debug_fsrc;
    out.mem_issue_unit__io_dis_uops_1_bits_debug_inst = dis1.debug_inst;
    out.mem_issue_unit__io_dis_uops_1_bits_debug_pc = dis1.debug_pc;
    out.mem_issue_unit__io_dis_uops_1_bits_debug_tsrc = dis1.debug_tsrc;
    out.mem_issue_unit__io_dis_uops_1_bits_dst_rtype = dis1.dst_rtype;
    out.mem_issue_unit__io_dis_uops_1_bits_edge_inst = dis1.edge_inst;
    out.mem_issue_unit__io_dis_uops_1_bits_exc_cause = dis1.exc_cause;
    out.mem_issue_unit__io_dis_uops_1_bits_exception = dis1.exception;
    out.mem_issue_unit__io_dis_uops_1_bits_flush_on_commit = dis1.flush_on_commit;
    out.mem_issue_unit__io_dis_uops_1_bits_fp_single = dis1.fp_single;
    out.mem_issue_unit__io_dis_uops_1_bits_fp_val = dis1.fp_val;
    out.mem_issue_unit__io_dis_uops_1_bits_frs3_en = dis1.frs3_en;
    out.mem_issue_unit__io_dis_uops_1_bits_ftq_idx = dis1.ftq_idx;
    out.mem_issue_unit__io_dis_uops_1_bits_fu_code = dis1.fu_code;
    out.mem_issue_unit__io_dis_uops_1_bits_imm_packed = dis1.imm_packed;
    out.mem_issue_unit__io_dis_uops_1_bits_inst = dis1.inst;
    out.mem_issue_unit__io_dis_uops_1_bits_iq_type = dis1.iq_type;
    out.mem_issue_unit__io_dis_uops_1_bits_is_amo = dis1.is_amo;
    out.mem_issue_unit__io_dis_uops_1_bits_is_br = dis1.is_br;
    out.mem_issue_unit__io_dis_uops_1_bits_is_fence = dis1.is_fence;
    out.mem_issue_unit__io_dis_uops_1_bits_is_fencei = dis1.is_fencei;
    out.mem_issue_unit__io_dis_uops_1_bits_is_jal = dis1.is_jal;
    out.mem_issue_unit__io_dis_uops_1_bits_is_jalr = dis1.is_jalr;
    out.mem_issue_unit__io_dis_uops_1_bits_is_rvc = dis1.is_rvc;
    out.mem_issue_unit__io_dis_uops_1_bits_is_sfb = dis1.is_sfb;
    out.mem_issue_unit__io_dis_uops_1_bits_is_sys_pc2epc = dis1.is_sys_pc2epc;
    out.mem_issue_unit__io_dis_uops_1_bits_is_unique = dis1.is_unique;
    out.mem_issue_unit__io_dis_uops_1_bits_ldst = dis1.ldst;
    out.mem_issue_unit__io_dis_uops_1_bits_ldst_is_rs1 = dis1.ldst_is_rs1;
    out.mem_issue_unit__io_dis_uops_1_bits_ldst_val = dis1.ldst_val;
    out.mem_issue_unit__io_dis_uops_1_bits_lrs1 = dis1.lrs1;
    out.mem_issue_unit__io_dis_uops_1_bits_lrs1_rtype = dis1.lrs1_rtype;
    out.mem_issue_unit__io_dis_uops_1_bits_lrs2 = dis1.lrs2;
    out.mem_issue_unit__io_dis_uops_1_bits_lrs2_rtype = dis1.lrs2_rtype;
    out.mem_issue_unit__io_dis_uops_1_bits_lrs3 = dis1.lrs3;
    out.mem_issue_unit__io_dis_uops_1_bits_mem_cmd = dis1.mem_cmd;
    out.mem_issue_unit__io_dis_uops_1_bits_mem_signed = dis1.mem_signed;
    out.mem_issue_unit__io_dis_uops_1_bits_mem_size = dis1.mem_size;
    out.mem_issue_unit__io_dis_uops_1_bits_pc_lob = dis1.pc_lob;
    out.mem_issue_unit__io_dis_uops_1_bits_pdst = dis1.pdst;
    out.mem_issue_unit__io_dis_uops_1_bits_rob_idx = dis1.rob_idx;
    out.mem_issue_unit__io_dis_uops_1_bits_rxq_idx = dis1.rxq_idx;
    out.mem_issue_unit__io_dis_uops_1_bits_taken = dis1.taken;
    out.mem_issue_unit__io_dis_uops_1_bits_uopc = dis1.uopc;
    out.mem_issue_unit__io_dis_uops_1_bits_uses_ldq = dis1.uses_ldq;
    out.mem_issue_unit__io_dis_uops_1_bits_uses_stq = dis1.uses_stq;
    out.mem_issue_unit__io_dis_uops_1_bits_xcpt_ae_if = dis1.xcpt_ae_if;
    out.mem_issue_unit__io_dis_uops_1_bits_xcpt_ma_if = dis1.xcpt_ma_if;
    out.mem_issue_unit__io_dis_uops_1_bits_xcpt_pf_if = dis1.xcpt_pf_if;
    out.io_lsu_dis_uops_1_bits_pdst = dis1.pdst;
    out.io_lsu_dis_uops_1_bits_rob_idx = dis1.rob_idx;
    out.rob__io_enq_uops_1_pdst = dis1.pdst;
    out.rob__io_enq_uops_1_rob_idx = dis1.rob_idx;

    out.int_issue_unit__io_fu_types_0 = in.alu_exe_unit__io_fu_types & q.int_fu_mask0;
    out.int_issue_unit__io_fu_types_1 = in.alu_exe_unit_1__io_fu_types & q.int_fu_mask1;
    out.csr__io_pc = ((in.io_ifu_get_pc_0_com_pc & ~(kBlockBytes - 1ull)) + q.exception_pc_lob - 2 * q.exception_edge_inst) & kVaddrMask;
    out.csr__io_rw_cmd = in.alu_exe_unit_1__io_iresp_bits_uop_ctrl_csr_cmd & (in.alu_exe_unit_1__io_iresp_valid ? 7 : 3);
    out.csr__io_rw_wdata = in.alu_exe_unit_1__io_iresp_bits_data;
    // core.scala:1051 Integer writeback and slow wakeups.
    const auto writeback = [&](unsigned slot, uint64_t data, unsigned pdst, bool valid, unsigned dst_rtype) {
      auto& wp = t.write_ports[slot];
      wp.data = data;
      wp.addr = pdst;
      wp.valid = valid && dst_rtype == RT_FIX;
      return wp.valid;
    };
    const uint64_t alu_data = in.alu_exe_unit__io_iresp_bits_data;
    const uint64_t csr_alu_data = in.alu_exe_unit_1__io_iresp_bits_uop_ctrl_csr_cmd != CSR_N ?
      in.csr__io_rw_rdata : out.csr__io_rw_wdata;
    const bool write1 = writeback(1, alu_data, in.alu_exe_unit__io_iresp_bits_uop_pdst,
      in.alu_exe_unit__io_iresp_valid, in.alu_exe_unit__io_iresp_bits_uop_dst_rtype);
    out.int_issue_unit__io_wakeup_ports_2_valid = out.mem_issue_unit__io_wakeup_ports_2_valid =
      out.rename_stage__io_wakeups_2_valid = write1 && !in.alu_exe_unit__io_iresp_bits_uop_bypassable;
    out.rob__io_wb_resps_1_valid = in.alu_exe_unit__io_iresp_valid &&
      (!in.alu_exe_unit__io_iresp_bits_uop_uses_stq || in.alu_exe_unit__io_iresp_bits_uop_is_amo);
    const bool write2 = writeback(2, csr_alu_data, in.alu_exe_unit_1__io_iresp_bits_uop_pdst,
      in.alu_exe_unit_1__io_iresp_valid, in.alu_exe_unit_1__io_iresp_bits_uop_dst_rtype);
    out.int_issue_unit__io_wakeup_ports_4_valid = out.mem_issue_unit__io_wakeup_ports_4_valid =
      out.rename_stage__io_wakeups_4_valid = write2 && !in.alu_exe_unit_1__io_iresp_bits_uop_bypassable;
    out.rob__io_wb_resps_2_valid = in.alu_exe_unit_1__io_iresp_valid &&
      (!in.alu_exe_unit_1__io_iresp_bits_uop_uses_stq || in.alu_exe_unit_1__io_iresp_bits_uop_is_amo);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 6 outputs:
    //   io_ifu_get_pc_0_ftq_idx io_ifu_redirect_pc rename_stage__io_dec_uops_0_exception
    //   rename_stage__io_dec_uops_0_flush_on_commit rename_stage__io_dec_uops_1_exception
    //   rename_stage__io_dec_uops_1_flush_on_commit
    //   inputs that become readable at this phase (116):
    //     FpPipeline__io_to_int_bits_data FpPipeline__io_to_sdq_bits_data FpPipeline__io_wakeups_1_valid
    //     csr__io_decode_0_read_illegal csr__io_decode_0_system_illegal csr__io_decode_0_write_flush
    //     csr__io_decode_0_write_illegal csr__io_decode_1_read_illegal csr__io_decode_1_system_illegal
    //     csr__io_decode_1_write_flush csr__io_decode_1_write_illegal csr__io_evec
    //     int_issue_unit__io_iss_uops_0_bp_debug_if int_issue_unit__io_iss_uops_0_bp_xcpt_if
    //     int_issue_unit__io_iss_uops_0_br_mask int_issue_unit__io_iss_uops_0_br_tag
    //     int_issue_unit__io_iss_uops_0_bypassable int_issue_unit__io_iss_uops_0_csr_addr
    //     int_issue_unit__io_iss_uops_0_debug_fsrc int_issue_unit__io_iss_uops_0_debug_inst
    //     int_issue_unit__io_iss_uops_0_debug_pc int_issue_unit__io_iss_uops_0_debug_tsrc
    //     int_issue_unit__io_iss_uops_0_dst_rtype int_issue_unit__io_iss_uops_0_edge_inst
    //     int_issue_unit__io_iss_uops_0_exc_cause int_issue_unit__io_iss_uops_0_exception
    //     int_issue_unit__io_iss_uops_0_flush_on_commit int_issue_unit__io_iss_uops_0_fp_single
    //     int_issue_unit__io_iss_uops_0_fp_val int_issue_unit__io_iss_uops_0_frs3_en
    //     int_issue_unit__io_iss_uops_0_ftq_idx int_issue_unit__io_iss_uops_0_fu_code
    //     int_issue_unit__io_iss_uops_0_imm_packed int_issue_unit__io_iss_uops_0_inst
    //     int_issue_unit__io_iss_uops_0_iq_type int_issue_unit__io_iss_uops_0_is_amo
    //     int_issue_unit__io_iss_uops_0_is_br int_issue_unit__io_iss_uops_0_is_fence
    //     int_issue_unit__io_iss_uops_0_is_fencei int_issue_unit__io_iss_uops_0_is_jal
    //     int_issue_unit__io_iss_uops_0_is_jalr int_issue_unit__io_iss_uops_0_is_rvc
    //     int_issue_unit__io_iss_uops_0_is_sfb int_issue_unit__io_iss_uops_0_is_sys_pc2epc
    //     int_issue_unit__io_iss_uops_0_is_unique int_issue_unit__io_iss_uops_0_iw_p1_poisoned
    //     int_issue_unit__io_iss_uops_0_iw_p2_poisoned int_issue_unit__io_iss_uops_0_iw_state
    //     int_issue_unit__io_iss_uops_0_ldq_idx int_issue_unit__io_iss_uops_0_ldst
    //     int_issue_unit__io_iss_uops_0_ldst_is_rs1 int_issue_unit__io_iss_uops_0_ldst_val
    //     int_issue_unit__io_iss_uops_0_lrs1 int_issue_unit__io_iss_uops_0_lrs1_rtype
    //     int_issue_unit__io_iss_uops_0_lrs2 int_issue_unit__io_iss_uops_0_lrs2_rtype
    //     int_issue_unit__io_iss_uops_0_lrs3 int_issue_unit__io_iss_uops_0_mem_cmd
    //     int_issue_unit__io_iss_uops_0_mem_signed int_issue_unit__io_iss_uops_0_mem_size
    //     int_issue_unit__io_iss_uops_0_pc_lob int_issue_unit__io_iss_uops_0_pdst
    //     int_issue_unit__io_iss_uops_0_ppred int_issue_unit__io_iss_uops_0_ppred_busy
    //     int_issue_unit__io_iss_uops_0_prs1 int_issue_unit__io_iss_uops_0_prs1_busy
    //     int_issue_unit__io_iss_uops_0_prs2 int_issue_unit__io_iss_uops_0_prs2_busy
    //     int_issue_unit__io_iss_uops_0_prs3 int_issue_unit__io_iss_uops_0_prs3_busy
    //     int_issue_unit__io_iss_uops_0_rob_idx int_issue_unit__io_iss_uops_0_rxq_idx
    //     int_issue_unit__io_iss_uops_0_stale_pdst int_issue_unit__io_iss_uops_0_stq_idx
    //     int_issue_unit__io_iss_uops_0_taken int_issue_unit__io_iss_uops_0_uopc
    //     int_issue_unit__io_iss_uops_0_uses_ldq int_issue_unit__io_iss_uops_0_uses_stq
    //     int_issue_unit__io_iss_uops_0_xcpt_ae_if int_issue_unit__io_iss_uops_0_xcpt_ma_if
    //     int_issue_unit__io_iss_uops_0_xcpt_pf_if int_issue_unit__io_iss_uops_1_br_mask
    //     int_issue_unit__io_iss_uops_1_br_tag int_issue_unit__io_iss_uops_1_bypassable
    //     int_issue_unit__io_iss_uops_1_dst_rtype int_issue_unit__io_iss_uops_1_edge_inst
    //     int_issue_unit__io_iss_uops_1_ftq_idx int_issue_unit__io_iss_uops_1_fu_code
    //     int_issue_unit__io_iss_uops_1_imm_packed int_issue_unit__io_iss_uops_1_is_amo
    //     int_issue_unit__io_iss_uops_1_is_br int_issue_unit__io_iss_uops_1_is_jal
    //     int_issue_unit__io_iss_uops_1_is_jalr int_issue_unit__io_iss_uops_1_is_rvc
    //     int_issue_unit__io_iss_uops_1_is_sfb int_issue_unit__io_iss_uops_1_iw_p1_poisoned
    //     int_issue_unit__io_iss_uops_1_iw_p2_poisoned int_issue_unit__io_iss_uops_1_ldq_idx
    //     int_issue_unit__io_iss_uops_1_ldst_val int_issue_unit__io_iss_uops_1_lrs1_rtype
    //     int_issue_unit__io_iss_uops_1_lrs2_rtype int_issue_unit__io_iss_uops_1_mem_cmd
    //     int_issue_unit__io_iss_uops_1_pc_lob int_issue_unit__io_iss_uops_1_pdst int_issue_unit__io_iss_uops_1_prs1
    //     int_issue_unit__io_iss_uops_1_prs2 int_issue_unit__io_iss_uops_1_rob_idx
    //     int_issue_unit__io_iss_uops_1_stq_idx int_issue_unit__io_iss_uops_1_taken
    //     int_issue_unit__io_iss_uops_1_uopc int_issue_unit__io_iss_uops_1_uses_stq int_issue_unit__io_iss_valids_0
    //     int_issue_unit__io_iss_valids_1 io_ifu_perf_acquire io_ifu_perf_tlbMiss io_lsu_perf_acquire
    csr_decode(t.dec_uops[0], in.csr__io_decode_0_fp_illegal,
      in.csr__io_decode_0_read_illegal, in.csr__io_decode_0_write_illegal,
      in.csr__io_decode_0_system_illegal, in.csr__io_decode_0_write_flush);
    out.rename_stage__io_dec_uops_0_exception = t.dec_uops[0].exception;
    out.rename_stage__io_dec_uops_0_flush_on_commit = t.dec_uops[0].flush_on_commit;
    csr_decode(t.dec_uops[1], in.csr__io_decode_1_fp_illegal,
      in.csr__io_decode_1_read_illegal, in.csr__io_decode_1_write_illegal,
      in.csr__io_decode_1_system_illegal, in.csr__io_decode_1_write_flush);
    out.rename_stage__io_dec_uops_1_exception = t.dec_uops[1].exception;
    out.rename_stage__io_dec_uops_1_flush_on_commit = t.dec_uops[1].flush_on_commit;
    const bool xcpt0 = chisel::bit(t.dec_valids, 0) && t.dec_uops[0].exception;
    const bool xcpt1 = chisel::bit(t.dec_valids, 1) && t.dec_uops[1].exception;
    t.xcpt_stall = (xcpt0 || xcpt1) && (in.rob__io_flush_valid || q.jmp_pc_valid);
    out.io_ifu_get_pc_0_ftq_idx = in.rob__io_flush_valid ? in.rob__io_flush_bits_ftq_idx :
      q.jmp_pc_valid ? q.jmp_pc_idx : t.dec_uops[xcpt0 ? 0 : 1].ftq_idx;
    out.io_ifu_redirect_pc = redirect_pc(in, q, t);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 72 outputs:
    //   FpPipeline__io_dis_uops_1_bits_ldq_idx FpPipeline__io_dis_uops_1_bits_prs1
    //   FpPipeline__io_dis_uops_1_bits_prs1_busy FpPipeline__io_dis_uops_1_bits_prs2
    //   FpPipeline__io_dis_uops_1_bits_prs2_busy FpPipeline__io_dis_uops_1_bits_prs3
    //   FpPipeline__io_dis_uops_1_bits_prs3_busy FpPipeline__io_dis_uops_1_bits_stale_pdst
    //   FpPipeline__io_dis_uops_1_bits_stq_idx FpPipeline__io_dis_uops_1_valid FpPipeline__io_ll_wports_0_bits_data
    //   FpPipeline__io_ll_wports_0_bits_uop_br_mask FpPipeline__io_ll_wports_0_bits_uop_dst_rtype
    //   FpPipeline__io_ll_wports_0_bits_uop_fp_val FpPipeline__io_ll_wports_0_bits_uop_is_amo
    //   FpPipeline__io_ll_wports_0_bits_uop_mem_size FpPipeline__io_ll_wports_0_bits_uop_pdst
    //   FpPipeline__io_ll_wports_0_bits_uop_rob_idx FpPipeline__io_ll_wports_0_bits_uop_stq_idx
    //   FpPipeline__io_ll_wports_0_bits_uop_uopc FpPipeline__io_ll_wports_0_bits_uop_uses_stq
    //   FpPipeline__io_ll_wports_0_valid FpPipeline__io_to_int_ready fp_rename_stage__io_dis_fire_1
    //   fp_rename_stage__io_dis_ready int_issue_unit__io_dis_uops_1_bits_ldq_idx
    //   int_issue_unit__io_dis_uops_1_bits_prs1 int_issue_unit__io_dis_uops_1_bits_prs1_busy
    //   int_issue_unit__io_dis_uops_1_bits_prs2 int_issue_unit__io_dis_uops_1_bits_prs2_busy
    //   int_issue_unit__io_dis_uops_1_bits_prs3 int_issue_unit__io_dis_uops_1_bits_stale_pdst
    //   int_issue_unit__io_dis_uops_1_bits_stq_idx int_issue_unit__io_dis_uops_1_valid
    //   int_issue_unit__io_wakeup_ports_0_bits_pdst int_issue_unit__io_wakeup_ports_1_valid
    //   int_issue_unit__io_wakeup_ports_3_valid io_ifu_fetchpacket_ready io_lsu_dis_uops_1_bits_prs1
    //   io_lsu_dis_uops_1_bits_prs1_busy io_lsu_dis_uops_1_bits_prs2 io_lsu_dis_uops_1_bits_prs2_busy
    //   io_lsu_dis_uops_1_bits_prs3_busy io_lsu_dis_uops_1_bits_stale_pdst io_lsu_dis_uops_1_valid
    //   mem_issue_unit__io_dis_uops_1_bits_ldq_idx mem_issue_unit__io_dis_uops_1_bits_prs1
    //   mem_issue_unit__io_dis_uops_1_bits_prs1_busy mem_issue_unit__io_dis_uops_1_bits_prs2
    //   mem_issue_unit__io_dis_uops_1_bits_prs2_busy mem_issue_unit__io_dis_uops_1_bits_prs3
    //   mem_issue_unit__io_dis_uops_1_bits_stale_pdst mem_issue_unit__io_dis_uops_1_bits_stq_idx
    //   mem_issue_unit__io_dis_uops_1_valid mem_issue_unit__io_wakeup_ports_0_bits_pdst
    //   mem_issue_unit__io_wakeup_ports_1_valid mem_issue_unit__io_wakeup_ports_3_valid rename_stage__io_dec_fire_0
    //   rename_stage__io_dec_fire_1 rename_stage__io_dec_uops_1_br_mask rename_stage__io_dis_fire_1
    //   rename_stage__io_dis_ready rename_stage__io_wakeups_0_bits_uop_dst_rtype
    //   rename_stage__io_wakeups_0_bits_uop_pdst rename_stage__io_wakeups_1_valid rename_stage__io_wakeups_3_valid
    //   rob__io_enq_partial_stall rob__io_enq_uops_1_stale_pdst rob__io_enq_valids_1
    //   rob__io_wb_resps_0_bits_predicated rob__io_wb_resps_0_bits_uop_pdst rob__io_wb_resps_0_bits_uop_rob_idx
    //   inputs that become readable at this phase (36):
    //     fp_rename_stage__io_ren2_uops_1_prs1 fp_rename_stage__io_ren2_uops_1_prs1_busy
    //     fp_rename_stage__io_ren2_uops_1_prs2 fp_rename_stage__io_ren2_uops_1_prs2_busy
    //     fp_rename_stage__io_ren2_uops_1_prs3 fp_rename_stage__io_ren2_uops_1_prs3_busy
    //     fp_rename_stage__io_ren2_uops_1_stale_pdst io_lsu_dis_ldq_idx_1 io_lsu_dis_stq_idx_1
    //     io_lsu_exe_0_fresp_bits_data io_lsu_exe_0_fresp_bits_uop_br_mask io_lsu_exe_0_fresp_bits_uop_dst_rtype
    //     io_lsu_exe_0_fresp_bits_uop_fp_val io_lsu_exe_0_fresp_bits_uop_is_amo io_lsu_exe_0_fresp_bits_uop_mem_size
    //     io_lsu_exe_0_fresp_bits_uop_pdst io_lsu_exe_0_fresp_bits_uop_rob_idx io_lsu_exe_0_fresp_bits_uop_stq_idx
    //     io_lsu_exe_0_fresp_bits_uop_uopc io_lsu_exe_0_fresp_bits_uop_uses_stq io_lsu_exe_0_fresp_valid
    //     io_lsu_exe_0_iresp_bits_data io_lsu_exe_0_iresp_bits_uop_dst_rtype io_lsu_exe_0_iresp_bits_uop_is_amo
    //     io_lsu_exe_0_iresp_bits_uop_pdst io_lsu_exe_0_iresp_bits_uop_rob_idx io_lsu_exe_0_iresp_bits_uop_uses_stq
    //     io_lsu_exe_0_iresp_valid io_lsu_ld_miss io_lsu_ldq_full_1 io_lsu_stq_full_1
    //     rename_stage__io_ren2_uops_1_prs1 rename_stage__io_ren2_uops_1_prs1_busy rename_stage__io_ren2_uops_1_prs2
    //     rename_stage__io_ren2_uops_1_prs2_busy rename_stage__io_ren2_uops_1_stale_pdst
    using namespace boom;
    MicroOp dis1{}, fp1{};
    BoomCore_glue_io::load_rename_stage__io_ren2_uops_1(in, dis1);
    BoomCore_glue_io::load_fp_rename_stage__io_ren2_uops_1(in, fp1);
    merge_rename(dis1, fp1);
    dis1.ldq_idx = in.io_lsu_dis_ldq_idx_1;
    dis1.stq_idx = in.io_lsu_dis_stq_idx_1;
    const bool valid = in.rename_stage__io_ren2_mask_1;
    t.dis_stall |= valid && dispatch_hazard(in, q, t,
      in.rename_stage__io_ren_stalls_1 || in.fp_rename_stage__io_ren_stalls_1 ||
        (in.io_lsu_ldq_full_1 && dis1.uses_ldq) || (in.io_lsu_stq_full_1 && dis1.uses_stq),
      in.FpPipeline__io_dis_uops_1_ready && in.int_issue_unit__io_dis_uops_1_ready && in.mem_issue_unit__io_dis_uops_1_ready,
      wait_for_empty_pipeline(in, dis1.is_unique, in.rename_stage__io_ren2_mask_0),
      in.rename_stage__io_ren2_mask_0 && in.rename_stage__io_ren2_uops_0_is_unique);
    const bool fire = valid && !t.dis_stall;
    t.dis_fire |= fire << 1;
    out.fp_rename_stage__io_dis_fire_1 = out.rename_stage__io_dis_fire_1 = out.rob__io_enq_valids_1 = out.io_lsu_dis_uops_1_valid = fire;
    out.fp_rename_stage__io_dis_ready = out.rename_stage__io_dis_ready = !t.dis_stall;
    out.rob__io_enq_partial_stall = t.dis_stall;
    out.FpPipeline__io_dis_uops_1_valid = fire && (dis1.iq_type & IQT_FP);
    out.int_issue_unit__io_dis_uops_1_valid = fire && (dis1.iq_type & IQT_INT);
    out.mem_issue_unit__io_dis_uops_1_valid = fire && (dis1.iq_type & IQT_MEM);
    out.FpPipeline__io_dis_uops_1_bits_ldq_idx = dis1.ldq_idx;
    out.FpPipeline__io_dis_uops_1_bits_prs1 = dis1.prs1;
    out.FpPipeline__io_dis_uops_1_bits_prs1_busy = dis1.prs1_busy;
    out.FpPipeline__io_dis_uops_1_bits_prs2 = dis1.prs2;
    out.FpPipeline__io_dis_uops_1_bits_prs2_busy = dis1.prs2_busy;
    out.FpPipeline__io_dis_uops_1_bits_prs3 = dis1.prs3;
    out.FpPipeline__io_dis_uops_1_bits_prs3_busy = dis1.prs3_busy;
    out.FpPipeline__io_dis_uops_1_bits_stale_pdst = dis1.stale_pdst;
    out.FpPipeline__io_dis_uops_1_bits_stq_idx = dis1.stq_idx;
    out.int_issue_unit__io_dis_uops_1_bits_ldq_idx = dis1.ldq_idx;
    out.int_issue_unit__io_dis_uops_1_bits_prs1 = dis1.prs1;
    out.int_issue_unit__io_dis_uops_1_bits_prs1_busy = dis1.prs1_busy;
    out.int_issue_unit__io_dis_uops_1_bits_prs2 = dis1.prs2;
    out.int_issue_unit__io_dis_uops_1_bits_prs2_busy = dis1.prs2_busy;
    out.int_issue_unit__io_dis_uops_1_bits_prs3 = dis1.prs3;
    out.int_issue_unit__io_dis_uops_1_bits_stale_pdst = dis1.stale_pdst;
    out.int_issue_unit__io_dis_uops_1_bits_stq_idx = dis1.stq_idx;
    out.mem_issue_unit__io_dis_uops_1_bits_ldq_idx = dis1.ldq_idx;
    out.mem_issue_unit__io_dis_uops_1_bits_prs1 = dis1.prs1;
    out.mem_issue_unit__io_dis_uops_1_bits_prs1_busy = dis1.prs1_busy;
    out.mem_issue_unit__io_dis_uops_1_bits_prs2 = dis1.prs2;
    out.mem_issue_unit__io_dis_uops_1_bits_prs2_busy = dis1.prs2_busy;
    out.mem_issue_unit__io_dis_uops_1_bits_prs3 = dis1.prs3;
    out.mem_issue_unit__io_dis_uops_1_bits_stale_pdst = dis1.stale_pdst;
    out.mem_issue_unit__io_dis_uops_1_bits_stq_idx = dis1.stq_idx;
    out.io_lsu_dis_uops_1_bits_prs1 = dis1.prs1;
    out.io_lsu_dis_uops_1_bits_prs1_busy = dis1.prs1_busy;
    out.io_lsu_dis_uops_1_bits_prs2 = dis1.prs2;
    out.io_lsu_dis_uops_1_bits_prs2_busy = dis1.prs2_busy;
    out.io_lsu_dis_uops_1_bits_prs3_busy = dis1.prs3_busy;
    out.io_lsu_dis_uops_1_bits_stale_pdst = dis1.stale_pdst;
    out.rob__io_enq_uops_1_stale_pdst = dis1.stale_pdst;

    const bool decode_blocked = t.dis_stall || in.rob__io_commit_rollback || t.xcpt_stall || t.redirect_flush;
    bool dec_stall = false;
    for (unsigned lane = 0; lane < boom_cfg::kDecodeWidth; ++lane) {
      const bool dec_valid = chisel::bit(t.dec_valids, lane);
      dec_stall |= dec_valid && (decode_blocked || chisel::bit(t.branch_full, lane));
      if (dec_valid && !dec_stall) t.dec_fire |= chisel::onehot(lane);
    }
    out.rename_stage__io_dec_fire_0 = chisel::bit(t.dec_fire, 0);
    out.rename_stage__io_dec_fire_1 = out.io_ifu_fetchpacket_ready = chisel::bit(t.dec_fire, 1);
    out.rename_stage__io_dec_uops_1_br_mask = (q.branch_mask |
      ((out.rename_stage__io_dec_fire_0 && allocate_brtag(t.dec_uops[0])) ? chisel::onehot(t.tag0) : 0)) & ~t.resolve_mask;

    // core.scala:1051 Long-latency response arbiter, memory takes priority.
    MicroOp fp_load{}, ll{};
    BoomCore_glue_io::load_io_lsu_exe_0_fresp_bits_uop(in, fp_load);
    BoomCore_glue_io::store_FpPipeline__io_ll_wports_0_bits_uop(out, fp_load);
    out.FpPipeline__io_ll_wports_0_valid = in.io_lsu_exe_0_fresp_valid;
    out.FpPipeline__io_ll_wports_0_bits_data = in.io_lsu_exe_0_fresp_bits_data;
    const bool mem_valid = in.io_lsu_exe_0_iresp_valid;
    if (mem_valid) BoomCore_glue_io::load_io_lsu_exe_0_iresp_bits_uop(in, ll);
    else BoomCore_glue_io::load_FpPipeline__io_to_int_bits_uop(in, ll);
    t.ll_valid = mem_valid;
    t.ll_dst_rtype = ll.dst_rtype;
    t.ll_store = ll.uses_stq && !ll.is_amo;
    t.write_ports[0].addr = ll.pdst;
    t.write_ports[0].data = mem_valid ? in.io_lsu_exe_0_iresp_bits_data : in.FpPipeline__io_to_int_bits_data;
    out.FpPipeline__io_to_int_ready = !mem_valid;
    out.rename_stage__io_wakeups_0_bits_uop_dst_rtype = ll.dst_rtype;
    out.rename_stage__io_wakeups_0_bits_uop_pdst = out.int_issue_unit__io_wakeup_ports_0_bits_pdst =
      out.mem_issue_unit__io_wakeup_ports_0_bits_pdst = out.rob__io_wb_resps_0_bits_uop_pdst = ll.pdst;
    out.rob__io_wb_resps_0_bits_uop_rob_idx = ll.rob_idx;
    out.rob__io_wb_resps_0_bits_predicated = !mem_valid && in.FpPipeline__io_to_int_bits_predicated;

    MicroOp iss0{}, iss1{};
    BoomCore_glue_io::load_int_issue_unit__io_iss_uops_0(in, iss0);
    BoomCore_glue_io::load_int_issue_unit__io_iss_uops_1(in, iss1);
    out.int_issue_unit__io_wakeup_ports_1_valid = out.mem_issue_unit__io_wakeup_ports_1_valid =
      out.rename_stage__io_wakeups_1_valid = fast_wakeup(in.int_issue_unit__io_iss_valids_0, iss0, in.io_lsu_ld_miss);
    out.int_issue_unit__io_wakeup_ports_3_valid = out.mem_issue_unit__io_wakeup_ports_3_valid =
      out.rename_stage__io_wakeups_3_valid = fast_wakeup(in.int_issue_unit__io_iss_valids_1, iss1, in.io_lsu_ld_miss);
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_3(const In_3& in, const Q& q, Tmp& t, Out_3& out) {
    // >>> YOUR PHASE 3 OUTPUTS: write exactly these 4 outputs:
    //   int_issue_unit__io_wakeup_ports_0_valid mem_issue_unit__io_wakeup_ports_0_valid
    //   rename_stage__io_wakeups_0_valid rob__io_wb_resps_0_valid
    //   inputs that become readable at this phase (12):
    //     FpPipeline__io_from_int_ready FpPipeline__io_to_int_valid FpPipeline__io_to_sdq_valid
    //     FpPipeline__io_wakeups_0_bits_fflags_bits_flags FpPipeline__io_wakeups_0_bits_fflags_bits_uop_rob_idx
    //     FpPipeline__io_wakeups_0_bits_fflags_valid FpPipeline__io_wakeups_0_bits_predicated
    //     FpPipeline__io_wakeups_0_bits_uop_dst_rtype FpPipeline__io_wakeups_0_bits_uop_fp_val
    //     FpPipeline__io_wakeups_0_bits_uop_pdst FpPipeline__io_wakeups_0_bits_uop_rob_idx
    //     FpPipeline__io_wakeups_0_valid
    t.ll_valid |= in.FpPipeline__io_to_int_valid;
    t.write_ports[0].valid = t.ll_valid && t.ll_dst_rtype == boom::RT_FIX;
    out.int_issue_unit__io_wakeup_ports_0_valid = out.mem_issue_unit__io_wakeup_ports_0_valid =
      out.rename_stage__io_wakeups_0_valid = t.write_ports[0].valid;
    out.rob__io_wb_resps_0_valid = t.ll_valid && !t.ll_store;
    // <<< END OF YOUR PHASE 3 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    using namespace boom;
    // core.scala:145 Branch resolution and delayed recovery.
    d.b2 = q.brinfos[t.oldest_mispredict];
    d.b2.mispredict = t.has_mispredict;
    d.b2.uop.br_mask &= ~t.resolve_mask;
    const auto capture_branch = [&](Q::BranchInfo& branch, bool valid, bool mispredict,
                                    bool taken, unsigned pc_sel, unsigned cfi_type, unsigned target_offset) {
      branch.valid = valid && !in.rob__io_flush_valid;
      branch.mispredict = mispredict;
      branch.taken = taken;
      branch.pc_sel = pc_sel;
      branch.cfi_type = cfi_type;
      branch.target_offset = target_offset;
    };
    auto& br0 = d.brinfos.at(0);
    BoomCore_glue_io::load_alu_exe_unit__io_brinfo_uop(in, br0.uop);
    capture_branch(br0, in.alu_exe_unit__io_brinfo_valid, in.alu_exe_unit__io_brinfo_mispredict,
      in.alu_exe_unit__io_brinfo_taken, in.alu_exe_unit__io_brinfo_pc_sel,
      in.alu_exe_unit__io_brinfo_cfi_type, in.alu_exe_unit__io_brinfo_target_offset);
    auto& br1 = d.brinfos.at(1);
    BoomCore_glue_io::load_alu_exe_unit_1__io_brinfo_uop(in, br1.uop);
    capture_branch(br1, in.alu_exe_unit_1__io_brinfo_valid, in.alu_exe_unit_1__io_brinfo_mispredict,
      in.alu_exe_unit_1__io_brinfo_taken, in.alu_exe_unit_1__io_brinfo_pc_sel,
      in.alu_exe_unit_1__io_brinfo_cfi_type, in.alu_exe_unit_1__io_brinfo_target_offset);
    d.jalr_target = q.jalr_target_reg;
    d.jalr_target_reg = in.alu_exe_unit__io_brinfo_jalr_target;
    d.flush = in.rob__io_flush_valid;
    d.flush_typ = in.rob__io_flush_bits_flush_typ;
    d.flush_edge_inst = in.rob__io_flush_bits_edge_inst;
    d.flush_is_rvc = in.rob__io_flush_bits_is_rvc;
    d.flush_ftq_idx = in.rob__io_flush_bits_ftq_idx;
    d.flush_pc_lob = in.rob__io_flush_bits_pc_lob;
    d.evec_delayed = q.evec;
    d.evec = in.csr__io_evec;
    d.flush_icache = in.csr__io_status_debug &&
      ((chisel::bit(t.dec_valids, 0) && t.dec_uops[0].is_jalr) || (chisel::bit(t.dec_valids, 1) && t.dec_uops[1].is_jalr));
    const auto& mem = q.exe_reqs[0];
    d.sfence_valid = chisel::bit(q.exe_valids, 0) && (mem.uop.fu_code & FU_MEM) && mem.uop.mem_cmd == M_SFENCE;
    d.sfence_rs1 = chisel::bit(mem.uop.mem_size, 0);
    d.sfence_rs2 = chisel::bit(mem.uop.mem_size, 1);
    d.sfence_addr = mem.rs1_data & chisel::low_mask(kVaddrBits);
    d.jmp_pc_valid = in.int_issue_unit__io_iss_valids_0 && in.int_issue_unit__io_iss_uops_0_fu_code == FU_JMP;
    d.jmp_pc_idx = in.int_issue_unit__io_iss_uops_0_ftq_idx;
    d.dec_finished_mask = in.reset || t.redirect_flush || chisel::bit(t.dec_fire, 1) ? 0 : q.dec_finished_mask | t.dec_fire;
    auto mask = q.branch_mask;
    if (chisel::bit(t.dec_fire, 0) && allocate_brtag(t.dec_uops[0])) mask |= chisel::onehot(t.tag0);
    if (chisel::bit(t.dec_fire, 1) && allocate_brtag(t.dec_uops[1])) mask |= chisel::onehot(t.tag1);
    d.branch_mask = in.reset || q.flush ? 0 : (mask & ~t.resolve_mask) &
      (q.b2.mispredict ? q.b2.uop.br_mask : chisel::low_mask(boom_cfg::kMaxBrCount));
    d.sys_commit = t.dis_fire && (chisel::bit(t.dis_fire, 0) ? in.rename_stage__io_ren2_uops_0_is_sys_pc2epc :
      in.rename_stage__io_ren2_uops_1_is_sys_pc2epc);
    d.sys_commit_ftq_idx = in.rename_stage__io_ren2_mask_0 ? in.rename_stage__io_ren2_uops_0_ftq_idx :
      in.rename_stage__io_ren2_uops_1_ftq_idx;

    // core.scala:864 Issue throttling; core.scala:957 delayed CSR exception.
    d.loads_saturating = in.mem_issue_unit__io_iss_valids_0 && in.mem_issue_unit__io_iss_uops_0_uses_ldq;
    d.saturating_loads_counter = !in.reset && d.loads_saturating ? (q.saturating_loads_counter + 1) & 31 : 0;
    constexpr unsigned all_fu = (FU_F2I << 1) - 1;
    d.int_fu_mask0 = all_fu & ~(in.int_issue_unit__io_iss_valids_0 ? in.int_issue_unit__io_iss_uops_0_fu_code & FU_DIV : 0);
    d.int_fu_mask1 = all_fu & ~(in.int_issue_unit__io_iss_valids_1 ? in.int_issue_unit__io_iss_uops_1_fu_code & FU_DIV : 0);
    d.retire = in.rob__io_commit_arch_valids_0 + in.rob__io_commit_arch_valids_1;
    d.exception = in.rob__io_com_xcpt_valid;
    d.exception_pc_lob = in.rob__io_com_xcpt_bits_pc_lob;
    d.exception_edge_inst = in.rob__io_com_xcpt_bits_edge_inst;
    d.cause = in.rob__io_com_xcpt_bits_cause;
    d.badvaddr = encode_virtual_address(in.rob__io_com_xcpt_bits_badvaddr, true);
    d.counter_inc = perf_events(in, q);
    register_read_next(in, q, t, d);
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    ph_1(in, q, t, out);
    ph_2(in, q, t, out);
    ph_3(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<BoomCore_glue::In, BoomCore_glue_In> && std::is_same_v<BoomCore_glue::Out, BoomCore_glue_Out> && BoomCore_glue::kFrameV3, "BoomCore_glue: the generated frame was changed");
