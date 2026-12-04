// MemoryTagAccessStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module MemoryTagAccessStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/MemoryTagAccessStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/MemoryTagAccessStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/MemoryTagAccessStage_io.h"
struct MemoryTagAccessStage {
  using In = MemoryTagAccessStage_In; using Out = MemoryTagAccessStage_Out; using Care = MemoryTagAccessStage_Care; using Out_S = MemoryTagAccessStage_Out_S;
  using In_0 = MemoryTagAccessStage_In_0; using Out_0 = MemoryTagAccessStage_Out_0;
  using In_1 = MemoryTagAccessStage_In_1; using Out_1 = MemoryTagAccessStage_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      llmcpp::DArr<std::remove_cvref_t<decltype(In::prev_nextStage_0)>, rsd_cfg::MEM_ISSUE_WIDTH> pipeReg;
      std::remove_cvref_t<decltype(In::amoCache_readAddr)> prevReservedAddr{};
      bool prevIsReserved{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall, ldUpdate, stUpdate, ldAligned, stAligned;
      bool isLoad, isStore, isZaamo, isLoadIO, amoCacheHit, replaceStoreByLoad;
      bool isScFail, ldAllocatedMSHR, updateIsReservedByLR, updateIsReservedBySC;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // MemoryTagAccessStage.sv. State exposes registered operands, phase 0 issues
    // requests, and phase 1 resolves results and replay using the LSU feedback.
    using Pipe = MemoryTagAccessStage_io::prev_nextStage_t;
    using Next = MemoryTagAccessStage_io::port_nextStage_t;
    using Record = MemoryTagAccessStage_io::scheduler_memRecordData_t;
    using Control = MemoryTagAccessStage_io::ctrl_backEnd_t;
    static constexpr unsigned LoadLane = 0;
    static constexpr unsigned StoreLane = rsd_cfg::STORE_ISSUE_LANE_BEGIN;

    enum MemOp { Load, Store, Mul, Div, Csr, Fence, Env, Zaamo };
    enum MapType { Memory, Io, Illegal };
    enum ExecState {
        NotFinished = 0, Success = 1, RefetchThis = 2, RefetchNext = 3,
        TrapEcall = 4, TrapEbreak = 5, TrapSret = 6, TrapMret = 7,
        LoadMisaligned = 8, LoadViolation = 9, StoreMisaligned = 10,
        StoreViolation = 11, InsnIllegal = 12, InsnViolation = 13,
        ForwardingMiss = 15, RefetchSerialized = 16, LpadFault = 17
    };

    // MemoryTagAccessStage.sv:151. Recovery and access checks for both lanes.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned opPtr) {
        const auto head = in.recovery_flushRangeHeadPtr;
        const auto tail = in.recovery_flushRangeTailPtr;
        const bool inRange = head <= tail ? opPtr >= head && opPtr < tail
                                          : opPtr >= head || opPtr < tail;
        return in.recovery_toRecoveryPhase && (in.recovery_flushAllInsns || inRange);
    }

    LLMCPP_HELPER bool IsMisalignedAddress(const std::remove_cvref_t<decltype(In::prev_nextStage_0)>& pipe) {
        const auto size = Pipe::memQueueData_memOpInfo_memAccessMode_size(pipe);
        const auto addr = Pipe::addrOut(pipe);
        return (size == 1 && (addr & 1)) || (size == 2 && (addr & 3));
    }

    // MemoryTagAccessStage.sv:265. Fields common to both next-stage registers.
    LLMCPP_HELPER void nextStageBase(decltype(Out::port_nextStage_0)& next,
                                   const std::remove_cvref_t<decltype(In::prev_nextStage_0)>& pipe,
                                   bool valid, bool regValid) {
        next = {};
        Next::set_valid(next, valid);
        Next::set_regValid(next, regValid);
        Next::set_addrOut(next, Pipe::addrOut(pipe));
        Next::set_memMapType(next, Pipe::memMapType(pipe));
        Next::set_phyAddrOut(next, Pipe::phyAddrOut(pipe));
        Next::set_csrDataOut(next, Pipe::dataIn(pipe));
        Next::set_isZalrsc(next, Pipe::memQueueData_memOpInfo_isZalrsc(pipe));
        Next::set_opDst(next, Pipe::memQueueData_opDst(pipe));
        Next::set_activeListPtr(next, Pipe::memQueueData_activeListPtr(pipe));
        Next::set_loadQueueRecoveryPtr(next, Pipe::memQueueData_loadQueueRecoveryPtr(pipe));
        Next::set_storeQueueRecoveryPtr(next, Pipe::memQueueData_storeQueueRecoveryPtr(pipe));
        Next::set_pc(next, Pipe::memQueueData_pc(pipe));
    }

