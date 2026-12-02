// FetchStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module FetchStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/FetchStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/FetchStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/FetchStage_io.h"
struct FetchStage {
  using In = FetchStage_In; using Out = FetchStage_Out; using Care = FetchStage_Care; using Out_S = FetchStage_Out_S;
  using In_0 = FetchStage_In_0; using Out_0 = FetchStage_Out_0;
  using In_1 = FetchStage_In_1; using Out_1 = FetchStage_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using Prev = FetchStage_io::prev_nextStage_t;
      using PipeReg = rsd_cfg::uint_for_t<Prev::W>;
      using Prediction = rsd_cfg::uint_for_t<rsd::pk::BranchPred::W>;
      bool regStall{};
      llmcpp::DArr<PipeReg, rsd_cfg::FETCH_WIDTH> pipeReg;
      llmcpp::DArr<Prediction, rsd_cfg::FETCH_WIDTH> regBrPred;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      using LaneMask = rsd_cfg::uint_for_t<rsd_cfg::FETCH_WIDTH>;
      using PC_Path = rsd_cfg::uint_for_t<rsd_cfg::PC_WIDTH>;
      using Prediction = Q::Prediction;
      LaneMask valid{};
      LaneMask isFlushed{};
      PC_Path pc[rsd_cfg::FETCH_WIDTH]{};
      Prediction brPred[rsd_cfg::FETCH_WIDTH]{};
      bool miss{};
      bool stall{};
      bool beginStall{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // FetchStage.sv: state publishes the resident fetch group and cache address;
    // ph_0 computes the miss request and fresh prediction; ph_1 applies controller feedback.
    using Prev = Q::Prev;
    using Prediction = Q::Prediction;
    using PC_Path = Tmp::PC_Path;
    using LaneMask = Tmp::LaneMask;
    static constexpr int FETCH_WIDTH = rsd_cfg::FETCH_WIDTH;

    // FetchStage.sv:40 Check for a cache miss at the head of the fetch group.
    LLMCPP_HELPER void CacheMiss(const In_0& in, Tmp& t, Out_0& out) {
      t.miss = (t.valid & 1) && !in.port_icReadHit_0;
      out.ctrl_ifStageSendBubbleLower = t.miss;
    }

    // FetchStage.sv:48 Use the controller's response to detect entry into a stall.
    LLMCPP_HELPER void PipelineControl(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
      t.stall = FetchStage_io::ctrl_ifStage_t::stall(in.ctrl_ifStage);
      t.beginStall = !q.regStall && t.stall;
      out.perfCounter_icMiss = t.beginStall && t.miss;
    }

    // FetchStage.sv:70 Load the incoming group, or clear only newly flushed valids on a stall.
    LLMCPP_HELPER void UpdatePipeReg(const In& in, const Q& q, const Tmp& t, D& d) {
      if (in.port_rst || !t.stall) {
        const std::array incoming{in.prev_nextStage_0, in.prev_nextStage_1};
        for (int lane = 0; lane < FETCH_WIDTH; ++lane)
          d.pipeReg.at(lane) = in.port_rst ? 0 : incoming[lane];
      } else {
        for (uint64_t lanes = t.isFlushed; lanes; lanes &= lanes - 1) {
          const int lane = __builtin_ctzll(lanes);
          auto pipeReg = q.pipeReg[lane];
          Prev::set_valid(pipeReg, false);
          d.pipeReg.at(lane) = pipeReg;
        }
      }
    }

    // FetchStage.sv:101 Save the prediction for the group on the first stalled cycle.
    LLMCPP_HELPER void UpdateRegBrPred(const In& in, const Tmp& t, D& d) {
      if (in.port_rst || t.beginStall) {
        for (int lane = 0; lane < FETCH_WIDTH; ++lane)
          d.regBrPred.at(lane) = in.port_rst ? 0 : t.brPred[lane];
      }
    }

    // FetchStage.sv:116 Form the current prediction and flush lanes after the first taken branch.
    LLMCPP_HELPER void BranchPrediction(const In_0& in, const Q& q, Tmp& t) {
      if (q.regStall) return; // The prediction is already saved and no new lanes are flushed.
      using BrPred = rsd::pk::BranchPred;
      const std::array taken{in.port_brPredTaken_0, in.port_brPredTaken_1};
      const std::array btb{in.port_btbOut_0, in.port_btbOut_1};
      const std::array history{in.port_brGlobalHistory_0, in.port_brGlobalHistory_1};
      const std::array pht{in.port_phtPrevValue_0, in.port_phtPrevValue_1};
      LaneMask takenValid = 0;
      for (int lane = 0; lane < FETCH_WIDTH; ++lane) {
        const uint64_t bit = uint64_t{1} << lane;
        auto& brPred = t.brPred[lane];
        BrPred::set_predAddr(brPred, taken[lane] ? btb[lane] : t.pc[lane] + rsd_cfg::INSN_BYTE_WIDTH);
        BrPred::set_predTaken(brPred, taken[lane]);
        BrPred::set_globalHistory(brPred, history[lane]);
        BrPred::set_phtPrevValue(brPred, pht[lane]);
        if (taken[lane]) takenValid |= t.valid & bit;
      }
      if (takenValid) {
        const uint64_t first = uint64_t{1} << __builtin_ctzll(takenValid);
        t.isFlushed = t.valid & ~(first | (first - 1));
      }
    }

    // FetchStage.sv:154 Publish the group, history update enables, and cache lookup address.
    LLMCPP_HELPER void CacheAccess(const Q& q, Tmp& t, Out_S& out) {
      const std::array fetchStagePC{&out.port_fetchStagePC_0, &out.port_fetchStagePC_1};
      const std::array fetchStageIsValid{&out.port_fetchStageIsValid_0, &out.port_fetchStageIsValid_1};
      const std::array updateBrHistory{&out.port_updateBrHistory_0, &out.port_updateBrHistory_1};
      for (int lane = 0; lane < FETCH_WIDTH; ++lane) {
        const auto& pipeReg = q.pipeReg[lane];
        const bool valid = Prev::valid(pipeReg);
        t.valid |= uint64_t{valid} << lane;
        *fetchStageIsValid[lane] = valid;
        *fetchStagePC[lane] = t.pc[lane] = Prev::pc(pipeReg);
        *updateBrHistory[lane] = !q.regStall && valid;
      }
      out.ctrl_ifStageEmpty = !t.valid;
      out.port_icRE = t.valid & 1;
      out.port_icReadAddrIn = ToPhyAddrFromLogical(ToAddrFromPC(t.pc[0]));
    }

    // FetchStage.sv:174 Send instructions and predictions to predecode.
    LLMCPP_HELPER void NextStage(const In_1& in, const Q& q, const Tmp& t, Out_1& out) {
      using Next = FetchStage_io::port_nextStage_t;
      const bool clear = FetchStage_io::ctrl_ifStage_t::clear(in.ctrl_ifStage);
      const LaneMask valid = (t.stall || clear || in.port_rst) ? 0 : t.valid & ~t.isFlushed;
      const std::array icReadDataOut{in.port_icReadDataOut_0, in.port_icReadDataOut_1};
      const std::array nextStage{&out.port_nextStage_0, &out.port_nextStage_1};
      for (int lane = 0; lane < FETCH_WIDTH; ++lane) {
        const uint64_t bit = uint64_t{1} << lane;
        auto& entry = *nextStage[lane];
        entry = 0;
        Next::set_valid(entry, (valid & bit) != 0);
        Next::set_pc(entry, t.pc[lane]);
        Next::set_brPred(entry, q.regStall ? q.regBrPred[lane] : t.brPred[lane]);
        Next::set_insn(entry, (t.valid & bit) ? icReadDataOut[lane] : 0);
      }
    }

    // MemoryMapTypes.sv:54 Expand the PC tag only in the compressed-PC configuration.
    LLMCPP_HELPER rsd_cfg::uint_for_t<rsd_cfg::ADDR_WIDTH> ToAddrFromPC(PC_Path pc) {
      using namespace rsd_cfg;
      using AddrPath = uint_for_t<ADDR_WIDTH>;
      AddrPath addr = pc;
      if constexpr (PC_WIDTH != ADDR_WIDTH) {
        addr = (sv::bits(pc, PC_WIDTH - 1, 1) << (ADDR_WIDTH - 1)) |
            sv::bits(pc, 0, PC_WIDTH - 1);
      }
      return addr;
    }

    // MemoryMapTypes.sv:226 Map the logical region to its physical base and cache/IO flags.
    LLMCPP_HELPER rsd_cfg::uint_for_t<rsd_cfg::PHY_ADDR_WIDTH> ToPhyAddrFromLogical(rsd_cfg::uint_for_t<rsd_cfg::ADDR_WIDTH> logAddr) {
      using namespace rsd_cfg;
      using PhyAddr = FetchStage_io::port_icReadAddrIn_t;
      struct Region {
        uint_for_t<ADDR_WIDTH> begin, end;
        uint_for_t<PHY_RAW_ADDR_WIDTH> base;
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
      uint_for_t<PhyAddr::W> phyAddr = 0;
      for (const auto& region : regions) {
        if (region.begin <= logAddr && logAddr <= region.end) {
          PhyAddr::set_addr(phyAddr, region.base + sv::bits(logAddr, 0, region.offsetWidth));
          PhyAddr::set_isUncachable(phyAddr, region.isUncachable);
          PhyAddr::set_isIO(phyAddr, region.isIO);
          return phyAddr;
        }
      }
      PhyAddr::set_addr(phyAddr, sv::bits(0xCCCCCCCCu, 0, PHY_RAW_ADDR_WIDTH));
      return phyAddr;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 9 outputs:
    //   ctrl_ifStageEmpty port_fetchStageIsValid_0 port_fetchStageIsValid_1 port_fetchStagePC_0 port_fetchStagePC_1
    //   port_icRE port_icReadAddrIn port_updateBrHistory_0 port_updateBrHistory_1
    CacheAccess(q, t, out);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 1 outputs:
    //   ctrl_ifStageSendBubbleLower
    //   inputs that become readable at this phase (13):
    //     port_brGlobalHistory_0 port_brGlobalHistory_1 port_brPredTaken_0 port_brPredTaken_1 port_btbOut_0
    //     port_btbOut_1 port_icReadDataOut_0 port_icReadDataOut_1 port_icReadHit_0 port_icReadHit_1
    //     port_phtPrevValue_0 port_phtPrevValue_1 port_rst
    CacheMiss(in, t, out);
    BranchPrediction(in, q, t);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 3 outputs:
    //   perfCounter_icMiss port_nextStage_0 port_nextStage_1
    //   inputs that become readable at this phase (2):
    //     ctrl_ifStage prev_predNextPC
    PipelineControl(in, q, t, out);
    NextStage(in, q, t, out);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // FetchStage.sv:26 Remember the current stall independently of the pipeline payload.
    d.regStall = !in.port_rst && t.stall;
    UpdatePipeReg(in, q, t, d);
    UpdateRegBrPred(in, t, d);
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    ph_1(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<FetchStage::In, FetchStage_In> && std::is_same_v<FetchStage::Out, FetchStage_Out> && FetchStage::kFrameV3, "FetchStage: the generated frame was changed");
