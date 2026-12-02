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
      // NextPCStage.sv:75-85: registered stall used to detect the first stalled cycle.
      bool regStall{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // Combinational values shared by the later source sections.
      uint32_t predNextPC{};
      bool stall{};
      bool clear{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Model of NextPCStage: ph_0 performs branch prediction, ph_1 selects the
    // I-cache address, ph_2 updates the PC/fetch lanes, and ph_next clocks regStall.
    using Ctrl = NextPCStage_io::ctrl_npStage_t;
    using Phy = NextPCStage_io::port_icNextReadAddrIn_t;
    using NextStage = NextPCStage_io::port_nextStage_t;

    // NextPCStage.sv:18-21 StepOverCacheLine.
    LLMCPP_HELPER bool StepOverCacheLine(uint32_t pc1, uint32_t pc2) {
      return ((pc1 ^ pc2) >> rsd_cfg::ICACHE_LINE_BYTE_NUM_BIT_WIDTH) & 1;
    }

    // MemoryMapTypes.sv:54-60 ToAddrFromPC (identity for the full-width PC).
    LLMCPP_HELPER uint32_t ToAddrFromPC(uint32_t pc) {
      if constexpr (rsd_cfg::PC_WIDTH == rsd_cfg::ADDR_WIDTH) return pc;
      else {
        const uint32_t lowMask = (uint32_t{1} << (rsd_cfg::PC_WIDTH - 1)) - 1;
        const uint32_t high = (pc >> (rsd_cfg::PC_WIDTH - 1)) & 1;
        return (high << (rsd_cfg::ADDR_WIDTH - 1)) | (pc & lowMask);
      }
    }

    // MemoryMapTypes.sv:226-270 ToPhyAddrFromLogical.
    LLMCPP_HELPER uint32_t ToPhyAddrFromLogical(uint32_t logAddr) {
      uint32_t phyAddr{};
      uint32_t rawAddr = 0xCCCCCCCCu;
      bool uncachable = false, isIO = false;
      if (logAddr >= rsd_cfg::LOG_ADDR_ROM_BEGIN && logAddr <= rsd_cfg::LOG_ADDR_ROM_END) {
        const uint32_t mask = (uint32_t{1} << rsd_cfg::LOG_ADDR_ROM_ADDR_BIT_WIDTH) - 1;
        rawAddr = rsd_cfg::PHY_ADDR_ROM_BASE + (logAddr & mask);
      }
      else if (logAddr >= rsd_cfg::LOG_ADDR_RAM_BEGIN && logAddr <= rsd_cfg::LOG_ADDR_RAM_END) {
        const uint32_t mask = (uint32_t{1} << rsd_cfg::LOG_ADDR_RAM_ADDR_BIT_WIDTH) - 1;
        rawAddr = rsd_cfg::PHY_ADDR_RAM_BASE + (logAddr & mask);
      }
      else if (logAddr >= rsd_cfg::LOG_ADDR_UNCACHABLE_BEGIN && logAddr <= rsd_cfg::LOG_ADDR_UNCACHABLE_END) {
        const uint32_t mask = (uint32_t{1} << rsd_cfg::LOG_ADDR_UNCACHABLE_ADDR_BIT_WIDTH) - 1;
        rawAddr = rsd_cfg::PHY_ADDR_UNCACHABLE_BASE + (logAddr & mask);
        uncachable = true;
      }
      else if (logAddr >= rsd_cfg::LOG_ADDR_SERIAL_BEGIN && logAddr <= rsd_cfg::LOG_ADDR_SERIAL_END) {
        const uint32_t mask = (uint32_t{1} << rsd_cfg::LOG_ADDR_SERIAL_ADDR_BIT_WIDTH) - 1;
        rawAddr = rsd_cfg::PHY_ADDR_SERIAL_BASE + (logAddr & mask);
        uncachable = isIO = true;
      }
      else if (logAddr >= rsd_cfg::LOG_ADDR_CLINT_BEGIN && logAddr <= rsd_cfg::LOG_ADDR_CLINT_END) {
        const uint32_t mask = (uint32_t{1} << rsd_cfg::LOG_ADDR_CLINT_ADDR_BIT_WIDTH) - 1;
        rawAddr = rsd_cfg::PHY_ADDR_CLINT_BASE + (logAddr & mask);
        uncachable = isIO = true;
      }
      else if (logAddr >= rsd_cfg::LOG_ADDR_PLIC_BEGIN && logAddr <= rsd_cfg::LOG_ADDR_PLIC_END) {
        const uint32_t mask = (uint32_t{1} << rsd_cfg::LOG_ADDR_PLIC_ADDR_BIT_WIDTH) - 1;
        rawAddr = rsd_cfg::PHY_ADDR_PLIC_BASE + (logAddr & mask);
        uncachable = isIO = true;
      }
      Phy::set_isUncachable(phyAddr, uncachable);
      Phy::set_isIO(phyAddr, isIO);
      Phy::set_addr(phyAddr, rawAddr);
      return phyAddr;
    }

    // NextPCStage.sv:133-168 Branch Prediction.
    LLMCPP_HELPER uint32_t BranchPrediction(const In_0& in, const Q& q) {
      if (in.recovery_toRecoveryPhase) return in.recovery_recoveredPC_FromRwCommit;
      if (in.recovery_recoverFromRename) return in.recovery_recoveredPC_FromRename;

      uint32_t predNextPC = in.port_pcOut;
      const uint8_t brPredTaken[rsd_cfg::FETCH_WIDTH] = {
        in.next_brPredTaken_0, in.next_brPredTaken_1
      };
      const uint8_t btbHit[rsd_cfg::FETCH_WIDTH] = {
        in.next_btbHit_0, in.next_btbHit_1
      };
      const uint8_t fetchStageIsValid[rsd_cfg::FETCH_WIDTH] = {
        in.next_fetchStageIsValid_0, in.next_fetchStageIsValid_1
      };
      const uint32_t btbOut[rsd_cfg::FETCH_WIDTH] = {
        in.next_btbOut_0, in.next_btbOut_1
      };
      for (int i = 0; i < rsd_cfg::FETCH_WIDTH; ++i) {
        if (!q.regStall && fetchStageIsValid[i] && btbHit[i] && brPredTaken[i]) {
          predNextPC = btbOut[i];
          break;
        }
      }
      return predNextPC;
    }

    // NextPCStage.sv:224-241 I-cache Access.
    LLMCPP_HELPER uint32_t ICacheAccess(const In_1& in, const Tmp& t) {
      const uint32_t fetchStagePhyAddr =
        ToPhyAddrFromLogical(ToAddrFromPC(in.next_fetchStagePC_0));
      const uint32_t predNextPhyAddr = ToPhyAddrFromLogical(ToAddrFromPC(t.predNextPC));
      return (in.next_fetchStageIsValid_0 && t.stall) ? fetchStagePhyAddr : predNextPhyAddr;
    }

    // NextPCStage.sv:182-218 Updating PC and constructing nextStage.
    LLMCPP_HELPER void UpdatingPC(const In_2& in, const Q& q, const Tmp& t, Out_2& out) {
      const bool beginStall = !q.regStall && t.stall;
      if (in.port_interruptAddrWE) out.port_pcIn = in.port_interruptAddrIn;
      else if (beginStall) out.port_pcIn = t.predNextPC;
      else {
        out.port_pcIn = t.predNextPC + rsd_cfg::FETCH_WIDTH * rsd_cfg::INSN_BYTE_WIDTH;
        for (int i = 1; i < rsd_cfg::FETCH_WIDTH; ++i) {
          const uint32_t pc = t.predNextPC + i * rsd_cfg::INSN_BYTE_WIDTH;
          if (StepOverCacheLine(t.predNextPC, pc)) {
            out.port_pcIn = pc;
            break;
          }
        }
      }

      uint64_t nextStage[rsd_cfg::FETCH_WIDTH]{};
      for (int i = 0; i < rsd_cfg::FETCH_WIDTH; ++i) {
        const uint32_t pc = t.predNextPC + i * rsd_cfg::INSN_BYTE_WIDTH;
        const bool valid = !(in.port_interruptAddrWE || t.clear || StepOverCacheLine(t.predNextPC, pc));
        NextStage::set_pc(nextStage[i], pc);
        NextStage::set_valid(nextStage[i], valid);
      }
      out.port_nextStage_0 = nextStage[0];
      out.port_nextStage_1 = nextStage[1];
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 1 outputs:
    //   ctrl_npStageSendBubbleLower
    // RSD_STOP_FETCH_ON_PRED_MISS is not enabled in this configuration.
    out.ctrl_npStageSendBubbleLower = 0;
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
    t.predNextPC = BranchPrediction(in, q);
    out.port_predNextPC = t.predNextPC;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 1 outputs:
    //   port_icNextReadAddrIn
    //   inputs that become readable at this phase (1):
    //     ctrl_npStage
    // NextPCStage.sv:88-130 Pipeline Control: decode the packed control port.
    t.stall = Ctrl::stall(in.ctrl_npStage);
    t.clear = Ctrl::clear(in.ctrl_npStage);
    out.port_icNextReadAddrIn = ICacheAccess(in, t);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_2(const In_2& in, const Q& q, Tmp& t, Out_2& out) {
    // >>> YOUR PHASE 2 OUTPUTS: write exactly these 4 outputs:
    //   port_nextStage_0 port_nextStage_1 port_pcIn port_pcWE
    //   inputs that become readable at this phase (1):
    //     port_interruptAddrWE
    // NextPCStage.sv:88-130 Pipeline Control.
    const bool beginStall = !q.regStall && t.stall;
    const bool writePC_FromOuter = in.recovery_toRecoveryPhase ||
      in.recovery_recoverFromRename || in.port_interruptAddrWE;
    out.port_pcWE = (writePC_FromOuter || !t.stall || beginStall) && !in.port_rst;
    UpdatingPC(in, q, t, out);
    // <<< END OF YOUR PHASE 2 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // NextPCStage.sv:75-85: reset has priority over the registered stall value.
    d.regStall = in.port_rst ? false : t.stall;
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
