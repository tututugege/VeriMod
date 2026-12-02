// MemoryExecutionStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module MemoryExecutionStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/MemoryExecutionStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/MemoryExecutionStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/MemoryExecutionStage_io.h"
struct MemoryExecutionStage {
  using In = MemoryExecutionStage_In; using Out = MemoryExecutionStage_Out; using Care = MemoryExecutionStage_Care; using Out_S = MemoryExecutionStage_Out_S;
  using In_0 = MemoryExecutionStage_In_0; using Out_0 = MemoryExecutionStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
llmcpp::DArr<llmcpp::BV<225>, rsd_cfg::MEM_ISSUE_WIDTH> pipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
bool isCSR{};
struct Lane {
  uint64_t fuOpA{}, fuOpB{};
  uint32_t addrOut{}, phyAddrOut{};
  uint8_t memMapType{};
  bool regValid{}, flush{};
};
Lane lane[rsd_cfg::MEM_ISSUE_WIDTH];
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// MemoryExecutionStage.sv and its AmoALU child. ph_state exposes the registered
// bypass/CSR/FENCE controls; ph_0 resolves bypassed operands, addresses and the
// next tag-stage entries; ph_next models the two pipeline registers.
using Pipe = MemoryExecutionStage_io::prev_nextStage_t;
using Next = MemoryExecutionStage_io::port_nextStage_t;
using PReg = MemoryExecutionStage_io::bypass_memSrcRegDataOutA_t;
using Ctrl = MemoryExecutionStage_io::ctrl_backEnd_t;
using CSR = MemoryExecutionStage_io::csrUnit_csrWholeOut_t;
using Phy = rsd::pk::PhyAddrPath;

// Fixed package encodings (MicroOp.sv, OpFormat.sv, MemoryMapTypes.sv).
enum Encoding : uint8_t {
  MEM_MOP_TYPE_LOAD = 0, MEM_MOP_TYPE_STORE = 1,
  MEM_MOP_TYPE_CSR = 4, MEM_MOP_TYPE_FENCE = 5,
  MEM_MOP_TYPE_ENV = 6, MEM_MOP_TYPE_ZAAMO = 7,
  MMT_MEMORY = 0, MMT_IO = 1, MMT_ILLEGAL = 2,
  OOT_REG = 0, CSR_WRITE = 1,
  ENV_SRET = 2, ENV_MRET = 3, ENV_INSN_ILLEGAL = 4,
  PRIVILEGE_LEVEL_S = 1, PRIVILEGE_LEVEL_M = 3,
  MEM_ZAAMO_SWAP = 0, MEM_ZAAMO_ADD = 1, MEM_ZAAMO_XOR = 2,
  MEM_ZAAMO_AND = 3, MEM_ZAAMO_OR = 4, MEM_ZAAMO_MIN = 5,
  MEM_ZAAMO_MAX = 6, MEM_ZAAMO_MINU = 7, MEM_ZAAMO_MAXU = 8
};

// RenameLogic/ActiveListIndexTypes.sv:20 SelectiveFlushDetector.
LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                           uint8_t tailPtr, bool flushAllInsns,
                                           uint8_t opPtr) {
  if (!detectRange) return false;
  if (flushAllInsns) return true;
  if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
  return opPtr >= headPtr || opPtr < tailPtr;
}

// Config/MemoryMapTypes.sv:201 GetMemoryMapType.
LLMCPP_HELPER uint8_t GetMemoryMapType(uint32_t addr) {
  if (addr >= rsd_cfg::LOG_ADDR_ROM_BEGIN && addr <= rsd_cfg::LOG_ADDR_ROM_END)
    return MMT_MEMORY;
  if (addr >= rsd_cfg::LOG_ADDR_RAM_BEGIN && addr <= rsd_cfg::LOG_ADDR_RAM_END)
    return MMT_MEMORY;
  if (addr >= rsd_cfg::LOG_ADDR_UNCACHABLE_BEGIN && addr <= rsd_cfg::LOG_ADDR_UNCACHABLE_END)
    return MMT_MEMORY;
  if (addr >= rsd_cfg::LOG_ADDR_SERIAL_BEGIN && addr <= rsd_cfg::LOG_ADDR_SERIAL_END)
    return MMT_IO;
  if (addr >= rsd_cfg::LOG_ADDR_CLINT_BEGIN && addr <= rsd_cfg::LOG_ADDR_CLINT_END)
    return MMT_IO;
  if (addr >= rsd_cfg::LOG_ADDR_PLIC_BEGIN && addr <= rsd_cfg::LOG_ADDR_PLIC_END)
    return MMT_IO;
  return MMT_ILLEGAL;
}

