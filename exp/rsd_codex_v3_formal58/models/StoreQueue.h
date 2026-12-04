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
      using EntryMask = rsd_cfg::uint_for_t<rsd_cfg::STORE_QUEUE_ENTRY_NUM>;
      using ByteEnable = rsd_cfg::uint_for_t<rsd_cfg::DATA_BYTE_WIDTH>;
      using WordEnable = rsd_cfg::uint_for_t<rsd_cfg::LSQ_BLOCK_WORD_WIDTH>;
      using BlockData = rsd_cfg::uint_for_t<rsd_cfg::LSQ_BLOCK_WIDTH>;
      struct Access {
          uint32_t address{};
          WordEnable wordWE{};
          ByteEnable byteWE{};
      };
      struct StoreQueueDataEntry {
          BlockData data{};
          bool condEnabled{};
          WordEnable wordWE{};
          ByteEnable byteWE{};
      };

      unsigned headPtr{}, tailPtr{}, curCount{};
      EntryMask finished{}, regValid{};
      llmcpp::DArr<Access, rsd_cfg::STORE_QUEUE_ENTRY_NUM> storeQueue;
      llmcpp::DArr<StoreQueueDataEntry, rsd_cfg::STORE_QUEUE_ENTRY_NUM> storeQueueData;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool picked{};
      Q::Access executedStore{};
      Q::BlockData sqWriteStoreData{};
      unsigned allocatedStoreQueuePtr1{};
      unsigned pushCount{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // StoreQueue models the circular queue pointers, address picker, and data RAM.
    // State publishes status, phase 0 reads entries, phase 1 gates forwarding and
    // prepares store execution, and phase 2 computes allocation for the edge.
    static constexpr unsigned Size = rsd_cfg::STORE_QUEUE_ENTRY_NUM;
    static constexpr unsigned IndexMask =
        (1u << rsd_cfg::STORE_QUEUE_ENTRY_NUM_BIT_WIDTH) - 1;
    static constexpr unsigned CountMask = (IndexMask << 1) | 1;
    static constexpr unsigned IllegalMemMapType = 2;

    // Queue.sv:218 Advance at the RTL index width before rounding.
    LLMCPP_HELPER unsigned advance(unsigned ptr, unsigned count) {
        const unsigned next = (ptr + count) & IndexMask;
        return next >= Size ? next - Size : next;
    }

    // LoadStoreUnitTypes.sv:37 Derive the block address and access masks.
    LLMCPP_HELPER Q::Access decodeAccess(uint32_t addr, unsigned size) {
        const unsigned byteMask = (1u << rsd_cfg::DATA_BYTE_WIDTH) - 1;
        const unsigned wordMask = (1u << rsd_cfg::LSQ_BLOCK_WORD_WIDTH) - 1;
        const unsigned wordOffset =
            (addr & (rsd_cfg::LSQ_BLOCK_BYTE_WIDTH - 1)) >> rsd_cfg::DATA_BYTE_WIDTH_BIT_SIZE;
        const unsigned byteOffset = addr & (rsd_cfg::DATA_BYTE_WIDTH - 1);
        const unsigned wordEnable = size == 3 ? wordMask : 1;
        const unsigned byteEnable = size < 2 ? (1u << (1u << size)) - 1 : byteMask;
        Q::Access access;
        access.address = addr >> rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE;
        access.wordWE = (wordEnable << wordOffset) & wordMask;
        access.byteWE = (byteEnable << byteOffset) & byteMask;
        return access;
    }

    // Picker.sv:140 Select the youngest match in the interval [headPtr, loadTail).
    LLMCPP_HELPER unsigned pickStore(const Q& q, unsigned loadTail, const Q::Access& load) {
        const unsigned span = loadTail >= q.headPtr
            ? loadTail - q.headPtr : Size + loadTail - q.headPtr;
        unsigned pickedPtr = loadTail;
        unsigned youngest = 0;
        LLMCPP_FOR_EACH_BIT(i, Size, q.finished) {
            const unsigned age = (Size + i - q.headPtr) % Size;
            const auto& store = q.storeQueue[i];
            if (age < span && age >= youngest && store.address == load.address &&
                (store.wordWE & load.wordWE) && (store.byteWE & load.byteWE)) {
                pickedPtr = i;
                youngest = age;
            }
        }
        return pickedPtr;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   port_allocatedStoreQueuePtr_0 port_storeQueueAllocatable port_storeQueueCount port_storeQueueEmpty
    //   port_storeQueueHeadPtr recovery_storeQueueHeadPtr
    out.port_allocatedStoreQueuePtr_0 = q.tailPtr;
    out.port_storeQueueAllocatable = q.curCount <= Size - rsd_cfg::RENAME_WIDTH - 1;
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
    const unsigned retired = in.port_retiredStoreQueuePtr;
    const auto& headDataEntry = q.storeQueueData[retired];
    out.port_retiredStoreLSQ_BlockAddr = q.storeQueue[retired].address;
    out.port_retiredStoreData = headDataEntry.data;
    out.port_retiredStoreCondEnabled = headDataEntry.condEnabled;
    out.port_retiredStoreWordWE = headDataEntry.wordWE;
    out.port_retiredStoreByteWE = headDataEntry.byteWE;

    const auto load = decodeAccess(in.port_executedLoadAddr_0,
        StoreQueue_io::port_executedLoadMemAccessMode_t::size(in.port_executedLoadMemAccessMode_0));
    const unsigned loadTail = in.port_executedStoreQueuePtrByLoad;
    const unsigned pickedPtr = in.port_executedLoadMemMapType == IllegalMemMapType
        ? loadTail : pickStore(q, loadTail, load);
    t.picked = pickedPtr != loadTail;

    // On an empty pick, the RTL still reads the entry at the load pointer.
    out.port_forwardMiss = false;
    out.port_forwardedLoadData = 0;
    if (pickedPtr < Size) {
        const auto& store = q.storeQueue[pickedPtr];
        out.port_forwardMiss = !(q.regValid & (1ull << pickedPtr)) ||
            (load.wordWE & ~store.wordWE) || (load.byteWE & ~store.byteWE);
        out.port_forwardedLoadData = q.storeQueueData[pickedPtr].data;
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
    if (in.port_executeStore) {
        const auto addr = in.port_executedStoreAddr_0;
        t.executedStore = decodeAccess(addr,
            StoreQueue_io::port_executedStoreMemAccessMode_t::size(in.port_executedStoreMemAccessMode_0));
        const unsigned offset = addr & (rsd_cfg::LSQ_BLOCK_BYTE_WIDTH - 1);
        const Q::BlockData data = in.port_executedStoreData;
        t.sqWriteStoreData = data << (offset * rsd_cfg::BYTE_WIDTH);
    }
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 1 outputs:
    //   port_allocatedStoreQueuePtr_1
    //   inputs that become readable at this phase (3):
    //     port_allocateStoreQueue_0 port_allocateStoreQueue_1 port_executedStoreRegValid
    const unsigned ptr = q.tailPtr + in.port_allocateStoreQueue_0;
    t.allocatedStoreQueuePtr1 = ptr >= Size ? ptr - Size : ptr;
    t.pushCount = in.port_allocateStoreQueue_0 + in.port_allocateStoreQueue_1;
    out.port_allocatedStoreQueuePtr_1 = t.allocatedStoreQueuePtr1;
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
        d.headPtr = 0;
        d.tailPtr = 0;
        d.curCount = 0;
        d.finished = 0;
        for (unsigned i = 0; i < Size; ++i)
            d.storeQueue.set(i, {});
    } else {
        unsigned count = q.curCount;
        if (t.pushCount) {
            d.tailPtr = advance(q.tailPtr, t.pushCount);
            count += t.pushCount;
        } else if (in.recovery_toRecoveryPhase) {
            const unsigned recoveredTail = advance(in.recovery_storeQueueRecoveryTailPtr, 0);
            d.tailPtr = recoveredTail;
            count = (Size + recoveredTail - q.headPtr) % Size;
        }
        if (in.port_releaseStoreQueueHead) {
            const unsigned popCount = in.port_releaseStoreQueueHeadEntryNum;
            d.headPtr = advance(q.headPtr, popCount);
            count -= popCount;
        }
        d.curCount = count & CountMask;

        Q::EntryMask finished = q.finished;
        if (in.port_executeStore) {
            const unsigned ptr = in.port_executedStoreQueuePtrByStore;
            const uint64_t bit = 1ull << ptr;
            d.storeQueue.set(ptr, t.executedStore);
            d.regValid = (q.regValid & ~bit) | (in.port_executedStoreRegValid ? bit : 0);
            finished = (finished & ~bit) | (in.port_executedStoreCondEnabled ? bit : 0);
        }
        if (in.port_allocateStoreQueue_0)
            finished &= ~(1ull << q.tailPtr);
        if (in.port_allocateStoreQueue_1)
            finished &= ~(1ull << t.allocatedStoreQueuePtr1);
        d.finished = finished;
    }

    // Distributed RAM accepts writes even on an edge that resets the queue.
    if (in.port_executeStore) {
        d.storeQueueData.set(in.port_executedStoreQueuePtrByStore,
            {t.sqWriteStoreData, in.port_executedStoreCondEnabled != 0,
             t.executedStore.wordWE, t.executedStore.byteWE});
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
