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
      uint8_t phase{};
      uint8_t refetchType{};
      bool exceptionDetectedInCommitStage{};
      bool recoveryFromRwStage{};
      rsd_cfg::uint_for_t<rsd_cfg::ADDR_WIDTH> recoveredPC_FromRwStage{};
      rsd_cfg::uint_for_t<rsd_cfg::ADDR_WIDTH> recoveredPC_FromCommitStage{};
      rsd_cfg::uint_for_t<rsd_cfg::EXEC_STATE_BIT_WIDTH> excptCause{};
      rsd_cfg::uint_for_t<rsd_cfg::ADDR_WIDTH> excptCauseDataAddr{};
      bool elp{};
      bool nextELP{};
      rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH> flushRangeHeadPtr{};
      rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH> flushRangeTailPtr{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool recovering{};
      bool refetchFromCSR{};
      bool advancePC{};
      bool toCommitPhase{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RecoveryManager.sv broadcasts registered controls in ph_state, adjusts queue
    // tails in ph_0, resolves the redirect in ph_1, and captures requests in ph_next.
    enum PipelinePhase : uint8_t {
      PHASE_COMMIT = 0, PHASE_RECOVER_0 = 1, PHASE_RECOVER_1 = 2
    };
    enum RefetchType : uint8_t {
      REFETCH_TYPE_THIS_PC = 0,
      REFETCH_TYPE_NEXT_PC = 1,
      REFETCH_TYPE_STORE_NEXT_PC = 2,
      REFETCH_TYPE_BRANCH_TARGET = 3,
      REFETCH_TYPE_NEXT_PC_TO_CSR_TARGET = 4,
      REFETCH_TYPE_THIS_PC_TO_CSR_TARGET = 5,
      REFETCH_TYPE_THIS_PC_SERIALIZED = 6
    };

    // RecoveryManager.sv:153 Replaying an instruction preserves its incoming ELP.
    LLMCPP_HELPER bool refetchToThis(uint8_t type) {
      return type == REFETCH_TYPE_THIS_PC || type == REFETCH_TYPE_THIS_PC_SERIALIZED ||
             type == REFETCH_TYPE_THIS_PC_TO_CSR_TARGET;
    }

    // RecoveryManager.sv:173 Convert a byte address to the configured PC format.
    LLMCPP_HELPER auto toPC(rsd_cfg::uint_for_t<rsd_cfg::ADDR_WIDTH> addr) {
      if constexpr (rsd_cfg::PC_WIDTH == rsd_cfg::ADDR_WIDTH) {
        return addr;
      } else {
        return (sv::bits(addr, rsd_cfg::ADDR_WIDTH - 1, 1) << (rsd_cfg::PC_WIDTH - 1)) |
               sv::bits(addr, 0, rsd_cfg::PC_WIDTH - 1);
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 16 outputs:
    //   csrUnit_excptCause csrUnit_excptCauseAddr csrUnit_excptCauseDataAddr csrUnit_excptELP csrUnit_triggerExcpt
    //   ctrl_cmStageFlushUpper idStage_recoverELP idStage_serializeNextInsn perfCounter_branchPredMiss
    //   perfCounter_memDepPredMiss perfCounter_storeLoadForwardingFail port_flushRangeHeadPtr port_flushRangeTailPtr
    //   port_phase port_recoveryFromRwStage port_toRecoveryPhase
    t.recovering = q.phase == PHASE_RECOVER_0;
    t.refetchFromCSR = q.refetchType == REFETCH_TYPE_NEXT_PC_TO_CSR_TARGET ||
                       q.refetchType == REFETCH_TYPE_THIS_PC_TO_CSR_TARGET;
    t.advancePC = q.refetchType == REFETCH_TYPE_NEXT_PC ||
                  q.refetchType == REFETCH_TYPE_STORE_NEXT_PC;

    out.csrUnit_excptCause = q.excptCause;
    out.csrUnit_excptCauseAddr = toPC(q.recoveredPC_FromCommitStage);
    out.csrUnit_excptCauseDataAddr = q.excptCauseDataAddr;
    out.csrUnit_excptELP = q.elp;
    out.csrUnit_triggerExcpt = t.recovering && t.refetchFromCSR;
    out.ctrl_cmStageFlushUpper = t.recovering;
    out.idStage_recoverELP = t.recovering;
    out.idStage_serializeNextInsn = t.recovering && q.refetchType == REFETCH_TYPE_THIS_PC_SERIALIZED;
    out.perfCounter_branchPredMiss = t.recovering && q.refetchType == REFETCH_TYPE_BRANCH_TARGET;
    out.perfCounter_memDepPredMiss = t.recovering && t.advancePC;
    out.perfCounter_storeLoadForwardingFail = t.recovering && q.refetchType == REFETCH_TYPE_THIS_PC;
    out.port_flushRangeHeadPtr = q.flushRangeHeadPtr;
    out.port_flushRangeTailPtr = q.flushRangeTailPtr;
    out.port_phase = q.phase;
    out.port_recoveryFromRwStage = q.recoveryFromRwStage;
    out.port_toRecoveryPhase = t.recovering;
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
    out.port_loadQueueRecoveryTailPtr = in.activeList_loadQueueRecoveryTailPtr;
    const auto storeTail = in.activeList_storeQueueRecoveryTailPtr +
                           (q.refetchType == REFETCH_TYPE_STORE_NEXT_PC);
    out.port_storeQueueRecoveryTailPtr = sv::bits(storeTail, 0, rsd_cfg::STORE_QUEUE_ENTRY_NUM_BIT_WIDTH);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 4 outputs:
    //   idStage_recoveredELP port_recoveredPC_FromRwCommit port_toCommitPhase port_unableToStartRecovery
    //   inputs that become readable at this phase (3):
    //     csrUnit_excptTargetAddr csrUnit_recoverELP_FromCSR port_renameLogicRecoveryRMT
    out.idStage_recoveredELP = t.refetchFromCSR ? in.csrUnit_recoverELP_FromCSR :
                              (refetchToThis(q.refetchType) ? q.elp : q.nextELP);

    out.port_recoveredPC_FromRwCommit = 0;
    if (t.recovering) {
      if (t.refetchFromCSR) {
        out.port_recoveredPC_FromRwCommit = toPC(in.csrUnit_excptTargetAddr);
      } else {
        const auto addr = q.exceptionDetectedInCommitStage ? q.recoveredPC_FromCommitStage :
                                                             q.recoveredPC_FromRwStage;
        const auto pc = toPC(addr) + (t.advancePC ? rsd_cfg::INSN_BYTE_WIDTH : 0);
        out.port_recoveredPC_FromRwCommit = sv::bits(pc, 0, rsd_cfg::PC_WIDTH);
      }
    }

    const bool recoveryBusy = in.port_renameLogicRecoveryRMT || in.port_issueQueueReturnIndex;
    t.toCommitPhase = q.phase == PHASE_RECOVER_1 && !recoveryBusy;
    out.port_toCommitPhase = t.toCommitPhase;
    out.port_unableToStartRecovery = q.phase != PHASE_COMMIT || recoveryBusy ||
                                    in.port_replayQueueFlushedOpExist ||
                                    in.port_wakeupPipelineRegFlushedOpExist;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      // Commit, replay-this-PC, no exception and no expected landing pad are zero.
      d = D{};
      return;
    }

    const bool fromCommit = in.port_exceptionDetectedInCommitStage;
    const bool fromRw = in.port_exceptionDetectedInRwStage;
    if (q.phase == PHASE_COMMIT && (fromCommit || fromRw)) {
      d.phase = PHASE_RECOVER_0;
    } else if (t.recovering) {
      d.phase = PHASE_RECOVER_1;
    } else if (t.toCommitPhase) {
      d.phase = PHASE_COMMIT;
    }

    // The request registers capture every cycle. Commit selects the redirect
    // payload, while the RW flag is broadcast independently.
    const auto refetchType = fromCommit ? in.port_refetchTypeFromCommitStage :
                                          in.port_refetchTypeFromRwStage;
    d.refetchType = refetchType;
    d.exceptionDetectedInCommitStage = fromCommit;
    d.recoveryFromRwStage = fromRw;
    d.recoveredPC_FromRwStage = in.port_recoveredPC_FromRwStage;
    d.recoveredPC_FromCommitStage = in.port_recoveredPC_FromCommitStage;
    d.excptCause = in.port_recoveryCauseFromCommitStage;
    d.excptCauseDataAddr = in.port_faultingDataAddr;
    d.elp = fromCommit ? in.port_elp_FromCommitStage : in.port_elp_FromRwStage;
    d.nextELP = fromCommit ? in.port_nextELP_FromCommitStage : in.port_nextELP_FromRwStage;

    const auto flushHead = in.activeList_exceptionOpPtr + !refetchToThis(refetchType);
    d.flushRangeHeadPtr = sv::bits(flushHead, 0, rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH);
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
