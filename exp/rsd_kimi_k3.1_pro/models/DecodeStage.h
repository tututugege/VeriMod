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
// Pipeline/DecodeStage.sv:80 and Decoder/DecodedBranchResolver.sv:34.
static constexpr int RAS_ENTRY_NUM = 4;
llmcpp::DArr<llmcpp::BV<rsd::DecodeStageRegPath::W>, rsd_cfg::DECODE_WIDTH> pipeReg{};
llmcpp::DArr<uint32_t, RAS_ENTRY_NUM> ras{};
uint8_t rasPtr{};
uint8_t remainingValidMOps{};
uint8_t initiate{};
uint8_t currentSerializeNextInsn{};
uint8_t prevELP{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// Combinational values shared by the state outputs, phase 0 and next state.
struct PipeReg {
  uint8_t valid{};
  uint32_t insn{};
  uint32_t pc{};
  uint64_t brPred{};
  uint8_t insnInfo{};
};
PipeReg pipe[rsd_cfg::DECODE_WIDTH]{};
llmcpp::u128 microOps[rsd_cfg::ALL_DECODED_MICRO_OP_WIDTH]{};
uint8_t insnInfo[rsd_cfg::DECODE_WIDTH]{};
uint64_t brPredOut[rsd_cfg::DECODE_WIDTH]{};
llmcpp::BV<rsd::RenameStageRegPath::W> nextStage[rsd_cfg::DECODE_WIDTH]{};
uint8_t elps[rsd_cfg::ALL_DECODED_MICRO_OP_WIDTH]{};
uint8_t mopPickedIndex[rsd_cfg::DECODE_WIDTH]{};
uint8_t pipeValid{};
uint8_t pipeValidMOps{};
uint8_t validMOps{};
uint8_t curValidMOps{};
uint8_t pickedValidMOps{};
uint8_t nextValidMOps{};
uint8_t serializedMOps{};
uint8_t mopPicked{};
uint8_t insnValidOut{};
uint8_t insnFlushed{};
uint8_t insnFlushTriggering{};
uint8_t flushTriggered{};
uint8_t complete{};
uint32_t recoveredPC{};
uint8_t nextSerializeNextInsn{};
uint8_t lastELP{};
uint8_t pushRAS{};
uint8_t popRAS{};
uint32_t nextRAS{};
uint8_t nextRAS_Ptr{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// DecodeStage.sv and DecodedBranchResolver.sv.  ph_state evaluates the
// registered decode bundle; ph_0 applies pipeline clear; ph_next clocks state.
enum Encoding : uint8_t {
  LP_NOT_EXPECTED = 0, LP_EXPECTED = 1,
  MOP_TYPE_INT = 0, MOP_TYPE_MEM = 2,
  INT_MOP_TYPE_LPL_CHECK = 4, MEM_MOP_TYPE_ENV = 6,
  ENV_INSN_VIOLATION = 5, ENV_LPAD_FAIL = 7,
  OOT_IMM = 1, COND_AL = 2, RISCV_JAL = 0x6f
};
enum BranchTargetType : uint8_t {
  BTT_NEXT = 0, BTT_PC_RELATIVE = 1, BTT_INDIRECT_JUMP = 2, BTT_SERIALIZED = 3
};

// Pipeline/DecodeStage.sv:232 -- decoded micro-op lane to instruction lane.
LLMCPP_HELPER int ToInsnLane(int mopLane) {
  return mopLane / rsd_cfg::MICRO_OP_MAX_NUM;
}

// Decoder/OpFormat.sv:851-908 -- 20-bit displacements and signed extension.
LLMCPP_HELPER uint32_t GetBranchDisplacement(uint32_t insn) {
  const auto f = rsd::RISCV_ISF_B::get(insn);
  return (f.imm12 ? 0xff800u : 0u) | (f.imm11 * 0x400u) |
         (f.imm10_5 * 0x10u) | f.imm4_1;
}
LLMCPP_HELPER uint32_t GetJAL_Target(uint32_t insn) {
  const auto f = rsd::RISCV_ISF_J::get(insn);
  return (f.imm20 * 0x80000u) | (f.imm19_12 * 0x800u) |
         (f.imm11 * 0x400u) | f.imm10_1;
}
LLMCPP_HELPER uint32_t ExtendBranchDisplacement(uint32_t brDisp) {
  const bool negative = (brDisp >> (rsd_cfg::BR_DISP_WIDTH - 1)) & 1;
  const uint32_t high = negative ? (~0u << (rsd_cfg::BR_DISP_WIDTH + 1)) : 0;
  return high | (brDisp << 1);
}

// Pipeline/DecodeStage.sv:341 -- landing-pad check and ENV_LPAD_FAIL replacement.
LLMCPP_HELPER void CheckLandingPad(const Q& q, Tmp& t) {
  for (int i = 0; i < rsd_cfg::DECODE_WIDTH; ++i)
    t.insnInfo[i] = t.pipe[i].insnInfo;
  uint8_t currentELP = q.prevELP;
  for (int i = 0; i < rsd_cfg::ALL_DECODED_MICRO_OP_WIDTH; ++i) {
    t.elps[i] = currentELP;
    const int lane = ToInsnLane(i);
    if ((t.pipeValidMOps & t.validMOps) & (1u << i)) {
      const bool lplCheck = rsd::pk::OpInfo::mopType(t.microOps[i]) == MOP_TYPE_INT &&
          rsd::pk::OpInfo::mopSubType_intType(t.microOps[i]) == INT_MOP_TYPE_LPL_CHECK;
      const bool insnViolation = rsd::pk::OpInfo::mopType(t.microOps[i]) == MOP_TYPE_MEM &&
          rsd::pk::OpInfo::mopSubType_memType(t.microOps[i]) == MEM_MOP_TYPE_ENV &&
          rsd::pk::OpInfo::operand_systemOp_envCode(t.microOps[i]) == ENV_INSN_VIOLATION;
      if (currentELP == LP_EXPECTED && !lplCheck && !insnViolation) {
        rsd::pk::InsnInfo::set_writePC(t.insnInfo[lane], 0);
        rsd::pk::InsnInfo::set_isCall(t.insnInfo[lane], 0);
        rsd::pk::InsnInfo::set_isReturn(t.insnInfo[lane], 0);
        rsd::pk::InsnInfo::set_isRelBranch(t.insnInfo[lane], 0);
        rsd::pk::InsnInfo::set_isSerialized(t.insnInfo[lane], 1);

        const uint8_t mid = rsd::pk::OpInfo::mid(t.microOps[i]);
        const uint8_t split = rsd::pk::OpInfo::split(t.microOps[i]);
        const uint8_t last = rsd::pk::OpInfo::last(t.microOps[i]);
        t.microOps[i] = 0;
        rsd::pk::OpInfo::set_mopType(t.microOps[i], MOP_TYPE_MEM);
        rsd::pk::OpInfo::set_mopSubType_memType(t.microOps[i], MEM_MOP_TYPE_ENV);
        rsd::pk::OpInfo::set_operand_systemOp_isEnv(t.microOps[i], 1);
        rsd::pk::OpInfo::set_operand_systemOp_envCode(t.microOps[i], ENV_LPAD_FAIL);
        rsd::pk::OpInfo::set_opTypeA(t.microOps[i], OOT_IMM);
        rsd::pk::OpInfo::set_opTypeB(t.microOps[i], OOT_IMM);
        rsd::pk::OpInfo::set_opTypeC(t.microOps[i], OOT_IMM);
        rsd::pk::OpInfo::set_cond(t.microOps[i], COND_AL);
        rsd::pk::OpInfo::set_valid(t.microOps[i], 1);
        rsd::pk::OpInfo::set_serialized(t.microOps[i], 1);
        t.serializedMOps |= 1u << i;
        rsd::pk::OpInfo::set_nextELP(t.microOps[i], LP_NOT_EXPECTED);
        rsd::pk::OpInfo::set_mid(t.microOps[i], mid);
        rsd::pk::OpInfo::set_split(t.microOps[i], split);
        rsd::pk::OpInfo::set_last(t.microOps[i], last);
      }
      currentELP = rsd::pk::OpInfo::nextELP(t.microOps[i]);
    }
  }
}

// Pipeline/DecodeStage.sv:315 -- serialize the first valid op of the next insn.
LLMCPP_HELPER void ProcessSerializeNextInsn(const Q& q, Tmp& t) {
  t.nextSerializeNextInsn = q.currentSerializeNextInsn;
  if (!t.nextSerializeNextInsn)
    return;
  const uint8_t active = t.pipeValidMOps & t.validMOps;
  if (active) {
    const int i = __builtin_ctz(active);
    const int lane = ToInsnLane(i);
    rsd::pk::InsnInfo::set_isSerialized(t.insnInfo[lane], 1);
    rsd::pk::OpInfo::set_serialized(t.microOps[i], 1);
    t.serializedMOps |= 1u << i;
    t.nextSerializeNextInsn = 0;
  }
}
// Decoder/DecodedBranchResolver.sv:92 -- early recovery and next RAS state.
LLMCPP_HELPER void ResolveDecodedBranches(const Q& q, Tmp& t) {
  t.insnValidOut = t.pipeValid;
  t.insnFlushed = 0;
  t.insnFlushTriggering = 0;
  t.flushTriggered = 0;
  t.pushRAS = 0;
  t.popRAS = 0;
  t.nextRAS_Ptr = q.rasPtr;

  BranchTargetType brTargetType[rsd_cfg::DECODE_WIDTH]{};
  for (int i = 0; i < rsd_cfg::DECODE_WIDTH; ++i) {
    t.brPredOut[i] = t.pipe[i].brPred;
    if (rsd::pk::InsnInfo::isRelBranch(t.insnInfo[i]))
      brTargetType[i] = BTT_PC_RELATIVE;
    else if (rsd::pk::InsnInfo::writePC(t.insnInfo[i]))
      brTargetType[i] = BTT_INDIRECT_JUMP;
    else if (rsd::pk::InsnInfo::isSerialized(t.insnInfo[i]))
      brTargetType[i] = BTT_SERIALIZED;
    else
      brTargetType[i] = BTT_NEXT;
  }

  bool addrCheck = false;
  bool addrIncorrect = false;
  int addrCheckLane = 0;
  for (int i = 0; i < rsd_cfg::DECODE_WIDTH; ++i) {
    if (!t.pipe[i].valid)
      break;
    const uint8_t opCode = rsd::RISCV_ISF_U::get(t.pipe[i].insn).opCode;
    if (!rsd::pk::InsnInfo::writePC(t.insnInfo[i]) && rsd::pk::BranchPred::predTaken(t.pipe[i].brPred)) {
      addrCheckLane = i;
      addrCheck = true;
      addrIncorrect = true;
      break;
    } else if (brTargetType[i] == BTT_PC_RELATIVE &&
               (opCode == RISCV_JAL || rsd::pk::BranchPred::predTaken(t.pipe[i].brPred))) {
      t.pushRAS = rsd::pk::InsnInfo::isCall(t.insnInfo[i]);
      addrCheckLane = i;
      addrCheck = true;
      break;
    } else if (brTargetType[i] == BTT_INDIRECT_JUMP) {
      t.pushRAS = rsd::pk::InsnInfo::isCall(t.insnInfo[i]);
      t.popRAS = rsd::pk::InsnInfo::isReturn(t.insnInfo[i]);
      if (t.popRAS) {
        addrCheckLane = i;
        addrCheck = true;
        break;
      } else if (t.pushRAS) {
        addrCheckLane = i;
        break;
      }
    } else if (brTargetType[i] == BTT_SERIALIZED) {
      addrCheckLane = i;
      addrCheck = true;
      addrIncorrect = true;
      break;
    }
  }

  // Only the selected lane's target reaches recovery, RAS and brPredOut.
  const uint32_t nextPC = t.pipe[addrCheckLane].pc + rsd_cfg::INSN_BYTE_WIDTH;
  uint32_t decodedPC;
  if (brTargetType[addrCheckLane] == BTT_PC_RELATIVE) {
    const uint32_t insn = t.pipe[addrCheckLane].insn;
    const uint8_t opCode = rsd::RISCV_ISF_U::get(insn).opCode;
    const uint32_t displacement = opCode == RISCV_JAL ?
        GetJAL_Target(insn) : GetBranchDisplacement(insn);
    decodedPC = t.pipe[addrCheckLane].pc + ExtendBranchDisplacement(displacement);
  } else if (brTargetType[addrCheckLane] == BTT_INDIRECT_JUMP) {
    decodedPC = q.ras[q.rasPtr];
  } else {
    decodedPC = nextPC;
  }

  const bool addrMismatch = rsd::pk::BranchPred::predAddr(t.pipe[addrCheckLane].brPred) != decodedPC;
  if ((addrMismatch && addrCheck) || addrIncorrect) {
    t.flushTriggered = 1;
    rsd::pk::BranchPred::set_predAddr(t.brPredOut[addrCheckLane], decodedPC);
    rsd::pk::BranchPred::set_predTaken(t.brPredOut[addrCheckLane], 1);
  }
  t.recoveredPC = decodedPC;
  t.nextRAS = nextPC;
  if (t.pushRAS)
    t.nextRAS_Ptr = (q.rasPtr + 1) & (Q::RAS_ENTRY_NUM - 1);
  else if (t.popRAS)
    t.nextRAS_Ptr = (q.rasPtr - 1) & (Q::RAS_ENTRY_NUM - 1);
  else
    t.nextRAS_Ptr = q.rasPtr;

  if (t.flushTriggered) {
    for (int i = 0; i < rsd_cfg::DECODE_WIDTH; ++i) {
      if (i > addrCheckLane) {
        t.insnValidOut &= ~(1u << i);
        t.insnFlushed |= 1u << i;
      }
    }
    t.insnFlushTriggering |= 1u << addrCheckLane;
  }
}
// Pipeline/DecodeStage.sv:33 -- pick up to one micro-op per output lane.
LLMCPP_HELPER void PickMicroOps(Tmp& t) {
  uint8_t cur = t.curValidMOps;
  bool clear = false;
  bool sent = false;
  t.mopPicked = 0;
  for (int i = 0; i < rsd_cfg::DECODE_WIDTH; ++i)
    t.mopPickedIndex[i] = 0;

  for (int i = 0; i < rsd_cfg::DECODE_WIDTH; ++i) {
    if (clear || !cur)
      break;
    const int mn = __builtin_ctz(cur);
    const uint8_t bit = 1u << mn;
    if (t.serializedMOps & bit) {
      clear = true;
      if (sent)
        break;
    }
    sent = true;
    t.mopPicked |= 1u << i;
    t.mopPickedIndex[i] = mn;
    cur &= cur - 1;
  }
  t.pickedValidMOps = cur;
}

// Pipeline/DecodeStage.sv:393-454 -- ELP reduction, completion and output regs.
LLMCPP_HELPER void SelectDecodedMicroOps(const Q& q, Tmp& t) {
  const uint8_t laneMOps = (1u << rsd_cfg::MICRO_OP_MAX_NUM) - 1;
  uint8_t unflushedMOps = 0;
  for (int i = 0; i < rsd_cfg::DECODE_WIDTH; ++i) {
    if ((t.insnValidOut >> i) & 1)
      unflushedMOps |= laneMOps << (i * rsd_cfg::MICRO_OP_MAX_NUM);
  }

  t.lastELP = q.prevELP;
  uint8_t active = t.validMOps & unflushedMOps;
  for (; active; active &= active - 1) {
    const int i = __builtin_ctz(active);
    t.lastELP = rsd::pk::OpInfo::nextELP(t.microOps[i]);
  }

  t.complete = !(t.pickedValidMOps & t.pipeValidMOps);
  t.nextValidMOps = t.pickedValidMOps & unflushedMOps;

  for (int i = 0; i < rsd_cfg::DECODE_WIDTH; ++i) {
    const int pickedIndex = t.mopPickedIndex[i];
    const int orgPickedInsnLane = ToInsnLane(pickedIndex);
    t.nextStage[i] = {};
    rsd::pk::RenameStageRegPath::set_opInfo(t.nextStage[i], t.microOps[pickedIndex]);
    rsd::pk::RenameStageRegPath::set_valid(t.nextStage[i],
        ((t.insnValidOut >> orgPickedInsnLane) & 1) && ((t.mopPicked >> i) & 1));
    rsd::pk::RenameStageRegPath::set_pc(t.nextStage[i], t.pipe[orgPickedInsnLane].pc);
    rsd::pk::RenameStageRegPath::set_bPred(t.nextStage[i], t.brPredOut[orgPickedInsnLane]);
    rsd::pk::RenameStageRegPath::set_elp(t.nextStage[i], t.elps[pickedIndex]);
    rsd::pk::RenameStageRegPath::set_nextELP(t.nextStage[i],
        rsd::pk::OpInfo::nextELP(t.microOps[pickedIndex]));
  }
}

// Pipeline/DecodeStage.sv:259 -- original ops, checks, serialization and masks.
LLMCPP_HELPER void EvaluateDecodeStage(const Q& q, Tmp& t) {
  const uint8_t laneMOps = (1u << rsd_cfg::MICRO_OP_MAX_NUM) - 1;
  t.pipeValid = 0;
  t.pipeValidMOps = 0;
  for (int i = 0; i < rsd_cfg::DECODE_WIDTH; ++i) {
    t.pipe[i].valid = rsd::pk::DecodeStageRegPath::valid(q.pipeReg[i]);
    if (t.pipe[i].valid) {
      t.pipeValid |= 1u << i;
      t.pipeValidMOps |= laneMOps << (i * rsd_cfg::MICRO_OP_MAX_NUM);
    }
    t.pipe[i].insn = rsd::pk::DecodeStageRegPath::insn(q.pipeReg[i]);
    t.pipe[i].pc = rsd::pk::DecodeStageRegPath::pc(q.pipeReg[i]);
    t.pipe[i].brPred = rsd::pk::DecodeStageRegPath::brPred(q.pipeReg[i]);
    t.pipe[i].insnInfo = rsd::pk::DecodeStageRegPath::insnInfo(q.pipeReg[i]);
  }

  t.validMOps = 0;
  t.serializedMOps = 0;
  for (int i = 0; i < rsd_cfg::ALL_DECODED_MICRO_OP_WIDTH; ++i) {
    const int lane = ToInsnLane(i);
    const int mop = i % rsd_cfg::MICRO_OP_MAX_NUM;
    t.microOps[i] = rsd::pk::DecodeStageRegPath::microOps_0(
        q.pipeReg[lane], mop * rsd::OpInfo::W);
    if (rsd::pk::OpInfo::valid(t.microOps[i]))
      t.validMOps |= 1u << i;
    if (rsd::pk::OpInfo::serialized(t.microOps[i]))
      t.serializedMOps |= 1u << i;
  }

  t.curValidMOps = q.initiate ? t.validMOps : q.remainingValidMOps;

  CheckLandingPad(q, t);
  ProcessSerializeNextInsn(q, t);
  ResolveDecodedBranches(q, t);
  PickMicroOps(t);
  SelectDecodedMicroOps(q, t);
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 4 outputs:
    //   ctrl_idStageEmpty ctrl_idStageStallUpper port_elpState port_nextRecoveredPC
// Pipeline/DecodeStage.sv:149,201,406 -- registered decode evaluation.
EvaluateDecodeStage(q, t);
out.ctrl_idStageEmpty = !t.pipeValid;
out.ctrl_idStageStallUpper = !t.complete;
out.port_elpState = q.prevELP;
out.port_nextRecoveredPC = t.recoveredPC;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   perfCounter_branchPredMissDetectedOnDecode port_nextFlush port_nextStage_0 port_nextStage_1
    //   inputs that become readable at this phase (8):
    //     ctrl_idStage ctrl_stallByDecodeStage port_recoverELP port_recoveredELP port_rst port_serializeNextInsn
    //     prev_nextStage_0 prev_nextStage_1
// Pipeline/DecodeStage.sv:201,435 -- clear masks valids and recovery pulses.
const bool clear = DecodeStage_io::ctrl_idStage_t::clear(in.ctrl_idStage);
out.perfCounter_branchPredMissDetectedOnDecode = t.complete && t.flushTriggered && !clear;
out.port_nextFlush = t.complete && t.flushTriggered && !clear;
out.port_nextStage_0 = t.nextStage[0];
out.port_nextStage_1 = t.nextStage[1];
DecodeStage_io::port_nextStage_t::set_valid(out.port_nextStage_0,
    DecodeStage_io::port_nextStage_t::valid(t.nextStage[0]) && !clear);
DecodeStage_io::port_nextStage_t::set_valid(out.port_nextStage_1,
    DecodeStage_io::port_nextStage_t::valid(t.nextStage[1]) && !clear);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// Pipeline/DecodeStage.sv:88 -- pipeline registers clear valid only on reset.
const bool stall = DecodeStage_io::ctrl_idStage_t::stall(in.ctrl_idStage);
const bool clear = DecodeStage_io::ctrl_idStage_t::clear(in.ctrl_idStage);
const bool stallBranchResolver = stall && !in.ctrl_stallByDecodeStage;
if (in.port_rst) {
  for (int i = 0; i < rsd_cfg::DECODE_WIDTH; ++i) {
    llmcpp::BV<rsd::DecodeStageRegPath::W> entry = q.pipeReg[i];
    DecodeStage_io::prev_nextStage_t::set_valid(entry, 0);
    d.pipeReg.at(i) = entry;
  }
} else if (!stall) {
  d.pipeReg.at(0) = in.prev_nextStage_0;
  d.pipeReg.at(1) = in.prev_nextStage_1;
}

// Decoder/DecodedBranchResolver.sv:44 -- RAS changes only after complete decode.
if (in.port_rst) {
  for (int i = 0; i < Q::RAS_ENTRY_NUM; ++i)
    d.ras.at(i) = 0;
  d.rasPtr = 0;
} else if (!stallBranchResolver && t.complete) {
  if (t.pushRAS)
    d.ras.at(t.nextRAS_Ptr) = t.nextRAS;
  d.rasPtr = t.nextRAS_Ptr;
}

// Pipeline/DecodeStage.sv:218 -- residual micro-ops and bundle initiation.
if (in.port_rst || clear) {
  d.remainingValidMOps = 0;
  d.initiate = 1;
} else if (!stallBranchResolver) {
  d.initiate = t.complete;
  d.remainingValidMOps = t.nextValidMOps;
}

// Pipeline/DecodeStage.sv:244 -- external serialization has priority.
if (in.port_rst) {
  d.currentSerializeNextInsn = 0;
} else if (in.port_serializeNextInsn) {
  d.currentSerializeNextInsn = 1;
} else if (t.complete && !stallBranchResolver) {
  d.currentSerializeNextInsn = t.nextSerializeNextInsn;
}

// Pipeline/DecodeStage.sv:108 -- ELP recovery, then normal bundle completion.
if (in.port_rst) {
  d.prevELP = LP_NOT_EXPECTED;
} else if (in.port_setELP_OnInterrupt || in.port_recoverELP) {
  d.prevELP = in.port_setELP_OnInterrupt ? LP_NOT_EXPECTED : in.port_recoveredELP;
} else if (t.complete && !stallBranchResolver && !clear) {
  d.prevELP = t.lastELP;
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
