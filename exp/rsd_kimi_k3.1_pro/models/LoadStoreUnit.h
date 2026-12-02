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
// LoadStoreUnit.sv:60-67: forwarding, MSHR and load-mode pipeline registers.
llmcpp::DArr<uint8_t, rsd_cfg::LOAD_ISSUE_WIDTH> storeLoadForwardedReg;
llmcpp::DArr<uint32_t, rsd_cfg::LOAD_ISSUE_WIDTH> forwardedLoadDataReg;
llmcpp::DArr<uint8_t, rsd_cfg::LOAD_ISSUE_WIDTH> mshrReadHitReg;
llmcpp::DArr<uint64_t, rsd_cfg::LOAD_ISSUE_WIDTH> mshrReadDataReg;
llmcpp::DArr<uint32_t, rsd_cfg::LOAD_ISSUE_WIDTH> loadAddrReg;
llmcpp::DArr<uint8_t, rsd_cfg::LOAD_ISSUE_WIDTH> loadMemAccessSizeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// LoadStoreUnit.sv:92-94: per-lane combinational load-data wires.
uint32_t loadLSQ_BlockData[rsd_cfg::LOAD_ISSUE_WIDTH];
uint32_t shiftedLoadData[rsd_cfg::LOAD_ISSUE_WIDTH];
uint32_t extendedLoadData[rsd_cfg::LOAD_ISSUE_WIDTH];
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// Model of LoadStoreUnit.sv. ph_0 selects and extends the registered load
// bypass data (or the current D-cache line) and computes queue allocatability;
// ph_next captures the tag-stage forwarding/MSHR information unless stalled.
using MemAccessMode = LoadStoreUnit_io::port_executedLoadMemAccessMode_t;
using PipelineControll = LoadStoreUnit_io::ctrl_backEnd_t;

// Fixed encodings from Decoder/OpFormat.sv:287-293.
enum MemAccessSizeType : uint8_t {
  MEM_ACCESS_SIZE_BYTE = 0,
  MEM_ACCESS_SIZE_HALF_WORD = 1,
  MEM_ACCESS_SIZE_WORD = 2,
  MEM_ACCESS_SIZE_VEC = 3
};

// LoadStoreUnit.sv:24-28: select a word at the D-cache-line byte offset.
LLMCPP_HELPER uint32_t ShiftCacheLineData(uint64_t srcLine, uint32_t addr) {
  const uint32_t offset = addr & ((uint32_t{1} << rsd_cfg::DCACHE_LINE_BYTE_NUM_BIT_WIDTH) - 1);
  return srcLine >> (offset * 8);
}

// LoadStoreUnit.sv:29-33: select a word at the store-queue-block byte offset.
LLMCPP_HELPER uint32_t ShiftForwardedData(uint32_t srcLine, uint32_t addr) {
  const uint32_t offset = addr & ((uint32_t{1} << rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE) - 1);
  return srcLine >> (offset * 8);
}

// LoadStoreUnit.sv:36-49: extend byte/half-word loads; words pass unchanged.
LLMCPP_HELPER uint32_t ExtendLoadData(uint32_t loadData, uint8_t mode) {
  const uint8_t size = MemAccessMode::size(mode);
  if (size == MEM_ACCESS_SIZE_BYTE) {
    const uint32_t byte = loadData & 0xffu;
    return MemAccessMode::isSigned(mode) && (byte & 0x80u) ? byte | 0xffffff00u : byte;
  }
  if (size == MEM_ACCESS_SIZE_HALF_WORD) {
    const uint32_t halfWord = loadData & 0xffffu;
    return MemAccessMode::isSigned(mode) && (halfWord & 0x8000u) ? halfWord | 0xffff0000u : halfWord;
  }
  return loadData;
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
// LoadStoreUnit.sv:95-115: latch-selected load data and scalar extension.
out.port_executedLoadVectorData = 0;
for (int i = 0; i < rsd_cfg::LOAD_ISSUE_WIDTH; ++i) {
  t.loadLSQ_BlockData[i] = q.storeLoadForwardedReg[i] ? q.forwardedLoadDataReg[i] :
                           q.mshrReadHitReg[i] ? q.mshrReadDataReg[i] : in.port_dcReadData;
  t.shiftedLoadData[i] = q.storeLoadForwardedReg[i]
      ? ShiftForwardedData(q.forwardedLoadDataReg[i], q.loadAddrReg[i])
      : q.mshrReadHitReg[i]
          ? ShiftCacheLineData(q.mshrReadDataReg[i], q.loadAddrReg[i])
          : ShiftCacheLineData(in.port_dcReadData, q.loadAddrReg[i]);
  t.extendedLoadData[i] = ExtendLoadData(t.shiftedLoadData[i], q.loadMemAccessSizeReg[i]);
}
// This configuration has one load lane, so each packed array is one value.
out.port_executedLoadData = t.extendedLoadData[0];
out.port_executedLoadVectorData = t.loadLSQ_BlockData[0];

// LoadStoreUnit.sv:119-122: both queues must have room outside recovery.
out.port_allocatable = in.port_loadQueueAllocatable && in.port_storeQueueAllocatable &&
                       !in.port_busyInRecovery;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// LoadStoreUnit.sv:69-89: synchronous reset has priority over pipeline stall.
for (int i = 0; i < rsd_cfg::LOAD_ISSUE_WIDTH; ++i) {
  if (in.port_rst) {
    d.storeLoadForwardedReg.at(i) = 0;
    d.forwardedLoadDataReg.at(i) = 0;
    d.mshrReadHitReg.at(i) = 0;
    d.mshrReadDataReg.at(i) = 0;
    d.loadAddrReg.at(i) = 0;
    d.loadMemAccessSizeReg.at(i) = MEM_ACCESS_SIZE_BYTE;
  }
  else if (!PipelineControll::stall(in.ctrl_backEnd)) {
    d.storeLoadForwardedReg.at(i) = in.port_storeLoadForwarded;
    d.forwardedLoadDataReg.at(i) = in.port_forwardedLoadData;
    d.mshrReadHitReg.at(i) = in.port_mshrReadHit;
    d.mshrReadDataReg.at(i) = in.port_mshrReadData;
    d.loadAddrReg.at(i) = in.port_executedLoadAddr_0;
    d.loadMemAccessSizeReg.at(i) = in.port_executedLoadMemAccessMode_0;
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
static_assert(std::is_same_v<LoadStoreUnit::In, LoadStoreUnit_In> && std::is_same_v<LoadStoreUnit::Out, LoadStoreUnit_Out> && LoadStoreUnit::kFrameV3, "LoadStoreUnit: the generated frame was changed");
