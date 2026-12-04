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
      bool regStall{};
      llmcpp::DArr<uint64_t, rsd_cfg::FETCH_WIDTH> pipeReg;
      llmcpp::DArr<uint64_t, rsd_cfg::FETCH_WIDTH> regBrPred;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint64_t brPred[rsd_cfg::FETCH_WIDTH]{};
      bool isFlushed[rsd_cfg::FETCH_WIDTH]{};
      bool sendBubbleLower{};
      bool stall{};
      bool beginStall{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // FetchStage publishes the registered fetch request in ph_state, evaluates
    // cache miss and branch prediction in ph_0, and gates dispatch in ph_1.
    using PipeReg = FetchStage_io::prev_nextStage_t;
    using BranchPred = rsd::pk::BranchPred;
    using NextStage = FetchStage_io::port_nextStage_t;
    using Control = FetchStage_io::ctrl_ifStage_t;

    // FetchStage.sv:106 Form the prediction before stall selects the saved one.
    LLMCPP_HELPER uint64_t predict(uint32_t pc, bool taken, uint32_t target,
                                   uint16_t history, uint8_t pht) {
      uint64_t prediction = 0;
      BranchPred::set_predAddr(prediction, taken ? target : pc + rsd_cfg::INSN_BYTE_WIDTH);
      BranchPred::set_predTaken(prediction, taken);
      BranchPred::set_globalHistory(prediction, history);
      BranchPred::set_phtPrevValue(prediction, pht);
      return prediction;
    }

    // FetchStage.sv:148 Convert the fetch PC through the configured memory map.
    LLMCPP_HELPER uint32_t physicalAddress(uint32_t pc) {
      using namespace rsd_cfg;
      using Address = FetchStage_io::port_icReadAddrIn_t;
      const uint32_t logical = PC_WIDTH == ADDR_WIDTH ? pc :
          ((pc >> (PC_WIDTH - 1)) << (ADDR_WIDTH - 1)) |
          (pc & ((1ull << (PC_WIDTH - 1)) - 1));
      struct Region {
        uint32_t begin, end, base;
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
      uint32_t address = 0;
      for (const auto& region : regions) {
        if (logical >= region.begin && logical <= region.end) {
          Address::set_addr(address, region.base + (logical & ((1ull << region.offsetWidth) - 1)));
          Address::set_isUncachable(address, region.uncachable);
          Address::set_isIO(address, region.io);
          return address;
        }
      }
      Address::set_addr(address, 0xCCCCCCCCu);
      return address;
    }

    // FetchStage.sv:169 Gate validity while retaining the lane's payload.
    LLMCPP_HELPER llmcpp::u128 dispatch(uint64_t lane, bool blocked,
                                       uint64_t prediction, uint32_t insn) {
      const bool valid = PipeReg::valid(lane);
      llmcpp::u128 result{};
      NextStage::set_valid(result, valid && !blocked);
      NextStage::set_pc(result, PipeReg::pc(lane));
      NextStage::set_brPred(result, prediction);
      NextStage::set_insn(result, valid ? insn : 0);
      return result;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 9 outputs:
    //   ctrl_ifStageEmpty port_fetchStageIsValid_0 port_fetchStageIsValid_1 port_fetchStagePC_0 port_fetchStagePC_1
    //   port_icRE port_icReadAddrIn port_updateBrHistory_0 port_updateBrHistory_1
    out.port_fetchStageIsValid_0 = PipeReg::valid(q.pipeReg[0]);
    out.port_fetchStageIsValid_1 = PipeReg::valid(q.pipeReg[1]);
    out.port_fetchStagePC_0 = PipeReg::pc(q.pipeReg[0]);
    out.port_fetchStagePC_1 = PipeReg::pc(q.pipeReg[1]);
    out.ctrl_ifStageEmpty = !out.port_fetchStageIsValid_0 && !out.port_fetchStageIsValid_1;
    out.port_icRE = out.port_fetchStageIsValid_0;
    out.port_icReadAddrIn = physicalAddress(out.port_fetchStagePC_0);
    out.port_updateBrHistory_0 = !q.regStall && out.port_fetchStageIsValid_0;
    out.port_updateBrHistory_1 = !q.regStall && out.port_fetchStageIsValid_1;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 1 outputs:
    //   ctrl_ifStageSendBubbleLower
    //   inputs that become readable at this phase (13):
    //     port_brGlobalHistory_0 port_brGlobalHistory_1 port_brPredTaken_0 port_brPredTaken_1 port_btbOut_0
    //     port_btbOut_1 port_icReadDataOut_0 port_icReadDataOut_1 port_icReadHit_0 port_icReadHit_1
    //     port_phtPrevValue_0 port_phtPrevValue_1 port_rst
    t.sendBubbleLower = PipeReg::valid(q.pipeReg[0]) && !in.port_icReadHit_0;
    out.ctrl_ifStageSendBubbleLower = t.sendBubbleLower;
    t.brPred[0] = predict(PipeReg::pc(q.pipeReg[0]), in.port_brPredTaken_0,
                          in.port_btbOut_0, in.port_brGlobalHistory_0, in.port_phtPrevValue_0);
    t.brPred[1] = predict(PipeReg::pc(q.pipeReg[1]), in.port_brPredTaken_1,
                          in.port_btbOut_1, in.port_brGlobalHistory_1, in.port_phtPrevValue_1);
    t.isFlushed[1] = !q.regStall && PipeReg::valid(q.pipeReg[0]) &&
                     in.port_brPredTaken_0 && PipeReg::valid(q.pipeReg[1]);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 3 outputs:
    //   perfCounter_icMiss port_nextStage_0 port_nextStage_1
    //   inputs that become readable at this phase (2):
    //     ctrl_ifStage prev_predNextPC
    t.stall = Control::stall(in.ctrl_ifStage);
    t.beginStall = !q.regStall && t.stall;
    out.perfCounter_icMiss = t.beginStall && t.sendBubbleLower;
    const bool blocked = t.stall || Control::clear(in.ctrl_ifStage) || in.port_rst;
    out.port_nextStage_0 = dispatch(q.pipeReg[0], blocked,
                                    q.regStall ? q.regBrPred[0] : t.brPred[0], in.port_icReadDataOut_0);
    out.port_nextStage_1 = dispatch(q.pipeReg[1], blocked || t.isFlushed[1],
                                    q.regStall ? q.regBrPred[1] : t.brPred[1], in.port_icReadDataOut_1);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    d.regStall = !in.port_rst && t.stall;
    if (in.port_rst || !t.stall) {
      d.pipeReg.at(0) = in.port_rst ? 0 : in.prev_nextStage_0;
      d.pipeReg.at(1) = in.port_rst ? 0 : in.prev_nextStage_1;
    } else if (t.isFlushed[1]) {
      PipeReg::set_valid(d.pipeReg.at(1), false);
    }
    if (in.port_rst || t.beginStall) {
      d.regBrPred.at(0) = in.port_rst ? 0 : t.brPred[0];
      d.regBrPred.at(1) = in.port_rst ? 0 : t.brPred[1];
    }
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
