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
      // CommitStage.sv:266 -- lastCommittedPC is delayed without reset.
      uint32_t prevLastCommittedPC{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // Packed active-list entries and per-lane values used by DecideCommit.
      uint64_t alReadData[rsd_cfg::COMMIT_WIDTH]{};
      uint8_t execState[rsd_cfg::COMMIT_WIDTH]{};
      uint8_t activeListFFlagsData[rsd_cfg::COMMIT_WIDTH]{};
      uint8_t last{};
      uint8_t isBranch{};
      uint8_t isStore{};
      uint8_t commit{};
      bool toRecoveryPhase{};
      uint8_t recoveryOpIndex{};
      uint8_t refetchType{};
      uint8_t recoveryCause{};
      uint32_t lastCommittedPC{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // CommitStage.sv: phase 0 reads the active-list head, decides the commit/recovery
    // range, and drives all consumers; ph_next clocks the last committed PC.
    using AL = CommitStage_io::activeList_readData_t;

    // Fixed package encodings (SchedulerTypes.sv and PipelineTypes.sv).
    enum Encoding : uint8_t {
      EXEC_STATE_NOT_FINISHED = 0, EXEC_STATE_SUCCESS = 1,
      EXEC_STATE_REFETCH_THIS = 2, EXEC_STATE_REFETCH_NEXT = 3,
      EXEC_STATE_TRAP_ECALL = 4, EXEC_STATE_TRAP_EBREAK = 5,
      EXEC_STATE_TRAP_SRET = 6, EXEC_STATE_TRAP_MRET = 7,
      EXEC_STATE_FAULT_LOAD_MISALIGNED = 8, EXEC_STATE_FAULT_LOAD_VIOLATION = 9,
      EXEC_STATE_FAULT_STORE_MISALIGNED = 10, EXEC_STATE_FAULT_STORE_VIOLATION = 11,
      EXEC_STATE_FAULT_INSN_ILLEGAL = 12, EXEC_STATE_FAULT_INSN_VIOLATION = 13,
      EXEC_STATE_FAULT_INSN_MISALIGNED = 14,
      EXEC_STATE_STORE_LOAD_FORWARDING_MISS = 15,
      EXEC_STATE_REFETCH_THIS_SERIALIZED = 16, EXEC_STATE_FAULT_LPAD = 17,
      PHASE_COMMIT = 0,
      REFETCH_TYPE_THIS_PC = 0, REFETCH_TYPE_NEXT_PC = 1,
      REFETCH_TYPE_STORE_NEXT_PC = 2, REFETCH_TYPE_BRANCH_TARGET = 3,
      REFETCH_TYPE_NEXT_PC_TO_CSR_TARGET = 4,
      REFETCH_TYPE_THIS_PC_TO_CSR_TARGET = 5,
      REFETCH_TYPE_THIS_PC_SERIALIZED = 6
    };

    // CommitStage.sv:24 -- find the complete instruction range among finished ops.
    LLMCPP_HELPER uint8_t GetFinishedInsnRange(uint8_t finishedOpNum, uint8_t last) {
      uint8_t finishedInsnRange = 0;
      for (int i = rsd_cfg::COMMIT_WIDTH - 1; i >= 0; --i) {
        if (i < finishedOpNum && (last & (1u << i))) {
          finishedInsnRange = i + 1;
          break;
        }
      }
      return finishedInsnRange;
    }

    // CommitStage.sv:40 -- count the contiguous finished prefix of the active list.
    LLMCPP_HELPER uint8_t GetFinishedOpNum(uint8_t activeListCount, const Tmp& t) {
      uint8_t finishedOpNum = 0;
      for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
        if (i < activeListCount && t.execState[i] != EXEC_STATE_NOT_FINISHED)
          finishedOpNum = i + 1;
        else
          break;
      }
      return finishedOpNum;
    }

    // CommitStage.sv:55 -- locate the first and last op of each lane's instruction.
    LLMCPP_HELPER void GetInsnPtr(uint8_t headOfThisInsn[rsd_cfg::COMMIT_WIDTH],
                                  uint8_t tailOfThisInsn[rsd_cfg::COMMIT_WIDTH],
                                  uint8_t last) {
      for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
        headOfThisInsn[i] = 0;
        for (int j = i - 1; j >= 0; --j) {
          if (last & (1u << j)) {
            headOfThisInsn[i] = j + 1;
            break;
          }
        }
        tailOfThisInsn[i] = rsd_cfg::COMMIT_WIDTH - 1;
        for (int j = i; j < rsd_cfg::COMMIT_WIDTH; ++j) {
          if (last & (1u << j)) {
            tailOfThisInsn[i] = j;
            break;
          }
        }
      }
    }

    // CommitStage.sv:279 -- unpack the active-list view and its lane predicates.
    LLMCPP_HELPER void ReadActiveList(const In_0& in, Tmp& t) {
      t.alReadData[0] = in.activeList_readData_0;
      t.alReadData[1] = in.activeList_readData_1;
      t.execState[0] = in.activeList_headExecState_0;
      t.execState[1] = in.activeList_headExecState_1;
      t.activeListFFlagsData[0] = in.activeList_fflagsData_0;
      t.activeListFFlagsData[1] = in.activeList_fflagsData_1;
      for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
        if (AL::last(t.alReadData[i])) t.last |= 1u << i;
        if (AL::isBranch(t.alReadData[i])) t.isBranch |= 1u << i;
        if (AL::isStore(t.alReadData[i])) t.isStore |= 1u << i;
      }
    }

    // CommitStage.sv:80 -- select committed ops and the oldest recovery request.
    LLMCPP_HELPER void DecideCommit(const In_0& in, Tmp& t) {
      uint8_t headOfThisInsn[rsd_cfg::COMMIT_WIDTH]{};
      uint8_t tailOfThisInsn[rsd_cfg::COMMIT_WIDTH]{};
      uint8_t recoveryPoint[rsd_cfg::COMMIT_WIDTH]{};
      uint8_t opRefetchType[rsd_cfg::COMMIT_WIDTH]{};
      uint8_t recovery = 0;
      GetInsnPtr(headOfThisInsn, tailOfThisInsn, t.last);
      const uint8_t finishedOpNum = GetFinishedOpNum(in.activeList_validEntryNum, t);
      const uint8_t finishedInsnRange = GetFinishedInsnRange(finishedOpNum, t.last);

      for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
        const uint8_t state = t.execState[i];
        if (state == EXEC_STATE_REFETCH_NEXT) {
          recovery |= 1u << i;
          recoveryPoint[i] = tailOfThisInsn[i];
          opRefetchType[i] = (t.isBranch & (1u << i)) ? REFETCH_TYPE_BRANCH_TARGET :
                             (t.isStore & (1u << i)) ? REFETCH_TYPE_STORE_NEXT_PC :
                                                       REFETCH_TYPE_NEXT_PC;
        }
        else if (state == EXEC_STATE_REFETCH_THIS ||
                 state == EXEC_STATE_REFETCH_THIS_SERIALIZED ||
                 state == EXEC_STATE_STORE_LOAD_FORWARDING_MISS) {
          recovery |= 1u << i;
          recoveryPoint[i] = headOfThisInsn[i];
          opRefetchType[i] = state == EXEC_STATE_REFETCH_THIS_SERIALIZED ?
                             REFETCH_TYPE_THIS_PC_SERIALIZED : REFETCH_TYPE_THIS_PC;
        }
        else if (state == EXEC_STATE_TRAP_ECALL || state == EXEC_STATE_TRAP_EBREAK ||
                 state == EXEC_STATE_TRAP_SRET || state == EXEC_STATE_TRAP_MRET) {
          recovery |= 1u << i;
          recoveryPoint[i] = tailOfThisInsn[i];
          opRefetchType[i] = REFETCH_TYPE_NEXT_PC_TO_CSR_TARGET;
        }
        else if (state == EXEC_STATE_FAULT_LOAD_MISALIGNED ||
                 state == EXEC_STATE_FAULT_LOAD_VIOLATION ||
                 state == EXEC_STATE_FAULT_STORE_MISALIGNED ||
                 state == EXEC_STATE_FAULT_STORE_VIOLATION ||
                 state == EXEC_STATE_FAULT_INSN_ILLEGAL ||
                 state == EXEC_STATE_FAULT_INSN_VIOLATION ||
                 state == EXEC_STATE_FAULT_INSN_MISALIGNED ||
                 state == EXEC_STATE_FAULT_LPAD) {
          recovery |= 1u << i;
          recoveryPoint[i] = headOfThisInsn[i];
          opRefetchType[i] = REFETCH_TYPE_THIS_PC_TO_CSR_TARGET;
        }
        else {
          recoveryPoint[i] = 0;
          opRefetchType[i] = REFETCH_TYPE_THIS_PC;
        }
      }

      bool recoveryTrigger = false;
      uint8_t recoveryStart = rsd_cfg::COMMIT_WIDTH;
      t.recoveryOpIndex = 0;
      t.refetchType = REFETCH_TYPE_THIS_PC;
      t.recoveryCause = EXEC_STATE_SUCCESS;
      for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
        if (i < finishedInsnRange && (recovery & (1u << i)) &&
            recoveryPoint[i] < recoveryStart) {
          recoveryTrigger = true;
          t.recoveryOpIndex = i;
          recoveryStart = recoveryPoint[i];
          t.refetchType = opRefetchType[i];
          t.recoveryCause = t.execState[i];
        }
      }

      const bool startCommit = in.recovery_phase == PHASE_COMMIT;
      t.toRecoveryPhase = startCommit && recoveryTrigger && !in.recovery_unableToStartRecovery;
      for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
        bool commit = false;
        if (startCommit) {
          if (recoveryTrigger) {
            if (i < recoveryStart)
              commit = true;
            else if (i == recoveryStart) {
              const uint8_t state = t.execState[i];
              const bool restartHere = state == EXEC_STATE_REFETCH_THIS ||
                state == EXEC_STATE_REFETCH_THIS_SERIALIZED ||
                state == EXEC_STATE_STORE_LOAD_FORWARDING_MISS ||
                state == EXEC_STATE_FAULT_LOAD_MISALIGNED ||
                state == EXEC_STATE_FAULT_LOAD_VIOLATION ||
                state == EXEC_STATE_FAULT_STORE_MISALIGNED ||
                state == EXEC_STATE_FAULT_STORE_VIOLATION ||
                state == EXEC_STATE_FAULT_INSN_ILLEGAL ||
                state == EXEC_STATE_FAULT_INSN_VIOLATION ||
                state == EXEC_STATE_FAULT_INSN_MISALIGNED ||
                state == EXEC_STATE_FAULT_LPAD;
              commit = !restartHere && !in.recovery_unableToStartRecovery;
            }
          }
          else
            commit = i < finishedInsnRange;
        }
        if (commit) t.commit |= 1u << i;
      }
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
      // CommitStage.sv:279 -- active-list head view and commit/recovery decision.
      ReadActiveList(in, t);
      DecideCommit(in, t);

      // CommitStage.sv:310 -- released micro-ops and retired instructions are counted separately.
      uint8_t commitNum = 0;
      uint8_t retireNum = 0;
      uint8_t commitLoadNum = 0;
      uint8_t commitStoreNum = 0;
      uint8_t fflagsData = in.csrUnit_fflags;
      bool fflagsWE = false;
      bool fpStateDirty = false;
      t.lastCommittedPC = q.prevLastCommittedPC;
      out.renameLogic_retRMT_WriteReg = 0;
      out.renameLogic_retRMT_WriteReg_LogRegNum_0 = 0;
      out.renameLogic_retRMT_WriteReg_LogRegNum_1 = 0;
      out.renameLogic_retRMT_WriteReg_PhyRegNum_0 = 0;
      out.renameLogic_retRMT_WriteReg_PhyRegNum_1 = 0;

      for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
        if (!(t.commit & (1u << i))) continue;
        ++commitNum;
        if ((t.last & (1u << i)) && t.execState[i] != EXEC_STATE_TRAP_ECALL &&
            t.execState[i] != EXEC_STATE_TRAP_EBREAK)
          ++retireNum;
        if (AL::isLoad(t.alReadData[i]) || AL::isZaamo(t.alReadData[i]))
          ++commitLoadNum;
        if (AL::isStore(t.alReadData[i]) || AL::isZaamo(t.alReadData[i]))
          ++commitStoreNum;

        // CommitStage.sv:331 -- retirement RMT update, including zero when not committing.
        if (AL::writeReg(t.alReadData[i]))
          out.renameLogic_retRMT_WriteReg |= 1u << i;
        if (i == 0) {
          out.renameLogic_retRMT_WriteReg_LogRegNum_0 = AL::logDstRegNum(t.alReadData[i]);
          out.renameLogic_retRMT_WriteReg_PhyRegNum_0 = AL::phyDstRegNum(t.alReadData[i]);
        }
        else {
          out.renameLogic_retRMT_WriteReg_LogRegNum_1 = AL::logDstRegNum(t.alReadData[i]);
          out.renameLogic_retRMT_WriteReg_PhyRegNum_1 = AL::phyDstRegNum(t.alReadData[i]);
        }

        // CommitStage.sv:360 and :371 -- last committed PC and accrued FP state.
        t.lastCommittedPC = AL::pc(t.alReadData[i]);
        fflagsWE = true;
        fflagsData |= t.activeListFFlagsData[i];
        if (AL::writeReg(t.alReadData[i]) && AL::logDstRegNum_isFP(t.alReadData[i]))
          fpStateDirty = true;
      }

      out.renameLogic_commitNum = commitNum;
      out.csrUnit_retireNum = retireNum;
      out.loadStoreUnit_releaseLoadQueueEntryNum = commitLoadNum;
      out.loadStoreUnit_commitStoreNum = commitStoreNum;

      // CommitStage.sv:331 and :348 -- lane zero gates rename and queue release.
      out.renameLogic_commit = t.commit & 1u;
      out.loadStoreUnit_releaseLoadQueue = t.commit & 1u;
      out.loadStoreUnit_commitStore = t.commit & 1u;

      // CommitStage.sv:354 -- recovery information is combinational even outside commit phase.
      out.recovery_exceptionDetectedInCommitStage = t.toRecoveryPhase;
      out.recovery_refetchTypeFromCommitStage = t.refetchType;
      out.recovery_recoveryOpIndex = t.recoveryOpIndex;
      out.recovery_recoveryCauseFromCommitStage = t.recoveryCause;

      // CommitStage.sv:367 and :371 -- CSR retirement and floating-point updates.
      out.csrUnit_fflagsWE = fflagsWE;
      out.csrUnit_fflagsData = fflagsData;
      out.csrUnit_fpStateDirty = fpStateDirty || fflagsData != in.csrUnit_fflags;
      out.debug_lastCommittedPC = t.lastCommittedPC;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
      // CommitStage.sv:268 -- no reset; sample this cycle's combinational lastCommittedPC.
      if (t.lastCommittedPC != q.prevLastCommittedPC)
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