// Config/MemoryMapTypes.sv:226 ToPhyAddrFromLogical.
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

// MemoryExecutionStage.sv:14-45 AmoALU. Signed comparison without a C++ cast.
LLMCPP_HELPER bool SignedLessThanData(uint32_t a, uint32_t b) {
  const uint32_t sign = uint32_t{1} << (rsd_cfg::DATA_WIDTH - 1);
  return ((a ^ b) & sign) ? (a & sign) != 0 : a < b;
}
LLMCPP_HELPER uint32_t AmoALU(uint8_t amoCode, uint32_t opA, uint32_t opB) {
  switch (amoCode) {
    case MEM_ZAAMO_SWAP: return opA;
    case MEM_ZAAMO_ADD: return opA + opB;
    case MEM_ZAAMO_XOR: return opA ^ opB;
    case MEM_ZAAMO_AND: return opA & opB;
    case MEM_ZAAMO_OR: return opA | opB;
    case MEM_ZAAMO_MIN: return SignedLessThanData(opA, opB) ? opA : opB;
    case MEM_ZAAMO_MAX: return SignedLessThanData(opB, opA) ? opA : opB;
    case MEM_ZAAMO_MINU: return opA < opB ? opA : opB;
    case MEM_ZAAMO_MAXU: return opA > opB ? opA : opB;
    default: return 0;
  }
}

