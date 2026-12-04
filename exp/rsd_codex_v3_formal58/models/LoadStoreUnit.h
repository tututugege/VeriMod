// LoadStoreUnit model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module LoadStoreUnit, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/LoadStoreUnit_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/LoadStoreUnit_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/LoadStoreUnit_io.h"
struct LoadStoreUnit {
  using In = LoadStoreUnit_In; using Out = LoadStoreUnit_Out; using Care = LoadStoreUnit_Care; using Out_S = LoadStoreUnit_Out_S;
  using In_0 = LoadStoreUnit_In_0; using Out_0 = LoadStoreUnit_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      bool storeLoadForwardedReg{};
      rsd_cfg::uint_for_t<rsd_cfg::LSQ_BLOCK_WIDTH> forwardedLoadDataReg{};
      bool mshrReadHitReg{};
      std::remove_cvref_t<decltype(In::port_mshrReadData)> mshrReadDataReg{};
      std::remove_cvref_t<decltype(In::port_executedLoadAddr_0)> loadAddrReg{};
      std::remove_cvref_t<decltype(In::port_executedLoadMemAccessMode_0)> loadMemAccessSizeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // LoadStoreUnit resolves load data and queue availability in ph_0.
    // ph_next latches the tag-stage data and metadata for the next cycle.
    static constexpr uint8_t MEM_ACCESS_SIZE_BYTE = 0;
    static constexpr uint8_t MEM_ACCESS_SIZE_HALF_WORD = 1;
    using DataPath = rsd_cfg::uint_for_t<rsd_cfg::DATA_WIDTH>;

    // LoadStoreUnit.sv:21 Align a cache line or forwarded block to the load address.
    template <unsigned OffsetWidth, class Line>
    LLMCPP_HELPER DataPath ShiftLoadData(Line line, uint32_t addr) {
      const unsigned byteOffset = sv::bits(addr, 0, OffsetWidth);
      return sv::bits(line, byteOffset * 8, rsd_cfg::DATA_WIDTH);
    }

    // LoadStoreUnit.sv:36 Extend byte and halfword loads according to their mode.
    LLMCPP_HELPER DataPath ExtendLoadData(DataPath data, uint8_t mode) {
      using Mode = LoadStoreUnit_io::port_executedLoadMemAccessMode_t;
      const auto size = Mode::size(mode);
      if (size == MEM_ACCESS_SIZE_BYTE || size == MEM_ACCESS_SIZE_HALF_WORD) {
        const unsigned width = size == MEM_ACCESS_SIZE_BYTE ? 8 : 16;
        const DataPath value = sv::bits(data, 0, width);
        const DataPath sign = DataPath{1} << (width - 1);
        return Mode::isSigned(mode) ? (value ^ sign) - sign : value;
      }
      return data;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 3 outputs:
    //   port_allocatable port_executedLoadData port_executedLoadVectorData
    //   inputs that become readable at this phase (10):
    //     ctrl_backEnd port_busyInRecovery port_dcReadData port_executedLoadAddr_0 port_executedLoadMemAccessMode_0
    //     port_loadQueueAllocatable port_mshrReadData port_mshrReadHit port_rst port_storeQueueAllocatable
    using BlockData = rsd_cfg::uint_for_t<rsd_cfg::LSQ_BLOCK_WIDTH>;
    DataPath shiftedLoadData;
    BlockData loadLSQ_BlockData;
    if (q.storeLoadForwardedReg) {
      loadLSQ_BlockData = q.forwardedLoadDataReg;
      shiftedLoadData = ShiftLoadData<rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE>(
          q.forwardedLoadDataReg, q.loadAddrReg);
    } else {
      const auto cacheLine = q.mshrReadHitReg ? q.mshrReadDataReg : in.port_dcReadData;
      loadLSQ_BlockData = sv::bits(cacheLine, 0, rsd_cfg::LSQ_BLOCK_WIDTH);
      shiftedLoadData = ShiftLoadData<rsd_cfg::DCACHE_LINE_BYTE_NUM_BIT_WIDTH>(
          cacheLine, q.loadAddrReg);
    }
    out.port_executedLoadVectorData = loadLSQ_BlockData;
    out.port_executedLoadData = ExtendLoadData(shiftedLoadData, q.loadMemAccessSizeReg);
    out.port_allocatable = in.port_loadQueueAllocatable && in.port_storeQueueAllocatable &&
                           !in.port_busyInRecovery;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      d.storeLoadForwardedReg = false;
      d.forwardedLoadDataReg = 0;
      d.mshrReadHitReg = false;
      d.mshrReadDataReg = 0;
      d.loadAddrReg = 0;
      d.loadMemAccessSizeReg = MEM_ACCESS_SIZE_BYTE;
    } else if (!LoadStoreUnit_io::ctrl_backEnd_t::stall(in.ctrl_backEnd)) {
      d.storeLoadForwardedReg = in.port_storeLoadForwarded;
      d.forwardedLoadDataReg = in.port_forwardedLoadData;
      d.mshrReadHitReg = in.port_mshrReadHit;
      d.mshrReadDataReg = in.port_mshrReadData;
      d.loadAddrReg = in.port_executedLoadAddr_0;
      d.loadMemAccessSizeReg = in.port_executedLoadMemAccessMode_0;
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
static_assert(std::is_same_v<LoadStoreUnit::In, LoadStoreUnit_In> && std::is_same_v<LoadStoreUnit::Out, LoadStoreUnit_Out> && LoadStoreUnit::kFrameV3, "LoadStoreUnit: the generated frame was changed");
