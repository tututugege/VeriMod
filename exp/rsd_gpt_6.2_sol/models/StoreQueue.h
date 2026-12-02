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
      using StoreQueueIndexPath = rsd_cfg::uint_for_t<rsd_cfg::STORE_QUEUE_ENTRY_NUM_BIT_WIDTH>;
      using StoreQueueCountPath = rsd_cfg::uint_for_t<rsd_cfg::STORE_QUEUE_ENTRY_NUM_BIT_WIDTH + 1>;
      using StoreQueueOneHotPath = rsd_cfg::uint_for_t<rsd_cfg::STORE_QUEUE_ENTRY_NUM>;
      StoreQueueIndexPath regHead{}, regTail{};
      StoreQueueCountPath regCount{};
      StoreQueueOneHotPath finished{}, regValid{};
      llmcpp::DArr<rsd::StoreQueueAddrEntry, rsd_cfg::STORE_QUEUE_ENTRY_NUM> storeQueue;
      llmcpp::DArr<rsd::StoreQueueDataEntry, rsd_cfg::STORE_QUEUE_ENTRY_NUM> storeQueueData;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool picked{};
      Q::StoreQueueIndexPath allocatedStoreQueuePtr_1{};
      rsd::StoreQueueDataEntry sqWriteData{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // StoreQueue and its pointer controller, circular picker and distributed RAM.
    // state exposes queue status; ph_0 reads retirement and forwarding ports;
    // ph_1 gates forwarding and prepares the RAM write; ph_2 assigns the second rename slot.
    static constexpr unsigned STORE_QUEUE_ENTRY_NUM = rsd_cfg::STORE_QUEUE_ENTRY_NUM;
    static constexpr unsigned MMT_ILLEGAL = 2;
    static constexpr unsigned MEM_ACCESS_SIZE_BYTE = 0;
    static constexpr unsigned MEM_ACCESS_SIZE_HALF_WORD = 1;
    static constexpr unsigned MEM_ACCESS_SIZE_VEC = 3;
    static constexpr unsigned LSQ_BLOCK_OFFSET_MASK = rsd_cfg::LSQ_BLOCK_BYTE_WIDTH - 1;
    static constexpr uint64_t LSQ_WORD_ENABLE_MASK = (uint64_t{1} << rsd_cfg::LSQ_BLOCK_WORD_WIDTH) - 1;
    static constexpr uint64_t LSQ_BYTE_ENABLE_MASK = (uint64_t{1} << rsd_cfg::DATA_BYTE_WIDTH) - 1;
    using BlockData = decltype(rsd::StoreQueueDataEntry::data);

    // LoadStoreUnit/StoreQueue.sv:26 Align the scalar; vector data is unused in RTL.
    LLMCPP_HELPER BlockData GenerateStoreData(BlockData data, uint64_t addr) {
        const auto shift = (addr & LSQ_BLOCK_OFFSET_MASK) * rsd_cfg::BYTE_WIDTH;
        return sv::bits(llmcpp::u128{data} << shift, 0, rsd_cfg::LSQ_BLOCK_WIDTH);
    }

    // Primitives/Queue.sv:276 Advance index registers at their RTL width.
    LLMCPP_HELPER unsigned AdvanceQueuePtr(unsigned ptr, unsigned step) {
        constexpr unsigned indexMask = (1u << rsd_cfg::STORE_QUEUE_ENTRY_NUM_BIT_WIDTH) - 1;
        const unsigned nextPtr = (ptr + step) & indexMask;
        return nextPtr >= STORE_QUEUE_ENTRY_NUM ? nextPtr - STORE_QUEUE_ENTRY_NUM : nextPtr;
    }

    // LoadStoreUnit/StoreQueue.sv:73 Allocate from the current tail, not the recovered tail.
    LLMCPP_HELPER unsigned AllocatedStoreQueuePtr(unsigned tailPtr, unsigned pushCount) {
        const unsigned ptr = tailPtr + pushCount;
        return ptr >= STORE_QUEUE_ENTRY_NUM ? ptr - STORE_QUEUE_ENTRY_NUM : ptr;
    }

    // LoadStoreUnit/LoadStoreUnitTypes.sv:37,78,102 Block comparison and access masks.
    LLMCPP_HELPER uint64_t LSQ_ToBlockAddr(uint64_t addr) {
        return sv::bits(addr, rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE,
                            rsd_cfg::LSQ_ADDR_MSB - rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE);
    }

    LLMCPP_HELPER uint64_t LSQ_ToBlockWordEnable(uint64_t addr, unsigned size) {
        const auto word = (addr & LSQ_BLOCK_OFFSET_MASK) / rsd_cfg::DATA_BYTE_WIDTH;
        const auto enable = size == MEM_ACCESS_SIZE_VEC ? LSQ_WORD_ENABLE_MASK : 1;
        return (enable << word) & LSQ_WORD_ENABLE_MASK;
    }

    LLMCPP_HELPER uint64_t LSQ_ToWordByteEnable(uint64_t addr, unsigned size) {
        const auto offset = addr & (rsd_cfg::DATA_BYTE_WIDTH - 1);
        const auto enable = size == MEM_ACCESS_SIZE_BYTE ? 1 :
            size == MEM_ACCESS_SIZE_HALF_WORD ? 3 : LSQ_BYTE_ENABLE_MASK;
        return (enable << offset) & LSQ_BYTE_ENABLE_MASK;
    }

    // Primitives/Picker.sv:133 Test finished stores in [head, tail), youngest first.
    LLMCPP_HELPER unsigned CircularRangePicker(const Q& q, unsigned tail, uint64_t addr,
                                               uint64_t wordRE, uint64_t byteRE) {
        const uint64_t headMask = (uint64_t{1} << q.regHead) - 1;
        const uint64_t tailMask = (uint64_t{1} << tail) - 1;
        const auto rangeMask = tail >= q.regHead ? tailMask & ~headMask : tailMask | ~headMask;
        for (auto requests = q.finished & rangeMask; requests;) {
            const auto belowTail = requests & tailMask;
            const unsigned ptr = sizeof(uint64_t) * rsd_cfg::BYTE_WIDTH - 1 -
                __builtin_clzll(belowTail ? belowTail : requests);
            const auto& entry = q.storeQueue[ptr];
            if (entry.address == addr && (entry.wordWE & wordRE) && (entry.byteWE & byteRE))
                return ptr;
            requests &= ~(uint64_t{1} << ptr);
        }
        return tail;
    }

    // LoadStoreUnit/StoreQueue.sv:244 Read by retirement pointer, not the queue head.
    LLMCPP_HELPER void ReadRetiredStore(const In_0& in, const Q& q, Out_0& out) {
        const unsigned ptr = in.port_retiredStoreQueuePtr;
        const auto& headDataEntry = q.storeQueueData[ptr];
        out.port_retiredStoreLSQ_BlockAddr = q.storeQueue[ptr].address;
        out.port_retiredStoreData = headDataEntry.data;
        out.port_retiredStoreCondEnabled = headDataEntry.condEnabled;
        out.port_retiredStoreWordWE = headDataEntry.wordWE;
        out.port_retiredStoreByteWE = headDataEntry.byteWE;
    }

    // LoadStoreUnit/StoreQueue.sv:266 Read even on no pick: RTL uses the load's tail then.
    LLMCPP_HELPER void ForwardLoad(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
        const auto addr = in.port_executedLoadAddr_0;
        const auto size = StoreQueue_io::port_executedLoadMemAccessMode_t::size(in.port_executedLoadMemAccessMode_0);
        const auto wordRE = LSQ_ToBlockWordEnable(addr, size);
        const auto byteRE = LSQ_ToWordByteEnable(addr, size);
        const unsigned tail = in.port_executedStoreQueuePtrByLoad;
        const unsigned pickedPtr = in.port_executedLoadMemMapType == MMT_ILLEGAL ? tail :
            CircularRangePicker(q, tail, LSQ_ToBlockAddr(addr), wordRE, byteRE);
        t.picked = pickedPtr != tail;
        out.port_forwardMiss = false;
        out.port_forwardedLoadData = 0;
        if (pickedPtr < STORE_QUEUE_ENTRY_NUM) {
            const auto& entry = q.storeQueue[pickedPtr];
            out.port_forwardMiss = !(q.regValid & (uint64_t{1} << pickedPtr)) ||
                (wordRE & ~uint64_t{entry.wordWE}) || (byteRE & ~uint64_t{entry.byteWE});
            out.port_forwardedLoadData = q.storeQueueData[pickedPtr].data;
        }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   port_allocatedStoreQueuePtr_0 port_storeQueueAllocatable port_storeQueueCount port_storeQueueEmpty
    //   port_storeQueueHeadPtr recovery_storeQueueHeadPtr
    out.port_allocatedStoreQueuePtr_0 = AllocatedStoreQueuePtr(q.regTail, 0);
    out.port_storeQueueAllocatable = q.regCount <= STORE_QUEUE_ENTRY_NUM - rsd_cfg::RENAME_WIDTH - 1;
    out.port_storeQueueCount = q.regCount;
    out.port_storeQueueEmpty = q.regCount == 0;
    out.port_storeQueueHeadPtr = q.regHead;
    out.recovery_storeQueueHeadPtr = q.regHead;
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
    ReadRetiredStore(in, q, out);
    ForwardLoad(in, q, t, out);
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

    // LoadStoreUnit/StoreQueue.sv:221 Prepare the RAM write for the clock edge.
    if (in.port_executeStore) {
        const auto addr = in.port_executedStoreAddr_0;
        const auto size = StoreQueue_io::port_executedStoreMemAccessMode_t::size(in.port_executedStoreMemAccessMode_0);
        t.sqWriteData.data = GenerateStoreData(in.port_executedStoreData, addr);
        t.sqWriteData.condEnabled = in.port_executedStoreCondEnabled;
        t.sqWriteData.wordWE = LSQ_ToBlockWordEnable(addr, size);
        t.sqWriteData.byteWE = LSQ_ToWordByteEnable(addr, size);
    }
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 1 outputs:
    //   port_allocatedStoreQueuePtr_1
    //   inputs that become readable at this phase (3):
    //     port_allocateStoreQueue_0 port_allocateStoreQueue_1 port_executedStoreRegValid
    t.allocatedStoreQueuePtr_1 = AllocatedStoreQueuePtr(q.regTail, in.port_allocateStoreQueue_0);
    out.port_allocatedStoreQueuePtr_1 = t.allocatedStoreQueuePtr_1;
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // Primitives/RAM.sv:570 The distributed RAM writes independently of reset.
    const unsigned writePtr = in.port_executedStoreQueuePtrByStore;
    if (in.port_executeStore && writePtr < STORE_QUEUE_ENTRY_NUM)
        d.storeQueueData.at(writePtr) = t.sqWriteData;

    if (in.port_rst) {
        d.regHead = 0;
        d.regTail = 0;
        d.regCount = 0;
        d.finished = 0;
        // LoadStoreUnit/StoreQueue.sv:113 Reset leaves regValid and the data RAM intact.
        for (unsigned ptr = 0; ptr < STORE_QUEUE_ENTRY_NUM; ++ptr)
            d.storeQueue.at(ptr) = {};
        return;
    }

    // Primitives/Queue.sv:276 Push beats recovery; pop is independent of both.
    const unsigned pushCount = in.port_allocateStoreQueue_0 + in.port_allocateStoreQueue_1;
    unsigned nextCount = q.regCount;
    if (pushCount) {
        d.regTail = AdvanceQueuePtr(q.regTail, pushCount);
        nextCount += pushCount;
    } else if (in.recovery_toRecoveryPhase) {
        const unsigned recoveryTail = AdvanceQueuePtr(in.recovery_storeQueueRecoveryTailPtr, 0);
        d.regTail = recoveryTail;
        nextCount = (recoveryTail >= q.regHead ? 0 : STORE_QUEUE_ENTRY_NUM) + recoveryTail - q.regHead;
    }
    if (in.port_releaseStoreQueueHead) {
        const unsigned popCount = in.port_releaseStoreQueueHeadEntryNum;
        d.regHead = AdvanceQueuePtr(q.regHead, popCount);
        nextCount -= popCount;
    }
    d.regCount = sv::bits(nextCount, 0, rsd_cfg::STORE_QUEUE_ENTRY_NUM_BIT_WIDTH + 1);

    // LoadStoreUnit/StoreQueue.sv:113 Allocate after execution so finished clears on a collision.
    auto finished = q.finished;
    if (in.port_executeStore && writePtr < STORE_QUEUE_ENTRY_NUM) {
        const auto bit = uint64_t{1} << writePtr;
        auto& entry = d.storeQueue.at(writePtr);
        entry.address = LSQ_ToBlockAddr(in.port_executedStoreAddr_0);
        entry.wordWE = t.sqWriteData.wordWE;
        entry.byteWE = t.sqWriteData.byteWE;
        d.regValid = in.port_executedStoreRegValid ? q.regValid | bit : q.regValid & ~bit;
        finished = t.sqWriteData.condEnabled ? finished | bit : finished & ~bit;
    }
    if (in.port_allocateStoreQueue_0)
        finished &= ~(uint64_t{1} << AllocatedStoreQueuePtr(q.regTail, 0));
    if (in.port_allocateStoreQueue_1)
        finished &= ~(uint64_t{1} << t.allocatedStoreQueuePtr_1);
    d.finished = finished;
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
