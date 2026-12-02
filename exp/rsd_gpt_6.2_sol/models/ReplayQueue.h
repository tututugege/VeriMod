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
      using IndexPath = rsd_cfg::uint_for_t<rsd_cfg::REPLAY_QUEUE_ENTRY_NUM_BIT_WIDTH>;
      using CountPath = rsd_cfg::uint_for_t<rsd_cfg::REPLAY_QUEUE_ENTRY_NUM_BIT_WIDTH + 1>;
      using ActiveListIndexPath = rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH>;
      static constexpr auto REPLAY_QUEUE_MAX_INTERVAL = rsd_cfg::ISSUE_QUEUE_FP_LATENCY;

      struct Valid {
          rsd_cfg::uint_for_t<rsd_cfg::INT_ISSUE_WIDTH> intValid{};
          rsd_cfg::uint_for_t<rsd_cfg::COMPLEX_ISSUE_WIDTH> complexValid{};
          rsd_cfg::uint_for_t<rsd_cfg::MEM_ISSUE_WIDTH> memValid{};
          rsd_cfg::uint_for_t<rsd_cfg::FP_ISSUE_WIDTH> fpValid{};
      };
      struct ReplayData {
          std::remove_cvref_t<decltype(In::port_intRecordData_0)> intData[rsd_cfg::INT_ISSUE_WIDTH]{};
          std::remove_cvref_t<decltype(In::port_complexRecordData_0)> complexData[rsd_cfg::COMPLEX_ISSUE_WIDTH]{};
          std::remove_cvref_t<decltype(In::port_memRecordData_0)> memData[rsd_cfg::MEM_ISSUE_WIDTH]{};
          std::remove_cvref_t<decltype(In::port_fpRecordData_0)> fpData[rsd_cfg::FP_ISSUE_WIDTH]{};
      };
      struct ReplayQueueEntry {
          Valid valid;
          ReplayData data;
          unsigned replayInterval{};
      };

      llmcpp::DArr<ReplayQueueEntry, 1 << rsd_cfg::REPLAY_QUEUE_ENTRY_NUM_BIT_WIDTH> replayQueue;
      IndexPath headPtr{}, tailPtr{};
      CountPath count{}, canBeFlushedEntryCount{};
      unsigned intervalIn{}, intervalCount{};
      ActiveListIndexPath flushRangeHeadPtr{}, flushRangeTailPtr{};
      bool flushAllInsns{};
      Valid replayEntryValid;
      ReplayData replayEntryReg;
      bool replayReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ReplayQueue.sv with QueuePointerWithEntryCount and DistributedDualPortRAM.
    // ph_state exposes registered replay and occupancy; ph_next reads the old RAM head and clocks updates.
    using IntData = ReplayQueue_io::port_intRecordData_t;
    using ComplexData = ReplayQueue_io::port_complexRecordData_t;
    using MemData = ReplayQueue_io::port_memRecordData_t;
    using FPData = ReplayQueue_io::port_fpRecordData_t;
    using OpDst = ReplayQueue_io::mulDivUnit_divPendingDst_t;

    // ReplayQueue.sv:210, Decoder/MicroOp.sv:83, Cache/CacheSystemTypes.sv:129.
    enum : unsigned {
        MEM_MOP_TYPE_LOAD = 0, MEM_MOP_TYPE_FENCE = 5, MEM_MOP_TYPE_ZAAMO = 7,
        MSHR_PHASE_MISS_WRITE_CACHE_REQUEST = 17,
    };
    LLMCPP_HELPER bool targetMSHRNotReady(const In& in, unsigned mshrID) {
        return mshrID == 0
            ? in.mshr_mshrValid_0 && in.mshr_mshrPhase_0 < MSHR_PHASE_MISS_WRITE_CACHE_REQUEST
            : in.mshr_mshrValid_1 && in.mshr_mshrPhase_1 < MSHR_PHASE_MISS_WRITE_CACHE_REQUEST;
    }

    // ReplayQueue.sv:245 Saturate the elapsed cycles between pushes or pops.
    LLMCPP_HELPER unsigned nextInterval(unsigned interval, bool transfer) {
        return transfer ? 0 : interval + (interval < Q::REPLAY_QUEUE_MAX_INTERVAL);
    }

    // ReplayQueue.sv:265,456 Distributed RAM captures all lanes when any lane records.
    LLMCPP_HELPER Q::Valid recordValid(const In& in) {
        Q::Valid valid;
        valid.intValid = in.port_intRecordEntry_0 | (in.port_intRecordEntry_1 << 1);
        valid.complexValid = in.port_complexRecordEntry;
        valid.memValid = in.port_memRecordEntry_0 | (in.port_memRecordEntry_1 << 1);
        valid.fpValid = in.port_fpRecordEntry;
        return valid;
    }
    LLMCPP_HELPER bool anyValid(const Q::Valid& valid) {
        return valid.intValid || valid.complexValid || valid.memValid || valid.fpValid;
    }
    LLMCPP_HELPER void recordData(const In& in, const Q& q, const Q::Valid& valid, Q::ReplayQueueEntry& entry) {
        entry.valid = valid;
        entry.replayInterval = q.intervalIn;
        entry.data.intData[0] = in.port_intRecordData_0;
        entry.data.intData[1] = in.port_intRecordData_1;
        entry.data.complexData[0] = in.port_complexRecordData_0;
        entry.data.memData[0] = in.port_memRecordData_0;
        entry.data.memData[1] = in.port_memRecordData_1;
        entry.data.fpData[0] = in.port_fpRecordData_0;
        // This configuration records LP_NOT_EXPECTED rather than carrying ELP through replay.
        for (auto& lane : entry.data.intData) {
            IntData::set_elp(lane, 0);
            IntData::set_nextELP(lane, 0);
        }
        for (auto& lane : entry.data.memData) MemData::set_elp(lane, 0);
    }

    // ReplayQueue.sv:382, RenameLogic/ActiveListIndexTypes.sv:20 Check both recovery ranges.
    LLMCPP_HELPER bool SelectiveFlushDetector(unsigned head, unsigned tail, bool all, unsigned ptr) {
        return all || (head <= tail ? ptr >= head && ptr < tail : ptr >= head || ptr < tail);
    }
    template<class View, class Packed, unsigned N>
    LLMCPP_HELPER unsigned unflushed(const In& in, const Q& q, const Packed (&data)[N], unsigned valid) {
        if (!q.canBeFlushedEntryCount && !in.recovery_toRecoveryPhase) return valid;
        for (unsigned remaining = valid; remaining; remaining &= remaining - 1) {
            const unsigned lane = __builtin_ctz(remaining);
            const auto ptr = View::activeListPtr(data[lane]);
            if ((q.canBeFlushedEntryCount &&
                 SelectiveFlushDetector(q.flushRangeHeadPtr, q.flushRangeTailPtr, q.flushAllInsns, ptr)) ||
                (in.recovery_toRecoveryPhase &&
                 SelectiveFlushDetector(in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
                                        in.recovery_flushAllInsns, ptr))) {
                valid &= ~(1u << lane);
            }
        }
        return valid;
    }

    // ReplayQueue.sv:493 Only surviving operations can block the head group.
    LLMCPP_HELPER bool popReady(const In& in, const Q::ReplayData& data, const Q::Valid& valid) {
        for (unsigned remaining = valid.memValid; remaining; remaining &= remaining - 1) {
            const unsigned lane = __builtin_ctz(remaining);
            const auto& mem = data.memData[lane];
            const auto op = MemData::memOpInfo_opType(mem);
            if ((op == MEM_MOP_TYPE_LOAD || op == MEM_MOP_TYPE_ZAAMO) &&
                MemData::hasAllocatedMSHR(mem) && targetMSHRNotReady(in, MemData::mshrID(mem))) return false;
            if (lane == 0 && op == MEM_MOP_TYPE_FENCE && MemData::memOpInfo_isFenceI(mem) &&
                !in.cacheFlush_cacheFlushComplete) return false;
        }
        const auto& divDst = in.mulDivUnit_divPendingDst_0;
        if (in.mulDivUnit_divBusy && OpDst::writeReg(divDst)) {
            const auto dst = OpDst::phyDstRegNum(divDst);
            if (DependsOnDivider<IntData>(data.intData, valid.intValid, dst) ||
                DependsOnDivider<ComplexData>(data.complexData, valid.complexValid, dst) ||
                DependsOnDivider<MemData>(data.memData, valid.memValid, dst) ||
                DependsOnDivider<FPData, true>(data.fpData, valid.fpValid, dst)) return false;
        }
        const auto& fpDst = in.fpDivSqrtUnit_pendingDst_0;
        if (in.fpDivSqrtUnit_Busy && OpDst::writeReg(fpDst)) {
            const auto dst = OpDst::phyDstRegNum(fpDst);
            if (DependsOnDivider<MemData>(data.memData, valid.memValid, dst) ||
                DependsOnDivider<FPData, true>(data.fpData, valid.fpValid, dst)) return false;
        }
        return true;
    }

    // ReplayQueue.sv:663 Snapshot occupancy before the current push/pop.
    LLMCPP_HELPER void updateFlushRange(const In& in, const Q& q, D& d) {
        if (in.recovery_toRecoveryPhase) {
            d.canBeFlushedEntryCount = q.count;
            d.flushRangeHeadPtr = in.recovery_flushRangeHeadPtr;
            d.flushRangeTailPtr = in.recovery_flushRangeTailPtr;
            d.flushAllInsns = in.recovery_flushAllInsns;
        } else if (q.canBeFlushedEntryCount && q.replayReg) {
            d.canBeFlushedEntryCount = q.canBeFlushedEntryCount - 1;
        }
    }

    // ReplayQueue.sv:682 Packed register numbers include the bank bit.
    template<class View, bool useSrcC = false, class Packed, unsigned N>
    LLMCPP_HELPER bool DependsOnDivider(const Packed (&data)[N], unsigned valid, unsigned dst) {
        for (; valid; valid &= valid - 1) {
            const auto& lane = data[__builtin_ctz(valid)];
            if (View::opSrc_phySrcRegNumA(lane) == dst || View::opSrc_phySrcRegNumB(lane) == dst) return true;
            if constexpr (useSrcC) {
                if (View::opSrc_phySrcRegNumC(lane) == dst) return true;
            }
        }
        return false;
    }

    // Primitives/Queue.sv:83 FIFO pointers wrap at the logical depth, not the RAM depth.
    LLMCPP_HELPER Q::IndexPath advance(Q::IndexPath ptr) {
        return ptr == rsd_cfg::REPLAY_QUEUE_ENTRY_NUM - 1 ? 0 : ptr + 1;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 15 outputs:
    //   ctrl_isStageStallUpper port_complexReplayData_0 port_complexReplayEntry port_fpReplayData_0
    //   port_fpReplayEntry port_intReplayData_0 port_intReplayData_1 port_intReplayEntry_0 port_intReplayEntry_1
    //   port_memReplayData_0 port_memReplayData_1 port_memReplayEntry_0 port_memReplayEntry_1 port_replay
    //   recovery_replayQueueFlushedOpExist
    out.port_intReplayEntry_0 = q.replayEntryValid.intValid & 1;
    out.port_intReplayEntry_1 = (q.replayEntryValid.intValid >> 1) & 1;
    out.port_intReplayData_0 = q.replayEntryReg.intData[0];
    out.port_intReplayData_1 = q.replayEntryReg.intData[1];
    out.port_complexReplayEntry = q.replayEntryValid.complexValid;
    out.port_complexReplayData_0 = q.replayEntryReg.complexData[0];
    out.port_memReplayEntry_0 = q.replayEntryValid.memValid & 1;
    out.port_memReplayEntry_1 = (q.replayEntryValid.memValid >> 1) & 1;
    out.port_memReplayData_0 = q.replayEntryReg.memData[0];
    out.port_memReplayData_1 = q.replayEntryReg.memData[1];
    out.port_fpReplayEntry = q.replayEntryValid.fpValid;
    out.port_fpReplayData_0 = q.replayEntryReg.fpData[0];
    out.port_replay = q.replayReg;
    out.ctrl_isStageStallUpper = q.replayReg ||
        q.count >= rsd_cfg::REPLAY_QUEUE_ENTRY_NUM - rsd_cfg::ISSUE_QUEUE_MEM_LATENCY;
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
        d.replayEntryValid.intValid = 0;
        d.replayEntryValid.complexValid = 0;
        d.replayEntryValid.memValid = 0;
        // Reset holds the replay payload, including the FP valid bit, and leaves RAM intact.
        return;
    }

    const auto& replayEntryOut = q.replayQueue[q.headPtr];
    const auto& data = replayEntryOut.data;
    const auto& valid = replayEntryOut.valid;
    bool popEntry = false;
    Q::Valid nextReplayValid;
    if (q.count && q.intervalCount >= replayEntryOut.replayInterval) {
        Q::Valid surviving;
        surviving.intValid = unflushed<IntData>(in, q, data.intData, valid.intValid);
        surviving.complexValid = unflushed<ComplexData>(in, q, data.complexData, valid.complexValid);
        surviving.memValid = unflushed<MemData>(in, q, data.memData, valid.memValid);
        surviving.fpValid = unflushed<FPData>(in, q, data.fpData, valid.fpValid);
        popEntry = popReady(in, data, surviving);
        if (popEntry) nextReplayValid = surviving;
    }
    d.replayEntryValid = nextReplayValid;
    d.replayReg = popEntry && anyValid(valid);
    // The RTL latches the head payload even with no pop or no valid lanes.
    d.replayEntryReg = data;

    const auto record = recordValid(in);
    const bool pushEntry = q.count != rsd_cfg::REPLAY_QUEUE_ENTRY_NUM && anyValid(record);
    if (pushEntry) {
        recordData(in, q, record, d.replayQueue.at(q.tailPtr));
        d.tailPtr = advance(q.tailPtr);
    }
    if (popEntry) d.headPtr = advance(q.headPtr);
    d.count = q.count + pushEntry - popEntry;
    d.intervalIn = nextInterval(q.intervalIn, pushEntry);
    d.intervalCount = nextInterval(q.intervalCount, popEntry);
    updateFlushRange(in, q, d);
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
