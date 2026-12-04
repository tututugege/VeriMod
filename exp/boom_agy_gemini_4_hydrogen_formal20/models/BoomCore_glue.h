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
// BoomCore_glue registers (BoomCore, BranchMaskGenerationLogic, RegisterFileSynthesizable_1, RegisterRead_1)

// Branch resolution pipeline registers (core.scala:186-215)
struct BrResInfoReg {
  uint8_t valid{};          // 1b
  uint8_t mispredict{};     // 1b
  uint8_t taken{};          // 1b
  uint8_t cfi_type{};       // 3b
  uint8_t pc_sel{};         // 2b
  uint32_t target_offset{}; // 21b
  uint8_t is_rvc{};         // 1b
  uint16_t br_mask{};       // 12b
  uint8_t br_tag{};         // 4b
  uint8_t ftq_idx{};        // 5b
  uint8_t edge_inst{};      // 1b
  uint8_t pc_lob{};         // 6b
  uint8_t rob_idx{};        // 6b
  uint8_t ldq_idx{};        // 4b
  uint8_t stq_idx{};        // 4b
};

llmcpp::DArr<BrResInfoReg, boom_cfg::kDecodeWidth> brinfos{};
BrResInfoReg b2{};
uint64_t b2_jalr_target{};      // 40b
uint64_t b2_jalr_target_reg{};  // 40b

// Perf counters (core.scala:278)
llmcpp::DArr<uint8_t, boom_cfg::kNPerfCounters> csr_counters_inc_reg{};

// ICache flush & redirect / ROB flush registers (core.scala:380-465)
uint8_t io_ifu_flush_icache_reg_0{};
uint8_t io_ifu_flush_icache_reg_1{};
uint8_t rob_flush_reg{};          // RegNext(rob.io.flush.valid)
uint8_t flush_typ{};              // 3b
uint64_t evec_reg1{};             // 40b
uint64_t evec_reg2{};             // 40b
uint8_t flush_pc_lob_reg{};       // 6b
uint8_t flush_edge_inst_reg{};    // 1b
uint8_t flush_is_rvc_reg{};       // 1b
uint8_t flush_ftq_idx_reg{};      // 5b

// SFence registers (core.scala:470-474)
uint8_t sfence_reg_valid{};       // 1b
uint8_t sfence_reg_rs1{};         // 1b
uint8_t sfence_reg_rs2{};         // 1b
uint64_t sfence_reg_addr{};       // 39b

// Decode & FTQ arbitration registers (core.scala:493, 551-552, 745-747)
uint8_t dec_finished_mask{};      // 2b, reset 0
uint8_t jmp_pc_req_valid_reg{};   // 1b
uint8_t jmp_pc_req_bits_reg{};    // 5b
uint8_t sys_pc2epc_commit_reg{};  // 1b
uint8_t dis_ftq_idx_reg{};        // 5b

// Issue & divide suppression registers (core.scala:847-861)
uint8_t saturating_loads_counter{}; // 5b, reset 0
uint8_t pause_mem_reg{};            // 1b
uint16_t int_fu_mask_0{};         // 10b, unreset (REG_4: 0x3FF / 0x3EF after cycle 0)
uint16_t int_fu_mask_1{};         // 10b, unreset (REG_5: 0x3FF / 0x3EF after cycle 0)

// CSR retire/exception/tval registers (core.scala:937-962)
uint8_t csr_retire_reg{};         // 2b
uint8_t csr_exception_reg{};      // 1b
uint8_t csr_pc_lob_reg{};         // 6b
uint8_t csr_edge_inst_reg{};      // 1b
uint64_t csr_cause_reg{};         // 64b
uint64_t csr_tval_reg{};          // 40b

// BranchMaskGenerationLogic (decode.scala:494)
boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> branch_mask{}; // 12b, reset 0

// RegisterFileSynthesizable_1 (regfile.scala:123, 130)
llmcpp::DArr<uint8_t, 6> irf_read_addrs{};
llmcpp::Sram<uint64_t, boom_cfg::kNumIntPhysRegisters, 3, struct TagBoomCoreIrf> irf{};

