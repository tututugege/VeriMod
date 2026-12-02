// MulDivUnit model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module MulDivUnit, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/MulDivUnit_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/MulDivUnit_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/MulDivUnit_io.h"
struct MulDivUnit {
  using In = MulDivUnit_In; using Out = MulDivUnit_Out; using Care = MulDivUnit_Care; using Out_S = MulDivUnit_Out_S;
  using In_0 = MulDivUnit_In_0; using Out_0 = MulDivUnit_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      enum DividerPhase : uint8_t {
        DIVIDER_PHASE_FREE = 0, DIVIDER_PHASE_RESERVED = 1,
        DIVIDER_PHASE_PROCESSING = 2, DIVIDER_PHASE_WRITE = 3
      };
      enum QuickPhase : uint8_t {
        PHASE_FINISHED = 0, PHASE_FIRSTBIT = 1,
        PHASE_PROCESSING = 2, PHASE_COMPENSATING = 3
      };
      enum IntDIV_Code : uint8_t { AC_DIV = 0, AC_DIVU = 1, AC_REM = 2, AC_REMU = 3 };
      enum IntMUL_Code : uint8_t { AC_MUL = 0, AC_MULH = 1, AC_MULHSU = 2, AC_MULHU = 3 };

      // MulDivUnit's reservation and its DividerUnit operation selection.
      DividerPhase regPhase = DIVIDER_PHASE_FREE;
      uint8_t regActiveListPtr{}, regOpDst{};
      bool regPassedRW{};
      uint8_t regDivCode{};

      // QuickDivider state. DividerPath is DATA_WIDTH+1 bits, kept in a word.
      uint64_t regZ{}, regD{}, regQ{}, regR{};
      bool regSigned{};
      uint8_t regCounter{};
      QuickPhase quickPhase = PHASE_FINISHED;

      // PipelinedMultiplier's extension registers and result pipeline. Only
      // getUpper survives from PipelinedMultiplierUnit's control pipeline.
      uint64_t exSrcA_Reg{}, exSrcB_Reg{};
      llmcpp::DArr<uint64_t, rsd_cfg::MULDIV_STAGE_DEPTH - 2> mulResultPipe;
      llmcpp::DArr<uint8_t, rsd_cfg::MULDIV_STAGE_DEPTH - 1> mulGetUpperPipe;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::DividerPhase nextPhase = Q::DIVIDER_PHASE_FREE;
      uint8_t nextActiveListPtr{}, nextOpDst{};
      bool nextPassedRW{};
      bool flush{}, divReq{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // MulDivUnit.sv with ExecUnit/{DividerUnit,MultiplierUnit}.sv and
    // Primitives/{Divider,Multiplier}.sv. ph_state selects registered results;
    // ph_0 resolves reservation, flush and write flow control; ph_next advances
    // the divider and multiplier pipelines.

    // RenameLogic/ActiveListIndexTypes.sv:20 SelectiveFlushDetector.
    LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, uint8_t headPtr,
                                               uint8_t tailPtr, bool flushAll,
                                               uint8_t opPtr) {
      if (!detectRange) return false;
      if (flushAll) return true;
      if (tailPtr >= headPtr) return opPtr >= headPtr && opPtr < tailPtr;
      return opPtr >= headPtr || opPtr < tailPtr;
    }

    // Primitives/Multiplier.sv:24 SignExtender; also used for QuickDivider's
    // one-bit signed extension of a DataPath.
    LLMCPP_HELPER uint64_t ExtendData(uint32_t src, bool sign) {
      uint64_t out = src;
      if (sign && sv::bits(src, rsd_cfg::DATA_WIDTH - 1, 1))
        sv::put(out, rsd_cfg::DATA_WIDTH, 1, 1);
      return out;
    }

    // Primitives/Divider.sv:241 DividerPath truncation to DATA_WIDTH+1 bits.
    LLMCPP_HELPER uint64_t NarrowDivider(uint64_t value) {
      return sv::bits(value, 0, rsd_cfg::DATA_WIDTH + 1);
    }

