// ActiveList model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module ActiveList, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/ActiveList_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/ActiveList_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/ActiveList_io.h"
struct ActiveList {
  using In = ActiveList_In; using Out = ActiveList_Out; using Care = ActiveList_Care; using Out_S = ActiveList_Out_S;
  using In_0 = ActiveList_In_0; using Out_0 = ActiveList_Out_0;
  using In_1 = ActiveList_In_1; using Out_1 = ActiveList_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// BiTailMultiWidthQueuePointer state (Queue.sv).
      uint8_t regHead{};
      uint8_t regTail{};
      uint8_t regCount{};

      // Distributed RAM contents; packed entries are kept exactly as stored.
      llmcpp::DArr<uint64_t, rsd_cfg::ACTIVE_LIST_ENTRY_NUM> activeList{};
      llmcpp::DArr<uint8_t, rsd_cfg::ACTIVE_LIST_ENTRY_NUM> execState{};
      llmcpp::DArr<uint8_t, rsd_cfg::ACTIVE_LIST_ENTRY_NUM> fflagsState{};

      struct RecoveryRegPath {
        uint32_t pc{};
        uint32_t faultingDataAddr{};
        uint8_t ptr{};
        uint8_t loadQueuePtr{};
        uint8_t storeQueuePtr{};
        uint8_t valid{};
        uint8_t state{};
        uint8_t elp{};
        uint8_t nextELP{};
      };
      RecoveryRegPath recoveryReg{};
      uint8_t recoveryEntryNum{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
uint8_t headPtrList[rsd_cfg::COMMIT_WIDTH]{};
      uint8_t pushedTailPtr[rsd_cfg::RENAME_WIDTH]{};
      uint8_t pushNum{};
      uint8_t nextRecoveryEntryNum{};
      bool we[rsd_cfg::ISSUE_WIDTH]{};
      llmcpp::u128 writeData[rsd_cfg::ISSUE_WIDTH]{};
      Q::RecoveryRegPath nextRecoveryReg{};
      bool exceptionDetected{};
      bool startRecoveryAtCommit{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// ActiveList.sv with BiTailMultiWidthQueuePointer and the distributed RAMs.
    // ph_state reads registered pointers/RAMs, ph_0 selects commit/recovery reads,
    // ph_1 resolves the oldest execution exception, and ph_next clocks all state.

    // Queue.sv / ActiveList.sv:64 -- index arithmetic for the circular list.
    LLMCPP_HELPER uint8_t activeListIndex(int value) {
      if (value < 0) value += rsd_cfg::ACTIVE_LIST_ENTRY_NUM;
      if (value >= rsd_cfg::ACTIVE_LIST_ENTRY_NUM) value -= rsd_cfg::ACTIVE_LIST_ENTRY_NUM;
      return value;
    }

    // SchedulerTypes.sv:138 ActiveListPtrToAge (the head itself is age zero's base).
    LLMCPP_HELPER uint8_t ActiveListPtrToAge(uint8_t ptr, uint8_t head) {
      return ptr < head ? ptr + rsd_cfg::ACTIVE_LIST_ENTRY_NUM : ptr;
    }

    // ActiveList.sv:151 -- execution result write lane numbering.
    LLMCPP_HELPER void executionResultWrite(const In_1& in, Tmp& t) {
      t.we[0] = in.port_intWrite_0;
      t.we[1] = in.port_intWrite_1;
      t.writeData[0] = in.port_intWriteData_0;
      t.writeData[1] = in.port_intWriteData_1;
      t.we[rsd_cfg::INT_ISSUE_WIDTH] = in.port_complexWrite;
      t.writeData[rsd_cfg::INT_ISSUE_WIDTH] = in.port_complexWriteData_0;
      t.we[rsd_cfg::INT_ISSUE_WIDTH + rsd_cfg::COMPLEX_ISSUE_WIDTH] = in.port_memWrite_0;
      t.we[rsd_cfg::INT_ISSUE_WIDTH + rsd_cfg::COMPLEX_ISSUE_WIDTH + 1] = in.port_memWrite_1;
      t.writeData[rsd_cfg::INT_ISSUE_WIDTH + rsd_cfg::COMPLEX_ISSUE_WIDTH] = in.port_memWriteData_0;
      t.writeData[rsd_cfg::INT_ISSUE_WIDTH + rsd_cfg::COMPLEX_ISSUE_WIDTH + 1] = in.port_memWriteData_1;
      t.we[rsd_cfg::INT_ISSUE_WIDTH + rsd_cfg::COMPLEX_ISSUE_WIDTH + rsd_cfg::MEM_ISSUE_WIDTH] = in.port_fpWrite;
      t.writeData[rsd_cfg::INT_ISSUE_WIDTH + rsd_cfg::COMPLEX_ISSUE_WIDTH + rsd_cfg::MEM_ISSUE_WIDTH] = in.port_fpWriteData_0;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 15 outputs:
    //   ctrl_activeListEmpty port_allocatable port_fflagsData_0 port_fflagsData_1 port_headExecState_0
    //   port_headExecState_1 port_loadQueueRecoveryTailPtr port_pushedTailPtr_0 port_recoveryEntryNum
    //   port_storeQueueRecoveryTailPtr port_validEntryNum recovery_elp_FromCommitStage recovery_faultingDataAddr
    //   recovery_nextELP_FromCommitStage recovery_recoveredPC_FromCommitStage
// ActiveList.sv:64 -- registered queue pointers and current head entries.
      for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i)
        t.headPtrList[i] = activeListIndex(q.regHead + i);
      t.pushedTailPtr[0] = q.regTail;

      out.port_allocatable = q.regCount <= rsd_cfg::ACTIVE_LIST_ENTRY_NUM - rsd_cfg::RENAME_WIDTH;
      out.port_validEntryNum = q.regCount;
      out.ctrl_activeListEmpty = q.regCount == 0;
      out.port_pushedTailPtr_0 = t.pushedTailPtr[0];

      // ActiveList.sv:228 -- commit-stage view of the recovery register.
      out.recovery_recoveredPC_FromCommitStage = q.recoveryReg.pc;
      out.recovery_faultingDataAddr = q.recoveryReg.faultingDataAddr;
      out.recovery_elp_FromCommitStage = q.recoveryReg.elp;
      out.recovery_nextELP_FromCommitStage = q.recoveryReg.nextELP;
      out.port_loadQueueRecoveryTailPtr = q.recoveryReg.loadQueuePtr;
      out.port_storeQueueRecoveryTailPtr = q.recoveryReg.storeQueuePtr;
      out.port_recoveryEntryNum = q.recoveryEntryNum;

      // ActiveList.sv:377 and :446 -- asynchronous head reads of both state RAMs.
      uint8_t headExecState[rsd_cfg::COMMIT_WIDTH]{};
      for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
        if (q.recoveryReg.valid && t.headPtrList[i] == q.recoveryReg.ptr)
          headExecState[i] = q.recoveryReg.state;
        else
          headExecState[i] = q.execState[t.headPtrList[i]] ? 1 : 0;
      }
      out.port_headExecState_0 = headExecState[0];
      out.port_headExecState_1 = headExecState[1];
      out.port_fflagsData_0 = q.fflagsState[t.headPtrList[0]];
      out.port_fflagsData_1 = q.fflagsState[t.headPtrList[1]];
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 3 outputs:
    //   port_readData_0 port_readData_1 recovery_flushAllInsns
    //   inputs that become readable at this phase (5):
    //     port_popTailNum port_rst recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
// ActiveList.sv:64 -- recovery reads walk backwards from the current tail.
      uint8_t readPtrList[rsd_cfg::COMMIT_WIDTH]{};
      for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
        readPtrList[i] = (rsd_cfg::RECOVERY_FROM_ACTIVE_LIST && in.port_popTailNum > 0)
          ? activeListIndex(q.regTail - 1 - i) : t.headPtrList[i];
      }
      out.port_readData_0 = q.activeList[readPtrList[0]];
      out.port_readData_1 = q.activeList[readPtrList[1]];

