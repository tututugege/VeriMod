// BTB model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module BTB, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/BTB_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/BTB_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/BTB_io.h"
struct BTB {
  using In = BTB_In; using Out = BTB_Out; using Care = BTB_Care; using Out_S = BTB_Out_S;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
// BTB entry RAM and its synchronous read-data registers (packed BTB_Entry values).
llmcpp::DArr<uint32_t, rsd_cfg::BTB_ENTRY_NUM> btbEntryArray{};
llmcpp::DArr<uint32_t, rsd_cfg::FETCH_WIDTH> btbRV{};
llmcpp::DArr<uint32_t, rsd_cfg::FETCH_WIDTH> tagReg{};

// QueuePointer and the pending second BTB update (packed BTBQueueEntry values).
llmcpp::DArr<uint64_t, rsd_cfg::BTB_QUEUE_SIZE> btbQueue{};
rsd_cfg::uint_for_t<rsd_cfg::BTB_QUEUE_SIZE_BIT_WIDTH> regHeadStorage{};
rsd_cfg::uint_for_t<rsd_cfg::BTB_QUEUE_SIZE_BIT_WIDTH> regTailStorage{};
rsd_cfg::uint_for_t<rsd_cfg::BTB_QUEUE_SIZE_BIT_WIDTH + 1> regCount{};

rsd_cfg::uint_for_t<rsd_cfg::BTB_ENTRY_NUM_BIT_WIDTH> resetIndex{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
// FetchUnit/BTB.sv models the BTB RAM, delayed-update queue, and fetch-tag pipeline.
// ph_state exposes registered RAM reads; ph_next clocks the RAM, tags, and queue.

// FetchUnit/FetchUnitTypes.sv:55 -- select the BTB index from an instruction address.
LLMCPP_HELPER rsd_cfg::uint_for_t<rsd_cfg::BTB_ENTRY_NUM_BIT_WIDTH>
ToBTB_Index(uint32_t addr) {
  return sv::bits(addr, rsd_cfg::INSN_ADDR_BIT_WIDTH,
                  rsd_cfg::BTB_ENTRY_NUM_BIT_WIDTH);
}

// FetchUnit/FetchUnitTypes.sv:62 -- select the partial tag above the index.
LLMCPP_HELPER rsd_cfg::uint_for_t<rsd_cfg::BTB_TAG_WIDTH>
ToBTB_Tag(uint32_t addr) {
  return sv::bits(addr,
                  rsd_cfg::BTB_ENTRY_NUM_BIT_WIDTH + rsd_cfg::INSN_ADDR_BIT_WIDTH,
                  rsd_cfg::BTB_TAG_WIDTH);
}

// FetchUnit/FetchUnitTypes.sv:69 -- retain the stored portion of a target address.
LLMCPP_HELPER rsd_cfg::uint_for_t<rsd_cfg::BTB_CONTENTS_ADDR_WIDTH>
ToBTB_Addr(uint32_t addr) {
  return sv::bits(addr, rsd_cfg::INSN_ADDR_BIT_WIDTH,
                  rsd_cfg::BTB_CONTENTS_ADDR_WIDTH);
}

// FetchUnit/FetchUnitTypes.sv:76 -- rebuild a target using the delayed fetch PC's high bits.
LLMCPP_HELPER uint32_t ToRawAddrFromBTB_Addr(uint16_t addr, uint32_t pc) {
  uint32_t rawAddr = pc;
  sv::put(rawAddr, 0, rsd_cfg::INSN_ADDR_BIT_WIDTH, 0);
  sv::put(rawAddr, rsd_cfg::INSN_ADDR_BIT_WIDTH,
          rsd_cfg::BTB_CONTENTS_ADDR_WIDTH, addr);
  return rawAddr;
}

// FetchUnit/BTB.sv:140 -- form the entry associated with one branch-result lane.
LLMCPP_HELPER uint32_t makeBTBEntry(const llmcpp::u128& brResult) {
  using BrResult = BTB_io::port_brResult_t;
  using Entry = rsd::pk::BTB_Entry;
  uint32_t entry = 0;
  Entry::set_valid(entry, true);
  Entry::set_tag(entry, ToBTB_Tag(BrResult::brAddr(brResult)));
  Entry::set_data(entry, ToBTB_Addr(BrResult::nextAddr(brResult)));
  Entry::set_isCondBr(entry, BrResult::isCondBr(brResult));
  return entry;
}

// FetchUnit/BTB.sv:117 -- compare a registered RAM read with its delayed fetch tag.
LLMCPP_HELPER bool btbHit(const Q& q, unsigned lane) {
  using Entry = rsd::pk::BTB_Entry;
  const uint32_t entry = q.btbRV[lane];
  return Entry::valid(entry) && Entry::tag(entry) == ToBTB_Tag(q.tagReg[lane]);
}

// FetchUnit/BTB.sv:119 -- registered read data plus the delayed PC form the target.
LLMCPP_HELPER uint32_t btbOut(const Q& q, unsigned lane) {
  return ToRawAddrFromBTB_Addr(rsd::pk::BTB_Entry::data(q.btbRV[lane]),
                               q.tagReg[lane]);
}
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   next_btbHit_0 next_btbHit_1 next_btbOut_0 next_btbOut_1 next_readIsCondBr_0 next_readIsCondBr_1
// FetchUnit/BTB.sv:179 -- all outputs are functions of registered RAM and tag state.
out.next_btbHit_0 = btbHit(q, 0);
out.next_btbHit_1 = btbHit(q, 1);
out.next_btbOut_0 = btbOut(q, 0);
out.next_btbOut_1 = btbOut(q, 1);
out.next_readIsCondBr_0 = rsd::pk::BTB_Entry::isCondBr(q.btbRV[0]);
out.next_readIsCondBr_1 = rsd::pk::BTB_Entry::isCondBr(q.btbRV[1]);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
// FetchUnit/BTB.sv:108 -- form fetch read addresses and the next delayed tags.
rsd_cfg::uint_for_t<rsd_cfg::BTB_ENTRY_NUM_BIT_WIDTH>
    btbRA[rsd_cfg::FETCH_WIDTH]{};
for (unsigned i = 0; i < rsd_cfg::FETCH_WIDTH; i++) {
  const uint32_t nextTag = in.port_predNextPC + i * rsd_cfg::INSN_BYTE_WIDTH;
  btbRA[i] = ToBTB_Index(nextTag);
  d.tagReg.at(i) = in.port_rst ? 0 : nextTag;
}

// FetchUnit/BTB.sv:123 -- form at most one direct write; a later update enters the queue.
bool btbWE[rsd_cfg::INT_ISSUE_WIDTH]{};
rsd_cfg::uint_for_t<rsd_cfg::BTB_ENTRY_NUM_BIT_WIDTH>
    btbWA[rsd_cfg::INT_ISSUE_WIDTH]{};
uint32_t btbWV[rsd_cfg::INT_ISSUE_WIDTH]{};
bool updateBtb = false;
bool pushBtbQueue = false;
for (unsigned i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; i++) {
  const auto& brResult = i == 0 ? in.port_brResult_0 : in.port_brResult_1;
  using BrResult = BTB_io::port_brResult_t;
  const bool taken = BrResult::valid(brResult) && BrResult::execTaken(brResult);
  if (updateBtb) {
    pushBtbQueue = taken;
  } else {
    btbWE[i] = taken;
    updateBtb |= taken;
  }
  btbWA[i] = ToBTB_Index(BrResult::brAddr(brResult));
  btbWV[i] = makeBTBEntry(brResult);
}

// FetchUnit/BTB.sv:147 -- drain one queued write only without a direct update.
bool popBtbQueue = q.regCount != 0 && !updateBtb;
if (popBtbQueue) {
  using QueueEntry = rsd::pk::BTBQueueEntry;
  const uint64_t queueEntry = q.btbQueue[q.regHeadStorage];
  btbWE[0] = true;
  btbWA[0] = sv::bits(QueueEntry::btbWA(queueEntry), 0,
                      rsd_cfg::BTB_ENTRY_NUM_BIT_WIDTH);
  btbWV[0] = QueueEntry::btbWV(queueEntry);
}

// FetchUnit/BTB.sv:159 -- reset overrides writes and reads; isCondBr is deliberately retained.
if (in.port_rst) {
  using Entry = rsd::pk::BTB_Entry;
  for (unsigned i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; i++) {
    btbWE[i] = i == 0;
    btbWA[i] = q.resetIndex;
    Entry::set_tag(btbWV[i], 0);
    Entry::set_data(btbWV[i], 0);
    Entry::set_valid(btbWV[i], false);
  }
  for (unsigned i = 0; i < rsd_cfg::FETCH_WIDTH; i++) btbRA[i] = i;
  pushBtbQueue = false;
  popBtbQueue = false;
}

// FetchUnit/BTB.sv:77 -- this counter runs independently of the reset input.
d.resetIndex = in.port_rstStart ? 0 :
    sv::bits(q.resetIndex + 1, 0, rsd_cfg::BTB_ENTRY_NUM_BIT_WIDTH);

// Primitives/RAM.sv:858 -- sample old entries before applying synchronous writes.
for (unsigned i = 0; i < rsd_cfg::FETCH_WIDTH; i++) {
  d.btbRV.at(i) = q.btbEntryArray[btbRA[i]];
}
for (unsigned i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; i++) {
  if (btbWE[i]) d.btbEntryArray.at(btbWA[i]) = btbWV[i];
}

// FetchUnit/BTB.sv:93 -- reset writes one queue slot; otherwise push the last write lane.
if (in.port_rst) {
  d.btbQueue.at(q.resetIndex % rsd_cfg::BTB_QUEUE_SIZE) = 0;
} else if (pushBtbQueue) {
  using QueueEntry = rsd::pk::BTBQueueEntry;
  uint64_t queueEntry = 0;
  QueueEntry::set_btbWA(queueEntry, btbWA[rsd_cfg::INT_ISSUE_WIDTH - 1]);
  QueueEntry::set_btbWV(queueEntry, btbWV[rsd_cfg::INT_ISSUE_WIDTH - 1]);
  d.btbQueue.at(q.regTailStorage) = queueEntry;
}

// Primitives/Queue.sv:43 -- reset pointer state, otherwise apply push and pop.
if (in.port_rst) {
  d.regHeadStorage = 0;
  d.regTailStorage = 0;
  d.regCount = 0;
} else {
  if (pushBtbQueue) {
    d.regTailStorage = q.regTailStorage == rsd_cfg::BTB_QUEUE_SIZE - 1
                           ? 0 : q.regTailStorage + 1;
  }
  if (popBtbQueue) {
    d.regHeadStorage = q.regHeadStorage == rsd_cfg::BTB_QUEUE_SIZE - 1
                           ? 0 : q.regHeadStorage + 1;
  }
  if (pushBtbQueue != popBtbQueue) {
    d.regCount = pushBtbQueue
        ? sv::bits(q.regCount + 1, 0, rsd_cfg::BTB_QUEUE_SIZE_BIT_WIDTH + 1)
        : sv::bits(q.regCount - 1, 0, rsd_cfg::BTB_QUEUE_SIZE_BIT_WIDTH + 1);
  }
}
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<BTB::In, BTB_In> && std::is_same_v<BTB::Out, BTB_Out> && BTB::kFrameV3, "BTB: the generated frame was changed");
