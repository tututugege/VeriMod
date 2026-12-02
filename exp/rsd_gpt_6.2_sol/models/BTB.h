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
      using PC = rsd_cfg::uint_for_t<rsd_cfg::PC_WIDTH>;
      using Index = rsd_cfg::uint_for_t<rsd_cfg::BTB_ENTRY_NUM_BIT_WIDTH>;
      using QueuePtr = rsd_cfg::uint_for_t<rsd_cfg::BTB_QUEUE_SIZE_BIT_WIDTH>;
      static constexpr int CountWidth = rsd_cfg::BTB_QUEUE_SIZE_BIT_WIDTH + 1;
      using ValidWord = uint64_t;
      static constexpr unsigned ValidWordBits = 64;

      struct Payload {
        decltype(rsd::BTB_Entry::tag) tag{};
        decltype(rsd::BTB_Entry::data) data{};
        decltype(rsd::BTB_Entry::isCondBr) isCondBr{};
      };
      llmcpp::DArr<Payload, rsd_cfg::BTB_ENTRY_NUM> btbEntryArray;
      llmcpp::DArr<ValidWord, (rsd_cfg::BTB_ENTRY_NUM + ValidWordBits - 1) / ValidWordBits> valid;
      llmcpp::DArr<rsd::BTB_Entry, rsd_cfg::FETCH_WIDTH> btbRV;
      llmcpp::DArr<PC, rsd_cfg::FETCH_WIDTH> tagReg;
      llmcpp::DArr<rsd::BTBQueueEntry, rsd_cfg::BTB_QUEUE_SIZE> btbQueue;
      Index resetIndex{};
      QueuePtr headPtr{}, tailPtr{};
      rsd_cfg::uint_for_t<CountWidth> regCount{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // BTB with BlockMultiBankRAM and QueuePointer. ph_state decodes the
    // registered reads; ph_next samples the next fetch and services one write.

    // FetchUnit/FetchUnitTypes.sv:55 BTB address fields and target reconstruction.
    LLMCPP_HELPER Q::Index ToBTB_Index(Q::PC addr) {
      return sv::bits(addr, rsd_cfg::INSN_ADDR_BIT_WIDTH, rsd_cfg::BTB_ENTRY_NUM_BIT_WIDTH);
    }
    LLMCPP_HELPER auto ToBTB_Tag(Q::PC addr) {
      return sv::bits(addr, rsd_cfg::INSN_ADDR_BIT_WIDTH + rsd_cfg::BTB_ENTRY_NUM_BIT_WIDTH,
                      rsd_cfg::BTB_TAG_WIDTH);
    }
    LLMCPP_HELPER auto ToBTB_Addr(Q::PC addr) {
      return sv::bits(addr, rsd_cfg::INSN_ADDR_BIT_WIDTH, rsd_cfg::BTB_CONTENTS_ADDR_WIDTH);
    }
    LLMCPP_HELPER Q::PC ToRawAddrFromBTB_Addr(uint64_t addr, Q::PC pc) {
      // The RTL target concatenation ends with two literal zero bits.
      constexpr int TargetLowBits = 2;
      sv::put(pc, 0, TargetLowBits + rsd_cfg::BTB_CONTENTS_ADDR_WIDTH, addr << TargetLowBits);
      return pc;
    }

    // FetchUnit/BTB.sv:75 Advance the reset counter independently of rst.
    LLMCPP_HELPER void advanceResetIndex(const In& in, const Q& q, D& d) {
      d.resetIndex = in.port_rstStart ? 0 : sv::bits(q.resetIndex + 1u, 0, rsd_cfg::BTB_ENTRY_NUM_BIT_WIDTH);
    }

    // FetchUnit/BTB.sv:94 Queue storage; Primitives/Queue.sv:45 pointer state.
    LLMCPP_HELPER void updateQueue(const In& in, const Q& q, D& d, bool pushBtbQueue,
                                   bool popBtbQueue, llmcpp::u128 queuedResult) {
      if (in.port_rst) {
        d.btbQueue.at(q.resetIndex % rsd_cfg::BTB_QUEUE_SIZE) = {};
        d.headPtr = d.tailPtr = d.regCount = 0;
      } else if (pushBtbQueue) {
        using Result = BTB_io::port_brResult_t;
        auto& slot = d.btbQueue.at(q.tailPtr);
        const auto brAddr = Result::brAddr(queuedResult);
        slot.btbWA = ToBTB_Index(brAddr);
        slot.btbWV.tag = ToBTB_Tag(brAddr);
        slot.btbWV.data = ToBTB_Addr(Result::nextAddr(queuedResult));
        slot.btbWV.valid = true;
        slot.btbWV.isCondBr = Result::isCondBr(queuedResult);
        d.tailPtr = (q.tailPtr + 1) % rsd_cfg::BTB_QUEUE_SIZE;
        // Full is only asserted on in the RTL, not used to gate a push.
        d.regCount = sv::bits(q.regCount + 1u, 0, Q::CountWidth);
      } else if (popBtbQueue) {
        d.headPtr = (q.headPtr + 1) % rsd_cfg::BTB_QUEUE_SIZE;
        d.regCount = q.regCount - 1;
      }
    }

    // FetchUnit/BTB.sv:110 Sample consecutive fetch addresses. Each selects a
    // different bank, so the RAM's bank muxes reduce to direct indexed reads.
    // Primitives/RAM.sv:39 READ_FIRST: sample q, even for a simultaneous write.
    LLMCPP_HELPER void readBTB(const In& in, const Q& q, D& d) {
      for (unsigned lane = 0; lane < rsd_cfg::FETCH_WIDTH; ++lane) {
        const Q::PC pc = sv::bits(in.port_predNextPC + lane * rsd_cfg::INSN_BYTE_WIDTH, 0, rsd_cfg::PC_WIDTH);
        const Q::Index btbRA = in.port_rst ? lane : ToBTB_Index(pc);
        const auto& entry = q.btbEntryArray[btbRA];
        auto& btbRV = d.btbRV.at(lane);
        btbRV.tag = entry.tag;
        btbRV.data = entry.data;
        btbRV.isCondBr = entry.isCondBr;
        btbRV.valid = sv::bits(q.valid[btbRA / Q::ValidWordBits], btbRA % Q::ValidWordBits, 1);
        d.tagReg.at(lane) = in.port_rst ? 0 : pc;
      }
    }

    // FetchUnit/BTB.sv:116 The target and branch kind are driven even on a miss.
    LLMCPP_HELPER void readOutputs(const Q& q, unsigned lane, uint8_t& btbHit,
                                   Q::PC& btbOut, uint8_t& readIsCondBr) {
      const auto& btbRV = q.btbRV[lane];
      const auto pc = q.tagReg[lane];
      btbHit = btbRV.valid && btbRV.tag == ToBTB_Tag(pc);
      btbOut = ToRawAddrFromBTB_Addr(btbRV.data, pc);
      readIsCondBr = btbRV.isCondBr;
    }

    // FetchUnit/BTB.sv:129 Only one write port is enabled per edge.
    LLMCPP_HELPER void writeEntry(const Q& q, D& d, Q::Index btbWA, uint64_t tag,
                                  uint64_t data, bool valid, bool isCondBr) {
      auto& entry = d.btbEntryArray.at(btbWA);
      entry.tag = tag;
      entry.data = data;
      entry.isCondBr = isCondBr;
      const auto word = btbWA / Q::ValidWordBits;
      auto mask = q.valid[word];
      sv::put(mask, btbWA % Q::ValidWordBits, 1, valid);
      d.valid.at(word) = mask;
    }

    // FetchUnit/BTB.sv:129-176 Prioritize fresh taken results over draining the
    // queue. If two results are taken, write the first and queue the second.
    LLMCPP_HELPER void updateBTB(const In& in, const Q& q, D& d) {
      using Result = BTB_io::port_brResult_t;
      const auto brResult = std::array{in.port_brResult_0, in.port_brResult_1};
      unsigned firstTaken = rsd_cfg::INT_ISSUE_WIDTH;
      bool pushBtbQueue = false;
      for (unsigned lane = 0; lane < rsd_cfg::INT_ISSUE_WIDTH; ++lane) {
        const auto result = brResult[lane];
        const bool taken = Result::valid(result) && Result::execTaken(result);
        if (firstTaken != rsd_cfg::INT_ISSUE_WIDTH) {
          pushBtbQueue = taken;
        } else if (taken) {
          firstTaken = lane;
        }
      }
      const bool updateBtb = firstTaken != rsd_cfg::INT_ISSUE_WIDTH;
      const bool popBtbQueue = !updateBtb && q.regCount != 0;
      if (in.port_rst) {
        // Reset overrides address, tag, target and valid, but not port 0's
        // isCondBr, which still comes from the queue or result lane zero.
        const bool isCondBr = popBtbQueue ? q.btbQueue[q.headPtr].btbWV.isCondBr
                                          : Result::isCondBr(brResult[0]);
        writeEntry(q, d, q.resetIndex, 0, 0, false, isCondBr);
      } else if (updateBtb) {
        const auto result = brResult[firstTaken];
        const auto brAddr = Result::brAddr(result);
        writeEntry(q, d, ToBTB_Index(brAddr), ToBTB_Tag(brAddr),
                   ToBTB_Addr(Result::nextAddr(result)), true, Result::isCondBr(result));
      } else if (popBtbQueue) {
        const auto& slot = q.btbQueue[q.headPtr];
        const auto& btbWV = slot.btbWV;
        writeEntry(q, d, slot.btbWA, btbWV.tag, btbWV.data, btbWV.valid, btbWV.isCondBr);
      }
      updateQueue(in, q, d, pushBtbQueue, popBtbQueue, brResult.back());
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   next_btbHit_0 next_btbHit_1 next_btbOut_0 next_btbOut_1 next_readIsCondBr_0 next_readIsCondBr_1
    readOutputs(q, 0, out.next_btbHit_0, out.next_btbOut_0, out.next_readIsCondBr_0);
    readOutputs(q, 1, out.next_btbHit_1, out.next_btbOut_1, out.next_readIsCondBr_1);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    advanceResetIndex(in, q, d);
    readBTB(in, q, d);
    updateBTB(in, q, d);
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
