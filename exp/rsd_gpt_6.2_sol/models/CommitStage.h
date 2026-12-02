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
      rsd_cfg::uint_for_t<rsd_cfg::PC_WIDTH> prevLastCommittedPC{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      rsd_cfg::uint_for_t<rsd_cfg::PC_WIDTH> lastCommittedPC{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // CommitStage.sv: ph_state has no outputs; ph_0 selects the commit prefix and drives
    // the retirement, recovery and debug ports. ph_next latches the last committed PC.
    using Entry = CommitStage_io::activeList_readData_t;
    using ExecutionState = rsd_cfg::uint_for_t<rsd_cfg::EXEC_STATE_BIT_WIDTH>;
    static constexpr int COMMIT_WIDTH = rsd_cfg::COMMIT_WIDTH;

    // SchedulerTypes.sv:62 and PipelineTypes.sv:37,43: fixed RTL encodings.
    enum : ExecutionState {
      EXEC_STATE_NOT_FINISHED = 0, EXEC_STATE_SUCCESS = 1,
      EXEC_STATE_REFETCH_THIS = 2, EXEC_STATE_REFETCH_NEXT = 3,
      EXEC_STATE_TRAP_ECALL = 4, EXEC_STATE_TRAP_EBREAK = 5,
      EXEC_STATE_TRAP_SRET = 6, EXEC_STATE_TRAP_MRET = 7,
      EXEC_STATE_FAULT_LOAD_MISALIGNED = 8, EXEC_STATE_FAULT_LOAD_VIOLATION = 9,
      EXEC_STATE_FAULT_STORE_MISALIGNED = 10, EXEC_STATE_FAULT_STORE_VIOLATION = 11,
      EXEC_STATE_FAULT_INSN_ILLEGAL = 12, EXEC_STATE_FAULT_INSN_VIOLATION = 13,
      EXEC_STATE_FAULT_INSN_MISALIGNED = 14, EXEC_STATE_STORE_LOAD_FORWARDING_MISS = 15,
      EXEC_STATE_REFETCH_THIS_SERIALIZED = 16, EXEC_STATE_FAULT_LPAD = 17
    };
    enum { PHASE_COMMIT = 0 };
    enum RefetchType {
      REFETCH_TYPE_THIS_PC = 0, REFETCH_TYPE_NEXT_PC = 1,
      REFETCH_TYPE_STORE_NEXT_PC = 2, REFETCH_TYPE_BRANCH_TARGET = 3,
      REFETCH_TYPE_NEXT_PC_TO_CSR_TARGET = 4, REFETCH_TYPE_THIS_PC_TO_CSR_TARGET = 5,
      REFETCH_TYPE_THIS_PC_SERIALIZED = 6,
      NO_REFETCH
    };

    // CommitStage.sv:24,40: keep only complete instructions in the finished prefix.
    template <class Entries, class States>
    LLMCPP_HELPER int GetFinishedInsnRange(const Entries& alReadData, const States& execState,
                                           int activeListCount) {
      int finishedInsnRange = 0;
      for (int lane = 0; lane < COMMIT_WIDTH && lane < activeListCount; ++lane) {
        if (execState[lane] == EXEC_STATE_NOT_FINISHED) break;
        if (Entry::last(alReadData[lane])) finishedInsnRange = lane + 1;
      }
      return finishedInsnRange;
    }

    // CommitStage.sv:117: classify the recovery before resolving a branch/store target.
    LLMCPP_HELPER RefetchType OpRefetchType(ExecutionState execState) {
      switch (execState) {
        case EXEC_STATE_REFETCH_NEXT: return REFETCH_TYPE_NEXT_PC;
        case EXEC_STATE_REFETCH_THIS:
        case EXEC_STATE_STORE_LOAD_FORWARDING_MISS: return REFETCH_TYPE_THIS_PC;
        case EXEC_STATE_REFETCH_THIS_SERIALIZED: return REFETCH_TYPE_THIS_PC_SERIALIZED;
        case EXEC_STATE_TRAP_ECALL:
        case EXEC_STATE_TRAP_EBREAK:
        case EXEC_STATE_TRAP_SRET:
        case EXEC_STATE_TRAP_MRET: return REFETCH_TYPE_NEXT_PC_TO_CSR_TARGET;
        case EXEC_STATE_FAULT_LOAD_MISALIGNED:
        case EXEC_STATE_FAULT_LOAD_VIOLATION:
        case EXEC_STATE_FAULT_STORE_MISALIGNED:
        case EXEC_STATE_FAULT_STORE_VIOLATION:
        case EXEC_STATE_FAULT_INSN_ILLEGAL:
        case EXEC_STATE_FAULT_INSN_VIOLATION:
        case EXEC_STATE_FAULT_INSN_MISALIGNED:
        case EXEC_STATE_FAULT_LPAD: return REFETCH_TYPE_THIS_PC_TO_CSR_TARGET;
        default: return NO_REFETCH;
      }
    }
    LLMCPP_HELPER bool RefetchThis(RefetchType refetchType) {
      return refetchType == REFETCH_TYPE_THIS_PC || refetchType == REFETCH_TYPE_THIS_PC_SERIALIZED ||
             refetchType == REFETCH_TYPE_THIS_PC_TO_CSR_TARGET;
    }

    // CommitStage.sv:55,80: the smallest recovery point wins; ties keep the oldest op.
    template <class Entries, class States>
    LLMCPP_HELPER int DecideCommit(const In_0& in, const Entries& alReadData, const States& execState,
                                    Out_0& out) {
      const int finishedInsnRange = GetFinishedInsnRange(alReadData, execState, in.activeList_validEntryNum);
      int recoveryStart = COMMIT_WIDTH;
      int recoveryOpIndex = 0;
      RefetchType refetchType = REFETCH_TYPE_THIS_PC;
      ExecutionState recoveryCause = EXEC_STATE_SUCCESS;
      for (int head = 0; head < finishedInsnRange && recoveryStart == COMMIT_WIDTH;) {
        int tail = head;
        while (!Entry::last(alReadData[tail])) ++tail;
        for (int lane = head; lane <= tail; ++lane) {
          const auto opRefetchType = OpRefetchType(execState[lane]);
          if (opRefetchType == NO_REFETCH) continue;
          const int recoveryPoint = RefetchThis(opRefetchType) ? head : tail;
          if (recoveryPoint >= recoveryStart) continue;
          recoveryStart = recoveryPoint;
          recoveryOpIndex = lane;
          refetchType = opRefetchType;
          recoveryCause = execState[lane];
          if (recoveryPoint == head) break;
        }
        head = tail + 1;
      }
      if (refetchType == REFETCH_TYPE_NEXT_PC) {
        const auto& entry = alReadData[recoveryOpIndex];
        if (Entry::isBranch(entry)) refetchType = REFETCH_TYPE_BRANCH_TARGET;
        else if (Entry::isStore(entry)) refetchType = REFETCH_TYPE_STORE_NEXT_PC;
      }

      const bool startCommit = in.recovery_phase == PHASE_COMMIT;
      const bool recoveryTrigger = recoveryStart != COMMIT_WIDTH;
      out.recovery_exceptionDetectedInCommitStage =
          startCommit && recoveryTrigger && !in.recovery_unableToStartRecovery;
      out.recovery_recoveryOpIndex = recoveryOpIndex;
      out.recovery_refetchTypeFromCommitStage = refetchType;
      out.recovery_recoveryCauseFromCommitStage = recoveryCause;

      if (!startCommit) return 0;
      if (!recoveryTrigger) return finishedInsnRange;
      // RTL tests the boundary lane, which need not be the op that caused recovery.
      return recoveryStart + (!in.recovery_unableToStartRecovery &&
                              !RefetchThis(OpRefetchType(execState[recoveryStart])));
    }

    // CommitStage.sv:310: release micro-ops, but retire only completed instructions.
    template <class Entries, class States>
    LLMCPP_HELPER void CountCommitted(const Entries& alReadData, const States& execState,
                                      int commitNum, Out_0& out) {
      int retireNum = 0;
      int commitLoadNum = 0;
      int commitStoreNum = 0;
      for (int lane = 0; lane < commitNum; ++lane) {
        const auto& entry = alReadData[lane];
        retireNum += Entry::last(entry) && execState[lane] != EXEC_STATE_TRAP_ECALL &&
                     execState[lane] != EXEC_STATE_TRAP_EBREAK;
        const bool isZaamo = Entry::isZaamo(entry);
        commitLoadNum += isZaamo || Entry::isLoad(entry);
        commitStoreNum += isZaamo || Entry::isStore(entry);
      }
      out.csrUnit_retireNum = retireNum;
      out.loadStoreUnit_releaseLoadQueueEntryNum = commitLoadNum;
      out.loadStoreUnit_commitStoreNum = commitStoreNum;
    }

    // CommitStage.sv:331: committed entries supply both register numbers, even without a write.
    template <class Packed, class LogReg, class PhyReg>
    LLMCPP_HELPER bool RetRMTLane(bool commit, const Packed& entry, LogReg& logDst, PhyReg& phyDst) {
      logDst = commit ? Entry::logDstRegNum(entry) : 0;
      phyDst = commit ? Entry::phyDstRegNum(entry) : 0;
      return commit && Entry::writeReg(entry);
    }

    // CommitStage.sv:371: accumulate FP flags and track writes to FP destinations.
    template <class Entries, class Flags>
    LLMCPP_HELPER void UpdateFFlags(const In_0& in, const Entries& alReadData,
                                   const Flags& fflags, int commitNum, Out_0& out) {
      auto fflagsData = in.csrUnit_fflags;
      bool fpStateDirty = false;
      for (int lane = 0; lane < commitNum; ++lane) {
        const auto& entry = alReadData[lane];
        fflagsData |= fflags[lane];
        fpStateDirty |= Entry::writeReg(entry) && Entry::logDstRegNum_isFP(entry);
      }
      out.csrUnit_fflagsWE = commitNum != 0;
      out.csrUnit_fflagsData = fflagsData;
      out.csrUnit_fpStateDirty = fpStateDirty || fflagsData != in.csrUnit_fflags;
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
    const std::array alReadData{in.activeList_readData_0, in.activeList_readData_1};
    const std::array execState{in.activeList_headExecState_0, in.activeList_headExecState_1};
    const std::array fflags{in.activeList_fflagsData_0, in.activeList_fflagsData_1};
    const int commitNum = DecideCommit(in, alReadData, execState, out);
    CountCommitted(alReadData, execState, commitNum, out);

    out.renameLogic_commit = commitNum != 0;
    out.renameLogic_commitNum = commitNum;
    const bool writeReg0 = RetRMTLane(commitNum > 0, alReadData[0],
                                      out.renameLogic_retRMT_WriteReg_LogRegNum_0,
                                      out.renameLogic_retRMT_WriteReg_PhyRegNum_0);
    const bool writeReg1 = RetRMTLane(commitNum > 1, alReadData[1],
                                      out.renameLogic_retRMT_WriteReg_LogRegNum_1,
                                      out.renameLogic_retRMT_WriteReg_PhyRegNum_1);
    out.renameLogic_retRMT_WriteReg = 0;
    sv::put(out.renameLogic_retRMT_WriteReg, 0, 1, writeReg0);
    sv::put(out.renameLogic_retRMT_WriteReg, 1, 1, writeReg1);

    // CommitStage.sv:348: both LSU enables follow the first commit lane, not the counts.
    out.loadStoreUnit_releaseLoadQueue = commitNum != 0;
    out.loadStoreUnit_commitStore = commitNum != 0;

    // CommitStage.sv:360: keep the old PC when no micro-op is committed.
    t.lastCommittedPC = commitNum ? Entry::pc(alReadData[commitNum - 1]) : q.prevLastCommittedPC;
    out.debug_lastCommittedPC = t.lastCommittedPC;
    UpdateFFlags(in, alReadData, fflags, commitNum, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // CommitStage.sv:268: this register has no reset branch.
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
