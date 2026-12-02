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
      using MemAccessMode = LoadStoreUnit_io::port_executedLoadMemAccessMode_t;
      using PhyAddrPath = rsd_cfg::uint_for_t<rsd_cfg::PHY_ADDR_WIDTH>;
      using LSQ_BlockDataPath = std::remove_cvref_t<decltype(In::port_forwardedLoadData)>;
      using DCacheLinePath = std::remove_cvref_t<decltype(In::port_mshrReadData)>;
      using LoadLaneMask = rsd_cfg::uint_for_t<rsd_cfg::LOAD_ISSUE_WIDTH>;
      struct LoadPipelineReg {
          LSQ_BlockDataPath forwardedLoadDataReg{};
          DCacheLinePath mshrReadDataReg{};
          PhyAddrPath loadAddrReg{};
          rsd_cfg::uint_for_t<MemAccessMode::W> loadMemAccessSizeReg{};
      };
      llmcpp::DArr<LoadPipelineReg, rsd_cfg::LOAD_ISSUE_WIDTH> loadPipeline;
      LoadLaneMask storeLoadForwardedReg{};
      LoadLaneMask mshrReadHitReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // LoadStoreUnit.sv: ph_0 formats load results and checks allocation;
    // ph_next clocks the tag-stage inputs. ph_state has no outputs.
    using DataPath = rsd_cfg::uint_for_t<rsd_cfg::DATA_WIDTH>;
    enum : uint8_t { MEM_ACCESS_SIZE_BYTE = 0, MEM_ACCESS_SIZE_HALF_WORD = 1 };

    // LoadStoreUnit.sv:24 Align a cache or MSHR line to the load address.
    LLMCPP_HELPER DataPath ShiftCacheLineData(const Q::DCacheLinePath& srcLine, Q::PhyAddrPath addr) {
        const auto offset = sv::bits(addr, 0, rsd_cfg::DCACHE_LINE_BYTE_NUM_BIT_WIDTH);
        return sv::bits(srcLine, offset * rsd_cfg::BYTE_WIDTH, rsd_cfg::DATA_WIDTH);
    }

    // LoadStoreUnit.sv:29 A forwarded block uses its own byte offset.
    LLMCPP_HELPER DataPath ShiftForwardedData(const Q::LSQ_BlockDataPath& srcLine, Q::PhyAddrPath addr) {
        const auto offset = sv::bits(addr, 0, rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE);
        return sv::bits(srcLine, offset * rsd_cfg::BYTE_WIDTH, rsd_cfg::DATA_WIDTH);
    }

    // LoadStoreUnit.sv:36 Extend subword loads; word and vector modes pass through.
    LLMCPP_HELPER DataPath ExtendLoadData(DataPath loadData, rsd_cfg::uint_for_t<Q::MemAccessMode::W> mode) {
        const auto size = Q::MemAccessMode::size(mode);
        if (size != MEM_ACCESS_SIZE_BYTE && size != MEM_ACCESS_SIZE_HALF_WORD) return loadData;
        const int width = (size == MEM_ACCESS_SIZE_BYTE ? 1 : 2) * rsd_cfg::BYTE_WIDTH;
        const auto value = sv::bits(loadData, 0, width);
        if (Q::MemAccessMode::isSigned(mode) && sv::bits(value, width - 1, 1)) {
            return sv::bits(value - (uint64_t{1} << width), 0, rsd_cfg::DATA_WIDTH);
        }
        return value;
    }

    // LoadStoreUnit.sv:69 Reset takes priority over a backend stall.
    LLMCPP_HELPER void ClockLoadPipeline(const In& in, D& d) {
        if (in.port_rst) {
            d.storeLoadForwardedReg = 0;
            d.mshrReadHitReg = 0;
            d.loadPipeline.at(0) = {};
            return;
        }
        if (LoadStoreUnit_io::ctrl_backEnd_t::stall(in.ctrl_backEnd)) return;

        // The generated data and flag ports expose a single load lane.
        d.storeLoadForwardedReg = in.port_storeLoadForwarded;
        d.mshrReadHitReg = in.port_mshrReadHit;
        auto& lane = d.loadPipeline.at(0);
        lane.forwardedLoadDataReg = in.port_forwardedLoadData;
        lane.mshrReadDataReg = in.port_mshrReadData;
        lane.loadAddrReg = in.port_executedLoadAddr_0;
        lane.loadMemAccessSizeReg = in.port_executedLoadMemAccessMode_0;
    }

    // LoadStoreUnit.sv:95 Forwarded data wins over the MSHR and D-cache.
    LLMCPP_HELPER void FormatLoadResult(const In_0& in, const Q& q, Out_0& out) {
        const auto& lane = q.loadPipeline[0];
        DataPath shiftedLoadData;
        Q::LSQ_BlockDataPath loadLSQ_BlockData;
        if (q.storeLoadForwardedReg) {
            loadLSQ_BlockData = lane.forwardedLoadDataReg;
            shiftedLoadData = ShiftForwardedData(lane.forwardedLoadDataReg, lane.loadAddrReg);
        } else {
            const auto& srcLine = q.mshrReadHitReg ? lane.mshrReadDataReg : in.port_dcReadData;
            loadLSQ_BlockData = sv::bits(srcLine, 0, rsd_cfg::LSQ_BLOCK_WIDTH);
            shiftedLoadData = ShiftCacheLineData(srcLine, lane.loadAddrReg);
        }
        // The vector port zero-extends the unshifted LSQ block, not the cache line.
        out.port_executedLoadVectorData = loadLSQ_BlockData;
        out.port_executedLoadData = ExtendLoadData(shiftedLoadData, lane.loadMemAccessSizeReg);
    }

    // LoadStoreUnit.sv:119 Rename may allocate only when both queues are ready.
    LLMCPP_HELPER bool Allocatable(const In_0& in) {
        return in.port_loadQueueAllocatable && in.port_storeQueueAllocatable && !in.port_busyInRecovery;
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
    FormatLoadResult(in, q, out);
    out.port_allocatable = Allocatable(in);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    ClockLoadPipeline(in, d);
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
