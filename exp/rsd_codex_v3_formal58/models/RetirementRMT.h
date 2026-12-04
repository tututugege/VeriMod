// RetirementRMT model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module RetirementRMT, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/RetirementRMT_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/RetirementRMT_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/RetirementRMT_io.h"
struct RetirementRMT {
  using In = RetirementRMT_In; using Out = RetirementRMT_Out; using Care = RetirementRMT_Care; using Out_S = RetirementRMT_Out_S;
  using In_0 = RetirementRMT_In_0; using Out_0 = RetirementRMT_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      llmcpp::DArr<rsd_cfg::uint_for_t<rsd_cfg::RMT_ENTRY_BIT_SIZE>, rsd_cfg::RMT_ENTRY_NUM> regRMT;
      rsd_cfg::uint_for_t<rsd_cfg::LREG_NUM_BIT_WIDTH> rstWriteLogRegNum{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RetirementRMT and its distributed RAM: ph_0 reads the committed map,
    // and ph_next applies commit writes or advances reset initialization.
    using ReadLogReg = RetirementRMT_io::port_retRMT_ReadReg_LogRegNum_t;
    using ReadPhyReg = RetirementRMT_io::port_retRMT_ReadReg_PhyRegNum_t;
    using WritePhyReg = RetirementRMT_io::port_retRMT_WriteReg_PhyRegNum_t;

    // RenameLogic/RetirementRMT.sv:65 Combinational recovery read.
    LLMCPP_HELPER auto readMapping(const Q& q, rsd_cfg::uint_for_t<ReadLogReg::W> logRegNum) {
      rsd_cfg::uint_for_t<ReadPhyReg::W> phyRegNum{};
      ReadPhyReg::set_regNum(phyRegNum, q.regRMT[logRegNum]);
      ReadPhyReg::set_isFP(phyRegNum, ReadLogReg::isFP(logRegNum));
      return phyRegNum;
    }

    // RenameLogic/RetirementRMT.sv:90 Initial physical mapping above the free list.
    LLMCPP_HELPER auto resetMapping(const Q& q) {
      const auto logRegNum = q.rstWriteLogRegNum;
      const auto freeListSize = ReadLogReg::isFP(logRegNum)
          ? rsd_cfg::SCALAR_FP_FREE_LIST_ENTRY_NUM : rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM;
      return (ReadLogReg::regNum(logRegNum) + freeListSize) &
          ((uint64_t{1} << rsd_cfg::RMT_ENTRY_BIT_SIZE) - 1);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   port_retRMT_ReadReg_PhyRegNum_0 port_retRMT_ReadReg_PhyRegNum_1
    //   inputs that become readable at this phase (4):
    //     port_retRMT_ReadReg_LogRegNum_0 port_retRMT_ReadReg_LogRegNum_1 port_rst port_rstStart
    out.port_retRMT_ReadReg_PhyRegNum_0 = readMapping(q, in.port_retRMT_ReadReg_LogRegNum_0);
    out.port_retRMT_ReadReg_PhyRegNum_1 = readMapping(q, in.port_retRMT_ReadReg_LogRegNum_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // The reset write uses the address held before the clock edge.
    constexpr auto logRegMask = (uint64_t{1} << rsd_cfg::LREG_NUM_BIT_WIDTH) - 1;
    d.rstWriteLogRegNum = in.port_rstStart ? 0 : (q.rstWriteLogRegNum + 1) & logRegMask;
    if (in.port_rst) {
      d.regRMT.set(q.rstWriteLogRegNum, resetMapping(q));
    } else {
      const bool write0 = in.port_retRMT_WriteReg & 1;
      const bool write1 = in.port_retRMT_WriteReg & 2;
      const auto logReg0 = in.port_retRMT_WriteReg_LogRegNum_0;
      const auto logReg1 = in.port_retRMT_WriteReg_LogRegNum_1;
      // The later commit lane wins when both lanes update the same register.
      if (write0 && !(write1 && logReg0 == logReg1))
        d.regRMT.set(logReg0, WritePhyReg::regNum(in.port_retRMT_WriteReg_PhyRegNum_0));
      if (write1)
        d.regRMT.set(logReg1, WritePhyReg::regNum(in.port_retRMT_WriteReg_PhyRegNum_1));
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
static_assert(std::is_same_v<RetirementRMT::In, RetirementRMT_In> && std::is_same_v<RetirementRMT::Out, RetirementRMT_Out> && RetirementRMT::kFrameV3, "RetirementRMT: the generated frame was changed");
