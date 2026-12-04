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
      llmcpp::DArr<llmcpp::BV<DecodeStage_io::prev_nextStage_t::W>, rsd_cfg::DECODE_WIDTH> pipeReg;
      static constexpr unsigned RAS_ENTRY_NUM = 4;
      using PC_Path = rsd_cfg::uint_for_t<rsd_cfg::PC_WIDTH>;
      llmcpp::DArr<PC_Path, RAS_ENTRY_NUM> ras;
      unsigned rasPtr{};
      bool initiate{};
      rsd_cfg::uint_for_t<rsd_cfg::ALL_DECODED_MICRO_OP_WIDTH> remainingValidMOps{};
      bool currentSerializeNextInsn{};
      bool prevELP{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      llmcpp::BV<DecodeStage_io::port_nextStage_t::W> nextStage[rsd_cfg::DECODE_WIDTH]{};
      decltype(Q::remainingValidMOps) nextValidMOps{};
      Q::PC_Path nextRAS{};
      unsigned nextRAS_Ptr{};
      bool pushRAS{};
      bool complete{};
      bool flushTriggered{};
      bool nextSerializeNextInsn{};
      bool lastELP{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // DecodeStage, MicroOpPicker and DecodedBranchResolver.
    // ph_state resolves branches and picks ops; ph_0 applies clear, and ph_next clocks state.
    using Pipe = DecodeStage_io::prev_nextStage_t;
    using Rename = DecodeStage_io::port_nextStage_t;
    using Control = DecodeStage_io::ctrl_idStage_t;
    using Op = rsd::pk::OpInfo;
    using Info = rsd::pk::InsnInfo;
    static constexpr unsigned Lanes = rsd_cfg::DECODE_WIDTH;
    static constexpr unsigned OpsPerInsn = rsd_cfg::MICRO_OP_MAX_NUM;
    static constexpr unsigned NumOps = rsd_cfg::ALL_DECODED_MICRO_OP_WIDTH;

    struct Decoded {
      llmcpp::u128 microOps[NumOps]{};
      bool elps[NumOps]{};
      uint8_t insnInfo[Lanes]{};
      unsigned insnValid{};
      unsigned validOps{};
    };

    // Pipeline/DecodeStage.sv:340 CheckLandingPad.
    LLMCPP_HELPER void checkLandingPad(llmcpp::u128& op, uint8_t& info, bool elp) {
      constexpr unsigned MOP_TYPE_INT = 0, MOP_TYPE_MEM = 2;
      constexpr unsigned INT_MOP_TYPE_LPL_CHECK = 4, MEM_MOP_TYPE_ENV = 6;
      constexpr unsigned ENV_INSN_VIOLATION = 5, ENV_LPAD_FAIL = 7;
      constexpr unsigned OOT_IMM = 1, COND_AL = 2;
      if (!elp ||
          (Op::mopType(op) == MOP_TYPE_INT && Op::mopSubType_intType(op) == INT_MOP_TYPE_LPL_CHECK) ||
          (Op::mopType(op) == MOP_TYPE_MEM && Op::mopSubType_memType(op) == MEM_MOP_TYPE_ENV &&
           Op::operand_systemOp_envCode(op) == ENV_INSN_VIOLATION))
        return;

      info = 0;
      Info::set_isSerialized(info, true);
      llmcpp::u128 fault{};
      Op::set_mopType(fault, MOP_TYPE_MEM);
      Op::set_mopSubType_memType(fault, MEM_MOP_TYPE_ENV);
      Op::set_operand_systemOp_isEnv(fault, true);
      Op::set_operand_systemOp_envCode(fault, ENV_LPAD_FAIL);
      Op::set_opTypeA(fault, OOT_IMM);
      Op::set_opTypeB(fault, OOT_IMM);
      Op::set_opTypeC(fault, OOT_IMM);
      Op::set_cond(fault, COND_AL);
      Op::set_valid(fault, true);
      Op::set_serialized(fault, true);
      Op::set_mid(fault, Op::mid(op));
      Op::set_split(fault, Op::split(op));
      Op::set_last(fault, Op::last(op));
      op = fault;
    }

    // Pipeline/DecodeStage.sv:253 Prepare the bundle and mark the first valid op for serialization.
    LLMCPP_HELPER void prepare(const Q& q, Tmp& t, Decoded& bundle) {
      bool elp = q.prevELP;
      t.nextSerializeNextInsn = q.currentSerializeNextInsn;
      for (unsigned lane = 0; lane < Lanes; ++lane) {
        const auto& entry = q.pipeReg[lane];
        const bool valid = Pipe::valid(entry);
        bundle.insnValid |= unsigned{valid} << lane;
        auto& info = bundle.insnInfo[lane];
        info = Pipe::insnInfo(entry);
        for (unsigned slot = 0; slot < OpsPerInsn; ++slot) {
          const unsigned index = lane * OpsPerInsn + slot;
          auto& op = bundle.microOps[index];
          op = Pipe::microOps_0(entry, slot * Op::W);
          bundle.elps[index] = elp;
          if (!Op::valid(op)) continue;
          bundle.validOps |= 1u << index;
          if (!valid) continue;
          checkLandingPad(op, info, elp);
          elp = Op::nextELP(op);
          if (t.nextSerializeNextInsn) {
            Info::set_isSerialized(info, true);
            Op::set_serialized(op, true);
            t.nextSerializeNextInsn = false;
          }
        }
      }
    }

    // Decoder/DecodedBranchResolver.sv:181 Compute the target for the selected lane.
    LLMCPP_HELPER bool isJAL(uint32_t insn) {
      return rsd::pk::RISCV_ISF_J::opCode(insn) == 0x6f;
    }

    LLMCPP_HELPER Q::PC_Path decodedPC(const Q& q, uint8_t info, uint32_t insn, Q::PC_Path pc) {
      if (!Info::isRelBranch(info))
        return Info::writePC(info) ? q.ras[q.rasPtr] : pc + rsd_cfg::INSN_BYTE_WIDTH;
      using J = rsd::pk::RISCV_ISF_J;
      using B = rsd::pk::RISCV_ISF_B;
      if (isJAL(insn)) {
        const unsigned low = (J::imm19_12(insn) << 12) | (J::imm11(insn) << 11) |
                             (J::imm10_1(insn) << 1);
        return pc + low - (unsigned{J::imm20(insn)} << 20);
      }
      const unsigned low = (B::imm11(insn) << 11) | (B::imm10_5(insn) << 5) |
                           (B::imm4_1(insn) << 1);
      return pc + low - (unsigned{B::imm12(insn)} << 12);
    }

    // Decoder/DecodedBranchResolver.sv:131 Find the first branch or serialization that needs attention.
    LLMCPP_HELPER unsigned resolve(const Q& q, Tmp& t, const Decoded& bundle, Q::PC_Path& recoveredPC) {
      unsigned selected = 0;
      bool addrCheck = false;
      bool addrIncorrect = false;
      bool popRAS = false;
      for (unsigned lane = 0; lane < Lanes && (bundle.insnValid & (1u << lane)); ++lane) {
        const auto& entry = q.pipeReg[lane];
        const auto info = bundle.insnInfo[lane];
        const bool taken = Pipe::brPred_predTaken(entry);
        const bool writePC = Info::writePC(info);
        if (!writePC && taken) {
          addrIncorrect = true;
        } else if (Info::isRelBranch(info)) {
          if (!taken && !isJAL(Pipe::insn(entry))) continue;
          t.pushRAS = Info::isCall(info);
          addrCheck = true;
        } else if (writePC) {
          t.pushRAS = Info::isCall(info);
          popRAS = Info::isReturn(info);
          if (!popRAS && !t.pushRAS) continue;
          addrCheck = popRAS;
        } else if (Info::isSerialized(info)) {
          addrIncorrect = true;
        } else {
          continue;
        }
        selected = lane;
        break;
      }

      const auto& entry = q.pipeReg[selected];
      const auto pc = Pipe::pc(entry);
      recoveredPC = decodedPC(q, bundle.insnInfo[selected], Pipe::insn(entry), pc);
      t.flushTriggered = addrIncorrect || (addrCheck && Pipe::brPred_predAddr(entry) != recoveredPC);
      t.nextRAS = pc + rsd_cfg::INSN_BYTE_WIDTH;
      t.nextRAS_Ptr = (q.rasPtr + (t.pushRAS ? 1 : popRAS ? Q::RAS_ENTRY_NUM - 1 : 0)) %
                      Q::RAS_ENTRY_NUM;
      return selected;
    }

    // Pipeline/DecodeStage.sv:29 Pick in order and issue serialized ops alone.
    LLMCPP_HELPER unsigned pick(const Decoded& bundle, unsigned remaining, unsigned (&indices)[Lanes]) {
      unsigned picked = 0;
      LLMCPP_FOR_EACH_BIT(index, NumOps, remaining) {
        const bool serialized = Op::serialized(bundle.microOps[index]);
        if (serialized && picked != 0) break;
        indices[picked++] = index;
        if (serialized || picked == Lanes) break;
      }
      return picked;
    }

    // Pipeline/DecodeStage.sv:430 Pack the selected op, including lane-zero payload for an unpicked slot.
    LLMCPP_HELPER void packNextStage(const Q& q, Tmp& t, const Decoded& bundle,
                                    unsigned remaining, unsigned keptLanes,
                                    unsigned selected, Q::PC_Path recoveredPC) {
      unsigned indices[Lanes]{};
      const unsigned picked = pick(bundle, remaining, indices);
      for (unsigned i = 0; i < picked; ++i) remaining &= ~(1u << indices[i]);

      t.complete = true;
      t.lastELP = q.prevELP;
      for (unsigned lane = 0; lane < Lanes; ++lane) {
        constexpr unsigned laneOps = (1u << OpsPerInsn) - 1;
        const unsigned mask = laneOps << (lane * OpsPerInsn);
        if ((bundle.insnValid & (1u << lane)) && (remaining & mask)) t.complete = false;
        if (!(keptLanes & (1u << lane))) remaining &= ~mask;
      }
      t.nextValidMOps = remaining;
      LLMCPP_FOR_EACH_BIT(index, NumOps, bundle.validOps) {
        if (keptLanes & (1u << (index / OpsPerInsn)))
          t.lastELP = Op::nextELP(bundle.microOps[index]);
      }

      for (unsigned i = 0; i < Lanes; ++i) {
        const unsigned index = indices[i];
        const unsigned lane = index / OpsPerInsn;
        const auto& entry = q.pipeReg[lane];
        const auto& op = bundle.microOps[index];
        auto& dest = t.nextStage[i];
        Rename::set_opInfo(dest, op);
        Rename::set_valid(dest, i < picked && (keptLanes & (1u << lane)));
        Rename::set_pc(dest, Pipe::pc(entry));
        Rename::set_bPred(dest, Pipe::brPred(entry));
        if (t.flushTriggered && lane == selected) {
          Rename::set_bPred_predAddr(dest, recoveredPC);
          Rename::set_bPred_predTaken(dest, true);
        }
        Rename::set_elp(dest, bundle.elps[index]);
        Rename::set_nextELP(dest, Op::nextELP(op));
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 4 outputs:
    //   ctrl_idStageEmpty ctrl_idStageStallUpper port_elpState port_nextRecoveredPC
    Decoded bundle;
    prepare(q, t, bundle);
    out.ctrl_idStageEmpty = bundle.insnValid == 0;
    out.port_elpState = q.prevELP;
    Q::PC_Path recoveredPC{};
    const unsigned selected = resolve(q, t, bundle, recoveredPC);
    out.port_nextRecoveredPC = recoveredPC;
    const unsigned keptLanes = t.flushTriggered ?
        bundle.insnValid & ((1u << (selected + 1)) - 1) : bundle.insnValid;
    packNextStage(q, t, bundle, q.initiate ? bundle.validOps : q.remainingValidMOps,
                  keptLanes, selected, recoveredPC);
    out.ctrl_idStageStallUpper = !t.complete;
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
    out.port_nextStage_0 = t.nextStage[0];
    out.port_nextStage_1 = t.nextStage[1];
    if (clear) {
      Rename::set_valid(out.port_nextStage_0, false);
      Rename::set_valid(out.port_nextStage_1, false);
    }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool stall = Control::stall(in.ctrl_idStage);
    const bool clear = Control::clear(in.ctrl_idStage);
    const bool stallBranchResolver = stall && !in.ctrl_stallByDecodeStage;

    if (in.port_rst) {
      for (unsigned lane = 0; lane < Lanes; ++lane)
        d.pipeReg.update(lane, [](auto& entry) { Pipe::set_valid(entry, false); });
      for (unsigned entry = 0; entry < Q::RAS_ENTRY_NUM; ++entry) d.ras.set(entry, 0);
      d.rasPtr = 0;
      d.currentSerializeNextInsn = false;
      d.prevELP = false;
    } else {
      if (!stall) {
        d.pipeReg.at(0) = in.prev_nextStage_0;
        d.pipeReg.at(1) = in.prev_nextStage_1;
      }
      if (t.complete && !stallBranchResolver) {
        if (t.pushRAS) d.ras.set(t.nextRAS_Ptr, t.nextRAS);
        d.rasPtr = t.nextRAS_Ptr;
        d.currentSerializeNextInsn = t.nextSerializeNextInsn;
        if (!clear) d.prevELP = t.lastELP;
      }
      if (in.port_serializeNextInsn) d.currentSerializeNextInsn = true;
      if (in.port_setELP_OnInterrupt || in.port_recoverELP)
        d.prevELP = !in.port_setELP_OnInterrupt && in.port_recoveredELP;
    }

    if (in.port_rst || clear) {
      d.remainingValidMOps = 0;
      d.initiate = true;
    } else if (!stallBranchResolver) {
      d.remainingValidMOps = t.nextValidMOps;
      d.initiate = t.complete;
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
