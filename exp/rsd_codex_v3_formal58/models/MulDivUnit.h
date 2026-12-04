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
      using DataPath = rsd_cfg::uint_for_t<rsd_cfg::DATA_WIDTH>;
      enum class DividerPhase { Free, Reserved, Processing, Write };
      enum class QuickPhase { Finished, FirstBit, Processing, Compensating };
      struct QuickDivider {
        uint64_t regZ{}, regD{}, regQ{}, regR{};
        unsigned regCounter{}, regDivCode{};
        QuickPhase regPhase{};
      };

      llmcpp::DArr<DataPath, rsd_cfg::MULDIV_STAGE_DEPTH - 1> mulPipe;
      DividerPhase regPhase{};
      decltype(Out_S::port_divWritePtr) regActiveListPtr{};
      decltype(Out_S::port_divPendingDst_0) regOpDst{};
      bool regPassedRW{};
      QuickDivider div;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::DividerPhase nextPhase{};
      bool divReq{};
      bool rstDivider{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    using DataPath = Q::DataPath;
    using DividerPhase = Q::DividerPhase;
    using QuickPhase = Q::QuickPhase;
    using QuickDivider = Q::QuickDivider;

    // MulDivUnit and its multiplier and divider subtrees.
    // ph_state exposes registered results, ph_0 resolves handshakes, and ph_next clocks both datapaths.

    // ExecUnit/MultiplierUnit.sv:98 Select operand signedness and the result half.
    LLMCPP_HELPER DataPath multiply(DataPath a, DataPath b, unsigned code, bool upper) {
      constexpr unsigned AC_MULHSU = 2;
      constexpr unsigned AC_MULHU = 3;
      constexpr uint64_t sign = uint64_t{1} << (rsd_cfg::DATA_WIDTH - 1);
      constexpr uint64_t modulus = sign << 1;
      const uint64_t srcA = code != AC_MULHU && (a & sign) ? a - modulus : uint64_t{a};
      const uint64_t srcB = code < AC_MULHSU && (b & sign) ? b - modulus : uint64_t{b};
      const uint64_t product = srcA * srcB;
      return (upper ? product >> rsd_cfg::DATA_WIDTH : product) & (modulus - 1);
    }

    // Primitives/Divider.sv:266 Keep the intermediate quotient and remainder visible each cycle.
    LLMCPP_HELPER void advanceDivider(const QuickDivider& q, QuickDivider& d,
                                      bool reset, bool req, DataPath a, DataPath b, unsigned code) {
      constexpr uint64_t sign = uint64_t{1} << rsd_cfg::DATA_WIDTH;
      constexpr uint64_t mask = (sign << 1) - 1;
      if (reset) {
        d = {};
      } else if (req) {
        const bool isSigned = (code & 1) == 0;
        d.regZ = a | (isSigned && (a & (sign >> 1)) ? sign : 0);
        d.regD = b | (isSigned && (b & (sign >> 1)) ? sign : 0);
        d.regQ = 0;
        d.regR = (d.regZ & sign) ? mask : 0;
        d.regDivCode = code;
        d.regPhase = QuickPhase::FirstBit;
        const uint64_t significant = (d.regZ ^ d.regR) & (sign - 1);
        d.regCounter = 1;
        for (unsigned bit = 0; bit < rsd_cfg::DATA_WIDTH; ++bit) {
          if (significant & (uint64_t{1} << bit)) d.regCounter = bit + 2;
        }
      } else if (q.regPhase == QuickPhase::FirstBit || q.regPhase == QuickPhase::Processing) {
        const bool sameSign = ((q.regR ^ q.regD) & sign) == 0;
        const uint64_t shiftedR = (q.regR << 1) | ((q.regZ >> (q.regCounter - 1)) & 1);
        d.regR = (sameSign ? shiftedR - q.regD : shiftedR + q.regD) & mask;
        d.regQ = q.regPhase == QuickPhase::FirstBit
            ? (sameSign ? 0 : mask)
            : ((q.regQ << 1) | sameSign) & mask;
        d.regCounter = q.regCounter - 1;
        d.regPhase = d.regCounter ? QuickPhase::Processing : QuickPhase::Compensating;
      } else if (q.regPhase == QuickPhase::Compensating) {
        const uint64_t decodedQ = (q.regQ << 1) | 1;
        const bool correctSign = ((q.regR ^ q.regZ) & sign) != 0;
        const bool sameDivisorSign = ((q.regR ^ q.regD) & sign) == 0;
        const bool subtract = q.regR == q.regD ||
            (q.regR != ((-q.regD) & mask) && correctSign && sameDivisorSign);
        if (q.regD == 0) {
          d.regQ = mask;
          d.regR = q.regZ;
        } else if (q.regR != 0 && subtract) {
          d.regQ = (decodedQ + 1) & mask;
          d.regR = (q.regR - q.regD) & mask;
        } else if (q.regR != 0 && (q.regR == ((-q.regD) & mask) || correctSign)) {
          d.regQ = (decodedQ - 1) & mask;
          d.regR = (q.regR + q.regD) & mask;
        } else {
          d.regQ = decodedQ & mask;
        }
        d.regPhase = QuickPhase::Finished;
      }
    }

    // RenameLogic/ActiveListIndexTypes.sv:20 Test the half-open circular flush range.
    LLMCPP_HELPER bool SelectiveFlushDetector(bool detectRange, unsigned head, unsigned tail,
                                             bool flushAllInsns, unsigned opPtr) {
      return detectRange && (flushAllInsns ||
          (tail >= head ? opPtr >= head && opPtr < tail : opPtr >= head || opPtr < tail));
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 5 outputs:
    //   port_divPendingDst_0 port_divReserved port_divWriteData port_divWritePtr port_mulDataOut
    constexpr uint64_t dataMask = (uint64_t{1} << rsd_cfg::DATA_WIDTH) - 1;
    out.port_divPendingDst_0 = q.regOpDst;
    out.port_divReserved = q.regPhase == DividerPhase::Reserved;
    out.port_divWriteData = ((q.div.regDivCode & 2) ? q.div.regR : q.div.regQ) & dataMask;
    out.port_divWritePtr = q.regActiveListPtr;
    out.port_mulDataOut = q.mulPipe[rsd_cfg::MULDIV_STAGE_DEPTH - 2];
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 3 outputs:
    //   port_divBusy port_divFree port_divWriteValid
    //   inputs that become readable at this phase (17):
    //     port_acquireActiveListPtr port_acquireOpDst_0 port_dataInA port_dataInB port_divAcquire port_divCode
    //     port_divPassedRW port_divReq port_divWriteReady port_mulCode port_mulGetUpper port_rst port_stall
    //     recovery_flushAllInsns recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    const bool flush = q.regPhase != DividerPhase::Free &&
        SelectiveFlushDetector(in.recovery_toRecoveryPhase, in.recovery_flushRangeHeadPtr,
                               in.recovery_flushRangeTailPtr, in.recovery_flushAllInsns,
                               q.regActiveListPtr);
    t.rstDivider = in.port_rst || flush;
    const bool enabled = !t.rstDivider && !in.port_stall;
    t.divReq = q.regPhase == DividerPhase::Reserved && enabled && in.port_divReq;
    out.port_divWriteValid = q.regPhase == DividerPhase::Write && q.regPassedRW && enabled;
    const bool writeAccepted = out.port_divWriteValid && in.port_divWriteReady;
    out.port_divBusy = q.regPhase == DividerPhase::Processing ||
        (q.regPhase == DividerPhase::Write && !writeAccepted);

    t.nextPhase = q.regPhase;
    if (t.rstDivider || writeAccepted) {
      t.nextPhase = DividerPhase::Free;
    } else if (q.regPhase == DividerPhase::Free && enabled && in.port_divAcquire) {
      t.nextPhase = DividerPhase::Reserved;
    } else if (t.divReq) {
      t.nextPhase = DividerPhase::Processing;
    } else if (q.regPhase == DividerPhase::Processing && q.div.regPhase == QuickPhase::Finished) {
      t.nextPhase = DividerPhase::Write;
    }
    out.port_divFree = t.nextPhase == DividerPhase::Free;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (!in.port_stall) {
      for (unsigned stage = 1; stage < rsd_cfg::MULDIV_STAGE_DEPTH - 1; ++stage) {
        d.mulPipe.set(stage, q.mulPipe[stage - 1]);
      }
      d.mulPipe.at(0) = multiply(in.port_dataInA, in.port_dataInB, in.port_mulCode, in.port_mulGetUpper);
    }

    d.regPhase = t.nextPhase;
    if (in.port_rst) {
      d.regActiveListPtr = 0;
      d.regOpDst = 0;
    } else if (q.regPhase == DividerPhase::Free && t.nextPhase == DividerPhase::Reserved) {
      d.regActiveListPtr = in.port_acquireActiveListPtr;
      d.regOpDst = in.port_acquireOpDst_0;
    }

    const bool acquired = q.regPhase == DividerPhase::Free && t.nextPhase == DividerPhase::Reserved;
    d.regPassedRW = !t.rstDivider && !acquired && (q.regPassedRW || in.port_divPassedRW);
    advanceDivider(q.div, d.div, t.rstDivider, t.divReq,
                   in.port_dataInA, in.port_dataInB, in.port_divCode);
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
