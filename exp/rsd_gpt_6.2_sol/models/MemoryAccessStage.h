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
      using Pipe = MemoryAccessStage_io::prev_nextStage_t;
      using PipeBits = llmcpp::BV<Pipe::W>;
      llmcpp::DArr<PipeBits, rsd_cfg::MEM_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall{};
      bool isLoad{};
      bool isZaamo{};
      bool isIO{};
      bool readMemory{};
      uint64_t stDataOut{};
      uint32_t ldData{};
      bool zaamoReleaseMSHR{};
      bool nextLoadValid{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // MemoryAccessStage.sv: state decodes the lanes and drives addresses and store bypass.
    // Phase 0 applies pipeline control and selects early load data; phase 1 accepts the I/O reply.
    using Pipe = Q::Pipe;
    using PipeBits = Q::PipeBits;
    using Writeback = MemoryAccessStage_io::port_nextStage_t;
    using PReg = MemoryAccessStage_io::bypass_memDstRegDataOut_t;
    using Control = MemoryAccessStage_io::ctrl_backEnd_t;
    static constexpr unsigned MMT_IO = 1;
    static constexpr unsigned EXEC_STATE_SUCCESS = 1;

    // MemoryAccessStage.sv:87; ActiveListIndexTypes.sv:20. The circular flush range excludes its tail.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, const PipeBits& pipeReg) {
        if (!in.recovery_toRecoveryPhase) return false;
        if (in.recovery_flushAllInsns) return true;
        const auto head = in.recovery_flushRangeHeadPtr;
        const auto tail = in.recovery_flushRangeTailPtr;
        const auto ptr = Pipe::activeListPtr(pipeReg);
        return head <= tail ? head <= ptr && ptr < tail : head <= ptr || ptr < tail;
    }

    // MemoryAccessStage.sv:113. Cache addresses follow the operation even when writes are suppressed.
    LLMCPP_HELPER void decodeLoad(const PipeBits& pipeReg, Tmp& t, Out_S& out) {
        t.isLoad = Pipe::isLoad(pipeReg);
        t.isZaamo = Pipe::isZaamo(pipeReg);
        t.isIO = Pipe::memMapType(pipeReg) == MMT_IO;
        t.readMemory = t.isLoad || (t.isZaamo && !Pipe::amoCacheHit(pipeReg));
        out.ioUnit_ioReadAddrIn = Pipe::phyAddrOut(pipeReg);
        out.amoCache_writeAddr = t.readMemory && t.isZaamo ? out.ioUnit_ioReadAddrIn : 0;
    }

    // MemoryAccessStage.sv:118. The I/O read is not gated by stall or reset; cache updates are gated by stall.
    LLMCPP_HELPER void accessLoad(const In_0& in, const PipeBits& pipeReg, Tmp& t, Out_0& out) {
        const bool valid = Pipe::valid(pipeReg) && !Control::clear(in.ctrl_backEnd) &&
                           !SelectiveFlushDetector(in, pipeReg);
        const bool update = valid && !t.stall;
        t.nextLoadValid = update && !in.port_rst;
        t.zaamoReleaseMSHR = update && t.isZaamo && Pipe::writeAMOCache(pipeReg);
        out.ioUnit_ioRE = valid && t.isLoad && t.isIO && Pipe::execState(pipeReg) == EXEC_STATE_SUCCESS;
        out.amoCache_writeEnable = t.readMemory && t.zaamoReleaseMSHR;
        out.amoCache_invalidate = !t.readMemory && t.isZaamo && update && Pipe::regValid(pipeReg);

        if (t.readMemory) {
            // I/O data is not available until phase 1.
            if (!t.isIO) t.ldData = in.loadStoreUnit_executedLoadData;
        } else if (t.isZaamo) {
            t.ldData = MemoryAccessStage_io::amoCache_readDataOut_t::data(in.amoCache_readDataOut);
        } else {
            t.ldData = Pipe::isCSR(pipeReg) ? Pipe::csrDataOut(pipeReg) : Pipe::addrOut(pipeReg);
        }
    }

    // MemoryAccessStage.sv:158. Only store-conditionals send a register result on the store lane.
    LLMCPP_HELPER uint64_t storeDataOut(const PipeBits& pipeReg) {
        if (!Pipe::isStore(pipeReg) || !Pipe::isZalrsc(pipeReg)) return 0;
        uint64_t dataOut = 0;
        PReg::set_data(dataOut, Pipe::isScFail(pipeReg) ? rsd_cfg::SC_CODE_FAIL : rsd_cfg::SC_CODE_SUCCESS);
        PReg::set_valid(dataOut, Pipe::regValid(pipeReg));
        return dataOut;
    }

    // MemoryAccessStage.sv:184. Forward the lane metadata with its selected result.
    LLMCPP_HELPER void makeNextStage(llmcpp::BV<Writeback::W>& nextStage, const PipeBits& pipeReg,
                                    uint64_t dataOut, bool valid, bool zaamoReleaseMSHR) {
        nextStage = {};
        if (!valid) return;  // The entire writeback payload is don't-care for a bubble.
        Writeback::set_valid(nextStage, valid);
        Writeback::set_dataOut(nextStage, dataOut);
        Writeback::set_opDst(nextStage, Pipe::opDst(pipeReg));
        Writeback::set_activeListPtr(nextStage, Pipe::activeListPtr(pipeReg));
        Writeback::set_loadQueueRecoveryPtr(nextStage, Pipe::loadQueueRecoveryPtr(pipeReg));
        Writeback::set_storeQueueRecoveryPtr(nextStage, Pipe::storeQueueRecoveryPtr(pipeReg));
        Writeback::set_execState(nextStage, Pipe::execState(pipeReg));
        Writeback::set_pc(nextStage, Pipe::pc(pipeReg));
        Writeback::set_addrOut(nextStage, Pipe::addrOut(pipeReg));
        Writeback::set_isStore(nextStage, Pipe::isStore(pipeReg));
        Writeback::set_isLoad(nextStage, Pipe::isLoad(pipeReg));
        Writeback::set_isDiv(nextStage, Pipe::isDiv(pipeReg));
        Writeback::set_hasAllocatedMSHR(nextStage, Pipe::hasAllocatedMSHR(pipeReg));
        Writeback::set_mshrID(nextStage, Pipe::mshrID(pipeReg));
        Writeback::set_storeForwardMiss(nextStage, Pipe::storeForwardMiss(pipeReg));
        Writeback::set_zaamoReleaseMSHR(nextStage, zaamoReleaseMSHR);
        Writeback::set_elp(nextStage, Pipe::elp(pipeReg));
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 3 outputs:
    //   amoCache_writeAddr bypass_memDstRegDataOut_1 ioUnit_ioReadAddrIn
    decodeLoad(q.pipeReg[0], t, out);
    t.stDataOut = storeDataOut(q.pipeReg[rsd_cfg::STORE_ISSUE_LANE_BEGIN]);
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
    t.stall = Control::stall(in.ctrl_backEnd);
    accessLoad(in, q.pipeReg[0], t, out);

    const auto& store = q.pipeReg[rsd_cfg::STORE_ISSUE_LANE_BEGIN];
    const bool update = Pipe::valid(store) && !t.stall && !Control::clear(in.ctrl_backEnd) &&
                        !SelectiveFlushDetector(in, store);
    makeNextStage(out.port_nextStage_1, store, t.stDataOut, update && !in.port_rst,
                  update && Pipe::isZaamo(store) && Pipe::writeAMOCache(store));
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 3 outputs:
    //   amoCache_writeData bypass_memDstRegDataOut_0 port_nextStage_0
    //   inputs that become readable at this phase (3):
    //     ioUnit_ioReadDataOut prev_nextStage_0 prev_nextStage_1
    const auto& load = q.pipeReg[0];
    const uint32_t ldData = t.readMemory && t.isIO ? in.ioUnit_ioReadDataOut : t.ldData;
    // The RTL writes just the scalar data to the packed cache port, zero-extending its valid bit.
    out.amoCache_writeData = t.readMemory && t.isZaamo ? ldData : 0;
    out.bypass_memDstRegDataOut_0 = 0;
    PReg::set_data(out.bypass_memDstRegDataOut_0, ldData);
    PReg::set_valid(out.bypass_memDstRegDataOut_0, Pipe::regValid(load) && !Pipe::isDiv(load));
    makeNextStage(out.port_nextStage_0, load, out.bypass_memDstRegDataOut_0,
                  t.nextLoadValid, t.zaamoReleaseMSHR);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // MemoryAccessStage.sv:46. Reset clears validity only; stall holds both lanes.
    if (in.port_rst) {
        for (int lane = 0; lane < rsd_cfg::MEM_ISSUE_WIDTH; ++lane) {
            if (Pipe::valid(q.pipeReg[lane])) Pipe::set_valid(d.pipeReg.at(lane), false);
        }
    } else if (!t.stall) {
        d.pipeReg.at(0) = in.prev_nextStage_0;
        d.pipeReg.at(rsd_cfg::STORE_ISSUE_LANE_BEGIN) = in.prev_nextStage_1;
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
