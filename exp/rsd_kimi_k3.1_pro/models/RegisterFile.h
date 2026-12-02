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
      // RegisterFile.sv:48,152 -- packed PRegDataPath entries in the two physical files.
      llmcpp::DArr<uint64_t, rsd_cfg::PSCALAR_NUM> phyReg{};
      llmcpp::DArr<uint64_t, rsd_cfg::PSCALAR_FP_NUM> phyFPReg{};
      // RegisterFile.sv:63,167 -- only regNum reaches the RAM address ports.
      uint8_t regRstIndex{};
      uint8_t fpRstIndex{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RegisterFile.sv:48,152 -- DistributedMultiPortRAM reads are asynchronous.
    // ph_0 reads the current files; ph_next applies writes and reset initialization.
    LLMCPP_HELPER uint64_t readPhyReg(const Q& q, uint8_t num, bool fpFile) {
      const uint8_t ra = RegisterFile_io::port_intDstRegNum_t::regNum(num);
      return fpFile ? q.phyFPReg[ra] : q.phyReg[ra];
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
    using Num = RegisterFile_io::port_intSrcRegNumA_t;
    // RegisterFile.sv:71-101 -- integer, complex, and memory integer-file reads.
    out.port_intSrcRegDataA_0 = readPhyReg(q, in.port_intSrcRegNumA_0, false);
    out.port_intSrcRegDataB_0 = readPhyReg(q, in.port_intSrcRegNumB_0, false);
    out.port_intSrcRegDataA_1 = readPhyReg(q, in.port_intSrcRegNumA_1, false);
    out.port_intSrcRegDataB_1 = readPhyReg(q, in.port_intSrcRegNumB_1, false);
    out.port_complexSrcRegDataA_0 = readPhyReg(q, in.port_complexSrcRegNumA_0, false);
    out.port_complexSrcRegDataB_0 = readPhyReg(q, in.port_complexSrcRegNumB_0, false);
    out.port_memSrcRegDataA_0 = readPhyReg(q, in.port_memSrcRegNumA_0, false);
    out.port_memSrcRegDataA_1 = readPhyReg(q, in.port_memSrcRegNumA_1, false);

    // RegisterFile.sv:99,181 -- these two operands select a file with isFP.
    out.port_memSrcRegDataB_0 = readPhyReg(q, in.port_memSrcRegNumB_0,
                                           Num::isFP(in.port_memSrcRegNumB_0));
    out.port_memSrcRegDataB_1 = readPhyReg(q, in.port_memSrcRegNumB_1,
                                           Num::isFP(in.port_memSrcRegNumB_1));
    out.port_fpSrcRegDataA_0 = readPhyReg(q, in.port_fpSrcRegNumA_0,
                                          Num::isFP(in.port_fpSrcRegNumA_0));

    // RegisterFile.sv:182-183 -- FP B and C always read the FP physical file.
    out.port_fpSrcRegDataB_0 = readPhyReg(q, in.port_fpSrcRegNumB_0, true);
    out.port_fpSrcRegDataC_0 = readPhyReg(q, in.port_fpSrcRegNumC_0, true);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    using Num = RegisterFile_io::port_intDstRegNum_t;
    using Data = RegisterFile_io::port_intDstRegData_t;
    constexpr int REG_WRITE_NUM = rsd_cfg::INT_ISSUE_WIDTH + rsd_cfg::COMPLEX_ISSUE_WIDTH +
                                  rsd_cfg::MEM_ISSUE_WIDTH + rsd_cfg::FP_ISSUE_WIDTH;
    constexpr int FP_WRITE_NUM = rsd_cfg::FP_ISSUE_WIDTH + rsd_cfg::MEM_ISSUE_WIDTH;

    // RegisterFile.sv:71-135 -- ordinary integer-file writes, routed by isFP.
    if (in.port_intDstRegWE_0 && !Num::isFP(in.port_intDstRegNum_0))
      d.phyReg.at(Num::regNum(in.port_intDstRegNum_0)) = in.port_intDstRegData_0;
    if (in.port_intDstRegWE_1 && !Num::isFP(in.port_intDstRegNum_1))
      d.phyReg.at(Num::regNum(in.port_intDstRegNum_1)) = in.port_intDstRegData_1;
    if (in.port_complexDstRegWE && !Num::isFP(in.port_complexDstRegNum_0))
      d.phyReg.at(Num::regNum(in.port_complexDstRegNum_0)) = in.port_complexDstRegData_0;
    if (in.port_memDstRegWE_0 && !Num::isFP(in.port_memDstRegNum_0))
      d.phyReg.at(Num::regNum(in.port_memDstRegNum_0)) = in.port_memDstRegData_0;
    if (in.port_memDstRegWE_1 && !Num::isFP(in.port_memDstRegNum_1))
      d.phyReg.at(Num::regNum(in.port_memDstRegNum_1)) = in.port_memDstRegData_1;
    if (in.port_fpDstRegWE && !Num::isFP(in.port_fpDstRegNum_0))
      d.phyReg.at(Num::regNum(in.port_fpDstRegNum_0)) = in.port_fpDstRegData_0;

    // RegisterFile.sv:175-195 -- ordinary FP-file writes.
    if (in.port_fpDstRegWE && Num::isFP(in.port_fpDstRegNum_0))
      d.phyFPReg.at(Num::regNum(in.port_fpDstRegNum_0)) = in.port_fpDstRegData_0;
    if (in.port_memDstRegWE_0 && Num::isFP(in.port_memDstRegNum_0))
      d.phyFPReg.at(Num::regNum(in.port_memDstRegNum_0)) = in.port_memDstRegData_0;
    if (in.port_memDstRegWE_1 && Num::isFP(in.port_memDstRegNum_1))
      d.phyFPReg.at(Num::regNum(in.port_memDstRegNum_1)) = in.port_memDstRegData_1;

    // RegisterFile.sv:138-146,197-205 -- reset overrides every normal write port.
    if (in.port_rst) {
      uint64_t resetData = 0;
      Data::set_data(resetData, 0);
      Data::set_valid(resetData, 1);
      for (int i = 0; i < REG_WRITE_NUM; ++i)
        d.phyReg.at(Num::regNum(q.regRstIndex + i)) = resetData;
      for (int i = 0; i < FP_WRITE_NUM; ++i)
        d.phyFPReg.at(Num::regNum(q.fpRstIndex + i)) = resetData;
    }

    // RegisterFile.sv:64-69,168-173 -- counters advance independently of rst.
    d.regRstIndex = in.port_rstStart ? 0 : Num::regNum(q.regRstIndex + REG_WRITE_NUM);
    d.fpRstIndex = in.port_rstStart ? 0 : Num::regNum(q.fpRstIndex + FP_WRITE_NUM);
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
