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
      // MultiWidthFreeList and its MultiWidthQueuePointer. The RAM banks
      // can share one logical array because accesses are consecutive and bank-disjoint.
      template <int Size, int IndexWidth, int EntryWidth>
      struct FreeList {
          static constexpr int size = Size;
          static constexpr unsigned indexMask = (1u << IndexWidth) - 1;
          static constexpr unsigned countMask = (1u << (IndexWidth + 1)) - 1;
          rsd_cfg::uint_for_t<IndexWidth> headPtr{}, tailPtr{}, rstIndex{};
          rsd_cfg::uint_for_t<IndexWidth + 1> count{};
          llmcpp::DArr<rsd_cfg::uint_for_t<EntryWidth>, Size> freeList;
      };
      FreeList<rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM,
               rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM_BIT_WIDTH,
               rsd_cfg::PSCALAR_NUM_BIT_WIDTH> scalarFreeList;
      FreeList<rsd_cfg::SCALAR_FP_FREE_LIST_ENTRY_NUM,
               rsd_cfg::SCALAR_FP_FREE_LIST_ENTRY_NUM_BIT_WIDTH,
               rsd_cfg::PSCALAR_FP_NUM_BIT_WIDTH> scalarFPFreeList;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool inRecoveryRMT{};
      uint8_t allocatedPhyRegNum_0{};
      unsigned scalarPopCount{}, fpPopCount{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RenameLogic and its two MultiWidthFreeLists (queue pointers and banked RAMs).
    // state: unused retirement-map read addresses in active-list recovery mode.
    // ph_0: availability, first destination and WAT addresses; ph_1: second
    // destination and write controls; ph_2: WAT issue-queue pointers.
    // ph_next: clock the free-list RAMs, reset cursors and queue pointers.
    using LogDst = RenameLogic_io::port_logDstReg_t;
    using PhyDst = RenameLogic_io::port_phyDstReg_t;
    using Released = RenameLogic_io::port_phyReleasedReg_t;
    using AL = RenameLogic_io::activeList_readData_t;

    // RenameLogic.sv:137,167 / FreeList.sv:174: read the next entry of the
    // selected list even for a lane that does not actually allocate it.
    LLMCPP_HELPER uint8_t allocatedPhyRegNum(const Q& q, bool isFP, unsigned popCount) {
        uint8_t allocated = 0;
        const auto read = [popCount](const auto& list) {
            return list.freeList[(list.headPtr + popCount) % list.size];
        };
        PhyDst::set_isFP(allocated, isFP);
        PhyDst::set_regNum(allocated, isFP ? read(q.scalarFPFreeList) : read(q.scalarFreeList));
        return allocated;
    }

    // RenameLogic.sv:193: rename has priority over active-list rollback,
    // including when updateRMT is asserted for a lane that writes no register.
    LLMCPP_HELPER void rmtWriteControl(const In_1& in, const Tmp& t, Out_1& out, unsigned allocatePhyReg) {
        if (in.port_updateRMT) {
            out.port_rmtWriteReg = allocatePhyReg;
            out.port_rmtWriteReg_LogRegNum_0 = in.port_logDstReg_0;
            out.port_rmtWriteReg_LogRegNum_1 = in.port_logDstReg_1;
            out.port_rmtWriteReg_PhyRegNum_0 = t.allocatedPhyRegNum_0;
            out.port_rmtWriteReg_PhyRegNum_1 = out.port_phyDstReg_1;
        } else if (t.inRecoveryRMT) {
            const unsigned count = std::min<unsigned>(in.activeList_popTailNum, rsd_cfg::COMMIT_WIDTH);
            out.port_rmtWriteReg = (1u << count) - 1;
            out.port_rmtWriteReg_LogRegNum_0 = AL::logDstRegNum(in.activeList_readData_0);
            out.port_rmtWriteReg_LogRegNum_1 = AL::logDstRegNum(in.activeList_readData_1);
            out.port_rmtWriteReg_PhyRegNum_0 = AL::phyPrevDstRegNum(in.activeList_readData_0);
            out.port_rmtWriteReg_PhyRegNum_1 = AL::phyPrevDstRegNum(in.activeList_readData_1);
        } else {
            out.port_rmtWriteReg = 0;
            out.port_rmtWriteReg_LogRegNum_0 = 0;
            out.port_rmtWriteReg_LogRegNum_1 = 0;
            out.port_rmtWriteReg_PhyRegNum_0 = 0;
            out.port_rmtWriteReg_PhyRegNum_1 = 0;
        }
    }

    // FreeList.sv:145,160,194 / Queue.sv:230: reset fills one commit-width
    // group per edge; normal pushes compact the enabled releases at the tail.
    template <class List>
    LLMCPP_HELPER void advanceFreeList(const In& in, const List& list, List& next,
                                       unsigned popCount, bool isFP) {
        next.rstIndex = (in.port_rstStart || list.rstIndex >= List::size - rsd_cfg::COMMIT_WIDTH)
                            ? 0 : list.rstIndex + rsd_cfg::COMMIT_WIDTH;
        if (in.port_rst) {
            for (unsigned lane = 0; lane < rsd_cfg::COMMIT_WIDTH; ++lane) {
                const unsigned addr = list.rstIndex + lane;
                if (addr < List::size) next.freeList.at(addr) = addr;
            }
            next.headPtr = 0;
            next.tailPtr = List::size & List::indexMask;
            next.count = List::size;
            return;
        }

        unsigned pushCount = 0;
        const auto release = [&](bool enabled, auto phyReleasedReg) {
            if (enabled && Released::isFP(phyReleasedReg) == isFP) {
                const unsigned addr = (list.tailPtr + pushCount) % List::size;
                next.freeList.at(addr) = Released::regNum(phyReleasedReg);
                ++pushCount;
            }
        };
        release(in.port_releaseReg_0, in.port_phyReleasedReg_0);
        release(in.port_releaseReg_1, in.port_phyReleasedReg_1);
        if (pushCount) next.tailPtr = advancePointer<List>(list.tailPtr, pushCount);
        if (popCount) next.headPtr = advancePointer<List>(list.headPtr, popCount);
        if (pushCount != popCount) next.count = (list.count + pushCount - popCount) & List::countMask;
    }

    // Queue.sv:230,242: add at the RTL pointer width, then correct for size.
    template <class List>
    LLMCPP_HELPER unsigned advancePointer(unsigned ptr, unsigned count) {
        const unsigned sum = (ptr + count) & List::indexMask;
        return sum >= List::size ? sum - List::size : sum;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   port_retRMT_ReadReg_LogRegNum_0 port_retRMT_ReadReg_LogRegNum_1
    // RenameLogic.sv:83,126: the recovery cursor is unused when rolling back the active list.
    static_assert(!rsd_cfg::RECOVERY_FROM_RRMT, "This phase contract uses active-list recovery");
    out.port_retRMT_ReadReg_LogRegNum_0 = 0;
    out.port_retRMT_ReadReg_LogRegNum_1 = 0;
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
    // RenameLogic.sv:150: stall rename during rollback or when either list is short.
    t.inRecoveryRMT = in.recovery_inRecoveryAL;
    out.recovery_renameLogicRecoveryRMT = t.inRecoveryRMT;
    out.port_allocatable = !t.inRecoveryRMT &&
                           q.scalarFreeList.count >= rsd_cfg::RENAME_WIDTH &&
                           q.scalarFPFreeList.count >= rsd_cfg::RENAME_WIDTH;
    t.allocatedPhyRegNum_0 = allocatedPhyRegNum(q, LogDst::isFP(in.port_logDstReg_0), 0);
    out.port_phyDstReg_0 = t.allocatedPhyRegNum_0;

    // RenameLogic.sv:236: WAT addresses select the rollback entry or the new destination.
    out.port_watWriteLogRegNum_0 = t.inRecoveryRMT ? AL::logDstRegNum(in.activeList_readData_0)
                                                  : in.port_logDstReg_0;
    out.port_watWriteLogRegNum_1 = t.inRecoveryRMT ? AL::logDstRegNum(in.activeList_readData_1)
                                                  : in.port_logDstReg_1;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 8 outputs:
    //   port_phyDstReg_1 port_rmtWriteReg port_rmtWriteReg_LogRegNum_0 port_rmtWriteReg_LogRegNum_1
    //   port_rmtWriteReg_PhyRegNum_0 port_rmtWriteReg_PhyRegNum_1 port_watWriteReg_0 port_watWriteReg_1
    //   inputs that become readable at this phase (2):
    //     port_updateRMT port_watWriteRegFromPipeReg
    // RenameLogic.sv:167: lane 1 skips lane 0's allocation only on the same list.
    const unsigned allocatePhyReg = in.port_updateRMT & (in.port_writeReg_0 | (in.port_writeReg_1 << 1));
    const bool alloc0 = allocatePhyReg & 1;
    const bool alloc1 = allocatePhyReg & 2;
    const bool isFP0 = PhyDst::isFP(t.allocatedPhyRegNum_0);
    const bool isFP1 = LogDst::isFP(in.port_logDstReg_1);
    out.port_phyDstReg_1 = allocatedPhyRegNum(q, isFP1, alloc0 && isFP0 == isFP1);
    t.fpPopCount = (alloc0 && isFP0) + (alloc1 && isFP1);
    t.scalarPopCount = alloc0 + alloc1 - t.fpPopCount;
    rmtWriteControl(in, t, out, allocatePhyReg);

    // RenameLogic.sv:236: rollback WAT enables also require an entry that wrote a register.
    if (t.inRecoveryRMT) {
        out.port_watWriteReg_0 = in.activeList_popTailNum > 0 && AL::writeReg(in.activeList_readData_0);
        out.port_watWriteReg_1 = in.activeList_popTailNum > 1 && AL::writeReg(in.activeList_readData_1);
    } else {
        out.port_watWriteReg_0 = in.port_watWriteRegFromPipeReg & 1;
        out.port_watWriteReg_1 = (in.port_watWriteRegFromPipeReg >> 1) & 1;
    }
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 2 outputs:
    //   port_watWriteIssueQueuePtr_0 port_watWriteIssueQueuePtr_1
    //   inputs that become readable at this phase (2):
    //     port_watWriteIssueQueuePtrFromPipeReg_0 port_watWriteIssueQueuePtrFromPipeReg_1
    // RenameLogic.sv:236: pointers are driven even when the WAT write is disabled.
    out.port_watWriteIssueQueuePtr_0 = t.inRecoveryRMT ? AL::prevDependIssueQueuePtr(in.activeList_readData_0)
                                                       : in.port_watWriteIssueQueuePtrFromPipeReg_0;
    out.port_watWriteIssueQueuePtr_1 = t.inRecoveryRMT ? AL::prevDependIssueQueuePtr(in.activeList_readData_1)
                                                       : in.port_watWriteIssueQueuePtrFromPipeReg_1;
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    advanceFreeList(in, q.scalarFreeList, d.scalarFreeList, t.scalarPopCount, false);
    advanceFreeList(in, q.scalarFPFreeList, d.scalarFPFreeList, t.fpPopCount, true);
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
