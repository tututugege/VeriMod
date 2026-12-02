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
      // WakeupPipelineRegister.sv:36 WakeupPipeReg and the four issue pipelines.
      struct WakeupPipeReg {
        uint16_t depVector{};
        uint8_t ptr{};
        uint8_t activeListPtr{};
        bool valid{};
      };
      llmcpp::DArr<WakeupPipeReg, rsd_cfg::INT_ISSUE_WIDTH * rsd_cfg::ISSUE_QUEUE_INT_LATENCY> intPipeReg{};
      llmcpp::DArr<WakeupPipeReg, rsd_cfg::COMPLEX_ISSUE_WIDTH * rsd_cfg::ISSUE_QUEUE_COMPLEX_LATENCY> complexPipeReg{};
      llmcpp::DArr<WakeupPipeReg, rsd_cfg::MEM_ISSUE_WIDTH * rsd_cfg::ISSUE_QUEUE_MEM_LATENCY> memPipeReg{};
      llmcpp::DArr<WakeupPipeReg, rsd_cfg::FP_ISSUE_WIDTH * rsd_cfg::ISSUE_QUEUE_FP_LATENCY> fpPipeReg{};

      // Registered selective-flush window. Counts include the latency value itself.
      rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_INT_LATENCY> canBeFlushedRegCountInt{};
      rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_COMPLEX_LATENCY> canBeFlushedRegCountComplex{};
      rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_MEM_LATENCY> canBeFlushedRegCountMem{};
      rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_FP_LATENCY> canBeFlushedRegCountFP{};
      uint8_t flushRangeHeadPtr{}, flushRangeTailPtr{};
      bool flushAllInsns{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Scheduler/WakeupPipelineRegister.sv: ph_state exposes registered wakeup
    // and release data; ph_0 applies scheduler stall to the integer lanes;
    // ph_next registers selections, shifts/bubbles the pipes, and tracks recovery.

    // RenameLogic/ActiveListIndexTypes.sv:20 SelectiveFlushDetector.
    LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                               uint8_t tailPtr, bool flushAll,
                                               uint8_t opPtr) {
      if (!detectRange) return false;
      if (flushAll) return true;
      if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
      return opPtr >= headPtr || opPtr < tailPtr;
    }

    // WakeupPipelineRegister.sv:117 pipeline reset, normal shift, and stall bubble.
    template <int LANES, int LATENCY>
    LLMCPP_HELPER void UpdateWakeupPipeline(
        const llmcpp::DArr<Q::WakeupPipeReg, LANES * LATENCY>& pipeReg,
        llmcpp::DArr<Q::WakeupPipeReg, LANES * LATENCY>& nextPipeRegState,
        const Q::WakeupPipeReg* selected, unsigned firstLane,
        bool clear, bool stall) {
      if (clear) {
        // Reset and commit recovery deliberately retain ptr and activeListPtr.
        for (unsigned i = 0; i < LANES; i++) {
          for (unsigned j = 0; j < LATENCY; j++) {
            auto& e = nextPipeRegState.at(i * LATENCY + j);
            e.valid = false;
            e.depVector = 0;
          }
        }
      }
      else if (!stall) {
        for (unsigned i = 0; i < LANES; i++) {
          for (unsigned j = 1; j < LATENCY; j++)
            nextPipeRegState.at(i * LATENCY + j - 1) = pipeReg[i * LATENCY + j];
          nextPipeRegState.at(i * LATENCY + LATENCY - 1) = selected[firstLane + i];
        }
      }
      else if constexpr (LATENCY > 1) {
        for (unsigned i = 0; i < LANES; i++) {
          for (unsigned j = 1; j < LATENCY - 1; j++)
            nextPipeRegState.at(i * LATENCY + j - 1) = pipeReg[i * LATENCY + j];
          auto& bubble = nextPipeRegState.at(i * LATENCY + LATENCY - 2);
          bubble.valid = false;
          bubble.depVector = 0;
        }
      }
      // A stalled one-stage integer pipe is completely held.
    }

    // WakeupPipelineRegister.sv:223 form a selected op and suppress flushed IQ entries.
    LLMCPP_HELPER Q::WakeupPipeReg NextWakeupPipeReg(
        bool selected, uint8_t selectedPtr, uint16_t selectedVector,
        uint8_t selectedActiveListPtr, uint16_t flushIQ_Entry) {
      Q::WakeupPipeReg next{};
      next.valid = selected && ((flushIQ_Entry & (uint16_t{1} << selectedPtr)) == 0);
      next.ptr = selectedPtr;
      next.depVector = selectedVector & ~flushIQ_Entry;
      next.activeListPtr = selectedActiveListPtr;
      return next;
    }

    // WakeupPipelineRegister.sv:359 age a registered flush window through the pipe.
    LLMCPP_HELPER uint8_t NextCanBeFlushedRegCount(uint8_t count, int latency,
                                                    bool stall) {
      if (count > 0 && (count != latency || !stall)) return count - 1;
      return count;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 25 outputs:
    //   port_releaseEntry_2 port_releaseEntry_3 port_releaseEntry_4 port_releaseEntry_5 port_releasePtr_0
    //   port_releasePtr_1 port_releasePtr_2 port_releasePtr_3 port_releasePtr_4 port_releasePtr_5 port_wakeupPtr_0
    //   port_wakeupPtr_1 port_wakeupPtr_2 port_wakeupPtr_3 port_wakeupPtr_4 port_wakeupPtr_5 port_wakeupVector_2
    //   port_wakeupVector_3 port_wakeupVector_4 port_wakeupVector_5 port_wakeup_2 port_wakeup_3 port_wakeup_4
    //   port_wakeup_5 recovery_wakeupPipelineRegFlushedOpExist
    const auto& complex = q.complexPipeReg[0];
    const auto& mem0 = q.memPipeReg[0];
    const auto& mem1 = q.memPipeReg[rsd_cfg::ISSUE_QUEUE_MEM_LATENCY];
    const auto& fp = q.fpPipeReg[0];

    // WakeupPipelineRegister.sv:332 release pointers and non-stalling lane valids.
    out.port_releasePtr_0 = q.intPipeReg[0].ptr;
    out.port_releasePtr_1 = q.intPipeReg[rsd_cfg::ISSUE_QUEUE_INT_LATENCY].ptr;
    out.port_releasePtr_2 = complex.ptr;
    out.port_releasePtr_3 = mem0.ptr;
    out.port_releasePtr_4 = mem1.ptr;
    out.port_releasePtr_5 = fp.ptr;
    out.port_releaseEntry_2 = complex.valid;
    out.port_releaseEntry_3 = mem0.valid;
    out.port_releaseEntry_4 = mem1.valid;
    out.port_releaseEntry_5 = fp.valid;

    // WakeupPipelineRegister.sv:268 wakeup payload and registered selective flush.
    out.port_wakeupPtr_0 = q.intPipeReg[0].ptr;
    out.port_wakeupPtr_1 = q.intPipeReg[rsd_cfg::ISSUE_QUEUE_INT_LATENCY].ptr;
    out.port_wakeupPtr_2 = complex.ptr;
    out.port_wakeupPtr_3 = mem0.ptr;
    out.port_wakeupPtr_4 = mem1.ptr;
    out.port_wakeupPtr_5 = fp.ptr;
    out.port_wakeupVector_2 = complex.depVector;
    out.port_wakeupVector_3 = mem0.depVector;
    out.port_wakeupVector_4 = mem1.depVector;
    out.port_wakeupVector_5 = fp.depVector;
    out.port_wakeup_2 = complex.valid && !SelectiveFlushDetector(
        q.canBeFlushedRegCountComplex != 0, q.flushRangeHeadPtr,
        q.flushRangeTailPtr, q.flushAllInsns, complex.activeListPtr);
    out.port_wakeup_3 = mem0.valid && !SelectiveFlushDetector(
        q.canBeFlushedRegCountMem != 0, q.flushRangeHeadPtr,
        q.flushRangeTailPtr, q.flushAllInsns, mem0.activeListPtr);
    out.port_wakeup_4 = mem1.valid && !SelectiveFlushDetector(
        q.canBeFlushedRegCountMem != 0, q.flushRangeHeadPtr,
        q.flushRangeTailPtr, q.flushAllInsns, mem1.activeListPtr);
    out.port_wakeup_5 = fp.valid && !SelectiveFlushDetector(
        q.canBeFlushedRegCountFP != 0, q.flushRangeHeadPtr,
        q.flushRangeTailPtr, q.flushAllInsns, fp.activeListPtr);

    // WakeupPipelineRegister.sv:426 report any active registered flush window.
    out.recovery_wakeupPipelineRegFlushedOpExist =
        q.canBeFlushedRegCountInt != 0 || q.canBeFlushedRegCountComplex != 0 ||
        q.canBeFlushedRegCountMem != 0 || q.canBeFlushedRegCountFP != 0;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 6 outputs:
    //   port_releaseEntry_0 port_releaseEntry_1 port_wakeupVector_0 port_wakeupVector_1 port_wakeup_0 port_wakeup_1
    //   inputs that become readable at this phase (8):
    //     port_rst port_stall recovery_flushAllInsns recovery_flushIQ_Entry recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_recoveryFromRwStage recovery_toRecoveryPhase
    const auto& int0 = q.intPipeReg[0];
    const auto& int1 = q.intPipeReg[rsd_cfg::ISSUE_QUEUE_INT_LATENCY];
    const bool flush0 = SelectiveFlushDetector(
        q.canBeFlushedRegCountInt != 0, q.flushRangeHeadPtr,
        q.flushRangeTailPtr, q.flushAllInsns, int0.activeListPtr);
    const bool flush1 = SelectiveFlushDetector(
        q.canBeFlushedRegCountInt != 0, q.flushRangeHeadPtr,
        q.flushRangeTailPtr, q.flushAllInsns, int1.activeListPtr);

    // WakeupPipelineRegister.sv:268 and 332: only integer outputs are stall-gated.
    out.port_releaseEntry_0 = int0.valid && !in.port_stall;
    out.port_releaseEntry_1 = int1.valid && !in.port_stall;
    out.port_wakeup_0 = int0.valid && !flush0 && !in.port_stall;
    out.port_wakeup_1 = int1.valid && !flush1 && !in.port_stall;
    out.port_wakeupVector_0 = !in.port_stall ? int0.depVector : 0;
    out.port_wakeupVector_1 = !in.port_stall ? int1.depVector : 0;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const uint8_t selected[rsd_cfg::WAKEUP_WIDTH] = {
        in.port_selected_0, in.port_selected_1, in.port_selected_2,
        in.port_selected_3, in.port_selected_4, in.port_selected_5};
    const uint8_t selectedPtr[rsd_cfg::WAKEUP_WIDTH] = {
        in.port_selectedPtr_0, in.port_selectedPtr_1, in.port_selectedPtr_2,
        in.port_selectedPtr_3, in.port_selectedPtr_4, in.port_selectedPtr_5};
    const uint16_t selectedVector[rsd_cfg::WAKEUP_WIDTH] = {
        in.port_selectedVector_0, in.port_selectedVector_1, in.port_selectedVector_2,
        in.port_selectedVector_3, in.port_selectedVector_4, in.port_selectedVector_5};
    const uint8_t selectedActiveListPtr[rsd_cfg::WAKEUP_WIDTH] = {
        in.recovery_selectedActiveListPtr_0, in.recovery_selectedActiveListPtr_1,
        in.recovery_selectedActiveListPtr_2, in.recovery_selectedActiveListPtr_3,
        in.recovery_selectedActiveListPtr_4, in.recovery_selectedActiveListPtr_5};
    Q::WakeupPipeReg nextPipeReg[rsd_cfg::WAKEUP_WIDTH];
    for (unsigned i = 0; i < rsd_cfg::WAKEUP_WIDTH; i++)
      nextPipeReg[i] = NextWakeupPipeReg(selected[i], selectedPtr[i], selectedVector[i],
                                         selectedActiveListPtr[i], in.recovery_flushIQ_Entry);

    const bool clear = in.port_rst ||
        (in.recovery_toRecoveryPhase && !in.recovery_recoveryFromRwStage);
    UpdateWakeupPipeline<rsd_cfg::INT_ISSUE_WIDTH, rsd_cfg::ISSUE_QUEUE_INT_LATENCY>(
        q.intPipeReg, d.intPipeReg, nextPipeReg, 0, clear, in.port_stall);
    UpdateWakeupPipeline<rsd_cfg::COMPLEX_ISSUE_WIDTH, rsd_cfg::ISSUE_QUEUE_COMPLEX_LATENCY>(
        q.complexPipeReg, d.complexPipeReg, nextPipeReg, rsd_cfg::INT_ISSUE_WIDTH,
        clear, in.port_stall);
    UpdateWakeupPipeline<rsd_cfg::MEM_ISSUE_WIDTH, rsd_cfg::ISSUE_QUEUE_MEM_LATENCY>(
        q.memPipeReg, d.memPipeReg, nextPipeReg,
        rsd_cfg::INT_ISSUE_WIDTH + rsd_cfg::COMPLEX_ISSUE_WIDTH, clear, in.port_stall);
    UpdateWakeupPipeline<rsd_cfg::FP_ISSUE_WIDTH, rsd_cfg::ISSUE_QUEUE_FP_LATENCY>(
        q.fpPipeReg, d.fpPipeReg, nextPipeReg,
        rsd_cfg::INT_ISSUE_WIDTH + rsd_cfg::COMPLEX_ISSUE_WIDTH + rsd_cfg::MEM_ISSUE_WIDTH,
        clear, in.port_stall);

    // WakeupPipelineRegister.sv:359 the recovery counters have independent reset priority.
    if (in.port_rst) {
      d.canBeFlushedRegCountInt = 0;
      d.canBeFlushedRegCountComplex = 0;
      d.canBeFlushedRegCountMem = 0;
      d.canBeFlushedRegCountFP = 0;
      d.flushRangeHeadPtr = 0;
      d.flushRangeTailPtr = 0;
      d.flushAllInsns = false;
    }
    else if (in.recovery_toRecoveryPhase && in.recovery_recoveryFromRwStage) {
      d.canBeFlushedRegCountInt = rsd_cfg::ISSUE_QUEUE_INT_LATENCY;
      d.canBeFlushedRegCountComplex = rsd_cfg::ISSUE_QUEUE_COMPLEX_LATENCY;
      d.canBeFlushedRegCountMem = rsd_cfg::ISSUE_QUEUE_MEM_LATENCY;
      d.canBeFlushedRegCountFP = rsd_cfg::ISSUE_QUEUE_FP_LATENCY;
      d.flushRangeHeadPtr = in.recovery_flushRangeHeadPtr;
      d.flushRangeTailPtr = in.recovery_flushRangeTailPtr;
      d.flushAllInsns = in.recovery_flushAllInsns;
    }
    else {
      d.canBeFlushedRegCountInt = NextCanBeFlushedRegCount(
          q.canBeFlushedRegCountInt, rsd_cfg::ISSUE_QUEUE_INT_LATENCY, in.port_stall);
      d.canBeFlushedRegCountComplex = NextCanBeFlushedRegCount(
          q.canBeFlushedRegCountComplex, rsd_cfg::ISSUE_QUEUE_COMPLEX_LATENCY, in.port_stall);
      d.canBeFlushedRegCountMem = NextCanBeFlushedRegCount(
          q.canBeFlushedRegCountMem, rsd_cfg::ISSUE_QUEUE_MEM_LATENCY, in.port_stall);
      d.canBeFlushedRegCountFP = NextCanBeFlushedRegCount(
          q.canBeFlushedRegCountFP, rsd_cfg::ISSUE_QUEUE_FP_LATENCY, in.port_stall);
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
