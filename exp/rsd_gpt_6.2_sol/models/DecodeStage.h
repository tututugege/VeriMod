// DecodeStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module DecodeStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/DecodeStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/DecodeStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/DecodeStage_io.h"
struct DecodeStage {
  using In = DecodeStage_In; using Out = DecodeStage_Out; using Care = DecodeStage_Care; using Out_S = DecodeStage_Out_S;
  using In_0 = DecodeStage_In_0; using Out_0 = DecodeStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using PipeReg = llmcpp::BV<DecodeStage_io::prev_nextStage_t::W>;
      using PC_Path = rsd_cfg::uint_for_t<rsd_cfg::PC_WIDTH>;
      using AllDecodedMicroOpPath = rsd_cfg::uint_for_t<rsd_cfg::ALL_DECODED_MICRO_OP_WIDTH>;
      using InsnValidPath = rsd_cfg::uint_for_t<rsd_cfg::DECODE_WIDTH>;
      static constexpr unsigned RAS_ENTRY_NUM = 4;
      llmcpp::DArr<PipeReg, rsd_cfg::DECODE_WIDTH> pipeReg;
      InsnValidPath insnValidIn{};
      bool initiate{};
      AllDecodedMicroOpPath remainingValidMOps{};
      bool currentSerializeNextInsn{};
      bool prevELP{};
      llmcpp::DArr<PC_Path, RAS_ENTRY_NUM> ras;
      unsigned rasPtr{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint8_t insnInfo[rsd_cfg::DECODE_WIDTH]{};
      Q::InsnValidPath insnValidOut{};
      Q::AllDecodedMicroOpPath validMOpsInValidLanes{};
      Q::AllDecodedMicroOpPath serializedMOps{};
      Q::AllDecodedMicroOpPath landingPadFaults{};
      Q::AllDecodedMicroOpPath elps{};
      Q::AllDecodedMicroOpPath nextValidMOps{};
      int mopPickedIndex[rsd_cfg::DECODE_WIDTH]{};
      Q::InsnValidPath mopPicked{};
      bool complete{};
      bool nextSerializeNextInsn{};
      bool lastELP{};
      bool pushRAS{};
      bool popRAS{};
      Q::PC_Path nextRAS{};
      int addrCheckLane{};
      bool flushTriggered{};
      Q::PC_Path recoveredPC{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // DecodeStage, MicroOpPicker and DecodedBranchResolver: ph_state resolves and
    // picks from the registered bundle; ph_0 gates its outputs with clear;
    // ph_next advances the bundle, ELP state and return address stack.
    using PipeIn = DecodeStage_io::prev_nextStage_t;
    using PipeOut = DecodeStage_io::port_nextStage_t;
    using Control = DecodeStage_io::ctrl_idStage_t;
    using OpInfo = rsd::pk::OpInfo;
    using InsnInfo = rsd::pk::InsnInfo;
    using BranchPred = rsd::pk::BranchPred;
    using MicroOp = decltype(PipeIn::microOps_0(Q::PipeReg{}));
    using PC_Path = Q::PC_Path;
    using MopMask = Q::AllDecodedMicroOpPath;
    static constexpr int DECODE_WIDTH = rsd_cfg::DECODE_WIDTH;
    static constexpr int MICRO_OP_MAX_NUM = rsd_cfg::MICRO_OP_MAX_NUM;
    static constexpr uint8_t RISCV_JAL = 0x6f;
    static constexpr uint8_t MOP_TYPE_INT = 0, MOP_TYPE_MEM = 2;
    static constexpr uint8_t INT_MOP_TYPE_LPL_CHECK = 4, MEM_MOP_TYPE_ENV = 6;
    static constexpr uint8_t ENV_INSN_VIOLATION = 5, ENV_LPAD_FAIL = 7;
    static constexpr uint8_t OOT_IMM = 1, COND_AL = 2;
    static constexpr bool LP_NOT_EXPECTED = false;

    // Pipeline/DecodeStage.sv:33 Pick in program order until a serializing op.
    LLMCPP_HELPER MopMask pickMicroOps(MopMask req, Tmp& t) {
      for (int lane = 0; lane < DECODE_WIDTH && req; ++lane) {
        const int index = __builtin_ctzll(req);
        const bool serialized = (t.serializedMOps >> index) & 1;
        if (serialized && lane != 0) break;
        t.mopPicked |= 1ull << lane;
        t.mopPickedIndex[lane] = index;
        req &= req - 1;
        if (serialized) break;
      }
      return req;
    }

    // Pipeline/DecodeStage.sv:232 Map a micro-op index to its instruction lane.
    LLMCPP_HELPER int toInsnLane(int mopIndex) { return mopIndex / MICRO_OP_MAX_NUM; }

    LLMCPP_HELPER MopMask expandLanes(Q::InsnValidPath lanes) {
      constexpr MopMask laneMask = (1ull << MICRO_OP_MAX_NUM) - 1;
      MopMask mask = 0;
      for (auto pending = lanes; pending; pending &= pending - 1) {
        mask |= laneMask << (__builtin_ctzll(pending) * MICRO_OP_MAX_NUM);
      }
      return mask;
    }

    // Pipeline/DecodeStage.sv:259 Read the bundle's original valid bits, including
    // invalid instruction lanes: their stale ops can still occupy picker slots.
    LLMCPP_HELPER MopMask prepareMicroOps(const Q& q, Tmp& t) {
      MopMask originalValid = 0;
      const unsigned lanes = (1ull << DECODE_WIDTH) - 1;
      for (unsigned pending = lanes; pending; pending &= pending - 1) {
        const int lane = __builtin_ctz(pending);
        const auto& pipeReg = q.pipeReg[lane];
        for (int mop = 0; mop < MICRO_OP_MAX_NUM; ++mop) {
          const int offset = mop * OpInfo::W;
          const int index = lane * MICRO_OP_MAX_NUM + mop;
          if (PipeIn::microOps_0_valid(pipeReg, offset)) originalValid |= 1ull << index;
          if (PipeIn::microOps_0_serialized(pipeReg, offset)) t.serializedMOps |= 1ull << index;
        }
      }
      t.validMOpsInValidLanes = originalValid & expandLanes(q.insnValidIn);
      return q.initiate ? originalValid : q.remainingValidMOps;
    }

    // Pipeline/DecodeStage.sv:315 Serialize the first original valid micro-op.
    LLMCPP_HELPER void processSerializeNextInsn(Tmp& t) {
      if (!t.nextSerializeNextInsn || !t.validMOpsInValidLanes) return;
      const int index = __builtin_ctzll(t.validMOpsInValidLanes);
      InsnInfo::set_isSerialized(t.insnInfo[toInsnLane(index)], true);
      t.serializedMOps |= 1ull << index;
      t.nextSerializeNextInsn = false;
    }

    // Pipeline/DecodeStage.sv:341 Track ELP in program order and mark the ops
    // that become landing-pad faults. Instruction access faults retain priority.
    LLMCPP_HELPER void checkLandingPad(const Q& q, Tmp& t, MopMask curValidMOps) {
      bool currentELP = q.prevELP;
      const MopMask candidates = t.validMOpsInValidLanes | (curValidMOps & expandLanes(q.insnValidIn));
      for (MopMask pending = candidates; pending; pending &= pending - 1) {
        const int index = __builtin_ctzll(pending);
        const int lane = toInsnLane(index);
        const auto& pipeReg = q.pipeReg[lane];
        const int offset = (index % MICRO_OP_MAX_NUM) * OpInfo::W;
        if (currentELP) t.elps |= 1ull << index;
        if (!((t.validMOpsInValidLanes >> index) & 1)) continue;
        if (currentELP) {
          const auto type = PipeIn::microOps_0_mopType(pipeReg, offset);
          const bool check = type == MOP_TYPE_INT &&
              PipeIn::microOps_0_mopSubType_intType(pipeReg, offset) == INT_MOP_TYPE_LPL_CHECK;
          const bool accessFault = type == MOP_TYPE_MEM &&
              PipeIn::microOps_0_mopSubType_memType(pipeReg, offset) == MEM_MOP_TYPE_ENV &&
              PipeIn::microOps_0_operand_systemOp_envCode(pipeReg, offset) == ENV_INSN_VIOLATION;
          if (!check && !accessFault) {
            t.insnInfo[lane] = 0;
            InsnInfo::set_isSerialized(t.insnInfo[lane], true);
            t.landingPadFaults |= 1ull << index;
            t.serializedMOps |= 1ull << index;
            currentELP = LP_NOT_EXPECTED;
            continue;
          }
        }
        currentELP = PipeIn::microOps_0_nextELP(pipeReg, offset);
      }
    }

    // Pipeline/DecodeStage.sv:374 Form the replacement payload only if emitted.
    LLMCPP_HELPER MicroOp landingPadFault(const MicroOp& original) {
      MicroOp fault{};
      OpInfo::set_mopType(fault, MOP_TYPE_MEM);
      OpInfo::set_mopSubType_memType(fault, MEM_MOP_TYPE_ENV);
      OpInfo::set_operand_systemOp_isEnv(fault, true);
      OpInfo::set_operand_systemOp_envCode(fault, ENV_LPAD_FAIL);
      OpInfo::set_opTypeA(fault, OOT_IMM);
      OpInfo::set_opTypeB(fault, OOT_IMM);
      if constexpr (rsd_cfg::MICRO_OP_SOURCE_REG_NUM == 3) OpInfo::set_opTypeC(fault, OOT_IMM);
      OpInfo::set_cond(fault, COND_AL);
      OpInfo::set_valid(fault, true);
      OpInfo::set_mid(fault, OpInfo::mid(original));
      OpInfo::set_split(fault, OpInfo::split(original));
      OpInfo::set_last(fault, OpInfo::last(original));
      return fault;
    }

    // Pipeline/DecodeStage.sv:393 Retire ELP only through surviving instructions.
    LLMCPP_HELPER void finishBundle(const Q& q, Tmp& t, MopMask pickedValidMOps) {
      const MopMask survivingLanes = expandLanes(t.insnValidOut);
      t.complete = !(pickedValidMOps & expandLanes(q.insnValidIn));
      t.nextValidMOps = pickedValidMOps & survivingLanes;
      t.lastELP = q.prevELP;
      if (const MopMask surviving = t.validMOpsInValidLanes & survivingLanes) {
        const int index = 63 - __builtin_clzll(surviving);
        const auto& pipeReg = q.pipeReg[toInsnLane(index)];
        const int offset = (index % MICRO_OP_MAX_NUM) * OpInfo::W;
        t.lastELP = !((t.landingPadFaults >> index) & 1) &&
            PipeIn::microOps_0_nextELP(pipeReg, offset);
      }
    }

    // Pipeline/DecodeStage.sv:435 Pack only valid rename payloads; the invalid
    // payload is don't-care, but its valid bit must be written every cycle.
    LLMCPP_HELPER void writeNextStage(const Q& q, const Tmp& t, bool clear, int lane,
                                     llmcpp::BV<PipeOut::W>& out) {
      const int index = t.mopPickedIndex[lane];
      const int insnLane = toInsnLane(index);
      const bool valid = !clear && ((t.mopPicked >> lane) & 1) &&
                         ((t.insnValidOut >> insnLane) & 1);
      out = {};
      PipeOut::set_valid(out, valid);
      if (!valid) return;
      const auto& pipeReg = q.pipeReg[insnLane];
      auto op = PipeIn::microOps_0(pipeReg, (index % MICRO_OP_MAX_NUM) * OpInfo::W);
      if ((t.landingPadFaults >> index) & 1) op = landingPadFault(op);
      OpInfo::set_serialized(op, (t.serializedMOps >> index) & 1);
      auto pred = PipeIn::brPred(pipeReg);
      if (t.flushTriggered && insnLane == t.addrCheckLane) {
        BranchPred::set_predAddr(pred, t.recoveredPC);
        BranchPred::set_predTaken(pred, true);
      }
      PipeOut::set_opInfo(out, op);
      PipeOut::set_pc(out, PipeIn::pc(pipeReg));
      PipeOut::set_bPred(out, pred);
      PipeOut::set_elp(out, (t.elps >> index) & 1);
      PipeOut::set_nextELP(out, OpInfo::nextELP(op));
    }

    // Decoder/OpFormat.sv:851 Decode and sign-extend the RISC-V byte displacement.
    LLMCPP_HELPER PC_Path branchDisplacement(uint32_t insn) {
      using J = rsd::pk::RISCV_ISF_J;
      using B = rsd::pk::RISCV_ISF_B;
      if (J::opCode(insn) == RISCV_JAL) {
        const PC_Path low = (J::imm19_12(insn) << 12) | (J::imm11(insn) << 11) |
                            (J::imm10_1(insn) << 1);
        return low - (J::imm20(insn) << 20);
      }
      const PC_Path low = (B::imm11(insn) << 11) | (B::imm10_5(insn) << 5) |
                          (B::imm4_1(insn) << 1);
      return low - (B::imm12(insn) << 12);
    }

    // Decoder/DecodedBranchResolver.sv:92 Find the first correction or RAS
    // operation in the contiguous valid prefix, then resolve just that target.
    LLMCPP_HELPER void resolveBranches(const Q& q, Tmp& t) {
      bool addrCheck = false;
      bool addrIncorrect = false;
      for (int lane = 0; lane < DECODE_WIDTH && ((q.insnValidIn >> lane) & 1); ++lane) {
        const auto& pipeReg = q.pipeReg[lane];
        const auto info = t.insnInfo[lane];
        const bool writePC = InsnInfo::writePC(info);
        const bool predTaken = PipeIn::brPred_predTaken(pipeReg);
        if (!writePC && predTaken) {
          addrIncorrect = true;
        } else if (InsnInfo::isRelBranch(info)) {
          addrCheck = predTaken ||
              rsd::pk::RISCV_ISF_Common::opCode(PipeIn::insn(pipeReg)) == RISCV_JAL;
          t.pushRAS = addrCheck && InsnInfo::isCall(info);
        } else if (writePC) {
          t.pushRAS = InsnInfo::isCall(info);
          t.popRAS = InsnInfo::isReturn(info);
          addrCheck = t.popRAS;
        } else {
          addrIncorrect = InsnInfo::isSerialized(info);
        }
        if (addrIncorrect || addrCheck || t.pushRAS) {
          t.addrCheckLane = lane;
          break;
        }
      }

      // Even without a check, the recovery port exposes lane zero's target.
      const auto& pipeReg = q.pipeReg[t.addrCheckLane];
      const auto info = t.insnInfo[t.addrCheckLane];
      const PC_Path pc = PipeIn::pc(pipeReg);
      t.nextRAS = pc + rsd_cfg::INSN_BYTE_WIDTH;
      if (InsnInfo::isRelBranch(info)) {
        t.recoveredPC = pc + branchDisplacement(PipeIn::insn(pipeReg));
      } else if (InsnInfo::writePC(info)) {
        t.recoveredPC = q.ras[q.rasPtr];
      } else {
        t.recoveredPC = t.nextRAS;
      }
      t.flushTriggered = addrIncorrect ||
          (addrCheck && PipeIn::brPred_predAddr(pipeReg) != t.recoveredPC);
      t.insnValidOut = q.insnValidIn;
      if (t.flushTriggered) t.insnValidOut &= (1ull << (t.addrCheckLane + 1)) - 1;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 4 outputs:
    //   ctrl_idStageEmpty ctrl_idStageStallUpper port_elpState port_nextRecoveredPC
    out.ctrl_idStageEmpty = !q.insnValidIn;
    out.port_elpState = q.prevELP;
    t.nextSerializeNextInsn = q.currentSerializeNextInsn;
    for (unsigned pending = q.insnValidIn | 1u; pending; pending &= pending - 1) {
      const int lane = __builtin_ctz(pending);
      t.insnInfo[lane] = PipeIn::insnInfo(q.pipeReg[lane]);
    }

    MopMask pickedValidMOps = 0;
    if (q.insnValidIn) {
      const MopMask curValidMOps = prepareMicroOps(q, t);
      checkLandingPad(q, t, curValidMOps);
      processSerializeNextInsn(t);
      pickedValidMOps = pickMicroOps(curValidMOps, t);
    }
    resolveBranches(q, t);
    finishBundle(q, t, pickedValidMOps);
    out.ctrl_idStageStallUpper = !t.complete;
    out.port_nextRecoveredPC = t.recoveredPC;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   perfCounter_branchPredMissDetectedOnDecode port_nextFlush port_nextStage_0 port_nextStage_1
    //   inputs that become readable at this phase (8):
    //     ctrl_idStage ctrl_stallByDecodeStage port_recoverELP port_recoveredELP port_rst port_serializeNextInsn
    //     prev_nextStage_0 prev_nextStage_1
    const bool clear = Control::clear(in.ctrl_idStage);
    out.port_nextFlush = t.complete && t.flushTriggered && !clear;
    out.perfCounter_branchPredMissDetectedOnDecode = out.port_nextFlush;
    writeNextStage(q, t, clear, 0, out.port_nextStage_0);
    writeNextStage(q, t, clear, 1, out.port_nextStage_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool stall = Control::stall(in.ctrl_idStage);
    const bool clear = Control::clear(in.ctrl_idStage);
    const bool stallBranchResolver = stall && !in.ctrl_stallByDecodeStage;

    // Pipeline/DecodeStage.sv:88 Reset the lane valids, not the payload.
    if (in.port_rst) {
      d.insnValidIn = 0;
    } else if (!stall) {
      d.pipeReg.at(0) = in.prev_nextStage_0;
      d.pipeReg.at(1) = in.prev_nextStage_1;
      d.insnValidIn = PipeIn::valid(in.prev_nextStage_0) |
                     (PipeIn::valid(in.prev_nextStage_1) << 1);
    }

    // Pipeline/DecodeStage.sv:108 Interrupt/recovery ELP takes priority.
    if (in.port_rst || in.port_setELP_OnInterrupt) {
      d.prevELP = LP_NOT_EXPECTED;
    } else if (in.port_recoverELP) {
      d.prevELP = in.port_recoveredELP;
    } else if (t.complete && !stallBranchResolver && !clear) {
      d.prevELP = t.lastELP;
    }

    // Pipeline/DecodeStage.sv:218,244 Advance the picker and serialization.
    if (in.port_rst || clear) {
      d.initiate = true;
      d.remainingValidMOps = 0;
    } else if (!stallBranchResolver) {
      d.initiate = t.complete;
      d.remainingValidMOps = t.nextValidMOps;
    }
    if (in.port_rst) {
      d.currentSerializeNextInsn = false;
    } else if (in.port_serializeNextInsn) {
      d.currentSerializeNextInsn = true;
    } else if (t.complete && !stallBranchResolver) {
      d.currentSerializeNextInsn = t.nextSerializeNextInsn;
    }

    // Decoder/DecodedBranchResolver.sv:44 Update RAS once per complete bundle.
    if (in.port_rst) {
      for (unsigned entry = 0; entry < Q::RAS_ENTRY_NUM; ++entry) d.ras.at(entry) = 0;
      d.rasPtr = 0;
    } else if (t.complete && !stallBranchResolver) {
      if (t.pushRAS) {
        const unsigned nextRAS_Ptr = (q.rasPtr + 1) % Q::RAS_ENTRY_NUM;
        d.ras.at(nextRAS_Ptr) = t.nextRAS;
        d.rasPtr = nextRAS_Ptr;
      } else if (t.popRAS) {
        d.rasPtr = (q.rasPtr + Q::RAS_ENTRY_NUM - 1) % Q::RAS_ENTRY_NUM;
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
static_assert(std::is_same_v<DecodeStage::In, DecodeStage_In> && std::is_same_v<DecodeStage::Out, DecodeStage_Out> && DecodeStage::kFrameV3, "DecodeStage: the generated frame was changed");
