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
      using Pipe = MemoryRegisterWriteStage_io::prev_nextStage_t;
      using PipeBits = std::decay_t<decltype(In::prev_nextStage_0)>;
      using LaneMask = rsd_cfg::uint_for_t<rsd_cfg::MEM_ISSUE_WIDTH>;
      llmcpp::DArr<PipeBits, rsd_cfg::MEM_ISSUE_WIDTH> pipeReg{};
      LaneMask valid{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // MemoryRegisterWriteStage.sv: state drives MSHR release and register-file payloads;
    // phase 0 gates writeback with pipeline control and recovery; next latches inputs.
    using Pipe = Q::Pipe;
    using PipeBits = Q::PipeBits;
    using Control = MemoryRegisterWriteStage_io::ctrl_backEnd_t;
    using ActiveListData = MemoryRegisterWriteStage_io::activeList_memWriteData_t;
    using MSHRMask = rsd_cfg::uint_for_t<rsd_cfg::MSHR_NUM>;
    static constexpr unsigned EXEC_STATE_NOT_FINISHED = 0;

    // MemoryRegisterWriteStage.sv:44. Capture payload even for invalid lanes.
    template <int Lane>
    LLMCPP_HELPER void latchLane(D& d, const PipeBits& nextStage) {
        d.pipeReg.at(Lane) = nextStage;
        d.valid |= (Pipe::valid(nextStage) ? 1ull : 0ull) << Lane;
    }

    // MemoryRegisterWriteStage.sv:73. Release is independent of stall, clear and flush.
    LLMCPP_HELPER MSHRMask makeMSHRCanBeInvalidDirect(const Q& q) {
        MSHRMask release = 0;
        for (auto pending = q.valid; pending; pending &= pending - 1) {
            const int lane = __builtin_ctzll(pending);
            if (lane >= rsd_cfg::LOAD_ISSUE_WIDTH) break;
            const auto& pipeReg = q.pipeReg[lane];
            const bool loadRelease = Pipe::isLoad(pipeReg) &&
                (Pipe::storeForwardMiss(pipeReg) ||
                 (Pipe::dataOut_valid(pipeReg) && Pipe::hasAllocatedMSHR(pipeReg)));
            const auto mshrID = Pipe::mshrID(pipeReg);
            if ((loadRelease || Pipe::zaamoReleaseMSHR(pipeReg)) && mshrID < rsd_cfg::MSHR_NUM) {
                release |= 1ull << mshrID;
            }
        }
        return release;
    }

    // MemoryRegisterWriteStage.sv:91; ActiveListIndexTypes.sv:20. The range excludes its tail.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned ptr) {
        if (!in.recovery_toRecoveryPhase) return false;
        if (in.recovery_flushAllInsns) return true;
        const auto head = in.recovery_flushRangeHeadPtr;
        const auto tail = in.recovery_flushRangeTailPtr;
        return head <= tail ? head <= ptr && ptr < tail : head <= ptr || ptr < tail;
    }

    // MemoryRegisterWriteStage.sv:104. Payload is driven even when no active-list write occurs.
    LLMCPP_HELPER void writeActiveList(const PipeBits& pipeReg, unsigned ptr, bool update,
                                      decltype(Out_0::activeList_memWriteData_0)& alWriteData,
                                      uint8_t& memWrite) {
        alWriteData = 0;  // isBranch = FALSE, nextELP = LP_NOT_EXPECTED
        ActiveListData::set_ptr(alWriteData, ptr);
        ActiveListData::set_loadQueuePtr(alWriteData, Pipe::loadQueueRecoveryPtr(pipeReg));
        ActiveListData::set_storeQueuePtr(alWriteData, Pipe::storeQueueRecoveryPtr(pipeReg));
        ActiveListData::set_isStore(alWriteData, Pipe::isStore(pipeReg));
        ActiveListData::set_elp(alWriteData, Pipe::elp(pipeReg));
        ActiveListData::set_state(alWriteData, update ? Pipe::execState(pipeReg) : EXEC_STATE_NOT_FINISHED);
        ActiveListData::set_pc(alWriteData, Pipe::pc(pipeReg));
        ActiveListData::set_dataAddr(alWriteData, Pipe::addrOut(pipeReg));
        memWrite = update && !Pipe::isDiv(pipeReg);
    }

    // MemoryRegisterWriteStage.sv:133. Destination and data are not gated by write enable.
    LLMCPP_HELPER void registerFilePayload(const PipeBits& pipeReg,
                                           decltype(Out_S::registerFile_memDstRegNum_0)& memDstRegNum,
                                           decltype(Out_S::registerFile_memDstRegData_0)& memDstRegData) {
        memDstRegNum = Pipe::opDst_phyDstRegNum(pipeReg);
        memDstRegData = Pipe::dataOut(pipeReg);
    }

    template <int Lane>
    LLMCPP_HELPER void writebackLane(const In_0& in, const Q& q, bool blocked,
                                     decltype(Out_0::activeList_memWriteData_0)& alWriteData,
                                     uint8_t& memWrite, uint8_t& memDstRegWE) {
        const auto& pipeReg = q.pipeReg[Lane];
        const auto ptr = Pipe::activeListPtr(pipeReg);
        const bool valid = q.valid & (1ull << Lane);
        const bool update = !blocked && valid && !SelectiveFlushDetector(in, ptr);
        writeActiveList(pipeReg, ptr, update, alWriteData, memWrite);
        memDstRegWE = update && Pipe::opDst_writeReg(pipeReg);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   loadStoreUnit_makeMSHRCanBeInvalidDirect_0 loadStoreUnit_makeMSHRCanBeInvalidDirect_1
    //   registerFile_memDstRegData_0 registerFile_memDstRegData_1 registerFile_memDstRegNum_0
    //   registerFile_memDstRegNum_1
    const auto release = makeMSHRCanBeInvalidDirect(q);
    out.loadStoreUnit_makeMSHRCanBeInvalidDirect_0 = release & 1;
    out.loadStoreUnit_makeMSHRCanBeInvalidDirect_1 = (release >> 1) & 1;
    registerFilePayload(q.pipeReg[0], out.registerFile_memDstRegNum_0, out.registerFile_memDstRegData_0);
    registerFilePayload(q.pipeReg[1], out.registerFile_memDstRegNum_1, out.registerFile_memDstRegData_1);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 6 outputs:
    //   activeList_memWriteData_0 activeList_memWriteData_1 activeList_memWrite_0 activeList_memWrite_1
    //   registerFile_memDstRegWE_0 registerFile_memDstRegWE_1
    //   inputs that become readable at this phase (8):
    //     ctrl_backEnd ctrl_rst mulDivUnit_dummy prev_nextStage_1 recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
    t.stall = Control::stall(in.ctrl_backEnd);
    const bool blocked = t.stall || Control::clear(in.ctrl_backEnd);
    writebackLane<0>(in, q, blocked, out.activeList_memWriteData_0,
                     out.activeList_memWrite_0, out.registerFile_memDstRegWE_0);
    writebackLane<1>(in, q, blocked, out.activeList_memWriteData_1,
                     out.activeList_memWrite_1, out.registerFile_memDstRegWE_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.ctrl_rst) {
        // Reset invalidates the lanes without changing the visible payloads.
        d.valid = 0;
    } else if (!t.stall) {
        d.valid = 0;
        latchLane<0>(d, in.prev_nextStage_0);
        latchLane<1>(d, in.prev_nextStage_1);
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
