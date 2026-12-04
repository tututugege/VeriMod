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
      template <unsigned Size, unsigned IndexBits, unsigned RegBits>
      struct FreeList {
        static constexpr unsigned PointerMask = (1u << IndexBits) - 1;
        static constexpr unsigned CountMask = (1u << (IndexBits + 1)) - 1;
        llmcpp::DArr<rsd_cfg::uint_for_t<RegBits>, Size> entries;
        unsigned head{}, tail{}, count{}, rstIndex{};
      };
      FreeList<rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM, rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM_BIT_WIDTH,
               rsd_cfg::PSCALAR_NUM_BIT_WIDTH> scalarFreeList;
      FreeList<rsd_cfg::SCALAR_FP_FREE_LIST_ENTRY_NUM, rsd_cfg::SCALAR_FP_FREE_LIST_ENTRY_NUM_BIT_WIDTH,
               rsd_cfg::PSCALAR_FP_NUM_BIT_WIDTH> scalarFPFreeList;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      unsigned phyDstReg0{};
      bool dstIsFP0{}, dstIsFP1{}, inRecoveryRMT{};
      unsigned rmtWriteReg{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RenameLogic, MultiWidthFreeList, and MultiWidthQueuePointer. State emits the
    // retirement-map addresses, phase 0 selects recovery and lane 0's destination,
    // phase 1 handles allocation and write controls, and phase 2 selects WAT pointers.
    using LogReg = RenameLogic_io::port_logDstReg_t;
    using PhyReg = RenameLogic_io::port_phyDstReg_t;
    using ActiveEntry = RenameLogic_io::activeList_readData_t;

    // RenameLogic/RenameLogic.sv:132 Pack the destination from the selected free list.
    LLMCPP_HELPER unsigned allocatedReg(const Q& q, bool isFP, unsigned earlierPops) {
      unsigned result = 0;
      PhyReg::set_isFP(result, isFP);
      PhyReg::set_regNum(result, isFP
        ? q.scalarFPFreeList.entries[(q.scalarFPFreeList.head + earlierPops) % rsd_cfg::SCALAR_FP_FREE_LIST_ENTRY_NUM]
        : q.scalarFreeList.entries[(q.scalarFreeList.head + earlierPops) % rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM]);
      return result;
    }

    // Primitives/FreeList.sv:145 Sweep the RAM during reset and pack enabled releases.
    // Primitives/Queue.sv:217 Advance the pointers and occupancy at the clock edge.
    template <unsigned Size, unsigned IndexBits, unsigned RegBits>
    LLMCPP_HELPER void advanceFreeList(const Q::FreeList<Size, IndexBits, RegBits>& q,
                                      Q::FreeList<Size, IndexBits, RegBits>& d,
                                      bool rst, bool rstStart, unsigned pops,
                                      bool push0, unsigned reg0, bool push1, unsigned reg1) {
      using List = Q::FreeList<Size, IndexBits, RegBits>;
      constexpr unsigned PushWidth = rsd_cfg::COMMIT_WIDTH;
      d.rstIndex = rstStart || q.rstIndex >= Size - PushWidth ? 0 : q.rstIndex + PushWidth;
      if (rst) {
        d.head = 0;
        d.tail = Size & List::PointerMask;
        d.count = Size;
        for (unsigned lane = 0; lane < PushWidth; ++lane) {
          const unsigned index = q.rstIndex + lane;
          if (index < Size)
            d.entries.set(index, index);
        }
      } else {
        if (push0)
          d.entries.set(q.tail % Size, reg0);
        if (push1)
          d.entries.set((q.tail + push0) % Size, reg1);
        const unsigned pushes = push0 + push1;
        d.head = ((q.head + pops) & List::PointerMask) % Size;
        d.tail = ((q.tail + pushes) & List::PointerMask) % Size;
        d.count = (q.count + pushes - pops) & List::CountMask;
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 2 outputs:
    //   port_retRMT_ReadReg_LogRegNum_0 port_retRMT_ReadReg_LogRegNum_1
    // This configuration restores the rename map from the active list.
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
    t.inRecoveryRMT = in.recovery_inRecoveryAL;
    out.recovery_renameLogicRecoveryRMT = t.inRecoveryRMT;
    out.port_allocatable = !t.inRecoveryRMT &&
      q.scalarFreeList.count >= rsd_cfg::RENAME_WIDTH &&
      q.scalarFPFreeList.count >= rsd_cfg::RENAME_WIDTH;

    t.dstIsFP0 = LogReg::isFP(in.port_logDstReg_0);
    t.dstIsFP1 = LogReg::isFP(in.port_logDstReg_1);
    t.phyDstReg0 = allocatedReg(q, t.dstIsFP0, 0);
    out.port_phyDstReg_0 = t.phyDstReg0;
    out.port_watWriteLogRegNum_0 = t.inRecoveryRMT
      ? ActiveEntry::logDstRegNum(in.activeList_readData_0) : in.port_logDstReg_0;
    out.port_watWriteLogRegNum_1 = t.inRecoveryRMT
      ? ActiveEntry::logDstRegNum(in.activeList_readData_1) : in.port_logDstReg_1;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 8 outputs:
    //   port_phyDstReg_1 port_rmtWriteReg port_rmtWriteReg_LogRegNum_0 port_rmtWriteReg_LogRegNum_1
    //   port_rmtWriteReg_PhyRegNum_0 port_rmtWriteReg_PhyRegNum_1 port_watWriteReg_0 port_watWriteReg_1
    //   inputs that become readable at this phase (2):
    //     port_updateRMT port_watWriteRegFromPipeReg
    t.rmtWriteReg = in.port_updateRMT & (in.port_writeReg_0 | (in.port_writeReg_1 << 1));
    const bool popBeforeLane1 = (t.rmtWriteReg & 1) && t.dstIsFP0 == t.dstIsFP1;
    out.port_phyDstReg_1 = allocatedReg(q, t.dstIsFP1, popBeforeLane1);

    const bool recover0 = t.inRecoveryRMT && in.activeList_popTailNum > 0;
    const bool recover1 = t.inRecoveryRMT && in.activeList_popTailNum > 1;
    out.port_rmtWriteReg = 0;
    out.port_rmtWriteReg_LogRegNum_0 = 0;
    out.port_rmtWriteReg_LogRegNum_1 = 0;
    out.port_rmtWriteReg_PhyRegNum_0 = 0;
    out.port_rmtWriteReg_PhyRegNum_1 = 0;
    if (in.port_updateRMT) {
      out.port_rmtWriteReg = t.rmtWriteReg;
      out.port_rmtWriteReg_LogRegNum_0 = in.port_logDstReg_0;
      out.port_rmtWriteReg_LogRegNum_1 = in.port_logDstReg_1;
      out.port_rmtWriteReg_PhyRegNum_0 = t.phyDstReg0;
      out.port_rmtWriteReg_PhyRegNum_1 = out.port_phyDstReg_1;
    } else if (t.inRecoveryRMT) {
      out.port_rmtWriteReg = recover0 | (recover1 << 1);
      out.port_rmtWriteReg_LogRegNum_0 = ActiveEntry::logDstRegNum(in.activeList_readData_0);
      out.port_rmtWriteReg_LogRegNum_1 = ActiveEntry::logDstRegNum(in.activeList_readData_1);
      out.port_rmtWriteReg_PhyRegNum_0 = ActiveEntry::phyPrevDstRegNum(in.activeList_readData_0);
      out.port_rmtWriteReg_PhyRegNum_1 = ActiveEntry::phyPrevDstRegNum(in.activeList_readData_1);
    }

    out.port_watWriteReg_0 = t.inRecoveryRMT
      ? recover0 && ActiveEntry::writeReg(in.activeList_readData_0) : in.port_watWriteRegFromPipeReg & 1;
    out.port_watWriteReg_1 = t.inRecoveryRMT
      ? recover1 && ActiveEntry::writeReg(in.activeList_readData_1) : (in.port_watWriteRegFromPipeReg >> 1) & 1;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 2 outputs:
    //   port_watWriteIssueQueuePtr_0 port_watWriteIssueQueuePtr_1
    //   inputs that become readable at this phase (2):
    //     port_watWriteIssueQueuePtrFromPipeReg_0 port_watWriteIssueQueuePtrFromPipeReg_1
    out.port_watWriteIssueQueuePtr_0 = t.inRecoveryRMT
      ? ActiveEntry::prevDependIssueQueuePtr(in.activeList_readData_0) : in.port_watWriteIssueQueuePtrFromPipeReg_0;
    out.port_watWriteIssueQueuePtr_1 = t.inRecoveryRMT
      ? ActiveEntry::prevDependIssueQueuePtr(in.activeList_readData_1) : in.port_watWriteIssueQueuePtrFromPipeReg_1;
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    using ReleasedReg = RenameLogic_io::port_phyReleasedReg_t;
    const bool releaseIsFP0 = ReleasedReg::isFP(in.port_phyReleasedReg_0);
    const bool releaseIsFP1 = ReleasedReg::isFP(in.port_phyReleasedReg_1);
    const unsigned releasedReg0 = ReleasedReg::regNum(in.port_phyReleasedReg_0);
    const unsigned releasedReg1 = ReleasedReg::regNum(in.port_phyReleasedReg_1);
    const bool pop0 = t.rmtWriteReg & 1;
    const bool pop1 = t.rmtWriteReg & 2;
    advanceFreeList(q.scalarFreeList, d.scalarFreeList, in.port_rst, in.port_rstStart,
                    (pop0 && !t.dstIsFP0) + (pop1 && !t.dstIsFP1),
                    in.port_releaseReg_0 && !releaseIsFP0, releasedReg0,
                    in.port_releaseReg_1 && !releaseIsFP1, releasedReg1);
    advanceFreeList(q.scalarFPFreeList, d.scalarFPFreeList, in.port_rst, in.port_rstStart,
                    (pop0 && t.dstIsFP0) + (pop1 && t.dstIsFP1),
                    in.port_releaseReg_0 && releaseIsFP0, releasedReg0,
                    in.port_releaseReg_1 && releaseIsFP1, releasedReg1);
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
