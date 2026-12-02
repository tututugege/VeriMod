// DCache model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module DCache, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/DCache_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/DCache_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/DCache_io.h"
struct DCache {
  using In = DCache_In; using Out = DCache_Out; using Care = DCache_Care; using Out_S = DCache_Out_S;
  using In_0 = DCache_In_0; using Out_0 = DCache_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using MuxIn = rsd::DCachePortMultiplexerIn;
      using MuxTagOut = rsd::DCachePortMultiplexerTagOut;
      using MuxDataOut = rsd::DCachePortMultiplexerDataOut;
      using MSHR = rsd::MissStatusHandlingRegister;

      // DCacheController and the LSU request pipeline.
      uint8_t regPhase{};
      uint32_t dcReadAddrRegTagStg{};
      uint8_t dcReadReqReg{}, lsuCacheGrtReg{};
      uint8_t dcReadUncachableReg{}, dcReadActiveListPtrReg{};
      uint8_t dcWriteReqReg{}, dcWriteUncachableReg{};
      uint32_t dcWriteAddrReg{};

      // DCacheArrayPortMultiplexer pipeline registers.
      llmcpp::DArr<llmcpp::u128, rsd_cfg::DCACHE_ARRAY_PORT_NUM> muxInReg{};
      llmcpp::DArr<uint8_t, rsd_cfg::DCACHE_MUX_PORT_NUM> portOutRegTagStg{};
      llmcpp::DArr<uint8_t, rsd_cfg::DCACHE_MUX_PORT_NUM> portOutRegDataStg{};

      // DCacheMissHandler entries.
      llmcpp::DArr<MSHR, rsd_cfg::MSHR_NUM> mshr{};

      // DCacheArray storage. Keep each way's data, packed tag, and dirty bit in
      // one row so unchanged rows share one DArr dirty-word scan.
      struct CacheRow {
        uint64_t data{};
        uint16_t tag{};  // packed DCacheTagValidPath
        uint8_t dirty{};
      };
      llmcpp::DArr<CacheRow, rsd_cfg::DCACHE_INDEX_NUM * rsd_cfg::DCACHE_WAY_NUM> cacheArray{};
      llmcpp::DArr<uint32_t, rsd_cfg::DCACHE_INDEX_NUM> replArray{};

