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
      rsd_cfg::uint_for_t<rsd_cfg::PC_WIDTH> predNextPC{};
      bool stall{};
      bool clear{};
      bool beginStall{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // NextPCStage and its local address logic: ph_0 predicts, ph_1 selects the
    // cache address, and ph_2 emits PC control and the next fetch bundle.
    using PC_Path = rsd_cfg::uint_for_t<rsd_cfg::PC_WIDTH>;
    using AddrPath = rsd_cfg::uint_for_t<rsd_cfg::ADDR_WIDTH>;
    using PhyAddrPath = rsd_cfg::uint_for_t<rsd_cfg::PHY_ADDR_WIDTH>;
    using PipelineControll = NextPCStage_io::ctrl_npStage_t;
    using FetchStageRegPath = NextPCStage_io::port_nextStage_t;
    static_assert(rsd_cfg::FETCH_WIDTH == 2, "Update the flattened fetch lane bindings if FETCH_WIDTH changes");

    // NextPCStage.sv:18 Detect a sequential cache-line crossing.
    LLMCPP_HELPER bool StepOverCacheLine(PC_Path first, PC_Path next) {
      constexpr auto lineBit = rsd_cfg::ICACHE_LINE_BYTE_NUM_BIT_WIDTH;
      return sv::bits(first, lineBit, 1) != sv::bits(next, lineBit, 1);
    }

    // NextPCStage.sv:103 Pipeline control (interrupt write enable arrives in ph_2).
    LLMCPP_HELPER bool PCWriteEnable(const In_2& in, const Tmp& t) {
      const bool writePC_FromOuter = in.recovery_toRecoveryPhase ||
          in.recovery_recoverFromRename || in.port_interruptAddrWE;
      return !in.port_rst && (writePC_FromOuter || !t.stall || t.beginStall);
    }

    // NextPCStage.sv:138 Recovery redirects override the first taken BTB hit.
    LLMCPP_HELPER PC_Path PredictNextPC(const In_0& in, const Q& q) {
      if (in.recovery_toRecoveryPhase) return in.recovery_recoveredPC_FromRwCommit;
      if (in.recovery_recoverFromRename) return in.recovery_recoveredPC_FromRename;
      if (!q.regStall) {
        if (in.next_fetchStageIsValid_0 && in.next_btbHit_0 && in.next_brPredTaken_0)
          return in.next_btbOut_0;
        if (in.next_fetchStageIsValid_1 && in.next_btbHit_1 && in.next_brPredTaken_1)
          return in.next_btbOut_1;
      }
      return in.port_pcOut;
    }

    // NextPCStage.sv:175 Emit lane PCs and stop the sequential update at the first crossing.
    LLMCPP_HELPER void UpdatePC(const In_2& in, const Tmp& t, Out_2& out) {
      using namespace rsd_cfg;
      const bool suppressFetch = in.port_interruptAddrWE || t.clear;
      PC_Path sequentialPC = sv::bits(t.predNextPC + FETCH_WIDTH * INSN_BYTE_WIDTH, 0, PC_WIDTH);
      bool crossedLine = false;
      for (unsigned lane = 0; lane < FETCH_WIDTH; ++lane) {
        const PC_Path pc = sv::bits(t.predNextPC + lane * INSN_BYTE_WIDTH, 0, PC_WIDTH);
        const bool crossesLine = StepOverCacheLine(t.predNextPC, pc);
        if (crossesLine && !crossedLine) {
          sequentialPC = pc;
          crossedLine = true;
        }
        auto& nextStage = lane == 0 ? out.port_nextStage_0 : out.port_nextStage_1;
        nextStage = 0;
        FetchStageRegPath::set_pc(nextStage, pc);
        FetchStageRegPath::set_valid(nextStage, !suppressFetch && !crossesLine);
      }
      out.port_pcIn = in.port_interruptAddrWE ? in.port_interruptAddrIn :
          t.beginStall ? t.predNextPC : sequentialPC;
    }

    // NextPCStage.sv:227 Re-read the fetch-stage PC when a valid fetch is stalled.
    LLMCPP_HELPER PhyAddrPath CacheReadAddress(const In_1& in, const Tmp& t) {
      const PC_Path pc = in.next_fetchStageIsValid_0 && t.stall
          ? in.next_fetchStagePC_0 : t.predNextPC;
      // Translating only the selected PC gives the same result as the RTL mux.
      return ToPhyAddrFromLogical(ToAddrFromPC(pc));
    }

    // MemoryMapTypes.sv:54 Expand the address tag when PC compression is enabled.
    LLMCPP_HELPER AddrPath ToAddrFromPC(PC_Path pc) {
      using namespace rsd_cfg;
      if constexpr (PC_WIDTH == ADDR_WIDTH) return pc;
      return (sv::bits(pc, PC_WIDTH - 1, 1) << (ADDR_WIDTH - 1)) |
          sv::bits(pc, 0, PC_WIDTH - 1);
    }

    // MemoryMapTypes.sv:226 Translate the mapped address and set the cache/IO flags.
    LLMCPP_HELPER PhyAddrPath ToPhyAddrFromLogical(AddrPath logAddr) {
      using namespace rsd_cfg;
      using Packed = NextPCStage_io::port_icNextReadAddrIn_t;
      struct Region {
        AddrPath begin, end;
        PhyAddrPath base;
        int offsetWidth;
        bool isUncachable, isIO;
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
      PhyAddrPath phyAddr = 0;
      for (const auto& region : regions) {
        if (region.begin <= logAddr && logAddr <= region.end) {
          Packed::set_addr(phyAddr, region.base + sv::bits(logAddr, 0, region.offsetWidth));
          Packed::set_isUncachable(phyAddr, region.isUncachable);
          Packed::set_isIO(phyAddr, region.isIO);
          return phyAddr;
        }
      }
      Packed::set_addr(phyAddr, sv::bits(0xCCCCCCCCu, 0, PHY_RAW_ADDR_WIDTH));
      return phyAddr;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 1 outputs:
    //   ctrl_npStageSendBubbleLower
    // RSD_STOP_FETCH_ON_PRED_MISS is disabled in this configuration.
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
    t.predNextPC = PredictNextPC(in, q);
    out.port_predNextPC = t.predNextPC;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   port_icNextReadAddrIn
    //   inputs that become readable at this phase (1):
    //     ctrl_npStage
    t.stall = PipelineControll::stall(in.ctrl_npStage);
    t.clear = PipelineControll::clear(in.ctrl_npStage);
    t.beginStall = !q.regStall && t.stall;
    out.port_icNextReadAddrIn = CacheReadAddress(in, t);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 4 outputs:
    //   port_nextStage_0 port_nextStage_1 port_pcIn port_pcWE
    //   inputs that become readable at this phase (1):
    //     port_interruptAddrWE
    out.port_pcWE = PCWriteEnable(in, t);
    UpdatePC(in, t, out);
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // NextPCStage.sv:94 Track stalls across clock edges; debug SIDs have no output here.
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
