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
      using Index = rsd_cfg::uint_for_t<rsd_cfg::ICACHE_INDEX_BIT_WIDTH>;
      using Tag = rsd_cfg::uint_for_t<rsd_cfg::ICACHE_TAG_BIT_WIDTH>;
      using WayMask = rsd_cfg::uint_for_t<rsd_cfg::ICACHE_WAY_NUM>;
      using Line = decltype(ICache_io::cacheSystem_icMemAccessResult_t::data(
          ICache_In{}.cacheSystem_icMemAccessResult));

      enum ICachePhase : uint8_t {
        ICACHE_PHASE_READ_CACHE,
        ICACHE_PHASE_MISS_READ_MEM_REQUEST,
        ICACHE_PHASE_MISS_READ_MEM_RECEIVE,
        ICACHE_PHASE_MISS_WRITE_CACHE,
        ICACHE_PHASE_FLUSH_PREPARE,
        ICACHE_PHASE_FLUSH_PROCESSING,
        ICACHE_PHASE_FLUSH_COMPLETE,
      };
      struct WayData {
        Line data{};
        Tag tag{};
      };

      llmcpp::DArr<WayData, rsd_cfg::ICACHE_INDEX_NUM * rsd_cfg::ICACHE_WAY_NUM> array;
      llmcpp::DArr<WayMask, rsd_cfg::ICACHE_INDEX_NUM> valid;
      llmcpp::DArr<WayMask, rsd_cfg::ICACHE_INDEX_NUM> nruStateArray;
      llmcpp::DArr<WayData, rsd_cfg::ICACHE_WAY_NUM> readWayData;
      WayMask readValid{}, readNRUState{};
      Index rstIndex{};

      ICachePhase regPhase{};
      Index regMissIndex{};
      Tag regMissTag{};
      rsd_cfg::uint_for_t<rsd_cfg::MEM_ACCESS_SERIAL_BIT_SIZE> regSerial{};
      bool regMissValid{}, regFlushStart{}, regFlush{}, regFlushReqAck{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::Tag readTag{};
      unsigned hitWay{};
      bool hit{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ICache, ICacheArray, ICacheNRUStateArray and ICacheHitLogic: state drives
    // memory/flush outputs, ph_0 selects fetch words, and ph_next clocks the RAMs and controller.
    static constexpr unsigned kLineOffset = rsd_cfg::ICACHE_LINE_BYTE_NUM_BIT_WIDTH;
    static constexpr unsigned kTagOffset = rsd_cfg::PHY_ADDR_WIDTH - rsd_cfg::ICACHE_TAG_BIT_WIDTH;
    static constexpr unsigned kIndexMask = rsd_cfg::ICACHE_INDEX_NUM - 1;
    static constexpr unsigned kWordMask = rsd_cfg::ICACHE_LINE_INSN_NUM - 1;
    static constexpr uint64_t kWayMask = ~uint64_t{} >> (64 - rsd_cfg::ICACHE_WAY_NUM);
    using Address = rsd_cfg::uint_for_t<rsd_cfg::PHY_ADDR_WIDTH>;
    using Request = ICache_io::cacheSystem_icMemAccessReq_t;
    using Ack = ICache_io::cacheSystem_icMemAccessReqAck_t;
    using Result = ICache_io::cacheSystem_icMemAccessResult_t;

    // Cache/ICache.sv:51 and :115 — a reset or flush invalidates one set per edge.
    LLMCPP_HELPER void ResetSet(const In& in, const Q& q, D& d) {
      const auto data = Result::data(in.cacheSystem_icMemAccessResult);
      const unsigned base = q.rstIndex * rsd_cfg::ICACHE_WAY_NUM;
      for (unsigned way = 0; way < rsd_cfg::ICACHE_WAY_NUM; ++way) {
        auto& entry = d.array.at(base + way);
        // The RAM still writes tag and payload when clearing valid.
        entry.tag = q.regMissTag;
        entry.data = data;
      }
      d.valid.at(q.rstIndex) = 0;
      d.nruStateArray.at(q.rstIndex) = 0;
    }

    // Cache/ICache.sv:176 — assemble the aligned miss address from tag and index.
    LLMCPP_HELPER Address GetFullPhyAddr(Q::Index index, Q::Tag tag) {
      return (Address{tag} << kTagOffset) | (Address{index} << kLineOffset);
    }

    // Cache/ICache.sv:183 — slice the set, tag and instruction index from the packed address.
    LLMCPP_HELPER Q::Index GetICacheIndex(Address addr) {
      return (addr >> kLineOffset) & kIndexMask;
    }
    LLMCPP_HELPER Q::Tag GetICacheTag(Address addr) {
      return addr >> kTagOffset;
    }
    LLMCPP_HELPER unsigned GetICacheLineInsnIndex(Address addr) {
      return (addr >> rsd_cfg::INSN_ADDR_BIT_WIDTH) & kWordMask;
    }

    // Cache/ICache.sv:208 — start a fresh NRU round once every way has been touched.
    LLMCPP_HELPER Q::WayMask UpdateNRUState(Q::WayMask state, unsigned hitWay) {
      const uint64_t accessed = uint64_t{1} << hitWay;
      const uint64_t updated = state | accessed;
      return updated == kWayMask ? accessed : updated;
    }

    // Cache/ICache.sv:220 — choose the first unused way, defaulting to way zero.
    LLMCPP_HELPER unsigned DecideWayToEvictByNRUState(Q::WayMask state) {
      const auto unused = kWayMask & ~uint64_t{state};
      return unused ? __builtin_ctzll(unused) : 0;
    }

    // Cache/ICache.sv:287 — look only at valid ways; the lowest matching way wins.
    LLMCPP_HELPER void FindHit(const In_0& in, const Q& q, Tmp& t) {
      t.readTag = GetICacheTag(in.next_icReadAddrIn);
      for (uint64_t ways = q.readValid; ways; ways &= ways - 1) {
        const unsigned way = __builtin_ctzll(ways);
        if (q.readWayData[way].tag == t.readTag) {
          t.hit = true;
          t.hitWay = way;
          break;
        }
      }
    }

    // Cache/ICache.sv:151 and :355 — payload wraps within the line, but hits do not.
    template <class Word, class Hit>
    LLMCPP_HELPER void ReadInsn(const Q::Line& line, unsigned wordPtr, bool hitIn,
                                Word& word, Hit& hit) {
      word = sv::bits(line, (wordPtr & kWordMask) * rsd_cfg::INSN_WIDTH, rsd_cfg::INSN_WIDTH);
      hit = hitIn && wordPtr < rsd_cfg::ICACHE_LINE_INSN_NUM;
    }

    // Cache/ICache.sv:376 — advance miss and flush handshakes, with flush priority on reads.
    LLMCPP_HELPER void AdvanceController(const In& in, const Q& q, const Tmp& t, D& d,
                                         bool& fill, bool& nruStateWE) {
      switch (q.regPhase) {
        case Q::ICACHE_PHASE_READ_CACHE:
          if (in.cacheSystem_icFlushReq) {
            d.regPhase = Q::ICACHE_PHASE_FLUSH_PREPARE;
            d.regFlushStart = true;
            d.regFlush = true;
            d.regFlushReqAck = false;
          } else if (in.next_icRE) {
            nruStateWE = t.hit;
            if (!t.hit) {
              d.regPhase = Q::ICACHE_PHASE_MISS_READ_MEM_REQUEST;
              d.regMissValid = true;
              d.regMissIndex = GetICacheIndex(in.next_icReadAddrIn);
              d.regMissTag = t.readTag;
              d.regFlushReqAck = false;
            }
          }
          break;
        case Q::ICACHE_PHASE_MISS_READ_MEM_REQUEST:
          if (Ack::ack(in.cacheSystem_icMemAccessReqAck)) {
            d.regPhase = Q::ICACHE_PHASE_MISS_READ_MEM_RECEIVE;
            d.regSerial = Ack::serial(in.cacheSystem_icMemAccessReqAck);
            d.regMissValid = false;
          }
          break;
        case Q::ICACHE_PHASE_MISS_READ_MEM_RECEIVE:
          fill = Result::valid(in.cacheSystem_icMemAccessResult) &&
                 Result::serial(in.cacheSystem_icMemAccessResult) == q.regSerial;
          if (fill) d.regPhase = Q::ICACHE_PHASE_MISS_WRITE_CACHE;
          break;
        case Q::ICACHE_PHASE_MISS_WRITE_CACHE:
          d.regFlushReqAck = true;
          d.regPhase = Q::ICACHE_PHASE_READ_CACHE;
          break;
        case Q::ICACHE_PHASE_FLUSH_PREPARE:
          d.regFlushStart = false;
          d.regMissTag = 0;
          d.regPhase = Q::ICACHE_PHASE_FLUSH_PROCESSING;
          break;
        case Q::ICACHE_PHASE_FLUSH_PROCESSING:
          if (q.rstIndex == kIndexMask) {
            d.regFlush = false;
            d.regPhase = Q::ICACHE_PHASE_FLUSH_COMPLETE;
          }
          break;
        case Q::ICACHE_PHASE_FLUSH_COMPLETE:
          if (in.cacheSystem_flushComplete) {
            d.regFlushReqAck = true;
            d.regPhase = Q::ICACHE_PHASE_READ_CACHE;
          }
          break;
        default:
          d.regPhase = Q::ICACHE_PHASE_READ_CACHE;
          break;
      }
    }

    // Primitives/RAM.sv:38 — register old contents even for a simultaneous write to the same set.
    LLMCPP_HELPER void ReadArrays(Q::Index nextReadIndex, const Q& q, D& d) {
      const unsigned base = nextReadIndex * rsd_cfg::ICACHE_WAY_NUM;
      for (unsigned way = 0; way < rsd_cfg::ICACHE_WAY_NUM; ++way) {
        d.readWayData.at(way) = q.array[base + way];
      }
      d.readValid = q.valid[nextReadIndex];
      d.readNRUState = q.nruStateArray[nextReadIndex];
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 3 outputs:
    //   cacheSystem_icFlushComplete cacheSystem_icFlushReqAck cacheSystem_icMemAccessReq
    out.cacheSystem_icFlushComplete = q.regPhase == Q::ICACHE_PHASE_FLUSH_COMPLETE;
    out.cacheSystem_icFlushReqAck = q.regFlushReqAck;
    out.cacheSystem_icMemAccessReq = 0;
    Request::set_valid(out.cacheSystem_icMemAccessReq, q.regMissValid);
    Request::set_addr(out.cacheSystem_icMemAccessReq, GetFullPhyAddr(q.regMissIndex, q.regMissTag));
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   next_icReadDataOut_0 next_icReadDataOut_1 next_icReadHit_0 next_icReadHit_1
    //   inputs that become readable at this phase (9):
    //     cacheSystem_flushComplete cacheSystem_icFlushReq cacheSystem_icMemAccessReqAck
    //     cacheSystem_icMemAccessResult cacheSystem_rst next_icRE next_icReadAddrIn port_rst port_rstStart
    FindHit(in, q, t);
    const bool hitIn = t.hit && q.regPhase == Q::ICACHE_PHASE_READ_CACHE && in.next_icRE;
    const unsigned headWordPtr = GetICacheLineInsnIndex(in.next_icReadAddrIn);
    const auto& line = q.readWayData[t.hitWay].data;
    ReadInsn(line, headWordPtr, hitIn, out.next_icReadDataOut_0, out.next_icReadHit_0);
    ReadInsn(line, headWordPtr + 1, hitIn, out.next_icReadDataOut_1, out.next_icReadHit_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    ReadArrays(GetICacheIndex(in.port_icNextReadAddrIn), q, d);

    // Cache/ICache.sv:73 and :128 — all counters share the same clock and reset-start.
    d.rstIndex = (in.port_rstStart || q.regFlushStart) ? 0 : (q.rstIndex + 1) & kIndexMask;
    if (in.port_rst || q.regFlush) ResetSet(in, q, d);

    // Cache/ICache.sv:241, :481 and :498 — reset the controller independently of the RAM sweep.
    if (in.port_rst) {
      d.regPhase = Q::ICACHE_PHASE_READ_CACHE;
      d.regMissValid = false;
      d.regMissIndex = 0;
      d.regMissTag = 0;
      d.regSerial = 0;
      d.regFlush = false;
      d.regFlushStart = false;
      d.regFlushReqAck = true;
      return;
    }

    bool fill = false;
    bool nruStateWE = false;
    AdvanceController(in, q, t, d, fill, nruStateWE);
    if (q.regFlush) return;

    if (fill) {
      const unsigned way = DecideWayToEvictByNRUState(q.readNRUState);
      auto& entry = d.array.at(q.regMissIndex * rsd_cfg::ICACHE_WAY_NUM + way);
      entry.tag = q.regMissTag;
      entry.data = Result::data(in.cacheSystem_icMemAccessResult);
      d.valid.at(q.regMissIndex) = q.valid[q.regMissIndex] | (uint64_t{1} << way);
    }
    if (nruStateWE) {
      const auto readIndex = GetICacheIndex(in.next_icReadAddrIn);
      d.nruStateArray.at(readIndex) = UpdateNRUState(q.readNRUState, t.hitWay);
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