// RegisterRead_1 (register-read.scala:69-87)
uint8_t rrd_valids_mask{};        // 3b
llmcpp::DArr<boom::MicroOp, 3> rrd_uops{};
uint8_t rrd_rs1_zero_mask{};      // 3b
uint8_t rrd_rs2_zero_mask{};      // 3b
uint8_t exe_reg_valids_mask{};    // 3b, reset 0
llmcpp::DArr<boom::MicroOp, 3> exe_reg_uops{};
llmcpp::DArr<uint64_t, 3> exe_reg_rs1_data{};
llmcpp::DArr<uint64_t, 3> exe_reg_rs2_data{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// Per-cycle wires shared across BoomCore_glue phases and ph_next
boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> b1_resolve_mask{};
boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> b1_mispredict_mask{};

// Oldest mispredict computed from brinfos & rob_head_idx (ph_0 -> ph_next)
uint8_t oldest_misp_val{};
Q::BrResInfoReg oldest_misp{};

// DecodeUnit outputs (ph_0 -> ph_1 -> ph_2 -> ph_next)
boom::MicroOp dec_uops[2]{};
uint8_t dec_valids_mask{};          // 2b
uint8_t dec_allocate_brtag_mask{};  // 2b
uint8_t dec_is_branch_mask{};       // 2b
uint8_t dec_is_full_mask{};         // 2b
uint8_t dec_uop1_br_tag{};          // 4b
uint8_t dec_csr_en_mask{};          // 2b
uint8_t dec_csr_ren_mask{};         // 2b
uint8_t dec_fp_val_mask{};          // 2b
uint8_t dec_system_insn_mask{};     // 2b
uint8_t dec_legal_mask{};           // 2b
uint8_t dec_xcpts_mask{};           // 2b (ready in ph_1)
uint8_t xcpt_pc_req_ready{};        // 1b (ready in ph_1)
uint8_t dec_fire_mask{};            // 2b (ready in ph_2)
uint8_t dec_ready{};                // 1b (ready in ph_2)

// Rename2 / Dispatch wires (ph_0 -> ph_2 -> ph_next)
boom::MicroOp dis_uops[2]{};
uint8_t dis_valids_mask{};          // 2b
uint8_t dis_stall_0{};              // 1b (ready in ph_0)
uint8_t dis_fire_mask{};            // 2b (bit 0 in ph_0, bit 1 in ph_2)
uint8_t dis_ready{};                // 1b (ready in ph_2)
uint8_t ren_stall_0{};              // 1b (ready in ph_0)

// MemAddrCalcUnit output valid & sfence (ph_state -> ph_next)
uint8_t mem_exe_sfence_valid{};     // 1b
uint8_t mem_exe_sfence_rs1{};       // 1b
uint8_t mem_exe_sfence_rs2{};       // 1b
uint64_t mem_exe_sfence_addr{};     // 39b

// ll_wbarb output (ph_2 -> ph_3 -> ph_next)
uint8_t ll_wbarb_out_dst_rtype{};   // 2b
uint8_t ll_wbarb_out_pdst{};        // 7b
uint8_t ll_wbarb_out_is_amo{};      // 1b
uint8_t ll_wbarb_out_uses_stq{};    // 1b
uint64_t ll_wbarb_out_data{};       // 64b
uint8_t ll_wbarb_out_valid{};       // 1b (ready in ph_3)
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
//   BoomCore (core.scala), DecodeUnit & BranchMaskGenerationLogic (decode.scala),
//   BasicDispatcher (dispatch.scala), ALUExeUnit(hasMem=true) & MemAddrCalcUnit (execution-unit.scala, functional-unit.scala),
//   RegisterFileSynthesizable (regfile.scala), RegisterRead & RegisterReadDecode (register-read.scala, func-unit-decode.scala),
//   GlobalHistory::update (frontend.scala), Arbiter2/3 (Arbiter.scala).
//   ph_state: brupdate.b1/b2, flush/kill/redirect_val/sfence/csr registered outputs, mem_issue_unit fu_types,
//             dec_brmask_logic lane 0 br_tag/br_mask, iregister_read exe_reqs & MemAddrCalcUnit -> lsu_exe_0_req.
//   ph_0:     DecodeUnit partial decode (all except exception/flush_on_commit), dec_uops[1] br_tag,
//             ftq_arb / csr.rw / csr.pc / ifu.commit / ifu.redirect_ghist / int_issue_unit.fu_types,
//             slow wakeups (2,4), rob.wb_resps[1..2], dispatch lane 0 + lane 1 In_0-ready fields.
//   ph_1:     DecodeUnit exception & flush_on_commit, ftq_arb -> ifu.get_pc[0].ftq_idx, ifu.redirect_pc.
//   ph_2:     Dispatch lane 1 & dis_ready, dec_fire & dec_ready & dec_uops[1].br_mask,
//             fast wakeups (1,3), FpPipeline ll_wports, ll_wbarb bits & FpPipeline.to_int_ready.
//   ph_3:     ll_wbarb out.valid -> wakeup_ports[0].valid & rob.wb_resps[0].valid.
//   ph_next:  Update BoomCore pipeline registers, BranchMaskGenerationLogic, iregfile (SRAM + read_addrs),
//             and RegisterRead pipeline registers.
//   BoomCore (core.scala), DecodeUnit & BranchMaskGenerationLogic (decode.scala),
//   BasicDispatcher (dispatch.scala), ALUExeUnit(hasMem=true) & MemAddrCalcUnit (execution-unit.scala, functional-unit.scala),
//   RegisterFileSynthesizable (regfile.scala), RegisterRead & RegisterReadDecode (register-read.scala, func-unit-decode.scala),
//   GlobalHistory::update (frontend.scala), Arbiter2/3 (Arbiter.scala).
//   ph_state: brupdate.b1/b2, flush/kill/redirect_val/sfence/csr registered outputs, mem_issue_unit fu_types,
//             dec_brmask_logic lane 0 br_tag/br_mask, iregister_read exe_reqs & MemAddrCalcUnit -> lsu_exe_0_req.
//   ph_0:     DecodeUnit partial decode (all except exception/flush_on_commit), dec_uops[1] br_tag,
//             ftq_arb / csr.rw / csr.pc / ifu.commit / ifu.redirect_ghist / int_issue_unit.fu_types,
//             slow wakeups (2,4), rob.wb_resps[1..2], dispatch lane 0 + lane 1 In_0-ready fields.
//   ph_1:     DecodeUnit exception & flush_on_commit, ftq_arb -> ifu.get_pc[0].ftq_idx, ifu.redirect_pc.
//   ph_2:     Dispatch lane 1 & dis_ready, dec_fire & dec_ready & dec_uops[1].br_mask,
//             fast wakeups (1,3), FpPipeline ll_wports, ll_wbarb bits & FpPipeline.to_int_ready.
//   ph_3:     ll_wbarb out.valid -> wakeup_ports[0].valid & rob.wb_resps[0].valid.
//   ph_next:  Update BoomCore pipeline registers, BranchMaskGenerationLogic, iregfile (SRAM + read_addrs),
//             and RegisterRead pipeline registers.
//   BoomCore (core.scala), DecodeUnit & BranchMaskGenerationLogic (decode.scala),
//   BasicDispatcher (dispatch.scala), ALUExeUnit(hasMem=true) & MemAddrCalcUnit (execution-unit.scala, functional-unit.scala),
//   RegisterFileSynthesizable (regfile.scala), RegisterRead & RegisterReadDecode (register-read.scala, func-unit-decode.scala),
//   GlobalHistory::update (frontend.scala), Arbiter2/3 (Arbiter.scala).
//   ph_state: brupdate.b1/b2, flush/kill/redirect_val/sfence/csr registered outputs, mem_issue_unit fu_types,
//             dec_brmask_logic lane 0 br_tag/br_mask, iregister_read exe_reqs & MemAddrCalcUnit -> lsu_exe_0_req.
//   ph_0:     DecodeUnit partial decode (all except exception/flush_on_commit), dec_uops[1] br_tag,
//             ftq_arb / csr.rw / csr.pc / ifu.commit / ifu.redirect_ghist / int_issue_unit.fu_types,
//             slow wakeups (2,4), rob.wb_resps[1..2], dispatch lane 0 + lane 1 In_0-ready fields.
//   ph_1:     DecodeUnit exception & flush_on_commit, ftq_arb -> ifu.get_pc[0].ftq_idx, ifu.redirect_pc.
//   ph_2:     Dispatch lane 1 & dis_ready, dec_fire & dec_ready & dec_uops[1].br_mask,
//             fast wakeups (1,3), FpPipeline ll_wports, ll_wbarb bits & FpPipeline.to_int_ready.
//   ph_3:     ll_wbarb out.valid -> wakeup_ports[0].valid & rob.wb_resps[0].valid.
//   ph_next:  Update BoomCore pipeline registers, BranchMaskGenerationLogic, iregfile (SRAM + read_addrs),
//             and RegisterRead pipeline registers.
//   BoomCore (core.scala), DecodeUnit & BranchMaskGenerationLogic (decode.scala),
//   BasicDispatcher (dispatch.scala), ALUExeUnit(hasMem=true) & MemAddrCalcUnit (execution-unit.scala, functional-unit.scala),
//   RegisterFileSynthesizable (regfile.scala), RegisterRead & RegisterReadDecode (register-read.scala, func-unit-decode.scala),
//   GlobalHistory::update (frontend.scala), Arbiter2/3 (Arbiter.scala).
//   ph_state: brupdate.b1/b2, flush/kill/redirect_val/sfence/csr registered outputs, mem_issue_unit fu_types,
//             dec_brmask_logic lane 0 br_tag/br_mask, iregister_read exe_reqs & MemAddrCalcUnit -> lsu_exe_0_req.
//   ph_0:     DecodeUnit partial decode (all except exception/flush_on_commit), dec_uops[1] br_tag,
//             ftq_arb / csr.rw / csr.pc / ifu.commit / ifu.redirect_ghist / int_issue_unit.fu_types,
//             slow wakeups (2,4), rob.wb_resps[1..2], dispatch lane 0 + lane 1 In_0-ready fields.
//   ph_1:     DecodeUnit exception & flush_on_commit, ftq_arb -> ifu.get_pc[0].ftq_idx, ifu.redirect_pc.
//   ph_2:     Dispatch lane 1 & dis_ready, dec_fire & dec_ready & dec_uops[1].br_mask,
//             fast wakeups (1,3), FpPipeline ll_wports, ll_wbarb bits & FpPipeline.to_int_ready.
//   ph_3:     ll_wbarb out.valid -> wakeup_ports[0].valid & rob.wb_resps[0].valid.
//   ph_next:  Update BoomCore pipeline registers, BranchMaskGenerationLogic, iregfile (SRAM + read_addrs),
//             and RegisterRead pipeline registers.
//   BoomCore (core.scala), DecodeUnit & BranchMaskGenerationLogic (decode.scala),
//   BasicDispatcher (dispatch.scala), ALUExeUnit(hasMem=true) & MemAddrCalcUnit (execution-unit.scala, functional-unit.scala),
//   RegisterFileSynthesizable (regfile.scala), RegisterRead & RegisterReadDecode (register-read.scala, func-unit-decode.scala),
//   GlobalHistory::update (frontend.scala), Arbiter2/3 (Arbiter.scala).
//   ph_state: brupdate.b1/b2, flush/kill/redirect_val/sfence/csr registered outputs, mem_issue_unit fu_types,
//             dec_brmask_logic lane 0 br_tag/br_mask, iregister_read exe_reqs & MemAddrCalcUnit -> lsu_exe_0_req.
//   ph_0:     DecodeUnit partial decode (all except exception/flush_on_commit), dec_uops[1] br_tag,
//             ftq_arb / csr.rw / csr.pc / ifu.commit / ifu.redirect_ghist / int_issue_unit.fu_types,
//             slow wakeups (2,4), rob.wb_resps[1..2], dispatch lane 0 + lane 1 In_0-ready fields.
//   ph_1:     DecodeUnit exception & flush_on_commit, ftq_arb -> ifu.get_pc[0].ftq_idx, ifu.redirect_pc.
//   ph_2:     Dispatch lane 1 & dis_ready, dec_fire & dec_ready & dec_uops[1].br_mask,
//             fast wakeups (1,3), FpPipeline ll_wports, ll_wbarb bits & FpPipeline.to_int_ready.
//   ph_3:     ll_wbarb out.valid -> wakeup_ports[0].valid & rob.wb_resps[0].valid.
//   ph_next:  Update BoomCore pipeline registers, BranchMaskGenerationLogic, iregfile (SRAM + read_addrs),
//             and RegisterRead pipeline registers.
//   BoomCore (core.scala), DecodeUnit & BranchMaskGenerationLogic (decode.scala),
//   BasicDispatcher (dispatch.scala), ALUExeUnit(hasMem=true) & MemAddrCalcUnit (execution-unit.scala, functional-unit.scala),
//   RegisterFileSynthesizable (regfile.scala), RegisterRead & RegisterReadDecode (register-read.scala, func-unit-decode.scala),
//   GlobalHistory::update (frontend.scala), Arbiter2/3 (Arbiter.scala).
//   ph_state: brupdate.b1/b2, flush/kill/redirect_val/sfence/csr registered outputs, mem_issue_unit fu_types,
//             dec_brmask_logic lane 0 br_tag/br_mask, iregister_read exe_reqs & MemAddrCalcUnit -> lsu_exe_0_req.
//   ph_0:     DecodeUnit partial decode (all except exception/flush_on_commit), dec_uops[1] br_tag,
//             ftq_arb / csr.rw / csr.pc / ifu.commit / ifu.redirect_ghist / int_issue_unit.fu_types,
//             slow wakeups (2,4), rob.wb_resps[1..2], dispatch lane 0 + lane 1 In_0-ready fields.
//   ph_1:     DecodeUnit exception & flush_on_commit, ftq_arb -> ifu.get_pc[0].ftq_idx, ifu.redirect_pc.
//   ph_2:     Dispatch lane 1 & dis_ready, dec_fire & dec_ready & dec_uops[1].br_mask,
//             fast wakeups (1,3), FpPipeline ll_wports, ll_wbarb bits & FpPipeline.to_int_ready.
//   ph_3:     ll_wbarb out.valid -> wakeup_ports[0].valid & rob.wb_resps[0].valid.
//   ph_next:  Update BoomCore pipeline registers, BranchMaskGenerationLogic, iregfile (SRAM + read_addrs),
//             and RegisterRead pipeline registers.
// Modeled Scala classes (v3/exu/):
//   BoomCore (core.scala), DecodeUnit & BranchMaskGenerationLogic (decode.scala),
//   BasicDispatcher (dispatch.scala), ALUExeUnit(hasMem=true) & MemAddrCalcUnit (execution-unit.scala, functional-unit.scala),
//   RegisterFileSynthesizable (regfile.scala), RegisterRead & RegisterReadDecode (register-read.scala, func-unit-decode.scala),
//   GlobalHistory::update (frontend.scala), Arbiter2/3 (Arbiter.scala).
// Phases:
//   ph_state: brupdate.b1/b2, flush/kill/redirect_val/sfence/csr registered outputs, mem_issue_unit fu_types,
//             dec_brmask_logic lane 0 br_tag/br_mask, iregister_read exe_reqs & MemAddrCalcUnit -> lsu_exe_0_req.
//   ph_0:     DecodeUnit partial decode (all except exception/flush_on_commit), dec_uops[1] br_tag,
//             ftq_arb / csr.rw / csr.pc / ifu.commit / ifu.redirect_ghist / int_issue_unit.fu_types,
//             slow wakeups (2,4), rob.wb_resps[1..2], dispatch lane 0 + lane 1 In_0-ready fields.
//   ph_1:     DecodeUnit exception & flush_on_commit, ftq_arb -> ifu.get_pc[0].ftq_idx, ifu.redirect_pc.
//   ph_2:     Dispatch lane 1 & dis_ready, dec_fire & dec_ready & dec_uops[1].br_mask,
//             fast wakeups (1,3), FpPipeline ll_wports, ll_wbarb bits & FpPipeline.to_int_ready.
//   ph_3:     ll_wbarb out.valid -> wakeup_ports[0].valid & rob.wb_resps[0].valid.
//   ph_next:  Update BoomCore pipeline registers, BranchMaskGenerationLogic, iregfile (SRAM + read_addrs),
//             and RegisterRead pipeline registers.

// --- Functional Unit & Rocket ALU / CSR / Memory / Cause Constants ---
static constexpr uint16_t kFU_ALU = 1u;
static constexpr uint16_t kFU_JMP = 2u;
static constexpr uint16_t kFU_MEM = 4u;
static constexpr uint16_t kFU_MUL = 8u;
static constexpr uint16_t kFU_DIV = 16u;
static constexpr uint16_t kFU_CSR = 32u;
static constexpr uint16_t kFU_FPU = 64u;
static constexpr uint16_t kFU_FDV = 128u;
static constexpr uint16_t kFU_I2F = 256u;
static constexpr uint16_t kFU_F2I = 512u;
static constexpr uint16_t kFU_F2IMEM = 516u;

static constexpr uint8_t kFN_ADD  = 0u;
static constexpr uint8_t kFN_SL   = 1u;
static constexpr uint8_t kFN_SEQ  = 2u;
static constexpr uint8_t kFN_SNE  = 3u;
static constexpr uint8_t kFN_XOR  = 4u;
static constexpr uint8_t kFN_SR   = 5u;
static constexpr uint8_t kFN_OR   = 6u;
static constexpr uint8_t kFN_AND  = 7u;
static constexpr uint8_t kFN_SUB  = 10u;
static constexpr uint8_t kFN_SRA  = 11u;
static constexpr uint8_t kFN_SLT  = 12u;
static constexpr uint8_t kFN_SLTU = 14u;
static constexpr uint8_t kFN_MUL    = kFN_ADD;
static constexpr uint8_t kFN_MULH   = kFN_SL;
static constexpr uint8_t kFN_MULHSU = kFN_SEQ;
static constexpr uint8_t kFN_MULHU  = kFN_SNE;
static constexpr uint8_t kFN_DIV    = kFN_XOR;
static constexpr uint8_t kFN_DIVU   = kFN_SR;
static constexpr uint8_t kFN_REM    = kFN_OR;
static constexpr uint8_t kFN_REMU   = kFN_AND;

static constexpr uint8_t kDW_32  = 0u;
static constexpr uint8_t kDW_XPR = 1u;

static constexpr uint8_t kCSR_N = 0u;
static constexpr uint8_t kCSR_R = 2u;
static constexpr uint8_t kCSR_I = 4u;
static constexpr uint8_t kCSR_W = 5u;
static constexpr uint8_t kCSR_S = 6u;
static constexpr uint8_t kCSR_C = 7u;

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

static constexpr uint64_t kCauseFetchAccess      = 1ull;
static constexpr uint64_t kCauseIllegalInst      = 2ull;
static constexpr uint64_t kCauseBreakpoint       = 3ull;
static constexpr uint64_t kCauseMisalignedLoad   = 4ull;
static constexpr uint64_t kCauseLoadAccess       = 5ull;
static constexpr uint64_t kCauseMisalignedStore  = 6ull;
static constexpr uint64_t kCauseStoreAccess      = 7ull;
static constexpr uint64_t kCauseFetchPageFault   = 12ull;
static constexpr uint64_t kCauseLoadPageFault    = 13ull;
static constexpr uint64_t kCauseDebugTrigger     = 14ull;
static constexpr uint64_t kCauseStorePageFault   = 15ull;

static constexpr int kVaddrBits = 12 + boom_cfg::kPgLevels * 9;  // 39 for Sv39
static constexpr int kVaddrBitsExt = kVaddrBits + 1;             // 40
static constexpr uint64_t kIcBlockBytes = 64ull;
static constexpr uint64_t kFetchBytes = (uint64_t)boom_cfg::kFetchWidth * 2ull; // 8 (nBanks = 1)
static constexpr uint64_t kBankBytes = kFetchBytes;

// Sign-extend W-bit value to 64 bits
template <int W>
LLMCPP_HELPER uint64_t sext64(uint64_t v) {
  uint64_t mask = chisel::low_mask(W);
  uint64_t sbit = 1ull << (W - 1);
  return ((v & mask) ^ sbit) - sbit;
}

// NullMicroOp: all 0 except dst_rtype = RT_X (2)
LLMCPP_HELPER boom::MicroOp make_null_uop() {
  boom::MicroOp u{};
  u.dst_rtype = boom::RT_X;
  return u;
}

// util.scala:361 IsOlder(i0, i1, head)
LLMCPP_HELPER bool is_older(uint8_t i0, uint8_t i1, uint8_t head) {
  return ((i0 < i1) ^ (i0 < head) ^ (i1 < head));
}

// util.scala:232 AlignPCToBoundary(pc, b)
LLMCPP_HELPER uint64_t align_pc(uint64_t pc, uint64_t b) {
  return pc & ~(b - 1ull);
}

// core.scala:971 encodeVirtualAddress(a0, ea)
LLMCPP_HELPER uint64_t encode_virtual_address(uint64_t ea) {
  uint64_t hi = ea >> kVaddrBits;
  uint64_t mask_hi = (1ull << (64 - kVaddrBits)) - 1ull;
  bool valid_hi = (hi == 0ull) || ((hi & mask_hi) == mask_hi);
  bool bit_msb = valid_hi ? chisel::bit(ea, kVaddrBits) : !chisel::bit(ea, kVaddrBits - 1);
  return ((bit_msb ? 1ull : 0ull) << kVaddrBits) | (ea & chisel::low_mask(kVaddrBits));
}

// micro-op: allocate_brtag = (is_br && !is_sfb) || is_jalr
LLMCPP_HELPER bool allocate_brtag(const boom::MicroOp& u) {
  return (u.is_br && !u.is_sfb) || u.is_jalr;
}

// --- DecodeUnit (exact Espresso PLA from DecodeUnit.sv) ---
struct DecPlaEntry {
  uint32_t mask;
  uint32_t match;
  uint64_t bits;
};

struct DecCtrlOut {
  bool legal;
  uint8_t fp_val, fp_single, uopc, iq_type;
  uint16_t fu_code;
  uint8_t dst_type, rs1_type, rs2_type, frs3_en, imm_sel;
  uint8_t uses_ldq, uses_stq, is_amo, is_fence, is_fencei, mem_cmd;
  uint8_t bypassable, is_br, is_sys_pc2epc, inst_unique, flush_on_commit, csr_cmd;
};

static constexpr DecPlaEntry kDecodePla[] = {
  {0x0000005fu, 0x00000017u, 0x4001400000704ull},
  {0x00000073u, 0x00000043u, 0x0400a20000040ull},
  {0x0000007fu, 0x00000017u, 0x0000001000023ull},
  {0x0000007fu, 0x00000037u, 0x0004000800000ull},
  {0x0000007fu, 0x0000006fu, 0x4001401000925ull},
  {0x0000106fu, 0x00000003u, 0x4001000000100ull},
  {0x0000107fu, 0x00000003u, 0x0040002300000ull},
  {0x0000107fu, 0x00000013u, 0x0004000800000ull},
  {0x0000107fu, 0x00001073u, 0x22010100a0100ull},
  {0x0000207fu, 0x00000003u, 0x4041002300101ull},
  {0x0000207fu, 0x00000063u, 0x0002000800418ull},
  {0x0000207fu, 0x00002013u, 0x4005000800100ull},
  {0x0000207fu, 0x00002073u, 0x62010100c0100ull},
  {0x0000306fu, 0x00001063u, 0x4000000000000ull},
  {0x0000306fu, 0x00002003u, 0x0000000000001ull},
  {0x0000307fu, 0x00002073u, 0x0000000000002ull},
  {0x0000307fu, 0x00003013u, 0x0000000000002ull},
  {0x0000307fu, 0x00003073u, 0x0000000000020ull},
  {0x0000405fu, 0x00000003u, 0x4000002300000ull},
  {0x0000407fu, 0x00000023u, 0x0080000001202ull},
  {0x0000407fu, 0x00004063u, 0x4002000800418ull},
  {0x0000507fu, 0x00004063u, 0x0000000000004ull},
  {0x0000507fu, 0x00005063u, 0x0000000000002ull},
  {0x0000507fu, 0x00005073u, 0x0000600000021ull},
  {0x0000605bu, 0x00002003u, 0x4000002300000ull},
  {0x0000605fu, 0x00002007u, 0x0800000000000ull},
  {0x0000607bu, 0x00002003u, 0x0041000000101ull},
  {0x0000607bu, 0x00002023u, 0x0080000001202ull},
  {0x0000607fu, 0x0000000fu, 0x6201400000000ull},
  {0x0000607fu, 0x00002007u, 0x0000000000080ull},
  {0x0000607fu, 0x00002013u, 0x0000000000008ull},
  {0x0000607fu, 0x00002027u, 0x0000900400000ull},
  {0x0000607fu, 0x00006013u, 0x0000000000006ull},
  {0x0000607fu, 0x00006063u, 0x0000000000001ull},
  {0x0000607fu, 0x00006073u, 0x0000600000022ull},
  {0x0000705fu, 0x00002007u, 0x1000000000000ull},
  {0x0000706fu, 0x00001063u, 0x0000000000018ull},
  {0x00007077u, 0x00000013u, 0x4005000800101ull},
  {0x0000707bu, 0x00000063u, 0x4000000000000ull},
  {0x0000707fu, 0x0000000fu, 0x008800200002aull},
  {0x0000707fu, 0x00000013u, 0x0000000000004ull},
  {0x0000707fu, 0x0000001bu, 0x000000000002aull},
  {0x0000707fu, 0x00000067u, 0x0001001000126ull},
  {0x0000707fu, 0x0000100fu, 0x0010000000000ull},
  {0x0000707fu, 0x00001063u, 0x0000000000001ull},
  {0x0000707fu, 0x00001073u, 0x0000000000006ull},
  {0x0000707fu, 0x00002073u, 0x000000000001dull},
  {0x0000707fu, 0x00004013u, 0x0000000000008ull},
  {0x04000073u, 0x00000043u, 0x4800000500180ull},
  {0x04000077u, 0x00000047u, 0x0000000000002ull},
  {0x0400007fu, 0x00000043u, 0x0000000000001ull},
  {0x0400007fu, 0x0000004bu, 0x0000000000020ull},
  {0x0400007fu, 0x0000004fu, 0x0000000000001ull},
  {0x06000073u, 0x00000043u, 0x1000000000000ull},
  {0x06000073u, 0x02000043u, 0x0000000000020ull},
  {0x06000077u, 0x00000047u, 0x000000000001cull},
  {0x0600007bu, 0x00000043u, 0x000000000001cull},
  {0x0600007fu, 0x0200004bu, 0x0000000000004ull},
  {0x1800607fu, 0x0000202fu, 0x62a0002308143ull},
  {0x3800607fu, 0x2000202fu, 0x0000000001000ull},
  {0x5800607fu, 0x4000202fu, 0x0000000002000ull},
  {0x7c00507fu, 0x20000053u, 0x4800a00500140ull},
  {0x7c00607fu, 0x20000053u, 0x4800a00500140ull},
  {0x7e00507fu, 0x20000053u, 0x1000000000000ull},
  {0x7e00507fu, 0x22000053u, 0x0000000000001ull},
  {0x7e00607fu, 0x20000053u, 0x1000000000000ull},
  {0x7e00607fu, 0x22000053u, 0x0000000000001ull},
  {0x7ff0007fu, 0x40100053u, 0x580120050014aull},
  {0x7ff0007fu, 0x42000053u, 0x480120050014bull},
  {0x9800607fu, 0x8000202fu, 0x0000000004000ull},
  {0xbc00707fu, 0x00005013u, 0x400500080010cull},
  {0xbe00705fu, 0x0000501bu, 0x4004000800130ull},
  {0xbe007077u, 0x00000033u, 0x4004000800100ull},
  {0xbe007077u, 0x00005033u, 0x4004000800110ull},
  {0xbe00707fu, 0x0000003bu, 0x000000000002cull},
  {0xbe00707fu, 0x0000501bu, 0x0001000000000ull},
  {0xbe00707fu, 0x00005033u, 0x0000000000006ull},
  {0xbe00707fu, 0x0000503bu, 0x0000000000001ull},
  {0xcdf0007fu, 0xc0000053u, 0x0001000000040ull},
  {0xdffffff1u, 0x10200071u, 0x200141008006aull},
  {0xdfffffffu, 0x10200073u, 0x4200000000000ull},
  {0xe400007fu, 0x00000053u, 0x4800a005001c0ull},
  {0xe600007fu, 0x00000053u, 0x1000000000000ull},
  {0xe800607fu, 0x0800202fu, 0x62a0002304143ull},
  {0xec00007fu, 0x00000053u, 0x0000020000010ull},
  {0xedc0007fu, 0xc0000053u, 0x480100000014cull},
  {0xedf0707fu, 0xe0000053u, 0x4800000000104ull},
  {0xee00007fu, 0x00000053u, 0x0000000000001ull},
  {0xee00007fu, 0x0a000053u, 0x0000000000002ull},
  {0xefc0007fu, 0xc0000053u, 0x1000000000000ull},
  {0xefc0007fu, 0xc2000053u, 0x0000000000001ull},
  {0xeff0707fu, 0xe0000053u, 0x1000000000000ull},
  {0xeff0707fu, 0xe2000053u, 0x0000000000001ull},
  {0xf400007fu, 0x00000053u, 0x0000020000010ull},
  {0xf400607fu, 0x20000053u, 0x4800a205001c0ull},
  {0xf600007fu, 0x02000053u, 0x0000000000008ull},
  {0xf600007fu, 0x10000053u, 0x0000000000001ull},
  {0xf600007fu, 0x12000053u, 0x0000000000004ull},
  {0xf600607fu, 0x20000053u, 0x1000000000000ull},
  {0xf600607fu, 0x22000053u, 0x0000000000001ull},
  {0xf800607fu, 0x1800202fu, 0x0000000003000ull},
  {0xf9f0007fu, 0x1000002fu, 0x2041002006001ull},
  {0xf9f0607fu, 0x1000202fu, 0x4200000300100ull},
  {0xfc00007fu, 0x00000033u, 0x4000000000100ull},
  {0xfc00007fu, 0x00000053u, 0x0000000000002ull},
  {0xfc00007fu, 0x08000053u, 0x0000000000008ull},
  {0xfc00007fu, 0x10000053u, 0x0000000000008ull},
  {0xfc00007fu, 0x18000053u, 0x0000040000024ull},
  {0xfc00207fu, 0x00002033u, 0x0000000000010ull},
  {0xfc00305fu, 0x00001013u, 0x4000000000100ull},
  {0xfc00307fu, 0x00001013u, 0x0005000800009ull},
  {0xfc00407fu, 0x00004033u, 0x0000000000010ull},
  {0xfc00507fu, 0x20000053u, 0x0000020000088ull},
  {0xfc00507fu, 0xa0000053u, 0x0000100000010ull},
  {0xfc00607fu, 0x20000053u, 0x0000000000008ull},
  {0xfc00607fu, 0x28000053u, 0x0000000000014ull},
  {0xfc00607fu, 0xa0000053u, 0x0000100000010ull},
  {0xfc007077u, 0x00000033u, 0x4000000000100ull},
  {0xfc007077u, 0x00005033u, 0x0000000000012ull},
  {0xfc00707fu, 0x0000003bu, 0x0000000000008ull},
  {0xfc00707fu, 0x00001013u, 0x0000000000002ull},
  {0xfc00707fu, 0x00002033u, 0x0000000000001ull},
  {0xfdc0007fu, 0xc0000053u, 0x0000300500002ull},
  {0xfdc0007fu, 0xd0000053u, 0x0000080000080ull},
  {0xfdf0007fu, 0x58000053u, 0x48012405001e0ull},
  {0xfdf0607fu, 0xe0000053u, 0x4800300500102ull},
  {0xfdf0707fu, 0xe0001053u, 0x0000000000010ull},
  {0xfdf0707fu, 0xf0000053u, 0x0000080000080ull},
  {0xfe00007fu, 0x00000033u, 0x0004000800000ull},
  {0xfe00007fu, 0x00000053u, 0x0000000000004ull},
  {0xfe00007fu, 0x02000033u, 0x0000000000030ull},
  {0xfe00007fu, 0x0a000053u, 0x0000000000001ull},
  {0xfe0003ffu, 0x12000073u, 0x2000000014000ull},
  {0xfe00107fu, 0x00001033u, 0x0000000000002ull},
  {0xfe00305fu, 0x0000101bu, 0x4004000800122ull},
  {0xfe003077u, 0x02000033u, 0x0000000000030ull},
  {0xfe00307fu, 0x00000033u, 0x0000000000001ull},
  {0xfe00307fu, 0x0000101bu, 0x0001000000000ull},
  {0xfe00307fu, 0x0000103bu, 0x0000000000001ull},
  {0xfe00307fu, 0x02003033u, 0x0000000000004ull},
  {0xfe004077u, 0x02004033u, 0x4000008000100ull},
  {0xfe00407fu, 0x02000033u, 0x0000004000004ull},
  {0xfe00407fu, 0x02004033u, 0x0000000000008ull},
  {0xfe005077u, 0x02004033u, 0x0000000000039ull},
  {0xfe00507fu, 0x00004033u, 0x0000000000004ull},
  {0xfe00507fu, 0x00005033u, 0x0000000000001ull},
  {0xfe00507fu, 0x0200403bu, 0x0000000000004ull},
  {0xfe006077u, 0x00000033u, 0x000000000000cull},
  {0xfe006077u, 0x02004033u, 0x0000000000028ull},
  {0xfe00607fu, 0x00000033u, 0x0000000000002ull},
  {0xfe00607fu, 0x02002033u, 0x0000000000002ull},
  {0xfe00607fu, 0x0200403bu, 0x0000000000004ull},
  {0xfe0063ffu, 0x12000073u, 0x000000000000aull},
  {0xfe00705fu, 0x0000101bu, 0x000000000000cull},
  {0xfe007077u, 0x02000033u, 0x0000004000000ull},
  {0xfe007077u, 0x02006033u, 0x0000000000002ull},
  {0xfe00707fu, 0x02001033u, 0x0000000000001ull},
  {0xfe00707fu, 0x0200703bu, 0x0000000000040ull},
  {0xfe00707fu, 0x40000033u, 0x0000000000010ull},
  {0xfe00707fu, 0x4000003bu, 0x0000000000001ull},
  {0xfe0073ffu, 0x12000073u, 0x0000002000061ull},
  {0xfe007fffu, 0x12000073u, 0x4200000300000ull},
  {0xffeffff1u, 0x00000071u, 0x200141008006aull},
  {0xffefffffu, 0x00000073u, 0x4300000000000ull},
  {0xfff0007fu, 0x40100053u, 0x0000020000080ull},
  {0xfff0007fu, 0x42000053u, 0x0000020000080ull},
  {0xfff0007fu, 0x58000053u, 0x1000000000007ull},
  {0xfff0007fu, 0x5a000053u, 0x0000000000008ull},
  {0xfff0607fu, 0xe0000053u, 0x1000000000000ull},
  {0xfff0607fu, 0xe2000053u, 0x0000000000001ull},
  {0xfffffff0u, 0x10500070u, 0x2001410080069ull},
  {0xfffffff0u, 0x7b200070u, 0x200141008006aull},
  {0xffffffffu, 0x10500073u, 0x4200000000000ull},
  {0xffffffffu, 0x7b200073u, 0x4200000000000ull},
};

LLMCPP_HELPER DecCtrlOut decode_inst_table(uint32_t inst) {
  uint64_t acc = 0ull;
  for (size_t i = 0; i < sizeof(kDecodePla) / sizeof(kDecodePla[0]); ++i) {
    if ((inst & kDecodePla[i].mask) == kDecodePla[i].match) {
      acc |= kDecodePla[i].bits;
    }
  }
  DecCtrlOut out{};
  out.uopc            = (uint8_t)(acc & 0x7Fu);
  out.dst_type        = (uint8_t)(((acc >> 7) & 1u) | ((((acc >> 8) & 1u) ^ 1u) << 1));
  out.imm_sel         = (uint8_t)((acc >> 9) & 7u);
  out.mem_cmd         = (uint8_t)((acc >> 12) & 0x1Fu);
  out.csr_cmd         = (uint8_t)((acc >> 17) & 7u);
  out.iq_type         = (uint8_t)((((acc >> 20) & 1u) ^ 1u) | (((acc >> 21) & 3u) << 1));
  out.fu_code         = (uint16_t)((acc >> 23) & 0x3FFu);
  out.rs1_type        = (uint8_t)((acc >> 33) & 3u);
  out.rs2_type        = (uint8_t)((acc >> 35) & 3u);
  out.is_br           = (uint8_t)((acc >> 37) & 1u);
  out.bypassable      = (uint8_t)((acc >> 38) & 1u);
  out.is_fence        = (uint8_t)((acc >> 39) & 1u);
  out.is_fencei       = (uint8_t)((acc >> 40) & 1u);
  out.is_amo          = (uint8_t)((acc >> 41) & 1u);
  out.uses_ldq        = (uint8_t)((acc >> 42) & 1u);
  out.uses_stq        = (uint8_t)((acc >> 43) & 1u);
  out.is_sys_pc2epc   = (uint8_t)((acc >> 44) & 1u);
  out.inst_unique     = (uint8_t)((acc >> 45) & 1u);
  out.frs3_en         = (uint8_t)((acc >> 46) & 1u);
  out.fp_val          = (uint8_t)((acc >> 47) & 1u);
  out.fp_single       = (uint8_t)((acc >> 48) & 1u);
  out.flush_on_commit = (uint8_t)((acc >> 49) & 1u);
  out.legal           = ((acc >> 50) & 1u) != 0u;
  return out;
}

// Partial DecodeUnit (decode.scala:456-617)
LLMCPP_HELPER void decode_uop_ph0(
    uint32_t inst, uint32_t debug_inst, uint8_t is_rvc, uint64_t debug_pc,
    uint8_t is_sfb, uint8_t ftq_idx, uint8_t edge_inst, uint8_t pc_lob, uint8_t taken,
    uint8_t xcpt_pf_if, uint8_t xcpt_ae_if, uint8_t bp_debug_if, uint8_t bp_xcpt_if,
    uint8_t debug_fsrc, uint8_t interrupt, uint64_t interrupt_cause,
    boom::MicroOp& uop, uint8_t& out_legal, uint8_t& out_fp_val,
    uint8_t& out_csr_en, uint8_t& out_csr_ren, uint8_t& out_sys_insn) {
  DecCtrlOut cs = decode_inst_table(inst);
  uint8_t lrs1_5b = (inst >> boom::RS1_LSB) & 0x1Fu;
  uint8_t lrs2_5b = (inst >> boom::RS2_LSB) & 0x1Fu;
  uint8_t lrd_5b  = (inst >> boom::RD_LSB) & 0x1Fu;

  bool csr_en = (cs.csr_cmd == kCSR_S) || (cs.csr_cmd == kCSR_C) || (cs.csr_cmd == kCSR_W);
  bool csr_ren = ((cs.csr_cmd == kCSR_S) || (cs.csr_cmd == kCSR_C)) && (lrs1_5b == 0);
  bool sys_insn = (cs.csr_cmd == kCSR_I);

  out_legal = cs.legal ? 1u : 0u;
  out_fp_val = cs.fp_val;
  out_csr_en = csr_en ? 1u : 0u;
  out_csr_ren = csr_ren ? 1u : 0u;
  out_sys_insn = sys_insn ? 1u : 0u;

  bool int_xcpt = interrupt && !is_sfb;
  uint64_t cause = int_xcpt    ? interrupt_cause :
                   bp_debug_if ? kCauseDebugTrigger :
                   bp_xcpt_if  ? kCauseBreakpoint :
                   xcpt_pf_if  ? kCauseFetchPageFault :
                   xcpt_ae_if  ? kCauseFetchAccess :
                                 kCauseIllegalInst;

  uop = boom::MicroOp{};
  uop.uopc = cs.uopc;
  uop.inst = inst;
  uop.debug_inst = debug_inst;
  uop.is_rvc = is_rvc;
  uop.debug_pc = debug_pc;
  uop.iq_type = cs.iq_type;
  uop.fu_code = cs.fu_code;
  uop.is_br = cs.is_br;
  uop.is_jalr = (cs.uopc == boom::uopJALR) ? 1u : 0u;
  uop.is_jal = (cs.uopc == boom::uopJAL) ? 1u : 0u;
  uop.is_sfb = is_sfb;
  uop.ftq_idx = ftq_idx;
  uop.edge_inst = edge_inst;
  uop.pc_lob = pc_lob;
  uop.taken = taken;
  uint32_t di24_20 = (cs.imm_sel == boom::IS_B || cs.imm_sel == boom::IS_S) ? lrd_5b : lrs2_5b;
  uop.imm_packed = (((inst >> 25) & 0x7Fu) << 13) | (di24_20 << 8) | ((inst >> 12) & 0xFFu);
  uop.exc_cause = cause;
  uop.bypassable = cs.bypassable;
  uop.mem_cmd = cs.mem_cmd;
  uop.mem_size = (cs.mem_cmd == kM_SFENCE || cs.mem_cmd == kM_FLUSH_ALL)
                   ? (((lrs2_5b != 0) ? 2u : 0u) | ((lrs1_5b != 0) ? 1u : 0u))
                   : ((inst >> 12) & 3u);
  uop.mem_signed = !chisel::bit(inst, 14) ? 1u : 0u;
  uop.uses_ldq = cs.uses_ldq;
  uop.uses_stq = cs.uses_stq;
  uop.is_amo = cs.is_amo;
  uop.is_fence = cs.is_fence;
  uop.is_fencei = cs.is_fencei;
  uop.is_sys_pc2epc = cs.is_sys_pc2epc;
  uop.is_unique = cs.inst_unique;
  uop.flush_on_commit = cs.flush_on_commit;
  uop.ldst = lrd_5b;
  uop.lrs1 = lrs1_5b;
  uop.lrs2 = lrs2_5b;
  uop.lrs3 = (inst >> boom::RS3_LSB) & 0x1Fu;
  uop.ldst_val = (cs.dst_type != boom::RT_X && !(lrd_5b == 0 && cs.dst_type == boom::RT_FIX)) ? 1u : 0u;
  uop.dst_rtype = cs.dst_type;
  uop.lrs1_rtype = cs.rs1_type;
  uop.lrs2_rtype = cs.rs2_type;
  uop.frs3_en = cs.frs3_en;
  uop.fp_val = cs.fp_val;
  uop.fp_single = cs.fp_single;
  uop.xcpt_pf_if = xcpt_pf_if;
  uop.xcpt_ae_if = xcpt_ae_if;
  uop.bp_debug_if = bp_debug_if;
  uop.bp_xcpt_if = bp_xcpt_if;
  uop.debug_fsrc = debug_fsrc;
}

// --- RegisterReadDecode (func-unit-decode.scala:65-355) ---
struct RrdCtrl {
  uint8_t br_type, op1_sel, op2_sel, imm_sel, op_fcn, fcn_dw, csr_cmd;
};

LLMCPP_HELPER RrdCtrl rrd_decode_ctrl(uint8_t uopc, bool has_jmp, bool has_mem, bool has_muld, bool has_csr) {
  uint8_t sub_imm = has_csr ? 0u : boom::IS_B;
  uint8_t br_op2  = has_csr ? boom::OP2_ZERO : 0u;
  // AluRRdDecode (always included across all 3 slots)
  switch (uopc) {
    case boom::uopLUI:   return {boom::BR_N,   boom::OP1_ZERO, boom::OP2_IMM,  boom::IS_U, kFN_ADD,  kDW_XPR, kCSR_N};
    case boom::uopADDI:  return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_IMM,  boom::IS_I, kFN_ADD,  kDW_XPR, kCSR_N};
    case boom::uopANDI:  return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_IMM,  boom::IS_I, kFN_AND,  kDW_XPR, kCSR_N};
    case boom::uopORI:   return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_IMM,  boom::IS_I, kFN_OR,   kDW_XPR, kCSR_N};
    case boom::uopXORI:  return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_IMM,  boom::IS_I, kFN_XOR,  kDW_XPR, kCSR_N};
    case boom::uopSLTI:  return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_IMM,  boom::IS_I, kFN_SLT,  kDW_XPR, kCSR_N};
    case boom::uopSLTIU: return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_IMM,  boom::IS_I, kFN_SLTU, kDW_XPR, kCSR_N};
    case boom::uopSLLI:  return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_IMM,  boom::IS_I, kFN_SL,   kDW_XPR, kCSR_N};
    case boom::uopSRAI:  return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_IMM,  boom::IS_I, kFN_SRA,  kDW_XPR, kCSR_N};
    case boom::uopSRLI:  return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_IMM,  boom::IS_I, kFN_SR,   kDW_XPR, kCSR_N};
    case boom::uopADDIW: return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_IMM,  boom::IS_I, kFN_ADD,  kDW_32,  kCSR_N};
    case boom::uopSLLIW: return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_IMM,  boom::IS_I, kFN_SL,   kDW_32,  kCSR_N};
    case boom::uopSRAIW: return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_IMM,  boom::IS_I, kFN_SRA,  kDW_32,  kCSR_N};
    case boom::uopSRLIW: return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_IMM,  boom::IS_I, kFN_SR,   kDW_32,  kCSR_N};
    case boom::uopADD:   return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_RS2,  0,       kFN_ADD,  kDW_XPR, kCSR_N};
    case boom::uopSLL:   return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_RS2,  0,       kFN_SL,   kDW_XPR, kCSR_N};
    case boom::uopSUB:   return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_RS2,  sub_imm, kFN_SUB,  kDW_XPR, kCSR_N};
    case boom::uopSLT:   return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_RS2,  sub_imm, kFN_SLT,  kDW_XPR, kCSR_N};
    case boom::uopSLTU:  return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_RS2,  sub_imm, kFN_SLTU, kDW_XPR, kCSR_N};
    case boom::uopAND:   return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_RS2,  sub_imm, kFN_AND,  kDW_XPR, kCSR_N};
    case boom::uopOR:    return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_RS2,  sub_imm, kFN_OR,   kDW_XPR, kCSR_N};
    case boom::uopXOR:   return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_RS2,  sub_imm, kFN_XOR,  kDW_XPR, kCSR_N};
    case boom::uopSRA:   return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_RS2,  sub_imm, kFN_SRA,  kDW_XPR, kCSR_N};
    case boom::uopSRL:   return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_RS2,  sub_imm, kFN_SR,   kDW_XPR, kCSR_N};
    case boom::uopADDW:  return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_RS2,  0,       kFN_ADD,  kDW_32,  kCSR_N};
    case boom::uopSUBW:  return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_RS2,  0,       kFN_SUB,  kDW_32,  kCSR_N};
    case boom::uopSLLW:  return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_RS2,  0,       kFN_SL,   kDW_32,  kCSR_N};
    case boom::uopSRAW:  return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_RS2,  0,       kFN_SRA,  kDW_32,  kCSR_N};
    case boom::uopSRLW:  return {boom::BR_N,   boom::OP1_RS1,  boom::OP2_RS2,  0,       kFN_SR,   kDW_32,  kCSR_N};
    case boom::uopBEQ:   return {boom::BR_EQ,  0,              br_op2,         boom::IS_B, kFN_SUB,  kDW_XPR, kCSR_N};
    case boom::uopBNE:   return {boom::BR_NE,  0,              br_op2,         boom::IS_B, kFN_SUB,  kDW_XPR, kCSR_N};
    case boom::uopBGE:   return {boom::BR_GE,  0,              br_op2,         boom::IS_B, kFN_SLT,  kDW_XPR, kCSR_N};
    case boom::uopBGEU:  return {boom::BR_GEU, 0,              br_op2,         boom::IS_B, kFN_SLTU, kDW_XPR, kCSR_N};
    case boom::uopBLT:   return {boom::BR_LT,  0,              br_op2,         boom::IS_B, kFN_SLT,  kDW_XPR, kCSR_N};
    case boom::uopBLTU:  return {boom::BR_LTU, 0,              br_op2,         boom::IS_B, kFN_SLTU, kDW_XPR, kCSR_N};
    case boom::uopFENCE: return {boom::BR_N,   0,              0,              0,          kFN_ADD,  kDW_XPR, kCSR_N};
    default: break;
  }
  if (has_jmp) {
    // slot 1: JmpRRdDecode + IfmvRRdDecode (alu_exe_unit has ifpu)
    switch (uopc) {
      case boom::uopJAL:      return {boom::BR_J,  boom::OP1_PC, boom::OP2_NEXT, boom::IS_J, kFN_ADD, kDW_XPR, kCSR_N};
      case boom::uopJALR:     return {boom::BR_JR, boom::OP1_PC, boom::OP2_NEXT, boom::IS_I, kFN_ADD, kDW_XPR, kCSR_N};
      case boom::uopAUIPC:    return {boom::BR_N,  boom::OP1_PC, boom::OP2_IMM,  boom::IS_U, kFN_ADD, kDW_XPR, kCSR_N};
      case boom::uopFMV_W_X:  return {boom::BR_N,  0,            0,              0,          0x1Fu,   kDW_XPR, kCSR_N};
      case boom::uopFMV_D_X:  return {boom::BR_N,  0,            0,              0,          0x1Fu,   kDW_XPR, kCSR_N};
      case boom::uopFCVT_S_X: return {boom::BR_N,  0,            0,              0,          0x1Fu,   kDW_XPR, kCSR_N};
      case boom::uopFCVT_D_X: return {boom::BR_N,  0,            0,              0,          0x1Fu,   kDW_XPR, kCSR_N};
      default: break;
    }
  }
  if (has_mem) {
    switch (uopc) {
      case boom::uopLD:     return {boom::BR_N, boom::OP1_RS1, boom::OP2_IMM,  boom::IS_I, kFN_ADD, kDW_XPR, kCSR_N};
      case boom::uopSTA:    return {boom::BR_N, boom::OP1_RS1, boom::OP2_IMM,  boom::IS_S, kFN_ADD, kDW_XPR, kCSR_N};
      case boom::uopSTD:    return {boom::BR_N, boom::OP1_RS1, boom::OP2_RS2,  boom::IS_S, 0x1Fu,   kDW_XPR, kCSR_N};
      case boom::uopSFENCE: return {boom::BR_N, boom::OP1_RS1, boom::OP2_RS2,  0,          0x1Fu,   kDW_XPR, kCSR_N};
      case boom::uopAMO_AG: return {boom::BR_N, boom::OP1_RS1, boom::OP2_ZERO, 0,          kFN_ADD, kDW_XPR, kCSR_N};
      default: break;
    }
  }
  if (has_muld) {
    switch (uopc) {
      case boom::uopMUL:    return {boom::BR_N, boom::OP1_RS1, boom::OP2_RS2, 0, kFN_MUL,    kDW_XPR, kCSR_N};
      case boom::uopMULH:   return {boom::BR_N, boom::OP1_RS1, boom::OP2_RS2, 0, kFN_MULH,   kDW_XPR, kCSR_N};
      case boom::uopMULHU:  return {boom::BR_N, boom::OP1_RS1, boom::OP2_RS2, 0, kFN_MULHU,  kDW_XPR, kCSR_N};
      case boom::uopMULHSU: return {boom::BR_N, boom::OP1_RS1, boom::OP2_RS2, 0, kFN_MULHSU, kDW_XPR, kCSR_N};
      case boom::uopMULW:   return {boom::BR_N, boom::OP1_RS1, boom::OP2_RS2, 0, kFN_MUL,    kDW_32,  kCSR_N};
      case boom::uopDIV:    return {boom::BR_N, boom::OP1_RS1, boom::OP2_RS2, 0, kFN_DIV,    kDW_XPR, kCSR_N};
      case boom::uopDIVU:   return {boom::BR_N, boom::OP1_RS1, boom::OP2_RS2, 0, kFN_DIVU,   kDW_XPR, kCSR_N};
      case boom::uopREM:    return {boom::BR_N, boom::OP1_RS1, boom::OP2_RS2, 0, kFN_REM,    kDW_XPR, kCSR_N};
      case boom::uopREMU:   return {boom::BR_N, boom::OP1_RS1, boom::OP2_RS2, 0, kFN_REMU,   kDW_XPR, kCSR_N};
      case boom::uopDIVW:   return {boom::BR_N, boom::OP1_RS1, boom::OP2_RS2, 0, kFN_DIV,    kDW_32,  kCSR_N};
      case boom::uopDIVUW:  return {boom::BR_N, boom::OP1_RS1, boom::OP2_RS2, 0, kFN_DIVU,   kDW_32,  kCSR_N};
      case boom::uopREMW:   return {boom::BR_N, boom::OP1_RS1, boom::OP2_RS2, 0, kFN_REM,    kDW_32,  kCSR_N};
      case boom::uopREMUW:  return {boom::BR_N, boom::OP1_RS1, boom::OP2_RS2, 0, kFN_REMU,   kDW_32,  kCSR_N};
      default: break;
    }
  }
  if (has_csr) {
    switch (uopc) {
      case boom::uopCSRRW:  return {boom::BR_N, boom::OP1_RS1,  boom::OP2_ZERO, boom::IS_I, kFN_ADD, kDW_XPR, kCSR_W};
      case boom::uopCSRRS:  return {boom::BR_N, boom::OP1_RS1,  boom::OP2_ZERO, boom::IS_I, kFN_ADD, kDW_XPR, kCSR_S};
      case boom::uopCSRRC:  return {boom::BR_N, boom::OP1_RS1,  boom::OP2_ZERO, boom::IS_I, kFN_ADD, kDW_XPR, kCSR_C};
      case boom::uopCSRRWI: return {boom::BR_N, boom::OP1_ZERO, boom::OP2_IMMC, boom::IS_I, kFN_ADD, kDW_XPR, kCSR_W};
      case boom::uopCSRRSI: return {boom::BR_N, boom::OP1_ZERO, boom::OP2_IMMC, boom::IS_I, kFN_ADD, kDW_XPR, kCSR_S};
      case boom::uopCSRRCI: return {boom::BR_N, boom::OP1_ZERO, boom::OP2_IMMC, boom::IS_I, kFN_ADD, kDW_XPR, kCSR_C};
      case boom::uopWFI:    return {boom::BR_N, boom::OP1_ZERO, boom::OP2_IMMC, boom::IS_I, kFN_ADD, kDW_XPR, kCSR_I};
      case boom::uopERET:   return {boom::BR_N, boom::OP1_ZERO, boom::OP2_IMMC, boom::IS_I, kFN_ADD, kDW_XPR, kCSR_I};
      default: break;
    }
  }
  // Don't-care minimization of DecodeLogic outputs for unmapped uopc per decoder instance:
  if (uopc == boom::uopCSRRW || uopc == boom::uopCSRRS) {
    return {boom::BR_N, 0, 0, boom::IS_B, kFN_ADD, kDW_XPR, kCSR_N};
  }
  if (uopc >= 32u && uopc <= 35u && !has_csr) {
    uint8_t op1 = has_jmp ? boom::OP1_PC : 0u;
    uint8_t op2 = (has_jmp && (uopc == 33u || uopc == 35u)) ? 1u : 0u;
    return {boom::BR_N, op1, op2, 0, kFN_ADD, kDW_XPR, kCSR_N};
  }
  if (uopc == boom::uopJ) {
    uint8_t op1 = has_jmp ? boom::OP1_PC : 0u;
    uint8_t op2 = has_jmp ? boom::OP2_ZERO : 0u;
    uint8_t imm = has_jmp ? boom::IS_J : 0u;
    return {boom::BR_N, op1, op2, imm, kFN_ADD, kDW_XPR, kCSR_N};
  }
  if (uopc >= 37u && uopc <= 40u) {
    return {boom::BR_N, 0, 0, 0, kFN_ADD, kDW_XPR, kCSR_N};
  }
  if (uopc >= 52u && uopc <= 63u) {
    return {boom::BR_N, 0, 0, 0, kFN_ADD, kDW_XPR, kCSR_N};
  }
  if (uopc >= 64u && uopc <= 95u) {
    uint8_t op2 = has_mem ? boom::OP2_ZERO : 0u;
    return {boom::BR_N, 0, op2, 0, kFN_ADD, kDW_XPR, kCSR_N};
  }
  if (uopc >= 96u) {
    uint8_t op1 = has_csr ? boom::OP1_ZERO : 0u;
    uint8_t op2 = has_csr ? boom::OP2_IMMC : 0u;
    return {boom::BR_N, op1, op2, 0, kFN_ADD, kDW_XPR, kCSR_N};
  }
  // uopc in {0, 1 (!has_mem), 2..3 (!has_mem), 41}:
  return {boom::BR_N, 0, 1, 0, kFN_ADD, kDW_XPR, kCSR_N};
}

