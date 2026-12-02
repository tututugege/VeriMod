// RecoveryManager model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module RecoveryManager, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/RecoveryManager_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/RecoveryManager_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/RecoveryManager_io.h"
struct RecoveryManager {
  using In = RecoveryManager_In; using Out = RecoveryManager_Out; using Care = RecoveryManager_Care; using Out_S = RecoveryManager_Out_S;
  using In_0 = RecoveryManager_In_0; using Out_0 = RecoveryManager_Out_0;
  using In_1 = RecoveryManager_In_1; using Out_1 = RecoveryManager_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      // RecoveryManagerStatePath regState: requests are pipelined for one cycle.
      uint8_t phase{};
      uint8_t exceptionDetectedInCommitStage{};
      uint32_t recoveredPC_FromRwStage{};
      uint32_t recoveredPC_FromCommitStage{};
      uint8_t excptCause{};
      uint32_t excptCauseDataAddr{};
      uint8_t elp{};
      uint8_t nextELP{};
      uint8_t flushRangeHeadPtr{};
      uint8_t flushRangeTailPtr{};
      uint8_t recoveryFromRwStage{};
      uint8_t refetchType{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // Combinational refetch classification, shared by the phase-1 outputs.
      bool refetchFromCSR{};
      bool refetchToThis{};
      bool toCommitPhase{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RecoveryManager.sv models the recovery phase register and its broadcast decode.
    // ph_state drives registered-state consumers, ph_0 forwards queue recovery tails,
    // ph_1 selects the return PC/ELP and completion, and ph_next clocks nextState.

    // Fixed package encodings from PipelineTypes.sv and SchedulerTypes.sv.
    enum Encoding : uint8_t {
      PHASE_COMMIT = 0, PHASE_RECOVER_0 = 1, PHASE_RECOVER_1 = 2,
      EXEC_STATE_NOT_FINISHED = 0,
      LP_NOT_EXPECTED = 0,
      REFETCH_TYPE_THIS_PC = 0,
      REFETCH_TYPE_NEXT_PC = 1,
      REFETCH_TYPE_STORE_NEXT_PC = 2,
      REFETCH_TYPE_BRANCH_TARGET = 3,
      REFETCH_TYPE_NEXT_PC_TO_CSR_TARGET = 4,
      REFETCH_TYPE_THIS_PC_TO_CSR_TARGET = 5,
      REFETCH_TYPE_THIS_PC_SERIALIZED = 6
    };

    // Config/MemoryMapTypes.sv:63 -- convert an address to the configured PC shape.
    LLMCPP_HELPER uint32_t ToPC_FromAddr(uint32_t addr) {
      if constexpr (rsd_cfg::PC_WIDTH == rsd_cfg::ADDR_WIDTH) return addr;
      else {
        const uint32_t lowMask = (uint32_t{1} << (rsd_cfg::PC_WIDTH - 1)) - 1;
        const uint32_t high = (addr >> (rsd_cfg::ADDR_WIDTH - 1)) & 1;
        return (high << (rsd_cfg::PC_WIDTH - 1)) | (addr & lowMask);
      }
    }

    // RecoveryManager.sv:141 -- traps and xRET obtain their target from CSR.
    LLMCPP_HELPER bool isRefetchFromCSR(uint8_t refetchType) {
      return refetchType == REFETCH_TYPE_NEXT_PC_TO_CSR_TARGET ||
             refetchType == REFETCH_TYPE_THIS_PC_TO_CSR_TARGET;
    }

    // RecoveryManager.sv:150 -- replaying an instruction restores its incoming ELP.
    LLMCPP_HELPER bool isRefetchToThis(uint8_t refetchType) {
      return refetchType == REFETCH_TYPE_THIS_PC ||
             refetchType == REFETCH_TYPE_THIS_PC_SERIALIZED ||
             refetchType == REFETCH_TYPE_THIS_PC_TO_CSR_TARGET;
    }

    // RecoveryManager.sv:221,226 -- the pointer expressions retain their index width.
    LLMCPP_HELPER uint8_t incrementActiveListIndex(uint8_t ptr) {
      return ptr + 1 == rsd_cfg::ACTIVE_LIST_ENTRY_NUM ? 0 : ptr + 1;
    }
    LLMCPP_HELPER uint8_t incrementStoreQueueIndex(uint8_t ptr) {
      return ptr + 1 == rsd_cfg::STORE_QUEUE_ENTRY_NUM ? 0 : ptr + 1;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 16 outputs:
    //   csrUnit_excptCause csrUnit_excptCauseAddr csrUnit_excptCauseDataAddr csrUnit_excptELP csrUnit_triggerExcpt
    //   ctrl_cmStageFlushUpper idStage_recoverELP idStage_serializeNextInsn perfCounter_branchPredMiss
    //   perfCounter_memDepPredMiss perfCounter_storeLoadForwardingFail port_flushRangeHeadPtr port_flushRangeTailPtr
    //   port_phase port_recoveryFromRwStage port_toRecoveryPhase
      // RecoveryManager.sv:140-162,204-253 -- registered recovery broadcasts.
      const bool recover0 = q.phase == PHASE_RECOVER_0;
      t.refetchFromCSR = isRefetchFromCSR(q.refetchType);
      t.refetchToThis = isRefetchToThis(q.refetchType);

      out.csrUnit_triggerExcpt = recover0 && t.refetchFromCSR;
      out.csrUnit_excptCauseAddr = ToPC_FromAddr(q.recoveredPC_FromCommitStage);
      out.csrUnit_excptCause = q.excptCause;
      out.csrUnit_excptCauseDataAddr = q.excptCauseDataAddr;
      out.csrUnit_excptELP = q.elp;

      out.idStage_recoverELP = recover0;
      out.idStage_serializeNextInsn =
          recover0 && q.refetchType == REFETCH_TYPE_THIS_PC_SERIALIZED;
      out.port_phase = q.phase;
      out.port_toRecoveryPhase = recover0;
      out.port_recoveryFromRwStage = q.recoveryFromRwStage;
      out.ctrl_cmStageFlushUpper = recover0;
      out.port_flushRangeHeadPtr = q.flushRangeHeadPtr;
      out.port_flushRangeTailPtr = q.flushRangeTailPtr;

      out.perfCounter_storeLoadForwardingFail =
          recover0 && q.refetchType == REFETCH_TYPE_THIS_PC;
      out.perfCounter_memDepPredMiss = recover0 &&
          (q.refetchType == REFETCH_TYPE_NEXT_PC ||
           q.refetchType == REFETCH_TYPE_STORE_NEXT_PC);
      out.perfCounter_branchPredMiss =
          recover0 && q.refetchType == REFETCH_TYPE_BRANCH_TARGET;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   port_loadQueueRecoveryTailPtr port_storeQueueRecoveryTailPtr
    //   inputs that become readable at this phase (11):
    //     activeList_loadQueueRecoveryTailPtr activeList_storeQueueRecoveryTailPtr port_elp_FromCommitStage
    //     port_faultingDataAddr port_issueQueueReturnIndex port_nextELP_FromCommitStage port_notIssued
    //     port_recoveredPC_FromCommitStage port_replayQueueFlushedOpExist port_rst
    //     port_wakeupPipelineRegFlushedOpExist
      // RecoveryManager.sv:225-228 -- active-list queue snapshots; stores advance
      // their tail only when recovery resumes after the faulting store.
      out.port_loadQueueRecoveryTailPtr = in.activeList_loadQueueRecoveryTailPtr;
      out.port_storeQueueRecoveryTailPtr =
          q.refetchType == REFETCH_TYPE_STORE_NEXT_PC ?
              incrementStoreQueueIndex(in.activeList_storeQueueRecoveryTailPtr) :
              in.activeList_storeQueueRecoveryTailPtr;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 4 outputs:
    //   idStage_recoveredELP port_recoveredPC_FromRwCommit port_toCommitPhase port_unableToStartRecovery
    //   inputs that become readable at this phase (3):
    //     csrUnit_excptTargetAddr csrUnit_recoverELP_FromCSR port_renameLogicRecoveryRMT
      // RecoveryManager.sv:154-162 -- select the ELP associated with the return PC.
      out.idStage_recoveredELP = t.refetchFromCSR ? in.csrUnit_recoverELP_FromCSR :
          (t.refetchToThis ? q.elp : q.nextELP);

      // RecoveryManager.sv:164-189 -- recoveredPC is zero outside RECOVER_0.
      if (q.phase != PHASE_RECOVER_0) {
        out.port_recoveredPC_FromRwCommit = 0;
      }
      else if (t.refetchFromCSR) {
        out.port_recoveredPC_FromRwCommit = ToPC_FromAddr(in.csrUnit_excptTargetAddr);
      }
      else {
        uint32_t recoveredPC = ToPC_FromAddr(q.exceptionDetectedInCommitStage ?
            q.recoveredPC_FromCommitStage : q.recoveredPC_FromRwStage);
        if (q.refetchType == REFETCH_TYPE_NEXT_PC ||
            q.refetchType == REFETCH_TYPE_STORE_NEXT_PC)
          recoveredPC += rsd_cfg::INSN_BYTE_WIDTH;
        out.port_recoveredPC_FromRwCommit = recoveredPC;
      }

      // RecoveryManager.sv:121-124,237-243 -- wait for RMT and IQ recovery.
      t.toCommitPhase = q.phase == PHASE_RECOVER_1 &&
          !(in.port_renameLogicRecoveryRMT || in.port_issueQueueReturnIndex);
      out.port_toCommitPhase = t.toCommitPhase;
      out.port_unableToStartRecovery = q.phase != PHASE_COMMIT ||
          in.port_renameLogicRecoveryRMT || in.port_issueQueueReturnIndex ||
          in.port_replayQueueFlushedOpExist || in.port_wakeupPipelineRegFlushedOpExist;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
      // RecoveryManager.sv:86-105 -- synchronous active-high reset.
      if (in.port_rst) {
        d.phase = PHASE_COMMIT;
        d.flushRangeHeadPtr = 0;
        d.flushRangeTailPtr = 0;
        d.recoveryFromRwStage = 0;
        d.refetchType = REFETCH_TYPE_THIS_PC;
        d.exceptionDetectedInCommitStage = 0;
        d.recoveredPC_FromRwStage = 0;
        d.recoveredPC_FromCommitStage = 0;
        d.excptCause = EXEC_STATE_NOT_FINISHED;
        d.excptCauseDataAddr = 0;
        d.elp = LP_NOT_EXPECTED;
        d.nextELP = LP_NOT_EXPECTED;
        return;
      }

      // RecoveryManager.sv:109-138 -- pipeline the selected trap/fault origin.
      const bool toRecoveryPhase =
          in.port_exceptionDetectedInCommitStage || in.port_exceptionDetectedInRwStage;
      const uint8_t nextRefetchType = in.port_exceptionDetectedInCommitStage ?
          in.port_refetchTypeFromCommitStage : in.port_refetchTypeFromRwStage;
      d.recoveryFromRwStage = toRecoveryPhase ? in.port_exceptionDetectedInRwStage : 0;
      d.refetchType = nextRefetchType;
      d.excptCause = in.port_recoveryCauseFromCommitStage;
      d.excptCauseDataAddr = in.port_faultingDataAddr;
      d.elp = in.port_exceptionDetectedInCommitStage ?
          in.port_elp_FromCommitStage : in.port_elp_FromRwStage;
      d.nextELP = in.port_exceptionDetectedInCommitStage ?
          in.port_nextELP_FromCommitStage : in.port_nextELP_FromRwStage;
      d.exceptionDetectedInCommitStage = in.port_exceptionDetectedInCommitStage;
      d.recoveredPC_FromRwStage = in.port_recoveredPC_FromRwStage;
      d.recoveredPC_FromCommitStage = in.port_recoveredPC_FromCommitStage;

      // RecoveryManager.sv:191-202 -- COMMIT -> RECOVER_0 -> RECOVER_1 -> COMMIT.
      if (q.phase == PHASE_COMMIT)
        d.phase = toRecoveryPhase ? PHASE_RECOVER_0 : PHASE_COMMIT;
      else if (q.phase == PHASE_RECOVER_0)
        d.phase = PHASE_RECOVER_1;
      else
        d.phase = t.toCommitPhase ? PHASE_COMMIT : q.phase;

      // RecoveryManager.sv:217-224 -- capture the selective-flush range.
      d.flushRangeHeadPtr = isRefetchToThis(nextRefetchType) ?
          in.activeList_exceptionOpPtr : incrementActiveListIndex(in.activeList_exceptionOpPtr);
      d.flushRangeTailPtr = in.activeList_detectedFlushRangeTailPtr;
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    ph_1(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<RecoveryManager::In, RecoveryManager_In> && std::is_same_v<RecoveryManager::Out, RecoveryManager_Out> && RecoveryManager::kFrameV3, "RecoveryManager: the generated frame was changed");