      // Registered outputs of the BlockTrueDualPortRAM instances.
      llmcpp::DArr<uint64_t, rsd_cfg::DCACHE_ARRAY_PORT_NUM * rsd_cfg::DCACHE_WAY_NUM> dataArrayOut{};
      llmcpp::DArr<uint16_t, rsd_cfg::DCACHE_ARRAY_PORT_NUM * rsd_cfg::DCACHE_WAY_NUM> tagArrayOut{};
      llmcpp::DArr<uint8_t, rsd_cfg::DCACHE_ARRAY_PORT_NUM * rsd_cfg::DCACHE_WAY_NUM> dirtyArrayOut{};
      llmcpp::DArr<uint32_t, rsd_cfg::DCACHE_ARRAY_PORT_NUM> replArrayOut{};
      llmcpp::DArr<uint8_t, rsd_cfg::DCACHE_ARRAY_PORT_NUM> dataArrayReadWayReg{};
      llmcpp::DArr<uint8_t, rsd_cfg::DCACHE_ARRAY_PORT_NUM> dataArrayDoesReadEvictedWayReg{};
      uint8_t rstIndex{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      llmcpp::u128 muxIn[rsd_cfg::DCACHE_MUX_PORT_NUM];
      Q::MuxTagOut muxTagOut[rsd_cfg::DCACHE_MUX_PORT_NUM];
      Q::MuxDataOut muxDataOut[rsd_cfg::DCACHE_MUX_PORT_NUM];
      uint8_t repHitWay[rsd_cfg::DCACHE_ARRAY_PORT_NUM];
      bool repIsHit[rsd_cfg::DCACHE_ARRAY_PORT_NUM];

      bool mshrCacheReq[rsd_cfg::MSHR_NUM], mshrCacheGrt[rsd_cfg::MSHR_NUM];
      bool mshrMemReq[rsd_cfg::MSHR_NUM], mshrMemGrt[rsd_cfg::MSHR_NUM];
      uint8_t cacheArrayInSel[rsd_cfg::DCACHE_ARRAY_PORT_NUM];
      uint8_t cacheArrayOutSel[rsd_cfg::DCACHE_MUX_PORT_NUM];
      bool cacheArrayInGrant[rsd_cfg::DCACHE_ARRAY_PORT_NUM];
      bool lsuCacheGrt[rsd_cfg::DCACHE_LSU_PORT_NUM];

      bool hit[rsd_cfg::DCACHE_LSU_PORT_NUM];
      bool missReq[rsd_cfg::DCACHE_LSU_PORT_NUM];
      bool mshrConflict[rsd_cfg::DCACHE_LSU_PORT_NUM];
      uint32_t missAddr[rsd_cfg::DCACHE_LSU_PORT_NUM];
      bool missIsUncachable[rsd_cfg::DCACHE_LSU_PORT_NUM];
      uint8_t missActiveListPtr[rsd_cfg::DCACHE_LSU_PORT_NUM];

      bool initMSHR[rsd_cfg::MSHR_NUM];
      uint32_t initMSHR_Addr[rsd_cfg::MSHR_NUM];
      uint8_t initMSHR_ActiveListPtr[rsd_cfg::MSHR_NUM];
      bool isAllocatedByStore[rsd_cfg::MSHR_NUM], isUncachable[rsd_cfg::MSHR_NUM];
      bool mshrFlushComplete{};
      uint8_t memInSel{};
      bool memValid{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Cache/DCache.sv: state exposes the registered cache/MSHR pipeline; ph_0
    // builds address-stage requests and arbitrates the two array ports; ph_next
    // advances the controller, RAMs, pipeline registers, and miss handlers.
    static constexpr uint8_t DCACHE_PHASE_NORMAL = 0;
    static constexpr uint8_t DCACHE_PHASE_FLUSH_PROCESSING = 1;
    static constexpr uint8_t DCACHE_PHASE_FLUSH_COMPLETE = 2;
    static constexpr uint8_t MSHR_PHASE_INVALID = 0;
    static constexpr uint8_t MSHR_PHASE_FLUSH_VICTIM_REQEUST = 1;
    static constexpr uint8_t MSHR_PHASE_FLUSH_VICTIM_RECEIVE_TAG = 2;
    static constexpr uint8_t MSHR_PHASE_FLUSH_VICTIM_RECEIVE_DATA = 3;
    static constexpr uint8_t MSHR_PHASE_FLUSH_VICTIM_WRITE_TO_MEM = 4;
    static constexpr uint8_t MSHR_PHASE_FLUSH_VICTIM_WRITE_COMPLETE = 5;
    static constexpr uint8_t MSHR_PHASE_FLUSH_CHECK = 6;
    static constexpr uint8_t MSHR_PHASE_VICTIM_REQUEST = 7;
    static constexpr uint8_t MSHR_PHASE_VICTIM_RECEIVE_TAG = 8;
    static constexpr uint8_t MSHR_PHASE_VICTIM_RECEIVE_DATA = 9;
    static constexpr uint8_t MSHR_PHASE_VICTIM_WRITE_TO_MEM = 10;
    static constexpr uint8_t MSHR_PHASE_VICTIM_WRITE_COMPLETE = 11;
    static constexpr uint8_t MSHR_PHASE_MISS_MERGE_STORE_DATA = 12;
    static constexpr uint8_t MSHR_PHASE_MISS_READ_MEM_REQUEST = 13;
    static constexpr uint8_t MSHR_PHASE_MISS_READ_MEM_RECEIVE = 14;
    static constexpr uint8_t MSHR_PHASE_UNCACHABLE_WRITE_TO_MEM = 15;
    static constexpr uint8_t MSHR_PHASE_UNCACHABLE_WRITE_COMPLETE = 16;
    static constexpr uint8_t MSHR_PHASE_MISS_WRITE_CACHE_REQUEST = 17;
    static constexpr uint8_t MSHR_PHASE_MISS_HANDLING_COMPLETE = 18;

    LLMCPP_HELPER uint32_t PackAddr(const rsd::PhyAddrPath& addr) {
      uint32_t v = 0;
      addr.put(v);
      return v;
    }
    LLMCPP_HELPER rsd::PhyAddrPath MakeAddr(uint32_t v) {
      return rsd::PhyAddrPath::get(v);
    }

    // Cache/DCache.sv:51-80, line/index/tag address conversions.
    LLMCPP_HELPER uint32_t ToLineAddrFromFullAddr(uint32_t addr) {
      const uint32_t lowMask = (uint32_t{1} << rsd_cfg::DCACHE_LINE_BYTE_NUM_BIT_WIDTH) - 1;
      return addr & ~lowMask;
    }
    LLMCPP_HELPER uint8_t ToIndexPartFromFullAddr(uint32_t addr) {
      const uint32_t mask = (uint32_t{1} << rsd_cfg::DCACHE_INDEX_BIT_WIDTH) - 1;
      return (addr >> rsd_cfg::DCACHE_LINE_BYTE_NUM_BIT_WIDTH) & mask;
    }
    LLMCPP_HELPER uint16_t ToTagPartFromFullAddr(uint32_t addr) {
      return addr >> (rsd_cfg::PHY_ADDR_WIDTH - rsd_cfg::DCACHE_TAG_BIT_WIDTH);
    }
    LLMCPP_HELPER uint32_t BuildFullAddr(uint8_t index, uint16_t tag) {
      const uint32_t i = index;
      const uint32_t t = tag;
      return (t << (rsd_cfg::DCACHE_INDEX_BIT_WIDTH + rsd_cfg::DCACHE_LINE_BYTE_NUM_BIT_WIDTH)) |
             (i << rsd_cfg::DCACHE_LINE_BYTE_NUM_BIT_WIDTH);
    }
    LLMCPP_HELPER unsigned DataIndex(unsigned index, unsigned way) {
      return way * rsd_cfg::DCACHE_INDEX_NUM + index;
    }
    LLMCPP_HELPER unsigned ReadIndex(unsigned port, unsigned way) {
      return way * rsd_cfg::DCACHE_ARRAY_PORT_NUM + port;
    }

    // Cache/DCache.sv:100-141, tree-LRU replacement.
    LLMCPP_HELPER uint8_t TreeLRU_CalcEvictedWay(uint32_t state) {
      uint8_t evicted = 0;
      unsigned pos = 0;
      for (unsigned i = 0; i < rsd_cfg::DCACHE_WAY_BIT_NUM; i++) {
        evicted = (evicted << 1) + (((state >> (pos + evicted)) & 1) ? 0 : 1);
        pos += 1u << i;
      }
      return evicted;
    }
    LLMCPP_HELPER uint32_t TreeLRU_CalcUpdatedState(uint8_t way) {
      uint32_t next = 0;
      unsigned pos = 0;
      for (unsigned i = 0; i < rsd_cfg::DCACHE_WAY_BIT_NUM; i++) {
        for (unsigned j = 0; j < (1u << i); j++)
          next |= ((way >> (rsd_cfg::DCACHE_WAY_BIT_NUM - 1 - i)) & 1u) << (pos + j);
        pos += 1u << i;
      }
      return next;
    }
    LLMCPP_HELPER uint32_t TreeLRU_CalcWriteEnable(bool weIn, uint8_t way) {
      uint32_t we = 0;
      unsigned pos = 0, c = 0;
      for (unsigned i = 0; i < rsd_cfg::DCACHE_WAY_BIT_NUM; i++) {
        we |= uint32_t{weIn} << (pos + c);
        c = (c << 1) + ((way >> (rsd_cfg::DCACHE_WAY_BIT_NUM - 1 - i)) & 1);
        pos += 1u << i;
      }
      return we;
    }

    // ActiveListIndexTypes.sv: SelectiveFlushDetector, including wrapping ranges.
    LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                               uint8_t tailPtr, bool flushAll,
                                               uint8_t opPtr) {
      if (!detectRange) return false;
      if (flushAll) return true;
      if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
      return opPtr >= headPtr || opPtr < tailPtr;
    }

    // Cache/DCache.sv:1361-1440, MSHR-derived array and memory requests.
    LLMCPP_HELPER bool MSHRCacheReq(const Q::MSHR& e) {
      return e.phase == MSHR_PHASE_FLUSH_VICTIM_REQEUST ||
             e.phase == MSHR_PHASE_VICTIM_REQUEST ||
             e.phase == MSHR_PHASE_MISS_WRITE_CACHE_REQUEST;
    }
    LLMCPP_HELPER bool MSHRMemReq(const Q::MSHR& e) {
      return e.phase == MSHR_PHASE_FLUSH_VICTIM_WRITE_TO_MEM ||
             e.phase == MSHR_PHASE_VICTIM_WRITE_TO_MEM ||
             e.phase == MSHR_PHASE_MISS_READ_MEM_REQUEST ||
             e.phase == MSHR_PHASE_UNCACHABLE_WRITE_TO_MEM;
    }
    LLMCPP_HELPER llmcpp::u128 MSHRCacheMuxIn(const Q::MSHR& e) {
      using MuxInPk = rsd::pk::DCachePortMultiplexerIn;
      llmcpp::u128 x = 0;
      const uint32_t newAddr = PackAddr(e.newAddr);
      MuxInPk::set_indexIn(x, ToIndexPartFromFullAddr(newAddr));
      MuxInPk::set_tagDataIn(x, ToTagPartFromFullAddr(newAddr));
      MuxInPk::set_dataDataIn(x, e.line);
      MuxInPk::set_dataByteWE(x, (1u << rsd_cfg::DCACHE_LINE_BYTE_NUM) - 1);
      MuxInPk::set_tagValidIn(x, true);
      MuxInPk::set_evictWay(x, e.evictWay);
      if (e.phase == MSHR_PHASE_FLUSH_VICTIM_REQEUST) {
        MuxInPk::set_indexIn(x, e.flushIndex);
        MuxInPk::set_tagValidIn(x, false);
        MuxInPk::set_tagWE(x, true);
        MuxInPk::set_dataWE(x, true);
        MuxInPk::set_isFlushReq(x, true);
      } else if (e.phase == MSHR_PHASE_VICTIM_REQUEST) {
        MuxInPk::set_isVictimEviction(x, true);
      } else if (e.phase == MSHR_PHASE_MISS_WRITE_CACHE_REQUEST) {
        MuxInPk::set_tagWE(x, true);
        MuxInPk::set_dataWE(x, true);
        MuxInPk::set_dataDirtyIn(x, e.isAllocatedByStore);
      }
      return x;
    }

    // Cache/DCache.sv:382-633, registered tag and data stages of the array mux.
    LLMCPP_HELPER void ArrayPortMultiplexer(const Q& q, Tmp& t) {
      using MuxInPk = rsd::pk::DCachePortMultiplexerIn;
      using TagPk = rsd::pk::DCacheTagValidPath;
      Q::MuxTagOut tagOut[rsd_cfg::DCACHE_ARRAY_PORT_NUM];

      for (unsigned p = 0; p < rsd_cfg::DCACHE_ARRAY_PORT_NUM; p++) {
        tagOut[p] = Q::MuxTagOut{};
        t.repHitWay[p] = 0;
        t.repIsHit[p] = false;
        const auto& mux = q.muxInReg[p];
        for (unsigned m = 0; m < rsd_cfg::MSHR_NUM; m++) {
          const auto& e = q.mshr[m];
          if (e.valid && MuxInPk::indexIn(mux) == ToIndexPartFromFullAddr(PackAddr(e.newAddr))) {
            tagOut[p].mshrConflict = true;
            if (MuxInPk::tagDataIn(mux) == ToTagPartFromFullAddr(PackAddr(e.newAddr))) {
              if (e.phase >= MSHR_PHASE_MISS_WRITE_CACHE_REQUEST)
                tagOut[p].mshrReadHit = true;
              tagOut[p].mshrAddrHit = true;
              tagOut[p].mshrAddrHitMSHRID = m;
              tagOut[p].mshrReadData = e.line;
            }
          }
        }
        for (unsigned way = 0; way < rsd_cfg::DCACHE_WAY_NUM; way++) {
          const uint16_t tag = q.tagArrayOut[ReadIndex(p, way)];
          const bool tagHit = TagPk::tag(tag) == MuxInPk::tagDataIn(mux) &&
                              TagPk::valid(tag) && !tagOut[p].mshrConflict;
          if (tagHit) {
            t.repHitWay[p] = way;
            t.repIsHit[p] = true;
          }
        }
        tagOut[p].tagHit = t.repIsHit[p];
      }

      for (unsigned r = 0; r < rsd_cfg::DCACHE_MUX_PORT_NUM; r++) {
        if (r >= rsd_cfg::DCACHE_LSU_PORT_NUM) {
          const uint8_t phase = q.mshr[r - rsd_cfg::DCACHE_LSU_PORT_NUM].phase;
          if (phase != MSHR_PHASE_FLUSH_VICTIM_RECEIVE_TAG &&
              phase != MSHR_PHASE_VICTIM_RECEIVE_TAG)
            continue;
        }
        const unsigned p = q.portOutRegTagStg[r];
        t.muxTagOut[r] = tagOut[p];
        t.muxTagOut[r].tagDataOut = 0;
        t.muxTagOut[r].tagValidOut = 0;
        for (unsigned way = 0; way < rsd_cfg::DCACHE_WAY_NUM; way++) {
          const uint16_t tag = q.tagArrayOut[ReadIndex(p, way)];
          t.muxTagOut[r].tagDataOut |= uint32_t{TagPk::tag(tag)} <<
                                       (way * rsd_cfg::DCACHE_TAG_BIT_WIDTH);
          t.muxTagOut[r].tagValidOut |= uint8_t{TagPk::valid(tag)} << way;
        }
      }

      for (unsigned r = 0; r < rsd_cfg::DCACHE_MUX_PORT_NUM; r++) {
        if (r >= rsd_cfg::DCACHE_LSU_PORT_NUM) {
          const uint8_t phase = q.mshr[r - rsd_cfg::DCACHE_LSU_PORT_NUM].phase;
          if (phase != MSHR_PHASE_FLUSH_VICTIM_RECEIVE_DATA &&
              phase != MSHR_PHASE_VICTIM_RECEIVE_DATA)
            continue;
        } else if (r >= rsd_cfg::DCACHE_LSU_READ_PORT_NUM) {
          continue;
        }
        const unsigned p = q.portOutRegDataStg[r];
        const uint8_t repl = TreeLRU_CalcEvictedWay(q.replArrayOut[p]);
        const unsigned way = q.dataArrayDoesReadEvictedWayReg[p] ? repl : q.dataArrayReadWayReg[p];
        t.muxDataOut[r].dataDataOut = q.dataArrayOut[ReadIndex(p, way)];
        t.muxDataOut[r].dataDirtyOut = q.dirtyArrayOut[ReadIndex(p, way)];
        t.muxDataOut[r].replDataOut = repl;
      }
    }

    // Cache/DCache.sv:998-1247, hit/miss detection and same-cycle MSHR allocation.
    LLMCPP_HELPER void MissRequestsAndAllocation(const Q& q, Tmp& t, Out_S& out) {
      for (unsigned i = 0; i < rsd_cfg::DCACHE_LSU_PORT_NUM; i++) {
        t.hit[i] = t.muxTagOut[i].tagHit && ((q.lsuCacheGrtReg >> i) & 1);
        t.missReq[i] = false;
        t.missAddr[i] = 0;
        t.missIsUncachable[i] = false;
        t.missActiveListPtr[i] = 0;
        t.mshrConflict[i] = t.muxTagOut[i].mshrConflict;
      }
      t.missReq[0] = !t.hit[0] && !t.muxTagOut[0].mshrConflict &&
                     q.dcReadReqReg && (q.lsuCacheGrtReg & 1);
      t.missAddr[0] = q.dcReadAddrRegTagStg;
      t.missIsUncachable[0] = q.dcReadUncachableReg;
      t.missActiveListPtr[0] = q.dcReadActiveListPtrReg;
      t.missReq[rsd_cfg::DCACHE_LSU_WRITE_PORT_BEGIN] =
          !t.hit[rsd_cfg::DCACHE_LSU_WRITE_PORT_BEGIN] &&
          !t.muxTagOut[rsd_cfg::DCACHE_LSU_WRITE_PORT_BEGIN].mshrConflict &&
          q.dcWriteReqReg && ((q.lsuCacheGrtReg >> rsd_cfg::DCACHE_LSU_WRITE_PORT_BEGIN) & 1);
      t.missAddr[rsd_cfg::DCACHE_LSU_WRITE_PORT_BEGIN] = q.dcWriteAddrReg;
      t.missIsUncachable[rsd_cfg::DCACHE_LSU_WRITE_PORT_BEGIN] = q.dcWriteUncachableReg;

      for (unsigned i = 0; i < rsd_cfg::DCACHE_LSU_PORT_NUM; i++)
        for (unsigned m = 0; m < i; m++)
          if (t.missReq[m] && ToIndexPartFromFullAddr(t.missAddr[i]) ==
                                  ToIndexPartFromFullAddr(t.missAddr[m]))
            t.mshrConflict[i] = true;

      for (unsigned m = 0; m < rsd_cfg::MSHR_NUM; m++) {
        t.initMSHR[m] = false;
        t.initMSHR_Addr[m] = 0;
        t.initMSHR_ActiveListPtr[m] = 0;
        t.isAllocatedByStore[m] = false;
        t.isUncachable[m] = false;
      }
      out.lsu_loadHasAllocatedMSHR = false;
      out.lsu_loadMSHRID = 0;
      out.lsu_storeHasAllocatedMSHR = false;
      out.lsu_storeMSHRID = 0;
      for (unsigned i = 0; i < rsd_cfg::DCACHE_LSU_PORT_NUM; i++) {
        if (t.missReq[i] && !t.mshrConflict[i]) {
          for (unsigned m = 0; m < rsd_cfg::MSHR_NUM; m++) {
            if (!q.mshr[m].valid && !t.initMSHR[m]) {
              t.initMSHR[m] = true;
              t.initMSHR_Addr[m] = t.missAddr[i];
              t.initMSHR_ActiveListPtr[m] = t.missActiveListPtr[i];
              t.isUncachable[m] = t.missIsUncachable[i];
              if (i < rsd_cfg::DCACHE_LSU_READ_PORT_NUM) {
                out.lsu_loadHasAllocatedMSHR = true;
                out.lsu_loadMSHRID = m;
              } else {
                out.lsu_storeHasAllocatedMSHR = true;
                out.lsu_storeMSHRID = m;
                t.isAllocatedByStore[m] = true;
              }
              break;
            }
          }
        }
      }

      out.lsu_dcReadData = t.muxDataOut[0].dataDataOut;
      out.lsu_dcReadHit = t.hit[0];
      out.lsu_dcWriteHit = t.hit[rsd_cfg::DCACHE_LSU_WRITE_PORT_BEGIN];
      out.lsu_dcReadBusy = t.mshrConflict[0];
      out.lsu_dcWriteBusy = t.mshrConflict[rsd_cfg::DCACHE_LSU_WRITE_PORT_BEGIN];
      out.lsu_mshrAddrHit = t.muxTagOut[0].mshrAddrHit;
      out.lsu_mshrAddrHitMSHRID = t.muxTagOut[0].mshrAddrHitMSHRID;
      out.lsu_mshrReadHit = t.muxTagOut[0].mshrReadHit;
      out.lsu_mshrReadData = t.muxTagOut[0].mshrReadData;
    }

    // Cache/DCache.sv:144-227 and 230-296, controller and memory port arbitration.
    LLMCPP_HELPER void ControllerAndMemoryOutputs(const Q& q, Tmp& t, Out_S& out) {
      bool mshrBusy = false;
      for (unsigned m = 0; m < rsd_cfg::MSHR_NUM; m++) {
        t.mshrCacheReq[m] = MSHRCacheReq(q.mshr[m]);
        t.mshrMemReq[m] = MSHRMemReq(q.mshr[m]);
        t.mshrMemGrt[m] = false;
        if (q.mshr[m].phase != MSHR_PHASE_INVALID) mshrBusy = true;
      }
      out.cacheSystem_dcFlushReqAck = q.regPhase == DCACHE_PHASE_NORMAL && !mshrBusy;
      out.cacheSystem_dcFlushComplete = q.regPhase == DCACHE_PHASE_FLUSH_COMPLETE;
      out.lsu_mshrPhase_0 = q.mshr[0].phase;
      out.lsu_mshrValid_0 = q.mshr[0].valid;
      out.lsu_mshrPhase_1 = q.mshr[1].phase;
      out.lsu_mshrValid_1 = q.mshr[1].valid;

      t.memValid = false;
      t.memInSel = 0;
      for (unsigned m = 0; m < rsd_cfg::MSHR_NUM; m++) {
        if (t.mshrMemReq[m] && !t.memValid) {
          t.memValid = true;
          t.memInSel = m;
        }
      }
      out.cacheSystem_dcMemAccessReq = 0;
      if (t.memValid) {
        t.mshrMemGrt[t.memInSel] = true;
        const auto& e = q.mshr[t.memInSel];
        const bool we = e.phase == MSHR_PHASE_FLUSH_VICTIM_WRITE_TO_MEM ||
                        e.phase == MSHR_PHASE_VICTIM_WRITE_TO_MEM ||
                        e.phase == MSHR_PHASE_UNCACHABLE_WRITE_TO_MEM;
        uint32_t addr = PackAddr(e.victimAddr);
        if (e.phase == MSHR_PHASE_MISS_READ_MEM_REQUEST ||
            e.phase == MSHR_PHASE_UNCACHABLE_WRITE_TO_MEM)
          addr = ToLineAddrFromFullAddr(PackAddr(e.newAddr));
        using MemReq = DCache_io::cacheSystem_dcMemAccessReq_t;
        MemReq::set_valid(out.cacheSystem_dcMemAccessReq, true);
        MemReq::set_we(out.cacheSystem_dcMemAccessReq, we);
        MemReq::set_addr(out.cacheSystem_dcMemAccessReq, addr);
        MemReq::set_data(out.cacheSystem_dcMemAccessReq, e.line);
      }

      const auto& f = q.mshr[0];
      const uint32_t lastIndex = (1u << rsd_cfg::DCACHE_INDEX_BIT_WIDTH) - 1;
      t.mshrFlushComplete = f.phase == MSHR_PHASE_FLUSH_CHECK &&
                            (f.flushIndex & lastIndex) == lastIndex &&
                            f.evictWay == rsd_cfg::DCACHE_WAY_NUM - 1;
    }

    // Cache/DCache.sv:311-379 and 998-1090, address-stage mux and array arbiter.
    LLMCPP_HELPER void AddressStageAndArbiter(const In_0& in, const Q& q, Tmp& t) {
      for (unsigned r = 0; r < rsd_cfg::DCACHE_MUX_PORT_NUM; r++) {
        t.muxIn[r] = 0;
        t.cacheArrayOutSel[r] = 0;
      }
      using MuxInPk = rsd::pk::DCachePortMultiplexerIn;
      auto& readMux = t.muxIn[0];
      MuxInPk::set_indexIn(readMux, ToIndexPartFromFullAddr(in.lsu_dcReadAddr_0));
      MuxInPk::set_tagDataIn(readMux, ToTagPartFromFullAddr(in.lsu_dcReadAddr_0));
      MuxInPk::set_tagValidIn(readMux, true);
      auto& writeMux = t.muxIn[rsd_cfg::DCACHE_LSU_WRITE_PORT_BEGIN];
      MuxInPk::set_indexIn(writeMux, ToIndexPartFromFullAddr(in.lsu_dcWriteAddr));
      MuxInPk::set_tagDataIn(writeMux, ToTagPartFromFullAddr(in.lsu_dcWriteAddr));
      MuxInPk::set_tagValidIn(writeMux, true);
      MuxInPk::set_dataDataIn(writeMux, in.lsu_dcWriteData);
      MuxInPk::set_dataByteWE(writeMux, in.lsu_dcWriteByteWE);
      MuxInPk::set_dataWE_OnTagHit(writeMux, true);
      MuxInPk::set_dataDirtyIn(writeMux, true);
      for (unsigned m = 0; m < rsd_cfg::MSHR_NUM; m++)
        if (t.mshrCacheReq[m])
          t.muxIn[m + rsd_cfg::DCACHE_LSU_PORT_NUM] = MSHRCacheMuxIn(q.mshr[m]);

      bool req[rsd_cfg::DCACHE_MUX_PORT_NUM];
      bool grant[rsd_cfg::DCACHE_MUX_PORT_NUM]{};
      const bool flushing = q.regPhase == DCACHE_PHASE_FLUSH_PROCESSING;
      req[0] = in.lsu_dcReadReq && !flushing;
      req[rsd_cfg::DCACHE_LSU_WRITE_PORT_BEGIN] = in.lsu_dcWriteReq && !flushing;
      for (unsigned m = 0; m < rsd_cfg::MSHR_NUM; m++)
        req[m + rsd_cfg::DCACHE_LSU_PORT_NUM] = t.mshrCacheReq[m];
      for (unsigned p = 0; p < rsd_cfg::DCACHE_ARRAY_PORT_NUM; p++) {
        t.cacheArrayInGrant[p] = false;
        t.cacheArrayInSel[p] = 0;
        for (unsigned r = 0; r < rsd_cfg::DCACHE_MUX_PORT_NUM; r++) {
          if (req[r]) {
            req[r] = false;
            grant[r] = true;
            t.cacheArrayInSel[p] = r;
            t.cacheArrayOutSel[r] = p;
            t.cacheArrayInGrant[p] = true;
            break;
          }
        }
      }
      for (unsigned r = 0; r < rsd_cfg::DCACHE_LSU_PORT_NUM; r++)
        t.lsuCacheGrt[r] = grant[r];
      for (unsigned m = 0; m < rsd_cfg::MSHR_NUM; m++)
        t.mshrCacheGrt[m] = grant[m + rsd_cfg::DCACHE_LSU_PORT_NUM];
    }

    // Cache/DCache.sv:35-47, byte-granular store merge.
    LLMCPP_HELPER uint64_t MergeStoreDataToLine(uint64_t fetchedLine, uint64_t storedLine,
                                                 uint8_t storedDirty) {
      uint64_t dstLine = fetchedLine;
      for (unsigned i = 0; i < rsd_cfg::DCACHE_LINE_BYTE_NUM; i++) {
        if ((storedDirty >> i) & 1) {
          const uint64_t mask = uint64_t{0xff} << (i * 8);
          dstLine = (dstLine & ~mask) | (storedLine & mask);
        }
      }
      return dstLine;
    }

    // Cache/DCache.sv:156-216 and 965-990, controller and LSU pipeline registers.
    LLMCPP_HELPER void AdvanceControllerAndLSU(const In& in, const Q& q, const Tmp& t, D& d) {
      using MuxInPk = rsd::pk::DCachePortMultiplexerIn;
      if (in.lsu_rst) {
        d.regPhase = DCACHE_PHASE_NORMAL;
        d.dcReadReqReg = false;
        d.lsuCacheGrtReg = 0;
        d.dcWriteReqReg = false;
      } else {
        switch (q.regPhase) {
          case DCACHE_PHASE_NORMAL: {
            bool mshrBusy = false;
            for (unsigned m = 0; m < rsd_cfg::MSHR_NUM; m++)
              if (q.mshr[m].phase != MSHR_PHASE_INVALID) mshrBusy = true;
            if (in.cacheSystem_dcFlushReq && !mshrBusy)
              d.regPhase = DCACHE_PHASE_FLUSH_PROCESSING;
            break;
          }
          case DCACHE_PHASE_FLUSH_PROCESSING:
            if (t.mshrFlushComplete) d.regPhase = DCACHE_PHASE_FLUSH_COMPLETE;
            break;
          case DCACHE_PHASE_FLUSH_COMPLETE:
            if (in.cacheSystem_flushComplete) d.regPhase = DCACHE_PHASE_NORMAL;
            break;
          default:
            d.regPhase = DCACHE_PHASE_NORMAL;
            break;
        }
        d.lsuCacheGrtReg = 0;
        for (unsigned i = 0; i < rsd_cfg::DCACHE_LSU_PORT_NUM; i++)
          d.lsuCacheGrtReg |= uint8_t{t.lsuCacheGrt[i]} << i;
        d.dcReadReqReg = in.lsu_dcReadReq;
        d.dcReadAddrRegTagStg = in.lsu_dcReadAddr_0;
        d.dcReadUncachableReg = in.lsu_dcReadUncachable;
        d.dcReadActiveListPtrReg = in.lsu_dcReadActiveListPtr;
        d.dcWriteReqReg = in.lsu_dcWriteReq;
        d.dcWriteAddrReg = in.lsu_dcWriteAddr;
        d.dcWriteUncachableReg = in.lsu_dcWriteUncachable;
      }

      for (unsigned p = 0; p < rsd_cfg::DCACHE_ARRAY_PORT_NUM; p++) {
        if (in.lsu_rst) {
          d.muxInReg.at(p) = 0;
          d.dataArrayReadWayReg.at(p) = 0;
          d.dataArrayDoesReadEvictedWayReg.at(p) = false;
        } else {
          d.muxInReg.at(p) = t.muxIn[t.cacheArrayInSel[p]];
          const auto& old = q.muxInReg[p];
          d.dataArrayReadWayReg.at(p) = MuxInPk::isFlushReq(old) ? MuxInPk::evictWay(old) :
                                                                   t.repHitWay[p];
          d.dataArrayDoesReadEvictedWayReg.at(p) = MuxInPk::isVictimEviction(old);
        }
      }
      for (unsigned r = 0; r < rsd_cfg::DCACHE_MUX_PORT_NUM; r++) {
        if (in.lsu_rst) {
          d.portOutRegTagStg.at(r) = 0;
          d.portOutRegDataStg.at(r) = 0;
        } else {
          d.portOutRegTagStg.at(r) = t.cacheArrayOutSel[r];
          d.portOutRegDataStg.at(r) = q.portOutRegTagStg[r];
        }
      }
    }

    // Cache/DCache.sv:636-878 and Primitives/RAM.sv:97-143. Reads see old rows;
    // reset drives port zero's initialization writes without resetting RAM outputs.
    LLMCPP_HELPER void AdvanceArray(const In& in, const Q& q, const Tmp& t, D& d) {
      using TagPk = rsd::pk::DCacheTagValidPath;
      using MuxInPk = rsd::pk::DCachePortMultiplexerIn;
      const bool reset = in.lsu_rst;
      uint64_t resetData = 0;
      for (unsigned i = 0; i < rsd_cfg::DCACHE_LINE_BYTE_NUM; i++)
        resetData |= uint64_t{0xcd} << (i * 8);

      for (unsigned p = 0; p < rsd_cfg::DCACHE_ARRAY_PORT_NUM; p++) {
        const auto& cur = t.muxIn[t.cacheArrayInSel[p]];
        const auto& old = q.muxInReg[p];
        uint8_t tagIndex = MuxInPk::indexIn(cur);
        uint8_t dataIndex = MuxInPk::indexIn(old);
        uint8_t replIndex = MuxInPk::indexIn(old);
        if (reset && p == 0) {
          tagIndex = q.rstIndex;
          dataIndex = q.rstIndex;
          replIndex = q.rstIndex;
        }

        for (unsigned way = 0; way < rsd_cfg::DCACHE_WAY_NUM; way++) {
          d.tagArrayOut.at(ReadIndex(p, way)) = q.cacheArray[DataIndex(tagIndex, way)].tag;
          d.dataArrayOut.at(ReadIndex(p, way)) = q.cacheArray[DataIndex(dataIndex, way)].data;
          d.dirtyArrayOut.at(ReadIndex(p, way)) = q.cacheArray[DataIndex(dataIndex, way)].dirty;
        }
        d.replArrayOut.at(p) = q.replArray[replIndex];

        if (reset) {
          if (p == 0) {
            for (unsigned way = 0; way < rsd_cfg::DCACHE_WAY_NUM; way++)
              d.cacheArray.at(DataIndex(q.rstIndex, way)).tag = 0;
          }
        } else if (MuxInPk::tagWE(cur)) {
          uint16_t tag = 0;
          TagPk::set_tag(tag, MuxInPk::tagDataIn(cur));
          TagPk::set_valid(tag, MuxInPk::tagValidIn(cur));
          d.cacheArray.at(DataIndex(MuxInPk::indexIn(cur), MuxInPk::evictWay(cur))).tag = tag;
        }

        if (reset) {
          if (p == 0) {
            for (unsigned way = 0; way < rsd_cfg::DCACHE_WAY_NUM; way++) {
              d.cacheArray.at(DataIndex(q.rstIndex, way)).data = resetData;
              d.cacheArray.at(DataIndex(q.rstIndex, way)).dirty = false;
            }
          }
        } else {
          const bool dataWE = MuxInPk::dataWE(old) || (MuxInPk::dataWE_OnTagHit(old) && t.repIsHit[p]);
          const uint8_t writeWay = MuxInPk::tagWE(old) ? MuxInPk::evictWay(old) : t.repHitWay[p];
          if (dataWE) {
            const unsigned row = DataIndex(MuxInPk::indexIn(old), writeWay);
            if (MuxInPk::dataByteWE(old))
              d.cacheArray.at(row).data = MergeStoreDataToLine(q.cacheArray[row].data, MuxInPk::dataDataIn(old),
                                                         MuxInPk::dataByteWE(old));
            d.cacheArray.at(row).dirty = MuxInPk::dataDirtyIn(old);
          }
        }

        uint32_t replWE = 0;
        uint32_t replIn = 0;
        uint8_t replWay = 0;
        uint8_t replWriteIndex = MuxInPk::indexIn(old);
        if (reset && p == 0) {
          replWE = (1u << rsd_cfg::DCACHE_TREE_LRU_STATE_BIT_NUM) - 1;
          replWriteIndex = q.rstIndex;
        } else {
          bool sameIndex = false;
          for (unsigned i = 0; i < p; i++) {
            const auto& earlier = q.muxInReg[i];
            if (MuxInPk::indexIn(earlier) == MuxInPk::indexIn(old)) sameIndex = true;
          }
          bool we = false;
          if (!sameIndex) {
            if (MuxInPk::tagWE(old)) {
              we = true;
              replWay = MuxInPk::evictWay(old);
            } else if (!MuxInPk::isVictimEviction(old)) {
              we = t.repIsHit[p];
              replWay = t.repHitWay[p];
            }
          }
          replWE = TreeLRU_CalcWriteEnable(we, replWay);
          replIn = TreeLRU_CalcUpdatedState(replWay);
        }
        if (replWE) {
          const uint32_t oldRepl = q.replArray[replWriteIndex];
          d.replArray.at(replWriteIndex) = (oldRepl & ~replWE) | (replIn & replWE);
        }
      }
      d.rstIndex = in.lsu_rstStart ? 0 : q.rstIndex + 1;
    }

    // Cache/DCache.sv:1296-1893, miss status handling registers.
    LLMCPP_HELPER void AdvanceMissHandler(const In& in, const Q& q, const Tmp& t, D& d) {
      using Ack = DCache_io::cacheSystem_dcMemAccessReqAck_t;
      using Result = DCache_io::cacheSystem_dcMemAccessResult_t;
      using Response = DCache_io::cacheSystem_dcMemAccessResponse_t;
      const bool ack = Ack::ack(in.cacheSystem_dcMemAccessReqAck);
      const uint8_t serial = Ack::serial(in.cacheSystem_dcMemAccessReqAck);
      const uint8_t wserial = Ack::wserial(in.cacheSystem_dcMemAccessReqAck);
      const bool resultValid = Result::valid(in.cacheSystem_dcMemAccessResult);
      const uint8_t resultSerial = Result::serial(in.cacheSystem_dcMemAccessResult);
      const uint64_t resultData = Result::data(in.cacheSystem_dcMemAccessResult);
      const bool responseValid = Response::valid(in.cacheSystem_dcMemAccessResponse);
      const uint8_t responseSerial = Response::serial(in.cacheSystem_dcMemAccessResponse);
      const uint32_t lastIndex = (1u << rsd_cfg::DCACHE_INDEX_BIT_WIDTH) - 1;
      const uint32_t tagMask = (1u << rsd_cfg::DCACHE_TAG_BIT_WIDTH) - 1;

      for (unsigned i = 0; i < rsd_cfg::MSHR_NUM; i++) {
        const auto& e = q.mshr[i];
        if (in.lsu_rst) {
          auto& n = d.mshr.at(i);
          n.valid = false;
          n.phase = MSHR_PHASE_INVALID;
          n.canBeInvalid = false;
          n.isAllocatorLoadFlushed = false;
          n.isAllocatedByStore = false;
          continue;
        }

        const bool canBeInvalidDirect = i == 0 ? in.lsu_makeMSHRCanBeInvalidDirect_0 :
                                                  in.lsu_makeMSHRCanBeInvalidDirect_1;
        const bool flushAllocation = SelectiveFlushDetector(
            in.recovery_toRecoveryPhase, in.recovery_flushRangeHeadPtr,
            in.recovery_flushRangeTailPtr, in.recovery_flushAllInsns,
            t.initMSHR_ActiveListPtr[i]);
        const bool flushEntry = SelectiveFlushDetector(
            in.recovery_toRecoveryPhase, in.recovery_flushRangeHeadPtr,
            in.recovery_flushRangeTailPtr, in.recovery_flushAllInsns,
            e.activeListPtr);
        const bool startFlush = q.regPhase == DCACHE_PHASE_FLUSH_PROCESSING && i == 0;
        const bool initialize = t.initMSHR[i] && !flushAllocation;
        if (e.phase == MSHR_PHASE_INVALID && !initialize && !startFlush &&
            !canBeInvalidDirect && !(flushEntry && !e.isAllocatedByStore))
          continue;

        auto& n = d.mshr.at(i);
        if (canBeInvalidDirect) n.canBeInvalid = true;
        if (flushEntry && !e.isAllocatedByStore) {
          n.isAllocatorLoadFlushed = true;
          n.canBeInvalid = true;
        }

        const auto& tagOut = t.muxTagOut[i + rsd_cfg::DCACHE_LSU_PORT_NUM];
        const auto& dataOut = t.muxDataOut[i + rsd_cfg::DCACHE_LSU_PORT_NUM];
        switch (e.phase) {
          default:
            if (t.initMSHR[i] && !flushAllocation) {
              n.valid = true;
              n.newAddr = MakeAddr(t.initMSHR_Addr[i]);
              n.newValid = false;
              n.victimValid = false;
              n.victimDirty = false;
              n.victimReceived = false;
              n.memSerial = 0;
              n.memWSerial = 0;
              n.canBeInvalid = false;
              n.isAllocatorLoadFlushed = false;
              n.isAllocatedByStore = t.isAllocatedByStore[i];
              n.isUncachable = t.isUncachable[i];
              n.evictWay = 0;
              n.flushIndex = 0;
              n.phase = t.isUncachable[i] ? MSHR_PHASE_MISS_READ_MEM_REQUEST :
                                            MSHR_PHASE_VICTIM_REQUEST;
              n.activeListPtr = t.initMSHR_ActiveListPtr[i];
            } else if (q.regPhase == DCACHE_PHASE_FLUSH_PROCESSING && i == 0) {
              n.valid = true;
              n.newAddr = MakeAddr(0);
              n.newValid = false;
              n.victimValid = false;
              n.victimDirty = false;
              n.victimReceived = false;
              n.memSerial = 0;
              n.memWSerial = 0;
              n.canBeInvalid = false;
              n.isAllocatorLoadFlushed = false;
              n.isAllocatedByStore = false;
              n.isUncachable = false;
              n.evictWay = 0;
              n.flushIndex = 0;
              n.line = 0;
              n.phase = MSHR_PHASE_FLUSH_VICTIM_REQEUST;
              n.activeListPtr = t.initMSHR_ActiveListPtr[i];
            }
            break;

          case MSHR_PHASE_FLUSH_VICTIM_REQEUST:
            n.phase = t.mshrCacheGrt[i] ? MSHR_PHASE_FLUSH_VICTIM_RECEIVE_TAG :
                                          MSHR_PHASE_FLUSH_VICTIM_REQEUST;
            break;

          case MSHR_PHASE_FLUSH_VICTIM_RECEIVE_TAG:
            if ((tagOut.tagValidOut >> e.evictWay) & 1) {
              const uint16_t tag = (tagOut.tagDataOut >>
                                    (e.evictWay * rsd_cfg::DCACHE_TAG_BIT_WIDTH)) & tagMask;
              n.victimAddr = MakeAddr(BuildFullAddr(e.flushIndex, tag));
              n.victimValid = true;
              n.phase = MSHR_PHASE_FLUSH_VICTIM_RECEIVE_DATA;
            } else {
              n.victimValid = false;
              n.phase = MSHR_PHASE_FLUSH_CHECK;
            }
            break;

          case MSHR_PHASE_FLUSH_VICTIM_RECEIVE_DATA:
            n.victimReceived = true;
            n.line = dataOut.dataDataOut;
            n.victimDirty = dataOut.dataDirtyOut;
            n.phase = dataOut.dataDirtyOut ? MSHR_PHASE_FLUSH_VICTIM_WRITE_TO_MEM :
                                             MSHR_PHASE_FLUSH_CHECK;
            break;

          case MSHR_PHASE_FLUSH_VICTIM_WRITE_TO_MEM:
            if (t.mshrMemGrt[i] && ack) {
              n.memWSerial = wserial;
              n.phase = MSHR_PHASE_FLUSH_VICTIM_WRITE_COMPLETE;
            }
            break;

          case MSHR_PHASE_FLUSH_VICTIM_WRITE_COMPLETE:
            if (!(e.victimValid && e.victimDirty &&
                  !(responseValid && e.memWSerial == responseSerial)))
              n.phase = MSHR_PHASE_FLUSH_CHECK;
            break;

          case MSHR_PHASE_FLUSH_CHECK: {
            const bool complete = (e.flushIndex & lastIndex) == lastIndex &&
                                  e.evictWay == rsd_cfg::DCACHE_WAY_NUM - 1;
            if (complete) {
              n.flushIndex = 0;
              n.evictWay = 0;
            } else if (e.evictWay == rsd_cfg::DCACHE_WAY_NUM - 1) {
              n.flushIndex = e.flushIndex + 1;
              n.evictWay = 0;
            } else {
              n.evictWay = e.evictWay + 1;
            }
            n.victimValid = false;
            n.victimDirty = false;
            n.victimReceived = false;
            n.memSerial = 0;
            n.memWSerial = 0;
            n.line = 0;
            if (complete) {
              n.phase = MSHR_PHASE_INVALID;
              n.valid = false;
            } else {
              n.phase = MSHR_PHASE_FLUSH_VICTIM_REQEUST;
            }
            break;
          }

          case MSHR_PHASE_VICTIM_REQUEST:
            if (t.mshrCacheGrt[i])
              n.phase = MSHR_PHASE_VICTIM_RECEIVE_TAG;
            else if (e.isAllocatorLoadFlushed)
              n.phase = MSHR_PHASE_MISS_HANDLING_COMPLETE;
            break;

          case MSHR_PHASE_VICTIM_RECEIVE_TAG:
            n.tagDataOut = tagOut.tagDataOut;
            n.tagValidOut = tagOut.tagValidOut;
            n.phase = MSHR_PHASE_VICTIM_RECEIVE_DATA;
            break;

          case MSHR_PHASE_VICTIM_RECEIVE_DATA: {
            const uint8_t evictWay = dataOut.replDataOut;
            n.evictWay = evictWay;
            const bool victimValid = (e.tagValidOut >> evictWay) & 1;
            if (victimValid) {
              const uint16_t tag = (e.tagDataOut >>
                                    (evictWay * rsd_cfg::DCACHE_TAG_BIT_WIDTH)) & tagMask;
              n.victimAddr = MakeAddr(BuildFullAddr(ToIndexPartFromFullAddr(PackAddr(e.newAddr)), tag));
            }
            n.victimValid = victimValid;
            n.victimReceived = true;
            n.line = dataOut.dataDataOut;
            n.victimDirty = dataOut.dataDirtyOut;
            n.phase = victimValid && dataOut.dataDirtyOut ? MSHR_PHASE_VICTIM_WRITE_TO_MEM :
                                                            MSHR_PHASE_MISS_READ_MEM_REQUEST;
            break;
          }

          case MSHR_PHASE_VICTIM_WRITE_TO_MEM:
            if (t.mshrMemGrt[i] && ack) {
              n.memWSerial = wserial;
              n.phase = MSHR_PHASE_VICTIM_WRITE_COMPLETE;
            }
            break;

          case MSHR_PHASE_VICTIM_WRITE_COMPLETE:
            if (!(e.victimValid && e.victimDirty &&
                  !(responseValid && e.memWSerial == responseSerial)))
              n.phase = MSHR_PHASE_MISS_READ_MEM_REQUEST;
            break;

          case MSHR_PHASE_MISS_READ_MEM_REQUEST:
            n.victimValid = false;
            if (t.mshrMemGrt[i] && ack) {
              n.memSerial = serial;
              n.phase = MSHR_PHASE_MISS_READ_MEM_RECEIVE;
            }
            break;

          case MSHR_PHASE_MISS_READ_MEM_RECEIVE:
            if (resultValid && e.memSerial == resultSerial) {
              n.line = resultData;
              n.newValid = true;
              if (e.isAllocatedByStore)
                n.phase = MSHR_PHASE_MISS_MERGE_STORE_DATA;
              else if (e.isUncachable)
                n.phase = MSHR_PHASE_MISS_HANDLING_COMPLETE;
              else
                n.phase = MSHR_PHASE_MISS_WRITE_CACHE_REQUEST;
            }
            break;

          case MSHR_PHASE_MISS_MERGE_STORE_DATA:
            n.line = MergeStoreDataToLine(e.line, in.lsu_dcWriteData, in.lsu_dcWriteByteWE);
            n.phase = e.isUncachable ? MSHR_PHASE_UNCACHABLE_WRITE_TO_MEM :
                                       MSHR_PHASE_MISS_WRITE_CACHE_REQUEST;
            break;

          case MSHR_PHASE_UNCACHABLE_WRITE_TO_MEM:
            if (t.mshrMemGrt[i] && ack) {
              n.memWSerial = wserial;
              n.phase = MSHR_PHASE_UNCACHABLE_WRITE_COMPLETE;
            }
            break;

          case MSHR_PHASE_UNCACHABLE_WRITE_COMPLETE:
            if (!(e.newValid && !(responseValid && e.memWSerial == responseSerial)))
              n.phase = MSHR_PHASE_MISS_HANDLING_COMPLETE;
            break;

          case MSHR_PHASE_MISS_WRITE_CACHE_REQUEST:
            if (t.mshrCacheGrt[i] || e.isAllocatorLoadFlushed)
              n.phase = MSHR_PHASE_MISS_HANDLING_COMPLETE;
            break;

          case MSHR_PHASE_MISS_HANDLING_COMPLETE:
            if (e.canBeInvalid || e.isAllocatedByStore) {
              n.phase = MSHR_PHASE_INVALID;
              n.valid = false;
            }
            break;
        }
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 20 outputs:
    //   cacheSystem_dcFlushComplete cacheSystem_dcFlushReqAck cacheSystem_dcMemAccessReq lsu_dcReadBusy
    //   lsu_dcReadData lsu_dcReadHit lsu_dcWriteBusy lsu_dcWriteHit lsu_loadHasAllocatedMSHR lsu_loadMSHRID
    //   lsu_mshrAddrHit lsu_mshrAddrHitMSHRID lsu_mshrPhase_0 lsu_mshrPhase_1 lsu_mshrReadData lsu_mshrReadHit
    //   lsu_mshrValid_0 lsu_mshrValid_1 lsu_storeHasAllocatedMSHR lsu_storeMSHRID
    ArrayPortMultiplexer(q, t);
    MissRequestsAndAllocation(q, t, out);
    ControllerAndMemoryOutputs(q, t, out);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 1 outputs:
    //   lsu_dcWriteReqAck
    //   inputs that become readable at this phase (24):
    //     cacheSystem_dcFlushReq cacheSystem_dcMemAccessReqAck cacheSystem_dcMemAccessResponse
    //     cacheSystem_dcMemAccessResult cacheSystem_flushComplete cacheSystem_rst ctrl_backEnd
    //     lsu_dcReadActiveListPtr lsu_dcReadAddr_0 lsu_dcReadReq lsu_dcReadUncachable lsu_dcWriteAddr
    //     lsu_dcWriteByteWE lsu_dcWriteData lsu_dcWriteReq lsu_dcWriteUncachable lsu_makeMSHRCanBeInvalidDirect_0
    //     lsu_makeMSHRCanBeInvalidDirect_1 lsu_rst lsu_rstStart recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
    AddressStageAndArbiter(in, q, t);
    out.lsu_dcWriteReqAck = t.lsuCacheGrt[rsd_cfg::DCACHE_LSU_WRITE_PORT_BEGIN];
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    AdvanceControllerAndLSU(in, q, t, d);
    AdvanceArray(in, q, t, d);
    AdvanceMissHandler(in, q, t, d);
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
static_assert(std::is_same_v<DCache::In, DCache_In> && std::is_same_v<DCache::Out, DCache_Out> && DCache::kFrameV3, "DCache: the generated frame was changed");
