// LoadQueue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module LoadQueue, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/LoadQueue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/LoadQueue_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/LoadQueue_io.h"
struct LoadQueue {
  using In = LoadQueue_In; using Out = LoadQueue_Out; using Care = LoadQueue_Care; using Out_S = LoadQueue_Out_S;
  using In_0 = LoadQueue_In_0; using Out_0 = LoadQueue_Out_0;
  using In_1 = LoadQueue_In_1; using Out_1 = LoadQueue_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      static constexpr unsigned entryCount = rsd_cfg::LOAD_QUEUE_ENTRY_NUM;
      static constexpr unsigned indexWidth = rsd_cfg::LOAD_QUEUE_ENTRY_NUM_BIT_WIDTH;
      using Index = rsd_cfg::uint_for_t<indexWidth>;
      using Count = rsd_cfg::uint_for_t<indexWidth + 1>;
      using EntryMask = rsd_cfg::uint_for_t<entryCount>;
      using BlockAddr = rsd_cfg::uint_for_t<rsd_cfg::LSQ_ADDR_MSB - rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE>;
      using WordEnable = rsd_cfg::uint_for_t<rsd_cfg::LSQ_BLOCK_WORD_WIDTH>;
      using PC = rsd_cfg::uint_for_t<rsd_cfg::PC_WIDTH>;
      struct LoadQueueEntry {
        BlockAddr address{};
        WordEnable wordRE{};
        PC pc{};
      };

