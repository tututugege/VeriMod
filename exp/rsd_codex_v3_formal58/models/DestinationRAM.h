// DestinationRAM model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module DestinationRAM, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/DestinationRAM_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/DestinationRAM_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/DestinationRAM_io.h"
struct DestinationRAM {
  using In = DestinationRAM_In; using Out = DestinationRAM_Out; using Care = DestinationRAM_Care; using Out_S = DestinationRAM_Out_S;
  using In_0 = DestinationRAM_In_0; using Out_0 = DestinationRAM_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using Tag = decltype(Out::port_wakeupDstTag_0);
      llmcpp::DArr<Tag, rsd_cfg::ISSUE_QUEUE_ENTRY_NUM> dstRAM{};
      rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM_BIT_WIDTH> rstIndex{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // DestinationRAM and its distributed RAM. Phase 0 reads current tags.
    // The next-state phase commits dispatch writes or clears one reset entry.
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 6 outputs:
    //   port_wakeupDstTag_0 port_wakeupDstTag_1 port_wakeupDstTag_2 port_wakeupDstTag_3 port_wakeupDstTag_4
    //   port_wakeupDstTag_5
    //   inputs that become readable at this phase (14):
    //     port_rst port_rstStart port_wakeupPtr_0 port_wakeupPtr_1 port_wakeupPtr_2 port_wakeupPtr_3
    //     port_wakeupPtr_4 port_wakeupPtr_5 port_writeDstTag_0 port_writeDstTag_1 port_writePtr_0 port_writePtr_1
    //     port_write_0 port_write_1
    out.port_wakeupDstTag_0 = q.dstRAM[in.port_wakeupPtr_0];
    out.port_wakeupDstTag_1 = q.dstRAM[in.port_wakeupPtr_1];
    out.port_wakeupDstTag_2 = q.dstRAM[in.port_wakeupPtr_2];
    out.port_wakeupDstTag_3 = q.dstRAM[in.port_wakeupPtr_3];
    out.port_wakeupDstTag_4 = q.dstRAM[in.port_wakeupPtr_4];
    out.port_wakeupDstTag_5 = q.dstRAM[in.port_wakeupPtr_5];
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    d.rstIndex = in.port_rstStart || q.rstIndex >= rsd_cfg::ISSUE_QUEUE_ENTRY_NUM - 1
                     ? 0
                     : q.rstIndex + 1;

    if (in.port_rst) {
      d.dstRAM.set(q.rstIndex, 0);
    } else {
      // DistributedMultiPortRAM (LVT): lower write port index wins on same-address collision.
      if (in.port_write_1) {
        d.dstRAM.set(in.port_writePtr_1, in.port_writeDstTag_1);
      }
      if (in.port_write_0) {
        d.dstRAM.set(in.port_writePtr_0, in.port_writeDstTag_0);
      }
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
static_assert(std::is_same_v<DestinationRAM::In, DestinationRAM_In> && std::is_same_v<DestinationRAM::Out, DestinationRAM_Out> && DestinationRAM::kFrameV3, "DestinationRAM: the generated frame was changed");