    // Primitives/Divider.sv:250 CountSignificantBits.
    LLMCPP_HELPER uint8_t CountSignificantBits(uint64_t dividend) {
      uint8_t count = 1;
      const uint64_t sign = sv::bits(dividend, rsd_cfg::DATA_WIDTH, 1);
      for (int i = rsd_cfg::DATA_WIDTH - 1; i >= 0; --i) {
        if (sign != sv::bits(dividend, i, 1)) {
          count = i + 2;
          break;
        }
      }
      return count;
    }

    // Primitives/Multiplier.sv:73 a signed 33 by 33 bit product needs both
    // operands sign-extended before taking the low 64 bits of the 66-bit result.
    LLMCPP_HELPER uint64_t ProductOperand(uint64_t src) {
      uint64_t out = src;
      if (sv::bits(src, rsd_cfg::DATA_WIDTH, 1))
        sv::put(out, rsd_cfg::DATA_WIDTH + 1, 63 - rsd_cfg::DATA_WIDTH, ~uint64_t{0});
      return out;
    }

    // Primitives/Multiplier.sv:65 and MultiplierUnit.sv:82 clocked pipelines.
    LLMCPP_HELPER void PipelinedMultiplierNext(const In& in, const Q& q, D& d) {
      if (in.port_stall) return;
      const bool signA = in.port_mulCode != Q::AC_MULHU;
      const bool signB = in.port_mulCode != Q::AC_MULHU &&
                         in.port_mulCode != Q::AC_MULHSU;
      d.exSrcA_Reg = ExtendData(in.port_dataInA, signA);
      d.exSrcB_Reg = ExtendData(in.port_dataInB, signB);
      d.mulResultPipe.at(0) = ProductOperand(q.exSrcA_Reg) * ProductOperand(q.exSrcB_Reg);
      for (int i = rsd_cfg::MULDIV_STAGE_DEPTH - 3; i > 0; --i)
        d.mulResultPipe.at(i) = q.mulResultPipe[i - 1];
      d.mulGetUpperPipe.at(0) = in.port_mulGetUpper;
      for (int i = rsd_cfg::MULDIV_STAGE_DEPTH - 2; i > 0; --i)
        d.mulGetUpperPipe.at(i) = q.mulGetUpperPipe[i - 1];
    }

