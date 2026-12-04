// StoreCommitter model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module StoreCommitter, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/StoreCommitter_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/StoreCommitter_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/StoreCommitter_io.h"
struct StoreCommitter {
  using In = StoreCommitter_In; using Out = StoreCommitter_Out; using Care = StoreCommitter_Care; using Out_S = StoreCommitter_Out_S;
  using In_0 = StoreCommitter_In_0; using Out_0 = StoreCommitter_Out_0;
  using In_1 = StoreCommitter_In_1; using Out_1 = StoreCommitter_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      struct StgReg {
          rsd_cfg::uint_for_t<rsd_cfg::LSQ_BLOCK_WIDTH> data{};
          rsd_cfg::uint_for_t<rsd_cfg::LSQ_ADDR_MSB -
                              rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE> blockAddr{};
          rsd_cfg::uint_for_t<rsd_cfg::LSQ_BLOCK_WORD_WIDTH> wordWE{};
          rsd_cfg::uint_for_t<rsd_cfg::DATA_BYTE_WIDTH> byteWE{};
          bool valid{};
          bool condEnabled{};
          bool isIO{};
          bool isUncachable{};
      };
      StgReg tagStagePipeReg{};
      StgReg dataStagePipeReg{};
      rsd_cfg::uint_for_t<rsd_cfg::STORE_QUEUE_ENTRY_NUM_BIT_WIDTH + 1> unfinishedStoreNum{};
      rsd_cfg::uint_for_t<rsd_cfg::MSHR_NUM_BIT_WIDTH> storeMSHRID{};
      bool headStoreHasAllocatedMSHRPipeReg{};
      bool phase{};  // PHASE_RECOVER when set.
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stallStoreTagStage{};
      bool isIO{};
      bool isUncachable{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // StoreCommitter.sv: state emits data-stage outputs, ph_0 resolves the
    // tag stall and SQ pointer, and ph_1 drives the cache write interface.
    using PhyAddr = StoreCommitter_io::port_dcWriteAddr_t;

    // LoadStoreUnitTypes.sv:49 Expand the packed block address.
    LLMCPP_HELPER auto LSQ_ToFullAddrFromBlockAddr(decltype(Q::StgReg::blockAddr) blockAddr) {
        decltype(Out_1::port_dcWriteAddr) addr = blockAddr;
        return addr << rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE;
    }

    // LoadStoreUnitTypes.sv:124 Select the first enabled word, defaulting to word zero.
    LLMCPP_HELPER unsigned FirstEnabledWord(decltype(Q::StgReg::wordWE) wordWE) {
        if constexpr (rsd_cfg::LSQ_BLOCK_WORD_WIDTH == 1) {
            return 0;
        }
        LLMCPP_FOR_EACH_BIT(i, rsd_cfg::LSQ_BLOCK_WORD_WIDTH, wordWE) {
            return i;
        }
        return 0;
    }

    // StoreCommitter.sv:122 Expand the block byte enables into the addressed line slice.
    LLMCPP_HELPER auto GenerateDCacheWriteEnable(
        decltype(Q::StgReg::wordWE) wordWE, decltype(Q::StgReg::byteWE) byteWE,
        decltype(Q::StgReg::blockAddr) blockAddr) {
        using namespace rsd_cfg;
        constexpr unsigned blocksPerLine = DCACHE_LINE_BYTE_NUM / LSQ_BLOCK_BYTE_WIDTH;
        decltype(Out_1::port_dcWriteByteWE) enables{};
        const unsigned offset = (blockAddr % blocksPerLine) * LSQ_BLOCK_BYTE_WIDTH;
        LLMCPP_FOR_EACH_BIT(i, LSQ_BLOCK_WORD_WIDTH, wordWE) {
            sv::put(enables, offset + i * DATA_BYTE_WIDTH, DATA_BYTE_WIDTH, byteWE);
        }
        return enables;
    }

    // StoreCommitter.sv:147 Replicate the store block across the cache line.
    LLMCPP_HELPER auto GenerateDCacheLine(decltype(Q::StgReg::data) data) {
        using namespace rsd_cfg;
        decltype(Out_1::port_dcWriteData) line{};
        for (unsigned bit = 0; bit < DCACHE_LINE_BIT_WIDTH; bit += LSQ_BLOCK_WIDTH) {
            sv::put(line, bit, LSQ_BLOCK_WIDTH, data);
        }
        return line;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   ioUnit_ioWE ioUnit_ioWriteAddrIn ioUnit_ioWriteDataIn port_busyInRecovery port_releaseStoreQueueHead
    //   port_releaseStoreQueueHeadEntryNum
    const auto& data = q.dataStagePipeReg;
    const unsigned word = FirstEnabledWord(data.wordWE);
    out.ioUnit_ioWE = data.valid && data.condEnabled && data.isIO;
    out.ioUnit_ioWriteAddrIn = LSQ_ToFullAddrFromBlockAddr(data.blockAddr) +
                              word * rsd_cfg::DATA_BYTE_WIDTH;
    out.ioUnit_ioWriteDataIn = data.data >> (word * rsd_cfg::DATA_WIDTH);
    out.port_busyInRecovery = q.phase;
    out.port_releaseStoreQueueHead = data.valid;
    out.port_releaseStoreQueueHeadEntryNum = data.valid;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   perfCounter_storeMiss port_retiredStoreQueuePtr
    //   inputs that become readable at this phase (12):
    //     port_allocatable port_dcWriteBusy port_dcWriteHit port_mshrPhase_0 port_mshrPhase_1 port_rst
    //     port_storeHasAllocatedMSHR port_storeMSHRID port_storeQueueCount port_storeQueueEmpty
    //     port_storeQueueHeadPtr recovery_toRecoveryPhase
    using namespace rsd_cfg;
    const auto& tag = q.tagStagePipeReg;
    unsigned ptr = sv::bits(in.port_storeQueueHeadPtr + tag.valid + q.dataStagePipeReg.valid,
                            0, STORE_QUEUE_ENTRY_NUM_BIT_WIDTH);
    if (ptr >= STORE_QUEUE_ENTRY_NUM) {
        ptr -= STORE_QUEUE_ENTRY_NUM;
    }
    out.port_retiredStoreQueuePtr = ptr;

    bool finishWriteBack = false;
    t.stallStoreTagStage = false;
    if (tag.valid && tag.condEnabled && !tag.isIO) {
        if (q.headStoreHasAllocatedMSHRPipeReg) {
            constexpr unsigned MSHR_PHASE_MISS_WRITE_CACHE_REQUEST = 17;
            const auto mshrPhase = q.storeMSHRID ? in.port_mshrPhase_1 : in.port_mshrPhase_0;
            finishWriteBack = mshrPhase > MSHR_PHASE_MISS_WRITE_CACHE_REQUEST;
            t.stallStoreTagStage = !finishWriteBack;
        } else {
            t.stallStoreTagStage = !in.port_dcWriteHit;
        }
    }
    out.perfCounter_storeMiss = finishWriteBack;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 5 outputs:
    //   port_dcWriteAddr port_dcWriteByteWE port_dcWriteData port_dcWriteReq port_dcWriteUncachable
    //   inputs that become readable at this phase (7):
    //     port_commitStore port_commitStoreNum port_retiredStoreByteWE port_retiredStoreCondEnabled
    //     port_retiredStoreData port_retiredStoreLSQ_BlockAddr port_retiredStoreWordWE
    const auto& tag = q.tagStagePipeReg;
    const auto retiredAddr = LSQ_ToFullAddrFromBlockAddr(in.port_retiredStoreLSQ_BlockAddr);
    const auto retiredWordAddr = retiredAddr +
        FirstEnabledWord(in.port_retiredStoreWordWE) * rsd_cfg::DATA_BYTE_WIDTH;
    t.isIO = PhyAddr::isIO(retiredWordAddr);
    t.isUncachable = PhyAddr::isUncachable(retiredWordAddr);

    // The tag stage retries its cache access while it owns the write port.
    const bool stalled = t.stallStoreTagStage;
    out.port_dcWriteReq = stalled
        ? tag.condEnabled && !q.headStoreHasAllocatedMSHRPipeReg
        : q.unfinishedStoreNum && in.port_retiredStoreCondEnabled && !t.isIO;
    out.port_dcWriteAddr = stalled ? LSQ_ToFullAddrFromBlockAddr(tag.blockAddr) : retiredAddr;
    out.port_dcWriteData = GenerateDCacheLine(stalled ? tag.data : in.port_retiredStoreData);
    out.port_dcWriteByteWE = GenerateDCacheWriteEnable(
        stalled ? tag.wordWE : in.port_retiredStoreWordWE,
        stalled ? tag.byteWE : in.port_retiredStoreByteWE,
        stalled ? tag.blockAddr : in.port_retiredStoreLSQ_BlockAddr);
    out.port_dcWriteUncachable = stalled ? tag.isUncachable : t.isUncachable;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
        d = {};
        return;
    }

    d.phase = in.recovery_toRecoveryPhase;
    d.dataStagePipeReg = q.tagStagePipeReg;
    d.dataStagePipeReg.valid = q.tagStagePipeReg.valid && !t.stallStoreTagStage;

    unsigned unfinished = q.unfinishedStoreNum;
    if (in.port_commitStore) {
        unfinished += in.port_commitStoreNum;
    }
    if (!t.stallStoreTagStage) {
        d.headStoreHasAllocatedMSHRPipeReg = false;
        d.tagStagePipeReg = {};
        if (q.unfinishedStoreNum) {
            auto& tag = d.tagStagePipeReg;
            tag.valid = !in.port_retiredStoreCondEnabled || t.isIO || in.port_dcWriteReqAck;
            tag.condEnabled = in.port_retiredStoreCondEnabled;
            tag.data = in.port_retiredStoreData;
            tag.blockAddr = in.port_retiredStoreLSQ_BlockAddr;
            tag.wordWE = in.port_retiredStoreWordWE;
            tag.byteWE = in.port_retiredStoreByteWE;
            tag.isIO = t.isIO;
            tag.isUncachable = t.isUncachable;
            unfinished -= tag.valid;
        }
    } else if (in.port_storeHasAllocatedMSHR) {
        d.headStoreHasAllocatedMSHRPipeReg = true;
    }
    if (in.port_storeHasAllocatedMSHR) {
        d.storeMSHRID = in.port_storeMSHRID;
    }
    d.unfinishedStoreNum = sv::bits(unfinished, 0, rsd_cfg::STORE_QUEUE_ENTRY_NUM_BIT_WIDTH + 1);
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
static_assert(std::is_same_v<StoreCommitter::In, StoreCommitter_In> && std::is_same_v<StoreCommitter::Out, StoreCommitter_Out> && StoreCommitter::kFrameV3, "StoreCommitter: the generated frame was changed");