LLMCPP_HELPER boom::MicroOp rrd_decode_uop(
    const boom::MicroOp& iss_uop, bool has_jmp, bool has_mem, bool has_muld, bool has_csr) {
  boom::MicroOp u = iss_uop;
  RrdCtrl cs = rrd_decode_ctrl(iss_uop.uopc, has_jmp, has_mem, has_muld, has_csr);
  u.ctrl_br_type = cs.br_type;
  u.ctrl_op1_sel = cs.op1_sel;
  u.ctrl_op2_sel = cs.op2_sel;
  u.ctrl_imm_sel = cs.imm_sel;
  u.ctrl_op_fcn  = cs.op_fcn;
  u.ctrl_fcn_dw  = cs.fcn_dw;
  u.ctrl_is_load = (iss_uop.uopc == boom::uopLD) ? 1u : 0u;
  u.ctrl_is_sta  = (iss_uop.uopc == boom::uopSTA || iss_uop.uopc == boom::uopAMO_AG) ? 1u : 0u;
  u.ctrl_is_std  = (iss_uop.uopc == boom::uopSTD || (u.ctrl_is_sta && iss_uop.lrs2_rtype == boom::RT_FIX)) ? 1u : 0u;
  if (iss_uop.uopc == boom::uopAMO_AG || (iss_uop.uopc == boom::uopLD && iss_uop.mem_cmd == kM_XLR)) {
    u.imm_packed = 0u;
  }
  bool csr_ren = (cs.csr_cmd == kCSR_S || cs.csr_cmd == kCSR_C) && (iss_uop.prs1 == 0u);
  u.ctrl_csr_cmd = has_csr ? (csr_ren ? kCSR_R : cs.csr_cmd) : 0u;
  return u;
}

