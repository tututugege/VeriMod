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
      // RenameLogic/RMT.sv:35-63 -- integrated RMT/WAT and reset sequencer.
      struct RMT_Entry {
        uint8_t phyRegNum{};
        uint8_t regIssueQueuePtr{};
      };
      llmcpp::DArr<RMT_Entry, rsd_cfg::LREG_NUM> regRMT;
      llmcpp::DArr<uint8_t, rsd_cfg::COMMIT_WIDTH> rstWriteLogRegNum;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // Combinational rmtRV values, retained for the later bypass phases.
      uint8_t phySrcRegA[rsd_cfg::RENAME_WIDTH]{};
      uint8_t phySrcRegB[rsd_cfg::RENAME_WIDTH]{};
      uint8_t phySrcRegC[rsd_cfg::RENAME_WIDTH]{};
      uint8_t phyPrevDstReg[rsd_cfg::RENAME_WIDTH]{};
      uint8_t srcIssueQueuePtrRegA[rsd_cfg::RENAME_WIDTH]{};
      uint8_t srcIssueQueuePtrRegB[rsd_cfg::RENAME_WIDTH]{};
      uint8_t srcIssueQueuePtrRegC[rsd_cfg::RENAME_WIDTH]{};
      uint8_t prevDependIssueQueuePtr[rsd_cfg::RENAME_WIDTH]{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RenameLogic/RMT.sv and Primitives/RAM.sv: ph_0 reads the distributed table,
    // ph_1/ph_2 apply the physical-register/WAT read bypasses, and ph_next writes it.
    using PRegView = RMT_io::port_phySrcRegA_t;
    using LRegView = RMT_io::port_logSrcRegA_t;

    LLMCPP_HELPER uint8_t logSrcRegA(const In_0& in, int i) {
      return i == 0 ? in.port_logSrcRegA_0 : in.port_logSrcRegA_1;
    }
    LLMCPP_HELPER uint8_t logSrcRegB(const In_0& in, int i) {
      return i == 0 ? in.port_logSrcRegB_0 : in.port_logSrcRegB_1;
    }
    LLMCPP_HELPER uint8_t logSrcRegC(const In_0& in, int i) {
      return i == 0 ? in.port_logSrcRegC_0 : in.port_logSrcRegC_1;
    }
    LLMCPP_HELPER uint8_t logDstReg(const In_0& in, int i) {
      return i == 0 ? in.port_logDstReg_0 : in.port_logDstReg_1;
    }
    LLMCPP_HELPER uint8_t rmtWriteLogRegNum(const In_1& in, int i) {
      return i == 0 ? in.port_rmtWriteReg_LogRegNum_0 : in.port_rmtWriteReg_LogRegNum_1;
    }
    LLMCPP_HELPER uint8_t rmtWritePhyRegNum(const In_1& in, int i) {
      return i == 0 ? in.port_rmtWriteReg_PhyRegNum_0 : in.port_rmtWriteReg_PhyRegNum_1;
    }
    LLMCPP_HELPER uint8_t watWriteIssueQueuePtr(const In_2& in, int i) {
      return i == 0 ? in.port_watWriteIssueQueuePtr_0 : in.port_watWriteIssueQueuePtr_1;
    }

    // RenameLogic/RMT.sv:102-115 -- isFP comes from the logical operand;
    // only regNum is stored in the integrated table.
    LLMCPP_HELPER uint8_t makePhyRegNum(uint8_t logRegNum, uint8_t phyRegNum) {
      uint8_t value = 0;
      PRegView::set_isFP(value, LRegView::isFP(logRegNum));
      PRegView::set_regNum(value, phyRegNum);
      return value;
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
    // RenameLogic/RMT.sv:92-123 -- distributed-RAM reads are combinational.
    for (int i = 0; i < rsd_cfg::RENAME_WIDTH; ++i) {
      const uint8_t srcA = logSrcRegA(in, i);
      const uint8_t srcB = logSrcRegB(in, i);
      const uint8_t srcC = logSrcRegC(in, i);
      const uint8_t dst = logDstReg(in, i);
      const auto& entryA = q.regRMT[srcA];
      const auto& entryB = q.regRMT[srcB];
      const auto& entryC = q.regRMT[srcC];
      const auto& entryDst = q.regRMT[dst];

      t.phySrcRegA[i] = makePhyRegNum(srcA, entryA.phyRegNum);
      t.phySrcRegB[i] = makePhyRegNum(srcB, entryB.phyRegNum);
      t.phySrcRegC[i] = makePhyRegNum(srcC, entryC.phyRegNum);
      t.phyPrevDstReg[i] = makePhyRegNum(dst, entryDst.phyRegNum);
      t.srcIssueQueuePtrRegA[i] = entryA.regIssueQueuePtr;
      t.srcIssueQueuePtrRegB[i] = entryB.regIssueQueuePtr;
      t.srcIssueQueuePtrRegC[i] = entryC.regIssueQueuePtr;
      t.prevDependIssueQueuePtr[i] = entryDst.regIssueQueuePtr;

      if (i == 0) {
        out.port_phySrcRegA_0 = t.phySrcRegA[i];
        out.port_phySrcRegB_0 = t.phySrcRegB[i];
        out.port_phySrcRegC_0 = t.phySrcRegC[i];
        out.port_phyPrevDstReg_0 = t.phyPrevDstReg[i];
        out.port_srcIssueQueuePtrRegA_0 = t.srcIssueQueuePtrRegA[i];
        out.port_srcIssueQueuePtrRegB_0 = t.srcIssueQueuePtrRegB[i];
        out.port_srcIssueQueuePtrRegC_0 = t.srcIssueQueuePtrRegC[i];
        out.port_prevDependIssueQueuePtr_0 = t.prevDependIssueQueuePtr[i];
      }
    }
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 4 outputs:
    //   port_phyPrevDstReg_1 port_phySrcRegA_1 port_phySrcRegB_1 port_phySrcRegC_1
    //   inputs that become readable at this phase (7):
    //     port_rmtWriteReg port_rmtWriteReg_LogRegNum_0 port_rmtWriteReg_LogRegNum_1 port_rmtWriteReg_PhyRegNum_0
    //     port_rmtWriteReg_PhyRegNum_1 port_watWriteReg_0 port_watWriteReg_1
    // RenameLogic/RMT.sv:125-147 -- lane 1 has only preceding writer lane 0.
    out.port_phySrcRegA_1 = t.phySrcRegA[1];
    out.port_phySrcRegB_1 = t.phySrcRegB[1];
    out.port_phySrcRegC_1 = t.phySrcRegC[1];
    out.port_phyPrevDstReg_1 = t.phyPrevDstReg[1];
    if (in.port_rmtWriteReg & 1) {
      const uint8_t phyRegNum = PRegView::regNum(rmtWritePhyRegNum(in, 0));
      if (logSrcRegA(in, 1) == logDstReg(in, 0))
        PRegView::set_regNum(out.port_phySrcRegA_1, phyRegNum);
      if (logSrcRegB(in, 1) == logDstReg(in, 0))
        PRegView::set_regNum(out.port_phySrcRegB_1, phyRegNum);
      if (logSrcRegC(in, 1) == logDstReg(in, 0))
        PRegView::set_regNum(out.port_phySrcRegC_1, phyRegNum);
      if (logDstReg(in, 1) == logDstReg(in, 0))
        PRegView::set_regNum(out.port_phyPrevDstReg_1, phyRegNum);
    }
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 4 outputs:
    //   port_prevDependIssueQueuePtr_1 port_srcIssueQueuePtrRegA_1 port_srcIssueQueuePtrRegB_1
    //   port_srcIssueQueuePtrRegC_1
    //   inputs that become readable at this phase (2):
    //     port_watWriteIssueQueuePtr_0 port_watWriteIssueQueuePtr_1
    // RenameLogic/RMT.sv:125-147 -- the WAT half of the same read bypass.
    out.port_srcIssueQueuePtrRegA_1 = t.srcIssueQueuePtrRegA[1];
    out.port_srcIssueQueuePtrRegB_1 = t.srcIssueQueuePtrRegB[1];
    out.port_srcIssueQueuePtrRegC_1 = t.srcIssueQueuePtrRegC[1];
    out.port_prevDependIssueQueuePtr_1 = t.prevDependIssueQueuePtr[1];
    if (in.port_rmtWriteReg & 1) {
      const uint8_t issueQueuePtr = watWriteIssueQueuePtr(in, 0);
      if (logSrcRegA(in, 1) == logDstReg(in, 0))
        out.port_srcIssueQueuePtrRegA_1 = issueQueuePtr;
      if (logSrcRegB(in, 1) == logDstReg(in, 0))
        out.port_srcIssueQueuePtrRegB_1 = issueQueuePtr;
      if (logSrcRegC(in, 1) == logDstReg(in, 0))
        out.port_srcIssueQueuePtrRegC_1 = issueQueuePtr;
      if (logDstReg(in, 1) == logDstReg(in, 0))
        out.port_prevDependIssueQueuePtr_1 = issueQueuePtr;
    }
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // RenameLogic/RMT.sv:165-175 -- free-running packed logical-register counters.
    for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
      if (in.port_rstStart)
        d.rstWriteLogRegNum.at(i) = 0;
      else
        d.rstWriteLogRegNum.at(i) =
          (q.rstWriteLogRegNum[i] + 1) % (1 << rsd_cfg::LREG_NUM_BIT_WIDTH);
    }

    // RenameLogic/RMT.sv:65-90,177-195 -- reset initialization or renamed writes.
    if (in.port_rst) {
      const uint8_t wa = q.rstWriteLogRegNum[0];
      auto& entry = d.regRMT.at(wa);
      entry.phyRegNum = LRegView::regNum(wa) +
        (LRegView::isFP(wa) ? rsd_cfg::SCALAR_FP_FREE_LIST_ENTRY_NUM
                            : rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM);
      entry.regIssueQueuePtr = 0;
    }
    else {
      bool rmtWE[rsd_cfg::COMMIT_WIDTH]{};
      uint8_t rmtWA[rsd_cfg::COMMIT_WIDTH]{};
      for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
        rmtWE[i] = (in.port_rmtWriteReg >> i) & 1;
        rmtWA[i] = rmtWriteLogRegNum(in, i);
        // A later write to the same logical register supersedes an earlier one.
        for (int j = 0; j < i; ++j)
          if (rmtWE[i] && rmtWA[i] == rmtWA[j])
            rmtWE[j] = false;
      }
      for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
        if (rmtWE[i]) {
          auto& entry = d.regRMT.at(rmtWA[i]);
          entry.phyRegNum = PRegView::regNum(rmtWritePhyRegNum(in, i));
          entry.regIssueQueuePtr = watWriteIssueQueuePtr(in, i);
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
static_assert(std::is_same_v<RMT::In, RMT_In> && std::is_same_v<RMT::Out, RMT_Out> && RMT::kFrameV3, "RMT: the generated frame was changed");
