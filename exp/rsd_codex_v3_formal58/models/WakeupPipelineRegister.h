// WakeupPipelineRegister model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module WakeupPipelineRegister, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/WakeupPipelineRegister_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/WakeupPipelineRegister_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/WakeupPipelineRegister_io.h"
struct WakeupPipelineRegister {
  using In = WakeupPipelineRegister_In; using Out = WakeupPipelineRegister_Out; using Care = WakeupPipelineRegister_Care; using Out_S = WakeupPipelineRegister_Out_S;
  using In_0 = WakeupPipelineRegister_In_0; using Out_0 = WakeupPipelineRegister_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using Ptr = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM_BIT_WIDTH>;
      using Vector = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM>;
      using ActiveListPtr = rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH>;
      struct WakeupPipeReg {
          bool valid{};
          Ptr ptr{};
          Vector depVector{};
          ActiveListPtr activeListPtr{};
      };

      static constexpr unsigned intLatency = rsd_cfg::ISSUE_QUEUE_INT_LATENCY;
      static constexpr unsigned complexLatency = rsd_cfg::ISSUE_QUEUE_COMPLEX_LATENCY;
      static constexpr unsigned memLatency = rsd_cfg::ISSUE_QUEUE_MEM_LATENCY;
      static constexpr unsigned fpLatency = rsd_cfg::ISSUE_QUEUE_FP_LATENCY;
      llmcpp::DArr<WakeupPipeReg, rsd_cfg::INT_ISSUE_WIDTH * intLatency> intPipeReg;
      llmcpp::DArr<WakeupPipeReg, rsd_cfg::COMPLEX_ISSUE_WIDTH * complexLatency> complexPipeReg;
      llmcpp::DArr<WakeupPipeReg, rsd_cfg::MEM_ISSUE_WIDTH * memLatency> memPipeReg;
      llmcpp::DArr<WakeupPipeReg, rsd_cfg::FP_ISSUE_WIDTH * fpLatency> fpPipeReg;
      unsigned canBeFlushedRegCountInt{};
      unsigned canBeFlushedRegCountComplex{};
      unsigned canBeFlushedRegCountMem{};
      unsigned canBeFlushedRegCountFP{};
      ActiveListPtr flushRangeHeadPtr{};
      ActiveListPtr flushRangeTailPtr{};
      bool flushAllInsns{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // WakeupPipelineRegister.sv tracks issued instructions through fixed-latency lanes.
    // State emits the ready lanes, ph_0 applies integer backpressure, and ph_next advances recovery and issue state.

    // Scheduler/WakeupPipelineRegister.sv:112 Advance one lane, with stage zero at the exit.
    template<unsigned Latency, typename Pipe>
    LLMCPP_HELPER void advanceLane(const Pipe& pipe, Pipe& next, unsigned lane,
                                  bool clear, bool stall, const Q::WakeupPipeReg& selected) {
        const unsigned base = lane * Latency;
        auto clearStage = [&](unsigned stage) {
            next.update(base + stage, [](auto& reg) {
                reg.valid = false;
                reg.depVector = 0;
            });
        };
        if (clear) {
            for (unsigned stage = 0; stage < Latency; ++stage)
                clearStage(stage);
        } else if (!stall) {
            for (unsigned stage = 1; stage < Latency; ++stage)
                next.set(base + stage - 1, pipe[base + stage]);
            next.set(base + Latency - 1, selected);
        } else if constexpr (Latency > 1) {
            for (unsigned stage = 1; stage < Latency - 1; ++stage)
                next.set(base + stage - 1, pipe[base + stage]);
            clearStage(Latency - 2);
        }
    }

    // Scheduler/WakeupPipelineRegister.sv:202 Mask selection with the current issue-queue flush.
    LLMCPP_HELPER Q::WakeupPipeReg selectedOp(Q::Vector flush, bool valid, Q::Ptr ptr,
                                            Q::Vector vector, Q::ActiveListPtr activeListPtr) {
        const Q::Vector depVector = vector & ~flush;
        return {valid && !((flush >> ptr) & 1), ptr, depVector, activeListPtr};
    }

    // RenameLogic/ActiveListIndexTypes.sv:20 Test the saved circular flush interval.
    LLMCPP_HELPER bool flushed(const Q& q, unsigned count, Q::ActiveListPtr ptr) {
        const auto head = q.flushRangeHeadPtr;
        const auto tail = q.flushRangeTailPtr;
        const bool inRange = tail >= head ? ptr >= head && ptr < tail : ptr >= head || ptr < tail;
        return count != 0 && (q.flushAllInsns || inRange);
    }

    // Scheduler/WakeupPipelineRegister.sv:357 Age the recovery window as stages advance.
    LLMCPP_HELPER unsigned advanceFlushCount(unsigned count, unsigned latency, bool reset,
                                            bool recover, bool stall) {
        if (reset)
            return 0;
        if (recover)
            return latency;
        return count - (count != 0 && (!stall || count != latency));
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 25 outputs:
    //   port_releaseEntry_2 port_releaseEntry_3 port_releaseEntry_4 port_releaseEntry_5 port_releasePtr_0
    //   port_releasePtr_1 port_releasePtr_2 port_releasePtr_3 port_releasePtr_4 port_releasePtr_5 port_wakeupPtr_0
    //   port_wakeupPtr_1 port_wakeupPtr_2 port_wakeupPtr_3 port_wakeupPtr_4 port_wakeupPtr_5 port_wakeupVector_2
    //   port_wakeupVector_3 port_wakeupVector_4 port_wakeupVector_5 port_wakeup_2 port_wakeup_3 port_wakeup_4
    //   port_wakeup_5 recovery_wakeupPipelineRegFlushedOpExist
    const auto& int0 = q.intPipeReg[0];
    const auto& int1 = q.intPipeReg[Q::intLatency];
    out.port_releasePtr_0 = out.port_wakeupPtr_0 = int0.ptr;
    out.port_releasePtr_1 = out.port_wakeupPtr_1 = int1.ptr;

    auto emit = [&](const auto& reg, unsigned count, auto& release, auto& releasePtr,
                    auto& wakeup, auto& wakeupPtr, auto& wakeupVector) {
        release = reg.valid;
        releasePtr = wakeupPtr = reg.ptr;
        wakeup = reg.valid && !flushed(q, count, reg.activeListPtr);
        wakeupVector = reg.depVector;
    };
    emit(q.complexPipeReg[0], q.canBeFlushedRegCountComplex, out.port_releaseEntry_2,
         out.port_releasePtr_2, out.port_wakeup_2, out.port_wakeupPtr_2, out.port_wakeupVector_2);
    emit(q.memPipeReg[0], q.canBeFlushedRegCountMem, out.port_releaseEntry_3,
         out.port_releasePtr_3, out.port_wakeup_3, out.port_wakeupPtr_3, out.port_wakeupVector_3);
    emit(q.memPipeReg[Q::memLatency], q.canBeFlushedRegCountMem, out.port_releaseEntry_4,
         out.port_releasePtr_4, out.port_wakeup_4, out.port_wakeupPtr_4, out.port_wakeupVector_4);
    emit(q.fpPipeReg[0], q.canBeFlushedRegCountFP, out.port_releaseEntry_5,
         out.port_releasePtr_5, out.port_wakeup_5, out.port_wakeupPtr_5, out.port_wakeupVector_5);
    out.recovery_wakeupPipelineRegFlushedOpExist = q.canBeFlushedRegCountInt ||
        q.canBeFlushedRegCountComplex || q.canBeFlushedRegCountMem || q.canBeFlushedRegCountFP;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 6 outputs:
    //   port_releaseEntry_0 port_releaseEntry_1 port_wakeupVector_0 port_wakeupVector_1 port_wakeup_0 port_wakeup_1
    //   inputs that become readable at this phase (8):
    //     port_rst port_stall recovery_flushAllInsns recovery_flushIQ_Entry recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_recoveryFromRwStage recovery_toRecoveryPhase
    auto emitInt = [&](const auto& reg, auto& release, auto& wakeup, auto& wakeupVector) {
        release = reg.valid && !in.port_stall;
        wakeup = release && !flushed(q, q.canBeFlushedRegCountInt, reg.activeListPtr);
        wakeupVector = in.port_stall ? 0 : reg.depVector;
    };
    emitInt(q.intPipeReg[0], out.port_releaseEntry_0, out.port_wakeup_0, out.port_wakeupVector_0);
    emitInt(q.intPipeReg[Q::intLatency], out.port_releaseEntry_1, out.port_wakeup_1, out.port_wakeupVector_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool reset = in.port_rst;
    const bool recover = in.recovery_toRecoveryPhase && in.recovery_recoveryFromRwStage;
    const bool clear = reset || (in.recovery_toRecoveryPhase && !in.recovery_recoveryFromRwStage);
    const bool stall = in.port_stall;
    const auto flush = in.recovery_flushIQ_Entry;
    advanceLane<Q::intLatency>(q.intPipeReg, d.intPipeReg, 0, clear, stall,
        selectedOp(flush, in.port_selected_0, in.port_selectedPtr_0, in.port_selectedVector_0,
                   in.recovery_selectedActiveListPtr_0));
    advanceLane<Q::intLatency>(q.intPipeReg, d.intPipeReg, 1, clear, stall,
        selectedOp(flush, in.port_selected_1, in.port_selectedPtr_1, in.port_selectedVector_1,
                   in.recovery_selectedActiveListPtr_1));
    advanceLane<Q::complexLatency>(q.complexPipeReg, d.complexPipeReg, 0, clear, stall,
        selectedOp(flush, in.port_selected_2, in.port_selectedPtr_2, in.port_selectedVector_2,
                   in.recovery_selectedActiveListPtr_2));
    advanceLane<Q::memLatency>(q.memPipeReg, d.memPipeReg, 0, clear, stall,
        selectedOp(flush, in.port_selected_3, in.port_selectedPtr_3, in.port_selectedVector_3,
                   in.recovery_selectedActiveListPtr_3));
    advanceLane<Q::memLatency>(q.memPipeReg, d.memPipeReg, 1, clear, stall,
        selectedOp(flush, in.port_selected_4, in.port_selectedPtr_4, in.port_selectedVector_4,
                   in.recovery_selectedActiveListPtr_4));
    advanceLane<Q::fpLatency>(q.fpPipeReg, d.fpPipeReg, 0, clear, stall,
        selectedOp(flush, in.port_selected_5, in.port_selectedPtr_5, in.port_selectedVector_5,
                   in.recovery_selectedActiveListPtr_5));

    d.canBeFlushedRegCountInt = advanceFlushCount(q.canBeFlushedRegCountInt, Q::intLatency, reset, recover, stall);
    d.canBeFlushedRegCountComplex = advanceFlushCount(q.canBeFlushedRegCountComplex, Q::complexLatency, reset, recover, stall);
    d.canBeFlushedRegCountMem = advanceFlushCount(q.canBeFlushedRegCountMem, Q::memLatency, reset, recover, stall);
    d.canBeFlushedRegCountFP = advanceFlushCount(q.canBeFlushedRegCountFP, Q::fpLatency, reset, recover, stall);
    if (reset || recover) {
        d.flushRangeHeadPtr = reset ? 0 : in.recovery_flushRangeHeadPtr;
        d.flushRangeTailPtr = reset ? 0 : in.recovery_flushRangeTailPtr;
        d.flushAllInsns = !reset && in.recovery_flushAllInsns;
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
static_assert(std::is_same_v<WakeupPipelineRegister::In, WakeupPipelineRegister_In> && std::is_same_v<WakeupPipelineRegister::Out, WakeupPipelineRegister_Out> && WakeupPipelineRegister::kFrameV3, "WakeupPipelineRegister: the generated frame was changed");