    // Primitives/Divider.sv:322 QuickDivider and DividerUnit.sv:60 registers.
    LLMCPP_HELPER void QuickDividerNext(const In& in, const Q& q, const Tmp& t, D& d) {
      if (in.port_rst || t.flush) {
        d.regZ = 0; d.regD = 0; d.regQ = 0; d.regR = 0;
        d.regSigned = false; d.regCounter = 0;
        d.quickPhase = Q::PHASE_FINISHED;
        d.regDivCode = Q::AC_DIV;
        return;
      }
      if (t.divReq) {
        const bool isSigned = in.port_divCode == Q::AC_DIV ||
                              in.port_divCode == Q::AC_REM;
        const uint64_t nextZ = ExtendData(in.port_dataInA, isSigned);
        d.regZ = nextZ;
        d.regD = ExtendData(in.port_dataInB, isSigned);
        d.regQ = 0;
        d.regR = sv::bits(nextZ, rsd_cfg::DATA_WIDTH, 1) ?
                 NarrowDivider(~uint64_t{0}) : 0;
        d.regSigned = isSigned;
        d.regCounter = CountSignificantBits(nextZ);
        d.quickPhase = Q::PHASE_FIRSTBIT;
        d.regDivCode = in.port_divCode;
        return;
      }
      if (q.quickPhase == Q::PHASE_FIRSTBIT ||
          q.quickPhase == Q::PHASE_PROCESSING) {
        uint64_t nextR = NarrowDivider((q.regR << 1) |
                                      sv::bits(q.regZ, q.regCounter - 1, 1));
        uint64_t nextQ;
        if (sv::bits(q.regR, rsd_cfg::DATA_WIDTH, 1) !=
            sv::bits(q.regD, rsd_cfg::DATA_WIDTH, 1)) {
          nextR = NarrowDivider(nextR + q.regD);
          nextQ = q.quickPhase == Q::PHASE_FIRSTBIT ?
                  NarrowDivider(~uint64_t{0}) : NarrowDivider(q.regQ << 1);
        }
        else {
          nextR = NarrowDivider(nextR - q.regD);
          nextQ = q.quickPhase == Q::PHASE_FIRSTBIT ? 0 :
                  NarrowDivider((q.regQ << 1) | 1);
        }
        const uint8_t nextCounter = q.regCounter - 1;
        d.regR = nextR; d.regQ = nextQ; d.regCounter = nextCounter;
        d.quickPhase = nextCounter == 0 ? Q::PHASE_COMPENSATING : Q::PHASE_PROCESSING;
      }
      else if (q.quickPhase == Q::PHASE_COMPENSATING) {
        uint64_t nextQ = NarrowDivider((q.regQ << 1) + 1);
        uint64_t nextR = q.regR;
        if (q.regR != 0) {
          if (q.regR == q.regD) {
            nextR = NarrowDivider(nextR - q.regD);
            nextQ = NarrowDivider(nextQ + 1);
          }
          else if (q.regR == NarrowDivider(~q.regD + 1)) {
            nextR = NarrowDivider(nextR + q.regD);
            nextQ = NarrowDivider(nextQ - 1);
          }
          else if (sv::bits(q.regR, rsd_cfg::DATA_WIDTH, 1) !=
                   sv::bits(q.regZ, rsd_cfg::DATA_WIDTH, 1)) {
            if (sv::bits(q.regR, rsd_cfg::DATA_WIDTH, 1) !=
                sv::bits(q.regD, rsd_cfg::DATA_WIDTH, 1)) {
              nextR = NarrowDivider(nextR + q.regD);
              nextQ = NarrowDivider(nextQ - 1);
            }
            else {
              nextR = NarrowDivider(nextR - q.regD);
              nextQ = NarrowDivider(nextQ + 1);
            }
          }
        }
        if (q.regD == 0) {
          nextQ = NarrowDivider(~uint64_t{0});
          nextR = q.regZ;
        }
        else {
          const uint32_t dataMinimum = uint64_t{1} << (rsd_cfg::DATA_WIDTH - 1);
          if (q.regSigned && q.regZ == ExtendData(dataMinimum, true) &&
              q.regD == NarrowDivider(~uint64_t{0})) {
            nextQ = q.regZ;
            nextR = 0;
          }
        }
        d.regQ = nextQ; d.regR = nextR; d.quickPhase = Q::PHASE_FINISHED;
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 5 outputs:
    //   port_divPendingDst_0 port_divReserved port_divWriteData port_divWritePtr port_mulDataOut
    // DividerUnit.sv:96 and MultiplierUnit.sv:174 registered-result muxes.
    const uint64_t divResult = q.regDivCode == Q::AC_DIV ||
                               q.regDivCode == Q::AC_DIVU ? q.regQ : q.regR;
    out.port_divWriteData = sv::bits(divResult, 0, rsd_cfg::DATA_WIDTH);
    out.port_divWritePtr = q.regActiveListPtr;
    out.port_divPendingDst_0 = q.regOpDst;
    out.port_divReserved = q.regPhase == Q::DIVIDER_PHASE_RESERVED;
    const uint64_t mulResult = q.mulResultPipe[rsd_cfg::MULDIV_STAGE_DEPTH - 3];
    const unsigned mulOffset = q.mulGetUpperPipe[rsd_cfg::MULDIV_STAGE_DEPTH - 2] ?
                               rsd_cfg::DATA_WIDTH : 0;
    out.port_mulDataOut = sv::bits(mulResult, mulOffset, rsd_cfg::DATA_WIDTH);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 3 outputs:
    //   port_divBusy port_divFree port_divWriteValid
    //   inputs that become readable at this phase (17):
    //     port_acquireActiveListPtr port_acquireOpDst_0 port_dataInA port_dataInB port_divAcquire port_divCode
    //     port_divPassedRW port_divReq port_divWriteReady port_mulCode port_mulGetUpper port_rst port_stall
    //     recovery_flushAllInsns recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    // MulDivUnit.sv:116-204 combinational divider controller.
    t.nextPhase = q.regPhase;
    t.nextActiveListPtr = q.regActiveListPtr;
    t.nextOpDst = q.regOpDst;
    t.nextPassedRW = q.regPassedRW;
    t.flush = q.regPhase != Q::DIVIDER_PHASE_FREE && SelectiveFlushDetector(
      in.recovery_toRecoveryPhase, in.recovery_flushRangeHeadPtr,
      in.recovery_flushRangeTailPtr, in.recovery_flushAllInsns,
      q.regActiveListPtr);
    t.divReq = in.port_divReq && q.regPhase == Q::DIVIDER_PHASE_RESERVED &&
               !in.port_rst && !in.port_stall && !t.flush;
    if (in.port_divPassedRW) t.nextPassedRW = true;
    out.port_divWriteValid = q.regPhase == Q::DIVIDER_PHASE_WRITE &&
      q.regPassedRW && !in.port_rst && !in.port_stall && !t.flush;

    if (q.regPhase == Q::DIVIDER_PHASE_FREE) {
      if (in.port_divAcquire && !in.port_rst && !in.port_stall) {
        t.nextPhase = Q::DIVIDER_PHASE_RESERVED;
        t.nextActiveListPtr = in.port_acquireActiveListPtr;
        t.nextOpDst = in.port_acquireOpDst_0;
        t.nextPassedRW = false;
      }
    }
    else if (q.regPhase == Q::DIVIDER_PHASE_RESERVED) {
      if (t.divReq) t.nextPhase = Q::DIVIDER_PHASE_PROCESSING;
    }
    else if (q.regPhase == Q::DIVIDER_PHASE_PROCESSING) {
      if (q.quickPhase == Q::PHASE_FINISHED) t.nextPhase = Q::DIVIDER_PHASE_WRITE;
    }
    else if (q.regPhase == Q::DIVIDER_PHASE_WRITE) {
      if (out.port_divWriteValid && in.port_divWriteReady)
        t.nextPhase = Q::DIVIDER_PHASE_FREE;
    }
    else {
      t.nextPhase = Q::DIVIDER_PHASE_FREE;
    }
    if (in.port_rst || t.flush) {
      t.nextPhase = Q::DIVIDER_PHASE_FREE;
      t.nextPassedRW = false;
    }
    out.port_divFree = t.nextPhase == Q::DIVIDER_PHASE_FREE;
    out.port_divBusy = q.regPhase == Q::DIVIDER_PHASE_PROCESSING ||
      (q.regPhase == Q::DIVIDER_PHASE_WRITE &&
       !(out.port_divWriteValid && in.port_divWriteReady));
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // MulDivUnit.sv:91 reset has priority over the combinational next state.
    if (in.port_rst) {
      d.regPhase = Q::DIVIDER_PHASE_FREE;
      d.regActiveListPtr = 0;
      d.regOpDst = 0;
      d.regPassedRW = false;
    }
    else {
      d.regPhase = t.nextPhase;
      d.regActiveListPtr = t.nextActiveListPtr;
      d.regOpDst = t.nextOpDst;
      d.regPassedRW = t.nextPassedRW;
    }
    QuickDividerNext(in, q, t, d);
    PipelinedMultiplierNext(in, q, d);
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
static_assert(std::is_same_v<MulDivUnit::In, MulDivUnit_In> && std::is_same_v<MulDivUnit::Out, MulDivUnit_Out> && MulDivUnit::kFrameV3, "MulDivUnit: the generated frame was changed");
