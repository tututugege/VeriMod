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
    using RegData = rsd_cfg::uint_for_t<rsd_cfg::PREG_DATA_WIDTH>;
    using RstIndex = rsd_cfg::uint_for_t<rsd_cfg::PREG_NUM_BIT_WIDTH>;
    llmcpp::DArr<RegData, rsd_cfg::PSCALAR_NUM> phyReg;
    llmcpp::DArr<RegData, rsd_cfg::PSCALAR_FP_NUM> phyFPReg;
    RstIndex regRstIndex{};
    RstIndex fpRstIndex{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RegisterFile / DistributedMultiPortRAM: ph_0 reads current entries;
    // ph_next commits writeback or the reset sweep and advances the cursors.
    using RegNum = RegisterFile_io::port_intDstRegNum_t;
    using RegData = Q::RegData;
    static constexpr int REG_WRITE_NUM = rsd_cfg::INT_ISSUE_WIDTH + rsd_cfg::COMPLEX_ISSUE_WIDTH
                                       + rsd_cfg::MEM_ISSUE_WIDTH + rsd_cfg::FP_ISSUE_WIDTH;
    static constexpr int FP_WRITE_NUM = rsd_cfg::FP_ISSUE_WIDTH + rsd_cfg::MEM_ISSUE_WIDTH;

    // RAM.sv:345 The LVT and replicated banks implement one logical array:
    // writes to the same address on multiple ports are forbidden by the RTL.
    template<class Bank>
    LLMCPP_HELPER RegData readReg(const Bank& phyReg, unsigned srcRegNum) {
      return phyReg[RegNum::regNum(srcRegNum)];
    }

    // RegisterFile.sv:64,168 Reset writes use the old cursor even on rstStart.
    template<int WriteNum, int IndexWidth, class Bank>
    LLMCPP_HELPER void resetBank(Bank& bank, Q::RstIndex rstIndex) {
      RegData zero = 0;
      RegisterFile_io::port_intDstRegData_t::set_valid(zero, true);
      for (int lane = 0; lane < WriteNum; ++lane) {
        bank.at(sv::bits(rstIndex + lane, 0, IndexWidth)) = zero;
      }
    }

    // RegisterFile.sv:71,175 Route reads; FP selection is only needed on
    // memory operand B and FP operand A. There is no same-cycle write bypass.
    LLMCPP_HELPER void readOperands(const In_0& in, const Q& q, Out_0& out) {
      const auto readInt = [&](unsigned srcRegNum) { return readReg(q.phyReg, srcRegNum); };
      const auto readFP = [&](unsigned srcRegNum) { return readReg(q.phyFPReg, srcRegNum); };
      const auto readEither = [&](unsigned srcRegNum) {
        return RegNum::isFP(srcRegNum) ? readFP(srcRegNum) : readInt(srcRegNum);
      };
      out.port_intSrcRegDataA_0 = readInt(in.port_intSrcRegNumA_0);
      out.port_intSrcRegDataB_0 = readInt(in.port_intSrcRegNumB_0);
      out.port_intSrcRegDataA_1 = readInt(in.port_intSrcRegNumA_1);
      out.port_intSrcRegDataB_1 = readInt(in.port_intSrcRegNumB_1);
      out.port_complexSrcRegDataA_0 = readInt(in.port_complexSrcRegNumA_0);
      out.port_complexSrcRegDataB_0 = readInt(in.port_complexSrcRegNumB_0);
      out.port_memSrcRegDataA_0 = readInt(in.port_memSrcRegNumA_0);
      out.port_memSrcRegDataB_0 = readEither(in.port_memSrcRegNumB_0);
      out.port_memSrcRegDataA_1 = readInt(in.port_memSrcRegNumA_1);
      out.port_memSrcRegDataB_1 = readEither(in.port_memSrcRegNumB_1);
      out.port_fpSrcRegDataA_0 = readEither(in.port_fpSrcRegNumA_0);
      out.port_fpSrcRegDataB_0 = readFP(in.port_fpSrcRegNumB_0);
      out.port_fpSrcRegDataC_0 = readFP(in.port_fpSrcRegNumC_0);
    }

    // RegisterFile.sv:71,175 All writeback lanes can target integer registers;
    // only the memory and FP lanes can write FP registers.
    LLMCPP_HELPER void writeback(const In& in, D& d) {
      const auto writeInt = [&](bool regWE, unsigned dstRegNum, RegData dstRegData) {
        if (regWE && !RegNum::isFP(dstRegNum)) {
          d.phyReg.at(RegNum::regNum(dstRegNum)) = dstRegData;
        }
      };
      const auto writeEither = [&](bool regWE, unsigned dstRegNum, RegData dstRegData) {
        if (regWE) {
          const auto index = RegNum::regNum(dstRegNum);
          if (RegNum::isFP(dstRegNum)) {
            d.phyFPReg.at(index) = dstRegData;
          } else {
            d.phyReg.at(index) = dstRegData;
          }
        }
      };
      writeInt(in.port_intDstRegWE_0, in.port_intDstRegNum_0, in.port_intDstRegData_0);
      writeInt(in.port_intDstRegWE_1, in.port_intDstRegNum_1, in.port_intDstRegData_1);
      writeInt(in.port_complexDstRegWE, in.port_complexDstRegNum_0, in.port_complexDstRegData_0);
      writeEither(in.port_memDstRegWE_0, in.port_memDstRegNum_0, in.port_memDstRegData_0);
      writeEither(in.port_memDstRegWE_1, in.port_memDstRegNum_1, in.port_memDstRegData_1);
      writeEither(in.port_fpDstRegWE, in.port_fpDstRegNum_0, in.port_fpDstRegData_0);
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
    readOperands(in, q, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    d.regRstIndex = in.port_rstStart ? 0 : sv::bits(q.regRstIndex + REG_WRITE_NUM, 0, rsd_cfg::PREG_NUM_BIT_WIDTH);
    d.fpRstIndex = in.port_rstStart ? 0 : sv::bits(q.fpRstIndex + FP_WRITE_NUM, 0, rsd_cfg::PREG_NUM_BIT_WIDTH);
    if (in.port_rst) {
      resetBank<REG_WRITE_NUM, rsd_cfg::PSCALAR_NUM_BIT_WIDTH>(d.phyReg, q.regRstIndex);
      resetBank<FP_WRITE_NUM, rsd_cfg::PSCALAR_FP_NUM_BIT_WIDTH>(d.phyFPReg, q.fpRstIndex);
    } else {
      writeback(in, d);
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
static_assert(std::is_same_v<RegisterFile::In, RegisterFile_In> && std::is_same_v<RegisterFile::Out, RegisterFile_Out> && RegisterFile::kFrameV3, "RegisterFile: the generated frame was changed");
