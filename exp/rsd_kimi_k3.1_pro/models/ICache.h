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
      // ICacheArray tag/data rows and their registered BlockDualPortRAM outputs.
      struct WayData {
        uint64_t data{};
        rsd::ICacheTagValidPath meta{};
      };
      llmcpp::DArr<WayData, rsd_cfg::ICACHE_INDEX_NUM * rsd_cfg::ICACHE_WAY_NUM> wayData{};
      llmcpp::DArr<WayData, rsd_cfg::ICACHE_WAY_NUM> readWayData{};

      // ICacheNRUStateArray storage and registered output. All reset counters
      // in the way arrays and NRU array receive identical signals.
      llmcpp::DArr<uint8_t, rsd_cfg::ICACHE_INDEX_NUM> nruStateArray{};
      uint8_t readNRUState{}, rstIndex{};

      // Main ICache controller and miss/flush registers.
      uint8_t regPhase{};
      uint8_t regMissValid{};
      uint8_t regMissIndex{};
      uint16_t regMissTag{};
      uint8_t regSerial{};
      uint8_t regFlushStart{}, regFlush{}, regFlushReqAck{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint8_t readIndex{};
      uint16_t readTag{};
      uint8_t hitArray{}, hitWay{}, wayToEvict{};
      uint8_t updatedNRUState{};
      bool hit{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Cache/ICache.sv and Primitives/RAM.sv: ph_state exposes registered miss
    // and flush outputs; ph_0 reads the registered ways and forms fetch hits;
    // ph_next advances the controller and all synchronous RAMs.
    static constexpr uint8_t ICACHE_PHASE_READ_CACHE = 0;
    static constexpr uint8_t ICACHE_PHASE_MISS_READ_MEM_REQUEST = 1;
    static constexpr uint8_t ICACHE_PHASE_MISS_READ_MEM_RECEIVE = 2;
    static constexpr uint8_t ICACHE_PHASE_MISS_WRITE_CACHE = 3;
    static constexpr uint8_t ICACHE_PHASE_FLUSH_PREPARE = 4;
    static constexpr uint8_t ICACHE_PHASE_FLUSH_PROCESSING = 5;
    static constexpr uint8_t ICACHE_PHASE_FLUSH_COMPLETE = 6;

    // Cache/ICache.sv:176-205, PC/index/tag/line-address conversions.
    LLMCPP_HELPER uint32_t GetFullPhyAddr(uint8_t index, uint16_t tag) {
      return (uint32_t{tag} << (rsd_cfg::ICACHE_INDEX_BIT_WIDTH +
                                rsd_cfg::ICACHE_LINE_BYTE_NUM_BIT_WIDTH)) |
             (uint32_t{index} << rsd_cfg::ICACHE_LINE_BYTE_NUM_BIT_WIDTH);
    }
    LLMCPP_HELPER uint8_t GetICacheIndex(uint32_t addr) {
      const uint32_t mask = (uint32_t{1} << rsd_cfg::ICACHE_INDEX_BIT_WIDTH) - 1;
      return (addr >> rsd_cfg::ICACHE_LINE_BYTE_NUM_BIT_WIDTH) & mask;
    }
    LLMCPP_HELPER uint16_t GetICacheTag(uint32_t addr) {
      return addr >> (rsd_cfg::PHY_ADDR_WIDTH - rsd_cfg::ICACHE_TAG_BIT_WIDTH);
    }
    LLMCPP_HELPER uint8_t GetICacheLineInsnIndex(uint32_t addr) {
      const uint32_t mask = (uint32_t{1} << (rsd_cfg::ICACHE_LINE_BYTE_NUM_BIT_WIDTH -
                                             rsd_cfg::INSN_ADDR_BIT_WIDTH)) - 1;
      return (addr >> rsd_cfg::INSN_ADDR_BIT_WIDTH) & mask;
    }
    LLMCPP_HELPER unsigned WayIndex(unsigned way, unsigned index) {
      return way * rsd_cfg::ICACHE_INDEX_NUM + index;
    }

    // Cache/ICache.sv:208-228, NRU update and rightmost-zero eviction choice.
    LLMCPP_HELPER uint8_t UpdateNRUState(uint8_t state, uint8_t way) {
      const uint8_t all = (uint8_t{1} << rsd_cfg::ICACHE_WAY_NUM) - 1;
      const uint8_t accessed = state | (uint8_t{1} << way);
      return accessed == all ? (uint8_t{1} << way) : accessed;
    }
    LLMCPP_HELPER uint8_t DecideWayToEvictByNRUState(uint8_t state) {
      const uint8_t mask = (uint8_t{1} << rsd_cfg::ICACHE_WAY_NUM) - 1;
      return ((state | uint8_t(state + 1)) ^ state) & mask;
    }

    // Cache/ICache.sv:287-302, current read address and per-way tag hits.
    LLMCPP_HELPER void ReadAddressAndHit(const In_0& in, const Q& q, Tmp& t) {
      t.readIndex = GetICacheIndex(in.next_icReadAddrIn);
      t.readTag = GetICacheTag(in.next_icReadAddrIn);
      t.hitArray = 0;
      t.hitWay = 0;
      bool found = false;
      for (unsigned way = 0; way < rsd_cfg::ICACHE_WAY_NUM; way++) {
        const auto& row = q.readWayData[way];
        const bool wayHit = row.meta.valid && row.meta.tag == t.readTag;
        t.hitArray |= uint8_t{wayHit} << way;
        if (wayHit && !found) {
          t.hitWay = way;
          found = true;
        }
      }
      t.hit = t.hitArray != 0;
    }

    // Cache/ICache.sv:327-337, replacement decisions use registered NRU read data.
    LLMCPP_HELPER void NRUStateAccess(const Q& q, Tmp& t) {
      t.updatedNRUState = UpdateNRUState(q.readNRUState, t.hitWay);
      const uint8_t oneHot = DecideWayToEvictByNRUState(q.readNRUState);
      t.wayToEvict = 0;
      bool found = false;
      for (unsigned way = 0; way < rsd_cfg::ICACHE_WAY_NUM; way++) {
        if (((oneHot >> way) & 1) && !found) {
          t.wayToEvict = way;
          found = true;
        }
      }
    }

    // Cache/ICache.sv:142-162 and 355-368, per-word hits and wrapped line reads.
    LLMCPP_HELPER void HitLogicAndRead(const In_0& in, const Q& q, const Tmp& t, Out_0& out) {
      const uint8_t headWordPtr = GetICacheLineInsnIndex(in.next_icReadAddrIn);
      const bool hitIn = t.hit && q.regPhase == ICACHE_PHASE_READ_CACHE && in.next_icRE;
      uint32_t data[rsd_cfg::FETCH_WIDTH];
      uint8_t readHit[rsd_cfg::FETCH_WIDTH];
      const auto& line = q.readWayData[t.hitWay].data;
      for (unsigned i = 0; i < rsd_cfg::FETCH_WIDTH; i++) {
        const unsigned countWidth = rsd_cfg::ICACHE_LINE_BYTE_NUM_BIT_WIDTH -
                                    rsd_cfg::INSN_ADDR_BIT_WIDTH + 1;
        const unsigned countMask = (1u << countWidth) - 1;
        const unsigned countPtr = (headWordPtr + i) & countMask;
        const unsigned indexMask = rsd_cfg::ICACHE_LINE_INSN_NUM - 1;
        const unsigned wordPtr = (headWordPtr + i) & indexMask;
        readHit[i] = (countPtr & (1u << (countWidth - 1))) ? 0 : hitIn;
        data[i] = line >> (wordPtr * rsd_cfg::INSN_BYTE_WIDTH * 8);
      }
      out.next_icReadDataOut_0 = data[0];
      out.next_icReadDataOut_1 = data[1];
      out.next_icReadHit_0 = readHit[0];
      out.next_icReadHit_1 = readHit[1];
    }

    // Cache/ICache.sv:376-510, non-blocking miss and flush state machine.
    LLMCPP_HELPER void AdvanceController(const In& in, const Q& q, const Tmp& t, D& d) {
      using Ack = ICache_io::cacheSystem_icMemAccessReqAck_t;
      uint8_t nextPhase = q.regPhase;
      uint8_t nextMissValid = q.regMissValid;
      uint8_t nextMissIndex = q.regMissIndex;
      uint16_t nextMissTag = q.regMissTag;
      uint8_t nextSerial = q.regSerial;
      uint8_t nextFlushStart = q.regFlushStart;
      uint8_t nextFlush = q.regFlush;
      uint8_t nextFlushReqAck = q.regFlushReqAck;

      switch (q.regPhase) {
        case ICACHE_PHASE_READ_CACHE:
          if (in.cacheSystem_icFlushReq) {
            nextPhase = ICACHE_PHASE_FLUSH_PREPARE;
            nextFlushStart = true;
            nextFlush = true;
            nextFlushReqAck = false;
          } else if (in.next_icRE && !t.hit) {
            nextPhase = ICACHE_PHASE_MISS_READ_MEM_REQUEST;
            nextMissValid = true;
            nextMissIndex = t.readIndex;
            nextMissTag = t.readTag;
            nextFlushReqAck = false;
          }
          break;
        case ICACHE_PHASE_MISS_READ_MEM_REQUEST:
          if (Ack::ack(in.cacheSystem_icMemAccessReqAck)) {
            nextPhase = ICACHE_PHASE_MISS_READ_MEM_RECEIVE;
            nextMissValid = false;
            nextSerial = Ack::serial(in.cacheSystem_icMemAccessReqAck);
          }
          break;
        case ICACHE_PHASE_MISS_READ_MEM_RECEIVE: {
          using Result = ICache_io::cacheSystem_icMemAccessResult_t;
          if (Result::valid(in.cacheSystem_icMemAccessResult) &&
              Result::serial(in.cacheSystem_icMemAccessResult) == q.regSerial)
            nextPhase = ICACHE_PHASE_MISS_WRITE_CACHE;
          break;
        }
        case ICACHE_PHASE_MISS_WRITE_CACHE:
          nextFlushReqAck = true;
          nextPhase = ICACHE_PHASE_READ_CACHE;
          break;
        case ICACHE_PHASE_FLUSH_PREPARE:
          nextFlushStart = false;
          nextMissTag = 0;
          nextPhase = ICACHE_PHASE_FLUSH_PROCESSING;
          break;
        case ICACHE_PHASE_FLUSH_PROCESSING:
          if (q.rstIndex == rsd_cfg::ICACHE_INDEX_NUM - 1) {
            nextFlush = false;
            nextPhase = ICACHE_PHASE_FLUSH_COMPLETE;
          }
          break;
        case ICACHE_PHASE_FLUSH_COMPLETE:
          if (in.cacheSystem_flushComplete) {
            nextFlushReqAck = true;
            nextPhase = ICACHE_PHASE_READ_CACHE;
          }
          break;
        default:
          nextPhase = ICACHE_PHASE_READ_CACHE;
          break;
      }

      if (in.port_rst) {
        d.regPhase = ICACHE_PHASE_READ_CACHE;
        d.regMissValid = false;
        d.regMissIndex = 0;
        d.regMissTag = 0;
        d.regSerial = 0;
        d.regFlush = false;
        d.regFlushStart = false;
        d.regFlushReqAck = true;
      } else {
        d.regPhase = nextPhase;
        d.regMissValid = nextMissValid;
        d.regMissIndex = nextMissIndex;
        d.regMissTag = nextMissTag;
        d.regSerial = nextSerial;
        d.regFlush = nextFlush;
        d.regFlushStart = nextFlushStart;
        d.regFlushReqAck = nextFlushReqAck;
      }
    }

    // Cache/ICache.sv:16-139 and Primitives/RAM.sv:42-69. Every RAM read sees
    // the old row; reset/flush writes invalidate a row but still capture the
    // currently driven data and tag, exactly as the RTL's packed WayData does.
    LLMCPP_HELPER void AdvanceArrays(const In& in, const Q& q, const Tmp& t, D& d) {
      using Result = ICache_io::cacheSystem_icMemAccessResult_t;
      const uint8_t nextReadIndex = GetICacheIndex(in.port_icNextReadAddrIn);
      const bool resetArray = in.port_rst || q.regFlush;
      const uint64_t writeLineData = Result::data(in.cacheSystem_icMemAccessResult);

      for (unsigned way = 0; way < rsd_cfg::ICACHE_WAY_NUM; way++)
        d.readWayData.at(way) = q.wayData[WayIndex(way, nextReadIndex)];
      d.readNRUState = q.nruStateArray[nextReadIndex];

      if (resetArray) {
        for (unsigned way = 0; way < rsd_cfg::ICACHE_WAY_NUM; way++) {
          auto& row = d.wayData.at(WayIndex(way, q.rstIndex));
          row.data = writeLineData;
          row.meta.tag = q.regMissTag;
          row.meta.valid = false;
        }
        d.nruStateArray.at(q.rstIndex) = 0;
      } else {
        if (q.regPhase == ICACHE_PHASE_MISS_READ_MEM_RECEIVE &&
            Result::valid(in.cacheSystem_icMemAccessResult) &&
            Result::serial(in.cacheSystem_icMemAccessResult) == q.regSerial) {
          auto& row = d.wayData.at(WayIndex(t.wayToEvict, q.regMissIndex));
          row.data = writeLineData;
          row.meta.tag = q.regMissTag;
          row.meta.valid = true;
        }
        if (q.regPhase == ICACHE_PHASE_READ_CACHE && !in.cacheSystem_icFlushReq &&
            in.next_icRE && t.hit)
          d.nruStateArray.at(t.readIndex) = t.updatedNRUState;
      }
      d.rstIndex = (in.port_rstStart || q.regFlushStart) ? 0 : q.rstIndex + 1;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 3 outputs:
    //   cacheSystem_icFlushComplete cacheSystem_icFlushReqAck cacheSystem_icMemAccessReq
    using Req = ICache_io::cacheSystem_icMemAccessReq_t;
    out.cacheSystem_icFlushComplete = q.regPhase == ICACHE_PHASE_FLUSH_COMPLETE;
    out.cacheSystem_icFlushReqAck = q.regFlushReqAck;
    out.cacheSystem_icMemAccessReq = 0;
    Req::set_valid(out.cacheSystem_icMemAccessReq, q.regMissValid);
    Req::set_addr(out.cacheSystem_icMemAccessReq, GetFullPhyAddr(q.regMissIndex, q.regMissTag));
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   next_icReadDataOut_0 next_icReadDataOut_1 next_icReadHit_0 next_icReadHit_1
    //   inputs that become readable at this phase (9):
    //     cacheSystem_flushComplete cacheSystem_icFlushReq cacheSystem_icMemAccessReqAck
    //     cacheSystem_icMemAccessResult cacheSystem_rst next_icRE next_icReadAddrIn port_rst port_rstStart
    ReadAddressAndHit(in, q, t);
    NRUStateAccess(q, t);
    HitLogicAndRead(in, q, t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    AdvanceController(in, q, t, d);
    AdvanceArrays(in, q, t, d);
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
