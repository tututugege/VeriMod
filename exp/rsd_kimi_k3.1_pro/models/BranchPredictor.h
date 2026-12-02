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
// Gshare PHT, packed into 64-bit words for sparse dirty-state synchronization,
// and its synchronous read-data registers.
llmcpp::DArr<uint64_t,
    (rsd_cfg::PHT_ENTRY_NUM * rsd_cfg::PHT_ENTRY_WIDTH + 63) / 64> pht{};
rsd_cfg::uint_for_t<rsd_cfg::FETCH_WIDTH * rsd_cfg::PHT_ENTRY_WIDTH> phtRV{};

// QueuePointer and the pending second PHT update.
llmcpp::DArr<rsd::PhtQueueEntry, rsd_cfg::PHT_QUEUE_SIZE> phtQueue{};
rsd_cfg::uint_for_t<rsd_cfg::PHT_QUEUE_SIZE_BIT_WIDTH> regHeadStorage{};
rsd_cfg::uint_for_t<rsd_cfg::PHT_QUEUE_SIZE_BIT_WIDTH> regTailStorage{};
rsd_cfg::uint_for_t<rsd_cfg::PHT_QUEUE_SIZE_BIT_WIDTH + 1> regCount{};

rsd_cfg::uint_for_t<rsd_cfg::BRANCH_GLOBAL_HISTORY_BIT_WIDTH> regBrGlobalHistory{};
rsd_cfg::uint_for_t<rsd_cfg::PHT_ENTRY_NUM_BIT_WIDTH> resetIndex{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
rsd_cfg::uint_for_t<rsd_cfg::FETCH_WIDTH> brPredTaken{};
rsd_cfg::uint_for_t<rsd_cfg::BRANCH_GLOBAL_HISTORY_BIT_WIDTH> nextBrGlobalHistory{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// Gshare.sv models the PHT, delayed-update queue, and global history. ph_state exposes
// registered RAM/history outputs; ph_0 predicts; ph_next clocks the RAM and queue.

// FetchUnit/Gshare.sv:13 -- index by PC, xor-ing history into the upper index bits.
LLMCPP_HELPER rsd_cfg::uint_for_t<rsd_cfg::PHT_ENTRY_NUM_BIT_WIDTH> ToPHT_Index_Global(
    uint32_t addr,
    rsd_cfg::uint_for_t<rsd_cfg::BRANCH_GLOBAL_HISTORY_BIT_WIDTH> gh) {
  const auto phtIndex = sv::bits(addr, rsd_cfg::INSN_ADDR_BIT_WIDTH,
                                 rsd_cfg::PHT_ENTRY_NUM_BIT_WIDTH);
  return sv::bits(phtIndex ^
                      (gh << (rsd_cfg::PHT_ENTRY_NUM_BIT_WIDTH -
                              rsd_cfg::BRANCH_GLOBAL_HISTORY_BIT_WIDTH)),
                  0, rsd_cfg::PHT_ENTRY_NUM_BIT_WIDTH);
}

// Primitives/RAM.sv:858 -- packed words are only a physical layout for the same PHT entries.
LLMCPP_HELPER uint8_t readPht(const Q& q, unsigned index) {
  constexpr unsigned entriesPerWord = 64 / rsd_cfg::PHT_ENTRY_WIDTH;
  return sv::bits(q.pht[index / entriesPerWord],
                  (index % entriesPerWord) * rsd_cfg::PHT_ENTRY_WIDTH,
                  rsd_cfg::PHT_ENTRY_WIDTH);
}
LLMCPP_HELPER void writePht(D& d, unsigned index, uint8_t value) {
  constexpr unsigned entriesPerWord = 64 / rsd_cfg::PHT_ENTRY_WIDTH;
  auto& word = d.pht.at(index / entriesPerWord);
  sv::put(word, (index % entriesPerWord) * rsd_cfg::PHT_ENTRY_WIDTH,
          rsd_cfg::PHT_ENTRY_WIDTH, value);
}

// FetchUnit/Gshare.sv:140 -- prediction and history update share one ordered loop;
// a taken lane leaves all subsequent predictions at their initialized false value.
LLMCPP_HELPER void predictDirectionsAndHistory(const In_0& in, const Q& q, Tmp& t) {
  t.brPredTaken = 0;
  t.nextBrGlobalHistory = q.regBrGlobalHistory;
  for (unsigned i = 0; i < rsd_cfg::FETCH_WIDTH; i++) {
    const bool btbHit = i == 0 ? in.next_btbHit_0 : in.next_btbHit_1;
    if (!btbHit) continue;  // Both the prediction and history update are false.
    const bool taken = sv::bits(q.phtRV, i * rsd_cfg::PHT_ENTRY_WIDTH +
                                rsd_cfg::PHT_ENTRY_WIDTH - 1, 1);
    sv::put(t.brPredTaken, i, 1, taken);

    const bool readIsCondBr = i == 0 ? in.next_readIsCondBr_0 : in.next_readIsCondBr_1;
    const bool updateBrHistory = i == 0 ? in.next_updateBrHistory_0 : in.next_updateBrHistory_1;
    if (readIsCondBr && updateBrHistory) {
      t.nextBrGlobalHistory = sv::bits((t.nextBrGlobalHistory << 1) | taken, 0,
                                       rsd_cfg::BRANCH_GLOBAL_HISTORY_BIT_WIDTH);
      if (taken) break;
    }
  }
}
    
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 4 outputs:
    //   next_brGlobalHistory_0 next_brGlobalHistory_1 next_phtPrevValue_0 next_phtPrevValue_1
// Gshare.sv:136 -- every fetch lane receives the same registered history.
out.next_brGlobalHistory_0 = q.regBrGlobalHistory;
out.next_brGlobalHistory_1 = q.regBrGlobalHistory;
out.next_phtPrevValue_0 = sv::bits(q.phtRV, 0, rsd_cfg::PHT_ENTRY_WIDTH);
out.next_phtPrevValue_1 = sv::bits(q.phtRV, rsd_cfg::PHT_ENTRY_WIDTH,
                                   rsd_cfg::PHT_ENTRY_WIDTH);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 2 outputs:
    //   next_brPredTaken_0 next_brPredTaken_1
    //   inputs that become readable at this phase (10):
    //     next_btbHit_0 next_btbHit_1 next_btbOut_0 next_btbOut_1 next_readIsCondBr_0 next_readIsCondBr_1
    //     next_updateBrHistory_0 next_updateBrHistory_1 port_rst port_rstStart
predictDirectionsAndHistory(in, q, t);
out.next_brPredTaken_0 = sv::bits(t.brPredTaken, 0, 1);
out.next_brPredTaken_1 = sv::bits(t.brPredTaken, 1, 1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// Gshare.sv:97 -- this counter runs independently of the reset input.
d.resetIndex = in.port_rstStart ? 0 :
    sv::bits(q.resetIndex + 1, 0, rsd_cfg::PHT_ENTRY_NUM_BIT_WIDTH);

// Gshare.sv:239 -- reset overrides both write lanes and all read addresses.
if (in.port_rst) {
  d.regBrGlobalHistory = 0;
  auto phtRV = q.phtRV;
  for (unsigned i = 0; i < rsd_cfg::FETCH_WIDTH; i++) {
    sv::put(phtRV, i * rsd_cfg::PHT_ENTRY_WIDTH,
            rsd_cfg::PHT_ENTRY_WIDTH, readPht(q, i));
  }
  d.phtRV = phtRV;
  writePht(d, q.resetIndex, rsd_cfg::PHT_ENTRY_MAX / 2 + 1);

  // Gshare.sv:117 -- reset writes one queue slot and clears QueuePointer.
  auto& entry = d.phtQueue.at(q.resetIndex % rsd_cfg::PHT_QUEUE_SIZE);
  entry.phtWA = 0;
  entry.phtWV = rsd_cfg::PHT_ENTRY_MAX / 2 + 1;
  d.regHeadStorage = 0;
  d.regTailStorage = 0;
  d.regCount = 0;
  return;
}

// Gshare.sv:171 -- form at most one direct write; a later update enters the queue.
uint8_t phtWE[rsd_cfg::INT_ISSUE_WIDTH]{};
rsd_cfg::uint_for_t<rsd_cfg::PHT_ENTRY_NUM_BIT_WIDTH>
    phtWA[rsd_cfg::INT_ISSUE_WIDTH]{};
uint8_t phtWV[rsd_cfg::INT_ISSUE_WIDTH]{};
bool updatePht = false;
bool pushPhtQueue = false;
auto nextBrGlobalHistory = t.nextBrGlobalHistory;

for (unsigned i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; i++) {
  const auto& brResult = i == 0 ? in.port_brResult_0 : in.port_brResult_1;
  using BrResult = BranchPredictor_io::port_brResult_t;
  const bool valid = BrResult::valid(brResult);
  if (updatePht) {
    pushPhtQueue = valid;
  } else if (valid) {
    phtWE[i] = true;
    updatePht = true;
  }

  if (valid) {
    phtWA[i] = ToPHT_Index_Global(BrResult::brAddr(brResult),
                                  BrResult::globalHistory(brResult));
    const uint8_t phtPrevValue = BrResult::phtPrevValue(brResult);
    phtWV[i] = BrResult::execTaken(brResult)
                   ? (phtPrevValue == rsd_cfg::PHT_ENTRY_MAX
                          ? rsd_cfg::PHT_ENTRY_MAX : phtPrevValue + 1)
                   : (phtPrevValue == 0 ? 0 : phtPrevValue - 1);

    // Gshare.sv:209 -- recovery is ordered, so the last mispredicting lane wins.
    if (BrResult::mispred(brResult)) {
      const auto globalHistory = BrResult::globalHistory(brResult);
      nextBrGlobalHistory = BrResult::isCondBr(brResult)
          ? sv::bits((globalHistory << 1) | BrResult::execTaken(brResult), 0,
                     rsd_cfg::BRANCH_GLOBAL_HISTORY_BIT_WIDTH)
          : globalHistory;
    }
  }
}
d.regBrGlobalHistory = nextBrGlobalHistory;

// Gshare.sv:221 -- reads use history after both prediction and recovery.
rsd_cfg::uint_for_t<rsd_cfg::PHT_ENTRY_NUM_BIT_WIDTH> phtRA[rsd_cfg::FETCH_WIDTH]{};
for (unsigned i = 0; i < rsd_cfg::FETCH_WIDTH; i++) {
  phtRA[i] = ToPHT_Index_Global(in.port_predNextPC + i * rsd_cfg::INSN_BYTE_WIDTH,
                                nextBrGlobalHistory);
}

// Gshare.sv:228 -- drain one queued write only in a cycle without a direct update.
const bool popPhtQueue = q.regCount != 0 && !updatePht;
if (popPhtQueue) {
  phtWE[0] = true;
  phtWA[0] = q.phtQueue[q.regHeadStorage].phtWA;
  phtWV[0] = q.phtQueue[q.regHeadStorage].phtWV;
}

// Primitives/RAM.sv:858 -- sample old entries before applying synchronous writes.
auto phtRV = q.phtRV;
for (unsigned i = 0; i < rsd_cfg::FETCH_WIDTH; i++) {
  sv::put(phtRV, i * rsd_cfg::PHT_ENTRY_WIDTH,
          rsd_cfg::PHT_ENTRY_WIDTH, readPht(q, phtRA[i]));
}
d.phtRV = phtRV;
for (unsigned i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; i++) {
  if (phtWE[i]) writePht(d, phtWA[i], phtWV[i]);
}

// Gshare.sv:117 -- push the last write lane when two updates arrive together.
if (pushPhtQueue) {
  auto& entry = d.phtQueue.at(q.regTailStorage);
  entry.phtWA = phtWA[rsd_cfg::INT_ISSUE_WIDTH - 1];
  entry.phtWV = phtWV[rsd_cfg::INT_ISSUE_WIDTH - 1];
}

// Primitives/Queue.sv:43 -- apply push and pop to the queue pointers.
if (pushPhtQueue) {
  d.regTailStorage = q.regTailStorage == rsd_cfg::PHT_QUEUE_SIZE - 1
                         ? 0 : q.regTailStorage + 1;
}
if (popPhtQueue) {
  d.regHeadStorage = q.regHeadStorage == rsd_cfg::PHT_QUEUE_SIZE - 1
                         ? 0 : q.regHeadStorage + 1;
}
if (pushPhtQueue != popPhtQueue) {
  d.regCount = pushPhtQueue ? q.regCount + 1 : q.regCount - 1;
}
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