// MemoryExecutionStage.sv:101-181 and 270-326: pipeline control, operands,
// address generation, CSR/xRET correction and nextStage construction.
LLMCPP_HELPER void executeLane(const In_0& in, const llmcpp::BV<225>& pipeReg,
                               int i, bool isCSR, uint64_t bypassA, uint64_t bypassB,
                               Tmp::Lane& lane, llmcpp::BV<225>& nextStage) {
  lane.fuOpA = Pipe::bCtrl_rA_valid(pipeReg) ? bypassA : Pipe::operandA(pipeReg);
  lane.fuOpB = Pipe::bCtrl_rB_valid(pipeReg) ? bypassB : Pipe::operandB(pipeReg);
  lane.flush = SelectiveFlushDetector(in.recovery_toRecoveryPhase,
      in.recovery_flushRangeHeadPtr, in.recovery_flushRangeTailPtr,
      in.recovery_flushAllInsns, Pipe::memQueueData_activeListPtr(pipeReg));

  const uint16_t addrIn = Pipe::memQueueData_memOpInfo_addrIn(pipeReg);
  const uint32_t immMask = (uint32_t{1} << rsd_cfg::ADDR_OPERAND_IMM_WIDTH) - 1;
  const uint32_t immSign = uint32_t{1} << (rsd_cfg::ADDR_OPERAND_IMM_WIDTH - 1);
  const uint32_t offset = (addrIn & immSign) ? (addrIn | ~immMask) : addrIn;
  lane.addrOut = PReg::data(lane.fuOpA) + offset;
  lane.phyAddrOut = ToPhyAddrFromLogical(lane.addrOut);
  lane.memMapType = GetMemoryMapType(lane.addrOut);
  lane.regValid =
      (Pipe::memQueueData_memOpInfo_operandTypeA(pipeReg) != OOT_REG || PReg::valid(lane.fuOpA)) &&
      (Pipe::memQueueData_memOpInfo_operandTypeB(pipeReg) != OOT_REG || PReg::valid(lane.fuOpB));

  const uint8_t opType = Pipe::memQueueData_memOpInfo_opType(pipeReg);
  if (i == 0 && Pipe::valid(pipeReg) && opType == MEM_MOP_TYPE_FENCE &&
      Pipe::memQueueData_memOpInfo_isFenceI(pipeReg) && !in.cacheFlush_cacheFlushComplete)
    lane.regValid = false;

  // The queue payload occupies identical bits in the source and destination
  // packed pipeline entries. Every other destination field is overwritten below.
  nextStage = pipeReg;
  if (i == 0 && isCSR && in.csrUnit_csrUnitTriggerExcpt) {
    Next::set_memQueueData_memOpInfo_opType(nextStage, MEM_MOP_TYPE_ENV);
    Next::set_memQueueData_memOpInfo_envCode(nextStage, ENV_INSN_ILLEGAL);
  }
  if (Next::memQueueData_memOpInfo_opType(nextStage) == MEM_MOP_TYPE_ENV) {
    const uint8_t envCode = Next::memQueueData_memOpInfo_envCode(nextStage);
    const bool illegalSRET = envCode == ENV_SRET &&
        (!CSR::misa_EXTENSIONS_S(in.csrUnit_csrWholeOut) ||
         in.csrUnit_privilegeLevel < PRIVILEGE_LEVEL_S ||
         (in.csrUnit_privilegeLevel == PRIVILEGE_LEVEL_S &&
          CSR::mstatus_TSR(in.csrUnit_csrWholeOut)));
    const bool illegalMRET = envCode == ENV_MRET &&
        in.csrUnit_privilegeLevel < PRIVILEGE_LEVEL_M;
    if (illegalSRET || illegalMRET)
      Next::set_memQueueData_memOpInfo_envCode(nextStage, ENV_INSN_ILLEGAL);
  }

  const bool invalidate = Ctrl::stall(in.ctrl_backEnd) || Ctrl::clear(in.ctrl_backEnd) ||
                          in.port_rst || lane.flush;
  Next::set_valid(nextStage, invalidate ? 0 : Pipe::valid(pipeReg));
  Next::set_condEnabled(nextStage, 1);
  uint32_t dataIn = PReg::data(lane.fuOpB);
  if (i == 0 && isCSR) dataIn = in.csrUnit_csrReadOut;
  else if (i == 0 && opType == MEM_MOP_TYPE_ZAAMO) {
    const uint32_t loadedData = MemoryExecutionStage_io::amoCache_readDataOut_t::data(in.amoCache_readDataOut);
    dataIn = AmoALU(Pipe::memQueueData_memOpInfo_amoCode(pipeReg),
                    PReg::data(lane.fuOpB), loadedData);
  }
  Next::set_dataIn(nextStage, dataIn);
  Next::set_addrOut(nextStage, lane.addrOut);
  Next::set_regValid(nextStage, lane.regValid);
  uint8_t memMapType = lane.memMapType;
  if (memMapType == MMT_IO &&
      (opType == MEM_MOP_TYPE_ZAAMO ||
       ((opType == MEM_MOP_TYPE_LOAD || opType == MEM_MOP_TYPE_STORE) &&
        Pipe::memQueueData_memOpInfo_isZalrsc(pipeReg))))
    memMapType = MMT_ILLEGAL;
  Next::set_memMapType(nextStage, memMapType);
  Next::set_phyAddrOut(nextStage, lane.phyAddrOut);
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 9 outputs:
    //   bypass_memCtrlIn_0 bypass_memCtrlIn_1 cacheFlush_cacheFlushReq csrUnit_csrCode csrUnit_csrNumber
    //   csrUnit_csrRE csrUnit_csrWE csrUnit_csrWriteIn loadStoreUnit_dcReadActiveListPtr
using Pipe = MemoryExecutionStage_io::prev_nextStage_t;
const auto& pipeReg0 = q.pipeReg[0];
out.bypass_memCtrlIn_0 = Pipe::bCtrl(pipeReg0);
out.bypass_memCtrlIn_1 = Pipe::bCtrl(q.pipeReg[1]);
out.loadStoreUnit_dcReadActiveListPtr = Pipe::memQueueData_activeListPtr(pipeReg0);

const uint8_t opType = Pipe::memQueueData_memOpInfo_opType(pipeReg0);
t.isCSR = opType == MEM_MOP_TYPE_CSR;
const bool valid = Pipe::valid(pipeReg0);
const uint8_t csrCode = Pipe::memQueueData_memOpInfo_csrCtrl_code(pipeReg0);
const uint8_t csrImm = Pipe::memQueueData_memOpInfo_csrCtrl_imm(pipeReg0);
out.cacheFlush_cacheFlushReq = valid && opType == MEM_MOP_TYPE_FENCE &&
                               Pipe::memQueueData_memOpInfo_isFenceI(pipeReg0);
out.csrUnit_csrCode = csrCode;
out.csrUnit_csrNumber = Pipe::memQueueData_memOpInfo_addrIn(pipeReg0);
out.csrUnit_csrRE = valid && t.isCSR &&
    (csrCode != CSR_WRITE || Pipe::memQueueData_opDst_writeReg(pipeReg0));
out.csrUnit_csrWE = valid && t.isCSR && (csrCode == CSR_WRITE || csrImm != 0);
out.csrUnit_csrWriteIn = Pipe::memQueueData_memOpInfo_csrCtrl_isImm(pipeReg0) ?
                         csrImm : Pipe::operandA_data(pipeReg0);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 5 outputs:
    //   loadStoreUnit_dcReadAddr_0 loadStoreUnit_dcReadReq loadStoreUnit_dcReadUncachable port_nextStage_0
    //   port_nextStage_1
    //   inputs that become readable at this phase (19):
    //     amoCache_readDataOut bypass_memSrcRegDataOutA_0 bypass_memSrcRegDataOutA_1 bypass_memSrcRegDataOutB_0
    //     bypass_memSrcRegDataOutB_1 cacheFlush_cacheFlushComplete csrUnit_csrReadOut csrUnit_csrUnitTriggerExcpt
    //     csrUnit_csrWholeOut csrUnit_privilegeLevel csrUnit_rst csrUnit_rstStart ctrl_backEnd
    //     mulDivUnit_divReserved port_rst recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
for (int i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; i++) {
  const uint64_t bypassA = i == 0 ? in.bypass_memSrcRegDataOutA_0 : in.bypass_memSrcRegDataOutA_1;
  const uint64_t bypassB = i == 0 ? in.bypass_memSrcRegDataOutB_0 : in.bypass_memSrcRegDataOutB_1;
  auto& nextStage = i == 0 ? out.port_nextStage_0 : out.port_nextStage_1;
  executeLane(in, q.pipeReg[i], i, t.isCSR, bypassA, bypassB, t.lane[i], nextStage);
}
const auto& lane0 = t.lane[0];
const auto& pipeReg0 = q.pipeReg[0];
const uint8_t opType = Pipe::memQueueData_memOpInfo_opType(pipeReg0);
out.loadStoreUnit_dcReadAddr_0 = lane0.phyAddrOut;
out.loadStoreUnit_dcReadUncachable = Phy::isUncachable(lane0.phyAddrOut);
out.loadStoreUnit_dcReadReq =
    !Ctrl::stall(in.ctrl_backEnd) && !Ctrl::clear(in.ctrl_backEnd) &&
    Pipe::valid(pipeReg0) && lane0.regValid && !lane0.flush &&
    lane0.memMapType == MMT_MEMORY &&
    (opType == MEM_MOP_TYPE_LOAD ||
     (opType == MEM_MOP_TYPE_ZAAMO && !Pipe::memQueueData_hasLoadedAMOCache(pipeReg0)));
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
using Pipe = MemoryExecutionStage_io::prev_nextStage_t;
using Ctrl = MemoryExecutionStage_io::ctrl_backEnd_t;
for (int i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; i++) {
  if (in.port_rst) {
    d.pipeReg.at(i) = q.pipeReg[i];
    Pipe::set_valid(d.pipeReg.at(i), 0);
  }
  else if (!Ctrl::stall(in.ctrl_backEnd)) {
    d.pipeReg.at(i) = i == 0 ? in.prev_nextStage_0 : in.prev_nextStage_1;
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
static_assert(std::is_same_v<MemoryExecutionStage::In, MemoryExecutionStage_In> && std::is_same_v<MemoryExecutionStage::Out, MemoryExecutionStage_Out> && MemoryExecutionStage::kFrameV3, "MemoryExecutionStage: the generated frame was changed");
