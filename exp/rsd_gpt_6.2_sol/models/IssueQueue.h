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
      static constexpr unsigned entryNum = rsd_cfg::ISSUE_QUEUE_ENTRY_NUM;
      static constexpr unsigned indexWidth = rsd_cfg::ISSUE_QUEUE_ENTRY_NUM_BIT_WIDTH;
      using IssueQueueIndexPath = rsd_cfg::uint_for_t<indexWidth>;
      using IssueQueueCountPath = rsd_cfg::uint_for_t<indexWidth + 1>;
      using FlushMask = rsd_cfg::uint_for_t<entryNum>;
      using ActiveListIndexPath = rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH>;

      llmcpp::DArr<IssueQueueIndexPath, entryNum> freeList;
      IssueQueueIndexPath headPtr{}, tailPtr{}, rstIndex{};
      IssueQueueCountPath freeListCount{};
      bool freeListReset{};
      rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_RESET_CYCLE_BIT_SIZE> freeListResetCycleCount{};

      llmcpp::DArr<decltype(Out_0::port_intIssuedData_0), entryNum> intPayloadRAM;
      llmcpp::DArr<decltype(Out_0::port_complexIssuedData_0), entryNum> complexPayloadRAM;
      llmcpp::DArr<decltype(Out_0::port_memIssuedData_0), entryNum> memPayloadRAM;
      llmcpp::DArr<decltype(Out_0::port_fpIssuedData_0), entryNum> fpPayloadRAM;
      llmcpp::DArr<ActiveListIndexPath, entryNum> alPtrReg;
      FlushMask prevFlushAtRecovery{};
      bool issueQueueReturnIndex{};
      rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_CYCLE_BIT_SIZE> issueQueueReturnIndexCycleCount{};
      IssueQueueIndexPath returnIndexOffset{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::FlushMask flush{};
      unsigned popCount{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // IssueQueue with MultiWidthFreeList, MultiWidthQueuePointer, and distributed RAMs.
    // State reports allocator status; phases 0–3 read payloads, detect flushes,
    // compute allocation pointers, and read selected active-list pointers, respectively.
    static constexpr unsigned entryNum = Q::entryNum;
    static constexpr unsigned pushWidth = rsd_cfg::ISSUE_WIDTH + rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_WIDTH;
    static constexpr unsigned indexMask = (1u << Q::indexWidth) - 1;
    static constexpr unsigned countMask = (1u << (Q::indexWidth + 1)) - 1;

    // IssueQueue.sv:66 Allocator status and release lanes.
    LLMCPP_HELPER void allocatorStatus(const Q& q, Out_S& out) {
      out.port_allocatable = !q.freeListReset && q.freeListCount >= rsd_cfg::RENAME_WIDTH;
      out.recovery_issueQueueReturnIndex = q.issueQueueReturnIndex || q.freeListReset;
    }

    LLMCPP_HELPER unsigned releaseEntries(const In_2& in, const Q& q, D& d) {
      const bool releaseEntry[rsd_cfg::ISSUE_WIDTH] = {
        in.wakeupSelect_releaseEntry_0 != 0, in.wakeupSelect_releaseEntry_1 != 0,
        in.wakeupSelect_releaseEntry_2 != 0, in.wakeupSelect_releaseEntry_3 != 0,
        in.wakeupSelect_releaseEntry_4 != 0, in.wakeupSelect_releaseEntry_5 != 0,
      };
      const Q::IssueQueueIndexPath releasePtr[rsd_cfg::ISSUE_WIDTH] = {
        in.wakeupSelect_releasePtr_0, in.wakeupSelect_releasePtr_1,
        in.wakeupSelect_releasePtr_2, in.wakeupSelect_releasePtr_3,
        in.wakeupSelect_releasePtr_4, in.wakeupSelect_releasePtr_5,
      };
      unsigned pushCount = 0;
      // FreeList.sv:158 Compact enabled pushes into consecutive (distinct-bank) addresses.
      for (unsigned lane = 0; lane < rsd_cfg::ISSUE_WIDTH; ++lane) {
        if (releaseEntry[lane]) {
          d.freeList.at((q.tailPtr + pushCount++) % entryNum) = releasePtr[lane];
        }
      }
      if (q.issueQueueReturnIndex) {
        for (unsigned lane = 0; lane < rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_WIDTH; ++lane) {
          const unsigned index = q.returnIndexOffset + lane;
          if ((q.prevFlushAtRecovery >> index) & 1u) {
            d.freeList.at((q.tailPtr + pushCount++) % entryNum) = index;
          }
        }
      }
      return pushCount;
    }

    // IssueQueue.sv:91 Commit recovery initiates a full free-list reset.
    LLMCPP_HELPER void stepFreeListReset(const In& in, const Q& q, D& d) {
      if (in.port_rst || (in.recovery_toRecoveryPhase && !in.recovery_recoveryFromRwStage)) {
        d.freeListReset = !in.port_rst;
        d.freeListResetCycleCount = 0;
      } else if (q.freeListResetCycleCount == rsd_cfg::ISSUE_QUEUE_RESET_CYCLE - 1) {
        d.freeListReset = false;
        d.freeListResetCycleCount = 0;
      } else {
        d.freeListResetCycleCount = q.freeListResetCycleCount + 1;
      }
    }

    // IssueQueue.sv:192 Payload RAM reads are asynchronous, even on inactive issue lanes.
    LLMCPP_HELPER void readPayload(const In_0& in, const Q& q, Out_0& out) {
      out.port_intIssuedData_0 = q.intPayloadRAM[in.port_intIssuePtr_0];
      out.port_intIssuedData_1 = q.intPayloadRAM[in.port_intIssuePtr_1];
      out.port_complexIssuedData_0 = q.complexPayloadRAM[in.port_complexIssuePtr];
      out.port_memIssuedData_0 = q.memPayloadRAM[in.port_memIssuePtr_0];
      out.port_memIssuedData_1 = q.memPayloadRAM[in.port_memIssuePtr_1];
      out.port_fpIssuedData_0 = q.fpPayloadRAM[in.port_fpIssuePtr];
    }

    // IssueQueue.sv:128,226 Dispatch writes payloads and their duplicate active-list pointers.
    LLMCPP_HELPER void writePayload(const In& in, D& d) {
      const auto write = [&](unsigned ptr, const auto& intData, const auto& complexData,
                             const auto& memData, const auto& fpData, Q::ActiveListIndexPath alPtr) {
        d.intPayloadRAM.at(ptr) = intData;
        d.complexPayloadRAM.at(ptr) = complexData;
        d.memPayloadRAM.at(ptr) = memData;
        d.fpPayloadRAM.at(ptr) = fpData;
        d.alPtrReg.at(ptr) = alPtr;
      };
      if (in.port_write_0) {
        write(in.port_writePtr_0, in.port_intWriteData_0, in.port_complexWriteData_0,
              in.port_memWriteData_0, in.port_fpWriteData_0, in.port_writeAL_Ptr_0);
      }
      if (in.port_write_1) {
        write(in.port_writePtr_1, in.port_intWriteData_1, in.port_complexWriteData_1,
              in.port_memWriteData_1, in.port_fpWriteData_1, in.port_writeAL_Ptr_1);
      }
    }

    // IssueQueue.sv:235 Selected pointers read the duplicate table, regardless of validity.
    LLMCPP_HELPER void readSelected(const In_3& in, const Q& q, Out_3& out) {
      out.recovery_selectedActiveListPtr_0 = q.alPtrReg[in.recovery_selectedPtr_0];
      out.recovery_selectedActiveListPtr_1 = q.alPtrReg[in.recovery_selectedPtr_1];
      out.recovery_selectedActiveListPtr_2 = q.alPtrReg[in.recovery_selectedPtr_2];
      out.recovery_selectedActiveListPtr_3 = q.alPtrReg[in.recovery_selectedPtr_3];
      out.recovery_selectedActiveListPtr_4 = q.alPtrReg[in.recovery_selectedPtr_4];
      out.recovery_selectedActiveListPtr_5 = q.alPtrReg[in.recovery_selectedPtr_5];
    }

    // ActiveListIndexTypes.sv:20 Half-open, possibly wrapping active-list range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_1& in, Q::ActiveListIndexPath opPtr) {
      const auto headPtr = in.recovery_flushRangeHeadPtr;
      const auto tailPtr = in.recovery_flushRangeTailPtr;
      if (in.recovery_flushAllInsns) return true;
      if (tailPtr < headPtr) return opPtr >= headPtr || opPtr < tailPtr;
      return opPtr >= headPtr && opPtr < tailPtr;
    }

    // IssueQueue.sv:249 Dispatch allocations override any flush decision for the same slot.
    LLMCPP_HELPER Q::FlushMask detectFlush(const In_1& in, const Q& q) {
      if (!in.recovery_toRecoveryPhase) return 0;
      Q::FlushMask flush = 0;
      for (uint64_t pending = in.recovery_notIssued; pending; pending &= pending - 1) {
        const unsigned index = __builtin_ctzll(pending);
        if (SelectiveFlushDetector(in, q.alPtrReg[index])) flush |= 1ull << index;
      }
      const auto overrideFlush = [&](unsigned index, Q::ActiveListIndexPath alPtr) {
        const uint64_t bit = 1ull << index;
        if (SelectiveFlushDetector(in, alPtr)) flush |= bit;
        else flush &= ~bit;
      };
      if (in.port_allocated_0) overrideFlush(in.port_writePtr_0, in.port_writeAL_Ptr_0);
      if (in.port_allocated_1) overrideFlush(in.port_writePtr_1, in.port_writeAL_Ptr_1);
      return flush;
    }

    // IssueQueue.sv:277 Read/write recovery snapshots the flush mask for gradual return.
    LLMCPP_HELPER void stepReturnIndex(const In& in, const Q& q, const Tmp& t, D& d) {
      const bool start = in.recovery_toRecoveryPhase && in.recovery_recoveryFromRwStage;
      if (in.port_rst || start) {
        d.prevFlushAtRecovery = in.port_rst ? 0 : t.flush;
        d.issueQueueReturnIndex = !in.port_rst;
        d.issueQueueReturnIndexCycleCount = 0;
      } else if (q.issueQueueReturnIndexCycleCount == rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_CYCLE - 1) {
        d.issueQueueReturnIndex = false;
        d.issueQueueReturnIndexCycleCount = 0;
      } else {
        d.issueQueueReturnIndexCycleCount = q.issueQueueReturnIndexCycleCount + 1;
      }
      // IssueQueue.sv:300 The offset also advances outside recovery.
      constexpr unsigned width = rsd_cfg::ISSUE_QUEUE_RETURN_INDEX_WIDTH;
      d.returnIndexOffset = in.port_rst || start || q.returnIndexOffset >= entryNum - width
        ? 0 : q.returnIndexOffset + width;
    }

    // FreeList.sv:158 Disabled allocation lanes do not consume a slot.
    LLMCPP_HELPER void allocateEntries(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
      out.port_allocatedPtr_0 = q.freeList[q.headPtr];
      out.port_allocatedPtr_1 = q.freeList[(q.headPtr + in.port_allocate_0) % entryNum];
      t.popCount = in.port_allocate_0 + in.port_allocate_1;
    }

    // Queue.sv:183 MultiWidthQueuePointer truncates the pointer before the size check.
    LLMCPP_HELPER unsigned advancePtr(unsigned ptr, unsigned count) {
      const unsigned next = (ptr + count) & indexMask;
      return next >= entryNum ? next - entryNum : next;
    }

    // FreeList.sv:145,190 and Queue.sv:170 Reset writes one slice per clock.
    LLMCPP_HELPER void stepFreeList(const In& in, const Q& q, const Tmp& t, D& d) {
      d.rstIndex = in.port_rstStart || q.rstIndex >= entryNum - pushWidth
        ? 0 : q.rstIndex + pushWidth;
      if (in.port_rst || q.freeListReset) {
        d.headPtr = 0;
        d.tailPtr = entryNum & indexMask;
        d.freeListCount = entryNum;
        for (unsigned lane = 0; lane < pushWidth && q.rstIndex + lane < entryNum; ++lane) {
          const unsigned index = q.rstIndex + lane;
          d.freeList.at(index) = index;
        }
      } else {
        const unsigned pushCount = releaseEntries(in, q, d);
        if (pushCount) d.tailPtr = advancePtr(q.tailPtr, pushCount);
        if (t.popCount) d.headPtr = advancePtr(q.headPtr, t.popCount);
        d.freeListCount = (q.freeListCount + pushCount - t.popCount) & countMask;
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   port_allocatable recovery_issueQueueReturnIndex
    allocatorStatus(q, out);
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
    readPayload(in, q, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   recovery_flushIQ_Entry
    //   inputs that become readable at this phase (3):
    //     port_complexIssue port_fpIssue recovery_flushAllInsns
    t.flush = detectFlush(in, q);
    out.recovery_flushIQ_Entry = t.flush;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 2 outputs:
    //   port_allocatedPtr_0 port_allocatedPtr_1
    //   inputs that become readable at this phase (8):
    //     port_allocate_0 port_allocate_1 port_intIssue_0 port_intIssue_1 port_memIssue_0 port_memIssue_1
    //     wakeupSelect_releaseEntry_0 wakeupSelect_releaseEntry_1
    allocateEntries(in, q, t, out);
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
    readSelected(in, q, out);
    // <<< END OF YOUR PHASE 3 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    stepFreeList(in, q, t, d);
    stepFreeListReset(in, q, d);
    writePayload(in, d);
    stepReturnIndex(in, q, t, d);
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
