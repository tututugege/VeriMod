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
        bool valid{};
        bool condEnabled{};
        std::remove_cvref_t<decltype(In::port_retiredStoreData)> data{};
        std::remove_cvref_t<decltype(In::port_retiredStoreLSQ_BlockAddr)> blockAddr{};
        std::remove_cvref_t<decltype(In::port_retiredStoreWordWE)> wordWE{};
        std::remove_cvref_t<decltype(In::port_retiredStoreByteWE)> byteWE{};
        bool isIO{};
        bool isUncachable{};
      };
      enum Phase { PHASE_COMMIT, PHASE_RECOVER };
      Phase phase = PHASE_COMMIT;
      rsd_cfg::uint_for_t<rsd_cfg::STORE_QUEUE_ENTRY_NUM_BIT_WIDTH + 1> unfinishedStoreNum{};
      StgReg tagStagePipeReg{};
      StgReg dataStagePipeReg{};
      bool headStoreHasAllocatedMSHRPipeReg{};
      rsd_cfg::uint_for_t<rsd_cfg::MSHR_NUM_BIT_WIDTH> storeMSHRID{};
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
    // StoreCommitter.sv: state emits Data-stage release and IO; ph_0 resolves
    // Tag-stage stalls and the SQ read index; ph_1 drives the cache request.
    using StgReg = Q::StgReg;
    using PhyAddrPath = rsd_cfg::uint_for_t<rsd_cfg::PHY_ADDR_WIDTH>;
    using PhyAddr = rsd::pk::PhyAddrPath;

    // LoadStoreUnitTypes.sv:41,124,137 block-to-word address and payload selection.
    LLMCPP_HELPER PhyAddrPath LSQ_ToFullAddrFromBlockAddr(decltype(StgReg::blockAddr) blockAddr) {
      return uint64_t{blockAddr} << rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE;
    }

    LLMCPP_HELPER unsigned LSQ_FirstEnabledWord(decltype(StgReg::wordWE) wordWE) {
      return rsd_cfg::LSQ_BLOCK_WORD_WIDTH > 1 && wordWE ? __builtin_ctzll(wordWE) : 0;
    }

    LLMCPP_HELPER PhyAddrPath LSQ_ToFullPhyAddrFromBlockAddrAndWordWE(
        decltype(StgReg::blockAddr) blockAddr, decltype(StgReg::wordWE) wordWE) {
      return LSQ_ToFullAddrFromBlockAddr(blockAddr) +
             LSQ_FirstEnabledWord(wordWE) * rsd_cfg::DATA_BYTE_WIDTH;
    }

    // StoreCommitter.sv:49 recovery lasts one cycle unless requested again.
    LLMCPP_HELPER Q::Phase nextPhase(const In& in) {
      return in.recovery_toRecoveryPhase ? Q::PHASE_RECOVER : Q::PHASE_COMMIT;
    }

    // StoreCommitter.sv:128 expand the word mask into the addressed cache-line sector.
    template <class ByteEnable>
    LLMCPP_HELPER void GenerateDCacheWriteEnable(ByteEnable& ret, decltype(StgReg::wordWE) wordWE,
        decltype(StgReg::byteWE) byteWE, decltype(StgReg::blockAddr) blockAddr) {
      using namespace rsd_cfg;
      const unsigned sector = sv::bits(blockAddr, 0,
          DCACHE_LINE_BYTE_NUM_BIT_WIDTH - LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE);
      ret = {};
      for (unsigned words = wordWE; words; words &= words - 1) {
        const unsigned word = __builtin_ctz(words);
        sv::put(ret, sector * LSQ_BLOCK_BYTE_WIDTH + word * DATA_BYTE_WIDTH, DATA_BYTE_WIDTH, byteWE);
      }
    }

    // StoreCommitter.sv:152 duplicate the store data; byte enables select the written bytes.
    template <class Line>
    LLMCPP_HELPER void GenerateDCacheLine(Line& line, const decltype(StgReg::data)& data) {
      using namespace rsd_cfg;
      line = {};
      for (int base = 0; base < DCACHE_LINE_BIT_WIDTH; base += LSQ_BLOCK_WIDTH) {
        for (int bit = 0; bit < LSQ_BLOCK_WIDTH; bit += 64) {
          const int width = LSQ_BLOCK_WIDTH - bit < 64 ? LSQ_BLOCK_WIDTH - bit : 64;
          sv::put(line, base + bit, width, sv::bits(data, bit, width));
        }
      }
    }

    // StoreCommitter.sv:184 SQ stage: skip entries already in the two pipeline stages.
    LLMCPP_HELPER unsigned retiredStoreQueuePtr(const In_0& in, const Q& q) {
      using namespace rsd_cfg;
      const unsigned ptr = sv::bits(in.port_storeQueueHeadPtr + q.tagStagePipeReg.valid +
          q.dataStagePipeReg.valid, 0, STORE_QUEUE_ENTRY_NUM_BIT_WIDTH);
      return ptr >= STORE_QUEUE_ENTRY_NUM ? ptr - STORE_QUEUE_ENTRY_NUM : ptr;
    }

    // StoreCommitter.sv:201 select the new SQ entry or retry the stalled Tag-stage store.
    LLMCPP_HELPER void SQStage(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
      if (t.stallStoreTagStage) {
        const auto& tag = q.tagStagePipeReg;
        out.port_dcWriteReq = !q.headStoreHasAllocatedMSHRPipeReg && tag.condEnabled;
        out.port_dcWriteAddr = LSQ_ToFullAddrFromBlockAddr(tag.blockAddr);
        out.port_dcWriteUncachable = tag.isUncachable;
        GenerateDCacheLine(out.port_dcWriteData, tag.data);
        GenerateDCacheWriteEnable(out.port_dcWriteByteWE, tag.wordWE, tag.byteWE, tag.blockAddr);
      } else {
        const auto blockAddr = in.port_retiredStoreLSQ_BlockAddr;
        const auto wordWE = in.port_retiredStoreWordWE;
        const auto phyAddr = LSQ_ToFullPhyAddrFromBlockAddrAndWordWE(blockAddr, wordWE);
        t.isIO = PhyAddr::isIO(phyAddr);
        t.isUncachable = PhyAddr::isUncachable(phyAddr);
        out.port_dcWriteReq = q.unfinishedStoreNum && in.port_retiredStoreCondEnabled && !t.isIO;
        out.port_dcWriteAddr = LSQ_ToFullAddrFromBlockAddr(blockAddr);
        out.port_dcWriteUncachable = t.isUncachable;
        GenerateDCacheLine(out.port_dcWriteData, in.port_retiredStoreData);
        GenerateDCacheWriteEnable(out.port_dcWriteByteWE, wordWE, in.port_retiredStoreByteWE, blockAddr);
      }
    }

    // StoreCommitter.sv:287 Tag stage: wait for a hit or for the allocated MSHR to write back.
    LLMCPP_HELPER void TagStage(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
      constexpr unsigned MSHR_PHASE_MISS_WRITE_CACHE_REQUEST = 17;
      const auto& tag = q.tagStagePipeReg;
      bool finishWriteBack = false;
      t.stallStoreTagStage = false;
      if (tag.valid && tag.condEnabled && !tag.isIO) {
        if (q.headStoreHasAllocatedMSHRPipeReg) {
          const auto mshrPhase = q.storeMSHRID == 0 ? in.port_mshrPhase_0 : in.port_mshrPhase_1;
          finishWriteBack = mshrPhase > MSHR_PHASE_MISS_WRITE_CACHE_REQUEST;
          t.stallStoreTagStage = !finishWriteBack;
        } else {
          t.stallStoreTagStage = !in.port_dcWriteHit;
        }
      }
      out.perfCounter_storeMiss = finishWriteBack;
    }

    // StoreCommitter.sv:328 Data stage: retire the store and send any enabled IO write.
    LLMCPP_HELPER void DataStage(const Q& q, Out_S& out) {
      const auto& data = q.dataStagePipeReg;
      out.ioUnit_ioWE = data.valid && data.condEnabled && data.isIO;
      out.ioUnit_ioWriteDataIn = sv::bits(data.data,
          LSQ_FirstEnabledWord(data.wordWE) * rsd_cfg::DATA_WIDTH, rsd_cfg::DATA_WIDTH);
      out.ioUnit_ioWriteAddrIn = LSQ_ToFullPhyAddrFromBlockAddrAndWordWE(data.blockAddr, data.wordWE);
      out.port_releaseStoreQueueHead = data.valid;
      out.port_releaseStoreQueueHeadEntryNum = data.valid;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   ioUnit_ioWE ioUnit_ioWriteAddrIn ioUnit_ioWriteDataIn port_busyInRecovery port_releaseStoreQueueHead
    //   port_releaseStoreQueueHeadEntryNum
    out.port_busyInRecovery = q.phase == Q::PHASE_RECOVER;
    DataStage(q, out);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   perfCounter_storeMiss port_retiredStoreQueuePtr
    //   inputs that become readable at this phase (12):
    //     port_allocatable port_dcWriteBusy port_dcWriteHit port_mshrPhase_0 port_mshrPhase_1 port_rst
    //     port_storeHasAllocatedMSHR port_storeMSHRID port_storeQueueCount port_storeQueueEmpty
    //     port_storeQueueHeadPtr recovery_toRecoveryPhase
    out.port_retiredStoreQueuePtr = retiredStoreQueuePtr(in, q);
    TagStage(in, q, t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 5 outputs:
    //   port_dcWriteAddr port_dcWriteByteWE port_dcWriteData port_dcWriteReq port_dcWriteUncachable
    //   inputs that become readable at this phase (7):
    //     port_commitStore port_commitStoreNum port_retiredStoreByteWE port_retiredStoreCondEnabled
    //     port_retiredStoreData port_retiredStoreLSQ_BlockAddr port_retiredStoreWordWE
    SQStage(in, q, t, out);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      d.phase = Q::PHASE_COMMIT;
      d.unfinishedStoreNum = 0;
      d.tagStagePipeReg = {};
      d.dataStagePipeReg = {};
      d.headStoreHasAllocatedMSHRPipeReg = false;
      d.storeMSHRID = 0;
      return;
    }

    d.phase = nextPhase(in);
    d.dataStagePipeReg = q.tagStagePipeReg;
    d.dataStagePipeReg.valid = q.tagStagePipeReg.valid && !t.stallStoreTagStage;

    unsigned nextUnfinishedStoreNum = q.unfinishedStoreNum;
    if (in.port_commitStore) {
      nextUnfinishedStoreNum += in.port_commitStoreNum;
    }

    if (t.stallStoreTagStage) {
      if (!q.headStoreHasAllocatedMSHRPipeReg) {
        d.headStoreHasAllocatedMSHRPipeReg = in.port_storeHasAllocatedMSHR;
      }
    } else {
      d.headStoreHasAllocatedMSHRPipeReg = false;
      if (q.unfinishedStoreNum == 0) {
        d.tagStagePipeReg = {};
      } else {
        // IO and disabled stores bypass the cache. A cache store enters on ACK.
        const bool valid = !in.port_retiredStoreCondEnabled || t.isIO || in.port_dcWriteReqAck;
        d.tagStagePipeReg = {valid, in.port_retiredStoreCondEnabled != 0,
            in.port_retiredStoreData, in.port_retiredStoreLSQ_BlockAddr,
            in.port_retiredStoreWordWE, in.port_retiredStoreByteWE, t.isIO, t.isUncachable};
        nextUnfinishedStoreNum -= valid;
      }
    }
    d.unfinishedStoreNum = sv::bits(nextUnfinishedStoreNum, 0,
        rsd_cfg::STORE_QUEUE_ENTRY_NUM_BIT_WIDTH + 1);

    if (in.port_storeHasAllocatedMSHR) {
      d.storeMSHRID = in.port_storeMSHRID;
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
static_assert(std::is_same_v<StoreCommitter::In, StoreCommitter_In> && std::is_same_v<StoreCommitter::Out, StoreCommitter_Out> && StoreCommitter::kFrameV3, "StoreCommitter: the generated frame was changed");
