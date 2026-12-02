// IssueQueue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module IssueQueue, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/IssueQueue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/IssueQueue_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/IssueQueue_io.h"
struct IssueQueue {
  using In = IssueQueue_In; using Out = IssueQueue_Out; using Care = IssueQueue_Care; using Out_S = IssueQueue_Out_S;
  using In_0 = IssueQueue_In_0; using Out_0 = IssueQueue_Out_0;
  using In_1 = IssueQueue_In_1; using Out_1 = IssueQueue_Out_1;
  using In_2 = IssueQueue_In_2; using Out_2 = IssueQueue_Out_2;
  using In_3 = IssueQueue_In_3; using Out_3 = IssueQueue_Out_3;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      // MultiWidthFreeList and its MultiWidthQueuePointer.
      using IndexPath = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM_BIT_WIDTH>;
      using Value = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM_BIT_WIDTH>;
      using CountPath = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM_BIT_WIDTH + 1>;
      using FlushMask = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM>;
      using ReleaseMask = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_WIDTH + rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_WIDTH>;
      static constexpr int FREE_LIST_PUSH_WIDTH =
          rsd_cfg::ISSUE_WIDTH + rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_WIDTH;
      static constexpr int FREE_LIST_RESET_GROUP_NUM =
          (rsd_cfg::ISSUE_QUEUE_ENTRY_NUM + FREE_LIST_PUSH_WIDTH - 1) /
          FREE_LIST_PUSH_WIDTH;
      using ResetGroupMask = rsd_cfg::uint_for_t<FREE_LIST_RESET_GROUP_NUM>;
      llmcpp::DArr<Value, rsd_cfg::ISSUE_QUEUE_ENTRY_NUM> freeList{};
      // Model-only valid bits: identity-initialized groups need no rewrite.
      ResetGroupMask freeListResetGroups{};
      IndexPath headPtr{}, tailPtr{}, rstIndex{};
      CountPath freeListCount{};
      uint8_t freeListReset{}, freeListResetCycleCount{};

      // The payload RAMs and saved AL pointers share their dispatch write
      // lanes.  One entry array avoids five independent dirty-map walks;
      // each packed payload still retains its contents through reset.
      struct __attribute__((packed)) PayloadEntry {
        llmcpp::BV<IssueQueue_io::port_intWriteData_t::W> intPayloadRAM{};
        llmcpp::BV<IssueQueue_io::port_memWriteData_t::W> memPayloadRAM{};
        llmcpp::u128 complexPayloadRAM{};
        llmcpp::u128 fpPayloadRAM{};
        uint8_t alPtrReg{};
      };
      llmcpp::DArr<PayloadEntry, rsd_cfg::ISSUE_QUEUE_ENTRY_NUM> payloadRAM{};

