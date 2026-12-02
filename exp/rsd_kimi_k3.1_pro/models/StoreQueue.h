// StoreQueue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module StoreQueue, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/StoreQueue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/StoreQueue_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/StoreQueue_io.h"
struct StoreQueue {
  using In = StoreQueue_In; using Out = StoreQueue_Out; using Care = StoreQueue_Care; using Out_S = StoreQueue_Out_S;
  using In_0 = StoreQueue_In_0; using Out_0 = StoreQueue_Out_0;
  using In_1 = StoreQueue_In_1; using Out_1 = StoreQueue_Out_1;
  using In_2 = StoreQueue_In_2; using Out_2 = StoreQueue_Out_2;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using StoreQueueOneHotPath = rsd_cfg::uint_for_t<rsd_cfg::STORE_QUEUE_ENTRY_NUM>;
      // finished is mirrored as a mask so forwarding scans only viable entries.
      StoreQueueOneHotPath finished{};
      uint8_t headPtr{};
      uint8_t tailPtr{};
      uint8_t curCount{};
      llmcpp::DArr<rsd::StoreQueueAddrEntry, rsd_cfg::STORE_QUEUE_ENTRY_NUM> storeQueue;
      llmcpp::DArr<rsd::StoreQueueDataEntry, rsd_cfg::STORE_QUEUE_ENTRY_NUM> storeQueueData;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint8_t pickedPtr{};
      uint8_t picked{};
      uint32_t executedStoreAddr{};
      uint32_t sqWriteStoreData{};
      uint8_t executedStoreWordWE{};
      uint8_t executedStoreByteWE{};
      uint8_t pushCount{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // StoreQueue.sv plus SetTailMultiWidthQueuePointer, DistributedMultiPortRAM,
    // and CircularRangePicker. State reports allocation/status; phase 0 picks a
    // forwarding store and reads commit data; phase 1 qualifies forwarding and
    // prepares store writes; phase 2 finishes rename-lane allocation.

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

    // LoadStoreUnitTypes.sv:102 Generate byte enables for a scalar access.
    LLMCPP_HELPER inline uint8_t LSQ_ToWordByteEnable(uint32_t addr, uint8_t size) {
      const uint32_t byteEnable = size == 0 ? 1u : (size == 1 ? 3u : ~0u);
      const uint64_t offset = sv::bits(addr, 0, rsd_cfg::DATA_BYTE_WIDTH_BIT_SIZE);
      return sv::bits(byteEnable << offset, 0, rsd_cfg::DATA_BYTE_WIDTH);
    }

    // StoreQueue.sv:26 Align scalar store data with its byte offset. Vector
    // data is deliberately unused, matching GenerateStoreData's dataIn path.
    LLMCPP_HELPER inline uint32_t GenerateStoreData(uint32_t dataIn, uint32_t addr) {
      const uint64_t offset = sv::bits(addr, 0, rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE);
      return dataIn << (offset * rsd_cfg::BYTE_WIDTH);
    }

    // StoreQueue.sv:73 Wrap a store-queue index after at most one addition.
    LLMCPP_HELPER inline uint8_t allocatedPtr(uint8_t tailPtr, uint8_t precedingPushCount) {
      const uint16_t ptr = tailPtr + precedingPushCount;
      return ptr < rsd_cfg::STORE_QUEUE_ENTRY_NUM ? ptr : ptr - rsd_cfg::STORE_QUEUE_ENTRY_NUM;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   port_allocatedStoreQueuePtr_0 port_storeQueueAllocatable port_storeQueueCount port_storeQueueEmpty
    //   port_storeQueueHeadPtr recovery_storeQueueHeadPtr
      out.port_allocatedStoreQueuePtr_0 = q.tailPtr;
      out.port_storeQueueAllocatable =
          q.curCount <= rsd_cfg::STORE_QUEUE_ENTRY_NUM - rsd_cfg::RENAME_WIDTH - 1;
      out.port_storeQueueCount = q.curCount;
      out.port_storeQueueEmpty = q.curCount == 0;
      out.port_storeQueueHeadPtr = q.headPtr;
      out.recovery_storeQueueHeadPtr = q.headPtr;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 7 outputs:
    //   port_forwardMiss port_forwardedLoadData port_retiredStoreByteWE port_retiredStoreCondEnabled
    //   port_retiredStoreData port_retiredStoreLSQ_BlockAddr port_retiredStoreWordWE
    //   inputs that become readable at this phase (10):
    //     port_executedLoadAddr_0 port_executedLoadMemAccessMode_0 port_executedLoadMemMapType
    //     port_executedStoreQueuePtrByLoad port_releaseStoreQueueHead port_releaseStoreQueueHeadEntryNum
    //     port_retiredStoreQueuePtr port_rst recovery_storeQueueRecoveryTailPtr recovery_toRecoveryPhase
      // Commit uses the asynchronous final read port of storeQueueData.
      const auto& headAddrEntry = q.storeQueue[in.port_retiredStoreQueuePtr];
      const auto& headDataEntry = q.storeQueueData[in.port_retiredStoreQueuePtr];
      out.port_retiredStoreLSQ_BlockAddr = headAddrEntry.address;
      out.port_retiredStoreData = headDataEntry.data;
      out.port_retiredStoreCondEnabled = headDataEntry.condEnabled;
      out.port_retiredStoreWordWE = headDataEntry.wordWE;
      out.port_retiredStoreByteWE = headDataEntry.byteWE;

      // StoreQueue.sv:265 Detect matches and apply CircularRangePicker's
      // newest-before-tail priority over [headPtr, executedStoreQueuePtrByLoad).
      const uint8_t loadSize =
          StoreQueue_io::port_executedLoadMemAccessMode_t::size(in.port_executedLoadMemAccessMode_0);
      const uint32_t loadAddr = LSQ_ToBlockAddr(in.port_executedLoadAddr_0);
      const uint8_t executedLoadWordRE = LSQ_ToBlockWordEnable(in.port_executedLoadAddr_0, loadSize);
      const uint8_t executedLoadByteRE = LSQ_ToWordByteEnable(in.port_executedLoadAddr_0, loadSize);
      Q::StoreQueueOneHotPath addrMatch = 0;
      for (unsigned pending = q.finished; pending; pending &= pending - 1) {
        const int j = __builtin_ctz(pending);
        const auto& entry = q.storeQueue[j];
        if (in.port_executedLoadMemMapType != 2 &&
            entry.address == loadAddr &&
            (entry.wordWE & executedLoadWordRE) != 0 &&
            (entry.byteWE & executedLoadByteRE) != 0) {
          addrMatch |= 1u << j;
        }
      }

      const Q::StoreQueueOneHotPath headMask = (1u << q.headPtr) - 1u;
      const Q::StoreQueueOneHotPath tailMask = (1u << in.port_executedStoreQueuePtrByLoad) - 1u;
      const Q::StoreQueueOneHotPath rangeMask =
          in.port_executedStoreQueuePtrByLoad >= q.headPtr ?
              (tailMask & ~headMask) : (tailMask | ~headMask);
      const Q::StoreQueueOneHotPath validRequest = addrMatch & rangeMask;
      const Q::StoreQueueOneHotPath maskedRequest = validRequest & tailMask;
      t.picked = validRequest != 0;
      t.pickedPtr = in.port_executedStoreQueuePtrByLoad;
      if (maskedRequest) {
        t.pickedPtr = 31 - __builtin_clz(maskedRequest);
      }
      else if (validRequest) {
        t.pickedPtr = 31 - __builtin_clz(validRequest);
      }

      // The picker pointer defaults to tail even without a match; the RTL still
      // reads that entry and computes forwardMiss independently of picked.
      if (t.pickedPtr < rsd_cfg::STORE_QUEUE_ENTRY_NUM) {
        const auto& pickedEntry = q.storeQueue[t.pickedPtr];
        out.port_forwardMiss = !pickedEntry.regValid ||
            ((~pickedEntry.wordWE & executedLoadWordRE) != 0) ||
            ((~pickedEntry.byteWE & executedLoadByteRE) != 0);
        out.port_forwardedLoadData = q.storeQueueData[t.pickedPtr].data;
      }
      else {
        out.port_forwardMiss = 0;
        out.port_forwardedLoadData = 0;
      }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   port_storeLoadForwarded
    //   inputs that become readable at this phase (8):
    //     port_executeLoad port_executeStore port_executedStoreAddr_0 port_executedStoreCondEnabled
    //     port_executedStoreData port_executedStoreMemAccessMode_0 port_executedStoreQueuePtrByStore
    //     port_executedStoreVectorData
      out.port_storeLoadForwarded = in.port_executeLoad && t.picked;

      // StoreQueue.sv:141 Pick execution results and prepare the data-RAM write.
      const uint8_t storeSize =
          StoreQueue_io::port_executedStoreMemAccessMode_t::size(in.port_executedStoreMemAccessMode_0);
      t.executedStoreAddr = LSQ_ToBlockAddr(in.port_executedStoreAddr_0);
      t.executedStoreWordWE = LSQ_ToBlockWordEnable(in.port_executedStoreAddr_0, storeSize);
      t.executedStoreByteWE = LSQ_ToWordByteEnable(in.port_executedStoreAddr_0, storeSize);
      t.sqWriteStoreData = GenerateStoreData(in.port_executedStoreData, in.port_executedStoreAddr_0);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 1 outputs:
    //   port_allocatedStoreQueuePtr_1
    //   inputs that become readable at this phase (3):
    //     port_allocateStoreQueue_0 port_allocateStoreQueue_1 port_executedStoreRegValid
      out.port_allocatedStoreQueuePtr_1 = allocatedPtr(q.tailPtr, in.port_allocateStoreQueue_0);
      t.pushCount = in.port_allocateStoreQueue_0 + in.port_allocateStoreQueue_1;
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
      // The distributed data RAM has no reset and writes on executeStore alone.
      if (in.port_executeStore) {
        auto& entry = d.storeQueueData.at(in.port_executedStoreQueuePtrByStore);
        entry.data = t.sqWriteStoreData;
        entry.condEnabled = in.port_executedStoreCondEnabled;
        entry.wordWE = t.executedStoreWordWE;
        entry.byteWE = t.executedStoreByteWE;
      }

      if (in.port_rst) {
        d.finished = 0;
        for (int i = 0; i < rsd_cfg::STORE_QUEUE_ENTRY_NUM; ++i) {
          auto& entry = d.storeQueue.at(i);
          entry.address = 0;
          entry.wordWE = 0;
          entry.byteWE = 0;
          // regValid and the data RAM intentionally retain their contents.
        }
      }
      else {
        if (in.port_executeStore) {
          auto& entry = d.storeQueue.at(in.port_executedStoreQueuePtrByStore);
          entry.regValid = in.port_executedStoreRegValid;
          entry.address = t.executedStoreAddr;
          entry.wordWE = t.executedStoreWordWE;
          entry.byteWE = t.executedStoreByteWE;
          if (in.port_executedStoreCondEnabled)
            d.finished |= 1u << in.port_executedStoreQueuePtrByStore;
          else
            d.finished &= ~(1u << in.port_executedStoreQueuePtrByStore);
        }
        // Allocation follows execution in the RTL, so it wins for finished.
        if (in.port_allocateStoreQueue_0)
          d.finished &= ~(1u << q.tailPtr);
        if (in.port_allocateStoreQueue_1)
          d.finished &= ~(1u << allocatedPtr(q.tailPtr, in.port_allocateStoreQueue_0));
      }

      // Queue.sv:322 Push takes priority over recovery; pop is independent.
      if (in.port_rst) {
        d.headPtr = 0;
        d.tailPtr = 0;
        d.curCount = 0;
      }
      else {
        if (in.port_releaseStoreQueueHead)
          d.headPtr = allocatedPtr(q.headPtr, in.port_releaseStoreQueueHeadEntryNum);

        if (t.pushCount != 0) {
          d.tailPtr = allocatedPtr(q.tailPtr, t.pushCount);
          d.curCount = q.curCount + t.pushCount;
        }
        else if (in.recovery_toRecoveryPhase) {
          const uint8_t roundedSetTailPtr = in.recovery_storeQueueRecoveryTailPtr < rsd_cfg::STORE_QUEUE_ENTRY_NUM ?
              in.recovery_storeQueueRecoveryTailPtr :
              in.recovery_storeQueueRecoveryTailPtr - rsd_cfg::STORE_QUEUE_ENTRY_NUM;
          d.tailPtr = roundedSetTailPtr;
          d.curCount = q.headPtr <= roundedSetTailPtr ?
              roundedSetTailPtr - q.headPtr :
              rsd_cfg::STORE_QUEUE_ENTRY_NUM + roundedSetTailPtr - q.headPtr;
        }
        if (in.port_releaseStoreQueueHead)
          d.curCount = d.curCount - in.port_releaseStoreQueueHeadEntryNum;
      }
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    ph_1(in, q, t, out);
    ph_2(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<StoreQueue::In, StoreQueue_In> && std::is_same_v<StoreQueue::Out, StoreQueue_Out> && StoreQueue::kFrameV3, "StoreQueue: the generated frame was changed");