      // ActiveList.sv:309 -- number of entries in the requested flush range.
      const bool flushAll = in.recovery_flushRangeHeadPtr == in.recovery_flushRangeTailPtr &&
                            q.regCount == rsd_cfg::ACTIVE_LIST_ENTRY_NUM;
      out.recovery_flushAllInsns = flushAll;
      if (flushAll)
        t.nextRecoveryEntryNum = rsd_cfg::ACTIVE_LIST_ENTRY_NUM;
      else if (in.recovery_flushRangeTailPtr >= in.recovery_flushRangeHeadPtr)
        t.nextRecoveryEntryNum = in.recovery_flushRangeTailPtr - in.recovery_flushRangeHeadPtr;
      else
        t.nextRecoveryEntryNum = rsd_cfg::ACTIVE_LIST_ENTRY_NUM + in.recovery_flushRangeTailPtr - in.recovery_flushRangeHeadPtr;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 8 outputs:
    //   port_detectedFlushRangeTailPtr port_exceptionOpPtr port_pushedTailPtr_1 recovery_elp_FromRwStage
    //   recovery_exceptionDetectedInRwStage recovery_nextELP_FromRwStage recovery_recoveredPC_FromRwStage
    //   recovery_refetchTypeFromRwStage
    //   inputs that become readable at this phase (19):
    //     port_complexWrite port_complexWriteData_0 port_fpFFlagsData_0 port_fpWrite port_fpWriteData_0
    //     port_intWriteData_0 port_intWriteData_1 port_intWrite_0 port_intWrite_1 port_memWriteData_0
    //     port_memWriteData_1 port_memWrite_0 port_memWrite_1 port_popHeadNum port_pushTail_0 port_pushTail_1
    //     port_pushedTailData_0 recovery_toCommitPhase recovery_unableToStartRecovery
executionResultWrite(in, t);

