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
      // CacheSystemTypes.sv: cache geometry and fixed phase encodings.
      using Index = rsd_cfg::uint_for_t<rsd_cfg::DCACHE_INDEX_BIT_WIDTH>;
      using TreeState = rsd_cfg::uint_for_t<rsd_cfg::DCACHE_TREE_LRU_STATE_BIT_NUM>;
      using PortIndex = rsd_cfg::uint_for_t<rsd_cfg::DCACHE_ARRAY_PORT_NUM_BIT_WIDTH>;
      using MSHRMask = rsd_cfg::uint_for_t<rsd_cfg::MSHR_NUM>;
      using LSUMask = rsd_cfg::uint_for_t<rsd_cfg::DCACHE_LSU_PORT_NUM>;
      using Addr = rsd_cfg::uint_for_t<rsd_cfg::PHY_ADDR_WIDTH>;
      using Line = decltype(rsd::DCachePortMultiplexerIn::dataDataIn);
      enum DCachePhase { Normal = 0, FlushProcessing = 1, FlushComplete = 2 };
      enum MSHRPhase : uint8_t {
          Invalid = 0, FlushVictimRequest = 1, FlushVictimReceiveTag = 2,
          FlushVictimReceiveData = 3, FlushVictimWriteToMem = 4, FlushVictimWriteComplete = 5,
          FlushCheck = 6, VictimRequest = 7, VictimReceiveTag = 8, VictimReceiveData = 9,
          VictimWriteToMem = 10, VictimWriteComplete = 11, MissMergeStoreData = 12,
          MissReadMemRequest = 13, MissReadMemReceive = 14, UncachableWriteToMem = 15,
          UncachableWriteComplete = 16, MissWriteCacheRequest = 17, MissHandlingComplete = 18,
      };
      struct TagRow { rsd::DCacheTagValidPath way[rsd_cfg::DCACHE_WAY_NUM]; };
      struct DataRow {
          Line way[rsd_cfg::DCACHE_WAY_NUM];
          rsd_cfg::uint_for_t<rsd_cfg::DCACHE_WAY_NUM> dirty;
      };
      struct LSURequest {
          Addr addr;
          rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH> activeListPtr;
          bool uncachable;
      };
      struct MSHREntry {
          Addr newAddr, victimAddr;
          Line line;
          TagRow victimTags;
          Index flushIndex;
          uint8_t evictWay, memSerial, memWSerial;
          decltype(LSURequest::activeListPtr) activeListPtr;
          MSHRPhase phase;
          bool victimDirty, victimValid, newValid, canBeInvalid;
          bool isAllocatorLoadFlushed, isAllocatedByStore, isUncachable;
      };
      llmcpp::DArr<TagRow, rsd_cfg::DCACHE_INDEX_NUM> tagArray;
      llmcpp::DArr<DataRow, rsd_cfg::DCACHE_INDEX_NUM> dataArray;
      llmcpp::DArr<TreeState, rsd_cfg::DCACHE_INDEX_NUM> replArray;
      llmcpp::DArr<TagRow, rsd_cfg::DCACHE_ARRAY_PORT_NUM> tagArrayOut;
      llmcpp::DArr<rsd::DCachePortMultiplexerDataOut, rsd_cfg::DCACHE_ARRAY_PORT_NUM> dataArrayOut;
      llmcpp::DArr<rsd::DCachePortMultiplexerIn, rsd_cfg::DCACHE_ARRAY_PORT_NUM> muxInReg;
      llmcpp::DArr<PortIndex, rsd_cfg::DCACHE_MUX_PORT_NUM> portOutRegTagStg, portOutRegDataStg;
      llmcpp::DArr<LSURequest, rsd_cfg::DCACHE_LSU_PORT_NUM> lsuReqReg;
      llmcpp::DArr<MSHREntry, rsd_cfg::MSHR_NUM> mshr;
      MSHRMask mshrValid{};
      LSUMask lsuCacheGrtReg{};
      Index rstIndex{};
      DCachePhase regPhase{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      struct TagResult {
          bool tagHit{}, mshrConflict{}, mshrReadHit{};
          unsigned hitWay{};
          int mshrAddrHitMSHRID = -1;
      };
      TagResult tag[rsd_cfg::DCACHE_ARRAY_PORT_NUM];
      int allocatedTo[rsd_cfg::DCACHE_LSU_PORT_NUM];
      unsigned cacheArrayInSel[rsd_cfg::DCACHE_ARRAY_PORT_NUM]{};
      Q::PortIndex cacheArrayOutSel[rsd_cfg::DCACHE_MUX_PORT_NUM]{};
      Q::MSHRMask mshrCacheReq{};
      unsigned cacheGrants{};
      int memInSel = -1;
      bool dcFlushReqAck{}, mshrFlushComplete{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // DCache.sv and RAM.sv: state resolves tag/data outputs and MSHR requests;
    // phase 0 arbitrates the array ports, and next clocks the pipeline, RAMs and MSHRs.
    using Addr = Q::Addr;
    using Line = Q::Line;
    using CacheMuxIn = rsd::DCachePortMultiplexerIn;
    using Phase = Q::MSHRPhase;
    static constexpr int Load = rsd_cfg::DCACHE_LSU_READ_PORT_BEGIN;
    static constexpr int Store = rsd_cfg::DCACHE_LSU_WRITE_PORT_BEGIN;
    static constexpr int ArrayPorts = rsd_cfg::DCACHE_ARRAY_PORT_NUM;
    static constexpr int LSUPorts = rsd_cfg::DCACHE_LSU_PORT_NUM;
    static constexpr int MuxPorts = rsd_cfg::DCACHE_MUX_PORT_NUM;
    static constexpr int Ways = rsd_cfg::DCACHE_WAY_NUM;
    static constexpr int IndexMask = rsd_cfg::DCACHE_INDEX_NUM - 1;
    static constexpr int LineOffset = rsd_cfg::DCACHE_LINE_BYTE_NUM_BIT_WIDTH;
    static constexpr int TagOffset = LineOffset + rsd_cfg::DCACHE_INDEX_BIT_WIDTH;
    static constexpr unsigned AllMSHRs = (1u << rsd_cfg::MSHR_NUM) - 1;
    static constexpr unsigned AllBytes = (1u << rsd_cfg::DCACHE_LINE_BYTE_NUM) - 1;

    // DCache.sv:35 Byte enables apply to both array writes and miss-store merges.
    LLMCPP_HELPER Line MergeStoreDataToLine(Line fetchedLine, const Line& storedLine, unsigned storedDirty) {
        if (storedDirty == AllBytes) return storedLine;
        for (; storedDirty; storedDirty &= storedDirty - 1) {
            const int offset = __builtin_ctz(storedDirty) * rsd_cfg::BYTE_WIDTH;
            sv::put(fetchedLine, offset, rsd_cfg::BYTE_WIDTH, sv::bits(storedLine, offset, rsd_cfg::BYTE_WIDTH));
        }
        return fetchedLine;
    }

    // DCache.sv:51 Address decomposition includes the packed physical-address flags.
    LLMCPP_HELPER Addr ToLineAddrFromFullAddr(Addr addr) { return addr >> LineOffset << LineOffset; }
    LLMCPP_HELPER unsigned ToIndexPartFromFullAddr(Addr addr) {
        return sv::bits(addr, LineOffset, rsd_cfg::DCACHE_INDEX_BIT_WIDTH);
    }
    LLMCPP_HELPER unsigned ToTagPartFromFullAddr(Addr addr) { return addr >> TagOffset; }
    LLMCPP_HELPER Addr BuildFullAddr(unsigned index, Addr tag) {
        return (tag << TagOffset) | (index << LineOffset);
    }

    // DCache.sv:100 Each tree bit points to the most recently accessed branch.
    LLMCPP_HELPER unsigned TreeLRU_CalcEvictedWay(Q::TreeState tree) {
        unsigned node = 0;
        for (int level = 0; Ways > 1 && level < rsd_cfg::DCACHE_WAY_BIT_NUM; ++level)
            node = 2 * node + 1 + !(tree & (1u << node));
        return node - (Ways - 1);
    }
    LLMCPP_HELPER Q::TreeState TreeLRU_Update(Q::TreeState tree, unsigned way) {
        unsigned node = 0;
        for (int level = rsd_cfg::DCACHE_WAY_BIT_NUM - 1; Ways > 1 && level >= 0; --level) {
            const unsigned branch = (way >> level) & 1;
            sv::put(tree, node, 1, branch);
            node = 2 * node + 1 + branch;
        }
        return tree;
    }

    // DCache.sv:156 Flush completion comes from MSHR zero's last index/way.
    LLMCPP_HELPER void DCacheController(const In& in, const Q& q, const Tmp& t, D& d) {
        if (in.lsu_rst || (q.regPhase == Q::FlushComplete && in.cacheSystem_flushComplete))
            d.regPhase = Q::Normal;
        else if (q.regPhase == Q::Normal && t.dcFlushReqAck && in.cacheSystem_dcFlushReq)
            d.regPhase = Q::FlushProcessing;
        else if (q.regPhase == Q::FlushProcessing && t.mshrFlushComplete)
            d.regPhase = Q::FlushComplete;
    }

    // DCache.sv:230,270 Lowest-priority index wins; the payload is uncared when idle.
    LLMCPP_HELPER void DCacheMemoryReqPort(const Q& q, Tmp& t, Out_S& out) {
        using MemReq = DCache_io::cacheSystem_dcMemAccessReq_t;
        out.cacheSystem_dcMemAccessReq = 0;
        for (unsigned pending = q.mshrValid; pending; pending &= pending - 1) {
            const int slot = __builtin_ctz(pending);
            const auto& mshr = q.mshr[slot];
            const auto phase = mshr.phase;
            const bool victim = phase == Phase::VictimWriteToMem || phase == Phase::FlushVictimWriteToMem;
            const bool write = victim || phase == Phase::UncachableWriteToMem;
            if (!write && phase != Phase::MissReadMemRequest) continue;
            t.memInSel = slot;
            auto& request = out.cacheSystem_dcMemAccessReq;
            MemReq::set_valid(request, true);
            MemReq::set_we(request, write);
            MemReq::set_addr(request, victim ? mshr.victimAddr : ToLineAddrFromFullAddr(mshr.newAddr));
            MemReq::set_data(request, mshr.line);
            break;
        }
    }

    // DCache.sv:311 LSU requests precede MSHRs; idle ports still select the load input.
    LLMCPP_HELPER void DCacheArrayPortArbiter(const In_0& in, const Q& q, Tmp& t) {
        unsigned requests = unsigned{t.mshrCacheReq} << LSUPorts;
        if (q.regPhase != Q::FlushProcessing)
            requests |= (in.lsu_dcReadReq << Load) | (in.lsu_dcWriteReq << Store);
        for (int port = 0; port < ArrayPorts && requests; ++port) {
            const unsigned selected = __builtin_ctz(requests);
            requests &= requests - 1;
            t.cacheGrants |= 1u << selected;
            t.cacheArrayInSel[port] = selected;
            t.cacheArrayOutSel[selected] = port;
        }
    }

    // DCache.sv:497 Tag matching and MSHR forwarding on both physical array ports.
    LLMCPP_HELPER void DCacheArrayTagAccess(const Q& q, Tmp& t) {
        for (int port = 0; port < ArrayPorts; ++port) {
            const auto& req = q.muxInReg[port];
            auto& result = t.tag[port];
            for (unsigned pending = q.mshrValid; pending; pending &= pending - 1) {
                const int slot = __builtin_ctz(pending);
                const auto& mshr = q.mshr[slot];
                if (req.indexIn != ToIndexPartFromFullAddr(mshr.newAddr)) continue;
                result.mshrConflict = true;
                if (req.tagDataIn == ToTagPartFromFullAddr(mshr.newAddr)) {
                    result.mshrAddrHitMSHRID = slot;
                    result.mshrReadHit |= mshr.phase >= Phase::MissWriteCacheRequest;
                }
            }
            if (result.mshrConflict) continue;
            for (int way = 0; way < Ways; ++way) {
                const auto& tag = q.tagArrayOut[port].way[way];
                if (tag.valid && tag.tag == req.tagDataIn) {
                    result.tagHit = true;
                    result.hitWay = way;
                }
            }
        }
    }

    // DCache.sv:675,836 and RAM.sv:64 Both RAM ports sample the old contents.
    LLMCPP_HELPER void DCacheArray(const In& in, const Q& q, const Tmp& t,
                                  const CacheMuxIn (&addrReq)[ArrayPorts], D& d) {
        const bool reset = in.lsu_rst;
        d.rstIndex = in.lsu_rstStart ? 0 : (q.rstIndex + 1) & IndexMask;
        for (int port = 0; port < ArrayPorts; ++port) {
            const bool resetPort = reset && port == 0;
            const auto& tagReq = addrReq[port];
            const auto& dataReq = q.muxInReg[port];
            const auto& tagResult = t.tag[port];
            const unsigned tagIndex = resetPort ? q.rstIndex : tagReq.indexIn;
            const unsigned dataIndex = resetPort ? q.rstIndex : dataReq.indexIn;
            const auto tree = q.replArray[dataIndex];
            const unsigned replacement = TreeLRU_CalcEvictedWay(tree);
            const unsigned readWay = reset ? 0 : dataReq.isVictimEviction ? replacement :
                                     dataReq.isFlushReq ? dataReq.evictWay : tagResult.hitWay;
            const auto& data = q.dataArray[dataIndex];
            d.tagArrayOut.at(port) = q.tagArray[tagIndex];
            auto& dataOut = d.dataArrayOut.at(port);
            dataOut.dataDataOut = data.way[readWay];
            dataOut.dataDirtyOut = (data.dirty >> readWay) & 1u;
            dataOut.replDataOut = replacement;
            if (resetPort) {
                Line dummy{};
                for (int byte = 0; byte < rsd_cfg::DCACHE_LINE_BYTE_NUM; ++byte)
                    sv::put(dummy, byte * rsd_cfg::BYTE_WIDTH, rsd_cfg::BYTE_WIDTH, 0xcd);
                auto& row = d.dataArray.at(dataIndex);
                for (int way = 0; way < Ways; ++way) row.way[way] = dummy;
                row.dirty = 0;
                d.tagArray.at(tagIndex) = {};
                d.replArray.at(dataIndex) = 0;
                continue;
            }
            if (!reset && tagReq.tagWE)
                d.tagArray.at(tagIndex).way[tagReq.evictWay] = {tagReq.tagValidIn, tagReq.tagDataIn};
            const unsigned writeWay = dataReq.tagWE ? dataReq.evictWay : tagResult.hitWay;
            if (dataReq.dataWE || (dataReq.dataWE_OnTagHit && tagResult.tagHit)) {
                auto& row = d.dataArray.at(dataIndex);
                sv::put(row.dirty, writeWay, 1, dataReq.dataDirtyIn);
                if (!reset) row.way[writeWay] = MergeStoreDataToLine(data.way[writeWay], dataReq.dataDataIn, dataReq.dataByteWE);
            }
            bool sameIndex = false;
            for (int prev = 0; prev < port; ++prev)
                sameIndex |= q.muxInReg[prev].indexIn == dataReq.indexIn;
            if (!sameIndex && (dataReq.tagWE || (!dataReq.isVictimEviction && tagResult.tagHit)))
                d.replArray.at(dataIndex) = TreeLRU_Update(tree, writeWay);
        }
    }

    // DCache.sv:1120 Miss allocation uses the registered LSU grants and addresses.
    LLMCPP_HELPER void AllocateMSHR(const Q& q, Tmp& t, Out_S& out) {
        unsigned free = AllMSHRs & ~q.mshrValid;
        unsigned misses = 0;
        bool busy[LSUPorts];
        bool hit[LSUPorts];
        for (int port = 0; port < LSUPorts; ++port) {
            const auto& result = t.tag[q.portOutRegTagStg[port]];
            const bool granted = q.lsuCacheGrtReg & (1u << port);
            hit[port] = granted && result.tagHit;
            busy[port] = result.mshrConflict;
            t.allocatedTo[port] = -1;
            const bool miss = granted && !result.tagHit && !result.mshrConflict;
            const auto index = ToIndexPartFromFullAddr(q.lsuReqReg[port].addr);
            for (unsigned prior = misses; prior; prior &= prior - 1) {
                const int src = __builtin_ctz(prior);
                busy[port] |= index == ToIndexPartFromFullAddr(q.lsuReqReg[src].addr);
            }
            if (miss) misses |= 1u << port;
            if (miss && !busy[port] && free) {
                t.allocatedTo[port] = __builtin_ctz(free);
                free &= free - 1;
            }
        }
        out.lsu_dcReadBusy = busy[Load];
        out.lsu_dcWriteBusy = busy[Store];
        out.lsu_dcReadHit = hit[Load];
        out.lsu_dcWriteHit = hit[Store];
        out.lsu_loadHasAllocatedMSHR = t.allocatedTo[Load] >= 0;
        out.lsu_loadMSHRID = out.lsu_loadHasAllocatedMSHR ? t.allocatedTo[Load] : 0;
        out.lsu_storeHasAllocatedMSHR = t.allocatedTo[Store] >= 0;
        out.lsu_storeMSHRID = out.lsu_storeHasAllocatedMSHR ? t.allocatedTo[Store] : 0;
        const auto& loadTag = t.tag[q.portOutRegTagStg[Load]];
        const int bypass = loadTag.mshrAddrHitMSHRID;
        out.lsu_mshrAddrHit = bypass >= 0;
        out.lsu_mshrAddrHitMSHRID = bypass >= 0 ? bypass : 0;
        out.lsu_mshrReadHit = loadTag.mshrReadHit;
        out.lsu_mshrReadData = bypass >= 0 ? q.mshr[bypass].line : Line{};
        out.lsu_dcReadData = q.dataArrayOut[q.portOutRegDataStg[Load]].dataDataOut;
    }

    // DCache.sv:1400 Cache requests arise only in the eviction, fill and flush request phases.
    LLMCPP_HELPER void MSHRCacheRequests(const Q& q, Tmp& t) {
        for (unsigned active = q.mshrValid; active; active &= active - 1) {
            const int slot = __builtin_ctz(active);
            const auto phase = q.mshr[slot].phase;
            if (phase == Phase::VictimRequest || phase == Phase::MissWriteCacheRequest || phase == Phase::FlushVictimRequest)
                t.mshrCacheReq |= 1u << slot;
        }
        const auto& flush = q.mshr[0];
        t.mshrFlushComplete = flush.phase == Phase::FlushCheck && flush.flushIndex == IndexMask && flush.evictWay == Ways - 1;
    }

    // DCache.sv:1400,1515,1777 MSHR requests supply the selected address-stage payload.
    LLMCPP_HELPER CacheMuxIn CacheArrayMuxIn(const In& in, const Q& q, unsigned src) {
        CacheMuxIn req;
        req.tagValidIn = true;
        if (src < LSUPorts) {
            const bool store = src == Store;
            const Addr addr = store ? in.lsu_dcWriteAddr : in.lsu_dcReadAddr_0;
            req.indexIn = ToIndexPartFromFullAddr(addr);
            req.tagDataIn = ToTagPartFromFullAddr(addr);
            if (store) {
                req.dataWE_OnTagHit = true;
                req.dataDirtyIn = true;
                req.dataDataIn = in.lsu_dcWriteData;
                req.dataByteWE = in.lsu_dcWriteByteWE;
            }
        } else {
            const auto& mshr = q.mshr[src - LSUPorts];
            const bool flush = mshr.phase == Phase::FlushVictimRequest;
            const bool fill = mshr.phase == Phase::MissWriteCacheRequest;
            req.indexIn = flush ? mshr.flushIndex : ToIndexPartFromFullAddr(mshr.newAddr);
            req.tagDataIn = ToTagPartFromFullAddr(mshr.newAddr);
            req.tagValidIn = !flush;
            req.tagWE = req.dataWE = flush || fill;
            req.dataByteWE = AllBytes;
            req.dataDataIn = mshr.line;
            req.dataDirtyIn = fill && mshr.isAllocatedByStore;
            req.evictWay = mshr.evictWay;
            req.isFlushReq = flush;
            req.isVictimEviction = mshr.phase == Phase::VictimRequest;
        }
        return req;
    }

    // ActiveListIndexTypes.sv:20 Recovery range is half-open, including across wrap.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In& in, unsigned ptr) {
        const unsigned head = in.recovery_flushRangeHeadPtr;
        const unsigned tail = in.recovery_flushRangeTailPtr;
        return in.recovery_toRecoveryPhase && (in.recovery_flushAllInsns ||
            (head <= tail ? (head <= ptr && ptr < tail) : (head <= ptr || ptr < tail)));
    }

    // DCache.sv:1440 Allocate while retaining the old line and victim address until replaced.
    LLMCPP_HELPER void InitMSHR(D& d, int slot, const Q::LSURequest& req, bool store, bool flush) {
        auto& entry = d.mshr.at(slot);
        d.mshrValid |= 1u << slot;
        entry.newAddr = req.addr;
        entry.activeListPtr = req.activeListPtr;
        entry.isAllocatedByStore = store;
        entry.isUncachable = req.uncachable;
        entry.newValid = entry.victimValid = entry.victimDirty = false;
        entry.canBeInvalid = entry.isAllocatorLoadFlushed = false;
        entry.memSerial = entry.memWSerial = entry.evictWay = entry.flushIndex = 0;
        entry.phase = flush ? Phase::FlushVictimRequest : req.uncachable ? Phase::MissReadMemRequest : Phase::VictimRequest;
        if (flush) entry.line = {};
    }

    // DCache.sv:1509,1645 Victim and miss phases consume the corresponding pipeline stage.
    LLMCPP_HELPER void AdvanceMSHR(const In& in, const Q& q, const Tmp& t, D& d, int slot) {
        using Ack = DCache_io::cacheSystem_dcMemAccessReqAck_t;
        using Result = DCache_io::cacheSystem_dcMemAccessResult_t;
        using Response = DCache_io::cacheSystem_dcMemAccessResponse_t;
        const auto& mshr = q.mshr[slot];
        const auto& ack = in.cacheSystem_dcMemAccessReqAck;
        const auto& result = in.cacheSystem_dcMemAccessResult;
        const auto& response = in.cacheSystem_dcMemAccessResponse;
        const unsigned muxPort = LSUPorts + slot;
        const bool arrayGrant = t.cacheGrants & (1u << muxPort);
        const bool memGrant = t.memInSel == slot && Ack::ack(ack);
        const auto& victimTags = q.tagArrayOut[q.portOutRegTagStg[muxPort]];
        const auto& victimData = q.dataArrayOut[q.portOutRegDataStg[muxPort]];
        const bool store = mshr.isAllocatedByStore;
        const bool uncachable = mshr.isUncachable;
        const bool flushed = !store && SelectiveFlushDetector(in, mshr.activeListPtr);
        const unsigned release = in.lsu_makeMSHRCanBeInvalidDirect_0 |
                                 (in.lsu_makeMSHRCanBeInvalidDirect_1 << 1);
        if (flushed && !mshr.isAllocatorLoadFlushed) d.mshr.at(slot).isAllocatorLoadFlushed = true;
        if ((flushed || (release & (1u << slot))) && !mshr.canBeInvalid) d.mshr.at(slot).canBeInvalid = true;
        const auto writeDone = [&]() {
            return Response::valid(response) && Response::serial(response) == mshr.memWSerial;
        };
        switch (mshr.phase) {
        case Phase::FlushVictimRequest:
            if (arrayGrant) d.mshr.at(slot).phase = Phase::FlushVictimReceiveTag;
            break;
        case Phase::FlushVictimReceiveTag: {
            auto& next = d.mshr.at(slot);
            const auto& tag = victimTags.way[mshr.evictWay];
            next.victimValid = tag.valid;
            if (tag.valid) next.victimAddr = BuildFullAddr(mshr.flushIndex, tag.tag);
            next.phase = tag.valid ? Phase::FlushVictimReceiveData : Phase::FlushCheck;
            break;
        }
        case Phase::FlushVictimReceiveData: {
            auto& next = d.mshr.at(slot);
            next.line = victimData.dataDataOut;
            next.victimDirty = victimData.dataDirtyOut;
            next.phase = victimData.dataDirtyOut ? Phase::FlushVictimWriteToMem : Phase::FlushCheck;
            break;
        }
        case Phase::FlushCheck: {
            auto& next = d.mshr.at(slot);
            if (mshr.evictWay == Ways - 1) {
                next.evictWay = 0;
                next.flushIndex = (mshr.flushIndex + 1) & IndexMask;
            } else {
                next.evictWay = mshr.evictWay + 1;
            }
            next.victimValid = next.victimDirty = false;
            next.memSerial = next.memWSerial = 0;
            next.line = {};
            next.phase = t.mshrFlushComplete ? Phase::Invalid : Phase::FlushVictimRequest;
            if (t.mshrFlushComplete) d.mshrValid &= ~(1u << slot);
            break;
        }
        case Phase::VictimRequest:
        case Phase::MissWriteCacheRequest:
            if (arrayGrant || mshr.isAllocatorLoadFlushed) {
                d.mshr.at(slot).phase = arrayGrant && mshr.phase == Phase::VictimRequest ?
                    Phase::VictimReceiveTag : Phase::MissHandlingComplete;
            }
            break;
        case Phase::VictimReceiveTag:
            d.mshr.at(slot).victimTags = victimTags;
            d.mshr.at(slot).phase = Phase::VictimReceiveData;
            break;
        case Phase::VictimReceiveData: {
            auto& next = d.mshr.at(slot);
            const unsigned way = victimData.replDataOut;
            const auto& tag = mshr.victimTags.way[way];
            next.evictWay = way;
            next.victimValid = tag.valid;
            if (tag.valid) next.victimAddr = BuildFullAddr(ToIndexPartFromFullAddr(mshr.newAddr), tag.tag);
            next.line = victimData.dataDataOut;
            next.victimDirty = victimData.dataDirtyOut;
            next.phase = tag.valid && victimData.dataDirtyOut ? Phase::VictimWriteToMem : Phase::MissReadMemRequest;
            break;
        }
        case Phase::FlushVictimWriteToMem:
        case Phase::VictimWriteToMem:
        case Phase::UncachableWriteToMem:
            if (memGrant) {
                auto& next = d.mshr.at(slot);
                next.memWSerial = Ack::wserial(ack);
                next.phase = mshr.phase == Phase::VictimWriteToMem ? Phase::VictimWriteComplete :
                             mshr.phase == Phase::FlushVictimWriteToMem ? Phase::FlushVictimWriteComplete :
                             Phase::UncachableWriteComplete;
            }
            break;
        case Phase::FlushVictimWriteComplete:
        case Phase::VictimWriteComplete:
            if (!mshr.victimValid || !mshr.victimDirty || writeDone())
                d.mshr.at(slot).phase = mshr.phase == Phase::FlushVictimWriteComplete ? Phase::FlushCheck : Phase::MissReadMemRequest;
            break;
        case Phase::MissReadMemRequest:
            if (mshr.victimValid) d.mshr.at(slot).victimValid = false;
            if (memGrant) {
                d.mshr.at(slot).memSerial = Ack::serial(ack);
                d.mshr.at(slot).phase = Phase::MissReadMemReceive;
            }
            break;
        case Phase::MissReadMemReceive:
            if (Result::valid(result) && Result::serial(result) == mshr.memSerial) {
                auto& next = d.mshr.at(slot);
                next.line = Result::data(result);
                next.newValid = true;
                next.phase = store ? Phase::MissMergeStoreData :
                             uncachable ? Phase::MissHandlingComplete : Phase::MissWriteCacheRequest;
            }
            break;
        case Phase::MissMergeStoreData:
            d.mshr.at(slot).line = MergeStoreDataToLine(mshr.line, in.lsu_dcWriteData, in.lsu_dcWriteByteWE);
            d.mshr.at(slot).phase = uncachable ? Phase::UncachableWriteToMem : Phase::MissWriteCacheRequest;
            break;
        case Phase::UncachableWriteComplete:
            if (!mshr.newValid || writeDone()) d.mshr.at(slot).phase = Phase::MissHandlingComplete;
            break;
        case Phase::MissHandlingComplete:
            if (mshr.canBeInvalid || store) {
                d.mshr.at(slot).phase = Phase::Invalid;
                d.mshrValid &= ~(1u << slot);
            }
            break;
        default:
            break;
        }
    }

    // DCache.sv:1321 Reset clears controls only; allocation and completion preserve stale payloads.
    LLMCPP_HELPER void DCacheMissHandler(const In& in, const Q& q, const Tmp& t, D& d) {
        for (unsigned active = q.mshrValid; active; active &= active - 1) {
            const int slot = __builtin_ctz(active);
            if (in.lsu_rst) {
                auto& entry = d.mshr.at(slot);
                entry.phase = Phase::Invalid;
                entry.canBeInvalid = entry.isAllocatorLoadFlushed = entry.isAllocatedByStore = false;
            } else {
                AdvanceMSHR(in, q, t, d, slot);
            }
        }
        if (in.lsu_rst) {
            d.mshrValid = 0;
            return;
        }
        bool startFlush = q.regPhase == Q::FlushProcessing && !(q.mshrValid & 1);
        for (int src = 0; src < LSUPorts; ++src) {
            const int slot = t.allocatedTo[src];
            if (slot < 0) continue;
            const auto& req = q.lsuReqReg[src];
            if (SelectiveFlushDetector(in, req.activeListPtr)) continue;
            InitMSHR(d, slot, req, src == Store, false);
            if (slot == 0) startFlush = false;
        }
        if (startFlush) InitMSHR(d, 0, {}, false, true);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 20 outputs:
    //   cacheSystem_dcFlushComplete cacheSystem_dcFlushReqAck cacheSystem_dcMemAccessReq lsu_dcReadBusy
    //   lsu_dcReadData lsu_dcReadHit lsu_dcWriteBusy lsu_dcWriteHit lsu_loadHasAllocatedMSHR lsu_loadMSHRID
    //   lsu_mshrAddrHit lsu_mshrAddrHitMSHRID lsu_mshrPhase_0 lsu_mshrPhase_1 lsu_mshrReadData lsu_mshrReadHit
    //   lsu_mshrValid_0 lsu_mshrValid_1 lsu_storeHasAllocatedMSHR lsu_storeMSHRID
    t.dcFlushReqAck = q.regPhase == Q::Normal && !q.mshrValid;
    out.cacheSystem_dcFlushReqAck = t.dcFlushReqAck;
    out.cacheSystem_dcFlushComplete = q.regPhase == Q::FlushComplete;
    out.lsu_mshrPhase_0 = q.mshr[0].phase;
    out.lsu_mshrPhase_1 = q.mshr[1].phase;
    out.lsu_mshrValid_0 = q.mshrValid & 1;
    out.lsu_mshrValid_1 = (q.mshrValid >> 1) & 1;
    DCacheMemoryReqPort(q, t, out);
    DCacheArrayTagAccess(q, t);
    AllocateMSHR(q, t, out);
    MSHRCacheRequests(q, t);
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
    DCacheArrayPortArbiter(in, q, t);
    out.lsu_dcWriteReqAck = (t.cacheGrants >> Store) & 1;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    DCacheController(in, q, t, d);

    // DCache.sv:425,965 Advance the routing and request registers alongside the RAMs.
    CacheMuxIn addrReq[ArrayPorts];
    for (int port = 0; port < ArrayPorts; ++port) {
        addrReq[port] = CacheArrayMuxIn(in, q, t.cacheArrayInSel[port]);
        d.muxInReg.at(port) = in.lsu_rst ? CacheMuxIn{} : addrReq[port];
    }
    for (int src = 0; src < MuxPorts; ++src) {
        d.portOutRegTagStg.at(src) = in.lsu_rst ? 0 : t.cacheArrayOutSel[src];
        d.portOutRegDataStg.at(src) = in.lsu_rst ? 0 : q.portOutRegTagStg[src];
    }
    d.lsuCacheGrtReg = in.lsu_rst ? 0 : t.cacheGrants & ((1u << LSUPorts) - 1);
    if (!in.lsu_rst) {
        d.lsuReqReg.at(Load) = {in.lsu_dcReadAddr_0, in.lsu_dcReadActiveListPtr, in.lsu_dcReadUncachable != 0};
        d.lsuReqReg.at(Store) = {in.lsu_dcWriteAddr, 0, in.lsu_dcWriteUncachable != 0};
    }
    DCacheArray(in, q, t, addrReq, d);
    DCacheMissHandler(in, q, t, d);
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
