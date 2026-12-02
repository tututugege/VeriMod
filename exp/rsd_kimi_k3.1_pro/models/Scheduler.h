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
      IssueQueueOneHotPath isInt{};
      IssueQueueOneHotPath isComplex{};
      IssueQueueOneHotPath isDiv{};
      IssueQueueOneHotPath isLoad{};
      IssueQueueOneHotPath isStore{};
      IssueQueueOneHotPath isFP{};
      IssueQueueOneHotPath isFPDivSqrt{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      struct DispatchInfo {
        bool write{};
        bool dispatchStore{};
        bool dispatchLoad{};
        bool isInt{};
        bool isComplex{};
        bool isDiv{};
        bool isLoad{};
        bool isStore{};
        bool isFP{};
        bool isFPDivSqrt{};
      };
      DispatchInfo dispatch[rsd_cfg::DISPATCH_WIDTH]{};
      uint8_t writePtr[rsd_cfg::DISPATCH_WIDTH]{};
      Q::IssueQueueOneHotPath selectedVector{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Scheduler/Scheduler.sv: registered entry classes feed ph_state/ph_1;
    // ph_0 forms dispatch information and ph_2 returns the wakeup selection.
    using IssueQueueOneHotPath = Q::IssueQueueOneHotPath;

    enum MicroOpTypeCode : uint8_t {
      MOP_TYPE_INT = 0, MOP_TYPE_COMPLEX = 1,
      MOP_TYPE_MEM = 2, MOP_TYPE_FP = 3
    };
    enum MicroOpSubTypeCode : uint8_t {
      COMPLEX_MOP_TYPE_DIV = 1, MEM_MOP_TYPE_STORE = 1,
      FP_MOP_TYPE_DIV = 2, FP_MOP_TYPE_SQRT = 3
    };

    // Scheduler/Scheduler.sv:74 and :193 Classify one dispatched micro-op.
    LLMCPP_HELPER inline Tmp::DispatchInfo Dispatch(
        uint64_t writeSchedulerData, bool write) {
      using Entry = Scheduler_io::port_writeSchedulerData_t;
      Tmp::DispatchInfo info{};
      info.write = write;
      if (!write) return info;

      const uint8_t opType = Entry::opType(writeSchedulerData);
      const uint8_t opSubType = Entry::opSubType(writeSchedulerData);
      if (opType == MOP_TYPE_MEM) {
        if (opSubType == MEM_MOP_TYPE_STORE) {
          info.dispatchStore = true;
          info.isStore = true;
        }
        else {
          info.dispatchLoad = true;
          info.isLoad = true;
        }
      }
      else if (opType == MOP_TYPE_COMPLEX) {
        info.isComplex = true;
        info.isDiv = opSubType == COMPLEX_MOP_TYPE_DIV;
      }
      else if (opType == MOP_TYPE_FP) {
        info.isFP = true;
        info.isFPDivSqrt = opSubType == FP_MOP_TYPE_DIV ||
                           opSubType == FP_MOP_TYPE_SQRT;
      }
      else {
        info.isInt = true;
      }
      return info;
    }

    // Scheduler/Scheduler.sv:250 Pack the destination register tag.
    LLMCPP_HELPER inline uint8_t WriteDstTag(uint64_t writeSchedulerData) {
      using Entry = Scheduler_io::port_writeSchedulerData_t;
      using Tag = Scheduler_io::wakeupSelect_writeDstTag_t;
      uint8_t tag = 0;
      Tag::set_regTag_valid(tag, Entry::opDst_writeReg(writeSchedulerData));
      Tag::set_regTag_num(tag, Entry::opDst_phyDstRegNum(writeSchedulerData));
      return tag;
    }

    // Scheduler/Scheduler.sv:236 Pack source physical-register tags and IQ pointers.
    LLMCPP_HELPER inline uint64_t WriteSrcTag(uint64_t writeSchedulerData) {
      using Entry = Scheduler_io::port_writeSchedulerData_t;
      using Tag = Scheduler_io::wakeupSelect_writeSrcTag_t;
      uint64_t tag = 0;
      Tag::set_regTag_0_valid(tag, Entry::srcRegValidA(writeSchedulerData));
      Tag::set_regTag_1_valid(tag, Entry::srcRegValidB(writeSchedulerData));
      Tag::set_regTag_2_valid(tag, Entry::srcRegValidC(writeSchedulerData));
      Tag::set_regTag_0_num(tag, Entry::opSrc_phySrcRegNumA(writeSchedulerData));
      Tag::set_regTag_1_num(tag, Entry::opSrc_phySrcRegNumB(writeSchedulerData));
      Tag::set_regTag_2_num(tag, Entry::opSrc_phySrcRegNumC(writeSchedulerData));
      Tag::set_regPtr_0_valid(tag, Entry::srcRegValidA(writeSchedulerData));
      Tag::set_regPtr_1_valid(tag, Entry::srcRegValidB(writeSchedulerData));
      Tag::set_regPtr_2_valid(tag, Entry::srcRegValidC(writeSchedulerData));
      Tag::set_regPtr_0_ptr(tag, Entry::srcPtrRegA(writeSchedulerData));
      Tag::set_regPtr_1_ptr(tag, Entry::srcPtrRegB(writeSchedulerData));
      Tag::set_regPtr_2_ptr(tag, Entry::srcPtrRegC(writeSchedulerData));
      return tag;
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
    // Scheduler/Scheduler.sv:221 and :287 State-only issue request classes.
    out.recovery_notIssued = q.notIssued;
    out.wakeupSelect_notIssued = q.notIssued;
    const IssueQueueOneHotPath intReq = q.notIssued & q.isInt;
    const IssueQueueOneHotPath loadReq = q.notIssued & q.isLoad;
    const IssueQueueOneHotPath storeReq = q.notIssued & q.isStore;
    out.wakeupSelect_intIssueReq_0 = (intReq >> 0) & 1u;
    out.wakeupSelect_intIssueReq_1 = (intReq >> 1) & 1u;
    out.wakeupSelect_intIssueReq_2 = (intReq >> 2) & 1u;
    out.wakeupSelect_intIssueReq_3 = (intReq >> 3) & 1u;
    out.wakeupSelect_intIssueReq_4 = (intReq >> 4) & 1u;
    out.wakeupSelect_intIssueReq_5 = (intReq >> 5) & 1u;
    out.wakeupSelect_intIssueReq_6 = (intReq >> 6) & 1u;
    out.wakeupSelect_intIssueReq_7 = (intReq >> 7) & 1u;
    out.wakeupSelect_intIssueReq_8 = (intReq >> 8) & 1u;
    out.wakeupSelect_intIssueReq_9 = (intReq >> 9) & 1u;
    out.wakeupSelect_intIssueReq_10 = (intReq >> 10) & 1u;
    out.wakeupSelect_intIssueReq_11 = (intReq >> 11) & 1u;
    out.wakeupSelect_intIssueReq_12 = (intReq >> 12) & 1u;
    out.wakeupSelect_intIssueReq_13 = (intReq >> 13) & 1u;
    out.wakeupSelect_intIssueReq_14 = (intReq >> 14) & 1u;
    out.wakeupSelect_intIssueReq_15 = (intReq >> 15) & 1u;
    out.wakeupSelect_loadIssueReq_0 = (loadReq >> 0) & 1u;
    out.wakeupSelect_loadIssueReq_1 = (loadReq >> 1) & 1u;
    out.wakeupSelect_loadIssueReq_2 = (loadReq >> 2) & 1u;
    out.wakeupSelect_loadIssueReq_3 = (loadReq >> 3) & 1u;
    out.wakeupSelect_loadIssueReq_4 = (loadReq >> 4) & 1u;
    out.wakeupSelect_loadIssueReq_5 = (loadReq >> 5) & 1u;
    out.wakeupSelect_loadIssueReq_6 = (loadReq >> 6) & 1u;
    out.wakeupSelect_loadIssueReq_7 = (loadReq >> 7) & 1u;
    out.wakeupSelect_loadIssueReq_8 = (loadReq >> 8) & 1u;
    out.wakeupSelect_loadIssueReq_9 = (loadReq >> 9) & 1u;
    out.wakeupSelect_loadIssueReq_10 = (loadReq >> 10) & 1u;
    out.wakeupSelect_loadIssueReq_11 = (loadReq >> 11) & 1u;
    out.wakeupSelect_loadIssueReq_12 = (loadReq >> 12) & 1u;
    out.wakeupSelect_loadIssueReq_13 = (loadReq >> 13) & 1u;
    out.wakeupSelect_loadIssueReq_14 = (loadReq >> 14) & 1u;
    out.wakeupSelect_loadIssueReq_15 = (loadReq >> 15) & 1u;
    out.wakeupSelect_storeIssueReq_0 = (storeReq >> 0) & 1u;
    out.wakeupSelect_storeIssueReq_1 = (storeReq >> 1) & 1u;
    out.wakeupSelect_storeIssueReq_2 = (storeReq >> 2) & 1u;
    out.wakeupSelect_storeIssueReq_3 = (storeReq >> 3) & 1u;
    out.wakeupSelect_storeIssueReq_4 = (storeReq >> 4) & 1u;
    out.wakeupSelect_storeIssueReq_5 = (storeReq >> 5) & 1u;
    out.wakeupSelect_storeIssueReq_6 = (storeReq >> 6) & 1u;
    out.wakeupSelect_storeIssueReq_7 = (storeReq >> 7) & 1u;
    out.wakeupSelect_storeIssueReq_8 = (storeReq >> 8) & 1u;
    out.wakeupSelect_storeIssueReq_9 = (storeReq >> 9) & 1u;
    out.wakeupSelect_storeIssueReq_10 = (storeReq >> 10) & 1u;
    out.wakeupSelect_storeIssueReq_11 = (storeReq >> 11) & 1u;
    out.wakeupSelect_storeIssueReq_12 = (storeReq >> 12) & 1u;
    out.wakeupSelect_storeIssueReq_13 = (storeReq >> 13) & 1u;
    out.wakeupSelect_storeIssueReq_14 = (storeReq >> 14) & 1u;
    out.wakeupSelect_storeIssueReq_15 = (storeReq >> 15) & 1u;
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
    // Scheduler/Scheduler.sv:193 Dispatch load/store information and tags.
    t.dispatch[0] = Dispatch(in.port_writeSchedulerData_0, in.port_write_0);
    t.dispatch[1] = Dispatch(in.port_writeSchedulerData_1, in.port_write_1);
    t.writePtr[0] = in.port_writePtr_0;
    t.writePtr[1] = in.port_writePtr_1;
    out.wakeupSelect_dispatchStore_0 = t.dispatch[0].dispatchStore;
    out.wakeupSelect_dispatchStore_1 = t.dispatch[1].dispatchStore;
    out.wakeupSelect_dispatchLoad_0 = t.dispatch[0].dispatchLoad;
    out.wakeupSelect_dispatchLoad_1 = t.dispatch[1].dispatchLoad;
    out.wakeupSelect_memDependencyPred_0 = in.port_memDependencyPred_0;
    out.wakeupSelect_memDependencyPred_1 = in.port_memDependencyPred_1;
    out.wakeupSelect_write_0 = in.port_write_0;
    out.wakeupSelect_write_1 = in.port_write_1;
    out.wakeupSelect_writePtr_0 = in.port_writePtr_0;
    out.wakeupSelect_writePtr_1 = in.port_writePtr_1;
    out.wakeupSelect_writeDstTag_0 = WriteDstTag(in.port_writeSchedulerData_0);
    out.wakeupSelect_writeDstTag_1 = WriteDstTag(in.port_writeSchedulerData_1);
    out.wakeupSelect_writeSrcTag_0 = WriteSrcTag(in.port_writeSchedulerData_0);
    out.wakeupSelect_writeSrcTag_1 = WriteSrcTag(in.port_writeSchedulerData_1);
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
    // Scheduler/Scheduler.sv:270 A busy divider blocks only div/sqrt requests.
    bool canIssueDiv = true;
    for (int i = 0; i < rsd_cfg::MULDIV_ISSUE_WIDTH; ++i) {
      if (((in.mulDivUnit_divFree >> i) & 1u) == 0) canIssueDiv = false;
    }
    bool canIssueFPDivSqrt = true;
    for (int i = 0; i < rsd_cfg::FP_ISSUE_WIDTH; ++i) {
      if (((in.fpDivSqrtUnit_Free >> i) & 1u) == 0) canIssueFPDivSqrt = false;
    }
    const IssueQueueOneHotPath complexReq = q.notIssued & q.isComplex &
        (canIssueDiv ? ~IssueQueueOneHotPath{} : ~q.isDiv);
    const IssueQueueOneHotPath fpReq = q.notIssued & q.isFP &
        (canIssueFPDivSqrt ? ~IssueQueueOneHotPath{} : ~q.isFPDivSqrt);
    out.wakeupSelect_complexIssueReq_0 = (complexReq >> 0) & 1u;
    out.wakeupSelect_complexIssueReq_1 = (complexReq >> 1) & 1u;
    out.wakeupSelect_complexIssueReq_2 = (complexReq >> 2) & 1u;
    out.wakeupSelect_complexIssueReq_3 = (complexReq >> 3) & 1u;
    out.wakeupSelect_complexIssueReq_4 = (complexReq >> 4) & 1u;
    out.wakeupSelect_complexIssueReq_5 = (complexReq >> 5) & 1u;
    out.wakeupSelect_complexIssueReq_6 = (complexReq >> 6) & 1u;
    out.wakeupSelect_complexIssueReq_7 = (complexReq >> 7) & 1u;
    out.wakeupSelect_complexIssueReq_8 = (complexReq >> 8) & 1u;
    out.wakeupSelect_complexIssueReq_9 = (complexReq >> 9) & 1u;
    out.wakeupSelect_complexIssueReq_10 = (complexReq >> 10) & 1u;
    out.wakeupSelect_complexIssueReq_11 = (complexReq >> 11) & 1u;
    out.wakeupSelect_complexIssueReq_12 = (complexReq >> 12) & 1u;
    out.wakeupSelect_complexIssueReq_13 = (complexReq >> 13) & 1u;
    out.wakeupSelect_complexIssueReq_14 = (complexReq >> 14) & 1u;
    out.wakeupSelect_complexIssueReq_15 = (complexReq >> 15) & 1u;
    out.wakeupSelect_fpIssueReq_0 = (fpReq >> 0) & 1u;
    out.wakeupSelect_fpIssueReq_1 = (fpReq >> 1) & 1u;
    out.wakeupSelect_fpIssueReq_2 = (fpReq >> 2) & 1u;
    out.wakeupSelect_fpIssueReq_3 = (fpReq >> 3) & 1u;
    out.wakeupSelect_fpIssueReq_4 = (fpReq >> 4) & 1u;
    out.wakeupSelect_fpIssueReq_5 = (fpReq >> 5) & 1u;
    out.wakeupSelect_fpIssueReq_6 = (fpReq >> 6) & 1u;
    out.wakeupSelect_fpIssueReq_7 = (fpReq >> 7) & 1u;
    out.wakeupSelect_fpIssueReq_8 = (fpReq >> 8) & 1u;
    out.wakeupSelect_fpIssueReq_9 = (fpReq >> 9) & 1u;
    out.wakeupSelect_fpIssueReq_10 = (fpReq >> 10) & 1u;
    out.wakeupSelect_fpIssueReq_11 = (fpReq >> 11) & 1u;
    out.wakeupSelect_fpIssueReq_12 = (fpReq >> 12) & 1u;
    out.wakeupSelect_fpIssueReq_13 = (fpReq >> 13) & 1u;
    out.wakeupSelect_fpIssueReq_14 = (fpReq >> 14) & 1u;
    out.wakeupSelect_fpIssueReq_15 = (fpReq >> 15) & 1u;
    out.wakeupSelect_stall = in.port_stall;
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
    // Scheduler/Scheduler.sv:303 Return selections; a stall suppresses issue.
    out.port_selectedPtr_0 = in.wakeupSelect_selectedPtr_0;
    out.port_selectedPtr_1 = in.wakeupSelect_selectedPtr_1;
    out.port_selectedPtr_2 = in.wakeupSelect_selectedPtr_2;
    out.port_selectedPtr_3 = in.wakeupSelect_selectedPtr_3;
    out.port_selectedPtr_4 = in.wakeupSelect_selectedPtr_4;
    out.port_selectedPtr_5 = in.wakeupSelect_selectedPtr_5;
    out.port_selected_0 = in.wakeupSelect_selected_0 && !in.port_stall;
    out.port_selected_1 = in.wakeupSelect_selected_1 && !in.port_stall;
    out.port_selected_2 = in.wakeupSelect_selected_2 && !in.port_stall;
    out.port_selected_3 = in.wakeupSelect_selected_3 && !in.port_stall;
    out.port_selected_4 = in.wakeupSelect_selected_4 && !in.port_stall;
    out.port_selected_5 = in.wakeupSelect_selected_5 && !in.port_stall;
    t.selectedVector = 0;
    if (!in.port_stall) {
      t.selectedVector = in.wakeupSelect_selectedVector_0 |
                         in.wakeupSelect_selectedVector_1 |
                         in.wakeupSelect_selectedVector_2 |
                         in.wakeupSelect_selectedVector_3 |
                         in.wakeupSelect_selectedVector_4 |
                         in.wakeupSelect_selectedVector_5;
    }
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // Scheduler/Scheduler.sv:65 Reset affects only notIssued.
    if (in.port_rst) {
      d.notIssued = 0;
      return;
    }

    // Later selected/flush assignments take priority over dispatch on a collision.
    IssueQueueOneHotPath dispatchVector = 0;
    bool anyWrite = false;
    for (int lane = 0; lane < rsd_cfg::DISPATCH_WIDTH; ++lane) {
      if (t.dispatch[lane].write) {
        anyWrite = true;
        dispatchVector |= 1u << t.writePtr[lane];
      }
    }
    const IssueQueueOneHotPath nextNotIssued =
        (q.notIssued | dispatchVector) & ~(t.selectedVector | in.recovery_flushIQ_Entry);
    if (nextNotIssued != q.notIssued) d.notIssued = nextNotIssued;

    // Dispatch lanes are processed in order, so lane 1 wins a same-entry collision.
    if (anyWrite) {
      IssueQueueOneHotPath isInt = q.isInt;
      IssueQueueOneHotPath isComplex = q.isComplex;
      IssueQueueOneHotPath isDiv = q.isDiv;
      IssueQueueOneHotPath isLoad = q.isLoad;
      IssueQueueOneHotPath isStore = q.isStore;
      IssueQueueOneHotPath isFP = q.isFP;
      IssueQueueOneHotPath isFPDivSqrt = q.isFPDivSqrt;
      for (int lane = 0; lane < rsd_cfg::DISPATCH_WIDTH; ++lane) {
        const Tmp::DispatchInfo& info = t.dispatch[lane];
        if (!info.write) continue;
        const IssueQueueOneHotPath entry = 1u << t.writePtr[lane];
        isInt = (isInt & ~entry) | (info.isInt ? entry : 0);
        isComplex = (isComplex & ~entry) | (info.isComplex ? entry : 0);
        isDiv = (isDiv & ~entry) | (info.isDiv ? entry : 0);
        isLoad = (isLoad & ~entry) | (info.isLoad ? entry : 0);
        isStore = (isStore & ~entry) | (info.isStore ? entry : 0);
        isFP = (isFP & ~entry) | (info.isFP ? entry : 0);
        isFPDivSqrt = (isFPDivSqrt & ~entry) | (info.isFPDivSqrt ? entry : 0);
      }
      d.isInt = isInt;
      d.isComplex = isComplex;
      d.isDiv = isDiv;
      d.isLoad = isLoad;
      d.isStore = isStore;
      d.isFP = isFP;
      d.isFPDivSqrt = isFPDivSqrt;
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
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<Scheduler::In, Scheduler_In> && std::is_same_v<Scheduler::Out, Scheduler_Out> && Scheduler::kFrameV3, "Scheduler: the generated frame was changed");
