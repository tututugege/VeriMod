// Core_glue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module Core__glue (the module Core with its child units cut out; their ports are the child__port fields), cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/Core_glue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/Core_glue_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/Core_glue_io.h"
struct Core_glue {
  using In = Core_glue_In; using Out = Core_glue_Out; using Care = Core_glue_Care; using Out_S = Core_glue_Out_S;
  using In_0 = Core_glue_In_0; using Out_0 = Core_glue_Out_0;
  using In_1 = Core_glue_In_1; using Out_1 = Core_glue_Out_1;
  using In_2 = Core_glue_In_2; using Out_2 = Core_glue_Out_2;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      enum CacheFlushPhase { PHASE_FREE, PHASE_SEND_REQUEST, PHASE_PROCESSING, PHASE_WAITING };
      CacheFlushPhase regPhase = PHASE_FREE;
      bool regIcFlushComplete{}, regDcFlushComplete{};

      using PCPath = rsd_cfg::uint_for_t<rsd_cfg::PC_WIDTH>;
      PCPath lastCommittedPC{}, pcOut{};
      llmcpp::BV<Core_glue_io::csrUnit__perfCounter_perfCounter_t::W> cur{};

      using PhyAddr = rsd_cfg::uint_for_t<rsd_cfg::PHY_ADDR_WIDTH>;
      using PRegData = rsd_cfg::uint_for_t<rsd_cfg::PREG_DATA_WIDTH>;
      bool cacheValid{}, cached{};
      PhyAddr cachedAddr{}, readAddr{};
      PRegData cachedData{}, readDataOut{};

      using MDTIndex = rsd_cfg::uint_for_t<rsd_cfg::MDT_ENTRY_NUM_BIT_WIDTH>;
      MDTIndex learnIndex{}, resetIndex{};
      bool learnValid{};
      llmcpp::DArr<bool, rsd_cfg::MDT_ENTRY_NUM> mdt;
      rsd_cfg::uint_for_t<rsd_cfg::RENAME_WIDTH> prediction{};

