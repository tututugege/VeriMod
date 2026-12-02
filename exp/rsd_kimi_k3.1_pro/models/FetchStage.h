// FetchStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module FetchStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/FetchStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/FetchStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/FetchStage_io.h"
struct FetchStage {
  using In = FetchStage_In; using Out = FetchStage_Out; using Care = FetchStage_Care; using Out_S = FetchStage_Out_S;
  using In_0 = FetchStage_In_0; using Out_0 = FetchStage_Out_0;
  using In_1 = FetchStage_In_1; using Out_1 = FetchStage_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// FetchStage.sv:26-33 Previous cycle's stall, used for beginStall.
bool regStall{};
// FetchStage.sv:37,70-88 Packed valid/PC fetch lanes.
llmcpp::DArr<uint64_t, rsd_cfg::FETCH_WIDTH> pipeReg{};
// FetchStage.sv:100-110 Prediction captured on the first stalled cycle.
llmcpp::DArr<uint64_t, rsd_cfg::FETCH_WIDTH> regBrPred{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// Current-cycle values shared by the source sections and sequential update.
uint64_t brPred[rsd_cfg::FETCH_WIDTH]{};
unsigned isFlushed{};
bool stall{};
bool clear{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// FetchStage models ph_state with registered fetch/I-cache metadata, ph_0
// with branch prediction, ph_1 with downstream records, and ph_next with
// the three sequential blocks in Pipeline/FetchStage/FetchStage.sv.
using PipeReg = FetchStage_io::prev_nextStage_t;
using NextStage = FetchStage_io::port_nextStage_t;
using BranchPred = rsd::pk::BranchPred;
using Ctrl = FetchStage_io::ctrl_ifStage_t;
using Phy = FetchStage_io::port_icReadAddrIn_t;

// MemoryMapTypes.sv:54-60 ToAddrFromPC (identity unless RSD_NARROW_PC).
LLMCPP_HELPER uint32_t ToAddrFromPC(uint32_t pc) {
  if constexpr (rsd_cfg::PC_WIDTH == rsd_cfg::ADDR_WIDTH) return pc;
  else {
    const uint32_t lowMask = (uint32_t{1} << (rsd_cfg::PC_WIDTH - 1)) - 1;
    const uint32_t high = (pc >> (rsd_cfg::PC_WIDTH - 1)) & 1;
    return (high << (rsd_cfg::ADDR_WIDTH - 1)) | (pc & lowMask);
  }
}

// MemoryMapTypes.sv:226-270 ToPhyAddrFromLogical.
LLMCPP_HELPER uint32_t ToPhyAddrFromLogical(uint32_t logAddr) {
  uint32_t phyAddr{};
  uint32_t rawAddr = 0xCCCCCCCCu;
  bool uncachable = false, isIO = false;
  if (logAddr >= rsd_cfg::LOG_ADDR_ROM_BEGIN && logAddr <= rsd_cfg::LOG_ADDR_ROM_END) {
    const uint32_t mask = (uint32_t{1} << rsd_cfg::LOG_ADDR_ROM_ADDR_BIT_WIDTH) - 1;
    rawAddr = rsd_cfg::PHY_ADDR_ROM_BASE + (logAddr & mask);
  }
  else if (logAddr >= rsd_cfg::LOG_ADDR_RAM_BEGIN && logAddr <= rsd_cfg::LOG_ADDR_RAM_END) {
    const uint32_t mask = (uint32_t{1} << rsd_cfg::LOG_ADDR_RAM_ADDR_BIT_WIDTH) - 1;
    rawAddr = rsd_cfg::PHY_ADDR_RAM_BASE + (logAddr & mask);
  }
  else if (logAddr >= rsd_cfg::LOG_ADDR_UNCACHABLE_BEGIN && logAddr <= rsd_cfg::LOG_ADDR_UNCACHABLE_END) {
    const uint32_t mask = (uint32_t{1} << rsd_cfg::LOG_ADDR_UNCACHABLE_ADDR_BIT_WIDTH) - 1;
    rawAddr = rsd_cfg::PHY_ADDR_UNCACHABLE_BASE + (logAddr & mask);
    uncachable = true;
  }
  else if (logAddr >= rsd_cfg::LOG_ADDR_SERIAL_BEGIN && logAddr <= rsd_cfg::LOG_ADDR_SERIAL_END) {
    const uint32_t mask = (uint32_t{1} << rsd_cfg::LOG_ADDR_SERIAL_ADDR_BIT_WIDTH) - 1;
    rawAddr = rsd_cfg::PHY_ADDR_SERIAL_BASE + (logAddr & mask);
    uncachable = isIO = true;
  }
  else if (logAddr >= rsd_cfg::LOG_ADDR_CLINT_BEGIN && logAddr <= rsd_cfg::LOG_ADDR_CLINT_END) {
    const uint32_t mask = (uint32_t{1} << rsd_cfg::LOG_ADDR_CLINT_ADDR_BIT_WIDTH) - 1;
    rawAddr = rsd_cfg::PHY_ADDR_CLINT_BASE + (logAddr & mask);
    uncachable = isIO = true;
  }
  else if (logAddr >= rsd_cfg::LOG_ADDR_PLIC_BEGIN && logAddr <= rsd_cfg::LOG_ADDR_PLIC_END) {
    const uint32_t mask = (uint32_t{1} << rsd_cfg::LOG_ADDR_PLIC_ADDR_BIT_WIDTH) - 1;
    rawAddr = rsd_cfg::PHY_ADDR_PLIC_BASE + (logAddr & mask);
    uncachable = isIO = true;
  }
  Phy::set_isUncachable(phyAddr, uncachable);
  Phy::set_isIO(phyAddr, isIO);
  Phy::set_addr(phyAddr, rawAddr);
  return phyAddr;
}

// FetchStage.sv:116-147 Branch Prediction and subsequent-lane flushing.
LLMCPP_HELPER void BranchPrediction(const In_0& in, const Q& q, Tmp& t) {
  const uint8_t taken[rsd_cfg::FETCH_WIDTH] = {in.port_brPredTaken_0, in.port_brPredTaken_1};
  const uint32_t btb[rsd_cfg::FETCH_WIDTH] = {in.port_btbOut_0, in.port_btbOut_1};
  const uint16_t history[rsd_cfg::FETCH_WIDTH] = {in.port_brGlobalHistory_0, in.port_brGlobalHistory_1};
  const uint8_t pht[rsd_cfg::FETCH_WIDTH] = {in.port_phtPrevValue_0, in.port_phtPrevValue_1};
  for (int i = 0; i < rsd_cfg::FETCH_WIDTH; ++i) {
    const uint64_t pipe = q.pipeReg[i];
    uint64_t pred{};
    BranchPred::set_predAddr(pred, taken[i] ? btb[i] : PipeReg::pc(pipe) + rsd_cfg::INSN_BYTE_WIDTH);
    BranchPred::set_predTaken(pred, taken[i]);
    BranchPred::set_globalHistory(pred, history[i]);
    BranchPred::set_phtPrevValue(pred, pht[i]);
    t.brPred[i] = pred;
  }
  for (int i = 0; i < rsd_cfg::FETCH_WIDTH; ++i) {
    if (!q.regStall && PipeReg::valid(q.pipeReg[i]) && BranchPred::predTaken(t.brPred[i])) {
      for (int j = i + 1; j < rsd_cfg::FETCH_WIDTH; ++j) {
        if (PipeReg::valid(q.pipeReg[j])) t.isFlushed |= 1u << j;
      }
      break;
    }
  }
}

// FetchStage.sv:174-192 Construct the PreDecodeStageRegPath outputs.
LLMCPP_HELPER void PipelineRegisters(const In_1& in, const Q& q, const Tmp& t, Out_1& out) {
  const uint32_t insn[rsd_cfg::FETCH_WIDTH] = {in.port_icReadDataOut_0, in.port_icReadDataOut_1};
  llmcpp::u128 nextStage[rsd_cfg::FETCH_WIDTH]{};
  for (int i = 0; i < rsd_cfg::FETCH_WIDTH; ++i) {
    const uint64_t pipe = q.pipeReg[i];
    const bool valid = PipeReg::valid(pipe);
    NextStage::set_valid(nextStage[i], !(t.stall || t.clear || in.port_rst || (t.isFlushed & (1u << i))) && valid);
    NextStage::set_pc(nextStage[i], PipeReg::pc(pipe));
    NextStage::set_brPred(nextStage[i], q.regStall ? q.regBrPred[i] : t.brPred[i]);
    NextStage::set_insn(nextStage[i], valid ? insn[i] : 0);
  }
  out.port_nextStage_0 = nextStage[0];
  out.port_nextStage_1 = nextStage[1];
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 9 outputs:
    //   ctrl_ifStageEmpty port_fetchStageIsValid_0 port_fetchStageIsValid_1 port_fetchStagePC_0 port_fetchStagePC_1
    //   port_icRE port_icReadAddrIn port_updateBrHistory_0 port_updateBrHistory_1
// FetchStage.sv:50-56,143-167 Registered stage status and I-cache request.
out.ctrl_ifStageEmpty = !(PipeReg::valid(q.pipeReg[0]) || PipeReg::valid(q.pipeReg[1]));
out.port_fetchStageIsValid_0 = PipeReg::valid(q.pipeReg[0]);
out.port_fetchStageIsValid_1 = PipeReg::valid(q.pipeReg[1]);
out.port_fetchStagePC_0 = PipeReg::pc(q.pipeReg[0]);
out.port_fetchStagePC_1 = PipeReg::pc(q.pipeReg[1]);
out.port_icRE = PipeReg::valid(q.pipeReg[0]);
out.port_icReadAddrIn = ToPhyAddrFromLogical(ToAddrFromPC(PipeReg::pc(q.pipeReg[0])));
out.port_updateBrHistory_0 = !q.regStall && PipeReg::valid(q.pipeReg[0]);
out.port_updateBrHistory_1 = !q.regStall && PipeReg::valid(q.pipeReg[1]);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 1 outputs:
    //   ctrl_ifStageSendBubbleLower
    //   inputs that become readable at this phase (13):
    //     port_brGlobalHistory_0 port_brGlobalHistory_1 port_brPredTaken_0 port_brPredTaken_1 port_btbOut_0
    //     port_btbOut_1 port_icReadDataOut_0 port_icReadDataOut_1 port_icReadHit_0 port_icReadHit_1
    //     port_phtPrevValue_0 port_phtPrevValue_1 port_rst
// FetchStage.sv:40-64 I-cache miss backpressure; prediction is also ready now.
out.ctrl_ifStageSendBubbleLower = PipeReg::valid(q.pipeReg[0]) && !in.port_icReadHit_0;
BranchPrediction(in, q, t);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 3 outputs:
    //   perfCounter_icMiss port_nextStage_0 port_nextStage_1
    //   inputs that become readable at this phase (2):
    //     ctrl_ifStage prev_predNextPC
// FetchStage.sv:46-64 Control decode and first-stall I-cache miss event.
t.stall = Ctrl::stall(in.ctrl_ifStage);
t.clear = Ctrl::clear(in.ctrl_ifStage);
const bool beginStall = !q.regStall && t.stall;
out.perfCounter_icMiss = beginStall && PipeReg::valid(q.pipeReg[0]) && !in.port_icReadHit_0;
PipelineRegisters(in, q, t, out);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// FetchStage.sv:26-33,70-110 Reset has priority in all sequential blocks.
if (in.port_rst) {
  d.regStall = false;
  for (int i = 0; i < rsd_cfg::FETCH_WIDTH; ++i) {
    d.pipeReg.at(i) = 0;
    d.regBrPred.at(i) = 0;
  }
}
else {
  d.regStall = t.stall;
  if (!t.stall) {
    d.pipeReg.at(0) = in.prev_nextStage_0;
    d.pipeReg.at(1) = in.prev_nextStage_1;
  }
  else {
    for (int i = 0; i < rsd_cfg::FETCH_WIDTH; ++i) {
      if (t.isFlushed & (1u << i)) PipeReg::set_valid(d.pipeReg.at(i), false);
    }
  }
  if (!q.regStall && t.stall) {
    for (int i = 0; i < rsd_cfg::FETCH_WIDTH; ++i) d.regBrPred.at(i) = t.brPred[i];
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
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<FetchStage::In, FetchStage_In> && std::is_same_v<FetchStage::Out, FetchStage_Out> && FetchStage::kFrameV3, "FetchStage: the generated frame was changed");
