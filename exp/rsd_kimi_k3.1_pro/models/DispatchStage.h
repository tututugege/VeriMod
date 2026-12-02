// DispatchStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module DispatchStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/DispatchStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/DispatchStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/DispatchStage_io.h"
struct DispatchStage {
  using In = DispatchStage_In; using Out = DispatchStage_Out; using Care = DispatchStage_Care; using Out_S = DispatchStage_Out_S;
  using In_0 = DispatchStage_In_0; using Out_0 = DispatchStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// Pipeline/DispatchStage.sv:35-47 -- one packed pipeline register per dispatch lane.
llmcpp::DArr<llmcpp::BV<DispatchStage_io::prev_nextStage_t::W>, rsd_cfg::DISPATCH_WIDTH> pipeReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// All dispatch payloads are combinational functions of pipeReg; no cross-phase values are needed.
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// Model of Pipeline/DispatchStage.sv. ph_state constructs the scheduler payloads from pipeReg,
// ph_0 applies pipeline control to write and forwards memory dependencies, and ph_next clocks pipeReg.
using Pipe = DispatchStage_io::prev_nextStage_t;
using PipeReg = llmcpp::BV<Pipe::W>;
using OpInfo = llmcpp::u128;
using OpInfoView = rsd::pk::OpInfo;
using IntEntry = llmcpp::BV<DispatchStage_io::scheduler_intWriteData_t::W>;
using ComplexEntry = llmcpp::u128;
using MemEntry = llmcpp::BV<DispatchStage_io::scheduler_memWriteData_t::W>;
using FpEntry = llmcpp::u128;
using SchedulerEntry = uint64_t;
using IntEntryView = DispatchStage_io::scheduler_intWriteData_t;
using ComplexEntryView = DispatchStage_io::scheduler_complexWriteData_t;
using MemEntryView = DispatchStage_io::scheduler_memWriteData_t;
using FpEntryView = DispatchStage_io::scheduler_fpWriteData_t;
using SchedulerEntryView = DispatchStage_io::scheduler_writeSchedulerData_t;

enum IntMicroOpSubType : uint8_t { INT_MOP_TYPE_BR = 2, INT_MOP_TYPE_RIJ = 3 };
enum ComplexMicroOpSubType : uint8_t { COMPLEX_MOP_TYPE_MUL = 0 };
enum OpOperandType : uint8_t { OOT_REG = 0 };

// Pipeline/DispatchStage.sv:91-101 -- source and destination operands shared by every queue.
LLMCPP_HELPER void DispatchOpSrcAndOpDst(const PipeReg& pipeReg, const OpInfo opInfo, uint32_t& opSrc, uint8_t& opDst) {
  opSrc = 0;
  opDst = 0;
  rsd::pk::OpSrc::set_phySrcRegNumA(opSrc, Pipe::phySrcRegNumA(pipeReg));
  rsd::pk::OpSrc::set_phySrcRegNumB(opSrc, Pipe::phySrcRegNumB(pipeReg));
  rsd::pk::OpSrc::set_phySrcRegNumC(opSrc, Pipe::phySrcRegNumC(pipeReg));
  rsd::pk::OpDst::set_writeReg(opDst, OpInfoView::writeReg(opInfo));
  rsd::pk::OpDst::set_phyDstRegNum(opDst, Pipe::phyDstRegNum(pipeReg));
}

// Pipeline/DispatchStage.sv:103-142 -- integer issue-queue entry and its branch/ALU union.
LLMCPP_HELPER void DispatchIntegerQueue(const PipeReg& pipeReg, const OpInfo opInfo, uint32_t opSrc, uint8_t opDst,
                                        IntEntry& intEntry) {
  intEntry = IntEntry{};
  IntEntryView::set_opType(intEntry, OpInfoView::mopSubType_intType(opInfo));
  IntEntryView::set_cond(intEntry, OpInfoView::cond(opInfo));
  IntEntryView::set_opSrc(intEntry, opSrc);
  IntEntryView::set_opDst(intEntry, opDst);
  IntEntryView::set_activeListPtr(intEntry, Pipe::activeListPtr(pipeReg));
  IntEntryView::set_loadQueueRecoveryPtr(intEntry, Pipe::loadQueueRecoveryPtr(pipeReg));
  IntEntryView::set_storeQueueRecoveryPtr(intEntry, Pipe::storeQueueRecoveryPtr(pipeReg));
  IntEntryView::set_pc(intEntry, Pipe::pc(pipeReg));
  IntEntryView::set_elp(intEntry, Pipe::elp(pipeReg));
  IntEntryView::set_nextELP(intEntry, Pipe::nextELP(pipeReg));

  const uint8_t opType = OpInfoView::mopSubType_intType(opInfo);
  if (opType == INT_MOP_TYPE_BR || opType == INT_MOP_TYPE_RIJ) {
    IntEntryView::set_intOpInfo_brSubInfo_brDisp(intEntry, OpInfoView::operand_brOp_brDisp(opInfo));
    IntEntryView::set_intOpInfo_brSubInfo_bPred(intEntry, Pipe::brPred(pipeReg));
    IntEntryView::set_intOpInfo_brSubInfo_operandTypeA(intEntry, OpInfoView::opTypeA(opInfo));
    IntEntryView::set_intOpInfo_brSubInfo_operandTypeB(intEntry, OpInfoView::opTypeB(opInfo));
  } else {
    IntEntryView::set_intOpInfo_intSubInfo_operandTypeA(intEntry, OpInfoView::opTypeA(opInfo));
    IntEntryView::set_intOpInfo_intSubInfo_operandTypeB(intEntry, OpInfoView::opTypeB(opInfo));
    IntEntryView::set_intOpInfo_intSubInfo_shiftIn(intEntry, OpInfoView::operand_intOp_shiftIn(opInfo));
    IntEntryView::set_intOpInfo_intSubInfo_shiftType(intEntry, OpInfoView::operand_intOp_shiftType(opInfo));
    IntEntryView::set_intOpInfo_intSubInfo_aluCode(intEntry, OpInfoView::operand_intOp_aluCode(opInfo));
    IntEntryView::set_intOpInfo_intSubInfo_padding(intEntry, 0);
  }
}

// Pipeline/DispatchStage.sv:145-173 -- complex integer entry and multiply/divide union.
LLMCPP_HELPER void DispatchComplexIntegerQueue(const PipeReg& pipeReg, const OpInfo opInfo, uint32_t opSrc, uint8_t opDst,
                                               ComplexEntry& complexEntry) {
  complexEntry = ComplexEntry{};
  const uint8_t opType = OpInfoView::mopSubType_complexType(opInfo);
  ComplexEntryView::set_opType(complexEntry, opType);
  ComplexEntryView::set_opSrc(complexEntry, opSrc);
  ComplexEntryView::set_opDst(complexEntry, opDst);
  ComplexEntryView::set_activeListPtr(complexEntry, Pipe::activeListPtr(pipeReg));
  ComplexEntryView::set_pc(complexEntry, Pipe::pc(pipeReg));
  ComplexEntryView::set_loadQueueRecoveryPtr(complexEntry, Pipe::loadQueueRecoveryPtr(pipeReg));
  ComplexEntryView::set_storeQueueRecoveryPtr(complexEntry, Pipe::storeQueueRecoveryPtr(pipeReg));
  uint8_t mulSubInfo = 0;
  rsd::pk::MulOpSubInfo::set_mulGetUpper(mulSubInfo, OpInfoView::operand_complexOp_mulGetUpper(opInfo));
  rsd::pk::MulOpSubInfo::set_mulCode(mulSubInfo, OpInfoView::operand_complexOp_mulCode(opInfo));
  const uint8_t divSubInfo = OpInfoView::operand_complexOp_divCode(opInfo);
  uint8_t selectMul = opType == COMPLEX_MOP_TYPE_MUL;
  selectMul = 0 - selectMul;
  const uint8_t complexOpInfo = (mulSubInfo & selectMul) | (divSubInfo & ~selectMul);
  ComplexEntryView::set_complexOpInfo(complexEntry, complexOpInfo);
}

// Pipeline/DispatchStage.sv:176-226 -- memory entry; zero initialization also clears MSHR/AMO state.
LLMCPP_HELPER void DispatchMemoryQueue(const PipeReg& pipeReg, const OpInfo opInfo, uint32_t opSrc, uint8_t opDst,
                                       MemEntry& memEntry) {
  memEntry = MemEntry{};
  uint64_t memOpInfo = 0;
  rsd::pk::MemOpInfo::set_opType(memOpInfo, OpInfoView::mopSubType_memType(opInfo));
  rsd::pk::MemOpInfo::set_cond(memOpInfo, OpInfoView::cond(opInfo));
  rsd::pk::MemOpInfo::set_operandTypeA(memOpInfo, OpInfoView::opTypeA(opInfo));
  rsd::pk::MemOpInfo::set_operandTypeB(memOpInfo, OpInfoView::opTypeB(opInfo));
  rsd::pk::MemOpInfo::set_addrIn(memOpInfo, OpInfoView::operand_memOp_addrIn(opInfo));
  rsd::pk::MemOpInfo::set_isAddAddr(memOpInfo, OpInfoView::operand_memOp_isAddAddr(opInfo));
  rsd::pk::MemOpInfo::set_isRegAddr(memOpInfo, OpInfoView::operand_memOp_isRegAddr(opInfo));
  rsd::pk::MemOpInfo::set_memAccessMode(memOpInfo, OpInfoView::operand_memOp_memAccessMode(opInfo));
  rsd::pk::MemOpInfo::set_isZalrsc(memOpInfo, OpInfoView::operand_memOp_isZalrsc(opInfo));
  rsd::pk::MemOpInfo::set_amoCode(memOpInfo, OpInfoView::operand_memOp_amoCode(opInfo));
  rsd::pk::MemOpInfo::set_csrCtrl(memOpInfo, OpInfoView::operand_memOp_csrCtrl(opInfo));
  rsd::pk::MemOpInfo::set_envCode(memOpInfo, OpInfoView::operand_systemOp_envCode(opInfo));
  rsd::pk::MemOpInfo::set_isFenceI(memOpInfo, OpInfoView::operand_miscMemOp_fenceI(opInfo));
  MemEntryView::set_memOpInfo(memEntry, memOpInfo);
  MemEntryView::set_loadQueuePtr(memEntry, Pipe::loadQueuePtr(pipeReg));
  MemEntryView::set_storeQueuePtr(memEntry, Pipe::storeQueuePtr(pipeReg));
  MemEntryView::set_hasAllocatedMSHR(memEntry, 0);
  MemEntryView::set_mshrID(memEntry, 0);
  MemEntryView::set_hasLoadedAMOCache(memEntry, 0);
  MemEntryView::set_opSrc(memEntry, opSrc);
  MemEntryView::set_opDst(memEntry, opDst);
  MemEntryView::set_activeListPtr(memEntry, Pipe::activeListPtr(pipeReg));
  MemEntryView::set_loadQueueRecoveryPtr(memEntry, Pipe::loadQueueRecoveryPtr(pipeReg));
  MemEntryView::set_storeQueueRecoveryPtr(memEntry, Pipe::storeQueueRecoveryPtr(pipeReg));
  MemEntryView::set_pc(memEntry, Pipe::pc(pipeReg));
  MemEntryView::set_serialized(memEntry, OpInfoView::serialized(opInfo));
  MemEntryView::set_elp(memEntry, Pipe::elp(pipeReg));
}

// Pipeline/DispatchStage.sv:229-252 -- floating-point issue-queue entry.
LLMCPP_HELPER void DispatchFPQueue(const PipeReg& pipeReg, const OpInfo opInfo, uint32_t opSrc, uint8_t opDst,
                                   FpEntry& fpEntry) {
  fpEntry = FpEntry{};
  FpEntryView::set_fpOpInfo_opType(fpEntry, OpInfoView::mopSubType_fpType(opInfo));
  FpEntryView::set_fpOpInfo_fpuCode(fpEntry, OpInfoView::operand_fpOp_fpuCode(opInfo));
  FpEntryView::set_fpOpInfo_rm(fpEntry, OpInfoView::operand_fpOp_rm(opInfo));
  FpEntryView::set_fpOpInfo_operandTypeA(fpEntry, OpInfoView::opTypeA(opInfo));
  FpEntryView::set_fpOpInfo_operandTypeB(fpEntry, OpInfoView::opTypeB(opInfo));
  FpEntryView::set_fpOpInfo_operandTypeC(fpEntry, OpInfoView::opTypeC(opInfo));
  FpEntryView::set_opSrc(fpEntry, opSrc);
  FpEntryView::set_opDst(fpEntry, opDst);
  FpEntryView::set_activeListPtr(fpEntry, Pipe::activeListPtr(pipeReg));
  // The FP queue intentionally uses the current LSQ pointers, not the recovery pointers.
  FpEntryView::set_loadQueueRecoveryPtr(fpEntry, Pipe::loadQueuePtr(pipeReg));
  FpEntryView::set_storeQueueRecoveryPtr(fpEntry, Pipe::storeQueuePtr(pipeReg));
  FpEntryView::set_pc(fpEntry, Pipe::pc(pipeReg));
}

// Pipeline/DispatchStage.sv:255-272 -- scheduler metadata and source register validity.
LLMCPP_HELPER void DispatchSchedulerEntry(const PipeReg& pipeReg, const OpInfo opInfo, uint32_t opSrc, uint8_t opDst,
                                          SchedulerEntry& schedulerEntry) {
  schedulerEntry = 0;
  SchedulerEntryView::set_opType(schedulerEntry, OpInfoView::mopType(opInfo));
  SchedulerEntryView::set_opSubType(schedulerEntry, OpInfoView::mopSubType(opInfo));
  SchedulerEntryView::set_srcRegValidA(schedulerEntry, OpInfoView::opTypeA(opInfo) == OOT_REG);
  SchedulerEntryView::set_srcRegValidB(schedulerEntry, OpInfoView::opTypeB(opInfo) == OOT_REG);
  SchedulerEntryView::set_srcRegValidC(schedulerEntry, OpInfoView::opTypeC(opInfo) == OOT_REG);
  SchedulerEntryView::set_opSrc(schedulerEntry, opSrc);
  SchedulerEntryView::set_opDst(schedulerEntry, opDst);
  SchedulerEntryView::set_srcPtrRegA(schedulerEntry, Pipe::srcIssueQueuePtrRegA(pipeReg));
  SchedulerEntryView::set_srcPtrRegB(schedulerEntry, Pipe::srcIssueQueuePtrRegB(pipeReg));
  SchedulerEntryView::set_srcPtrRegC(schedulerEntry, Pipe::srcIssueQueuePtrRegC(pipeReg));
}

// Pipeline/DispatchStage.sv:275-290 -- all registered-state scheduler outputs for one lane.
LLMCPP_HELPER void DispatchSchedulerOutputs(const PipeReg& pipeReg,
    ComplexEntry& complexOut, FpEntry& fpOut, IntEntry& intOut, MemEntry& memOut,
    uint8_t& writeALPtr, uint8_t& writePtr, SchedulerEntry& schedulerEntryOut, uint8_t& allocated) {
  ComplexEntry complexEntry;
  FpEntry fpEntry;
  IntEntry intEntry;
  MemEntry memEntry;
  SchedulerEntry schedulerEntry;
  const OpInfo opInfo = Pipe::opInfo(pipeReg);
  uint32_t opSrc;
  uint8_t opDst;
  DispatchOpSrcAndOpDst(pipeReg, opInfo, opSrc, opDst);
  DispatchIntegerQueue(pipeReg, opInfo, opSrc, opDst, intEntry);
  intOut = intEntry;
  DispatchComplexIntegerQueue(pipeReg, opInfo, opSrc, opDst, complexEntry);
  complexOut = complexEntry;
  DispatchMemoryQueue(pipeReg, opInfo, opSrc, opDst, memEntry);
  memOut = memEntry;
  DispatchFPQueue(pipeReg, opInfo, opSrc, opDst, fpEntry);
  fpOut = fpEntry;
  DispatchSchedulerEntry(pipeReg, opInfo, opSrc, opDst, schedulerEntry);
  schedulerEntryOut = schedulerEntry;
  writePtr = Pipe::issueQueuePtr(pipeReg);
  writeALPtr = Pipe::activeListPtr(pipeReg);
  allocated = Pipe::valid(pipeReg);
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 16 outputs:
    //   scheduler_allocated_0 scheduler_allocated_1 scheduler_complexWriteData_0 scheduler_complexWriteData_1
    //   scheduler_fpWriteData_0 scheduler_fpWriteData_1 scheduler_intWriteData_0 scheduler_intWriteData_1
    //   scheduler_memWriteData_0 scheduler_memWriteData_1 scheduler_writeAL_Ptr_0 scheduler_writeAL_Ptr_1
    //   scheduler_writePtr_0 scheduler_writePtr_1 scheduler_writeSchedulerData_0 scheduler_writeSchedulerData_1
// Both lanes are empty after reset; handle that common case with one branch and no field unpacking.
uint64_t nonzero = 0;
for (unsigned i = 0; i < rsd_cfg::DISPATCH_WIDTH; ++i)
  for (unsigned w = 0; w < PipeReg::NW; ++w) nonzero |= q.pipeReg[i].w[w];
if (nonzero == 0) {
  out = Out_S{};
  SchedulerEntryView::set_srcRegValidA(out.scheduler_writeSchedulerData_0, true);
  SchedulerEntryView::set_srcRegValidB(out.scheduler_writeSchedulerData_0, true);
  SchedulerEntryView::set_srcRegValidC(out.scheduler_writeSchedulerData_0, true);
  SchedulerEntryView::set_srcRegValidA(out.scheduler_writeSchedulerData_1, true);
  SchedulerEntryView::set_srcRegValidB(out.scheduler_writeSchedulerData_1, true);
  SchedulerEntryView::set_srcRegValidC(out.scheduler_writeSchedulerData_1, true);
  return;
}
DispatchSchedulerOutputs(q.pipeReg[0], out.scheduler_complexWriteData_0, out.scheduler_fpWriteData_0,
    out.scheduler_intWriteData_0, out.scheduler_memWriteData_0, out.scheduler_writeAL_Ptr_0,
    out.scheduler_writePtr_0, out.scheduler_writeSchedulerData_0, out.scheduler_allocated_0);
DispatchSchedulerOutputs(q.pipeReg[1], out.scheduler_complexWriteData_1, out.scheduler_fpWriteData_1,
    out.scheduler_intWriteData_1, out.scheduler_memWriteData_1, out.scheduler_writeAL_Ptr_1,
    out.scheduler_writePtr_1, out.scheduler_writeSchedulerData_1, out.scheduler_allocated_1);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   scheduler_memDependencyPred_0 scheduler_memDependencyPred_1 scheduler_write_0 scheduler_write_1
    //   inputs that become readable at this phase (4):
    //     ctrl_dsStage ctrl_rst prev_memDependencyPred_0 prev_memDependencyPred_1
using Ctrl = DispatchStage_io::ctrl_dsStage_t;
const bool dispatchEnable = !Ctrl::stall(in.ctrl_dsStage) && !Ctrl::clear(in.ctrl_dsStage);
out.scheduler_write_0 = dispatchEnable && Pipe::valid(q.pipeReg[0]);
out.scheduler_write_1 = dispatchEnable && Pipe::valid(q.pipeReg[1]);
out.scheduler_memDependencyPred_0 = in.prev_memDependencyPred_0;
out.scheduler_memDependencyPred_1 = in.prev_memDependencyPred_1;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// Pipeline/DispatchStage.sv:35-47 -- reset has priority; stall holds the complete packed registers.
using Ctrl = DispatchStage_io::ctrl_dsStage_t;
if (in.ctrl_rst) {
  for (unsigned i = 0; i < rsd_cfg::DISPATCH_WIDTH; ++i) d.pipeReg.at(i) = PipeReg{};
} else if (!Ctrl::stall(in.ctrl_dsStage)) {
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
static_assert(std::is_same_v<DispatchStage::In, DispatchStage_In> && std::is_same_v<DispatchStage::Out, DispatchStage_Out> && DispatchStage::kFrameV3, "DispatchStage: the generated frame was changed");
