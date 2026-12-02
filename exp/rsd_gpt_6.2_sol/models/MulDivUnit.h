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
    static_assert(rsd_cfg::MULDIV_ISSUE_WIDTH == 1, "Generated ports have one lane");
    static constexpr int DATA_WIDTH = rsd_cfg::DATA_WIDTH;
    static constexpr int MUL_REGS = rsd_cfg::MULDIV_STAGE_DEPTH - 1;
    using DataPath = rsd_cfg::uint_for_t<DATA_WIDTH>;
    using DividerPath = rsd_cfg::uint_for_t<DATA_WIDTH + 1>;
    using ActiveListIndexPath = rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH>;

    enum DividerPhase { FREE, RESERVED, PROCESSING, WRITE };
    enum QuickPhase { FINISHED, FIRSTBIT, ITERATING, COMPENSATING };
    enum IntMUL_Code { AC_MULHSU = 2, AC_MULHU = 3 };
    enum IntDIV_Code { AC_DIVU = 1, AC_REM = 2 };

    // Each stage carries the selected half of its product.
    llmcpp::DArr<DataPath, MUL_REGS> mulPipe;
    DividerPhase regPhase = FREE;
    ActiveListIndexPath regActiveListPtr{};
    rsd_cfg::uint_for_t<MulDivUnit_io::port_acquireOpDst_t::W> regOpDst{};
    bool regPassedRW{};

    QuickPhase regQuickPhase = FINISHED;
    DividerPath regZ{}, regD{}, regQ{}, regR{};
    unsigned regCounter{};
    bool regGetRemainder{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    Q::DividerPhase nextPhase = Q::FREE;
    bool acquire{}, divReq{}, rst_divider{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // MulDivUnit contains a PipelinedMultiplierUnit and a DividerUnit/QuickDivider.
    // state exposes registered payloads; ph_0 resolves reservation and writeback;
    // next advances both arithmetic units at the clock edge.

    // MulDivUnit.sv:18, MultiplierUnit.sv:96, Multiplier.sv:92: Sign-extend
    // each operand as requested. Compute and select early, then delay by the
    // same stallable stages as the RTL operands, product, and getUpper flag.
    LLMCPP_HELPER void advanceMultiplier(const In& in, const Q& q, D& d) {
      if (in.port_stall) return;
      using Product = std::conditional_t<(2 * Q::DATA_WIDTH <= 64), uint64_t, llmcpp::u128>;
      constexpr Product signBit = Product{1} << (Q::DATA_WIDTH - 1);
      constexpr Product modulus = signBit << 1;
      Product srcA = in.port_dataInA;
      Product srcB = in.port_dataInB;
      if (in.port_mulCode != Q::AC_MULHU && srcA >= signBit) srcA -= modulus;
      if (in.port_mulCode < Q::AC_MULHSU && srcB >= signBit) srcB -= modulus;
      const Product product = srcA * srcB;
      d.mulPipe.at(0) = sv::bits(product, in.port_mulGetUpper ? Q::DATA_WIDTH : 0, Q::DATA_WIDTH);
      for (int stage = 1; stage < Q::MUL_REGS; ++stage) {
        d.mulPipe.at(stage) = q.mulPipe[stage - 1];
      }
    }

    // ActiveListIndexTypes.sv:20: Recovery selects a half-open circular range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, Q::ActiveListIndexPath opPtr) {
      if (!in.recovery_toRecoveryPhase) return false;
      if (in.recovery_flushAllInsns) return true;
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      return head <= tail ? opPtr >= head && opPtr < tail : opPtr >= head || opPtr < tail;
    }

    // MulDivUnit.sv:95: A completed divider holds its result until RW has
    // passed and the normal write ports accept it. Recovery cancels live work.
    LLMCPP_HELPER void dividerControl(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
      const bool flush = q.regPhase != Q::FREE && SelectiveFlushDetector(in, q.regActiveListPtr);
      t.rst_divider = in.port_rst || flush;
      const bool enabled = !t.rst_divider && !in.port_stall;
      t.acquire = q.regPhase == Q::FREE && enabled && in.port_divAcquire;
      t.divReq = q.regPhase == Q::RESERVED && enabled && in.port_divReq;
      const bool writeValid = q.regPhase == Q::WRITE && q.regPassedRW && enabled;
      out.port_divWriteValid = writeValid;
      const bool writeAccepted = writeValid && in.port_divWriteReady;
      out.port_divBusy = q.regPhase == Q::PROCESSING || (q.regPhase == Q::WRITE && !writeAccepted);

      t.nextPhase = q.regPhase;
      if (t.rst_divider || writeAccepted) t.nextPhase = Q::FREE;
      else if (t.acquire) t.nextPhase = Q::RESERVED;
      else if (t.divReq) t.nextPhase = Q::PROCESSING;
      else if (q.regPhase == Q::PROCESSING && q.regQuickPhase == Q::FINISHED) t.nextPhase = Q::WRITE;
      out.port_divFree = t.nextPhase == Q::FREE;
    }

    // Divider.sv:243: One sign bit plus all bits through the highest bit
    // differing from that sign. All-zero and all-one dividends take one step.
    LLMCPP_HELPER unsigned CountSignificantBits(Q::DividerPath dividend, bool negative) {
      const auto significant = sv::bits(negative ? ~dividend : dividend, 0, Q::DATA_WIDTH);
      return significant ? 8 * sizeof(unsigned long long) + 1 - __builtin_clzll(significant) : 1;
    }

    // DividerUnit.sv:73, Divider.sv:309: Latch signed operands and the output
    // mux select on acceptance. Partial results are visible even when invalid.
    LLMCPP_HELPER void advanceDivider(const In& in, const Q& q, const Tmp& t, D& d) {
      constexpr uint64_t signBit = 1ull << Q::DATA_WIDTH;
      constexpr uint64_t dividerMask = signBit | (signBit - 1);
      constexpr uint64_t dataSign = signBit >> 1;
      if (t.rst_divider) {
        d.regQuickPhase = Q::FINISHED;
        d.regQ = d.regR = 0;
        d.regGetRemainder = false;
      } else if (t.divReq) {
        const bool isSigned = !(in.port_divCode & Q::AC_DIVU);
        const bool signZ = isSigned && (in.port_dataInA & dataSign);
        const bool signD = isSigned && (in.port_dataInB & dataSign);
        const auto dividend = in.port_dataInA | (signZ ? signBit : 0);
        d.regZ = dividend;
        d.regD = in.port_dataInB | (signD ? signBit : 0);
        d.regGetRemainder = in.port_divCode >= Q::AC_REM;
        d.regQ = 0;
        d.regR = signZ ? dividerMask : 0;
        d.regCounter = CountSignificantBits(dividend, signZ);
        d.regQuickPhase = Q::FIRSTBIT;
      } else if (q.regQuickPhase == Q::FIRSTBIT || q.regQuickPhase == Q::ITERATING) {
        // Nonrestoring step: pick the add/subtract from the OLD remainder sign.
        const bool addDivisor = (q.regR ^ q.regD) & signBit;
        const auto shiftedR = (q.regR << 1) | sv::bits(q.regZ, q.regCounter - 1, 1);
        d.regR = (addDivisor ? shiftedR + q.regD : shiftedR - q.regD) & dividerMask;
        d.regQ = q.regQuickPhase == Q::FIRSTBIT ? (addDivisor ? dividerMask : 0)
                 : ((q.regQ << 1) | !addDivisor) & dividerMask;
        d.regCounter = q.regCounter - 1;
        d.regQuickPhase = q.regCounter == 1 ? Q::COMPENSATING : Q::ITERATING;
      } else if (q.regQuickPhase == Q::COMPENSATING) {
        // Decode the redundant quotient and, if needed, round toward zero.
        uint64_t quotient = (q.regQ << 1) + 1;
        uint64_t remainder = q.regR;
        if (!q.regD) {
          quotient = dividerMask;
          remainder = q.regZ;
        } else if (q.regR) {
          const bool wrongSign = (q.regR ^ q.regZ) & signBit;
          if (q.regR == q.regD) {
            remainder -= q.regD;
            ++quotient;
          } else if (q.regR == ((0ull - q.regD) & dividerMask) ||
                     (wrongSign && ((q.regR ^ q.regD) & signBit))) {
            remainder += q.regD;
            --quotient;
          } else if (wrongSign) {
            remainder -= q.regD;
            ++quotient;
          }
        }
        // Signed MIN / -1 wraps when the quotient is sliced to DATA_WIDTH.
        d.regQ = quotient & dividerMask;
        d.regR = remainder & dividerMask;
        d.regQuickPhase = Q::FINISHED;
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 5 outputs:
    //   port_divPendingDst_0 port_divReserved port_divWriteData port_divWritePtr port_mulDataOut
    out.port_divPendingDst_0 = q.regOpDst;
    out.port_divReserved = q.regPhase == Q::RESERVED;
    out.port_divWriteData = sv::bits(q.regGetRemainder ? q.regR : q.regQ, 0, Q::DATA_WIDTH);
    out.port_divWritePtr = q.regActiveListPtr;
    out.port_mulDataOut = q.mulPipe[Q::MUL_REGS - 1];
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 3 outputs:
    //   port_divBusy port_divFree port_divWriteValid
    //   inputs that become readable at this phase (17):
    //     port_acquireActiveListPtr port_acquireOpDst_0 port_dataInA port_dataInB port_divAcquire port_divCode
    //     port_divPassedRW port_divReq port_divWriteReady port_mulCode port_mulGetUpper port_rst port_stall
    //     recovery_flushAllInsns recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    dividerControl(in, q, t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // MulDivUnit.sv:78: Only reset or acquisition overwrites the saved destination.
    d.regPhase = t.nextPhase;
    if (in.port_rst || t.acquire) {
      d.regActiveListPtr = t.acquire ? in.port_acquireActiveListPtr : 0;
      d.regOpDst = t.acquire ? in.port_acquireOpDst_0 : 0;
    }
    if (t.rst_divider || t.acquire) d.regPassedRW = false;
    else if (in.port_divPassedRW) d.regPassedRW = true;

    advanceMultiplier(in, q, d);
    advanceDivider(in, q, t, d);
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
