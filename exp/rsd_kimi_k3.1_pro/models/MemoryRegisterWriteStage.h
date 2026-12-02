// MemoryRegisterWriteStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module MemoryRegisterWriteStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/MemoryRegisterWriteStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/MemoryRegisterWriteStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/MemoryRegisterWriteStage_io.h"
struct MemoryRegisterWriteStage {
  using In = MemoryRegisterWriteStage_In; using Out = MemoryRegisterWriteStage_Out; using Care = MemoryRegisterWriteStage_Care; using Out_S = MemoryRegisterWriteStage_Out_S;
  using In_0 = MemoryRegisterWriteStage_In_0; using Out_0 = MemoryRegisterWriteStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// MemoryRegisterWriteStage.sv:32 packed pipeline registers; reset clears only valid.
llmcpp::DArr<llmcpp::BV<133>, rsd_cfg::MEM_ISSUE_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// Pipeline control and per-lane writeback qualification from ph_0.
bool stall{};
bool update[rsd_cfg::MEM_ISSUE_WIDTH]{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// Pipeline/MemoryBackEnd/MemoryRegisterWriteStage.sv: ph_state releases MSHRs
// and forwards registered register-file payloads; ph_0 resolves recovery and
// writes the active list; ph_next implements the synchronous pipeline register.
using Pipe = MemoryRegisterWriteStage_io::prev_nextStage_t;
using ALWriteData = MemoryRegisterWriteStage_io::activeList_memWriteData_t;
using Ctrl = MemoryRegisterWriteStage_io::ctrl_backEnd_t;
using PipeValue = llmcpp::BV<133>;

// RenameLogic/ActiveListIndexTypes.sv:20 SelectiveFlushDetector.
LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                           uint8_t tailPtr, bool flushAll,
                                           uint8_t opPtr) {
  if (!detectRange) return false;
  if (flushAll) return true;
  if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
  return opPtr >= headPtr || opPtr < tailPtr;
}

// MemoryRegisterWriteStage.sv:78 release an MSHR from any completing load lane.
LLMCPP_HELPER bool MakeMSHRCanBeInvalidDirect(const Q& q, int j) {
  for (int i = 0; i < rsd_cfg::LOAD_ISSUE_WIDTH; ++i) {
    const auto& pipeReg = q.pipeReg[i];
    const bool loadRelease =
        ((Pipe::dataOut_valid(pipeReg) && Pipe::hasAllocatedMSHR(pipeReg)) ||
         Pipe::storeForwardMiss(pipeReg)) && Pipe::isLoad(pipeReg);
    if (j == Pipe::mshrID(pipeReg) && Pipe::valid(pipeReg) &&
        (loadRelease || Pipe::zaamoReleaseMSHR(pipeReg))) {
      return true;
    }
  }
  return false;
}

// MemoryRegisterWriteStage.sv:106 construct ActiveListWriteData. The zero
// initial value supplies isBranch = FALSE and nextELP = LP_NOT_EXPECTED;
// EXEC_STATE_NOT_FINISHED is the fixed zero encoding.
LLMCPP_HELPER llmcpp::u128 MakeActiveListWriteData(const PipeValue& pipeReg,
                                                    bool update) {
  llmcpp::u128 alWriteData = 0;
  ALWriteData::set_ptr(alWriteData, Pipe::activeListPtr(pipeReg));
  ALWriteData::set_loadQueuePtr(alWriteData, Pipe::loadQueueRecoveryPtr(pipeReg));
  ALWriteData::set_storeQueuePtr(alWriteData, Pipe::storeQueueRecoveryPtr(pipeReg));
  ALWriteData::set_state(alWriteData,
      update ? Pipe::execState(pipeReg) : 0);
  ALWriteData::set_pc(alWriteData, Pipe::pc(pipeReg));
  ALWriteData::set_dataAddr(alWriteData, Pipe::addrOut(pipeReg));
  ALWriteData::set_isStore(alWriteData, Pipe::isStore(pipeReg));
  ALWriteData::set_elp(alWriteData, Pipe::elp(pipeReg));
  return alWriteData;
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   loadStoreUnit_makeMSHRCanBeInvalidDirect_0 loadStoreUnit_makeMSHRCanBeInvalidDirect_1
    //   registerFile_memDstRegData_0 registerFile_memDstRegData_1 registerFile_memDstRegNum_0
    //   registerFile_memDstRegNum_1
// MemoryRegisterWriteStage.sv:78 MSHR release is independent of pipeline control.
out.loadStoreUnit_makeMSHRCanBeInvalidDirect_0 = MakeMSHRCanBeInvalidDirect(q, 0);
out.loadStoreUnit_makeMSHRCanBeInvalidDirect_1 = MakeMSHRCanBeInvalidDirect(q, 1);

// MemoryRegisterWriteStage.sv:140 registered destination number and data payload.
out.registerFile_memDstRegData_0 = Pipe::dataOut(q.pipeReg[0]);
out.registerFile_memDstRegData_1 = Pipe::dataOut(q.pipeReg[1]);
out.registerFile_memDstRegNum_0 = Pipe::opDst_phyDstRegNum(q.pipeReg[0]);
out.registerFile_memDstRegNum_1 = Pipe::opDst_phyDstRegNum(q.pipeReg[1]);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 6 outputs:
    //   activeList_memWriteData_0 activeList_memWriteData_1 activeList_memWrite_0 activeList_memWrite_1
    //   registerFile_memDstRegWE_0 registerFile_memDstRegWE_1
    //   inputs that become readable at this phase (8):
    //     ctrl_backEnd ctrl_rst mulDivUnit_dummy prev_nextStage_1 recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
// MemoryRegisterWriteStage.sv:69 pipeline control, flush and update qualification.
t.stall = Ctrl::stall(in.ctrl_backEnd);
const bool clear = Ctrl::clear(in.ctrl_backEnd);
for (int i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i) {
  const auto& pipeReg = q.pipeReg[i];
  const bool flush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
      in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
      in.recovery_flushAllInsns, Pipe::activeListPtr(pipeReg));
  t.update[i] = !t.stall && !clear && Pipe::valid(pipeReg) && !flush;
}

// MemoryRegisterWriteStage.sv:106 active-list write data and write enables.
out.activeList_memWriteData_0 = MakeActiveListWriteData(q.pipeReg[0], t.update[0]);
out.activeList_memWriteData_1 = MakeActiveListWriteData(q.pipeReg[1], t.update[1]);
out.activeList_memWrite_0 = t.update[0] && !Pipe::isDiv(q.pipeReg[0]);
out.activeList_memWrite_1 = t.update[1] && !Pipe::isDiv(q.pipeReg[1]);

// MemoryRegisterWriteStage.sv:137 destination register write enables.
out.registerFile_memDstRegWE_0 = t.update[0] && Pipe::opDst_writeReg(q.pipeReg[0]);
out.registerFile_memDstRegWE_1 = t.update[1] && Pipe::opDst_writeReg(q.pipeReg[1]);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// MemoryRegisterWriteStage.sv:44 synchronous reset/stall behavior. Reset leaves
// every payload field untouched, exactly as the valid-only RTL reset does.
if (in.ctrl_rst) {
  for (int i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i) {
    auto pipeReg = q.pipeReg[i];
    Pipe::set_valid(pipeReg, 0);
    d.pipeReg.at(i) = pipeReg;
  }
} else if (!t.stall) {
  d.pipeReg.at(0) = in.prev_nextStage_0;
  d.pipeReg.at(1) = in.prev_nextStage_1;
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
static_assert(std::is_same_v<MemoryRegisterWriteStage::In, MemoryRegisterWriteStage_In> && std::is_same_v<MemoryRegisterWriteStage::Out, MemoryRegisterWriteStage_Out> && MemoryRegisterWriteStage::kFrameV3, "MemoryRegisterWriteStage: the generated frame was changed");
