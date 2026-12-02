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
    uint16_t beatsLeft{};
    uint8_t readys_mask{};
    uint8_t state{};  // One-hot A arbiter owner while beatsLeft is nonzero.
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    uint8_t winner{};
    bool a_fire{};
    bool requestD0{};
    bool requestD1{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // TLXbar.circuit and its A-channel TLArbiter. Phase 0 routes the channels
    // and arbitrates A; phase 1 completes D ready once input 0's ready arrives.
    // TLMonitor_38/39 only check assertions and cannot affect any output.
    // There are no state-only outputs; ph_next updates only the A arbiter.
    static constexpr unsigned kInput0SourceBits = 2;
    static constexpr unsigned kInput1Source = 1u << kInput0SourceBits;
    static constexpr unsigned kBeatBytes = 8;
    static constexpr unsigned kInput1GetSize = 6;  // Elaborated I-cache line request.
    static constexpr unsigned kGet = 4;
    static constexpr unsigned kBeatsLeftBits = 9;

    // Xbar.scala:313 numBeats1 for input 0. Input 1 issues only data-less Gets.
    LLMCPP_HELPER unsigned beatsAI(const In& in) {
      if (in.auto_anon_in_0_a_bits_opcode >= kGet) return 0;
      constexpr unsigned beatLg = chisel::log2ceil(kBeatBytes);
      const unsigned size = in.auto_anon_in_0_a_bits_size;
      return size <= beatLg ? 0 : chisel::low_mask(size - beatLg) & chisel::low_mask(kBeatsLeftBits);
    }

    // Xbar.scala:326 Two-input TLArbiter.roundRobin policy. Ready is not
    // qualified by the corresponding input's valid; winner is.
    LLMCPP_HELPER unsigned roundRobin(unsigned mask, bool valid0, bool valid1) {
      const bool masked0 = chisel::bit(mask, 0);
      const bool masked1 = chisel::bit(mask, 1);
      const bool ready0 = !(masked0 && valid1);
      const bool ready1 = !(masked1 && valid0 && !masked0);
      return ready0 | (ready1 << 1);
    }

    // Xbar.scala:328 Arbitrate A, keeping the selected input across all beats.
    LLMCPP_HELPER void arbitrateA(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
      const bool valid0 = in.auto_anon_in_0_a_valid;
      const bool valid1 = in.auto_anon_in_1_a_valid;
      const bool idle = q.beatsLeft == 0;
      const unsigned valids = valid0 | (valid1 << 1);
      const unsigned readys = idle ? roundRobin(q.readys_mask, valid0, valid1) : q.state;
      t.winner = idle ? readys & valids : 0;
      const unsigned muxState = idle ? t.winner : q.state;
      const bool select0 = chisel::bit(muxState, 0);
      const bool select1 = chisel::bit(muxState, 1);
      const bool ready = in.auto_anon_out_a_ready;
      out.auto_anon_in_0_a_ready = ready && chisel::bit(readys, 0);
      out.auto_anon_in_1_a_ready = ready && chisel::bit(readys, 1);
      out.auto_anon_out_a_valid = (valids & (idle ? 3u : q.state)) != 0;
      t.a_fire = ready && out.auto_anon_out_a_valid;

      // The one-hot mux produces zero when idle without a winner. Input 1's
      // opcode, size, mask, source, param and data are constants in this RTL.
      out.auto_anon_out_a_bits_opcode = (select0 ? in.auto_anon_in_0_a_bits_opcode : 0) | (select1 ? kGet : 0);
      out.auto_anon_out_a_bits_param = select0 ? in.auto_anon_in_0_a_bits_param : 0;
      out.auto_anon_out_a_bits_size = (select0 ? in.auto_anon_in_0_a_bits_size : 0) | (select1 ? kInput1GetSize : 0);
      out.auto_anon_out_a_bits_source = (select0 ? in.auto_anon_in_0_a_bits_source : 0) | (select1 ? kInput1Source : 0);
      out.auto_anon_out_a_bits_address = (select0 ? in.auto_anon_in_0_a_bits_address : 0) |
                                        (select1 ? in.auto_anon_in_1_a_bits_address : 0);
      out.auto_anon_out_a_bits_mask = (select0 ? in.auto_anon_in_0_a_bits_mask : 0) | chisel::Fill(kBeatBytes, select1);
      out.auto_anon_out_a_bits_data = select0 ? in.auto_anon_in_0_a_bits_data : 0;
    }

    // Xbar.scala:351 Fan out B/D by source range; C/E connect only input 0.
    // The frame wires through the other single-input payloads directly.
    LLMCPP_HELPER void fanout(const In_0& in, Tmp& t, Out_0& out) {
      const unsigned b_source = in.auto_anon_out_b_bits_source;
      const unsigned d_source = in.auto_anon_out_d_bits_source;
      const bool requestB0 = b_source < kInput1Source;
      t.requestD0 = d_source < kInput1Source;
      t.requestD1 = d_source == kInput1Source;
      out.auto_anon_in_0_b_valid = in.auto_anon_out_b_valid && requestB0;
      out.auto_anon_in_0_d_valid = in.auto_anon_out_d_valid && t.requestD0;
      out.auto_anon_in_1_d_valid = in.auto_anon_out_d_valid && t.requestD1;
      out.auto_anon_out_b_ready = in.auto_anon_in_0_b_ready && requestB0;
      out.auto_anon_in_0_b_bits_source = b_source & chisel::low_mask(kInput0SourceBits);
      out.auto_anon_in_0_d_bits_source = d_source & chisel::low_mask(kInput0SourceBits);
      out.auto_anon_out_c_bits_source = in.auto_anon_in_0_c_bits_source;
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
    arbitrateA(in, q, t, out);
    fanout(in, t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   auto_anon_out_d_ready
    //   inputs that become readable at this phase (1):
    //     auto_anon_in_0_d_ready
    // Input 1's D channel is always ready; other IDs have no destination.
    out.auto_anon_out_d_ready = (t.requestD0 && in.auto_anon_in_0_d_ready) || t.requestD1;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.reset) {
      d.beatsLeft = 0;
      d.readys_mask = 3;
      d.state = 0;
    } else if (q.beatsLeft == 0) {
      d.state = t.winner;
      if (t.a_fire) {
        // After a win by input 0, input 1 gets first priority, and vice versa.
        d.readys_mask = t.winner | (chisel::bit(t.winner, 0) << 1);
        if (chisel::bit(t.winner, 0)) d.beatsLeft = beatsAI(in);
      }
    } else if (t.a_fire) {
      d.beatsLeft = q.beatsLeft - 1;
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
