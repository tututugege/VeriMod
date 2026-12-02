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
      llmcpp::DArr<llmcpp::BV<rsd::MemoryTagAccessStageRegPath::W>, rsd_cfg::MEM_ISSUE_WIDTH> pipeReg;
      rsd_cfg::uint_for_t<rsd_cfg::MEM_ISSUE_WIDTH> valid{};
      bool prevIsReserved{};
      decltype(Out_S::loadStoreUnit_executedLoadAddr_0) prevReservedAddr{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall{}, ldUpdate{}, stUpdate{}, ldRegValid{}, stRegValid{};
      bool isLoad{}, isStore{}, isZaamo{}, amoCacheHit{}, replaceStoreByLoad{};
      bool ldMisaligned{}, isScFail{}, ldHadMSHR{}, ldAllocatedMSHR{};
      bool updateIsReservedByLR{}, updateIsReservedBySC{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // MemoryTagAccessStage.sv: state exposes registered payloads; ph_0 dispatches
    // load/store requests; ph_1 consumes forwarding and conflict results.
    using Pipe = MemoryTagAccessStage_io::prev_nextStage_t;
    using Next = MemoryTagAccessStage_io::port_nextStage_t;
    using Record = MemoryTagAccessStage_io::scheduler_memRecordData_t;
    using Ctrl = MemoryTagAccessStage_io::ctrl_backEnd_t;
    using PipeBits = llmcpp::BV<rsd::MemoryTagAccessStageRegPath::W>;
    using NextBits = decltype(Out_1::port_nextStage_0);
    static constexpr unsigned LOAD_LANE = 0;
    static constexpr unsigned STORE_LANE = rsd_cfg::STORE_ISSUE_LANE_BEGIN;

    enum MemOp : uint8_t {
        MEM_MOP_TYPE_LOAD, MEM_MOP_TYPE_STORE, MEM_MOP_TYPE_MUL, MEM_MOP_TYPE_DIV,
        MEM_MOP_TYPE_CSR, MEM_MOP_TYPE_FENCE, MEM_MOP_TYPE_ENV, MEM_MOP_TYPE_ZAAMO
    };
    enum MemMap : uint8_t { MMT_MEMORY, MMT_IO, MMT_ILLEGAL };
    enum ExecutionState : uint8_t {
        EXEC_STATE_NOT_FINISHED = 0, EXEC_STATE_SUCCESS = 1,
        EXEC_STATE_REFETCH_THIS = 2, EXEC_STATE_REFETCH_NEXT = 3,
        EXEC_STATE_TRAP_ECALL = 4, EXEC_STATE_TRAP_EBREAK = 5,
        EXEC_STATE_TRAP_SRET = 6, EXEC_STATE_TRAP_MRET = 7,
        EXEC_STATE_FAULT_LOAD_MISALIGNED = 8, EXEC_STATE_FAULT_LOAD_VIOLATION = 9,
        EXEC_STATE_FAULT_STORE_MISALIGNED = 10, EXEC_STATE_FAULT_STORE_VIOLATION = 11,
        EXEC_STATE_FAULT_INSN_ILLEGAL = 12, EXEC_STATE_FAULT_INSN_VIOLATION = 13,
        EXEC_STATE_STORE_LOAD_FORWARDING_MISS = 15,
        EXEC_STATE_REFETCH_THIS_SERIALIZED = 16, EXEC_STATE_FAULT_LPAD = 17
    };

    // MemoryTagAccessStage.sv:71, ActiveListIndexTypes.sv:20. The flush range excludes its tail.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned ptr) {
        const auto head = in.recovery_flushRangeHeadPtr;
        const auto tail = in.recovery_flushRangeTailPtr;
        return in.recovery_toRecoveryPhase && (in.recovery_flushAllInsns ||
            (head <= tail ? ptr >= head && ptr < tail : ptr >= head || ptr < tail));
    }

    // OpFormat.sv:295. Byte and vector modes need no alignment check here.
    LLMCPP_HELPER bool IsMisalignedAddress(const PipeBits& pipeReg) {
        constexpr unsigned MEM_ACCESS_SIZE_HALF_WORD = 1, MEM_ACCESS_SIZE_WORD = 2;
        const auto size = Pipe::memQueueData_memOpInfo_memAccessMode_size(pipeReg);
        const auto addr = Pipe::addrOut(pipeReg);
        return (size == MEM_ACCESS_SIZE_HALF_WORD && addr % 2 != 0) ||
               (size == MEM_ACCESS_SIZE_WORD && addr % 4 != 0);
    }

    // MemoryTagAccessStage.sv:133. AMO writeback has priority over the store lane.
    LLMCPP_HELPER void dispatchStore(const Q& q, const Tmp& t, Out_0& out) {
        const auto& store = q.pipeReg[STORE_LANE];
        const auto& src = t.replaceStoreByLoad ? q.pipeReg[LOAD_LANE] : store;
        out.loadStoreUnit_executeStore = t.replaceStoreByLoad ||
            (t.stUpdate && t.isStore && Pipe::memMapType(store) != MMT_ILLEGAL);
        out.loadStoreUnit_executedStoreData = Pipe::dataIn(src);
        out.loadStoreUnit_executedStoreVectorData = 0;
        out.loadStoreUnit_executedStoreAddr_0 = Pipe::phyAddrOut(src);
        out.loadStoreUnit_executedStoreCondEnabled = t.replaceStoreByLoad ||
            (Pipe::condEnabled(store) && !t.isScFail);
        out.loadStoreUnit_executedStoreMemAccessMode_0 = Pipe::memQueueData_memOpInfo_memAccessMode(src);
        out.loadStoreUnit_executedLoadQueuePtrByStore = Pipe::memQueueData_loadQueuePtr(src);
        out.loadStoreUnit_executedStoreQueuePtrByStore = Pipe::memQueueData_storeQueuePtr(src);
    }

    // MemoryTagAccessStage.sv:170. Issue the read phase of an AMO or a permitted load.
    LLMCPP_HELPER void dispatchLoad(const In_0& in, const PipeBits& load, Tmp& t, Out_0& out) {
        const auto op = Pipe::memQueueData_memOpInfo_opType(load);
        const auto map = Pipe::memMapType(load);
        t.isLoad = op == MEM_MOP_TYPE_LOAD;
        t.isZaamo = op == MEM_MOP_TYPE_ZAAMO;
        t.amoCacheHit = in.amoCache_cached && in.amoCache_readAddr == Pipe::phyAddrOut(load);
        t.ldMisaligned = IsMisalignedAddress(load);
        t.ldHadMSHR = Pipe::memQueueData_hasAllocatedMSHR(load);
        t.ldAllocatedMSHR = !t.ldHadMSHR && in.loadStoreUnit_loadHasAllocatedMSHR;
        t.replaceStoreByLoad = t.ldUpdate && t.isZaamo && t.amoCacheHit &&
            Pipe::regValid(load) && map != MMT_ILLEGAL && !t.ldMisaligned;
        out.loadStoreUnit_executeLoad = t.ldUpdate &&
            (map == MMT_MEMORY ? t.isLoad || (t.isZaamo && !t.amoCacheHit) :
             map == MMT_IO && t.isLoad && Pipe::memQueueData_serialized(load) && !t.ldMisaligned);
        out.perfCounter_loadMiss = t.ldUpdate && t.isLoad && t.ldAllocatedMSHR;
    }

    // MemoryTagAccessStage.sv:351. Access faults take priority over successful completion.
    LLMCPP_HELPER ExecutionState accessFault(ExecutionState state, unsigned map, bool misaligned, bool store) {
        if (state != EXEC_STATE_SUCCESS && state != EXEC_STATE_REFETCH_NEXT) return state;
        if (map == MMT_ILLEGAL)
            return store ? EXEC_STATE_FAULT_STORE_VIOLATION : EXEC_STATE_FAULT_LOAD_VIOLATION;
        if (misaligned)
            return store ? EXEC_STATE_FAULT_STORE_MISALIGNED : EXEC_STATE_FAULT_LOAD_MISALIGNED;
        return state;
    }

    LLMCPP_HELPER ExecutionState loadExecState(const In_1& in, const Tmp& t, const PipeBits& load,
                                              bool hasAllocatedMSHR) {
        if (!t.ldUpdate || !t.ldRegValid) return EXEC_STATE_NOT_FINISHED;
        const auto map = Pipe::memMapType(load);
        if (t.isLoad || (t.isZaamo && !t.amoCacheHit)) {
            if (t.isLoad && map == MMT_IO && !Pipe::memQueueData_serialized(load))
                return EXEC_STATE_REFETCH_THIS_SERIALIZED;
            if (map != MMT_MEMORY) return EXEC_STATE_SUCCESS;
            if (in.loadStoreUnit_storeLoadForwarded)
                return in.loadStoreUnit_forwardMiss ? EXEC_STATE_STORE_LOAD_FORWARDING_MISS : EXEC_STATE_SUCCESS;
            const bool cacheHit = in.loadStoreUnit_mshrReadHit || (!hasAllocatedMSHR && in.loadStoreUnit_dcReadHit);
            return cacheHit ? EXEC_STATE_SUCCESS : EXEC_STATE_REFETCH_THIS;
        }
        if (t.isZaamo) return EXEC_STATE_SUCCESS;
        if (hasAllocatedMSHR) return in.loadStoreUnit_mshrReadHit ? EXEC_STATE_SUCCESS : EXEC_STATE_REFETCH_THIS;
        const auto op = Pipe::memQueueData_memOpInfo_opType(load);
        if (op == MEM_MOP_TYPE_ENV) {
            static constexpr ExecutionState envState[] = {
                EXEC_STATE_TRAP_ECALL, EXEC_STATE_TRAP_EBREAK, EXEC_STATE_TRAP_SRET, EXEC_STATE_TRAP_MRET,
                EXEC_STATE_FAULT_INSN_ILLEGAL, EXEC_STATE_FAULT_INSN_VIOLATION,
                EXEC_STATE_TRAP_EBREAK, EXEC_STATE_FAULT_LPAD
            };
            return envState[Pipe::memQueueData_memOpInfo_envCode(load)];
        }
        return op == MEM_MOP_TYPE_FENCE && Pipe::memQueueData_memOpInfo_isFenceI(load) ?
            EXEC_STATE_REFETCH_NEXT : EXEC_STATE_SUCCESS;
    }

    // MemoryTagAccessStage.sv:317, 568. Pack the fields shared by both lanes.
    LLMCPP_HELPER void packNextStage(const PipeBits& pipeReg, bool valid, bool regValid,
                                    ExecutionState execState, NextBits& nextStage) {
        nextStage = {};
        Next::set_valid(nextStage, valid);
        Next::set_regValid(nextStage, regValid);
        Next::set_execState(nextStage, execState);
        Next::set_isZalrsc(nextStage, Pipe::memQueueData_memOpInfo_isZalrsc(pipeReg));
        Next::set_addrOut(nextStage, Pipe::addrOut(pipeReg));
        Next::set_memMapType(nextStage, Pipe::memMapType(pipeReg));
        Next::set_phyAddrOut(nextStage, Pipe::phyAddrOut(pipeReg));
        Next::set_csrDataOut(nextStage, Pipe::dataIn(pipeReg));
        Next::set_opDst(nextStage, Pipe::memQueueData_opDst(pipeReg));
        Next::set_activeListPtr(nextStage, Pipe::memQueueData_activeListPtr(pipeReg));
        Next::set_loadQueueRecoveryPtr(nextStage, Pipe::memQueueData_loadQueueRecoveryPtr(pipeReg));
        Next::set_storeQueueRecoveryPtr(nextStage, Pipe::memQueueData_storeQueueRecoveryPtr(pipeReg));
        Next::set_pc(nextStage, Pipe::memQueueData_pc(pipeReg));
    }

    // MemoryTagAccessStage.sv:213. Resolve cache/forwarding and form the replay record.
    LLMCPP_HELPER bool finishLoad(const In_1& in, const PipeBits& load, Tmp& t, Out_1& out) {
        const bool forwarded = in.loadStoreUnit_storeLoadForwarded;
        const bool storeForwardMiss = t.ldHadMSHR && forwarded && in.loadStoreUnit_forwardMiss;
        const bool hasAllocatedMSHR = (t.ldHadMSHR || t.ldAllocatedMSHR) && !storeForwardMiss;
        const auto mshrID = t.ldAllocatedMSHR ? in.loadStoreUnit_loadMSHRID :
            (!t.ldHadMSHR && in.loadStoreUnit_mshrAddrHit) ? in.loadStoreUnit_mshrAddrHitMSHRID :
            Pipe::memQueueData_mshrID(load);
        const auto map = Pipe::memMapType(load);
        const bool cacheHit = in.loadStoreUnit_mshrReadHit ||
            (!(t.ldHadMSHR || t.ldAllocatedMSHR) && in.loadStoreUnit_dcReadHit);
        const bool needsRead = (t.isLoad || t.isZaamo) && map == MMT_MEMORY && !(t.isZaamo && t.amoCacheHit);
        const bool regValid = Pipe::regValid(load);
        t.ldRegValid = regValid && (needsRead ? forwarded || cacheHit :
            (t.isLoad || t.isZaamo || !hasAllocatedMSHR || in.loadStoreUnit_mshrReadHit));
        out.loadStoreUnit_executedLoadRegValid = t.ldRegValid;

        auto execState = loadExecState(in, t, load, hasAllocatedMSHR);
        if (t.isLoad || t.isZaamo) execState = accessFault(execState, map, t.ldMisaligned, t.isZaamo);
        const bool loadAccessSuccess = t.ldUpdate && regValid && map != MMT_ILLEGAL && !t.ldMisaligned &&
            (forwarded ? !in.loadStoreUnit_forwardMiss : cacheHit);
        t.updateIsReservedByLR = t.isLoad && Pipe::memQueueData_memOpInfo_isZalrsc(load) && loadAccessSuccess;
        const bool writeAMOCache = t.isZaamo && !t.amoCacheHit && loadAccessSuccess;
        if (writeAMOCache) execState = EXEC_STATE_NOT_FINISHED;

        auto& nextStage = out.port_nextStage_0;
        packNextStage(load, t.ldUpdate && !in.port_rst, t.ldRegValid, execState, nextStage);
        Next::set_isLoad(nextStage, t.isLoad);
        Next::set_isZaamo(nextStage, t.isZaamo);
        const auto op = Pipe::memQueueData_memOpInfo_opType(load);
        Next::set_isCSR(nextStage, op == MEM_MOP_TYPE_CSR);
        Next::set_isDiv(nextStage, op == MEM_MOP_TYPE_DIV);
        Next::set_isMul(nextStage, op == MEM_MOP_TYPE_MUL);
        Next::set_amoCacheHit(nextStage, t.amoCacheHit);
        Next::set_writeAMOCache(nextStage, writeAMOCache);
        Next::set_hasAllocatedMSHR(nextStage, hasAllocatedMSHR);
        Next::set_mshrID(nextStage, mshrID);
        Next::set_storeForwardMiss(nextStage, storeForwardMiss);
        Next::set_elp(nextStage, Pipe::memQueueData_elp(load));

        auto& ldRecordData = out.scheduler_memRecordData_0;
        ldRecordData = Pipe::memQueueData(load);
        Record::set_elp(ldRecordData, 0);  // RTL leaves this replay field undriven.
        Record::set_hasAllocatedMSHR(ldRecordData, hasAllocatedMSHR);
        Record::set_mshrID(ldRecordData, mshrID);
        Record::set_hasLoadedAMOCache(ldRecordData, writeAMOCache);
        // The AMO replays after its successful read; the read result remains valid.
        out.scheduler_memRecordEntry_0 = t.ldUpdate && (!t.ldRegValid || writeAMOCache);
        return storeForwardMiss;
    }

    // MemoryTagAccessStage.sv:514. Report store conflicts and clear the reservation on SC.
    LLMCPP_HELPER void finishStore(const In_1& in, const PipeBits& store, Tmp& t,
                                  bool storeForwardMiss, Out_1& out) {
        const bool finished = t.stUpdate && t.stRegValid;
        const bool violation = finished && t.isStore && in.loadStoreUnit_conflict;
        out.loadStoreUnit_memAccessOrderViolation = violation;
        out.loadStoreUnit_executedStoreRegValid = t.replaceStoreByLoad ? t.ldRegValid : t.stRegValid;
        const bool isZalrsc = Pipe::memQueueData_memOpInfo_isZalrsc(store);
        t.updateIsReservedBySC = finished && t.isStore && isZalrsc;

        auto execState = !finished ? EXEC_STATE_NOT_FINISHED :
            violation ? EXEC_STATE_REFETCH_NEXT : EXEC_STATE_SUCCESS;
        if (t.isStore) execState = accessFault(execState, Pipe::memMapType(store), IsMisalignedAddress(store), true);
        auto& nextStage = out.port_nextStage_1;
        packNextStage(store, t.stUpdate && !in.port_rst, t.stRegValid, execState, nextStage);
        Next::set_isStore(nextStage, t.isStore);
        Next::set_isScFail(nextStage, t.isScFail);
        Next::set_storeForwardMiss(nextStage, storeForwardMiss);
        // Store ELP is LP_NOT_EXPECTED (zero); other load-only fields stay zero.
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 7 outputs:
    //   loadStoreUnit_executedLoadAddr_0 loadStoreUnit_executedLoadMemAccessMode_0
    //   loadStoreUnit_executedLoadMemMapType loadStoreUnit_executedLoadPC loadStoreUnit_executedLoadQueuePtrByLoad
    //   loadStoreUnit_executedStoreQueuePtrByLoad scheduler_memRecordData_1
    const auto& load = q.pipeReg[LOAD_LANE];
    out.loadStoreUnit_executedLoadAddr_0 = Pipe::phyAddrOut(load);
    out.loadStoreUnit_executedLoadMemAccessMode_0 = Pipe::memQueueData_memOpInfo_memAccessMode(load);
    out.loadStoreUnit_executedLoadMemMapType = Pipe::memMapType(load);
    out.loadStoreUnit_executedLoadPC = Pipe::memQueueData_pc(load);
    out.loadStoreUnit_executedLoadQueuePtrByLoad = Pipe::memQueueData_loadQueuePtr(load);
    out.loadStoreUnit_executedStoreQueuePtrByLoad = Pipe::memQueueData_storeQueuePtr(load);

    auto& stRecordData = out.scheduler_memRecordData_1;
    stRecordData = Pipe::memQueueData(q.pipeReg[STORE_LANE]);
    Record::set_hasAllocatedMSHR(stRecordData, false);
    Record::set_mshrID(stRecordData, 0);
    Record::set_hasLoadedAMOCache(stRecordData, false);
    // The RTL does not assign serialized or ELP for the store replay record.
    Record::set_serialized(stRecordData, false);
    Record::set_elp(stRecordData, 0);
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
    const auto& load = q.pipeReg[LOAD_LANE];
    const auto& store = q.pipeReg[STORE_LANE];
    t.stall = Ctrl::stall(in.ctrl_backEnd);
    const bool advance = !t.stall && !Ctrl::clear(in.ctrl_backEnd);
    const auto active = advance ? q.valid : 0;
    t.ldUpdate = (active & (1u << LOAD_LANE)) &&
        !SelectiveFlushDetector(in, Pipe::memQueueData_activeListPtr(load));
    t.stUpdate = (active & (1u << STORE_LANE)) &&
        !SelectiveFlushDetector(in, Pipe::memQueueData_activeListPtr(store));
    t.stRegValid = Pipe::regValid(store);
    t.isStore = Pipe::memQueueData_memOpInfo_opType(store) == MEM_MOP_TYPE_STORE;
    t.isScFail = t.isStore && Pipe::memQueueData_memOpInfo_isZalrsc(store) &&
        (!q.prevIsReserved || Pipe::phyAddrOut(store) != q.prevReservedAddr);
    dispatchLoad(in, load, t, out);
    dispatchStore(q, t, out);
    out.scheduler_memRecordEntry_1 = t.stUpdate && !t.stRegValid;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 7 outputs:
    //   loadStoreUnit_executedLoadRegValid loadStoreUnit_executedStoreRegValid loadStoreUnit_memAccessOrderViolation
    //   port_nextStage_0 port_nextStage_1 scheduler_memRecordData_0 scheduler_memRecordEntry_0
    //   inputs that become readable at this phase (2):
    //     loadStoreUnit_conflict loadStoreUnit_storeLoadForwarded
    const bool storeForwardMiss = finishLoad(in, q.pipeReg[LOAD_LANE], t, out);
    finishStore(in, q.pipeReg[STORE_LANE], t, storeForwardMiss, out);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // MemoryTagAccessStage.sv:53, 93. Reset clears only pipe valids, not payloads.
    if (in.port_rst) {
        d.valid = 0;
        d.prevIsReserved = false;
        d.prevReservedAddr = 0;
        return;
    }
    if (!t.stall) {
        d.pipeReg.at(LOAD_LANE) = in.prev_nextStage_0;
        d.pipeReg.at(STORE_LANE) = in.prev_nextStage_1;
        d.valid = (Pipe::valid(in.prev_nextStage_0) << LOAD_LANE) |
                  (Pipe::valid(in.prev_nextStage_1) << STORE_LANE);
    }
    if (t.updateIsReservedByLR) {
        d.prevIsReserved = true;
        d.prevReservedAddr = Pipe::phyAddrOut(q.pipeReg[LOAD_LANE]);
    }
    if (t.updateIsReservedBySC) d.prevIsReserved = false;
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
