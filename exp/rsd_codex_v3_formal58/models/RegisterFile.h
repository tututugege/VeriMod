// RegisterFile model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module RegisterFile, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/RegisterFile_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/RegisterFile_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/RegisterFile_io.h"
struct RegisterFile {
  using In = RegisterFile_In; using Out = RegisterFile_Out; using Care = RegisterFile_Care; using Out_S = RegisterFile_Out_S;
  using In_0 = RegisterFile_In_0; using Out_0 = RegisterFile_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      llmcpp::DArr<uint64_t, rsd_cfg::PSCALAR_NUM> phyReg;
      llmcpp::DArr<uint64_t, rsd_cfg::PSCALAR_FP_NUM> phyFPReg;
      unsigned regRstIndex{};
      unsigned fpRstIndex{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RegisterFile distributes asynchronous RAM reads in ph_0 and clocks writes in ph_next.
    using RegNum = RegisterFile_io::port_fpSrcRegNumA_t;
    using RegData = RegisterFile_io::port_intDstRegData_t;
    static constexpr unsigned REG_WRITE_NUM = rsd_cfg::INT_ISSUE_WIDTH +
        rsd_cfg::COMPLEX_ISSUE_WIDTH + rsd_cfg::MEM_ISSUE_WIDTH + rsd_cfg::FP_ISSUE_WIDTH;
    static constexpr unsigned FP_WRITE_NUM = rsd_cfg::FP_ISSUE_WIDTH + rsd_cfg::MEM_ISSUE_WIDTH;

    // RegisterFile.sv:117 Initialize successive entries to valid zero during reset.
    template <unsigned Count, unsigned AddressWidth, class Ram>
    LLMCPP_HELPER void resetEntries(Ram& ram, unsigned index) {
      uint64_t value = 0;
      RegData::set_valid(value, 1);
      for (unsigned i = 0; i < Count; ++i) {
        const auto address = (index + i) & ((1u << AddressWidth) - 1);
        ram.set(address, value);
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 13 outputs:
    //   port_complexSrcRegDataA_0 port_complexSrcRegDataB_0 port_fpSrcRegDataA_0 port_fpSrcRegDataB_0
    //   port_fpSrcRegDataC_0 port_intSrcRegDataA_0 port_intSrcRegDataA_1 port_intSrcRegDataB_0 port_intSrcRegDataB_1
    //   port_memSrcRegDataA_0 port_memSrcRegDataA_1 port_memSrcRegDataB_0 port_memSrcRegDataB_1
    //   inputs that become readable at this phase (23):
    //     port_complexSrcRegNumA_0 port_complexSrcRegNumB_0 port_fpSrcRegNumA_0 port_fpSrcRegNumB_0
    //     port_fpSrcRegNumC_0 port_intDstRegData_0 port_intDstRegData_1 port_intDstRegNum_0 port_intDstRegNum_1
    //     port_intSrcRegNumA_0 port_intSrcRegNumA_1 port_intSrcRegNumB_0 port_intSrcRegNumB_1 port_memDstRegData_0
    //     port_memDstRegData_1 port_memDstRegNum_0 port_memDstRegNum_1 port_memSrcRegNumA_0 port_memSrcRegNumA_1
    //     port_memSrcRegNumB_0 port_memSrcRegNumB_1 port_rst port_rstStart
    const auto readInt = [&](auto reg) { return q.phyReg[RegNum::regNum(reg)]; };
    const auto readFP = [&](auto reg) { return q.phyFPReg[RegNum::regNum(reg)]; };
    const auto readEither = [&](auto reg) {
      return RegNum::isFP(reg) ? readFP(reg) : readInt(reg);
    };

    out.port_intSrcRegDataA_0 = readInt(in.port_intSrcRegNumA_0);
    out.port_intSrcRegDataA_1 = readInt(in.port_intSrcRegNumA_1);
    out.port_intSrcRegDataB_0 = readInt(in.port_intSrcRegNumB_0);
    out.port_intSrcRegDataB_1 = readInt(in.port_intSrcRegNumB_1);
    out.port_complexSrcRegDataA_0 = readInt(in.port_complexSrcRegNumA_0);
    out.port_complexSrcRegDataB_0 = readInt(in.port_complexSrcRegNumB_0);
    out.port_memSrcRegDataA_0 = readInt(in.port_memSrcRegNumA_0);
    out.port_memSrcRegDataA_1 = readInt(in.port_memSrcRegNumA_1);
    out.port_memSrcRegDataB_0 = readEither(in.port_memSrcRegNumB_0);
    out.port_memSrcRegDataB_1 = readEither(in.port_memSrcRegNumB_1);
    out.port_fpSrcRegDataA_0 = readEither(in.port_fpSrcRegNumA_0);
    out.port_fpSrcRegDataB_0 = readFP(in.port_fpSrcRegNumB_0);
    out.port_fpSrcRegDataC_0 = readFP(in.port_fpSrcRegNumC_0);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    constexpr unsigned indexMask = (1u << RegNum::W) - 1;
    d.regRstIndex = in.port_rstStart ? 0 : (q.regRstIndex + REG_WRITE_NUM) & indexMask;
    d.fpRstIndex = in.port_rstStart ? 0 : (q.fpRstIndex + FP_WRITE_NUM) & indexMask;
    if (in.port_rst) {
      resetEntries<REG_WRITE_NUM, rsd_cfg::PSCALAR_NUM_BIT_WIDTH>(d.phyReg, q.regRstIndex);
      resetEntries<FP_WRITE_NUM, rsd_cfg::PSCALAR_FP_NUM_BIT_WIDTH>(d.phyFPReg, q.fpRstIndex);
      return;
    }

    const auto writeInt = [&](bool enable, auto reg, uint64_t value) {
      if (enable && !RegNum::isFP(reg))
        d.phyReg.set(RegNum::regNum(reg), value);
    };
    const auto writeFP = [&](bool enable, auto reg, uint64_t value) {
      if (enable && RegNum::isFP(reg))
        d.phyFPReg.set(RegNum::regNum(reg), value);
    };
    // DistributedMultiPortRAM (LVT): lower write port index wins on same-address collision.
    // phyReg ports: [int0, int1, complex0, mem0, mem1, fp0] -> write in reverse order.
    writeInt(in.port_fpDstRegWE, in.port_fpDstRegNum_0, in.port_fpDstRegData_0);
    writeInt(in.port_memDstRegWE_1, in.port_memDstRegNum_1, in.port_memDstRegData_1);
    writeInt(in.port_memDstRegWE_0, in.port_memDstRegNum_0, in.port_memDstRegData_0);
    writeInt(in.port_complexDstRegWE, in.port_complexDstRegNum_0, in.port_complexDstRegData_0);
    writeInt(in.port_intDstRegWE_1, in.port_intDstRegNum_1, in.port_intDstRegData_1);
    writeInt(in.port_intDstRegWE_0, in.port_intDstRegNum_0, in.port_intDstRegData_0);
    // phyFPReg ports: [fp0, mem0, mem1] -> write in reverse order.
    writeFP(in.port_memDstRegWE_1, in.port_memDstRegNum_1, in.port_memDstRegData_1);
    writeFP(in.port_memDstRegWE_0, in.port_memDstRegNum_0, in.port_memDstRegData_0);
    writeFP(in.port_fpDstRegWE, in.port_fpDstRegNum_0, in.port_fpDstRegData_0);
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
static_assert(std::is_same_v<RegisterFile::In, RegisterFile_In> && std::is_same_v<RegisterFile::Out, RegisterFile_Out> && RegisterFile::kFrameV3, "RegisterFile: the generated frame was changed");
