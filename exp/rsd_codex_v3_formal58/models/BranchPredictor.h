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
      struct PhtUpdate {
        Index address{};
        Counter value{};
      };
      History regBrGlobalHistory{};
      Index resetIndex{};
      llmcpp::DArr<Counter, rsd_cfg::FETCH_WIDTH> phtRV;
      struct PhtTag;
      llmcpp::Sram<Counter, rsd_cfg::PHT_ENTRY_NUM, 1, PhtTag> pht;
      llmcpp::DArr<PhtUpdate, rsd_cfg::PHT_QUEUE_SIZE> phtQueue;
      unsigned headPtr{}, tailPtr{}, queueCount{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::History nextBrGlobalHistory{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Gshare exposes registered history and PHT reads in state. Phase 0 predicts and
    // shifts speculative history. The edge resolves branches and advances the PHT and queue.
    static constexpr auto phtMask = rsd_cfg::PHT_ENTRY_NUM - 1;
    static constexpr auto historyMask =
        (uint64_t{1} << rsd_cfg::BRANCH_GLOBAL_HISTORY_BIT_WIDTH) - 1;
    static constexpr auto resetCounter = rsd_cfg::PHT_ENTRY_MAX / 2 + 1;

    // Gshare.sv:14 Hash the instruction address with global history.
    LLMCPP_HELPER Q::Index phtIndex(uint32_t address, Q::History history) {
      constexpr auto historyShift =
          rsd_cfg::PHT_ENTRY_NUM_BIT_WIDTH - rsd_cfg::BRANCH_GLOBAL_HISTORY_BIT_WIDTH;
      return ((address >> rsd_cfg::INSN_ADDR_BIT_WIDTH) ^
              (uint64_t{history} << historyShift)) & phtMask;
    }

    // Gshare.sv:151 Append a predicted or resolved direction.
    LLMCPP_HELPER Q::History appendDirection(Q::History history, bool taken) {
      return ((uint64_t{history} << 1) | taken) & historyMask;
    }

    // Gshare.sv:200 Train from the counter captured at prediction time.
    LLMCPP_HELPER Q::Counter train(Q::Counter value, bool taken) {
      if (taken) return value == rsd_cfg::PHT_ENTRY_MAX ? value : value + 1;
      return value == 0 ? value : value - 1;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 4 outputs:
    //   next_brGlobalHistory_0 next_brGlobalHistory_1 next_phtPrevValue_0 next_phtPrevValue_1
    out.next_brGlobalHistory_0 = q.regBrGlobalHistory;
    out.next_brGlobalHistory_1 = q.regBrGlobalHistory;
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
    constexpr auto takenBit = uint64_t{1} << (rsd_cfg::PHT_ENTRY_WIDTH - 1);
    const bool update0 = in.next_btbHit_0 && in.next_readIsCondBr_0 && in.next_updateBrHistory_0;
    const bool taken0 = (q.phtRV[0] & takenBit) && in.next_btbHit_0;
    const bool stop = update0 && taken0;
    const bool taken1 = !stop && (q.phtRV[1] & takenBit) && in.next_btbHit_1;
    out.next_brPredTaken_0 = taken0;
    out.next_brPredTaken_1 = taken1;

    t.nextBrGlobalHistory = q.regBrGlobalHistory;
    if (update0) t.nextBrGlobalHistory = appendDirection(t.nextBrGlobalHistory, taken0);
    if (!stop && in.next_btbHit_1 && in.next_readIsCondBr_1 && in.next_updateBrHistory_1)
      t.nextBrGlobalHistory = appendDirection(t.nextBrGlobalHistory, taken1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    d.resetIndex = in.port_rstStart ? 0 : (q.resetIndex + 1) & phtMask;
    if (in.port_rst) {
      d.regBrGlobalHistory = 0;
      d.headPtr = d.tailPtr = d.queueCount = 0;
      d.phtQueue.set(q.resetIndex % rsd_cfg::PHT_QUEUE_SIZE, {0, resetCounter});
      for (unsigned lane = 0; lane < rsd_cfg::FETCH_WIDTH; ++lane)
        d.phtRV.set(lane, q.pht[lane]);
      d.pht.write(q.resetIndex, resetCounter);
      return;
    }

    using Result = BranchPredictor_io::port_brResult_t;
    const llmcpp::u128 results[rsd_cfg::INT_ISSUE_WIDTH] = {
        in.port_brResult_0, in.port_brResult_1};
    auto history = t.nextBrGlobalHistory;
    Q::PhtUpdate write{};
    bool writeNow = false;
    bool push = false;
    for (unsigned lane = 0; lane < rsd_cfg::INT_ISSUE_WIDTH; ++lane) {
      const auto& result = results[lane];
      const bool valid = Result::valid(result);
      if (writeNow) push = valid;
      if (!valid) continue;

      const auto branchHistory = Result::globalHistory(result);
      const bool taken = Result::execTaken(result);
      if (Result::mispred(result)) {
        history = Result::isCondBr(result) ? appendDirection(branchHistory, taken) : branchHistory;
      }
      if (!writeNow) {
        write = {phtIndex(Result::brAddr(result), branchHistory),
                 train(Result::phtPrevValue(result), taken)};
        writeNow = true;
      }
    }

    if (push) {
      const auto& result = results[rsd_cfg::INT_ISSUE_WIDTH - 1];
      d.phtQueue.set(q.tailPtr,
                     {phtIndex(Result::brAddr(result), Result::globalHistory(result)),
                      train(Result::phtPrevValue(result), Result::execTaken(result))});
      d.tailPtr = (q.tailPtr + 1) % rsd_cfg::PHT_QUEUE_SIZE;
      constexpr auto countMask =
          (uint64_t{1} << (rsd_cfg::PHT_QUEUE_SIZE_BIT_WIDTH + 1)) - 1;
      d.queueCount = (q.queueCount + 1) & countMask;
    } else if (!writeNow && q.queueCount != 0) {
      write = q.phtQueue[q.headPtr];
      writeNow = true;
      d.headPtr = (q.headPtr + 1) % rsd_cfg::PHT_QUEUE_SIZE;
      d.queueCount = q.queueCount - 1;
    }

    d.regBrGlobalHistory = history;
    // Consecutive instruction reads select distinct banks. Each bank reads before writing.
    for (unsigned lane = 0; lane < rsd_cfg::FETCH_WIDTH; ++lane) {
      const auto address = in.port_predNextPC + lane * rsd_cfg::INSN_BYTE_WIDTH;
      d.phtRV.set(lane, q.pht[phtIndex(address, history)]);
    }
    if (writeNow) d.pht.write(write.address, write.value);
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
