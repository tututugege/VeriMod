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
      uint16_t beatsLeft = 0;    // 9-bit remaining beats in active A-channel burst (rst 0)
      uint8_t  readys_mask = 0;  // 2-bit TLArbiter.roundRobin mask (rst 0x3)
      bool     state_0 = false;  // latched A-channel burst owner: in_0 (rst 0)
      bool     state_1 = false;  // latched A-channel burst owner: in_1 (rst 0)
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool    idle = false;
      uint8_t readys_valid = 0;
      uint8_t readys_readys = 0;
      bool    winner_0 = false;
      bool    winner_1 = false;
      bool    out_0_a_valid = false;
      bool    d_for_in0 = false;
      bool    d_for_in1 = false;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models TileLink TLXbar (Xbar.scala) with 2-to-1 TLArbiter.roundRobin on channel A
    // (in_0: coherent DCache, source [0,4); in_1: ICache Get-only 64B, source 4; out_0: single slave).
    // TLMonitor_38 / TLMonitor_39 are simulation-only assertion monitors with no outputs and are omitted.
    //   ph_0: channel A arbitration/mux, channel B/C routing, channel D valid/source demux.
    //   ph_1: channel D ready fanin (depends on in_0_d_ready).
    //   ph_next: channel A arbiter burst counter, round-robin mask, and locked owner state.
    static constexpr int      kIn0SourceBits = 2;
    static constexpr unsigned kIn0SourceMask = chisel::low_mask(kIn0SourceBits);
    static constexpr unsigned kIn1SourceId   = 4u;
    static constexpr unsigned kTlGetOpcode   = 4u;
    static constexpr unsigned kIn1Size       = 6u;   // 64B cache-line fetch
    static constexpr int      kMaxLgSize     = 12;   // 4096B max transfer size
    static constexpr int      kBeatBytes     = boom_cfg::kRowBits / 8;
    static constexpr int      kLogBeatBytes  = chisel::log2ceil(kBeatBytes);
    static constexpr int      kBeatsBits     = kMaxLgSize - kLogBeatBytes;
    static constexpr unsigned kBeatsMask     = chisel::low_mask(kBeatsBits);

    // TLArbiter.roundRobin (Arbiter.scala): 2-input round-robin ready bitmask
    LLMCPP_HELPER uint8_t rr_readys(unsigned valid, unsigned mask) {
      const unsigned unmasked = valid & (~mask & 0x3u);
      const unsigned filter   = (unmasked << 2) | valid;
      const unsigned unready  = ((filter >> 1) | (filter >> 2) | (filter >> 3)) | (mask << 2);
      return ~((unready >> 2) & unready) & 0x3u;
    }

    // TLArbiter.roundRobin (Arbiter.scala): mask covering granted port and higher indices
    LLMCPP_HELPER uint8_t rr_next_mask(unsigned readys, unsigned valid) {
      const unsigned granted = readys & valid;
      return (granted | (granted << 1)) & 0x3u;
    }

    // TLEdge.numBeats1 (Xbar.scala:253): remaining data beats after beat 0 on channel A
    LLMCPP_HELPER uint16_t num_beats1_a(unsigned opcode, unsigned size) {
      if (chisel::bit(opcode, 2)) return 0;  // opcodes 4..7 carry no A-channel data
      return (~(chisel::low_mask(kMaxLgSize) << size) >> kLogBeatBytes) & kBeatsMask;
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
    // Channel A: 2-to-1 round-robin TLArbiter (Xbar.scala:264)
    t.idle = (q.beatsLeft == 0);
    t.readys_valid = (in.auto_anon_in_1_a_valid << 1) | in.auto_anon_in_0_a_valid;
    t.readys_readys = rr_readys(t.readys_valid, q.readys_mask);
    t.winner_0 = chisel::bit(t.readys_readys, 0) && in.auto_anon_in_0_a_valid;
    t.winner_1 = chisel::bit(t.readys_readys, 1) && in.auto_anon_in_1_a_valid;

    const bool muxState_0 = t.idle ? t.winner_0 : q.state_0;
    const bool muxState_1 = t.idle ? t.winner_1 : q.state_1;

    out.auto_anon_in_0_a_ready = in.auto_anon_out_a_ready && (t.idle ? chisel::bit(t.readys_readys, 0) : q.state_0);
    out.auto_anon_in_1_a_ready = in.auto_anon_out_a_ready && (t.idle ? chisel::bit(t.readys_readys, 1) : q.state_1);

    t.out_0_a_valid = t.idle
        ? (in.auto_anon_in_0_a_valid || in.auto_anon_in_1_a_valid)
        : ((q.state_0 && in.auto_anon_in_0_a_valid) || (q.state_1 && in.auto_anon_in_1_a_valid));
    out.auto_anon_out_a_valid = t.out_0_a_valid;

    // Mux1H onto out.a.bits (in_1 emits constant 64B Get from source 4 with full mask and zero data)
    out.auto_anon_out_a_bits_opcode  = (muxState_0 ? in.auto_anon_in_0_a_bits_opcode  : 0u) | (muxState_1 ? kTlGetOpcode : 0u);
    out.auto_anon_out_a_bits_param   =  muxState_0 ? in.auto_anon_in_0_a_bits_param   : 0u;
    out.auto_anon_out_a_bits_size    = (muxState_0 ? in.auto_anon_in_0_a_bits_size    : 0u) | (muxState_1 ? kIn1Size     : 0u);
    out.auto_anon_out_a_bits_source  = (muxState_0 ? in.auto_anon_in_0_a_bits_source  : 0u) | (muxState_1 ? kIn1SourceId : 0u);
    out.auto_anon_out_a_bits_address = (muxState_0 ? in.auto_anon_in_0_a_bits_address : 0u) | (muxState_1 ? in.auto_anon_in_1_a_bits_address : 0u);
    out.auto_anon_out_a_bits_mask    = (muxState_0 ? in.auto_anon_in_0_a_bits_mask    : 0u) | (muxState_1 ? 0xFFu        : 0u);
    out.auto_anon_out_a_bits_data    =  muxState_0 ? in.auto_anon_in_0_a_bits_data    : 0ull;

    // Channel B: routed exclusively to in_0 for source in [0, 4) (Xbar.scala:163, 250)
    const bool b_for_in0 = !chisel::bit(in.auto_anon_out_b_bits_source, kIn0SourceBits);
    out.auto_anon_in_0_b_valid       = in.auto_anon_out_b_valid && b_for_in0;
    out.auto_anon_in_0_b_bits_source = in.auto_anon_out_b_bits_source & kIn0SourceMask;
    out.auto_anon_out_b_ready        = b_for_in0 && in.auto_anon_in_0_b_ready;

    // Channel C: in_0 only, source ID range starts at 0 (Xbar.scala:172)
    out.auto_anon_out_c_bits_source  = in.auto_anon_in_0_c_bits_source;

    // Channel D: demux to in_0 (source in [0, 4)) and in_1 (source == 4) (Xbar.scala:182, 251)
    t.d_for_in0 = !chisel::bit(in.auto_anon_out_d_bits_source, kIn0SourceBits);
    t.d_for_in1 = (in.auto_anon_out_d_bits_source == kIn1SourceId);
    out.auto_anon_in_0_d_valid       = in.auto_anon_out_d_valid && t.d_for_in0;
    out.auto_anon_in_0_d_bits_source = in.auto_anon_out_d_bits_source & kIn0SourceMask;
    out.auto_anon_in_1_d_valid       = in.auto_anon_out_d_valid && t.d_for_in1;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   auto_anon_out_d_ready
    //   inputs that become readable at this phase (1):
    //     auto_anon_in_0_d_ready
    // Channel D ready fanin: in_1.d.ready is constant true (Xbar.scala:260, 294)
    out.auto_anon_out_d_ready = (t.d_for_in0 && in.auto_anon_in_0_d_ready) || t.d_for_in1;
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
    const bool latch = t.idle && in.auto_anon_out_a_ready;
    if (latch) {
      d.beatsLeft = t.winner_0
          ? num_beats1_a(in.auto_anon_in_0_a_bits_opcode, in.auto_anon_in_0_a_bits_size)
          : 0;
      if (t.readys_valid) {
        d.readys_mask = rr_next_mask(t.readys_readys, t.readys_valid);
      }
    } else if (in.auto_anon_out_a_ready && t.out_0_a_valid) {
      d.beatsLeft = (q.beatsLeft - 1u) & kBeatsMask;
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
