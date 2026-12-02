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
      // IO_Unit.sv:26,37 -- architectural timer registers and CLINT software interrupt.
      rsd::TimerRegsters tmReg{};
      uint8_t msip{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // IO_Unit.sv:23,27 -- combinational raw addresses and next timer value.
      uint32_t phyRawReadAddr{};
      uint32_t phyRawWriteAddr{};
      rsd::TimerRegsters tmNext{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // IO_Unit: ph_state forms the timer's incremented value and state outputs;
    // ph_0 routes PLIC/serial traffic and applies timer writes, ph_1 forwards
    // the read enable, ph_2 selects read data, and ph_next commits state.

    // IO_Unit.sv:54 -- increment mtime while preserving mtimecmp.
    LLMCPP_HELPER rsd::TimerRegsters update_timer(const Q& q) {
      rsd::TimerRegsters tmNext = q.tmReg;
      tmNext.mtime.set_raw(q.tmReg.mtime.raw() + 1);
      return tmNext;
    }

    // IO_Unit.sv:58 -- compare before this cycle's timer writes are overlaid.
    LLMCPP_HELPER uint8_t generate_timer_interrupt(const rsd::TimerRegsters& tmNext) {
      return tmNext.mtime.raw() >= tmNext.mtimecmp.raw();
    }

    // IO_Unit.sv:70 -- a write replaces only the addressed 32-bit timer half.
    LLMCPP_HELPER void write_timer_register(const In_0& in, Tmp& t) {
      if (!in.port_ioWE) return;
      uint64_t mtime = t.tmNext.mtime.raw();
      uint64_t mtimecmp = t.tmNext.mtimecmp.raw();
      if (t.phyRawWriteAddr == rsd_cfg::PHY_ADDR_CLINT_TIMER_LOW) {
        rsd::pk::TimerRegisterPath::set_split_low(mtime, in.port_ioWriteDataIn);
        t.tmNext.mtime.set_raw(mtime);
      }
      else if (t.phyRawWriteAddr == rsd_cfg::PHY_ADDR_CLINT_TIMER_HI) {
        rsd::pk::TimerRegisterPath::set_split_hi(mtime, in.port_ioWriteDataIn);
        t.tmNext.mtime.set_raw(mtime);
      }
      else if (t.phyRawWriteAddr == rsd_cfg::PHY_ADDR_CLINT_TIMER_CMP_LOW) {
        rsd::pk::TimerRegisterPath::set_split_low(mtimecmp, in.port_ioWriteDataIn);
        t.tmNext.mtimecmp.set_raw(mtimecmp);
      }
      else if (t.phyRawWriteAddr == rsd_cfg::PHY_ADDR_CLINT_TIMER_CMP_HI) {
        rsd::pk::TimerRegisterPath::set_split_hi(mtimecmp, in.port_ioWriteDataIn);
        t.tmNext.mtimecmp.set_raw(mtimecmp);
      }
    }

    // IO_Unit.sv:89 -- read mux; every other address defaults to mtimecmp.hi.
    LLMCPP_HELPER uint32_t select_read_data(const In_2& in, const Q& q, const Tmp& t) {
      if (t.phyRawReadAddr == rsd_cfg::PHY_ADDR_SERIAL_STATUS) {
        return in.port_serialTxFull;
      }
      else if (t.phyRawReadAddr == rsd_cfg::PHY_ADDR_CLINT_MSIP) {
        return q.msip;
      }
      else if (rsd_cfg::PHY_ADDR_PLIC_BASE <= t.phyRawReadAddr &&
               t.phyRawReadAddr <= rsd_cfg::PHY_ADDR_PLIC_END) {
        return in.plicUnit_ioReadDataOut;
      }
      else if (t.phyRawReadAddr == rsd_cfg::PHY_ADDR_CLINT_TIMER_LOW) {
        return rsd::pk::TimerRegisterPath::split_low(q.tmReg.mtime.raw());
      }
      else if (t.phyRawReadAddr == rsd_cfg::PHY_ADDR_CLINT_TIMER_HI) {
        return rsd::pk::TimerRegisterPath::split_hi(q.tmReg.mtime.raw());
      }
      else if (t.phyRawReadAddr == rsd_cfg::PHY_ADDR_CLINT_TIMER_CMP_LOW) {
        return rsd::pk::TimerRegisterPath::split_low(q.tmReg.mtimecmp.raw());
      }
      return rsd::pk::TimerRegisterPath::split_hi(q.tmReg.mtimecmp.raw());
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   csrUnit_msip csrUnit_reqTimerInterrupt
    t.tmNext = update_timer(q);
    out.csrUnit_msip = q.msip;
    out.csrUnit_reqTimerInterrupt = generate_timer_interrupt(t.tmNext);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 6 outputs:
    //   plicUnit_ioWE plicUnit_ioWriteDataIn plicUnit_phyRawReadAddrIn plicUnit_phyRawWriteAddrIn port_serialWE
    //   port_serialWriteDataOut
    //   inputs that become readable at this phase (7):
    //     port_ioReadAddrIn port_ioWE port_ioWriteAddrIn port_ioWriteDataIn port_rst port_rstStart port_serialTxFull
    // IO_Unit.sv:51 -- discard isIO/isUncachable; only addr is a raw address.
    t.phyRawReadAddr = IO_Unit_io::port_ioReadAddrIn_t::addr(in.port_ioReadAddrIn);
    t.phyRawWriteAddr = IO_Unit_io::port_ioWriteAddrIn_t::addr(in.port_ioWriteAddrIn);

    // IO_Unit.sv:63 -- PLIC control is a direct combinational forwarding path.
    out.plicUnit_ioWE = in.port_ioWE;
    out.plicUnit_ioWriteDataIn = in.port_ioWriteDataIn;
    out.plicUnit_phyRawReadAddrIn = t.phyRawReadAddr;
    out.plicUnit_phyRawWriteAddrIn = t.phyRawWriteAddr;
    write_timer_register(in, t);

    // IO_Unit.sv:117 -- serial payload is always driven; only its enable qualifies writes.
    out.port_serialWE = in.port_ioWE &&
                        t.phyRawWriteAddr == rsd_cfg::PHY_ADDR_SERIAL_OUTPUT;
    out.port_serialWriteDataOut = in.port_ioWriteDataIn;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   plicUnit_ioRE
    //   inputs that become readable at this phase (1):
    //     port_ioRE
    out.plicUnit_ioRE = in.port_ioRE;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 1 outputs:
    //   port_ioReadDataOut
    //   inputs that become readable at this phase (1):
    //     plicUnit_ioReadDataOut
    out.port_ioReadDataOut = select_read_data(in, q, t);
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // IO_Unit.sv:28 -- reset dominates both independently clocked state elements.
    if (in.port_rst) {
      d.tmReg = {};
      d.msip = 0;
    }
    else {
      d.tmReg = t.tmNext;
      if (in.port_ioWE && t.phyRawWriteAddr == rsd_cfg::PHY_ADDR_CLINT_MSIP) {
        d.msip = sv::bits(in.port_ioWriteDataIn, 0, 1);
      }
    }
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