      Index headPtr{}, tailPtr{};
      Count curCount{};
      // Only finished loads with valid destinations can match a later store.
      EntryMask finishedRegValid{};
      llmcpp::DArr<LoadQueueEntry, entryCount> loadQueue;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::BlockAddr executedLoadAddr{};
      Q::WordEnable executedLoadWordRE{};
      Q::Index allocatedLoadQueuePtr1{};
      unsigned pushCount{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // LoadQueue models the FIFO pointer controller and circular violation picker.
    // State exposes the head and allocation capacity, phase 0 detects conflicts,
    // and phase 1 resolves the second rename slot.
    static constexpr unsigned indexMask = (1u << Q::indexWidth) - 1;
    static constexpr unsigned countMask = (1u << (Q::indexWidth + 1)) - 1;

    // LoadQueue.sv:16 Compare positions in circular order relative to a head.
    LLMCPP_HELPER unsigned LoadQueuePtrToAge(unsigned ptr, unsigned head) {
      return ptr < head ? ptr + Q::entryCount : ptr;
    }

    // Queue.sv:286 The pointer sum is assigned to its index width before wrapping.
    LLMCPP_HELPER Q::Index advanceQueuePtr(unsigned ptr, unsigned count) {
      const unsigned sum = (ptr + count) & indexMask;
      return sum >= Q::entryCount ? sum - Q::entryCount : sum;
    }

    // LoadStoreUnitTypes.sv:37 Convert the packed physical address to an LSQ block.
    LLMCPP_HELPER Q::BlockAddr LSQ_ToBlockAddr(uint64_t addr) {
      constexpr uint64_t addrMask = (1ull << rsd_cfg::LSQ_ADDR_MSB) - 1;
      return (addr & addrMask) >> rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE;
    }

    // LoadStoreUnitTypes.sv:78 Select the words covered by the memory access.
    template <class Mode>
    LLMCPP_HELPER Q::WordEnable LSQ_ToBlockWordEnable(uint64_t addr, uint8_t mode) {
      constexpr unsigned vectorAccess = 3;
      constexpr unsigned words = rsd_cfg::LSQ_BLOCK_WORD_WIDTH;
      constexpr uint64_t wordMask = ~0ull >> (64 - words);
      const unsigned offset = (addr >> rsd_cfg::DATA_BYTE_WIDTH_BIT_SIZE) % words;
      const uint64_t enable = Mode::size(mode) == vectorAccess ? wordMask : 1;
      return (enable << offset) & wordMask;
    }

    // Picker.sv:151 Filter candidates to the circular interval [head, tail).
    LLMCPP_HELPER Q::EntryMask circularRange(unsigned head, unsigned tail) {
      const uint64_t headMask = (1ull << head) - 1;
      const uint64_t tailMask = (1ull << tail) - 1;
      return tail >= head ? tailMask & ~headMask : tailMask | ~headMask;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 3 outputs:
    //   port_allocatedLoadQueuePtr_0 port_loadQueueAllocatable recovery_loadQueueHeadPtr
    out.port_allocatedLoadQueuePtr_0 = q.tailPtr;
    out.port_loadQueueAllocatable = q.curCount <= Q::entryCount - rsd_cfg::RENAME_WIDTH - 1;
    out.recovery_loadQueueHeadPtr = q.headPtr;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   port_conflict port_conflictLoadPC
    //   inputs that become readable at this phase (14):
    //     port_executeLoad port_executeStore port_executedLoadAddr_0 port_executedLoadMemAccessMode_0
    //     port_executedLoadPC port_executedLoadQueuePtrByLoad port_executedLoadQueuePtrByStore
    //     port_executedStoreAddr_0 port_executedStoreMemAccessMode_0 port_releaseLoadQueue
    //     port_releaseLoadQueueEntryNum port_rst recovery_loadQueueRecoveryTailPtr recovery_toRecoveryPhase
    out.port_conflict = false;
    out.port_conflictLoadPC = 0;
    if (!in.port_executeLoad && !in.port_executeStore) return;

    const auto storeAddr = LSQ_ToBlockAddr(in.port_executedStoreAddr_0);
    const auto storeWordWE = LSQ_ToBlockWordEnable<LoadQueue_io::port_executedStoreMemAccessMode_t>(
        in.port_executedStoreAddr_0, in.port_executedStoreMemAccessMode_0);
    const unsigned storePtr = in.port_executedLoadQueuePtrByStore;

    if (in.port_executeLoad) {
      t.executedLoadAddr = LSQ_ToBlockAddr(in.port_executedLoadAddr_0);
      t.executedLoadWordRE = LSQ_ToBlockWordEnable<LoadQueue_io::port_executedLoadMemAccessMode_t>(
          in.port_executedLoadAddr_0, in.port_executedLoadMemAccessMode_0);
      // A same-cycle match overrides any queued match, even with executeStore low.
      if (t.executedLoadAddr == storeAddr && (t.executedLoadWordRE & storeWordWE) &&
          LoadQueuePtrToAge(in.port_executedLoadQueuePtrByLoad, q.headPtr) >=
              LoadQueuePtrToAge(storePtr, q.headPtr)) {
        out.port_conflict = true;
        out.port_conflictLoadPC = in.port_executedLoadPC;
        return;
      }
    }

    if (in.port_executeStore) {
      const auto candidates = q.finishedRegValid & circularRange(storePtr, q.tailPtr);
      unsigned closestAge = 0;
      LLMCPP_FOR_EACH_BIT(i, Q::entryCount, candidates) {
        const auto& entry = q.loadQueue[i];
        if (entry.address == storeAddr && (entry.wordRE & storeWordWE)) {
          const unsigned age = LoadQueuePtrToAge(i, storePtr);
          if (!out.port_conflict || age > closestAge) {
            closestAge = age;
            out.port_conflict = true;
            out.port_conflictLoadPC = entry.pc;
          }
        }
      }
    }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   port_allocatedLoadQueuePtr_1
    //   inputs that become readable at this phase (3):
    //     port_allocateLoadQueue_0 port_allocateLoadQueue_1 port_executedLoadRegValid
    t.allocatedLoadQueuePtr1 = (q.tailPtr + in.port_allocateLoadQueue_0) % Q::entryCount;
    t.pushCount = in.port_allocateLoadQueue_0 + in.port_allocateLoadQueue_1;
    out.port_allocatedLoadQueuePtr_1 = t.allocatedLoadQueuePtr1;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      d.headPtr = 0;
      d.tailPtr = 0;
      d.curCount = 0;
      d.finishedRegValid = 0;
      return;
    }

    unsigned count = q.curCount;
    if (t.pushCount) {
      d.tailPtr = advanceQueuePtr(q.tailPtr, t.pushCount);
      count += t.pushCount;
    } else if (in.recovery_toRecoveryPhase) {
      const unsigned tail = in.recovery_loadQueueRecoveryTailPtr % Q::entryCount;
      d.tailPtr = tail;
      count = LoadQueuePtrToAge(tail, q.headPtr) - q.headPtr;
    }
    if (in.port_releaseLoadQueue) {
      d.headPtr = advanceQueuePtr(q.headPtr, in.port_releaseLoadQueueEntryNum);
      count -= in.port_releaseLoadQueueEntryNum;
    }
    d.curCount = count & countMask;

    auto finishedRegValid = q.finishedRegValid;
    if (in.port_executeLoad) {
      const unsigned ptr = in.port_executedLoadQueuePtrByLoad;
      const uint64_t bit = 1ull << ptr;
      finishedRegValid &= ~bit;
      if (in.port_executedLoadRegValid && ptr < Q::entryCount) {
        d.loadQueue.set(ptr, {t.executedLoadAddr, t.executedLoadWordRE, in.port_executedLoadPC});
        finishedRegValid |= bit;
      }
    }
    // Rename clears the finished flag after any same-cycle execution write.
    if (in.port_allocateLoadQueue_0) finishedRegValid &= ~(1ull << q.tailPtr);
    if (in.port_allocateLoadQueue_1) finishedRegValid &= ~(1ull << t.allocatedLoadQueuePtr1);
    d.finishedRegValid = finishedRegValid;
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
static_assert(std::is_same_v<LoadQueue::In, LoadQueue_In> && std::is_same_v<LoadQueue::Out, LoadQueue_Out> && LoadQueue::kFrameV3, "LoadQueue: the generated frame was changed");
