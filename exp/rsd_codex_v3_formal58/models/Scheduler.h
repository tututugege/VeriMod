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
    using EntryMask = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM>;
    EntryMask notIssued{};
    EntryMask isInt{}, isLoad{}, isStore{}, isComplex{}, isDiv{}, isFP{}, isFPDivSqrt{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    Q::EntryMask selectedVector{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Scheduler: state emits integer and memory requests, phase 0 forwards dispatch,
    // phase 1 gates complex and FP requests, and phase 2 forwards issue selections.
    using EntryMask = Q::EntryMask;
    using SchedulerData = Scheduler_io::port_writeSchedulerData_t;
    using SrcTag = Scheduler_io::wakeupSelect_writeSrcTag_t;
    using DstTag = Scheduler_io::wakeupSelect_writeDstTag_t;

    // Decoder/MicroOp.sv:50 encodes the operation type and subtype.
    static constexpr unsigned MOP_TYPE_COMPLEX = 1, MOP_TYPE_MEM = 2, MOP_TYPE_FP = 3;
    static constexpr unsigned MEM_MOP_TYPE_STORE = 1, COMPLEX_MOP_TYPE_DIV = 1;
    static constexpr unsigned FP_MOP_TYPE_DIV = 2, FP_MOP_TYPE_SQRT = 3;

    // Scheduler/Scheduler.sv:207 dispatch information and scheduler tags.
    template <class PackedData, class PackedSrcTag, class PackedDstTag>
    LLMCPP_HELPER void dispatch(uint8_t write, const PackedData& data,
                                uint8_t& load, uint8_t& store,
                                PackedSrcTag& src, PackedDstTag& dst) {
        const bool memory = write && SchedulerData::opType(data) == MOP_TYPE_MEM;
        store = memory && SchedulerData::opSubType_memType(data) == MEM_MOP_TYPE_STORE;
        load = memory && !store;

        src = 0;
        dst = 0;
        const auto validA = SchedulerData::srcRegValidA(data);
        const auto validB = SchedulerData::srcRegValidB(data);
        const auto validC = SchedulerData::srcRegValidC(data);
        SrcTag::set_regTag_0_valid(src, validA);
        SrcTag::set_regTag_1_valid(src, validB);
        SrcTag::set_regTag_2_valid(src, validC);
        SrcTag::set_regTag_0_num(src, SchedulerData::opSrc_phySrcRegNumA(data));
        SrcTag::set_regTag_1_num(src, SchedulerData::opSrc_phySrcRegNumB(data));
        SrcTag::set_regTag_2_num(src, SchedulerData::opSrc_phySrcRegNumC(data));
        SrcTag::set_regPtr_0_valid(src, validA);
        SrcTag::set_regPtr_1_valid(src, validB);
        SrcTag::set_regPtr_2_valid(src, validC);
        SrcTag::set_regPtr_0_ptr(src, SchedulerData::srcPtrRegA(data));
        SrcTag::set_regPtr_1_ptr(src, SchedulerData::srcPtrRegB(data));
        SrcTag::set_regPtr_2_ptr(src, SchedulerData::srcPtrRegC(data));
        DstTag::set_regTag_valid(dst, SchedulerData::opDst_writeReg(data));
        DstTag::set_regTag_num(dst, SchedulerData::opDst_phyDstRegNum(data));
    }

    // Scheduler/Scheduler.sv:64 record the dispatched operation class.
    LLMCPP_HELPER void recordDispatch(D& d, bool write, unsigned ptr, uint64_t data) {
        if (!write) return;
        const EntryMask bit = EntryMask{1} << ptr;
        const auto type = SchedulerData::opType(data);
        const auto subtype = SchedulerData::opSubType(data);
        const bool memory = type == MOP_TYPE_MEM;
        const bool store = memory && subtype == MEM_MOP_TYPE_STORE;
        const bool complex = type == MOP_TYPE_COMPLEX;
        const bool fp = type == MOP_TYPE_FP;

        const auto setEntry = [bit](EntryMask& mask, bool value) {
            mask = (mask & ~bit) | (value ? bit : 0);
        };
        d.notIssued |= bit;
        setEntry(d.isInt, !memory && !complex && !fp);
        setEntry(d.isLoad, memory && !store);
        setEntry(d.isStore, store);
        setEntry(d.isComplex, complex);
        setEntry(d.isDiv, complex && subtype == COMPLEX_MOP_TYPE_DIV);
        setEntry(d.isFP, fp);
        setEntry(d.isFPDivSqrt, fp && (subtype == FP_MOP_TYPE_DIV || subtype == FP_MOP_TYPE_SQRT));
    }

    // Scheduler/Scheduler.sv:295 exposes the issue requests as individual ports.
    LLMCPP_HELPER void issueRequests(EntryMask mask, auto&... req) {
        unsigned i = 0;
        ((req = (mask >> i++) & 1u), ...);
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
    out.recovery_notIssued = q.notIssued;
    out.wakeupSelect_notIssued = q.notIssued;
    issueRequests(q.notIssued & q.isInt,
                  out.wakeupSelect_intIssueReq_0, out.wakeupSelect_intIssueReq_1, out.wakeupSelect_intIssueReq_2,
                  out.wakeupSelect_intIssueReq_3, out.wakeupSelect_intIssueReq_4, out.wakeupSelect_intIssueReq_5,
                  out.wakeupSelect_intIssueReq_6, out.wakeupSelect_intIssueReq_7, out.wakeupSelect_intIssueReq_8,
                  out.wakeupSelect_intIssueReq_9, out.wakeupSelect_intIssueReq_10, out.wakeupSelect_intIssueReq_11,
                  out.wakeupSelect_intIssueReq_12, out.wakeupSelect_intIssueReq_13, out.wakeupSelect_intIssueReq_14,
                  out.wakeupSelect_intIssueReq_15);
    issueRequests(q.notIssued & q.isLoad,
                  out.wakeupSelect_loadIssueReq_0, out.wakeupSelect_loadIssueReq_1, out.wakeupSelect_loadIssueReq_2,
                  out.wakeupSelect_loadIssueReq_3, out.wakeupSelect_loadIssueReq_4, out.wakeupSelect_loadIssueReq_5,
                  out.wakeupSelect_loadIssueReq_6, out.wakeupSelect_loadIssueReq_7, out.wakeupSelect_loadIssueReq_8,
                  out.wakeupSelect_loadIssueReq_9, out.wakeupSelect_loadIssueReq_10, out.wakeupSelect_loadIssueReq_11,
                  out.wakeupSelect_loadIssueReq_12, out.wakeupSelect_loadIssueReq_13, out.wakeupSelect_loadIssueReq_14,
                  out.wakeupSelect_loadIssueReq_15);
    issueRequests(q.notIssued & q.isStore,
                  out.wakeupSelect_storeIssueReq_0, out.wakeupSelect_storeIssueReq_1, out.wakeupSelect_storeIssueReq_2,
                  out.wakeupSelect_storeIssueReq_3, out.wakeupSelect_storeIssueReq_4, out.wakeupSelect_storeIssueReq_5,
                  out.wakeupSelect_storeIssueReq_6, out.wakeupSelect_storeIssueReq_7, out.wakeupSelect_storeIssueReq_8,
                  out.wakeupSelect_storeIssueReq_9, out.wakeupSelect_storeIssueReq_10, out.wakeupSelect_storeIssueReq_11,
                  out.wakeupSelect_storeIssueReq_12, out.wakeupSelect_storeIssueReq_13, out.wakeupSelect_storeIssueReq_14,
                  out.wakeupSelect_storeIssueReq_15);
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
    dispatch(in.port_write_0, in.port_writeSchedulerData_0,
             out.wakeupSelect_dispatchLoad_0, out.wakeupSelect_dispatchStore_0,
             out.wakeupSelect_writeSrcTag_0, out.wakeupSelect_writeDstTag_0);
    dispatch(in.port_write_1, in.port_writeSchedulerData_1,
             out.wakeupSelect_dispatchLoad_1, out.wakeupSelect_dispatchStore_1,
             out.wakeupSelect_writeSrcTag_1, out.wakeupSelect_writeDstTag_1);

    out.wakeupSelect_memDependencyPred_0 = in.port_memDependencyPred_0;
    out.wakeupSelect_memDependencyPred_1 = in.port_memDependencyPred_1;
    out.wakeupSelect_writePtr_0 = in.port_writePtr_0;
    out.wakeupSelect_writePtr_1 = in.port_writePtr_1;
    out.wakeupSelect_write_0 = in.port_write_0;
    out.wakeupSelect_write_1 = in.port_write_1;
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
    out.wakeupSelect_stall = in.port_stall;
    const EntryMask complexReq = q.notIssued & q.isComplex
                                & ~(in.mulDivUnit_divFree ? 0 : q.isDiv);
    const EntryMask fpReq = q.notIssued & q.isFP
                           & ~(in.fpDivSqrtUnit_Free ? 0 : q.isFPDivSqrt);
    issueRequests(complexReq,
                  out.wakeupSelect_complexIssueReq_0, out.wakeupSelect_complexIssueReq_1, out.wakeupSelect_complexIssueReq_2,
                  out.wakeupSelect_complexIssueReq_3, out.wakeupSelect_complexIssueReq_4, out.wakeupSelect_complexIssueReq_5,
                  out.wakeupSelect_complexIssueReq_6, out.wakeupSelect_complexIssueReq_7, out.wakeupSelect_complexIssueReq_8,
                  out.wakeupSelect_complexIssueReq_9, out.wakeupSelect_complexIssueReq_10, out.wakeupSelect_complexIssueReq_11,
                  out.wakeupSelect_complexIssueReq_12, out.wakeupSelect_complexIssueReq_13, out.wakeupSelect_complexIssueReq_14,
                  out.wakeupSelect_complexIssueReq_15);
    issueRequests(fpReq,
                  out.wakeupSelect_fpIssueReq_0, out.wakeupSelect_fpIssueReq_1, out.wakeupSelect_fpIssueReq_2,
                  out.wakeupSelect_fpIssueReq_3, out.wakeupSelect_fpIssueReq_4, out.wakeupSelect_fpIssueReq_5,
                  out.wakeupSelect_fpIssueReq_6, out.wakeupSelect_fpIssueReq_7, out.wakeupSelect_fpIssueReq_8,
                  out.wakeupSelect_fpIssueReq_9, out.wakeupSelect_fpIssueReq_10, out.wakeupSelect_fpIssueReq_11,
                  out.wakeupSelect_fpIssueReq_12, out.wakeupSelect_fpIssueReq_13, out.wakeupSelect_fpIssueReq_14,
                  out.wakeupSelect_fpIssueReq_15);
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
    const bool issue = !in.port_stall;
    out.port_selected_0 = issue && in.wakeupSelect_selected_0;
    out.port_selected_1 = issue && in.wakeupSelect_selected_1;
    out.port_selected_2 = issue && in.wakeupSelect_selected_2;
    out.port_selected_3 = issue && in.wakeupSelect_selected_3;
    out.port_selected_4 = issue && in.wakeupSelect_selected_4;
    out.port_selected_5 = issue && in.wakeupSelect_selected_5;
    out.port_selectedPtr_0 = in.wakeupSelect_selectedPtr_0;
    out.port_selectedPtr_1 = in.wakeupSelect_selectedPtr_1;
    out.port_selectedPtr_2 = in.wakeupSelect_selectedPtr_2;
    out.port_selectedPtr_3 = in.wakeupSelect_selectedPtr_3;
    out.port_selectedPtr_4 = in.wakeupSelect_selectedPtr_4;
    out.port_selectedPtr_5 = in.wakeupSelect_selectedPtr_5;
    t.selectedVector = issue ? (in.wakeupSelect_selectedVector_0 | in.wakeupSelect_selectedVector_1 |
                                in.wakeupSelect_selectedVector_2 | in.wakeupSelect_selectedVector_3 |
                                in.wakeupSelect_selectedVector_4 | in.wakeupSelect_selectedVector_5) : 0;
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
        d.notIssued = 0;
        return;
    }
    // Later dispatch lanes win on a shared pointer. Issue and recovery clear validity last.
    recordDispatch(d, in.port_write_0, in.port_writePtr_0, in.port_writeSchedulerData_0);
    recordDispatch(d, in.port_write_1, in.port_writePtr_1, in.port_writeSchedulerData_1);
    d.notIssued &= ~(t.selectedVector | in.recovery_flushIQ_Entry);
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
