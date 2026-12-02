// RenameStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module RenameStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/RenameStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/RenameStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/RenameStage_io.h"
struct RenameStage {
  using In = RenameStage_In; using Out = RenameStage_Out; using Care = RenameStage_Care; using Out_S = RenameStage_Out_S;
  using In_0 = RenameStage_In_0; using Out_0 = RenameStage_Out_0;
  using In_1 = RenameStage_In_1; using Out_1 = RenameStage_Out_1;
  using In_2 = RenameStage_In_2; using Out_2 = RenameStage_Out_2;
  using In_3 = RenameStage_In_3; using Out_3 = RenameStage_Out_3;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
struct LaneInfo {
  uint8_t logSrcRegA{};
  uint8_t logSrcRegB{};
  uint8_t logSrcRegC{};
  uint8_t logDstReg{};
  uint8_t readRegA{};
  uint8_t readRegB{};
  uint8_t readRegC{};
  uint8_t writeReg{};
  uint8_t isLoad{};
  uint8_t isStore{};
  uint8_t isZaamo{};
  uint8_t isBranch{};
};
// RenameStage.sv:112-115 -- registered decode bundle and recovery bundle.
llmcpp::DArr<llmcpp::BV<RenameStage_io::prev_nextStage_t::W>, rsd_cfg::RENAME_WIDTH> pipeReg{};
uint8_t regFlush{};
uint32_t regRecoveredPC{};
// RenameStageSerializer's two-bit Phase register.
uint8_t regPhase{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
using LaneMask = rsd_cfg::uint_for_t<rsd_cfg::RENAME_WIDTH>;
LaneMask valid{};
LaneMask update{};
LaneMask writeReg{};
LaneMask isLoad{};
LaneMask isStore{};
LaneMask isZaamo{};
LaneMask isBranch{};
uint8_t serialize{};
uint8_t nextPhase{};
uint8_t stall{};
uint8_t clear{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// Pipeline/RenameStage.sv and its RenameStageSerializer child.  ph_state decodes
// the registered micro-ops; ph_0 serializes/allocates lane 0; ph_1 applies stall
// and clear; ph_2/ph_3 form dispatch lanes; ph_next clocks both source registers.

// Fixed package encodings from Decoder/MicroOp.sv:51-130.
enum Encoding : uint8_t {
  PHASE_NORMAL = 0, PHASE_WAIT_OWN = 2,
  MOP_TYPE_INT = 0, MOP_TYPE_MEM = 2,
  INT_MOP_TYPE_BR = 2, INT_MOP_TYPE_RIJ = 3,
  MEM_MOP_TYPE_LOAD = 0, MEM_MOP_TYPE_STORE = 1,
  MEM_MOP_TYPE_FENCE = 5, MEM_MOP_TYPE_ZAAMO = 7,
  OOT_REG = 0
};



// Pipeline/RenameStage.sv:216-255 -- classify a saved op and decode rename controls.
template <class Pipe>
LLMCPP_HELPER Q::LaneInfo DecodeLane(const Pipe& pipeReg) {
  using P = RenameStage_io::prev_nextStage_t;
  Q::LaneInfo info{};
  const uint8_t mopType = P::opInfo_mopType(pipeReg);
  const uint8_t mopSubType = P::opInfo_mopSubType(pipeReg);
  const bool isMem = mopType == MOP_TYPE_MEM;
  info.isLoad = isMem && mopSubType == MEM_MOP_TYPE_LOAD;
  info.isStore = isMem && mopSubType == MEM_MOP_TYPE_STORE;
  info.isZaamo = isMem && mopSubType == MEM_MOP_TYPE_ZAAMO;
  info.isBranch = mopType == MOP_TYPE_INT &&
      (mopSubType == INT_MOP_TYPE_BR || mopSubType == INT_MOP_TYPE_RIJ);

  info.logSrcRegA = info.isBranch ? P::opInfo_operand_brOp_srcRegNumA(pipeReg)
                                  : P::opInfo_operand_intOp_srcRegNumA(pipeReg);
  info.logSrcRegB = info.isBranch ? P::opInfo_operand_brOp_srcRegNumB(pipeReg)
                                  : P::opInfo_operand_intOp_srcRegNumB(pipeReg);
  info.logSrcRegC = P::opInfo_operand_fpOp_srcRegNumC(pipeReg);
  info.logDstReg = info.isBranch ? P::opInfo_operand_brOp_dstRegNum(pipeReg)
                                 : P::opInfo_operand_intOp_dstRegNum(pipeReg);
  info.readRegA = P::opInfo_opTypeA(pipeReg) == OOT_REG;
  info.readRegB = P::opInfo_opTypeB(pipeReg) == OOT_REG;
  info.readRegC = P::opInfo_opTypeC(pipeReg) == OOT_REG;
  info.writeReg = P::opInfo_writeReg(pipeReg);
  return info;
}

// Pipeline/RenameStage.sv:64-95 -- serializer output and next phase.
LLMCPP_HELPER void RunSerializer(const In_0& in, const Q& q, Tmp& t) {
  using P = RenameStage_io::prev_nextStage_t;
  const auto& pipeReg = q.pipeReg[0];
  const bool activeListEmpty = in.activeList_validEntryNum == 0;
  const bool storeQueueEmpty = in.loadStoreUnit_storeQueueEmpty;
  const bool isMem = P::opInfo_mopType(pipeReg) == MOP_TYPE_MEM;
  const uint8_t memType = P::opInfo_mopSubType_memType(pipeReg);
  const bool waitForStoreQueue = isMem &&
      (memType == MEM_MOP_TYPE_FENCE ||
       (memType == MEM_MOP_TYPE_LOAD && !P::opInfo_operand_memOp_isZalrsc(pipeReg)));

  t.serialize = 0;
  t.nextPhase = PHASE_NORMAL;
  if (q.regPhase == PHASE_NORMAL) {
    if (P::opInfo_serialized(pipeReg) && (t.valid & 1)) {
      if (!activeListEmpty || (waitForStoreQueue && !storeQueueEmpty)) {
        t.serialize = 1;
      } else {
        t.nextPhase = PHASE_WAIT_OWN;
      }
    }
  } else if (!activeListEmpty || !storeQueueEmpty) {
    t.serialize = 1;
    t.nextPhase = PHASE_WAIT_OWN;
  }
  // The source's earlier clear assignment cannot affect this final nextPhase:
  // every following path either retains NORMAL or explicitly selects a phase.
}

// Pipeline/RenameStage.sv:291-318 -- create one active-list allocation record.
template <class Pipe>
LLMCPP_HELPER void MakeActiveListEntry(const Pipe& pipeReg, const Tmp& t, unsigned lane,
    uint8_t phyDstRegNum, uint8_t phyPrevDstRegNum,
    uint8_t prevDependIssueQueuePtr, uint64_t& alEntry) {
  using P = RenameStage_io::prev_nextStage_t;
  using A = RenameStage_io::activeList_pushedTailData_t;
  alEntry = 0;
  A::set_pc(alEntry, P::pc(pipeReg));
  A::set_phyPrevDstRegNum(alEntry, phyPrevDstRegNum);
  A::set_phyDstRegNum(alEntry, phyDstRegNum);
  // This field deliberately uses intOp even for a branch, as in the RTL.
  A::set_logDstRegNum(alEntry, P::opInfo_operand_intOp_dstRegNum(pipeReg));
  A::set_writeReg(alEntry, (t.writeReg >> lane) & 1);
  A::set_isLoad(alEntry, (t.isLoad >> lane) & 1);
  A::set_isStore(alEntry, (t.isStore >> lane) & 1);
  A::set_isZaamo(alEntry, (t.isZaamo >> lane) & 1);
  A::set_isBranch(alEntry, (t.isBranch >> lane) & 1);
  A::set_isEnv(alEntry, P::opInfo_operand_systemOp_isEnv(pipeReg));
  A::set_undefined(alEntry, P::opInfo_undefined(pipeReg) || P::opInfo_unsupported(pipeReg));
  A::set_last(alEntry, P::opInfo_last(pipeReg));
  A::set_prevDependIssueQueuePtr(alEntry, prevDependIssueQueuePtr);
}

// Pipeline/RenameStage.sv:259-385 -- form the dispatch record from the saved
// payload, renamed operands, and this cycle's allocated resource pointers.
template <class Pipe, class Next>
LLMCPP_HELPER void MakeDispatchStage(const Pipe& pipeReg, uint8_t valid,
    uint8_t phySrcRegNumA, uint8_t phySrcRegNumB, uint8_t phySrcRegNumC,
    uint8_t phyDstRegNum, uint8_t phyPrevDstRegNum,
    uint8_t srcIssueQueuePtrRegA, uint8_t srcIssueQueuePtrRegB,
    uint8_t srcIssueQueuePtrRegC, uint8_t issueQueuePtr, uint8_t activeListPtr,
    uint8_t loadQueuePtr, uint8_t storeQueuePtr, Next& nextStage) {
  using P = RenameStage_io::prev_nextStage_t;
  using N = RenameStage_io::port_nextStage_t;
  // nextELP through opInfo are one common packed payload, ending immediately
  // below valid in both source structures.  Move that payload as stored words.
  constexpr int payloadShift = N::W - P::W;
  constexpr int wordShift = payloadShift / 64;
  constexpr int bitShift = payloadShift % 64;
  nextStage = Next{};
  for (int i = 0; i < Pipe::NW; ++i) {
    nextStage.w[i + wordShift] |= pipeReg.w[i] << bitShift;
    if constexpr (bitShift != 0) {
      if (i + wordShift + 1 < Next::NW)
        nextStage.w[i + wordShift + 1] |= pipeReg.w[i] >> (64 - bitShift);
    }
  }
  N::set_valid(nextStage, valid);
  N::set_phySrcRegNumA(nextStage, phySrcRegNumA);
  N::set_phySrcRegNumB(nextStage, phySrcRegNumB);
  N::set_phySrcRegNumC(nextStage, phySrcRegNumC);
  N::set_phyDstRegNum(nextStage, phyDstRegNum);
  N::set_phyPrevDstRegNum(nextStage, phyPrevDstRegNum);
  N::set_srcIssueQueuePtrRegA(nextStage, srcIssueQueuePtrRegA);
  N::set_srcIssueQueuePtrRegB(nextStage, srcIssueQueuePtrRegB);
  N::set_srcIssueQueuePtrRegC(nextStage, srcIssueQueuePtrRegC);
  N::set_issueQueuePtr(nextStage, issueQueuePtr);
  N::set_activeListPtr(nextStage, activeListPtr);
  N::set_loadQueuePtr(nextStage, loadQueuePtr);
  N::set_storeQueuePtr(nextStage, storeQueuePtr);
  N::set_loadQueueRecoveryPtr(nextStage, loadQueuePtr);
  N::set_storeQueueRecoveryPtr(nextStage, storeQueuePtr);
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 22 outputs:
    //   ctrl_rnStageEmpty ctrl_rnStageFlushUpper port_pc_0 port_pc_1 recovery_recoverFromRename
    //   recovery_recoveredPC_FromRename renameLogic_logDstReg_0 renameLogic_logDstReg_1 renameLogic_logSrcRegA_0
    //   renameLogic_logSrcRegA_1 renameLogic_logSrcRegB_0 renameLogic_logSrcRegB_1 renameLogic_logSrcRegC_0
    //   renameLogic_logSrcRegC_1 renameLogic_readRegA_0 renameLogic_readRegA_1 renameLogic_readRegB_0
    //   renameLogic_readRegB_1 renameLogic_readRegC_0 renameLogic_readRegC_1 renameLogic_writeReg_0
    //   renameLogic_writeReg_1
using P = RenameStage_io::prev_nextStage_t;
out.ctrl_rnStageFlushUpper = q.regFlush;
out.recovery_recoverFromRename = q.regFlush;
out.recovery_recoveredPC_FromRename = q.regRecoveredPC;

{
  const auto& pipeReg = q.pipeReg[0];
  const Q::LaneInfo info = DecodeLane(pipeReg);
  t.valid = P::valid(pipeReg);
  t.writeReg = info.writeReg;
  t.isLoad = info.isLoad;
  t.isStore = info.isStore;
  t.isZaamo = info.isZaamo;
  t.isBranch = info.isBranch;
  out.port_pc_0 = P::pc(pipeReg);
  out.renameLogic_logSrcRegA_0 = info.logSrcRegA;
  out.renameLogic_logSrcRegB_0 = info.logSrcRegB;
  out.renameLogic_logSrcRegC_0 = info.logSrcRegC;
  out.renameLogic_logDstReg_0 = info.logDstReg;
  out.renameLogic_readRegA_0 = info.readRegA;
  out.renameLogic_readRegB_0 = info.readRegB;
  out.renameLogic_readRegC_0 = info.readRegC;
  out.renameLogic_writeReg_0 = info.writeReg;
}
{
  const auto& pipeReg = q.pipeReg[1];
  const Q::LaneInfo info = DecodeLane(pipeReg);
  t.valid |= P::valid(pipeReg) << 1;
  t.writeReg |= info.writeReg << 1;
  t.isLoad |= info.isLoad << 1;
  t.isStore |= info.isStore << 1;
  t.isZaamo |= info.isZaamo << 1;
  t.isBranch |= info.isBranch << 1;
  out.port_pc_1 = P::pc(pipeReg);
  out.renameLogic_logSrcRegA_1 = info.logSrcRegA;
  out.renameLogic_logSrcRegB_1 = info.logSrcRegB;
  out.renameLogic_logSrcRegC_1 = info.logSrcRegC;
  out.renameLogic_logDstReg_1 = info.logDstReg;
  out.renameLogic_readRegA_1 = info.readRegA;
  out.renameLogic_readRegB_1 = info.readRegB;
  out.renameLogic_readRegC_1 = info.readRegC;
  out.renameLogic_writeReg_1 = info.writeReg;
}

// The source uses DECODE_WIDTH (rather than the allocation mask) for empty.
out.ctrl_rnStageEmpty = 1;
for (int i = 0; i < rsd_cfg::DECODE_WIDTH; ++i) {
  if (P::valid(q.pipeReg[i]))
    out.ctrl_rnStageEmpty = 0;
}
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   activeList_pushedTailData_0 ctrl_rnStageSendBubbleLower
    //   inputs that become readable at this phase (20):
    //     activeList_allocatable activeList_pushedTailPtr_0 activeList_validEntryNum loadStoreUnit_allocatable
    //     loadStoreUnit_allocatedLoadQueuePtr_0 loadStoreUnit_allocatedStoreQueuePtr_0 loadStoreUnit_storeQueueEmpty
    //     port_rst prev_nextRecoveredPC renameLogic_allocatable renameLogic_phyDstReg_0 renameLogic_phyPrevDstReg_0
    //     renameLogic_phySrcRegA_0 renameLogic_phySrcRegB_0 renameLogic_phySrcRegC_0
    //     renameLogic_prevDependIssueQueuePtr_0 renameLogic_srcIssueQueuePtrRegA_0
    //     renameLogic_srcIssueQueuePtrRegB_0 renameLogic_srcIssueQueuePtrRegC_0 scheduler_allocatable
RunSerializer(in, q, t);
MakeActiveListEntry(q.pipeReg[0], t, 0,
    in.renameLogic_phyDstReg_0, in.renameLogic_phyPrevDstReg_0,
    in.renameLogic_prevDependIssueQueuePtr_0, out.activeList_pushedTailData_0);

// Pipeline/RenameStage.sv:178-190 -- resource pressure must not look at stall.
const bool resourcesUnavailable = !in.renameLogic_allocatable ||
    !in.scheduler_allocatable || !in.activeList_allocatable ||
    !in.loadStoreUnit_allocatable;
out.ctrl_rnStageSendBubbleLower = (t.valid && resourcesUnavailable) || t.serialize;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 10 outputs:
    //   activeList_pushTail_0 activeList_pushTail_1 loadStoreUnit_allocateLoadQueue_0
    //   loadStoreUnit_allocateLoadQueue_1 loadStoreUnit_allocateStoreQueue_0 loadStoreUnit_allocateStoreQueue_1
    //   renameLogic_updateRMT renameLogic_watWriteRegFromPipeReg scheduler_allocate_0 scheduler_allocate_1
    //   inputs that become readable at this phase (4):
    //     ctrl_rnStage prev_nextFlush prev_nextStage_0 prev_nextStage_1
using C = RenameStage_io::ctrl_rnStage_t;
t.stall = C::stall(in.ctrl_rnStage);
t.clear = C::clear(in.ctrl_rnStage);
t.update = (t.stall || t.clear) ? 0 : t.valid;

out.renameLogic_updateRMT = t.update;
out.activeList_pushTail_0 = t.update & 1;
out.activeList_pushTail_1 = (t.update >> 1) & 1;
out.scheduler_allocate_0 = t.update & 1;
out.scheduler_allocate_1 = (t.update >> 1) & 1;
const Tmp::LaneMask allocateLoad = t.update & (t.isLoad | t.isZaamo);
const Tmp::LaneMask allocateStore = t.update & (t.isStore | t.isZaamo);
out.loadStoreUnit_allocateLoadQueue_0 = allocateLoad & 1;
out.loadStoreUnit_allocateLoadQueue_1 = (allocateLoad >> 1) & 1;
out.loadStoreUnit_allocateStoreQueue_0 = allocateStore & 1;
out.loadStoreUnit_allocateStoreQueue_1 = (allocateStore >> 1) & 1;
out.renameLogic_watWriteRegFromPipeReg = t.update & t.writeReg;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 3 outputs:
    //   port_nextStage_0 renameLogic_watWriteIssueQueuePtrFromPipeReg_0
    //   renameLogic_watWriteIssueQueuePtrFromPipeReg_1
    //   inputs that become readable at this phase (10):
    //     activeList_pushedTailPtr_1 loadStoreUnit_allocatedLoadQueuePtr_1 loadStoreUnit_allocatedStoreQueuePtr_1
    //     renameLogic_phyDstReg_1 renameLogic_phyPrevDstReg_1 renameLogic_phySrcRegA_1 renameLogic_phySrcRegB_1
    //     renameLogic_phySrcRegC_1 scheduler_allocatedPtr_0 scheduler_allocatedPtr_1
MakeDispatchStage(q.pipeReg[0], !in.port_rst && (t.update & 1),
    in.renameLogic_phySrcRegA_0, in.renameLogic_phySrcRegB_0,
    in.renameLogic_phySrcRegC_0, in.renameLogic_phyDstReg_0,
    in.renameLogic_phyPrevDstReg_0, in.renameLogic_srcIssueQueuePtrRegA_0,
    in.renameLogic_srcIssueQueuePtrRegB_0, in.renameLogic_srcIssueQueuePtrRegC_0,
    in.scheduler_allocatedPtr_0, in.activeList_pushedTailPtr_0,
    in.loadStoreUnit_allocatedLoadQueuePtr_0,
    in.loadStoreUnit_allocatedStoreQueuePtr_0, out.port_nextStage_0);
out.renameLogic_watWriteIssueQueuePtrFromPipeReg_0 = in.scheduler_allocatedPtr_0;
out.renameLogic_watWriteIssueQueuePtrFromPipeReg_1 = in.scheduler_allocatedPtr_1;
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_3(const In_3& in, const Q& q, Tmp& t, Out_3& out) {
    // >>> YOUR PHASE 3 OUTPUTS: write exactly these 2 outputs:
    //   activeList_pushedTailData_1 port_nextStage_1
    //   inputs that become readable at this phase (4):
    //     renameLogic_prevDependIssueQueuePtr_1 renameLogic_srcIssueQueuePtrRegA_1
    //     renameLogic_srcIssueQueuePtrRegB_1 renameLogic_srcIssueQueuePtrRegC_1
MakeActiveListEntry(q.pipeReg[1], t, 1,
    in.renameLogic_phyDstReg_1, in.renameLogic_phyPrevDstReg_1,
    in.renameLogic_prevDependIssueQueuePtr_1, out.activeList_pushedTailData_1);
MakeDispatchStage(q.pipeReg[1], !in.port_rst && ((t.update >> 1) & 1),
    in.renameLogic_phySrcRegA_1, in.renameLogic_phySrcRegB_1,
    in.renameLogic_phySrcRegC_1, in.renameLogic_phyDstReg_1,
    in.renameLogic_phyPrevDstReg_1, in.renameLogic_srcIssueQueuePtrRegA_1,
    in.renameLogic_srcIssueQueuePtrRegB_1, in.renameLogic_srcIssueQueuePtrRegC_1,
    in.scheduler_allocatedPtr_1, in.activeList_pushedTailPtr_1,
    in.loadStoreUnit_allocatedLoadQueuePtr_1,
    in.loadStoreUnit_allocatedStoreQueuePtr_1, out.port_nextStage_1);
    // <<< END OF YOUR PHASE 3 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
using P = RenameStage_io::prev_nextStage_t;
if (in.port_rst) {
  // Reset invalidates the pipeline but deliberately leaves its payload untouched.
  for (int i = 0; i < rsd_cfg::RENAME_WIDTH; ++i) {
    if (P::valid(q.pipeReg[i]))
      P::set_valid(d.pipeReg.at(i), 0);
  }
  d.regFlush = 0;
  d.regRecoveredPC = 0;
  d.regPhase = PHASE_NORMAL;
} else if (!t.stall) {
  d.pipeReg.at(0) = in.prev_nextStage_0;
  d.pipeReg.at(1) = in.prev_nextStage_1;
  d.regFlush = in.prev_nextFlush;
  d.regRecoveredPC = in.prev_nextRecoveredPC;
  d.regPhase = t.nextPhase;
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
    ph_3(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<RenameStage::In, RenameStage_In> && std::is_same_v<RenameStage::Out, RenameStage_Out> && RenameStage::kFrameV3, "RenameStage: the generated frame was changed");
