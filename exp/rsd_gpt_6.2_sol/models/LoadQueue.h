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
      static constexpr int LOAD_QUEUE_ENTRY_NUM = rsd_cfg::LOAD_QUEUE_ENTRY_NUM;
      static constexpr int INDEX_BIT_WIDTH = rsd_cfg::LOAD_QUEUE_ENTRY_NUM_BIT_WIDTH;
      using IndexPath = rsd_cfg::uint_for_t<INDEX_BIT_WIDTH>;
      using CountPath = rsd_cfg::uint_for_t<INDEX_BIT_WIDTH + 1>;
      using EntryMask = rsd_cfg::uint_for_t<LOAD_QUEUE_ENTRY_NUM>;
      IndexPath headPtr{}, tailPtr{};
      CountPath curCount{};
      EntryMask finished{}, regValid{};
      llmcpp::DArr<rsd::LoadQueueEntry, LOAD_QUEUE_ENTRY_NUM> loadQueue;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint64_t executedLoadAddr{}, executedLoadWordRE{};
      Q::IndexPath allocatedLoadQueuePtr1{};
      unsigned pushCount{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // LoadQueue includes SetTailMultiWidthQueuePointer and CircularRangePicker.
    // State exposes queue capacity and pointers; ph_0 checks conflicts, ph_1 allocates,
    // and ph_next advances the pointers and records completed loads.
    static constexpr int LOAD_QUEUE_ENTRY_NUM = Q::LOAD_QUEUE_ENTRY_NUM;
    static constexpr int INDEX_BIT_WIDTH = Q::INDEX_BIT_WIDTH;

    // LoadStoreUnit/LoadQueue.sv:17 Compare ages in circular order from the queue head.
    LLMCPP_HELPER unsigned LoadQueuePtrToAge(unsigned ptr, unsigned headPtr) {
        return ptr < headPtr ? ptr + LOAD_QUEUE_ENTRY_NUM : ptr;
    }

    // Primitives/Queue.sv:276 The pointer sum is truncated before the size check.
    LLMCPP_HELPER unsigned AdvanceQueuePtr(unsigned ptr, unsigned step) {
        const unsigned nextPtr = sv::bits(ptr + step, 0, INDEX_BIT_WIDTH);
        return nextPtr >= LOAD_QUEUE_ENTRY_NUM ? nextPtr - LOAD_QUEUE_ENTRY_NUM : nextPtr;
    }

    LLMCPP_HELPER void UpdateQueuePointer(const In& in, const Q& q, const Tmp& t, D& d) {
        if (in.port_rst) {
            d.headPtr = d.tailPtr = d.curCount = 0;
            return;
        }

        unsigned nextCount = q.curCount;
        if (t.pushCount) {
            d.tailPtr = AdvanceQueuePtr(q.tailPtr, t.pushCount);
            nextCount += t.pushCount;
        } else if (in.recovery_toRecoveryPhase) {
            const unsigned roundedSetTailPtr = AdvanceQueuePtr(in.recovery_loadQueueRecoveryTailPtr, 0);
            d.tailPtr = roundedSetTailPtr;
            nextCount = LoadQueuePtrToAge(roundedSetTailPtr, q.headPtr) - q.headPtr;
        }
        if (in.port_releaseLoadQueue) {
            d.headPtr = AdvanceQueuePtr(q.headPtr, in.port_releaseLoadQueueEntryNum);
            nextCount -= in.port_releaseLoadQueueEntryNum;
        }
        d.curCount = sv::bits(nextCount, 0, INDEX_BIT_WIDTH + 1);
    }

    // LoadStoreUnit/LoadQueue.sv:57 Each rename lane sees the tail plus earlier allocations.
    LLMCPP_HELPER unsigned AllocatedLoadQueuePtr(unsigned tailPtr, unsigned pushCount) {
        const unsigned ptr = tailPtr + pushCount;
        return sv::bits(ptr >= LOAD_QUEUE_ENTRY_NUM ? ptr - LOAD_QUEUE_ENTRY_NUM : ptr,
                        0, INDEX_BIT_WIDTH);
    }

    // LoadStoreUnit/LoadQueue.sv:88 Allocations clear finished after execution writes.
    LLMCPP_HELPER void UpdateLoadQueue(const In& in, const Q& q, const Tmp& t, D& d) {
        if (in.port_rst) {
            d.finished = 0;
            return;
        }

        auto finished = q.finished;
        if (in.port_executeLoad) {
            const unsigned ptr = in.port_executedLoadQueuePtrByLoad;
            if (ptr < LOAD_QUEUE_ENTRY_NUM) {
                const uint64_t bit = 1ull << ptr;
                finished |= bit;
                d.regValid = (q.regValid & ~bit) | (in.port_executedLoadRegValid ? bit : 0);
                auto& entry = d.loadQueue.at(ptr);
                entry.address = t.executedLoadAddr;
                entry.wordRE = t.executedLoadWordRE;
                entry.pc = in.port_executedLoadPC;
            }
        }
        if (in.port_allocateLoadQueue_0) finished &= ~(1ull << q.tailPtr);
        if (in.port_allocateLoadQueue_1) finished &= ~(1ull << t.allocatedLoadQueuePtr1);
        d.finished = finished;
    }

    // LoadStoreUnit/LoadStoreUnitTypes.sv:37,78 Compare whole block addresses and word enables.
    LLMCPP_HELPER uint64_t LSQ_ToBlockAddr(uint64_t addr) {
        return sv::bits(addr, rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE,
                        rsd_cfg::LSQ_ADDR_MSB - rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE);
    }

    LLMCPP_HELPER uint64_t LSQ_ToBlockWordEnable(uint64_t addr, unsigned size) {
        constexpr unsigned MEM_ACCESS_SIZE_VEC = 3;
        constexpr uint64_t wordMask = (1ull << rsd_cfg::LSQ_BLOCK_WORD_WIDTH) - 1;
        const unsigned offset = sv::bits(addr, rsd_cfg::DATA_BYTE_WIDTH_BIT_SIZE,
                                        rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE - rsd_cfg::DATA_BYTE_WIDTH_BIT_SIZE);
        return ((size == MEM_ACCESS_SIZE_VEC ? wordMask : 1) << offset) & wordMask;
    }

    // Primitives/Picker.sv:133 Visit candidates in [storePtr, tailPtr), youngest first.
    LLMCPP_HELPER unsigned CircularRangePicker(const Q& q, unsigned storePtr, uint64_t address,
                                               uint64_t wordWE) {
        const uint64_t headMask = (1ull << storePtr) - 1;
        const uint64_t tailMask = (1ull << q.tailPtr) - 1;
        const auto rangeMask = q.tailPtr >= storePtr ? tailMask & ~headMask : tailMask | ~headMask;
        auto requests = q.finished & q.regValid & rangeMask;
        while (requests) {
            const auto belowTail = requests & tailMask;
            const unsigned ptr = sizeof(requests) * rsd_cfg::BYTE_WIDTH - 1 -
                __builtin_clzll(belowTail ? belowTail : requests);
            const auto& entry = q.loadQueue[ptr];
            if (entry.address == address && (entry.wordRE & wordWE)) return ptr;
            requests &= ~(1ull << ptr);
        }
        return q.tailPtr;
    }

    // LoadStoreUnit/LoadQueue.sv:159 A current-cycle match overrides a queued match.
    LLMCPP_HELPER void DetectConflict(const In_0& in, const Q& q, const Tmp& t, Out_0& out) {
        out.port_conflict = false;
        out.port_conflictLoadPC = 0;
        if (!in.port_executeLoad && !in.port_executeStore) return;

        using StoreMode = LoadQueue_io::port_executedStoreMemAccessMode_t;
        const unsigned storePtr = in.port_executedLoadQueuePtrByStore;
        const auto executedStoreAddr = LSQ_ToBlockAddr(in.port_executedStoreAddr_0);
        const auto executedStoreWordWE = LSQ_ToBlockWordEnable(
            in.port_executedStoreAddr_0, StoreMode::size(in.port_executedStoreMemAccessMode_0));
        if (in.port_executeStore) {
            const unsigned pickedPtr = CircularRangePicker(q, storePtr, executedStoreAddr, executedStoreWordWE);
            if (pickedPtr != q.tailPtr) {
                out.port_conflict = true;
                out.port_conflictLoadPC = q.loadQueue[pickedPtr].pc;
            }
        }

        // The same-cycle RTL path is qualified by executeLoad, not executeStore or regValid.
        if (in.port_executeLoad && t.executedLoadAddr == executedStoreAddr &&
            (t.executedLoadWordRE & executedStoreWordWE) &&
            LoadQueuePtrToAge(in.port_executedLoadQueuePtrByLoad, q.headPtr) >=
                LoadQueuePtrToAge(storePtr, q.headPtr)) {
            out.port_conflict = true;
            out.port_conflictLoadPC = in.port_executedLoadPC;
        }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 3 outputs:
    //   port_allocatedLoadQueuePtr_0 port_loadQueueAllocatable recovery_loadQueueHeadPtr
    out.port_allocatedLoadQueuePtr_0 = q.tailPtr;
    out.port_loadQueueAllocatable = q.curCount <= LOAD_QUEUE_ENTRY_NUM - rsd_cfg::RENAME_WIDTH - 1;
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
    // LoadStoreUnit/LoadQueue.sv:113 Reuse the executed load's address and mask at the clock edge.
    if (in.port_executeLoad) {
        using LoadMode = LoadQueue_io::port_executedLoadMemAccessMode_t;
        t.executedLoadAddr = LSQ_ToBlockAddr(in.port_executedLoadAddr_0);
        t.executedLoadWordRE = LSQ_ToBlockWordEnable(
            in.port_executedLoadAddr_0, LoadMode::size(in.port_executedLoadMemAccessMode_0));
    }
    DetectConflict(in, q, t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   port_allocatedLoadQueuePtr_1
    //   inputs that become readable at this phase (3):
    //     port_allocateLoadQueue_0 port_allocateLoadQueue_1 port_executedLoadRegValid
    t.allocatedLoadQueuePtr1 = AllocatedLoadQueuePtr(q.tailPtr, in.port_allocateLoadQueue_0);
    out.port_allocatedLoadQueuePtr_1 = t.allocatedLoadQueuePtr1;
    t.pushCount = in.port_allocateLoadQueue_0 + in.port_allocateLoadQueue_1;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    UpdateQueuePointer(in, q, t, d);
    UpdateLoadQueue(in, q, t, d);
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