      // Selective-flush state. Debug OpIds have no port in this configuration.
      FlushMask prevFlushAtRecovery{};
      uint8_t issueQueueReturnIndex{}, issueQueueReturnIndexCycleCount{};
      IndexPath returnIndexOffset{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::FlushMask flush{};
      Q::ReleaseMask releaseEntry{};
      uint8_t pushCount{}, popCount{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Scheduler/IssueQueue.sv plus Primitives/{FreeList,Queue,RAM}.sv.
    // ph_state reports allocator/recovery state; ph_0 reads payload RAMs;
    // ph_1 detects flushes; ph_2 reads and serializes the free list; ph_3
    // reads saved ActiveList pointers; ph_next performs all clocked updates.

    // RenameLogic/ActiveListIndexTypes.sv:20 SelectiveFlushDetector.
    LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                               uint8_t tailPtr, bool flushAll,
                                               uint8_t opPtr) {
      if (!detectRange) return false;
      if (flushAll) return true;
      if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
      return opPtr >= headPtr || opPtr < tailPtr;
    }

    // Primitives/FreeList.sv:160 push lanes share one serialized tail offset.
    LLMCPP_HELPER void PushFreeList(const Q& q, D& d, Q::ReleaseMask releaseEntry,
                                    unsigned lane, Q::Value pushedData,
                                    unsigned& pushOffset) {
      if ((releaseEntry & (Q::ReleaseMask{1} << lane)) == 0) return;
      unsigned wa = q.tailPtr + pushOffset;
      if (wa >= rsd_cfg::ISSUE_QUEUE_ENTRY_NUM)
        wa -= rsd_cfg::ISSUE_QUEUE_ENTRY_NUM;
      d.freeList.at(wa) = pushedData;
      ++pushOffset;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   port_allocatable recovery_issueQueueReturnIndex
    // IssueQueue.sv:70 and 273 are functions of registered state only.
    out.port_allocatable = !q.freeListReset && q.freeListCount >= rsd_cfg::RENAME_WIDTH;
    out.recovery_issueQueueReturnIndex = q.issueQueueReturnIndex || q.freeListReset;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 6 outputs:
    //   port_complexIssuedData_0 port_fpIssuedData_0 port_intIssuedData_0 port_intIssuedData_1 port_memIssuedData_0
    //   port_memIssuedData_1
    //   inputs that become readable at this phase (39):
    //     port_allocated_0 port_allocated_1 port_complexIssuePtr port_complexWriteData_0 port_complexWriteData_1
    //     port_fpIssuePtr port_fpWriteData_0 port_fpWriteData_1 port_intIssuePtr_0 port_intIssuePtr_1
    //     port_intWriteData_0 port_intWriteData_1 port_memIssuePtr_0 port_memIssuePtr_1 port_memWriteData_0
    //     port_memWriteData_1 port_rst port_rstStart port_writeAL_Ptr_0 port_writeAL_Ptr_1 port_writePtr_0
    //     port_writePtr_1 port_write_0 port_write_1 recovery_flushRangeHeadPtr recovery_flushRangeTailPtr
    //     recovery_notIssued recovery_recoveryFromRwStage recovery_toRecoveryPhase wakeupSelect_releaseEntry_2
    //     wakeupSelect_releaseEntry_3 wakeupSelect_releaseEntry_4 wakeupSelect_releaseEntry_5
    //     wakeupSelect_releasePtr_0 wakeupSelect_releasePtr_1 wakeupSelect_releasePtr_2 wakeupSelect_releasePtr_3
    //     wakeupSelect_releasePtr_4 wakeupSelect_releasePtr_5
    // IssueQueue.sv:192 distributed payload RAMs have asynchronous reads.
    out.port_intIssuedData_0 = q.payloadRAM[in.port_intIssuePtr_0].intPayloadRAM;
    out.port_intIssuedData_1 = q.payloadRAM[in.port_intIssuePtr_1].intPayloadRAM;
    out.port_complexIssuedData_0 = q.payloadRAM[in.port_complexIssuePtr].complexPayloadRAM;
    out.port_memIssuedData_0 = q.payloadRAM[in.port_memIssuePtr_0].memPayloadRAM;
    out.port_memIssuedData_1 = q.payloadRAM[in.port_memIssuePtr_1].memPayloadRAM;
    out.port_fpIssuedData_0 = q.payloadRAM[in.port_fpIssuePtr].fpPayloadRAM;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   recovery_flushIQ_Entry
    //   inputs that become readable at this phase (3):
    //     port_complexIssue port_fpIssue recovery_flushAllInsns
    // IssueQueue.sv:249 flush resident entries, then override dispatched ones.
    Q::FlushMask flush = 0;
    if (in.recovery_toRecoveryPhase) {
      for (unsigned pending = in.recovery_notIssued; pending; pending &= pending - 1) {
        const unsigned i = __builtin_ctz(pending);
        if (SelectiveFlushDetector(true, in.recovery_flushRangeHeadPtr,
                                   in.recovery_flushRangeTailPtr,
                                   in.recovery_flushAllInsns, q.payloadRAM[i].alPtrReg))
          flush |= Q::FlushMask{1} << i;
      }
      const Q::FlushMask dispatchedBit0 = Q::FlushMask{1} << in.port_writePtr_0;
      if (in.port_allocated_0) {
        if (SelectiveFlushDetector(in.recovery_toRecoveryPhase,
                                   in.recovery_flushRangeHeadPtr,
                                   in.recovery_flushRangeTailPtr,
                                   in.recovery_flushAllInsns, in.port_writeAL_Ptr_0))
          flush |= dispatchedBit0;
        else
          flush &= ~dispatchedBit0;
      }
      const Q::FlushMask dispatchedBit1 = Q::FlushMask{1} << in.port_writePtr_1;
      if (in.port_allocated_1) {
        if (SelectiveFlushDetector(in.recovery_toRecoveryPhase,
                                   in.recovery_flushRangeHeadPtr,
                                   in.recovery_flushRangeTailPtr,
                                   in.recovery_flushAllInsns, in.port_writeAL_Ptr_1))
          flush |= dispatchedBit1;
        else
          flush &= ~dispatchedBit1;
      }
    }
    t.flush = flush;
    out.recovery_flushIQ_Entry = flush;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 2 outputs:
    //   port_allocatedPtr_0 port_allocatedPtr_1
    //   inputs that become readable at this phase (8):
    //     port_allocate_0 port_allocate_1 port_intIssue_0 port_intIssue_1 port_memIssue_0 port_memIssue_1
    //     wakeupSelect_releaseEntry_0 wakeupSelect_releaseEntry_1
    // FreeList.sv:176 poppedData is serialized by preceding pop enables.
    out.port_allocatedPtr_0 = q.freeList[q.headPtr];
    unsigned ra1 = q.headPtr + (in.port_allocate_0 ? 1 : 0);
    if (ra1 >= rsd_cfg::ISSUE_QUEUE_ENTRY_NUM) ra1 -= rsd_cfg::ISSUE_QUEUE_ENTRY_NUM;
    out.port_allocatedPtr_1 = q.freeList[ra1];
    t.popCount = in.port_allocate_0 + in.port_allocate_1;

    // IssueQueue.sv:72 six issue releases precede two recovery return lanes.
    t.releaseEntry = 0;
    if (in.wakeupSelect_releaseEntry_0) t.releaseEntry |= Q::ReleaseMask{1} << 0;
    if (in.wakeupSelect_releaseEntry_1) t.releaseEntry |= Q::ReleaseMask{1} << 1;
    if (in.wakeupSelect_releaseEntry_2) t.releaseEntry |= Q::ReleaseMask{1} << 2;
    if (in.wakeupSelect_releaseEntry_3) t.releaseEntry |= Q::ReleaseMask{1} << 3;
    if (in.wakeupSelect_releaseEntry_4) t.releaseEntry |= Q::ReleaseMask{1} << 4;
    if (in.wakeupSelect_releaseEntry_5) t.releaseEntry |= Q::ReleaseMask{1} << 5;
    if (q.issueQueueReturnIndex) {
      for (unsigned i = 0; i < rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_WIDTH; ++i) {
        const unsigned entry = q.returnIndexOffset + i;
        if ((q.prevFlushAtRecovery & (Q::FlushMask{1} << entry)) != 0)
          t.releaseEntry |= Q::ReleaseMask{1} << (rsd_cfg::ISSUE_WIDTH + i);
      }
    }
    t.pushCount = __builtin_popcount(t.releaseEntry);
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_3(const In_3& in, const Q& q, Tmp& t, Out_3& out) {
    // >>> YOUR PHASE 3 OUTPUTS: write exactly these 6 outputs:
    //   recovery_selectedActiveListPtr_0 recovery_selectedActiveListPtr_1 recovery_selectedActiveListPtr_2
    //   recovery_selectedActiveListPtr_3 recovery_selectedActiveListPtr_4 recovery_selectedActiveListPtr_5
    //   inputs that become readable at this phase (12):
    //     recovery_selectedPtr_0 recovery_selectedPtr_1 recovery_selectedPtr_2 recovery_selectedPtr_3
    //     recovery_selectedPtr_4 recovery_selectedPtr_5 recovery_selected_0 recovery_selected_1 recovery_selected_2
    //     recovery_selected_3 recovery_selected_4 recovery_selected_5
    // IssueQueue.sv:235 selected ActiveList pointers are asynchronous reads.
    out.recovery_selectedActiveListPtr_0 = q.payloadRAM[in.recovery_selectedPtr_0].alPtrReg;
    out.recovery_selectedActiveListPtr_1 = q.payloadRAM[in.recovery_selectedPtr_1].alPtrReg;
    out.recovery_selectedActiveListPtr_2 = q.payloadRAM[in.recovery_selectedPtr_2].alPtrReg;
    out.recovery_selectedActiveListPtr_3 = q.payloadRAM[in.recovery_selectedPtr_3].alPtrReg;
    out.recovery_selectedActiveListPtr_4 = q.payloadRAM[in.recovery_selectedPtr_4].alPtrReg;
    out.recovery_selectedActiveListPtr_5 = q.payloadRAM[in.recovery_selectedPtr_5].alPtrReg;
    // <<< END OF YOUR PHASE 3 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // FreeList.sv:145 rstIndex runs independently of the list reset input.
    if (in.port_rstStart)
      d.rstIndex = 0;
    else if (q.rstIndex >= rsd_cfg::ISSUE_QUEUE_ENTRY_NUM -
                              (rsd_cfg::ISSUE_WIDTH + rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_WIDTH))
      d.rstIndex = 0;
    else
      d.rstIndex = q.rstIndex + rsd_cfg::ISSUE_WIDTH + rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_WIDTH;

    // Queue.sv:204 and FreeList.sv:194 reset both pointers and initialize RAM.
    if (in.port_rst || q.freeListReset) {
      d.headPtr = 0;
      // INITIAL_TAIL_PTR == SIZE truncates to zero in the four-bit IndexPath.
      d.tailPtr = 0;
      d.freeListCount = rsd_cfg::ISSUE_QUEUE_ENTRY_NUM;
      if (__builtin_popcountll(q.freeListResetGroups) != Q::FREE_LIST_RESET_GROUP_NUM) {
        for (unsigned i = 0; i < Q::FREE_LIST_PUSH_WIDTH; ++i) {
          const Q::IndexPath wa = q.rstIndex + i;
          const Q::Value wv = q.rstIndex + i;
          if (wa >= q.rstIndex && wa < rsd_cfg::ISSUE_QUEUE_ENTRY_NUM &&
              q.freeList[wa] != wv)
            d.freeList.at(wa) = wv;
        }
        d.freeListResetGroups = q.freeListResetGroups |
            (Q::ResetGroupMask{1} << (q.rstIndex / Q::FREE_LIST_PUSH_WIDTH));
      }
    }
    else {
      // Queue.sv:209-258 push and pop update all three registers independently.
      if (t.pushCount != 0) {
        d.freeListResetGroups = 0;
        unsigned nextTail = q.tailPtr + t.pushCount;
        if (nextTail >= rsd_cfg::ISSUE_QUEUE_ENTRY_NUM)
          nextTail -= rsd_cfg::ISSUE_QUEUE_ENTRY_NUM;
        d.tailPtr = nextTail;
      }
      if (t.popCount != 0) {
        unsigned nextHead = q.headPtr + t.popCount;
        if (nextHead >= rsd_cfg::ISSUE_QUEUE_ENTRY_NUM)
          nextHead -= rsd_cfg::ISSUE_QUEUE_ENTRY_NUM;
        d.headPtr = nextHead;
      }
      if (t.pushCount != 0 || t.popCount != 0)
        d.freeListCount = q.freeListCount + t.pushCount - t.popCount;

      if (t.pushCount != 0) {
        unsigned pushOffset = 0;
        PushFreeList(q, d, t.releaseEntry, 0, in.wakeupSelect_releasePtr_0, pushOffset);
        PushFreeList(q, d, t.releaseEntry, 1, in.wakeupSelect_releasePtr_1, pushOffset);
        PushFreeList(q, d, t.releaseEntry, 2, in.wakeupSelect_releasePtr_2, pushOffset);
        PushFreeList(q, d, t.releaseEntry, 3, in.wakeupSelect_releasePtr_3, pushOffset);
        PushFreeList(q, d, t.releaseEntry, 4, in.wakeupSelect_releasePtr_4, pushOffset);
        PushFreeList(q, d, t.releaseEntry, 5, in.wakeupSelect_releasePtr_5, pushOffset);
        for (unsigned i = 0; i < rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_WIDTH; ++i)
          PushFreeList(q, d, t.releaseEntry, rsd_cfg::ISSUE_WIDTH + i,
                       q.returnIndexOffset + i, pushOffset);
      }
    }

    // IssueQueue.sv:91 reset sequencer for recovery originating at commit.
    if (in.port_rst) {
      d.freeListReset = false;
      d.freeListResetCycleCount = 0;
    }
    else if (in.recovery_toRecoveryPhase && !in.recovery_recoveryFromRwStage) {
      d.freeListReset = true;
      d.freeListResetCycleCount = 0;
    }
    else if (q.freeListReset) {
      if (q.freeListResetCycleCount == rsd_cfg::ISSUE_QUEUE_RESET_CYCLE - 1) {
        // Inactive counter values are unobservable: recovery restarts at zero.
        d.freeListReset = false;
        d.freeListResetCycleCount = 0;
      }
      else {
        d.freeListResetCycleCount = q.freeListResetCycleCount + 1;
      }
    }

    // IssueQueue.sv:226 payload RAMs and saved AL pointers write even in reset.
    if (in.port_write_0) {
      auto& entry0 = d.payloadRAM.at(in.port_writePtr_0);
      entry0.intPayloadRAM = in.port_intWriteData_0;
      entry0.complexPayloadRAM = in.port_complexWriteData_0;
      entry0.memPayloadRAM = in.port_memWriteData_0;
      entry0.fpPayloadRAM = in.port_fpWriteData_0;
      entry0.alPtrReg = in.port_writeAL_Ptr_0;
    }
    if (in.port_write_1) {
      auto& entry1 = d.payloadRAM.at(in.port_writePtr_1);
      entry1.intPayloadRAM = in.port_intWriteData_1;
      entry1.complexPayloadRAM = in.port_complexWriteData_1;
      entry1.memPayloadRAM = in.port_memWriteData_1;
      entry1.fpPayloadRAM = in.port_fpWriteData_1;
      entry1.alPtrReg = in.port_writeAL_Ptr_1;
    }

    // IssueQueue.sv:277 latch the recovery flush mask and return two indices/cycle.
    if (in.port_rst) {
      d.prevFlushAtRecovery = 0;
      d.issueQueueReturnIndex = false;
      d.issueQueueReturnIndexCycleCount = 0;
    }
    else if (in.recovery_toRecoveryPhase && in.recovery_recoveryFromRwStage) {
      d.prevFlushAtRecovery = t.flush;
      d.issueQueueReturnIndex = true;
      d.issueQueueReturnIndexCycleCount = 0;
    }
    else if (q.issueQueueReturnIndex) {
      if (q.issueQueueReturnIndexCycleCount == rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_CYCLE - 1) {
        d.issueQueueReturnIndex = false;
        d.issueQueueReturnIndexCycleCount = 0;
      }
      else {
        d.issueQueueReturnIndexCycleCount = q.issueQueueReturnIndexCycleCount + 1;
      }
    }

    // IssueQueue.sv:300 the RTL offset free-runs; only its active value is observable.
    if (in.port_rst || (in.recovery_toRecoveryPhase && in.recovery_recoveryFromRwStage))
      d.returnIndexOffset = 0;
    else if (q.issueQueueReturnIndex) {
      // As with its cycle count, the idle value is unobservable: activation
      // resets the offset before any return lane can read it.
      if (q.returnIndexOffset >=
          rsd_cfg::ISSUE_QUEUE_ENTRY_NUM - rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_WIDTH)
        d.returnIndexOffset = 0;
      else
        d.returnIndexOffset = q.returnIndexOffset + rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_WIDTH;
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
static_assert(std::is_same_v<IssueQueue::In, IssueQueue_In> && std::is_same_v<IssueQueue::Out, IssueQueue_Out> && IssueQueue::kFrameV3, "IssueQueue: the generated frame was changed");