// BranchMaskGenerationLogic helper: lowest clear bit in mask; returns 0 if all 1s
LLMCPP_HELPER uint8_t brmask_alloc_tag(boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> mask) {
  auto inv = (~mask) & chisel::low_mask(boom_cfg::kMaxBrCount);
  return inv ? (uint8_t)chisel::PriorityEncoder<boom_cfg::kMaxBrCount>(inv) : 0u;
}
LLMCPP_HELPER boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> brmask_alloc_onehot(
    boom_cfg::uint_for_t<boom_cfg::kMaxBrCount> mask) {
  auto inv = (~mask) & chisel::low_mask(boom_cfg::kMaxBrCount);
  return inv ? (boom_cfg::uint_for_t<boom_cfg::kMaxBrCount>)chisel::PriorityEncoderOH<boom_cfg::kMaxBrCount>(inv) : 0u;
}

// Store Out_0 fields of dis_uops[1] uniformly across FpPipeline / int_issue_unit / mem_issue_unit
template <class Fn>
LLMCPP_HELPER void set_dis1_ph0_uop_fields(Fn&& setter, const boom::MicroOp& v) {
  setter(v);
}

template <class Out>
LLMCPP_HELPER void store_dis1_ph0_fields(Out& out, const boom::MicroOp& v) {
  // FpPipeline__io_dis_uops_1_bits (Out_0 subset: 55 fields)
  out.FpPipeline__io_dis_uops_1_bits_bp_debug_if = v.bp_debug_if;
  out.FpPipeline__io_dis_uops_1_bits_bp_xcpt_if = v.bp_xcpt_if;
  out.FpPipeline__io_dis_uops_1_bits_br_mask = v.br_mask;
  out.FpPipeline__io_dis_uops_1_bits_br_tag = v.br_tag;
  out.FpPipeline__io_dis_uops_1_bits_bypassable = v.bypassable;
  out.FpPipeline__io_dis_uops_1_bits_csr_addr = v.csr_addr;
  out.FpPipeline__io_dis_uops_1_bits_debug_fsrc = v.debug_fsrc;
  out.FpPipeline__io_dis_uops_1_bits_debug_inst = v.debug_inst;
  out.FpPipeline__io_dis_uops_1_bits_debug_pc = v.debug_pc;
  out.FpPipeline__io_dis_uops_1_bits_debug_tsrc = v.debug_tsrc;
  out.FpPipeline__io_dis_uops_1_bits_dst_rtype = v.dst_rtype;
  out.FpPipeline__io_dis_uops_1_bits_edge_inst = v.edge_inst;
  out.FpPipeline__io_dis_uops_1_bits_exc_cause = v.exc_cause;
  out.FpPipeline__io_dis_uops_1_bits_exception = v.exception;
  out.FpPipeline__io_dis_uops_1_bits_flush_on_commit = v.flush_on_commit;
  out.FpPipeline__io_dis_uops_1_bits_fp_single = v.fp_single;
  out.FpPipeline__io_dis_uops_1_bits_fp_val = v.fp_val;
  out.FpPipeline__io_dis_uops_1_bits_frs3_en = v.frs3_en;
  out.FpPipeline__io_dis_uops_1_bits_ftq_idx = v.ftq_idx;
  out.FpPipeline__io_dis_uops_1_bits_fu_code = v.fu_code;
  out.FpPipeline__io_dis_uops_1_bits_imm_packed = v.imm_packed;
  out.FpPipeline__io_dis_uops_1_bits_inst = v.inst;
  out.FpPipeline__io_dis_uops_1_bits_iq_type = v.iq_type;
  out.FpPipeline__io_dis_uops_1_bits_is_amo = v.is_amo;
  out.FpPipeline__io_dis_uops_1_bits_is_br = v.is_br;
  out.FpPipeline__io_dis_uops_1_bits_is_fence = v.is_fence;
  out.FpPipeline__io_dis_uops_1_bits_is_fencei = v.is_fencei;
  out.FpPipeline__io_dis_uops_1_bits_is_jal = v.is_jal;
  out.FpPipeline__io_dis_uops_1_bits_is_jalr = v.is_jalr;
  out.FpPipeline__io_dis_uops_1_bits_is_rvc = v.is_rvc;
  out.FpPipeline__io_dis_uops_1_bits_is_sfb = v.is_sfb;
  out.FpPipeline__io_dis_uops_1_bits_is_sys_pc2epc = v.is_sys_pc2epc;
  out.FpPipeline__io_dis_uops_1_bits_is_unique = v.is_unique;
  out.FpPipeline__io_dis_uops_1_bits_ldst = v.ldst;
  out.FpPipeline__io_dis_uops_1_bits_ldst_is_rs1 = v.ldst_is_rs1;
  out.FpPipeline__io_dis_uops_1_bits_ldst_val = v.ldst_val;
  out.FpPipeline__io_dis_uops_1_bits_lrs1 = v.lrs1;
  out.FpPipeline__io_dis_uops_1_bits_lrs1_rtype = v.lrs1_rtype;
  out.FpPipeline__io_dis_uops_1_bits_lrs2 = v.lrs2;
  out.FpPipeline__io_dis_uops_1_bits_lrs2_rtype = v.lrs2_rtype;
  out.FpPipeline__io_dis_uops_1_bits_lrs3 = v.lrs3;
  out.FpPipeline__io_dis_uops_1_bits_mem_cmd = v.mem_cmd;
  out.FpPipeline__io_dis_uops_1_bits_mem_signed = v.mem_signed;
  out.FpPipeline__io_dis_uops_1_bits_mem_size = v.mem_size;
  out.FpPipeline__io_dis_uops_1_bits_pc_lob = v.pc_lob;
  out.FpPipeline__io_dis_uops_1_bits_pdst = v.pdst;
  out.FpPipeline__io_dis_uops_1_bits_rob_idx = v.rob_idx;
  out.FpPipeline__io_dis_uops_1_bits_rxq_idx = v.rxq_idx;
  out.FpPipeline__io_dis_uops_1_bits_taken = v.taken;
  out.FpPipeline__io_dis_uops_1_bits_uopc = v.uopc;
  out.FpPipeline__io_dis_uops_1_bits_uses_ldq = v.uses_ldq;
  out.FpPipeline__io_dis_uops_1_bits_uses_stq = v.uses_stq;
  out.FpPipeline__io_dis_uops_1_bits_xcpt_ae_if = v.xcpt_ae_if;
  out.FpPipeline__io_dis_uops_1_bits_xcpt_ma_if = v.xcpt_ma_if;
  out.FpPipeline__io_dis_uops_1_bits_xcpt_pf_if = v.xcpt_pf_if;

  // int_issue_unit__io_dis_uops_1_bits (Out_0 subset: 55 fields)
  out.int_issue_unit__io_dis_uops_1_bits_bp_debug_if = v.bp_debug_if;
  out.int_issue_unit__io_dis_uops_1_bits_bp_xcpt_if = v.bp_xcpt_if;
  out.int_issue_unit__io_dis_uops_1_bits_br_mask = v.br_mask;
  out.int_issue_unit__io_dis_uops_1_bits_br_tag = v.br_tag;
  out.int_issue_unit__io_dis_uops_1_bits_bypassable = v.bypassable;
  out.int_issue_unit__io_dis_uops_1_bits_csr_addr = v.csr_addr;
  out.int_issue_unit__io_dis_uops_1_bits_debug_fsrc = v.debug_fsrc;
  out.int_issue_unit__io_dis_uops_1_bits_debug_inst = v.debug_inst;
  out.int_issue_unit__io_dis_uops_1_bits_debug_pc = v.debug_pc;
  out.int_issue_unit__io_dis_uops_1_bits_debug_tsrc = v.debug_tsrc;
  out.int_issue_unit__io_dis_uops_1_bits_dst_rtype = v.dst_rtype;
  out.int_issue_unit__io_dis_uops_1_bits_edge_inst = v.edge_inst;
  out.int_issue_unit__io_dis_uops_1_bits_exc_cause = v.exc_cause;
  out.int_issue_unit__io_dis_uops_1_bits_exception = v.exception;
  out.int_issue_unit__io_dis_uops_1_bits_flush_on_commit = v.flush_on_commit;
  out.int_issue_unit__io_dis_uops_1_bits_fp_single = v.fp_single;
  out.int_issue_unit__io_dis_uops_1_bits_fp_val = v.fp_val;
  out.int_issue_unit__io_dis_uops_1_bits_frs3_en = v.frs3_en;
  out.int_issue_unit__io_dis_uops_1_bits_ftq_idx = v.ftq_idx;
  out.int_issue_unit__io_dis_uops_1_bits_fu_code = v.fu_code;
  out.int_issue_unit__io_dis_uops_1_bits_imm_packed = v.imm_packed;
  out.int_issue_unit__io_dis_uops_1_bits_inst = v.inst;
  out.int_issue_unit__io_dis_uops_1_bits_iq_type = v.iq_type;
  out.int_issue_unit__io_dis_uops_1_bits_is_amo = v.is_amo;
  out.int_issue_unit__io_dis_uops_1_bits_is_br = v.is_br;
  out.int_issue_unit__io_dis_uops_1_bits_is_fence = v.is_fence;
  out.int_issue_unit__io_dis_uops_1_bits_is_fencei = v.is_fencei;
  out.int_issue_unit__io_dis_uops_1_bits_is_jal = v.is_jal;
  out.int_issue_unit__io_dis_uops_1_bits_is_jalr = v.is_jalr;
  out.int_issue_unit__io_dis_uops_1_bits_is_rvc = v.is_rvc;
  out.int_issue_unit__io_dis_uops_1_bits_is_sfb = v.is_sfb;
  out.int_issue_unit__io_dis_uops_1_bits_is_sys_pc2epc = v.is_sys_pc2epc;
  out.int_issue_unit__io_dis_uops_1_bits_is_unique = v.is_unique;
  out.int_issue_unit__io_dis_uops_1_bits_ldst = v.ldst;
  out.int_issue_unit__io_dis_uops_1_bits_ldst_is_rs1 = v.ldst_is_rs1;
  out.int_issue_unit__io_dis_uops_1_bits_ldst_val = v.ldst_val;
  out.int_issue_unit__io_dis_uops_1_bits_lrs1 = v.lrs1;
  out.int_issue_unit__io_dis_uops_1_bits_lrs1_rtype = v.lrs1_rtype;
  out.int_issue_unit__io_dis_uops_1_bits_lrs2 = v.lrs2;
  out.int_issue_unit__io_dis_uops_1_bits_lrs2_rtype = v.lrs2_rtype;
  out.int_issue_unit__io_dis_uops_1_bits_lrs3 = v.lrs3;
  out.int_issue_unit__io_dis_uops_1_bits_mem_cmd = v.mem_cmd;
  out.int_issue_unit__io_dis_uops_1_bits_mem_signed = v.mem_signed;
  out.int_issue_unit__io_dis_uops_1_bits_mem_size = v.mem_size;
  out.int_issue_unit__io_dis_uops_1_bits_pc_lob = v.pc_lob;
  out.int_issue_unit__io_dis_uops_1_bits_pdst = v.pdst;
  out.int_issue_unit__io_dis_uops_1_bits_rob_idx = v.rob_idx;
  out.int_issue_unit__io_dis_uops_1_bits_rxq_idx = v.rxq_idx;
  out.int_issue_unit__io_dis_uops_1_bits_taken = v.taken;
  out.int_issue_unit__io_dis_uops_1_bits_uopc = v.uopc;
  out.int_issue_unit__io_dis_uops_1_bits_uses_ldq = v.uses_ldq;
  out.int_issue_unit__io_dis_uops_1_bits_uses_stq = v.uses_stq;
  out.int_issue_unit__io_dis_uops_1_bits_xcpt_ae_if = v.xcpt_ae_if;
  out.int_issue_unit__io_dis_uops_1_bits_xcpt_ma_if = v.xcpt_ma_if;
  out.int_issue_unit__io_dis_uops_1_bits_xcpt_pf_if = v.xcpt_pf_if;

  // mem_issue_unit__io_dis_uops_1_bits (Out_0 subset: 55 fields)
  out.mem_issue_unit__io_dis_uops_1_bits_bp_debug_if = v.bp_debug_if;
  out.mem_issue_unit__io_dis_uops_1_bits_bp_xcpt_if = v.bp_xcpt_if;
  out.mem_issue_unit__io_dis_uops_1_bits_br_mask = v.br_mask;
  out.mem_issue_unit__io_dis_uops_1_bits_br_tag = v.br_tag;
  out.mem_issue_unit__io_dis_uops_1_bits_bypassable = v.bypassable;
  out.mem_issue_unit__io_dis_uops_1_bits_csr_addr = v.csr_addr;
  out.mem_issue_unit__io_dis_uops_1_bits_debug_fsrc = v.debug_fsrc;
  out.mem_issue_unit__io_dis_uops_1_bits_debug_inst = v.debug_inst;
  out.mem_issue_unit__io_dis_uops_1_bits_debug_pc = v.debug_pc;
  out.mem_issue_unit__io_dis_uops_1_bits_debug_tsrc = v.debug_tsrc;
  out.mem_issue_unit__io_dis_uops_1_bits_dst_rtype = v.dst_rtype;
  out.mem_issue_unit__io_dis_uops_1_bits_edge_inst = v.edge_inst;
  out.mem_issue_unit__io_dis_uops_1_bits_exc_cause = v.exc_cause;
  out.mem_issue_unit__io_dis_uops_1_bits_exception = v.exception;
  out.mem_issue_unit__io_dis_uops_1_bits_flush_on_commit = v.flush_on_commit;
  out.mem_issue_unit__io_dis_uops_1_bits_fp_single = v.fp_single;
  out.mem_issue_unit__io_dis_uops_1_bits_fp_val = v.fp_val;
  out.mem_issue_unit__io_dis_uops_1_bits_frs3_en = v.frs3_en;
  out.mem_issue_unit__io_dis_uops_1_bits_ftq_idx = v.ftq_idx;
  out.mem_issue_unit__io_dis_uops_1_bits_fu_code = v.fu_code;
  out.mem_issue_unit__io_dis_uops_1_bits_imm_packed = v.imm_packed;
  out.mem_issue_unit__io_dis_uops_1_bits_inst = v.inst;
  out.mem_issue_unit__io_dis_uops_1_bits_iq_type = v.iq_type;
  out.mem_issue_unit__io_dis_uops_1_bits_is_amo = v.is_amo;
  out.mem_issue_unit__io_dis_uops_1_bits_is_br = v.is_br;
  out.mem_issue_unit__io_dis_uops_1_bits_is_fence = v.is_fence;
  out.mem_issue_unit__io_dis_uops_1_bits_is_fencei = v.is_fencei;
  out.mem_issue_unit__io_dis_uops_1_bits_is_jal = v.is_jal;
  out.mem_issue_unit__io_dis_uops_1_bits_is_jalr = v.is_jalr;
  out.mem_issue_unit__io_dis_uops_1_bits_is_rvc = v.is_rvc;
  out.mem_issue_unit__io_dis_uops_1_bits_is_sfb = v.is_sfb;
  out.mem_issue_unit__io_dis_uops_1_bits_is_sys_pc2epc = v.is_sys_pc2epc;
  out.mem_issue_unit__io_dis_uops_1_bits_is_unique = v.is_unique;
  out.mem_issue_unit__io_dis_uops_1_bits_ldst = v.ldst;
  out.mem_issue_unit__io_dis_uops_1_bits_ldst_is_rs1 = v.ldst_is_rs1;
  out.mem_issue_unit__io_dis_uops_1_bits_ldst_val = v.ldst_val;
  out.mem_issue_unit__io_dis_uops_1_bits_lrs1 = v.lrs1;
  out.mem_issue_unit__io_dis_uops_1_bits_lrs1_rtype = v.lrs1_rtype;
  out.mem_issue_unit__io_dis_uops_1_bits_lrs2 = v.lrs2;
  out.mem_issue_unit__io_dis_uops_1_bits_lrs2_rtype = v.lrs2_rtype;
  out.mem_issue_unit__io_dis_uops_1_bits_lrs3 = v.lrs3;
  out.mem_issue_unit__io_dis_uops_1_bits_mem_cmd = v.mem_cmd;
  out.mem_issue_unit__io_dis_uops_1_bits_mem_signed = v.mem_signed;
  out.mem_issue_unit__io_dis_uops_1_bits_mem_size = v.mem_size;
  out.mem_issue_unit__io_dis_uops_1_bits_pc_lob = v.pc_lob;
  out.mem_issue_unit__io_dis_uops_1_bits_pdst = v.pdst;
  out.mem_issue_unit__io_dis_uops_1_bits_rob_idx = v.rob_idx;
  out.mem_issue_unit__io_dis_uops_1_bits_rxq_idx = v.rxq_idx;
  out.mem_issue_unit__io_dis_uops_1_bits_taken = v.taken;
  out.mem_issue_unit__io_dis_uops_1_bits_uopc = v.uopc;
  out.mem_issue_unit__io_dis_uops_1_bits_uses_ldq = v.uses_ldq;
  out.mem_issue_unit__io_dis_uops_1_bits_uses_stq = v.uses_stq;
  out.mem_issue_unit__io_dis_uops_1_bits_xcpt_ae_if = v.xcpt_ae_if;
  out.mem_issue_unit__io_dis_uops_1_bits_xcpt_ma_if = v.xcpt_ma_if;
  out.mem_issue_unit__io_dis_uops_1_bits_xcpt_pf_if = v.xcpt_pf_if;
}

