// WakeupLogic model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module WakeupLogic, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/WakeupLogic_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/WakeupLogic_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/WakeupLogic_io.h"
struct WakeupLogic {
  using In = WakeupLogic_In; using Out = WakeupLogic_Out; using Care = WakeupLogic_Care; using Out_S = WakeupLogic_Out_S;
  using In_0 = WakeupLogic_In_0; using Out_0 = WakeupLogic_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using QueueBits = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM>;
      using RegNum = rsd_cfg::uint_for_t<rsd_cfg::PREG_NUM_BIT_WIDTH>;
      llmcpp::DArr<QueueBits, rsd_cfg::ISSUE_QUEUE_ENTRY_NUM> matrix;
      QueueBits blockedRows{};
      QueueBits storeBitVectorReg{};
      llmcpp::BV<(1ull << rsd_cfg::PREG_NUM_BIT_WIDTH)> ready;
      RegNum resetIndex{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::QueueBits clearedRows{};
      Q::QueueBits blockedRows{};
      Q::QueueBits nextMatrix[rsd_cfg::ISSUE_QUEUE_ENTRY_NUM];
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // WakeupLogic, ProducerMatrix and ReadyBitTable: ph_state has no outputs;
    // ph_0 wakes existing matrix rows, and ph_next commits wakeup and dispatch.
    using QueueBits = Q::QueueBits;
    using RegNum = Q::RegNum;
    using SrcTag = WakeupLogic_io::port_writeSrcTag_t;
    using DstTag = WakeupLogic_io::port_writeDstTag_t;
    using WakeupTag = WakeupLogic_io::port_wakeupDstTag_t;
    static constexpr int DISPATCH_WIDTH = rsd_cfg::DISPATCH_WIDTH;
    static constexpr int WAKEUP_WIDTH = rsd_cfg::WAKEUP_WIDTH;
    static constexpr int SRC_REG_NUM = rsd_cfg::ISSUE_QUEUE_SRC_REG_NUM;
    static constexpr int ENTRY_NUM = rsd_cfg::ISSUE_QUEUE_ENTRY_NUM;
    static constexpr QueueBits allRows = ~0ull >> (64 - ENTRY_NUM);

    // WakeupLogic.sv:116 — filter old stores, then visit new stores and loads in order.
    LLMCPP_HELPER QueueBits dependStoreBits(bool dispatchStore, bool dispatchLoad,
                                          bool memDependencyPred, QueueBits dispatchBit,
                                          QueueBits& storeBitVector) {
      if (dispatchStore) {
        storeBitVector |= dispatchBit;
        return 0;
      }
      return dispatchLoad && memDependencyPred ? storeBitVector : 0;
    }

    // ProducerMatrix.sv:45 — clear producer columns before reporting readiness.
    LLMCPP_HELPER QueueBits wakeMatrix(const In_0& in, const Q& q, Tmp& t) {
      const QueueBits wakeupVector = in.port_wakeupVector_0 | in.port_wakeupVector_1 |
                                    in.port_wakeupVector_2 | in.port_wakeupVector_3 |
                                    in.port_wakeupVector_4 | in.port_wakeupVector_5;
      t.blockedRows = q.blockedRows;
      if (wakeupVector) {
        for (uint64_t rows = q.blockedRows; rows; rows &= rows - 1) {
          const int row = __builtin_ctzll(rows);
          const QueueBits deps = q.matrix[row];
          if (!(deps & wakeupVector)) continue;
          const QueueBits rowBit = 1ull << row;
          const QueueBits remaining = deps & ~wakeupVector;
          t.clearedRows |= rowBit;
          t.nextMatrix[row] = remaining;
          if (!remaining) t.blockedRows &= ~rowBit;
        }
      }
      return allRows ^ t.blockedRows;
    }

    // ReadyBitTable.sv:67 — wakeup is bypassed to dispatch, even on a reset cycle.
    LLMCPP_HELPER void bypassWakeup(const In& in, decltype(Q::ready)& ready) {
      const auto wakeup = std::array{in.port_wakeup_0, in.port_wakeup_1, in.port_wakeup_2,
                                    in.port_wakeup_3, in.port_wakeup_4, in.port_wakeup_5};
      const auto wakeupDstTag = std::array{in.port_wakeupDstTag_0, in.port_wakeupDstTag_1,
                                          in.port_wakeupDstTag_2, in.port_wakeupDstTag_3,
                                          in.port_wakeupDstTag_4, in.port_wakeupDstTag_5};
      for (int lane = 0; lane < WAKEUP_WIDTH; ++lane) {
        if (wakeup[lane] && WakeupTag::regTag_valid(wakeupDstTag[lane]))
          ready.set(WakeupTag::regTag_num(wakeupDstTag[lane]), 1, 1);
      }
    }

    // WakeupLogic.sv:70, ProducerMatrix.sv:74 — add the unresolved register producers.
    LLMCPP_HELPER QueueBits dispatchVector(const decltype(In::port_writeSrcTag_0)& src,
                                         const decltype(Q::ready)& ready) {
      const auto valid = std::array{SrcTag::regTag_0_valid(src), SrcTag::regTag_1_valid(src),
                                    SrcTag::regTag_2_valid(src)};
      const auto num = std::array{SrcTag::regTag_0_num(src), SrcTag::regTag_1_num(src),
                                  SrcTag::regTag_2_num(src)};
      const auto ptr = std::array{SrcTag::regPtr_0_ptr(src), SrcTag::regPtr_1_ptr(src),
                                  SrcTag::regPtr_2_ptr(src)};
      QueueBits deps = 0;
      for (int op = 0; op < SRC_REG_NUM; ++op) {
        if (valid[op] && !ready.bit(num[op])) deps |= 1ull << ptr[op];
      }
      return deps;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 1 outputs:
    //   port_opReady
    //   inputs that become readable at this phase (36):
    //     port_dispatchLoad_0 port_dispatchLoad_1 port_dispatchStore_0 port_dispatchStore_1 port_memDependencyPred_0
    //     port_memDependencyPred_1 port_notIssued port_rst port_rstStart port_stall port_wakeupDstTag_0
    //     port_wakeupDstTag_1 port_wakeupDstTag_2 port_wakeupDstTag_3 port_wakeupDstTag_4 port_wakeupDstTag_5
    //     port_wakeupVector_0 port_wakeupVector_1 port_wakeupVector_2 port_wakeupVector_3 port_wakeupVector_4
    //     port_wakeupVector_5 port_wakeup_0 port_wakeup_1 port_wakeup_2 port_wakeup_3 port_wakeup_4 port_wakeup_5
    //     port_writeDstTag_0 port_writeDstTag_1 port_writePtr_0 port_writePtr_1 port_writeSrcTag_0
    //     port_writeSrcTag_1 port_write_0 port_write_1
    out.port_opReady = wakeMatrix(in, q, t);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    for (uint64_t rows = t.clearedRows; rows; rows &= rows - 1) {
      const int row = __builtin_ctzll(rows);
      d.matrix.at(row) = t.nextMatrix[row];
    }
    QueueBits blockedRows = t.blockedRows;
    QueueBits storeBitVector = q.storeBitVectorReg & in.port_notIssued;
    auto ready = q.ready;
    bypassWakeup(in, ready);

    const auto dispatch = std::array{in.port_write_0, in.port_write_1};
    const auto dispatchStore = std::array{in.port_dispatchStore_0, in.port_dispatchStore_1};
    const auto dispatchLoad = std::array{in.port_dispatchLoad_0, in.port_dispatchLoad_1};
    const auto memDependencyPred = std::array{in.port_memDependencyPred_0, in.port_memDependencyPred_1};
    const auto dispatchPtr = std::array{in.port_writePtr_0, in.port_writePtr_1};
    const auto srcTag = std::array{in.port_writeSrcTag_0, in.port_writeSrcTag_1};
    const auto dstTag = std::array{in.port_writeDstTag_0, in.port_writeDstTag_1};
    for (int lane = 0; lane < DISPATCH_WIDTH; ++lane) {
      const auto ptr = dispatchPtr[lane];
      const QueueBits bit = 1ull << ptr;
      const QueueBits storeDeps = dependStoreBits(dispatchStore[lane], dispatchLoad[lane],
                                                memDependencyPred[lane], bit, storeBitVector);
      if (!dispatch[lane]) continue;
      const QueueBits deps = dispatchVector(srcTag[lane], ready) | storeDeps;
      d.matrix.at(ptr) = deps;
      blockedRows = deps ? (blockedRows | bit) : (blockedRows & ~bit);

      // Bypass this destination as not ready to later dispatch lanes only.
      if (DstTag::regTag_valid(dstTag[lane])) ready.set(DstTag::regTag_num(dstTag[lane]), 1, 0);
    }
    d.blockedRows = blockedRows;
    d.storeBitVectorReg = in.port_rst ? 0 : storeBitVector;

    // ReadyBitTable.sv:58,90 — reset writes one address using the old index.
    d.resetIndex = in.port_rstStart ? 0 : sv::bits(q.resetIndex + 1, 0, rsd_cfg::PREG_NUM_BIT_WIDTH);
    if (in.port_rst) d.ready.set(q.resetIndex, 1, 1);
    else d.ready = ready;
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
static_assert(std::is_same_v<WakeupLogic::In, WakeupLogic_In> && std::is_same_v<WakeupLogic::Out, WakeupLogic_Out> && WakeupLogic::kFrameV3, "WakeupLogic: the generated frame was changed");
