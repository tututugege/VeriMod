// Scheduler model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module Scheduler, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/Scheduler_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/Scheduler_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/Scheduler_io.h"
struct Scheduler {
  using In = Scheduler_In; using Out = Scheduler_Out; using Care = Scheduler_Care; using Out_S = Scheduler_Out_S;
  using In_0 = Scheduler_In_0; using Out_0 = Scheduler_Out_0;
  using In_1 = Scheduler_In_1; using Out_1 = Scheduler_Out_1;
  using In_2 = Scheduler_In_2; using Out_2 = Scheduler_Out_2;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using IssueQueueOneHotPath = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM>;
      IssueQueueOneHotPath notIssued{};
      IssueQueueOneHotPath isInt{}, isComplex{}, isDiv{}, isLoad{}, isStore{};
      IssueQueueOneHotPath isFP{}, isFPDivSqrt{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::IssueQueueOneHotPath writeMask{}, selectedVector{};
      Q::IssueQueueOneHotPath isInt{}, isComplex{}, isDiv{}, isLoad{}, isStore{};
      Q::IssueQueueOneHotPath isFP{}, isFPDivSqrt{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Scheduler: state exposes occupancy and plain requests; phase 0 forwards
    // dispatch, phase 1 gates divider requests, and phase 2 returns selections.
    using IssueQueueOneHotPath = Q::IssueQueueOneHotPath;
    using SchedulerEntry = Scheduler_io::port_writeSchedulerData_t;

    // MicroOp.sv:52 Operation and subtype encodings.
    enum : uint8_t {
      MOP_TYPE_COMPLEX = 1, MOP_TYPE_MEM = 2, MOP_TYPE_FP = 3,
      MEM_MOP_TYPE_STORE = 1, COMPLEX_MOP_TYPE_DIV = 1,
      FP_MOP_TYPE_DIV = 2, FP_MOP_TYPE_SQRT = 3
    };

    // Scheduler.sv:74 Decode the new entry flags for this dispatch lane.
    LLMCPP_HELPER void dispatchEntry(Tmp& t, unsigned writePtr, uint8_t opType,
                                    uint8_t subType, bool dispatchLoad, bool dispatchStore) {
      const IssueQueueOneHotPath entry = uint64_t{1} << writePtr;
      const bool isComplex = opType == MOP_TYPE_COMPLEX;
      const bool isFP = opType == MOP_TYPE_FP;
      const auto replace = [entry](IssueQueueOneHotPath& mask, bool flag) {
        mask = (mask & ~entry) | (flag ? entry : 0);
      };
      // A later dispatch lane wins if both lanes write the same slot.
      t.writeMask |= entry;
      replace(t.isInt, !isComplex && !isFP && opType != MOP_TYPE_MEM);
      replace(t.isComplex, isComplex);
      replace(t.isDiv, isComplex && subType == COMPLEX_MOP_TYPE_DIV);
      replace(t.isLoad, dispatchLoad);
      replace(t.isStore, dispatchStore);
      replace(t.isFP, isFP);
      replace(t.isFPDivSqrt, isFP && (subType == FP_MOP_TYPE_DIV || subType == FP_MOP_TYPE_SQRT));
    }

    // Scheduler.sv:236 Build the register tags and matrix pointers, even on idle lanes.
    template<class Data, class SrcTag, class DstTag>
    LLMCPP_HELPER void writeTags(const Data& data, SrcTag& srcTag, DstTag& dstTag) {
      using Src = Scheduler_io::wakeupSelect_writeSrcTag_t;
      using Dst = Scheduler_io::wakeupSelect_writeDstTag_t;
      const auto validA = SchedulerEntry::srcRegValidA(data);
      const auto validB = SchedulerEntry::srcRegValidB(data);
      const auto validC = SchedulerEntry::srcRegValidC(data);
      srcTag = {};
      Src::set_regTag_0_valid(srcTag, validA);
      Src::set_regTag_1_valid(srcTag, validB);
      Src::set_regTag_2_valid(srcTag, validC);
      Src::set_regTag_0_num(srcTag, SchedulerEntry::opSrc_phySrcRegNumA(data));
      Src::set_regTag_1_num(srcTag, SchedulerEntry::opSrc_phySrcRegNumB(data));
      Src::set_regTag_2_num(srcTag, SchedulerEntry::opSrc_phySrcRegNumC(data));
      Src::set_regPtr_0_valid(srcTag, validA);
      Src::set_regPtr_1_valid(srcTag, validB);
      Src::set_regPtr_2_valid(srcTag, validC);
      Src::set_regPtr_0_ptr(srcTag, SchedulerEntry::srcPtrRegA(data));
      Src::set_regPtr_1_ptr(srcTag, SchedulerEntry::srcPtrRegB(data));
      Src::set_regPtr_2_ptr(srcTag, SchedulerEntry::srcPtrRegC(data));
      dstTag = {};
      Dst::set_regTag_valid(dstTag, SchedulerEntry::opDst_writeReg(data));
      Dst::set_regTag_num(dstTag, SchedulerEntry::opDst_phyDstRegNum(data));
    }

    // Scheduler.sv:193 Forward dispatch metadata and mark writes to the load/store pipes.
    template<class Data, class Pred, class Ptr, class Flag, class SrcTag, class DstTag>
    LLMCPP_HELPER void dispatchLane(const Data& data, Pred pred, Ptr ptr, Flag write, bool reset,
                                   Tmp& t, Pred& memDependencyPred, Ptr& writePtr, Flag& writeOut,
                                   Flag& dispatchLoad, Flag& dispatchStore, SrcTag& srcTag, DstTag& dstTag) {
      memDependencyPred = pred;
      writePtr = ptr;
      writeOut = write;
      dispatchLoad = dispatchStore = 0;
      if (write) {
        const auto opType = SchedulerEntry::opType(data);
        const auto subType = SchedulerEntry::opSubType(data);
        const bool isMem = opType == MOP_TYPE_MEM;
        dispatchStore = isMem && subType == MEM_MOP_TYPE_STORE;
        dispatchLoad = isMem && subType != MEM_MOP_TYPE_STORE;
        if (!reset) dispatchEntry(t, ptr, opType, subType, dispatchLoad, dispatchStore);
      }
      writeTags(data, srcTag, dstTag);
    }

    // Scheduler.sv:287 Emit one issue request per slot from its pipe's mask.
    template<class... Req>
    LLMCPP_HELPER void writeIssueReq(IssueQueueOneHotPath mask, Req&... req) {
      static_assert(sizeof...(Req) == rsd_cfg::ISSUE_QUEUE_ENTRY_NUM);
      ((req = mask & 1u, mask >>= 1), ...);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 50 outputs:
    //   recovery_notIssued wakeupSelect_intIssueReq_0 wakeupSelect_intIssueReq_1 wakeupSelect_intIssueReq_10
    //   wakeupSelect_intIssueReq_11 wakeupSelect_intIssueReq_12 wakeupSelect_intIssueReq_13
    //   wakeupSelect_intIssueReq_14 wakeupSelect_intIssueReq_15 wakeupSelect_intIssueReq_2
    //   wakeupSelect_intIssueReq_3 wakeupSelect_intIssueReq_4 wakeupSelect_intIssueReq_5 wakeupSelect_intIssueReq_6
    //   wakeupSelect_intIssueReq_7 wakeupSelect_intIssueReq_8 wakeupSelect_intIssueReq_9 wakeupSelect_loadIssueReq_0
    //   wakeupSelect_loadIssueReq_1 wakeupSelect_loadIssueReq_10 wakeupSelect_loadIssueReq_11
    //   wakeupSelect_loadIssueReq_12 wakeupSelect_loadIssueReq_13 wakeupSelect_loadIssueReq_14
    //   wakeupSelect_loadIssueReq_15 wakeupSelect_loadIssueReq_2 wakeupSelect_loadIssueReq_3
    //   wakeupSelect_loadIssueReq_4 wakeupSelect_loadIssueReq_5 wakeupSelect_loadIssueReq_6
    //   wakeupSelect_loadIssueReq_7 wakeupSelect_loadIssueReq_8 wakeupSelect_loadIssueReq_9 wakeupSelect_notIssued
    //   wakeupSelect_storeIssueReq_0 wakeupSelect_storeIssueReq_1 wakeupSelect_storeIssueReq_10
    //   wakeupSelect_storeIssueReq_11 wakeupSelect_storeIssueReq_12 wakeupSelect_storeIssueReq_13
    //   wakeupSelect_storeIssueReq_14 wakeupSelect_storeIssueReq_15 wakeupSelect_storeIssueReq_2
    //   wakeupSelect_storeIssueReq_3 wakeupSelect_storeIssueReq_4 wakeupSelect_storeIssueReq_5
    //   wakeupSelect_storeIssueReq_6 wakeupSelect_storeIssueReq_7 wakeupSelect_storeIssueReq_8
    //   wakeupSelect_storeIssueReq_9
    // Scheduler.sv:224,287 Occupancy and request classes independent of divider availability.
    out.recovery_notIssued = out.wakeupSelect_notIssued = q.notIssued;
    writeIssueReq(q.notIssued & q.isInt,
        out.wakeupSelect_intIssueReq_0, out.wakeupSelect_intIssueReq_1,
        out.wakeupSelect_intIssueReq_2, out.wakeupSelect_intIssueReq_3,
        out.wakeupSelect_intIssueReq_4, out.wakeupSelect_intIssueReq_5,
        out.wakeupSelect_intIssueReq_6, out.wakeupSelect_intIssueReq_7,
        out.wakeupSelect_intIssueReq_8, out.wakeupSelect_intIssueReq_9,
        out.wakeupSelect_intIssueReq_10, out.wakeupSelect_intIssueReq_11,
        out.wakeupSelect_intIssueReq_12, out.wakeupSelect_intIssueReq_13,
        out.wakeupSelect_intIssueReq_14, out.wakeupSelect_intIssueReq_15);
    writeIssueReq(q.notIssued & q.isLoad,
        out.wakeupSelect_loadIssueReq_0, out.wakeupSelect_loadIssueReq_1,
        out.wakeupSelect_loadIssueReq_2, out.wakeupSelect_loadIssueReq_3,
        out.wakeupSelect_loadIssueReq_4, out.wakeupSelect_loadIssueReq_5,
        out.wakeupSelect_loadIssueReq_6, out.wakeupSelect_loadIssueReq_7,
        out.wakeupSelect_loadIssueReq_8, out.wakeupSelect_loadIssueReq_9,
        out.wakeupSelect_loadIssueReq_10, out.wakeupSelect_loadIssueReq_11,
        out.wakeupSelect_loadIssueReq_12, out.wakeupSelect_loadIssueReq_13,
        out.wakeupSelect_loadIssueReq_14, out.wakeupSelect_loadIssueReq_15);
    writeIssueReq(q.notIssued & q.isStore,
        out.wakeupSelect_storeIssueReq_0, out.wakeupSelect_storeIssueReq_1,
        out.wakeupSelect_storeIssueReq_2, out.wakeupSelect_storeIssueReq_3,
        out.wakeupSelect_storeIssueReq_4, out.wakeupSelect_storeIssueReq_5,
        out.wakeupSelect_storeIssueReq_6, out.wakeupSelect_storeIssueReq_7,
        out.wakeupSelect_storeIssueReq_8, out.wakeupSelect_storeIssueReq_9,
        out.wakeupSelect_storeIssueReq_10, out.wakeupSelect_storeIssueReq_11,
        out.wakeupSelect_storeIssueReq_12, out.wakeupSelect_storeIssueReq_13,
        out.wakeupSelect_storeIssueReq_14, out.wakeupSelect_storeIssueReq_15);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 14 outputs:
    //   wakeupSelect_dispatchLoad_0 wakeupSelect_dispatchLoad_1 wakeupSelect_dispatchStore_0
    //   wakeupSelect_dispatchStore_1 wakeupSelect_memDependencyPred_0 wakeupSelect_memDependencyPred_1
    //   wakeupSelect_writeDstTag_0 wakeupSelect_writeDstTag_1 wakeupSelect_writePtr_0 wakeupSelect_writePtr_1
    //   wakeupSelect_writeSrcTag_0 wakeupSelect_writeSrcTag_1 wakeupSelect_write_0 wakeupSelect_write_1
    //   inputs that become readable at this phase (10):
    //     port_memDependencyPred_0 port_memDependencyPred_1 port_rst port_writePtr_0 port_writePtr_1
    //     port_writeSchedulerData_0 port_writeSchedulerData_1 port_write_0 port_write_1 recovery_toRecoveryPhase
    static_assert(rsd_cfg::DISPATCH_WIDTH == 2);
    dispatchLane(in.port_writeSchedulerData_0, in.port_memDependencyPred_0,
        in.port_writePtr_0, in.port_write_0, in.port_rst, t,
        out.wakeupSelect_memDependencyPred_0, out.wakeupSelect_writePtr_0,
        out.wakeupSelect_write_0, out.wakeupSelect_dispatchLoad_0, out.wakeupSelect_dispatchStore_0,
        out.wakeupSelect_writeSrcTag_0, out.wakeupSelect_writeDstTag_0);
    dispatchLane(in.port_writeSchedulerData_1, in.port_memDependencyPred_1,
        in.port_writePtr_1, in.port_write_1, in.port_rst, t,
        out.wakeupSelect_memDependencyPred_1, out.wakeupSelect_writePtr_1,
        out.wakeupSelect_write_1, out.wakeupSelect_dispatchLoad_1, out.wakeupSelect_dispatchStore_1,
        out.wakeupSelect_writeSrcTag_1, out.wakeupSelect_writeDstTag_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 33 outputs:
    //   wakeupSelect_complexIssueReq_0 wakeupSelect_complexIssueReq_1 wakeupSelect_complexIssueReq_10
    //   wakeupSelect_complexIssueReq_11 wakeupSelect_complexIssueReq_12 wakeupSelect_complexIssueReq_13
    //   wakeupSelect_complexIssueReq_14 wakeupSelect_complexIssueReq_15 wakeupSelect_complexIssueReq_2
    //   wakeupSelect_complexIssueReq_3 wakeupSelect_complexIssueReq_4 wakeupSelect_complexIssueReq_5
    //   wakeupSelect_complexIssueReq_6 wakeupSelect_complexIssueReq_7 wakeupSelect_complexIssueReq_8
    //   wakeupSelect_complexIssueReq_9 wakeupSelect_fpIssueReq_0 wakeupSelect_fpIssueReq_1
    //   wakeupSelect_fpIssueReq_10 wakeupSelect_fpIssueReq_11 wakeupSelect_fpIssueReq_12 wakeupSelect_fpIssueReq_13
    //   wakeupSelect_fpIssueReq_14 wakeupSelect_fpIssueReq_15 wakeupSelect_fpIssueReq_2 wakeupSelect_fpIssueReq_3
    //   wakeupSelect_fpIssueReq_4 wakeupSelect_fpIssueReq_5 wakeupSelect_fpIssueReq_6 wakeupSelect_fpIssueReq_7
    //   wakeupSelect_fpIssueReq_8 wakeupSelect_fpIssueReq_9 wakeupSelect_stall
    //   inputs that become readable at this phase (4):
    //     fpDivSqrtUnit_Free mulDivUnit_divFree port_stall recovery_flushIQ_Entry
    // Scheduler.sv:270 With a busy divider, only its divide/sqrt entries are blocked.
    static_assert(rsd_cfg::MULDIV_ISSUE_WIDTH == 1 && rsd_cfg::FP_ISSUE_WIDTH == 1);
    const auto blockedDiv = in.mulDivUnit_divFree ? 0 : q.isDiv;
    const auto blockedFPDivSqrt = in.fpDivSqrtUnit_Free ? 0 : q.isFPDivSqrt;
    out.wakeupSelect_stall = in.port_stall;
    writeIssueReq(q.notIssued & q.isComplex & ~blockedDiv,
        out.wakeupSelect_complexIssueReq_0, out.wakeupSelect_complexIssueReq_1,
        out.wakeupSelect_complexIssueReq_2, out.wakeupSelect_complexIssueReq_3,
        out.wakeupSelect_complexIssueReq_4, out.wakeupSelect_complexIssueReq_5,
        out.wakeupSelect_complexIssueReq_6, out.wakeupSelect_complexIssueReq_7,
        out.wakeupSelect_complexIssueReq_8, out.wakeupSelect_complexIssueReq_9,
        out.wakeupSelect_complexIssueReq_10, out.wakeupSelect_complexIssueReq_11,
        out.wakeupSelect_complexIssueReq_12, out.wakeupSelect_complexIssueReq_13,
        out.wakeupSelect_complexIssueReq_14, out.wakeupSelect_complexIssueReq_15);
    writeIssueReq(q.notIssued & q.isFP & ~blockedFPDivSqrt,
        out.wakeupSelect_fpIssueReq_0, out.wakeupSelect_fpIssueReq_1,
        out.wakeupSelect_fpIssueReq_2, out.wakeupSelect_fpIssueReq_3,
        out.wakeupSelect_fpIssueReq_4, out.wakeupSelect_fpIssueReq_5,
        out.wakeupSelect_fpIssueReq_6, out.wakeupSelect_fpIssueReq_7,
        out.wakeupSelect_fpIssueReq_8, out.wakeupSelect_fpIssueReq_9,
        out.wakeupSelect_fpIssueReq_10, out.wakeupSelect_fpIssueReq_11,
        out.wakeupSelect_fpIssueReq_12, out.wakeupSelect_fpIssueReq_13,
        out.wakeupSelect_fpIssueReq_14, out.wakeupSelect_fpIssueReq_15);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 12 outputs:
    //   port_selectedPtr_0 port_selectedPtr_1 port_selectedPtr_2 port_selectedPtr_3 port_selectedPtr_4
    //   port_selectedPtr_5 port_selected_0 port_selected_1 port_selected_2 port_selected_3 port_selected_4
    //   port_selected_5
    //   inputs that become readable at this phase (18):
    //     wakeupSelect_selectedPtr_0 wakeupSelect_selectedPtr_1 wakeupSelect_selectedPtr_2
    //     wakeupSelect_selectedPtr_3 wakeupSelect_selectedPtr_4 wakeupSelect_selectedPtr_5
    //     wakeupSelect_selectedVector_0 wakeupSelect_selectedVector_1 wakeupSelect_selectedVector_2
    //     wakeupSelect_selectedVector_3 wakeupSelect_selectedVector_4 wakeupSelect_selectedVector_5
    //     wakeupSelect_selected_0 wakeupSelect_selected_1 wakeupSelect_selected_2 wakeupSelect_selected_3
    //     wakeupSelect_selected_4 wakeupSelect_selected_5
    // Scheduler.sv:308 Stall suppresses issue, but does not change the selected pointers.
    static_assert(rsd_cfg::ISSUE_WIDTH == 6);
    const bool issue = !in.port_stall;
    out.port_selectedPtr_0 = in.wakeupSelect_selectedPtr_0;
    out.port_selectedPtr_1 = in.wakeupSelect_selectedPtr_1;
    out.port_selectedPtr_2 = in.wakeupSelect_selectedPtr_2;
    out.port_selectedPtr_3 = in.wakeupSelect_selectedPtr_3;
    out.port_selectedPtr_4 = in.wakeupSelect_selectedPtr_4;
    out.port_selectedPtr_5 = in.wakeupSelect_selectedPtr_5;
    out.port_selected_0 = issue && in.wakeupSelect_selected_0;
    out.port_selected_1 = issue && in.wakeupSelect_selected_1;
    out.port_selected_2 = issue && in.wakeupSelect_selected_2;
    out.port_selected_3 = issue && in.wakeupSelect_selected_3;
    out.port_selected_4 = issue && in.wakeupSelect_selected_4;
    out.port_selected_5 = issue && in.wakeupSelect_selected_5;
    if (issue) {
      t.selectedVector = in.wakeupSelect_selectedVector_0 | in.wakeupSelect_selectedVector_1 |
                         in.wakeupSelect_selectedVector_2 | in.wakeupSelect_selectedVector_3 |
                         in.wakeupSelect_selectedVector_4 | in.wakeupSelect_selectedVector_5;
    }
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // Scheduler.sv:65 Reset clears occupancy only.
    if (in.port_rst) {
      d.notIssued = 0;
      return;
    }
    if (t.writeMask) {
      const auto keep = ~t.writeMask;
      d.isInt = (q.isInt & keep) | t.isInt;
      d.isComplex = (q.isComplex & keep) | t.isComplex;
      d.isDiv = (q.isDiv & keep) | t.isDiv;
      d.isLoad = (q.isLoad & keep) | t.isLoad;
      d.isStore = (q.isStore & keep) | t.isStore;
      d.isFP = (q.isFP & keep) | t.isFP;
      d.isFPDivSqrt = (q.isFPDivSqrt & keep) | t.isFPDivSqrt;
    }
    // Scheduler.sv:180 Selection and recovery override dispatch for occupancy.
    const auto clear = t.selectedVector | in.recovery_flushIQ_Entry;
    d.notIssued = (q.notIssued | t.writeMask) & ~clear;
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    ph_1(in, q, t, out);
    ph_2(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<Scheduler::In, Scheduler_In> && std::is_same_v<Scheduler::Out, Scheduler_Out> && Scheduler::kFrameV3, "Scheduler: the generated frame was changed");