template <class Out>
LLMCPP_HELPER void store_dec_uops_ph0_fields(Out& out, const boom::MicroOp& u0, const boom::MicroOp& u1) {
  // rename_stage__io_dec_uops_0 (45 Out_0 fields; br_mask & br_tag in Out_S, exception & flush_on_commit in Out_1)
  out.rename_stage__io_dec_uops_0_uopc = u0.uopc;
  out.rename_stage__io_dec_uops_0_inst = u0.inst;
  out.rename_stage__io_dec_uops_0_debug_inst = u0.debug_inst;
  out.rename_stage__io_dec_uops_0_is_rvc = u0.is_rvc;
  out.rename_stage__io_dec_uops_0_debug_pc = u0.debug_pc;
  out.rename_stage__io_dec_uops_0_iq_type = u0.iq_type;
  out.rename_stage__io_dec_uops_0_fu_code = u0.fu_code;
  out.rename_stage__io_dec_uops_0_is_br = u0.is_br;
  out.rename_stage__io_dec_uops_0_is_jalr = u0.is_jalr;
  out.rename_stage__io_dec_uops_0_is_jal = u0.is_jal;
  out.rename_stage__io_dec_uops_0_is_sfb = u0.is_sfb;
  out.rename_stage__io_dec_uops_0_ftq_idx = u0.ftq_idx;
  out.rename_stage__io_dec_uops_0_edge_inst = u0.edge_inst;
  out.rename_stage__io_dec_uops_0_pc_lob = u0.pc_lob;
  out.rename_stage__io_dec_uops_0_taken = u0.taken;
  out.rename_stage__io_dec_uops_0_imm_packed = u0.imm_packed;
  out.rename_stage__io_dec_uops_0_exc_cause = u0.exc_cause;
  out.rename_stage__io_dec_uops_0_bypassable = u0.bypassable;
  out.rename_stage__io_dec_uops_0_mem_cmd = u0.mem_cmd;
  out.rename_stage__io_dec_uops_0_mem_size = u0.mem_size;
  out.rename_stage__io_dec_uops_0_mem_signed = u0.mem_signed;
  out.rename_stage__io_dec_uops_0_is_fence = u0.is_fence;
  out.rename_stage__io_dec_uops_0_is_fencei = u0.is_fencei;
  out.rename_stage__io_dec_uops_0_is_amo = u0.is_amo;
  out.rename_stage__io_dec_uops_0_uses_ldq = u0.uses_ldq;
  out.rename_stage__io_dec_uops_0_uses_stq = u0.uses_stq;
  out.rename_stage__io_dec_uops_0_is_sys_pc2epc = u0.is_sys_pc2epc;
  out.rename_stage__io_dec_uops_0_is_unique = u0.is_unique;
  out.rename_stage__io_dec_uops_0_ldst = u0.ldst;
  out.rename_stage__io_dec_uops_0_lrs1 = u0.lrs1;
  out.rename_stage__io_dec_uops_0_lrs2 = u0.lrs2;
  out.rename_stage__io_dec_uops_0_lrs3 = u0.lrs3;
  out.rename_stage__io_dec_uops_0_ldst_val = u0.ldst_val;
  out.rename_stage__io_dec_uops_0_dst_rtype = u0.dst_rtype;
  out.rename_stage__io_dec_uops_0_lrs1_rtype = u0.lrs1_rtype;
  out.rename_stage__io_dec_uops_0_lrs2_rtype = u0.lrs2_rtype;
  out.rename_stage__io_dec_uops_0_frs3_en = u0.frs3_en;
  out.rename_stage__io_dec_uops_0_fp_val = u0.fp_val;
  out.rename_stage__io_dec_uops_0_fp_single = u0.fp_single;
  out.rename_stage__io_dec_uops_0_xcpt_pf_if = u0.xcpt_pf_if;
  out.rename_stage__io_dec_uops_0_xcpt_ae_if = u0.xcpt_ae_if;
  out.rename_stage__io_dec_uops_0_bp_debug_if = u0.bp_debug_if;
  out.rename_stage__io_dec_uops_0_bp_xcpt_if = u0.bp_xcpt_if;
  out.rename_stage__io_dec_uops_0_debug_fsrc = u0.debug_fsrc;

  // rename_stage__io_dec_uops_1 (46 Out_0 fields; br_mask in Out_2, exception & flush_on_commit in Out_1)
  out.rename_stage__io_dec_uops_1_uopc = u1.uopc;
  out.rename_stage__io_dec_uops_1_inst = u1.inst;
  out.rename_stage__io_dec_uops_1_debug_inst = u1.debug_inst;
  out.rename_stage__io_dec_uops_1_is_rvc = u1.is_rvc;
  out.rename_stage__io_dec_uops_1_debug_pc = u1.debug_pc;
  out.rename_stage__io_dec_uops_1_iq_type = u1.iq_type;
  out.rename_stage__io_dec_uops_1_fu_code = u1.fu_code;
  out.rename_stage__io_dec_uops_1_is_br = u1.is_br;
  out.rename_stage__io_dec_uops_1_is_jalr = u1.is_jalr;
  out.rename_stage__io_dec_uops_1_is_jal = u1.is_jal;
  out.rename_stage__io_dec_uops_1_is_sfb = u1.is_sfb;
  out.rename_stage__io_dec_uops_1_br_tag = u1.br_tag;
  out.rename_stage__io_dec_uops_1_ftq_idx = u1.ftq_idx;
  out.rename_stage__io_dec_uops_1_edge_inst = u1.edge_inst;
  out.rename_stage__io_dec_uops_1_pc_lob = u1.pc_lob;
  out.rename_stage__io_dec_uops_1_taken = u1.taken;
  out.rename_stage__io_dec_uops_1_imm_packed = u1.imm_packed;
  out.rename_stage__io_dec_uops_1_exc_cause = u1.exc_cause;
  out.rename_stage__io_dec_uops_1_bypassable = u1.bypassable;
  out.rename_stage__io_dec_uops_1_mem_cmd = u1.mem_cmd;
  out.rename_stage__io_dec_uops_1_mem_size = u1.mem_size;
  out.rename_stage__io_dec_uops_1_mem_signed = u1.mem_signed;
  out.rename_stage__io_dec_uops_1_is_fence = u1.is_fence;
  out.rename_stage__io_dec_uops_1_is_fencei = u1.is_fencei;
  out.rename_stage__io_dec_uops_1_is_amo = u1.is_amo;
  out.rename_stage__io_dec_uops_1_uses_ldq = u1.uses_ldq;
  out.rename_stage__io_dec_uops_1_uses_stq = u1.uses_stq;
  out.rename_stage__io_dec_uops_1_is_sys_pc2epc = u1.is_sys_pc2epc;
  out.rename_stage__io_dec_uops_1_is_unique = u1.is_unique;
  out.rename_stage__io_dec_uops_1_ldst = u1.ldst;
  out.rename_stage__io_dec_uops_1_lrs1 = u1.lrs1;
  out.rename_stage__io_dec_uops_1_lrs2 = u1.lrs2;
  out.rename_stage__io_dec_uops_1_lrs3 = u1.lrs3;
  out.rename_stage__io_dec_uops_1_ldst_val = u1.ldst_val;
  out.rename_stage__io_dec_uops_1_dst_rtype = u1.dst_rtype;
  out.rename_stage__io_dec_uops_1_lrs1_rtype = u1.lrs1_rtype;
  out.rename_stage__io_dec_uops_1_lrs2_rtype = u1.lrs2_rtype;
  out.rename_stage__io_dec_uops_1_frs3_en = u1.frs3_en;
  out.rename_stage__io_dec_uops_1_fp_val = u1.fp_val;
  out.rename_stage__io_dec_uops_1_fp_single = u1.fp_single;
  out.rename_stage__io_dec_uops_1_xcpt_pf_if = u1.xcpt_pf_if;
  out.rename_stage__io_dec_uops_1_xcpt_ae_if = u1.xcpt_ae_if;
  out.rename_stage__io_dec_uops_1_bp_debug_if = u1.bp_debug_if;
  out.rename_stage__io_dec_uops_1_bp_xcpt_if = u1.bp_xcpt_if;
  out.rename_stage__io_dec_uops_1_debug_fsrc = u1.debug_fsrc;

  // fp_rename_stage__io_dec_uops_0 (12 Out_0 fields; br_tag in Out_S)
  out.fp_rename_stage__io_dec_uops_0_is_br = u0.is_br;
  out.fp_rename_stage__io_dec_uops_0_is_jalr = u0.is_jalr;
  out.fp_rename_stage__io_dec_uops_0_is_sfb = u0.is_sfb;
  out.fp_rename_stage__io_dec_uops_0_ldst = u0.ldst;
  out.fp_rename_stage__io_dec_uops_0_lrs1 = u0.lrs1;
  out.fp_rename_stage__io_dec_uops_0_lrs2 = u0.lrs2;
  out.fp_rename_stage__io_dec_uops_0_lrs3 = u0.lrs3;
  out.fp_rename_stage__io_dec_uops_0_ldst_val = u0.ldst_val;
  out.fp_rename_stage__io_dec_uops_0_dst_rtype = u0.dst_rtype;
  out.fp_rename_stage__io_dec_uops_0_lrs1_rtype = u0.lrs1_rtype;
  out.fp_rename_stage__io_dec_uops_0_lrs2_rtype = u0.lrs2_rtype;
  out.fp_rename_stage__io_dec_uops_0_frs3_en = u0.frs3_en;
}

struct RfWPort {
  bool valid;
  uint8_t addr;
  uint64_t data;
};

struct BypassPort {
  bool valid;
  uint8_t dst_rtype;
  uint8_t pdst;
  uint64_t data;
};

LLMCPP_HELPER uint64_t eval_irf_read_port(
    const Q& q, uint8_t read_addr, const RfWPort wports[3]) {
  bool b0 = wports[0].valid && (wports[0].addr == read_addr);
  bool b1 = wports[1].valid && (wports[1].addr == read_addr);
  bool b2 = wports[2].valid && (wports[2].addr == read_addr);
  if (b0 || b1 || b2) {
    return (b0 ? wports[0].data : 0ull) | (b1 ? wports[1].data : 0ull) | (b2 ? wports[2].data : 0ull);
  }
  return (read_addr < boom_cfg::kNumIntPhysRegisters) ? q.irf[read_addr] : 0ull;
}

LLMCPP_HELPER uint64_t resolve_rrd_rs(
    uint8_t prs, uint8_t lrs_rtype, bool zero_reg, uint64_t rf_data, const BypassPort bypass[4]) {
  if (lrs_rtype == boom::RT_FIX && prs != 0u) {
    for (int b = 0; b < 4; ++b) {
      if (bypass[b].valid && prs == bypass[b].pdst && bypass[b].dst_rtype == boom::RT_FIX) {
        return bypass[b].data;
      }
    }
  }
  return zero_reg ? 0ull : rf_data;
}

