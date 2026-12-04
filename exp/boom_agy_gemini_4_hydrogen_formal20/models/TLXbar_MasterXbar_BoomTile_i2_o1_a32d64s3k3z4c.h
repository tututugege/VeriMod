// TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c_io.h"
struct TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c {
  using In = TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c_In; using Out = TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c_Out; using Care = TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c_Care; using Out_S = TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c_Out_S;
  using In_0 = TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c_In_0; using Out_0 = TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c_Out_0;
  using In_1 = TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c_In_1; using Out_1 = TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      // A-channel TLArbiter(roundRobin) state (Xbar.scala / Arbiter.scala)
      uint16_t beatsLeft = 0;    // 9-bit remaining burst beats (0 = idle)
      uint8_t readys_mask = 0;   // 2-bit round-robin mask (resets to 0b11)
      bool state_0 = false;      // locked grant for in_0.a
      bool state_1 = false;      // locked grant for in_1.a
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool idle = false;
      bool winner_0 = false;
      bool winner_1 = false;
      bool out_a_valid = false;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models TLXbar (Xbar.scala) + TLArbiter.roundRobin (Arbiter.scala) for BoomTile.tlMasterXbar (2 masters -> 1 slave;
    // TLMonitor_38/39 are assertion-only and drive no outputs).
    // ph_state: none; ph_0: A-channel arbitration/mux, B/D demux & B ready, C source pass-through;
    // ph_1: D ready; ph_next: A-channel arbiter state & beat counter update.
    static constexpr uint8_t kIn0SourceMask = 0x3u;   // inputIdRanges(0) = [0, 4)
    static constexpr uint8_t kIn1SourceId   = 4u;     // inputIdRanges(1) = [4, 5)
    static constexpr uint8_t kIn1GetOpcode  = 4u;     // TLMessages.Get
    static constexpr uint8_t kIn1GetSize    = 6u;     // 64B cache block
    static constexpr uint8_t kIn1FullMask   = 0xFFu;  // 8-byte beat mask

    // Xbar.scala:294 numBeats1 for in_0.a (beatBytes = 8)
    LLMCPP_HELPER uint16_t num_beats1_a0(uint8_t opcode, uint8_t size) {
      if ((opcode >> 2) & 1u) return 0;  // Get / Hint / Acquire*: 1 beat
      uint32_t dec = ~((0xFFFu << size) >> 3);
      return dec & 0x1FFu;
    }

    // Arbiter.scala TLArbiter.roundRobin ready bits for 2 inputs
    LLMCPP_HELPER void rr_readys(uint8_t mask, bool v0, bool v1, bool& r0, bool& r1) {
      bool prefer_0 = (mask == 2u);
      r0 = prefer_0 ? true : !v1;
      r1 = prefer_0 ? !v0  : true;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 17 outputs:
    //   auto_anon_in_0_a_ready auto_anon_in_0_b_bits_source auto_anon_in_0_b_valid auto_anon_in_0_d_bits_source
    //   auto_anon_in_0_d_valid auto_anon_in_1_a_ready auto_anon_in_1_d_valid auto_anon_out_a_bits_address
    //   auto_anon_out_a_bits_data auto_anon_out_a_bits_mask auto_anon_out_a_bits_opcode auto_anon_out_a_bits_param
    //   auto_anon_out_a_bits_size auto_anon_out_a_bits_source auto_anon_out_a_valid auto_anon_out_b_ready
    //   auto_anon_out_c_bits_source
    //   inputs that become readable at this phase (41):
    //     auto_anon_in_0_a_bits_address auto_anon_in_0_a_bits_data auto_anon_in_0_a_bits_mask
    //     auto_anon_in_0_a_bits_opcode auto_anon_in_0_a_bits_param auto_anon_in_0_a_bits_size
    //     auto_anon_in_0_a_bits_source auto_anon_in_0_a_valid auto_anon_in_0_b_ready auto_anon_in_0_c_bits_address
    //     auto_anon_in_0_c_bits_data auto_anon_in_0_c_bits_opcode auto_anon_in_0_c_bits_param
    //     auto_anon_in_0_c_bits_size auto_anon_in_0_c_bits_source auto_anon_in_0_c_valid auto_anon_in_0_e_bits_sink
    //     auto_anon_in_0_e_valid auto_anon_in_1_a_bits_address auto_anon_in_1_a_valid auto_anon_out_a_ready
    //     auto_anon_out_b_bits_address auto_anon_out_b_bits_corrupt auto_anon_out_b_bits_mask
    //     auto_anon_out_b_bits_opcode auto_anon_out_b_bits_param auto_anon_out_b_bits_size
    //     auto_anon_out_b_bits_source auto_anon_out_b_valid auto_anon_out_c_ready auto_anon_out_d_bits_corrupt
    //     auto_anon_out_d_bits_data auto_anon_out_d_bits_denied auto_anon_out_d_bits_opcode
    //     auto_anon_out_d_bits_param auto_anon_out_d_bits_sink auto_anon_out_d_bits_size auto_anon_out_d_bits_source
    //     auto_anon_out_d_valid auto_anon_out_e_ready reset
    // Xbar.scala:236-260 B/C/D channel routing (sink/source ID ranges)
    bool out_b_for_in0 = ((in.auto_anon_out_b_bits_source >> 2) & 1u) == 0;
    out.auto_anon_in_0_b_valid       = in.auto_anon_out_b_valid && out_b_for_in0;
    out.auto_anon_in_0_b_bits_source = in.auto_anon_out_b_bits_source & kIn0SourceMask;
    out.auto_anon_out_b_ready        = out_b_for_in0 && in.auto_anon_in_0_b_ready;

    out.auto_anon_out_c_bits_source  = in.auto_anon_in_0_c_bits_source;

    bool out_d_for_in0 = ((in.auto_anon_out_d_bits_source >> 2) & 1u) == 0;
    bool out_d_for_in1 = (in.auto_anon_out_d_bits_source == kIn1SourceId);
    out.auto_anon_in_0_d_valid       = in.auto_anon_out_d_valid && out_d_for_in0;
    out.auto_anon_in_0_d_bits_source = in.auto_anon_out_d_bits_source & kIn0SourceMask;
    out.auto_anon_in_1_d_valid       = in.auto_anon_out_d_valid && out_d_for_in1;

    // Xbar.scala:308 A-channel arbitration (TLArbiter.roundRobin)
    bool v0 = in.auto_anon_in_0_a_valid != 0;
    bool v1 = in.auto_anon_in_1_a_valid != 0;
    bool r0 = false, r1 = false;
    rr_readys(q.readys_mask, v0, v1, r0, r1);

    t.idle     = (q.beatsLeft == 0);
    t.winner_0 = r0 && v0;
    t.winner_1 = r1 && v1;

    bool allow_0 = t.idle ? r0 : q.state_0;
    bool allow_1 = t.idle ? r1 : q.state_1;
    out.auto_anon_in_0_a_ready = in.auto_anon_out_a_ready && allow_0;
    out.auto_anon_in_1_a_ready = in.auto_anon_out_a_ready && allow_1;

    t.out_a_valid = t.idle ? (v0 || v1) : ((q.state_0 && v0) || (q.state_1 && v1));
    out.auto_anon_out_a_valid = t.out_a_valid;

    bool mux_0 = t.idle ? t.winner_0 : q.state_0;
    bool mux_1 = t.idle ? t.winner_1 : q.state_1;
    out.auto_anon_out_a_bits_opcode  = (mux_0 ? in.auto_anon_in_0_a_bits_opcode : 0u) | (mux_1 ? kIn1GetOpcode : 0u);
    out.auto_anon_out_a_bits_param   = mux_0 ? in.auto_anon_in_0_a_bits_param : 0u;
    out.auto_anon_out_a_bits_size    = (mux_0 ? in.auto_anon_in_0_a_bits_size : 0u) | (mux_1 ? kIn1GetSize : 0u);
    out.auto_anon_out_a_bits_source  = (mux_0 ? in.auto_anon_in_0_a_bits_source : 0u) | (mux_1 ? kIn1SourceId : 0u);
    out.auto_anon_out_a_bits_address = (mux_0 ? in.auto_anon_in_0_a_bits_address : 0u) | (mux_1 ? in.auto_anon_in_1_a_bits_address : 0u);
    out.auto_anon_out_a_bits_mask    = (mux_0 ? in.auto_anon_in_0_a_bits_mask : 0u) | (mux_1 ? kIn1FullMask : 0u);
    out.auto_anon_out_a_bits_data    = mux_0 ? in.auto_anon_in_0_a_bits_data : 0ull;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   auto_anon_out_d_ready
    //   inputs that become readable at this phase (1):
    //     auto_anon_in_0_d_ready
    // Xbar.scala:318 D-channel ready (in_1 is always ready on D)
    bool out_d_for_in0 = ((in.auto_anon_out_d_bits_source >> 2) & 1u) == 0;
    bool out_d_for_in1 = (in.auto_anon_out_d_bits_source == kIn1SourceId);
    out.auto_anon_out_d_ready = (out_d_for_in0 && in.auto_anon_in_0_d_ready) || out_d_for_in1;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.reset) {
      d.beatsLeft   = 0;
      d.readys_mask = 0x3u;
      d.state_0     = false;
      d.state_1     = false;
      return;
    }

    bool latch = t.idle && in.auto_anon_out_a_ready;
    if (latch) {
      d.beatsLeft = t.winner_0 ? num_beats1_a0(in.auto_anon_in_0_a_bits_opcode, in.auto_anon_in_0_a_bits_size) : 0;
      if (t.winner_0 || t.winner_1) {
        d.readys_mask = t.winner_0 ? 0x3u : 0x2u;
      }
    } else if (in.auto_anon_out_a_ready && t.out_a_valid) {
      d.beatsLeft = (q.beatsLeft - 1u) & 0x1FFu;
    }

    if (t.idle) {
      d.state_0 = t.winner_0;
      d.state_1 = t.winner_1;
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
static_assert(std::is_same_v<TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c::In, TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c_In> && std::is_same_v<TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c::Out, TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c_Out> && TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c::kFrameV3, "TLXbar_MasterXbar_BoomTile_i2_o1_a32d64s3k3z4c: the generated frame was changed");
