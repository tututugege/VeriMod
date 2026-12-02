// BranchPredictor model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module BranchPredictor, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/BranchPredictor_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/BranchPredictor_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/BranchPredictor_io.h"
struct BranchPredictor {
  using In = BranchPredictor_In; using Out = BranchPredictor_Out; using Care = BranchPredictor_Care; using Out_S = BranchPredictor_Out_S;
  using In_0 = BranchPredictor_In_0; using Out_0 = BranchPredictor_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using History = rsd_cfg::uint_for_t<rsd_cfg::BRANCH_GLOBAL_HISTORY_BIT_WIDTH>;
      using Index = rsd_cfg::uint_for_t<rsd_cfg::PHT_ENTRY_NUM_BIT_WIDTH>;
      using Counter = rsd_cfg::uint_for_t<rsd_cfg::PHT_ENTRY_WIDTH>;
      using QueuePointer = rsd_cfg::uint_for_t<rsd_cfg::PHT_QUEUE_SIZE_BIT_WIDTH>;
      using QueueCount = rsd_cfg::uint_for_t<rsd_cfg::PHT_QUEUE_SIZE_BIT_WIDTH + 1>;

      History regBrGlobalHistory{};
      Index resetIndex{};
      llmcpp::DArr<Counter, rsd_cfg::PHT_ENTRY_NUM> pht;
      llmcpp::DArr<Counter, rsd_cfg::FETCH_WIDTH> phtRV;
      llmcpp::DArr<rsd::PhtQueueEntry, rsd_cfg::PHT_QUEUE_SIZE> phtQueue;
      QueuePointer headPtr{}, tailPtr{};
      QueueCount regCount{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::History nextBrGlobalHistory{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Gshare: state exposes the registered RAM reads and history, ph_0 predicts
    // directions and advances speculative history, and ph_next clocks the PHT,
    // update queue, reset sweep, and recovered history.
    using BrResult = BranchPredictor_io::port_brResult_t;
    using Addr = rsd_cfg::uint_for_t<rsd_cfg::ADDR_WIDTH>;
    static constexpr Q::Counter resetPhtValue = rsd_cfg::PHT_ENTRY_MAX / 2 + 1;

    // Gshare.sv:13 — XOR the history into the upper bits of the PHT index.
    LLMCPP_HELPER Q::Index ToPHT_Index_Global(Addr addr, Q::History gh) {
      using namespace rsd_cfg;
      constexpr int historyShift = PHT_ENTRY_NUM_BIT_WIDTH - BRANCH_GLOBAL_HISTORY_BIT_WIDTH;
      return sv::bits(addr, INSN_ADDR_BIT_WIDTH, PHT_ENTRY_NUM_BIT_WIDTH) ^
             (uint64_t{gh} << historyShift);
    }

    // Gshare.sv:97 — The reset sweep uses the old index on this edge.
    LLMCPP_HELPER void advanceResetIndex(const In& in, const Q& q, D& d) {
      d.resetIndex = in.port_rstStart ? 0 :
          sv::bits(q.resetIndex + 1, 0, rsd_cfg::PHT_ENTRY_NUM_BIT_WIDTH);
    }

    // Gshare.sv:146 — Stop evaluating later lanes only after a taken history update.
    LLMCPP_HELPER Q::History shiftHistory(Q::History history, bool taken) {
      return sv::bits((uint64_t{history} << 1) | taken, 0,
                      rsd_cfg::BRANCH_GLOBAL_HISTORY_BIT_WIDTH);
    }

    LLMCPP_HELPER bool predict(Q::Counter phtRV, bool btbHit, bool readIsCondBr,
                               bool updateBrHistory, uint8_t& brPredTaken,
                               Q::History& nextBrGlobalHistory) {
      brPredTaken = btbHit && sv::bits(phtRV, rsd_cfg::PHT_ENTRY_WIDTH - 1, 1);
      if (!btbHit || !readIsCondBr || !updateBrHistory) return false;
      nextBrGlobalHistory = shiftHistory(nextBrGlobalHistory, brPredTaken);
      return brPredTaken;
    }

    // Gshare.sv:171 — Train from the saved prediction counter and repair history.
    // The first valid result owns the write port; the second enters the FIFO.
    LLMCPP_HELPER void resolveBranch(const llmcpp::u128& brResult, Q::History& nextBrGlobalHistory,
                                    bool& updatePht, Q::Index& phtWA, Q::Counter& phtWV,
                                    const Q& q, D& d) {
      if (!BrResult::valid(brResult)) return;
      const auto globalHistory = BrResult::globalHistory(brResult);
      const bool execTaken = BrResult::execTaken(brResult);
      if (BrResult::mispred(brResult)) {
        nextBrGlobalHistory = BrResult::isCondBr(brResult) ?
            shiftHistory(globalHistory, execTaken) : globalHistory;
      }
      const auto addr = ToPHT_Index_Global(BrResult::brAddr(brResult), globalHistory);
      const auto prev = BrResult::phtPrevValue(brResult);
      const Q::Counter counter = execTaken ?
          (prev == rsd_cfg::PHT_ENTRY_MAX ? prev : prev + 1) : (prev ? prev - 1 : 0);
      if (!updatePht) {
        updatePht = true;
        phtWA = addr;
        phtWV = counter;
      } else {
        auto& entry = d.phtQueue.at(q.tailPtr);
        entry.phtWA = addr;
        entry.phtWV = counter;
        d.tailPtr = (q.tailPtr + 1) % rsd_cfg::PHT_QUEUE_SIZE;
        d.regCount = sv::bits(q.regCount + 1, 0, rsd_cfg::PHT_QUEUE_SIZE_BIT_WIDTH + 1);
      }
    }

    // Gshare.sv:220 / RAM.sv:858 — Consecutive word addresses have distinct
    // bank selects even after XOR, so capture each old counter directly.
    LLMCPP_HELPER void readPht(const In& in, const Q& q, Q::History nextBrGlobalHistory, D& d) {
      for (int lane = 0; lane < rsd_cfg::FETCH_WIDTH; ++lane) {
        const Q::Index phtRA = in.port_rst ? lane : ToPHT_Index_Global(
            in.port_predNextPC + lane * rsd_cfg::INSN_BYTE_WIDTH, nextBrGlobalHistory);
        d.phtRV.at(lane) = q.pht[phtRA];
      }
    }

    // Gshare.sv:228 / Queue.sv:17 — Drain one deferred update on an idle cycle.
    LLMCPP_HELPER void popPhtQueue(const Q& q, D& d) {
      if (!q.regCount) return;
      const auto& entry = q.phtQueue[q.headPtr];
      d.pht.at(entry.phtWA) = entry.phtWV;
      d.headPtr = (q.headPtr + 1) % rsd_cfg::PHT_QUEUE_SIZE;
      d.regCount = q.regCount - 1;
    }

    // Gshare.sv:239 — Reset initializes one PHT entry and one queue slot per edge.
    LLMCPP_HELPER void resetPht(const Q& q, D& d) {
      d.pht.at(q.resetIndex) = resetPhtValue;
      auto& entry = d.phtQueue.at(q.resetIndex % rsd_cfg::PHT_QUEUE_SIZE);
      entry.phtWA = 0;
      entry.phtWV = resetPhtValue;
      d.headPtr = d.tailPtr = d.regCount = 0;
      d.regBrGlobalHistory = 0;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 4 outputs:
    //   next_brGlobalHistory_0 next_brGlobalHistory_1 next_phtPrevValue_0 next_phtPrevValue_1
    out.next_brGlobalHistory_0 = out.next_brGlobalHistory_1 = q.regBrGlobalHistory;
    out.next_phtPrevValue_0 = q.phtRV[0];
    out.next_phtPrevValue_1 = q.phtRV[1];
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   next_brPredTaken_0 next_brPredTaken_1
    //   inputs that become readable at this phase (10):
    //     next_btbHit_0 next_btbHit_1 next_btbOut_0 next_btbOut_1 next_readIsCondBr_0 next_readIsCondBr_1
    //     next_updateBrHistory_0 next_updateBrHistory_1 port_rst port_rstStart
    t.nextBrGlobalHistory = q.regBrGlobalHistory;
    out.next_brPredTaken_0 = false;
    out.next_brPredTaken_1 = false;
    if (predict(q.phtRV[0], in.next_btbHit_0, in.next_readIsCondBr_0,
                in.next_updateBrHistory_0, out.next_brPredTaken_0, t.nextBrGlobalHistory)) {
      return;
    }
    predict(q.phtRV[1], in.next_btbHit_1, in.next_readIsCondBr_1,
            in.next_updateBrHistory_1, out.next_brPredTaken_1, t.nextBrGlobalHistory);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    advanceResetIndex(in, q, d);
    if (in.port_rst) {
      readPht(in, q, 0, d);
      resetPht(q, d);
      return;
    }

    auto nextBrGlobalHistory = t.nextBrGlobalHistory;
    bool updatePht = false;
    Q::Index phtWA = 0;
    Q::Counter phtWV = 0;
    resolveBranch(in.port_brResult_0, nextBrGlobalHistory, updatePht, phtWA, phtWV, q, d);
    resolveBranch(in.port_brResult_1, nextBrGlobalHistory, updatePht, phtWA, phtWV, q, d);
    d.regBrGlobalHistory = nextBrGlobalHistory;
    readPht(in, q, nextBrGlobalHistory, d);
    if (updatePht) d.pht.at(phtWA) = phtWV;
    else popPhtQueue(q, d);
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
static_assert(std::is_same_v<BranchPredictor::In, BranchPredictor_In> && std::is_same_v<BranchPredictor::Out, BranchPredictor_Out> && BranchPredictor::kFrameV3, "BranchPredictor: the generated frame was changed");
