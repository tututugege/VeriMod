// CommitStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module CommitStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/CommitStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/CommitStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/CommitStage_io.h"
struct CommitStage {
  using In = CommitStage_In; using Out = CommitStage_Out; using Care = CommitStage_Care; using Out_S = CommitStage_Out_S;
  using In_0 = CommitStage_In_0; using Out_0 = CommitStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      uint32_t prevLastCommittedPC{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint32_t lastCommittedPC{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Pipeline/CommitStage.sv: ph_0 selects the commit prefix and drives its updates.
    // ph_next retains the last committed PC for cycles without a commit.
    using Entry = CommitStage_io::activeList_readData_t;
    static constexpr unsigned Width = rsd_cfg::COMMIT_WIDTH;
    enum ExecutionState : uint8_t {
      NotFinished = 0, Success = 1, RefetchThis = 2, RefetchNext = 3,
      TrapEcall = 4, TrapEbreak = 5, TrapSret = 6, TrapMret = 7,
      FaultLoadMisaligned = 8, FaultInsnMisaligned = 14,
      StoreLoadForwardingMiss = 15, RefetchThisSerialized = 16, FaultLpad = 17
    };
    enum RefetchType : uint8_t {
      ThisPC = 0, NextPC = 1, StoreNextPC = 2, BranchTarget = 3,
      NextPCToCSR = 4, ThisPCToCSR = 5, ThisPCSerialized = 6, NoRefetch = 7
    };

    // Pipeline/CommitStage.sv:110 Classify recovery by execution state.
    LLMCPP_HELPER inline RefetchType GetRefetchType(uint8_t state, uint64_t entry) {
      if (state == RefetchNext)
        return Entry::isBranch(entry) ? BranchTarget :
               Entry::isStore(entry) ? StoreNextPC : NextPC;
      if (state == RefetchThis || state == StoreLoadForwardingMiss)
        return ThisPC;
      if (state == RefetchThisSerialized)
        return ThisPCSerialized;
      if (state >= TrapEcall && state <= TrapMret)
        return NextPCToCSR;
      if ((state >= FaultLoadMisaligned && state <= FaultInsnMisaligned) || state == FaultLpad)
        return ThisPCToCSR;
      return NoRefetch;
    }

    LLMCPP_HELPER inline bool RefetchesFromHead(RefetchType type) {
      return type == ThisPC || type == ThisPCSerialized || type == ThisPCToCSR;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 20 outputs:
    //   csrUnit_fflagsData csrUnit_fflagsWE csrUnit_fpStateDirty csrUnit_retireNum debug_lastCommittedPC
    //   loadStoreUnit_commitStore loadStoreUnit_commitStoreNum loadStoreUnit_releaseLoadQueue
    //   loadStoreUnit_releaseLoadQueueEntryNum recovery_exceptionDetectedInCommitStage
    //   recovery_recoveryCauseFromCommitStage recovery_recoveryOpIndex recovery_refetchTypeFromCommitStage
    //   renameLogic_commit renameLogic_commitNum renameLogic_retRMT_WriteReg renameLogic_retRMT_WriteReg_LogRegNum_0
    //   renameLogic_retRMT_WriteReg_LogRegNum_1 renameLogic_retRMT_WriteReg_PhyRegNum_0
    //   renameLogic_retRMT_WriteReg_PhyRegNum_1
    //   inputs that become readable at this phase (18):
    //     activeList_fflagsData_0 activeList_fflagsData_1 activeList_headExecState_0 activeList_headExecState_1
    //     activeList_readData_0 activeList_readData_1 activeList_validEntryNum csrUnit_fflags
    //     loadStoreUnit_busyInRecovery port_rst recovery_phase recovery_renameLogicRecoveryRMT
    //     recovery_unableToStartRecovery renameLogic_flushNum renameLogic_phyReleasedReg_0
    //     renameLogic_phyReleasedReg_1 renameLogic_releaseReg_0 renameLogic_releaseReg_1
    const uint64_t alReadData[Width] = {in.activeList_readData_0, in.activeList_readData_1};
    const uint8_t execState[Width] = {in.activeList_headExecState_0, in.activeList_headExecState_1};
    const uint8_t opFFlags[Width] = {in.activeList_fflagsData_0, in.activeList_fflagsData_1};

    // Consider recovery only in the contiguous prefix of finished instructions.
    // Within that prefix, the lowest recovery boundary wins, with lane order breaking ties.
    unsigned finishedInsnRange = 0;
    unsigned recoveryStart = Width;
    unsigned recoveryOpIndex = 0;
    uint8_t recoveryCause = Success;
    RefetchType refetchType = ThisPC;
    bool active = true;
    for (unsigned tail = 0, head = 0; tail < Width; ++tail) {
      if (tail >= in.activeList_validEntryNum || execState[tail] == NotFinished)
        active = false;
      if (!active || !Entry::last(alReadData[tail]))
        continue;
      finishedInsnRange = tail + 1;
      for (unsigned lane = 0; lane < Width; ++lane) {
        if (lane < head || lane > tail)
          continue;
        const auto type = GetRefetchType(execState[lane], alReadData[lane]);
        const unsigned point = RefetchesFromHead(type) ? head : tail;
        if (type != NoRefetch && point < recoveryStart) {
          recoveryStart = point;
          recoveryOpIndex = lane;
          recoveryCause = execState[lane];
          refetchType = type;
        }
      }
      head = tail + 1;
    }

    constexpr uint8_t PHASE_COMMIT = 0;
    const bool startCommit = in.recovery_phase == PHASE_COMMIT;
    const bool recoveryTrigger = recoveryStart < Width;
    const bool canStartRecovery = !in.recovery_unableToStartRecovery;
    unsigned commitNum = finishedInsnRange;
    if (recoveryTrigger) {
      // The boundary lane's own state controls whether it can commit.
      const auto boundaryType = GetRefetchType(execState[recoveryStart], alReadData[recoveryStart]);
      commitNum = recoveryStart + (canStartRecovery && !RefetchesFromHead(boundaryType));
    }
    if (!startCommit)
      commitNum = 0;

    out.recovery_exceptionDetectedInCommitStage = startCommit && recoveryTrigger && canStartRecovery;
    out.recovery_recoveryOpIndex = recoveryOpIndex;
    out.recovery_recoveryCauseFromCommitStage = recoveryCause;
    out.recovery_refetchTypeFromCommitStage = refetchType;

    uint8_t logReg[Width]{};
    uint8_t phyReg[Width]{};
    unsigned writeRegMask = 0;
    unsigned retireNum = 0;
    unsigned commitLoadNum = 0;
    unsigned commitStoreNum = 0;
    uint8_t fflagsData = in.csrUnit_fflags;
    bool fpStateDirty = false;
    t.lastCommittedPC = q.prevLastCommittedPC;
    for (unsigned lane = 0; lane < Width; ++lane) {
      if (lane >= commitNum)
        continue;
      const auto entry = alReadData[lane];
      const auto state = execState[lane];
      const bool writeReg = Entry::writeReg(entry);
      const bool isZaamo = Entry::isZaamo(entry);

      // ECALL and EBREAK release resources without retiring the instruction.
      retireNum += Entry::last(entry) && state != TrapEcall && state != TrapEbreak;
      commitLoadNum += Entry::isLoad(entry) || isZaamo;
      commitStoreNum += Entry::isStore(entry) || isZaamo;
      writeRegMask |= unsigned{writeReg} << lane;
      logReg[lane] = Entry::logDstRegNum(entry);
      phyReg[lane] = Entry::phyDstRegNum(entry);
      t.lastCommittedPC = Entry::pc(entry);
      fflagsData |= opFFlags[lane];
      fpStateDirty |= writeReg && Entry::logDstRegNum_isFP(entry);
    }

    out.renameLogic_commit = commitNum != 0;
    out.renameLogic_commitNum = commitNum;
    out.renameLogic_retRMT_WriteReg = writeRegMask;
    out.renameLogic_retRMT_WriteReg_LogRegNum_0 = logReg[0];
    out.renameLogic_retRMT_WriteReg_LogRegNum_1 = logReg[1];
    out.renameLogic_retRMT_WriteReg_PhyRegNum_0 = phyReg[0];
    out.renameLogic_retRMT_WriteReg_PhyRegNum_1 = phyReg[1];
    out.loadStoreUnit_releaseLoadQueue = commitNum != 0;
    out.loadStoreUnit_releaseLoadQueueEntryNum = commitLoadNum;
    out.loadStoreUnit_commitStore = commitNum != 0;
    out.loadStoreUnit_commitStoreNum = commitStoreNum;
    out.debug_lastCommittedPC = t.lastCommittedPC;
    out.csrUnit_retireNum = retireNum;
    out.csrUnit_fflagsWE = commitNum != 0;
    out.csrUnit_fflagsData = fflagsData;
    out.csrUnit_fpStateDirty = fpStateDirty || fflagsData != in.csrUnit_fflags;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    d.prevLastCommittedPC = t.lastCommittedPC;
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
static_assert(std::is_same_v<CommitStage::In, CommitStage_In> && std::is_same_v<CommitStage::Out, CommitStage_Out> && CommitStage::kFrameV3, "CommitStage: the generated frame was changed");
