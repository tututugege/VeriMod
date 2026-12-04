// RenameStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module RenameStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/RenameStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/RenameStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/RenameStage_io.h"
struct RenameStage {
  using In = RenameStage_In; using Out = RenameStage_Out; using Care = RenameStage_Care; using Out_S = RenameStage_Out_S;
  using In_0 = RenameStage_In_0; using Out_0 = RenameStage_Out_0;
  using In_1 = RenameStage_In_1; using Out_1 = RenameStage_Out_1;
  using In_2 = RenameStage_In_2; using Out_2 = RenameStage_Out_2;
  using In_3 = RenameStage_In_3; using Out_3 = RenameStage_Out_3;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      llmcpp::DArr<std::remove_cvref_t<decltype(In::prev_nextStage_0)>, rsd_cfg::RENAME_WIDTH> pipeReg;
      rsd_cfg::uint_for_t<rsd_cfg::RENAME_WIDTH> valid{};
      bool regFlush{};
      std::remove_cvref_t<decltype(In::prev_nextRecoveredPC)> regRecoveredPC{};
      bool waitOwn{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      struct Lane {
        bool isLoad, isStore, isZaamo, isBranch, writeReg;
      };
      Lane lane[rsd_cfg::RENAME_WIDTH]{};
      bool nextWaitOwn{};
      bool stall{};
      decltype(Q::valid) update{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RenameStage and RenameStageSerializer. State decodes operands, phase 0
    // resolves serialization, phase 1 qualifies allocations, and phases 2
    // and 3 assemble dispatch packets as each lane's metadata arrives.
    using Pipe = RenameStage_io::prev_nextStage_t;
    using Dispatch = RenameStage_io::port_nextStage_t;
    using Entry = RenameStage_io::activeList_pushedTailData_t;
    using Control = RenameStage_io::ctrl_rnStage_t;

    // MicroOp.sv:54 Fixed micro-op and operand encodings.
    enum {
      MOP_TYPE_INT = 0, MOP_TYPE_MEM = 2,
      INT_MOP_TYPE_BR = 2, INT_MOP_TYPE_RIJ = 3,
      MEM_MOP_TYPE_LOAD = 0, MEM_MOP_TYPE_STORE = 1,
      MEM_MOP_TYPE_FENCE = 5, MEM_MOP_TYPE_ZAAMO = 7,
      OOT_REG = 0,
    };

    // RenameStage.sv:56 Serializer readiness and next phase.
    LLMCPP_HELPER bool serialize(const In_0& in, const Q& q, Tmp& t) {
      const bool activeListEmpty = in.activeList_validEntryNum == 0;
      const bool storeQueueEmpty = in.loadStoreUnit_storeQueueEmpty;
      if (q.waitOwn) {
        t.nextWaitOwn = !activeListEmpty || !storeQueueEmpty;
        return t.nextWaitOwn;
      }

      const auto& first = q.pipeReg[0];
      if (!(q.valid & 1) || !Pipe::opInfo_serialized(first))
        return false;

      const bool waitForStoreQueue = Pipe::opInfo_mopType(first) == MOP_TYPE_MEM &&
          (Pipe::opInfo_mopSubType_memType(first) == MEM_MOP_TYPE_FENCE ||
           (t.lane[0].isLoad && !Pipe::opInfo_operand_memOp_isZalrsc(first)));
      const bool blocked = !activeListEmpty || (waitForStoreQueue && !storeQueueEmpty);
      t.nextWaitOwn = !blocked;
      return blocked;
    }

    // RenameStage.sv:191 Decode each registered lane for renaming and allocation.
    LLMCPP_HELPER void renameOperands(const auto& reg, Tmp::Lane& lane,
        auto& dst, auto& srcA, auto& srcB, auto& srcC,
        auto& readA, auto& readB, auto& readC, auto& write) {
      const auto type = Pipe::opInfo_mopType(reg);
      const auto subType = Pipe::opInfo_mopSubType(reg);
      const bool mem = type == MOP_TYPE_MEM;
      lane = {mem && subType == MEM_MOP_TYPE_LOAD,
              mem && subType == MEM_MOP_TYPE_STORE,
              mem && subType == MEM_MOP_TYPE_ZAAMO,
              type == MOP_TYPE_INT && (subType == INT_MOP_TYPE_BR || subType == INT_MOP_TYPE_RIJ),
              Pipe::opInfo_writeReg(reg) != 0};
      dst = lane.isBranch ? Pipe::opInfo_operand_brOp_dstRegNum(reg)
                          : Pipe::opInfo_operand_intOp_dstRegNum(reg);
      srcA = lane.isBranch ? Pipe::opInfo_operand_brOp_srcRegNumA(reg)
                           : Pipe::opInfo_operand_intOp_srcRegNumA(reg);
      srcB = lane.isBranch ? Pipe::opInfo_operand_brOp_srcRegNumB(reg)
                           : Pipe::opInfo_operand_intOp_srcRegNumB(reg);
      srcC = Pipe::opInfo_operand_fpOp_srcRegNumC(reg);
      readA = Pipe::opInfo_opTypeA(reg) == OOT_REG;
      readB = Pipe::opInfo_opTypeB(reg) == OOT_REG;
      readC = Pipe::opInfo_opTypeC(reg) == OOT_REG;
      write = lane.writeReg;
    }

    // RenameStage.sv:280 Assemble an active-list entry even for an invalid lane.
    LLMCPP_HELPER uint64_t activeListEntry(const auto& reg, const Tmp::Lane& lane,
        uint8_t dst, uint8_t prevDst, uint8_t prevDepend) {
      uint64_t entry{};
      Entry::set_pc(entry, Pipe::pc(reg));
      Entry::set_phyDstRegNum(entry, dst);
      Entry::set_phyPrevDstRegNum(entry, prevDst);
      Entry::set_logDstRegNum(entry, Pipe::opInfo_operand_intOp_dstRegNum(reg));
      Entry::set_writeReg(entry, lane.writeReg);
      Entry::set_isLoad(entry, lane.isLoad);
      Entry::set_isStore(entry, lane.isStore);
      Entry::set_isZaamo(entry, lane.isZaamo);
      Entry::set_isBranch(entry, lane.isBranch);
      Entry::set_isEnv(entry, Pipe::opInfo_operand_systemOp_isEnv(reg));
      Entry::set_undefined(entry, Pipe::opInfo_undefined(reg) || Pipe::opInfo_unsupported(reg));
      Entry::set_last(entry, Pipe::opInfo_last(reg));
      Entry::set_prevDependIssueQueuePtr(entry, prevDepend);
      return entry;
    }

    // RenameStage.sv:244,356 Forward decode context and attach allocated resources.
    template <unsigned LaneIndex>
    LLMCPP_HELPER void dispatch(const auto& in, const Q& q, const Tmp& t, auto& out) {
      const auto& reg = q.pipeReg[LaneIndex];
      out = {};
      Dispatch::set_valid(out, !in.port_rst && ((t.update >> LaneIndex) & 1));
      Dispatch::set_pc(out, Pipe::pc(reg));
      Dispatch::set_opInfo(out, Pipe::opInfo(reg));
      Dispatch::set_brPred(out, Pipe::bPred(reg));
      Dispatch::set_elp(out, Pipe::elp(reg));
      Dispatch::set_nextELP(out, Pipe::nextELP(reg));

      if constexpr (LaneIndex == 0) {
        Dispatch::set_phySrcRegNumA(out, in.renameLogic_phySrcRegA_0);
        Dispatch::set_phySrcRegNumB(out, in.renameLogic_phySrcRegB_0);
        Dispatch::set_phySrcRegNumC(out, in.renameLogic_phySrcRegC_0);
        Dispatch::set_phyDstRegNum(out, in.renameLogic_phyDstReg_0);
        Dispatch::set_phyPrevDstRegNum(out, in.renameLogic_phyPrevDstReg_0);
        Dispatch::set_srcIssueQueuePtrRegA(out, in.renameLogic_srcIssueQueuePtrRegA_0);
        Dispatch::set_srcIssueQueuePtrRegB(out, in.renameLogic_srcIssueQueuePtrRegB_0);
        Dispatch::set_srcIssueQueuePtrRegC(out, in.renameLogic_srcIssueQueuePtrRegC_0);
        Dispatch::set_issueQueuePtr(out, in.scheduler_allocatedPtr_0);
        Dispatch::set_activeListPtr(out, in.activeList_pushedTailPtr_0);
        Dispatch::set_loadQueuePtr(out, in.loadStoreUnit_allocatedLoadQueuePtr_0);
        Dispatch::set_storeQueuePtr(out, in.loadStoreUnit_allocatedStoreQueuePtr_0);
        Dispatch::set_loadQueueRecoveryPtr(out, in.loadStoreUnit_allocatedLoadQueuePtr_0);
        Dispatch::set_storeQueueRecoveryPtr(out, in.loadStoreUnit_allocatedStoreQueuePtr_0);
      } else {
        Dispatch::set_phySrcRegNumA(out, in.renameLogic_phySrcRegA_1);
        Dispatch::set_phySrcRegNumB(out, in.renameLogic_phySrcRegB_1);
        Dispatch::set_phySrcRegNumC(out, in.renameLogic_phySrcRegC_1);
        Dispatch::set_phyDstRegNum(out, in.renameLogic_phyDstReg_1);
        Dispatch::set_phyPrevDstRegNum(out, in.renameLogic_phyPrevDstReg_1);
        Dispatch::set_srcIssueQueuePtrRegA(out, in.renameLogic_srcIssueQueuePtrRegA_1);
        Dispatch::set_srcIssueQueuePtrRegB(out, in.renameLogic_srcIssueQueuePtrRegB_1);
        Dispatch::set_srcIssueQueuePtrRegC(out, in.renameLogic_srcIssueQueuePtrRegC_1);
        Dispatch::set_issueQueuePtr(out, in.scheduler_allocatedPtr_1);
        Dispatch::set_activeListPtr(out, in.activeList_pushedTailPtr_1);
        Dispatch::set_loadQueuePtr(out, in.loadStoreUnit_allocatedLoadQueuePtr_1);
        Dispatch::set_storeQueuePtr(out, in.loadStoreUnit_allocatedStoreQueuePtr_1);
        Dispatch::set_loadQueueRecoveryPtr(out, in.loadStoreUnit_allocatedLoadQueuePtr_1);
        Dispatch::set_storeQueueRecoveryPtr(out, in.loadStoreUnit_allocatedStoreQueuePtr_1);
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 22 outputs:
    //   ctrl_rnStageEmpty ctrl_rnStageFlushUpper port_pc_0 port_pc_1 recovery_recoverFromRename
    //   recovery_recoveredPC_FromRename renameLogic_logDstReg_0 renameLogic_logDstReg_1 renameLogic_logSrcRegA_0
    //   renameLogic_logSrcRegA_1 renameLogic_logSrcRegB_0 renameLogic_logSrcRegB_1 renameLogic_logSrcRegC_0
    //   renameLogic_logSrcRegC_1 renameLogic_readRegA_0 renameLogic_readRegA_1 renameLogic_readRegB_0
    //   renameLogic_readRegB_1 renameLogic_readRegC_0 renameLogic_readRegC_1 renameLogic_writeReg_0
    //   renameLogic_writeReg_1
    out.ctrl_rnStageEmpty = q.valid == 0;
    out.ctrl_rnStageFlushUpper = q.regFlush;
    out.recovery_recoverFromRename = q.regFlush;
    out.recovery_recoveredPC_FromRename = q.regRecoveredPC;
    out.port_pc_0 = Pipe::pc(q.pipeReg[0]);
    out.port_pc_1 = Pipe::pc(q.pipeReg[1]);
    renameOperands(q.pipeReg[0], t.lane[0], out.renameLogic_logDstReg_0,
        out.renameLogic_logSrcRegA_0, out.renameLogic_logSrcRegB_0, out.renameLogic_logSrcRegC_0,
        out.renameLogic_readRegA_0, out.renameLogic_readRegB_0, out.renameLogic_readRegC_0,
        out.renameLogic_writeReg_0);
    renameOperands(q.pipeReg[1], t.lane[1], out.renameLogic_logDstReg_1,
        out.renameLogic_logSrcRegA_1, out.renameLogic_logSrcRegB_1, out.renameLogic_logSrcRegC_1,
        out.renameLogic_readRegA_1, out.renameLogic_readRegB_1, out.renameLogic_readRegC_1,
        out.renameLogic_writeReg_1);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   activeList_pushedTailData_0 ctrl_rnStageSendBubbleLower
    //   inputs that become readable at this phase (20):
    //     activeList_allocatable activeList_pushedTailPtr_0 activeList_validEntryNum loadStoreUnit_allocatable
    //     loadStoreUnit_allocatedLoadQueuePtr_0 loadStoreUnit_allocatedStoreQueuePtr_0 loadStoreUnit_storeQueueEmpty
    //     port_rst prev_nextRecoveredPC renameLogic_allocatable renameLogic_phyDstReg_0 renameLogic_phyPrevDstReg_0
    //     renameLogic_phySrcRegA_0 renameLogic_phySrcRegB_0 renameLogic_phySrcRegC_0
    //     renameLogic_prevDependIssueQueuePtr_0 renameLogic_srcIssueQueuePtrRegA_0
    //     renameLogic_srcIssueQueuePtrRegB_0 renameLogic_srcIssueQueuePtrRegC_0 scheduler_allocatable
    const bool serializing = serialize(in, q, t);
    out.ctrl_rnStageSendBubbleLower = serializing ||
        (q.valid && !(in.renameLogic_allocatable && in.scheduler_allocatable &&
                      in.activeList_allocatable && in.loadStoreUnit_allocatable));
    out.activeList_pushedTailData_0 = activeListEntry(q.pipeReg[0], t.lane[0],
        in.renameLogic_phyDstReg_0, in.renameLogic_phyPrevDstReg_0,
        in.renameLogic_prevDependIssueQueuePtr_0);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 10 outputs:
    //   activeList_pushTail_0 activeList_pushTail_1 loadStoreUnit_allocateLoadQueue_0
    //   loadStoreUnit_allocateLoadQueue_1 loadStoreUnit_allocateStoreQueue_0 loadStoreUnit_allocateStoreQueue_1
    //   renameLogic_updateRMT renameLogic_watWriteRegFromPipeReg scheduler_allocate_0 scheduler_allocate_1
    //   inputs that become readable at this phase (4):
    //     ctrl_rnStage prev_nextFlush prev_nextStage_0 prev_nextStage_1
    t.stall = Control::stall(in.ctrl_rnStage);
    t.update = (t.stall || Control::clear(in.ctrl_rnStage)) ? 0 : q.valid;
    const bool update0 = t.update & 1;
    const bool update1 = (t.update >> 1) & 1;
    const auto& first = t.lane[0];
    const auto& second = t.lane[1];
    out.renameLogic_updateRMT = t.update;
    out.renameLogic_watWriteRegFromPipeReg =
        (update0 && first.writeReg) | ((update1 && second.writeReg) << 1);
    out.activeList_pushTail_0 = out.scheduler_allocate_0 = update0;
    out.activeList_pushTail_1 = out.scheduler_allocate_1 = update1;
    out.loadStoreUnit_allocateLoadQueue_0 = update0 && (first.isLoad || first.isZaamo);
    out.loadStoreUnit_allocateLoadQueue_1 = update1 && (second.isLoad || second.isZaamo);
    out.loadStoreUnit_allocateStoreQueue_0 = update0 && (first.isStore || first.isZaamo);
    out.loadStoreUnit_allocateStoreQueue_1 = update1 && (second.isStore || second.isZaamo);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 3 outputs:
    //   port_nextStage_0 renameLogic_watWriteIssueQueuePtrFromPipeReg_0
    //   renameLogic_watWriteIssueQueuePtrFromPipeReg_1
    //   inputs that become readable at this phase (10):
    //     activeList_pushedTailPtr_1 loadStoreUnit_allocatedLoadQueuePtr_1 loadStoreUnit_allocatedStoreQueuePtr_1
    //     renameLogic_phyDstReg_1 renameLogic_phyPrevDstReg_1 renameLogic_phySrcRegA_1 renameLogic_phySrcRegB_1
    //     renameLogic_phySrcRegC_1 scheduler_allocatedPtr_0 scheduler_allocatedPtr_1
    dispatch<0>(in, q, t, out.port_nextStage_0);
    out.renameLogic_watWriteIssueQueuePtrFromPipeReg_0 = in.scheduler_allocatedPtr_0;
    out.renameLogic_watWriteIssueQueuePtrFromPipeReg_1 = in.scheduler_allocatedPtr_1;
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_3(const In_3& in, const Q& q, Tmp& t, Out_3& out) {
    // >>> YOUR PHASE 3 OUTPUTS: write exactly these 2 outputs:
    //   activeList_pushedTailData_1 port_nextStage_1
    //   inputs that become readable at this phase (4):
    //     renameLogic_prevDependIssueQueuePtr_1 renameLogic_srcIssueQueuePtrRegA_1
    //     renameLogic_srcIssueQueuePtrRegB_1 renameLogic_srcIssueQueuePtrRegC_1
    dispatch<1>(in, q, t, out.port_nextStage_1);
    out.activeList_pushedTailData_1 = activeListEntry(q.pipeReg[1], t.lane[1],
        in.renameLogic_phyDstReg_1, in.renameLogic_phyPrevDstReg_1,
        in.renameLogic_prevDependIssueQueuePtr_1);
    // <<< END OF YOUR PHASE 3 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      // The payload stays latched through reset.
      d.valid = 0;
      d.regFlush = false;
      d.regRecoveredPC = 0;
      d.waitOwn = false;
    } else if (!t.stall) {
      d.pipeReg.at(0) = in.prev_nextStage_0;
      d.pipeReg.at(1) = in.prev_nextStage_1;
      d.valid = Pipe::valid(in.prev_nextStage_0) | (Pipe::valid(in.prev_nextStage_1) << 1);
      d.regFlush = in.prev_nextFlush;
      d.regRecoveredPC = in.prev_nextRecoveredPC;
      d.waitOwn = t.nextWaitOwn;
    }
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
static_assert(std::is_same_v<RenameStage::In, RenameStage_In> && std::is_same_v<RenameStage::Out, RenameStage_Out> && RenameStage::kFrameV3, "RenameStage: the generated frame was changed");
