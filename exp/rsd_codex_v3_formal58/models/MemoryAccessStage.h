// MemoryAccessStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module MemoryAccessStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/MemoryAccessStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/MemoryAccessStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/MemoryAccessStage_io.h"
struct MemoryAccessStage {
  using In = MemoryAccessStage_In; using Out = MemoryAccessStage_Out; using Care = MemoryAccessStage_Care; using Out_S = MemoryAccessStage_Out_S;
  using In_0 = MemoryAccessStage_In_0; using Out_0 = MemoryAccessStage_Out_0;
  using In_1 = MemoryAccessStage_In_1; using Out_1 = MemoryAccessStage_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      llmcpp::DArr<llmcpp::BV<MemoryAccessStage_io::prev_nextStage_t::W>,
                   rsd_cfg::MEM_ISSUE_WIDTH> pipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint64_t stDataOut{};
      uint32_t ldDataOut{};
      bool readLoadData{};
      bool readIO{};
      bool writeAMO{};
      bool updateLoad{};
      bool stall{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // MemoryAccessStage.sv. State exposes addresses and store bypass data.
    // Phase 0 resolves recovery and requests. Phase 1 consumes the I/O response.
    using Prev = MemoryAccessStage_io::prev_nextStage_t;
    using Next = MemoryAccessStage_io::port_nextStage_t;
    using Data = MemoryAccessStage_io::bypass_memDstRegDataOut_t;
    using Ctrl = MemoryAccessStage_io::ctrl_backEnd_t;
    using PipeReg = llmcpp::BV<Prev::W>;
    static constexpr unsigned loadLane = 0;
    static constexpr unsigned storeLane = rsd_cfg::STORE_ISSUE_LANE_BEGIN;
    static constexpr unsigned MMT_IO = 1;
    static constexpr unsigned EXEC_STATE_SUCCESS = 1;

    // ActiveListIndexTypes.sv:20 SelectiveFlushDetector
    LLMCPP_HELPER bool flush(const In_0& in, const PipeReg& reg) {
        if (!in.recovery_toRecoveryPhase) return false;
        if (in.recovery_flushAllInsns) return true;
        const auto head = in.recovery_flushRangeHeadPtr;
        const auto tail = in.recovery_flushRangeTailPtr;
        const auto ptr = Prev::activeListPtr(reg);
        return tail >= head ? ptr >= head && ptr < tail
                            : (ptr >= head && ptr > tail) || (ptr < head && ptr < tail);
    }

    // MemoryAccessStage.sv:108 Load and AMO cache write data selection
    LLMCPP_HELPER bool readsLoadData(const PipeReg& reg) {
        return Prev::isLoad(reg) || (Prev::isZaamo(reg) && !Prev::amoCacheHit(reg));
    }

    // MemoryAccessStage.sv:141 Store-conditional result
    LLMCPP_HELPER uint64_t storeData(const PipeReg& reg) {
        uint64_t data = 0;
        if (Prev::isStore(reg) && Prev::isZalrsc(reg)) {
            Data::set_data(data, Prev::isScFail(reg) ? rsd_cfg::SC_CODE_FAIL : rsd_cfg::SC_CODE_SUCCESS);
            Data::set_valid(data, Prev::regValid(reg));
        }
        return data;
    }

    // MemoryAccessStage.sv:170 Writeback pipeline payload
    LLMCPP_HELPER llmcpp::BV<Next::W> nextStage(const PipeReg& reg, uint64_t data,
                                               bool update, bool rst) {
        llmcpp::BV<Next::W> next{};
        Next::set_dataOut(next, data);
        Next::set_opDst(next, Prev::opDst(reg));
        Next::set_activeListPtr(next, Prev::activeListPtr(reg));
        Next::set_loadQueueRecoveryPtr(next, Prev::loadQueueRecoveryPtr(reg));
        Next::set_storeQueueRecoveryPtr(next, Prev::storeQueueRecoveryPtr(reg));
        Next::set_execState(next, Prev::execState(reg));
        Next::set_pc(next, Prev::pc(reg));
        Next::set_addrOut(next, Prev::addrOut(reg));
        Next::set_isStore(next, Prev::isStore(reg));
        Next::set_isLoad(next, Prev::isLoad(reg));
        Next::set_isDiv(next, Prev::isDiv(reg));
        Next::set_hasAllocatedMSHR(next, Prev::hasAllocatedMSHR(reg));
        Next::set_mshrID(next, Prev::mshrID(reg));
        Next::set_storeForwardMiss(next, Prev::storeForwardMiss(reg));
        Next::set_zaamoReleaseMSHR(next, update && Prev::isZaamo(reg) && Prev::writeAMOCache(reg));
        Next::set_elp(next, Prev::elp(reg));
        Next::set_valid(next, update && !rst);
        return next;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 3 outputs:
    //   amoCache_writeAddr bypass_memDstRegDataOut_1 ioUnit_ioReadAddrIn
    const auto& load = q.pipeReg[loadLane];
    t.readLoadData = readsLoadData(load);
    t.writeAMO = t.readLoadData && Prev::isZaamo(load);
    out.ioUnit_ioReadAddrIn = Prev::phyAddrOut(load);
    out.amoCache_writeAddr = t.writeAMO ? out.ioUnit_ioReadAddrIn : 0;
    t.stDataOut = storeData(q.pipeReg[storeLane]);
    out.bypass_memDstRegDataOut_1 = t.stDataOut;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   amoCache_invalidate amoCache_writeEnable ioUnit_ioRE port_nextStage_1
    //   inputs that become readable at this phase (10):
    //     amoCache_readDataOut ctrl_backEnd loadStoreUnit_executedLoadData loadStoreUnit_executedLoadVectorData
    //     mulDivUnit_mulDataOut port_rst recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
    const auto& load = q.pipeReg[loadLane];
    const auto& store = q.pipeReg[storeLane];
    t.stall = Ctrl::stall(in.ctrl_backEnd);
    const bool clear = Ctrl::clear(in.ctrl_backEnd);
    const bool loadActive = Prev::valid(load) && !clear && !flush(in, load);
    t.updateLoad = loadActive && !t.stall;
    const bool updateStore = Prev::valid(store) && !t.stall && !clear && !flush(in, store);
    const bool mappedIO = Prev::memMapType(load) == MMT_IO;
    t.readIO = t.readLoadData && mappedIO;
    out.ioUnit_ioRE = loadActive && Prev::isLoad(load) && mappedIO &&
                      Prev::execState(load) == EXEC_STATE_SUCCESS;

    const bool useAMOCache = !t.readLoadData && Prev::isZaamo(load);
    out.amoCache_writeEnable = t.writeAMO && t.updateLoad && Prev::writeAMOCache(load);
    out.amoCache_invalidate = useAMOCache && t.updateLoad && Prev::regValid(load);
    if (t.readLoadData) {
        t.ldDataOut = in.loadStoreUnit_executedLoadData;
    } else if (useAMOCache) {
        t.ldDataOut = Data::data(in.amoCache_readDataOut);
    } else {
        t.ldDataOut = Prev::isCSR(load) ? Prev::csrDataOut(load) : Prev::addrOut(load);
    }

    out.port_nextStage_1 = nextStage(store, t.stDataOut, updateStore, in.port_rst);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 3 outputs:
    //   amoCache_writeData bypass_memDstRegDataOut_0 port_nextStage_0
    //   inputs that become readable at this phase (3):
    //     ioUnit_ioReadDataOut prev_nextStage_0 prev_nextStage_1
    const auto& load = q.pipeReg[loadLane];
    const uint32_t data = t.readIO ? in.ioUnit_ioReadDataOut : t.ldDataOut;
    out.amoCache_writeData = t.writeAMO ? data : 0;
    uint64_t bypassData = data;
    Data::set_valid(bypassData, Prev::regValid(load) && !Prev::isDiv(load));
    out.bypass_memDstRegDataOut_0 = bypassData;
    out.port_nextStage_0 = nextStage(load, bypassData, t.updateLoad, in.port_rst);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
        // Synchronous reset clears the valid bits and retains the payloads.
        for (unsigned lane = 0; lane < rsd_cfg::MEM_ISSUE_WIDTH; ++lane) {
            if (Prev::valid(q.pipeReg[lane])) {
                d.pipeReg.update(lane, [](auto& reg) { Prev::set_valid(reg, 0); });
            }
        }
    } else if (!t.stall) {
        d.pipeReg.at(loadLane) = in.prev_nextStage_0;
        d.pipeReg.at(storeLane) = in.prev_nextStage_1;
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
static_assert(std::is_same_v<MemoryAccessStage::In, MemoryAccessStage_In> && std::is_same_v<MemoryAccessStage::Out, MemoryAccessStage_Out> && MemoryAccessStage::kFrameV3, "MemoryAccessStage: the generated frame was changed");
