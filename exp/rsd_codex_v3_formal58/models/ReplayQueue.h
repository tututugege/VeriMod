// ReplayQueue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module ReplayQueue, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/ReplayQueue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/ReplayQueue_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/ReplayQueue_io.h"
struct ReplayQueue {
  using In = ReplayQueue_In; using Out = ReplayQueue_Out; using Care = ReplayQueue_Care; using Out_S = ReplayQueue_Out_S;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
    // Lane groups retain the packed issue-queue payloads even when invalid.
    struct Entry {
      decltype(Out_S::port_intReplayData_0) intData[rsd_cfg::INT_ISSUE_WIDTH]{};
      decltype(Out_S::port_memReplayData_0) memData[rsd_cfg::MEM_ISSUE_WIDTH]{};
      decltype(Out_S::port_complexReplayData_0) complexData{};
      decltype(Out_S::port_fpReplayData_0) fpData{};
      unsigned intValid{}, memValid{};
      bool complexValid{}, fpValid{};
      unsigned replayInterval{};
    };
    llmcpp::Sram<Entry, rsd_cfg::REPLAY_QUEUE_ENTRY_NUM> replayQueue;
    Entry replayEntryReg{};
    unsigned headPtr{}, tailPtr{}, count{};
    unsigned intervalIn{}, intervalCount{};
    unsigned canBeFlushedEntryCount{};
    unsigned flushRangeHeadPtr{}, flushRangeTailPtr{};
    bool flushAllInsns{}, replayReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ReplayQueue uses a ring and a distributed RAM. ph_state exposes the
    // replay registers and stall status. ph_next advances the ring and replay pipeline.
    using IntData = ReplayQueue_io::port_intRecordData_t;
    using MemData = ReplayQueue_io::port_memRecordData_t;
    using ComplexData = ReplayQueue_io::port_complexRecordData_t;
    using FPData = ReplayQueue_io::port_fpRecordData_t;
    static constexpr unsigned Size = rsd_cfg::REPLAY_QUEUE_ENTRY_NUM;
    static constexpr unsigned MaxInterval = rsd_cfg::ISSUE_QUEUE_FP_LATENCY;

    // Scheduler/ReplayQueue.sv:382 Check both the saved and current flush range.
    LLMCPP_HELPER bool SelectiveFlushDetector(bool enable, unsigned head, unsigned tail,
                                              bool all, unsigned ptr) {
      return enable && (all || (tail >= head ? ptr >= head && ptr < tail
                                             : ptr >= head || ptr < tail));
    }

    // Scheduler/ReplayQueue.sv:518 Memory operations waiting for replay resources.
    template<class Value>
    LLMCPP_HELPER bool memoryBlocked(const In& in, const Value& data, bool fenceLane) {
      constexpr unsigned Load = 0, Fence = 5, Zaamo = 7;
      constexpr unsigned MissWriteCacheRequest = 17;
      const unsigned op = MemData::memOpInfo_opType(data);
      if (fenceLane && op == Fence && MemData::memOpInfo_isFenceI(data)) {
        return !in.cacheFlush_cacheFlushComplete;
      }
      if ((op == Load || op == Zaamo) && MemData::hasAllocatedMSHR(data)) {
        const unsigned id = MemData::mshrID(data);
        return id == 0 ? in.mshr_mshrValid_0 && in.mshr_mshrPhase_0 < MissWriteCacheRequest
                       : in.mshr_mshrValid_1 && in.mshr_mshrPhase_1 < MissWriteCacheRequest;
      }
      return false;
    }

    // Scheduler/ReplayQueue.sv:682 Compare source register numbers including their bank.
    template<class Data, bool UseSrcC, class Dst, class Value, class Pending>
    LLMCPP_HELPER bool DependsOnDivider(const Value& data, bool busy, const Pending& pending) {
      if (!busy || !Dst::writeReg(pending)) {
        return false;
      }
      const auto reg = Dst::phyDstRegNum(pending);
      const bool dependsAB = Data::opSrc_phySrcRegNumA(data) == reg ||
                             Data::opSrc_phySrcRegNumB(data) == reg;
      if constexpr (UseSrcC) {
        return dependsAB || Data::opSrc_phySrcRegNumC(data) == reg;
      }
      return dependsAB;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 15 outputs:
    const auto& entry = q.replayEntryReg;
    out.port_intReplayData_0 = entry.intData[0];
    out.port_intReplayData_1 = entry.intData[1];
    out.port_memReplayData_0 = entry.memData[0];
    out.port_memReplayData_1 = entry.memData[1];
    out.port_complexReplayData_0 = entry.complexData;
    out.port_fpReplayData_0 = entry.fpData;
    out.port_intReplayEntry_0 = (entry.intValid & 1) != 0;
    out.port_intReplayEntry_1 = (entry.intValid & 2) != 0;
    out.port_memReplayEntry_0 = (entry.memValid & 1) != 0;
    out.port_memReplayEntry_1 = (entry.memValid & 2) != 0;
    out.port_complexReplayEntry = entry.complexValid;
    out.port_fpReplayEntry = entry.fpValid;
    out.port_replay = q.replayReg;
    out.ctrl_isStageStallUpper = q.replayReg || q.count >= Size - rsd_cfg::ISSUE_QUEUE_MEM_LATENCY;
    out.recovery_replayQueueFlushedOpExist = q.canBeFlushedEntryCount != 0;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      d.headPtr = d.tailPtr = d.count = 0;
      d.intervalIn = d.intervalCount = 0;
      d.canBeFlushedEntryCount = 0;
      d.replayReg = false;
      // The replay register retains its payloads and FP valid on reset.
      d.replayEntryReg.intValid = d.replayEntryReg.memValid = 0;
      d.replayEntryReg.complexValid = false;
      return;
    }

