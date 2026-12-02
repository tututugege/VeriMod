// RenameLogicCommitter model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module RenameLogicCommitter, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/RenameLogicCommitter_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/RenameLogicCommitter_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/RenameLogicCommitter_io.h"
struct RenameLogicCommitter {
  using In = RenameLogicCommitter_In; using Out = RenameLogicCommitter_Out; using Care = RenameLogicCommitter_Care; using Out_S = RenameLogicCommitter_Out_S;
  using In_0 = RenameLogicCommitter_In_0; using Out_0 = RenameLogicCommitter_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      enum Phase { PHASE_COMMIT, PHASE_RECOVER_0, PHASE_RECOVER_1 };
      Phase phase = PHASE_COMMIT;
      rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH + 1> recoveryCount{};
      rsd_cfg::uint_for_t<rsd_cfg::COMMIT_WIDTH> releaseReg{};
      llmcpp::DArr<rsd_cfg::uint_for_t<rsd_cfg::PREG_NUM_BIT_WIDTH>, rsd_cfg::COMMIT_WIDTH>
          phyReleasedReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      rsd_cfg::uint_for_t<rsd_cfg::COMMIT_WIDTH_BIT_SIZE + 1> releaseNum{};
      rsd_cfg::uint_for_t<rsd_cfg::COMMIT_WIDTH_BIT_SIZE + 1> popHeadNum{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RenameLogicCommitter: state publishes recovery controls and the release pipeline;
    // ph_0 selects the head-pop count, and ph_next clocks the FSM and release pipeline.

    // RenameLogic/RenameLogicCommitter.sv:42 Recovery state machine.
    LLMCPP_HELPER void advanceRecovery(const In& in, const Q& q, const Tmp& t, D& d) {
      if (in.port_rst || in.recovery_toRecoveryPhase) {
        d.phase = in.port_rst ? Q::PHASE_COMMIT : Q::PHASE_RECOVER_0;
        d.recoveryCount = 0;
      } else if (q.phase == Q::PHASE_RECOVER_0) {
        d.phase = Q::PHASE_RECOVER_1;
        d.recoveryCount = in.activeList_recoveryEntryNum;
      } else if (q.phase == Q::PHASE_RECOVER_1) {
        if (q.recoveryCount == 0) {
          d.phase = Q::PHASE_COMMIT;
        }
        d.recoveryCount = q.recoveryCount - t.releaseNum;
      }
    }

    // RenameLogic/RenameLogicCommitter.sv:71 Publish the registered release lanes.
    LLMCPP_HELPER void releasedRegisters(const Q& q, Out_S& out) {
      out.port_releaseReg_0 = q.releaseReg & 1;
      out.port_releaseReg_1 = (q.releaseReg >> 1) & 1;
      out.port_phyReleasedReg_0 = q.phyReleasedReg[0];
      out.port_phyReleasedReg_1 = q.phyReleasedReg[1];
    }

    // RenameLogic/RenameLogicCommitter.sv:100 Select the register to release for one lane.
    template <int Lane, class Entry>
    LLMCPP_HELPER uint64_t selectReleasedRegister(const Entry& alReadData, const Q& q,
                                                 unsigned releaseNum, bool clear, D& d) {
      using ReadData = RenameLogicCommitter_io::activeList_readData_t;
      if (clear) {
        d.phyReleasedReg.at(Lane) = 0;
        return 0;
      }
      // The payload is defined even when the lane does not release a register.
      d.phyReleasedReg.at(Lane) = q.phase == Q::PHASE_COMMIT
          ? ReadData::phyPrevDstRegNum(alReadData) : ReadData::phyDstRegNum(alReadData);
      return (Lane < releaseNum && ReadData::writeReg(alReadData)) ? (uint64_t{1} << Lane) : 0;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 7 outputs:
    //   activeList_popTailNum port_flushNum port_phyReleasedReg_0 port_phyReleasedReg_1 port_releaseReg_0
    //   port_releaseReg_1 recovery_inRecoveryAL
    if (q.phase == Q::PHASE_RECOVER_1) {
      t.releaseNum = q.recoveryCount < rsd_cfg::COMMIT_WIDTH ? q.recoveryCount : rsd_cfg::COMMIT_WIDTH;
    }
    out.activeList_popTailNum = rsd_cfg::RECOVERY_FROM_RRMT ? 0 : t.releaseNum;
    out.port_flushNum = t.releaseNum;
    out.recovery_inRecoveryAL = q.phase != Q::PHASE_COMMIT;
    releasedRegisters(q, out);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 1 outputs:
    //   activeList_popHeadNum
    //   inputs that become readable at this phase (8):
    //     activeList_readData_0 activeList_readData_1 activeList_recoveryEntryNum port_commit port_commitNum
    //     port_rst recovery_toCommitPhase recovery_toRecoveryPhase
    t.popHeadNum = q.phase == Q::PHASE_COMMIT ? (in.port_commit ? in.port_commitNum : 0)
                                            : (rsd_cfg::RECOVERY_FROM_RRMT ? t.releaseNum : 0);
    out.activeList_popHeadNum = t.popHeadNum;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    advanceRecovery(in, q, t, d);
    const bool clear = in.port_rst || q.phase == Q::PHASE_RECOVER_0;
    const unsigned releaseNum = q.phase == Q::PHASE_COMMIT ? t.popHeadNum : t.releaseNum;
    const auto releaseReg0 = selectReleasedRegister<0>(in.activeList_readData_0, q, releaseNum, clear, d);
    const auto releaseReg1 = selectReleasedRegister<1>(in.activeList_readData_1, q, releaseNum, clear, d);
    d.releaseReg = releaseReg0 | releaseReg1;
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
static_assert(std::is_same_v<RenameLogicCommitter::In, RenameLogicCommitter_In> && std::is_same_v<RenameLogicCommitter::Out, RenameLogicCommitter_Out> && RenameLogicCommitter::kFrameV3, "RenameLogicCommitter: the generated frame was changed");