      // ActiveList.sv:64 -- allocation pointers are based on the current tail.
      t.pushNum = in.port_pushTail_0 + in.port_pushTail_1;
      t.pushedTailPtr[1] = activeListIndex(q.regTail + in.port_pushTail_0);
      out.port_pushedTailPtr_1 = t.pushedTailPtr[1];
      out.port_detectedFlushRangeTailPtr = activeListIndex(q.regTail + t.pushNum);

      // ActiveList.sv:228 -- select the oldest exceptional execution result.
      using WD = ActiveList_io::port_intWriteData_t;
      t.nextRecoveryReg = q.recoveryReg;
      const uint8_t recoveryAge = ActiveListPtrToAge(q.recoveryReg.ptr, q.regHead);
      uint8_t writeAge[rsd_cfg::ISSUE_WIDTH]{};
      bool writeRecovery[rsd_cfg::ISSUE_WIDTH]{};
      bool writeOldest[rsd_cfg::ISSUE_WIDTH]{};
      for (int i = 0; i < rsd_cfg::ISSUE_WIDTH; ++i) {
        writeAge[i] = ActiveListPtrToAge(WD::ptr(t.writeData[i]), q.regHead);
        const uint8_t state = WD::state(t.writeData[i]);
        writeRecovery[i] = t.we[i] && state != 0 && state != 1;
      }
      for (int i = 0; i < rsd_cfg::ISSUE_WIDTH; ++i) {
        writeOldest[i] = writeRecovery[i] &&
          (!q.recoveryReg.valid || writeAge[i] < recoveryAge);
        for (int j = 0; j < i; ++j)
          writeOldest[i] = writeOldest[i] && (!writeRecovery[j] || writeAge[i] < writeAge[j]);
      }

      t.exceptionDetected = false;
      t.startRecoveryAtCommit = false;
      uint8_t refetchType = 0;
      for (int i = 0; i < rsd_cfg::ISSUE_WIDTH; ++i) {
        if (writeOldest[i]) {
          const uint8_t state = WD::state(t.writeData[i]);
          t.nextRecoveryReg.valid = true;
          t.nextRecoveryReg.ptr = WD::ptr(t.writeData[i]);
          t.nextRecoveryReg.loadQueuePtr = WD::loadQueuePtr(t.writeData[i]);
          t.nextRecoveryReg.storeQueuePtr = WD::storeQueuePtr(t.writeData[i]);
          t.nextRecoveryReg.pc = WD::pc(t.writeData[i]);
          t.nextRecoveryReg.faultingDataAddr = WD::dataAddr(t.writeData[i]);
          t.nextRecoveryReg.state = state;
          t.nextRecoveryReg.elp = WD::elp(t.writeData[i]);
          t.nextRecoveryReg.nextELP = WD::nextELP(t.writeData[i]);

          t.exceptionDetected = state == 2 || state == 3 || state == 16;
          if (!t.exceptionDetected) t.startRecoveryAtCommit = true;
          if (state == 3) {
            refetchType = WD::isBranch(t.writeData[i]) ? 3 :
                          (WD::isStore(t.writeData[i]) ? 2 : 1);
          } else if (state == 16) {
            refetchType = 6;
          } else {
            refetchType = 0;
          }
        }
        if (t.exceptionDetected && !in.recovery_unableToStartRecovery)
          t.nextRecoveryReg.state = 1;
      }

