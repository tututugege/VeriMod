// NextPCStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module NextPCStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/NextPCStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/NextPCStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/NextPCStage_io.h"
struct NextPCStage {
  using In = NextPCStage_In; using Out = NextPCStage_Out; using Care = NextPCStage_Care; using Out_S = NextPCStage_Out_S;
  using In_0 = NextPCStage_In_0; using Out_0 = NextPCStage_Out_0;
  using In_1 = NextPCStage_In_1; using Out_1 = NextPCStage_Out_1;
  using In_2 = NextPCStage_In_2; using Out_2 = NextPCStage_Out_2;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      bool regStall{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint32_t predNextPC{};
      bool stall{};
      bool beginStall{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // NextPCStage.sv: state emits the bubble signal, phase 0 predicts the PC,
    // phase 1 selects the cache address, and phase 2 updates PC and fetch lanes.
    // NextPCStage.sv:13 Test the cache-line boundary bit for sequential PCs.
    LLMCPP_HELPER bool StepOverCacheLine(uint32_t pc1, uint32_t pc2) {
      return ((pc1 ^ pc2) >> rsd_cfg::ICACHE_LINE_BYTE_NUM_BIT_WIDTH) & 1u;
    }

    // NextPCStage.sv:207 Translate the selected instruction-cache PC.
    LLMCPP_HELPER uint32_t ToPhyAddrFromPC(uint32_t pc) {
      using namespace rsd_cfg;
      using Addr = NextPCStage_io::port_icNextReadAddrIn_t;
      struct Region {
        uint32_t first, last, base;
        unsigned offsetWidth;
        bool uncachable, io;
      };
      constexpr Region regions[] = {
        {LOG_ADDR_ROM_BEGIN, LOG_ADDR_ROM_END, PHY_ADDR_ROM_BASE, LOG_ADDR_ROM_ADDR_BIT_WIDTH, false, false},
        {LOG_ADDR_RAM_BEGIN, LOG_ADDR_RAM_END, PHY_ADDR_RAM_BASE, LOG_ADDR_RAM_ADDR_BIT_WIDTH, false, false},
        {LOG_ADDR_UNCACHABLE_BEGIN, LOG_ADDR_UNCACHABLE_END, PHY_ADDR_UNCACHABLE_BASE,
         LOG_ADDR_UNCACHABLE_ADDR_BIT_WIDTH, true, false},
        {LOG_ADDR_SERIAL_BEGIN, LOG_ADDR_SERIAL_END, PHY_ADDR_SERIAL_BASE, LOG_ADDR_SERIAL_ADDR_BIT_WIDTH, true, true},
        {LOG_ADDR_CLINT_BEGIN, LOG_ADDR_CLINT_END, PHY_ADDR_CLINT_BASE, LOG_ADDR_CLINT_ADDR_BIT_WIDTH, true, true},
        {LOG_ADDR_PLIC_BEGIN, LOG_ADDR_PLIC_END, PHY_ADDR_PLIC_BASE, LOG_ADDR_PLIC_ADDR_BIT_WIDTH, true, true},
      };
      if constexpr (PC_WIDTH < ADDR_WIDTH) {
        const uint32_t tag = (pc >> (PC_WIDTH - 1)) << (ADDR_WIDTH - 1);
        pc = tag | (pc & ((1u << (PC_WIDTH - 1)) - 1));
      }
      uint32_t packed = 0;
      for (const auto& region : regions) {
        if (pc >= region.first && pc <= region.last) {
          Addr::set_addr(packed, region.base + (pc & ((1u << region.offsetWidth) - 1)));
          Addr::set_isUncachable(packed, region.uncachable);
          Addr::set_isIO(packed, region.io);
          return packed;
        }
      }
      Addr::set_addr(packed, 0xCCCCCCCCu);
      return packed;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 1 outputs:
    //   ctrl_npStageSendBubbleLower
    out.ctrl_npStageSendBubbleLower = false;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 1 outputs:
    //   port_predNextPC
    //   inputs that become readable at this phase (20):
    //     next_brPredTaken_0 next_brPredTaken_1 next_btbHit_0 next_btbHit_1 next_btbOut_0 next_btbOut_1
    //     next_fetchStageIsValid_0 next_fetchStageIsValid_1 next_fetchStagePC_0 next_fetchStagePC_1 port_brResult_0
    //     port_brResult_1 port_interruptAddrIn port_pcOut port_rst recovery_recoverFromRename
    //     recovery_recoveredPC_FromRename recovery_recoveredPC_FromRwCommit recovery_toCommitPhase
    //     recovery_toRecoveryPhase
    if (in.recovery_toRecoveryPhase) {
      t.predNextPC = in.recovery_recoveredPC_FromRwCommit;
    } else if (in.recovery_recoverFromRename) {
      t.predNextPC = in.recovery_recoveredPC_FromRename;
    } else if (!q.regStall && in.next_fetchStageIsValid_0 && in.next_btbHit_0 && in.next_brPredTaken_0) {
      t.predNextPC = in.next_btbOut_0;
    } else if (!q.regStall && in.next_fetchStageIsValid_1 && in.next_btbHit_1 && in.next_brPredTaken_1) {
      t.predNextPC = in.next_btbOut_1;
    } else {
      t.predNextPC = in.port_pcOut;
    }
    out.port_predNextPC = t.predNextPC;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   port_icNextReadAddrIn
    //   inputs that become readable at this phase (1):
    //     ctrl_npStage
    t.stall = NextPCStage_io::ctrl_npStage_t::stall(in.ctrl_npStage);
    t.beginStall = !q.regStall && t.stall;
    const uint32_t cachePC = t.stall && in.next_fetchStageIsValid_0
        ? in.next_fetchStagePC_0 : t.predNextPC;
    out.port_icNextReadAddrIn = ToPhyAddrFromPC(cachePC);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 4 outputs:
    //   port_nextStage_0 port_nextStage_1 port_pcIn port_pcWE
    //   inputs that become readable at this phase (1):
    //     port_interruptAddrWE
    using namespace rsd_cfg;
    using Lane = NextPCStage_io::port_nextStage_t;
    constexpr uint32_t pcMask = (uint64_t{1} << PC_WIDTH) - 1;
    const bool clear = NextPCStage_io::ctrl_npStage_t::clear(in.ctrl_npStage);
    const bool writePC_FromOuter =
        in.recovery_toRecoveryPhase || in.recovery_recoverFromRename || in.port_interruptAddrWE;
    out.port_pcWE = (writePC_FromOuter || !t.stall || t.beginStall) && !in.port_rst;

    const uint32_t lane1PC = (t.predNextPC + INSN_BYTE_WIDTH) & pcMask;
    const bool crossesLine = StepOverCacheLine(t.predNextPC, lane1PC);
    if (in.port_interruptAddrWE) {
      out.port_pcIn = in.port_interruptAddrIn;
    } else if (t.beginStall) {
      out.port_pcIn = t.predNextPC;
    } else {
      out.port_pcIn = crossesLine ? lane1PC : (t.predNextPC + FETCH_WIDTH * INSN_BYTE_WIDTH) & pcMask;
    }

    const bool valid = !in.port_interruptAddrWE && !clear;
    out.port_nextStage_0 = 0;
    Lane::set_pc(out.port_nextStage_0, t.predNextPC);
    Lane::set_valid(out.port_nextStage_0, valid);
    out.port_nextStage_1 = 0;
    Lane::set_pc(out.port_nextStage_1, lane1PC);
    Lane::set_valid(out.port_nextStage_1, valid && !crossesLine);
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    d.regStall = !in.port_rst && t.stall;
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
static_assert(std::is_same_v<NextPCStage::In, NextPCStage_In> && std::is_same_v<NextPCStage::Out, NextPCStage_Out> && NextPCStage::kFrameV3, "NextPCStage: the generated frame was changed");
