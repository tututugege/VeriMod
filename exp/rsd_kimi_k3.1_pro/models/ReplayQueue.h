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
      // QueuePointerWithEntryCount and the valid state associated with each RAM row.
      using ValidMask = rsd_cfg::uint_for_t<rsd_cfg::REPLAY_QUEUE_ENTRY_NUM>;
      struct Entry {
        llmcpp::BV<ReplayQueue_io::port_intRecordData_t::W> intData0{}, intData1{};
        llmcpp::u128 complexData{};
        llmcpp::BV<ReplayQueue_io::port_memRecordData_t::W> memData0{}, memData1{};
        llmcpp::u128 fpData{};
        uint8_t replayInterval{};
      };
      uint8_t headPtr{}, tailPtr{};
      uint32_t count{}, validInstCount{};
      ValidMask intValid0{}, intValid1{}, complexValid{};
      ValidMask memValid0{}, memValid1{}, fpValid{};
      llmcpp::DArr<Entry, rsd_cfg::REPLAY_QUEUE_ENTRY_NUM> replayQueue{};

      // Output pipeline register. Payload is retained during reset, as in the RTL.
      Entry replayEntryReg{};
      uint8_t replayIntValid0{}, replayIntValid1{}, replayComplexValid{};
      uint8_t replayMemValid0{}, replayMemValid1{}, replayFPValid{};
      uint8_t replayReg{};
      uint8_t intervalIn{}, intervalCount{};

      // Registered recovery range used for one cycle beyond toRecoveryPhase.
      uint32_t canBeFlushedEntryCount{};
      uint8_t flushRangeHeadPtr{}, flushRangeTailPtr{}, flushAllInsns{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Scheduler/ReplayQueue.sv and Primitives/Queue.sv: ph_state exposes the
    // registered replay row; ph_next computes the RAM write, replay decision,
    // pointer/counter updates, output pipeline register, and recovery state.
    static constexpr uint8_t MEM_MOP_TYPE_LOAD = 0;
    static constexpr uint8_t MEM_MOP_TYPE_FENCE = 5;
    static constexpr uint8_t MEM_MOP_TYPE_ZAAMO = 7;
    static constexpr uint8_t MSHR_PHASE_MISS_WRITE_CACHE_REQUEST = 17;

    LLMCPP_HELPER bool ValidAt(Q::ValidMask valid, unsigned ptr) {
      return (valid & (Q::ValidMask{1} << ptr)) != 0;
    }

    LLMCPP_HELPER void SetValidAt(Q::ValidMask& valid, unsigned ptr, bool value) {
      const Q::ValidMask bit = Q::ValidMask{1} << ptr;
      valid = value ? (valid | bit) : (valid & ~bit);
    }

    // RenameLogic/ActiveListIndexTypes.sv:20 SelectiveFlushDetector.
    LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                               uint8_t tailPtr, bool flushAll,
                                               uint8_t opPtr) {
      if (!detectRange) return false;
      if (flushAll) return true;
      if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
      return opPtr >= headPtr || opPtr < tailPtr;
    }

    // ReplayQueue.sv:387 both the newly received and registered flush ranges apply.
    LLMCPP_HELPER bool Flushed(const In& in, const Q& q, uint8_t opPtr) {
      return SelectiveFlushDetector(q.canBeFlushedEntryCount != 0,
                                    q.flushRangeHeadPtr, q.flushRangeTailPtr,
                                    q.flushAllInsns, opPtr) ||
             SelectiveFlushDetector(in.recovery_toRecoveryPhase,
                                    in.recovery_flushRangeHeadPtr,
                                    in.recovery_flushRangeTailPtr,
                                    in.recovery_flushAllInsns, opPtr);
    }

    // ReplayQueue.sv:682 DependsOnDivider; source C is used only by FP operations.
    LLMCPP_HELPER bool DependsOnDivider(uint32_t src, uint8_t dst, bool useSrcC) {
      const uint8_t dstReg = ReplayQueue_io::mulDivUnit_divPendingDst_t::phyDstRegNum(dst);
      return rsd::pk::OpSrc::phySrcRegNumA(src) == dstReg ||
             rsd::pk::OpSrc::phySrcRegNumB(src) == dstReg ||
             (useSrcC && rsd::pk::OpSrc::phySrcRegNumC(src) == dstReg);
    }

    // ReplayQueue.sv:210-242 and 514: an allocated, unfinished MSHR blocks its load/Zaamo.
    template <class V>
    LLMCPP_HELPER bool MSHRBlocks(const In& in, const V& data) {
      using T = ReplayQueue_io::port_memReplayData_t;
      const uint8_t opType = T::memOpInfo_opType(data);
      if ((opType != MEM_MOP_TYPE_LOAD && opType != MEM_MOP_TYPE_ZAAMO) ||
          !T::hasAllocatedMSHR(data)) return false;
      const uint8_t id = T::mshrID(data);
      const bool valid = id == 0 ? in.mshr_mshrValid_0 : in.mshr_mshrValid_1;
      const uint8_t phase = id == 0 ? in.mshr_mshrPhase_0 : in.mshr_mshrPhase_1;
      return valid && phase < MSHR_PHASE_MISS_WRITE_CACHE_REQUEST;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 15 outputs:
    //   ctrl_isStageStallUpper port_complexReplayData_0 port_complexReplayEntry port_fpReplayData_0
    //   port_fpReplayEntry port_intReplayData_0 port_intReplayData_1 port_intReplayEntry_0 port_intReplayEntry_1
    //   port_memReplayData_0 port_memReplayData_1 port_memReplayEntry_0 port_memReplayEntry_1 port_replay
    //   recovery_replayQueueFlushedOpExist
    out.ctrl_isStageStallUpper = q.replayReg ||
        (q.count >= rsd_cfg::REPLAY_QUEUE_ENTRY_NUM - rsd_cfg::ISSUE_QUEUE_MEM_LATENCY);
    out.port_complexReplayData_0 = q.replayEntryReg.complexData;
    out.port_complexReplayEntry = q.replayComplexValid;
    out.port_fpReplayData_0 = q.replayEntryReg.fpData;
    out.port_fpReplayEntry = q.replayFPValid;
    out.port_intReplayData_0 = q.replayEntryReg.intData0;
    out.port_intReplayData_1 = q.replayEntryReg.intData1;
    out.port_intReplayEntry_0 = q.replayIntValid0;
    out.port_intReplayEntry_1 = q.replayIntValid1;
    out.port_memReplayData_0 = q.replayEntryReg.memData0;
    out.port_memReplayData_1 = q.replayEntryReg.memData1;
    out.port_memReplayEntry_0 = q.replayMemValid0;
    out.port_memReplayEntry_1 = q.replayMemValid1;
    out.port_replay = q.replayReg;
    out.recovery_replayQueueFlushedOpExist = q.canBeFlushedEntryCount != 0;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const Q::Entry& replayEntryOut = q.replayQueue[q.headPtr];
    const bool reset = in.port_rst;
    const bool validInt0 = ValidAt(q.intValid0, q.headPtr);
    const bool validInt1 = ValidAt(q.intValid1, q.headPtr);
    const bool validComplex = ValidAt(q.complexValid, q.headPtr);
    const bool validMem0 = ValidAt(q.memValid0, q.headPtr);
    const bool validMem1 = ValidAt(q.memValid1, q.headPtr);
    const bool validFP = ValidAt(q.fpValid, q.headPtr);

    // ReplayQueue.sv:196 validInstCount counts rows containing at least one valid lane.
    const bool replayEntryValidOut = !reset &&
        (validInt0 || validInt1 || validComplex || validMem0 || validMem1 || validFP);

    // ReplayQueue.sv:387 flush detection for the asynchronous RAM read row.
    bool flushInt[rsd_cfg::INT_ISSUE_WIDTH];
    bool flushMem[rsd_cfg::MEM_ISSUE_WIDTH];
    bool flushComplex[rsd_cfg::COMPLEX_ISSUE_WIDTH];
    bool flushFP[rsd_cfg::FP_ISSUE_WIDTH];
    using IntT = ReplayQueue_io::port_intReplayData_t;
    using ComplexT = ReplayQueue_io::port_complexReplayData_t;
    using MemT = ReplayQueue_io::port_memReplayData_t;
    using FPT = ReplayQueue_io::port_fpReplayData_t;
    for (unsigned i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; i++) {
      const auto& data = i == 0 ? replayEntryOut.intData0 : replayEntryOut.intData1;
      flushInt[i] = Flushed(in, q, IntT::activeListPtr(data));
    }
    for (unsigned i = 0; i < rsd_cfg::COMPLEX_ISSUE_WIDTH; i++)
      flushComplex[i] = Flushed(in, q, ComplexT::activeListPtr(replayEntryOut.complexData));
    for (unsigned i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; i++) {
      const auto& data = i == 0 ? replayEntryOut.memData0 : replayEntryOut.memData1;
      flushMem[i] = Flushed(in, q, MemT::activeListPtr(data));
    }
    for (unsigned i = 0; i < rsd_cfg::FP_ISSUE_WIDTH; i++)
      flushFP[i] = Flushed(in, q, FPT::activeListPtr(replayEntryOut.fpData));

    // ReplayQueue.sv:265-296 and 451: only a row with a valid input lane is pushed.
    const bool replayEntryValidIn = !reset &&
        (in.port_intRecordEntry_0 || in.port_intRecordEntry_1 ||
         in.port_complexRecordEntry || in.port_memRecordEntry_0 ||
         in.port_memRecordEntry_1 || in.port_fpRecordEntry);
    const bool pushEntry = replayEntryValidIn && q.count < rsd_cfg::REPLAY_QUEUE_ENTRY_NUM;

    if (pushEntry) {
      auto& recordData = d.replayQueue.at(q.tailPtr);
      recordData.intData0 = in.port_intRecordData_0;
      recordData.intData1 = in.port_intRecordData_1;
      IntT::set_elp(recordData.intData0, 0);
      IntT::set_nextELP(recordData.intData0, 0);
      IntT::set_elp(recordData.intData1, 0);
      IntT::set_nextELP(recordData.intData1, 0);
      recordData.complexData = in.port_complexRecordData_0;
      recordData.memData0 = in.port_memRecordData_0;
      recordData.memData1 = in.port_memRecordData_1;
      MemT::set_elp(recordData.memData0, 0);
      MemT::set_elp(recordData.memData1, 0);
      recordData.fpData = in.port_fpRecordData_0;
      recordData.replayInterval = q.intervalIn;

      SetValidAt(d.intValid0, q.tailPtr, in.port_intRecordEntry_0);
      SetValidAt(d.intValid1, q.tailPtr, in.port_intRecordEntry_1);
      SetValidAt(d.complexValid, q.tailPtr, in.port_complexRecordEntry);
      SetValidAt(d.memValid0, q.tailPtr, in.port_memRecordEntry_0);
      SetValidAt(d.memValid1, q.tailPtr, in.port_memRecordEntry_1);
      SetValidAt(d.fpValid, q.tailPtr, in.port_fpRecordEntry);
    }

    // ReplayQueue.sv:494 the head is delayed, then held for memory and independent dividers.
    bool popEntry = !reset && q.count != 0 &&
                    q.intervalCount >= replayEntryOut.replayInterval;
    if (popEntry && replayEntryValidOut) {
      if ((validMem0 && !flushMem[0] && MSHRBlocks(in, replayEntryOut.memData0)) ||
          (validMem1 && !flushMem[1] && MSHRBlocks(in, replayEntryOut.memData1)))
        popEntry = false;

      // FENCE.I occupies memory lane zero until cache flush completion.
      if (validMem0 && !flushMem[0] &&
          MemT::memOpInfo_opType(replayEntryOut.memData0) == MEM_MOP_TYPE_FENCE &&
          MemT::memOpInfo_isFenceI(replayEntryOut.memData0) &&
          !in.cacheFlush_cacheFlushComplete)
        popEntry = false;

      const uint8_t divDst = in.mulDivUnit_divPendingDst_0;
      if (popEntry && in.mulDivUnit_divBusy &&
          ReplayQueue_io::mulDivUnit_divPendingDst_t::writeReg(divDst)) {
        if ((validInt0 && !flushInt[0] && DependsOnDivider(IntT::opSrc(replayEntryOut.intData0), divDst, false)) ||
            (validInt1 && !flushInt[1] && DependsOnDivider(IntT::opSrc(replayEntryOut.intData1), divDst, false)) ||
            (validComplex && !flushComplex[0] && DependsOnDivider(ComplexT::opSrc(replayEntryOut.complexData), divDst, false)) ||
            (validMem0 && !flushMem[0] && DependsOnDivider(MemT::opSrc(replayEntryOut.memData0), divDst, false)) ||
            (validMem1 && !flushMem[1] && DependsOnDivider(MemT::opSrc(replayEntryOut.memData1), divDst, false)) ||
            (validFP && !flushFP[0] && DependsOnDivider(FPT::opSrc(replayEntryOut.fpData), divDst, true)))
          popEntry = false;
      }

      const uint8_t fpDst = in.fpDivSqrtUnit_pendingDst_0;
      if (popEntry && in.fpDivSqrtUnit_Busy &&
          ReplayQueue_io::fpDivSqrtUnit_pendingDst_t::writeReg(fpDst)) {
        if ((validMem0 && !flushMem[0] && DependsOnDivider(MemT::opSrc(replayEntryOut.memData0), fpDst, false)) ||
            (validMem1 && !flushMem[1] && DependsOnDivider(MemT::opSrc(replayEntryOut.memData1), fpDst, false)) ||
            (validFP && !flushFP[0] && DependsOnDivider(FPT::opSrc(replayEntryOut.fpData), fpDst, true)))
          popEntry = false;
      }
    }

    // Primitives/Queue.sv QueuePointerWithEntryCount: push precedes pop in nextCount.
    if (reset) {
      d.headPtr = 0;
      d.tailPtr = 0;
      d.count = 0;
    }
    else {
      if (pushEntry) {
        d.tailPtr = q.tailPtr == rsd_cfg::REPLAY_QUEUE_ENTRY_NUM - 1 ? 0 : q.tailPtr + 1;
        d.count = q.count + 1;
      }
      if (popEntry) {
        d.headPtr = q.headPtr == rsd_cfg::REPLAY_QUEUE_ENTRY_NUM - 1 ? 0 : q.headPtr + 1;
        d.count = pushEntry ? q.count : q.count - 1;
      }
    }

    if (reset) d.validInstCount = 0;
    else {
      uint32_t nextValidInstCount = q.validInstCount;
      if (pushEntry) nextValidInstCount++;
      if (popEntry && replayEntryValidOut) nextValidInstCount--;
      d.validInstCount = nextValidInstCount;
    }

    // ReplayQueue.sv:245 the two interval counters saturate at the maximum latency.
    if (reset) {
      d.intervalIn = 0;
      d.intervalCount = 0;
    }
    else {
      d.intervalIn = pushEntry ? 0 :
          (q.intervalIn < rsd_cfg::ISSUE_QUEUE_FP_LATENCY ? q.intervalIn + 1 : q.intervalIn);
      d.intervalCount = popEntry ? 0 :
          (q.intervalCount < rsd_cfg::ISSUE_QUEUE_FP_LATENCY ? q.intervalCount + 1 : q.intervalCount);
    }

    // ReplayQueue.sv:168 and 599 registered replay outputs. Reset clears only
    // int/complex/mem valids and replayReg; payload and FP valid retain their state.
    if (reset) {
      d.replayIntValid0 = 0;
      d.replayIntValid1 = 0;
      d.replayComplexValid = 0;
      d.replayMemValid0 = 0;
      d.replayMemValid1 = 0;
      d.replayReg = 0;
    }
    else {
      d.replayEntryReg.intData0 = replayEntryOut.intData0;
      d.replayEntryReg.intData1 = replayEntryOut.intData1;
      IntT::set_elp(d.replayEntryReg.intData0, 0);
      IntT::set_nextELP(d.replayEntryReg.intData0, 0);
      IntT::set_elp(d.replayEntryReg.intData1, 0);
      IntT::set_nextELP(d.replayEntryReg.intData1, 0);
      d.replayEntryReg.complexData = replayEntryOut.complexData;
      d.replayEntryReg.memData0 = replayEntryOut.memData0;
      d.replayEntryReg.memData1 = replayEntryOut.memData1;
      MemT::set_elp(d.replayEntryReg.memData0, 0);
      MemT::set_elp(d.replayEntryReg.memData1, 0);
      d.replayEntryReg.fpData = replayEntryOut.fpData;
      d.replayEntryReg.replayInterval = replayEntryOut.replayInterval;
      d.replayIntValid0 = popEntry && validInt0 && !flushInt[0];
      d.replayIntValid1 = popEntry && validInt1 && !flushInt[1];
      d.replayComplexValid = popEntry && validComplex && !flushComplex[0];
      d.replayMemValid0 = popEntry && validMem0 && !flushMem[0];
      d.replayMemValid1 = popEntry && validMem1 && !flushMem[1];
      d.replayFPValid = popEntry && validFP && !flushFP[0];
      d.replayReg = popEntry && replayEntryValidOut;
    }

    // ReplayQueue.sv:663 recovery capture has priority over replay-based countdown.
    if (reset) d.canBeFlushedEntryCount = 0;
    else if (in.recovery_toRecoveryPhase) {
      d.canBeFlushedEntryCount = q.count;
      d.flushRangeHeadPtr = in.recovery_flushRangeHeadPtr;
      d.flushRangeTailPtr = in.recovery_flushRangeTailPtr;
      d.flushAllInsns = in.recovery_flushAllInsns;
    }
    else if (q.canBeFlushedEntryCount > 0 && q.replayReg)
      d.canBeFlushedEntryCount = q.canBeFlushedEntryCount - 1;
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