    // MemoryTagAccessStage.sv:294. Load completion before access faults and AMO replay.
    LLMCPP_HELPER ExecState loadExecState(const In_1& in, const Tmp& t,
                                        const std::remove_cvref_t<decltype(In::prev_nextStage_0)>& pipe,
                                        bool regValid, bool hasAllocatedMSHR) {
        if (!t.ldUpdate || !regValid) return NotFinished;
        const auto op = Pipe::memQueueData_memOpInfo_opType(pipe);
        if (t.isLoad || (t.isZaamo && !t.amoCacheHit)) {
            if (t.isLoadIO && !Pipe::memQueueData_serialized(pipe)) return RefetchSerialized;
            if (Pipe::memMapType(pipe) != Memory) return Success;
            if (in.loadStoreUnit_storeLoadForwarded)
                return in.loadStoreUnit_forwardMiss ? ForwardingMiss : Success;
            return in.loadStoreUnit_mshrReadHit ||
                   (!hasAllocatedMSHR && in.loadStoreUnit_dcReadHit) ? Success : RefetchThis;
        }
        if (t.isZaamo) return Success;
        if (hasAllocatedMSHR) return in.loadStoreUnit_mshrReadHit ? Success : RefetchThis;
        if (op == Env) {
            static constexpr ExecState trap[] = {
                TrapEcall, TrapEbreak, TrapSret, TrapMret,
                InsnIllegal, InsnViolation, TrapEbreak, LpadFault
            };
            return trap[Pipe::memQueueData_memOpInfo_envCode(pipe)];
        }
        if (op == Fence && Pipe::memQueueData_memOpInfo_isFenceI(pipe)) return RefetchNext;
        if (rsd_cfg::COMPLEX_ISSUE_WIDTH == 0 && op == Div) return NotFinished;
        return Success;
    }

