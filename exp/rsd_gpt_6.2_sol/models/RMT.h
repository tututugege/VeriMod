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
      struct RMT_Entry {
        rsd_cfg::uint_for_t<rsd_cfg::RMT_ENTRY_BIT_SIZE> phyRegNum{};
        rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM_BIT_WIDTH> regIssueQueuePtr{};
      };
      llmcpp::DArr<RMT_Entry, rsd_cfg::LREG_NUM> regRMT;
      // The RTL reset address counters always advance in lockstep.
      rsd_cfg::uint_for_t<rsd_cfg::LREG_NUM_BIT_WIDTH> rstWriteLogRegNum{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      enum Operand { SrcA, SrcB, Dst, SrcC };
      bool writeToReadBypass[rsd_cfg::RMT_REG_OPERAND_NUM]{};
      rsd_cfg::uint_for_t<rsd_cfg::RMT_ENTRY_BIT_SIZE> writePhyRegNum0{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RMT and its distributed RAM: phase 0 reads lane 0, phase 1 forwards
    // physical register numbers for lane 1, phase 2 forwards its wakeup pointers.
    using LogReg = rsd::pk::LRegNumPath;
    using PhyReg = rsd::pk::PRegNumPath;

    // RenameLogic/RMT.sv:66 Table writes; the youngest enabled writer wins.
    LLMCPP_HELPER void writeRMT(const In& in, const Tmp& t, D& d) {
      const auto addr0 = in.port_rmtWriteReg_LogRegNum_0;
      const auto addr1 = in.port_rmtWriteReg_LogRegNum_1;
      const auto we0 = sv::bits(in.port_rmtWriteReg, 0, 1);
      const auto we1 = sv::bits(in.port_rmtWriteReg, 1, 1);
      if (we0 && !(we1 && addr0 == addr1)) {
        d.regRMT.at(addr0) = {t.writePhyRegNum0, in.port_watWriteIssueQueuePtr_0};
      }
      if (we1) {
        using WritePhyReg = RMT_io::port_rmtWriteReg_PhyRegNum_t;
        d.regRMT.at(addr1) = {WritePhyReg::regNum(in.port_rmtWriteReg_PhyRegNum_1),
                             in.port_watWriteIssueQueuePtr_1};
      }
    }

    // RenameLogic/RMT.sv:92 Reads preserve the logical operand's register class.
    LLMCPP_HELPER auto physicalReg(uint64_t logReg, uint64_t phyRegNum) {
      rsd_cfg::uint_for_t<PhyReg::W> phyReg{};
      PhyReg::set_isFP(phyReg, LogReg::isFP(logReg));
      PhyReg::set_regNum(phyReg, phyRegNum);
      return phyReg;
    }

    // RenameLogic/RMT.sv:125 Lane 1 bypass compares the earlier lane's logical
    // destination, not the RAM write address. It uses the raw port enable.
    LLMCPP_HELPER void writeToReadBypass(const In_1& in, Tmp& t) {
      using WritePhyReg = RMT_io::port_rmtWriteReg_PhyRegNum_t;
      t.writePhyRegNum0 = WritePhyReg::regNum(in.port_rmtWriteReg_PhyRegNum_0);
      const bool we0 = sv::bits(in.port_rmtWriteReg, 0, 1);
      const auto dst0 = in.port_logDstReg_0;
      t.writeToReadBypass[Tmp::SrcA] = we0 && in.port_logSrcRegA_1 == dst0;
      t.writeToReadBypass[Tmp::SrcB] = we0 && in.port_logSrcRegB_1 == dst0;
      t.writeToReadBypass[Tmp::Dst] = we0 && in.port_logDstReg_1 == dst0;
      t.writeToReadBypass[Tmp::SrcC] = we0 && in.port_logSrcRegC_1 == dst0;
    }

    // RenameLogic/RMT.sv:165 Reset writes one identity mapping per cycle, using
    // the old counter value and physical registers beyond the free-list range.
    LLMCPP_HELPER void initializeRMT(const In& in, const Q& q, D& d) {
      const auto addr = q.rstWriteLogRegNum;
      d.rstWriteLogRegNum = in.port_rstStart ? 0 : sv::bits(addr + 1u, 0, LogReg::W);
      if (in.port_rst) {
        const auto freeListSize = LogReg::isFP(addr) ? rsd_cfg::SCALAR_FP_FREE_LIST_ENTRY_NUM
                                                     : rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM;
        auto& entry = d.regRMT.at(addr);
        entry.phyRegNum = sv::bits(LogReg::regNum(addr) + freeListSize, 0, rsd_cfg::RMT_ENTRY_BIT_SIZE);
        entry.regIssueQueuePtr = 0;
      }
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
    const auto& dst = q.regRMT[in.port_logDstReg_0];
    const auto& srcC = q.regRMT[in.port_logSrcRegC_0];
    out.port_phySrcRegA_0 = physicalReg(in.port_logSrcRegA_0, srcA.phyRegNum);
    out.port_phySrcRegB_0 = physicalReg(in.port_logSrcRegB_0, srcB.phyRegNum);
    out.port_phyPrevDstReg_0 = physicalReg(in.port_logDstReg_0, dst.phyRegNum);
    out.port_phySrcRegC_0 = physicalReg(in.port_logSrcRegC_0, srcC.phyRegNum);
    out.port_srcIssueQueuePtrRegA_0 = srcA.regIssueQueuePtr;
    out.port_srcIssueQueuePtrRegB_0 = srcB.regIssueQueuePtr;
    out.port_prevDependIssueQueuePtr_0 = dst.regIssueQueuePtr;
    out.port_srcIssueQueuePtrRegC_0 = srcC.regIssueQueuePtr;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 4 outputs:
    //   port_phyPrevDstReg_1 port_phySrcRegA_1 port_phySrcRegB_1 port_phySrcRegC_1
    //   inputs that become readable at this phase (7):
    //     port_rmtWriteReg port_rmtWriteReg_LogRegNum_0 port_rmtWriteReg_LogRegNum_1 port_rmtWriteReg_PhyRegNum_0
    //     port_rmtWriteReg_PhyRegNum_1 port_watWriteReg_0 port_watWriteReg_1
    writeToReadBypass(in, t);
    const auto phyReg = [&](auto logReg, Tmp::Operand operand) {
      return physicalReg(logReg, t.writeToReadBypass[operand] ? t.writePhyRegNum0
                                                             : q.regRMT[logReg].phyRegNum);
    };
    out.port_phySrcRegA_1 = phyReg(in.port_logSrcRegA_1, Tmp::SrcA);
    out.port_phySrcRegB_1 = phyReg(in.port_logSrcRegB_1, Tmp::SrcB);
    out.port_phyPrevDstReg_1 = phyReg(in.port_logDstReg_1, Tmp::Dst);
    out.port_phySrcRegC_1 = phyReg(in.port_logSrcRegC_1, Tmp::SrcC);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 4 outputs:
    //   port_prevDependIssueQueuePtr_1 port_srcIssueQueuePtrRegA_1 port_srcIssueQueuePtrRegB_1
    //   port_srcIssueQueuePtrRegC_1
    //   inputs that become readable at this phase (2):
    //     port_watWriteIssueQueuePtr_0 port_watWriteIssueQueuePtr_1
    const auto issueQueuePtr = [&](auto logReg, Tmp::Operand operand) {
      return t.writeToReadBypass[operand] ? in.port_watWriteIssueQueuePtr_0
                                         : q.regRMT[logReg].regIssueQueuePtr;
    };
    out.port_srcIssueQueuePtrRegA_1 = issueQueuePtr(in.port_logSrcRegA_1, Tmp::SrcA);
    out.port_srcIssueQueuePtrRegB_1 = issueQueuePtr(in.port_logSrcRegB_1, Tmp::SrcB);
    out.port_prevDependIssueQueuePtr_1 = issueQueuePtr(in.port_logDstReg_1, Tmp::Dst);
    out.port_srcIssueQueuePtrRegC_1 = issueQueuePtr(in.port_logSrcRegC_1, Tmp::SrcC);
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    initializeRMT(in, q, d);
    if (!in.port_rst) writeRMT(in, t, d);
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
