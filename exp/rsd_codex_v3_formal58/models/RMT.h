// RMT model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module RMT, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/RMT_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/RMT_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/RMT_io.h"
struct RMT {
  using In = RMT_In; using Out = RMT_Out; using Care = RMT_Care; using Out_S = RMT_Out_S;
  using In_0 = RMT_In_0; using Out_0 = RMT_Out_0;
  using In_1 = RMT_In_1; using Out_1 = RMT_Out_1;
  using In_2 = RMT_In_2; using Out_2 = RMT_Out_2;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using LogReg = rsd_cfg::uint_for_t<rsd_cfg::LREG_NUM_BIT_WIDTH>;
      using PhyReg = rsd_cfg::uint_for_t<rsd_cfg::RMT_ENTRY_BIT_SIZE>;
      using QueuePtr = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM_BIT_WIDTH>;
      struct RMT_Entry {
        PhyReg phyRegNum{};
        QueuePtr regIssueQueuePtr{};
      };
      llmcpp::DArr<RMT_Entry, rsd_cfg::LREG_NUM> regRMT;
      LogReg rstWriteLogRegNum{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      struct WakeupRead {
        Q::QueuePtr regIssueQueuePtr{};
        bool bypass{};
      };
      WakeupRead srcA, srcB, prevDst, srcC;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RMT and its distributed RAM. Phase 0 reads lane 0, phase 1 resolves
    // lane 1 physical registers, and phase 2 resolves lane 1 wakeup pointers.

    // RenameLogic/RMT.sv:113 Preserve the logical operand's register file.
    LLMCPP_HELPER auto physicalRegister(Q::LogReg logReg, Q::PhyReg regNum) {
      decltype(Out_0::port_phySrcRegA_0) result{};
      RMT_io::port_phySrcRegA_t::set_isFP(result, RMT_io::port_logSrcRegA_t::isFP(logReg));
      RMT_io::port_phySrcRegA_t::set_regNum(result, regNum);
      return result;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 8 outputs:
    //   port_phyPrevDstReg_0 port_phySrcRegA_0 port_phySrcRegB_0 port_phySrcRegC_0 port_prevDependIssueQueuePtr_0
    //   port_srcIssueQueuePtrRegA_0 port_srcIssueQueuePtrRegB_0 port_srcIssueQueuePtrRegC_0
    //   inputs that become readable at this phase (12):
    //     port_logDstReg_0 port_logDstReg_1 port_logSrcRegA_0 port_logSrcRegA_1 port_logSrcRegB_0 port_logSrcRegB_1
    //     port_logSrcRegC_0 port_logSrcRegC_1 port_rst port_rstStart port_watWriteLogRegNum_0
    //     port_watWriteLogRegNum_1
    const auto& srcA = q.regRMT[in.port_logSrcRegA_0];
    const auto& srcB = q.regRMT[in.port_logSrcRegB_0];
    const auto& prevDst = q.regRMT[in.port_logDstReg_0];
    const auto& srcC = q.regRMT[in.port_logSrcRegC_0];
    out.port_phySrcRegA_0 = physicalRegister(in.port_logSrcRegA_0, srcA.phyRegNum);
    out.port_phySrcRegB_0 = physicalRegister(in.port_logSrcRegB_0, srcB.phyRegNum);
    out.port_phyPrevDstReg_0 = physicalRegister(in.port_logDstReg_0, prevDst.phyRegNum);
    out.port_phySrcRegC_0 = physicalRegister(in.port_logSrcRegC_0, srcC.phyRegNum);
    out.port_srcIssueQueuePtrRegA_0 = srcA.regIssueQueuePtr;
    out.port_srcIssueQueuePtrRegB_0 = srcB.regIssueQueuePtr;
    out.port_prevDependIssueQueuePtr_0 = prevDst.regIssueQueuePtr;
    out.port_srcIssueQueuePtrRegC_0 = srcC.regIssueQueuePtr;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 4 outputs:
    //   port_phyPrevDstReg_1 port_phySrcRegA_1 port_phySrcRegB_1 port_phySrcRegC_1
    //   inputs that become readable at this phase (7):
    //     port_rmtWriteReg port_rmtWriteReg_LogRegNum_0 port_rmtWriteReg_LogRegNum_1 port_rmtWriteReg_PhyRegNum_0
    //     port_rmtWriteReg_PhyRegNum_1 port_watWriteReg_0 port_watWriteReg_1
    const bool writeLane0 = in.port_rmtWriteReg & 1u;
    const auto writePhyReg =
        RMT_io::port_rmtWriteReg_PhyRegNum_t::regNum(in.port_rmtWriteReg_PhyRegNum_0);
    const auto read = [&](Q::LogReg logReg, Tmp::WakeupRead& wakeup) {
      const auto& entry = q.regRMT[logReg];
      wakeup = {entry.regIssueQueuePtr, writeLane0 && logReg == in.port_logDstReg_0};
      return physicalRegister(logReg, wakeup.bypass ? writePhyReg : entry.phyRegNum);
    };
    out.port_phySrcRegA_1 = read(in.port_logSrcRegA_1, t.srcA);
    out.port_phySrcRegB_1 = read(in.port_logSrcRegB_1, t.srcB);
    out.port_phyPrevDstReg_1 = read(in.port_logDstReg_1, t.prevDst);
    out.port_phySrcRegC_1 = read(in.port_logSrcRegC_1, t.srcC);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 4 outputs:
    //   port_prevDependIssueQueuePtr_1 port_srcIssueQueuePtrRegA_1 port_srcIssueQueuePtrRegB_1
    //   port_srcIssueQueuePtrRegC_1
    //   inputs that become readable at this phase (2):
    //     port_watWriteIssueQueuePtr_0 port_watWriteIssueQueuePtr_1
    const auto read = [&](const Tmp::WakeupRead& wakeup) {
      return wakeup.bypass ? in.port_watWriteIssueQueuePtr_0 : wakeup.regIssueQueuePtr;
    };
    out.port_srcIssueQueuePtrRegA_1 = read(t.srcA);
    out.port_srcIssueQueuePtrRegB_1 = read(t.srcB);
    out.port_prevDependIssueQueuePtr_1 = read(t.prevDst);
    out.port_srcIssueQueuePtrRegC_1 = read(t.srcC);
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const auto resetAddress = q.rstWriteLogRegNum;
    d.rstWriteLogRegNum = in.port_rstStart ? 0 : (resetAddress + 1) % rsd_cfg::LREG_NUM;
    if (in.port_rst) {
      const auto freeListSize = RMT_io::port_logDstReg_t::isFP(resetAddress)
          ? rsd_cfg::SCALAR_FP_FREE_LIST_ENTRY_NUM : rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM;
      const Q::PhyReg resetPhyReg =
          (RMT_io::port_logDstReg_t::regNum(resetAddress) + freeListSize)
          & ((1ull << rsd_cfg::RMT_ENTRY_BIT_SIZE) - 1);
      d.regRMT.set(resetAddress, {resetPhyReg, 0});
      return;
    }

    const Q::LogReg writeAddress[rsd_cfg::COMMIT_WIDTH] = {
        in.port_rmtWriteReg_LogRegNum_0, in.port_rmtWriteReg_LogRegNum_1};
    const bool writeLane1 = in.port_rmtWriteReg & 2u;
    // A later enabled write to the same logical register takes priority.
    if ((in.port_rmtWriteReg & 1u) && !(writeLane1 && writeAddress[0] == writeAddress[1])) {
      d.regRMT.set(writeAddress[0], {
          RMT_io::port_rmtWriteReg_PhyRegNum_t::regNum(in.port_rmtWriteReg_PhyRegNum_0),
          in.port_watWriteIssueQueuePtr_0});
    }
    if (writeLane1) {
      d.regRMT.set(writeAddress[1], {
          RMT_io::port_rmtWriteReg_PhyRegNum_t::regNum(in.port_rmtWriteReg_PhyRegNum_1),
          in.port_watWriteIssueQueuePtr_1});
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
static_assert(std::is_same_v<RMT::In, RMT_In> && std::is_same_v<RMT::Out, RMT_Out> && RMT::kFrameV3, "RMT: the generated frame was changed");
