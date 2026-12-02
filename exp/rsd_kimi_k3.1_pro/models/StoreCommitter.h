// StoreCommitter model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module StoreCommitter, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/StoreCommitter_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/StoreCommitter_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/StoreCommitter_io.h"
struct StoreCommitter {
  using In = StoreCommitter_In; using Out = StoreCommitter_Out; using Care = StoreCommitter_Care; using Out_S = StoreCommitter_Out_S;
  using In_0 = StoreCommitter_In_0; using Out_0 = StoreCommitter_Out_0;
  using In_1 = StoreCommitter_In_1; using Out_1 = StoreCommitter_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      enum Phase : uint8_t { PHASE_COMMIT = 0, PHASE_RECOVER = 1 };
      struct StgReg {
        uint8_t valid{};
        uint8_t condEnabled{};
        uint32_t data{};
        uint32_t blockAddr{};
        uint8_t wordWE{};
        uint8_t byteWE{};
        uint8_t isIO{};
        uint8_t isUncachable{};
      };
      uint8_t phase{};
      uint8_t unfinishedStoreNum{};
      uint64_t tagStagePipeReg{};
      uint64_t dataStagePipeReg{};
      uint8_t headStoreHasAllocatedMSHRPipeReg{};
      uint8_t storeMSHRID{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::StgReg tagStagePipeReg;
      Q::StgReg dataStagePipeReg;
      Q::StgReg nextTagStagePipeReg;
      Q::StgReg nextDataStagePipeReg;
      uint8_t nextUnfinishedStoreNum{};
      uint8_t stallStoreTagStage{};
      uint8_t isIO{};
      uint8_t isUncachable{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // StoreCommitter.sv:81 -- the local packed pipeline register; ph_state decodes both
    // registers, ph_0 runs the Tag stage, ph_1 runs SQ/cache write, and ph_next clocks state.
    LLMCPP_HELPER inline Q::StgReg unpackStgReg(uint64_t v) {
      constexpr int byteWELSB = 2;
      constexpr int wordWELSB = byteWELSB + rsd_cfg::DATA_BYTE_WIDTH;
      constexpr int blockAddrLSB = wordWELSB + rsd_cfg::LSQ_BLOCK_WORD_WIDTH;
      constexpr int blockAddrWidth = rsd_cfg::LSQ_ADDR_MSB - rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE;
      constexpr int dataLSB = blockAddrLSB + blockAddrWidth;
      constexpr int condEnabledLSB = dataLSB + rsd_cfg::LSQ_BLOCK_WIDTH;
      constexpr int validLSB = condEnabledLSB + 1;
      Q::StgReg r;
      r.valid = sv::bits(v, validLSB, 1);
      r.condEnabled = sv::bits(v, condEnabledLSB, 1);
      r.data = sv::bits(v, dataLSB, rsd_cfg::LSQ_BLOCK_WIDTH);
      r.blockAddr = sv::bits(v, blockAddrLSB, blockAddrWidth);
      r.wordWE = sv::bits(v, wordWELSB, rsd_cfg::LSQ_BLOCK_WORD_WIDTH);
      r.byteWE = sv::bits(v, byteWELSB, rsd_cfg::DATA_BYTE_WIDTH);
      r.isIO = sv::bits(v, 1, 1);
      r.isUncachable = sv::bits(v, 0, 1);
      return r;
    }
    LLMCPP_HELPER inline uint64_t packStgReg(const Q::StgReg& r) {
      constexpr int byteWELSB = 2;
      constexpr int wordWELSB = byteWELSB + rsd_cfg::DATA_BYTE_WIDTH;
      constexpr int blockAddrLSB = wordWELSB + rsd_cfg::LSQ_BLOCK_WORD_WIDTH;
      constexpr int blockAddrWidth = rsd_cfg::LSQ_ADDR_MSB - rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE;
      constexpr int dataLSB = blockAddrLSB + blockAddrWidth;
      constexpr int condEnabledLSB = dataLSB + rsd_cfg::LSQ_BLOCK_WIDTH;
      constexpr int validLSB = condEnabledLSB + 1;
      uint64_t v = 0;
      sv::put(v, validLSB, 1, r.valid);
      sv::put(v, condEnabledLSB, 1, r.condEnabled);
      sv::put(v, dataLSB, rsd_cfg::LSQ_BLOCK_WIDTH, r.data);
      sv::put(v, blockAddrLSB, blockAddrWidth, r.blockAddr);
      sv::put(v, wordWELSB, rsd_cfg::LSQ_BLOCK_WORD_WIDTH, r.wordWE);
      sv::put(v, byteWELSB, rsd_cfg::DATA_BYTE_WIDTH, r.byteWE);
      sv::put(v, 1, 1, r.isIO);
      sv::put(v, 0, 1, r.isUncachable);
      return v;
    }
    // LoadStoreUnitTypes.sv:67 -- select address bits, including the zero-width case.
    LLMCPP_HELPER inline uint32_t LSQ_SelectBits(uint32_t data, int offset, int width) {
      return sv::bits(data, offset, width);
    }
    // LoadStoreUnitTypes.sv:41 -- append the block's byte offset bits.
    LLMCPP_HELPER inline uint32_t LSQ_ToFullAddrFromBlockAddr(uint32_t blockAddr) {
      constexpr int blockAddrWidth = rsd_cfg::LSQ_ADDR_MSB - rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE;
      uint64_t addr = sv::bits(blockAddr, 0, blockAddrWidth) << rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE;
      return sv::bits(addr, 0, rsd_cfg::PHY_ADDR_WIDTH);
    }
    // LoadStoreUnitTypes.sv:124 -- choose the enabled word in a block.
    LLMCPP_HELPER inline uint32_t LSQ_ToFullPhyAddrFromBlockAddrAndWordWE(uint32_t blockAddr, uint8_t wordWE) {
      uint32_t ret = LSQ_ToFullAddrFromBlockAddr(blockAddr);
      for (int i = 0; i < rsd_cfg::LSQ_BLOCK_WORD_WIDTH; ++i) {
        if ((wordWE >> i) & 1) {
          uint64_t addr = ret + i * rsd_cfg::DATA_BYTE_WIDTH;
          return sv::bits(addr, 0, rsd_cfg::PHY_ADDR_WIDTH);
        }
      }
      return ret;
    }
    // LoadStoreUnitTypes.sv:137 -- choose the scalar word for the IO unit.
    LLMCPP_HELPER inline uint32_t LSQ_ToScalarWordDataFromBlockData(uint32_t data, uint8_t wordWE) {
      uint32_t ret = data;
      for (int i = 0; i < rsd_cfg::LSQ_BLOCK_WORD_WIDTH; ++i) {
        if ((wordWE >> i) & 1) return data >> (i * rsd_cfg::DATA_WIDTH);
      }
      return ret;
    }
    // StoreCommitter.sv:128 -- expand byte enables and place the block in its line.
    LLMCPP_HELPER inline uint8_t GenerateDCacheWriteEnable(uint8_t wordWE, uint8_t byteWE, uint32_t blockAddr) {
      uint32_t we = 0;
      for (int i = 0; i < rsd_cfg::LSQ_BLOCK_WORD_WIDTH; ++i) {
        if ((wordWE >> i) & 1) sv::put(we, i * rsd_cfg::DATA_BYTE_WIDTH, rsd_cfg::DATA_BYTE_WIDTH, byteWE);
      }
      uint64_t ret = we;
      ret <<= rsd_cfg::LSQ_BLOCK_BYTE_WIDTH * LSQ_SelectBits(
          blockAddr, 0, rsd_cfg::DCACHE_LINE_BYTE_NUM_BIT_WIDTH - rsd_cfg::LSQ_BLOCK_BYTE_WIDTH_BIT_SIZE);
      return sv::bits(ret, 0, rsd_cfg::DCACHE_LINE_BYTE_NUM);
    }
    // StoreCommitter.sv:152 -- disabled lanes are masked by WE, so replicate the block.
    LLMCPP_HELPER inline uint64_t GenerateDCacheLine(uint32_t data) {
      uint64_t line = 0;
      for (int i = 0; i < rsd_cfg::DCACHE_LINE_BYTE_NUM / rsd_cfg::LSQ_BLOCK_BYTE_WIDTH; ++i) {
        uint64_t block = data;
        line |= block << (i * rsd_cfg::LSQ_BLOCK_WIDTH);
      }
      return line;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   ioUnit_ioWE ioUnit_ioWriteAddrIn ioUnit_ioWriteDataIn port_busyInRecovery port_releaseStoreQueueHead
    //   port_releaseStoreQueueHeadEntryNum
    t.tagStagePipeReg = unpackStgReg(q.tagStagePipeReg);
    t.dataStagePipeReg = unpackStgReg(q.dataStagePipeReg);
    // StoreCommitter.sv:314 -- Data stage: release every valid entry and write enabled IO stores.
    out.ioUnit_ioWE = t.dataStagePipeReg.valid && t.dataStagePipeReg.condEnabled && t.dataStagePipeReg.isIO;
    out.ioUnit_ioWriteDataIn = LSQ_ToScalarWordDataFromBlockData(t.dataStagePipeReg.data, t.dataStagePipeReg.wordWE);
    out.ioUnit_ioWriteAddrIn = LSQ_ToFullPhyAddrFromBlockAddrAndWordWE(
        t.dataStagePipeReg.blockAddr, t.dataStagePipeReg.wordWE);
    out.port_releaseStoreQueueHead = t.dataStagePipeReg.valid;
    out.port_releaseStoreQueueHeadEntryNum = t.dataStagePipeReg.valid ? 1 : 0;
    out.port_busyInRecovery = q.phase == Q::PHASE_RECOVER;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   perfCounter_storeMiss port_retiredStoreQueuePtr
    //   inputs that become readable at this phase (12):
    //     port_allocatable port_dcWriteBusy port_dcWriteHit port_mshrPhase_0 port_mshrPhase_1 port_rst
    //     port_storeHasAllocatedMSHR port_storeMSHRID port_storeQueueCount port_storeQueueEmpty
    //     port_storeQueueHeadPtr recovery_toRecoveryPhase
    // StoreCommitter.sv:185 -- SQ read pointer includes both in-flight pipeline entries.
    uint32_t retiredStoreQueuePtr = in.port_storeQueueHeadPtr + t.tagStagePipeReg.valid + t.dataStagePipeReg.valid;
    if (retiredStoreQueuePtr >= rsd_cfg::STORE_QUEUE_ENTRY_NUM) retiredStoreQueuePtr -= rsd_cfg::STORE_QUEUE_ENTRY_NUM;
    out.port_retiredStoreQueuePtr = sv::bits(retiredStoreQueuePtr, 0, rsd_cfg::STORE_QUEUE_ENTRY_NUM_BIT_WIDTH);

    // StoreCommitter.sv:287 -- Tag stage: hit/miss handling and MSHR writeback completion.
    uint8_t finishWriteBack = 0;
    t.stallStoreTagStage = 0;
    if (t.tagStagePipeReg.valid) {
      if (!t.tagStagePipeReg.condEnabled || t.tagStagePipeReg.isIO) {
        t.stallStoreTagStage = 0;
      }
      else if (q.headStoreHasAllocatedMSHRPipeReg) {
        uint8_t mshrPhase = q.storeMSHRID ? in.port_mshrPhase_1 : in.port_mshrPhase_0;
        // MSHR_PHASE_MISS_WRITE_CACHE_REQUEST is fixed enum value 17.
        if (mshrPhase > 17) {
          t.stallStoreTagStage = 0;
          finishWriteBack = 1;
        }
        else {
          t.stallStoreTagStage = 1;
        }
      }
      else {
        t.stallStoreTagStage = !in.port_dcWriteHit;
      }
    }
    t.nextDataStagePipeReg = t.tagStagePipeReg;
    if (t.stallStoreTagStage) t.nextDataStagePipeReg.valid = 0;
    out.perfCounter_storeMiss = finishWriteBack;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 5 outputs:
    //   port_dcWriteAddr port_dcWriteByteWE port_dcWriteData port_dcWriteReq port_dcWriteUncachable
    //   inputs that become readable at this phase (7):
    //     port_commitStore port_commitStoreNum port_retiredStoreByteWE port_retiredStoreCondEnabled
    //     port_retiredStoreData port_retiredStoreLSQ_BlockAddr port_retiredStoreWordWE
    // StoreCommitter.sv:184 -- SQ stage and cache-write request generation.
    uint32_t retiredPhyAddr = LSQ_ToFullPhyAddrFromBlockAddrAndWordWE(
        in.port_retiredStoreLSQ_BlockAddr, in.port_retiredStoreWordWE);
    t.isIO = StoreCommitter_io::port_dcWriteAddr_t::isIO(retiredPhyAddr);
    t.isUncachable = StoreCommitter_io::port_dcWriteAddr_t::isUncachable(retiredPhyAddr);
    t.nextUnfinishedStoreNum = q.unfinishedStoreNum;
    if (in.port_commitStore) t.nextUnfinishedStoreNum += in.port_commitStoreNum;

    t.nextTagStagePipeReg = Q::StgReg{};
    uint8_t dcWriteReq;
    if (q.unfinishedStoreNum == 0) {
      dcWriteReq = 0;
    }
    else {
      t.nextTagStagePipeReg.isIO = t.isIO;
      t.nextTagStagePipeReg.isUncachable = t.isUncachable;
      if (!in.port_retiredStoreCondEnabled || t.isIO) {
        dcWriteReq = 0;
        t.nextTagStagePipeReg.valid = 1;
      }
      else {
        dcWriteReq = !t.stallStoreTagStage;
        // dcWriteReqAck arrives only at ph_next, which fills this valid bit.
        t.nextTagStagePipeReg.valid = 0;
      }
      t.nextTagStagePipeReg.condEnabled = in.port_retiredStoreCondEnabled;
      t.nextTagStagePipeReg.blockAddr = in.port_retiredStoreLSQ_BlockAddr;
      t.nextTagStagePipeReg.data = in.port_retiredStoreData;
      t.nextTagStagePipeReg.wordWE = in.port_retiredStoreWordWE;
      t.nextTagStagePipeReg.byteWE = in.port_retiredStoreByteWE;
    }

    uint32_t dcWriteAddr;
    uint64_t dcWriteData;
    uint8_t dcWriteByteWE;
    uint8_t dcWriteUncachable;
    if (t.stallStoreTagStage) {
      dcWriteReq = q.headStoreHasAllocatedMSHRPipeReg ? 0 : t.tagStagePipeReg.condEnabled;
      dcWriteAddr = LSQ_ToFullAddrFromBlockAddr(t.tagStagePipeReg.blockAddr);
      dcWriteData = GenerateDCacheLine(t.tagStagePipeReg.data);
      dcWriteByteWE = GenerateDCacheWriteEnable(
          t.tagStagePipeReg.wordWE, t.tagStagePipeReg.byteWE, t.tagStagePipeReg.blockAddr);
      dcWriteUncachable = t.tagStagePipeReg.isUncachable;
    }
    else {
      dcWriteAddr = LSQ_ToFullAddrFromBlockAddr(in.port_retiredStoreLSQ_BlockAddr);
      dcWriteData = GenerateDCacheLine(in.port_retiredStoreData);
      dcWriteByteWE = GenerateDCacheWriteEnable(
          in.port_retiredStoreWordWE, in.port_retiredStoreByteWE, in.port_retiredStoreLSQ_BlockAddr);
      dcWriteUncachable = t.isUncachable;
    }
    out.port_dcWriteReq = dcWriteReq;
    out.port_dcWriteAddr = dcWriteAddr;
    out.port_dcWriteData = dcWriteData;
    out.port_dcWriteByteWE = dcWriteByteWE;
    out.port_dcWriteUncachable = dcWriteUncachable;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // StoreCommitter.sv:38,49,99 -- sequential phase, pipeline and MSHR bookkeeping.
    if (in.port_rst) {
      d.phase = Q::PHASE_COMMIT;
      d.unfinishedStoreNum = 0;
      d.tagStagePipeReg = 0;
      d.dataStagePipeReg = 0;
      d.headStoreHasAllocatedMSHRPipeReg = 0;
      d.storeMSHRID = 0;
      return;
    }
    if (in.recovery_toRecoveryPhase) d.phase = Q::PHASE_RECOVER;
    else if (q.phase == Q::PHASE_RECOVER) d.phase = Q::PHASE_COMMIT;
    else d.phase = q.phase;

    Q::StgReg nextTagStagePipeReg = t.nextTagStagePipeReg;
    if (q.unfinishedStoreNum != 0 && in.port_retiredStoreCondEnabled && !t.isIO) {
      nextTagStagePipeReg.valid = in.port_dcWriteReqAck;
    }
    uint8_t nextUnfinishedStoreNum = t.nextUnfinishedStoreNum;
    if (q.unfinishedStoreNum != 0 && !t.stallStoreTagStage && nextTagStagePipeReg.valid) {
      --nextUnfinishedStoreNum;
    }
    d.unfinishedStoreNum = sv::bits(nextUnfinishedStoreNum, 0, rsd_cfg::STORE_QUEUE_ENTRY_NUM_BIT_WIDTH + 1);
    if (!t.stallStoreTagStage) d.tagStagePipeReg = packStgReg(nextTagStagePipeReg);
    d.dataStagePipeReg = packStgReg(t.nextDataStagePipeReg);

    if (!t.stallStoreTagStage) d.headStoreHasAllocatedMSHRPipeReg = 0;
    else if (!q.headStoreHasAllocatedMSHRPipeReg) d.headStoreHasAllocatedMSHRPipeReg = in.port_storeHasAllocatedMSHR;
    if (in.port_storeHasAllocatedMSHR) d.storeMSHRID = in.port_storeMSHRID;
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
static_assert(std::is_same_v<StoreCommitter::In, StoreCommitter_In> && std::is_same_v<StoreCommitter::Out, StoreCommitter_Out> && StoreCommitter::kFrameV3, "StoreCommitter: the generated frame was changed");
