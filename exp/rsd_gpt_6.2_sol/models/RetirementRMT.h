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
      // Only lane 0's reset counter can drive a write.
      rsd_cfg::uint_for_t<rsd_cfg::RMT_INDEX_BIT_SIZE> rstWriteLogRegNum{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RetirementRMT and its distributed RAM subtree: ph_0 reads the table;
    // ph_next commits writes and advances the reset address. No state-only outputs.
    using ReadLog = RetirementRMT_io::port_retRMT_ReadReg_LogRegNum_t;
    using ReadPhy = RetirementRMT_io::port_retRMT_ReadReg_PhyRegNum_t;
    using WritePhy = RetirementRMT_io::port_retRMT_WriteReg_PhyRegNum_t;

    // RetirementRMT.sv:42 Select the last enabled commit lane for each address.
    LLMCPP_HELPER void writeRegRMT(const In& in, D& d) {
        auto we = in.port_retRMT_WriteReg;
        if (!we)
            return;
        const rsd_cfg::uint_for_t<rsd_cfg::RMT_INDEX_BIT_SIZE> writeLogRegNum[rsd_cfg::COMMIT_WIDTH] = {
            in.port_retRMT_WriteReg_LogRegNum_0, in.port_retRMT_WriteReg_LogRegNum_1
        };
        const rsd_cfg::uint_for_t<WritePhy::W> writePhyRegNum[rsd_cfg::COMMIT_WIDTH] = {
            in.port_retRMT_WriteReg_PhyRegNum_0, in.port_retRMT_WriteReg_PhyRegNum_1
        };
        for (; we; we &= we - 1) {
            const int lane = __builtin_ctzll(we);
            const auto addr = writeLogRegNum[lane];
            bool superseded = false;
            for (auto later = we & (we - 1); later; later &= later - 1) {
                if (writeLogRegNum[__builtin_ctzll(later)] == addr) {
                    superseded = true;
                    break;
                }
            }
            if (!superseded)
                d.regRMT.at(addr) = WritePhy::regNum(writePhyRegNum[lane]);
        }
    }

    // RetirementRMT.sv:66 Recovery reads the current mapping without write bypass.
    template <class Log = ReadLog, class Phy = ReadPhy>
    LLMCPP_HELPER auto readRegRMT(const Q& q, rsd_cfg::uint_for_t<Log::W> readLogRegNum) {
        rsd_cfg::uint_for_t<Phy::W> readPhyRegNum{};
        Phy::set_regNum(readPhyRegNum, q.regRMT[readLogRegNum]);
        if constexpr (requires { Log::isFP(readLogRegNum); })
            Phy::set_isFP(readPhyRegNum, Log::isFP(readLogRegNum));
        return readPhyRegNum;
    }

    // RetirementRMT.sv:79 The counter advances even outside reset.
    LLMCPP_HELPER void advanceResetAddress(const In& in, const Q& q, D& d) {
        d.rstWriteLogRegNum = in.port_rstStart ? 0 :
            sv::bits(q.rstWriteLogRegNum + 1u, 0, rsd_cfg::RMT_INDEX_BIT_SIZE);
    }

    // RetirementRMT.sv:90 Initial mappings occupy registers above the free list.
    template <class Log = ReadLog>
    LLMCPP_HELPER void resetRegRMT(const Q& q, D& d) {
        const auto addr = q.rstWriteLogRegNum;
        auto freeListSize = rsd_cfg::SCALAR_FREE_LIST_ENTRY_NUM;
        if constexpr (requires { Log::isFP(addr); }) {
            if (Log::isFP(addr))
                freeListSize = rsd_cfg::SCALAR_FP_FREE_LIST_ENTRY_NUM;
        }
        d.regRMT.at(addr) = sv::bits(Log::regNum(addr) + freeListSize, 0, rsd_cfg::RMT_ENTRY_BIT_SIZE);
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
    out.port_retRMT_ReadReg_PhyRegNum_0 = readRegRMT(q, in.port_retRMT_ReadReg_LogRegNum_0);
    out.port_retRMT_ReadReg_PhyRegNum_1 = readRegRMT(q, in.port_retRMT_ReadReg_LogRegNum_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst)
        resetRegRMT(q, d);
    else
        writeRegRMT(in, d);
    advanceResetAddress(in, q, d);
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
