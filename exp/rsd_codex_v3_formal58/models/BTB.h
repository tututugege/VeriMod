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
      struct EntryArrayTag;
      llmcpp::Sram<rsd::BTB_Entry, rsd_cfg::BTB_ENTRY_NUM, 1, EntryArrayTag> btbEntryArray;
      llmcpp::DArr<rsd::BTBQueueEntry, rsd_cfg::BTB_QUEUE_SIZE> btbQueue;
      llmcpp::DArr<uint32_t, rsd_cfg::FETCH_WIDTH> tagReg;
      llmcpp::DArr<rsd::BTB_Entry, rsd_cfg::FETCH_WIDTH> btbRV;
      unsigned resetIndex{};
      unsigned headPtr{};
      unsigned tailPtr{};
      unsigned queueCount{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // BTB, BlockMultiBankRAM and QueuePointer. State decodes the latched fetch reads.
    // Next state captures read-first RAM data and applies one reset or branch write.
    static constexpr uint32_t indexMask = (1u << rsd_cfg::BTB_ENTRY_NUM_BIT_WIDTH) - 1;
    static constexpr uint32_t tagMask = (1u << rsd_cfg::BTB_TAG_WIDTH) - 1;
    static constexpr uint32_t addrMask = (1u << rsd_cfg::BTB_CONTENTS_ADDR_WIDTH) - 1;
    static constexpr uint32_t countMask = (2u << rsd_cfg::BTB_QUEUE_SIZE_BIT_WIDTH) - 1;
    using BranchResult = BTB_io::port_brResult_t;

    // FetchUnitTypes.sv:55 Extract the word index and tag from a byte address.
    LLMCPP_HELPER unsigned ToBTB_Index(uint32_t addr) {
      return (addr >> rsd_cfg::INSN_ADDR_BIT_WIDTH) & indexMask;
    }

    LLMCPP_HELPER unsigned ToBTB_Tag(uint32_t addr) {
      return (addr >> (rsd_cfg::INSN_ADDR_BIT_WIDTH + rsd_cfg::BTB_ENTRY_NUM_BIT_WIDTH)) & tagMask;
    }

    // BTB.sv:116 Decode the target and metadata for a registered read.
    LLMCPP_HELPER void DecodeRead(const rsd::BTB_Entry& entry, uint32_t pc,
                                  uint8_t& hit, uint32_t& target, uint8_t& isCondBr) {
      constexpr uint32_t lowMask = ((addrMask + 1) << rsd_cfg::INSN_ADDR_BIT_WIDTH) - 1;
      hit = entry.valid && entry.tag == ToBTB_Tag(pc);
      target = (pc & ~lowMask) | (uint32_t{entry.data} << rsd_cfg::INSN_ADDR_BIT_WIDTH);
      isCondBr = entry.isCondBr;
    }

    // BTB.sv:130 Pack the update from a taken branch.
    LLMCPP_HELPER rsd::BTBQueueEntry MakeUpdate(llmcpp::u128 result) {
      const uint32_t addr = BranchResult::brAddr(result);
      rsd::BTBQueueEntry update{};
      update.btbWA = ToBTB_Index(addr);
      update.btbWV.valid = true;
      update.btbWV.tag = ToBTB_Tag(addr);
      update.btbWV.data = (BranchResult::nextAddr(result) >> rsd_cfg::INSN_ADDR_BIT_WIDTH) & addrMask;
      update.btbWV.isCondBr = BranchResult::isCondBr(result);
      return update;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    DecodeRead(q.btbRV[0], q.tagReg[0], out.next_btbHit_0, out.next_btbOut_0, out.next_readIsCondBr_0);
    DecodeRead(q.btbRV[1], q.tagReg[1], out.next_btbHit_1, out.next_btbOut_1, out.next_readIsCondBr_1);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    d.resetIndex = in.port_rstStart ? 0 : (q.resetIndex + 1) & indexMask;
    // Consecutive fetch words occupy distinct banks, including across index wrap.
    for (unsigned lane = 0; lane < rsd_cfg::FETCH_WIDTH; ++lane) {
      const uint32_t pc = in.port_predNextPC + lane * rsd_cfg::INSN_BYTE_WIDTH;
      d.tagReg.set(lane, in.port_rst ? 0 : pc);
      d.btbRV.set(lane, q.btbEntryArray[in.port_rst ? lane : ToBTB_Index(pc)]);
    }

    if (in.port_rst) {
      d.headPtr = 0;
      d.tailPtr = 0;
      d.queueCount = 0;
      d.btbQueue.set(q.resetIndex % rsd_cfg::BTB_QUEUE_SIZE, {});
      rsd::BTB_Entry entry{};
      // Reset clears the tag, target and valid fields. isCondBr still comes from port 0.
      entry.isCondBr = BranchResult::isCondBr(in.port_brResult_0);
      d.btbEntryArray.write(q.resetIndex, entry);
      return;
    }

    const bool taken0 = BranchResult::valid(in.port_brResult_0) &&
                        BranchResult::execTaken(in.port_brResult_0);
    const bool taken1 = BranchResult::valid(in.port_brResult_1) &&
                        BranchResult::execTaken(in.port_brResult_1);

    if (taken0) {
      const auto update = MakeUpdate(in.port_brResult_0);
      d.btbEntryArray.write(update.btbWA, update.btbWV);
      if (taken1) {
        d.btbQueue.set(q.tailPtr, MakeUpdate(in.port_brResult_1));
        d.tailPtr = (q.tailPtr + 1) % rsd_cfg::BTB_QUEUE_SIZE;
        d.queueCount = (q.queueCount + 1) & countMask;
      }
    } else if (taken1) {
      const auto update = MakeUpdate(in.port_brResult_1);
      d.btbEntryArray.write(update.btbWA, update.btbWV);
    } else if (q.queueCount != 0) {
      const auto& update = q.btbQueue[q.headPtr];
      d.btbEntryArray.write(update.btbWA, update.btbWV);
      d.headPtr = (q.headPtr + 1) % rsd_cfg::BTB_QUEUE_SIZE;
      d.queueCount = q.queueCount - 1;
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