    // MemoryTagAccessStage.sv:350, 531. Access faults take priority over refetch-next.
    LLMCPP_HELPER ExecState accessFault(ExecState state, bool store, bool illegal, bool aligned) {
        if (state == Success || state == RefetchNext) {
            if (illegal) return store ? StoreViolation : LoadViolation;
            if (!aligned) return store ? StoreMisaligned : LoadMisaligned;
        }
        return state;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 7 outputs:
    //   loadStoreUnit_executedLoadAddr_0 loadStoreUnit_executedLoadMemAccessMode_0
    //   loadStoreUnit_executedLoadMemMapType loadStoreUnit_executedLoadPC loadStoreUnit_executedLoadQueuePtrByLoad
    //   loadStoreUnit_executedStoreQueuePtrByLoad scheduler_memRecordData_1
    const auto& load = q.pipeReg[LoadLane];
    out.loadStoreUnit_executedLoadAddr_0 = Pipe::phyAddrOut(load);
    out.loadStoreUnit_executedLoadMemAccessMode_0 = Pipe::memQueueData_memOpInfo_memAccessMode(load);
    out.loadStoreUnit_executedLoadMemMapType = Pipe::memMapType(load);
    out.loadStoreUnit_executedLoadPC = Pipe::memQueueData_pc(load);
    out.loadStoreUnit_executedLoadQueuePtrByLoad = Pipe::memQueueData_loadQueuePtr(load);
    out.loadStoreUnit_executedStoreQueuePtrByLoad = Pipe::memQueueData_storeQueuePtr(load);

    auto& record = out.scheduler_memRecordData_1;
    record = Pipe::memQueueData(q.pipeReg[StoreLane]);
    Record::set_hasAllocatedMSHR(record, 0);
    Record::set_mshrID(record, 0);
    Record::set_hasLoadedAMOCache(record, 0);
    Record::set_serialized(record, 0);
    Record::set_elp(record, 0);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 11 outputs:
    //   loadStoreUnit_executeLoad loadStoreUnit_executeStore loadStoreUnit_executedLoadQueuePtrByStore
    //   loadStoreUnit_executedStoreAddr_0 loadStoreUnit_executedStoreCondEnabled loadStoreUnit_executedStoreData
    //   loadStoreUnit_executedStoreMemAccessMode_0 loadStoreUnit_executedStoreQueuePtrByStore
    //   loadStoreUnit_executedStoreVectorData perfCounter_loadMiss scheduler_memRecordEntry_1
    //   inputs that become readable at this phase (17):
    //     amoCache_cached amoCache_readAddr ctrl_backEnd loadStoreUnit_dcReadHit loadStoreUnit_forwardMiss
    //     loadStoreUnit_loadHasAllocatedMSHR loadStoreUnit_loadMSHRID loadStoreUnit_mshrAddrHit
    //     loadStoreUnit_mshrAddrHitMSHRID loadStoreUnit_mshrReadHit port_rst prev_nextStage_0 prev_nextStage_1
    //     recovery_flushAllInsns recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    const auto& load = q.pipeReg[LoadLane];
    const auto& store = q.pipeReg[StoreLane];
    t.stall = Control::stall(in.ctrl_backEnd);
    const bool enabled = !t.stall && !Control::clear(in.ctrl_backEnd);
    t.ldUpdate = enabled && Pipe::valid(load) &&
                 !SelectiveFlushDetector(in, Pipe::memQueueData_activeListPtr(load));
    t.stUpdate = enabled && Pipe::valid(store) &&
                 !SelectiveFlushDetector(in, Pipe::memQueueData_activeListPtr(store));
    t.ldAligned = !IsMisalignedAddress(load);
    t.stAligned = !IsMisalignedAddress(store);
    const auto loadOp = Pipe::memQueueData_memOpInfo_opType(load);
    const auto loadMap = Pipe::memMapType(load);
    const auto loadAddr = Pipe::phyAddrOut(load);
    t.isLoad = loadOp == Load;
    t.isZaamo = loadOp == Zaamo;
    t.isLoadIO = t.isLoad && loadMap == Io;
    t.amoCacheHit = in.amoCache_cached && in.amoCache_readAddr == loadAddr;
    out.loadStoreUnit_executeLoad = t.ldUpdate &&
        (t.isLoadIO ? Pipe::memQueueData_serialized(load) && t.ldAligned
                    : loadMap == Memory && (t.isLoad || (t.isZaamo && !t.amoCacheHit)));

    t.replaceStoreByLoad = t.ldUpdate && t.isZaamo && t.amoCacheHit &&
                          Pipe::regValid(load) && loadMap != Illegal && t.ldAligned;
    t.isStore = Pipe::memQueueData_memOpInfo_opType(store) == Store;
    t.isScFail = t.isStore && Pipe::memQueueData_memOpInfo_isZalrsc(store) &&
                 (!q.prevIsReserved || Pipe::phyAddrOut(store) != q.prevReservedAddr);
    const auto& request = t.replaceStoreByLoad ? load : store;
    out.loadStoreUnit_executeStore = t.replaceStoreByLoad ||
        (t.stUpdate && t.isStore && Pipe::memMapType(store) != Illegal);
    out.loadStoreUnit_executedStoreCondEnabled = t.replaceStoreByLoad ||
        (Pipe::condEnabled(store) && !t.isScFail);
    out.loadStoreUnit_executedStoreAddr_0 = Pipe::phyAddrOut(request);
    out.loadStoreUnit_executedStoreData = Pipe::dataIn(request);
    out.loadStoreUnit_executedStoreVectorData = 0;
    out.loadStoreUnit_executedStoreMemAccessMode_0 = Pipe::memQueueData_memOpInfo_memAccessMode(request);
    out.loadStoreUnit_executedLoadQueuePtrByStore = Pipe::memQueueData_loadQueuePtr(request);
    out.loadStoreUnit_executedStoreQueuePtrByStore = Pipe::memQueueData_storeQueuePtr(request);

    t.ldAllocatedMSHR = !Pipe::memQueueData_hasAllocatedMSHR(load) &&
                        in.loadStoreUnit_loadHasAllocatedMSHR;
    out.perfCounter_loadMiss = t.ldUpdate && t.isLoad && t.ldAllocatedMSHR;
    out.scheduler_memRecordEntry_1 = t.stUpdate && !Pipe::regValid(store);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 7 outputs:
    //   loadStoreUnit_executedLoadRegValid loadStoreUnit_executedStoreRegValid loadStoreUnit_memAccessOrderViolation
    //   port_nextStage_0 port_nextStage_1 scheduler_memRecordData_0 scheduler_memRecordEntry_0
    //   inputs that become readable at this phase (2):
    //     loadStoreUnit_conflict loadStoreUnit_storeLoadForwarded
    const auto& load = q.pipeReg[LoadLane];
    const auto& store = q.pipeReg[StoreLane];
    const bool hadMSHR = Pipe::memQueueData_hasAllocatedMSHR(load);
    const bool forwarded = in.loadStoreUnit_storeLoadForwarded;
    const bool storeForwardMiss = hadMSHR && forwarded && in.loadStoreUnit_forwardMiss;
    const bool hasAllocatedMSHR = (hadMSHR && !storeForwardMiss) || t.ldAllocatedMSHR;
    auto mshrID = Pipe::memQueueData_mshrID(load);
    if (t.ldAllocatedMSHR) mshrID = in.loadStoreUnit_loadMSHRID;
    else if (!hadMSHR && in.loadStoreUnit_mshrAddrHit) mshrID = in.loadStoreUnit_mshrAddrHitMSHRID;

    const auto loadMap = Pipe::memMapType(load);
    const bool cacheDataReady = in.loadStoreUnit_mshrReadHit ||
        (!(hadMSHR || t.ldAllocatedMSHR) && in.loadStoreUnit_dcReadHit);
    const bool ldRegValid = Pipe::regValid(load) &&
        ((t.isLoad || t.isZaamo)
            ? loadMap != Memory || (t.isZaamo && t.amoCacheHit) || forwarded || cacheDataReady
            : !hasAllocatedMSHR || in.loadStoreUnit_mshrReadHit);
    const bool loadAccessSuccess = t.ldUpdate && Pipe::regValid(load) &&
        loadMap != Illegal && t.ldAligned &&
        (forwarded ? !in.loadStoreUnit_forwardMiss : cacheDataReady);
    const bool writeAMOCache = t.isZaamo && !t.amoCacheHit && loadAccessSuccess;
    t.updateIsReservedByLR = t.isLoad && Pipe::memQueueData_memOpInfo_isZalrsc(load) &&
                            loadAccessSuccess;

    auto& record = out.scheduler_memRecordData_0;
    record = Pipe::memQueueData(load);
    Record::set_hasAllocatedMSHR(record, hasAllocatedMSHR);
    Record::set_mshrID(record, mshrID);
    Record::set_hasLoadedAMOCache(record, writeAMOCache);
    Record::set_elp(record, 0);
    out.scheduler_memRecordEntry_0 = t.ldUpdate && (!ldRegValid || writeAMOCache);
    out.loadStoreUnit_executedLoadRegValid = ldRegValid;

    auto& ldNext = out.port_nextStage_0;
    nextStageBase(ldNext, load, t.ldUpdate && !in.port_rst, ldRegValid);
    const auto loadOp = Pipe::memQueueData_memOpInfo_opType(load);
    Next::set_isLoad(ldNext, t.isLoad);
    Next::set_isZaamo(ldNext, t.isZaamo);
    Next::set_isCSR(ldNext, loadOp == Csr);
    Next::set_isDiv(ldNext, loadOp == Div);
    Next::set_isMul(ldNext, loadOp == Mul);
    Next::set_hasAllocatedMSHR(ldNext, hasAllocatedMSHR);
    Next::set_mshrID(ldNext, mshrID);
    Next::set_storeForwardMiss(ldNext, storeForwardMiss);
    Next::set_amoCacheHit(ldNext, t.amoCacheHit);
    Next::set_writeAMOCache(ldNext, writeAMOCache);
    Next::set_elp(ldNext, Pipe::memQueueData_elp(load));
    auto ldState = loadExecState(in, t, load, ldRegValid, hasAllocatedMSHR);
    if (t.isLoad || t.isZaamo)
        ldState = accessFault(ldState, t.isZaamo, loadMap == Illegal, t.ldAligned);
    Next::set_execState(ldNext, writeAMOCache ? NotFinished : ldState);

    const bool stRegValid = Pipe::regValid(store);
    const bool storeCompleted = t.stUpdate && stRegValid;
    const bool conflict = storeCompleted && t.isStore && in.loadStoreUnit_conflict;
    t.updateIsReservedBySC = storeCompleted && t.isStore &&
                            Pipe::memQueueData_memOpInfo_isZalrsc(store);
    out.loadStoreUnit_executedStoreRegValid = t.replaceStoreByLoad ? ldRegValid : stRegValid;
    out.loadStoreUnit_memAccessOrderViolation = conflict;
    auto& stNext = out.port_nextStage_1;
    nextStageBase(stNext, store, t.stUpdate && !in.port_rst, stRegValid);
    Next::set_isStore(stNext, t.isStore);
    Next::set_isScFail(stNext, t.isScFail);
    Next::set_storeForwardMiss(stNext, storeForwardMiss);
    auto stState = storeCompleted ? (conflict ? RefetchNext : Success) : NotFinished;
    if (t.isStore)
        stState = accessFault(stState, true, Pipe::memMapType(store) == Illegal, t.stAligned);
    Next::set_execState(stNext, stState);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
        Pipe::set_valid(d.pipeReg.at(LoadLane), 0);
        Pipe::set_valid(d.pipeReg.at(StoreLane), 0);
        d.prevIsReserved = false;
        d.prevReservedAddr = 0;
    } else {
        if (!t.stall) {
            d.pipeReg.at(LoadLane) = in.prev_nextStage_0;
            d.pipeReg.at(StoreLane) = in.prev_nextStage_1;
        }
        if (t.updateIsReservedByLR) {
            d.prevIsReserved = true;
            d.prevReservedAddr = Pipe::phyAddrOut(q.pipeReg[LoadLane]);
        }
        if (t.updateIsReservedBySC) d.prevIsReserved = false;
    }
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    ph_1(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<MemoryTagAccessStage::In, MemoryTagAccessStage_In> && std::is_same_v<MemoryTagAccessStage::Out, MemoryTagAccessStage_Out> && MemoryTagAccessStage::kFrameV3, "MemoryTagAccessStage: the generated frame was changed");
