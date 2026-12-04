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
      static constexpr int Sets = rsd_cfg::DCACHE_INDEX_NUM;
      static constexpr int Ways = rsd_cfg::DCACHE_WAY_NUM;
      static constexpr int Ports = rsd_cfg::DCACHE_ARRAY_PORT_NUM;
      static constexpr int Clients = rsd_cfg::DCACHE_MUX_PORT_NUM;
      static constexpr int Mshrs = rsd_cfg::MSHR_NUM;
      static constexpr int LsuPorts = rsd_cfg::DCACHE_LSU_PORT_NUM;
      static constexpr int Store = rsd_cfg::DCACHE_LSU_WRITE_PORT_BEGIN;
      static constexpr int Load = rsd_cfg::DCACHE_LSU_READ_PORT_BEGIN;
      static constexpr int LineBytes = rsd_cfg::DCACHE_LINE_BYTE_NUM;
      static constexpr int OffsetBits = rsd_cfg::DCACHE_LINE_BYTE_NUM_BIT_WIDTH;
      static constexpr int TagShift = OffsetBits + rsd_cfg::DCACHE_INDEX_BIT_WIDTH;
      using Addr = rsd_cfg::uint_for_t<rsd_cfg::PHY_ADDR_WIDTH>;
      using Line = decltype(DCache_Out_S::lsu_dcReadData);
      using ByteEnable = rsd_cfg::uint_for_t<LineBytes>;
      static constexpr ByteEnable AllBytes = (llmcpp::u128{1} << LineBytes) - 1;
      using Lru = rsd_cfg::uint_for_t<rsd_cfg::DCACHE_TREE_LRU_STATE_BIT_NUM>;
      using Tag = rsd::DCacheTagValidPath;
      enum MshrPhase : uint8_t {
          Invalid, FlushRequest, FlushTag, FlushData, FlushWrite, FlushResponse, FlushCheck,
          VictimRequest, VictimTag, VictimData, VictimWrite, VictimResponse,
          MergeStore, ReadMemory, ReceiveMemory, UncachedWrite, UncachedResponse, Fill, Complete
      };
      enum CachePhase : uint8_t { Normal, Flushing, FlushComplete };
      struct Request {
          Line line{};
          Addr addr{};
          ByteEnable bytes{};
          unsigned way{};
          bool tagWrite{}, tagValid{}, dataWrite{}, storeHitWrite{}, dirty{}, victim{}, flush{};
      };
      struct Tags { Tag way[Ways]{}; };
      struct DataSet {
          Line line[Ways]{};
          rsd_cfg::uint_for_t<Ways> dirty{};
      };
      struct DataResult {
          Line line{};
          unsigned evictWay{};
          bool dirty{};
      };
      struct TagStage {
          Request request{};
          Tags tags{};
      };
      struct LsuRequest {
          Addr addr{};
          unsigned activeListPtr{};
          bool uncached{};
      };
      struct Mshr {
          Line line{};
          Addr newAddr{}, victimAddr{};
          Tags victimTags{};
          unsigned activeListPtr{}, evictWay{}, flushIndex{}, serial{}, wserial{};
          MshrPhase phase{};
          bool victimValid{}, victimDirty{}, newValid{}, store{}, uncached{}, canRelease{}, loadFlushed{};
      };
      llmcpp::Sram<Tags, Sets, Ports, struct DCacheTags> tagArray;
      llmcpp::Sram<DataSet, Sets, Ports, struct DCacheData> dataArray;
      llmcpp::Sram<Lru, Sets, Ports, struct DCacheLru> replArray;
      llmcpp::DArr<TagStage, Ports> tagStage;
      llmcpp::DArr<DataResult, Ports> dataStage;
      llmcpp::DArr<unsigned, Clients> portOutTag, portOutData;
      llmcpp::DArr<LsuRequest, LsuPorts> lsuTag;
      llmcpp::DArr<Mshr, Mshrs> mshr;
      unsigned lsuGrants{}, mshrValid{}, rstIndex{};
      CachePhase cachePhase{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      struct Lookup {
          unsigned way{}, mshrId{};
          bool hit{}, conflict{}, addrHit{}, readHit{};
      };
      Lookup lookup[Q::Ports]{};
      unsigned allocation[Q::LsuPorts]{};
      unsigned memoryClient{};
      bool memoryValid{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Cache/DCache.sv models the controller, array pipeline, arbiters and miss handler.
    // ph_state resolves the registered tag/data stages and memory request.
    // ph_0 grants the current store. ph_next clocks the arrays and advances the MSHRs.
    using Request = Q::Request;
    using Addr = Q::Addr;
    using Line = Q::Line;
    using Lru = Q::Lru;

    // Cache/DCache.sv:47 Address decomposition and byte writes.
    LLMCPP_HELPER unsigned index(Addr addr) {
        return (addr >> Q::OffsetBits) & (Q::Sets - 1);
    }
    LLMCPP_HELPER Addr lineAddress(Addr addr) {
        return (addr >> Q::OffsetBits) << Q::OffsetBits;
    }
    LLMCPP_HELPER Line merge(Line oldLine, Line newLine, Q::ByteEnable bytes) {
        Line mask{};
        LLMCPP_FOR_EACH_BIT(byte, Q::LineBytes, bytes) {
            mask |= Line{0xff} << (8 * byte);
        }
        return (oldLine & ~mask) | (newLine & mask);
    }

    // Cache/DCache.sv:104 Tree-PLRU follows the opposite branch of the last access.
    LLMCPP_HELPER unsigned evictedWay(Lru tree) {
        if constexpr (Q::Ways == 1) return 0;
        unsigned node = 0;
        for (unsigned level = 0; level < rsd_cfg::DCACHE_WAY_BIT_NUM; ++level)
            node = 2 * node + 1 + !(tree & (Lru{1} << node));
        return node - (Q::Ways - 1);
    }
    LLMCPP_HELPER Lru touchWay(Lru tree, unsigned way) {
        unsigned node = 0;
        for (unsigned level = rsd_cfg::DCACHE_WAY_BIT_NUM; level > 0; --level) {
            const unsigned branch = (way >> (level - 1)) & 1;
            const Lru mask = Lru{1} << node;
            tree = (tree & ~mask) | (branch ? mask : 0);
            node = 2 * node + 1 + branch;
        }
        return tree;
    }

    // Cache/DCache.sv:247 Memory request priority and idle payload from MSHR 0.
    LLMCPP_HELPER void memoryRequest(const Q& q, Tmp& t, Out_S& out) {
        for (unsigned i = 0; i < Q::Mshrs; ++i) {
            const auto phase = q.mshr[i].phase;
            if (phase == Q::ReadMemory || phase == Q::UncachedWrite ||
                phase == Q::VictimWrite || phase == Q::FlushWrite) {
                t.memoryClient = i;
                t.memoryValid = true;
                break;
            }
        }
        const auto& m = q.mshr[t.memoryClient];
        const bool newAddress = m.phase == Q::ReadMemory || m.phase == Q::UncachedWrite;
        using MemReq = DCache_io::cacheSystem_dcMemAccessReq_t;
        auto& req = out.cacheSystem_dcMemAccessReq;
        req = {};
        MemReq::set_valid(req, t.memoryValid);
        MemReq::set_we(req, t.memoryValid && m.phase != Q::ReadMemory);
        MemReq::set_addr(req, newAddress ? lineAddress(m.newAddr) : m.victimAddr);
        MemReq::set_data(req, m.line);
    }

    // Cache/DCache.sv:498 Registered tag lookup and MSHR forwarding.
    LLMCPP_HELPER void lookupTags(const Q& q, Tmp& t) {
        for (unsigned p = 0; p < Q::Ports; ++p) {
            const auto& stage = q.tagStage[p];
            auto& result = t.lookup[p];
            LLMCPP_FOR_EACH_BIT(i, Q::Mshrs, q.mshrValid) {
                const auto& m = q.mshr[i];
                if (index(m.newAddr) != index(stage.request.addr)) continue;
                result.conflict = true;
                if (lineAddress(m.newAddr) == lineAddress(stage.request.addr)) {
                    result.addrHit = true;
                    result.mshrId = i;
                    result.readHit |= m.phase >= Q::Fill;
                }
            }
            if (result.conflict) continue;
            for (unsigned way = 0; way < Q::Ways; ++way) {
                const auto& tag = stage.tags.way[way];
                if (tag.valid && tag.tag == (stage.request.addr >> Q::TagShift)) {
                    result.hit = true;
                    result.way = way;
                }
            }
        }
    }

    // Cache/DCache.sv:1097 Allocate free MSHRs in LSU port order.
    LLMCPP_HELPER void allocateMisses(const Q& q, Tmp& t, Out_S& out) {
        bool miss[Q::LsuPorts]{};
        bool conflict[Q::LsuPorts]{};
        bool hit[Q::LsuPorts]{};
        unsigned used = q.mshrValid;
        for (unsigned i = 0; i < Q::LsuPorts; ++i) {
            const auto& result = t.lookup[q.portOutTag[i]];
            hit[i] = result.hit && ((q.lsuGrants >> i) & 1);
            miss[i] = !result.conflict && !hit[i] && ((q.lsuGrants >> i) & 1);
            conflict[i] = result.conflict;
            for (unsigned prior = 0; prior < i; ++prior)
                conflict[i] |= miss[prior] && index(q.lsuTag[prior].addr) == index(q.lsuTag[i].addr);
            t.allocation[i] = Q::Mshrs;
            const unsigned free = ~used & ((1u << Q::Mshrs) - 1);
            if (miss[i] && !conflict[i] && free) {
                LLMCPP_FOR_EACH_BIT(id, Q::Mshrs, free) {
                    t.allocation[i] = id;
                    used |= 1u << id;
                    break;
                }
            }
        }
        out.lsu_dcReadHit = hit[Q::Load];
        out.lsu_dcWriteHit = hit[Q::Store];
        out.lsu_dcReadBusy = conflict[Q::Load];
        out.lsu_dcWriteBusy = conflict[Q::Store];
        out.lsu_loadHasAllocatedMSHR = t.allocation[Q::Load] != Q::Mshrs;
        out.lsu_storeHasAllocatedMSHR = t.allocation[Q::Store] != Q::Mshrs;
        out.lsu_loadMSHRID = out.lsu_loadHasAllocatedMSHR ? t.allocation[Q::Load] : 0;
        out.lsu_storeMSHRID = out.lsu_storeHasAllocatedMSHR ? t.allocation[Q::Store] : 0;
    }

    // Cache/DCache.sv:1392 Array requests issued by the miss handler.
    LLMCPP_HELPER bool requestsArray(Q::MshrPhase phase) {
        return phase == Q::VictimRequest || phase == Q::FlushRequest || phase == Q::Fill;
    }
    LLMCPP_HELPER Request missRequest(const Q::Mshr& m) {
        Request req{};
        req.addr = m.newAddr;
        req.line = m.line;
        req.bytes = Q::AllBytes;
        req.way = m.evictWay;
        req.tagValid = m.phase != Q::FlushRequest;
        req.flush = m.phase == Q::FlushRequest;
        req.victim = m.phase == Q::VictimRequest;
        req.tagWrite = req.dataWrite = !req.victim;
        req.dirty = m.phase == Q::Fill && m.store;
        if (req.flush)
            req.addr = (m.newAddr >> Q::TagShift << Q::TagShift) | (m.flushIndex << Q::OffsetBits);
        return req;
    }

    // Cache/DCache.sv:768 Clock the two read-first memory stages before applying writes.
    LLMCPP_HELPER void clockArrays(const In& in, const Q& q, const Tmp& t, D& d,
                                  const Request (&selected)[Q::Ports]) {
        Q::Tags tags[Q::Ports]{};
        Q::DataSet data[Q::Ports]{};
        Lru repl[Q::Ports]{};
        unsigned tagIndex[Q::Ports]{}, dataIndex[Q::Ports]{};
        for (unsigned p = 0; p < Q::Ports; ++p) {
            const auto& request = q.tagStage[p].request;
            const bool resetPort = in.lsu_rst && p == 0;
            tagIndex[p] = resetPort ? q.rstIndex : index(selected[p].addr);
            dataIndex[p] = resetPort ? q.rstIndex : index(request.addr);
            tags[p] = q.tagArray[tagIndex[p]];
            data[p] = q.dataArray[dataIndex[p]];
            repl[p] = q.replArray[dataIndex[p]];
            d.tagStage.set(p, {in.lsu_rst ? Request{} : selected[p], tags[p]});
            const unsigned victim = evictedWay(repl[p]);
            const unsigned way = in.lsu_rst ? 0 : request.victim ? victim :
                                 request.flush ? request.way : t.lookup[p].way;
            d.dataStage.set(p, {data[p].line[way], victim, bool((data[p].dirty >> way) & 1)});
        }
        for (unsigned p = 0; p < Q::Ports; ++p) {
            const auto& request = q.tagStage[p].request;
            const auto& tagRequest = selected[p];
            const auto& lookup = t.lookup[p];
            const unsigned writeWay = request.tagWrite ? request.way : lookup.way;
            const bool writeData = request.dataWrite || (request.storeHitWrite && lookup.hit);
            const bool resetPort = in.lsu_rst && p == 0;
            if (p > 0) {
                // Preserve other ways and byte lanes when both ports address the same set.
                if (tagIndex[p] == tagIndex[0]) tags[p] = tags[0];
                if (dataIndex[p] == dataIndex[0]) {
                    data[p] = data[0];
                    repl[p] = repl[0];
                }
            }
            if (resetPort) {
                tags[p] = {};
                data[p].dirty = 0;
                for (unsigned way = 0; way < Q::Ways; ++way)
                    data[p].line[way] = merge(0, ~Line{} / 0xff * 0xcd, Q::AllBytes);
                repl[p] = 0;
                d.tagArray.write(tagIndex[p], tags[p]);
                d.dataArray.write(dataIndex[p], data[p]);
                d.replArray.write(dataIndex[p], repl[p]);
                continue;
            }
            if (!in.lsu_rst && tagRequest.tagWrite) {
                auto& tag = tags[p].way[tagRequest.way];
                tag.valid = tagRequest.tagValid;
                tag.tag = tagRequest.addr >> Q::TagShift;
                d.tagArray.write(tagIndex[p], tags[p]);
            }
            if (writeData) {
                if (!in.lsu_rst)
                    data[p].line[writeWay] = merge(data[p].line[writeWay], request.line, request.bytes);
                const unsigned bit = 1u << writeWay;
                data[p].dirty = (data[p].dirty & ~bit) | (request.dirty ? bit : 0);
                d.dataArray.write(dataIndex[p], data[p]);
            }
            bool firstAtIndex = true;
            for (unsigned earlier = 0; earlier < p; ++earlier)
                firstAtIndex &= index(q.tagStage[earlier].request.addr) != index(request.addr);
            if constexpr (Q::Ways > 1) {
                if (firstAtIndex && (request.tagWrite || (!request.victim && lookup.hit))) {
                    repl[p] = touchWay(repl[p], writeWay);
                    d.replArray.write(dataIndex[p], repl[p]);
                }
            }
        }
        d.rstIndex = in.lsu_rstStart ? 0 : (q.rstIndex + 1) & (Q::Sets - 1);
    }

    // RenameLogic/ActiveListIndexTypes.sv:20 Recovery uses a half-open circular range.
    LLMCPP_HELPER bool flushed(const In& in, unsigned ptr) {
        const unsigned head = in.recovery_flushRangeHeadPtr;
        const unsigned tail = in.recovery_flushRangeTailPtr;
        return in.recovery_toRecoveryPhase && (in.recovery_flushAllInsns ||
            (head <= tail ? ptr >= head && ptr < tail : ptr >= head || ptr < tail));
    }

    // Cache/DCache.sv:1495-1895 Miss and flush sequencing.
    LLMCPP_HELPER void clockMshr(const In& in, const Q& q, const Tmp& t, D& d,
                                unsigned i, bool arrayGrant, unsigned allocator) {
        const auto& m = q.mshr[i];
        const unsigned bit = 1u << i;
        if (in.lsu_rst) {
            d.mshrValid &= ~bit;
            d.mshr.update(i, [](auto& next) {
                next.phase = Q::Invalid;
                next.canRelease = next.loadFlushed = next.store = false;
            });
            return;
        }
        const bool cancelLoad = !m.store && flushed(in, m.activeListPtr);
        const bool release = i == 0 ? in.lsu_makeMSHRCanBeInvalidDirect_0 :
                                     in.lsu_makeMSHRCanBeInvalidDirect_1;
        using Ack = DCache_io::cacheSystem_dcMemAccessReqAck_t;
        using Response = DCache_io::cacheSystem_dcMemAccessResponse_t;
        using Result = DCache_io::cacheSystem_dcMemAccessResult_t;
        const auto ack = in.cacheSystem_dcMemAccessReqAck;
        const auto result = in.cacheSystem_dcMemAccessResult;
        const auto response = in.cacheSystem_dcMemAccessResponse;
        const bool accepted = t.memoryValid && t.memoryClient == i && Ack::ack(ack);
        const bool writeDone = Response::valid(response) && Response::serial(response) == m.wserial;
        const auto& tags = q.tagStage[q.portOutTag[Q::LsuPorts + i]].tags;
        const auto& data = q.dataStage[q.portOutData[Q::LsuPorts + i]];
        if (m.phase == Q::Invalid && allocator == Q::LsuPorts &&
            !(q.cachePhase == Q::Flushing && i == 0) && !cancelLoad && !release)
            return;
        d.mshr.update(i, [&](auto& next) {
            next.loadFlushed = m.loadFlushed || cancelLoad;
            next.canRelease = m.canRelease || cancelLoad || release;
            switch (m.phase) {
            case Q::Invalid: {
                const bool allocate = allocator < Q::LsuPorts &&
                                      !flushed(in, q.lsuTag[allocator].activeListPtr);
                const bool flush = !allocate && q.cachePhase == Q::Flushing && i == 0;
                if (!allocate && !flush) break;
                d.mshrValid |= bit;
                next.newAddr = allocate ? q.lsuTag[allocator].addr : 0;
                next.activeListPtr = allocate ? q.lsuTag[allocator].activeListPtr : 0;
                next.store = allocate && allocator == Q::Store;
                next.uncached = allocate && q.lsuTag[allocator].uncached;
                next.canRelease = next.loadFlushed = false;
                next.victimValid = next.victimDirty = next.newValid = false;
                next.evictWay = next.flushIndex = next.serial = next.wserial = 0;
                if (flush) next.line = 0;
                next.phase = flush ? Q::FlushRequest : next.uncached ? Q::ReadMemory : Q::VictimRequest;
                break;
            }
            case Q::FlushRequest:
            case Q::VictimRequest:
                if (arrayGrant) next.phase = m.phase == Q::FlushRequest ? Q::FlushTag : Q::VictimTag;
                else if (m.phase == Q::VictimRequest && m.loadFlushed) next.phase = Q::Complete;
                break;
            case Q::FlushTag: {
                const auto& tag = tags.way[m.evictWay];
                next.victimValid = tag.valid;
                if (tag.valid)
                    next.victimAddr = (Addr{tag.tag} << Q::TagShift) | (m.flushIndex << Q::OffsetBits);
                next.phase = tag.valid ? Q::FlushData : Q::FlushCheck;
                break;
            }
            case Q::VictimTag:
                next.victimTags = tags;
                next.phase = Q::VictimData;
                break;
            case Q::VictimData:
            case Q::FlushData: {
                if (m.phase == Q::VictimData) {
                    next.evictWay = data.evictWay;
                    const auto& tag = m.victimTags.way[data.evictWay];
                    next.victimValid = tag.valid;
                    if (tag.valid)
                        next.victimAddr = (Addr{tag.tag} << Q::TagShift) |
                                          (index(m.newAddr) << Q::OffsetBits);
                }
                next.line = data.line;
                next.victimDirty = data.dirty;
                next.phase = m.phase == Q::FlushData ?
                    (data.dirty ? Q::FlushWrite : Q::FlushCheck) :
                    (next.victimValid && data.dirty ? Q::VictimWrite : Q::ReadMemory);
                break;
            }
            case Q::FlushWrite:
            case Q::VictimWrite:
            case Q::UncachedWrite:
                if (accepted) {
                    next.wserial = Ack::wserial(ack);
                    next.phase = m.phase == Q::FlushWrite ? Q::FlushResponse :
                                 m.phase == Q::VictimWrite ? Q::VictimResponse : Q::UncachedResponse;
                }
                break;
            case Q::FlushResponse:
            case Q::VictimResponse:
                if (writeDone || !m.victimValid || !m.victimDirty)
                    next.phase = m.phase == Q::FlushResponse ? Q::FlushCheck : Q::ReadMemory;
                break;
            case Q::FlushCheck:
                next.evictWay = (m.evictWay + 1) % Q::Ways;
                if (next.evictWay == 0) next.flushIndex = (m.flushIndex + 1) % Q::Sets;
                next.victimValid = next.victimDirty = false;
                next.serial = next.wserial = 0;
                next.line = 0;
                if (next.evictWay == 0 && next.flushIndex == 0) {
                    next.phase = Q::Invalid;
                    d.mshrValid &= ~bit;
                } else {
                    next.phase = Q::FlushRequest;
                }
                break;
            case Q::ReadMemory:
                next.victimValid = false;
                if (accepted) {
                    next.serial = Ack::serial(ack);
                    next.phase = Q::ReceiveMemory;
                }
                break;
            case Q::ReceiveMemory:
                if (Result::valid(result) && Result::serial(result) == m.serial) {
                    next.line = Result::data(result);
                    next.newValid = true;
                    next.phase = m.store ? Q::MergeStore : m.uncached ? Q::Complete : Q::Fill;
                }
                break;
            case Q::MergeStore:
                next.line = merge(m.line, in.lsu_dcWriteData, in.lsu_dcWriteByteWE);
                next.phase = m.uncached ? Q::UncachedWrite : Q::Fill;
                break;
            case Q::UncachedResponse:
                if (!m.newValid || writeDone) next.phase = Q::Complete;
                break;
            case Q::Fill:
                if (arrayGrant || m.loadFlushed) next.phase = Q::Complete;
                break;
            case Q::Complete:
                if (m.canRelease || m.store) {
                    next.phase = Q::Invalid;
                    d.mshrValid &= ~bit;
                }
                break;
            }
        });
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 20 outputs:
    //   cacheSystem_dcFlushComplete cacheSystem_dcFlushReqAck cacheSystem_dcMemAccessReq lsu_dcReadBusy
    //   lsu_dcReadData lsu_dcReadHit lsu_dcWriteBusy lsu_dcWriteHit lsu_loadHasAllocatedMSHR lsu_loadMSHRID
    //   lsu_mshrAddrHit lsu_mshrAddrHitMSHRID lsu_mshrPhase_0 lsu_mshrPhase_1 lsu_mshrReadData lsu_mshrReadHit
    //   lsu_mshrValid_0 lsu_mshrValid_1 lsu_storeHasAllocatedMSHR lsu_storeMSHRID
    out.cacheSystem_dcFlushComplete = q.cachePhase == Q::FlushComplete;
    out.cacheSystem_dcFlushReqAck = q.cachePhase == Q::Normal && !q.mshrValid;
    memoryRequest(q, t, out);
    lookupTags(q, t);
    allocateMisses(q, t, out);
    const auto& load = t.lookup[q.portOutTag[Q::Load]];
    out.lsu_dcReadData = q.dataStage[q.portOutData[Q::Load]].line;
    out.lsu_mshrAddrHit = load.addrHit;
    out.lsu_mshrAddrHitMSHRID = load.mshrId;
    out.lsu_mshrReadData = load.addrHit ? q.mshr[load.mshrId].line : 0;
    out.lsu_mshrReadHit = load.readHit;
    out.lsu_mshrPhase_0 = q.mshr[0].phase;
    out.lsu_mshrPhase_1 = q.mshr[1].phase;
    out.lsu_mshrValid_0 = q.mshrValid & 1;
    out.lsu_mshrValid_1 = (q.mshrValid >> 1) & 1;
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
    out.lsu_dcWriteReqAck = q.cachePhase != Q::Flushing && in.lsu_dcWriteReq &&
                           (Q::Ports > 1 || !in.lsu_dcReadReq);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // Cache/DCache.sv:337 LSU requests precede MSHRs at the array arbiter.
    const bool lsuEnabled = q.cachePhase != Q::Flushing;
    const bool loadReq = lsuEnabled && in.lsu_dcReadReq;
    const bool storeReq = lsuEnabled && in.lsu_dcWriteReq;
    Request load{};
    load.addr = in.lsu_dcReadAddr_0;
    load.tagValid = true;
    Request store{};
    store.addr = in.lsu_dcWriteAddr;
    store.tagValid = true;
    store.line = in.lsu_dcWriteData;
    store.bytes = in.lsu_dcWriteByteWE;
    store.storeHitWrite = store.dirty = true;

    Request selected[Q::Ports]{};
    unsigned route[Q::Clients]{};
    unsigned portsUsed = 0, grants = 0;
    const auto grant = [&](unsigned client, const Request& req) {
        selected[portsUsed] = req;
        route[client] = portsUsed++;
        grants |= 1u << client;
    };
    if (loadReq) grant(Q::Load, load);
    if (storeReq && portsUsed < Q::Ports) grant(Q::Store, store);
    for (unsigned i = 0; i < Q::Mshrs && portsUsed < Q::Ports; ++i)
        if (requestsArray(q.mshr[i].phase)) grant(Q::LsuPorts + i, missRequest(q.mshr[i]));
    for (unsigned p = portsUsed; p < Q::Ports; ++p) selected[p] = load;

    clockArrays(in, q, t, d, selected);
    for (unsigned client = 0; client < Q::Clients; ++client) {
        d.portOutTag.set(client, in.lsu_rst ? 0 : route[client]);
        d.portOutData.set(client, in.lsu_rst ? 0 : q.portOutTag[client]);
    }
    d.lsuGrants = in.lsu_rst ? 0 : grants & ((1u << Q::LsuPorts) - 1);
    if (!in.lsu_rst) {
        d.lsuTag.set(Q::Load, {load.addr, in.lsu_dcReadActiveListPtr, bool(in.lsu_dcReadUncachable)});
        d.lsuTag.set(Q::Store, {store.addr, 0, bool(in.lsu_dcWriteUncachable)});
    }

    for (unsigned i = 0; i < Q::Mshrs; ++i) {
        unsigned allocator = Q::LsuPorts;
        for (unsigned client = 0; client < Q::LsuPorts; ++client)
            if (t.allocation[client] == i) allocator = client;
        clockMshr(in, q, t, d, i, (grants >> (Q::LsuPorts + i)) & 1, allocator);
    }

    // Cache/DCache.sv:160 The controller waits for MSHRs before starting a flush.
    if (in.lsu_rst || (q.cachePhase == Q::FlushComplete && in.cacheSystem_flushComplete)) {
        d.cachePhase = Q::Normal;
    } else if (q.cachePhase == Q::Normal && !q.mshrValid && in.cacheSystem_dcFlushReq) {
        d.cachePhase = Q::Flushing;
    } else if (q.cachePhase == Q::Flushing && q.mshr[0].phase == Q::FlushCheck &&
               q.mshr[0].flushIndex == Q::Sets - 1 && q.mshr[0].evictWay == Q::Ways - 1) {
        d.cachePhase = Q::FlushComplete;
    }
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
