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
      static constexpr unsigned EntryNum = rsd_cfg::ISSUE_QUEUE_ENTRY_NUM;
      static constexpr unsigned EntryBits = rsd_cfg::ISSUE_QUEUE_ENTRY_NUM_BIT_WIDTH;
      static constexpr unsigned ReturnWidth = rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_WIDTH;
      static constexpr unsigned PushWidth = rsd_cfg::ISSUE_WIDTH + ReturnWidth;
      using Index = rsd_cfg::uint_for_t<EntryBits>;
      using Count = rsd_cfg::uint_for_t<EntryBits + 1>;
      using Mask = rsd_cfg::uint_for_t<EntryNum>;
      using AlPtr = rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH>;
      struct IntTag {}; struct ComplexTag {}; struct MemTag {}; struct FpTag {};
      llmcpp::Sram<decltype(Out_0::port_intIssuedData_0), EntryNum, 2, IntTag> intPayload;
      llmcpp::Sram<decltype(Out_0::port_complexIssuedData_0), EntryNum, 2, ComplexTag> complexPayload;
      llmcpp::Sram<decltype(Out_0::port_memIssuedData_0), EntryNum, 2, MemTag> memPayload;
      llmcpp::Sram<decltype(Out_0::port_fpIssuedData_0), EntryNum, 2, FpTag> fpPayload;
      llmcpp::DArr<AlPtr, EntryNum> alPtr;
      llmcpp::DArr<Index, EntryNum> freeList;
      Index headPtr{}, tailPtr{}, rstIndex{}, returnIndexOffset{};
      Count freeListCount{};
      Mask prevFlushAtRecovery{};
      bool freeListReset{}, issueQueueReturnIndex{};
      rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_RESET_CYCLE_BIT_SIZE> freeListResetCycleCount{};
      rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_CYCLE_BIT_SIZE> issueQueueReturnIndexCycleCount{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::Mask flush{};
      unsigned popCount{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // IssueQueue and MultiWidthFreeList. State reports availability and recovery.
    // Phases 0 through 3 read payloads, detect flushes, allocate, and read active-list pointers.
    using Mask = Q::Mask;

    // Primitives/FreeList.sv:136 Advance the reset write window.
    LLMCPP_HELPER unsigned advanceWindow(unsigned offset, unsigned width) {
      return offset >= Q::EntryNum - width ? 0 : offset + width;
    }

    // Scheduler/IssueQueue.sv:62 Append issued and flushed indices in lane order.
    LLMCPP_HELPER void updateFreeList(const In& in, const Q& q, unsigned popCount, D& d) {
      d.rstIndex = in.port_rstStart ? 0 : advanceWindow(q.rstIndex, Q::PushWidth);
      if (in.port_rst || q.freeListReset) {
        d.headPtr = 0;
        d.tailPtr = Q::EntryNum % (1u << Q::EntryBits);
        d.freeListCount = Q::EntryNum;
        for (unsigned lane = 0; lane < Q::PushWidth; ++lane) {
          const unsigned index = q.rstIndex + lane;
          if (index < Q::EntryNum) d.freeList.set(index, index);
        }
        return;
      }

      unsigned pushCount = 0;
      const auto release = [&](bool enabled, Q::Index index) {
        if (enabled) {
          d.freeList.set((q.tailPtr + pushCount) % Q::EntryNum, index);
          ++pushCount;
        }
      };
      release(in.wakeupSelect_releaseEntry_0, in.wakeupSelect_releasePtr_0);
      release(in.wakeupSelect_releaseEntry_1, in.wakeupSelect_releasePtr_1);
      release(in.wakeupSelect_releaseEntry_2, in.wakeupSelect_releasePtr_2);
      release(in.wakeupSelect_releaseEntry_3, in.wakeupSelect_releasePtr_3);
      release(in.wakeupSelect_releaseEntry_4, in.wakeupSelect_releasePtr_4);
      release(in.wakeupSelect_releaseEntry_5, in.wakeupSelect_releasePtr_5);
      if (q.issueQueueReturnIndex) {
        for (unsigned lane = 0; lane < Q::ReturnWidth; ++lane) {
          const unsigned index = q.returnIndexOffset + lane;
          release((q.prevFlushAtRecovery >> index) & 1u, index);
        }
      }
      d.headPtr = (q.headPtr + popCount) % Q::EntryNum;
      d.tailPtr = (q.tailPtr + pushCount) % Q::EntryNum;
      constexpr unsigned CountMask = (1u << (Q::EntryBits + 1)) - 1;
      d.freeListCount = (q.freeListCount + pushCount - popCount) & CountMask;
    }

    // RenameLogic/ActiveListIndexTypes.sv:20 Test the half-open active-list range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_1& in, unsigned opPtr) {
      const unsigned head = in.recovery_flushRangeHeadPtr;
      const unsigned tail = in.recovery_flushRangeTailPtr;
      return in.recovery_flushAllInsns ||
             (tail >= head ? opPtr >= head && opPtr < tail : opPtr >= head || opPtr < tail);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   port_allocatable recovery_issueQueueReturnIndex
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
    out.port_complexIssuedData_0 = q.complexPayload[in.port_complexIssuePtr];
    out.port_fpIssuedData_0 = q.fpPayload[in.port_fpIssuePtr];
    out.port_intIssuedData_0 = q.intPayload[in.port_intIssuePtr_0];
    out.port_intIssuedData_1 = q.intPayload[in.port_intIssuePtr_1];
    out.port_memIssuedData_0 = q.memPayload[in.port_memIssuePtr_0];
    out.port_memIssuedData_1 = q.memPayload[in.port_memIssuePtr_1];
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   recovery_flushIQ_Entry
    //   inputs that become readable at this phase (3):
    //     port_complexIssue port_fpIssue recovery_flushAllInsns
    if (in.recovery_toRecoveryPhase) {
      LLMCPP_FOR_EACH_BIT(i, Q::EntryNum, in.recovery_notIssued) {
        if (SelectiveFlushDetector(in, q.alPtr[i])) t.flush |= Mask{1} << i;
      }
      const auto flushAllocated = [&](bool allocated, unsigned index, unsigned alPtr) {
        if (allocated) {
          const Mask bit = Mask{1} << index;
          t.flush &= ~bit;
          if (SelectiveFlushDetector(in, alPtr)) t.flush |= bit;
        }
      };
      flushAllocated(in.port_allocated_0, in.port_writePtr_0, in.port_writeAL_Ptr_0);
      flushAllocated(in.port_allocated_1, in.port_writePtr_1, in.port_writeAL_Ptr_1);
    }
    out.recovery_flushIQ_Entry = t.flush;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 2 outputs:
    //   port_allocatedPtr_0 port_allocatedPtr_1
    //   inputs that become readable at this phase (8):
    //     port_allocate_0 port_allocate_1 port_intIssue_0 port_intIssue_1 port_memIssue_0 port_memIssue_1
    //     wakeupSelect_releaseEntry_0 wakeupSelect_releaseEntry_1
    out.port_allocatedPtr_0 = q.freeList[q.headPtr];
    out.port_allocatedPtr_1 = q.freeList[(q.headPtr + in.port_allocate_0) % Q::EntryNum];
    t.popCount = in.port_allocate_0 + in.port_allocate_1;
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
    out.recovery_selectedActiveListPtr_0 = q.alPtr[in.recovery_selectedPtr_0];
    out.recovery_selectedActiveListPtr_1 = q.alPtr[in.recovery_selectedPtr_1];
    out.recovery_selectedActiveListPtr_2 = q.alPtr[in.recovery_selectedPtr_2];
    out.recovery_selectedActiveListPtr_3 = q.alPtr[in.recovery_selectedPtr_3];
    out.recovery_selectedActiveListPtr_4 = q.alPtr[in.recovery_selectedPtr_4];
    out.recovery_selectedActiveListPtr_5 = q.alPtr[in.recovery_selectedPtr_5];
    // <<< END OF YOUR PHASE 3 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    updateFreeList(in, q, t.popCount, d);

    if (in.port_write_0) {
      d.intPayload.write(in.port_writePtr_0, in.port_intWriteData_0);
      d.complexPayload.write(in.port_writePtr_0, in.port_complexWriteData_0);
      d.memPayload.write(in.port_writePtr_0, in.port_memWriteData_0);
      d.fpPayload.write(in.port_writePtr_0, in.port_fpWriteData_0);
      d.alPtr.set(in.port_writePtr_0, in.port_writeAL_Ptr_0);
    }
    if (in.port_write_1) {
      d.intPayload.write(in.port_writePtr_1, in.port_intWriteData_1);
      d.complexPayload.write(in.port_writePtr_1, in.port_complexWriteData_1);
      d.memPayload.write(in.port_writePtr_1, in.port_memWriteData_1);
      d.fpPayload.write(in.port_writePtr_1, in.port_fpWriteData_1);
      d.alPtr.set(in.port_writePtr_1, in.port_writeAL_Ptr_1);
    }

    const bool resetRecovery = in.recovery_toRecoveryPhase && !in.recovery_recoveryFromRwStage;
    if (in.port_rst || resetRecovery ||
        q.freeListResetCycleCount == rsd_cfg::ISSUE_QUEUE_RESET_CYCLE - 1) {
      d.freeListReset = !in.port_rst && resetRecovery;
      d.freeListResetCycleCount = 0;
    } else {
      d.freeListResetCycleCount = q.freeListResetCycleCount + 1;
    }

    const bool selectiveRecovery = in.recovery_toRecoveryPhase && in.recovery_recoveryFromRwStage;
    if (in.port_rst || selectiveRecovery) {
      d.prevFlushAtRecovery = in.port_rst ? 0 : t.flush;
      d.issueQueueReturnIndex = !in.port_rst && selectiveRecovery;
      d.issueQueueReturnIndexCycleCount = 0;
      d.returnIndexOffset = 0;
    } else {
      d.returnIndexOffset = advanceWindow(q.returnIndexOffset, Q::ReturnWidth);
      if (q.issueQueueReturnIndexCycleCount == rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_CYCLE - 1) {
        d.issueQueueReturnIndex = false;
        d.issueQueueReturnIndexCycleCount = 0;
      } else {
        d.issueQueueReturnIndexCycleCount = q.issueQueueReturnIndexCycleCount + 1;
      }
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
