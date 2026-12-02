// MemoryTagAccessStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module MemoryTagAccessStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/MemoryTagAccessStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/MemoryTagAccessStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/MemoryTagAccessStage_io.h"
struct MemoryTagAccessStage {
  using In = MemoryTagAccessStage_In; using Out = MemoryTagAccessStage_Out; using Care = MemoryTagAccessStage_Care; using Out_S = MemoryTagAccessStage_Out_S;
  using In_0 = MemoryTagAccessStage_In_0; using Out_0 = MemoryTagAccessStage_Out_0;
  using In_1 = MemoryTagAccessStage_In_1; using Out_1 = MemoryTagAccessStage_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// Pipeline/MemoryBackEnd/MemoryTagAccessStage.sv:52 pipeReg and LR/SC reservation.
llmcpp::DArr<llmcpp::BV<225>, rsd_cfg::MEM_ISSUE_WIDTH> pipeReg{};
bool prevIsReserved{};
uint32_t prevReservedAddr{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
// Combinational values shared by the dependency-split phases.
bool stall{}, clear{};
bool ldFlush{}, stFlush{}, ldUpdate{}, stUpdate{};
bool isLoad{}, isStore{}, isCSR{}, isENV{}, isDiv{}, isMul{};
bool isFenceI{}, isZaamo{}, isSerialized{}, amoCacheHit{}, isLoadIO{};
bool loadMisaligned{}, storeMisaligned{}, replaceStoreByLoad{}, isScFail{};
bool ldMSHR_Allocated{}, storeForwardMiss{}, loadAccessSuccess{};
bool ldRegValid{}, ldRegValidForLoadStoreUnit{};
bool updateIsReservedByLR{}, updateIsReservedBySC{};
uint32_t lastReservedAddr{};
llmcpp::BV<132> ldRecordData{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// MemoryTagAccessStage.sv: ph_state exposes registered load/store payloads;
// ph_0 performs pipeline control, flush detection, execution requests and AMO
// store selection; ph_1 completes MSHR/forwarding replay logic and nextStage.
using Pipe = MemoryTagAccessStage_io::prev_nextStage_t;
using Next = MemoryTagAccessStage_io::port_nextStage_t;
using Iq = rsd::pk::MemIssueQueueEntry;
using PipeRecord = llmcpp::BV<132>;

// Fixed package encodings (SchedulerTypes.sv, MicroOp.sv, MemoryMapTypes.sv).
enum Encoding : uint8_t {
  MEM_MOP_TYPE_LOAD = 0, MEM_MOP_TYPE_STORE = 1,
  MEM_MOP_TYPE_MUL = 2, MEM_MOP_TYPE_DIV = 3, MEM_MOP_TYPE_CSR = 4,
  MEM_MOP_TYPE_FENCE = 5, MEM_MOP_TYPE_ENV = 6, MEM_MOP_TYPE_ZAAMO = 7,
  MMT_MEMORY = 0, MMT_IO = 1, MMT_ILLEGAL = 2,
  MEM_ACCESS_SIZE_BYTE = 0, MEM_ACCESS_SIZE_HALF_WORD = 1,
  MEM_ACCESS_SIZE_WORD = 2, MEM_ACCESS_SIZE_VEC = 3,
  EXEC_STATE_NOT_FINISHED = 0, EXEC_STATE_SUCCESS = 1,
  EXEC_STATE_REFETCH_THIS = 2, EXEC_STATE_REFETCH_NEXT = 3,
  EXEC_STATE_TRAP_ECALL = 4, EXEC_STATE_TRAP_EBREAK = 5,
  EXEC_STATE_TRAP_SRET = 6, EXEC_STATE_TRAP_MRET = 7,
  EXEC_STATE_FAULT_LOAD_MISALIGNED = 8, EXEC_STATE_FAULT_LOAD_VIOLATION = 9,
  EXEC_STATE_FAULT_STORE_MISALIGNED = 10, EXEC_STATE_FAULT_STORE_VIOLATION = 11,
  EXEC_STATE_FAULT_INSN_ILLEGAL = 12, EXEC_STATE_FAULT_INSN_VIOLATION = 13,
  EXEC_STATE_STORE_LOAD_FORWARDING_MISS = 15,
  EXEC_STATE_REFETCH_THIS_SERIALIZED = 16, EXEC_STATE_FAULT_LPAD = 17,
  ENV_CALL = 0, ENV_BREAK = 1, ENV_SRET = 2, ENV_MRET = 3,
  ENV_INSN_ILLEGAL = 4, ENV_INSN_VIOLATION = 5, ENV_LPAD_FAIL = 7,
  LP_NOT_EXPECTED = 0
};

// RenameLogic/ActiveListIndexTypes.sv:20 SelectiveFlushDetector.
LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                           uint8_t tailPtr, bool flushAll,
                                           uint8_t opPtr) {
  if (!detectRange) return false;
  if (flushAll) return true;
  if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
  return opPtr >= headPtr || opPtr < tailPtr;
}

// Decoder/OpFormat.sv:295 IsMisalignedAddress.
LLMCPP_HELPER bool IsMisalignedAddress(uint32_t addr, uint8_t size) {
  if (size == MEM_ACCESS_SIZE_HALF_WORD) return (addr & 1u) != 0;
  if (size == MEM_ACCESS_SIZE_WORD) return (addr & 3u) != 0;
  return false;
}

// MemoryTagAccessStage.sv:234 fields common to load and store replay records.
LLMCPP_HELPER PipeRecord RecordCommon(const PipeRecord& iq) {
  PipeRecord record{};
  Iq::set_memOpInfo(record, Iq::memOpInfo(iq));
  Iq::set_loadQueuePtr(record, Iq::loadQueuePtr(iq));
  Iq::set_storeQueuePtr(record, Iq::storeQueuePtr(iq));
  Iq::set_activeListPtr(record, Iq::activeListPtr(iq));
  Iq::set_loadQueueRecoveryPtr(record, Iq::loadQueueRecoveryPtr(iq));
  Iq::set_storeQueueRecoveryPtr(record, Iq::storeQueueRecoveryPtr(iq));
  Iq::set_opSrc(record, Iq::opSrc(iq));
  Iq::set_opDst(record, Iq::opDst(iq));
  Iq::set_pc(record, Iq::pc(iq));
  return record;
}

// MemoryTagAccessStage.sv:548 stRecordData; serialized/elp are not driven.
LLMCPP_HELPER PipeRecord MakeStoreRecordData(const PipeRecord& iq) {
  return RecordCommon(iq);
}

// MemoryTagAccessStage.sv:213 ldRecordData and its MSHR ownership selection.
LLMCPP_HELPER PipeRecord MakeLoadRecordData(const In_1& in, const Tmp& t,
                                             const PipeRecord& iq) {
  PipeRecord record = RecordCommon(iq);
  Iq::set_serialized(record, Iq::serialized(iq));
  const bool owned = Iq::hasAllocatedMSHR(iq);
  if (owned) {
    Iq::set_hasAllocatedMSHR(record, !t.storeForwardMiss);
    Iq::set_mshrID(record, Iq::mshrID(iq));
  } else if (in.loadStoreUnit_loadHasAllocatedMSHR) {
    Iq::set_hasAllocatedMSHR(record, 1);
    Iq::set_mshrID(record, in.loadStoreUnit_loadMSHRID);
  } else if (in.loadStoreUnit_mshrAddrHit) {
    Iq::set_hasAllocatedMSHR(record, 0);
    Iq::set_mshrID(record, in.loadStoreUnit_mshrAddrHitMSHRID);
  } else {
    Iq::set_hasAllocatedMSHR(record, 0);
    Iq::set_mshrID(record, Iq::mshrID(iq));
  }
  return record;
}

// MemoryTagAccessStage.sv:277 ldRegValid before the AMO replay adjustment.
LLMCPP_HELPER bool LoadRegValidBeforeAMO(const In_1& in, const Q& q, const Tmp& t,
                                          bool recordHasAllocatedMSHR) {
  const auto& pipeReg = q.pipeReg[0];
  const bool regValid = Pipe::regValid(pipeReg);
  if (t.isLoad || t.isZaamo) {
    if (Pipe::memMapType(pipeReg) != MMT_MEMORY || (t.isZaamo && t.amoCacheHit))
      return regValid;
    if (in.loadStoreUnit_storeLoadForwarded) return regValid;
    if (Pipe::memQueueData_hasAllocatedMSHR(pipeReg) ||
        in.loadStoreUnit_loadHasAllocatedMSHR)
      return in.loadStoreUnit_mshrReadHit ? regValid : false;
    if (in.loadStoreUnit_mshrReadHit) return regValid;
    return in.loadStoreUnit_dcReadHit ? regValid : false;
  }
  if (recordHasAllocatedMSHR) return in.loadStoreUnit_mshrReadHit ? regValid : false;
  return regValid;
}

// MemoryTagAccessStage.sv:396 environment instruction execution states.
LLMCPP_HELPER uint8_t EnvExecState(uint8_t envCode) {
  switch (envCode) {
    case ENV_BREAK: return EXEC_STATE_TRAP_EBREAK;
    case ENV_CALL: return EXEC_STATE_TRAP_ECALL;
    case ENV_SRET: return EXEC_STATE_TRAP_SRET;
    case ENV_MRET: return EXEC_STATE_TRAP_MRET;
    case ENV_INSN_ILLEGAL: return EXEC_STATE_FAULT_INSN_ILLEGAL;
    case ENV_INSN_VIOLATION: return EXEC_STATE_FAULT_INSN_VIOLATION;
    case ENV_LPAD_FAIL: return EXEC_STATE_FAULT_LPAD;
    default: return EXEC_STATE_TRAP_EBREAK;
  }
}

// MemoryTagAccessStage.sv:350 load/AMO execState selection before faults.
LLMCPP_HELPER uint8_t LoadExecState(const In_1& in, const Q& q, const Tmp& t,
                                    bool recordHasAllocatedMSHR) {
  const auto& pipeReg = q.pipeReg[0];
  if (!t.ldUpdate || !t.ldRegValidForLoadStoreUnit)
    return EXEC_STATE_NOT_FINISHED;
  if (t.isLoad || (t.isZaamo && !t.amoCacheHit)) {
    if (t.isLoadIO && !t.isSerialized) return EXEC_STATE_REFETCH_THIS_SERIALIZED;
    if (Pipe::memMapType(pipeReg) != MMT_MEMORY) return EXEC_STATE_SUCCESS;
    if (in.loadStoreUnit_storeLoadForwarded)
      return in.loadStoreUnit_forwardMiss ? EXEC_STATE_STORE_LOAD_FORWARDING_MISS
                                          : EXEC_STATE_SUCCESS;
    if (recordHasAllocatedMSHR)
      return in.loadStoreUnit_mshrReadHit ? EXEC_STATE_SUCCESS : EXEC_STATE_REFETCH_THIS;
    if (in.loadStoreUnit_mshrReadHit) return EXEC_STATE_SUCCESS;
    return in.loadStoreUnit_dcReadHit ? EXEC_STATE_SUCCESS : EXEC_STATE_REFETCH_THIS;
  }
  if (t.isZaamo && t.amoCacheHit) return EXEC_STATE_SUCCESS;
  if (recordHasAllocatedMSHR)
    return in.loadStoreUnit_mshrReadHit ? EXEC_STATE_SUCCESS : EXEC_STATE_REFETCH_THIS;
  if (t.isENV)
    return EnvExecState(Pipe::memQueueData_memOpInfo_envCode(pipeReg));
  if (t.isFenceI) return EXEC_STATE_REFETCH_NEXT;
  // This configuration has a separate complex multiply/divide pipeline.
  return EXEC_STATE_SUCCESS;
}

// MemoryTagAccessStage.sv:321 ldNextStage packed register.
LLMCPP_HELPER llmcpp::BV<165> MakeLoadNextStage(const Q& q, const Tmp& t,
                                                 uint8_t execState,
                                                 bool writeAMOCache) {
  const auto& pipeReg = q.pipeReg[0];
  llmcpp::BV<165> nextStage{};
  Next::set_valid(nextStage, !(t.stall || t.clear || t.ldFlush) && Pipe::valid(pipeReg));
  Next::set_isStore(nextStage, 0);
  Next::set_isLoad(nextStage, t.isLoad);
  Next::set_isZalrsc(nextStage, Pipe::memQueueData_memOpInfo_isZalrsc(pipeReg));
  Next::set_isZaamo(nextStage, t.isZaamo);
  Next::set_isCSR(nextStage, t.isCSR);
  Next::set_isDiv(nextStage, t.isDiv);
  Next::set_isMul(nextStage, t.isMul);
  Next::set_opDst(nextStage, Pipe::memQueueData_opDst(pipeReg));
  Next::set_activeListPtr(nextStage, Pipe::memQueueData_activeListPtr(pipeReg));
  Next::set_loadQueueRecoveryPtr(nextStage, Pipe::memQueueData_loadQueueRecoveryPtr(pipeReg));
  Next::set_storeQueueRecoveryPtr(nextStage, Pipe::memQueueData_storeQueueRecoveryPtr(pipeReg));
  Next::set_pc(nextStage, Pipe::memQueueData_pc(pipeReg));
  Next::set_regValid(nextStage, t.ldRegValid);
  Next::set_execState(nextStage, execState);
  Next::set_addrOut(nextStage, Pipe::addrOut(pipeReg));
  Next::set_memMapType(nextStage, Pipe::memMapType(pipeReg));
  Next::set_phyAddrOut(nextStage, Pipe::phyAddrOut(pipeReg));
  Next::set_isScFail(nextStage, 0);
  Next::set_amoCacheHit(nextStage, t.amoCacheHit);
  Next::set_writeAMOCache(nextStage, writeAMOCache);
  Next::set_csrDataOut(nextStage, Pipe::dataIn(pipeReg));
  Next::set_hasAllocatedMSHR(nextStage, Iq::hasAllocatedMSHR(t.ldRecordData));
  Next::set_mshrID(nextStage, Iq::mshrID(t.ldRecordData));
  Next::set_storeForwardMiss(nextStage, t.storeForwardMiss);
  Next::set_elp(nextStage, Pipe::memQueueData_elp(pipeReg));
  return nextStage;
}

// MemoryTagAccessStage.sv:568 stNextStage packed register.
LLMCPP_HELPER llmcpp::BV<165> MakeStoreNextStage(const In_1& in, const Q& q,
                                                  const Tmp& t, uint8_t execState) {
  const auto& pipeReg = q.pipeReg[rsd_cfg::STORE_ISSUE_LANE_BEGIN];
  llmcpp::BV<165> nextStage{};
  Next::set_valid(nextStage, !(t.stall || t.clear || in.port_rst || t.stFlush) &&
                             Pipe::valid(pipeReg));
  Next::set_isStore(nextStage, t.isStore);
  Next::set_isLoad(nextStage, 0);
  Next::set_isZalrsc(nextStage, Pipe::memQueueData_memOpInfo_isZalrsc(pipeReg));
  Next::set_isZaamo(nextStage, 0);
  Next::set_isCSR(nextStage, 0);
  Next::set_isDiv(nextStage, 0);
  Next::set_isMul(nextStage, 0);
  Next::set_opDst(nextStage, Pipe::memQueueData_opDst(pipeReg));
  Next::set_activeListPtr(nextStage, Pipe::memQueueData_activeListPtr(pipeReg));
  Next::set_loadQueueRecoveryPtr(nextStage, Pipe::memQueueData_loadQueueRecoveryPtr(pipeReg));
  Next::set_storeQueueRecoveryPtr(nextStage, Pipe::memQueueData_storeQueueRecoveryPtr(pipeReg));
  Next::set_pc(nextStage, Pipe::memQueueData_pc(pipeReg));
  Next::set_regValid(nextStage, Pipe::regValid(pipeReg));
  Next::set_execState(nextStage, execState);
  Next::set_addrOut(nextStage, Pipe::addrOut(pipeReg));
  Next::set_memMapType(nextStage, Pipe::memMapType(pipeReg));
  Next::set_phyAddrOut(nextStage, Pipe::phyAddrOut(pipeReg));
  Next::set_isScFail(nextStage, t.isScFail);
  Next::set_amoCacheHit(nextStage, 0);
  Next::set_writeAMOCache(nextStage, 0);
  Next::set_csrDataOut(nextStage, Pipe::dataIn(pipeReg));
  Next::set_hasAllocatedMSHR(nextStage, 0);
  Next::set_mshrID(nextStage, 0);
  Next::set_storeForwardMiss(nextStage, t.storeForwardMiss);
  Next::set_elp(nextStage, LP_NOT_EXPECTED);
  return nextStage;
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 7 outputs:
    //   loadStoreUnit_executedLoadAddr_0 loadStoreUnit_executedLoadMemAccessMode_0
    //   loadStoreUnit_executedLoadMemMapType loadStoreUnit_executedLoadPC loadStoreUnit_executedLoadQueuePtrByLoad
    //   loadStoreUnit_executedStoreQueuePtrByLoad scheduler_memRecordData_1
const auto& ldPipeReg = q.pipeReg[0];
out.loadStoreUnit_executedLoadAddr_0 = Pipe::phyAddrOut(ldPipeReg);
out.loadStoreUnit_executedLoadMemAccessMode_0 = Pipe::memQueueData_memOpInfo_memAccessMode(ldPipeReg);
out.loadStoreUnit_executedLoadMemMapType = Pipe::memMapType(ldPipeReg);
out.loadStoreUnit_executedLoadPC = Pipe::memQueueData_pc(ldPipeReg);
out.loadStoreUnit_executedLoadQueuePtrByLoad = Pipe::memQueueData_loadQueuePtr(ldPipeReg);
out.loadStoreUnit_executedStoreQueuePtrByLoad = Pipe::memQueueData_storeQueuePtr(ldPipeReg);
out.scheduler_memRecordData_1 = MakeStoreRecordData(
    Pipe::memQueueData(q.pipeReg[rsd_cfg::STORE_ISSUE_LANE_BEGIN]));
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 11 outputs:
    //   loadStoreUnit_executeLoad loadStoreUnit_executeStore loadStoreUnit_executedLoadQueuePtrByStore
    //   loadStoreUnit_executedStoreAddr_0 loadStoreUnit_executedStoreCondEnabled loadStoreUnit_executedStoreData
    //   loadStoreUnit_executedStoreMemAccessMode_0 loadStoreUnit_executedStoreQueuePtrByStore
    //   loadStoreUnit_executedStoreVectorData perfCounter_loadMiss scheduler_memRecordEntry_1
    //   inputs that become readable at this phase (17):
    //     amoCache_cached amoCache_readAddr ctrl_backEnd loadStoreUnit_dcReadHit loadStoreUnit_forwardMiss
    //     loadStoreUnit_loadHasAllocatedMSHR loadStoreUnit_loadMSHRID loadStoreUnit_mshrAddrHit
    //     loadStoreUnit_mshrAddrHitMSHRID loadStoreUnit_mshrReadHit port_rst prev_nextStage_0 prev_nextStage_1
    //     recovery_flushAllInsns recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
using Ctrl = MemoryTagAccessStage_io::ctrl_backEnd_t;
const auto& ldPipeReg = q.pipeReg[0];
const auto& stPipeReg = q.pipeReg[rsd_cfg::STORE_ISSUE_LANE_BEGIN];
t.stall = Ctrl::stall(in.ctrl_backEnd);
t.clear = Ctrl::clear(in.ctrl_backEnd);
t.ldFlush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
    in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
    in.recovery_flushAllInsns, Pipe::memQueueData_activeListPtr(ldPipeReg));
t.stFlush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
    in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
    in.recovery_flushAllInsns, Pipe::memQueueData_activeListPtr(stPipeReg));
t.ldUpdate = Pipe::valid(ldPipeReg) && !t.stall && !t.clear && !t.ldFlush;
t.stUpdate = Pipe::valid(stPipeReg) && !t.stall && !t.clear && !t.stFlush;

const uint8_t ldOpType = Pipe::memQueueData_memOpInfo_opType(ldPipeReg);
const uint8_t stOpType = Pipe::memQueueData_memOpInfo_opType(stPipeReg);
t.isLoad = ldOpType == MEM_MOP_TYPE_LOAD;
t.isStore = stOpType == MEM_MOP_TYPE_STORE;
t.isCSR = ldOpType == MEM_MOP_TYPE_CSR;
t.isENV = ldOpType == MEM_MOP_TYPE_ENV;
t.isDiv = ldOpType == MEM_MOP_TYPE_DIV;
t.isMul = ldOpType == MEM_MOP_TYPE_MUL;
t.isFenceI = ldOpType == MEM_MOP_TYPE_FENCE &&
             Pipe::memQueueData_memOpInfo_isFenceI(ldPipeReg);
t.isZaamo = ldOpType == MEM_MOP_TYPE_ZAAMO;
t.isSerialized = Pipe::memQueueData_serialized(ldPipeReg);
t.amoCacheHit = in.amoCache_cached &&
                in.amoCache_readAddr == Pipe::phyAddrOut(ldPipeReg);
t.isLoadIO = t.isLoad && Pipe::memMapType(ldPipeReg) == MMT_IO;
t.loadMisaligned = IsMisalignedAddress(Pipe::addrOut(ldPipeReg),
    Pipe::memQueueData_memOpInfo_memAccessMode_size(ldPipeReg));
t.storeMisaligned = IsMisalignedAddress(Pipe::addrOut(stPipeReg),
    Pipe::memQueueData_memOpInfo_memAccessMode_size(stPipeReg));

// MemoryTagAccessStage.sv:196 load-queue execution notification.
if (t.isLoadIO)
  out.loadStoreUnit_executeLoad = t.ldUpdate && t.isSerialized && !t.loadMisaligned;
else
  out.loadStoreUnit_executeLoad = t.ldUpdate &&
      Pipe::memMapType(ldPipeReg) == MMT_MEMORY &&
      (t.isLoad || (t.isZaamo && !t.amoCacheHit));

// MemoryTagAccessStage.sv:468 a cache-hit AMO replaces the store-lane request.
t.replaceStoreByLoad = t.ldUpdate && t.isZaamo && t.amoCacheHit &&
    Pipe::regValid(ldPipeReg) && Pipe::memMapType(ldPipeReg) != MMT_ILLEGAL &&
    !t.loadMisaligned;
t.isScFail = t.isStore && Pipe::memQueueData_memOpInfo_isZalrsc(stPipeReg) &&
             (!q.prevIsReserved || Pipe::phyAddrOut(stPipeReg) != q.prevReservedAddr);
const bool executeStore = t.stUpdate && t.isStore &&
                          Pipe::memMapType(stPipeReg) != MMT_ILLEGAL;
out.loadStoreUnit_executeStore = t.replaceStoreByLoad ? true : executeStore;
const auto& selectedStore = t.replaceStoreByLoad ? ldPipeReg : stPipeReg;
out.loadStoreUnit_executedStoreData = Pipe::dataIn(selectedStore);
out.loadStoreUnit_executedStoreVectorData = 0;
out.loadStoreUnit_executedStoreAddr_0 = Pipe::phyAddrOut(selectedStore);
out.loadStoreUnit_executedStoreCondEnabled = t.replaceStoreByLoad ? true :
    (Pipe::condEnabled(stPipeReg) && !t.isScFail);
out.loadStoreUnit_executedStoreMemAccessMode_0 =
    Pipe::memQueueData_memOpInfo_memAccessMode(selectedStore);
out.loadStoreUnit_executedLoadQueuePtrByStore =
    Pipe::memQueueData_loadQueuePtr(selectedStore);
out.loadStoreUnit_executedStoreQueuePtrByStore =
    Pipe::memQueueData_storeQueuePtr(selectedStore);

// MemoryTagAccessStage.sv:258 and 681 MSHR allocation/performance accounting.
t.ldMSHR_Allocated = !Pipe::memQueueData_hasAllocatedMSHR(ldPipeReg) &&
                     in.loadStoreUnit_loadHasAllocatedMSHR;
out.perfCounter_loadMiss = t.ldUpdate && t.isLoad && t.ldMSHR_Allocated;
out.scheduler_memRecordEntry_1 = t.stUpdate && !Pipe::regValid(stPipeReg);
t.updateIsReservedBySC = t.stUpdate && Pipe::regValid(stPipeReg) && t.isStore &&
    Pipe::memQueueData_memOpInfo_isZalrsc(stPipeReg);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 7 outputs:
    //   loadStoreUnit_executedLoadRegValid loadStoreUnit_executedStoreRegValid loadStoreUnit_memAccessOrderViolation
    //   port_nextStage_0 port_nextStage_1 scheduler_memRecordData_0 scheduler_memRecordEntry_0
    //   inputs that become readable at this phase (2):
    //     loadStoreUnit_conflict loadStoreUnit_storeLoadForwarded
const auto& ldPipeReg = q.pipeReg[0];
const auto& stPipeReg = q.pipeReg[rsd_cfg::STORE_ISSUE_LANE_BEGIN];
const PipeRecord ldIqData = Pipe::memQueueData(ldPipeReg);
t.storeForwardMiss = Iq::hasAllocatedMSHR(ldIqData) &&
    in.loadStoreUnit_storeLoadForwarded && in.loadStoreUnit_forwardMiss;
t.ldRecordData = MakeLoadRecordData(in, t, ldIqData);
bool recordHasAllocatedMSHR = Iq::hasAllocatedMSHR(t.ldRecordData);
t.ldRegValidForLoadStoreUnit = LoadRegValidBeforeAMO(in, q, t, recordHasAllocatedMSHR);
out.loadStoreUnit_executedLoadRegValid = t.ldRegValidForLoadStoreUnit;

// MemoryTagAccessStage.sv:436 loadAccessSuccess also establishes LR reservations.
t.loadAccessSuccess = t.ldUpdate && Pipe::regValid(ldPipeReg) &&
    Pipe::memMapType(ldPipeReg) != MMT_ILLEGAL && !t.loadMisaligned &&
    (in.loadStoreUnit_storeLoadForwarded ? !in.loadStoreUnit_forwardMiss :
      (in.loadStoreUnit_mshrReadHit ||
       (!(Iq::hasAllocatedMSHR(ldIqData) || in.loadStoreUnit_loadHasAllocatedMSHR) &&
        in.loadStoreUnit_dcReadHit)));
t.updateIsReservedByLR = t.isLoad &&
    Pipe::memQueueData_memOpInfo_isZalrsc(ldPipeReg) && t.loadAccessSuccess;
t.lastReservedAddr = Pipe::phyAddrOut(ldPipeReg);

uint8_t ldExecState = LoadExecState(in, q, t, recordHasAllocatedMSHR);
if ((ldExecState == EXEC_STATE_SUCCESS || ldExecState == EXEC_STATE_REFETCH_NEXT) &&
    (t.isLoad || t.isZaamo)) {
  if (Pipe::memMapType(ldPipeReg) == MMT_ILLEGAL)
    ldExecState = t.isZaamo ? EXEC_STATE_FAULT_STORE_VIOLATION
                            : EXEC_STATE_FAULT_LOAD_VIOLATION;
  else if (t.loadMisaligned)
    ldExecState = t.isZaamo ? EXEC_STATE_FAULT_STORE_MISALIGNED
                            : EXEC_STATE_FAULT_LOAD_MISALIGNED;
}

// MemoryTagAccessStage.sv:460 only the AMO itself is replayed after its read.
t.ldRegValid = t.ldRegValidForLoadStoreUnit;
bool writeAMOCache = false;
if (t.isZaamo && !t.amoCacheHit && t.loadAccessSuccess) {
  t.ldRegValid = false;
  Iq::set_hasLoadedAMOCache(t.ldRecordData, 1);
  ldExecState = EXEC_STATE_NOT_FINISHED;
  writeAMOCache = true;
}
out.scheduler_memRecordData_0 = t.ldRecordData;
out.scheduler_memRecordEntry_0 = t.ldUpdate && !t.ldRegValid;
out.port_nextStage_0 = MakeLoadNextStage(q, t, ldExecState, writeAMOCache);
// The load valid also includes reset, which is not needed by earlier phases.
Next::set_valid(out.port_nextStage_0,
    !(t.stall || t.clear || in.port_rst || t.ldFlush) && Pipe::valid(ldPipeReg));

// MemoryTagAccessStage.sv:576 store execution, dependency violation and faults.
const bool stRegValid = Pipe::regValid(stPipeReg);
out.loadStoreUnit_executedStoreRegValid = t.replaceStoreByLoad ? t.ldRegValid : stRegValid;
uint8_t stExecState;
if (!t.stUpdate || !stRegValid) {
  stExecState = EXEC_STATE_NOT_FINISHED;
  out.loadStoreUnit_memAccessOrderViolation = false;
} else if (t.isStore && in.loadStoreUnit_conflict) {
  stExecState = EXEC_STATE_REFETCH_NEXT;
  out.loadStoreUnit_memAccessOrderViolation = true;
} else {
  stExecState = EXEC_STATE_SUCCESS;
  out.loadStoreUnit_memAccessOrderViolation = false;
}
if ((stExecState == EXEC_STATE_SUCCESS || stExecState == EXEC_STATE_REFETCH_NEXT) &&
    t.isStore) {
  if (Pipe::memMapType(stPipeReg) == MMT_ILLEGAL)
    stExecState = EXEC_STATE_FAULT_STORE_VIOLATION;
  else if (t.storeMisaligned)
    stExecState = EXEC_STATE_FAULT_STORE_MISALIGNED;
}
out.port_nextStage_1 = MakeStoreNextStage(in, q, t, stExecState);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// MemoryTagAccessStage.sv:53 synchronous pipeline reset/stall behavior.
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

// MemoryTagAccessStage.sv:93 SC clears a reservation after a simultaneous LR.
if (in.port_rst) {
  d.prevIsReserved = false;
  d.prevReservedAddr = 0;
} else {
  if (t.updateIsReservedByLR) {
    d.prevIsReserved = true;
    d.prevReservedAddr = t.lastReservedAddr;
  }
  if (t.updateIsReservedBySC) d.prevIsReserved = false;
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
static_assert(std::is_same_v<MemoryTagAccessStage::In, MemoryTagAccessStage_In> && std::is_same_v<MemoryTagAccessStage::Out, MemoryTagAccessStage_Out> && MemoryTagAccessStage::kFrameV3, "MemoryTagAccessStage: the generated frame was changed");
