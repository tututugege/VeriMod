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
      using RegPath = RenameStage_io::prev_nextStage_t;
      using PackedReg = llmcpp::BV<RegPath::W>;
      using RenameMask = rsd_cfg::uint_for_t<rsd_cfg::RENAME_WIDTH>;
      llmcpp::DArr<PackedReg, rsd_cfg::RENAME_WIDTH> pipeReg;
      RenameMask valid{};
      bool regFlush{};
      rsd_cfg::uint_for_t<rsd_cfg::PC_WIDTH> regRecoveredPC{};
      enum Phase { PHASE_NORMAL = 0, PHASE_WAIT_OWN = 2 };
      Phase regPhase = PHASE_NORMAL;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::Phase nextPhase = Q::PHASE_NORMAL;
      Q::RenameMask isLoad{}, isStore{}, isZaamo{}, isBranch{}, writeReg{};
      Q::RenameMask dispatchValid{};
      bool stall{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RenameStage and RenameStageSerializer (Pipeline/RenameStage.sv).
    // State exposes decoded operands and recovery. Phase 0 requests bubbles and
    // builds lane 0's active-list data. Phase 1 gates allocations; phases 2/3
    // build dispatch payloads as the lane-specific rename results arrive.
    using RegPath = Q::RegPath;
    using Dispatch = RenameStage_io::port_nextStage_t;
    using ActiveEntry = RenameStage_io::activeList_pushedTailData_t;
    using Control = RenameStage_io::ctrl_rnStage_t;

    // Fixed encodings from Decoder/MicroOp.sv.
    enum {
      MOP_TYPE_INT = 0, MOP_TYPE_MEM = 2,
      INT_MOP_TYPE_BR = 2, INT_MOP_TYPE_RIJ = 3,
      MEM_MOP_TYPE_LOAD = 0, MEM_MOP_TYPE_STORE = 1,
      MEM_MOP_TYPE_FENCE = 5, MEM_MOP_TYPE_ZAAMO = 7, OOT_REG = 0
    };

    // Pipeline/RenameStage.sv:64 Serializer, before and after issuing its own op.
    LLMCPP_HELPER bool serialize(const In_0& in, const Q& q, Tmp& t) {
      const bool activeListEmpty = in.activeList_validEntryNum == 0;
      const bool storeQueueEmpty = in.loadStoreUnit_storeQueueEmpty;
      if (q.regPhase == Q::PHASE_WAIT_OWN) {
        const bool waiting = !activeListEmpty || !storeQueueEmpty;
        t.nextPhase = waiting ? Q::PHASE_WAIT_OWN : Q::PHASE_NORMAL;
        return waiting;
      }
      const auto& first = q.pipeReg[0];
      t.nextPhase = Q::PHASE_NORMAL;
      if (!(q.valid & 1u) || !RegPath::opInfo_serialized(first)) return false;
      const auto memType = RegPath::opInfo_mopSubType_memType(first);
      const bool waitForStoreQueue = RegPath::opInfo_mopType(first) == MOP_TYPE_MEM &&
          (memType == MEM_MOP_TYPE_FENCE ||
           ((t.isLoad & 1u) && !RegPath::opInfo_operand_memOp_isZalrsc(first)));
      if (!activeListEmpty || (waitForStoreQueue && !storeQueueEmpty)) return true;
      t.nextPhase = Q::PHASE_WAIT_OWN;
      // The RTL's clear assignment precedes the phase logic; it does not override it.
      return false;
    }

    // Pipeline/RenameStage.sv:172 Resource backpressure is independent of stall/clear.
    LLMCPP_HELPER bool sendBubbleLower(const In_0& in, const Q& q, Tmp& t) {
      const bool serializedBubble = serialize(in, q, t);
      return serializedBubble || (q.valid &&
          !(in.renameLogic_allocatable && in.scheduler_allocatable &&
            in.activeList_allocatable && in.loadStoreUnit_allocatable));
    }

    // Pipeline/RenameStage.sv:211 Decode flags also feed ungated active-list data.
    LLMCPP_HELPER void classify(const Q& q, Tmp& t) {
      for (int lane = 0; lane < rsd_cfg::RENAME_WIDTH; ++lane) {
        const auto& entry = q.pipeReg[lane];
        const auto mopType = RegPath::opInfo_mopType(entry);
        const auto subType = RegPath::opInfo_mopSubType(entry);
        if (mopType == MOP_TYPE_MEM) {
          t.isLoad |= (subType == MEM_MOP_TYPE_LOAD) << lane;
          t.isStore |= (subType == MEM_MOP_TYPE_STORE) << lane;
          t.isZaamo |= (subType == MEM_MOP_TYPE_ZAAMO) << lane;
        }
        t.isBranch |= (mopType == MOP_TYPE_INT &&
            (subType == INT_MOP_TYPE_BR || subType == INT_MOP_TYPE_RIJ)) << lane;
        t.writeReg |= RegPath::opInfo_writeReg(entry) << lane;
      }
    }

    // Pipeline/RenameStage.sv:233 Logical operand lookup and register controls.
    LLMCPP_HELPER void logicalOperands(const Q::PackedReg& entry, bool isBranch,
        bool writeReg, uint8_t& logSrcRegA, uint8_t& logSrcRegB, uint8_t& logSrcRegC,
        uint8_t& logDstReg, uint8_t& readRegA, uint8_t& readRegB, uint8_t& readRegC,
        uint8_t& writeRegOut) {
      logSrcRegA = isBranch ? RegPath::opInfo_operand_brOp_srcRegNumA(entry)
                            : RegPath::opInfo_operand_intOp_srcRegNumA(entry);
      logSrcRegB = isBranch ? RegPath::opInfo_operand_brOp_srcRegNumB(entry)
                            : RegPath::opInfo_operand_intOp_srcRegNumB(entry);
      logDstReg = isBranch ? RegPath::opInfo_operand_brOp_dstRegNum(entry)
                           : RegPath::opInfo_operand_intOp_dstRegNum(entry);
      logSrcRegC = RegPath::opInfo_operand_fpOp_srcRegNumC(entry);
      readRegA = RegPath::opInfo_opTypeA(entry) == OOT_REG;
      readRegB = RegPath::opInfo_opTypeB(entry) == OOT_REG;
      readRegC = RegPath::opInfo_opTypeC(entry) == OOT_REG;
      writeRegOut = writeReg;
    }

    // Pipeline/RenameStage.sv:266 Physical registers and producer pointers.
    LLMCPP_HELPER void renamedOperands(llmcpp::BV<Dispatch::W>& nextStage,
        uint8_t srcA, uint8_t srcB, uint8_t srcC, uint8_t dst, uint8_t prevDst,
        uint8_t producerA, uint8_t producerB, uint8_t producerC) {
      Dispatch::set_phySrcRegNumA(nextStage, srcA);
      Dispatch::set_phySrcRegNumB(nextStage, srcB);
      Dispatch::set_phySrcRegNumC(nextStage, srcC);
      Dispatch::set_phyDstRegNum(nextStage, dst);
      Dispatch::set_phyPrevDstRegNum(nextStage, prevDst);
      Dispatch::set_srcIssueQueuePtrRegA(nextStage, producerA);
      Dispatch::set_srcIssueQueuePtrRegB(nextStage, producerB);
      Dispatch::set_srcIssueQueuePtrRegC(nextStage, producerC);
    }

    // Pipeline/RenameStage.sv:292 The active-list payload is driven even without a push.
    LLMCPP_HELPER uint64_t activeListEntry(const Q& q, const Tmp& t, int lane,
        uint8_t phyDst, uint8_t phyPrevDst, uint8_t prevDependIssueQueuePtr) {
      const auto& entry = q.pipeReg[lane];
      const auto bit = uint64_t{1} << lane;
      uint64_t alEntry = 0;
      ActiveEntry::set_pc(alEntry, RegPath::pc(entry));
      ActiveEntry::set_phyDstRegNum(alEntry, phyDst);
      ActiveEntry::set_phyPrevDstRegNum(alEntry, phyPrevDst);
      ActiveEntry::set_logDstRegNum(alEntry, RegPath::opInfo_operand_intOp_dstRegNum(entry));
      ActiveEntry::set_writeReg(alEntry, (t.writeReg & bit) != 0);
      ActiveEntry::set_isLoad(alEntry, (t.isLoad & bit) != 0);
      ActiveEntry::set_isStore(alEntry, (t.isStore & bit) != 0);
      ActiveEntry::set_isZaamo(alEntry, (t.isZaamo & bit) != 0);
      ActiveEntry::set_isBranch(alEntry, (t.isBranch & bit) != 0);
      ActiveEntry::set_isEnv(alEntry, RegPath::opInfo_operand_systemOp_isEnv(entry));
      ActiveEntry::set_undefined(alEntry,
          RegPath::opInfo_undefined(entry) || RegPath::opInfo_unsupported(entry));
      ActiveEntry::set_last(alEntry, RegPath::opInfo_last(entry));
      ActiveEntry::set_prevDependIssueQueuePtr(alEntry, prevDependIssueQueuePtr);
      return alEntry;
    }

    // Pipeline/RenameStage.sv:321 Queue allocations follow the same update mask.
    LLMCPP_HELPER void allocateQueues(const Tmp& t, bool update, int lane,
        uint8_t& pushTail, uint8_t& allocateIssue, uint8_t& allocateLoad,
        uint8_t& allocateStore) {
      const auto bit = uint64_t{1} << lane;
      pushTail = allocateIssue = update;
      allocateLoad = update && ((t.isLoad | t.isZaamo) & bit);
      allocateStore = update && ((t.isStore | t.isZaamo) & bit);
    }

    // Pipeline/RenameStage.sv:346 Decoded context and queue/recovery pointers.
    LLMCPP_HELPER void dispatchContext(llmcpp::BV<Dispatch::W>& nextStage,
        const Q::PackedReg& entry, uint8_t activeListPtr, uint8_t issueQueuePtr,
        uint8_t loadQueuePtr, uint8_t storeQueuePtr) {
      Dispatch::set_valid(nextStage, true);
      Dispatch::set_pc(nextStage, RegPath::pc(entry));
      Dispatch::set_brPred(nextStage, RegPath::bPred(entry));
      Dispatch::set_opInfo(nextStage, RegPath::opInfo(entry));
      Dispatch::set_elp(nextStage, RegPath::elp(entry));
      Dispatch::set_nextELP(nextStage, RegPath::nextELP(entry));
      Dispatch::set_activeListPtr(nextStage, activeListPtr);
      Dispatch::set_issueQueuePtr(nextStage, issueQueuePtr);
      Dispatch::set_loadQueuePtr(nextStage, loadQueuePtr);
      Dispatch::set_storeQueuePtr(nextStage, storeQueuePtr);
      Dispatch::set_loadQueueRecoveryPtr(nextStage, loadQueuePtr);
      Dispatch::set_storeQueueRecoveryPtr(nextStage, storeQueuePtr);
    }

    // Pipeline/RenameStage.sv:130 Capture the packed payload and its separate valid bit.
    LLMCPP_HELPER void capture(D& d, int lane, const Q::PackedReg& entry) {
      d.pipeReg.at(lane) = entry;
      d.valid |= uint64_t{RegPath::valid(entry)} << lane;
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
    out.ctrl_rnStageFlushUpper = q.regFlush;
    out.recovery_recoverFromRename = q.regFlush;
    out.recovery_recoveredPC_FromRename = q.regRecoveredPC;
    out.ctrl_rnStageEmpty = !(q.valid & ((uint64_t{1} << rsd_cfg::DECODE_WIDTH) - 1));
    classify(q, t);
    out.port_pc_0 = RegPath::pc(q.pipeReg[0]);
    out.port_pc_1 = RegPath::pc(q.pipeReg[1]);
    logicalOperands(q.pipeReg[0], t.isBranch & 1u, t.writeReg & 1u,
        out.renameLogic_logSrcRegA_0, out.renameLogic_logSrcRegB_0,
        out.renameLogic_logSrcRegC_0, out.renameLogic_logDstReg_0,
        out.renameLogic_readRegA_0, out.renameLogic_readRegB_0,
        out.renameLogic_readRegC_0, out.renameLogic_writeReg_0);
    logicalOperands(q.pipeReg[1], t.isBranch & (1u << 1), t.writeReg & (1u << 1),
        out.renameLogic_logSrcRegA_1, out.renameLogic_logSrcRegB_1,
        out.renameLogic_logSrcRegC_1, out.renameLogic_logDstReg_1,
        out.renameLogic_readRegA_1, out.renameLogic_readRegB_1,
        out.renameLogic_readRegC_1, out.renameLogic_writeReg_1);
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
    out.ctrl_rnStageSendBubbleLower = sendBubbleLower(in, q, t);
    out.activeList_pushedTailData_0 = activeListEntry(q, t, 0,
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
    const bool clear = Control::clear(in.ctrl_rnStage);
    const auto update = (t.stall || clear) ? Q::RenameMask{} : q.valid;
    t.dispatchValid = in.port_rst ? Q::RenameMask{} : update;
    out.renameLogic_updateRMT = update;
    out.renameLogic_watWriteRegFromPipeReg = update & t.writeReg;
    allocateQueues(t, update & 1u, 0, out.activeList_pushTail_0, out.scheduler_allocate_0,
        out.loadStoreUnit_allocateLoadQueue_0, out.loadStoreUnit_allocateStoreQueue_0);
    allocateQueues(t, update & (1u << 1), 1, out.activeList_pushTail_1, out.scheduler_allocate_1,
        out.loadStoreUnit_allocateLoadQueue_1, out.loadStoreUnit_allocateStoreQueue_1);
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
    out.renameLogic_watWriteIssueQueuePtrFromPipeReg_0 = in.scheduler_allocatedPtr_0;
    out.renameLogic_watWriteIssueQueuePtrFromPipeReg_1 = in.scheduler_allocatedPtr_1;
    auto& nextStage = out.port_nextStage_0;
    nextStage = {};
    // Dispatch payload is not compared on bubbles.
    if (!(t.dispatchValid & 1u)) return;
    renamedOperands(nextStage, in.renameLogic_phySrcRegA_0, in.renameLogic_phySrcRegB_0,
        in.renameLogic_phySrcRegC_0, in.renameLogic_phyDstReg_0, in.renameLogic_phyPrevDstReg_0,
        in.renameLogic_srcIssueQueuePtrRegA_0, in.renameLogic_srcIssueQueuePtrRegB_0,
        in.renameLogic_srcIssueQueuePtrRegC_0);
    dispatchContext(nextStage, q.pipeReg[0], in.activeList_pushedTailPtr_0,
        in.scheduler_allocatedPtr_0, in.loadStoreUnit_allocatedLoadQueuePtr_0,
        in.loadStoreUnit_allocatedStoreQueuePtr_0);
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_3(const In_3& in, const Q& q, Tmp& t, Out_3& out) {
    // >>> YOUR PHASE 3 OUTPUTS: write exactly these 2 outputs:
    //   activeList_pushedTailData_1 port_nextStage_1
    //   inputs that become readable at this phase (4):
    //     renameLogic_prevDependIssueQueuePtr_1 renameLogic_srcIssueQueuePtrRegA_1
    //     renameLogic_srcIssueQueuePtrRegB_1 renameLogic_srcIssueQueuePtrRegC_1
    out.activeList_pushedTailData_1 = activeListEntry(q, t, 1,
        in.renameLogic_phyDstReg_1, in.renameLogic_phyPrevDstReg_1,
        in.renameLogic_prevDependIssueQueuePtr_1);
    auto& nextStage = out.port_nextStage_1;
    nextStage = {};
    // Dispatch payload is not compared on bubbles.
    if (!(t.dispatchValid & (1u << 1))) return;
    renamedOperands(nextStage, in.renameLogic_phySrcRegA_1, in.renameLogic_phySrcRegB_1,
        in.renameLogic_phySrcRegC_1, in.renameLogic_phyDstReg_1, in.renameLogic_phyPrevDstReg_1,
        in.renameLogic_srcIssueQueuePtrRegA_1, in.renameLogic_srcIssueQueuePtrRegB_1,
        in.renameLogic_srcIssueQueuePtrRegC_1);
    dispatchContext(nextStage, q.pipeReg[1], in.activeList_pushedTailPtr_1,
        in.scheduler_allocatedPtr_1, in.loadStoreUnit_allocatedLoadQueuePtr_1,
        in.loadStoreUnit_allocatedStoreQueuePtr_1);
    // <<< END OF YOUR PHASE 3 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // Synchronous reset invalidates the lanes without erasing the payload.
    if (in.port_rst) {
      d.valid = 0;
      d.regFlush = false;
      d.regRecoveredPC = 0;
      d.regPhase = Q::PHASE_NORMAL;
    } else if (!t.stall) {
      d.valid = 0;
      capture(d, 0, in.prev_nextStage_0);
      capture(d, 1, in.prev_nextStage_1);
      d.regFlush = in.prev_nextFlush;
      d.regRecoveredPC = in.prev_nextRecoveredPC;
      d.regPhase = t.nextPhase;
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
