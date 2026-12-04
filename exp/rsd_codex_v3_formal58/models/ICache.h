// ICache model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module ICache, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/ICache_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/ICache_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/ICache_io.h"
struct ICache {
  using In = ICache_In; using Out = ICache_Out; using Care = ICache_Care; using Out_S = ICache_Out_S;
  using In_0 = ICache_In_0; using Out_0 = ICache_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      enum Phase : uint8_t {
        ReadCache, MissRequest, MissReceive, MissWrite, FlushPrepare, FlushProcessing, FlushComplete
      };
      using Index = rsd_cfg::uint_for_t<rsd_cfg::ICACHE_INDEX_BIT_WIDTH>;
      using Tag = rsd_cfg::uint_for_t<rsd_cfg::ICACHE_TAG_BIT_WIDTH>;
      using NRU = rsd_cfg::uint_for_t<rsd_cfg::ICACHE_WAY_NUM>;
      using Result = ICache_io::cacheSystem_icMemAccessResult_t;
      using Line = decltype(Result::data(llmcpp::u128{}));
      struct WayData {
        Line data{};
        Tag tag{};
        bool valid{};
      };
      struct WayRamTag;
      struct NruRamTag;
      llmcpp::Sram<WayData, rsd_cfg::ICACHE_INDEX_NUM * rsd_cfg::ICACHE_WAY_NUM,
                   rsd_cfg::ICACHE_WAY_NUM, WayRamTag> tagValidArray;
      llmcpp::Sram<NRU, rsd_cfg::ICACHE_INDEX_NUM, 1, NruRamTag> nruStateArray;
      llmcpp::DArr<WayData, rsd_cfg::ICACHE_WAY_NUM> readWayData;
      NRU readNRUState{};
      Index rstIndex{};
      Phase regPhase{};
      bool regFlushStart{}, regFlush{}, regFlushReqAck{};
      bool regMissValid{};
      Index regMissIndex{};
      Tag regMissTag{};
      rsd_cfg::uint_for_t<rsd_cfg::MEM_ACCESS_SERIAL_BIT_SIZE> regSerial{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::Index readIndex{};
      Q::Tag readTag{};
      unsigned hitWay{};
      bool hit{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ICache, ICacheArray, ICacheNRUStateArray, and ICacheHitLogic.
    // State exposes the memory request and flush handshake. Phase 0 selects fetch data and hits.
    // Next advances the controller and clocks the read-first arrays.
    static constexpr unsigned Ways = rsd_cfg::ICACHE_WAY_NUM;
    static constexpr unsigned IndexMask = rsd_cfg::ICACHE_INDEX_NUM - 1;
    static constexpr unsigned LineOffsetBits = rsd_cfg::ICACHE_LINE_BYTE_NUM_BIT_WIDTH;
    static constexpr unsigned TagOffset = LineOffsetBits + rsd_cfg::ICACHE_INDEX_BIT_WIDTH;
    static constexpr unsigned LineWords = rsd_cfg::ICACHE_LINE_INSN_NUM;
    static constexpr auto WayMask = llmcpp::bit_mask<Ways>();

    // Cache/ICache.sv:159 Address decomposition for the cache arrays.
    LLMCPP_HELPER Q::Index GetICacheIndex(uint32_t addr) {
      return (addr >> LineOffsetBits) & IndexMask;
    }

    // Cache/ICache.sv:193 NRU marks an accessed way and clears the other bits when full.
    LLMCPP_HELPER Q::NRU UpdateNRUState(Q::NRU state, unsigned way) {
      const auto accessed = uint64_t{1} << way;
      const auto updated = state | accessed;
      return updated == WayMask ? accessed : updated;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 3 outputs:
    //   cacheSystem_icFlushComplete cacheSystem_icFlushReqAck cacheSystem_icMemAccessReq
    using Req = ICache_io::cacheSystem_icMemAccessReq_t;
    out.cacheSystem_icFlushComplete = q.regPhase == Q::FlushComplete;
    out.cacheSystem_icFlushReqAck = q.regFlushReqAck;
    out.cacheSystem_icMemAccessReq = 0;
    Req::set_valid(out.cacheSystem_icMemAccessReq, q.regMissValid);
    Req::set_addr(out.cacheSystem_icMemAccessReq,
                  (uint32_t{q.regMissTag} << TagOffset) |
                  (uint32_t{q.regMissIndex} << LineOffsetBits));
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   next_icReadDataOut_0 next_icReadDataOut_1 next_icReadHit_0 next_icReadHit_1
    //   inputs that become readable at this phase (9):
    //     cacheSystem_flushComplete cacheSystem_icFlushReq cacheSystem_icMemAccessReqAck
    //     cacheSystem_icMemAccessResult cacheSystem_rst next_icRE next_icReadAddrIn port_rst port_rstStart
    t.readIndex = GetICacheIndex(in.next_icReadAddrIn);
    t.readTag = in.next_icReadAddrIn >> TagOffset;
    for (unsigned way = 0; way < Ways; ++way) {
      const auto& line = q.readWayData[way];
      if (line.valid && line.tag == t.readTag) {
        t.hit = true;
        t.hitWay = way;
        break;
      }
    }

    const unsigned head = (in.next_icReadAddrIn >> rsd_cfg::INSN_ADDR_BIT_WIDTH) & (LineWords - 1);
    const bool hit = t.hit && q.regPhase == Q::ReadCache && in.next_icRE;
    // Data always comes from the selected way, defaulting to way zero on a miss.
    const auto& line = q.readWayData[t.hitWay].data;
    const auto readWord = [&](unsigned word) {
      return sv::bits(line, (word & (LineWords - 1)) * rsd_cfg::INSN_WIDTH,
                           rsd_cfg::INSN_WIDTH);
    };
    out.next_icReadDataOut_0 = readWord(head);
    out.next_icReadDataOut_1 = readWord(head + 1);
    out.next_icReadHit_0 = hit;
    out.next_icReadHit_1 = hit && head + 1 < LineWords;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const auto nextReadIndex = GetICacheIndex(in.port_icNextReadAddrIn);
    for (unsigned way = 0; way < Ways; ++way)
      d.readWayData.set(way, q.tagValidArray[nextReadIndex * Ways + way]);
    d.readNRUState = q.nruStateArray[nextReadIndex];

    const bool clear = in.port_rst || q.regFlush;
    d.rstIndex = (in.port_rstStart || q.regFlushStart) ? 0 : (q.rstIndex + 1) & IndexMask;
    if (clear) {
      // Invalidation writes the current memory payload and miss tag with a cleared valid bit.
      const Q::WayData invalid{Q::Result::data(in.cacheSystem_icMemAccessResult), q.regMissTag, false};
      for (unsigned way = 0; way < Ways; ++way)
        d.tagValidArray.write(q.rstIndex * Ways + way, invalid);
      d.nruStateArray.write(q.rstIndex, 0);
    }

    if (in.port_rst) {
      d.regPhase = Q::ReadCache;
      d.regMissValid = false;
      d.regMissIndex = 0;
      d.regMissTag = 0;
      d.regSerial = 0;
      d.regFlushStart = false;
      d.regFlush = false;
      d.regFlushReqAck = true;
      return;
    }

    using Ack = ICache_io::cacheSystem_icMemAccessReqAck_t;
    switch (q.regPhase) {
      case Q::ReadCache:
        if (in.cacheSystem_icFlushReq) {
          d.regPhase = Q::FlushPrepare;
          d.regFlushStart = true;
          d.regFlush = true;
          d.regFlushReqAck = false;
        } else if (in.next_icRE && !t.hit) {
          d.regPhase = Q::MissRequest;
          d.regMissValid = true;
          d.regMissIndex = t.readIndex;
          d.regMissTag = t.readTag;
          d.regFlushReqAck = false;
        } else if (in.next_icRE && !clear) {
          d.nruStateArray.write(t.readIndex, UpdateNRUState(q.readNRUState, t.hitWay));
        }
        break;
      case Q::MissRequest:
        if (Ack::ack(in.cacheSystem_icMemAccessReqAck)) {
          d.regPhase = Q::MissReceive;
          d.regMissValid = false;
          d.regSerial = Ack::serial(in.cacheSystem_icMemAccessReqAck);
        }
        break;
      case Q::MissReceive:
        if (Q::Result::valid(in.cacheSystem_icMemAccessResult) &&
            Q::Result::serial(in.cacheSystem_icMemAccessResult) == q.regSerial) {
          d.regPhase = Q::MissWrite;
          if (!clear) {
            unsigned wayToEvict = 0;
            LLMCPP_FOR_EACH_BIT(way, Ways, WayMask & ~uint64_t{q.readNRUState}) {
              wayToEvict = way;
              break;
            }
            d.tagValidArray.write(q.regMissIndex * Ways + wayToEvict,
                {Q::Result::data(in.cacheSystem_icMemAccessResult), q.regMissTag, true});
          }
        }
        break;
      case Q::MissWrite:
        d.regFlushReqAck = true;
        d.regPhase = Q::ReadCache;
        break;
      case Q::FlushPrepare:
        d.regFlushStart = false;
        d.regMissTag = 0;
        d.regPhase = Q::FlushProcessing;
        break;
      case Q::FlushProcessing:
        if (q.rstIndex == IndexMask) {
          d.regFlush = false;
          d.regPhase = Q::FlushComplete;
        }
        break;
      case Q::FlushComplete:
        if (in.cacheSystem_flushComplete) {
          d.regFlushReqAck = true;
          d.regPhase = Q::ReadCache;
        }
        break;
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
static_assert(std::is_same_v<ICache::In, ICache_In> && std::is_same_v<ICache::Out, ICache_Out> && ICache::kFrameV3, "ICache: the generated frame was changed");
