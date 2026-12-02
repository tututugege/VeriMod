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
      using LoadQueueIndexPath = rsd_cfg::uint_for_t<rsd_cfg::LOAD_QUEUE_ENTRY_NUM_BIT_WIDTH>;
      using LoadQueueCountPath = rsd_cfg::uint_for_t<rsd_cfg::LOAD_QUEUE_ENTRY_NUM_BIT_WIDTH + 1>;
      using LoadQueueOneHotPath = rsd_cfg::uint_for_t<(1 << rsd_cfg::LOAD_QUEUE_ENTRY_NUM_BIT_WIDTH)>;
      // finished is mirrored as a mask so conflict detection scans only live entries.
      LoadQueueOneHotPath finished{};
      LoadQueueIndexPath headPtr{};
      LoadQueueIndexPath tailPtr{};
      LoadQueueCountPath curCount{};
      llmcpp::DArr<rsd::LoadQueueEntry, rsd_cfg::LOAD_QUEUE_ENTRY_NUM> loadQueue;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint32_t executedLoadAddr{};
      uint8_t executedLoadWordRE{};
      uint32_t executedStoreAddr{};
      uint8_t executedStoreWordWE{};
      uint8_t pushCount{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // LoadQueue.sv plus SetTailMultiWidthQueuePointer and CircularRangePicker.
    // State reports queue status and rename lane 0; phase 0 detects store/load
    // conflicts; phase 1 reports rename lane 1 and records the push count.

    // LoadStoreUnitTypes.sv:37 Drop the byte offset within an LSQ block.
    LLMCPP_HELPER inline uint32_t LSQ_ToBlockAddr(uint32_t addr) {
      return addr >> rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE;
    }

    // LoadStoreUnitTypes.sv:78 Generate the enabled word within an LSQ block.
    LLMCPP_HELPER inline uint8_t LSQ_ToBlockWordEnable(uint32_t addr, uint8_t size) {
      const uint32_t wordEnable = size == 3 ? ~0u : 1u;
      const uint64_t word = sv::bits(
          addr, rsd_cfg::DATA_BYTE_WIDTH_BIT_SIZE,
          rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE - rsd_cfg::DATA_BYTE_WIDTH_BIT_SIZE);
      return sv::bits(wordEnable << word, 0, rsd_cfg::LSQ_BLOCK_WORD_WIDTH);
    }

    // LoadQueue.sv:16 Convert a possibly wrapped queue pointer to an age.
    LLMCPP_HELPER inline uint16_t LoadQueuePtrToAge(uint8_t ptr, uint8_t head) {
      return ptr < head ? ptr + rsd_cfg::LOAD_QUEUE_ENTRY_NUM : ptr;
    }

    // LoadQueue.sv:57 Wrap an allocated pointer after at most one addition.
    LLMCPP_HELPER inline uint8_t allocatedLoadQueuePtr(uint8_t tailPtr, uint8_t precedingPushCount) {
      const uint16_t ptr = tailPtr + precedingPushCount;
      return ptr < rsd_cfg::LOAD_QUEUE_ENTRY_NUM ? ptr : ptr - rsd_cfg::LOAD_QUEUE_ENTRY_NUM;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 3 outputs:
    //   port_allocatedLoadQueuePtr_0 port_loadQueueAllocatable recovery_loadQueueHeadPtr
      out.port_allocatedLoadQueuePtr_0 = q.tailPtr;
      out.port_loadQueueAllocatable =
          q.curCount <= rsd_cfg::LOAD_QUEUE_ENTRY_NUM - rsd_cfg::RENAME_WIDTH - 1;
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
      // LoadQueue.sv:113 Convert the executed load address and word enable.
      const uint8_t loadSize =
          LoadQueue_io::port_executedLoadMemAccessMode_t::size(in.port_executedLoadMemAccessMode_0);
      t.executedLoadAddr = LSQ_ToBlockAddr(in.port_executedLoadAddr_0);
      t.executedLoadWordRE = LSQ_ToBlockWordEnable(in.port_executedLoadAddr_0, loadSize);

      // LoadQueue.sv:167 Convert the executed store address and word enable.
      const uint8_t storeSize =
          LoadQueue_io::port_executedStoreMemAccessMode_t::size(in.port_executedStoreMemAccessMode_0);
      t.executedStoreAddr = LSQ_ToBlockAddr(in.port_executedStoreAddr_0);
      t.executedStoreWordWE = LSQ_ToBlockWordEnable(in.port_executedStoreAddr_0, storeSize);

      // LoadQueue.sv:178 Compare the store with all finished, register-valid loads.
      Q::LoadQueueOneHotPath addrMatch = 0;
      for (unsigned pending = q.finished; pending; pending &= pending - 1) {
        const int lqe = __builtin_ctz(pending);
        const auto& entry = q.loadQueue[lqe];
        if (entry.regValid && entry.address == t.executedStoreAddr &&
            (entry.wordRE & t.executedStoreWordWE) != 0) {
          addrMatch |= 1u << lqe;
        }
      }

      // Picker.sv: CircularRangePicker selects the newest request in
      // [executedLoadQueuePtrByStore, tailPtr), preferring indices below tail.
      const Q::LoadQueueOneHotPath headMask =
          (1u << in.port_executedLoadQueuePtrByStore) - 1u;
      const Q::LoadQueueOneHotPath tailMask = (1u << q.tailPtr) - 1u;
      const Q::LoadQueueOneHotPath rangeMask =
          q.tailPtr >= in.port_executedLoadQueuePtrByStore ?
              (tailMask & ~headMask) : (tailMask | ~headMask);
      const Q::LoadQueueOneHotPath validRequest = addrMatch & rangeMask;
      const Q::LoadQueueOneHotPath maskedRequest = validRequest & tailMask;
      const bool picked = validRequest != 0;
      uint8_t pickedPtr = q.tailPtr;
      if (maskedRequest)
        pickedPtr = 31 - __builtin_clz(maskedRequest);
      else if (validRequest)
        pickedPtr = 31 - __builtin_clz(validRequest);

      // LoadQueue.sv:189 A queued violation is reported only for an executing store.
      bool violation = false;
      uint32_t conflictLoadPC = 0;
      if (in.port_executeStore) {
        violation = picked;
        if (picked && pickedPtr < rsd_cfg::LOAD_QUEUE_ENTRY_NUM)
          conflictLoadPC = q.loadQueue[pickedPtr].pc;
      }

      // LoadQueue.sv:206 A same-cycle load can override the queued violation.
      // The source deliberately does not gate this loop with executeStore.
      if (in.port_executeLoad && t.executedLoadAddr == t.executedStoreAddr &&
          (t.executedLoadWordRE & t.executedStoreWordWE) != 0 &&
          LoadQueuePtrToAge(in.port_executedLoadQueuePtrByLoad, q.headPtr) >=
              LoadQueuePtrToAge(in.port_executedLoadQueuePtrByStore, q.headPtr)) {
        violation = true;
        conflictLoadPC = in.port_executedLoadPC;
      }
      out.port_conflict = violation;
      out.port_conflictLoadPC = conflictLoadPC;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   port_allocatedLoadQueuePtr_1
    //   inputs that become readable at this phase (3):
    //     port_allocateLoadQueue_0 port_allocateLoadQueue_1 port_executedLoadRegValid
      out.port_allocatedLoadQueuePtr_1 =
          allocatedLoadQueuePtr(q.tailPtr, in.port_allocateLoadQueue_0);
      t.pushCount = in.port_allocateLoadQueue_0 + in.port_allocateLoadQueue_1;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
      // LoadQueue.sv:88 Execution writes an entry, then allocation clears its
      // finished flag. The mask represents finished; all other fields retain
      // their contents on reset and allocation exactly as in the RTL.
      if (in.port_rst) {
        d.finished = 0;
      }
      else {
        if (in.port_executeLoad) {
          auto& entry = d.loadQueue.at(in.port_executedLoadQueuePtrByLoad);
          entry.regValid = in.port_executedLoadRegValid;
          entry.address = t.executedLoadAddr;
          entry.wordRE = t.executedLoadWordRE;
          entry.pc = in.port_executedLoadPC;
          d.finished |= 1u << in.port_executedLoadQueuePtrByLoad;
        }
        if (in.port_allocateLoadQueue_0)
          d.finished &= ~(1u << q.tailPtr);
        if (in.port_allocateLoadQueue_1)
          d.finished &= ~(1u << allocatedLoadQueuePtr(q.tailPtr, in.port_allocateLoadQueue_0));
      }

      // Queue.sv:322 Push has priority over tail recovery; head release is independent.
      if (in.port_rst) {
        d.headPtr = 0;
        d.tailPtr = 0;
        d.curCount = 0;
      }
      else {
        Q::LoadQueueCountPath nextCount = q.curCount;
        if (t.pushCount != 0) {
          d.tailPtr = allocatedLoadQueuePtr(q.tailPtr, t.pushCount);
          nextCount = q.curCount + t.pushCount;
        }
        else if (in.recovery_toRecoveryPhase) {
          const uint8_t roundedSetTailPtr =
              in.recovery_loadQueueRecoveryTailPtr < rsd_cfg::LOAD_QUEUE_ENTRY_NUM ?
                  in.recovery_loadQueueRecoveryTailPtr :
                  in.recovery_loadQueueRecoveryTailPtr - rsd_cfg::LOAD_QUEUE_ENTRY_NUM;
          d.tailPtr = roundedSetTailPtr;
          nextCount = q.headPtr <= roundedSetTailPtr ?
              roundedSetTailPtr - q.headPtr :
              rsd_cfg::LOAD_QUEUE_ENTRY_NUM + roundedSetTailPtr - q.headPtr;
        }
        if (in.port_releaseLoadQueue) {
          d.headPtr = allocatedLoadQueuePtr(q.headPtr, in.port_releaseLoadQueueEntryNum);
          nextCount = nextCount - in.port_releaseLoadQueueEntryNum;
        }
        if (t.pushCount != 0 || in.recovery_toRecoveryPhase || in.port_releaseLoadQueue)
          d.curCount = nextCount;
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
static_assert(std::is_same_v<LoadQueue::In, LoadQueue_In> && std::is_same_v<LoadQueue::Out, LoadQueue_Out> && LoadQueue::kFrameV3, "LoadQueue: the generated frame was changed");
