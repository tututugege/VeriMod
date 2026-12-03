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
      // Branch resolution registers (core.scala:192-223)
      struct BrInfoReg {
        uint8_t is_rvc{};
        uint16_t br_mask{};
        uint8_t br_tag{};
        uint8_t ftq_idx{};
        uint8_t edge_inst{};
        uint8_t pc_lob{};
        uint8_t rob_idx{};
        uint8_t ldq_idx{};
        uint8_t stq_idx{};
        uint8_t valid{};
        uint8_t mispredict{};
        uint8_t taken{};
        uint8_t cfi_type{};
        uint8_t pc_sel{};
        uint32_t target_offset{};
      };
      BrInfoReg brinfos_0{}, brinfos_1{};
      BrInfoReg b2{};
      uint64_t b2_jalr_target{};
      uint64_t b2_jalr_target_reg{};

      // Hardware performance counter increments (core.scala:279)
      uint8_t csr_counter_inc{};

      // Fetch / redirect / flush / sfence pipeline registers (core.scala:354-439)
      uint8_t flush_icache_jalr{};
      uint8_t flush_reg{};
      uint8_t flush_typ{};
      uint64_t csr_evec_d1{}, csr_evec_d2{};
      uint8_t flush_pc_lob{};
      uint8_t flush_edge_inst{};
      uint8_t flush_is_rvc{};
      uint8_t flush_ftq_idx{};
      uint8_t sfence_valid{}, sfence_rs1{}, sfence_rs2{};
      uint64_t sfence_addr{};

      // Decode & BranchMaskGenerationLogic registers (core.scala:450-548, decode.scala:658)
      uint8_t dec_finished_mask{};
      uint8_t jmp_pc_req_valid{};
      uint8_t jmp_pc_req_bits{};
      boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> dec_branch_mask{};

      // Dispatch FTQ commit hack & Issue stage registers (core.scala:670-810)
      uint8_t sys_pc2epc_reg{};
      uint8_t commit_ftq_idx_reg{};
      uint8_t saturating_loads_counter{};
      uint8_t pause_mem_reg{};
      uint16_t div_fu_mask_0{}, div_fu_mask_1{};

      // CSR delayed signals (core.scala:875-915)
      uint8_t csr_retire_reg{};
      uint8_t csr_exception_reg{};
      uint8_t csr_pc_lob_reg{};
      uint8_t csr_pc_edge_reg{};
      uint64_t csr_cause_reg{};
      uint64_t csr_tval_reg{};

      // Integer Register File (regfile.scala:105-176, regfile_80x64)
      llmcpp::DArr<uint64_t, boom_cfg::kNumIntPhysRegisters> iregfile{};
      llmcpp::DArr<uint8_t, 6> ireg_read_addrs{};

      // Integer Register Read pipeline registers (register-read.scala:69-138)
      uint8_t rrd_valids{};
      llmcpp::DArr<boom::MicroOp, 3> rrd_uops{};
      uint8_t rrd_rs1_zero{}, rrd_rs2_zero{};
      uint8_t exe_reg_valids{};
      llmcpp::DArr<boom::MicroOp, 3> exe_reg_uops{};
      llmcpp::DArr<uint64_t, 3> exe_reg_rs1_data{}, exe_reg_rs2_data{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // Computed in ph_state
      boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> b1_resolve_mask{};
      boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> b1_mispredict_mask{};
      boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> dec_tag_mask_0{};
      uint8_t mem_sfence_valid{}, mem_sfence_rs1{}, mem_sfence_rs2{};
      uint64_t mem_sfence_addr{};

      // Computed in ph_0
      uint8_t dec_valids{};
      boom::MicroOp dec_uops[boom_cfg::kDecodeWidth]{};
      uint8_t dec_cs_legal[boom_cfg::kDecodeWidth]{};
      uint8_t dec_cs_csr_cmd[boom_cfg::kDecodeWidth]{};
      boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> dec_tag_mask_1{};
      uint8_t dec_br_is_full{};
      uint8_t redirect_flush{};
      uint8_t dis_stalls_0{};
      uint8_t dis_fire_0{};
      uint8_t wait_for_empty_1{};
      uint8_t b2_use_1{};

      // Computed in ph_1
      uint8_t dec_xcpt_stall{};

      // Computed in ph_2
      uint8_t dis_fire_1{};
      uint8_t dec_fire_0{};
      uint8_t dec_ready{};
      uint64_t ll_wbarb_data{};
      uint8_t ll_wbarb_pdst{};
      uint8_t ll_wbarb_dst_rtype{};
      uint8_t ll_wbarb_uses_stq{};
      uint8_t ll_wbarb_is_amo{};

      // Computed in ph_3
      uint8_t ll_wbarb_valid{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models BoomCore glue (core.scala) with in-unit DecodeUnit x2, BranchMaskGenerationLogic,
    // BasicDispatcher, RegisterFileSynthesizable (80x64), RegisterRead (3 issue ports + RegisterReadDecode_1..3),
    // memExeUnit (ALUExeUnit + MemAddrCalcUnit), ll_wbarb (Arbiter2), and ftq_arb (Arbiter3).
    // - ph_state: b1/b2 branch masks, flush/sfence/CSR regs, lane-0 br_tag/mask, exe_reqs & MemAddrCalcUnit.
    // - ph_0: DecodeUnit base decode, b2 oldest mispredict, redirect_flush/ghist/commit, dispatch lane 0 & partial lane 1, slow wakeups.
    // - ph_1: DecodeUnit CSR-dependent exception/flush_on_commit, ftq_arb (get_pc_0), redirect_pc.
    // - ph_2: Dispatch lane 1 completion, dec_fire/ready, fast wakeups, ll_fresp, ll_wbarb payload & ready.
    // - ph_3: ll_wbarb valid -> wakeup_0 & rob wb_resp_0 valid.

    // Functional unit bitmask constants (functional-unit.scala:38-52)
    static constexpr uint16_t kFU_ALU    = 1u;
    static constexpr uint16_t kFU_JMP    = 2u;
    static constexpr uint16_t kFU_MEM    = 4u;
    static constexpr uint16_t kFU_MUL    = 8u;
    static constexpr uint16_t kFU_DIV    = 16u;
    static constexpr uint16_t kFU_CSR    = 32u;
    static constexpr uint16_t kFU_FPU    = 64u;
    static constexpr uint16_t kFU_FDV    = 128u;
    static constexpr uint16_t kFU_I2F    = 256u;
    static constexpr uint16_t kFU_F2I    = 512u;
    static constexpr uint16_t kFU_F2IMEM = 516u;

    // RocketChip MemoryOpConstants & CSR commands (CSR.scala:168-198)
    static constexpr uint8_t kM_XRD       = 0u;
    static constexpr uint8_t kM_XWR       = 1u;
    static constexpr uint8_t kM_XA_SWAP   = 4u;
    static constexpr uint8_t kM_FLUSH_ALL = 5u;
    static constexpr uint8_t kM_XLR       = 6u;
    static constexpr uint8_t kM_XSC       = 7u;
    static constexpr uint8_t kM_XA_ADD    = 8u;
    static constexpr uint8_t kM_XA_XOR    = 9u;
    static constexpr uint8_t kM_XA_OR     = 10u;
    static constexpr uint8_t kM_XA_AND    = 11u;
    static constexpr uint8_t kM_XA_MIN    = 12u;
    static constexpr uint8_t kM_XA_MAX    = 13u;
    static constexpr uint8_t kM_XA_MINU   = 14u;
    static constexpr uint8_t kM_XA_MAXU   = 15u;
    static constexpr uint8_t kM_SFENCE    = 20u;

    static constexpr uint8_t kCSR_N = 0u;
    static constexpr uint8_t kCSR_R = 2u;
    static constexpr uint8_t kCSR_I = 4u;
    static constexpr uint8_t kCSR_W = 5u;
    static constexpr uint8_t kCSR_S = 6u;
    static constexpr uint8_t kCSR_C = 7u;

    static constexpr int kVaddrBits = (boom_cfg::kPgLevels == 3) ? 39 : 48;
    static constexpr int kVaddrBitsExt = kVaddrBits + 1;
    static constexpr uint64_t kVaddrMask = chisel::low_mask(kVaddrBits);
    static constexpr uint64_t kVaddrExtMask = chisel::low_mask(kVaddrBitsExt);
    static constexpr uint64_t kIcBlockMask = ~chisel::low_mask(6);   // icBlockBytes = 64
    static constexpr uint64_t kBankAlignMask = ~chisel::low_mask(3); // bankBytes = 8
    static constexpr boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> kBrMaskAll = chisel::low_mask(boom_cfg::kMaxBrCount);

    // rob.scala / util: IsOlder(i0, i1, head)
    LLMCPP_HELPER bool is_older(uint8_t i0, uint8_t i1, uint8_t head) {
      return ((i0 < i1) ^ (i0 < head) ^ (i1 < head)) != 0;
    }

    // core.scala:908 encodeVirtualAddress(a0, ea)
    LLMCPP_HELPER uint64_t encode_va(uint64_t ea) {
      uint64_t top = ea >> kVaddrBits;
      uint64_t all_ones = chisel::low_mask(64 - kVaddrBits);
      bool canonical = (top == 0) || (top == all_ones);
      uint64_t msb = canonical ? ((ea >> kVaddrBits) & 1ull) : (((ea >> (kVaddrBits - 1)) & 1ull) ^ 1ull);
      return (msb << kVaddrBits) | (ea & kVaddrMask);
    }

    // decode.scala:528-542 DecodeUnit base instruction decoder (XDecode + X64Decode + FDecode + FDivSqrtDecode)
    struct DecCtrl {
      uint8_t legal{};
      uint8_t fp_val{};
      uint8_t fp_single{};
      uint8_t uopc{};
      uint8_t iq_type{boom::IQT_INT};
      uint16_t fu_code{};
      uint8_t dst_type{boom::RT_X};
      uint8_t rs1_type{};
      uint8_t rs2_type{};
      uint8_t frs3_en{};
      uint8_t imm_sel{};
      uint8_t uses_ldq{};
      uint8_t uses_stq{};
      uint8_t is_amo{};
      uint8_t is_fence{};
      uint8_t is_fencei{};
      uint8_t mem_cmd{};
      uint8_t bypassable{};
      uint8_t is_br{};
      uint8_t is_sys_pc2epc{};
      uint8_t inst_unique{};
      uint8_t flush_on_commit{};
      uint8_t csr_cmd{};
    };

    LLMCPP_HELPER DecCtrl decode_ctrl(uint32_t inst) {
      DecCtrl c{};
      const uint32_t op = inst & 0x7fu;
      const uint32_t f3 = (inst >> 12) & 0x7u;
      const uint32_t f7 = (inst >> 25) & 0x7fu;
      const uint32_t rs2 = (inst >> 20) & 0x1fu;
      const uint32_t fmt = (inst >> 25) & 0x3u;
      auto set_alu_i = [&](uint8_t uopc) {
        c.legal = 1; c.uopc = uopc; c.iq_type = boom::IQT_INT; c.fu_code = kFU_ALU;
        c.dst_type = boom::RT_FIX; c.rs1_type = boom::RT_FIX; c.rs2_type = boom::RT_X;
        c.imm_sel = boom::IS_I; c.bypassable = 1;
      };
      auto set_alu_r = [&](uint8_t uopc) {
        c.legal = 1; c.uopc = uopc; c.iq_type = boom::IQT_INT; c.fu_code = kFU_ALU;
        c.dst_type = boom::RT_FIX; c.rs1_type = boom::RT_FIX; c.rs2_type = boom::RT_FIX;
        c.imm_sel = boom::IS_I; c.bypassable = 1;
      };
      auto set_md = [&](uint8_t uopc, uint16_t fu) {
        c.legal = 1; c.uopc = uopc; c.iq_type = boom::IQT_INT; c.fu_code = fu;
        c.dst_type = boom::RT_FIX; c.rs1_type = boom::RT_FIX; c.rs2_type = boom::RT_FIX;
      };
      auto set_fp_op = [&](uint8_t uopc, uint8_t single, uint8_t iq, uint16_t fu,
                           uint8_t dst, uint8_t r1, uint8_t r2, uint8_t frs3) {
        c.legal = 1; c.fp_val = 1; c.fp_single = single; c.uopc = uopc;
        c.iq_type = iq; c.fu_code = fu; c.dst_type = dst; c.rs1_type = r1; c.rs2_type = r2; c.frs3_en = frs3;
      };
      switch (op) {
        case 0x03u: // LOAD
          if (f3 <= 6u) {
            c.legal = 1; c.uopc = boom::uopLD; c.iq_type = boom::IQT_MEM; c.fu_code = kFU_MEM;
            c.dst_type = boom::RT_FIX; c.rs1_type = boom::RT_FIX; c.rs2_type = boom::RT_X;
            c.imm_sel = boom::IS_I; c.uses_ldq = 1; c.mem_cmd = kM_XRD;
          }
          break;
        case 0x07u: // LOAD-FP
          if (f3 == 2u || f3 == 3u) {
            set_fp_op(boom::uopLD, f3 == 2u, boom::IQT_MEM, kFU_MEM, boom::RT_FLT, boom::RT_FIX, boom::RT_X, 0);
            c.imm_sel = boom::IS_I; c.uses_ldq = 1; c.mem_cmd = kM_XRD;
          }
          break;
        case 0x0fu: // MISC-MEM (FENCE, FENCE.I)
          if (f3 == 0u) {
            c.legal = 1; c.uopc = boom::uopFENCE; c.iq_type = boom::IQT_INT; c.fu_code = kFU_MEM;
            c.dst_type = boom::RT_X; c.rs1_type = boom::RT_X; c.rs2_type = boom::RT_X;
            c.uses_stq = 1; c.is_fence = 1; c.inst_unique = 1; c.flush_on_commit = 1;
          } else if (f3 == 1u) {
            c.legal = 1; c.uopc = boom::uopNOP; c.iq_type = boom::IQT_INT; c.fu_code = 0;
            c.dst_type = boom::RT_X; c.rs1_type = boom::RT_X; c.rs2_type = boom::RT_X;
            c.is_fencei = 1; c.inst_unique = 1; c.flush_on_commit = 1;
          }
          break;
        case 0x13u: // OP-IMM
          if (f3 == 0u) set_alu_i(boom::uopADDI);
          else if (f3 == 2u) set_alu_i(boom::uopSLTI);
          else if (f3 == 3u) set_alu_i(boom::uopSLTIU);
          else if (f3 == 4u) set_alu_i(boom::uopXORI);
          else if (f3 == 6u) set_alu_i(boom::uopORI);
          else if (f3 == 7u) set_alu_i(boom::uopANDI);
          else if (f3 == 1u && (f7 >> 1) == 0u) set_alu_i(boom::uopSLLI);
          else if (f3 == 5u && (f7 >> 1) == 0u) set_alu_i(boom::uopSRLI);
          else if (f3 == 5u && (f7 >> 1) == 0x10u) set_alu_i(boom::uopSRAI);
          break;
        case 0x17u: // AUIPC
          c.legal = 1; c.uopc = boom::uopAUIPC; c.iq_type = boom::IQT_INT; c.fu_code = kFU_JMP;
          c.dst_type = boom::RT_FIX; c.rs1_type = boom::RT_X; c.rs2_type = boom::RT_X; c.imm_sel = boom::IS_U;
          break;
        case 0x1bu: // OP-IMM-32
          if (f3 == 0u) set_alu_i(boom::uopADDIW);
          else if (f3 == 1u && f7 == 0u) set_alu_i(boom::uopSLLIW);
          else if (f3 == 5u && f7 == 0u) set_alu_i(boom::uopSRLIW);
          else if (f3 == 5u && f7 == 0x20u) set_alu_i(boom::uopSRAIW);
          break;
        case 0x23u: // STORE
          if (f3 <= 3u) {
            c.legal = 1; c.uopc = boom::uopSTA; c.iq_type = boom::IQT_MEM; c.fu_code = kFU_MEM;
            c.dst_type = boom::RT_X; c.rs1_type = boom::RT_FIX; c.rs2_type = boom::RT_FIX;
            c.imm_sel = boom::IS_S; c.uses_stq = 1; c.mem_cmd = kM_XWR;
          }
          break;
        case 0x27u: // STORE-FP
          if (f3 == 2u || f3 == 3u) {
            set_fp_op(boom::uopSTA, f3 == 2u, boom::IQT_MFP, kFU_F2IMEM, boom::RT_X, boom::RT_FIX, boom::RT_FLT, 0);
            c.imm_sel = boom::IS_S; c.uses_stq = 1; c.mem_cmd = kM_XWR;
          }
          break;
        case 0x2fu: // AMO
          if (f3 == 2u || f3 == 3u) {
            const uint32_t f5 = inst >> 27;
            if (f5 == 0x02u && rs2 == 0u) {
              c.legal = 1; c.uopc = boom::uopLD; c.iq_type = boom::IQT_MEM; c.fu_code = kFU_MEM;
              c.dst_type = boom::RT_FIX; c.rs1_type = boom::RT_FIX; c.rs2_type = boom::RT_X;
              c.uses_ldq = 1; c.mem_cmd = kM_XLR; c.inst_unique = 1; c.flush_on_commit = 1;
            } else {
              uint8_t mcmd = 0xffu;
              if (f5 == 0x00u) mcmd = kM_XA_ADD;
              else if (f5 == 0x01u) mcmd = kM_XA_SWAP;
              else if (f5 == 0x03u) mcmd = kM_XSC;
              else if (f5 == 0x04u) mcmd = kM_XA_XOR;
              else if (f5 == 0x08u) mcmd = kM_XA_OR;
              else if (f5 == 0x0cu) mcmd = kM_XA_AND;
              else if (f5 == 0x10u) mcmd = kM_XA_MIN;
              else if (f5 == 0x14u) mcmd = kM_XA_MAX;
              else if (f5 == 0x18u) mcmd = kM_XA_MINU;
              else if (f5 == 0x1cu) mcmd = kM_XA_MAXU;
              if (mcmd != 0xffu) {
                c.legal = 1; c.uopc = boom::uopAMO_AG; c.iq_type = boom::IQT_MEM; c.fu_code = kFU_MEM;
                c.dst_type = boom::RT_FIX; c.rs1_type = boom::RT_FIX; c.rs2_type = boom::RT_FIX;
                c.uses_stq = 1; c.is_amo = 1; c.mem_cmd = mcmd; c.inst_unique = 1; c.flush_on_commit = 1;
              }
            }
          }
          break;
        case 0x33u: // OP
          if (f7 == 0x00u) {
            static constexpr uint8_t kOps[8] = {boom::uopADD, boom::uopSLL, boom::uopSLT, boom::uopSLTU,
                                                boom::uopXOR, boom::uopSRL, boom::uopOR, boom::uopAND};
            set_alu_r(kOps[f3]);
          } else if (f7 == 0x20u) {
            if (f3 == 0u) set_alu_r(boom::uopSUB);
            else if (f3 == 5u) set_alu_r(boom::uopSRA);
          } else if (f7 == 0x01u) {
            static constexpr uint8_t kMd[8] = {boom::uopMUL, boom::uopMULH, boom::uopMULHSU, boom::uopMULHU,
                                               boom::uopDIV, boom::uopDIVU, boom::uopREM, boom::uopREMU};
            set_md(kMd[f3], (f3 < 4u) ? kFU_MUL : kFU_DIV);
          }
          break;
        case 0x37u: // LUI
          c.legal = 1; c.uopc = boom::uopLUI; c.iq_type = boom::IQT_INT; c.fu_code = kFU_ALU;
          c.dst_type = boom::RT_FIX; c.rs1_type = boom::RT_X; c.rs2_type = boom::RT_X;
          c.imm_sel = boom::IS_U; c.bypassable = 1;
          break;
        case 0x3bu: // OP-32
          if (f7 == 0x00u) {
            if (f3 == 0u) set_alu_r(boom::uopADDW);
            else if (f3 == 1u) set_alu_r(boom::uopSLLW);
            else if (f3 == 5u) set_alu_r(boom::uopSRLW);
          } else if (f7 == 0x20u) {
            if (f3 == 0u) set_alu_r(boom::uopSUBW);
            else if (f3 == 5u) set_alu_r(boom::uopSRAW);
          } else if (f7 == 0x01u) {
            if (f3 == 0u) set_md(boom::uopMULW, kFU_MUL);
            else if (f3 == 4u) set_md(boom::uopDIVW, kFU_DIV);
            else if (f3 == 5u) set_md(boom::uopDIVUW, kFU_DIV);
            else if (f3 == 6u) set_md(boom::uopREMW, kFU_DIV);
            else if (f3 == 7u) set_md(boom::uopREMUW, kFU_DIV);
          }
          break;
        case 0x43u: case 0x47u: case 0x4bu: case 0x4fu: // FMADD/FMSUB/FNMSUB/FNMADD
          if (fmt <= 1u) {
            const uint8_t single = (fmt == 0u);
            uint8_t u = 0;
            if (op == 0x43u) u = single ? boom::uopFMADD_S : boom::uopFMADD_D;
            else if (op == 0x47u) u = single ? boom::uopFMSUB_S : boom::uopFMSUB_D;
            else if (op == 0x4bu) u = single ? boom::uopFNMSUB_S : boom::uopFNMSUB_D;
            else u = single ? boom::uopFNMADD_S : boom::uopFNMADD_D;
            set_fp_op(u, single, boom::IQT_FP, kFU_FPU, boom::RT_FLT, boom::RT_FLT, boom::RT_FLT, 1);
          }
          break;
        case 0x53u: // OP-FP
          if (fmt <= 1u) {
            const uint8_t s = (fmt == 0u);
            const uint32_t hi5 = f7 >> 2;
            if (hi5 == 0x00u) set_fp_op(s ? boom::uopFADD_S : boom::uopFADD_D, s, boom::IQT_FP, kFU_FPU, boom::RT_FLT, boom::RT_FLT, boom::RT_FLT, 0);
            else if (hi5 == 0x01u) set_fp_op(s ? boom::uopFSUB_S : boom::uopFSUB_D, s, boom::IQT_FP, kFU_FPU, boom::RT_FLT, boom::RT_FLT, boom::RT_FLT, 0);
            else if (hi5 == 0x02u) set_fp_op(s ? boom::uopFMUL_S : boom::uopFMUL_D, s, boom::IQT_FP, kFU_FPU, boom::RT_FLT, boom::RT_FLT, boom::RT_FLT, 0);
            else if (hi5 == 0x03u) set_fp_op(s ? boom::uopFDIV_S : boom::uopFDIV_D, s, boom::IQT_FP, kFU_FDV, boom::RT_FLT, boom::RT_FLT, boom::RT_FLT, 0);
            else if (hi5 == 0x0bu && rs2 == 0u) set_fp_op(s ? boom::uopFSQRT_S : boom::uopFSQRT_D, s, boom::IQT_FP, kFU_FDV, boom::RT_FLT, boom::RT_FLT, boom::RT_X, 0);
            else if (hi5 == 0x04u && f3 <= 2u) set_fp_op(s ? boom::uopFSGNJ_S : boom::uopFSGNJ_D, s, boom::IQT_FP, kFU_FPU, boom::RT_FLT, boom::RT_FLT, boom::RT_FLT, 0);
            else if (hi5 == 0x05u && f3 <= 1u) set_fp_op(s ? boom::uopFMINMAX_S : boom::uopFMINMAX_D, s, boom::IQT_FP, kFU_FPU, boom::RT_FLT, boom::RT_FLT, boom::RT_FLT, 0);
            else if (f7 == 0x20u && rs2 == 1u) set_fp_op(boom::uopFCVT_S_D, 1, boom::IQT_FP, kFU_FPU, boom::RT_FLT, boom::RT_FLT, boom::RT_X, 0);
            else if (f7 == 0x21u && rs2 == 0u) set_fp_op(boom::uopFCVT_D_S, 0, boom::IQT_FP, kFU_FPU, boom::RT_FLT, boom::RT_FLT, boom::RT_X, 0);
            else if (hi5 == 0x14u && f3 <= 2u) set_fp_op(s ? boom::uopCMPR_S : boom::uopCMPR_D, s, boom::IQT_FP, kFU_F2I, boom::RT_FIX, boom::RT_FLT, boom::RT_FLT, 0);
            else if (hi5 == 0x18u && rs2 <= 3u) set_fp_op(s ? boom::uopFCVT_X_S : boom::uopFCVT_X_D, s, boom::IQT_FP, kFU_F2I, boom::RT_FIX, boom::RT_FLT, boom::RT_X, 0);
            else if (hi5 == 0x1au && rs2 <= 3u) set_fp_op(s ? boom::uopFCVT_S_X : boom::uopFCVT_D_X, s, boom::IQT_INT, kFU_I2F, boom::RT_FLT, boom::RT_FIX, boom::RT_X, 0);
            else if (hi5 == 0x1cu && rs2 == 0u && f3 == 0u) set_fp_op(s ? boom::uopFMV_X_W : boom::uopFMV_X_D, s, boom::IQT_FP, kFU_F2I, boom::RT_FIX, boom::RT_FLT, boom::RT_X, 0);
            else if (hi5 == 0x1cu && rs2 == 0u && f3 == 1u) set_fp_op(s ? boom::uopFCLASS_S : boom::uopFCLASS_D, s, boom::IQT_FP, kFU_F2I, boom::RT_FIX, boom::RT_FLT, boom::RT_X, 0);
            else if (hi5 == 0x1eu && rs2 == 0u && f3 == 0u) set_fp_op(s ? boom::uopFMV_W_X : boom::uopFMV_D_X, s, boom::IQT_INT, kFU_I2F, boom::RT_FLT, boom::RT_FIX, boom::RT_X, 0);
          }
          break;
        case 0x63u: // BRANCH
          if (f3 == 0u || f3 == 1u || f3 >= 4u) {
            static constexpr uint8_t kBr[8] = {boom::uopBEQ, boom::uopBNE, 0, 0, boom::uopBLT, boom::uopBGE, boom::uopBLTU, boom::uopBGEU};
            c.legal = 1; c.uopc = kBr[f3]; c.iq_type = boom::IQT_INT; c.fu_code = kFU_ALU;
            c.dst_type = boom::RT_X; c.rs1_type = boom::RT_FIX; c.rs2_type = boom::RT_FIX;
            c.imm_sel = boom::IS_B; c.is_br = 1;
          }
          break;
        case 0x67u: // JALR
          if (f3 == 0u) {
            c.legal = 1; c.uopc = boom::uopJALR; c.iq_type = boom::IQT_INT; c.fu_code = kFU_JMP;
            c.dst_type = boom::RT_FIX; c.rs1_type = boom::RT_FIX; c.rs2_type = boom::RT_X; c.imm_sel = boom::IS_I;
          }
          break;
        case 0x6fu: // JAL
          c.legal = 1; c.uopc = boom::uopJAL; c.iq_type = boom::IQT_INT; c.fu_code = kFU_JMP;
          c.dst_type = boom::RT_FIX; c.rs1_type = boom::RT_X; c.rs2_type = boom::RT_X; c.imm_sel = boom::IS_J;
          break;
        case 0x73u: // SYSTEM
          if (f3 == 1u || f3 == 2u || f3 == 3u || f3 == 5u || f3 == 6u || f3 == 7u) {
            static constexpr uint8_t kCsrUop[8] = {0, boom::uopCSRRW, boom::uopCSRRS, boom::uopCSRRC, 0, boom::uopCSRRWI, boom::uopCSRRSI, boom::uopCSRRCI};
            static constexpr uint8_t kCsrCmd[8] = {0, kCSR_W, kCSR_S, kCSR_C, 0, kCSR_W, kCSR_S, kCSR_C};
            c.legal = 1; c.uopc = kCsrUop[f3]; c.iq_type = boom::IQT_INT; c.fu_code = kFU_CSR;
            c.dst_type = boom::RT_FIX; c.rs1_type = (f3 < 4u) ? boom::RT_FIX : boom::RT_PAS; c.rs2_type = boom::RT_X;
            c.imm_sel = boom::IS_I; c.inst_unique = 1; c.flush_on_commit = 1; c.csr_cmd = kCsrCmd[f3];
          } else if (f3 == 0u) {
            if (inst == 0x00000073u || inst == 0x00100073u || inst == 0x10200073u ||
                inst == 0x30200073u || inst == 0x7b200073u || inst == 0x10500073u) {
              c.legal = 1; c.uopc = (inst == 0x10500073u) ? boom::uopWFI : boom::uopERET;
              c.iq_type = boom::IQT_INT; c.fu_code = kFU_CSR;
              c.dst_type = boom::RT_X; c.rs1_type = boom::RT_X; c.rs2_type = boom::RT_X;
              c.is_sys_pc2epc = (inst == 0x00000073u || inst == 0x00100073u);
              c.inst_unique = 1; c.flush_on_commit = 1; c.csr_cmd = kCSR_I;
            } else if ((inst & 0xfe007fffu) == 0x12000073u) {
              c.legal = 1; c.uopc = boom::uopSFENCE; c.iq_type = boom::IQT_MEM; c.fu_code = kFU_MEM;
              c.dst_type = boom::RT_X; c.rs1_type = boom::RT_FIX; c.rs2_type = boom::RT_FIX;
              c.mem_cmd = kM_SFENCE; c.inst_unique = 1; c.flush_on_commit = 1;
            }
          }
          break;
        default: break;
      }
      return c;
    }

    // decode.scala:520-600 DecodeUnit (phase 0 portion before CSR illegal/write_flush)
    LLMCPP_HELPER void decode_uop_ph0(boom::MicroOp& u, uint8_t& cs_legal, uint8_t& cs_csr_cmd,
                                      bool interrupt, uint64_t interrupt_cause) {
      const uint32_t inst = u.inst;
      const DecCtrl cs = decode_ctrl(inst);
      cs_legal = cs.legal;
      cs_csr_cmd = cs.csr_cmd;

      const bool int_fire = interrupt && !u.is_sfb;
      u.exc_cause = int_fire ? interrupt_cause :
                    u.bp_debug_if ? 14ull :
                    u.bp_xcpt_if ? 3ull :
                    u.xcpt_pf_if ? 12ull :
                    u.xcpt_ae_if ? 1ull : 2ull;

      u.uopc = cs.uopc;
      u.iq_type = cs.iq_type;
      u.fu_code = cs.fu_code;

      const uint8_t rd = (inst >> boom::RD_LSB) & 0x1fu;
      const uint8_t r1 = (inst >> boom::RS1_LSB) & 0x1fu;
      const uint8_t r2 = (inst >> boom::RS2_LSB) & 0x1fu;
      const uint8_t r3 = (inst >> boom::RS3_LSB) & 0x1fu;
      u.ldst = rd; u.lrs1 = r1; u.lrs2 = r2; u.lrs3 = r3;
      u.ldst_val = (cs.dst_type != boom::RT_X) && !(rd == 0u && cs.dst_type == boom::RT_FIX);
      u.dst_rtype = cs.dst_type;
      u.lrs1_rtype = cs.rs1_type;
      u.lrs2_rtype = cs.rs2_type;
      u.frs3_en = cs.frs3_en;
      u.fp_val = cs.fp_val;
      u.fp_single = cs.fp_single;
      u.mem_cmd = cs.mem_cmd;
      u.mem_size = (cs.mem_cmd == kM_SFENCE || cs.mem_cmd == kM_FLUSH_ALL)
                   ? (uint8_t)(((r2 != 0u) << 1) | (r1 != 0u))
                   : (uint8_t)((inst >> 12) & 0x3u);
      u.mem_signed = ((inst >> 14) & 1u) ^ 1u;
      u.uses_ldq = cs.uses_ldq;
      u.uses_stq = cs.uses_stq;
      u.is_amo = cs.is_amo;
      u.is_fence = cs.is_fence;
      u.is_fencei = cs.is_fencei;
      u.is_sys_pc2epc = cs.is_sys_pc2epc;
      u.is_unique = cs.inst_unique;
      u.flush_on_commit = cs.flush_on_commit;
      u.bypassable = cs.bypassable;

      const uint32_t di24_20 = (cs.imm_sel == boom::IS_B || cs.imm_sel == boom::IS_S) ? rd : r2;
      u.imm_packed = (((inst >> 25) & 0x7fu) << 13) | (di24_20 << 8) | ((inst >> 12) & 0xffu);
      u.is_br = cs.is_br;
      u.is_jal = (cs.uopc == boom::uopJAL);
      u.is_jalr = (cs.uopc == boom::uopJALR);
    }

    // func-unit-decode.scala:307-355 RegisterReadDecode_1..3 exact PLA LUT
    // Packed bits: [3:0] br_type, [5:4] op1_sel, [8:6] op2_sel, [11:9] imm_sel,
    //              [16:12] op_fcn, [17] fcn_dw, [20:18] csr_cmd
    static constexpr uint32_t kRrdTable[3][128] = {
      { // Port 0: AluRRdDecode + MemRRdDecode
        0x020040u, 0x020040u, 0x020240u, 0x03f200u, 0x020650u, 0x020040u, 0x027040u, 0x026040u,
        0x024040u, 0x02c040u, 0x02e040u, 0x021040u, 0x02b040u, 0x025040u, 0x021000u, 0x020000u,
        0x02a400u, 0x02c400u, 0x02e400u, 0x027400u, 0x026400u, 0x024400u, 0x02b400u, 0x025400u,
        0x02a402u, 0x02a401u, 0x02c403u, 0x02e404u, 0x02c405u, 0x02e406u, 0x020400u, 0x020400u,
        0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020000u, 0x020040u, 0x020000u, 0x000040u, 0x000000u, 0x00a000u, 0x001040u, 0x001000u,
        0x00b040u, 0x00b000u, 0x005040u, 0x005000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u,
        0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u,
        0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u,
        0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u, 0x020080u,
        0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020000u, 0x020000u, 0x020000u, 0x03f000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u
      },
      { // Port 1: AluRRdDecode + JmpRRdDecode + MulDivRRdDecode + IfmvRRdDecode
        0x020040u, 0x020040u, 0x020040u, 0x020040u, 0x020650u, 0x020040u, 0x027040u, 0x026040u,
        0x024040u, 0x02c040u, 0x02e040u, 0x021040u, 0x02b040u, 0x025040u, 0x021000u, 0x020000u,
        0x02a400u, 0x02c400u, 0x02e400u, 0x027400u, 0x026400u, 0x024400u, 0x02b400u, 0x025400u,
        0x02a402u, 0x02a401u, 0x02c403u, 0x02e404u, 0x02c405u, 0x02e406u, 0x020400u, 0x020400u,
        0x020020u, 0x020060u, 0x020020u, 0x020060u, 0x0208a0u, 0x0208e7u, 0x0200e8u, 0x020660u,
        0x020000u, 0x020040u, 0x020000u, 0x000040u, 0x000000u, 0x00a000u, 0x001040u, 0x001000u,
        0x00b040u, 0x00b000u, 0x005040u, 0x005000u, 0x020000u, 0x021000u, 0x023000u, 0x022000u,
        0x000000u, 0x024000u, 0x025000u, 0x026000u, 0x027000u, 0x004000u, 0x005000u, 0x006000u,
        0x007000u, 0x020000u, 0x020000u, 0x020000u, 0x03f000u, 0x03f000u, 0x020000u, 0x020000u,
        0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x03f000u, 0x03f000u, 0x020000u, 0x020000u,
        0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u
      },
      { // Port 2: AluRRdDecode + MulDivRRdDecode + CsrRRdDecode
        0x020040u, 0x020040u, 0x020040u, 0x020040u, 0x020650u, 0x020040u, 0x027040u, 0x026040u,
        0x024040u, 0x02c040u, 0x02e040u, 0x021040u, 0x02b040u, 0x025040u, 0x021000u, 0x020000u,
        0x02a000u, 0x02c000u, 0x02e000u, 0x027000u, 0x026000u, 0x024000u, 0x02b000u, 0x025000u,
        0x02a482u, 0x02a481u, 0x02c483u, 0x02e484u, 0x02c485u, 0x02e486u, 0x160080u, 0x1a0080u,
        0x1e0080u, 0x160110u, 0x1a0110u, 0x1e0110u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020000u, 0x020040u, 0x020000u, 0x000040u, 0x000000u, 0x00a000u, 0x001040u, 0x001000u,
        0x00b040u, 0x00b000u, 0x005040u, 0x005000u, 0x020000u, 0x021000u, 0x023000u, 0x022000u,
        0x000000u, 0x024000u, 0x025000u, 0x026000u, 0x027000u, 0x004000u, 0x005000u, 0x006000u,
        0x007000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u, 0x020000u,
        0x020110u, 0x020110u, 0x020110u, 0x020110u, 0x020110u, 0x020110u, 0x020110u, 0x020110u,
        0x020110u, 0x120110u, 0x120110u, 0x020110u, 0x020110u, 0x020110u, 0x020110u, 0x020110u,
        0x020110u, 0x020110u, 0x020110u, 0x020110u, 0x020110u, 0x020110u, 0x020110u, 0x020110u,
        0x020110u, 0x020110u, 0x020110u, 0x020110u, 0x020110u, 0x020110u, 0x020110u, 0x020110u
      }
    };

    LLMCPP_HELPER void rrd_decode(int port, boom::MicroOp& u) {
      const uint32_t e = kRrdTable[port][u.uopc & 0x7fu];
      u.ctrl_br_type = e & 0xfu;
      u.ctrl_op1_sel = (e >> 4) & 0x3u;
      u.ctrl_op2_sel = (e >> 6) & 0x7u;
      u.ctrl_imm_sel = (e >> 9) & 0x7u;
      u.ctrl_op_fcn  = (e >> 12) & 0x1fu;
      u.ctrl_fcn_dw  = (e >> 17) & 0x1u;
      const uint8_t raw_csr = (e >> 18) & 0x7u;
      const bool csr_ren = (raw_csr == kCSR_S || raw_csr == kCSR_C) && (u.prs1 == 0u);
      u.ctrl_csr_cmd = (port == 2) ? (csr_ren ? kCSR_R : raw_csr) : 0u;
      u.ctrl_is_load = (u.uopc == boom::uopLD);
      u.ctrl_is_sta  = (u.uopc == boom::uopSTA || u.uopc == boom::uopAMO_AG);
      u.ctrl_is_std  = (u.uopc == boom::uopSTD) || (u.ctrl_is_sta && u.lrs2_rtype == boom::RT_FIX);
      if (u.uopc == boom::uopAMO_AG || (u.uopc == boom::uopLD && u.mem_cmd == kM_XLR)) {
        u.imm_packed = 0u;
      }
    }

    // Store helpers for split-phase MicroOp output groups
    LLMCPP_HELPER void store_dec_uop0_ph0(Out_0& out, const boom::MicroOp& v) {
      out.rename_stage__io_dec_uops_0_uopc = v.uopc;
      out.rename_stage__io_dec_uops_0_inst = v.inst;
      out.rename_stage__io_dec_uops_0_debug_inst = v.debug_inst;
      out.rename_stage__io_dec_uops_0_is_rvc = v.is_rvc;
      out.rename_stage__io_dec_uops_0_debug_pc = v.debug_pc;
      out.rename_stage__io_dec_uops_0_iq_type = v.iq_type;
      out.rename_stage__io_dec_uops_0_fu_code = v.fu_code;
      out.rename_stage__io_dec_uops_0_is_br = v.is_br;
      out.rename_stage__io_dec_uops_0_is_jalr = v.is_jalr;
      out.rename_stage__io_dec_uops_0_is_jal = v.is_jal;
      out.rename_stage__io_dec_uops_0_is_sfb = v.is_sfb;
      out.rename_stage__io_dec_uops_0_ftq_idx = v.ftq_idx;
      out.rename_stage__io_dec_uops_0_edge_inst = v.edge_inst;
      out.rename_stage__io_dec_uops_0_pc_lob = v.pc_lob;
      out.rename_stage__io_dec_uops_0_taken = v.taken;
      out.rename_stage__io_dec_uops_0_imm_packed = v.imm_packed;
      out.rename_stage__io_dec_uops_0_exc_cause = v.exc_cause;
      out.rename_stage__io_dec_uops_0_bypassable = v.bypassable;
      out.rename_stage__io_dec_uops_0_mem_cmd = v.mem_cmd;
      out.rename_stage__io_dec_uops_0_mem_size = v.mem_size;
      out.rename_stage__io_dec_uops_0_mem_signed = v.mem_signed;
      out.rename_stage__io_dec_uops_0_is_fence = v.is_fence;
      out.rename_stage__io_dec_uops_0_is_fencei = v.is_fencei;
      out.rename_stage__io_dec_uops_0_is_amo = v.is_amo;
      out.rename_stage__io_dec_uops_0_uses_ldq = v.uses_ldq;
      out.rename_stage__io_dec_uops_0_uses_stq = v.uses_stq;
      out.rename_stage__io_dec_uops_0_is_sys_pc2epc = v.is_sys_pc2epc;
      out.rename_stage__io_dec_uops_0_is_unique = v.is_unique;
      out.rename_stage__io_dec_uops_0_ldst = v.ldst;
      out.rename_stage__io_dec_uops_0_lrs1 = v.lrs1;
      out.rename_stage__io_dec_uops_0_lrs2 = v.lrs2;
      out.rename_stage__io_dec_uops_0_lrs3 = v.lrs3;
      out.rename_stage__io_dec_uops_0_ldst_val = v.ldst_val;
      out.rename_stage__io_dec_uops_0_dst_rtype = v.dst_rtype;
      out.rename_stage__io_dec_uops_0_lrs1_rtype = v.lrs1_rtype;
      out.rename_stage__io_dec_uops_0_lrs2_rtype = v.lrs2_rtype;
      out.rename_stage__io_dec_uops_0_frs3_en = v.frs3_en;
      out.rename_stage__io_dec_uops_0_fp_val = v.fp_val;
      out.rename_stage__io_dec_uops_0_fp_single = v.fp_single;
      out.rename_stage__io_dec_uops_0_xcpt_pf_if = v.xcpt_pf_if;
      out.rename_stage__io_dec_uops_0_xcpt_ae_if = v.xcpt_ae_if;
      out.rename_stage__io_dec_uops_0_bp_debug_if = v.bp_debug_if;
      out.rename_stage__io_dec_uops_0_bp_xcpt_if = v.bp_xcpt_if;
      out.rename_stage__io_dec_uops_0_debug_fsrc = v.debug_fsrc;

      out.fp_rename_stage__io_dec_uops_0_is_br = v.is_br;
      out.fp_rename_stage__io_dec_uops_0_is_jalr = v.is_jalr;
      out.fp_rename_stage__io_dec_uops_0_is_sfb = v.is_sfb;
      out.fp_rename_stage__io_dec_uops_0_ldst = v.ldst;
      out.fp_rename_stage__io_dec_uops_0_lrs1 = v.lrs1;
      out.fp_rename_stage__io_dec_uops_0_lrs2 = v.lrs2;
      out.fp_rename_stage__io_dec_uops_0_lrs3 = v.lrs3;
      out.fp_rename_stage__io_dec_uops_0_ldst_val = v.ldst_val;
      out.fp_rename_stage__io_dec_uops_0_dst_rtype = v.dst_rtype;
      out.fp_rename_stage__io_dec_uops_0_lrs1_rtype = v.lrs1_rtype;
      out.fp_rename_stage__io_dec_uops_0_lrs2_rtype = v.lrs2_rtype;
      out.fp_rename_stage__io_dec_uops_0_frs3_en = v.frs3_en;
    }

    LLMCPP_HELPER void store_dec_uop1_ph0(Out_0& out, const boom::MicroOp& v) {
      out.rename_stage__io_dec_uops_1_uopc = v.uopc;
      out.rename_stage__io_dec_uops_1_inst = v.inst;
      out.rename_stage__io_dec_uops_1_debug_inst = v.debug_inst;
      out.rename_stage__io_dec_uops_1_is_rvc = v.is_rvc;
      out.rename_stage__io_dec_uops_1_debug_pc = v.debug_pc;
      out.rename_stage__io_dec_uops_1_iq_type = v.iq_type;
      out.rename_stage__io_dec_uops_1_fu_code = v.fu_code;
      out.rename_stage__io_dec_uops_1_is_br = v.is_br;
      out.rename_stage__io_dec_uops_1_is_jalr = v.is_jalr;
      out.rename_stage__io_dec_uops_1_is_jal = v.is_jal;
      out.rename_stage__io_dec_uops_1_is_sfb = v.is_sfb;
      out.rename_stage__io_dec_uops_1_br_tag = v.br_tag;
      out.rename_stage__io_dec_uops_1_ftq_idx = v.ftq_idx;
      out.rename_stage__io_dec_uops_1_edge_inst = v.edge_inst;
      out.rename_stage__io_dec_uops_1_pc_lob = v.pc_lob;
      out.rename_stage__io_dec_uops_1_taken = v.taken;
      out.rename_stage__io_dec_uops_1_imm_packed = v.imm_packed;
      out.rename_stage__io_dec_uops_1_exc_cause = v.exc_cause;
      out.rename_stage__io_dec_uops_1_bypassable = v.bypassable;
      out.rename_stage__io_dec_uops_1_mem_cmd = v.mem_cmd;
      out.rename_stage__io_dec_uops_1_mem_size = v.mem_size;
      out.rename_stage__io_dec_uops_1_mem_signed = v.mem_signed;
      out.rename_stage__io_dec_uops_1_is_fence = v.is_fence;
      out.rename_stage__io_dec_uops_1_is_fencei = v.is_fencei;
      out.rename_stage__io_dec_uops_1_is_amo = v.is_amo;
      out.rename_stage__io_dec_uops_1_uses_ldq = v.uses_ldq;
      out.rename_stage__io_dec_uops_1_uses_stq = v.uses_stq;
      out.rename_stage__io_dec_uops_1_is_sys_pc2epc = v.is_sys_pc2epc;
      out.rename_stage__io_dec_uops_1_is_unique = v.is_unique;
      out.rename_stage__io_dec_uops_1_ldst = v.ldst;
      out.rename_stage__io_dec_uops_1_lrs1 = v.lrs1;
      out.rename_stage__io_dec_uops_1_lrs2 = v.lrs2;
      out.rename_stage__io_dec_uops_1_lrs3 = v.lrs3;
      out.rename_stage__io_dec_uops_1_ldst_val = v.ldst_val;
      out.rename_stage__io_dec_uops_1_dst_rtype = v.dst_rtype;
      out.rename_stage__io_dec_uops_1_lrs1_rtype = v.lrs1_rtype;
      out.rename_stage__io_dec_uops_1_lrs2_rtype = v.lrs2_rtype;
      out.rename_stage__io_dec_uops_1_frs3_en = v.frs3_en;
      out.rename_stage__io_dec_uops_1_fp_val = v.fp_val;
      out.rename_stage__io_dec_uops_1_fp_single = v.fp_single;
      out.rename_stage__io_dec_uops_1_xcpt_pf_if = v.xcpt_pf_if;
      out.rename_stage__io_dec_uops_1_xcpt_ae_if = v.xcpt_ae_if;
      out.rename_stage__io_dec_uops_1_bp_debug_if = v.bp_debug_if;
      out.rename_stage__io_dec_uops_1_bp_xcpt_if = v.bp_xcpt_if;
      out.rename_stage__io_dec_uops_1_debug_fsrc = v.debug_fsrc;

      BoomCore_glue_io::store_fp_rename_stage__io_dec_uops_1(out, v);
    }

    // Store the 55 phase-0 fields of dis_uops(1) to FpPipeline, int_issue_unit, and mem_issue_unit
    LLMCPP_HELPER void store_dis_uop1_ph0(Out_0& out, const In_0& in, uint8_t pdst1, uint8_t rob_idx1) {
      auto fanout = [&](auto& dst_fp, auto& dst_int, auto& dst_mem, auto val) {
        dst_fp = val; dst_int = val; dst_mem = val;
      };
      fanout(out.FpPipeline__io_dis_uops_1_bits_uopc, out.int_issue_unit__io_dis_uops_1_bits_uopc, out.mem_issue_unit__io_dis_uops_1_bits_uopc, in.rename_stage__io_ren2_uops_1_uopc);
      fanout(out.FpPipeline__io_dis_uops_1_bits_inst, out.int_issue_unit__io_dis_uops_1_bits_inst, out.mem_issue_unit__io_dis_uops_1_bits_inst, in.rename_stage__io_ren2_uops_1_inst);
      fanout(out.FpPipeline__io_dis_uops_1_bits_debug_inst, out.int_issue_unit__io_dis_uops_1_bits_debug_inst, out.mem_issue_unit__io_dis_uops_1_bits_debug_inst, in.rename_stage__io_ren2_uops_1_debug_inst);
      fanout(out.FpPipeline__io_dis_uops_1_bits_is_rvc, out.int_issue_unit__io_dis_uops_1_bits_is_rvc, out.mem_issue_unit__io_dis_uops_1_bits_is_rvc, in.rename_stage__io_ren2_uops_1_is_rvc);
      fanout(out.FpPipeline__io_dis_uops_1_bits_debug_pc, out.int_issue_unit__io_dis_uops_1_bits_debug_pc, out.mem_issue_unit__io_dis_uops_1_bits_debug_pc, in.rename_stage__io_ren2_uops_1_debug_pc);
      fanout(out.FpPipeline__io_dis_uops_1_bits_iq_type, out.int_issue_unit__io_dis_uops_1_bits_iq_type, out.mem_issue_unit__io_dis_uops_1_bits_iq_type, in.rename_stage__io_ren2_uops_1_iq_type);
      fanout(out.FpPipeline__io_dis_uops_1_bits_fu_code, out.int_issue_unit__io_dis_uops_1_bits_fu_code, out.mem_issue_unit__io_dis_uops_1_bits_fu_code, in.rename_stage__io_ren2_uops_1_fu_code);
      fanout(out.FpPipeline__io_dis_uops_1_bits_is_br, out.int_issue_unit__io_dis_uops_1_bits_is_br, out.mem_issue_unit__io_dis_uops_1_bits_is_br, in.rename_stage__io_ren2_uops_1_is_br);
      fanout(out.FpPipeline__io_dis_uops_1_bits_is_jalr, out.int_issue_unit__io_dis_uops_1_bits_is_jalr, out.mem_issue_unit__io_dis_uops_1_bits_is_jalr, in.rename_stage__io_ren2_uops_1_is_jalr);
      fanout(out.FpPipeline__io_dis_uops_1_bits_is_jal, out.int_issue_unit__io_dis_uops_1_bits_is_jal, out.mem_issue_unit__io_dis_uops_1_bits_is_jal, in.rename_stage__io_ren2_uops_1_is_jal);
      fanout(out.FpPipeline__io_dis_uops_1_bits_is_sfb, out.int_issue_unit__io_dis_uops_1_bits_is_sfb, out.mem_issue_unit__io_dis_uops_1_bits_is_sfb, in.rename_stage__io_ren2_uops_1_is_sfb);
      fanout(out.FpPipeline__io_dis_uops_1_bits_br_mask, out.int_issue_unit__io_dis_uops_1_bits_br_mask, out.mem_issue_unit__io_dis_uops_1_bits_br_mask, in.rename_stage__io_ren2_uops_1_br_mask);
      fanout(out.FpPipeline__io_dis_uops_1_bits_br_tag, out.int_issue_unit__io_dis_uops_1_bits_br_tag, out.mem_issue_unit__io_dis_uops_1_bits_br_tag, in.rename_stage__io_ren2_uops_1_br_tag);
      fanout(out.FpPipeline__io_dis_uops_1_bits_ftq_idx, out.int_issue_unit__io_dis_uops_1_bits_ftq_idx, out.mem_issue_unit__io_dis_uops_1_bits_ftq_idx, in.rename_stage__io_ren2_uops_1_ftq_idx);
      fanout(out.FpPipeline__io_dis_uops_1_bits_edge_inst, out.int_issue_unit__io_dis_uops_1_bits_edge_inst, out.mem_issue_unit__io_dis_uops_1_bits_edge_inst, in.rename_stage__io_ren2_uops_1_edge_inst);
      fanout(out.FpPipeline__io_dis_uops_1_bits_pc_lob, out.int_issue_unit__io_dis_uops_1_bits_pc_lob, out.mem_issue_unit__io_dis_uops_1_bits_pc_lob, in.rename_stage__io_ren2_uops_1_pc_lob);
      fanout(out.FpPipeline__io_dis_uops_1_bits_taken, out.int_issue_unit__io_dis_uops_1_bits_taken, out.mem_issue_unit__io_dis_uops_1_bits_taken, in.rename_stage__io_ren2_uops_1_taken);
      fanout(out.FpPipeline__io_dis_uops_1_bits_imm_packed, out.int_issue_unit__io_dis_uops_1_bits_imm_packed, out.mem_issue_unit__io_dis_uops_1_bits_imm_packed, in.rename_stage__io_ren2_uops_1_imm_packed);
      fanout(out.FpPipeline__io_dis_uops_1_bits_csr_addr, out.int_issue_unit__io_dis_uops_1_bits_csr_addr, out.mem_issue_unit__io_dis_uops_1_bits_csr_addr, in.rename_stage__io_ren2_uops_1_csr_addr);
      fanout(out.FpPipeline__io_dis_uops_1_bits_rob_idx, out.int_issue_unit__io_dis_uops_1_bits_rob_idx, out.mem_issue_unit__io_dis_uops_1_bits_rob_idx, rob_idx1);
      fanout(out.FpPipeline__io_dis_uops_1_bits_rxq_idx, out.int_issue_unit__io_dis_uops_1_bits_rxq_idx, out.mem_issue_unit__io_dis_uops_1_bits_rxq_idx, in.rename_stage__io_ren2_uops_1_rxq_idx);
      fanout(out.FpPipeline__io_dis_uops_1_bits_pdst, out.int_issue_unit__io_dis_uops_1_bits_pdst, out.mem_issue_unit__io_dis_uops_1_bits_pdst, pdst1);
      fanout(out.FpPipeline__io_dis_uops_1_bits_exception, out.int_issue_unit__io_dis_uops_1_bits_exception, out.mem_issue_unit__io_dis_uops_1_bits_exception, in.rename_stage__io_ren2_uops_1_exception);
      fanout(out.FpPipeline__io_dis_uops_1_bits_exc_cause, out.int_issue_unit__io_dis_uops_1_bits_exc_cause, out.mem_issue_unit__io_dis_uops_1_bits_exc_cause, in.rename_stage__io_ren2_uops_1_exc_cause);
      fanout(out.FpPipeline__io_dis_uops_1_bits_bypassable, out.int_issue_unit__io_dis_uops_1_bits_bypassable, out.mem_issue_unit__io_dis_uops_1_bits_bypassable, in.rename_stage__io_ren2_uops_1_bypassable);
      fanout(out.FpPipeline__io_dis_uops_1_bits_mem_cmd, out.int_issue_unit__io_dis_uops_1_bits_mem_cmd, out.mem_issue_unit__io_dis_uops_1_bits_mem_cmd, in.rename_stage__io_ren2_uops_1_mem_cmd);
      fanout(out.FpPipeline__io_dis_uops_1_bits_mem_size, out.int_issue_unit__io_dis_uops_1_bits_mem_size, out.mem_issue_unit__io_dis_uops_1_bits_mem_size, in.rename_stage__io_ren2_uops_1_mem_size);
      fanout(out.FpPipeline__io_dis_uops_1_bits_mem_signed, out.int_issue_unit__io_dis_uops_1_bits_mem_signed, out.mem_issue_unit__io_dis_uops_1_bits_mem_signed, in.rename_stage__io_ren2_uops_1_mem_signed);
      fanout(out.FpPipeline__io_dis_uops_1_bits_is_fence, out.int_issue_unit__io_dis_uops_1_bits_is_fence, out.mem_issue_unit__io_dis_uops_1_bits_is_fence, in.rename_stage__io_ren2_uops_1_is_fence);
      fanout(out.FpPipeline__io_dis_uops_1_bits_is_fencei, out.int_issue_unit__io_dis_uops_1_bits_is_fencei, out.mem_issue_unit__io_dis_uops_1_bits_is_fencei, in.rename_stage__io_ren2_uops_1_is_fencei);
      fanout(out.FpPipeline__io_dis_uops_1_bits_is_amo, out.int_issue_unit__io_dis_uops_1_bits_is_amo, out.mem_issue_unit__io_dis_uops_1_bits_is_amo, in.rename_stage__io_ren2_uops_1_is_amo);
      fanout(out.FpPipeline__io_dis_uops_1_bits_uses_ldq, out.int_issue_unit__io_dis_uops_1_bits_uses_ldq, out.mem_issue_unit__io_dis_uops_1_bits_uses_ldq, in.rename_stage__io_ren2_uops_1_uses_ldq);
      fanout(out.FpPipeline__io_dis_uops_1_bits_uses_stq, out.int_issue_unit__io_dis_uops_1_bits_uses_stq, out.mem_issue_unit__io_dis_uops_1_bits_uses_stq, in.rename_stage__io_ren2_uops_1_uses_stq);
      fanout(out.FpPipeline__io_dis_uops_1_bits_is_sys_pc2epc, out.int_issue_unit__io_dis_uops_1_bits_is_sys_pc2epc, out.mem_issue_unit__io_dis_uops_1_bits_is_sys_pc2epc, in.rename_stage__io_ren2_uops_1_is_sys_pc2epc);
      fanout(out.FpPipeline__io_dis_uops_1_bits_is_unique, out.int_issue_unit__io_dis_uops_1_bits_is_unique, out.mem_issue_unit__io_dis_uops_1_bits_is_unique, in.rename_stage__io_ren2_uops_1_is_unique);
      fanout(out.FpPipeline__io_dis_uops_1_bits_flush_on_commit, out.int_issue_unit__io_dis_uops_1_bits_flush_on_commit, out.mem_issue_unit__io_dis_uops_1_bits_flush_on_commit, in.rename_stage__io_ren2_uops_1_flush_on_commit);
      fanout(out.FpPipeline__io_dis_uops_1_bits_ldst_is_rs1, out.int_issue_unit__io_dis_uops_1_bits_ldst_is_rs1, out.mem_issue_unit__io_dis_uops_1_bits_ldst_is_rs1, in.rename_stage__io_ren2_uops_1_ldst_is_rs1);
      fanout(out.FpPipeline__io_dis_uops_1_bits_ldst, out.int_issue_unit__io_dis_uops_1_bits_ldst, out.mem_issue_unit__io_dis_uops_1_bits_ldst, in.rename_stage__io_ren2_uops_1_ldst);
      fanout(out.FpPipeline__io_dis_uops_1_bits_lrs1, out.int_issue_unit__io_dis_uops_1_bits_lrs1, out.mem_issue_unit__io_dis_uops_1_bits_lrs1, in.rename_stage__io_ren2_uops_1_lrs1);
      fanout(out.FpPipeline__io_dis_uops_1_bits_lrs2, out.int_issue_unit__io_dis_uops_1_bits_lrs2, out.mem_issue_unit__io_dis_uops_1_bits_lrs2, in.rename_stage__io_ren2_uops_1_lrs2);
      fanout(out.FpPipeline__io_dis_uops_1_bits_lrs3, out.int_issue_unit__io_dis_uops_1_bits_lrs3, out.mem_issue_unit__io_dis_uops_1_bits_lrs3, in.rename_stage__io_ren2_uops_1_lrs3);
      fanout(out.FpPipeline__io_dis_uops_1_bits_ldst_val, out.int_issue_unit__io_dis_uops_1_bits_ldst_val, out.mem_issue_unit__io_dis_uops_1_bits_ldst_val, in.rename_stage__io_ren2_uops_1_ldst_val);
      fanout(out.FpPipeline__io_dis_uops_1_bits_dst_rtype, out.int_issue_unit__io_dis_uops_1_bits_dst_rtype, out.mem_issue_unit__io_dis_uops_1_bits_dst_rtype, in.rename_stage__io_ren2_uops_1_dst_rtype);
      fanout(out.FpPipeline__io_dis_uops_1_bits_lrs1_rtype, out.int_issue_unit__io_dis_uops_1_bits_lrs1_rtype, out.mem_issue_unit__io_dis_uops_1_bits_lrs1_rtype, in.rename_stage__io_ren2_uops_1_lrs1_rtype);
      fanout(out.FpPipeline__io_dis_uops_1_bits_lrs2_rtype, out.int_issue_unit__io_dis_uops_1_bits_lrs2_rtype, out.mem_issue_unit__io_dis_uops_1_bits_lrs2_rtype, in.rename_stage__io_ren2_uops_1_lrs2_rtype);
      fanout(out.FpPipeline__io_dis_uops_1_bits_frs3_en, out.int_issue_unit__io_dis_uops_1_bits_frs3_en, out.mem_issue_unit__io_dis_uops_1_bits_frs3_en, in.rename_stage__io_ren2_uops_1_frs3_en);
      fanout(out.FpPipeline__io_dis_uops_1_bits_fp_val, out.int_issue_unit__io_dis_uops_1_bits_fp_val, out.mem_issue_unit__io_dis_uops_1_bits_fp_val, in.rename_stage__io_ren2_uops_1_fp_val);
      fanout(out.FpPipeline__io_dis_uops_1_bits_fp_single, out.int_issue_unit__io_dis_uops_1_bits_fp_single, out.mem_issue_unit__io_dis_uops_1_bits_fp_single, in.rename_stage__io_ren2_uops_1_fp_single);
      fanout(out.FpPipeline__io_dis_uops_1_bits_xcpt_pf_if, out.int_issue_unit__io_dis_uops_1_bits_xcpt_pf_if, out.mem_issue_unit__io_dis_uops_1_bits_xcpt_pf_if, in.rename_stage__io_ren2_uops_1_xcpt_pf_if);
      fanout(out.FpPipeline__io_dis_uops_1_bits_xcpt_ae_if, out.int_issue_unit__io_dis_uops_1_bits_xcpt_ae_if, out.mem_issue_unit__io_dis_uops_1_bits_xcpt_ae_if, in.rename_stage__io_ren2_uops_1_xcpt_ae_if);
      fanout(out.FpPipeline__io_dis_uops_1_bits_xcpt_ma_if, out.int_issue_unit__io_dis_uops_1_bits_xcpt_ma_if, out.mem_issue_unit__io_dis_uops_1_bits_xcpt_ma_if, in.rename_stage__io_ren2_uops_1_xcpt_ma_if);
      fanout(out.FpPipeline__io_dis_uops_1_bits_bp_debug_if, out.int_issue_unit__io_dis_uops_1_bits_bp_debug_if, out.mem_issue_unit__io_dis_uops_1_bits_bp_debug_if, in.rename_stage__io_ren2_uops_1_bp_debug_if);
      fanout(out.FpPipeline__io_dis_uops_1_bits_bp_xcpt_if, out.int_issue_unit__io_dis_uops_1_bits_bp_xcpt_if, out.mem_issue_unit__io_dis_uops_1_bits_bp_xcpt_if, in.rename_stage__io_ren2_uops_1_bp_xcpt_if);
      fanout(out.FpPipeline__io_dis_uops_1_bits_debug_fsrc, out.int_issue_unit__io_dis_uops_1_bits_debug_fsrc, out.mem_issue_unit__io_dis_uops_1_bits_debug_fsrc, in.rename_stage__io_ren2_uops_1_debug_fsrc);
      fanout(out.FpPipeline__io_dis_uops_1_bits_debug_tsrc, out.int_issue_unit__io_dis_uops_1_bits_debug_tsrc, out.mem_issue_unit__io_dis_uops_1_bits_debug_tsrc, in.rename_stage__io_ren2_uops_1_debug_tsrc);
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
    // 1. Branch b1 masks from brinfos registers (core.scala:206-207)
    const uint16_t res0 = q.brinfos_0.valid ? (uint16_t)chisel::UIntToOH<boom_cfg::kMaxBrCount>(q.brinfos_0.br_tag) : 0u;
    const uint16_t res1 = q.brinfos_1.valid ? (uint16_t)chisel::UIntToOH<boom_cfg::kMaxBrCount>(q.brinfos_1.br_tag) : 0u;
    const uint16_t mis0 = (q.brinfos_0.valid && q.brinfos_0.mispredict) ? res0 : 0u;
    const uint16_t mis1 = (q.brinfos_1.valid && q.brinfos_1.mispredict) ? res1 : 0u;
    t.b1_resolve_mask = res0 | res1;
    t.b1_mispredict_mask = mis0 | mis1;

    out.FpPipeline__io_brupdate_b1_resolve_mask = t.b1_resolve_mask;
    out.FpPipeline__io_brupdate_b1_mispredict_mask = t.b1_mispredict_mask;
    out.alu_exe_unit__io_brupdate_b1_resolve_mask = t.b1_resolve_mask;
    out.alu_exe_unit__io_brupdate_b1_mispredict_mask = t.b1_mispredict_mask;
    out.alu_exe_unit_1__io_brupdate_b1_resolve_mask = t.b1_resolve_mask;
    out.alu_exe_unit_1__io_brupdate_b1_mispredict_mask = t.b1_mispredict_mask;
    out.int_issue_unit__io_brupdate_b1_resolve_mask = t.b1_resolve_mask;
    out.int_issue_unit__io_brupdate_b1_mispredict_mask = t.b1_mispredict_mask;
    out.io_lsu_brupdate_b1_resolve_mask = t.b1_resolve_mask;
    out.io_lsu_brupdate_b1_mispredict_mask = t.b1_mispredict_mask;
    out.mem_issue_unit__io_brupdate_b1_resolve_mask = t.b1_resolve_mask;
    out.mem_issue_unit__io_brupdate_b1_mispredict_mask = t.b1_mispredict_mask;
    out.rename_stage__io_brupdate_b1_resolve_mask = t.b1_resolve_mask;
    out.rob__io_brupdate_b1_resolve_mask = t.b1_resolve_mask;
    out.rob__io_brupdate_b1_mispredict_mask = t.b1_mispredict_mask;

    // 2. Branch b2 outputs (core.scala:216-222)
    out.fp_rename_stage__io_brupdate_b2_mispredict = q.b2.mispredict;
    out.fp_rename_stage__io_brupdate_b2_uop_br_tag = q.b2.br_tag;
    out.io_ifu_brupdate_b2_mispredict = q.b2.mispredict;
    out.io_ifu_brupdate_b2_taken = q.b2.taken;
    out.io_ifu_brupdate_b2_uop_ftq_idx = q.b2.ftq_idx;
    out.io_ifu_brupdate_b2_uop_pc_lob = q.b2.pc_lob;
    out.io_lsu_brupdate_b2_mispredict = q.b2.mispredict;
    out.io_lsu_brupdate_b2_uop_ldq_idx = q.b2.ldq_idx;
    out.io_lsu_brupdate_b2_uop_stq_idx = q.b2.stq_idx;
    out.rename_stage__io_brupdate_b2_mispredict = q.b2.mispredict;
    out.rename_stage__io_brupdate_b2_uop_br_tag = q.b2.br_tag;
    out.rob__io_brupdate_b2_mispredict = q.b2.mispredict;
    out.rob__io_brupdate_b2_uop_rob_idx = q.b2.rob_idx;

    // 3. Delayed flush, redirect valid/ftq_idx, sfence (core.scala:365-439, 809-1010)
    out.FpPipeline__io_flush_pipeline = q.flush_reg;
    out.alu_exe_unit__io_req_bits_kill = q.flush_reg;
    out.alu_exe_unit_1__io_req_bits_kill = q.flush_reg;
    out.int_issue_unit__io_flush_pipeline = q.flush_reg;
    out.io_lsu_exception = q.flush_reg;
    out.mem_issue_unit__io_flush_pipeline = q.flush_reg;

    out.io_ifu_redirect_val = q.flush_reg | q.b2.mispredict;
    out.io_ifu_redirect_ftq_idx = q.flush_reg ? q.flush_ftq_idx : q.b2.ftq_idx;

    out.io_ifu_sfence_valid = q.sfence_valid;
    out.io_ifu_sfence_bits_rs1 = q.sfence_rs1;
    out.io_ifu_sfence_bits_rs2 = q.sfence_rs2;
    out.io_ifu_sfence_bits_addr = q.sfence_addr;
    out.io_ptw_sfence_valid = q.sfence_valid;
    out.io_ptw_sfence_bits_rs1 = q.sfence_rs1;
    out.io_ptw_sfence_bits_rs2 = q.sfence_rs2;
    out.io_ptw_sfence_bits_addr = q.sfence_addr;

    // 4. CSR delayed outputs & perf counters (core.scala:279, 875-915)
    out.csr__io_retire = q.csr_retire_reg;
    out.csr__io_exception = q.csr_exception_reg;
    out.csr__io_cause = q.csr_cause_reg;
    const uint64_t c = q.csr_cause_reg;
    const bool tval_valid = q.csr_exception_reg &&
      (c == 1ull || c == 3ull || c == 4ull || c == 5ull || c == 6ull ||
       c == 7ull || c == 12ull || c == 13ull || c == 15ull);
    out.csr__io_tval = tval_valid ? q.csr_tval_reg : 0ull;
    out.csr__io_counters_0_inc = (q.csr_counter_inc >> 0) & 1u;
    out.csr__io_counters_1_inc = (q.csr_counter_inc >> 1) & 1u;
    out.csr__io_counters_2_inc = (q.csr_counter_inc >> 2) & 1u;
    out.csr__io_counters_3_inc = (q.csr_counter_inc >> 3) & 1u;
    out.csr__io_counters_4_inc = (q.csr_counter_inc >> 4) & 1u;
    out.csr__io_counters_5_inc = (q.csr_counter_inc >> 5) & 1u;

    // 5. Mem issue unit fu_types (core.scala:774-797)
    const bool pause_mem = q.pause_mem_reg && (q.saturating_loads_counter == 31u);
    out.mem_issue_unit__io_fu_types_0 = pause_mem ? 0u : kFU_MEM;

    // 6. BranchMaskGenerationLogic lane 0 (decode.scala:663-687)
    const uint16_t free0 = (~q.dec_branch_mask) & kBrMaskAll;
    const uint8_t br_tag_0 = free0 ? (uint8_t)chisel::lowest_set(free0) : 0u;
    t.dec_tag_mask_0 = free0 ? (uint16_t)(1u << br_tag_0) : 0u;
    out.rename_stage__io_dec_uops_0_br_tag = br_tag_0;
    out.fp_rename_stage__io_dec_uops_0_br_tag = br_tag_0;
    out.rename_stage__io_dec_uops_0_br_mask = q.dec_branch_mask & ~t.b1_resolve_mask;

    // 7. RegisterRead outputs -> alu_exe_unit, alu_exe_unit_1, memExeUnit (register-read.scala:209-219)
    out.alu_exe_unit__io_req_valid = (q.exe_reg_valids >> 1) & 1u;
    out.alu_exe_unit__io_req_bits_rs1_data = q.exe_reg_rs1_data[1];
    out.alu_exe_unit__io_req_bits_rs2_data = q.exe_reg_rs2_data[1];
    BoomCore_glue_io::store_alu_exe_unit__io_req_bits_uop(out, q.exe_reg_uops[1]);
    out.alu_exe_unit__io_req_bits_uop_ctrl_csr_cmd = 0u;

    out.alu_exe_unit_1__io_req_valid = (q.exe_reg_valids >> 2) & 1u;
    out.alu_exe_unit_1__io_req_bits_rs1_data = q.exe_reg_rs1_data[2];
    out.alu_exe_unit_1__io_req_bits_rs2_data = q.exe_reg_rs2_data[2];
    BoomCore_glue_io::store_alu_exe_unit_1__io_req_bits_uop(out, q.exe_reg_uops[2]);

    // 8. memExeUnit / MemAddrCalcUnit (execution-unit.scala:379-396, functional-unit.scala:482-554)
    const boom::MicroOp& m_uop = q.exe_reg_uops[0];
    const bool m_req_valid = ((q.exe_reg_valids >> 0) & 1u) && ((m_uop.fu_code & kFU_MEM) != 0u);
    out.io_lsu_exe_0_req_valid = m_req_valid && ((t.b1_mispredict_mask & m_uop.br_mask) == 0u);
    BoomCore_glue_io::store_io_lsu_exe_0_req_bits_uop(out, m_uop);
    out.io_lsu_exe_0_req_bits_uop_br_mask = m_uop.br_mask & ~t.b1_resolve_mask;
    out.io_lsu_exe_0_req_bits_uop_ctrl_csr_cmd = 0u;

    const uint64_t imm12_raw = (m_uop.imm_packed >> 8) & 0xfffu;
    const uint64_t imm12_sext = (imm12_raw & 0x800u) ? (imm12_raw | ~0xfffull) : imm12_raw;
    const uint64_t sum = q.exe_reg_rs1_data[0] + imm12_sext;
    const uint64_t sum_hi = sum >> kVaddrBits;
    const bool ea_sign = ((sum >> (kVaddrBits - 1)) & 1u)
                         ? (sum_hi == chisel::low_mask(64 - kVaddrBits))
                         : (sum_hi != 0ull);
    out.io_lsu_exe_0_req_bits_addr = ((uint64_t)ea_sign << kVaddrBits) | (sum & kVaddrMask);
    out.io_lsu_exe_0_req_bits_data = q.exe_reg_rs2_data[0];

    const uint8_t msz = m_uop.mem_size;
    const bool misaligned = (msz == 1u && (sum & 1u)) || (msz == 2u && (sum & 3u)) || (msz == 3u && (sum & 7u));
    const bool ma_ld = m_req_valid && (m_uop.uopc == boom::uopLD) && misaligned;
    const bool ma_st = m_req_valid && (m_uop.uopc == boom::uopSTA || m_uop.uopc == boom::uopAMO_AG) && misaligned;
    out.io_lsu_exe_0_req_bits_mxcpt_valid = ma_ld || ma_st;

    t.mem_sfence_valid = m_req_valid && (m_uop.mem_cmd == kM_SFENCE);
    t.mem_sfence_rs1 = msz & 1u;
    t.mem_sfence_rs2 = (msz >> 1) & 1u;
    t.mem_sfence_addr = q.exe_reg_rs1_data[0] & kVaddrMask;
    out.io_lsu_exe_0_req_bits_sfence_valid = t.mem_sfence_valid;
    out.io_lsu_exe_0_req_bits_sfence_bits_rs1 = t.mem_sfence_rs1;
    out.io_lsu_exe_0_req_bits_sfence_bits_rs2 = t.mem_sfence_rs2;
    out.io_lsu_exe_0_req_bits_sfence_bits_addr = t.mem_sfence_addr;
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
    // 1. Oldest mispredict selection -> get_pc(1).ftq_idx (core.scala:210-224, 505)
    const bool m0 = q.brinfos_0.valid && q.brinfos_0.mispredict;
    const bool m1 = q.brinfos_1.valid && q.brinfos_1.mispredict;
    t.b2_use_1 = !m0 || (m1 && is_older(q.brinfos_1.rob_idx, q.brinfos_0.rob_idx, in.rob__io_rob_head_idx));
    out.io_ifu_get_pc_1_ftq_idx = t.b2_use_1 ? q.brinfos_1.ftq_idx : q.brinfos_0.ftq_idx;

    // 2. Frontend redirect flush, ghist, flush_icache, commit (core.scala:354-432)
    const bool b2_misp_arm = q.b2.mispredict && !q.flush_reg;
    t.redirect_flush = q.flush_reg || b2_misp_arm || in.rob__io_flush_frontend || (t.b1_mispredict_mask != 0u);
    out.io_ifu_redirect_flush = t.redirect_flush;
    out.rename_stage__io_kill = t.redirect_flush;
    out.fp_rename_stage__io_kill = t.redirect_flush;

    const uint64_t block_pc1 = in.io_ifu_get_pc_1_pc & kIcBlockMask;
    const uint64_t uop_maybe_pc = block_pc1 | q.b2.pc_lob;
    const uint64_t npc1 = (uop_maybe_pc + ((q.b2.is_rvc || q.b2.edge_inst) ? 2ull : 4ull)) & kVaddrExtMask;
    const bool b2_is_br = (q.b2.cfi_type == boom::CFI_BR);
    const bool use_same_ghist = b2_is_br && !q.b2.taken && ((block_pc1 & kBankAlignMask) == (npc1 & kBankAlignMask));
    const uint8_t cfi_idx = (q.b2.pc_lob >> 1) & chisel::low_mask(chisel::log2ceil(boom_cfg::kFetchWidth));
    const uint8_t cfi_oh = 1u << cfi_idx;
    const uint8_t lower_mask = (uint8_t)((1u << (cfi_idx + 1u)) - 1u);
    const bool br_taken = b2_is_br && q.b2.taken;
    const uint8_t not_taken_brs = in.io_ifu_get_pc_1_entry_br_mask & lower_mask & (uint8_t)(br_taken ? ~cfi_oh : 0xfu);
    const uint64_t old_h = in.io_ifu_get_pc_1_ghist_old_history;
    const uint64_t next_old_h = br_taken ? ((old_h << 1) | 1ull) :
                                (not_taken_brs || in.io_ifu_get_pc_1_ghist_current_saw_branch_not_taken) ? (old_h << 1) : old_h;
    const bool cfi_match = (in.io_ifu_get_pc_1_entry_cfi_idx_bits == cfi_idx);
    const uint8_t ras_mask = chisel::low_mask(chisel::log2ceil(boom_cfg::kNumRasEntries));
    const uint8_t next_ras = (in.io_ifu_get_pc_1_entry_cfi_is_call && cfi_match) ? ((in.io_ifu_get_pc_1_ghist_ras_idx + 1u) & ras_mask) :
                             (in.io_ifu_get_pc_1_entry_cfi_is_ret  && cfi_match) ? ((in.io_ifu_get_pc_1_ghist_ras_idx - 1u) & ras_mask) :
                             in.io_ifu_get_pc_1_ghist_ras_idx;

    out.io_ifu_redirect_ghist_old_history = q.flush_reg ? 0ull : (use_same_ghist ? old_h : next_old_h);
    out.io_ifu_redirect_ghist_current_saw_branch_not_taken = q.flush_reg || use_same_ghist;
    out.io_ifu_redirect_ghist_new_saw_branch_not_taken = !q.flush_reg && use_same_ghist && in.io_ifu_get_pc_1_ghist_new_saw_branch_not_taken;
    out.io_ifu_redirect_ghist_new_saw_branch_taken = !q.flush_reg && use_same_ghist && in.io_ifu_get_pc_1_ghist_new_saw_branch_taken;
    out.io_ifu_redirect_ghist_ras_idx = q.flush_reg ? in.io_ifu_get_pc_0_entry_ras_idx : (use_same_ghist ? in.io_ifu_get_pc_1_ghist_ras_idx : next_ras);

    out.io_ifu_flush_icache = (in.rob__io_commit_arch_valids_0 && in.rob__io_commit_uops_0_is_fencei) ||
                              ((q.flush_icache_jalr >> 0) & 1u) ||
                              (in.rob__io_commit_arch_valids_1 && in.rob__io_commit_uops_1_is_fencei) ||
                              ((q.flush_icache_jalr >> 1) & 1u);

    out.io_ifu_commit_valid = q.sys_pc2epc_reg || in.rob__io_commit_valids_0 || in.rob__io_commit_valids_1 || in.rob__io_com_xcpt_valid;
    out.io_ifu_commit_bits = q.sys_pc2epc_reg ? q.commit_ftq_idx_reg :
                             in.rob__io_com_xcpt_valid ? in.rob__io_com_xcpt_bits_ftq_idx :
                             in.rob__io_commit_valids_1 ? in.rob__io_commit_uops_1_ftq_idx : in.rob__io_commit_uops_0_ftq_idx;

    // 3. CSR RW & exception PC (core.scala:866-885)
    out.csr__io_rw_cmd = in.alu_exe_unit_1__io_iresp_bits_uop_ctrl_csr_cmd & (in.alu_exe_unit_1__io_iresp_valid ? 7u : 3u);
    out.csr__io_rw_wdata = (uint64_t)in.alu_exe_unit_1__io_iresp_bits_data;
    out.csr__io_pc = ((in.io_ifu_get_pc_0_com_pc & kIcBlockMask) + q.csr_pc_lob_reg - (q.csr_pc_edge_reg ? 2ull : 0ull)) & kVaddrExtMask;

    // 4. DecodeUnits (lanes 0 & 1) and BranchMaskGenerationLogic (core.scala:455-548)
    const bool dv0 = in.io_ifu_fetchpacket_valid && in.io_ifu_fetchpacket_bits_uops_0_valid && !((q.dec_finished_mask >> 0) & 1u);
    const bool dv1 = in.io_ifu_fetchpacket_valid && in.io_ifu_fetchpacket_bits_uops_1_valid && !((q.dec_finished_mask >> 1) & 1u);
    t.dec_valids = (uint8_t)((dv1 << 1) | dv0);

    BoomCore_glue_io::load_io_ifu_fetchpacket_bits_uops_0_bits(in, t.dec_uops[0]);
    BoomCore_glue_io::load_io_ifu_fetchpacket_bits_uops_1_bits(in, t.dec_uops[1]);
    decode_uop_ph0(t.dec_uops[0], t.dec_cs_legal[0], t.dec_cs_csr_cmd[0], in.csr__io_interrupt, in.csr__io_interrupt_cause);
    decode_uop_ph0(t.dec_uops[1], t.dec_cs_legal[1], t.dec_cs_csr_cmd[1], in.csr__io_interrupt, in.csr__io_interrupt_cause);
    out.csr__io_decode_0_inst = in.io_ifu_fetchpacket_bits_uops_0_bits_inst;
    out.csr__io_decode_1_inst = in.io_ifu_fetchpacket_bits_uops_1_bits_inst;

    const bool alloc_br0 = (t.dec_uops[0].is_br && !t.dec_uops[0].is_sfb) || t.dec_uops[0].is_jalr;
    const bool alloc_br1 = (t.dec_uops[1].is_br && !t.dec_uops[1].is_sfb) || t.dec_uops[1].is_jalr;
    const bool is_br0 = !((q.dec_finished_mask >> 0) & 1u) && alloc_br0;
    const bool is_br1 = !((q.dec_finished_mask >> 1) & 1u) && alloc_br1;
    const uint16_t alloc1 = (is_br0 ? t.dec_tag_mask_0 : 0u) | q.dec_branch_mask;
    const uint16_t free1 = (~alloc1) & kBrMaskAll;
    const uint8_t br_tag_1 = free1 ? (uint8_t)chisel::lowest_set(free1) : 0u;
    t.dec_tag_mask_1 = free1 ? (uint16_t)(1u << br_tag_1) : 0u;
    t.dec_uops[1].br_tag = br_tag_1;
    t.dec_br_is_full = (uint8_t)((((alloc1 == kBrMaskAll) && is_br1) << 1) | ((q.dec_branch_mask == kBrMaskAll) && is_br0));

    store_dec_uop0_ph0(out, t.dec_uops[0]);
    store_dec_uop1_ph0(out, t.dec_uops[1]);

    // 5. Rename2/Dispatch stage lane 0 (full) and lane 1 (phase 0 fields) (core.scala:575-705)
    boom::MicroOp dis0{};
    BoomCore_glue_io::load_rename_stage__io_ren2_uops_0(in, dis0);
    dis0.prs1 = (dis0.lrs1_rtype == boom::RT_FLT) ? in.fp_rename_stage__io_ren2_uops_0_prs1 :
                (dis0.lrs1_rtype == boom::RT_FIX) ? in.rename_stage__io_ren2_uops_0_prs1 : dis0.lrs1;
    dis0.prs2 = (dis0.lrs2_rtype == boom::RT_FLT) ? in.fp_rename_stage__io_ren2_uops_0_prs2 : in.rename_stage__io_ren2_uops_0_prs2;
    dis0.prs3 = in.fp_rename_stage__io_ren2_uops_0_prs3;
    dis0.pdst = (dis0.dst_rtype == boom::RT_FLT) ? in.fp_rename_stage__io_ren2_uops_0_pdst :
                (dis0.dst_rtype == boom::RT_FIX) ? in.rename_stage__io_ren2_uops_0_pdst : 0u;
    dis0.stale_pdst = (dis0.dst_rtype == boom::RT_FLT) ? in.fp_rename_stage__io_ren2_uops_0_stale_pdst : in.rename_stage__io_ren2_uops_0_stale_pdst;
    dis0.prs1_busy = (in.rename_stage__io_ren2_uops_0_prs1_busy && dis0.lrs1_rtype == boom::RT_FIX) ||
                     (in.fp_rename_stage__io_ren2_uops_0_prs1_busy && dis0.lrs1_rtype == boom::RT_FLT);
    dis0.prs2_busy = (in.rename_stage__io_ren2_uops_0_prs2_busy && dis0.lrs2_rtype == boom::RT_FIX) ||
                     (in.fp_rename_stage__io_ren2_uops_0_prs2_busy && dis0.lrs2_rtype == boom::RT_FLT);
    dis0.prs3_busy = in.fp_rename_stage__io_ren2_uops_0_prs3_busy && dis0.frs3_en;
    dis0.ldq_idx = in.io_lsu_dis_ldq_idx_0;
    dis0.stq_idx = in.io_lsu_dis_stq_idx_0;
    dis0.rob_idx = in.rob__io_rob_tail_idx & ~1u;

    const bool disable_ooo = (in.csr__io_customCSRs_0_value >> 3) & 1u;
    const bool wait_empty_0 = (dis0.is_unique || disable_ooo) && (!in.rob__io_empty || !in.io_lsu_fencei_rdy);
    const bool wait_empty_1 = (in.rename_stage__io_ren2_uops_1_is_unique || disable_ooo) &&
                              (!in.rob__io_empty || !in.io_lsu_fencei_rdy || in.rename_stage__io_ren2_mask_0);
    t.wait_for_empty_1 = wait_empty_1;
    out.io_lsu_fence_dmem = (in.rename_stage__io_ren2_mask_0 && wait_empty_0) ||
                            (in.rename_stage__io_ren2_mask_1 && wait_empty_1);

    const bool disp_rdy_0 = in.mem_issue_unit__io_dis_uops_0_ready && in.int_issue_unit__io_dis_uops_0_ready && in.FpPipeline__io_dis_uops_0_ready;
    t.dis_stalls_0 = in.rename_stage__io_ren2_mask_0 &&
                     (!in.rob__io_ready || in.rename_stage__io_ren_stalls_0 || in.fp_rename_stage__io_ren_stalls_0 ||
                      (in.io_lsu_ldq_full_0 && dis0.uses_ldq) || (in.io_lsu_stq_full_0 && dis0.uses_stq) ||
                      !disp_rdy_0 || wait_empty_0 || (t.b1_mispredict_mask != 0u) || q.b2.mispredict || t.redirect_flush);
    t.dis_fire_0 = in.rename_stage__io_ren2_mask_0 && !t.dis_stalls_0;

    out.rename_stage__io_dis_fire_0 = t.dis_fire_0;
    out.fp_rename_stage__io_dis_fire_0 = t.dis_fire_0;
    out.rob__io_enq_valids_0 = t.dis_fire_0;
    BoomCore_glue_io::store_rob__io_enq_uops_0(out, dis0);
    out.io_lsu_dis_uops_0_valid = t.dis_fire_0;
    BoomCore_glue_io::store_io_lsu_dis_uops_0_bits(out, dis0);

    out.FpPipeline__io_dis_uops_0_valid = t.dis_fire_0 && ((dis0.iq_type & boom::IQT_FP) != 0u);
    out.int_issue_unit__io_dis_uops_0_valid = t.dis_fire_0 && ((dis0.iq_type & boom::IQT_INT) != 0u);
    out.mem_issue_unit__io_dis_uops_0_valid = t.dis_fire_0 && ((dis0.iq_type & boom::IQT_MEM) != 0u);
    BoomCore_glue_io::store_FpPipeline__io_dis_uops_0_bits(out, dis0);
    BoomCore_glue_io::store_int_issue_unit__io_dis_uops_0_bits(out, dis0);
    BoomCore_glue_io::store_mem_issue_unit__io_dis_uops_0_bits(out, dis0);

    // Lane 1 dispatch (phase-0 fields)
    const uint8_t dst_rt1 = in.rename_stage__io_ren2_uops_1_dst_rtype;
    const uint8_t pdst1 = (dst_rt1 == boom::RT_FLT) ? in.fp_rename_stage__io_ren2_uops_1_pdst :
                          (dst_rt1 == boom::RT_FIX) ? in.rename_stage__io_ren2_uops_1_pdst : 0u;
    const uint8_t rob_idx1 = (in.rob__io_rob_tail_idx & ~1u) | 1u;
    out.rob__io_enq_uops_1_pdst = pdst1;
    out.rob__io_enq_uops_1_rob_idx = rob_idx1;
    out.io_lsu_dis_uops_1_bits_pdst = pdst1;
    out.io_lsu_dis_uops_1_bits_rob_idx = rob_idx1;
    store_dis_uop1_ph0(out, in, pdst1, rob_idx1);

    // 6. Issue fu_types, slow wakeups, ROB wb_resps 1 & 2 (core.scala:730-810, 1270-1315)
    out.int_issue_unit__io_fu_types_0 = in.alu_exe_unit__io_fu_types & q.div_fu_mask_0;
    out.int_issue_unit__io_fu_types_1 = in.alu_exe_unit_1__io_fu_types & q.div_fu_mask_1;

    const bool sw0 = in.alu_exe_unit__io_iresp_valid &&
                     (in.alu_exe_unit__io_iresp_bits_uop_dst_rtype == boom::RT_FIX) &&
                     !in.alu_exe_unit__io_iresp_bits_uop_bypassable;
    const bool sw1 = in.alu_exe_unit_1__io_iresp_valid &&
                     (in.alu_exe_unit_1__io_iresp_bits_uop_dst_rtype == boom::RT_FIX) &&
                     !in.alu_exe_unit_1__io_iresp_bits_uop_bypassable;
    out.int_issue_unit__io_wakeup_ports_2_valid = sw0;
    out.int_issue_unit__io_wakeup_ports_4_valid = sw1;
    out.mem_issue_unit__io_wakeup_ports_2_valid = sw0;
    out.mem_issue_unit__io_wakeup_ports_4_valid = sw1;
    out.rename_stage__io_wakeups_2_valid = sw0;
    out.rename_stage__io_wakeups_4_valid = sw1;

    out.rob__io_wb_resps_1_valid = in.alu_exe_unit__io_iresp_valid &&
                                   !(in.alu_exe_unit__io_iresp_bits_uop_uses_stq && !in.alu_exe_unit__io_iresp_bits_uop_is_amo);
    out.rob__io_wb_resps_2_valid = in.alu_exe_unit_1__io_iresp_valid &&
                                   !(in.alu_exe_unit_1__io_iresp_bits_uop_uses_stq && !in.alu_exe_unit_1__io_iresp_bits_uop_is_amo);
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
    // 1. DecodeUnit CSR-dependent exception & flush_on_commit (decode.scala:500-585)
    auto dec_csr_finish = [&](int w, bool read_ill, bool write_ill, bool sys_ill, bool write_fl, bool fp_ill,
                              uint8_t& out_exc, uint8_t& out_fl) {
      const boom::MicroOp& u = t.dec_uops[w];
      const uint8_t cmd = t.dec_cs_csr_cmd[w];
      const bool csr_en = (cmd == kCSR_S || cmd == kCSR_C || cmd == kCSR_W);
      const bool csr_ren = (cmd == kCSR_S || cmd == kCSR_C) && (u.lrs1 == 0u);
      const bool illegal = !t.dec_cs_legal[w] ||
                           (u.fp_val && fp_ill) ||
                           (csr_en && (read_ill || (!csr_ren && write_ill))) ||
                           ((u.uopc == boom::uopSFENCE || cmd == kCSR_I) && sys_ill);
      out_exc = (in.csr__io_interrupt && !u.is_sfb) ||
                u.bp_debug_if || u.bp_xcpt_if || u.xcpt_pf_if || u.xcpt_ae_if || illegal;
      out_fl = u.flush_on_commit || (csr_en && !csr_ren && write_fl);
    };

    uint8_t exc0 = 0, fl0 = 0, exc1 = 0, fl1 = 0;
    dec_csr_finish(0, in.csr__io_decode_0_read_illegal, in.csr__io_decode_0_write_illegal,
                   in.csr__io_decode_0_system_illegal, in.csr__io_decode_0_write_flush,
                   in.csr__io_decode_0_fp_illegal, exc0, fl0);
    dec_csr_finish(1, in.csr__io_decode_1_read_illegal, in.csr__io_decode_1_write_illegal,
                   in.csr__io_decode_1_system_illegal, in.csr__io_decode_1_write_flush,
                   in.csr__io_decode_1_fp_illegal, exc1, fl1);
    out.rename_stage__io_dec_uops_0_exception = exc0;
    out.rename_stage__io_dec_uops_0_flush_on_commit = fl0;
    out.rename_stage__io_dec_uops_1_exception = exc1;
    out.rename_stage__io_dec_uops_1_flush_on_commit = fl1;

    // 2. FTQ GetPC(0) Arbiter3 (core.scala:470-505, Arbiter3_UInt5)
    const bool xcpt0 = exc0 && ((t.dec_valids >> 0) & 1u);
    const bool xcpt1 = exc1 && ((t.dec_valids >> 1) & 1u);
    const bool ftq_in2_ready = !(in.rob__io_flush_valid || q.jmp_pc_req_valid);
    t.dec_xcpt_stall = (xcpt0 || xcpt1) && !ftq_in2_ready;
    const uint8_t xcpt_ftq_idx = xcpt0 ? t.dec_uops[0].ftq_idx : t.dec_uops[1].ftq_idx;
    out.io_ifu_get_pc_0_ftq_idx = in.rob__io_flush_valid ? in.rob__io_flush_bits_ftq_idx :
                                  q.jmp_pc_req_valid ? q.jmp_pc_req_bits : xcpt_ftq_idx;

    // 3. Frontend redirect PC (core.scala:370-395)
    if (q.flush_reg) {
      if (q.flush_typ & 1u) {
        out.io_ifu_redirect_pc = (q.flush_typ == 3u) ? q.csr_evec_d2 : in.csr__io_evec;
      } else {
        const uint64_t flush_pc = ((in.io_ifu_get_pc_0_pc & kIcBlockMask) + q.flush_pc_lob - (q.flush_edge_inst ? 2ull : 0ull)) & kVaddrExtMask;
        out.io_ifu_redirect_pc = (q.flush_typ == 2u) ? flush_pc : ((flush_pc + (q.flush_is_rvc ? 2ull : 4ull)) & kVaddrExtMask);
      }
    } else {
      const uint64_t uop_maybe_pc = (in.io_ifu_get_pc_1_pc & kIcBlockMask) | q.b2.pc_lob;
      const uint64_t npc = (uop_maybe_pc + ((q.b2.is_rvc || q.b2.edge_inst) ? 2ull : 4ull)) & kVaddrExtMask;
      const uint64_t off_sext = (q.b2.target_offset & 0x100000u) ? (uint64_t(q.b2.target_offset) | ~0x1fffffull) : uint64_t(q.b2.target_offset);
      const uint64_t jal_br_target = (uop_maybe_pc + off_sext - (q.b2.edge_inst ? 2ull : 0ull)) & kVaddrExtMask;
      const uint64_t bj_addr = (q.b2.cfi_type == boom::CFI_JALR) ? q.b2_jalr_target : jal_br_target;
      out.io_ifu_redirect_pc = (q.b2.pc_sel == boom::PC_PLUS4) ? npc : bj_addr;
    }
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
    // 1. Dispatch lane 1 completion (core.scala:580-705)
    const uint8_t lrs1_rt1 = in.rename_stage__io_ren2_uops_1_lrs1_rtype;
    const uint8_t lrs2_rt1 = in.rename_stage__io_ren2_uops_1_lrs2_rtype;
    const uint8_t dst_rt1  = in.rename_stage__io_ren2_uops_1_dst_rtype;
    const uint8_t prs1_1 = (lrs1_rt1 == boom::RT_FLT) ? in.fp_rename_stage__io_ren2_uops_1_prs1 :
                           (lrs1_rt1 == boom::RT_FIX) ? in.rename_stage__io_ren2_uops_1_prs1 : in.rename_stage__io_ren2_uops_1_lrs1;
    const uint8_t prs2_1 = (lrs2_rt1 == boom::RT_FLT) ? in.fp_rename_stage__io_ren2_uops_1_prs2 : in.rename_stage__io_ren2_uops_1_prs2;
    const uint8_t prs3_1 = in.fp_rename_stage__io_ren2_uops_1_prs3;
    const uint8_t stale1 = (dst_rt1 == boom::RT_FLT) ? in.fp_rename_stage__io_ren2_uops_1_stale_pdst : in.rename_stage__io_ren2_uops_1_stale_pdst;
    const uint8_t p1_bsy1 = (in.rename_stage__io_ren2_uops_1_prs1_busy && lrs1_rt1 == boom::RT_FIX) ||
                            (in.fp_rename_stage__io_ren2_uops_1_prs1_busy && lrs1_rt1 == boom::RT_FLT);
    const uint8_t p2_bsy1 = (in.rename_stage__io_ren2_uops_1_prs2_busy && lrs2_rt1 == boom::RT_FIX) ||
                            (in.fp_rename_stage__io_ren2_uops_1_prs2_busy && lrs2_rt1 == boom::RT_FLT);
    const uint8_t p3_bsy1 = in.fp_rename_stage__io_ren2_uops_1_prs3_busy && in.rename_stage__io_ren2_uops_1_frs3_en;

    const bool disp_rdy_1 = in.mem_issue_unit__io_dis_uops_1_ready && in.int_issue_unit__io_dis_uops_1_ready && in.FpPipeline__io_dis_uops_1_ready;
    const bool prior_unique = in.rename_stage__io_ren2_mask_0 && in.rename_stage__io_ren2_uops_0_is_unique;
    const bool dis_stalls_1 = t.dis_stalls_0 || (in.rename_stage__io_ren2_mask_1 &&
                              (!in.rob__io_ready || in.rename_stage__io_ren_stalls_1 || in.fp_rename_stage__io_ren_stalls_1 ||
                               (in.io_lsu_ldq_full_1 && in.rename_stage__io_ren2_uops_1_uses_ldq) ||
                               (in.io_lsu_stq_full_1 && in.rename_stage__io_ren2_uops_1_uses_stq) ||
                               !disp_rdy_1 || t.wait_for_empty_1 || prior_unique ||
                               (t.b1_mispredict_mask != 0u) || q.b2.mispredict || t.redirect_flush));
    t.dis_fire_1 = in.rename_stage__io_ren2_mask_1 && !dis_stalls_1;
    const bool dis_ready = !dis_stalls_1;

    out.rename_stage__io_dis_fire_1 = t.dis_fire_1;
    out.fp_rename_stage__io_dis_fire_1 = t.dis_fire_1;
    out.rename_stage__io_dis_ready = dis_ready;
    out.fp_rename_stage__io_dis_ready = dis_ready;
    out.rob__io_enq_valids_1 = t.dis_fire_1;
    out.rob__io_enq_partial_stall = dis_stalls_1;
    out.rob__io_enq_uops_1_stale_pdst = stale1;

    out.io_lsu_dis_uops_1_valid = t.dis_fire_1;
    out.io_lsu_dis_uops_1_bits_prs1 = prs1_1;
    out.io_lsu_dis_uops_1_bits_prs1_busy = p1_bsy1;
    out.io_lsu_dis_uops_1_bits_prs2 = prs2_1;
    out.io_lsu_dis_uops_1_bits_prs2_busy = p2_bsy1;
    out.io_lsu_dis_uops_1_bits_prs3_busy = p3_bsy1;
    out.io_lsu_dis_uops_1_bits_stale_pdst = stale1;

    const uint8_t iq1 = in.rename_stage__io_ren2_uops_1_iq_type;
    out.FpPipeline__io_dis_uops_1_valid = t.dis_fire_1 && ((iq1 & boom::IQT_FP) != 0u);
    out.int_issue_unit__io_dis_uops_1_valid = t.dis_fire_1 && ((iq1 & boom::IQT_INT) != 0u);
    out.mem_issue_unit__io_dis_uops_1_valid = t.dis_fire_1 && ((iq1 & boom::IQT_MEM) != 0u);

    auto fan3 = [&](auto& a, auto& b, auto& c, auto v) { a = v; b = v; c = v; };
    fan3(out.FpPipeline__io_dis_uops_1_bits_ldq_idx, out.int_issue_unit__io_dis_uops_1_bits_ldq_idx, out.mem_issue_unit__io_dis_uops_1_bits_ldq_idx, in.io_lsu_dis_ldq_idx_1);
    fan3(out.FpPipeline__io_dis_uops_1_bits_stq_idx, out.int_issue_unit__io_dis_uops_1_bits_stq_idx, out.mem_issue_unit__io_dis_uops_1_bits_stq_idx, in.io_lsu_dis_stq_idx_1);
    fan3(out.FpPipeline__io_dis_uops_1_bits_prs1, out.int_issue_unit__io_dis_uops_1_bits_prs1, out.mem_issue_unit__io_dis_uops_1_bits_prs1, prs1_1);
    fan3(out.FpPipeline__io_dis_uops_1_bits_prs1_busy, out.int_issue_unit__io_dis_uops_1_bits_prs1_busy, out.mem_issue_unit__io_dis_uops_1_bits_prs1_busy, p1_bsy1);
    fan3(out.FpPipeline__io_dis_uops_1_bits_prs2, out.int_issue_unit__io_dis_uops_1_bits_prs2, out.mem_issue_unit__io_dis_uops_1_bits_prs2, prs2_1);
    fan3(out.FpPipeline__io_dis_uops_1_bits_prs2_busy, out.int_issue_unit__io_dis_uops_1_bits_prs2_busy, out.mem_issue_unit__io_dis_uops_1_bits_prs2_busy, p2_bsy1);
    fan3(out.FpPipeline__io_dis_uops_1_bits_prs3, out.int_issue_unit__io_dis_uops_1_bits_prs3, out.mem_issue_unit__io_dis_uops_1_bits_prs3, prs3_1);
    out.FpPipeline__io_dis_uops_1_bits_prs3_busy = p3_bsy1;
    fan3(out.FpPipeline__io_dis_uops_1_bits_stale_pdst, out.int_issue_unit__io_dis_uops_1_bits_stale_pdst, out.mem_issue_unit__io_dis_uops_1_bits_stale_pdst, stale1);

    // 2. Decode fire / ready & BranchMaskGenerationLogic lane 1 br_mask (core.scala:510-545)
    const bool dec_common_stall = dis_stalls_1 || in.rob__io_commit_rollback || t.dec_xcpt_stall ||
                                  (t.b1_mispredict_mask != 0u) || q.b2.mispredict || t.redirect_flush;
    const bool dv0 = (t.dec_valids >> 0) & 1u;
    const bool dv1 = (t.dec_valids >> 1) & 1u;
    const bool dec_stalls_0 = dv0 && (dec_common_stall || ((t.dec_br_is_full >> 0) & 1u));
    const bool dec_stalls_1 = dec_stalls_0 || (dv1 && (dec_common_stall || ((t.dec_br_is_full >> 1) & 1u)));
    t.dec_fire_0 = dv0 && !dec_stalls_0;
    t.dec_ready  = dv1 && !dec_stalls_1;

    out.rename_stage__io_dec_fire_0 = t.dec_fire_0;
    out.rename_stage__io_dec_fire_1 = t.dec_ready;
    out.io_ifu_fetchpacket_ready = t.dec_ready;

    const bool alloc_br0 = (t.dec_uops[0].is_br && !t.dec_uops[0].is_sfb) || t.dec_uops[0].is_jalr;
    const bool will_fire_0 = t.dec_fire_0 && alloc_br0;
    const uint16_t curr_mask_1 = (will_fire_0 ? t.dec_tag_mask_0 : 0u) | q.dec_branch_mask;
    out.rename_stage__io_dec_uops_1_br_mask = curr_mask_1 & ~t.b1_resolve_mask;

    // 3. Fast wakeups (ports 1 & 3) (core.scala:740-750)
    const bool fw0 = in.int_issue_unit__io_iss_valids_0 && in.int_issue_unit__io_iss_uops_0_bypassable &&
                     (in.int_issue_unit__io_iss_uops_0_dst_rtype == boom::RT_FIX) && in.int_issue_unit__io_iss_uops_0_ldst_val &&
                     !(in.io_lsu_ld_miss && (in.int_issue_unit__io_iss_uops_0_iw_p1_poisoned || in.int_issue_unit__io_iss_uops_0_iw_p2_poisoned));
    const bool fw1 = in.int_issue_unit__io_iss_valids_1 && in.int_issue_unit__io_iss_uops_1_bypassable &&
                     (in.int_issue_unit__io_iss_uops_1_dst_rtype == boom::RT_FIX) && in.int_issue_unit__io_iss_uops_1_ldst_val &&
                     !(in.io_lsu_ld_miss && (in.int_issue_unit__io_iss_uops_1_iw_p1_poisoned || in.int_issue_unit__io_iss_uops_1_iw_p2_poisoned));
    out.int_issue_unit__io_wakeup_ports_1_valid = fw0;
    out.int_issue_unit__io_wakeup_ports_3_valid = fw1;
    out.mem_issue_unit__io_wakeup_ports_1_valid = fw0;
    out.mem_issue_unit__io_wakeup_ports_3_valid = fw1;
    out.rename_stage__io_wakeups_1_valid = fw0;
    out.rename_stage__io_wakeups_3_valid = fw1;

    // 4. FP long-latency load writeback (memExeUnit -> FpPipeline) (core.scala:1254)
    out.FpPipeline__io_ll_wports_0_valid = in.io_lsu_exe_0_fresp_valid;
    out.FpPipeline__io_ll_wports_0_bits_data = in.io_lsu_exe_0_fresp_bits_data;
    boom::MicroOp fresp_uop{};
    BoomCore_glue_io::load_io_lsu_exe_0_fresp_bits_uop(in, fresp_uop);
    BoomCore_glue_io::store_FpPipeline__io_ll_wports_0_bits_uop(out, fresp_uop);

    // 5. ll_wbarb (Arbiter2_ExeUnitResp_2) ready & payload (core.scala:1203, 1252)
    const bool sel0 = in.io_lsu_exe_0_iresp_valid;
    out.FpPipeline__io_to_int_ready = !sel0;
    t.ll_wbarb_pdst = sel0 ? in.io_lsu_exe_0_iresp_bits_uop_pdst : in.FpPipeline__io_to_int_bits_uop_pdst;
    t.ll_wbarb_dst_rtype = sel0 ? in.io_lsu_exe_0_iresp_bits_uop_dst_rtype : in.FpPipeline__io_to_int_bits_uop_dst_rtype;
    t.ll_wbarb_uses_stq = sel0 ? in.io_lsu_exe_0_iresp_bits_uop_uses_stq : in.FpPipeline__io_to_int_bits_uop_uses_stq;
    t.ll_wbarb_is_amo = sel0 ? in.io_lsu_exe_0_iresp_bits_uop_is_amo : in.FpPipeline__io_to_int_bits_uop_is_amo;
    t.ll_wbarb_data = sel0 ? in.io_lsu_exe_0_iresp_bits_data : (uint64_t)in.FpPipeline__io_to_int_bits_data;

    out.int_issue_unit__io_wakeup_ports_0_bits_pdst = t.ll_wbarb_pdst;
    out.mem_issue_unit__io_wakeup_ports_0_bits_pdst = t.ll_wbarb_pdst;
    out.rename_stage__io_wakeups_0_bits_uop_pdst = t.ll_wbarb_pdst;
    out.rename_stage__io_wakeups_0_bits_uop_dst_rtype = t.ll_wbarb_dst_rtype;
    out.rob__io_wb_resps_0_bits_uop_pdst = t.ll_wbarb_pdst;
    out.rob__io_wb_resps_0_bits_uop_rob_idx = sel0 ? in.io_lsu_exe_0_iresp_bits_uop_rob_idx : in.FpPipeline__io_to_int_bits_uop_rob_idx;
    out.rob__io_wb_resps_0_bits_predicated = !sel0 && in.FpPipeline__io_to_int_bits_predicated;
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
    // ll_wbarb valid -> wakeup_0 & rob wb_resp_0 valid (core.scala:714-718, 1265-1266)
    const bool ll_valid = in.io_lsu_exe_0_iresp_valid || in.FpPipeline__io_to_int_valid;
    t.ll_wbarb_valid = ll_valid;
    const bool wu0 = ll_valid && (t.ll_wbarb_dst_rtype == boom::RT_FIX);
    out.int_issue_unit__io_wakeup_ports_0_valid = wu0;
    out.mem_issue_unit__io_wakeup_ports_0_valid = wu0;
    out.rename_stage__io_wakeups_0_valid = wu0;
    out.rob__io_wb_resps_0_valid = ll_valid && !(t.ll_wbarb_uses_stq && !t.ll_wbarb_is_amo);
    // <<< END OF YOUR PHASE 3 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // 1. Branch resolution pipeline: brinfos & b2 (core.scala:202-222)
    d.brinfos_0.is_rvc        = in.alu_exe_unit__io_brinfo_uop_is_rvc;
    d.brinfos_0.br_mask       = in.alu_exe_unit__io_brinfo_uop_br_mask;
    d.brinfos_0.br_tag        = in.alu_exe_unit__io_brinfo_uop_br_tag;
    d.brinfos_0.ftq_idx       = in.alu_exe_unit__io_brinfo_uop_ftq_idx;
    d.brinfos_0.edge_inst     = in.alu_exe_unit__io_brinfo_uop_edge_inst;
    d.brinfos_0.pc_lob        = in.alu_exe_unit__io_brinfo_uop_pc_lob;
    d.brinfos_0.rob_idx       = in.alu_exe_unit__io_brinfo_uop_rob_idx;
    d.brinfos_0.ldq_idx       = in.alu_exe_unit__io_brinfo_uop_ldq_idx;
    d.brinfos_0.stq_idx       = in.alu_exe_unit__io_brinfo_uop_stq_idx;
    d.brinfos_0.valid         = in.alu_exe_unit__io_brinfo_valid && !in.rob__io_flush_valid;
    d.brinfos_0.mispredict    = in.alu_exe_unit__io_brinfo_mispredict;
    d.brinfos_0.taken         = in.alu_exe_unit__io_brinfo_taken;
    d.brinfos_0.cfi_type      = in.alu_exe_unit__io_brinfo_cfi_type;
    d.brinfos_0.pc_sel        = in.alu_exe_unit__io_brinfo_pc_sel;
    d.brinfos_0.target_offset = in.alu_exe_unit__io_brinfo_target_offset;

    d.brinfos_1.is_rvc        = in.alu_exe_unit_1__io_brinfo_uop_is_rvc;
    d.brinfos_1.br_mask       = in.alu_exe_unit_1__io_brinfo_uop_br_mask;
    d.brinfos_1.br_tag        = in.alu_exe_unit_1__io_brinfo_uop_br_tag;
    d.brinfos_1.ftq_idx       = in.alu_exe_unit_1__io_brinfo_uop_ftq_idx;
    d.brinfos_1.edge_inst     = in.alu_exe_unit_1__io_brinfo_uop_edge_inst;
    d.brinfos_1.pc_lob        = in.alu_exe_unit_1__io_brinfo_uop_pc_lob;
    d.brinfos_1.rob_idx       = in.alu_exe_unit_1__io_brinfo_uop_rob_idx;
    d.brinfos_1.ldq_idx       = in.alu_exe_unit_1__io_brinfo_uop_ldq_idx;
    d.brinfos_1.stq_idx       = in.alu_exe_unit_1__io_brinfo_uop_stq_idx;
    d.brinfos_1.valid         = in.alu_exe_unit_1__io_brinfo_valid && !in.rob__io_flush_valid;
    d.brinfos_1.mispredict    = in.alu_exe_unit_1__io_brinfo_mispredict;
    d.brinfos_1.taken         = in.alu_exe_unit_1__io_brinfo_taken;
    d.brinfos_1.cfi_type      = in.alu_exe_unit_1__io_brinfo_cfi_type;
    d.brinfos_1.pc_sel        = in.alu_exe_unit_1__io_brinfo_pc_sel;
    d.brinfos_1.target_offset = in.alu_exe_unit_1__io_brinfo_target_offset;

    const auto& oldest = t.b2_use_1 ? q.brinfos_1 : q.brinfos_0;
    d.b2 = oldest;
    d.b2.br_mask = oldest.br_mask & ~t.b1_resolve_mask;
    d.b2.mispredict = (q.brinfos_0.valid && q.brinfos_0.mispredict) || (q.brinfos_1.valid && q.brinfos_1.mispredict);
    d.b2_jalr_target = q.b2_jalr_target_reg;
    d.b2_jalr_target_reg = in.alu_exe_unit__io_brinfo_jalr_target;

    // 2. Perf counter increments (core.scala:255-282)
    const uint8_t ev_set1 = (uint8_t)((in.rob__io_flush_valid << 2) | ((q.b2.mispredict && q.b2.cfi_type == boom::CFI_JALR) << 1) | q.b2.mispredict);
    const uint8_t ev_set2 = (uint8_t)((in.io_ptw_perf_l2miss << 5) | (in.io_lsu_perf_tlbMiss << 4) |
                                      (in.io_ifu_perf_tlbMiss << 3) | (in.io_lsu_perf_release << 2) |
                                      (in.io_lsu_perf_acquire << 1) | in.io_ifu_perf_acquire);
    auto eval_perf = [&](uint64_t sel) -> bool {
      const uint8_t set_id = sel & 3u;
      if (set_id >= 2u) return (((sel >> 8) & 0x3fu) & ev_set2) != 0u;
      if (set_id == 1u) return (((sel >> 9) & 0x7u) & ev_set1) != 0u;
      return ((sel >> 8) & 1u) && in.rob__io_com_xcpt_valid;
    };
    d.csr_counter_inc = (uint8_t)((eval_perf(in.csr__io_counters_0_eventSel) << 0) |
                                  (eval_perf(in.csr__io_counters_1_eventSel) << 1) |
                                  (eval_perf(in.csr__io_counters_2_eventSel) << 2) |
                                  (eval_perf(in.csr__io_counters_3_eventSel) << 3) |
                                  (eval_perf(in.csr__io_counters_4_eventSel) << 4) |
                                  (eval_perf(in.csr__io_counters_5_eventSel) << 5));

    // 3. Flush / redirect / icache / sfence pipeline regs (core.scala:354-439)
    d.flush_icache_jalr = (uint8_t)(((((t.dec_valids >> 1) & 1u) && t.dec_uops[1].is_jalr && in.csr__io_status_debug) << 1) |
                                    ((((t.dec_valids >> 0) & 1u) && t.dec_uops[0].is_jalr && in.csr__io_status_debug) << 0));
    d.flush_reg = in.rob__io_flush_valid;
    d.flush_typ = in.rob__io_flush_bits_flush_typ;
    d.csr_evec_d1 = in.csr__io_evec;
    d.csr_evec_d2 = q.csr_evec_d1;
    d.flush_pc_lob = in.rob__io_flush_bits_pc_lob;
    d.flush_edge_inst = in.rob__io_flush_bits_edge_inst;
    d.flush_is_rvc = in.rob__io_flush_bits_is_rvc;
    d.flush_ftq_idx = in.rob__io_flush_bits_ftq_idx;

    d.sfence_valid = t.mem_sfence_valid;
    d.sfence_rs1 = t.mem_sfence_rs1;
    d.sfence_rs2 = t.mem_sfence_rs2;
    d.sfence_addr = t.mem_sfence_addr;

    // 4. Decode finished mask, jmp_pc_req, BranchMaskGenerationLogic (core.scala:450-548)
    if (in.reset) {
      d.dec_finished_mask = 0u;
      d.dec_branch_mask = 0u;
    } else {
      d.dec_finished_mask = (t.dec_ready || t.redirect_flush) ? 0u : (uint8_t)(((t.dec_ready << 1) | t.dec_fire_0) | q.dec_finished_mask);
      if (q.flush_reg) {
        d.dec_branch_mask = 0u;
      } else {
        const bool alloc_br0 = (t.dec_uops[0].is_br && !t.dec_uops[0].is_sfb) || t.dec_uops[0].is_jalr;
        const bool alloc_br1 = (t.dec_uops[1].is_br && !t.dec_uops[1].is_sfb) || t.dec_uops[1].is_jalr;
        const uint16_t curr_mask = q.dec_branch_mask |
                                   ((t.dec_fire_0 && alloc_br0) ? t.dec_tag_mask_0 : 0u) |
                                   ((t.dec_ready  && alloc_br1) ? t.dec_tag_mask_1 : 0u);
        const uint16_t misp_mask = q.b2.mispredict ? q.b2.br_mask : kBrMaskAll;
        d.dec_branch_mask = (curr_mask & ~t.b1_resolve_mask) & misp_mask;
      }
    }
    d.jmp_pc_req_valid = in.int_issue_unit__io_iss_valids_0 && (in.int_issue_unit__io_iss_uops_0_fu_code == kFU_JMP);
    d.jmp_pc_req_bits  = in.int_issue_unit__io_iss_uops_0_ftq_idx;

    // 5. Dispatch FTQ commit hack & Issue stage regs (core.scala:670-810)
    d.sys_pc2epc_reg = (t.dis_fire_0 || t.dis_fire_1) &&
                       (t.dis_fire_0 ? in.rename_stage__io_ren2_uops_0_is_sys_pc2epc : in.rename_stage__io_ren2_uops_1_is_sys_pc2epc);
    d.commit_ftq_idx_reg = in.rename_stage__io_ren2_mask_0 ? in.rename_stage__io_ren2_uops_0_ftq_idx : in.rename_stage__io_ren2_uops_1_ftq_idx;

    const bool loads_sat = in.mem_issue_unit__io_iss_valids_0 && in.mem_issue_unit__io_iss_uops_0_uses_ldq;
    d.pause_mem_reg = loads_sat;
    if (in.reset) d.saturating_loads_counter = 0u;
    else d.saturating_loads_counter = loads_sat ? ((q.saturating_loads_counter + 1u) & 0x1fu) : 0u;

    const bool idiv0 = in.int_issue_unit__io_iss_valids_0 && ((in.int_issue_unit__io_iss_uops_0_fu_code & kFU_DIV) != 0u);
    const bool idiv1 = in.int_issue_unit__io_iss_valids_1 && ((in.int_issue_unit__io_iss_uops_1_fu_code & kFU_DIV) != 0u);
    d.div_fu_mask_0 = 0x3ffu & (idiv0 ? ~kFU_DIV : 0x3ffu);
    d.div_fu_mask_1 = 0x3ffu & (idiv1 ? ~kFU_DIV : 0x3ffu);

    // 6. CSR delayed signals (core.scala:875-915)
    d.csr_retire_reg = (uint8_t)(in.rob__io_commit_arch_valids_0 + in.rob__io_commit_arch_valids_1);
    d.csr_exception_reg = in.rob__io_com_xcpt_valid;
    d.csr_pc_lob_reg = in.rob__io_com_xcpt_bits_pc_lob;
    d.csr_pc_edge_reg = in.rob__io_com_xcpt_bits_edge_inst;
    d.csr_cause_reg = in.rob__io_com_xcpt_bits_cause;
    d.csr_tval_reg = encode_va(in.rob__io_com_xcpt_bits_badvaddr);

    // 7. Integer Register File: 3 write ports + 6 read ports with write-port bypass (regfile.scala:105-176)
    const bool wp0_v = t.ll_wbarb_valid && (t.ll_wbarb_dst_rtype == boom::RT_FIX);
    const uint8_t wp0_a = t.ll_wbarb_pdst;
    const uint64_t wp0_d = t.ll_wbarb_data;

    const bool wp1_v = in.alu_exe_unit__io_iresp_valid && (in.alu_exe_unit__io_iresp_bits_uop_dst_rtype == boom::RT_FIX);
    const uint8_t wp1_a = in.alu_exe_unit__io_iresp_bits_uop_pdst;
    const uint64_t wp1_d = (uint64_t)in.alu_exe_unit__io_iresp_bits_data;

    const bool wp2_v = in.alu_exe_unit_1__io_iresp_valid && (in.alu_exe_unit_1__io_iresp_bits_uop_dst_rtype == boom::RT_FIX);
    const uint8_t wp2_a = in.alu_exe_unit_1__io_iresp_bits_uop_pdst;
    const uint64_t wp2_d = (in.alu_exe_unit_1__io_iresp_bits_uop_ctrl_csr_cmd != kCSR_N)
                           ? in.csr__io_rw_rdata : (uint64_t)in.alu_exe_unit_1__io_iresp_bits_data;

    uint64_t rf_rdata[6];
    for (int r = 0; r < 6; ++r) {
      const uint8_t ra = q.ireg_read_addrs[r];
      const bool b0 = wp0_v && (wp0_a == ra);
      const bool b1 = wp1_v && (wp1_a == ra);
      const bool b2 = wp2_v && (wp2_a == ra);
      if (b0 || b1 || b2) {
        rf_rdata[r] = (b0 ? wp0_d : 0ull) | (b1 ? wp1_d : 0ull) | (b2 ? wp2_d : 0ull);
      } else {
        rf_rdata[r] = (ra < boom_cfg::kNumIntPhysRegisters) ? q.iregfile[ra] : 0ull;
      }
    }
    // Write in W0 (wp2), W1 (wp1), W2 (wp0) order to match regfile_80x64
    if (wp2_v && wp2_a < boom_cfg::kNumIntPhysRegisters) d.iregfile.at(wp2_a) = wp2_d;
    if (wp1_v && wp1_a < boom_cfg::kNumIntPhysRegisters) d.iregfile.at(wp1_a) = wp1_d;
    if (wp0_v && wp0_a < boom_cfg::kNumIntPhysRegisters) d.iregfile.at(wp0_a) = wp0_d;

    d.ireg_read_addrs.at(0) = in.mem_issue_unit__io_iss_uops_0_prs1;
    d.ireg_read_addrs.at(1) = in.mem_issue_unit__io_iss_uops_0_prs2;
    d.ireg_read_addrs.at(2) = in.int_issue_unit__io_iss_uops_0_prs1;
    d.ireg_read_addrs.at(3) = in.int_issue_unit__io_iss_uops_0_prs2;
    d.ireg_read_addrs.at(4) = in.int_issue_unit__io_iss_uops_1_prs1;
    d.ireg_read_addrs.at(5) = in.int_issue_unit__io_iss_uops_1_prs2;

    // 8. RegisterRead_1 Stage 2: RRD -> EXE (register-read.scala:124-203)
    const bool bp_v[4] = {
      in.alu_exe_unit__io_bypass_0_valid && (in.alu_exe_unit__io_bypass_0_bits_uop_dst_rtype == boom::RT_FIX),
      in.alu_exe_unit__io_bypass_1_valid && (in.alu_exe_unit__io_bypass_1_bits_uop_dst_rtype == boom::RT_FIX),
      in.alu_exe_unit__io_bypass_2_valid && (in.alu_exe_unit__io_bypass_2_bits_uop_dst_rtype == boom::RT_FIX),
      in.alu_exe_unit_1__io_bypass_0_valid && (in.alu_exe_unit_1__io_bypass_0_bits_uop_dst_rtype == boom::RT_FIX)
    };
    const uint8_t bp_pdst[4] = {
      in.alu_exe_unit__io_bypass_0_bits_uop_pdst,
      in.alu_exe_unit__io_bypass_1_bits_uop_pdst,
      in.alu_exe_unit__io_bypass_2_bits_uop_pdst,
      in.alu_exe_unit_1__io_bypass_0_bits_uop_pdst
    };
    const uint64_t bp_data[4] = {
      (uint64_t)in.alu_exe_unit__io_bypass_0_bits_data,
      (uint64_t)in.alu_exe_unit__io_bypass_1_bits_data,
      (uint64_t)in.alu_exe_unit__io_bypass_2_bits_data,
      (uint64_t)in.alu_exe_unit_1__io_bypass_0_bits_data
    };

    uint8_t next_exe_valids = 0u;
    for (int w = 0; w < 3; ++w) {
      const boom::MicroOp& ru = q.rrd_uops[w];
      const bool rrd_kill = q.flush_reg || ((t.b1_mispredict_mask & ru.br_mask) != 0u);
      if (!in.reset && !rrd_kill && ((q.rrd_valids >> w) & 1u)) {
        next_exe_valids |= (uint8_t)(1u << w);
      }
      boom::MicroOp eu{};
      if (rrd_kill) {
        eu.dst_rtype = boom::RT_X; // NullMicroOp
      } else {
        eu = ru;
      }
      eu.br_mask = ru.br_mask & ~t.b1_resolve_mask;
      d.exe_reg_uops.at(w) = eu;

      uint64_t rs1_val = ((q.rrd_rs1_zero >> w) & 1u) ? 0ull : rf_rdata[2 * w];
      uint64_t rs2_val = ((q.rrd_rs2_zero >> w) & 1u) ? 0ull : rf_rdata[2 * w + 1];
      if (ru.lrs1_rtype == boom::RT_FIX && ru.prs1 != 0u) {
        for (int b = 0; b < 4; ++b) {
          if (bp_v[b] && ru.prs1 == bp_pdst[b]) { rs1_val = bp_data[b]; break; }
        }
      }
      if (ru.lrs2_rtype == boom::RT_FIX && ru.prs2 != 0u) {
        for (int b = 0; b < 4; ++b) {
          if (bp_v[b] && ru.prs2 == bp_pdst[b]) { rs2_val = bp_data[b]; break; }
        }
      }
      d.exe_reg_rs1_data.at(w) = rs1_val;
      d.exe_reg_rs2_data.at(w) = rs2_val;
    }
    d.exe_reg_valids = next_exe_valids;

    // 9. RegisterRead_1 Stage 1: ISS -> RRD (register-read.scala:79-87, 124-126)
    boom::MicroOp iss_u[3]{};
    BoomCore_glue_io::load_mem_issue_unit__io_iss_uops_0(in, iss_u[0]);
    BoomCore_glue_io::load_int_issue_unit__io_iss_uops_0(in, iss_u[1]);
    BoomCore_glue_io::load_int_issue_unit__io_iss_uops_1(in, iss_u[2]);
    const bool iss_v[3] = {
      in.mem_issue_unit__io_iss_valids_0 && !(in.io_lsu_ld_miss && (iss_u[0].iw_p1_poisoned || iss_u[0].iw_p2_poisoned)),
      in.int_issue_unit__io_iss_valids_0 && !(in.io_lsu_ld_miss && (iss_u[1].iw_p1_poisoned || iss_u[1].iw_p2_poisoned)),
      in.int_issue_unit__io_iss_valids_1 && !(in.io_lsu_ld_miss && (iss_u[2].iw_p1_poisoned || iss_u[2].iw_p2_poisoned))
    };

    uint8_t next_rrd_v = 0u, next_rs1_z = 0u, next_rs2_z = 0u;
    for (int w = 0; w < 3; ++w) {
      iss_u[w].iw_p1_poisoned = 0u;
      iss_u[w].iw_p2_poisoned = 0u;
      rrd_decode(w, iss_u[w]);
      if (iss_v[w] && ((t.b1_mispredict_mask & iss_u[w].br_mask) == 0u)) {
        next_rrd_v |= (uint8_t)(1u << w);
      }
      iss_u[w].br_mask &= ~t.b1_resolve_mask;
      if (iss_u[w].prs1 == 0u) next_rs1_z |= (uint8_t)(1u << w);
      if (iss_u[w].prs2 == 0u) next_rs2_z |= (uint8_t)(1u << w);
      d.rrd_uops.at(w) = iss_u[w];
    }
    d.rrd_valids = next_rrd_v;
    d.rrd_rs1_zero = next_rs1_z;
    d.rrd_rs2_zero = next_rs2_z;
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
