// Main_Zynq_glue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module Main_Zynq__glue (the module Main_Zynq with its child units cut out; their ports are the child__port fields), cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/Main_Zynq_glue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/Main_Zynq_glue_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/Main_Zynq_glue_io.h"
struct Main_Zynq_glue {
  using In = Main_Zynq_glue_In; using Out = Main_Zynq_glue_Out; using Care = Main_Zynq_glue_Care; using Out_S = Main_Zynq_glue_Out_S;
  using In_0 = Main_Zynq_glue_In_0; using Out_0 = Main_Zynq_glue_Out_0;
  using In_1 = Main_Zynq_glue_In_1; using Out_1 = Main_Zynq_glue_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      unsigned count{};
      bool rst{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Main_Zynq and its ResetController: state drives reset and serial outputs,
    // phase 0 displays the committed PC, and phase 1 forwards the memory address.

    // Main_Zynq.sv:106 Locked clock and no program loader in this configuration.
    LLMCPP_HELPER void resetOutputs(const Q& q, Out_S& out) {
      out.posResetOut = q.rst;
      out.memory__rst = q.rst;
      out.core__rst = q.rst;
      out.core__rstStart = q.rst && q.count == 0;
    }

    // Main_Zynq.sv:199 Internal memory takes the core's packed physical address.
    LLMCPP_HELPER void memoryAccess(const In_1& in, Out_1& out) {
      out.memory__memAccessAddr = in.core__memAccessAddr;
    }

    // Main_Zynq.sv:214 The glue RTL ties txdBuffer low; simulation never stalls serial writes.
    LLMCPP_HELPER void serialOutputs(Out_S& out) {
      out.txd = false;
      out.core__serialTxFull = false;
    }

    // Main_Zynq.sv:241 Display the low bits of the last committed PC.
    LLMCPP_HELPER void ledOutputs(const In_0& in, Out_0& out) {
      out.ledOut = sv::bits(in.core__lastCommittedPC, 0, rsd_cfg::LED_WIDTH);
    }

    // ResetController.sv:15 Hold reset through the terminal count after release.
    static constexpr unsigned CYCLE_OF_RESET_SEQUENCE = 10000;
    LLMCPP_HELPER void resetController(const In& in, const Q& q, D& d) {
      const bool rstTrigger = !in.negResetIn;
      if (rstTrigger) {
        d.count = 0;
        d.rst = true;
      } else if (q.rst) {
        d.count = q.count + 1;
        d.rst = q.count < CYCLE_OF_RESET_SEQUENCE;
      } else {
        d.count = 0;
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   core__rst core__rstStart core__serialTxFull memory__rst posResetOut txd
    resetOutputs(q, out);
    serialOutputs(out);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 1 outputs:
    //   ledOut
    //   inputs that become readable at this phase (18):
    //     clk_n core__debugRegister core__lastCommittedPC externalInterruptRequest main_memory_body_rv
    //     memory__main_memory_body_ra memory__main_memory_body_wa memory__main_memory_body_we
    //     memory__main_memory_body_wv memory__memAccessBusy memory__memAccessResponse memory__memReadData
    //     memory__memReadDataReady memory__memReadSerial memory__nextMemReadSerial memory__nextMemWriteSerial
    //     negResetIn rxd
    ledOutputs(in, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   memory__memAccessAddr
    //   inputs that become readable at this phase (6):
    //     core__memAccessAddr core__memAccessRE core__memAccessWE core__memAccessWriteData core__serialWE
    //     core__serialWriteData
    memoryAccess(in, out);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    resetController(in, q, d);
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
static_assert(std::is_same_v<Main_Zynq_glue::In, Main_Zynq_glue_In> && std::is_same_v<Main_Zynq_glue::Out, Main_Zynq_glue_Out> && Main_Zynq_glue::kFrameV3, "Main_Zynq_glue: the generated frame was changed");