      llmcpp::DArr<uint32_t, rsd_cfg::PLIC_NUM_SOURCES_END> sourcePriority;
      llmcpp::DArr<uint32_t, rsd_cfg::PLIC_NUM_CONTEXTS * rsd_cfg::PLIC_NUM_ENABLE_REGS> enable;
      llmcpp::DArr<uint32_t, rsd_cfg::PLIC_NUM_CONTEXTS> priorityThreshold;
      using SourceMask = rsd_cfg::uint_for_t<rsd_cfg::PLIC_NUM_PENDING_REGS * 32>;
      SourceMask pending{}, gateInterruptRequests{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool flushReq{}, stall{};
      rsd_cfg::uint_for_t<rsd_cfg::PLIC_NUM_SOURCES_LOG> selectedSource[rsd_cfg::PLIC_NUM_CONTEXTS]{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Core's retained children: state exposes registered values and status; phase 0
    // handles memory, cache flush and stall; phase 1 reads PLIC; phase 2 routes issue slots.
    // Core.sv:53 Debug is disabled, but the commit PC still passes through a register.
    LLMCPP_HELPER void coreDebug(const In& in, D& d) {
      d.lastCommittedPC = in.cmStage__debug_lastCommittedPC;
    }

    // Cache/MemoryAccessController.sv:57,99 Request arbitration and response fanout.
    // The internal serial counters do not feed the interface.
    LLMCPP_HELPER void memoryAccessController(const In_0& in, Out_0& out) {
      using ICReq = Core_glue_io::iCache__cacheSystem_icMemAccessReq_t;
      using DCReq = Core_glue_io::dCache__cacheSystem_dcMemAccessReq_t;
      using ICAck = Core_glue_io::iCache__cacheSystem_icMemAccessReqAck_t;
      using DCAck = Core_glue_io::dCache__cacheSystem_dcMemAccessReqAck_t;
      using Result = Core_glue_io::iCache__cacheSystem_icMemAccessResult_t;
      const auto& icReq = in.iCache__cacheSystem_icMemAccessReq;
      const auto& dcReq = in.dCache__cacheSystem_dcMemAccessReq;
      const bool icAck = !in.memAccessReadBusy && ICReq::valid(icReq);
      const bool dcWE = DCReq::we(dcReq);
      const bool dcAck = !icAck && DCReq::valid(dcReq) &&
                         !(dcWE ? in.memAccessWriteBusy : in.memAccessReadBusy);

      out.memAccessAddr = icAck ? ICReq::addr(icReq) : dcAck ? DCReq::addr(dcReq) : 0;
      out.memAccessWriteData = dcAck ? DCReq::data(dcReq) : 0;
      out.memAccessRE = icAck || (dcAck && !dcWE);
      out.memAccessWE = dcAck && dcWE;

      auto& ic = out.iCache__cacheSystem_icMemAccessReqAck;
      auto& dc = out.dCache__cacheSystem_dcMemAccessReqAck;
      ic = dc = 0;
      ICAck::set_ack(ic, icAck);
      ICAck::set_serial(ic, in.nextMemReadSerial);
      DCAck::set_ack(dc, dcAck);
      DCAck::set_serial(dc, in.nextMemReadSerial);
      DCAck::set_wserial(dc, in.nextMemWriteSerial);

      auto& result = out.iCache__cacheSystem_icMemAccessResult;
      result = {};
      Result::set_valid(result, in.memReadDataReady);
      Result::set_serial(result, in.memReadSerial);
      Result::set_data(result, in.memReadData);
      out.dCache__cacheSystem_dcMemAccessResult = result;
      out.dCache__cacheSystem_dcMemAccessResponse = in.memAccessResponse;
    }

    // Cache/CacheFlushManager.sv:50 Both caches must accept the broadcast together.
    LLMCPP_HELPER void cacheFlushRequest(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
      t.flushReq = q.regPhase == Q::PHASE_SEND_REQUEST &&
                   in.iCache__cacheSystem_icFlushReqAck && in.dCache__cacheSystem_dcFlushReqAck;
      out.iCache__cacheSystem_icFlushReq = out.dCache__cacheSystem_dcFlushReq = t.flushReq;
    }

    // Cache/CacheFlushManager.sv:41,50,111 Remember completions arriving on different cycles.
    LLMCPP_HELPER void cacheFlushManager(const In& in, const Q& q, const Tmp& t, D& d) {
      if (in.rst) {
        d.regPhase = Q::PHASE_FREE;
        d.regIcFlushComplete = d.regDcFlushComplete = false;
        return;
      }
      switch (q.regPhase) {
        case Q::PHASE_FREE:
          if (in.memExStage__cacheFlush_cacheFlushReq) d.regPhase = Q::PHASE_SEND_REQUEST;
          break;
        case Q::PHASE_SEND_REQUEST:
          if (t.flushReq) {
            d.regIcFlushComplete = d.regDcFlushComplete = false;
            d.regPhase = Q::PHASE_PROCESSING;
          }
          break;
        case Q::PHASE_PROCESSING: {
          const bool icComplete = q.regIcFlushComplete || in.iCache__cacheSystem_icFlushComplete;
          const bool dcComplete = q.regDcFlushComplete || in.dCache__cacheSystem_dcFlushComplete;
          d.regIcFlushComplete = icComplete;
          d.regDcFlushComplete = dcComplete;
          if (icComplete && dcComplete) d.regPhase = Q::PHASE_WAITING;
          break;
        }
        case Q::PHASE_WAITING:
          if (in.memExStage__cacheFlush_cacheFlushReq) d.regPhase = Q::PHASE_FREE;
          break;
      }
    }

    // Pipeline/FetchStage/PC.sv:15 Synchronous reset takes precedence over write enable.
    LLMCPP_HELPER void pc(const In& in, D& d) {
      if (in.rst) d.pcOut = rsd_cfg::INSN_RESET_VECTOR;
      else if (in.npStage__port_pcWE) d.pcOut = in.npStage__port_pcIn;
    }

    // Debug/PerformanceCounter.sv:14,18 Count events with independent field wraparound.
    LLMCPP_HELPER void performanceCounter(const In& in, const Q& q, D& d) {
      using Counter = Core_glue_io::csrUnit__perfCounter_perfCounter_t;
      if (in.rst) {
        d.cur = {};
        return;
      }
      if (in.ifStage__perfCounter_icMiss)
        Counter::set_numIC_Miss(d.cur, Counter::numIC_Miss(q.cur) + 1u);
      if (in.mtStage__perfCounter_loadMiss)
        Counter::set_numLoadMiss(d.cur, Counter::numLoadMiss(q.cur) + 1u);
      if (in.storeCommitter__perfCounter_storeMiss)
        Counter::set_numStoreMiss(d.cur, Counter::numStoreMiss(q.cur) + 1u);
      if (in.recoveryManager__perfCounter_storeLoadForwardingFail)
        Counter::set_numStoreLoadForwardingFail(d.cur, Counter::numStoreLoadForwardingFail(q.cur) + 1u);
      if (in.recoveryManager__perfCounter_memDepPredMiss)
        Counter::set_numMemDepPredMiss(d.cur, Counter::numMemDepPredMiss(q.cur) + 1u);
      if (in.recoveryManager__perfCounter_branchPredMiss)
        Counter::set_numBranchPredMiss(d.cur, Counter::numBranchPredMiss(q.cur) + 1u);
      if (in.idStage__perfCounter_branchPredMissDetectedOnDecode)
        Counter::set_numBranchPredMissDetectedOnDecode(d.cur, Counter::numBranchPredMissDetectedOnDecode(q.cur) + 1u);
    }

    // LoadStoreUnit/AMOCache.sv:14,30 The output latch samples the old cache even at reset.
    LLMCPP_HELPER void amoCache(const In& in, const Q& q, D& d) {
      d.cached = q.cacheValid;
      d.readAddr = q.cachedAddr;
      d.readDataOut = q.cachedData;
      if (in.rst) {
        d.cacheValid = false;
        d.cachedAddr = 0;
        d.cachedData = 0;
      } else if (in.maStage__amoCache_writeEnable) {
        d.cacheValid = true;
        d.cachedAddr = in.maStage__amoCache_writeAddr;
        d.cachedData = in.maStage__amoCache_writeData;
      } else if (in.maStage__amoCache_invalidate) {
        d.cacheValid = false;
      }
    }

    // Scheduler/MemoryDependencyPredictor.sv:32,59,68 Training is delayed one cycle.
    // Primitives/RAM.sv (BlockMultiBankRAM): Consecutive read indices use distinct banks;
    // sample the old array so that a concurrent training write remains read-first.
    LLMCPP_HELPER void memoryDependencyPredictor(const In& in, const Q& q, D& d) {
      using namespace rsd_cfg;
      constexpr auto indexMask = MDT_ENTRY_NUM - 1;
      const auto first = in.rnStage__port_pc_0 >> INSN_ADDR_BIT_WIDTH;
      d.prediction = 0;
      for (int lane = 0; lane < RENAME_WIDTH; ++lane) {
        const auto index = (in.rst ? lane : first + lane) & indexMask;
        if (q.mdt[index]) d.prediction |= uint64_t{1} << lane;
      }
      if (in.rst) d.mdt.at(q.resetIndex) = false;
      else if (q.learnValid) d.mdt.at(q.learnIndex) = true;
      d.resetIndex = in.rstStart ? 0 : (q.resetIndex + 1) & indexMask;
      d.learnValid = !in.rst && in.mtStage__loadStoreUnit_memAccessOrderViolation;
      d.learnIndex = (in.loadQueue__port_conflictLoadPC >> INSN_ADDR_BIT_WIDTH) & indexMask;
    }

    // Pipeline/ScheduleStage.sv:33 Suppress validity without changing the selected pointer.
    LLMCPP_HELPER void scheduleStage(const In_2& in, const Tmp& t, Out_2& out) {
      using Ctrl = Core_glue_io::controller__port_scStage_t;
      using Slot = Core_glue_io::intIsStage__prev_intNextStage_t;
      const bool enabled = !t.stall && !Ctrl::clear(in.controller__port_scStage) && !in.rst;
      const auto flushIQ_Entry = in.issueQueue__recovery_flushIQ_Entry;
      const auto route = [&](auto& slot, bool selected, auto ptr) {
        slot = 0;
        Slot::set_issueQueuePtr(slot, ptr);
        Slot::set_valid(slot, enabled && selected && !((flushIQ_Entry >> ptr) & 1u));
      };
      route(out.intIsStage__prev_intNextStage_0, in.scheduler__port_selected_0, in.scheduler__port_selectedPtr_0);
      route(out.intIsStage__prev_intNextStage_1, in.scheduler__port_selected_1, in.scheduler__port_selectedPtr_1);
      route(out.complexIsStage__prev_complexNextStage_0, in.scheduler__port_selected_2, in.scheduler__port_selectedPtr_2);
      route(out.memIsStage__prev_memNextStage_0, in.scheduler__port_selected_3, in.scheduler__port_selectedPtr_3);
      route(out.memIsStage__prev_memNextStage_1, in.scheduler__port_selected_4, in.scheduler__port_selectedPtr_4);
      route(out.fpIsStage__prev_fpNextStage_0, in.scheduler__port_selected_5, in.scheduler__port_selectedPtr_5);
    }
    // IO/PLIC_Unit.sv:65,119 Select highest priority; ties go to the lowest source ID.
    LLMCPP_HELPER auto plicSelectedSource(const Q& q, int ctx) {
      using namespace rsd_cfg;
      struct Selection { unsigned source{}; uint32_t priority{}; };
      Selection selected;
      for (int word = 0; word < PLIC_NUM_ENABLE_REGS; ++word) {
        const uint32_t pending = q.pending >> (word * 32);
        for (auto eligible = pending & q.enable[ctx * PLIC_NUM_ENABLE_REGS + word];
             eligible; eligible &= eligible - 1) {
          const auto source = word * 32 + __builtin_ctz(eligible);
          if (q.sourcePriority[source] > selected.priority) {
            selected.source = source;
            selected.priority = q.sourcePriority[source];
          }
        }
      }
      return selected;
    }

    // IO/PLIC_Unit.sv:83,140 Decode reads; claim uses the same selection as interrupt delivery.
    LLMCPP_HELPER void plicRead(const In_1& in, const Q& q, const Tmp& t, Out_1& out) {
      using namespace rsd_cfg;
      const auto addr = in.ioUnit__plicUnit_phyRawReadAddrIn;
      auto& data = out.ioUnit__plicUnit_ioReadDataOut;
      data = 0;
      for (int source = PLIC_NUM_SOURCES_BEGIN; source < PLIC_NUM_SOURCES_END; ++source)
        if (addr == PHY_ADDR_PLIC_SOURCE_PRIORITY_BASE + source * 4)
          data = q.sourcePriority[source];
      for (int word = 0; word < PLIC_NUM_PENDING_REGS; ++word)
        if (addr == PHY_ADDR_PLIC_PENDING_BASE + word * 4)
          data = q.pending >> (word * 32);
      for (int ctx = 0; ctx < PLIC_NUM_CONTEXTS; ++ctx) {
        for (int word = 0; word < PLIC_NUM_ENABLE_REGS; ++word)
          if (addr == PHY_ADDR_PLIC_ENABLE_BASE + ctx * 0x80 + word * 4)
            data = q.enable[ctx * PLIC_NUM_ENABLE_REGS + word];
        if (addr == PHY_ADDR_PLIC_PRIORITY_THRESHOLD_BASE + ctx * 0x1000)
          data = q.priorityThreshold[ctx];
        if (in.ioUnit__plicUnit_ioRE && addr == PHY_ADDR_PLIC_CLAIM_COMPLETE_BASE + ctx * 0x1000)
          data = t.selectedSource[ctx];
      }
    }

    // IO/PLIC_Unit.sv:40,83,140 Register writes, claim/complete, then gateway capture.
    LLMCPP_HELPER void plicNext(const In& in, const Q& q, const Tmp& t, D& d) {
      using namespace rsd_cfg;
      if (in.rst) {
        for (int source = PLIC_NUM_SOURCES_BEGIN; source < PLIC_NUM_SOURCES_END; ++source)
          d.sourcePriority.at(source) = 0;
        for (int ctx = 0; ctx < PLIC_NUM_CONTEXTS; ++ctx) {
          d.priorityThreshold.at(ctx) = 0;
          for (int word = 0; word < PLIC_NUM_ENABLE_REGS; ++word)
            d.enable.at(ctx * PLIC_NUM_ENABLE_REGS + word) = 0;
        }
        d.pending = d.gateInterruptRequests = 0;
        return;
      }

      if (in.ioUnit__plicUnit_ioRE) {
        for (int ctx = 0; ctx < PLIC_NUM_CONTEXTS; ++ctx) {
          if (in.ioUnit__plicUnit_phyRawReadAddrIn == PHY_ADDR_PLIC_CLAIM_COMPLETE_BASE + ctx * 0x1000 &&
              t.selectedSource[ctx])
            d.pending &= ~(uint64_t{1} << t.selectedSource[ctx]);
        }
      }
      if (in.ioUnit__plicUnit_ioWE) {
        const auto addr = in.ioUnit__plicUnit_phyRawWriteAddrIn;
        const auto data = in.ioUnit__plicUnit_ioWriteDataIn;
        for (int source = PLIC_NUM_SOURCES_BEGIN; source < PLIC_NUM_SOURCES_END; ++source)
          if (addr == PHY_ADDR_PLIC_SOURCE_PRIORITY_BASE + source * 4)
            d.sourcePriority.at(source) = data;
        for (int ctx = 0; ctx < PLIC_NUM_CONTEXTS; ++ctx) {
          for (int word = 0; word < PLIC_NUM_ENABLE_REGS; ++word)
            if (addr == PHY_ADDR_PLIC_ENABLE_BASE + ctx * 0x80 + word * 4)
              d.enable.at(ctx * PLIC_NUM_ENABLE_REGS + word) = word == 0 ? data & ~1u : data;
          if (addr == PHY_ADDR_PLIC_PRIORITY_THRESHOLD_BASE + ctx * 0x1000)
            d.priorityThreshold.at(ctx) = data;
          if (addr == PHY_ADDR_PLIC_CLAIM_COMPLETE_BASE + ctx * 0x1000 &&
              data >= PLIC_NUM_SOURCES_BEGIN && data < PLIC_NUM_SOURCES_END &&
              (q.enable[ctx * PLIC_NUM_ENABLE_REGS + data / 32] & (1u << (data % 32))))
            d.gateInterruptRequests &= ~(uint64_t{1} << data);
        }
      }
      const auto accepted = (uint64_t{in.externalInterruptRequest} << PLIC_NUM_SOURCES_BEGIN) &
                            ~q.gateInterruptRequests;
      d.pending |= accepted;
      d.gateInterruptRequests |= accepted;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 20 outputs:
    //   complexIsStage__mulDivUnit_dummy complexRwStage__mulDivUnit_dummy csrUnit__perfCounter_perfCounter
    //   csrUnit__plicUnit_reqExternalInterrupt dCache__cacheSystem_flushComplete debugRegister
    //   dsStage__prev_memDependencyPred_0 dsStage__prev_memDependencyPred_1 iCache__cacheSystem_flushComplete
    //   interruptCtrl__fetchStage_pcOut lastCommittedPC maStage__amoCache_readDataOut
    //   memExStage__amoCache_readDataOut memExStage__cacheFlush_cacheFlushComplete memIsStage__mulDivUnit_dummy
    //   memRwStage__mulDivUnit_dummy mtStage__amoCache_cached mtStage__amoCache_readAddr npStage__port_pcOut
    //   replayQueue__cacheFlush_cacheFlushComplete
    out.debugRegister = 0;
    out.lastCommittedPC = q.lastCommittedPC;
    out.complexIsStage__mulDivUnit_dummy = out.complexRwStage__mulDivUnit_dummy = 0;
    out.memIsStage__mulDivUnit_dummy = out.memRwStage__mulDivUnit_dummy = 0;

    const bool flushComplete = q.regPhase == Q::PHASE_WAITING;
    out.iCache__cacheSystem_flushComplete = out.dCache__cacheSystem_flushComplete = flushComplete;
    out.memExStage__cacheFlush_cacheFlushComplete = out.replayQueue__cacheFlush_cacheFlushComplete = flushComplete;
    out.npStage__port_pcOut = out.interruptCtrl__fetchStage_pcOut = q.pcOut;
    out.csrUnit__perfCounter_perfCounter = q.cur;
    out.mtStage__amoCache_cached = q.cached;
    out.mtStage__amoCache_readAddr = q.readAddr;
    out.maStage__amoCache_readDataOut = out.memExStage__amoCache_readDataOut = q.readDataOut;
    out.dsStage__prev_memDependencyPred_0 = q.prediction & 1u;
    out.dsStage__prev_memDependencyPred_1 = (q.prediction >> 1) & 1u;

    out.csrUnit__plicUnit_reqExternalInterrupt = 0;
    for (int ctx = 0; ctx < rsd_cfg::PLIC_NUM_CONTEXTS; ++ctx) {
      const auto selected = plicSelectedSource(q, ctx);
      t.selectedSource[ctx] = selected.source;
      if (selected.priority > q.priorityThreshold[ctx])
        out.csrUnit__plicUnit_reqExternalInterrupt |= uint64_t{1} << ctx;
    }
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 13 outputs:
    //   dCache__cacheSystem_dcFlushReq dCache__cacheSystem_dcMemAccessReqAck dCache__cacheSystem_dcMemAccessResponse
    //   dCache__cacheSystem_dcMemAccessResult iCache__cacheSystem_icFlushReq iCache__cacheSystem_icMemAccessReqAck
    //   iCache__cacheSystem_icMemAccessResult memAccessAddr memAccessRE memAccessWE memAccessWriteData
    //   replayQueue__port_stall scheduler__port_stall
    //   inputs that become readable at this phase (430):
    //     activeList__ctrl_activeListEmpty activeList__port_allocatable activeList__port_fflagsData_0
    //     activeList__port_fflagsData_1 activeList__port_headExecState_0 activeList__port_headExecState_1
    //     activeList__port_loadQueueRecoveryTailPtr activeList__port_pushedTailPtr_0
    //     activeList__port_recoveryEntryNum activeList__port_storeQueueRecoveryTailPtr
    //     activeList__port_validEntryNum activeList__recovery_elp_FromCommitStage
    //     activeList__recovery_faultingDataAddr activeList__recovery_nextELP_FromCommitStage
    //     activeList__recovery_recoveredPC_FromCommitStage brPred__next_brGlobalHistory_0
    //     brPred__next_brGlobalHistory_1 brPred__next_brPredTaken_0 brPred__next_brPredTaken_1
    //     brPred__next_phtPrevValue_0 brPred__next_phtPrevValue_1 btb__next_btbHit_0 btb__next_btbHit_1
    //     btb__next_btbOut_0 btb__next_btbOut_1 btb__next_readIsCondBr_0 btb__next_readIsCondBr_1
    //     bypassController__port_complexCtrlOut_0 bypassController__port_fpCtrlOut_0
    //     bypassController__port_intCtrlOut_0 bypassController__port_intCtrlOut_1
    //     bypassController__port_memCtrlOut_0 bypassController__port_memCtrlOut_1
    //     bypassNetwork__port_complexSrcRegDataOutA_0 bypassNetwork__port_complexSrcRegDataOutB_0
    //     bypassNetwork__port_fpSrcRegDataOutA_0 bypassNetwork__port_fpSrcRegDataOutB_0
    //     bypassNetwork__port_fpSrcRegDataOutC_0 bypassNetwork__port_intSrcRegDataOutA_0
    //     bypassNetwork__port_intSrcRegDataOutA_1 bypassNetwork__port_intSrcRegDataOutB_0
    //     bypassNetwork__port_intSrcRegDataOutB_1 bypassNetwork__port_memSrcRegDataOutA_0
    //     bypassNetwork__port_memSrcRegDataOutA_1 bypassNetwork__port_memSrcRegDataOutB_0
    //     bypassNetwork__port_memSrcRegDataOutB_1 complexExStage__bypass_complexCtrlIn_0
    //     complexExStage__mulDivUnit_divCode complexExStage__mulDivUnit_mulCode
    //     complexExStage__mulDivUnit_mulGetUpper complexExStage__scheduler_complexRecordData_0
    //     complexIsStage__scheduler_complexIssuePtr complexIsStage__scheduler_divIsIssued
    //     complexRrStage__bypass_complexPhyDstRegNum_0 complexRrStage__bypass_complexPhySrcRegNumA_0
    //     complexRrStage__bypass_complexPhySrcRegNumB_0 complexRrStage__bypass_complexReadRegA
    //     complexRrStage__bypass_complexReadRegB complexRrStage__bypass_complexWriteReg
    //     complexRrStage__registerFile_complexSrcRegNumA_0 complexRrStage__registerFile_complexSrcRegNumB_0
    //     controller__port_backEnd controller__port_cmStage controller__port_dsStage controller__port_isStage
    //     controller__port_scStage csrUnit__port_csrWholeOut csrUnit__port_fflags csrUnit__port_fpStateEnabled
    //     csrUnit__port_frm csrUnit__port_privilegeLevel csrUnit__port_xLPE dCache__cacheSystem_dcFlushComplete
    //     dCache__cacheSystem_dcFlushReqAck dCache__cacheSystem_dcMemAccessReq dCache__lsu_dcReadBusy
    //     dCache__lsu_dcReadData dCache__lsu_dcReadHit dCache__lsu_dcWriteBusy dCache__lsu_dcWriteHit
    //     dCache__lsu_loadHasAllocatedMSHR dCache__lsu_loadMSHRID dCache__lsu_mshrAddrHit
    //     dCache__lsu_mshrAddrHitMSHRID dCache__lsu_mshrPhase_0 dCache__lsu_mshrPhase_1 dCache__lsu_mshrReadData
    //     dCache__lsu_mshrReadHit dCache__lsu_mshrValid_0 dCache__lsu_mshrValid_1 dCache__lsu_storeHasAllocatedMSHR
    //     dCache__lsu_storeMSHRID dsStage__scheduler_allocated_0 dsStage__scheduler_allocated_1
    //     dsStage__scheduler_complexWriteData_0 dsStage__scheduler_complexWriteData_1
    //     dsStage__scheduler_fpWriteData_0 dsStage__scheduler_fpWriteData_1 dsStage__scheduler_intWriteData_0
    //     dsStage__scheduler_intWriteData_1 dsStage__scheduler_memDependencyPred_0
    //     dsStage__scheduler_memDependencyPred_1 dsStage__scheduler_memWriteData_0 dsStage__scheduler_memWriteData_1
    //     dsStage__scheduler_writeAL_Ptr_0 dsStage__scheduler_writeAL_Ptr_1 dsStage__scheduler_writePtr_0
    //     dsStage__scheduler_writePtr_1 dsStage__scheduler_writeSchedulerData_0
    //     dsStage__scheduler_writeSchedulerData_1 dsStage__scheduler_write_0 dsStage__scheduler_write_1
    //     externalInterruptRequest fpDivSqrtUnit__port_DataOut fpDivSqrtUnit__port_FFlagsOut_0
    //     fpDivSqrtUnit__port_Reserved fpDivSqrtUnit__port_pendingDst_0 fpDivSqrtUnit__port_writePtr
    //     fpExStage__bypass_fpCtrlIn_0 fpExStage__bypass_fpDstRegDataOut_0 fpExStage__fpDivSqrtUnit_dataInA
    //     fpExStage__fpDivSqrtUnit_dataInB fpExStage__fpDivSqrtUnit_is_divide fpExStage__fpDivSqrtUnit_rm
    //     fpExStage__fpDivSqrtUnit_stall fpExStage__scheduler_fpRecordData_0 fpIsStage__scheduler_fpDivSqrtIsIssued
    //     fpIsStage__scheduler_fpIssuePtr fpRrStage__bypass_fpPhyDstRegNum_0 fpRrStage__bypass_fpPhySrcRegNumA_0
    //     fpRrStage__bypass_fpPhySrcRegNumB_0 fpRrStage__bypass_fpPhySrcRegNumC_0 fpRrStage__bypass_fpReadRegA
    //     fpRrStage__bypass_fpReadRegB fpRrStage__bypass_fpReadRegC fpRrStage__bypass_fpWriteReg
    //     fpRrStage__registerFile_fpSrcRegNumA_0 fpRrStage__registerFile_fpSrcRegNumB_0
    //     fpRrStage__registerFile_fpSrcRegNumC_0 iCache__cacheSystem_icFlushComplete
    //     iCache__cacheSystem_icFlushReqAck iCache__cacheSystem_icMemAccessReq idStage__ctrl_idStageEmpty
    //     idStage__ctrl_idStageStallUpper idStage__port_elpState idStage__port_nextRecoveredPC
    //     ifStage__ctrl_ifStageEmpty ifStage__port_fetchStageIsValid_0 ifStage__port_fetchStageIsValid_1
    //     ifStage__port_fetchStagePC_0 ifStage__port_fetchStagePC_1 ifStage__port_icRE ifStage__port_icReadAddrIn
    //     ifStage__port_updateBrHistory_0 ifStage__port_updateBrHistory_1 intExStage__bypass_intCtrlIn_0
    //     intExStage__bypass_intCtrlIn_1 intIsStage__scheduler_intIssuePtr_0 intIsStage__scheduler_intIssuePtr_1
    //     intRrStage__bypass_intPhyDstRegNum_0 intRrStage__bypass_intPhyDstRegNum_1
    //     intRrStage__bypass_intPhySrcRegNumA_0 intRrStage__bypass_intPhySrcRegNumA_1
    //     intRrStage__bypass_intPhySrcRegNumB_0 intRrStage__bypass_intPhySrcRegNumB_1
    //     intRrStage__bypass_intReadRegA_0 intRrStage__bypass_intReadRegA_1 intRrStage__bypass_intReadRegB_0
    //     intRrStage__bypass_intReadRegB_1 intRrStage__bypass_intWriteReg_0 intRrStage__bypass_intWriteReg_1
    //     intRrStage__registerFile_intSrcRegNumA_0 intRrStage__registerFile_intSrcRegNumA_1
    //     intRrStage__registerFile_intSrcRegNumB_0 intRrStage__registerFile_intSrcRegNumB_1
    //     intRwStage__registerFile_intDstRegData_0 intRwStage__registerFile_intDstRegData_1
    //     intRwStage__registerFile_intDstRegNum_0 intRwStage__registerFile_intDstRegNum_1
    //     intRwStage__scheduler_intRecordData_0 intRwStage__scheduler_intRecordData_1
    //     interruptCtrl__csrUnit_interruptCode interruptCtrl__csrUnit_interruptELP
    //     interruptCtrl__csrUnit_interruptRetAddr interruptCtrl__ctrl_npStageSendBubbleLowerForInterrupt
    //     interruptCtrl__fetchStage_interruptAddrIn ioUnit__csrUnit_msip ioUnit__csrUnit_reqTimerInterrupt
    //     issueQueue__port_allocatable issueQueue__port_complexIssuedData_0 issueQueue__port_fpIssuedData_0
    //     issueQueue__port_intIssuedData_0 issueQueue__port_intIssuedData_1 issueQueue__port_memIssuedData_0
    //     issueQueue__port_memIssuedData_1 issueQueue__recovery_issueQueueReturnIndex
    //     loadQueue__port_allocatedLoadQueuePtr_0 loadQueue__port_loadQueueAllocatable
    //     loadQueue__recovery_loadQueueHeadPtr loadStoreUnit__port_allocatable loadStoreUnit__port_executedLoadData
    //     loadStoreUnit__port_executedLoadVectorData maStage__amoCache_writeAddr maStage__bypass_memDstRegDataOut_1
    //     maStage__ioUnit_ioReadAddrIn memAccessReadBusy memAccessResponse memAccessWriteBusy
    //     memExStage__bypass_memCtrlIn_0 memExStage__bypass_memCtrlIn_1 memExStage__cacheFlush_cacheFlushReq
    //     memExStage__csrUnit_csrCode memExStage__csrUnit_csrNumber memExStage__csrUnit_csrRE
    //     memExStage__csrUnit_csrWE memExStage__csrUnit_csrWriteIn memExStage__loadStoreUnit_dcReadActiveListPtr
    //     memIsStage__scheduler_memIssuePtr_0 memIsStage__scheduler_memIssuePtr_1 memReadData memReadDataReady
    //     memReadSerial memRrStage__bypass_memPhyDstRegNum_0 memRrStage__bypass_memPhyDstRegNum_1
    //     memRrStage__bypass_memPhySrcRegNumA_0 memRrStage__bypass_memPhySrcRegNumA_1
    //     memRrStage__bypass_memPhySrcRegNumB_0 memRrStage__bypass_memPhySrcRegNumB_1
    //     memRrStage__bypass_memReadRegA_0 memRrStage__bypass_memReadRegA_1 memRrStage__bypass_memReadRegB_0
    //     memRrStage__bypass_memReadRegB_1 memRrStage__bypass_memWriteReg_0 memRrStage__bypass_memWriteReg_1
    //     memRrStage__registerFile_memSrcRegNumA_0 memRrStage__registerFile_memSrcRegNumA_1
    //     memRrStage__registerFile_memSrcRegNumB_0 memRrStage__registerFile_memSrcRegNumB_1
    //     memRwStage__loadStoreUnit_makeMSHRCanBeInvalidDirect_0
    //     memRwStage__loadStoreUnit_makeMSHRCanBeInvalidDirect_1 memRwStage__registerFile_memDstRegData_0
    //     memRwStage__registerFile_memDstRegData_1 memRwStage__registerFile_memDstRegNum_0
    //     memRwStage__registerFile_memDstRegNum_1 mtStage__loadStoreUnit_executedLoadAddr_0
    //     mtStage__loadStoreUnit_executedLoadMemAccessMode_0 mtStage__loadStoreUnit_executedLoadMemMapType
    //     mtStage__loadStoreUnit_executedLoadPC mtStage__loadStoreUnit_executedLoadQueuePtrByLoad
    //     mtStage__loadStoreUnit_executedStoreQueuePtrByLoad mtStage__scheduler_memRecordData_1
    //     mulDivUnit__port_divPendingDst_0 mulDivUnit__port_divReserved mulDivUnit__port_divWriteData
    //     mulDivUnit__port_divWritePtr mulDivUnit__port_mulDataOut nextMemReadSerial nextMemWriteSerial
    //     npStage__ctrl_npStageSendBubbleLower pdStage__ctrl_pdStageEmpty recoveryManager__csrUnit_excptCause
    //     recoveryManager__csrUnit_excptCauseAddr recoveryManager__csrUnit_excptCauseDataAddr
    //     recoveryManager__csrUnit_excptELP recoveryManager__csrUnit_triggerExcpt
    //     recoveryManager__ctrl_cmStageFlushUpper recoveryManager__idStage_recoverELP
    //     recoveryManager__idStage_serializeNextInsn recoveryManager__perfCounter_branchPredMiss
    //     recoveryManager__perfCounter_memDepPredMiss recoveryManager__perfCounter_storeLoadForwardingFail
    //     recoveryManager__port_flushRangeHeadPtr recoveryManager__port_flushRangeTailPtr
    //     recoveryManager__port_loadQueueRecoveryTailPtr recoveryManager__port_phase
    //     recoveryManager__port_recoveryFromRwStage recoveryManager__port_storeQueueRecoveryTailPtr
    //     recoveryManager__port_toRecoveryPhase renameLogic__port_retRMT_ReadReg_LogRegNum_0
    //     renameLogic__port_retRMT_ReadReg_LogRegNum_1 renameLogicCommitter__activeList_popTailNum
    //     renameLogicCommitter__port_flushNum renameLogicCommitter__port_phyReleasedReg_0
    //     renameLogicCommitter__port_phyReleasedReg_1 renameLogicCommitter__port_releaseReg_0
    //     renameLogicCommitter__port_releaseReg_1 renameLogicCommitter__recovery_inRecoveryAL
    //     replayQueue__ctrl_isStageStallUpper replayQueue__port_complexReplayData_0
    //     replayQueue__port_complexReplayEntry replayQueue__port_fpReplayData_0 replayQueue__port_fpReplayEntry
    //     replayQueue__port_intReplayData_0 replayQueue__port_intReplayData_1 replayQueue__port_intReplayEntry_0
    //     replayQueue__port_intReplayEntry_1 replayQueue__port_memReplayData_0 replayQueue__port_memReplayData_1
    //     replayQueue__port_memReplayEntry_0 replayQueue__port_memReplayEntry_1 replayQueue__port_replay
    //     replayQueue__recovery_replayQueueFlushedOpExist rnStage__ctrl_rnStageEmpty rnStage__ctrl_rnStageFlushUpper
    //     rnStage__port_pc_0 rnStage__port_pc_1 rnStage__recovery_recoverFromRename
    //     rnStage__recovery_recoveredPC_FromRename rnStage__renameLogic_logDstReg_0 rnStage__renameLogic_logDstReg_1
    //     rnStage__renameLogic_logSrcRegA_0 rnStage__renameLogic_logSrcRegA_1 rnStage__renameLogic_logSrcRegB_0
    //     rnStage__renameLogic_logSrcRegB_1 rnStage__renameLogic_logSrcRegC_0 rnStage__renameLogic_logSrcRegC_1
    //     rnStage__renameLogic_readRegA_0 rnStage__renameLogic_readRegA_1 rnStage__renameLogic_readRegB_0
    //     rnStage__renameLogic_readRegB_1 rnStage__renameLogic_readRegC_0 rnStage__renameLogic_readRegC_1
    //     rnStage__renameLogic_writeReg_0 rnStage__renameLogic_writeReg_1 rst rstStart scheduler__recovery_notIssued
    //     scheduler__wakeupSelect_dispatchLoad_0 scheduler__wakeupSelect_dispatchLoad_1
    //     scheduler__wakeupSelect_dispatchStore_0 scheduler__wakeupSelect_dispatchStore_1
    //     scheduler__wakeupSelect_intIssueReq_0 scheduler__wakeupSelect_intIssueReq_1
    //     scheduler__wakeupSelect_intIssueReq_10 scheduler__wakeupSelect_intIssueReq_11
    //     scheduler__wakeupSelect_intIssueReq_12 scheduler__wakeupSelect_intIssueReq_13
    //     scheduler__wakeupSelect_intIssueReq_14 scheduler__wakeupSelect_intIssueReq_15
    //     scheduler__wakeupSelect_intIssueReq_2 scheduler__wakeupSelect_intIssueReq_3
    //     scheduler__wakeupSelect_intIssueReq_4 scheduler__wakeupSelect_intIssueReq_5
    //     scheduler__wakeupSelect_intIssueReq_6 scheduler__wakeupSelect_intIssueReq_7
    //     scheduler__wakeupSelect_intIssueReq_8 scheduler__wakeupSelect_intIssueReq_9
    //     scheduler__wakeupSelect_loadIssueReq_0 scheduler__wakeupSelect_loadIssueReq_1
    //     scheduler__wakeupSelect_loadIssueReq_10 scheduler__wakeupSelect_loadIssueReq_11
    //     scheduler__wakeupSelect_loadIssueReq_12 scheduler__wakeupSelect_loadIssueReq_13
    //     scheduler__wakeupSelect_loadIssueReq_14 scheduler__wakeupSelect_loadIssueReq_15
    //     scheduler__wakeupSelect_loadIssueReq_2 scheduler__wakeupSelect_loadIssueReq_3
    //     scheduler__wakeupSelect_loadIssueReq_4 scheduler__wakeupSelect_loadIssueReq_5
    //     scheduler__wakeupSelect_loadIssueReq_6 scheduler__wakeupSelect_loadIssueReq_7
    //     scheduler__wakeupSelect_loadIssueReq_8 scheduler__wakeupSelect_loadIssueReq_9
    //     scheduler__wakeupSelect_memDependencyPred_0 scheduler__wakeupSelect_memDependencyPred_1
    //     scheduler__wakeupSelect_notIssued scheduler__wakeupSelect_storeIssueReq_0
    //     scheduler__wakeupSelect_storeIssueReq_1 scheduler__wakeupSelect_storeIssueReq_10
    //     scheduler__wakeupSelect_storeIssueReq_11 scheduler__wakeupSelect_storeIssueReq_12
    //     scheduler__wakeupSelect_storeIssueReq_13 scheduler__wakeupSelect_storeIssueReq_14
    //     scheduler__wakeupSelect_storeIssueReq_15 scheduler__wakeupSelect_storeIssueReq_2
    //     scheduler__wakeupSelect_storeIssueReq_3 scheduler__wakeupSelect_storeIssueReq_4
    //     scheduler__wakeupSelect_storeIssueReq_5 scheduler__wakeupSelect_storeIssueReq_6
    //     scheduler__wakeupSelect_storeIssueReq_7 scheduler__wakeupSelect_storeIssueReq_8
    //     scheduler__wakeupSelect_storeIssueReq_9 scheduler__wakeupSelect_writeDstTag_0
    //     scheduler__wakeupSelect_writeDstTag_1 scheduler__wakeupSelect_writePtr_0
    //     scheduler__wakeupSelect_writePtr_1 scheduler__wakeupSelect_writeSrcTag_0
    //     scheduler__wakeupSelect_writeSrcTag_1 scheduler__wakeupSelect_write_0 scheduler__wakeupSelect_write_1
    //     serialTxFull storeCommitter__ioUnit_ioWE storeCommitter__ioUnit_ioWriteAddrIn
    //     storeCommitter__ioUnit_ioWriteDataIn storeCommitter__perfCounter_storeMiss
    //     storeCommitter__port_busyInRecovery storeCommitter__port_releaseStoreQueueHead
    //     storeCommitter__port_releaseStoreQueueHeadEntryNum storeCommitter__port_retiredStoreQueuePtr
    //     storeQueue__port_allocatedStoreQueuePtr_0 storeQueue__port_storeQueueAllocatable
    //     storeQueue__port_storeQueueCount storeQueue__port_storeQueueEmpty storeQueue__port_storeQueueHeadPtr
    //     storeQueue__recovery_storeQueueHeadPtr wakeupPipelineRegister__port_releaseEntry_2
    //     wakeupPipelineRegister__port_releaseEntry_3 wakeupPipelineRegister__port_releaseEntry_4
    //     wakeupPipelineRegister__port_releaseEntry_5 wakeupPipelineRegister__port_releasePtr_0
    //     wakeupPipelineRegister__port_releasePtr_1 wakeupPipelineRegister__port_releasePtr_2
    //     wakeupPipelineRegister__port_releasePtr_3 wakeupPipelineRegister__port_releasePtr_4
    //     wakeupPipelineRegister__port_releasePtr_5 wakeupPipelineRegister__port_wakeupPtr_0
    //     wakeupPipelineRegister__port_wakeupPtr_1 wakeupPipelineRegister__port_wakeupPtr_2
    //     wakeupPipelineRegister__port_wakeupPtr_3 wakeupPipelineRegister__port_wakeupPtr_4
    //     wakeupPipelineRegister__port_wakeupPtr_5 wakeupPipelineRegister__port_wakeupVector_2
    //     wakeupPipelineRegister__port_wakeupVector_3 wakeupPipelineRegister__port_wakeupVector_4
    //     wakeupPipelineRegister__port_wakeupVector_5 wakeupPipelineRegister__port_wakeup_2
    //     wakeupPipelineRegister__port_wakeup_3 wakeupPipelineRegister__port_wakeup_4
    //     wakeupPipelineRegister__port_wakeup_5 wakeupPipelineRegister__recovery_wakeupPipelineRegFlushedOpExist
    memoryAccessController(in, out);
    cacheFlushRequest(in, q, t, out);
    t.stall = Core_glue_io::controller__port_scStage_t::stall(in.controller__port_scStage);
    out.replayQueue__port_stall = out.scheduler__port_stall = t.stall;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   ioUnit__plicUnit_ioReadDataOut
    //   inputs that become readable at this phase (231):
    //     activeList__port_readData_0 activeList__port_readData_1 activeList__recovery_flushAllInsns
    //     cmStage__csrUnit_fflagsData cmStage__csrUnit_fflagsWE cmStage__csrUnit_fpStateDirty
    //     cmStage__csrUnit_retireNum cmStage__debug_lastCommittedPC cmStage__loadStoreUnit_commitStore
    //     cmStage__loadStoreUnit_commitStoreNum cmStage__loadStoreUnit_releaseLoadQueue
    //     cmStage__loadStoreUnit_releaseLoadQueueEntryNum cmStage__recovery_exceptionDetectedInCommitStage
    //     cmStage__recovery_recoveryCauseFromCommitStage cmStage__recovery_recoveryOpIndex
    //     cmStage__recovery_refetchTypeFromCommitStage cmStage__renameLogic_commit cmStage__renameLogic_commitNum
    //     cmStage__renameLogic_retRMT_WriteReg cmStage__renameLogic_retRMT_WriteReg_LogRegNum_0
    //     cmStage__renameLogic_retRMT_WriteReg_LogRegNum_1 cmStage__renameLogic_retRMT_WriteReg_PhyRegNum_0
    //     cmStage__renameLogic_retRMT_WriteReg_PhyRegNum_1 complexExStage__bypass_complexDstRegDataOut_0
    //     complexExStage__mulDivUnit_dataInA complexExStage__mulDivUnit_dataInB complexExStage__mulDivUnit_divReq
    //     complexExStage__mulDivUnit_stall complexExStage__port_nextStage_0
    //     complexExStage__scheduler_complexRecordEntry complexIsStage__mulDivUnit_acquireActiveListPtr
    //     complexIsStage__mulDivUnit_acquireOpDst_0 complexIsStage__mulDivUnit_divAcquire
    //     complexIsStage__port_nextStage_0 complexIsStage__scheduler_complexIssue complexRrStage__port_nextStage_0
    //     complexRwStage__activeList_complexWrite complexRwStage__activeList_complexWriteData_0
    //     complexRwStage__mulDivUnit_divPassedRW complexRwStage__mulDivUnit_divWriteReady
    //     complexRwStage__registerFile_complexDstRegData_0 complexRwStage__registerFile_complexDstRegNum_0
    //     complexRwStage__registerFile_complexDstRegWE controller__port_idStage controller__port_ifStage
    //     controller__port_npStage controller__port_pdStage controller__port_rnStage
    //     controller__port_stallByDecodeStage controller__port_wholePipelineEmpty csrUnit__port_csrReadOut
    //     csrUnit__port_csrUnitTriggerExcpt csrUnit__port_excptTargetAddr csrUnit__port_recoverELP_FromCSR
    //     destinationRAM__port_wakeupDstTag_0 destinationRAM__port_wakeupDstTag_1
    //     destinationRAM__port_wakeupDstTag_2 destinationRAM__port_wakeupDstTag_3
    //     destinationRAM__port_wakeupDstTag_4 destinationRAM__port_wakeupDstTag_5 fpDivSqrtUnit__port_Busy
    //     fpDivSqrtUnit__port_Free fpDivSqrtUnit__port_writeValid fpExStage__fpDivSqrtUnit_Req
    //     fpExStage__port_nextStage_0 fpExStage__scheduler_fpRecordEntry fpIsStage__fpDivSqrtUnit_Acquire
    //     fpIsStage__fpDivSqrtUnit_acquireActiveListPtr fpIsStage__fpDivSqrtUnit_acquireOpDst_0
    //     fpIsStage__port_nextStage_0 fpIsStage__scheduler_fpIssue fpRrStage__port_nextStage_0
    //     fpRwStage__activeList_fpFFlagsData_0 fpRwStage__activeList_fpWrite fpRwStage__activeList_fpWriteData_0
    //     fpRwStage__fpDivSqrtUnit_passedRW fpRwStage__fpDivSqrtUnit_writeReady
    //     fpRwStage__registerFile_fpDstRegData_0 fpRwStage__registerFile_fpDstRegNum_0
    //     fpRwStage__registerFile_fpDstRegWE iCache__next_icReadDataOut_0 iCache__next_icReadDataOut_1
    //     iCache__next_icReadHit_0 iCache__next_icReadHit_1 ifStage__ctrl_ifStageSendBubbleLower
    //     intExStage__bypass_intDstRegDataOut_0 intExStage__bypass_intDstRegDataOut_1 intExStage__port_nextStage_0
    //     intExStage__port_nextStage_1 intIsStage__port_nextStage_0 intIsStage__port_nextStage_1
    //     intIsStage__scheduler_intIssue_0 intIsStage__scheduler_intIssue_1 intRrStage__port_nextStage_0
    //     intRrStage__port_nextStage_1 intRwStage__activeList_intWriteData_0 intRwStage__activeList_intWriteData_1
    //     intRwStage__activeList_intWrite_0 intRwStage__activeList_intWrite_1 intRwStage__ifStage_brResult_0
    //     intRwStage__ifStage_brResult_1 intRwStage__registerFile_intDstRegWE_0
    //     intRwStage__registerFile_intDstRegWE_1 intRwStage__scheduler_intRecordEntry_0
    //     intRwStage__scheduler_intRecordEntry_1 ioUnit__plicUnit_ioRE ioUnit__plicUnit_ioWE
    //     ioUnit__plicUnit_ioWriteDataIn ioUnit__plicUnit_phyRawReadAddrIn ioUnit__plicUnit_phyRawWriteAddrIn
    //     ioUnit__port_serialWE ioUnit__port_serialWriteDataOut issueQueue__recovery_flushIQ_Entry
    //     loadQueue__port_conflict loadQueue__port_conflictLoadPC maStage__amoCache_invalidate
    //     maStage__amoCache_writeEnable maStage__ioUnit_ioRE maStage__port_nextStage_1
    //     memExStage__loadStoreUnit_dcReadAddr_0 memExStage__loadStoreUnit_dcReadReq
    //     memExStage__loadStoreUnit_dcReadUncachable memExStage__port_nextStage_0 memExStage__port_nextStage_1
    //     memIsStage__port_nextStage_0 memIsStage__port_nextStage_1 memIsStage__scheduler_memIssue_0
    //     memIsStage__scheduler_memIssue_1 memRrStage__port_nextStage_0 memRrStage__port_nextStage_1
    //     memRwStage__activeList_memWriteData_0 memRwStage__activeList_memWriteData_1
    //     memRwStage__activeList_memWrite_0 memRwStage__activeList_memWrite_1 memRwStage__registerFile_memDstRegWE_0
    //     memRwStage__registerFile_memDstRegWE_1 mtStage__loadStoreUnit_executeLoad
    //     mtStage__loadStoreUnit_executeStore mtStage__loadStoreUnit_executedLoadQueuePtrByStore
    //     mtStage__loadStoreUnit_executedStoreAddr_0 mtStage__loadStoreUnit_executedStoreCondEnabled
    //     mtStage__loadStoreUnit_executedStoreData mtStage__loadStoreUnit_executedStoreMemAccessMode_0
    //     mtStage__loadStoreUnit_executedStoreQueuePtrByStore mtStage__loadStoreUnit_executedStoreVectorData
    //     mtStage__perfCounter_loadMiss mtStage__scheduler_memRecordEntry_1 mulDivUnit__port_divBusy
    //     mulDivUnit__port_divFree mulDivUnit__port_divWriteValid npStage__port_predNextPC
    //     recoveryManager__idStage_recoveredELP recoveryManager__port_recoveredPC_FromRwCommit
    //     recoveryManager__port_toCommitPhase recoveryManager__port_unableToStartRecovery
    //     registerFile__port_complexSrcRegDataA_0 registerFile__port_complexSrcRegDataB_0
    //     registerFile__port_fpSrcRegDataA_0 registerFile__port_fpSrcRegDataB_0 registerFile__port_fpSrcRegDataC_0
    //     registerFile__port_intSrcRegDataA_0 registerFile__port_intSrcRegDataA_1
    //     registerFile__port_intSrcRegDataB_0 registerFile__port_intSrcRegDataB_1
    //     registerFile__port_memSrcRegDataA_0 registerFile__port_memSrcRegDataA_1
    //     registerFile__port_memSrcRegDataB_0 registerFile__port_memSrcRegDataB_1 renameLogic__port_allocatable
    //     renameLogic__port_phyDstReg_0 renameLogic__port_watWriteLogRegNum_0 renameLogic__port_watWriteLogRegNum_1
    //     renameLogic__recovery_renameLogicRecoveryRMT retirementRMT__port_retRMT_ReadReg_PhyRegNum_0
    //     retirementRMT__port_retRMT_ReadReg_PhyRegNum_1 rmt_wat__port_phyPrevDstReg_0 rmt_wat__port_phySrcRegA_0
    //     rmt_wat__port_phySrcRegB_0 rmt_wat__port_phySrcRegC_0 rmt_wat__port_prevDependIssueQueuePtr_0
    //     rmt_wat__port_srcIssueQueuePtrRegA_0 rmt_wat__port_srcIssueQueuePtrRegB_0
    //     rmt_wat__port_srcIssueQueuePtrRegC_0 rnStage__activeList_pushedTailData_0
    //     rnStage__ctrl_rnStageSendBubbleLower scheduler__wakeupSelect_complexIssueReq_0
    //     scheduler__wakeupSelect_complexIssueReq_1 scheduler__wakeupSelect_complexIssueReq_10
    //     scheduler__wakeupSelect_complexIssueReq_11 scheduler__wakeupSelect_complexIssueReq_12
    //     scheduler__wakeupSelect_complexIssueReq_13 scheduler__wakeupSelect_complexIssueReq_14
    //     scheduler__wakeupSelect_complexIssueReq_15 scheduler__wakeupSelect_complexIssueReq_2
    //     scheduler__wakeupSelect_complexIssueReq_3 scheduler__wakeupSelect_complexIssueReq_4
    //     scheduler__wakeupSelect_complexIssueReq_5 scheduler__wakeupSelect_complexIssueReq_6
    //     scheduler__wakeupSelect_complexIssueReq_7 scheduler__wakeupSelect_complexIssueReq_8
    //     scheduler__wakeupSelect_complexIssueReq_9 scheduler__wakeupSelect_fpIssueReq_0
    //     scheduler__wakeupSelect_fpIssueReq_1 scheduler__wakeupSelect_fpIssueReq_10
    //     scheduler__wakeupSelect_fpIssueReq_11 scheduler__wakeupSelect_fpIssueReq_12
    //     scheduler__wakeupSelect_fpIssueReq_13 scheduler__wakeupSelect_fpIssueReq_14
    //     scheduler__wakeupSelect_fpIssueReq_15 scheduler__wakeupSelect_fpIssueReq_2
    //     scheduler__wakeupSelect_fpIssueReq_3 scheduler__wakeupSelect_fpIssueReq_4
    //     scheduler__wakeupSelect_fpIssueReq_5 scheduler__wakeupSelect_fpIssueReq_6
    //     scheduler__wakeupSelect_fpIssueReq_7 scheduler__wakeupSelect_fpIssueReq_8
    //     scheduler__wakeupSelect_fpIssueReq_9 scheduler__wakeupSelect_stall storeCommitter__port_dcWriteAddr
    //     storeCommitter__port_dcWriteByteWE storeCommitter__port_dcWriteData storeCommitter__port_dcWriteReq
    //     storeCommitter__port_dcWriteUncachable storeQueue__port_forwardMiss storeQueue__port_forwardedLoadData
    //     storeQueue__port_retiredStoreByteWE storeQueue__port_retiredStoreCondEnabled
    //     storeQueue__port_retiredStoreData storeQueue__port_retiredStoreLSQ_BlockAddr
    //     storeQueue__port_retiredStoreWordWE storeQueue__port_storeLoadForwarded
    plicRead(in, q, t, out);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 6 outputs:
    //   complexIsStage__prev_complexNextStage_0 fpIsStage__prev_fpNextStage_0 intIsStage__prev_intNextStage_0
    //   intIsStage__prev_intNextStage_1 memIsStage__prev_memNextStage_0 memIsStage__prev_memNextStage_1
    //   inputs that become readable at this phase (124):
    //     activeList__port_detectedFlushRangeTailPtr activeList__port_exceptionOpPtr
    //     activeList__port_pushedTailPtr_1 activeList__recovery_elp_FromRwStage
    //     activeList__recovery_exceptionDetectedInRwStage activeList__recovery_nextELP_FromRwStage
    //     activeList__recovery_recoveredPC_FromRwStage activeList__recovery_refetchTypeFromRwStage
    //     dCache__lsu_dcWriteReqAck idStage__perfCounter_branchPredMissDetectedOnDecode idStage__port_nextFlush
    //     idStage__port_nextStage_0 idStage__port_nextStage_1 ifStage__perfCounter_icMiss ifStage__port_nextStage_0
    //     ifStage__port_nextStage_1 interruptCtrl__csrUnit_triggerInterrupt
    //     interruptCtrl__decodeStage_setELP_OnInterrupt interruptCtrl__fetchStage_interruptAddrWE
    //     ioUnit__port_ioReadDataOut issueQueue__port_allocatedPtr_0 issueQueue__port_allocatedPtr_1
    //     issueQueue__recovery_selectedActiveListPtr_0 issueQueue__recovery_selectedActiveListPtr_1
    //     issueQueue__recovery_selectedActiveListPtr_2 issueQueue__recovery_selectedActiveListPtr_3
    //     issueQueue__recovery_selectedActiveListPtr_4 issueQueue__recovery_selectedActiveListPtr_5
    //     loadQueue__port_allocatedLoadQueuePtr_1 maStage__amoCache_writeData maStage__bypass_memDstRegDataOut_0
    //     maStage__port_nextStage_0 mtStage__loadStoreUnit_executedLoadRegValid
    //     mtStage__loadStoreUnit_executedStoreRegValid mtStage__loadStoreUnit_memAccessOrderViolation
    //     mtStage__port_nextStage_0 mtStage__port_nextStage_1 mtStage__scheduler_memRecordData_0
    //     mtStage__scheduler_memRecordEntry_0 npStage__port_icNextReadAddrIn npStage__port_nextStage_0
    //     npStage__port_nextStage_1 npStage__port_pcIn npStage__port_pcWE pdStage__port_nextStage_0
    //     pdStage__port_nextStage_1 renameLogic__port_phyDstReg_1 renameLogic__port_rmtWriteReg
    //     renameLogic__port_rmtWriteReg_LogRegNum_0 renameLogic__port_rmtWriteReg_LogRegNum_1
    //     renameLogic__port_rmtWriteReg_PhyRegNum_0 renameLogic__port_rmtWriteReg_PhyRegNum_1
    //     renameLogic__port_watWriteIssueQueuePtr_0 renameLogic__port_watWriteIssueQueuePtr_1
    //     renameLogic__port_watWriteReg_0 renameLogic__port_watWriteReg_1
    //     renameLogicCommitter__activeList_popHeadNum rmt_wat__port_phyPrevDstReg_1 rmt_wat__port_phySrcRegA_1
    //     rmt_wat__port_phySrcRegB_1 rmt_wat__port_phySrcRegC_1 rnStage__activeList_pushTail_0
    //     rnStage__activeList_pushTail_1 rnStage__loadStoreUnit_allocateLoadQueue_0
    //     rnStage__loadStoreUnit_allocateLoadQueue_1 rnStage__loadStoreUnit_allocateStoreQueue_0
    //     rnStage__loadStoreUnit_allocateStoreQueue_1 rnStage__port_nextStage_0 rnStage__renameLogic_updateRMT
    //     rnStage__renameLogic_watWriteIssueQueuePtrFromPipeReg_0
    //     rnStage__renameLogic_watWriteIssueQueuePtrFromPipeReg_1 rnStage__renameLogic_watWriteRegFromPipeReg
    //     rnStage__scheduler_allocate_0 rnStage__scheduler_allocate_1 scheduler__port_selectedPtr_0
    //     scheduler__port_selectedPtr_1 scheduler__port_selectedPtr_2 scheduler__port_selectedPtr_3
    //     scheduler__port_selectedPtr_4 scheduler__port_selectedPtr_5 scheduler__port_selected_0
    //     scheduler__port_selected_1 scheduler__port_selected_2 scheduler__port_selected_3
    //     scheduler__port_selected_4 scheduler__port_selected_5 selectLogic__port_selectedPtr_0
    //     selectLogic__port_selectedPtr_1 selectLogic__port_selectedPtr_2 selectLogic__port_selectedPtr_3
    //     selectLogic__port_selectedPtr_4 selectLogic__port_selectedPtr_5 selectLogic__port_selectedVector_0
    //     selectLogic__port_selectedVector_1 selectLogic__port_selectedVector_2 selectLogic__port_selectedVector_3
    //     selectLogic__port_selectedVector_4 selectLogic__port_selectedVector_5 selectLogic__port_selected_0
    //     selectLogic__port_selected_1 selectLogic__port_selected_2 selectLogic__port_selected_3
    //     selectLogic__port_selected_4 selectLogic__port_selected_5 selectLogic__recovery_selectedPtr_0
    //     selectLogic__recovery_selectedPtr_1 selectLogic__recovery_selectedPtr_2
    //     selectLogic__recovery_selectedPtr_3 selectLogic__recovery_selectedPtr_4
    //     selectLogic__recovery_selectedPtr_5 selectLogic__recovery_selected_0 selectLogic__recovery_selected_1
    //     selectLogic__recovery_selected_2 selectLogic__recovery_selected_3 selectLogic__recovery_selected_4
    //     selectLogic__recovery_selected_5 storeQueue__port_allocatedStoreQueuePtr_1 wakeupLogic__port_opReady
    //     wakeupPipelineRegister__port_releaseEntry_0 wakeupPipelineRegister__port_releaseEntry_1
    //     wakeupPipelineRegister__port_wakeupVector_0 wakeupPipelineRegister__port_wakeupVector_1
    //     wakeupPipelineRegister__port_wakeup_0 wakeupPipelineRegister__port_wakeup_1
    scheduleStage(in, t, out);
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    coreDebug(in, d);
    cacheFlushManager(in, q, t, d);
    pc(in, d);
    performanceCounter(in, q, d);
    amoCache(in, q, d);
    memoryDependencyPredictor(in, q, d);
    plicNext(in, q, t, d);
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
static_assert(std::is_same_v<Core_glue::In, Core_glue_In> && std::is_same_v<Core_glue::Out, Core_glue_Out> && Core_glue::kFrameV3, "Core_glue: the generated frame was changed");
