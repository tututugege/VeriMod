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
    // PreDecodeStage holds the fetched lanes, reports empty from state, and
    // runs one Decoder per lane in phase 0. The edge captures the fetch bundle.
    using Fetch = PreDecodeStage_io::prev_nextStage_t;
    using Decode = PreDecodeStage_io::port_nextStage_t;
    using Control = PreDecodeStage_io::ctrl_pdStage_t;
    using Insn = rsd::RISCV_ISF_Common;

    enum Opcode : uint8_t {
        Load = 0x03, FLoad = 0x07, Fence = 0x0f, OpImm = 0x13, Auipc = 0x17,
        Store = 0x23, FStore = 0x27, Atomic = 0x2f, Op = 0x33, Lui = 0x37,
        Fmadd = 0x43, Fmsub = 0x47, Fnmsub = 0x4b, Fnmadd = 0x4f, Fp = 0x53,
        Branch = 0x63, Jalr = 0x67, Jal = 0x6f, System = 0x73
    };
    enum OperandType : uint8_t { Reg = 0, Imm = 1, PC = 2 };
    enum MicroOpType : uint8_t { Int = 0, Complex = 1, Mem = 2, Float = 3 };
    enum IntType : uint8_t { Alu = 0, Shift = 1, Br = 2, Rij = 3, LandingPad = 4 };
    enum MemType : uint8_t { Read = 0, Write = 1, Csr = 4, Barrier = 5, Env = 6, Amo = 7 };
    enum EnvCode : uint8_t {
        EnvCall = 0, EnvBreak = 1, EnvSret = 2, EnvMret = 3, IllegalInsn = 4, IllegalPC = 5
    };
    enum FpuCode : uint8_t {
        FAdd, FSub, FMul, FDiv, FSqrt, FSgnj, FSgnjn, FSgnjx, FMin, FMax,
        FCvtWS, FCvtWUS, FMvXW, FEq, FLt, FLe, FClass, FCvtSW, FCvtSWU, FMvWX,
        FMadd, FMsub, FNMsub, FNMadd, InvalidFp
    };

    LLMCPP_HELPER uint32_t signExtend(uint32_t value, unsigned width) {
        const uint32_t sign = 1u << (width - 1);
        return (value ^ sign) - sign;
    }

    // Decoder/Decoder.sv:50, 180, 315, 387, 1800 Integer ALU, upper immediates and extensions.
    LLMCPP_HELPER bool decodeInt(uint32_t word, const Insn& insn, bool xLPE, rsd::OpInfo& op) {
        constexpr uint8_t aluCode[] = {0, 7, 2, 3, 4, 7, 6, 7};
        const auto f3 = insn.funct3;
        const auto f7 = insn.funct7;
        const bool immediate = insn.opCode == OpImm;
        const bool upper = insn.opCode == Auipc || insn.opCode == Lui;
        const bool landing = insn.opCode == Auipc && insn.rd == rsd_cfg::ZERO_REGISTER && xLPE;
        const bool zba = insn.opCode == Op && f7 == 0x10;
        const bool zicond = insn.opCode == Op && f7 == 0x07;
        const bool shift = !upper && !zba && !zicond && (f3 == 1 || f3 == 5);

        rsd::IntMicroOpOperand operand;
        operand.dstRegNum.regNum = insn.rd;
        operand.srcRegNumA.regNum = upper ? (landing ? rsd_cfg::TEMPORARY_REGISTER_2 : 0) : insn.rs1;
        operand.srcRegNumB.regNum = immediate || upper ? 0 : insn.rs2;
        operand.shiftType = !immediate;
        rsd::RISCV_IntOperandImmShift shiftIn;
        shiftIn.isRegShift = !immediate;
        shiftIn.shift = shift ? insn.rs2 : 0;
        shiftIn.shiftType = landing || (shift && f3 == 1) ? 0 :
                            shift && f7 == 0 ? 1 : shift && f7 == 0x20 ? 2 : 3;

        if (upper) {
            shiftIn.immType = 3;
            shiftIn.imm = rsd::RISCV_ISF_U::get(word).imm;
        } else if (immediate) {
            shiftIn.immType = 1;
            shiftIn.imm = shift ? insn.rs2 : signExtend(rsd::RISCV_ISF_I::get(word).imm, 12);
            operand.aluCode = aluCode[f3];
            if (shift && f7 != 0 && !(f3 == 5 && f7 == 0x20)) return false;
        } else if (zba) {
            if (f3 != 2 && f3 != 4 && f3 != 6) return false;
            operand.aluCode = 9 + f3 / 2;
        } else if (zicond) {
            if (f3 != 5 && f3 != 7) return false;
            operand.aluCode = f3 == 5 ? 8 : 9;
        } else {
            if (f7 != 0 && !(f7 == 0x20 && (f3 == 0 || f3 == 5))) return false;
            operand.aluCode = f3 == 0 && f7 == 0x20 ? 1 : aluCode[f3];
        }
        shiftIn.put(operand.shiftIn);
        op.operand.set_intOp(operand);
        op.mopSubType.set_intType(landing ? LandingPad : shift ? Shift : Alu);
        op.opTypeA = insn.opCode == Auipc && !landing ? PC : Reg;
        op.opTypeB = immediate || upper ? Imm : Reg;
        op.writeReg = insn.rd != rsd_cfg::ZERO_REGISTER;
        return true;
    }

    // Decoder/Decoder.sv:501 JAL, JALR and conditional branches.
    LLMCPP_HELPER bool decodeBranch(uint32_t word, const Insn& insn, bool xLPE,
                                    rsd::OpInfo& op, rsd::InsnInfo& info) {
        constexpr uint8_t branchCond[] = {0, 1, 2, 2, 4, 5, 6, 7};
        const bool conditional = insn.opCode == Branch;
        const bool indirect = insn.opCode == Jalr;
        rsd::BrMicroOpOperand operand;
        if (conditional) {
            if (insn.funct3 == 2 || insn.funct3 == 3) return false;
            const auto b = rsd::RISCV_ISF_B::get(word);
            operand.brDisp = signExtend((b.imm12 << 11) | (b.imm11 << 10) |
                                        (b.imm10_5 << 4) | b.imm4_1, 12);
            operand.srcRegNumA.regNum = insn.rs1;
            operand.srcRegNumB.regNum = insn.rs2;
            op.cond = branchCond[insn.funct3];
        } else if (indirect) {
            if (insn.funct3 != 0) return false;
            operand.brDisp = signExtend(rsd::RISCV_ISF_I::get(word).imm, 12);
            operand.srcRegNumA.regNum = insn.rs1;
            op.nextELP = xLPE && insn.rs1 != rsd_cfg::LINK_REGISTER &&
                         insn.rs1 != rsd_cfg::TEMPORARY_REGISTER_0 &&
                         insn.rs1 != rsd_cfg::TEMPORARY_REGISTER_2;
        } else {
            const auto j = rsd::RISCV_ISF_J::get(word);
            operand.brDisp = (j.imm20 << 19) | (j.imm19_12 << 11) | (j.imm11 << 10) | j.imm10_1;
        }
        operand.dstRegNum.regNum = conditional ? 0 : insn.rd;
        op.operand.set_brOp(operand);
        op.mopSubType.set_intType(indirect ? Rij : Br);
        op.opTypeA = insn.opCode == Jal ? PC : Reg;
        op.opTypeB = conditional ? Reg : Imm;
        op.writeReg = !conditional && insn.rd != rsd_cfg::ZERO_REGISTER;
        info.writePC = true;
        info.isCall = !conditional && insn.rd == rsd_cfg::LINK_REGISTER;
        info.isReturn = indirect && insn.rs1 == rsd_cfg::LINK_REGISTER && insn.rd == rsd_cfg::ZERO_REGISTER;
        info.isRelBranch = !indirect;
        return true;
    }

    // Decoder/Decoder.sv:799, 921, 1490 Integer and FP loads/stores and atomics.
    LLMCPP_HELPER bool decodeMem(uint32_t word, const Insn& insn, bool fp, rsd::OpInfo& op) {
        const bool atomic = insn.opCode == Atomic;
        const auto f3 = insn.funct3;
        bool load = insn.opCode == Load || insn.opCode == FLoad;
        rsd::MemMicroOpOperand operand;
        if (atomic) {
            const unsigned funct5 = insn.funct7 >> 2;
            load = funct5 == 2;
            const bool sc = funct5 == 3;
            if (f3 != 2 || (load && insn.rs2 != 0)) return false;
            switch (funct5) {
                case 1: case 2: case 3: break; // SWAP, LR, SC use the default AMO code.
                case 0: operand.amoCode = 1; break;
                case 4: operand.amoCode = 2; break;
                case 12: operand.amoCode = 3; break;
                case 8: operand.amoCode = 4; break;
                case 16: operand.amoCode = 5; break;
                case 20: operand.amoCode = 6; break;
                case 24: operand.amoCode = 7; break;
                case 28: operand.amoCode = 8; break;
                default: return false;
            }
            operand.isZalrsc = load || sc;
            op.mopSubType.set_memType(load ? Read : sc ? Write : Amo);
            op.serialized = true;
        } else {
            if (fp ? f3 != 2 : f3 > 2 && !(load && (f3 == 4 || f3 == 5))) return false;
            operand.addrIn.imm = load ? rsd::RISCV_ISF_I::get(word).imm : (insn.funct7 << 5) | insn.rd;
            operand.isAddAddr = true;
            op.mopSubType.set_memType(load ? Read : Write);
        }
        operand.dstRegNum = {fp, load || atomic ? insn.rd : uint8_t{0}};
        operand.srcRegNumA.regNum = insn.rs1;
        operand.srcRegNumB = {fp, load ? uint8_t{0} : insn.rs2};
        operand.isRegAddr = true;
        operand.memAccessMode.isSigned = f3 < 4;
        operand.memAccessMode.size = f3 & 3;
        op.operand.set_memOp(operand);
        op.mopType = Mem;
        op.opTypeB = load && !atomic ? Imm : Reg;
        op.writeReg = (load || atomic) && (fp || insn.rd != rsd_cfg::ZERO_REGISTER);
        return true;
    }

    // Decoder/Decoder.sv:1035 RV32M.
    LLMCPP_HELPER void decodeMulDiv(const Insn& insn, rsd::OpInfo& op) {
        const bool multiply = insn.funct3 < 4;
        rsd::ComplexMicroOpOperand operand;
        operand.dstRegNum.regNum = insn.rd;
        operand.srcRegNumA.regNum = insn.rs1;
        operand.srcRegNumB.regNum = insn.rs2;
        operand.mulGetUpper = insn.funct3 != 0;
        operand.mulCode = multiply ? insn.funct3 : 0;
        operand.divCode = multiply ? 0 : insn.funct3 - 4;
        op.operand.set_complexOp(operand);
        op.mopType = Complex;
        op.mopSubType.set_complexType(!multiply);
        op.writeReg = insn.rd != rsd_cfg::ZERO_REGISTER;
    }

    // Decoder/Decoder.sv:1157 FENCE and FENCE.I.
    LLMCPP_HELPER bool decodeFence(const Insn& insn, rsd::OpInfo& op) {
        if (insn.funct3 > 1) return false;
        rsd::MiscMemMicroOpOperand operand;
        operand.fence = true;
        operand.fenceI = insn.funct3 == 1;
        op.operand.set_miscMemOp(operand);
        op.mopType = Mem;
        op.mopSubType.set_memType(Barrier);
        op.opTypeA = Imm;
        op.opTypeB = Imm;
        op.serialized = true;
        return true;
    }

    // Decoder/Decoder.sv:1263, 1354 CSR and privileged instructions.
    LLMCPP_HELPER void emitEnv(EnvCode code, bool wfi, rsd::OpInfo& op) {
        rsd::SystemMicroOpOperand operand;
        operand.isEnv = true;
        operand.envCode = code;
        op.operand.set_systemOp(operand);
        op.mopType = wfi ? Int : Mem;
        op.mopSubType.set_memType(wfi ? uint8_t{Alu} : uint8_t{Env});
        op.opTypeA = Imm;
        op.opTypeB = Imm;
        op.serialized = true;
    }

    LLMCPP_HELPER bool decodeSystem(uint32_t word, const Insn& insn, rsd::OpInfo& op) {
        const auto sys = rsd::RISCV_ISF_SYSTEM::get(word);
        if (insn.funct3 == 0) {
            if (insn.rd != 0 || insn.rs1 != 0) return false;
            switch (sys.funct12) {
                case 0: emitEnv(EnvCall, false, op); break;
                case 1: emitEnv(EnvBreak, false, op); break;
                case 0x102: emitEnv(EnvSret, false, op); break;
                case 0x302: emitEnv(EnvMret, false, op); break;
                case 0x105: emitEnv(EnvBreak, true, op); break;
                default: return false;
            }
        } else {
            if (insn.funct3 == 4) return false;
            rsd::MemMicroOpOperand operand;
            operand.dstRegNum.regNum = insn.rd;
            operand.srcRegNumA.regNum = insn.rs1;
            operand.addrIn.imm = sys.funct12;
            operand.csrCtrl.imm = insn.rs1;
            operand.csrCtrl.isImm = insn.funct3 >= 5;
            operand.csrCtrl.code = insn.funct3 & 3;
            op.operand.set_memOp(operand);
            op.mopType = Mem;
            op.mopSubType.set_memType(Csr);
            op.opTypeB = Imm;
            op.writeReg = insn.rd != rsd_cfg::ZERO_REGISTER;
            op.serialized = true;
        }
        return true;
    }

    // Decoder/OpFormat.sv:931 RV32F operation selection and reserved encodings.
    LLMCPP_HELPER FpuCode fpCode(const Insn& insn) {
        const auto f3 = insn.funct3;
        const auto rs2 = insn.rs2;
        const bool validRM = f3 <= 4 || f3 == 7;
        switch (insn.funct7) {
            case 0x00: return validRM ? FAdd : InvalidFp;
            case 0x04: return validRM ? FSub : InvalidFp;
            case 0x08: return validRM ? FMul : InvalidFp;
            case 0x0c: return validRM ? FDiv : InvalidFp;
            case 0x2c: return validRM && rs2 == 0 ? FSqrt : InvalidFp;
            case 0x10: return f3 == 0 ? FSgnj : f3 == 1 ? FSgnjn : f3 == 2 ? FSgnjx : InvalidFp;
            case 0x14: return f3 == 0 ? FMin : f3 == 1 ? FMax : InvalidFp;
            case 0x60: return !validRM || rs2 > 1 ? InvalidFp : rs2 == 0 ? FCvtWS : FCvtWUS;
            case 0x70: return rs2 != 0 ? InvalidFp : f3 == 0 ? FMvXW : f3 == 1 ? FClass : InvalidFp;
            case 0x50: return f3 == 0 ? FLe : f3 == 1 ? FLt : f3 == 2 ? FEq : InvalidFp;
            case 0x68: return !validRM || rs2 > 1 ? InvalidFp : rs2 == 0 ? FCvtSW : FCvtSWU;
            case 0x78: return f3 == 0 && rs2 == 0 ? FMvWX : InvalidFp;
            default: return InvalidFp;
        }
    }

    // Decoder/Decoder.sv:1588, 1712 FP register and fused operations.
    LLMCPP_HELPER bool decodeFp(uint32_t word, const Insn& insn, rsd::OpInfo& op) {
        const bool fused = insn.opCode != Fp;
        rsd::FPMicroOpOperand operand;
        operand.rm = insn.funct3;
        operand.srcRegNumB = {true, insn.rs2};
        operand.srcRegNumC.isFP = true;
        bool dstFP = true;
        bool rs1FP = true;
        bool readRs2 = true;
        if (fused) {
            constexpr FpuCode fmaCode[] = {FMadd, FMsub, FNMsub, FNMadd};
            const auto r4 = rsd::RISCV_ISF_R4::get(word);
            if (r4.funct2 != 0 || operand.rm == 5 || operand.rm == 6) return false;
            operand.fpuCode = fmaCode[(insn.opCode - Fmadd) / 4];
            operand.srcRegNumC.regNum = r4.rs3;
            op.opTypeC = Reg;
            op.mopSubType.set_fpType(4);
        } else {
            constexpr uint8_t fpType[] = {0, 0, 1, 2, 3};
            const auto code = fpCode(insn);
            if (code == InvalidFp) return false;
            operand.fpuCode = code;
            dstFP = code < FCvtWS || code > FClass;
            rs1FP = code != FCvtSW && code != FCvtSWU && code != FMvWX;
            readRs2 = code != FSqrt && code != FCvtWS && code != FCvtWUS &&
                      code != FMvXW && code != FClass && rs1FP;
            op.mopSubType.set_fpType(code <= FSqrt ? fpType[code] : 5);
        }
        operand.dstRegNum = {dstFP, insn.rd};
        operand.srcRegNumA = {rs1FP, insn.rs1};
        op.operand.set_fpOp(operand);
        op.mopType = Float;
        op.opTypeB = readRs2 ? Reg : Imm;
        op.writeReg = dstFP || insn.rd != rsd_cfg::ZERO_REGISTER;
        return true;
    }

    // Decoder/Decoder.sv:2021, 2138 Dispatch and replace malformed instructions with an environment op.
    LLMCPP_HELPER rsd::OpInfo decodeInsn(uint32_t word, bool illegalPC, bool xLPE,
                                        bool fpEnabled, rsd::InsnInfo& info) {
        const auto insn = Insn::get(word);
        rsd::OpInfo op;
        op.cond = 2;  // COND_AL
        op.valid = true;
        op.last = true;
        op.opTypeC = Imm;
        bool legal = false;
        if (!illegalPC) {
            switch (insn.opCode) {
                case Load: case Store: case Atomic:
                    legal = decodeMem(word, insn, false, op);
                    break;
                case Branch: case Jal: case Jalr:
                    legal = decodeBranch(word, insn, xLPE, op, info);
                    break;
                case Op:
                    if (insn.funct7 == 1) {
                        decodeMulDiv(insn, op);
                        legal = true;
                        break;
                    }
                    [[fallthrough]];
                case OpImm: case Auipc: case Lui:
                    legal = decodeInt(word, insn, xLPE, op);
                    break;
                case Fence:
                    legal = decodeFence(insn, op);
                    break;
                case System:
                    legal = decodeSystem(word, insn, op);
                    break;
                case FLoad: case FStore:
                    legal = fpEnabled && decodeMem(word, insn, true, op);
                    break;
                case Fp: case Fmadd: case Fmsub: case Fnmsub: case Fnmadd:
                    legal = fpEnabled && decodeFp(word, insn, op);
                    break;
                default: break;
            }
        }
        if (!legal) emitEnv(illegalPC ? IllegalPC : IllegalInsn, false, op);
        info.isSerialized = op.serialized;
        return op;
    }

    // Pipeline/PreDecodeStage.sv:48 Check the logical memory map for an instruction access violation.
    LLMCPP_HELPER bool mappedPC(uint32_t pc) {
        using namespace rsd_cfg;
        if constexpr (PC_TAG != 0) {
            const uint32_t tag = 1u << (PC_WIDTH - 1);
            pc = (pc & (tag - 1)) | ((pc & tag) << PC_TAG);
        }
        return (pc >= LOG_ADDR_ROM_BEGIN && pc <= LOG_ADDR_ROM_END) ||
               (pc >= LOG_ADDR_RAM_BEGIN && pc <= LOG_ADDR_RAM_END) ||
               (pc >= LOG_ADDR_UNCACHABLE_BEGIN && pc <= LOG_ADDR_UNCACHABLE_END) ||
               (pc >= LOG_ADDR_SERIAL_BEGIN && pc <= LOG_ADDR_SERIAL_END) ||
               (pc >= LOG_ADDR_CLINT_BEGIN && pc <= LOG_ADDR_CLINT_END) ||
               (pc >= LOG_ADDR_PLIC_BEGIN && pc <= LOG_ADDR_PLIC_END);
    }

    // Pipeline/PreDecodeStage.sv:81 Decode even when stalled, cleared, or invalid.
    template <class Packed>
    LLMCPP_HELPER void decodeLane(const In_0& in, llmcpp::u128 entry, bool valid, Packed& result) {
        const auto word = Fetch::insn(entry);
        const auto pc = Fetch::pc(entry);
        rsd::InsnInfo info;
        const auto op = decodeInsn(word, !mappedPC(pc), in.csrUnit_xLPE, in.csrUnit_fpStateEnabled, info);
        llmcpp::u128 packedOp{};
        uint8_t packedInfo{};
        op.put(packedOp);
        info.put(packedInfo);
        result = {};
        Decode::set_valid(result, valid);
        Decode::set_insn(result, word);
        Decode::set_pc(result, pc);
        Decode::set_brPred(result, Fetch::brPred(entry));
        Decode::set_insnInfo(result, packedInfo);
        Decode::set_microOps_1(result, packedOp);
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
    const bool forward = !in.port_rst && !Control::stall(in.ctrl_pdStage) && !Control::clear(in.ctrl_pdStage);
    decodeLane(in, q.pipeReg[0], forward && (q.valid & 1), out.port_nextStage_0);
    decodeLane(in, q.pipeReg[1], forward && (q.valid & 2), out.port_nextStage_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
        d.valid = 0;
    } else if (!Control::stall(in.ctrl_pdStage)) {
        d.pipeReg.at(0) = in.prev_nextStage_0;
        d.pipeReg.at(1) = in.prev_nextStage_1;
        d.valid = Fetch::valid(in.prev_nextStage_0) | (Fetch::valid(in.prev_nextStage_1) << 1);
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
