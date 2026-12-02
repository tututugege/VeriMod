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
    using IssueQueueIndexPath = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM_BIT_WIDTH>;
    using IssueQueueOneHotPath = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM>;
    using ActiveListIndexPath = rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH>;

    struct WakeupPipeReg {
      IssueQueueIndexPath ptr;
      IssueQueueOneHotPath depVector;
      ActiveListIndexPath activeListPtr;
    };

    template<int Width, int Latency>
    struct Pipeline {
      static constexpr int kWidth = Width;
      static constexpr int kLatency = Latency;
      static constexpr uint64_t kStageMask = (1ull << Width) - 1;
      rsd_cfg::uint_for_t<Width * Latency> valid{};
      llmcpp::DArr<WakeupPipeReg, Width * Latency> payload;
    };

    Pipeline<rsd_cfg::INT_ISSUE_WIDTH, rsd_cfg::ISSUE_QUEUE_INT_LATENCY> intPipeReg;
    Pipeline<rsd_cfg::COMPLEX_ISSUE_WIDTH, rsd_cfg::ISSUE_QUEUE_COMPLEX_LATENCY> complexPipeReg;
    Pipeline<rsd_cfg::MEM_ISSUE_WIDTH, rsd_cfg::ISSUE_QUEUE_MEM_LATENCY> memPipeReg;
    Pipeline<rsd_cfg::FP_ISSUE_WIDTH, rsd_cfg::ISSUE_QUEUE_FP_LATENCY> fpPipeReg;
    unsigned canBeFlushedRegCountInt{};
    unsigned canBeFlushedRegCountComplex{};
    unsigned canBeFlushedRegCountMem{};
    unsigned canBeFlushedRegCountFP{};
    ActiveListIndexPath flushRangeHeadPtr{};
    ActiveListIndexPath flushRangeTailPtr{};
    bool flushAllInsns{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // WakeupPipelineRegister: ph_state reads the exit stages and recovery counters;
    // ph_0 gates integer wakeup/release with stall; ph_next advances the pipelines and recovery state.

    // Scheduler/WakeupPipelineRegister.sv:117 Advance the stages, newest at the highest index.
    template<class Pipe>
    LLMCPP_HELPER void advancePipe(const Pipe& current, Pipe& next, bool clear, bool stall) {
      constexpr int width = Pipe::kWidth;
      constexpr int latency = Pipe::kLatency;
      if (clear) {
        next.valid = 0;
        // Invalidation does not overwrite either pointer.
        for (int slot = 0; slot < width * latency; ++slot) {
          if (current.payload[slot].depVector) next.payload.at(slot).depVector = 0;
        }
        return;
      }

      const int flowingStages = latency - 1 - stall;
      for (int slot = 0; slot < flowingStages * width; ++slot) {
        next.payload.at(slot) = current.payload[slot + width];
      }
      if (!stall) {
        next.valid = current.valid >> width;
      } else if constexpr (latency > 1) {
        constexpr int bubble = (latency - 2) * width;
        constexpr uint64_t bubbleMask = Pipe::kStageMask << bubble;
        constexpr uint64_t newestMask = bubbleMask << width;
        next.valid = ((current.valid >> width) & ~bubbleMask) | (current.valid & newestMask);
        for (int lane = 0; lane < width; ++lane) {
          if (current.payload[bubble + lane].depVector) next.payload.at(bubble + lane).depVector = 0;
        }
      }
    }

    // Scheduler/WakeupPipelineRegister.sv:223 Capture selection, masking flushed IQ entries.
    template<int Lane, class Pipe>
    LLMCPP_HELPER void captureSelected(Pipe& next, Q::IssueQueueOneHotPath flushIQ_Entry,
                                      bool selected, Q::IssueQueueIndexPath ptr,
                                      Q::IssueQueueOneHotPath selectedVector,
                                      Q::ActiveListIndexPath activeListPtr) {
      constexpr int slot = (Pipe::kLatency - 1) * Pipe::kWidth + Lane;
      auto& entry = next.payload.at(slot);
      entry.ptr = ptr;
      entry.depVector = selectedVector & ~flushIQ_Entry;
      entry.activeListPtr = activeListPtr;
      if (selected && !sv::bits(flushIQ_Entry, ptr, 1)) next.valid |= 1ull << slot;
    }

    // RenameLogic/ActiveListIndexTypes.sv:20 Test the half-open range, including wraparound.
    LLMCPP_HELPER bool SelectiveFlushDetector(const Q& q, unsigned count, Q::ActiveListIndexPath opPtr) {
      if (!count) return false;
      if (q.flushAllInsns) return true;
      const auto head = q.flushRangeHeadPtr;
      const auto tail = q.flushRangeTailPtr;
      return head <= tail ? opPtr >= head && opPtr < tail : opPtr >= head || opPtr < tail;
    }

    // Scheduler/WakeupPipelineRegister.sv:266 Export the wakeup payload and qualify wakeup.
    template<int Lane, class Pipe, class Flag, class Vector>
    LLMCPP_HELPER void wakeup(const Q& q, const Pipe& pipe, unsigned count, bool stall,
                              Flag& wakeupValid, Vector& wakeupVector) {
      const auto& entry = pipe.payload[Lane];
      wakeupVector = stall ? 0 : entry.depVector;
      wakeupValid = !stall && sv::bits(pipe.valid, Lane, 1) &&
                    !SelectiveFlushDetector(q, count, entry.activeListPtr);
    }

    // Scheduler/WakeupPipelineRegister.sv:332 Release entries independently of selective flush.
    template<int Lane, class Pipe>
    LLMCPP_HELPER bool releaseEntry(const Pipe& pipe, bool stall = false) {
      return !stall && sv::bits(pipe.valid, Lane, 1);
    }

    // Scheduler/WakeupPipelineRegister.sv:359 Track how long the recovery range can affect exits.
    template<int Latency>
    LLMCPP_HELPER unsigned nextFlushCount(unsigned count, bool stall, bool rst, bool rwRecovery) {
      if (rst) return 0;
      if (rwRecovery) return Latency;
      return count && (count != Latency || !stall) ? count - 1 : count;
    }

    LLMCPP_HELPER void updateFlushRange(const In& in, const Q& q, D& d) {
      const bool rwRecovery = in.recovery_toRecoveryPhase && in.recovery_recoveryFromRwStage;
      d.canBeFlushedRegCountInt = nextFlushCount<rsd_cfg::ISSUE_QUEUE_INT_LATENCY>(
          q.canBeFlushedRegCountInt, in.port_stall, in.port_rst, rwRecovery);
      d.canBeFlushedRegCountComplex = nextFlushCount<rsd_cfg::ISSUE_QUEUE_COMPLEX_LATENCY>(
          q.canBeFlushedRegCountComplex, in.port_stall, in.port_rst, rwRecovery);
      d.canBeFlushedRegCountMem = nextFlushCount<rsd_cfg::ISSUE_QUEUE_MEM_LATENCY>(
          q.canBeFlushedRegCountMem, in.port_stall, in.port_rst, rwRecovery);
      d.canBeFlushedRegCountFP = nextFlushCount<rsd_cfg::ISSUE_QUEUE_FP_LATENCY>(
          q.canBeFlushedRegCountFP, in.port_stall, in.port_rst, rwRecovery);
      if (in.port_rst) {
        d.flushRangeHeadPtr = 0;
        d.flushRangeTailPtr = 0;
        d.flushAllInsns = false;
      } else if (rwRecovery) {
        d.flushRangeHeadPtr = in.recovery_flushRangeHeadPtr;
        d.flushRangeTailPtr = in.recovery_flushRangeTailPtr;
        d.flushAllInsns = in.recovery_flushAllInsns;
      }
    }

    // Scheduler/WakeupPipelineRegister.sv:426 Any family may still contain flushed operations.
    LLMCPP_HELPER bool flushedOpExist(const Q& q) {
      return q.canBeFlushedRegCountInt || q.canBeFlushedRegCountComplex ||
             q.canBeFlushedRegCountMem || q.canBeFlushedRegCountFP;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 25 outputs:
    //   port_releaseEntry_2 port_releaseEntry_3 port_releaseEntry_4 port_releaseEntry_5 port_releasePtr_0
    //   port_releasePtr_1 port_releasePtr_2 port_releasePtr_3 port_releasePtr_4 port_releasePtr_5 port_wakeupPtr_0
    //   port_wakeupPtr_1 port_wakeupPtr_2 port_wakeupPtr_3 port_wakeupPtr_4 port_wakeupPtr_5 port_wakeupVector_2
    //   port_wakeupVector_3 port_wakeupVector_4 port_wakeupVector_5 port_wakeup_2 port_wakeup_3 port_wakeup_4
    //   port_wakeup_5 recovery_wakeupPipelineRegFlushedOpExist
    out.port_wakeupPtr_0 = out.port_releasePtr_0 = q.intPipeReg.payload[0].ptr;
    out.port_wakeupPtr_1 = out.port_releasePtr_1 = q.intPipeReg.payload[1].ptr;
    out.port_wakeupPtr_2 = out.port_releasePtr_2 = q.complexPipeReg.payload[0].ptr;
    out.port_wakeupPtr_3 = out.port_releasePtr_3 = q.memPipeReg.payload[0].ptr;
    out.port_wakeupPtr_4 = out.port_releasePtr_4 = q.memPipeReg.payload[1].ptr;
    out.port_wakeupPtr_5 = out.port_releasePtr_5 = q.fpPipeReg.payload[0].ptr;

    out.port_releaseEntry_2 = releaseEntry<0>(q.complexPipeReg);
    out.port_releaseEntry_3 = releaseEntry<0>(q.memPipeReg);
    out.port_releaseEntry_4 = releaseEntry<1>(q.memPipeReg);
    out.port_releaseEntry_5 = releaseEntry<0>(q.fpPipeReg);

    wakeup<0>(q, q.complexPipeReg, q.canBeFlushedRegCountComplex, false,
              out.port_wakeup_2, out.port_wakeupVector_2);
    wakeup<0>(q, q.memPipeReg, q.canBeFlushedRegCountMem, false,
              out.port_wakeup_3, out.port_wakeupVector_3);
    wakeup<1>(q, q.memPipeReg, q.canBeFlushedRegCountMem, false,
              out.port_wakeup_4, out.port_wakeupVector_4);
    wakeup<0>(q, q.fpPipeReg, q.canBeFlushedRegCountFP, false,
              out.port_wakeup_5, out.port_wakeupVector_5);
    out.recovery_wakeupPipelineRegFlushedOpExist = flushedOpExist(q);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 6 outputs:
    //   port_releaseEntry_0 port_releaseEntry_1 port_wakeupVector_0 port_wakeupVector_1 port_wakeup_0 port_wakeup_1
    //   inputs that become readable at this phase (8):
    //     port_rst port_stall recovery_flushAllInsns recovery_flushIQ_Entry recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_recoveryFromRwStage recovery_toRecoveryPhase
    out.port_releaseEntry_0 = releaseEntry<0>(q.intPipeReg, in.port_stall);
    out.port_releaseEntry_1 = releaseEntry<1>(q.intPipeReg, in.port_stall);
    wakeup<0>(q, q.intPipeReg, q.canBeFlushedRegCountInt, in.port_stall,
              out.port_wakeup_0, out.port_wakeupVector_0);
    wakeup<1>(q, q.intPipeReg, q.canBeFlushedRegCountInt, in.port_stall,
              out.port_wakeup_1, out.port_wakeupVector_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool clear = in.port_rst || (in.recovery_toRecoveryPhase && !in.recovery_recoveryFromRwStage);
    advancePipe(q.intPipeReg, d.intPipeReg, clear, in.port_stall);
    advancePipe(q.complexPipeReg, d.complexPipeReg, clear, in.port_stall);
    advancePipe(q.memPipeReg, d.memPipeReg, clear, in.port_stall);
    advancePipe(q.fpPipeReg, d.fpPipeReg, clear, in.port_stall);

    if (!clear && !in.port_stall) {
      const auto flushIQ_Entry = in.recovery_flushIQ_Entry;
      captureSelected<0>(d.intPipeReg, flushIQ_Entry, in.port_selected_0,
                         in.port_selectedPtr_0, in.port_selectedVector_0, in.recovery_selectedActiveListPtr_0);
      captureSelected<1>(d.intPipeReg, flushIQ_Entry, in.port_selected_1,
                         in.port_selectedPtr_1, in.port_selectedVector_1, in.recovery_selectedActiveListPtr_1);
      captureSelected<0>(d.complexPipeReg, flushIQ_Entry, in.port_selected_2,
                         in.port_selectedPtr_2, in.port_selectedVector_2, in.recovery_selectedActiveListPtr_2);
      captureSelected<0>(d.memPipeReg, flushIQ_Entry, in.port_selected_3,
                         in.port_selectedPtr_3, in.port_selectedVector_3, in.recovery_selectedActiveListPtr_3);
      captureSelected<1>(d.memPipeReg, flushIQ_Entry, in.port_selected_4,
                         in.port_selectedPtr_4, in.port_selectedVector_4, in.recovery_selectedActiveListPtr_4);
      captureSelected<0>(d.fpPipeReg, flushIQ_Entry, in.port_selected_5,
                         in.port_selectedPtr_5, in.port_selectedVector_5, in.recovery_selectedActiveListPtr_5);
    }
    updateFlushRange(in, q, d);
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
