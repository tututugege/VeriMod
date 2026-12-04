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
      using Row = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM>;
      llmcpp::DArr<Row, rsd_cfg::ISSUE_QUEUE_ENTRY_NUM> matrix{};
      Row storeBitVectorReg{};
      llmcpp::BV<rsd_cfg::PREG_NUM> ready{};
      rsd_cfg::uint_for_t<rsd_cfg::PREG_NUM_BIT_WIDTH> resetIndex{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::Row wakeupVector{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases

    // WakeupLogic, ReadyBitTable and ProducerMatrix. Phase 0 observes wakeups
    // on the current matrix. Next state retires dependencies and inserts new rows.
    static constexpr int Entries = rsd_cfg::ISSUE_QUEUE_ENTRY_NUM;
    static constexpr int DispatchWidth = rsd_cfg::DISPATCH_WIDTH;
    static constexpr int WakeupWidth = rsd_cfg::WAKEUP_WIDTH;
    static constexpr int Sources = rsd_cfg::ISSUE_QUEUE_SRC_REG_NUM;
    using IssueMask = rsd_cfg::uint_for_t<Entries>;
    using SrcTag = WakeupLogic_io::port_writeSrcTag_t;
    using DstTag = WakeupLogic_io::port_writeDstTag_t;
    using WakeupTag = WakeupLogic_io::port_wakeupDstTag_t;

    // Scheduler/ReadyBitTable.sv:67 Wakeup writes also bypass the table reads.
    LLMCPP_HELPER void applyWakeups(const In& in, llmcpp::BV<rsd_cfg::PREG_NUM>& ready) {
        const uint8_t wakeup[WakeupWidth] = {
            in.port_wakeup_0, in.port_wakeup_1, in.port_wakeup_2,
            in.port_wakeup_3, in.port_wakeup_4, in.port_wakeup_5
        };
        const uint8_t tag[WakeupWidth] = {
            in.port_wakeupDstTag_0, in.port_wakeupDstTag_1, in.port_wakeupDstTag_2,
            in.port_wakeupDstTag_3, in.port_wakeupDstTag_4, in.port_wakeupDstTag_5
        };
        for (int i = 0; i < WakeupWidth; ++i) {
            if (wakeup[i] && WakeupTag::regTag_valid(tag[i]))
                ready.set(WakeupTag::regTag_num(tag[i]), 1, 1);
        }
    }

    // Scheduler/ProducerMatrix.sv:45 Convert unready source operands to producer bits.
    LLMCPP_HELPER IssueMask sourceDependencies(uint64_t tag,
                                               const llmcpp::BV<rsd_cfg::PREG_NUM>& ready) {
        const uint8_t valid[Sources] = {
            SrcTag::regTag_0_valid(tag), SrcTag::regTag_1_valid(tag), SrcTag::regTag_2_valid(tag)
        };
        const unsigned num[Sources] = {
            SrcTag::regTag_0_num(tag), SrcTag::regTag_1_num(tag), SrcTag::regTag_2_num(tag)
        };
        const unsigned ptr[Sources] = {
            SrcTag::regPtr_0_ptr(tag), SrcTag::regPtr_1_ptr(tag), SrcTag::regPtr_2_ptr(tag)
        };
        IssueMask dependencies = 0;
        for (int i = 0; i < Sources; ++i) {
            if (valid[i] && !ready.bit(num[i]))
                dependencies |= IssueMask{1} << ptr[i];
        }
        return dependencies;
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
    t.wakeupVector = in.port_wakeupVector_0 | in.port_wakeupVector_1 |
                     in.port_wakeupVector_2 | in.port_wakeupVector_3 |
                     in.port_wakeupVector_4 | in.port_wakeupVector_5;
    out.port_opReady = 0;
    for (int i = 0; i < Entries; ++i) {
        if ((q.matrix[i] & ~t.wakeupVector) == 0)
            out.port_opReady |= IssueMask{1} << i;
    }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (t.wakeupVector) {
        for (int i = 0; i < Entries; ++i) {
            const IssueMask row = q.matrix[i];
            if (row & t.wakeupVector)
                d.matrix.set(i, row & ~t.wakeupVector);
        }
    }

    const uint8_t dispatch[DispatchWidth] = {in.port_write_0, in.port_write_1};
    const uint8_t ptr[DispatchWidth] = {in.port_writePtr_0, in.port_writePtr_1};
    const uint8_t dstTag[DispatchWidth] = {in.port_writeDstTag_0, in.port_writeDstTag_1};
    const uint64_t srcTag[DispatchWidth] = {in.port_writeSrcTag_0, in.port_writeSrcTag_1};
    const uint8_t store[DispatchWidth] = {in.port_dispatchStore_0, in.port_dispatchStore_1};
    const bool dependOnStores[DispatchWidth] = {
        in.port_dispatchLoad_0 && in.port_memDependencyPred_0,
        in.port_dispatchLoad_1 && in.port_memDependencyPred_1
    };

    auto bypassReady = q.ready;
    applyWakeups(in, bypassReady);
    auto nextReady = q.ready;
    IssueMask storeBitVector = q.storeBitVectorReg & in.port_notIssued;
    for (int i = 0; i < DispatchWidth; ++i) {
        const IssueMask storeDependencies = !store[i] && dependOnStores[i] ? storeBitVector : 0;
        if (store[i])
            storeBitVector |= IssueMask{1} << ptr[i];

        if (dispatch[i]) {
            d.matrix.set(ptr[i], storeDependencies | sourceDependencies(srcTag[i], bypassReady));
            // Later dispatch lanes see this destination as busy.
            if (DstTag::regTag_valid(dstTag[i])) {
                bypassReady.set(DstTag::regTag_num(dstTag[i]), 1, 0);
                nextReady.set(DstTag::regTag_num(dstTag[i]), 1, 0);
            }
        }
    }
    // ReadyBitTable LVT write ports: [wakeup0..5, dispatch0..1] -> wakeup beats dispatch in RAM commit.
    applyWakeups(in, nextReady);

    d.storeBitVectorReg = in.port_rst ? 0 : storeBitVector;
    if (in.port_rst)
        d.ready.set(q.resetIndex, 1, 1);
    else
        d.ready = nextReady;
    constexpr auto resetIndexMask = (1u << rsd_cfg::PREG_NUM_BIT_WIDTH) - 1u;
    d.resetIndex = in.port_rstStart ? 0 : (q.resetIndex + 1u) & resetIndexMask;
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
