// PreDecodeStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module PreDecodeStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/PreDecodeStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/PreDecodeStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/PreDecodeStage_io.h"
struct PreDecodeStage {
  using In = PreDecodeStage_In; using Out = PreDecodeStage_Out; using Care = PreDecodeStage_Care; using Out_S = PreDecodeStage_Out_S;
  using In_0 = PreDecodeStage_In_0; using Out_0 = PreDecodeStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// Pipeline/PreDecodeStage.sv:23 pipeReg: packed fetch-to-predecode entries.
llmcpp::DArr<llmcpp::u128, rsd_cfg::DECODE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// The decoder is combinational; no values need to cross phase boundaries.
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// Decoder.sv and PreDecodeStage.sv.  ph_state reports registered emptiness;
// ph_0 decodes both registered instructions, and ph_next clocks pipeReg.
// The enabled configuration has FP, Zba, Zicond and Zicfilp, full-width PCs,
// and a separate complex multiply/divide pipeline.

// Fixed instruction and micro-op encodings from OpFormat.sv and MicroOp.sv.
enum Encoding : uint32_t {
  COND_EQ = 0, COND_NE = 1, COND_AL = 2, COND_LT = 4,
  COND_GE = 5, COND_LTU = 6, COND_GEU = 7,
  MOP_TYPE_INT = 0, MOP_TYPE_COMPLEX = 1, MOP_TYPE_MEM = 2, MOP_TYPE_FP = 3,
  INT_MOP_TYPE_ALU = 0, INT_MOP_TYPE_SHIFT = 1, INT_MOP_TYPE_BR = 2,
  INT_MOP_TYPE_RIJ = 3, INT_MOP_TYPE_LPL_CHECK = 4,
  COMPLEX_MOP_TYPE_MUL = 0, COMPLEX_MOP_TYPE_DIV = 1,
  MEM_MOP_TYPE_LOAD = 0, MEM_MOP_TYPE_STORE = 1, MEM_MOP_TYPE_CSR = 4,
  MEM_MOP_TYPE_FENCE = 5, MEM_MOP_TYPE_ENV = 6, MEM_MOP_TYPE_ZAAMO = 7,
  FP_MOP_TYPE_ADD = 0, FP_MOP_TYPE_MUL = 1, FP_MOP_TYPE_DIV = 2,
  FP_MOP_TYPE_SQRT = 3, FP_MOP_TYPE_FMA = 4, FP_MOP_TYPE_OTHER = 5,
  OOT_REG = 0, OOT_IMM = 1, OOT_PC = 2,
  OP_FUNCT3_ADD_SUB = 0, OP_FUNCT3_SLL = 1, OP_FUNCT3_SLT = 2,
  OP_FUNCT3_SLTU = 3, OP_FUNCT3_EOR = 4, OP_FUNCT3_SRL_SRA = 5,
  OP_FUNCT3_OR = 6, OP_FUNCT3_AND = 7,
  OP_FUNCT7_ADD = 0x00, OP_FUNCT7_SUB = 0x20,
  SHIFT_FUNCT7_SRL = 0x00, SHIFT_FUNCT7_SRA = 0x20, RV32M_FUNCT7_ALL = 0x01,
  AC_ADD = 0, AC_SUB = 1, AC_SLT = 2, AC_SLTU = 3, AC_EOR = 4,
  AC_ORR = 6, AC_AND = 7, AC_EQZ = 8, AC_NEZ = 9,
  AC_SH1ADD = 10, AC_SH2ADD = 11, AC_SH3ADD = 12,
  SOT_IMM_SHIFT = 0, SOT_REG_SHIFT = 1,
  ST_LSL = 0, ST_LSR = 1, ST_ASR = 2, ST_ROR = 3,
  RISCV_IMM_R = 0, RISCV_IMM_I = 1, RISCV_IMM_S = 2, RISCV_IMM_U = 3,
  MEM_ACCESS_SIZE_BYTE = 0, MEM_ACCESS_SIZE_HALF_WORD = 1, MEM_ACCESS_SIZE_WORD = 2,
  MEM_FUNCT3_SIGNED_BYTE = 0, MEM_FUNCT3_SIGNED_HALF_WORD = 1,
  MEM_FUNCT3_WORD = 2, MEM_FUNCT3_UNSIGNED_BYTE = 4,
  MEM_FUNCT3_UNSIGNED_HALF_WORD = 5,
  MEM_ZAAMO_SWAP = 0, MEM_ZAAMO_ADD = 1, MEM_ZAAMO_XOR = 2,
  MEM_ZAAMO_AND = 3, MEM_ZAAMO_OR = 4, MEM_ZAAMO_MIN = 5,
  MEM_ZAAMO_MAX = 6, MEM_ZAAMO_MINU = 7, MEM_ZAAMO_MAXU = 8,
  RVA_FUNCT5_AMOADD = 0x00, RVA_FUNCT5_AMOSWAP = 0x01,
  RVA_FUNCT5_LR = 0x02, RVA_FUNCT5_SC = 0x03, RVA_FUNCT5_AMOXOR = 0x04,
  RVA_FUNCT5_AMOOR = 0x08, RVA_FUNCT5_AMOAND = 0x0c,
  RVA_FUNCT5_AMOMIN = 0x10, RVA_FUNCT5_AMOMAX = 0x14,
  RVA_FUNCT5_AMOMINU = 0x18, RVA_FUNCT5_AMOMAXU = 0x1c,
  AC_MUL = 0, AC_MULH = 1, AC_MULHSU = 2, AC_MULHU = 3,
  AC_DIV = 0, AC_DIVU = 1, AC_REM = 2, AC_REMU = 3,
  MISC_MEM_FUNCT3_FENCE = 0, MISC_MEM_FUNCT3_FENCE_I = 1,
  SYSTEM_FUNCT3_PRIV = 0, SYSTEM_FUNCT3_CSR_RW = 1,
  SYSTEM_FUNCT3_CSR_RS = 2, SYSTEM_FUNCT3_CSR_RC = 3,
  SYSTEM_FUNCT3_UNDEFINED = 4, SYSTEM_FUNCT3_CSR_RW_I = 5,
  SYSTEM_FUNCT3_CSR_RS_I = 6, SYSTEM_FUNCT3_CSR_RC_I = 7,
  SYSTEM_FUNCT12_ECALL = 0x000, SYSTEM_FUNCT12_EBREAK = 0x001,
  SYSTEM_FUNCT12_SRET = 0x102, SYSTEM_FUNCT12_MRET = 0x302,
  SYSTEM_FUNCT12_WFI = 0x105,
  CSR_WRITE = 1, CSR_SET = 2, CSR_CLEAR = 3,
  ENV_CALL = 0, ENV_BREAK = 1, ENV_SRET = 2, ENV_MRET = 3,
  ENV_INSN_ILLEGAL = 4, ENV_INSN_VIOLATION = 5,
  FC_ADD = 0, FC_SUB = 1, FC_MUL = 2, FC_DIV = 3, FC_SQRT = 4,
  FC_SGNJ = 5, FC_SGNJN = 6, FC_SGNJX = 7, FC_FMIN = 8, FC_FMAX = 9,
  FC_FCVT_WS = 10, FC_FCVT_WUS = 11, FC_FMV_XW = 12,
  FC_FEQ = 13, FC_FLT = 14, FC_FLE = 15, FC_FCLASS = 16,
  FC_FCVT_SW = 17, FC_FCVT_SWU = 18, FC_FMV_WX = 19,
  FC_FMADD = 20, FC_FMSUB = 21, FC_FNMSUB = 22, FC_FNMADD = 23,
  RV32F_FUNCT7_FADD = 0x00, RV32F_FUNCT7_FSUB = 0x04,
  RV32F_FUNCT7_FMUL = 0x08, RV32F_FUNCT7_FDIV = 0x0c,
  RV32F_FUNCT7_FSGNJ = 0x10, RV32F_FUNCT7_FMIN_FMAX = 0x14,
  RV32F_FUNCT7_FSQRT = 0x2c, RV32F_FUNCT7_FEQ_FLT_FLE = 0x50,
  RV32F_FUNCT7_FCVT_WS = 0x60, RV32F_FUNCT7_FCVT_SW = 0x68,
  RV32F_FUNCT7_FCLASS_FMV_XW = 0x70, RV32F_FUNCT7_FMV_WX = 0x78,
  FSGNJ_FUNCT3_FSGNJ = 0, FSGNJ_FUNCT3_FSGNJN = 1, FSGNJ_FUNCT3_FSGNJX = 2,
  FMIN_FMAX_FUNCT3_FMIN = 0, FMIN_FMAX_FUNCT3_FMAX = 1,
  FCLASS_FMV_FUNCT3_FMV_XW = 0, FCLASS_FMV_FUNCT3_FCLASS = 1,
  FCMP_FLE = 0, FCMP_FLT = 1, FCMP_FEQ = 2,
  FCVT_FUNCT5_SIGNED = 0, FCVT_FUNCT5_UNSIGNED = 1,
  RM_RNE = 0, RM_RTZ = 1, RM_RDN = 2, RM_RUP = 3, RM_RMM = 4, RM_DYN = 7,
  ZBA_FUNCT7_SHADD = 0x10, ZICOND_FUNCT7_CZERO = 0x07,
  ZBA_FUCNT3_SH1ADD = 2, ZBA_FUCNT3_SH2ADD = 4, ZBA_FUCNT3_SH3ADD = 6,
  CZERO_FUCNT3_EQZ = 5, CZERO_FUNCT3_NEZ = 7,
  RISCV_LD = 0x03, RISCV_F_LD = 0x07, RISCV_MISC_MEM = 0x0f,
  RISCV_OP_IMM = 0x13, RISCV_AUIPC = 0x17, RISCV_ST = 0x23,
  RISCV_F_ST = 0x27, RISCV_AMO = 0x2f, RISCV_OP = 0x33,
  RISCV_LUI = 0x37, RISCV_F_FMADD = 0x43, RISCV_F_FMSUB = 0x47,
  RISCV_F_FNMSUB = 0x4b, RISCV_F_FNMADD = 0x4f, RISCV_F_OP = 0x53,
  RISCV_BR = 0x63, RISCV_JALR = 0x67, RISCV_JAL = 0x6f,
  RISCV_SYSTEM = 0x73,
  ZERO_REGISTER = 0, LINK_REGISTER = 1,
  TEMPORARY_REGISTER_0 = 5, TEMPORARY_REGISTER_2 = 7
};

struct DecodedInsn {
  rsd::OpInfo microOp{};
  rsd::InsnInfo insnInfo{};
};

LLMCPP_HELPER rsd::LRegNumPath logicalReg(uint8_t regNum, bool isFP = false) {
  rsd::LRegNumPath r{};
  r.regNum = regNum;
  r.isFP = isFP;
  return r;
}

// Decoder.sv:15-47 -- common result of EmitInvalidOp/ModifyMicroOp for slot 1.
LLMCPP_HELPER rsd::OpInfo newMicroOp(uint8_t mopType, uint8_t subType,
                                     uint8_t opTypeA, uint8_t opTypeB) {
  rsd::OpInfo op{};
  op.cond = COND_AL;
  op.mopType = mopType;
  op.mopSubType.bits_ = subType;
  op.opTypeA = opTypeA;
  op.opTypeB = opTypeB;
  op.opTypeC = OOT_IMM;
  op.valid = 1;
  op.last = 1;
  return op;
}

// OpFormat.sv:632-708 -- integer ALU selection shared by OP and OP-IMM.
LLMCPP_HELPER uint8_t decodeOpImmFunct3(uint8_t funct3) {
  switch (funct3) {
    case OP_FUNCT3_ADD_SUB: return AC_ADD;
    case OP_FUNCT3_SLT: return AC_SLT;
    case OP_FUNCT3_SLTU: return AC_SLTU;
    case OP_FUNCT3_EOR: return AC_EOR;
    case OP_FUNCT3_OR: return AC_ORR;
    default: return AC_AND;
  }
}
LLMCPP_HELPER uint8_t decodeOpFunct3(uint8_t funct3, uint8_t funct7) {
  if (funct3 == OP_FUNCT3_ADD_SUB)
    return funct7 == OP_FUNCT7_ADD ? AC_ADD : AC_SUB;
  return decodeOpImmFunct3(funct3);
}

// OpFormat.sv:851-900 -- displacements and 20-bit immediates.
LLMCPP_HELPER uint32_t getBranchDisplacement(uint32_t insn) {
  const auto f = rsd::RISCV_ISF_B::get(insn);
  return (f.imm12 ? 0xff800u : 0u) | (f.imm11 * 0x400u) |
         (f.imm10_5 * 0x10u) | f.imm4_1;
}
LLMCPP_HELPER uint32_t getJALTarget(uint32_t insn) {
  const auto f = rsd::RISCV_ISF_J::get(insn);
  return (f.imm20 * 0x80000u) | (f.imm19_12 * 0x800u) |
         (f.imm11 * 0x400u) | f.imm10_1;
}
LLMCPP_HELPER uint32_t getJALRTarget(uint32_t insn) {
  const uint32_t imm = rsd::RISCV_ISF_I::get(insn).imm;
  return (imm & 0x800u) ? (0xff000u | imm) : imm;
}
LLMCPP_HELPER uint32_t iTypeImmExtension(uint32_t insn) {
  return getJALRTarget(insn);
}

// Decoder.sv:50-180 -- OP-IMM, including the RV32 shift-immediate checks.
LLMCPP_HELPER rsd::OpInfo RISCV_EmitOpImm(uint32_t insn) {
  const auto f = rsd::RISCV_ISF_Common::get(insn);
  const bool isShift = f.funct3 == OP_FUNCT3_SLL || f.funct3 == OP_FUNCT3_SRL_SRA;
  rsd::OpInfo op = newMicroOp(MOP_TYPE_INT,
      isShift ? INT_MOP_TYPE_SHIFT : INT_MOP_TYPE_ALU, OOT_REG, OOT_IMM);
  rsd::IntMicroOpOperand io{};
  io.dstRegNum = logicalReg(f.rd);
  io.srcRegNumA = logicalReg(f.rs1);
  io.srcRegNumB = logicalReg(0);
  io.shiftType = SOT_IMM_SHIFT;
  io.aluCode = decodeOpImmFunct3(f.funct3);
  rsd::RISCV_IntOperandImmShift shift{};
  shift.shift = isShift ? f.rs2 : 0;
  shift.shiftType = f.funct3 == OP_FUNCT3_SLL ? ST_LSL :
      (f.funct3 == OP_FUNCT3_SRL_SRA && f.funct7 == SHIFT_FUNCT7_SRL) ? ST_LSR :
      (f.funct3 == OP_FUNCT3_SRL_SRA && f.funct7 == SHIFT_FUNCT7_SRA) ? ST_ASR : ST_ROR;
  shift.isRegShift = 0;
  shift.imm = isShift ? f.rs2 : iTypeImmExtension(insn);
  shift.immType = RISCV_IMM_I;
  io.shiftIn = 0;
  shift.put(io.shiftIn);
  op.operand.set_intOp(io);
  op.writeReg = f.rd != ZERO_REGISTER;
  op.undefined = (f.funct3 == OP_FUNCT3_SLL && f.funct7 != 0) ||
      (f.funct3 == OP_FUNCT3_SRL_SRA && f.funct7 != SHIFT_FUNCT7_SRL &&
       f.funct7 != SHIFT_FUNCT7_SRA);
  return op;
}

// Decoder.sv:183-313 -- register integer operations and shifts.
LLMCPP_HELPER rsd::OpInfo RISCV_EmitOp(uint32_t insn) {
  const auto f = rsd::RISCV_ISF_Common::get(insn);
  const bool isShift = f.funct3 == OP_FUNCT3_SLL || f.funct3 == OP_FUNCT3_SRL_SRA;
  rsd::OpInfo op = newMicroOp(MOP_TYPE_INT,
      isShift ? INT_MOP_TYPE_SHIFT : INT_MOP_TYPE_ALU, OOT_REG, OOT_REG);
  rsd::IntMicroOpOperand io{};
  io.dstRegNum = logicalReg(f.rd);
  io.srcRegNumA = logicalReg(f.rs1);
  io.srcRegNumB = logicalReg(f.rs2);
  io.shiftType = SOT_REG_SHIFT;
  io.aluCode = decodeOpFunct3(f.funct3, f.funct7);
  rsd::RISCV_IntOperandImmShift shift{};
  shift.shift = isShift ? f.rs2 : 0;
  shift.shiftType = f.funct3 == OP_FUNCT3_SLL ? ST_LSL :
      (f.funct3 == OP_FUNCT3_SRL_SRA && f.funct7 == SHIFT_FUNCT7_SRL) ? ST_LSR :
      (f.funct3 == OP_FUNCT3_SRL_SRA && f.funct7 == SHIFT_FUNCT7_SRA) ? ST_ASR : ST_ROR;
  shift.isRegShift = 1;
  shift.imm = 0;
  shift.immType = RISCV_IMM_R;
  io.shiftIn = 0;
  shift.put(io.shiftIn);
  op.operand.set_intOp(io);
  op.writeReg = f.rd != ZERO_REGISTER;
  op.undefined = f.funct7 != OP_FUNCT7_ADD &&
      !(f.funct7 == OP_FUNCT7_SUB &&
        (f.funct3 == OP_FUNCT3_ADD_SUB || f.funct3 == OP_FUNCT3_SRL_SRA));
  return op;
}

// Decoder.sv:315-507 -- LUI/AUIPC and the Zicfilp landing-pad interpretation.
LLMCPP_HELPER rsd::OpInfo RISCV_EmitUTypeInst(uint32_t insn) {
  const auto f = rsd::RISCV_ISF_Common::get(insn);
  rsd::OpInfo op = newMicroOp(MOP_TYPE_INT, INT_MOP_TYPE_ALU,
      f.opCode == RISCV_AUIPC ? OOT_PC : OOT_REG, OOT_IMM);
  rsd::IntMicroOpOperand io{};
  io.dstRegNum = logicalReg(f.rd);
  io.srcRegNumA = logicalReg(0);
  io.srcRegNumB = logicalReg(0);
  io.aluCode = AC_ADD;
  io.shiftType = SOT_REG_SHIFT;
  rsd::RISCV_IntOperandImmShift shift{};
  shift.shiftType = ST_ROR;
  shift.isRegShift = 1;
  shift.imm = rsd::RISCV_ISF_U::get(insn).imm;
  shift.immType = RISCV_IMM_U;
  io.shiftIn = 0;
  shift.put(io.shiftIn);
  op.operand.set_intOp(io);
  op.writeReg = f.rd != ZERO_REGISTER;
  return op;
}
LLMCPP_HELPER rsd::OpInfo RISCV_EmitLandingPad(uint32_t insn) {
  rsd::OpInfo op = newMicroOp(MOP_TYPE_INT, INT_MOP_TYPE_LPL_CHECK, OOT_REG, OOT_IMM);
  rsd::IntMicroOpOperand io{};
  io.dstRegNum = logicalReg(0);
  io.srcRegNumA = logicalReg(TEMPORARY_REGISTER_2);
  io.srcRegNumB = logicalReg(0);
  io.aluCode = AC_ADD;
  io.shiftType = SOT_REG_SHIFT;
  rsd::RISCV_IntOperandImmShift shift{};
  shift.shiftType = ST_LSL;
  shift.isRegShift = 1;
  shift.imm = rsd::RISCV_ISF_U::get(insn).imm;
  shift.immType = RISCV_IMM_U;
  io.shiftIn = 0;
  shift.put(io.shiftIn);
  op.operand.set_intOp(io);
  op.writeReg = 0;
  return op;
}
LLMCPP_HELPER void RISCV_DecodeUTypeInst(uint32_t insn, bool landingPadEnabled,
                                         DecodedInsn& d) {
  const auto f = rsd::RISCV_ISF_Common::get(insn);
  const bool isLandingPad = landingPadEnabled && f.opCode == RISCV_AUIPC &&
                            f.rd == ZERO_REGISTER;
  d.microOp = isLandingPad ? RISCV_EmitLandingPad(insn) : RISCV_EmitUTypeInst(insn);
}

// Decoder.sv:509-598 -- JAL call/link information.
LLMCPP_HELPER void RISCV_DecodeJAL(uint32_t insn, DecodedInsn& d) {
  const auto f = rsd::RISCV_ISF_Common::get(insn);
  rsd::OpInfo op = newMicroOp(MOP_TYPE_INT, INT_MOP_TYPE_BR, OOT_PC, OOT_IMM);
  rsd::BrMicroOpOperand br{};
  br.dstRegNum = logicalReg(f.rd);
  br.srcRegNumA = logicalReg(0);
  br.srcRegNumB = logicalReg(0);
  br.brDisp = getJALTarget(insn);
  op.operand.set_brOp(br);
  op.writeReg = f.rd != ZERO_REGISTER;
  d.microOp = op;
  d.insnInfo.writePC = 1;
  d.insnInfo.isCall = op.writeReg && f.rd == LINK_REGISTER;
  d.insnInfo.isRelBranch = 1;
}

// Decoder.sv:600-698 -- JALR and landing-pad eligibility.
LLMCPP_HELPER void RISCV_DecodeJALR(uint32_t insn, bool landingPadEnabled,
                                    DecodedInsn& d) {
  const auto f = rsd::RISCV_ISF_Common::get(insn);
  rsd::OpInfo op = newMicroOp(MOP_TYPE_INT, INT_MOP_TYPE_RIJ, OOT_REG, OOT_IMM);
  rsd::BrMicroOpOperand br{};
  br.dstRegNum = logicalReg(f.rd);
  br.srcRegNumA = logicalReg(f.rs1);
  br.srcRegNumB = logicalReg(0);
  br.brDisp = getJALRTarget(insn);
  op.operand.set_brOp(br);
  op.writeReg = f.rd != ZERO_REGISTER;
  op.undefined = f.funct3 != 0;
  op.nextELP = landingPadEnabled && f.rs1 != LINK_REGISTER &&
               f.rs1 != TEMPORARY_REGISTER_0 && f.rs1 != TEMPORARY_REGISTER_2;
  d.microOp = op;
  d.insnInfo.writePC = 1;
  d.insnInfo.isCall = op.writeReg && f.rd == LINK_REGISTER;
  d.insnInfo.isReturn = f.rs1 == LINK_REGISTER && f.rd == ZERO_REGISTER;
}

// OpFormat.sv:711-741 and Decoder.sv:700-798 -- conditional branches.
LLMCPP_HELPER uint8_t decodeBrFunct3(uint8_t funct3) {
  switch (funct3) {
    case 0: return COND_EQ;
    case 1: return COND_NE;
    case 4: return COND_LT;
    case 5: return COND_GE;
    case 6: return COND_LTU;
    case 7: return COND_GEU;
    default: return COND_AL;
  }
}
LLMCPP_HELPER void RISCV_DecodeBranch(uint32_t insn, DecodedInsn& d) {
  const auto f = rsd::RISCV_ISF_Common::get(insn);
  rsd::OpInfo op = newMicroOp(MOP_TYPE_INT, INT_MOP_TYPE_BR, OOT_REG, OOT_REG);
  rsd::BrMicroOpOperand br{};
  br.dstRegNum = logicalReg(0);
  br.srcRegNumA = logicalReg(f.rs1);
  br.srcRegNumB = logicalReg(f.rs2);
  br.brDisp = getBranchDisplacement(insn);
  op.operand.set_brOp(br);
  op.cond = decodeBrFunct3(f.funct3);
  op.writeReg = 0;
  op.undefined = f.funct3 == 2 || f.funct3 == 3;
  d.microOp = op;
  d.insnInfo.writePC = 1;
  d.insnInfo.isRelBranch = 1;
}

// OpFormat.sv:743-773 -- memory access size and signedness.
LLMCPP_HELPER rsd::MemAccessMode decodeMemAccessMode(uint8_t funct3) {
  rsd::MemAccessMode mode{};
  switch (funct3) {
    case MEM_FUNCT3_SIGNED_BYTE:
      mode.isSigned = 1; mode.size = MEM_ACCESS_SIZE_BYTE; break;
    case MEM_FUNCT3_SIGNED_HALF_WORD:
      mode.isSigned = 1; mode.size = MEM_ACCESS_SIZE_HALF_WORD; break;
    case MEM_FUNCT3_WORD:
      mode.isSigned = 1; mode.size = MEM_ACCESS_SIZE_WORD; break;
    case MEM_FUNCT3_UNSIGNED_BYTE:
      mode.isSigned = 0; mode.size = MEM_ACCESS_SIZE_BYTE; break;
    case MEM_FUNCT3_UNSIGNED_HALF_WORD:
      mode.isSigned = 0; mode.size = MEM_ACCESS_SIZE_HALF_WORD; break;
    default:
      mode.isSigned = 1; mode.size = MEM_ACCESS_SIZE_BYTE; break;
  }
  return mode;
}

// Decoder.sv:800-919 -- integer loads and stores.
LLMCPP_HELPER void RISCV_DecodeMemOp(uint32_t insn, DecodedInsn& d) {
  const auto f = rsd::RISCV_ISF_Common::get(insn);
  const bool isLoad = f.opCode == RISCV_LD;
  rsd::OpInfo op = newMicroOp(MOP_TYPE_MEM,
      isLoad ? MEM_MOP_TYPE_LOAD : MEM_MOP_TYPE_STORE,
      OOT_REG, isLoad ? OOT_IMM : OOT_REG);
  rsd::MemMicroOpOperand mem{};
  mem.dstRegNum = logicalReg(isLoad ? f.rd : 0);
  mem.srcRegNumA = logicalReg(f.rs1);
  mem.srcRegNumB = logicalReg(isLoad ? 0 : f.rs2);
  mem.isAddAddr = 1;
  mem.isRegAddr = 1;
  mem.memAccessMode = decodeMemAccessMode(f.funct3);
  mem.amoCode = MEM_ZAAMO_SWAP;
  mem.addrIn.imm = isLoad ? rsd::RISCV_ISF_I::get(insn).imm :
      ((rsd::RISCV_ISF_S::get(insn).imm2 << 5) | rsd::RISCV_ISF_S::get(insn).imm1);
  op.operand.set_memOp(mem);
  op.writeReg = isLoad && f.rd != ZERO_REGISTER;
  if (isLoad)
    op.undefined = !(f.funct3 == MEM_FUNCT3_SIGNED_BYTE ||
                     f.funct3 == MEM_FUNCT3_SIGNED_HALF_WORD ||
                     f.funct3 == MEM_FUNCT3_WORD ||
                     f.funct3 == MEM_FUNCT3_UNSIGNED_BYTE ||
                     f.funct3 == MEM_FUNCT3_UNSIGNED_HALF_WORD);
  else
    op.undefined = !(f.funct3 == MEM_FUNCT3_SIGNED_BYTE ||
                     f.funct3 == MEM_FUNCT3_SIGNED_HALF_WORD ||
                     f.funct3 == MEM_FUNCT3_WORD);
  d.microOp = op;
}

// OpFormat.sv:775-801 and Decoder.sv:921-1036 -- RV32A operations.
LLMCPP_HELPER void RISCV_DecodeAextOp(uint32_t insn, DecodedInsn& d) {
  const auto f = rsd::RISCV_ISF_R_A::get(insn);
  bool undefined = false;
  bool isLR = false;
  bool isSC = false;
  uint8_t amoCode = MEM_ZAAMO_SWAP;
  switch (f.funct5) {
    case RVA_FUNCT5_LR: isLR = true; break;
    case RVA_FUNCT5_SC: isSC = true; break;
    case RVA_FUNCT5_AMOSWAP: amoCode = MEM_ZAAMO_SWAP; break;
    case RVA_FUNCT5_AMOADD: amoCode = MEM_ZAAMO_ADD; break;
    case RVA_FUNCT5_AMOXOR: amoCode = MEM_ZAAMO_XOR; break;
    case RVA_FUNCT5_AMOAND: amoCode = MEM_ZAAMO_AND; break;
    case RVA_FUNCT5_AMOOR: amoCode = MEM_ZAAMO_OR; break;
    case RVA_FUNCT5_AMOMIN: amoCode = MEM_ZAAMO_MIN; break;
    case RVA_FUNCT5_AMOMAX: amoCode = MEM_ZAAMO_MAX; break;
    case RVA_FUNCT5_AMOMINU: amoCode = MEM_ZAAMO_MINU; break;
    case RVA_FUNCT5_AMOMAXU: amoCode = MEM_ZAAMO_MAXU; break;
    default: undefined = true; break;
  }
  if (isLR && f.rs2 != 0) undefined = true;
  rsd::OpInfo op = newMicroOp(MOP_TYPE_MEM,
      isLR ? MEM_MOP_TYPE_LOAD : isSC ? MEM_MOP_TYPE_STORE : MEM_MOP_TYPE_ZAAMO,
      OOT_REG, OOT_REG);
  rsd::MemMicroOpOperand mem{};
  mem.dstRegNum = logicalReg(f.rd);
  mem.srcRegNumA = logicalReg(f.rs1);
  mem.srcRegNumB = logicalReg(isLR ? 0 : f.rs2);
  mem.isAddAddr = 0;
  mem.isRegAddr = 1;
  mem.memAccessMode = decodeMemAccessMode(f.funct3);
  mem.isZalrsc = isLR || isSC;
  mem.amoCode = amoCode;
  mem.addrIn.imm = 0;
  op.operand.set_memOp(mem);
  op.writeReg = f.rd != ZERO_REGISTER;
  op.serialized = 1;
  op.undefined = undefined || !(mem.memAccessMode.isSigned &&
                               mem.memAccessMode.size == MEM_ACCESS_SIZE_WORD);
  d.microOp = op;
  d.insnInfo.isSerialized = 1;
}

// OpFormat.sv:803-849 and Decoder.sv:1038-1160 -- RV32M complex operations.
LLMCPP_HELPER void RISCV_DecodeComplexOp(uint32_t insn, DecodedInsn& d) {
  const auto f = rsd::RISCV_ISF_Common::get(insn);
  const bool isMul = f.funct3 < 4;
  rsd::OpInfo op = newMicroOp(MOP_TYPE_COMPLEX,
      isMul ? COMPLEX_MOP_TYPE_MUL : COMPLEX_MOP_TYPE_DIV, OOT_REG, OOT_REG);
  rsd::ComplexMicroOpOperand complexOp{};
  complexOp.dstRegNum = logicalReg(f.rd);
  complexOp.srcRegNumA = logicalReg(f.rs1);
  complexOp.srcRegNumB = logicalReg(f.rs2);
  complexOp.mulGetUpper = f.funct3 > 0;
  complexOp.mulCode = isMul ? f.funct3 : AC_MUL;
  complexOp.divCode = isMul ? AC_DIV : f.funct3 - 4;
  op.operand.set_complexOp(complexOp);
  op.writeReg = f.rd != ZERO_REGISTER;
  d.microOp = op;
}

// Decoder.sv:1162-1272 -- FENCE and FENCE.I.
LLMCPP_HELPER void RISCV_DecodeMiscMem(uint32_t insn, DecodedInsn& d) {
  const auto f = rsd::RISCV_ISF_MISC_MEM::get(insn);
  rsd::OpInfo op = newMicroOp(MOP_TYPE_MEM, MEM_MOP_TYPE_FENCE, OOT_IMM, OOT_IMM);
  rsd::MiscMemMicroOpOperand misc{};
  misc.dstRegNum = logicalReg(0);
  misc.srcRegNumA = logicalReg(0);
  misc.srcRegNumB = logicalReg(0);
  misc.fence = f.funct3 == MISC_MEM_FUNCT3_FENCE || f.funct3 == MISC_MEM_FUNCT3_FENCE_I;
  misc.fenceI = f.funct3 == MISC_MEM_FUNCT3_FENCE_I;
  op.operand.set_miscMemOp(misc);
  op.writeReg = 0;
  op.serialized = 1;
  op.undefined = !misc.fence;
  d.microOp = op;
  d.insnInfo.isSerialized = 1;
}

// Decoder.sv:1274-1366 -- CSR accesses use the memory operand union.
LLMCPP_HELPER rsd::OpInfo RISCV_EmitCSR_Op(uint32_t insn) {
  const auto f = rsd::RISCV_ISF_SYSTEM::get(insn);
  rsd::OpInfo op = newMicroOp(MOP_TYPE_MEM, MEM_MOP_TYPE_CSR, OOT_REG, OOT_IMM);
  rsd::MemMicroOpOperand mem{};
  mem.dstRegNum = logicalReg(f.rd);
  mem.srcRegNumA = logicalReg(f.rs1);
  mem.srcRegNumB = logicalReg(0);
  mem.isAddAddr = 0;
  mem.isRegAddr = 0;
  mem.amoCode = MEM_ZAAMO_SWAP;
  switch (f.funct3) {
    case SYSTEM_FUNCT3_CSR_RS:
    case SYSTEM_FUNCT3_CSR_RS_I: mem.csrCtrl.code = CSR_SET; break;
    case SYSTEM_FUNCT3_CSR_RC:
    case SYSTEM_FUNCT3_CSR_RC_I: mem.csrCtrl.code = CSR_CLEAR; break;
    default: mem.csrCtrl.code = CSR_WRITE; break;
  }
  mem.csrCtrl.isImm = !(f.funct3 == SYSTEM_FUNCT3_CSR_RW ||
                        f.funct3 == SYSTEM_FUNCT3_CSR_RS ||
                        f.funct3 == SYSTEM_FUNCT3_CSR_RC);
  mem.csrCtrl.imm = f.rs1;
  mem.addrIn.imm = f.funct12;
  op.operand.set_memOp(mem);
  op.writeReg = f.rd != ZERO_REGISTER;
  op.serialized = 1;
  op.undefined = f.funct3 == SYSTEM_FUNCT3_UNDEFINED;
  return op;
}

// Decoder.sv:1368-1487 -- ECALL/EBREAK/returns/WFI and other privileged encodings.
LLMCPP_HELPER rsd::OpInfo RISCV_EmitSystemOp(uint32_t insn) {
  const auto f = rsd::RISCV_ISF_SYSTEM::get(insn);
  bool undefined = f.rd != 0 || f.rs1 != 0;
  const bool isWFI = f.funct12 == SYSTEM_FUNCT12_WFI;
  rsd::OpInfo op = newMicroOp(isWFI ? MOP_TYPE_INT : MOP_TYPE_MEM,
      isWFI ? INT_MOP_TYPE_ALU : MEM_MOP_TYPE_ENV, OOT_IMM, OOT_IMM);
  rsd::SystemMicroOpOperand sys{};
  sys.dstRegNum = logicalReg(0);
  sys.srcRegNumA = logicalReg(0);
  sys.srcRegNumB = logicalReg(0);
  sys.isEnv = 1;
  if (isWFI) {
    sys.envCode = ENV_BREAK;
  } else {
    switch (f.funct12) {
      case SYSTEM_FUNCT12_ECALL: sys.envCode = ENV_CALL; break;
      case SYSTEM_FUNCT12_EBREAK: sys.envCode = ENV_BREAK; break;
      case SYSTEM_FUNCT12_SRET: sys.envCode = ENV_SRET; break;
      case SYSTEM_FUNCT12_MRET: sys.envCode = ENV_MRET; break;
      default: sys.envCode = ENV_BREAK; undefined = true; break;
    }
  }
  op.operand.set_systemOp(sys);
  op.writeReg = 0;
  op.serialized = 1;
  op.undefined = undefined;
  return op;
}
LLMCPP_HELPER void RISCV_DecodeSystem(uint32_t insn, DecodedInsn& d) {
  const auto f = rsd::RISCV_ISF_SYSTEM::get(insn);
  d.microOp = f.funct3 == SYSTEM_FUNCT3_PRIV ? RISCV_EmitSystemOp(insn) :
                                               RISCV_EmitCSR_Op(insn);
  d.insnInfo.isSerialized = 1;
}

// Decoder.sv:2028-2114 -- the common illegal/access-violation micro-op.
LLMCPP_HELPER void RISCV_DecodeIllegal(bool illegalPC, DecodedInsn& d) {
  rsd::OpInfo op = newMicroOp(MOP_TYPE_MEM, MEM_MOP_TYPE_ENV, OOT_IMM, OOT_IMM);
  rsd::SystemMicroOpOperand sys{};
  sys.dstRegNum = logicalReg(0);
  sys.srcRegNumA = logicalReg(0);
  sys.srcRegNumB = logicalReg(0);
  sys.isEnv = 1;
  sys.envCode = illegalPC ? ENV_INSN_VIOLATION : ENV_INSN_ILLEGAL;
  op.operand.set_systemOp(sys);
  op.writeReg = 0;
  op.serialized = 1;
  d = DecodedInsn{};
  d.microOp = op;
  d.insnInfo.isSerialized = 1;
}

// OpFormat.sv:932-1057 -- FP operation selection and reserved encoding checks.
struct FPSelection {
  uint8_t fpuCode{};
  bool undefined{};
};
LLMCPP_HELPER bool validRoundingMode(uint8_t rm) {
  return rm == RM_RNE || rm == RM_RTZ || rm == RM_RDN || rm == RM_RUP ||
         rm == RM_RMM || rm == RM_DYN;
}
LLMCPP_HELPER FPSelection decodeFPOpFunct3(uint8_t funct3, uint8_t funct7,
                                           uint8_t rs2) {
  FPSelection s{};
  switch (funct7) {
    case RV32F_FUNCT7_FADD:
      s.fpuCode = FC_ADD; s.undefined = !validRoundingMode(funct3); break;
    case RV32F_FUNCT7_FSUB:
      s.fpuCode = FC_SUB; s.undefined = !validRoundingMode(funct3); break;
    case RV32F_FUNCT7_FMUL:
      s.fpuCode = FC_MUL; s.undefined = !validRoundingMode(funct3); break;
    case RV32F_FUNCT7_FDIV:
      s.fpuCode = FC_DIV; s.undefined = !validRoundingMode(funct3); break;
    case RV32F_FUNCT7_FSQRT:
      s.fpuCode = FC_SQRT;
      s.undefined = !validRoundingMode(funct3) || rs2 != FCVT_FUNCT5_SIGNED;
      break;
    case RV32F_FUNCT7_FSGNJ:
      if (funct3 == FSGNJ_FUNCT3_FSGNJ) s.fpuCode = FC_SGNJ;
      else if (funct3 == FSGNJ_FUNCT3_FSGNJN) s.fpuCode = FC_SGNJN;
      else if (funct3 == FSGNJ_FUNCT3_FSGNJX) s.fpuCode = FC_SGNJX;
      else { s.fpuCode = FC_SGNJX; s.undefined = true; }
      break;
    case RV32F_FUNCT7_FMIN_FMAX:
      if (funct3 == FMIN_FMAX_FUNCT3_FMIN) s.fpuCode = FC_FMIN;
      else if (funct3 == FMIN_FMAX_FUNCT3_FMAX) s.fpuCode = FC_FMAX;
      else { s.fpuCode = FC_FMAX; s.undefined = true; }
      break;
    case RV32F_FUNCT7_FCVT_WS:
      if (rs2 == FCVT_FUNCT5_SIGNED) {
        s.fpuCode = FC_FCVT_WS; s.undefined = !validRoundingMode(funct3);
      } else if (rs2 == FCVT_FUNCT5_UNSIGNED) {
        s.fpuCode = FC_FCVT_WUS; s.undefined = !validRoundingMode(funct3);
      } else {
        s.fpuCode = FC_FCVT_WUS; s.undefined = true;
      }
      break;
    case RV32F_FUNCT7_FCLASS_FMV_XW:
      s.undefined = rs2 != 0;
      if (funct3 == FCLASS_FMV_FUNCT3_FCLASS) s.fpuCode = FC_FCLASS;
      else if (funct3 == FCLASS_FMV_FUNCT3_FMV_XW) s.fpuCode = FC_FMV_XW;
      else { s.fpuCode = FC_FMV_XW; s.undefined = true; }
      break;
    case RV32F_FUNCT7_FEQ_FLT_FLE:
      if (funct3 == FCMP_FEQ) s.fpuCode = FC_FEQ;
      else if (funct3 == FCMP_FLT) s.fpuCode = FC_FLT;
      else if (funct3 == FCMP_FLE) s.fpuCode = FC_FLE;
      else { s.fpuCode = FC_FLE; s.undefined = true; }
      break;
    case RV32F_FUNCT7_FCVT_SW:
      if (rs2 == FCVT_FUNCT5_SIGNED) {
        s.fpuCode = FC_FCVT_SW; s.undefined = !validRoundingMode(funct3);
      } else if (rs2 == FCVT_FUNCT5_UNSIGNED) {
        s.fpuCode = FC_FCVT_SWU; s.undefined = !validRoundingMode(funct3);
      } else {
        s.fpuCode = FC_FCVT_SWU; s.undefined = true;
      }
      break;
    case RV32F_FUNCT7_FMV_WX:
      s.fpuCode = FC_FMV_WX; s.undefined = funct3 != 0 || rs2 != 0; break;
    default:
      s.fpuCode = FC_FMV_WX; s.undefined = true; break;
  }
  return s;
}

// Decoder.sv:1490-1588 -- single-precision FP loads and stores.
LLMCPP_HELPER void RISCV_DecodeFPMemOp(uint32_t insn, DecodedInsn& d) {
  const auto f = rsd::RISCV_ISF_Common::get(insn);
  const bool isLoad = f.opCode == RISCV_F_LD;
  rsd::OpInfo op = newMicroOp(MOP_TYPE_MEM,
      isLoad ? MEM_MOP_TYPE_LOAD : MEM_MOP_TYPE_STORE,
      OOT_REG, isLoad ? OOT_IMM : OOT_REG);
  rsd::MemMicroOpOperand mem{};
  mem.dstRegNum = logicalReg(isLoad ? f.rd : 0, true);
  mem.srcRegNumA = logicalReg(f.rs1, false);
  mem.srcRegNumB = logicalReg(isLoad ? 0 : f.rs2, true);
  mem.isAddAddr = 1;
  mem.isRegAddr = 1;
  mem.memAccessMode = decodeMemAccessMode(f.funct3);
  mem.amoCode = MEM_ZAAMO_SWAP;
  mem.addrIn.imm = isLoad ? rsd::RISCV_ISF_I::get(insn).imm :
      ((rsd::RISCV_ISF_S::get(insn).imm2 << 5) | rsd::RISCV_ISF_S::get(insn).imm1);
  op.operand.set_memOp(mem);
  op.writeReg = isLoad;
  op.undefined = f.funct3 != MEM_FUNCT3_WORD;
  d.microOp = op;
}

// Decoder.sv:1590-1702 -- scalar FP arithmetic, conversion, compare and moves.
LLMCPP_HELPER void RISCV_DecodeFPOp(uint32_t insn, DecodedInsn& d) {
  const auto f = rsd::RISCV_ISF_Common::get(insn);
  const FPSelection selection = decodeFPOpFunct3(f.funct3, f.funct7, f.rs2);
  const uint8_t code = selection.fpuCode;
  const bool dstFP = !(code == FC_FCVT_WS || code == FC_FCVT_WUS ||
                       code == FC_FMV_XW || code == FC_FEQ || code == FC_FLT ||
                       code == FC_FLE || code == FC_FCLASS);
  const bool rs1FP = !(code == FC_FCVT_SW || code == FC_FCVT_SWU || code == FC_FMV_WX);
  const bool readrs2 = !(code == FC_SQRT || code == FC_FCVT_SW ||
                         code == FC_FCVT_SWU || code == FC_FCVT_WS ||
                         code == FC_FCVT_WUS || code == FC_FMV_WX ||
                         code == FC_FMV_XW || code == FC_FCLASS);
  const uint8_t subType = (code == FC_ADD || code == FC_SUB) ? FP_MOP_TYPE_ADD :
      code == FC_MUL ? FP_MOP_TYPE_MUL : code == FC_DIV ? FP_MOP_TYPE_DIV :
      code == FC_SQRT ? FP_MOP_TYPE_SQRT : FP_MOP_TYPE_OTHER;
  rsd::OpInfo op = newMicroOp(MOP_TYPE_FP, subType, OOT_REG,
                              readrs2 ? OOT_REG : OOT_IMM);
  rsd::FPMicroOpOperand fp{};
  fp.dstRegNum = logicalReg(f.rd, dstFP);
  fp.srcRegNumA = logicalReg(f.rs1, rs1FP);
  fp.srcRegNumB = logicalReg(f.rs2, true);
  fp.srcRegNumC = logicalReg(0, true);
  fp.fpuCode = code;
  fp.rm = f.funct3;
  op.operand.set_fpOp(fp);
  op.writeReg = dstFP || f.rd != ZERO_REGISTER;
  op.undefined = selection.undefined;
  d.microOp = op;
}

// Decoder.sv:1704-1797 -- fused FP operations use all three source registers.
LLMCPP_HELPER void RISCV_DecodeFPFMAOp(uint32_t insn, DecodedInsn& d) {
  const auto f = rsd::RISCV_ISF_R4::get(insn);
  uint8_t code = FC_FMADD;
  if (f.opCode == RISCV_F_FMSUB) code = FC_FMSUB;
  else if (f.opCode == RISCV_F_FNMSUB) code = FC_FNMSUB;
  else if (f.opCode == RISCV_F_FNMADD) code = FC_FNMADD;
  rsd::OpInfo op = newMicroOp(MOP_TYPE_FP, FP_MOP_TYPE_FMA, OOT_REG, OOT_REG);
  op.opTypeC = OOT_REG;
  rsd::FPMicroOpOperand fp{};
  fp.dstRegNum = logicalReg(f.rd, true);
  fp.srcRegNumA = logicalReg(f.rs1, true);
  fp.srcRegNumB = logicalReg(f.rs2, true);
  fp.srcRegNumC = logicalReg(f.rs3, true);
  fp.fpuCode = code;
  fp.rm = f.funct3;
  op.operand.set_fpOp(fp);
  op.writeReg = 1;
  op.undefined = f.funct2 != 0 || !validRoundingMode(f.funct3);
  d.microOp = op;
}

// Decoder.sv:1799-2026 -- Zba shifted adds and Zicond conditional zeroing.
LLMCPP_HELPER rsd::OpInfo RISCV_EmitZba(uint32_t insn) {
  const auto f = rsd::RISCV_ISF_Common::get(insn);
  rsd::OpInfo op = newMicroOp(MOP_TYPE_INT, INT_MOP_TYPE_ALU, OOT_REG, OOT_REG);
  rsd::IntMicroOpOperand io{};
  io.dstRegNum = logicalReg(f.rd);
  io.srcRegNumA = logicalReg(f.rs1);
  io.srcRegNumB = logicalReg(f.rs2);
  io.shiftType = SOT_REG_SHIFT;
  io.aluCode = f.funct3 == ZBA_FUCNT3_SH1ADD ? AC_SH1ADD :
               f.funct3 == ZBA_FUCNT3_SH2ADD ? AC_SH2ADD : AC_SH3ADD;
  rsd::RISCV_IntOperandImmShift shift{};
  shift.shiftType = ST_ROR;
  shift.isRegShift = 1;
  shift.immType = RISCV_IMM_R;
  io.shiftIn = 0;
  shift.put(io.shiftIn);
  op.operand.set_intOp(io);
  op.writeReg = f.rd != ZERO_REGISTER;
  op.undefined = !(f.funct3 == ZBA_FUCNT3_SH1ADD ||
                   f.funct3 == ZBA_FUCNT3_SH2ADD ||
                   f.funct3 == ZBA_FUCNT3_SH3ADD);
  return op;
}
LLMCPP_HELPER rsd::OpInfo RISCV_EmitZicond(uint32_t insn) {
  const auto f = rsd::RISCV_ISF_Common::get(insn);
  rsd::OpInfo op = newMicroOp(MOP_TYPE_INT, INT_MOP_TYPE_ALU, OOT_REG, OOT_REG);
  rsd::IntMicroOpOperand io{};
  io.dstRegNum = logicalReg(f.rd);
  io.srcRegNumA = logicalReg(f.rs1);
  io.srcRegNumB = logicalReg(f.rs2);
  io.shiftType = SOT_REG_SHIFT;
  io.aluCode = f.funct3 == CZERO_FUCNT3_EQZ ? AC_EQZ : AC_NEZ;
  rsd::RISCV_IntOperandImmShift shift{};
  shift.shiftType = ST_ROR;
  shift.isRegShift = 1;
  shift.immType = RISCV_IMM_R;
  io.shiftIn = 0;
  shift.put(io.shiftIn);
  op.operand.set_intOp(io);
  op.writeReg = f.rd != ZERO_REGISTER;
  op.undefined = !(f.funct3 == CZERO_FUCNT3_EQZ || f.funct3 == CZERO_FUNCT3_NEZ);
  return op;
}

// Decoder.sv:2116-2251 -- opcode dispatch and conversion of every undefined or
// unsupported encoding to the serialized illegal-op micro-op.
LLMCPP_HELPER DecodedInsn Decoder(uint32_t insn, bool illegalPC,
                                  bool landingPadEnabled, bool fpStateEnabled) {
  const auto f = rsd::RISCV_ISF_Common::get(insn);
  DecodedInsn d{};
  switch (f.opCode) {
    case RISCV_LD:
    case RISCV_ST: RISCV_DecodeMemOp(insn, d); break;
    case RISCV_AMO: RISCV_DecodeAextOp(insn, d); break;
    case RISCV_BR: RISCV_DecodeBranch(insn, d); break;
    case RISCV_JALR: RISCV_DecodeJALR(insn, landingPadEnabled, d); break;
    case RISCV_JAL: RISCV_DecodeJAL(insn, d); break;
    case RISCV_OP_IMM: d.microOp = RISCV_EmitOpImm(insn); break;
    case RISCV_OP:
      if (f.funct7 == RV32M_FUNCT7_ALL) RISCV_DecodeComplexOp(insn, d);
      else if (f.funct7 == ZBA_FUNCT7_SHADD) d.microOp = RISCV_EmitZba(insn);
      else if (f.funct7 == ZICOND_FUNCT7_CZERO) d.microOp = RISCV_EmitZicond(insn);
      else d.microOp = RISCV_EmitOp(insn);
      break;
    case RISCV_AUIPC:
    case RISCV_LUI: RISCV_DecodeUTypeInst(insn, landingPadEnabled, d); break;
    case RISCV_MISC_MEM: RISCV_DecodeMiscMem(insn, d); break;
    case RISCV_SYSTEM: RISCV_DecodeSystem(insn, d); break;
    case RISCV_F_LD:
    case RISCV_F_ST: RISCV_DecodeFPMemOp(insn, d); break;
    case RISCV_F_OP: RISCV_DecodeFPOp(insn, d); break;
    case RISCV_F_FMADD:
    case RISCV_F_FMSUB:
    case RISCV_F_FNMSUB:
    case RISCV_F_FNMADD: RISCV_DecodeFPFMAOp(insn, d); break;
    default: RISCV_DecodeIllegal(illegalPC, d); break;
  }
  bool undefined = d.microOp.undefined || d.microOp.unsupported;
  const bool fpInsn = f.opCode == RISCV_F_LD || f.opCode == RISCV_F_ST ||
      f.opCode == RISCV_F_OP || f.opCode == RISCV_F_FMADD ||
      f.opCode == RISCV_F_FMSUB || f.opCode == RISCV_F_FNMSUB ||
      f.opCode == RISCV_F_FNMADD;
  if (!fpStateEnabled && fpInsn) undefined = true;
  if (undefined || illegalPC) RISCV_DecodeIllegal(illegalPC, d);
  return d;
}

// MemoryMapTypes.sv:201 -- full-width PC configuration, so ToAddrFromPC is identity.
LLMCPP_HELPER bool illegalPCAddress(uint32_t pc) {
  const bool mapped =
      (rsd_cfg::LOG_ADDR_ROM_BEGIN <= pc && pc <= rsd_cfg::LOG_ADDR_ROM_END) ||
      (rsd_cfg::LOG_ADDR_RAM_BEGIN <= pc && pc <= rsd_cfg::LOG_ADDR_RAM_END) ||
      (rsd_cfg::LOG_ADDR_UNCACHABLE_BEGIN <= pc && pc <= rsd_cfg::LOG_ADDR_UNCACHABLE_END) ||
      (rsd_cfg::LOG_ADDR_SERIAL_BEGIN <= pc && pc <= rsd_cfg::LOG_ADDR_SERIAL_END) ||
      (rsd_cfg::LOG_ADDR_CLINT_BEGIN <= pc && pc <= rsd_cfg::LOG_ADDR_CLINT_END) ||
      (rsd_cfg::LOG_ADDR_PLIC_BEGIN <= pc && pc <= rsd_cfg::LOG_ADDR_PLIC_END);
  return !mapped;
}

// Pipeline/PreDecodeStage.sv:52-112 -- decoder instances and nextStage packing.
LLMCPP_HELPER llmcpp::BV<346> makeNextStage(const llmcpp::u128& pipeBits,
    bool stall, bool clear, bool rst, bool landingPadEnabled, bool fpStateEnabled) {
  const rsd::PreDecodeStageRegPath pipe = rsd::PreDecodeStageRegPath::get(pipeBits);
  const DecodedInsn decoded = Decoder(pipe.insn, illegalPCAddress(pipe.pc),
                                      landingPadEnabled, fpStateEnabled);
  rsd::DecodeStageRegPath next{};
  next.valid = (stall || clear || rst) ? 0 : pipe.valid;
  next.insn = pipe.insn;
  next.pc = pipe.pc;
  next.brPred = pipe.brPred;
  next.microOps[1] = decoded.microOp;
  next.insnInfo = decoded.insnInfo;
  llmcpp::BV<346> result{};
  next.put(result);
  return result;
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 1 outputs:
    //   ctrl_pdStageEmpty
// Pipeline/PreDecodeStage.sv:93 pdStageEmpty reflects the registered valids.
out.ctrl_pdStageEmpty = 1;
for (int i = 0; i < rsd_cfg::DECODE_WIDTH; ++i) {
  if (PreDecodeStage_io::prev_nextStage_t::valid(q.pipeReg[i]))
    out.ctrl_pdStageEmpty = 0;
}
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   port_nextStage_0 port_nextStage_1
    //   inputs that become readable at this phase (6):
    //     csrUnit_fpStateEnabled csrUnit_xLPE ctrl_pdStage port_rst prev_nextStage_0 prev_nextStage_1
// Pipeline/PreDecodeStage.sv:80 -- payload is combinational; valid is masked
// by the current pipeline controls. Both lanes decode the registered entries.
const bool stall = PreDecodeStage_io::ctrl_pdStage_t::stall(in.ctrl_pdStage);
const bool clear = PreDecodeStage_io::ctrl_pdStage_t::clear(in.ctrl_pdStage);
out.port_nextStage_0 = makeNextStage(q.pipeReg[0], stall, clear, in.port_rst,
                                     in.csrUnit_xLPE, in.csrUnit_fpStateEnabled);
out.port_nextStage_1 = makeNextStage(q.pipeReg[1], stall, clear, in.port_rst,
                                     in.csrUnit_xLPE, in.csrUnit_fpStateEnabled);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// Pipeline/PreDecodeStage.sv:38 -- reset clears valid only; stall retains all bits.
if (in.port_rst) {
  for (int i = 0; i < rsd_cfg::DECODE_WIDTH; ++i) {
    llmcpp::u128 entry = q.pipeReg[i];
    PreDecodeStage_io::prev_nextStage_t::set_valid(entry, 0);
    d.pipeReg.at(i) = entry;
  }
} else if (!PreDecodeStage_io::ctrl_pdStage_t::stall(in.ctrl_pdStage)) {
  d.pipeReg.at(0) = in.prev_nextStage_0;
  d.pipeReg.at(1) = in.prev_nextStage_1;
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
static_assert(std::is_same_v<PreDecodeStage::In, PreDecodeStage_In> && std::is_same_v<PreDecodeStage::Out, PreDecodeStage_Out> && PreDecodeStage::kFrameV3, "PreDecodeStage: the generated frame was changed");
