// MemoryAccessStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module MemoryAccessStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/MemoryAccessStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/MemoryAccessStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/MemoryAccessStage_io.h"
struct MemoryAccessStage {
  using In = MemoryAccessStage_In; using Out = MemoryAccessStage_Out; using Care = MemoryAccessStage_Care; using Out_S = MemoryAccessStage_Out_S;
  using In_0 = MemoryAccessStage_In_0; using Out_0 = MemoryAccessStage_Out_0;
  using In_1 = MemoryAccessStage_In_1; using Out_1 = MemoryAccessStage_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// MemoryAccessStage.sv:45 packed pipeline registers; reset clears only valid.
llmcpp::DArr<llmcpp::BV<165>, rsd_cfg::MEM_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// Pipeline control and per-lane recovery decisions from ph_0.
bool stall{}, clear{};
bool flush[rsd_cfg::MEM_ISSUE_WIDTH]{};
bool update[rsd_cfg::MEM_ISSUE_WIDTH]{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// Pipeline/MemoryBackEnd/MemoryAccessStage.sv: registered pipeReg feeds state
// outputs; ph_0 resolves control/recovery and the store lane; ph_1 selects the
// load-lane result. ph_next implements the synchronous pipeline register.
using Pipe = MemoryAccessStage_io::prev_nextStage_t;
using Next = MemoryAccessStage_io::port_nextStage_t;
using PReg = MemoryAccessStage_io::bypass_memDstRegDataOut_t;
using Ctrl = MemoryAccessStage_io::ctrl_backEnd_t;
using PipeValue = llmcpp::BV<165>;
using NextValue = llmcpp::BV<133>;

// Fixed package encodings (MemoryMapTypes.sv and PipelineTypes.sv).
enum Encoding : uint8_t { MMT_IO = 1, EXEC_STATE_SUCCESS = 1 };

// RenameLogic/ActiveListIndexTypes.sv:20 SelectiveFlushDetector.
LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                           uint8_t tailPtr, bool flushAll,
                                           uint8_t opPtr) {
  if (!detectRange) return false;
  if (flushAll) return true;
  if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
  return opPtr >= headPtr || opPtr < tailPtr;
}

// MemoryAccessStage.sv:155 construct a packed PRegDataPath.
LLMCPP_HELPER uint64_t MakePRegData(uint32_t data, bool valid) {
  uint64_t result{};
  PReg::set_data(result, data);
  PReg::set_valid(result, valid);
  return result;
}

// MemoryAccessStage.sv:158 store-lane data is defined only for SC.
LLMCPP_HELPER uint64_t MakeStoreDataOut(const PipeValue& pipeReg) {
  uint64_t stDataOut{};
  if (Pipe::isStore(pipeReg) && Pipe::isZalrsc(pipeReg)) {
    PReg::set_data(stDataOut, Pipe::isScFail(pipeReg) ?
                   rsd_cfg::SC_CODE_FAIL : rsd_cfg::SC_CODE_SUCCESS);
    PReg::set_valid(stDataOut, Pipe::regValid(pipeReg));
  }
  return stDataOut;
}

// MemoryAccessStage.sv:126 load, AMO, CSR, multiply and address result selection.
// The elaborated separate-pipe configuration has no mulDataOut override.
LLMCPP_HELPER uint64_t MakeLoadDataOut(const In_1& in, const PipeValue& pipeReg) {
  uint32_t data{};
  if (Pipe::isLoad(pipeReg) || (Pipe::isZaamo(pipeReg) && !Pipe::amoCacheHit(pipeReg))) {
    data = Pipe::memMapType(pipeReg) == MMT_IO ?
           in.ioUnit_ioReadDataOut : in.loadStoreUnit_executedLoadData;
  } else if (Pipe::isZaamo(pipeReg) && Pipe::amoCacheHit(pipeReg)) {
    data = PReg::data(in.amoCache_readDataOut);
  } else if (Pipe::isCSR(pipeReg)) {
    data = Pipe::csrDataOut(pipeReg);
  } else {
    data = Pipe::addrOut(pipeReg);
  }
  return MakePRegData(data, Pipe::regValid(pipeReg) && !Pipe::isDiv(pipeReg));
}

// MemoryAccessStage.sv:184 common MemoryRegisterWriteStageRegPath construction.
LLMCPP_HELPER NextValue MakeNextStage(const PipeValue& pipeReg, uint64_t dataOut,
                                      bool update, bool valid) {
  NextValue nextStage{};
  Next::set_dataOut(nextStage, dataOut);
  Next::set_opDst(nextStage, Pipe::opDst(pipeReg));
  Next::set_activeListPtr(nextStage, Pipe::activeListPtr(pipeReg));
  Next::set_loadQueueRecoveryPtr(nextStage, Pipe::loadQueueRecoveryPtr(pipeReg));
  Next::set_storeQueueRecoveryPtr(nextStage, Pipe::storeQueueRecoveryPtr(pipeReg));
  Next::set_execState(nextStage, Pipe::execState(pipeReg));
  Next::set_pc(nextStage, Pipe::pc(pipeReg));
  Next::set_addrOut(nextStage, Pipe::addrOut(pipeReg));
  Next::set_isStore(nextStage, Pipe::isStore(pipeReg));
  Next::set_isLoad(nextStage, Pipe::isLoad(pipeReg));
  Next::set_isDiv(nextStage, Pipe::isDiv(pipeReg));
  Next::set_hasAllocatedMSHR(nextStage, Pipe::hasAllocatedMSHR(pipeReg));
  Next::set_mshrID(nextStage, Pipe::mshrID(pipeReg));
  Next::set_storeForwardMiss(nextStage, Pipe::storeForwardMiss(pipeReg));
  Next::set_zaamoReleaseMSHR(nextStage,
      update && Pipe::isZaamo(pipeReg) && Pipe::writeAMOCache(pipeReg));
  Next::set_elp(nextStage, Pipe::elp(pipeReg));
  Next::set_valid(nextStage, valid);
  return nextStage;
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 3 outputs:
    //   amoCache_writeAddr bypass_memDstRegDataOut_1 ioUnit_ioReadAddrIn
// MemoryAccessStage.sv:113 defaults and registered-address/state-only payloads.
const auto& ldPipeReg = q.pipeReg[0];
out.amoCache_writeAddr = 0;
if (Pipe::isZaamo(ldPipeReg) &&
    (Pipe::isLoad(ldPipeReg) || !Pipe::amoCacheHit(ldPipeReg))) {
  out.amoCache_writeAddr = Pipe::phyAddrOut(ldPipeReg);
}
out.ioUnit_ioReadAddrIn = Pipe::phyAddrOut(ldPipeReg);
out.bypass_memDstRegDataOut_1 =
    MakeStoreDataOut(q.pipeReg[rsd_cfg::STORE_ISSUE_LANE_BEGIN]);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   amoCache_invalidate amoCache_writeEnable ioUnit_ioRE port_nextStage_1
    //   inputs that become readable at this phase (10):
    //     amoCache_readDataOut ctrl_backEnd loadStoreUnit_executedLoadData loadStoreUnit_executedLoadVectorData
    //     mulDivUnit_mulDataOut port_rst recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
// MemoryAccessStage.sv:86 pipeline control, flush and update qualification.
t.stall = Ctrl::stall(in.ctrl_backEnd);
t.clear = Ctrl::clear(in.ctrl_backEnd);
for (int i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i) {
  const auto& pipeReg = q.pipeReg[i];
  t.flush[i] = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
      in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
      in.recovery_flushAllInsns, Pipe::activeListPtr(pipeReg));
  t.update[i] = Pipe::valid(pipeReg) && !t.stall && !t.clear && !t.flush[i];
}

// MemoryAccessStage.sv:118 lane-zero AMO controls and I/O read request.
const auto& ldPipeReg = q.pipeReg[0];
const bool ldIsLoad = Pipe::isLoad(ldPipeReg);
const bool ldIsZaamo = Pipe::isZaamo(ldPipeReg);
const bool ldAmoCacheHit = Pipe::amoCacheHit(ldPipeReg);
out.amoCache_writeEnable = ldIsZaamo && (ldIsLoad || !ldAmoCacheHit) &&
    t.update[0] && Pipe::writeAMOCache(ldPipeReg);
out.amoCache_invalidate = !ldIsLoad && ldIsZaamo && ldAmoCacheHit &&
    t.update[0] && Pipe::regValid(ldPipeReg);
out.ioUnit_ioRE = ldIsLoad && Pipe::valid(ldPipeReg) && !t.flush[0] &&
    !t.clear && Pipe::memMapType(ldPipeReg) == MMT_IO &&
    Pipe::execState(ldPipeReg) == EXEC_STATE_SUCCESS;

// MemoryAccessStage.sv:158 and 184 complete the independent store lane.
const int stLane = rsd_cfg::STORE_ISSUE_LANE_BEGIN;
const auto& stPipeReg = q.pipeReg[stLane];
out.port_nextStage_1 = MakeNextStage(stPipeReg, MakeStoreDataOut(stPipeReg),
    t.update[stLane], !(t.stall || t.clear || in.port_rst || t.flush[stLane]) &&
                       Pipe::valid(stPipeReg));
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 3 outputs:
    //   amoCache_writeData bypass_memDstRegDataOut_0 port_nextStage_0
    //   inputs that become readable at this phase (3):
    //     ioUnit_ioReadDataOut prev_nextStage_0 prev_nextStage_1
// MemoryAccessStage.sv:126 select lane-zero data once its producers are ready.
const auto& ldPipeReg = q.pipeReg[0];
const uint64_t ldDataOut = MakeLoadDataOut(in, ldPipeReg);
out.bypass_memDstRegDataOut_0 = ldDataOut;

// A 32-bit data assignment zero-extends into the 33-bit AMO writeData struct.
out.amoCache_writeData = 0;
if (Pipe::isZaamo(ldPipeReg) &&
    (Pipe::isLoad(ldPipeReg) || !Pipe::amoCacheHit(ldPipeReg))) {
  PReg::set_data(out.amoCache_writeData, PReg::data(ldDataOut));
}

out.port_nextStage_0 = MakeNextStage(ldPipeReg, ldDataOut, t.update[0],
    !(t.stall || t.clear || in.port_rst || t.flush[0]) && Pipe::valid(ldPipeReg));
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// MemoryAccessStage.sv:46 synchronous reset/stall behavior.
if (in.port_rst) {
  for (int i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i) {
    auto pipeReg = q.pipeReg[i];
    Pipe::set_valid(pipeReg, 0);
    d.pipeReg.at(i) = pipeReg;
  }
} else if (!t.stall) {
  d.pipeReg.at(0) = in.prev_nextStage_0;
  d.pipeReg.at(rsd_cfg::STORE_ISSUE_LANE_BEGIN) = in.prev_nextStage_1;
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
static_assert(std::is_same_v<MemoryAccessStage::In, MemoryAccessStage_In> && std::is_same_v<MemoryAccessStage::Out, MemoryAccessStage_Out> && MemoryAccessStage::kFrameV3, "MemoryAccessStage: the generated frame was changed");