    const unsigned intValidIn = in.port_intRecordEntry_0 | (in.port_intRecordEntry_1 << 1);
    const unsigned memValidIn = in.port_memRecordEntry_0 | (in.port_memRecordEntry_1 << 1);
    const bool pushEntry = q.count < Size &&
        (intValidIn || memValidIn || in.port_complexRecordEntry || in.port_fpRecordEntry);
    if (pushEntry) {
      Q::Entry newEntry{};
      newEntry.intData[0] = in.port_intRecordData_0;
      newEntry.intData[1] = in.port_intRecordData_1;
      newEntry.memData[0] = in.port_memRecordData_0;
      newEntry.memData[1] = in.port_memRecordData_1;
      newEntry.complexData = in.port_complexRecordData_0;
      newEntry.fpData = in.port_fpRecordData_0;
      newEntry.intValid = intValidIn;
      newEntry.memValid = memValidIn;
      newEntry.complexValid = in.port_complexRecordEntry;
      newEntry.fpValid = in.port_fpRecordEntry;
      newEntry.replayInterval = q.intervalIn;
      d.replayQueue.write(q.tailPtr, newEntry);
      d.tailPtr = (q.tailPtr + 1 == Size) ? 0 : q.tailPtr + 1;
    }

    const auto entry = q.replayQueue[q.headPtr];
    const bool replayEntryValidOut = entry.intValid || entry.memValid ||
                                     entry.complexValid || entry.fpValid;
    bool popEntry = q.count != 0 && q.intervalCount >= entry.replayInterval;

    // The asynchronous RAM head feeds the replay payload even on idle cycles.
    auto& next = d.replayEntryReg;
    next = entry;
    next.intValid = next.memValid = 0;
    next.complexValid = next.fpValid = false;
    if (popEntry && replayEntryValidOut) {
      const auto flushed = [&](unsigned ptr) {
        return SelectiveFlushDetector(q.canBeFlushedEntryCount != 0, q.flushRangeHeadPtr,
                                      q.flushRangeTailPtr, q.flushAllInsns, ptr) ||
               SelectiveFlushDetector(in.recovery_toRecoveryPhase, in.recovery_flushRangeHeadPtr,
                                      in.recovery_flushRangeTailPtr, in.recovery_flushAllInsns, ptr);
      };
      using IntDst = ReplayQueue_io::mulDivUnit_divPendingDst_t;
      using FPDst = ReplayQueue_io::fpDivSqrtUnit_pendingDst_t;
      const auto waitsForIntDiv = [&]<class Data, bool UseSrcC>(const auto& data) {
        return DependsOnDivider<Data, UseSrcC, IntDst>(
            data, in.mulDivUnit_divBusy, in.mulDivUnit_divPendingDst_0);
      };
      const auto waitsForFPDiv = [&]<class Data, bool UseSrcC>(const auto& data) {
        return DependsOnDivider<Data, UseSrcC, FPDst>(
            data, in.fpDivSqrtUnit_Busy, in.fpDivSqrtUnit_pendingDst_0);
      };

      LLMCPP_FOR_EACH_BIT(i, rsd_cfg::INT_ISSUE_WIDTH, entry.intValid) {
        const auto& data = entry.intData[i];
        if (!flushed(IntData::activeListPtr(data))) {
          next.intValid |= 1u << i;
          popEntry &= !waitsForIntDiv.template operator()<IntData, false>(data);
        }
      }
      LLMCPP_FOR_EACH_BIT(i, rsd_cfg::MEM_ISSUE_WIDTH, entry.memValid) {
        const auto& data = entry.memData[i];
        if (!flushed(MemData::activeListPtr(data))) {
          next.memValid |= 1u << i;
          popEntry &= !(memoryBlocked(in, data, i == 0) ||
                        waitsForIntDiv.template operator()<MemData, false>(data) ||
                        waitsForFPDiv.template operator()<MemData, false>(data));
        }
      }
      if (entry.complexValid && !flushed(ComplexData::activeListPtr(entry.complexData))) {
        next.complexValid = true;
        popEntry &= !waitsForIntDiv.template operator()<ComplexData, false>(entry.complexData);
      }
      if (entry.fpValid && !flushed(FPData::activeListPtr(entry.fpData))) {
        next.fpValid = true;
        popEntry &= !(waitsForIntDiv.template operator()<FPData, true>(entry.fpData) ||
                      waitsForFPDiv.template operator()<FPData, true>(entry.fpData));
      }
    }

    if (popEntry) {
      d.headPtr = (q.headPtr + 1 == Size) ? 0 : q.headPtr + 1;
    } else {
      next.intValid = next.memValid = 0;
      next.complexValid = next.fpValid = false;
    }
    d.count = q.count + pushEntry - popEntry;
    d.intervalIn = pushEntry ? 0 : q.intervalIn + (q.intervalIn < MaxInterval);
    d.intervalCount = popEntry ? 0 : q.intervalCount + (q.intervalCount < MaxInterval);
    d.replayReg = popEntry && replayEntryValidOut;

    if (in.recovery_toRecoveryPhase) {
      d.canBeFlushedEntryCount = q.count;
      d.flushRangeHeadPtr = in.recovery_flushRangeHeadPtr;
      d.flushRangeTailPtr = in.recovery_flushRangeTailPtr;
      d.flushAllInsns = in.recovery_flushAllInsns;
    } else if (q.canBeFlushedEntryCount != 0 && q.replayReg) {
      d.canBeFlushedEntryCount = q.canBeFlushedEntryCount - 1;
    }
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<ReplayQueue::In, ReplayQueue_In> && std::is_same_v<ReplayQueue::Out, ReplayQueue_Out> && ReplayQueue::kFrameV3, "ReplayQueue: the generated frame was changed");
