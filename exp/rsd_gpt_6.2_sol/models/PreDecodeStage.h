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
      llmcpp::DArr<llmcpp::u128, rsd_cfg::DECODE_WIDTH> pipeReg;
      rsd_cfg::uint_for_t<rsd_cfg::DECODE_WIDTH> valid{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // PreDecodeStage.sv and Decoder.sv: state reports occupancy; ph_0 decodes
    // the visible lanes using the current CSR controls; ph_next captures fetch.
    using Prev = PreDecodeStage_io::prev_nextStage_t;
    using Next = PreDecodeStage_io::port_nextStage_t;
    using Ctrl = PreDecodeStage_io::ctrl_pdStage_t;
    using Isf = rsd::RISCV_ISF_Common;

    // Fixed encodings from OpFormat.sv and MicroOp.sv (not package parameters).
    enum : uint8_t {
        RISCV_LD = 0x03, RISCV_F_LD = 0x07, RISCV_MISC_MEM = 0x0f,
        RISCV_OP_IMM = 0x13, RISCV_AUIPC = 0x17, RISCV_ST = 0x23,
        RISCV_F_ST = 0x27, RISCV_AMO = 0x2f, RISCV_OP = 0x33, RISCV_LUI = 0x37,
        RISCV_F_FMADD = 0x43, RISCV_F_FMSUB = 0x47, RISCV_F_FNMSUB = 0x4b,
        RISCV_F_FNMADD = 0x4f, RISCV_F_OP = 0x53, RISCV_BR = 0x63,
        RISCV_JALR = 0x67, RISCV_JAL = 0x6f, RISCV_SYSTEM = 0x73,
        MOP_TYPE_INT = 0, MOP_TYPE_COMPLEX = 1, MOP_TYPE_MEM = 2, MOP_TYPE_FP = 3,
        INT_MOP_TYPE_ALU = 0, INT_MOP_TYPE_SHIFT = 1, INT_MOP_TYPE_BR = 2,
        INT_MOP_TYPE_RIJ = 3, INT_MOP_TYPE_LPL_CHECK = 4,
        COMPLEX_MOP_TYPE_MUL = 0, COMPLEX_MOP_TYPE_DIV = 1,
        MEM_MOP_TYPE_LOAD = 0, MEM_MOP_TYPE_STORE = 1, MEM_MOP_TYPE_CSR = 4,
        MEM_MOP_TYPE_FENCE = 5, MEM_MOP_TYPE_ENV = 6, MEM_MOP_TYPE_ZAAMO = 7,
        FP_MOP_TYPE_ADD = 0, FP_MOP_TYPE_MUL = 1, FP_MOP_TYPE_DIV = 2,
        FP_MOP_TYPE_SQRT = 3, FP_MOP_TYPE_FMA = 4, FP_MOP_TYPE_OTHER = 5,
        OOT_REG = 0, OOT_IMM = 1, OOT_PC = 2, COND_AL = 2,
        ST_LSL = 0, ST_LSR = 1, ST_ASR = 2, ST_ROR = 3,
        RISCV_IMM_R = 0, RISCV_IMM_I = 1, RISCV_IMM_U = 3,
        AC_ADD = 0, AC_SUB = 1, AC_SLT = 2, AC_SLTU = 3, AC_EOR = 4,
        AC_ORR = 6, AC_AND = 7, AC_EQZ = 8, AC_NEZ = 9,
        AC_SH1ADD = 10, AC_SH2ADD = 11, AC_SH3ADD = 12,
        ENV_CALL = 0, ENV_BREAK = 1, ENV_SRET = 2, ENV_MRET = 3,
        ENV_INSN_ILLEGAL = 4, ENV_INSN_VIOLATION = 5,
        CSR_WRITE = 1, CSR_SET = 2, CSR_CLEAR = 3
    };

    struct Decoded {
        rsd::OpInfo op;
        rsd::InsnInfo insnInfo;
    };

    // Decoder.sv:22 Common fields of the single valid micro-op in slot 1.
    LLMCPP_HELPER Decoded singleOp(uint8_t mopType, uint8_t subType,
                                 uint8_t opTypeA, uint8_t opTypeB, bool writeReg,
                                 bool serialized = false) {
        Decoded result{};
        result.op.cond = COND_AL;
        result.op.mopType = mopType;
        result.op.mopSubType.bits_ = subType;
        result.op.opTypeA = opTypeA;
        result.op.opTypeB = opTypeB;
        result.op.opTypeC = OOT_IMM;
        result.op.writeReg = writeReg;
        result.op.valid = result.op.last = true;
        result.op.serialized = result.insnInfo.isSerialized = serialized;
        return result;
    }

    // OpFormat.sv:894 Sign-extend an I immediate into the decoded payload.
    LLMCPP_HELPER uint32_t signedImm12(unsigned imm) {
        return (imm ^ 0x800u) - 0x800u;
    }

    // Decoder.sv:53,185 Integer ALU/shift; Zba and Zicond use the same operand layout.
    LLMCPP_HELPER Decoded RISCV_DecodeOp(const Isf& isf, uint32_t insn, bool immediate) {
        const unsigned funct3 = isf.funct3;
        const unsigned funct7 = isf.funct7;
        const bool zba = !immediate && funct7 == 0x10;
        const bool zicond = !immediate && funct7 == 0x07;
        const bool shift = !zba && !zicond && (funct3 == 1 || funct3 == 5);
        constexpr uint8_t aluCodes[] = {AC_ADD, AC_AND, AC_SLT, AC_SLTU,
                                         AC_EOR, AC_AND, AC_ORR, AC_AND};
        auto result = singleOp(MOP_TYPE_INT, shift ? INT_MOP_TYPE_SHIFT : INT_MOP_TYPE_ALU,
                               OOT_REG, immediate ? OOT_IMM : OOT_REG,
                               isf.rd != rsd_cfg::ZERO_REGISTER);
        rsd::IntMicroOpOperand intOp{};
        intOp.dstRegNum.regNum = isf.rd;
        intOp.srcRegNumA.regNum = isf.rs1;
        intOp.srcRegNumB.regNum = immediate ? 0 : isf.rs2;
        intOp.shiftType = !immediate;
        intOp.aluCode = aluCodes[funct3];
        if (zba) {
            intOp.aluCode = funct3 == 2 ? AC_SH1ADD : funct3 == 4 ? AC_SH2ADD : AC_SH3ADD;
            result.op.undefined = funct3 != 2 && funct3 != 4 && funct3 != 6;
        } else if (zicond) {
            intOp.aluCode = funct3 == 5 ? AC_EQZ : AC_NEZ;
            result.op.undefined = funct3 != 5 && funct3 != 7;
        } else if (immediate) {
            result.op.undefined = shift && funct7 != 0 && !(funct3 == 5 && funct7 == 0x20);
        } else {
            if (funct3 == 0 && funct7 == 0x20) intOp.aluCode = AC_SUB;
            result.op.undefined = funct7 != 0 && !(funct7 == 0x20 && (funct3 == 0 || funct3 == 5));
        }
        rsd::RISCV_IntOperandImmShift shiftIn{};
        shiftIn.shift = shift ? isf.rs2 : 0;
        shiftIn.shiftType = !shift ? ST_ROR : funct3 == 1 ? ST_LSL : funct7 == 0 ? ST_LSR : ST_ASR;
        shiftIn.isRegShift = !immediate;
        shiftIn.immType = immediate ? RISCV_IMM_I : RISCV_IMM_R;
        if (immediate) shiftIn.imm = shift ? isf.rs2 : signedImm12(rsd::RISCV_ISF_I::get(insn).imm);
        shiftIn.put(intOp.shiftIn);
        result.op.operand.set_intOp(intOp);
        return result;
    }

    // Decoder.sv:453 U immediate and the AUIPC x0 landing-pad encoding.
    LLMCPP_HELPER Decoded RISCV_DecodeUTypeInst(uint32_t insn, bool landingPadEnabled) {
        const auto isfU = rsd::RISCV_ISF_U::get(insn);
        const bool auipc = isfU.opCode == RISCV_AUIPC;
        const bool isLandingPad = auipc && landingPadEnabled && isfU.rd == rsd_cfg::ZERO_REGISTER;
        auto result = singleOp(MOP_TYPE_INT, isLandingPad ? INT_MOP_TYPE_LPL_CHECK : INT_MOP_TYPE_ALU,
                               auipc && !isLandingPad ? OOT_PC : OOT_REG, OOT_IMM,
                               isfU.rd != rsd_cfg::ZERO_REGISTER);
        rsd::IntMicroOpOperand intOp{};
        intOp.dstRegNum.regNum = isfU.rd;
        intOp.srcRegNumA.regNum = isLandingPad ? rsd_cfg::TEMPORARY_REGISTER_2 : 0;
        intOp.shiftType = true;
        intOp.aluCode = AC_ADD;
        const rsd::RISCV_IntOperandImmShift shiftIn{0, isLandingPad ? ST_LSL : ST_ROR,
                                                    true, isfU.imm, RISCV_IMM_U};
        shiftIn.put(intOp.shiftIn);
        result.op.operand.set_intOp(intOp);
        return result;
    }

    // Decoder.sv:563,660,764 Control transfers and their prediction metadata.
    LLMCPP_HELPER Decoded RISCV_DecodeBranch(const Isf& isf, uint32_t insn, bool landingPadEnabled) {
        using namespace rsd_cfg;
        const bool jal = isf.opCode == RISCV_JAL;
        const bool jalr = isf.opCode == RISCV_JALR;
        const bool conditional = !jal && !jalr;
        auto result = singleOp(MOP_TYPE_INT, jalr ? INT_MOP_TYPE_RIJ : INT_MOP_TYPE_BR,
                               jal ? OOT_PC : OOT_REG, conditional ? OOT_REG : OOT_IMM,
                               !conditional && isf.rd != ZERO_REGISTER);
        auto& info = result.insnInfo;
        info.writePC = true;
        info.isCall = !conditional && isf.rd == LINK_REGISTER;
        info.isReturn = jalr && isf.rs1 == LINK_REGISTER && isf.rd == ZERO_REGISTER;
        info.isRelBranch = !jalr;
        rsd::BrMicroOpOperand brOp{};
        brOp.dstRegNum.regNum = conditional ? 0 : isf.rd;
        brOp.srcRegNumA.regNum = jal ? 0 : isf.rs1;
        brOp.srcRegNumB.regNum = conditional ? isf.rs2 : 0;
        if (jal) {
            const auto isfJ = rsd::RISCV_ISF_J::get(insn);
            brOp.brDisp = (isfJ.imm20 << 19) | (isfJ.imm19_12 << 11) |
                          (isfJ.imm11 << 10) | isfJ.imm10_1;
        } else if (jalr) {
            brOp.brDisp = signedImm12(rsd::RISCV_ISF_I::get(insn).imm);
            result.op.undefined = isf.funct3 != 0;
            result.op.nextELP = landingPadEnabled && isf.rs1 != LINK_REGISTER &&
                                isf.rs1 != TEMPORARY_REGISTER_0 && isf.rs1 != TEMPORARY_REGISTER_2;
        } else {
            const auto isfB = rsd::RISCV_ISF_B::get(insn);
            brOp.brDisp = signedImm12((isfB.imm12 << 11) | (isfB.imm11 << 10) |
                                      (isfB.imm10_5 << 4) | isfB.imm4_1);
            result.op.cond = isf.funct3;
            result.op.undefined = isf.funct3 == 2 || isf.funct3 == 3;
        }
        result.op.operand.set_brOp(brOp);
        return result;
    }

    // Decoder.sv:883,1000,1555 Loads, stores and serialized atomic operations.
    LLMCPP_HELPER Decoded RISCV_DecodeMemOp(const Isf& isf, uint32_t insn) {
        const bool atomic = isf.opCode == RISCV_AMO;
        const bool fp = isf.opCode == RISCV_F_LD || isf.opCode == RISCV_F_ST;
        const bool load = isf.opCode == RISCV_LD || isf.opCode == RISCV_F_LD;
        const unsigned funct5 = isf.funct7 >> 2;
        const bool lr = atomic && funct5 == 2;
        const bool sc = atomic && funct5 == 3;
        const unsigned funct3 = isf.funct3;
        const auto subType = load || lr ? MEM_MOP_TYPE_LOAD : !atomic || sc ? MEM_MOP_TYPE_STORE : MEM_MOP_TYPE_ZAAMO;
        auto result = singleOp(MOP_TYPE_MEM, subType, OOT_REG, load ? OOT_IMM : OOT_REG,
                               (load || atomic) && (fp || isf.rd != rsd_cfg::ZERO_REGISTER), atomic);
        rsd::MemMicroOpOperand memOp{};
        memOp.dstRegNum = {fp, load || atomic ? isf.rd : uint8_t{0}};
        memOp.srcRegNumA.regNum = isf.rs1;
        memOp.srcRegNumB = {fp, load || lr ? uint8_t{0} : isf.rs2};
        memOp.isRegAddr = true;
        memOp.isAddAddr = !atomic;
        memOp.memAccessMode = {funct3 < 4, isf.funct3};
        memOp.memAccessMode.size &= 3;
        if (atomic) {
            memOp.isZalrsc = lr || sc;
            switch (funct5) {
                case 0: memOp.amoCode = 1; break; // ADD
                case 1: case 2: case 3: break;   // SWAP, LR, SC
                case 4: memOp.amoCode = 2; break; // XOR
                case 12: memOp.amoCode = 3; break; // AND
                case 8: memOp.amoCode = 4; break; // OR
                case 16: memOp.amoCode = 5; break; // MIN
                case 20: memOp.amoCode = 6; break; // MAX
                case 24: memOp.amoCode = 7; break; // MINU
                case 28: memOp.amoCode = 8; break; // MAXU
                default: result.op.undefined = true; break;
            }
            result.op.undefined |= funct3 != 2 || (lr && isf.rs2 != 0);
        } else {
            if (load) {
                memOp.addrIn.imm = rsd::RISCV_ISF_I::get(insn).imm;
            } else {
                const auto isfS = rsd::RISCV_ISF_S::get(insn);
                memOp.addrIn.imm = (isfS.imm2 << 5) | isfS.imm1;
            }
            result.op.undefined = fp ? funct3 != 2 : !(funct3 <= 2 || (load && (funct3 == 4 || funct3 == 5)));
        }
        result.op.operand.set_memOp(memOp);
        return result;
    }

    // Decoder.sv:1122 RV32M selects the multiply/divide pipeline.
    LLMCPP_HELPER Decoded RISCV_DecodeComplexOp(const Isf& isf) {
        const bool isMul = isf.funct3 < 4;
        auto result = singleOp(MOP_TYPE_COMPLEX, isMul ? COMPLEX_MOP_TYPE_MUL : COMPLEX_MOP_TYPE_DIV,
                               OOT_REG, OOT_REG, isf.rd != rsd_cfg::ZERO_REGISTER);
        rsd::ComplexMicroOpOperand complexOp{};
        complexOp.dstRegNum.regNum = isf.rd;
        complexOp.srcRegNumA.regNum = isf.rs1;
        complexOp.srcRegNumB.regNum = isf.rs2;
        complexOp.mulGetUpper = isf.funct3 != 0;
        complexOp.mulCode = isMul ? isf.funct3 : 0;
        complexOp.divCode = isMul ? 0 : isf.funct3 - 4;
        result.op.operand.set_complexOp(complexOp);
        return result;
    }

    // Decoder.sv:1237 Only FENCE and FENCE.I are defined in MISC-MEM.
    LLMCPP_HELPER Decoded RISCV_DecodeMiscMem(const Isf& isf) {
        auto result = singleOp(MOP_TYPE_MEM, MEM_MOP_TYPE_FENCE, OOT_IMM, OOT_IMM, false, true);
        rsd::MiscMemMicroOpOperand miscMemOp{};
        miscMemOp.fence = isf.funct3 <= 1;
        miscMemOp.fenceI = isf.funct3 == 1;
        result.op.undefined = !miscMemOp.fence;
        result.op.operand.set_miscMemOp(miscMemOp);
        return result;
    }

    // Decoder.sv:1451 CSR accesses and privileged instructions serialize.
    LLMCPP_HELPER Decoded RISCV_DecodeSystem(uint32_t insn) {
        const auto isf = rsd::RISCV_ISF_SYSTEM::get(insn);
        if (isf.funct3 != 0) {
            auto result = singleOp(MOP_TYPE_MEM, MEM_MOP_TYPE_CSR, OOT_REG, OOT_IMM,
                                   isf.rd != rsd_cfg::ZERO_REGISTER, true);
            rsd::MemMicroOpOperand memOp{};
            memOp.dstRegNum.regNum = isf.rd;
            memOp.srcRegNumA.regNum = isf.rs1;
            memOp.addrIn.imm = isf.funct12;
            memOp.csrCtrl.isImm = isf.funct3 >= 4;
            memOp.csrCtrl.imm = isf.rs1;
            const unsigned action = isf.funct3 & 3;
            memOp.csrCtrl.code = action == 2 ? CSR_SET : action == 3 ? CSR_CLEAR : CSR_WRITE;
            result.op.undefined = isf.funct3 == 4;
            result.op.operand.set_memOp(memOp);
            return result;
        }
        const bool wfi = isf.funct12 == 0x105;
        auto result = singleOp(wfi ? MOP_TYPE_INT : MOP_TYPE_MEM,
                               wfi ? uint8_t{INT_MOP_TYPE_ALU} : uint8_t{MEM_MOP_TYPE_ENV},
                               OOT_IMM, OOT_IMM, false, true);
        rsd::SystemMicroOpOperand systemOp{};
        systemOp.isEnv = true;
        result.op.undefined = isf.rd != 0 || isf.rs1 != 0;
        switch (isf.funct12) {
            case 0: systemOp.envCode = ENV_CALL; break;
            case 1: case 0x105: systemOp.envCode = ENV_BREAK; break;
            case 0x102: systemOp.envCode = ENV_SRET; break;
            case 0x302: systemOp.envCode = ENV_MRET; break;
            default: result.op.undefined = true; break;
        }
        result.op.operand.set_systemOp(systemOp);
        return result;
    }

    enum : uint8_t {
        FC_ADD, FC_SUB, FC_MUL, FC_DIV, FC_SQRT, FC_SGNJ, FC_SGNJN, FC_SGNJX,
        FC_FMIN, FC_FMAX, FC_FCVT_WS, FC_FCVT_WUS, FC_FMV_XW, FC_FEQ, FC_FLT,
        FC_FLE, FC_FCLASS, FC_FCVT_SW, FC_FCVT_SWU, FC_FMV_WX,
        FC_FMADD, FC_FMSUB, FC_FNMSUB, FC_FNMADD
    };

    // OpFormat.sv:931 Decode FP function fields and reject reserved combinations.
    LLMCPP_HELPER bool validRoundingMode(unsigned rm) { return rm <= 4 || rm == 7; }

    LLMCPP_HELPER int fpCode(const Isf& isf) {
        const int rm = isf.funct3;
        const int rs2 = isf.rs2;
        const bool validRM = validRoundingMode(rm);
        switch (isf.funct7) {
            case 0x00: return validRM ? FC_ADD : -1;
            case 0x04: return validRM ? FC_SUB : -1;
            case 0x08: return validRM ? FC_MUL : -1;
            case 0x0c: return validRM ? FC_DIV : -1;
            case 0x2c: return validRM && rs2 == 0 ? FC_SQRT : -1;
            case 0x10: return rm <= 2 ? FC_SGNJ + rm : -1;
            case 0x14: return rm <= 1 ? FC_FMIN + rm : -1;
            case 0x60: return validRM && rs2 <= 1 ? FC_FCVT_WS + rs2 : -1;
            case 0x70: return rs2 != 0 || rm > 1 ? -1 : rm == 0 ? FC_FMV_XW : FC_FCLASS;
            case 0x50: return rm <= 2 ? FC_FLE - rm : -1;
            case 0x68: return validRM && rs2 <= 1 ? FC_FCVT_SW + rs2 : -1;
            case 0x78: return rm == 0 && rs2 == 0 ? FC_FMV_WX : -1;
            default: return -1;
        }
    }

    // Decoder.sv:1668,1767 Floating-point operations, including three-source FMA.
    LLMCPP_HELPER Decoded RISCV_DecodeFPOp(const Isf& isf, uint32_t insn) {
        const bool fma = isf.opCode != RISCV_F_OP;
        const auto isfR4 = rsd::RISCV_ISF_R4::get(insn);
        const int code = fma ? FC_FMADD + ((isf.opCode - RISCV_F_FMADD) >> 2) : fpCode(isf);
        if (code < 0 || (fma && (isfR4.funct2 != 0 || !validRoundingMode(isf.funct3)))) {
            Decoded result{};
            result.op.undefined = true;
            return result;
        }
        const bool dstFP = code < FC_FCVT_WS || code > FC_FCLASS;
        const bool rs1FP = code < FC_FCVT_SW || code > FC_FMV_WX;
        const bool readrs2 = code != FC_SQRT && code != FC_FCLASS &&
                             !(code >= FC_FCVT_WS && code <= FC_FMV_XW) && rs1FP;
        const auto subType = fma ? FP_MOP_TYPE_FMA : code <= FC_SUB ? FP_MOP_TYPE_ADD :
                             code == FC_MUL ? FP_MOP_TYPE_MUL : code == FC_DIV ? FP_MOP_TYPE_DIV :
                             code == FC_SQRT ? FP_MOP_TYPE_SQRT : FP_MOP_TYPE_OTHER;
        auto result = singleOp(MOP_TYPE_FP, subType, OOT_REG, readrs2 ? OOT_REG : OOT_IMM,
                               dstFP || isf.rd != rsd_cfg::ZERO_REGISTER);
        result.op.opTypeC = fma ? OOT_REG : OOT_IMM;
        rsd::FPMicroOpOperand fpOp{};
        fpOp.dstRegNum = {dstFP, isf.rd};
        fpOp.srcRegNumA = {rs1FP, isf.rs1};
        fpOp.srcRegNumB = {true, isf.rs2};
        fpOp.srcRegNumC = {true, fma ? isfR4.rs3 : uint8_t{0}};
        fpOp.fpuCode = code;
        fpOp.rm = isf.funct3;
        result.op.operand.set_fpOp(fpOp);
        return result;
    }

    // Decoder.sv:2085 Illegal instruction and instruction-access exceptions.
    LLMCPP_HELPER Decoded RISCV_DecodeIllegal(bool illegalPC) {
        auto result = singleOp(MOP_TYPE_MEM, MEM_MOP_TYPE_ENV, OOT_IMM, OOT_IMM, false, true);
        rsd::SystemMicroOpOperand systemOp{};
        systemOp.isEnv = true;
        systemOp.envCode = illegalPC ? ENV_INSN_VIOLATION : ENV_INSN_ILLEGAL;
        result.op.operand.set_systemOp(systemOp);
        return result;
    }

    // Decoder.sv:2122 Opcode dispatch; replace undefined encodings with a trap.
    LLMCPP_HELPER Decoded decode(uint32_t insn, bool illegalPC, bool landingPadEnabled, bool fpStateEnabled) {
        if (illegalPC) return RISCV_DecodeIllegal(true);
        const auto isf = Isf::get(insn);
        Decoded result;
        switch (isf.opCode) {
            case RISCV_F_LD: case RISCV_F_ST:
                if (!fpStateEnabled) return RISCV_DecodeIllegal(false);
                [[fallthrough]];
            case RISCV_LD: case RISCV_ST: case RISCV_AMO:
                result = RISCV_DecodeMemOp(isf, insn);
                break;
            case RISCV_BR: case RISCV_JAL: case RISCV_JALR:
                result = RISCV_DecodeBranch(isf, insn, landingPadEnabled);
                break;
            case RISCV_OP_IMM:
                result = RISCV_DecodeOp(isf, insn, true);
                break;
            case RISCV_OP:
                result = isf.funct7 == 1 ? RISCV_DecodeComplexOp(isf) : RISCV_DecodeOp(isf, insn, false);
                break;
            case RISCV_LUI: case RISCV_AUIPC:
                result = RISCV_DecodeUTypeInst(insn, landingPadEnabled);
                break;
            case RISCV_MISC_MEM:
                result = RISCV_DecodeMiscMem(isf);
                break;
            case RISCV_SYSTEM:
                result = RISCV_DecodeSystem(insn);
                break;
            case RISCV_F_OP: case RISCV_F_FMADD: case RISCV_F_FMSUB:
            case RISCV_F_FNMSUB: case RISCV_F_FNMADD:
                if (!fpStateEnabled) return RISCV_DecodeIllegal(false);
                result = RISCV_DecodeFPOp(isf, insn);
                break;
            default:
                return RISCV_DecodeIllegal(false);
        }
        return result.op.undefined ? RISCV_DecodeIllegal(false) : result;
    }

    // PreDecodeStage.sv:47,82 Check the PC's region, then forward lane context.
    LLMCPP_HELPER bool illegalPC(uint32_t pc) {
        using namespace rsd_cfg;
        return !((LOG_ADDR_ROM_BEGIN <= pc && pc <= LOG_ADDR_ROM_END) ||
                 (LOG_ADDR_RAM_BEGIN <= pc && pc <= LOG_ADDR_RAM_END) ||
                 (LOG_ADDR_UNCACHABLE_BEGIN <= pc && pc <= LOG_ADDR_UNCACHABLE_END) ||
                 (LOG_ADDR_SERIAL_BEGIN <= pc && pc <= LOG_ADDR_SERIAL_END) ||
                 (LOG_ADDR_CLINT_BEGIN <= pc && pc <= LOG_ADDR_CLINT_END) ||
                 (LOG_ADDR_PLIC_BEGIN <= pc && pc <= LOG_ADDR_PLIC_END));
    }

    LLMCPP_HELPER void decodeLane(const In_0& in, const llmcpp::u128& pipeReg,
                                  llmcpp::BV<Next::W>& nextStage) {
        const auto insn = Prev::insn(pipeReg);
        const auto pc = Prev::pc(pipeReg);
        const auto decoded = decode(insn, illegalPC(pc), in.csrUnit_xLPE, in.csrUnit_fpStateEnabled);
        Next::set_valid(nextStage, true);
        Next::set_insn(nextStage, insn);
        Next::set_pc(nextStage, pc);
        Next::set_brPred(nextStage, Prev::brPred(pipeReg));
        llmcpp::u128 op{};
        decoded.op.put(op);
        Next::set_microOps_1(nextStage, op);
        uint8_t insnInfo{};
        decoded.insnInfo.put(insnInfo);
        Next::set_insnInfo(nextStage, insnInfo);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 1 outputs:
    //   ctrl_pdStageEmpty
    out.ctrl_pdStageEmpty = q.valid == 0;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   port_nextStage_0 port_nextStage_1
    //   inputs that become readable at this phase (6):
    //     csrUnit_fpStateEnabled csrUnit_xLPE ctrl_pdStage port_rst prev_nextStage_0 prev_nextStage_1
    // PreDecodeStage.sv:78 Stall, clear and reset suppress valid, not occupancy.
    const bool blocked = in.port_rst || Ctrl::stall(in.ctrl_pdStage) || Ctrl::clear(in.ctrl_pdStage);
    const unsigned visible = blocked ? 0 : q.valid;
    // Invalid lanes need no decoding; write a width-clean zero value.
    out.port_nextStage_0 = {};
    out.port_nextStage_1 = {};
    llmcpp::BV<Next::W>* nextStage[rsd_cfg::DECODE_WIDTH] = {
        &out.port_nextStage_0, &out.port_nextStage_1
    };
    for (unsigned pending = visible; pending; pending &= pending - 1) {
        const unsigned lane = __builtin_ctz(pending);
        decodeLane(in, q.pipeReg[lane], *nextStage[lane]);
    }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // PreDecodeStage.sv:34 Reset only the valid bits; clear does not affect capture.
    if (in.port_rst) {
        d.valid = 0;
    } else if (!PreDecodeStage_io::ctrl_pdStage_t::stall(in.ctrl_pdStage)) {
        using Prev = PreDecodeStage_io::prev_nextStage_t;
        const llmcpp::u128* prev[rsd_cfg::DECODE_WIDTH] = {
            &in.prev_nextStage_0, &in.prev_nextStage_1
        };
        d.valid = 0;
        for (unsigned lane = 0; lane < rsd_cfg::DECODE_WIDTH; ++lane) {
            d.pipeReg.at(lane) = *prev[lane];
            d.valid |= Prev::valid(*prev[lane]) << lane;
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
static_assert(std::is_same_v<PreDecodeStage::In, PreDecodeStage_In> && std::is_same_v<PreDecodeStage::Out, PreDecodeStage_Out> && PreDecodeStage::kFrameV3, "PreDecodeStage: the generated frame was changed");