LLMCPP_HELPER uint8_t eval_perf_counter(
    uint64_t event_sel, bool rob_com_xcpt_valid, bool rob_flush_valid, const Q::BrResInfoReg& b2,
    bool ifu_acq, bool lsu_acq, bool lsu_rel, bool ifu_tlb, bool lsu_tlb, bool ptw_l2) {
  uint8_t lo = event_sel & 3u;
  if (lo == 2u || lo == 3u) {
    uint8_t mask = (ptw_l2 ? 32u : 0u) | (lsu_tlb ? 16u : 0u) | (ifu_tlb ? 8u : 0u) |
                   (lsu_rel ? 4u : 0u) | (lsu_acq ? 2u : 0u) | (ifu_acq ? 1u : 0u);
    return (((event_sel >> 8) & 0x3Fu) & mask) ? 1u : 0u;
  } else if (lo == 1u) {
    uint8_t mask = (rob_flush_valid ? 4u : 0u) |
                   ((b2.mispredict && b2.cfi_type == boom::CFI_JALR) ? 2u : 0u) |
                   (b2.mispredict ? 1u : 0u);
    return (((event_sel >> 9) & 0x7u) & mask) ? 1u : 0u;
  }
  return (chisel::bit(event_sel, 8) && rob_com_xcpt_valid) ? 1u : 0u;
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
// ph_state: outputs depending solely on q (256 outputs)
uint16_t b1_res = 0u;
uint16_t b1_misp = 0u;
for (int i = 0; i < 2; ++i) {
  if (q.brinfos[i].valid) {
    uint16_t bit_i = (uint16_t)(1u << (q.brinfos[i].br_tag & 0xFu)) & 0xFFFu;
    b1_res |= bit_i;
    if (q.brinfos[i].mispredict) b1_misp |= bit_i;
  }
}
t.b1_resolve_mask = b1_res;
t.b1_mispredict_mask = b1_misp;

// b1/b2 & pipeline flush broadcasts
out.FpPipeline__io_brupdate_b1_resolve_mask = b1_res;
out.FpPipeline__io_brupdate_b1_mispredict_mask = b1_misp;
out.FpPipeline__io_flush_pipeline = q.rob_flush_reg;
out.alu_exe_unit__io_brupdate_b1_resolve_mask = b1_res;
out.alu_exe_unit__io_brupdate_b1_mispredict_mask = b1_misp;
out.alu_exe_unit_1__io_brupdate_b1_resolve_mask = b1_res;
out.alu_exe_unit_1__io_brupdate_b1_mispredict_mask = b1_misp;
out.int_issue_unit__io_brupdate_b1_resolve_mask = b1_res;
out.int_issue_unit__io_brupdate_b1_mispredict_mask = b1_misp;
out.int_issue_unit__io_flush_pipeline = q.rob_flush_reg;
out.mem_issue_unit__io_brupdate_b1_resolve_mask = b1_res;
out.mem_issue_unit__io_brupdate_b1_mispredict_mask = b1_misp;
out.mem_issue_unit__io_flush_pipeline = q.rob_flush_reg;
out.io_lsu_brupdate_b1_resolve_mask = b1_res;
out.io_lsu_brupdate_b1_mispredict_mask = b1_misp;
out.io_lsu_brupdate_b2_mispredict = q.b2.mispredict;
out.io_lsu_brupdate_b2_uop_ldq_idx = q.b2.ldq_idx;
out.io_lsu_brupdate_b2_uop_stq_idx = q.b2.stq_idx;
out.io_lsu_exception = q.rob_flush_reg;
out.rename_stage__io_brupdate_b1_resolve_mask = b1_res;
out.rename_stage__io_brupdate_b2_mispredict = q.b2.mispredict;
out.rename_stage__io_brupdate_b2_uop_br_tag = q.b2.br_tag;
out.fp_rename_stage__io_brupdate_b2_mispredict = q.b2.mispredict;
out.fp_rename_stage__io_brupdate_b2_uop_br_tag = q.b2.br_tag;
out.rob__io_brupdate_b1_resolve_mask = b1_res;
out.rob__io_brupdate_b1_mispredict_mask = b1_misp;
out.rob__io_brupdate_b2_mispredict = q.b2.mispredict;
out.rob__io_brupdate_b2_uop_rob_idx = q.b2.rob_idx;

// IFU b2, redirect valid/ftq_idx, and sfence (both IFU & PTW)
out.io_ifu_brupdate_b2_mispredict = q.b2.mispredict;
out.io_ifu_brupdate_b2_taken = q.b2.taken;
out.io_ifu_brupdate_b2_uop_ftq_idx = q.b2.ftq_idx;
out.io_ifu_brupdate_b2_uop_pc_lob = q.b2.pc_lob;
out.io_ifu_redirect_val = (q.rob_flush_reg || (q.b2.mispredict && !q.rob_flush_reg)) ? 1u : 0u;
out.io_ifu_redirect_ftq_idx = q.rob_flush_reg ? q.flush_ftq_idx_reg : q.b2.ftq_idx;
out.io_ifu_sfence_valid = q.sfence_reg_valid;
out.io_ifu_sfence_bits_rs1 = q.sfence_reg_rs1;
out.io_ifu_sfence_bits_rs2 = q.sfence_reg_rs2;
out.io_ifu_sfence_bits_addr = q.sfence_reg_addr;
out.io_ptw_sfence_valid = q.sfence_reg_valid;
out.io_ptw_sfence_bits_rs1 = q.sfence_reg_rs1;
out.io_ptw_sfence_bits_rs2 = q.sfence_reg_rs2;
out.io_ptw_sfence_bits_addr = q.sfence_reg_addr;

// CSR registered outputs
out.csr__io_retire = q.csr_retire_reg;
out.csr__io_exception = q.csr_exception_reg;
out.csr__io_cause = q.csr_cause_reg;
out.csr__io_counters_0_inc = q.csr_counters_inc_reg[0];
out.csr__io_counters_1_inc = q.csr_counters_inc_reg[1];
out.csr__io_counters_2_inc = q.csr_counters_inc_reg[2];
out.csr__io_counters_3_inc = q.csr_counters_inc_reg[3];
out.csr__io_counters_4_inc = q.csr_counters_inc_reg[4];
out.csr__io_counters_5_inc = q.csr_counters_inc_reg[5];
bool tval_valid = q.csr_exception_reg && (
  q.csr_cause_reg == kCauseBreakpoint ||
  q.csr_cause_reg == kCauseMisalignedLoad ||
  q.csr_cause_reg == kCauseMisalignedStore ||
  q.csr_cause_reg == kCauseLoadAccess ||
  q.csr_cause_reg == kCauseStoreAccess ||
  q.csr_cause_reg == kCauseFetchAccess ||
  q.csr_cause_reg == kCauseLoadPageFault ||
  q.csr_cause_reg == kCauseStorePageFault ||
  q.csr_cause_reg == kCauseFetchPageFault);
out.csr__io_tval = tval_valid ? q.csr_tval_reg : 0ull;

// Memory issue unit fu_types[0]
bool pause_mem = q.pause_mem_reg && (q.saturating_loads_counter == 0x1Fu);
out.mem_issue_unit__io_fu_types_0 = pause_mem ? 0u : kFU_MEM;

// dec_brmask_logic lane 0 br_tag & br_mask (no dependency on fetch inst)
uint8_t dec0_br_tag = brmask_alloc_tag(q.branch_mask);
out.rename_stage__io_dec_uops_0_br_tag = dec0_br_tag;
out.rename_stage__io_dec_uops_0_br_mask = q.branch_mask & ~b1_res;
out.fp_rename_stage__io_dec_uops_0_br_tag = dec0_br_tag;

// RegisterRead exe_reqs[1..2] -> alu_exe_unit / alu_exe_unit_1
out.alu_exe_unit__io_req_valid = (q.exe_reg_valids_mask >> 1) & 1u;
out.alu_exe_unit__io_req_bits_kill = q.rob_flush_reg;
out.alu_exe_unit__io_req_bits_rs1_data = q.exe_reg_rs1_data[1];
out.alu_exe_unit__io_req_bits_rs2_data = q.exe_reg_rs2_data[1];
boom::MicroOp alu0_uop = q.exe_reg_uops[1];
alu0_uop.ctrl_csr_cmd = 0u;
BoomCore_glue_io::store_alu_exe_unit__io_req_bits_uop(out, alu0_uop);

out.alu_exe_unit_1__io_req_valid = (q.exe_reg_valids_mask >> 2) & 1u;
out.alu_exe_unit_1__io_req_bits_kill = q.rob_flush_reg;
out.alu_exe_unit_1__io_req_bits_rs1_data = q.exe_reg_rs1_data[2];
out.alu_exe_unit_1__io_req_bits_rs2_data = q.exe_reg_rs2_data[2];
BoomCore_glue_io::store_alu_exe_unit_1__io_req_bits_uop(out, q.exe_reg_uops[2]);

// memExeUnit (ALUExeUnit(hasMem=true) + MemAddrCalcUnit) -> io_lsu_exe_0_req
const boom::MicroOp& mem_uop_q = q.exe_reg_uops[0];
bool mem_req_valid = ((q.exe_reg_valids_mask & 1u) != 0u) && ((mem_uop_q.fu_code & kFU_MEM) != 0u);
boom::MicroOp lsu_uop = mem_uop_q;
lsu_uop.ctrl_csr_cmd = 0u;
lsu_uop.br_mask &= ~b1_res;
out.io_lsu_exe_0_req_valid = (mem_req_valid && ((b1_misp & mem_uop_q.br_mask) == 0u)) ? 1u : 0u;
BoomCore_glue_io::store_io_lsu_exe_0_req_bits_uop(out, lsu_uop);
out.io_lsu_exe_0_req_bits_data = q.exe_reg_rs2_data[0];

uint64_t mem_imm = sext64<12>((mem_uop_q.imm_packed >> 8) & 0xFFFull);
uint64_t mem_sum = q.exe_reg_rs1_data[0] + mem_imm;
bool ea_msb = chisel::bit(mem_sum, 38) ? ((mem_sum >> 39) == 0x1FFFFFFull) : ((mem_sum >> 39) != 0ull);
out.io_lsu_exe_0_req_bits_addr = ((ea_msb ? 1ull : 0ull) << 39) | (mem_sum & chisel::low_mask(39));

bool misaligned = (mem_uop_q.mem_size == 1u && (mem_sum & 1ull) != 0ull) ||
                  (mem_uop_q.mem_size == 2u && (mem_sum & 3ull) != 0ull) ||
                  (mem_uop_q.mem_size == 3u && (mem_sum & 7ull) != 0ull);
bool ma_ld = mem_req_valid && (mem_uop_q.uopc == boom::uopLD) && misaligned;
bool ma_st = mem_req_valid && (mem_uop_q.uopc == boom::uopSTA || mem_uop_q.uopc == boom::uopAMO_AG) && misaligned;
out.io_lsu_exe_0_req_bits_mxcpt_valid = (ma_ld || ma_st) ? 1u : 0u;

t.mem_exe_sfence_valid = (mem_req_valid && mem_uop_q.mem_cmd == kM_SFENCE) ? 1u : 0u;
t.mem_exe_sfence_rs1 = mem_uop_q.mem_size & 1u;
t.mem_exe_sfence_rs2 = (mem_uop_q.mem_size >> 1) & 1u;
t.mem_exe_sfence_addr = q.exe_reg_rs1_data[0] & chisel::low_mask(39);
out.io_lsu_exe_0_req_bits_sfence_valid = t.mem_exe_sfence_valid;
out.io_lsu_exe_0_req_bits_sfence_bits_rs1 = t.mem_exe_sfence_rs1;
out.io_lsu_exe_0_req_bits_sfence_bits_rs2 = t.mem_exe_sfence_rs2;
out.io_lsu_exe_0_req_bits_sfence_bits_addr = t.mem_exe_sfence_addr;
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
// ph_0: 519 outputs depending only on In_0 and q
// 1. Oldest misprediction from b1 (for IFU get_pc[1] and next b2)
bool m0 = q.brinfos[0].valid && q.brinfos[0].mispredict;
bool m1 = q.brinfos[1].valid && q.brinfos[1].mispredict;
bool use1 = !m0 || (m1 && is_older(q.brinfos[1].rob_idx, q.brinfos[0].rob_idx, in.rob__io_rob_head_idx));
t.oldest_misp_val = (m0 || m1) ? 1u : 0u;
t.oldest_misp = use1 ? q.brinfos[1] : q.brinfos[0];
out.io_ifu_get_pc_1_ftq_idx = t.oldest_misp.ftq_idx;

// 2. Redirect / kill
bool redirect_flush = q.rob_flush_reg || (q.b2.mispredict && !q.rob_flush_reg) ||
                      in.rob__io_flush_frontend || (t.b1_mispredict_mask != 0u);
out.io_ifu_redirect_flush = redirect_flush ? 1u : 0u;
out.rename_stage__io_kill = redirect_flush ? 1u : 0u;
out.fp_rename_stage__io_kill = redirect_flush ? 1u : 0u;

// 3. IFU redirect ghist & commit & icache flush
uint64_t b2_pc = (in.io_ifu_get_pc_1_pc & ~63ull) | (uint64_t)(q.b2.pc_lob & 0x3Fu);
uint64_t b2_npc = (b2_pc + ((q.b2.is_rvc || q.b2.edge_inst) ? 2ull : 4ull)) & chisel::low_mask(40);
bool b2_is_br = (q.b2.cfi_type == boom::CFI_BR);
bool use_same_ghist = b2_is_br && !q.b2.taken && ((in.io_ifu_get_pc_1_pc & ~63ull) == (b2_npc & ~7ull));
uint8_t b2_cfi_idx = (q.b2.pc_lob >> 1) & 3u;
bool cfi_taken = b2_is_br && q.b2.taken;

uint64_t old_hist = 0ull;
if (!q.rob_flush_reg) {
  if (use_same_ghist) {
    old_hist = in.io_ifu_get_pc_1_ghist_old_history;
  } else if (cfi_taken) {
    old_hist = (in.io_ifu_get_pc_1_ghist_old_history << 1) | 1ull;
  } else {
    uint8_t br_le_mask = (uint8_t)((1u << (b2_cfi_idx + 1)) - 1u);
    if ((in.io_ifu_get_pc_1_entry_br_mask & br_le_mask) != 0u ||
        in.io_ifu_get_pc_1_ghist_current_saw_branch_not_taken) {
      old_hist = (in.io_ifu_get_pc_1_ghist_old_history << 1);
    } else {
      old_hist = in.io_ifu_get_pc_1_ghist_old_history;
    }
  }
}
out.io_ifu_redirect_ghist_old_history = old_hist;
out.io_ifu_redirect_ghist_current_saw_branch_not_taken = (q.rob_flush_reg || use_same_ghist) ? 1u : 0u;
out.io_ifu_redirect_ghist_new_saw_branch_not_taken = (!q.rob_flush_reg && use_same_ghist && in.io_ifu_get_pc_1_ghist_new_saw_branch_not_taken) ? 1u : 0u;
out.io_ifu_redirect_ghist_new_saw_branch_taken = (!q.rob_flush_reg && use_same_ghist && in.io_ifu_get_pc_1_ghist_new_saw_branch_taken) ? 1u : 0u;
uint8_t ras_idx = in.io_ifu_get_pc_0_entry_ras_idx;
if (!q.rob_flush_reg) {
  ras_idx = in.io_ifu_get_pc_1_ghist_ras_idx;
  if (!use_same_ghist && (in.io_ifu_get_pc_1_entry_cfi_idx_bits == b2_cfi_idx)) {
    if (in.io_ifu_get_pc_1_entry_cfi_is_call) ras_idx = (ras_idx + 1u) & 0x1Fu;
    else if (in.io_ifu_get_pc_1_entry_cfi_is_ret) ras_idx = (ras_idx - 1u) & 0x1Fu;
  }
}
out.io_ifu_redirect_ghist_ras_idx = ras_idx;

bool rob_commit_any = in.rob__io_commit_valids_0 || in.rob__io_commit_valids_1;
out.io_ifu_commit_valid = (q.sys_pc2epc_commit_reg || rob_commit_any || in.rob__io_com_xcpt_valid) ? 1u : 0u;
out.io_ifu_commit_bits = q.sys_pc2epc_commit_reg ? q.dis_ftq_idx_reg :
                         in.rob__io_com_xcpt_valid ? in.rob__io_com_xcpt_bits_ftq_idx :
                         in.rob__io_commit_valids_1 ? in.rob__io_commit_uops_1_ftq_idx :
                                                      in.rob__io_commit_uops_0_ftq_idx;
out.io_ifu_flush_icache = ((in.rob__io_commit_arch_valids_0 && in.rob__io_commit_uops_0_is_fencei) ||
                           q.io_ifu_flush_icache_reg_0 ||
                           (in.rob__io_commit_arch_valids_1 && in.rob__io_commit_uops_1_is_fencei) ||
                           q.io_ifu_flush_icache_reg_1) ? 1u : 0u;

// 4. CSR pc, decode inst, rw
out.csr__io_pc = ((in.io_ifu_get_pc_0_com_pc & ~63ull) + (uint64_t)q.csr_pc_lob_reg -
                  (q.csr_edge_inst_reg ? 2ull : 0ull)) & chisel::low_mask(40);
out.csr__io_rw_cmd = in.alu_exe_unit_1__io_iresp_bits_uop_ctrl_csr_cmd &
                     (in.alu_exe_unit_1__io_iresp_valid ? 7u : 3u);
out.csr__io_rw_wdata = in.alu_exe_unit_1__io_iresp_bits_data;

// 5. Issue unit fu_types[0..1], slow wakeups (ports 2 & 4), rob.wb_resps[1..2]
out.int_issue_unit__io_fu_types_0 = in.alu_exe_unit__io_fu_types & q.int_fu_mask_0;
out.int_issue_unit__io_fu_types_1 = in.alu_exe_unit_1__io_fu_types & q.int_fu_mask_1;

bool slow_wk0 = in.alu_exe_unit__io_iresp_valid &&
                (in.alu_exe_unit__io_iresp_bits_uop_dst_rtype == boom::RT_FIX) &&
                !in.alu_exe_unit__io_iresp_bits_uop_bypassable;
bool slow_wk1 = in.alu_exe_unit_1__io_iresp_valid &&
                (in.alu_exe_unit_1__io_iresp_bits_uop_dst_rtype == boom::RT_FIX) &&
                !in.alu_exe_unit_1__io_iresp_bits_uop_bypassable;
out.int_issue_unit__io_wakeup_ports_2_valid = slow_wk0 ? 1u : 0u;
out.int_issue_unit__io_wakeup_ports_4_valid = slow_wk1 ? 1u : 0u;
out.mem_issue_unit__io_wakeup_ports_2_valid = slow_wk0 ? 1u : 0u;
out.mem_issue_unit__io_wakeup_ports_4_valid = slow_wk1 ? 1u : 0u;
out.rename_stage__io_wakeups_2_valid = slow_wk0 ? 1u : 0u;
out.rename_stage__io_wakeups_4_valid = slow_wk1 ? 1u : 0u;

out.rob__io_wb_resps_1_valid = (in.alu_exe_unit__io_iresp_valid &&
                                !(in.alu_exe_unit__io_iresp_bits_uop_uses_stq && !in.alu_exe_unit__io_iresp_bits_uop_is_amo)) ? 1u : 0u;
out.rob__io_wb_resps_2_valid = (in.alu_exe_unit_1__io_iresp_valid &&
                                !(in.alu_exe_unit_1__io_iresp_bits_uop_uses_stq && !in.alu_exe_unit_1__io_iresp_bits_uop_is_amo)) ? 1u : 0u;

// 6. DecodeUnits (partial ph0) + BranchMaskGenerationLogic ph0
boom::MicroOp fp_in0{};
BoomCore_glue_io::load_io_ifu_fetchpacket_bits_uops_0_bits(in, fp_in0);
boom::MicroOp fp_in1{};
BoomCore_glue_io::load_io_ifu_fetchpacket_bits_uops_1_bits(in, fp_in1);

uint8_t dec0_legal = 0, dec0_fp_val = 0, dec0_csr_en = 0, dec0_csr_ren = 0, dec0_sys = 0;
uint8_t dec1_legal = 0, dec1_fp_val = 0, dec1_csr_en = 0, dec1_csr_ren = 0, dec1_sys = 0;

decode_uop_ph0(
  fp_in0.inst, fp_in0.debug_inst, fp_in0.is_rvc, fp_in0.debug_pc,
  fp_in0.is_sfb, fp_in0.ftq_idx, fp_in0.edge_inst, fp_in0.pc_lob, fp_in0.taken,
  fp_in0.xcpt_pf_if, fp_in0.xcpt_ae_if, fp_in0.bp_debug_if, fp_in0.bp_xcpt_if,
  fp_in0.debug_fsrc, in.csr__io_interrupt, in.csr__io_interrupt_cause,
  t.dec_uops[0], dec0_legal, dec0_fp_val, dec0_csr_en, dec0_csr_ren, dec0_sys);
decode_uop_ph0(
  fp_in1.inst, fp_in1.debug_inst, fp_in1.is_rvc, fp_in1.debug_pc,
  fp_in1.is_sfb, fp_in1.ftq_idx, fp_in1.edge_inst, fp_in1.pc_lob, fp_in1.taken,
  fp_in1.xcpt_pf_if, fp_in1.xcpt_ae_if, fp_in1.bp_debug_if, fp_in1.bp_xcpt_if,
  fp_in1.debug_fsrc, in.csr__io_interrupt, in.csr__io_interrupt_cause,
  t.dec_uops[1], dec1_legal, dec1_fp_val, dec1_csr_en, dec1_csr_ren, dec1_sys);

t.dec_legal_mask   = dec0_legal   | (dec1_legal   << 1);
t.dec_fp_val_mask  = dec0_fp_val  | (dec1_fp_val  << 1);
t.dec_csr_en_mask  = dec0_csr_en  | (dec1_csr_en  << 1);
t.dec_csr_ren_mask = dec0_csr_ren | (dec1_csr_ren << 1);
t.dec_system_insn_mask = dec0_sys | (dec1_sys     << 1);

bool v0 = in.io_ifu_fetchpacket_valid && in.io_ifu_fetchpacket_bits_uops_0_valid && !(q.dec_finished_mask & 1u);
bool v1 = in.io_ifu_fetchpacket_valid && in.io_ifu_fetchpacket_bits_uops_1_valid && !((q.dec_finished_mask >> 1) & 1u);
t.dec_valids_mask = (v0 ? 1u : 0u) | (v1 ? 2u : 0u);

bool is_br_0 = !(q.dec_finished_mask & 1u) && allocate_brtag(t.dec_uops[0]);
bool is_br_1 = !((q.dec_finished_mask >> 1) & 1u) && allocate_brtag(t.dec_uops[1]);
t.dec_is_branch_mask = (is_br_0 ? 1u : 0u) | (is_br_1 ? 2u : 0u);
t.dec_allocate_brtag_mask = (allocate_brtag(t.dec_uops[0]) ? 1u : 0u) | (allocate_brtag(t.dec_uops[1]) ? 2u : 0u);

uint16_t gen_brmask = (is_br_0 ? (uint16_t)brmask_alloc_onehot(q.branch_mask) : 0u) | q.branch_mask;
t.dec_uop1_br_tag = brmask_alloc_tag(gen_brmask);
bool brmask_full0 = (q.branch_mask == 0xFFFu) && is_br_0;
bool brmask_full1 = (gen_brmask == 0xFFFu) && is_br_1;
t.dec_is_full_mask = (brmask_full0 ? 1u : 0u) | (brmask_full1 ? 2u : 0u);

t.dec_uops[0].br_tag = brmask_alloc_tag(q.branch_mask);
t.dec_uops[0].br_mask = q.branch_mask & ~t.b1_resolve_mask;
t.dec_uops[1].br_tag = t.dec_uop1_br_tag;

out.csr__io_decode_0_inst = t.dec_uops[0].inst;
out.csr__io_decode_1_inst = t.dec_uops[1].inst;
store_dec_uops_ph0_fields(out, t.dec_uops[0], t.dec_uops[1]);
BoomCore_glue_io::store_fp_rename_stage__io_dec_uops_1(out, t.dec_uops[1]);

// 7. Dispatch: compute full lane 0, partial lane 1 (In_0 fields)
boom::MicroOp ren0{}, fp_ren0{};
BoomCore_glue_io::load_rename_stage__io_ren2_uops_0(in, ren0);
BoomCore_glue_io::load_fp_rename_stage__io_ren2_uops_0(in, fp_ren0);

boom::MicroOp d0 = ren0;
d0.rob_idx = in.rob__io_rob_tail_idx & ~1u;
d0.ldq_idx = in.io_lsu_dis_ldq_idx_0;
d0.stq_idx = in.io_lsu_dis_stq_idx_0;
d0.prs1 = (ren0.lrs1_rtype == boom::RT_FLT) ? fp_ren0.prs1 : (ren0.lrs1_rtype == boom::RT_FIX ? ren0.prs1 : ren0.lrs1);
d0.prs2 = (ren0.lrs2_rtype == boom::RT_FLT) ? fp_ren0.prs2 : ren0.prs2;
d0.prs3 = fp_ren0.prs3;
d0.pdst = (ren0.dst_rtype == boom::RT_FLT) ? fp_ren0.pdst : (ren0.dst_rtype == boom::RT_FIX ? ren0.pdst : 0u);
d0.stale_pdst = (ren0.dst_rtype == boom::RT_FLT) ? fp_ren0.stale_pdst : ren0.stale_pdst;
d0.prs1_busy = ((ren0.prs1_busy && ren0.lrs1_rtype == boom::RT_FIX) || (fp_ren0.prs1_busy && ren0.lrs1_rtype == boom::RT_FLT)) ? 1u : 0u;
d0.prs2_busy = ((ren0.prs2_busy && ren0.lrs2_rtype == boom::RT_FIX) || (fp_ren0.prs2_busy && ren0.lrs2_rtype == boom::RT_FLT)) ? 1u : 0u;
d0.prs3_busy = (fp_ren0.prs3_busy && ren0.frs3_en) ? 1u : 0u;
t.dis_uops[0] = d0;

boom::MicroOp d1{};
// Load In_0 fields of rename_stage__io_ren2_uops_1 manually cleanly without touching In_2 fields
d1.uopc = in.rename_stage__io_ren2_uops_1_uopc;
d1.inst = in.rename_stage__io_ren2_uops_1_inst;
d1.debug_inst = in.rename_stage__io_ren2_uops_1_debug_inst;
d1.is_rvc = in.rename_stage__io_ren2_uops_1_is_rvc;
d1.debug_pc = in.rename_stage__io_ren2_uops_1_debug_pc;
d1.iq_type = in.rename_stage__io_ren2_uops_1_iq_type;
d1.fu_code = in.rename_stage__io_ren2_uops_1_fu_code;
d1.is_br = in.rename_stage__io_ren2_uops_1_is_br;
d1.is_jalr = in.rename_stage__io_ren2_uops_1_is_jalr;
d1.is_jal = in.rename_stage__io_ren2_uops_1_is_jal;
d1.is_sfb = in.rename_stage__io_ren2_uops_1_is_sfb;
d1.br_mask = in.rename_stage__io_ren2_uops_1_br_mask;
d1.br_tag = in.rename_stage__io_ren2_uops_1_br_tag;
d1.ftq_idx = in.rename_stage__io_ren2_uops_1_ftq_idx;
d1.edge_inst = in.rename_stage__io_ren2_uops_1_edge_inst;
d1.pc_lob = in.rename_stage__io_ren2_uops_1_pc_lob;
d1.taken = in.rename_stage__io_ren2_uops_1_taken;
d1.imm_packed = in.rename_stage__io_ren2_uops_1_imm_packed;
d1.csr_addr = in.rename_stage__io_ren2_uops_1_csr_addr;
d1.rxq_idx = in.rename_stage__io_ren2_uops_1_rxq_idx;
d1.exception = in.rename_stage__io_ren2_uops_1_exception;
d1.exc_cause = in.rename_stage__io_ren2_uops_1_exc_cause;
d1.bypassable = in.rename_stage__io_ren2_uops_1_bypassable;
d1.mem_cmd = in.rename_stage__io_ren2_uops_1_mem_cmd;
d1.mem_size = in.rename_stage__io_ren2_uops_1_mem_size;
d1.mem_signed = in.rename_stage__io_ren2_uops_1_mem_signed;
d1.is_fence = in.rename_stage__io_ren2_uops_1_is_fence;
d1.is_fencei = in.rename_stage__io_ren2_uops_1_is_fencei;
d1.is_amo = in.rename_stage__io_ren2_uops_1_is_amo;
d1.uses_ldq = in.rename_stage__io_ren2_uops_1_uses_ldq;
d1.uses_stq = in.rename_stage__io_ren2_uops_1_uses_stq;
d1.is_sys_pc2epc = in.rename_stage__io_ren2_uops_1_is_sys_pc2epc;
d1.is_unique = in.rename_stage__io_ren2_uops_1_is_unique;
d1.flush_on_commit = in.rename_stage__io_ren2_uops_1_flush_on_commit;
d1.ldst_is_rs1 = in.rename_stage__io_ren2_uops_1_ldst_is_rs1;
d1.ldst = in.rename_stage__io_ren2_uops_1_ldst;
d1.lrs1 = in.rename_stage__io_ren2_uops_1_lrs1;
d1.lrs2 = in.rename_stage__io_ren2_uops_1_lrs2;
d1.lrs3 = in.rename_stage__io_ren2_uops_1_lrs3;
d1.ldst_val = in.rename_stage__io_ren2_uops_1_ldst_val;
d1.dst_rtype = in.rename_stage__io_ren2_uops_1_dst_rtype;
d1.lrs1_rtype = in.rename_stage__io_ren2_uops_1_lrs1_rtype;
d1.lrs2_rtype = in.rename_stage__io_ren2_uops_1_lrs2_rtype;
d1.frs3_en = in.rename_stage__io_ren2_uops_1_frs3_en;
d1.fp_val = in.rename_stage__io_ren2_uops_1_fp_val;
d1.fp_single = in.rename_stage__io_ren2_uops_1_fp_single;
d1.xcpt_pf_if = in.rename_stage__io_ren2_uops_1_xcpt_pf_if;
d1.xcpt_ae_if = in.rename_stage__io_ren2_uops_1_xcpt_ae_if;
d1.xcpt_ma_if = in.rename_stage__io_ren2_uops_1_xcpt_ma_if;
d1.bp_debug_if = in.rename_stage__io_ren2_uops_1_bp_debug_if;
d1.bp_xcpt_if = in.rename_stage__io_ren2_uops_1_bp_xcpt_if;
d1.debug_fsrc = in.rename_stage__io_ren2_uops_1_debug_fsrc;
d1.debug_tsrc = in.rename_stage__io_ren2_uops_1_debug_tsrc;
d1.rob_idx = (in.rob__io_rob_tail_idx & ~1u) | 1u;
d1.pdst = (d1.dst_rtype == boom::RT_FLT) ? in.fp_rename_stage__io_ren2_uops_1_pdst :
          (d1.dst_rtype == boom::RT_FIX ? in.rename_stage__io_ren2_uops_1_pdst : 0u);
t.dis_uops[1] = d1;

bool dis_v0 = in.rename_stage__io_ren2_mask_0;
bool dis_v1 = in.rename_stage__io_ren2_mask_1;
t.dis_valids_mask = (dis_v0 ? 1u : 0u) | (dis_v1 ? 2u : 0u);

bool disable_ooo = chisel::bit(in.csr__io_customCSRs_0_value, 3);
bool wait_empty_0 = (d0.is_unique || disable_ooo) && (!in.rob__io_empty || !in.io_lsu_fencei_rdy);
bool wait_empty_1 = (d1.is_unique || disable_ooo) && (!in.rob__io_empty || !in.io_lsu_fencei_rdy || dis_v0);
bool disp_rdy0 = in.mem_issue_unit__io_dis_uops_0_ready && in.int_issue_unit__io_dis_uops_0_ready && in.FpPipeline__io_dis_uops_0_ready;

t.dis_stall_0 = (dis_v0 && (
  !in.rob__io_ready || in.rename_stage__io_ren_stalls_0 || in.fp_rename_stage__io_ren_stalls_0 ||
  (in.io_lsu_ldq_full_0 && d0.uses_ldq) || (in.io_lsu_stq_full_0 && d0.uses_stq) ||
  !disp_rdy0 || wait_empty_0 || (t.b1_mispredict_mask != 0u) || q.b2.mispredict || redirect_flush)) ? 1u : 0u;
uint8_t dis_fire0 = (dis_v0 && !t.dis_stall_0) ? 1u : 0u;
t.dis_fire_mask = dis_fire0;

out.io_lsu_fence_dmem = ((dis_v0 && wait_empty_0) || (dis_v1 && wait_empty_1)) ? 1u : 0u;
out.rename_stage__io_dis_fire_0 = dis_fire0;
out.fp_rename_stage__io_dis_fire_0 = dis_fire0;
out.rob__io_enq_valids_0 = dis_fire0;
out.io_lsu_dis_uops_0_valid = dis_fire0;
out.mem_issue_unit__io_dis_uops_0_valid = (dis_fire0 && ((d0.iq_type & boom::IQT_MEM) != 0u)) ? 1u : 0u;
out.int_issue_unit__io_dis_uops_0_valid = (dis_fire0 && ((d0.iq_type & boom::IQT_INT) != 0u)) ? 1u : 0u;
out.FpPipeline__io_dis_uops_0_valid     = (dis_fire0 && ((d0.iq_type & boom::IQT_FP) != 0u)) ? 1u : 0u;

BoomCore_glue_io::store_FpPipeline__io_dis_uops_0_bits(out, d0);
BoomCore_glue_io::store_int_issue_unit__io_dis_uops_0_bits(out, d0);
BoomCore_glue_io::store_mem_issue_unit__io_dis_uops_0_bits(out, d0);
BoomCore_glue_io::store_io_lsu_dis_uops_0_bits(out, d0);
BoomCore_glue_io::store_rob__io_enq_uops_0(out, d0);

// dis_uops[1] Out_0 subset
store_dis1_ph0_fields(out, d1);
out.io_lsu_dis_uops_1_bits_pdst = d1.pdst;
out.io_lsu_dis_uops_1_bits_rob_idx = d1.rob_idx;
out.rob__io_enq_uops_1_pdst = d1.pdst;
out.rob__io_enq_uops_1_rob_idx = d1.rob_idx;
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
// ph_1: 6 outputs depending on In_1
for (int w = 0; w < 2; ++w) {
  bool legal = (t.dec_legal_mask >> w) & 1u;
  bool fp_val = (t.dec_fp_val_mask >> w) & 1u;
  bool csr_en = (t.dec_csr_en_mask >> w) & 1u;
  bool csr_ren = (t.dec_csr_ren_mask >> w) & 1u;
  bool sys_insn = (t.dec_system_insn_mask >> w) & 1u;
  bool sfence = (t.dec_uops[w].uopc == boom::uopSFENCE);

  bool fp_ill   = (w == 0) ? in.csr__io_decode_0_fp_illegal     : in.csr__io_decode_1_fp_illegal;
  bool rd_ill   = (w == 0) ? in.csr__io_decode_0_read_illegal   : in.csr__io_decode_1_read_illegal;
  bool wr_ill   = (w == 0) ? in.csr__io_decode_0_write_illegal  : in.csr__io_decode_1_write_illegal;
  bool wr_flush = (w == 0) ? in.csr__io_decode_0_write_flush    : in.csr__io_decode_1_write_flush;
  bool sys_ill  = (w == 0) ? in.csr__io_decode_0_system_illegal : in.csr__io_decode_1_system_illegal;

  const boom::MicroOp& u = t.dec_uops[w];
  bool int_xcpt = in.csr__io_interrupt && !u.is_sfb;
  bool ill = !legal || (fp_val && fp_ill) || (csr_en && (rd_ill || (!csr_ren && wr_ill))) ||
             ((sfence || sys_insn) && sys_ill);
  bool exc = int_xcpt || u.bp_debug_if || u.bp_xcpt_if || u.xcpt_pf_if || u.xcpt_ae_if || ill;
  bool foc = (u.flush_on_commit != 0u) || (csr_en && !csr_ren && wr_flush);

  t.dec_uops[w].exception = exc ? 1u : 0u;
  t.dec_uops[w].flush_on_commit = foc ? 1u : 0u;
}
out.rename_stage__io_dec_uops_0_exception = t.dec_uops[0].exception;
out.rename_stage__io_dec_uops_0_flush_on_commit = t.dec_uops[0].flush_on_commit;
out.rename_stage__io_dec_uops_1_exception = t.dec_uops[1].exception;
out.rename_stage__io_dec_uops_1_flush_on_commit = t.dec_uops[1].flush_on_commit;

bool xcpt0 = t.dec_uops[0].exception && ((t.dec_valids_mask & 1u) != 0u);
bool xcpt1 = t.dec_uops[1].exception && ((t.dec_valids_mask & 2u) != 0u);
t.dec_xcpts_mask = (xcpt0 ? 1u : 0u) | (xcpt1 ? 2u : 0u);

// ftq_arb (Arbiter3_UInt5) -> io_ifu_get_pc_0_ftq_idx
t.xcpt_pc_req_ready = !(in.rob__io_flush_valid || q.jmp_pc_req_valid_reg) ? 1u : 0u;
out.io_ifu_get_pc_0_ftq_idx = in.rob__io_flush_valid   ? in.rob__io_flush_bits_ftq_idx :
                              q.jmp_pc_req_valid_reg ? q.jmp_pc_req_bits_reg :
                              xcpt0                  ? t.dec_uops[0].ftq_idx :
                                                       t.dec_uops[1].ftq_idx;

// io_ifu_redirect_pc
if (q.rob_flush_reg) {
  if (q.flush_typ & 1u) {
    out.io_ifu_redirect_pc = (q.flush_typ == 3u) ? q.evec_reg2 : in.csr__io_evec;
  } else {
    uint64_t flush_pc = ((in.io_ifu_get_pc_0_pc & ~63ull) + (uint64_t)q.flush_pc_lob_reg -
                         (q.flush_edge_inst_reg ? 2ull : 0ull)) & chisel::low_mask(40);
    out.io_ifu_redirect_pc = (q.flush_typ == 2u)
                               ? flush_pc
                               : ((flush_pc + (q.flush_is_rvc_reg ? 2ull : 4ull)) & chisel::low_mask(40));
  }
} else if (q.b2.pc_sel == boom::PC_PLUS4) {
  uint64_t b2_pc = (in.io_ifu_get_pc_1_pc & ~63ull) | (uint64_t)(q.b2.pc_lob & 0x3Fu);
  out.io_ifu_redirect_pc = (b2_pc + ((q.b2.is_rvc || q.b2.edge_inst) ? 2ull : 4ull)) & chisel::low_mask(40);
} else if (q.b2.cfi_type == boom::CFI_JALR) {
  out.io_ifu_redirect_pc = q.b2_jalr_target;
} else {
  uint64_t b2_pc = (in.io_ifu_get_pc_1_pc & ~63ull) | (uint64_t)(q.b2.pc_lob & 0x3Fu);
  uint64_t off = sext64<21>(q.b2.target_offset);
  uint64_t adj = q.b2.edge_inst ? (~0ull << 1) : 0ull;
  out.io_ifu_redirect_pc = (b2_pc + off + adj) & chisel::low_mask(40);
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
// ph_2: 72 outputs depending on In_2
// 1. Complete dis_uops[1] & dispatch lane 1
boom::MicroOp& d1 = t.dis_uops[1];
d1.ldq_idx = in.io_lsu_dis_ldq_idx_1;
d1.stq_idx = in.io_lsu_dis_stq_idx_1;
d1.prs1 = (d1.lrs1_rtype == boom::RT_FLT) ? in.fp_rename_stage__io_ren2_uops_1_prs1 :
          (d1.lrs1_rtype == boom::RT_FIX ? in.rename_stage__io_ren2_uops_1_prs1 : d1.lrs1);
d1.prs2 = (d1.lrs2_rtype == boom::RT_FLT) ? in.fp_rename_stage__io_ren2_uops_1_prs2 : in.rename_stage__io_ren2_uops_1_prs2;
d1.prs3 = in.fp_rename_stage__io_ren2_uops_1_prs3;
d1.stale_pdst = (d1.dst_rtype == boom::RT_FLT) ? in.fp_rename_stage__io_ren2_uops_1_stale_pdst : in.rename_stage__io_ren2_uops_1_stale_pdst;
d1.prs1_busy = ((in.rename_stage__io_ren2_uops_1_prs1_busy && d1.lrs1_rtype == boom::RT_FIX) ||
                (in.fp_rename_stage__io_ren2_uops_1_prs1_busy && d1.lrs1_rtype == boom::RT_FLT)) ? 1u : 0u;
d1.prs2_busy = ((in.rename_stage__io_ren2_uops_1_prs2_busy && d1.lrs2_rtype == boom::RT_FIX) ||
                (in.fp_rename_stage__io_ren2_uops_1_prs2_busy && d1.lrs2_rtype == boom::RT_FLT)) ? 1u : 0u;
d1.prs3_busy = (in.fp_rename_stage__io_ren2_uops_1_prs3_busy && d1.frs3_en) ? 1u : 0u;

bool dis_v0 = (t.dis_valids_mask & 1u) != 0u;
bool dis_v1 = (t.dis_valids_mask & 2u) != 0u;
bool redirect_flush = q.rob_flush_reg || (q.b2.mispredict && !q.rob_flush_reg) ||
                      in.rob__io_flush_frontend || (t.b1_mispredict_mask != 0u);
bool disable_ooo = chisel::bit(in.csr__io_customCSRs_0_value, 3);
bool wait_empty_1 = (d1.is_unique || disable_ooo) && (!in.rob__io_empty || !in.io_lsu_fencei_rdy || dis_v0);
bool disp_rdy1 = in.mem_issue_unit__io_dis_uops_1_ready && in.int_issue_unit__io_dis_uops_1_ready && in.FpPipeline__io_dis_uops_1_ready;
bool dis_prior_unique = dis_v0 && t.dis_uops[0].is_unique;

bool dis_stall_1 = (t.dis_stall_0 != 0u) || (dis_v1 && (
  !in.rob__io_ready || in.rename_stage__io_ren_stalls_1 || in.fp_rename_stage__io_ren_stalls_1 ||
  (in.io_lsu_ldq_full_1 && d1.uses_ldq) || (in.io_lsu_stq_full_1 && d1.uses_stq) ||
  !disp_rdy1 || wait_empty_1 || dis_prior_unique ||
  (t.b1_mispredict_mask != 0u) || q.b2.mispredict || redirect_flush));
uint8_t dis_fire1 = (dis_v1 && !dis_stall_1) ? 1u : 0u;
t.dis_fire_mask |= (dis_fire1 << 1);
t.dis_ready = dis_stall_1 ? 0u : 1u;

out.rob__io_enq_partial_stall = dis_stall_1 ? 1u : 0u;
out.rename_stage__io_dis_ready = t.dis_ready;
out.fp_rename_stage__io_dis_ready = t.dis_ready;
out.rename_stage__io_dis_fire_1 = dis_fire1;
out.fp_rename_stage__io_dis_fire_1 = dis_fire1;
out.rob__io_enq_valids_1 = dis_fire1;
out.io_lsu_dis_uops_1_valid = dis_fire1;
out.mem_issue_unit__io_dis_uops_1_valid = (dis_fire1 && ((d1.iq_type & boom::IQT_MEM) != 0u)) ? 1u : 0u;
out.int_issue_unit__io_dis_uops_1_valid = (dis_fire1 && ((d1.iq_type & boom::IQT_INT) != 0u)) ? 1u : 0u;
out.FpPipeline__io_dis_uops_1_valid     = (dis_fire1 && ((d1.iq_type & boom::IQT_FP) != 0u)) ? 1u : 0u;

// dis_uops[1] Out_2 fields
out.FpPipeline__io_dis_uops_1_bits_ldq_idx = d1.ldq_idx;
out.FpPipeline__io_dis_uops_1_bits_prs1 = d1.prs1;
out.FpPipeline__io_dis_uops_1_bits_prs1_busy = d1.prs1_busy;
out.FpPipeline__io_dis_uops_1_bits_prs2 = d1.prs2;
out.FpPipeline__io_dis_uops_1_bits_prs2_busy = d1.prs2_busy;
out.FpPipeline__io_dis_uops_1_bits_prs3 = d1.prs3;
out.FpPipeline__io_dis_uops_1_bits_prs3_busy = d1.prs3_busy;
out.FpPipeline__io_dis_uops_1_bits_stale_pdst = d1.stale_pdst;
out.FpPipeline__io_dis_uops_1_bits_stq_idx = d1.stq_idx;

out.int_issue_unit__io_dis_uops_1_bits_ldq_idx = d1.ldq_idx;
out.int_issue_unit__io_dis_uops_1_bits_prs1 = d1.prs1;
out.int_issue_unit__io_dis_uops_1_bits_prs1_busy = d1.prs1_busy;
out.int_issue_unit__io_dis_uops_1_bits_prs2 = d1.prs2;
out.int_issue_unit__io_dis_uops_1_bits_prs2_busy = d1.prs2_busy;
out.int_issue_unit__io_dis_uops_1_bits_prs3 = d1.prs3;
out.int_issue_unit__io_dis_uops_1_bits_stale_pdst = d1.stale_pdst;
out.int_issue_unit__io_dis_uops_1_bits_stq_idx = d1.stq_idx;

out.mem_issue_unit__io_dis_uops_1_bits_ldq_idx = d1.ldq_idx;
out.mem_issue_unit__io_dis_uops_1_bits_prs1 = d1.prs1;
out.mem_issue_unit__io_dis_uops_1_bits_prs1_busy = d1.prs1_busy;
out.mem_issue_unit__io_dis_uops_1_bits_prs2 = d1.prs2;
out.mem_issue_unit__io_dis_uops_1_bits_prs2_busy = d1.prs2_busy;
out.mem_issue_unit__io_dis_uops_1_bits_prs3 = d1.prs3;
out.mem_issue_unit__io_dis_uops_1_bits_stale_pdst = d1.stale_pdst;
out.mem_issue_unit__io_dis_uops_1_bits_stq_idx = d1.stq_idx;

out.io_lsu_dis_uops_1_bits_prs1 = d1.prs1;
out.io_lsu_dis_uops_1_bits_prs1_busy = d1.prs1_busy;
out.io_lsu_dis_uops_1_bits_prs2 = d1.prs2;
out.io_lsu_dis_uops_1_bits_prs2_busy = d1.prs2_busy;
out.io_lsu_dis_uops_1_bits_prs3_busy = d1.prs3_busy;
out.io_lsu_dis_uops_1_bits_stale_pdst = d1.stale_pdst;
out.rob__io_enq_uops_1_stale_pdst = d1.stale_pdst;

// 2. Decode fires & br_mask[1]
bool xcpt_stall = (t.dec_xcpts_mask != 0u) && (t.xcpt_pc_req_ready == 0u);
bool dec_stall_common = dis_stall_1 || in.rob__io_commit_rollback || xcpt_stall ||
                        (t.b1_mispredict_mask != 0u) || q.b2.mispredict || redirect_flush;
bool dec_v0 = (t.dec_valids_mask & 1u) != 0u;
bool dec_v1 = (t.dec_valids_mask & 2u) != 0u;
bool dec_stall_0 = dec_v0 && (dec_stall_common || ((t.dec_is_full_mask & 1u) != 0u));
bool dec_fire_0  = dec_v0 && !dec_stall_0;
bool dec_stall_1 = dec_stall_0 || (dec_v1 && (dec_stall_common || ((t.dec_is_full_mask & 2u) != 0u)));
bool dec_ready   = dec_v1 && !dec_stall_1;

t.dec_fire_mask = (dec_fire_0 ? 1u : 0u) | (dec_ready ? 2u : 0u);
t.dec_ready = dec_ready ? 1u : 0u;
out.io_ifu_fetchpacket_ready = t.dec_ready;
out.rename_stage__io_dec_fire_0 = dec_fire_0 ? 1u : 0u;
out.rename_stage__io_dec_fire_1 = t.dec_ready;

bool will_fire_0 = dec_fire_0 && ((t.dec_is_branch_mask & 1u) != 0u);
uint16_t br_mask_1 = ((will_fire_0 ? (uint16_t)brmask_alloc_onehot(q.branch_mask) : 0u) | q.branch_mask) &
                     ~t.b1_resolve_mask;
t.dec_uops[1].br_mask = br_mask_1;
out.rename_stage__io_dec_uops_1_br_mask = br_mask_1;

// 3. Fast wakeups (ports 1 & 3)
bool fast_wk0 = in.int_issue_unit__io_iss_valids_0 &&
                in.int_issue_unit__io_iss_uops_0_bypassable &&
                (in.int_issue_unit__io_iss_uops_0_dst_rtype == boom::RT_FIX) &&
                in.int_issue_unit__io_iss_uops_0_ldst_val &&
                !(in.io_lsu_ld_miss && (in.int_issue_unit__io_iss_uops_0_iw_p1_poisoned ||
                                        in.int_issue_unit__io_iss_uops_0_iw_p2_poisoned));
bool fast_wk1 = in.int_issue_unit__io_iss_valids_1 &&
                in.int_issue_unit__io_iss_uops_1_bypassable &&
                (in.int_issue_unit__io_iss_uops_1_dst_rtype == boom::RT_FIX) &&
                in.int_issue_unit__io_iss_uops_1_ldst_val &&
                !(in.io_lsu_ld_miss && (in.int_issue_unit__io_iss_uops_1_iw_p1_poisoned ||
                                        in.int_issue_unit__io_iss_uops_1_iw_p2_poisoned));
out.int_issue_unit__io_wakeup_ports_1_valid = fast_wk0 ? 1u : 0u;
out.int_issue_unit__io_wakeup_ports_3_valid = fast_wk1 ? 1u : 0u;
out.mem_issue_unit__io_wakeup_ports_1_valid = fast_wk0 ? 1u : 0u;
out.mem_issue_unit__io_wakeup_ports_3_valid = fast_wk1 ? 1u : 0u;
out.rename_stage__io_wakeups_1_valid = fast_wk0 ? 1u : 0u;
out.rename_stage__io_wakeups_3_valid = fast_wk1 ? 1u : 0u;

// 4. memExeUnit ll_fresp -> FpPipeline__io_ll_wports_0
boom::MicroOp ll_fresp_uop{};
BoomCore_glue_io::load_io_lsu_exe_0_fresp_bits_uop(in, ll_fresp_uop);
out.FpPipeline__io_ll_wports_0_valid = in.io_lsu_exe_0_fresp_valid;
out.FpPipeline__io_ll_wports_0_bits_data = in.io_lsu_exe_0_fresp_bits_data;
BoomCore_glue_io::store_FpPipeline__io_ll_wports_0_bits_uop(out, ll_fresp_uop);

// 5. ll_wbarb bits (Arbiter2_ExeUnitResp_2) & FpPipeline__io_to_int_ready
bool arb_in0_v = in.io_lsu_exe_0_iresp_valid;
out.FpPipeline__io_to_int_ready = arb_in0_v ? 0u : 1u;

uint8_t arb_pdst = arb_in0_v ? in.io_lsu_exe_0_iresp_bits_uop_pdst : in.FpPipeline__io_to_int_bits_uop_pdst;
uint8_t arb_rob  = arb_in0_v ? in.io_lsu_exe_0_iresp_bits_uop_rob_idx : in.FpPipeline__io_to_int_bits_uop_rob_idx;
uint8_t arb_rt   = arb_in0_v ? in.io_lsu_exe_0_iresp_bits_uop_dst_rtype : in.FpPipeline__io_to_int_bits_uop_dst_rtype;
uint8_t arb_amo  = arb_in0_v ? in.io_lsu_exe_0_iresp_bits_uop_is_amo : in.FpPipeline__io_to_int_bits_uop_is_amo;
uint8_t arb_stq  = arb_in0_v ? in.io_lsu_exe_0_iresp_bits_uop_uses_stq : in.FpPipeline__io_to_int_bits_uop_uses_stq;
uint8_t arb_pred = arb_in0_v ? 0u : in.FpPipeline__io_to_int_bits_predicated;

t.ll_wbarb_out_dst_rtype = arb_rt;
t.ll_wbarb_out_pdst = arb_pdst;
t.ll_wbarb_out_is_amo = arb_amo;
t.ll_wbarb_out_uses_stq = arb_stq;
t.ll_wbarb_out_data = arb_in0_v ? in.io_lsu_exe_0_iresp_bits_data : in.FpPipeline__io_to_int_bits_data;

out.int_issue_unit__io_wakeup_ports_0_bits_pdst = arb_pdst;
out.mem_issue_unit__io_wakeup_ports_0_bits_pdst = arb_pdst;
out.rename_stage__io_wakeups_0_bits_uop_pdst = arb_pdst;
out.rename_stage__io_wakeups_0_bits_uop_dst_rtype = arb_rt;
out.rob__io_wb_resps_0_bits_uop_pdst = arb_pdst;
out.rob__io_wb_resps_0_bits_uop_rob_idx = arb_rob;
out.rob__io_wb_resps_0_bits_predicated = arb_pred;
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
// ph_3: 4 outputs depending on In_3
bool arb_out_v = in.io_lsu_exe_0_iresp_valid || in.FpPipeline__io_to_int_valid;
t.ll_wbarb_out_valid = arb_out_v ? 1u : 0u;
bool int_wk0 = arb_out_v && (t.ll_wbarb_out_dst_rtype == boom::RT_FIX);
out.int_issue_unit__io_wakeup_ports_0_valid = int_wk0 ? 1u : 0u;
out.mem_issue_unit__io_wakeup_ports_0_valid = int_wk0 ? 1u : 0u;
out.rename_stage__io_wakeups_0_valid = int_wk0 ? 1u : 0u;
out.rob__io_wb_resps_0_valid = (arb_out_v && !(t.ll_wbarb_out_uses_stq && !t.ll_wbarb_out_is_amo)) ? 1u : 0u;
    // <<< END OF YOUR PHASE 3 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// ph_next: update BoomCore, BranchMaskGenerationLogic, iregfile, RegisterRead_1 registers
// (d == q on entry; read q, write d, never write t)

// 1. Branch resolution pipeline registers (unreset)
boom::MicroOp br0_uop{}, br1_uop{};
BoomCore_glue_io::load_alu_exe_unit__io_brinfo_uop(in, br0_uop);
BoomCore_glue_io::load_alu_exe_unit_1__io_brinfo_uop(in, br1_uop);

auto fill_brinfo = [](Q::BrResInfoReg& dst, bool valid, uint8_t mispredict, uint8_t taken,
                      uint8_t cfi_type, uint8_t pc_sel, uint32_t target_offset, const boom::MicroOp& u) {
  dst.valid = valid ? 1u : 0u;
  dst.mispredict = mispredict;
  dst.taken = taken;
  dst.cfi_type = cfi_type;
  dst.pc_sel = pc_sel;
  dst.target_offset = target_offset;
  dst.is_rvc = u.is_rvc;
  dst.br_mask = u.br_mask;
  dst.br_tag = u.br_tag;
  dst.ftq_idx = u.ftq_idx;
  dst.edge_inst = u.edge_inst;
  dst.pc_lob = u.pc_lob;
  dst.rob_idx = u.rob_idx;
  dst.ldq_idx = u.ldq_idx;
  dst.stq_idx = u.stq_idx;
};

fill_brinfo(d.brinfos.at(0),
            in.alu_exe_unit__io_brinfo_valid && !in.rob__io_flush_valid,
            in.alu_exe_unit__io_brinfo_mispredict, in.alu_exe_unit__io_brinfo_taken,
            in.alu_exe_unit__io_brinfo_cfi_type, in.alu_exe_unit__io_brinfo_pc_sel,
            in.alu_exe_unit__io_brinfo_target_offset, br0_uop);
fill_brinfo(d.brinfos.at(1),
            in.alu_exe_unit_1__io_brinfo_valid && !in.rob__io_flush_valid,
            in.alu_exe_unit_1__io_brinfo_mispredict, in.alu_exe_unit_1__io_brinfo_taken,
            in.alu_exe_unit_1__io_brinfo_cfi_type, in.alu_exe_unit_1__io_brinfo_pc_sel,
            in.alu_exe_unit_1__io_brinfo_target_offset, br1_uop);

d.b2 = t.oldest_misp;
d.b2.mispredict = t.oldest_misp_val;
d.b2.br_mask = t.oldest_misp.br_mask & ~t.b1_resolve_mask;
d.b2_jalr_target = q.b2_jalr_target_reg;
d.b2_jalr_target_reg = in.alu_exe_unit__io_brinfo_jalr_target;

// 2. Perf counters (unreset)
uint64_t ev[6] = {
  in.csr__io_counters_0_eventSel, in.csr__io_counters_1_eventSel,
  in.csr__io_counters_2_eventSel, in.csr__io_counters_3_eventSel,
  in.csr__io_counters_4_eventSel, in.csr__io_counters_5_eventSel
};
for (int c = 0; c < 6; ++c) {
  d.csr_counters_inc_reg.at(c) = eval_perf_counter(
    ev[c], in.rob__io_com_xcpt_valid, in.rob__io_flush_valid, q.b2,
    in.io_ifu_perf_acquire, in.io_lsu_perf_acquire, in.io_lsu_perf_release,
    in.io_ifu_perf_tlbMiss, in.io_lsu_perf_tlbMiss, in.io_ptw_perf_l2miss);
}

// 3. IFU / Redirect / SFence / Decode&Dispatch helper regs (unreset except dec_finished_mask & sat_counter)
d.io_ifu_flush_icache_reg_0 = ((t.dec_valids_mask & 1u) && t.dec_uops[0].is_jalr && in.csr__io_status_debug) ? 1u : 0u;
d.io_ifu_flush_icache_reg_1 = ((t.dec_valids_mask & 2u) && t.dec_uops[1].is_jalr && in.csr__io_status_debug) ? 1u : 0u;
d.rob_flush_reg = in.rob__io_flush_valid;
d.flush_typ = in.rob__io_flush_bits_flush_typ;
d.evec_reg1 = in.csr__io_evec;
d.evec_reg2 = q.evec_reg1;
d.flush_pc_lob_reg = in.rob__io_flush_bits_pc_lob;
d.flush_edge_inst_reg = in.rob__io_flush_bits_edge_inst;
d.flush_is_rvc_reg = in.rob__io_flush_bits_is_rvc;
d.flush_ftq_idx_reg = in.rob__io_flush_bits_ftq_idx;

d.sfence_reg_valid = t.mem_exe_sfence_valid;
d.sfence_reg_rs1   = t.mem_exe_sfence_rs1;
d.sfence_reg_rs2   = t.mem_exe_sfence_rs2;
d.sfence_reg_addr  = t.mem_exe_sfence_addr;

d.jmp_pc_req_valid_reg = (in.int_issue_unit__io_iss_valids_0 && in.int_issue_unit__io_iss_uops_0_fu_code == kFU_JMP) ? 1u : 0u;
d.jmp_pc_req_bits_reg  = in.int_issue_unit__io_iss_uops_0_ftq_idx;

bool dis_f0 = (t.dis_fire_mask & 1u) != 0u;
bool dis_f1 = ((t.dis_fire_mask >> 1) & 1u) != 0u;
d.sys_pc2epc_commit_reg = ((dis_f0 || dis_f1) &&
                           (dis_f0 ? t.dis_uops[0].is_sys_pc2epc : t.dis_uops[1].is_sys_pc2epc)) ? 1u : 0u;
d.dis_ftq_idx_reg = in.rename_stage__io_ren2_mask_0 ? t.dis_uops[0].ftq_idx : t.dis_uops[1].ftq_idx;

bool loads_sat = in.mem_issue_unit__io_iss_valids_0 && in.mem_issue_unit__io_iss_uops_0_uses_ldq;
d.pause_mem_reg = loads_sat ? 1u : 0u;
d.int_fu_mask_0 = (in.int_issue_unit__io_iss_valids_0 && ((in.int_issue_unit__io_iss_uops_0_fu_code & kFU_DIV) != 0u)) ? 0x3EFu : 0x3FFu;
d.int_fu_mask_1 = (in.int_issue_unit__io_iss_valids_1 && ((in.int_issue_unit__io_iss_uops_1_fu_code & kFU_DIV) != 0u)) ? 0x3EFu : 0x3FFu;

// 4. CSR retire / exception / tval (unreset)
d.csr_retire_reg = (in.rob__io_commit_arch_valids_0 ? 1u : 0u) + (in.rob__io_commit_arch_valids_1 ? 1u : 0u);
d.csr_exception_reg = in.rob__io_com_xcpt_valid;
d.csr_pc_lob_reg = in.rob__io_com_xcpt_bits_pc_lob;
d.csr_edge_inst_reg = in.rob__io_com_xcpt_bits_edge_inst;
d.csr_cause_reg = in.rob__io_com_xcpt_bits_cause;
uint64_t badv = in.rob__io_com_xcpt_bits_badvaddr;
uint64_t badv_hi = badv >> 39;
bool badv_canon = (badv_hi == 0ull) || (badv_hi == 0x1FFFFFFull);
bool tval_msb = badv_canon ? chisel::bit(badv, 39) : !chisel::bit(badv, 38);
d.csr_tval_reg = ((tval_msb ? 1ull : 0ull) << 39) | (badv & chisel::low_mask(39));

// 5. Reset-sensitive BoomCore & BranchMaskGenerationLogic state
bool redirect_flush = q.rob_flush_reg || (q.b2.mispredict && !q.rob_flush_reg) ||
                      in.rob__io_flush_frontend || (t.b1_mispredict_mask != 0u);
if (in.reset) {
  d.dec_finished_mask = 0u;
  d.saturating_loads_counter = 0u;
  d.branch_mask = 0u;
} else {
  d.dec_finished_mask = (t.dec_ready || redirect_flush) ? 0u : (t.dec_fire_mask | q.dec_finished_mask);
  d.saturating_loads_counter = loads_sat ? ((q.saturating_loads_counter + 1u) & 0x1Fu) : 0u;
  if (q.rob_flush_reg) {
    d.branch_mask = 0u;
  } else {
    bool is_br_0 = !(q.dec_finished_mask & 1u) && allocate_brtag(t.dec_uops[0]);
    bool dec_f0 = (t.dec_fire_mask & 1u) != 0u;
    bool dec_f1 = ((t.dec_fire_mask >> 1) & 1u) != 0u;
    bool wf0 = dec_f0 && allocate_brtag(t.dec_uops[0]);
    bool wf1 = dec_f1 && allocate_brtag(t.dec_uops[1]);
    uint16_t gen_brmask = (is_br_0 ? (uint16_t)brmask_alloc_onehot(q.branch_mask) : 0u) | q.branch_mask;
    uint16_t gen0 = (wf0 ? (uint16_t)brmask_alloc_onehot(q.branch_mask) : 0u) | q.branch_mask;
    uint16_t gen1 = (wf1 ? (uint16_t)brmask_alloc_onehot(gen_brmask) : 0u) | gen0;
    d.branch_mask = gen1 & ~t.b1_resolve_mask & (q.b2.mispredict ? q.b2.br_mask : 0xFFFu);
  }
}

// 6. iregfile (RegisterFileSynthesizable_1 + regfile_80x64)
boom::MicroOp iss_uops[3]{};
BoomCore_glue_io::load_mem_issue_unit__io_iss_uops_0(in, iss_uops[0]);
BoomCore_glue_io::load_int_issue_unit__io_iss_uops_0(in, iss_uops[1]);
BoomCore_glue_io::load_int_issue_unit__io_iss_uops_1(in, iss_uops[2]);

bool iss_valids[3] = {
  in.mem_issue_unit__io_iss_valids_0 && !(in.io_lsu_ld_miss && (iss_uops[0].iw_p1_poisoned || iss_uops[0].iw_p2_poisoned)),
  in.int_issue_unit__io_iss_valids_0 && !(in.io_lsu_ld_miss && (iss_uops[1].iw_p1_poisoned || iss_uops[1].iw_p2_poisoned)),
  in.int_issue_unit__io_iss_valids_1 && !(in.io_lsu_ld_miss && (iss_uops[2].iw_p1_poisoned || iss_uops[2].iw_p2_poisoned))
};

for (int w = 0; w < 3; ++w) {
  d.irf_read_addrs.at(2 * w)     = iss_uops[w].prs1;
  d.irf_read_addrs.at(2 * w + 1) = iss_uops[w].prs2;
}

uint64_t wp1_d = in.alu_exe_unit__io_iresp_bits_data;
uint64_t wp2_d = (in.alu_exe_unit_1__io_iresp_bits_uop_ctrl_csr_cmd != 0u)
                   ? in.csr__io_rw_rdata
                   : in.alu_exe_unit_1__io_iresp_bits_data;
RfWPort wports[3] = {
  { t.ll_wbarb_out_valid && (t.ll_wbarb_out_dst_rtype == boom::RT_FIX),
    t.ll_wbarb_out_pdst,
    t.ll_wbarb_out_data },
  { in.alu_exe_unit__io_iresp_valid && (in.alu_exe_unit__io_iresp_bits_uop_dst_rtype == boom::RT_FIX),
    in.alu_exe_unit__io_iresp_bits_uop_pdst,
    wp1_d },
  { in.alu_exe_unit_1__io_iresp_valid && (in.alu_exe_unit_1__io_iresp_bits_uop_dst_rtype == boom::RT_FIX),
    in.alu_exe_unit_1__io_iresp_bits_uop_pdst,
    wp2_d }
};

// Write regfile in exact W0 (wp2), W1 (wp1), W2 (wp0) order of regfile_80x64
for (int wp = 2; wp >= 0; --wp) {
  if (wports[wp].valid && wports[wp].addr < boom_cfg::kNumIntPhysRegisters) {
    d.irf.write(wports[wp].addr, wports[wp].data);
  }
}

uint64_t rf_data[6];
for (int p = 0; p < 6; ++p) {
  rf_data[p] = eval_irf_read_port(q, q.irf_read_addrs[p], wports);
}

// 7. RegisterRead_1 stage (rrd_* -> exe_reg_* and iss_* -> rrd_*)
uint64_t bp0_d = in.alu_exe_unit__io_bypass_0_bits_data;
uint64_t bp1_d = in.alu_exe_unit__io_bypass_1_bits_data;
uint64_t bp2_d = in.alu_exe_unit__io_bypass_2_bits_data;
uint64_t bp3_d = in.alu_exe_unit_1__io_bypass_0_bits_data;
BypassPort bypass[4] = {
  { in.alu_exe_unit__io_bypass_0_valid != 0u, in.alu_exe_unit__io_bypass_0_bits_uop_dst_rtype,
    in.alu_exe_unit__io_bypass_0_bits_uop_pdst, bp0_d },
  { in.alu_exe_unit__io_bypass_1_valid != 0u, in.alu_exe_unit__io_bypass_1_bits_uop_dst_rtype,
    in.alu_exe_unit__io_bypass_1_bits_uop_pdst, bp1_d },
  { in.alu_exe_unit__io_bypass_2_valid != 0u, in.alu_exe_unit__io_bypass_2_bits_uop_dst_rtype,
    in.alu_exe_unit__io_bypass_2_bits_uop_pdst, bp2_d },
  { in.alu_exe_unit_1__io_bypass_0_valid != 0u, in.alu_exe_unit_1__io_bypass_0_bits_uop_dst_rtype,
    in.alu_exe_unit_1__io_bypass_0_bits_uop_pdst, bp3_d }
};

uint8_t next_exe_valids = 0u;
uint8_t next_rrd_valids = 0u;
uint8_t next_rs1_zero = 0u;
uint8_t next_rs2_zero = 0u;

for (int w = 0; w < 3; ++w) {
  // Stage 2: rrd -> exe_reg
  const boom::MicroOp& ru = q.rrd_uops[w];
  bool rrd_v = ((q.rrd_valids_mask >> w) & 1u) != 0u;
  bool rrd_kill = (q.rob_flush_reg != 0u) || ((t.b1_mispredict_mask & ru.br_mask) != 0u);
  if (!in.reset && rrd_v && !rrd_kill) {
    next_exe_valids |= (uint8_t)(1u << w);
  }
  boom::MicroOp next_eu = rrd_kill ? make_null_uop() : ru;
  next_eu.br_mask = ru.br_mask & ~t.b1_resolve_mask;
  d.exe_reg_uops.at(w) = next_eu;

  d.exe_reg_rs1_data.at(w) = resolve_rrd_rs(
    ru.prs1, ru.lrs1_rtype, ((q.rrd_rs1_zero_mask >> w) & 1u) != 0u, rf_data[2 * w], bypass);
  d.exe_reg_rs2_data.at(w) = resolve_rrd_rs(
    ru.prs2, ru.lrs2_rtype, ((q.rrd_rs2_zero_mask >> w) & 1u) != 0u, rf_data[2 * w + 1], bypass);

  // Stage 1: iss -> rrd (RegisterReadDecode)
  boom::MicroOp dec_rrd = rrd_decode_uop(
    iss_uops[w],
    w == 1, // has_jmp
    w == 0, // has_mem
    w != 0, // has_muld
    w == 2  // has_csr
  );
  if (iss_valids[w] && ((t.b1_mispredict_mask & dec_rrd.br_mask) == 0u)) {
    next_rrd_valids |= (uint8_t)(1u << w);
  }
  dec_rrd.br_mask &= ~t.b1_resolve_mask;
  d.rrd_uops.at(w) = dec_rrd;

  if (iss_uops[w].prs1 == 0u) next_rs1_zero |= (uint8_t)(1u << w);
  if (iss_uops[w].prs2 == 0u) next_rs2_zero |= (uint8_t)(1u << w);
}
d.exe_reg_valids_mask = next_exe_valids;
d.rrd_valids_mask = next_rrd_valids;
d.rrd_rs1_zero_mask = next_rs1_zero;
d.rrd_rs2_zero_mask = next_rs2_zero;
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
