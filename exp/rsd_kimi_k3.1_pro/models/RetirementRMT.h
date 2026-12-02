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
      // DistributedMultiPortRAM storage; each entry is the physical regNum only.
      using RMTEntry = rsd_cfg::uint_for_t<rsd_cfg::RMT_ENTRY_BIT_SIZE>;
      using ResetIndex = rsd_cfg::uint_for_t<rsd_cfg::RMT_INDEX_BIT_SIZE>;
      llmcpp::DArr<RMTEntry, rsd_cfg::RMT_ENTRY_NUM> regRMT{};

      // All rstWriteLogRegNum lanes have identical initial values and updates,
      // so one packed LRegNumPath represents the initialization sequencer.
      ResetIndex rstWriteLogRegNum{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
      // RenameLogic/RetirementRMT.sv and Primitives/RAM.sv model the retirement
      // map's asynchronous reads, arbitrated synchronous writes, and reset scan.
      // ph_0 performs the distributed-RAM reads; ph_next clocks the RAM and scan.

      // RetirementRMT.sv:65 -- return regNum from regRMT and isFP from the read
      // address.  Retirement recovery deliberately has no same-cycle bypass.
      LLMCPP_HELPER Q::RMTEntry readPhyRegNum(const Q& q, Q::ResetIndex readLogRegNum) {
        using LogRegNum = RetirementRMT_io::port_retRMT_ReadReg_LogRegNum_t;
        using PhyRegNum = RetirementRMT_io::port_retRMT_ReadReg_PhyRegNum_t;
        uint8_t value{};
        PhyRegNum::set_regNum(value, q.regRMT[readLogRegNum]);
        PhyRegNum::set_isFP(value, LogRegNum::isFP(readLogRegNum));
        return value;
      }

      // RetirementRMT.sv:90 -- initial physical numbers follow the free lists.
      LLMCPP_HELPER Q::RMTEntry rstWritePhyRegNum(Q::ResetIndex logRegNum) {
        using LogRegNum = RetirementRMT_io::port_retRMT_ReadReg_LogRegNum_t;
        const auto freeListBase = LogRegNum::isFP(logRegNum)
            ? rsd_cfg::SCALAR_FP_FREE_LIST_ENTRY_NUM
            : rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM;
        return sv::bits(LogRegNum::regNum(logRegNum) + freeListBase,
                        0, rsd_cfg::RMT_ENTRY_BIT_SIZE);
      }

      // RetirementRMT.sv:42 -- reset writes one scanned entry per cycle; normal
      // writes suppress every older lane duplicated by a later enabled lane.
      LLMCPP_HELPER void writeRegRMT(const In& in, const Q& q, D& d) {
        if (in.port_rst) {
          d.regRMT.at(q.rstWriteLogRegNum) = rstWritePhyRegNum(q.rstWriteLogRegNum);
          return;
        }

        using PhyRegNum = RetirementRMT_io::port_retRMT_WriteReg_PhyRegNum_t;
        Q::ResetIndex writeLogRegNum[rsd_cfg::COMMIT_WIDTH] = {
          in.port_retRMT_WriteReg_LogRegNum_0,
          in.port_retRMT_WriteReg_LogRegNum_1
        };
        Q::RMTEntry writePhyRegNum[rsd_cfg::COMMIT_WIDTH] = {
          PhyRegNum::regNum(in.port_retRMT_WriteReg_PhyRegNum_0),
          PhyRegNum::regNum(in.port_retRMT_WriteReg_PhyRegNum_1)
        };
        auto we = in.port_retRMT_WriteReg;
        for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
          for (int j = 0; j < i; ++j) {
            if (sv::bits(we, i, 1) && writeLogRegNum[i] == writeLogRegNum[j])
              sv::put(we, j, 1, 0);
          }
        }
        for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
          if (sv::bits(we, i, 1))
            d.regRMT.at(writeLogRegNum[i]) = writePhyRegNum[i];
        }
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
      out.port_retRMT_ReadReg_PhyRegNum_0 =
          readPhyRegNum(q, in.port_retRMT_ReadReg_LogRegNum_0);
      out.port_retRMT_ReadReg_PhyRegNum_1 =
          readPhyRegNum(q, in.port_retRMT_ReadReg_LogRegNum_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
      // RAM writes and the reset scan both use their pre-edge state.
      writeRegRMT(in, q, d);

      // RetirementRMT.sv:78 -- rstWriteLogRegNum runs independently of rst.
      d.rstWriteLogRegNum = in.port_rstStart ? 0 :
          sv::bits(q.rstWriteLogRegNum + 1, 0, rsd_cfg::RMT_INDEX_BIT_SIZE);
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
