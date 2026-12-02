// RenameLogic model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module RenameLogic, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/RenameLogic_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/RenameLogic_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/RenameLogic_io.h"
struct RenameLogic {
  using In = RenameLogic_In; using Out = RenameLogic_Out; using Care = RenameLogic_Care; using Out_S = RenameLogic_Out_S;
  using In_0 = RenameLogic_In_0; using Out_0 = RenameLogic_Out_0;
  using In_1 = RenameLogic_In_1; using Out_1 = RenameLogic_Out_1;
  using In_2 = RenameLogic_In_2; using Out_2 = RenameLogic_Out_2;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      // MultiWidthQueuePointer state for scalarFreeList (Queue.sv:187).
      uint8_t regHead{};
      uint8_t regTail{};
      uint8_t regCount{};
      uint8_t rstIndex{};

      // MultiWidthFreeList data RAM; entries contain physical scalar register numbers.
      llmcpp::DArr<uint8_t, rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM> freeList{};

      // RMT recovery sequencer (RenameLogic.sv:84).  RRMT recovery is disabled in
      // this configuration, but these registers still clock exactly as in RTL.
      uint8_t rmtRecoveryCount{};
      uint8_t rmtRecoveryIndex{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // Free-list read/write lanes and serialized pop/push counts.
      uint8_t rv[rsd_cfg::RENAME_WIDTH]{};
      uint8_t allocatedPhyScalarRegNum[rsd_cfg::RENAME_WIDTH]{};
      bool allocatePhyScalarReg[rsd_cfg::RENAME_WIDTH]{};
      bool releasePhyScalarReg[rsd_cfg::COMMIT_WIDTH]{};
      uint8_t releasedPhyScalarRegNum[rsd_cfg::COMMIT_WIDTH]{};
      uint8_t popCount{};
      uint8_t pushCount{};

      // Packed source values, kept in the same form as the RTL interface structs.
      uint8_t logDstReg[rsd_cfg::RENAME_WIDTH]{};
      uint64_t alReadData[rsd_cfg::COMMIT_WIDTH]{};
      bool inRecoveryRMT{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
      // RenameLogic.sv plus MultiWidthFreeList/MultiWidthQueuePointer.  ph_state
      // supplies RRMT read addresses, ph_0 reads the free list and selects recovery
      // sources, ph_1 serializes allocation and drives RMT/WAT controls, ph_2 drives
      // the late WAT pointers, and ph_next clocks both circular queues and RAMs.

      // Queue.sv:231 -- one-wrap circular index arithmetic used by the free list.
      LLMCPP_HELPER uint8_t freeListIndex(int value) {
        if (value >= rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM)
          value -= rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM;
        return value;
      }

      // RenameLogic.sv:137 -- a scalar free-list number occupies regNum; isFP is
      // not driven by the integer-only RSD_MARCH configuration and remains zero.
      LLMCPP_HELPER uint8_t allocatedPhyRegNum(uint8_t scalarRegNum) {
        uint8_t value{};
        RenameLogic_io::port_phyDstReg_t::set_regNum(value, scalarRegNum);
        return value;
      }

      // RenameLogic.sv:151 -- select the recovery mechanism fixed by rsd_cfg.
      LLMCPP_HELPER bool recoveryMode(const In_0& in, const Q& q) {
        return rsd_cfg::RECOVERY_FROM_RRMT ? q.rmtRecoveryCount != 0 : in.recovery_inRecoveryAL;
      }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   port_retRMT_ReadReg_LogRegNum_0 port_retRMT_ReadReg_LogRegNum_1
      // RenameLogic.sv:125 -- active-list recovery leaves the RRMT read addresses
      // at their default zero.  The conditional preserves the RRMT source path.
      out.port_retRMT_ReadReg_LogRegNum_0 = rsd_cfg::RECOVERY_FROM_RRMT ? q.rmtRecoveryIndex : 0;
      out.port_retRMT_ReadReg_LogRegNum_1 = rsd_cfg::RECOVERY_FROM_RRMT ? q.rmtRecoveryIndex + 1 : 0;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 5 outputs:
    //   port_allocatable port_phyDstReg_0 port_watWriteLogRegNum_0 port_watWriteLogRegNum_1
    //   recovery_renameLogicRecoveryRMT
    //   inputs that become readable at this phase (17):
    //     activeList_popTailNum activeList_readData_0 activeList_readData_1 port_logDstReg_0 port_logDstReg_1
    //     port_phyReleasedReg_0 port_phyReleasedReg_1 port_releaseReg_0 port_releaseReg_1
    //     port_retRMT_ReadReg_PhyRegNum_0 port_retRMT_ReadReg_PhyRegNum_1 port_rst port_rstStart port_writeReg_0
    //     port_writeReg_1 recovery_inRecoveryAL recovery_toRecoveryPhase
      // RenameLogic.sv:125 -- retain packed inputs for the later RMT/WAT phases.
      t.logDstReg[0] = in.port_logDstReg_0;
      t.logDstReg[1] = in.port_logDstReg_1;
      t.alReadData[0] = in.activeList_readData_0;
      t.alReadData[1] = in.activeList_readData_1;

      // FreeList.sv:178 -- asynchronous bank reads at headPtr and headPtr + 1.
      for (int i = 0; i < rsd_cfg::RENAME_WIDTH; ++i)
        t.rv[i] = q.freeList[freeListIndex(q.regHead + i)];
      t.allocatedPhyScalarRegNum[0] = t.rv[0];
      out.port_phyDstReg_0 = allocatedPhyRegNum(t.allocatedPhyScalarRegNum[0]);

      // RenameLogic.sv:151 -- recovery also gates allocation from the front end.
      t.inRecoveryRMT = recoveryMode(in, q);
      out.recovery_renameLogicRecoveryRMT = t.inRecoveryRMT;
      out.port_allocatable = !t.inRecoveryRMT && q.regCount >= rsd_cfg::RENAME_WIDTH;

      // RenameLogic.sv:178 -- commit releases are compacted by MultiWidthFreeList.
      t.releasePhyScalarReg[0] = in.port_releaseReg_0;
      t.releasePhyScalarReg[1] = in.port_releaseReg_1;
      t.releasedPhyScalarRegNum[0] = RenameLogic_io::port_phyReleasedReg_t::regNum(in.port_phyReleasedReg_0);
      t.releasedPhyScalarRegNum[1] = RenameLogic_io::port_phyReleasedReg_t::regNum(in.port_phyReleasedReg_1);
      t.pushCount = t.releasePhyScalarReg[0] + t.releasePhyScalarReg[1];

      // RenameLogic.sv:238 -- normal WAT logs come from rename; recovery logs
      // come from the active list regardless of each lane's write enable.
      if (!t.inRecoveryRMT) {
        out.port_watWriteLogRegNum_0 = t.logDstReg[0];
        out.port_watWriteLogRegNum_1 = t.logDstReg[1];
      }
      else {
        out.port_watWriteLogRegNum_0 = RenameLogic_io::activeList_readData_t::logDstRegNum(t.alReadData[0]);
        out.port_watWriteLogRegNum_1 = RenameLogic_io::activeList_readData_t::logDstRegNum(t.alReadData[1]);
      }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 8 outputs:
    //   port_phyDstReg_1 port_rmtWriteReg port_rmtWriteReg_LogRegNum_0 port_rmtWriteReg_LogRegNum_1
    //   port_rmtWriteReg_PhyRegNum_0 port_rmtWriteReg_PhyRegNum_1 port_watWriteReg_0 port_watWriteReg_1
    //   inputs that become readable at this phase (2):
    //     port_updateRMT port_watWriteRegFromPipeReg
      // FreeList.sv:185 -- poppedData is serialized: a non-allocating lane does
      // not consume a read result, so lane 1 may use rv[0] rather than rv[1].
      t.popCount = 0;
      t.allocatePhyScalarReg[0] = (in.port_updateRMT & 1) && in.port_writeReg_0;
      t.allocatePhyScalarReg[1] = (in.port_updateRMT & 2) && in.port_writeReg_1;
      for (int i = 0; i < rsd_cfg::RENAME_WIDTH; ++i) {
        t.allocatedPhyScalarRegNum[i] = t.rv[t.popCount];
        if (t.allocatePhyScalarReg[i])
          ++t.popCount;
      }
      out.port_phyDstReg_1 = allocatedPhyRegNum(t.allocatedPhyScalarRegNum[1]);

      // RenameLogic.sv:192 -- normal rename writes take priority over recovery.
      uint8_t rmtWriteReg{};
      uint8_t rmtWritePhy[rsd_cfg::COMMIT_WIDTH]{};
      uint8_t rmtWriteLog[rsd_cfg::COMMIT_WIDTH]{};
      if (in.port_updateRMT) {
        for (int i = 0; i < rsd_cfg::RENAME_WIDTH; ++i) {
          rmtWriteReg |= t.allocatePhyScalarReg[i] << i;
          rmtWritePhy[i] = allocatedPhyRegNum(t.allocatedPhyScalarRegNum[i]);
          rmtWriteLog[i] = t.logDstReg[i];
        }
      }
      else if (t.inRecoveryRMT) {
        if (rsd_cfg::RECOVERY_FROM_RRMT) {
          rmtWriteReg = (1u << rsd_cfg::RENAME_WIDTH) - 1;
          rmtWritePhy[0] = in.port_retRMT_ReadReg_PhyRegNum_0;
          rmtWritePhy[1] = in.port_retRMT_ReadReg_PhyRegNum_1;
          for (int i = 0; i < rsd_cfg::RENAME_WIDTH; ++i)
            rmtWriteLog[i] = q.rmtRecoveryIndex + i;
        }
        else {
          for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
            if (i < in.activeList_popTailNum)
              rmtWriteReg |= 1u << i;
            rmtWritePhy[i] = RenameLogic_io::activeList_readData_t::phyPrevDstRegNum(t.alReadData[i]);
            rmtWriteLog[i] = RenameLogic_io::activeList_readData_t::logDstRegNum(t.alReadData[i]);
          }
        }
      }
      out.port_rmtWriteReg = rmtWriteReg;
      out.port_rmtWriteReg_PhyRegNum_0 = rmtWritePhy[0];
      out.port_rmtWriteReg_PhyRegNum_1 = rmtWritePhy[1];
      out.port_rmtWriteReg_LogRegNum_0 = rmtWriteLog[0];
      out.port_rmtWriteReg_LogRegNum_1 = rmtWriteLog[1];

      // RenameLogic.sv:238 -- WAT write valids use pipe registers normally and
      // active-list writeReg flags only for lanes included in popTailNum.
      if (!t.inRecoveryRMT) {
        out.port_watWriteReg_0 = in.port_watWriteRegFromPipeReg & 1;
        out.port_watWriteReg_1 = (in.port_watWriteRegFromPipeReg >> 1) & 1;
      }
      else {
        out.port_watWriteReg_0 = in.activeList_popTailNum > 0 &&
          RenameLogic_io::activeList_readData_t::writeReg(t.alReadData[0]);
        out.port_watWriteReg_1 = in.activeList_popTailNum > 1 &&
          RenameLogic_io::activeList_readData_t::writeReg(t.alReadData[1]);
      }
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 2 outputs:
    //   port_watWriteIssueQueuePtr_0 port_watWriteIssueQueuePtr_1
    //   inputs that become readable at this phase (2):
    //     port_watWriteIssueQueuePtrFromPipeReg_0 port_watWriteIssueQueuePtrFromPipeReg_1
      // RenameLogic.sv:238 -- these payload pointers are independent of WAT valid.
      if (!t.inRecoveryRMT) {
        out.port_watWriteIssueQueuePtr_0 = in.port_watWriteIssueQueuePtrFromPipeReg_0;
        out.port_watWriteIssueQueuePtr_1 = in.port_watWriteIssueQueuePtrFromPipeReg_1;
      }
      else {
        out.port_watWriteIssueQueuePtr_0 = RenameLogic_io::activeList_readData_t::prevDependIssueQueuePtr(t.alReadData[0]);
        out.port_watWriteIssueQueuePtr_1 = RenameLogic_io::activeList_readData_t::prevDependIssueQueuePtr(t.alReadData[1]);
      }
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
      // RenameLogic.sv:87 -- recovery counter and logical-register scan index.
      if (in.port_rst) {
        d.rmtRecoveryCount = 0;
        d.rmtRecoveryIndex = 0;
      }
      else if (in.recovery_toRecoveryPhase) {
        d.rmtRecoveryCount = rsd_cfg::LREG_NUM;
        d.rmtRecoveryIndex = 0;
      }
      else {
        d.rmtRecoveryCount = q.rmtRecoveryCount > rsd_cfg::COMMIT_WIDTH
          ? q.rmtRecoveryCount - rsd_cfg::COMMIT_WIDTH : 0;
        const int recoveryStep = rsd_cfg::RECOVERY_FROM_RRMT
          ? rsd_cfg::RENAME_WIDTH : rsd_cfg::COMMIT_WIDTH;
        d.rmtRecoveryIndex = (q.rmtRecoveryIndex + recoveryStep) & (rsd_cfg::LREG_NUM - 1);
      }

      // FreeList.sv:144 -- reset initialization has its own continuously running
      // index; it is not gated by rst, except for an explicit rstStart restart.
      if (in.port_rstStart)
        d.rstIndex = 0;
      else if (q.rstIndex >= rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM - rsd_cfg::COMMIT_WIDTH)
        d.rstIndex = 0;
      else
        d.rstIndex = q.rstIndex + rsd_cfg::COMMIT_WIDTH;

      // Queue.sv:216 -- reset restores a full list; otherwise apply compacted
      // releases and allocations simultaneously to tail, head, and count.
      if (in.port_rst) {
        d.regHead = 0;
        d.regTail = freeListIndex(rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM);
        d.regCount = rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM;
        for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
          const int wa = q.rstIndex + i;
          if (wa >= q.rstIndex && wa < rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM)
            d.freeList.at(wa) = wa;
        }
      }
      else {
        if (t.popCount)
          d.regHead = freeListIndex(q.regHead + t.popCount);
        if (t.pushCount)
          d.regTail = freeListIndex(q.regTail + t.pushCount);
        if (t.pushCount != t.popCount)
          d.regCount = q.regCount + t.pushCount - t.popCount;

        int pushed = 0;
        for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
          if (t.releasePhyScalarReg[i]) {
            d.freeList.at(freeListIndex(q.regTail + pushed)) = t.releasedPhyScalarRegNum[i];
            ++pushed;
          }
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
    ph_2(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<RenameLogic::In, RenameLogic_In> && std::is_same_v<RenameLogic::Out, RenameLogic_Out> && RenameLogic::kFrameV3, "RenameLogic: the generated frame was changed");
