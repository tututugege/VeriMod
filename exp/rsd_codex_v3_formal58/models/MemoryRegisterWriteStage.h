// MemoryRegisterWriteStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module MemoryRegisterWriteStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/MemoryRegisterWriteStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/MemoryRegisterWriteStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/MemoryRegisterWriteStage_io.h"
struct MemoryRegisterWriteStage {
  using In = MemoryRegisterWriteStage_In; using Out = MemoryRegisterWriteStage_Out; using Care = MemoryRegisterWriteStage_Care; using Out_S = MemoryRegisterWriteStage_Out_S;
  using In_0 = MemoryRegisterWriteStage_In_0; using Out_0 = MemoryRegisterWriteStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      llmcpp::DArr<llmcpp::BV<MemoryRegisterWriteStage_io::prev_nextStage_t::W>,
                   rsd_cfg::MEM_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // MemoryRegisterWriteStage.sv. State exposes MSHR releases and register payloads.
    // Phase 0 computes writeback controls and active-list data. Next state latches the pipeline.
    using Prev = MemoryRegisterWriteStage_io::prev_nextStage_t;
    using PipeReg = llmcpp::BV<Prev::W>;
    using Ctrl = MemoryRegisterWriteStage_io::ctrl_backEnd_t;
    using ActiveListData = MemoryRegisterWriteStage_io::activeList_memWriteData_t;
    static constexpr unsigned EXEC_STATE_NOT_FINISHED = 0;

    // MemoryRegisterWriteStage.sv:70 MSHR release from the load lanes.
    LLMCPP_HELPER bool makeMSHRCanBeInvalid(const Q& q, unsigned mshrID) {
        bool release = false;
        for (unsigned i = 0; i < rsd_cfg::LOAD_ISSUE_WIDTH; ++i) {
            const auto& reg = q.pipeReg[i];
            const bool loadRelease = Prev::isLoad(reg) &&
                ((Prev::dataOut_valid(reg) && Prev::hasAllocatedMSHR(reg)) ||
                 Prev::storeForwardMiss(reg));
            release |= Prev::valid(reg) && Prev::mshrID(reg) == mshrID &&
                       (loadRelease || Prev::zaamoReleaseMSHR(reg));
        }
        return release;
    }

    // ActiveListIndexTypes.sv:20 SelectiveFlushDetector.
    LLMCPP_HELPER bool flush(const In_0& in, unsigned ptr) {
        if (!in.recovery_toRecoveryPhase) return false;
        if (in.recovery_flushAllInsns) return true;
        const auto head = in.recovery_flushRangeHeadPtr;
        const auto tail = in.recovery_flushRangeTailPtr;
        return tail >= head ? ptr >= head && ptr < tail : ptr >= head || ptr < tail;
    }

    // MemoryRegisterWriteStage.sv:101 Active-list payload and write enables.
    LLMCPP_HELPER void writeback(const PipeReg& reg, const In_0& in, bool canUpdate,
                               llmcpp::u128& alWriteData, uint8_t& memWrite, uint8_t& memDstRegWE) {
        const auto ptr = Prev::activeListPtr(reg);
        const bool update = canUpdate && Prev::valid(reg) && !flush(in, ptr);
        alWriteData = 0; // isBranch = FALSE and nextELP = LP_NOT_EXPECTED.
        ActiveListData::set_ptr(alWriteData, ptr);
        ActiveListData::set_loadQueuePtr(alWriteData, Prev::loadQueueRecoveryPtr(reg));
        ActiveListData::set_storeQueuePtr(alWriteData, Prev::storeQueueRecoveryPtr(reg));
        ActiveListData::set_isStore(alWriteData, Prev::isStore(reg));
        ActiveListData::set_elp(alWriteData, Prev::elp(reg));
        ActiveListData::set_state(alWriteData, update ? Prev::execState(reg) : EXEC_STATE_NOT_FINISHED);
        ActiveListData::set_pc(alWriteData, Prev::pc(reg));
        ActiveListData::set_dataAddr(alWriteData, Prev::addrOut(reg));
        memWrite = update && !Prev::isDiv(reg);
        memDstRegWE = update && Prev::opDst_writeReg(reg);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   loadStoreUnit_makeMSHRCanBeInvalidDirect_0 loadStoreUnit_makeMSHRCanBeInvalidDirect_1
    //   registerFile_memDstRegData_0 registerFile_memDstRegData_1 registerFile_memDstRegNum_0
    //   registerFile_memDstRegNum_1
    out.loadStoreUnit_makeMSHRCanBeInvalidDirect_0 = makeMSHRCanBeInvalid(q, 0);
    out.loadStoreUnit_makeMSHRCanBeInvalidDirect_1 = makeMSHRCanBeInvalid(q, 1);
    out.registerFile_memDstRegData_0 = Prev::dataOut(q.pipeReg[0]);
    out.registerFile_memDstRegData_1 = Prev::dataOut(q.pipeReg[1]);
    out.registerFile_memDstRegNum_0 = Prev::opDst_phyDstRegNum(q.pipeReg[0]);
    out.registerFile_memDstRegNum_1 = Prev::opDst_phyDstRegNum(q.pipeReg[1]);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 6 outputs:
    //   activeList_memWriteData_0 activeList_memWriteData_1 activeList_memWrite_0 activeList_memWrite_1
    //   registerFile_memDstRegWE_0 registerFile_memDstRegWE_1
    //   inputs that become readable at this phase (8):
    //     ctrl_backEnd ctrl_rst mulDivUnit_dummy prev_nextStage_1 recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
    t.stall = Ctrl::stall(in.ctrl_backEnd);
    const bool canUpdate = !t.stall && !Ctrl::clear(in.ctrl_backEnd);
    writeback(q.pipeReg[0], in, canUpdate, out.activeList_memWriteData_0,
              out.activeList_memWrite_0, out.registerFile_memDstRegWE_0);
    writeback(q.pipeReg[1], in, canUpdate, out.activeList_memWriteData_1,
              out.activeList_memWrite_1, out.registerFile_memDstRegWE_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.ctrl_rst) {
        // Synchronous reset clears validity and preserves the registered payloads.
        for (unsigned i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i) {
            d.pipeReg.update(i, [](auto& reg) { Prev::set_valid(reg, 0); });
        }
    } else if (!t.stall) {
        d.pipeReg.at(0) = in.prev_nextStage_0;
        d.pipeReg.at(1) = in.prev_nextStage_1;
    }
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<MemoryRegisterWriteStage::In, MemoryRegisterWriteStage_In> && std::is_same_v<MemoryRegisterWriteStage::Out, MemoryRegisterWriteStage_Out> && MemoryRegisterWriteStage::kFrameV3, "MemoryRegisterWriteStage: the generated frame was changed");
