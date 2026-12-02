// IO_Unit model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module IO_Unit, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/IO_Unit_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/IO_Unit_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/IO_Unit_io.h"
struct IO_Unit {
  using In = IO_Unit_In; using Out = IO_Unit_Out; using Care = IO_Unit_Care; using Out_S = IO_Unit_Out_S;
  using In_0 = IO_Unit_In_0; using Out_0 = IO_Unit_Out_0;
  using In_1 = IO_Unit_In_1; using Out_1 = IO_Unit_Out_1;
  using In_2 = IO_Unit_In_2; using Out_2 = IO_Unit_Out_2;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
    rsd::TimerRegsters tmReg{};
    bool msip{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    rsd_cfg::uint_for_t<rsd_cfg::PHY_RAW_ADDR_WIDTH> phyRawReadAddr{}, phyRawWriteAddr{};
    rsd_cfg::uint_for_t<rsd_cfg::TIMER_REGISTER_WIDTH> incrementedMtime{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // IO_Unit: state exposes CLINT interrupts; ph_0 drives PLIC addresses/write
    // and serial output, ph_1 forwards PLIC read enable, ph_2 muxes readback.
    using TimerSplit = rsd::pk::TimerRegisterSplitPath;

    // IO/IO_Unit.sv:25 Commit the timer, with reset taking priority over the tick and writes.
    LLMCPP_HELPER void updateTimer(const In& in, const Q& q, const Tmp& t, D& d) {
      using namespace rsd_cfg;
      if (in.port_rst) {
        d.tmReg = {};
        return;
      }

      auto mtime = t.incrementedMtime;
      if (in.port_ioWE) {
        const auto data = in.port_ioWriteDataIn;
        switch (t.phyRawWriteAddr) {
          case PHY_ADDR_CLINT_TIMER_LOW:
            TimerSplit::set_low(mtime, data);
            break;
          case PHY_ADDR_CLINT_TIMER_HI:
            TimerSplit::set_hi(mtime, data);
            break;
          case PHY_ADDR_CLINT_TIMER_CMP_LOW: {
            auto mtimecmp = q.tmReg.mtimecmp.raw();
            TimerSplit::set_low(mtimecmp, data);
            d.tmReg.mtimecmp.set_raw(mtimecmp);
            break;
          }
          case PHY_ADDR_CLINT_TIMER_CMP_HI: {
            auto mtimecmp = q.tmReg.mtimecmp.raw();
            TimerSplit::set_hi(mtimecmp, data);
            d.tmReg.mtimecmp.set_raw(mtimecmp);
            break;
          }
        }
      }
      d.tmReg.mtime.set_raw(mtime);
    }

    // IO/IO_Unit.sv:37 Update the machine software interrupt bit.
    LLMCPP_HELPER void updateMsip(const In& in, const Tmp& t, D& d) {
      if (in.port_rst) {
        d.msip = false;
      } else if (in.port_ioWE && t.phyRawWriteAddr == rsd_cfg::PHY_ADDR_CLINT_MSIP) {
        d.msip = sv::bits(in.port_ioWriteDataIn, 0, 1);
      }
    }

    // IO/IO_Unit.sv:54 The interrupt sees the tick, but not this cycle's MMIO writes.
    LLMCPP_HELPER void timerInterrupt(const Q& q, Tmp& t, Out_S& out) {
      t.incrementedMtime = sv::bits(q.tmReg.mtime.raw() + 1, 0, rsd_cfg::TIMER_REGISTER_WIDTH);
      out.csrUnit_reqTimerInterrupt = t.incrementedMtime >= q.tmReg.mtimecmp.raw();
    }

    // IO/IO_Unit.sv:89 Reads use the current registers, independently of read enable.
    LLMCPP_HELPER auto readData(const In_2& in, const Q& q, const Tmp& t) {
      using namespace rsd_cfg;
      const auto addr = t.phyRawReadAddr;
      if (addr >= PHY_ADDR_PLIC_BASE && addr <= PHY_ADDR_PLIC_END) {
        return in.plicUnit_ioReadDataOut;
      }
      using ReadData = uint_for_t<DATA_WIDTH>;
      switch (addr) {
        case PHY_ADDR_SERIAL_STATUS: return ReadData{in.port_serialTxFull};
        case PHY_ADDR_CLINT_MSIP: return ReadData{q.msip};
        case PHY_ADDR_CLINT_TIMER_LOW: return TimerSplit::low(q.tmReg.mtime.raw());
        case PHY_ADDR_CLINT_TIMER_HI: return TimerSplit::hi(q.tmReg.mtime.raw());
        case PHY_ADDR_CLINT_TIMER_CMP_LOW: return TimerSplit::low(q.tmReg.mtimecmp.raw());
        // The RTL returns the compare high word for every unmatched address.
        default: return TimerSplit::hi(q.tmReg.mtimecmp.raw());
      }
    }

    // IO/IO_Unit.sv:117 Serial write data is driven even when the strobe is low.
    LLMCPP_HELPER void serialOutput(const In_0& in, const Tmp& t, Out_0& out) {
      out.port_serialWE = in.port_ioWE && t.phyRawWriteAddr == rsd_cfg::PHY_ADDR_SERIAL_OUTPUT;
      out.port_serialWriteDataOut = sv::bits(in.port_ioWriteDataIn, 0, rsd_cfg::SERIAL_OUTPUT_WIDTH);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   csrUnit_msip csrUnit_reqTimerInterrupt
    out.csrUnit_msip = q.msip;
    timerInterrupt(q, t, out);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 6 outputs:
    //   plicUnit_ioWE plicUnit_ioWriteDataIn plicUnit_phyRawReadAddrIn plicUnit_phyRawWriteAddrIn port_serialWE
    //   port_serialWriteDataOut
    //   inputs that become readable at this phase (7):
    //     port_ioReadAddrIn port_ioWE port_ioWriteAddrIn port_ioWriteDataIn port_rst port_rstStart port_serialTxFull
    // IO/IO_Unit.sv:50 Decode packed addresses and forward the raw PLIC bus signals.
    t.phyRawReadAddr = IO_Unit_io::port_ioReadAddrIn_t::addr(in.port_ioReadAddrIn);
    t.phyRawWriteAddr = IO_Unit_io::port_ioWriteAddrIn_t::addr(in.port_ioWriteAddrIn);
    out.plicUnit_phyRawReadAddrIn = t.phyRawReadAddr;
    out.plicUnit_phyRawWriteAddrIn = t.phyRawWriteAddr;
    out.plicUnit_ioWE = in.port_ioWE;
    out.plicUnit_ioWriteDataIn = in.port_ioWriteDataIn;
    serialOutput(in, t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   plicUnit_ioRE
    //   inputs that become readable at this phase (1):
    //     port_ioRE
    // IO/IO_Unit.sv:67 The PLIC receives the read enable as soon as it is ready.
    out.plicUnit_ioRE = in.port_ioRE;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 1 outputs:
    //   port_ioReadDataOut
    //   inputs that become readable at this phase (1):
    //     plicUnit_ioReadDataOut
    out.port_ioReadDataOut = readData(in, q, t);
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    updateTimer(in, q, t, d);
    updateMsip(in, t, d);
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    ph_1(in, q, t, out);
    ph_2(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<IO_Unit::In, IO_Unit_In> && std::is_same_v<IO_Unit::Out, IO_Unit_Out> && IO_Unit::kFrameV3, "IO_Unit: the generated frame was changed");