      out.port_exceptionOpPtr = t.nextRecoveryReg.ptr;
      out.recovery_recoveredPC_FromRwStage = t.nextRecoveryReg.pc;
      out.recovery_elp_FromRwStage = t.nextRecoveryReg.elp;
      out.recovery_nextELP_FromRwStage = t.nextRecoveryReg.nextELP;
      out.recovery_exceptionDetectedInRwStage = t.exceptionDetected && !in.recovery_unableToStartRecovery;
      out.recovery_refetchTypeFromRwStage = refetchType;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
using WD = ActiveList_io::port_intWriteData_t;

      // Queue.sv: BiTailMultiWidthQueuePointer sequential update.
      if (in.port_rst) {
        d.regHead = 0;
        d.regTail = 0;
        d.regCount = 0;
      } else {
        const bool pushTail = t.pushNum > 0;
        const bool popTail = in.port_popTailNum > 0;
        const bool popHead = in.port_popHeadNum > 0;
        uint8_t nextTail = q.regTail;
        if (pushTail) nextTail = activeListIndex(q.regTail + t.pushNum);
        else if (popTail) nextTail = activeListIndex(q.regTail - in.port_popTailNum);
        const uint8_t nextHead = popHead ? activeListIndex(q.regHead + in.port_popHeadNum) : q.regHead;
        int nextCount = q.regCount;
        if (pushTail) nextCount += t.pushNum;
        else if (popTail) nextCount -= in.port_popTailNum;
        if (popHead) nextCount -= in.port_popHeadNum;
        if (nextTail != q.regTail) d.regTail = nextTail;
        if (nextHead != q.regHead) d.regHead = nextHead;
        if (nextCount != q.regCount) d.regCount = nextCount;
      }

      // ActiveList.sv:125 -- the entry RAM has no reset gate on its write ports.
      if (in.port_pushTail_0) d.activeList.at(t.pushedTailPtr[0]) = in.port_pushedTailData_0;
      if (in.port_pushTail_1) d.activeList.at(t.pushedTailPtr[1]) = in.port_pushedTailData_1;

      // ActiveList.sv:204 and :219 -- recovery state and its delayed entry count.
      if (in.port_rst || (in.recovery_toRecoveryPhase && !t.exceptionDetected && !t.startRecoveryAtCommit))
        d.recoveryReg = {};
      else
        d.recoveryReg = t.nextRecoveryReg;
      if (in.port_rst) d.recoveryEntryNum = 0;
      else if (in.recovery_toRecoveryPhase) d.recoveryEntryNum = t.nextRecoveryEntryNum;

      if (!in.port_rst) {
        // ActiveList.sv:377 -- allocation clears completion; writeback sets it.
        if (in.port_pushTail_0) d.execState.at(t.pushedTailPtr[0]) = 0;
        if (in.port_pushTail_1) d.execState.at(t.pushedTailPtr[1]) = 0;
        for (int i = 0; i < rsd_cfg::ISSUE_WIDTH; ++i) {
          if (t.we[i])
            d.execState.at(WD::ptr(t.writeData[i])) = WD::state(t.writeData[i]) != 0;
        }

        // ActiveList.sv:446 -- FFLAGS use the same allocation and FP write pointers.
        if (in.port_pushTail_0) d.fflagsState.at(t.pushedTailPtr[0]) = 0;
        if (in.port_pushTail_1) d.fflagsState.at(t.pushedTailPtr[1]) = 0;
        const int fpLane = rsd_cfg::INT_ISSUE_WIDTH + rsd_cfg::COMPLEX_ISSUE_WIDTH + rsd_cfg::MEM_ISSUE_WIDTH;
        if (t.we[fpLane])
          d.fflagsState.at(WD::ptr(t.writeData[fpLane])) = in.port_fpFFlagsData_0;
      }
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
static_assert(std::is_same_v<ActiveList::In, ActiveList_In> && std::is_same_v<ActiveList::Out, ActiveList_Out> && ActiveList::kFrameV3, "ActiveList: the generated frame was changed");
