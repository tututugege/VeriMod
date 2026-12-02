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
      using Index = rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH>;
      using Count = rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH + 1>;
      using EntryBits = rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM>;
      using Entry = rsd_cfg::uint_for_t<ActiveList_io::port_pushedTailData_t::W>;
      using FFlags = rsd_cfg::uint_for_t<ActiveList_io::port_fpFFlagsData_t::W>;

      Index headPtr{}, tailPtr{};
      Count count{}, recoveryEntryNum{};
      llmcpp::DArr<Entry, rsd_cfg::ACTIVE_LIST_ENTRY_NUM> activeList;
      EntryBits execState{};
      llmcpp::DArr<FFlags, rsd_cfg::ACTIVE_LIST_ENTRY_NUM> fflagsState;
      llmcpp::u128 recoveryReg{};
      bool recoveryValid{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::Index headPtrList[rsd_cfg::COMMIT_WIDTH];
      Q::Index pushedTailPtr[rsd_cfg::RENAME_WIDTH];
      unsigned pushNum;
      Q::EntryBits execWrite, execFinished;
      Q::Index fpWritePtr;
      llmcpp::u128 nextRecoveryReg;
      Q::Count nextRecoveryEntryNum;
      bool exceptionDetected, startRecoveryAtCommit, nextRecoveryValid;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ActiveList with BiTailMultiWidthQueuePointer and asynchronous distributed RAMs.
    // State exposes head status and saved recovery; phase 0 reads entries and the
    // flush range; phase 1 resolves rename addresses and writeback recovery.
    using WriteData = ActiveList_io::port_intWriteData_t;
    static constexpr unsigned EntryNum = rsd_cfg::ACTIVE_LIST_ENTRY_NUM;
    static constexpr int IndexWidth = rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH;
    static_assert(EntryNum <= 8 * sizeof(Q::EntryBits));

    enum ExecutionState {
      EXEC_STATE_NOT_FINISHED = 0, EXEC_STATE_SUCCESS = 1,
      EXEC_STATE_REFETCH_THIS = 2, EXEC_STATE_REFETCH_NEXT = 3,
      EXEC_STATE_REFETCH_THIS_SERIALIZED = 16
    };
    enum RefetchType {
      REFETCH_TYPE_THIS_PC = 0, REFETCH_TYPE_NEXT_PC = 1,
      REFETCH_TYPE_STORE_NEXT_PC = 2, REFETCH_TYPE_BRANCH_TARGET = 3,
      REFETCH_TYPE_THIS_PC_SERIALIZED = 6
    };

    // ActiveList.sv:37 Allocation addresses and BiTailMultiWidthQueuePointer.
    LLMCPP_HELPER Q::Index addPtr(unsigned ptr, unsigned amount) {
      const unsigned sum = ptr + amount;
      return sum >= EntryNum ? sum - EntryNum : sum;
    }

    LLMCPP_HELPER void pushedPointers(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
      const bool pushTail[] = {in.port_pushTail_0 != 0, in.port_pushTail_1 != 0};
      t.pushedTailPtr[0] = q.tailPtr;
      for (int lane = 1; lane < rsd_cfg::RENAME_WIDTH; ++lane) {
        t.pushNum += pushTail[lane - 1];
        t.pushedTailPtr[lane] = addPtr(q.tailPtr, t.pushNum);
      }
      t.pushNum += pushTail[rsd_cfg::RENAME_WIDTH - 1];
      out.port_pushedTailPtr_1 = t.pushedTailPtr[1];
      // This output truncates to the pointer width rather than rounding by SIZE.
      out.port_detectedFlushRangeTailPtr = sv::bits(q.tailPtr + t.pushNum, 0, IndexWidth);
    }

    LLMCPP_HELPER void activeListPointer(const In& in, const Q& q, const Tmp& t, D& d) {
      if (in.port_rst) {
        d.headPtr = d.tailPtr = d.count = 0;
        return;
      }
      if (in.port_popHeadNum)
        d.headPtr = addPtr(sv::bits(q.headPtr + in.port_popHeadNum, 0, IndexWidth), 0);
      if (t.pushNum) {
        d.tailPtr = addPtr(sv::bits(q.tailPtr + t.pushNum, 0, IndexWidth), 0);
      } else if (in.port_popTailNum) {
        unsigned tail = sv::bits(0u + q.tailPtr - in.port_popTailNum, 0, IndexWidth);
        if (tail >= EntryNum) tail += EntryNum;
        d.tailPtr = sv::bits(tail, 0, IndexWidth);
      }
      d.count = sv::bits(0u + q.count + t.pushNum -
                             (t.pushNum ? 0 : in.port_popTailNum) - in.port_popHeadNum,
                             0, IndexWidth + 1);
    }

    // ActiveList.sv:118 Consecutive entries map to separate RAM banks. Reads are
    // asynchronous; pushes write the packed entry even during reset.
    LLMCPP_HELPER Q::Entry readData(const In_0& in, const Q& q, const Tmp& t, unsigned lane) {
      const unsigned ptr = (rsd_cfg::RECOVERY_FROM_ACTIVE_LIST && in.port_popTailNum)
          ? addPtr(q.tailPtr, EntryNum - 1 - lane) : t.headPtrList[lane];
      return q.activeList[ptr];
    }

    LLMCPP_HELPER void pushEntries(const In& in, const Tmp& t, D& d) {
      if (in.port_pushTail_0) d.activeList.at(t.pushedTailPtr[0]) = in.port_pushedTailData_0;
      if (in.port_pushTail_1) d.activeList.at(t.pushedTailPtr[1]) = in.port_pushedTailData_1;
    }

    // ActiveList.sv:147 Dispatch enabled writebacks in RTL issue-lane order.
    LLMCPP_HELPER void executionResults(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
      t.nextRecoveryReg = q.recoveryReg;
      t.nextRecoveryValid = q.recoveryValid;
      unsigned oldestAge = q.recoveryValid ? ptrToAge(WriteData::ptr(q.recoveryReg), q.headPtr)
                                         : EntryNum + (1u << IndexWidth);
      RefetchType refetchType = REFETCH_TYPE_THIS_PC;
      if (in.port_intWrite_0) writeResult(in.port_intWriteData_0, q, t, oldestAge, refetchType);
      if (in.port_intWrite_1) writeResult(in.port_intWriteData_1, q, t, oldestAge, refetchType);
      if (in.port_complexWrite) writeResult(in.port_complexWriteData_0, q, t, oldestAge, refetchType);
      if (in.port_memWrite_0) writeResult(in.port_memWriteData_0, q, t, oldestAge, refetchType);
      if (in.port_memWrite_1) writeResult(in.port_memWriteData_1, q, t, oldestAge, refetchType);
      if (in.port_fpWrite) t.fpWritePtr = writeResult(in.port_fpWriteData_0, q, t, oldestAge, refetchType);

      const bool startInRw = t.exceptionDetected && !in.recovery_unableToStartRecovery;
      if (startInRw) WriteData::set_state(t.nextRecoveryReg, EXEC_STATE_SUCCESS);
      out.recovery_exceptionDetectedInRwStage = startInRw;
      out.recovery_refetchTypeFromRwStage = refetchType;
      out.port_exceptionOpPtr = WriteData::ptr(t.nextRecoveryReg);
      out.recovery_recoveredPC_FromRwStage = toAddrFromPC(WriteData::pc(t.nextRecoveryReg));
      out.recovery_elp_FromRwStage = WriteData::elp(t.nextRecoveryReg);
      out.recovery_nextELP_FromRwStage = WriteData::nextELP(t.nextRecoveryReg);
    }

    // ActiveList.sv:175 Recovery register and flush size.
    LLMCPP_HELPER unsigned ptrToAge(unsigned ptr, unsigned headPtr) {
      return ptr < headPtr ? ptr + EntryNum : ptr;
    }

    LLMCPP_HELPER rsd_cfg::uint_for_t<rsd_cfg::ADDR_WIDTH> toAddrFromPC(rsd_cfg::uint_for_t<rsd_cfg::PC_WIDTH> pc) {
      if constexpr (rsd_cfg::PC_TAG == 0) return pc;
      return (sv::bits(pc, rsd_cfg::PC_WIDTH - 1, 1) << (rsd_cfg::ADDR_WIDTH - 1)) |
             sv::bits(pc, 0, rsd_cfg::PC_WIDTH - 1);
    }

    LLMCPP_HELPER Q::Index writeResult(const llmcpp::u128& data, const Q& q, Tmp& t,
                                       unsigned& oldestAge, RefetchType& refetchType) {
      const auto ptr = WriteData::ptr(data);
      const auto state = WriteData::state(data);
      const auto bit = entryBit(ptr);
      t.execWrite |= bit;
      if (state == EXEC_STATE_NOT_FINISHED) t.execFinished &= ~bit;
      else t.execFinished |= bit;
      if (state == EXEC_STATE_NOT_FINISHED || state == EXEC_STATE_SUCCESS) return ptr;

      const unsigned writeAge = ptrToAge(ptr, q.headPtr);
      if (writeAge >= oldestAge) return ptr;
      oldestAge = writeAge;
      t.nextRecoveryReg = data;
      t.nextRecoveryValid = true;
      t.exceptionDetected = state == EXEC_STATE_REFETCH_NEXT || state == EXEC_STATE_REFETCH_THIS ||
                            state == EXEC_STATE_REFETCH_THIS_SERIALIZED;
      // Even a superseded winner can require keeping the recovery register.
      t.startRecoveryAtCommit |= !t.exceptionDetected;
      if (state == EXEC_STATE_REFETCH_NEXT) {
        refetchType = WriteData::isBranch(data) ? REFETCH_TYPE_BRANCH_TARGET :
                      WriteData::isStore(data) ? REFETCH_TYPE_STORE_NEXT_PC : REFETCH_TYPE_NEXT_PC;
      } else {
        refetchType = state == EXEC_STATE_REFETCH_THIS_SERIALIZED ? REFETCH_TYPE_THIS_PC_SERIALIZED
                                                               : REFETCH_TYPE_THIS_PC;
      }
      return ptr;
    }

    LLMCPP_HELPER void flushRange(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
      const unsigned head = in.recovery_flushRangeHeadPtr;
      const unsigned tail = in.recovery_flushRangeTailPtr;
      out.recovery_flushAllInsns = head == tail && q.count == EntryNum;
      t.nextRecoveryEntryNum = out.recovery_flushAllInsns ? EntryNum : ptrToAge(tail, head) - head;
    }

    LLMCPP_HELPER void saveRecovery(const In& in, const Tmp& t, D& d) {
      if (in.port_rst || (in.recovery_toRecoveryPhase && !t.exceptionDetected && !t.startRecoveryAtCommit)) {
        d.recoveryReg = 0;
        d.recoveryValid = false;
      } else {
        d.recoveryReg = t.nextRecoveryReg;
        d.recoveryValid = t.nextRecoveryValid;
      }
      if (in.port_rst) d.recoveryEntryNum = 0;
      else if (in.recovery_toRecoveryPhase) d.recoveryEntryNum = t.nextRecoveryEntryNum;
    }

    // ActiveList.sv:351 The RAM holds finished bits; the recovery register
    // supplies the full execution state for its selected entry.
    LLMCPP_HELPER Q::EntryBits entryBit(unsigned ptr) { return 1ull << ptr; }

    LLMCPP_HELPER unsigned headExecState(const Q& q, unsigned ptr) {
      if (q.recoveryValid && ptr == WriteData::ptr(q.recoveryReg))
        return WriteData::state(q.recoveryReg);
      return (q.execState & entryBit(ptr)) ? EXEC_STATE_SUCCESS : EXEC_STATE_NOT_FINISHED;
    }

    LLMCPP_HELPER void updateExecState(const In& in, const Q& q, const Tmp& t, D& d) {
      auto clear = t.execWrite;
      if (in.port_pushTail_0) clear |= entryBit(t.pushedTailPtr[0]);
      if (in.port_pushTail_1) clear |= entryBit(t.pushedTailPtr[1]);
      d.execState = (q.execState & ~clear) | t.execFinished;
    }

    // ActiveList.sv:422 Rename clears flags, FP writeback sets them.
    LLMCPP_HELPER void updateFFlags(const In& in, const Tmp& t, D& d) {
      if (in.port_pushTail_0) d.fflagsState.at(t.pushedTailPtr[0]) = 0;
      if (in.port_pushTail_1) d.fflagsState.at(t.pushedTailPtr[1]) = 0;
      if (in.port_fpWrite) d.fflagsState.at(t.fpWritePtr) = in.port_fpFFlagsData_0;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 15 outputs:
    //   ctrl_activeListEmpty port_allocatable port_fflagsData_0 port_fflagsData_1 port_headExecState_0
    //   port_headExecState_1 port_loadQueueRecoveryTailPtr port_pushedTailPtr_0 port_recoveryEntryNum
    //   port_storeQueueRecoveryTailPtr port_validEntryNum recovery_elp_FromCommitStage recovery_faultingDataAddr
    //   recovery_nextELP_FromCommitStage recovery_recoveredPC_FromCommitStage
    for (int lane = 0; lane < rsd_cfg::COMMIT_WIDTH; ++lane)
      t.headPtrList[lane] = addPtr(q.headPtr, lane);
    out.ctrl_activeListEmpty = q.count == 0;
    out.port_allocatable = q.count <= EntryNum - rsd_cfg::RENAME_WIDTH;
    out.port_validEntryNum = q.count;
    out.port_pushedTailPtr_0 = q.tailPtr;
    out.port_headExecState_0 = headExecState(q, t.headPtrList[0]);
    out.port_headExecState_1 = headExecState(q, t.headPtrList[1]);
    out.port_fflagsData_0 = q.fflagsState[t.headPtrList[0]];
    out.port_fflagsData_1 = q.fflagsState[t.headPtrList[1]];
    out.port_loadQueueRecoveryTailPtr = WriteData::loadQueuePtr(q.recoveryReg);
    out.port_storeQueueRecoveryTailPtr = WriteData::storeQueuePtr(q.recoveryReg);
    out.port_recoveryEntryNum = q.recoveryEntryNum;
    out.recovery_recoveredPC_FromCommitStage = toAddrFromPC(WriteData::pc(q.recoveryReg));
    out.recovery_faultingDataAddr = WriteData::dataAddr(q.recoveryReg);
    out.recovery_elp_FromCommitStage = WriteData::elp(q.recoveryReg);
    out.recovery_nextELP_FromCommitStage = WriteData::nextELP(q.recoveryReg);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 3 outputs:
    //   port_readData_0 port_readData_1 recovery_flushAllInsns
    //   inputs that become readable at this phase (5):
    //     port_popTailNum port_rst recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    out.port_readData_0 = readData(in, q, t, 0);
    out.port_readData_1 = readData(in, q, t, 1);
    flushRange(in, q, t, out);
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
    pushedPointers(in, q, t, out);
    executionResults(in, q, t, out);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    activeListPointer(in, q, t, d);
    pushEntries(in, t, d);
    saveRecovery(in, t, d);
    if (!in.port_rst) {
      updateExecState(in, q, t, d);
      updateFFlags(in, t, d);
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
