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
      // RenameLogicCommitter.sv:22-38 -- recovery phase and remaining active-list count.
      uint8_t phase{};
      rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH + 1> recoveryCount{};

      // RenameLogicCommitter.sv:70-89 -- delayed released physical registers.
      struct ReleasedRegister {
        uint8_t releaseReg{};
        rsd_cfg::uint_for_t<rsd_cfg::PREG_NUM_BIT_WIDTH> phyReleasedReg{};
      };
      llmcpp::DArr<ReleasedRegister, rsd_cfg::COMMIT_WIDTH> regReleasedReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // Combinational next-state values and the shared recovery release count.
      uint8_t releaseNum{};
      uint8_t nextPhase{};
      rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH + 1> nextRecoveryCount{};
      Q::ReleasedRegister nextReleasedReg[rsd_cfg::COMMIT_WIDTH]{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // RenameLogicCommitter.sv: ph_state decodes registered recovery state and the
    // released-register pipeline; ph_0 forms both combinational next-state blocks;
    // ph_next clocks the phase/count and released-register records.
    using AL = RenameLogicCommitter_io::activeList_readData_t;
    enum Encoding : uint8_t {
      PHASE_COMMIT = 0, PHASE_RECOVER_0 = 1, PHASE_RECOVER_1 = 2
    };

    // RenameLogicCommitter.sv:158-191 -- at most one commit group drains per cycle.
    LLMCPP_HELPER uint8_t recoveryReleaseNum(const Q& q) {
      return q.recoveryCount < rsd_cfg::COMMIT_WIDTH ? q.recoveryCount : rsd_cfg::COMMIT_WIDTH;
    }

    // RenameLogicCommitter.sv:42-68 -- commit/recovery state machine.
    LLMCPP_HELPER void nextState(const In_0& in, const Q& q, Tmp& t) {
      if (in.port_rst) {
        t.nextPhase = PHASE_COMMIT;
        t.nextRecoveryCount = 0;
      }
      else if (in.recovery_toRecoveryPhase) {
        t.nextPhase = PHASE_RECOVER_0;
        t.nextRecoveryCount = 0;
      }
      else if (q.phase == PHASE_RECOVER_0) {
        t.nextPhase = PHASE_RECOVER_1;
        t.nextRecoveryCount = in.activeList_recoveryEntryNum;
      }
      else if (q.phase == PHASE_RECOVER_1) {
        t.nextPhase = q.recoveryCount == 0 ? PHASE_COMMIT : PHASE_RECOVER_1;
        t.nextRecoveryCount = q.recoveryCount > rsd_cfg::COMMIT_WIDTH ?
                              q.recoveryCount - rsd_cfg::COMMIT_WIDTH : 0;
      }
      else {
        t.nextPhase = q.phase;
        t.nextRecoveryCount = q.recoveryCount;
      }
    }

    // RenameLogicCommitter.sv:99-214 -- active-list pops and next released registers.
    LLMCPP_HELPER void commitmentRecovery(const In_0& in, const Q& q, Tmp& t,
                                          uint8_t& popHeadNum) {
      const uint64_t alReadData[rsd_cfg::COMMIT_WIDTH] = {
        in.activeList_readData_0, in.activeList_readData_1
      };

      if (q.phase == PHASE_COMMIT) {
        popHeadNum = in.port_commit ? in.port_commitNum : 0;
        for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
          t.nextReleasedReg[i].releaseReg =
              in.port_commit && i < in.port_commitNum ? AL::writeReg(alReadData[i]) : rsd_cfg::FALSE;
          t.nextReleasedReg[i].phyReleasedReg = AL::phyPrevDstRegNum(alReadData[i]);
        }
      }
      else if (q.phase == PHASE_RECOVER_0) {
        popHeadNum = 0;
        for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
          t.nextReleasedReg[i].releaseReg = rsd_cfg::FALSE;
          t.nextReleasedReg[i].phyReleasedReg = 0;
        }
      }
      else {
        popHeadNum = rsd_cfg::RECOVERY_FROM_RRMT ? t.releaseNum : 0;
        for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
          t.nextReleasedReg[i].releaseReg =
              i < t.releaseNum ? AL::writeReg(alReadData[i]) : rsd_cfg::FALSE;
          t.nextReleasedReg[i].phyReleasedReg = AL::phyDstRegNum(alReadData[i]);
        }
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 7 outputs:
    //   activeList_popTailNum port_flushNum port_phyReleasedReg_0 port_phyReleasedReg_1 port_releaseReg_0
    //   port_releaseReg_1 recovery_inRecoveryAL
      // RenameLogicCommitter.sv:92-97,105-214 -- registered-state outputs.
      const bool recovering = q.phase != PHASE_COMMIT;
      const bool draining = q.phase != PHASE_COMMIT && q.phase != PHASE_RECOVER_0;
      t.releaseNum = draining ? recoveryReleaseNum(q) : 0;

      out.activeList_popTailNum = draining && !rsd_cfg::RECOVERY_FROM_RRMT ? t.releaseNum : 0;
      out.port_flushNum = draining ? t.releaseNum : 0;
      out.recovery_inRecoveryAL = recovering;
      out.port_releaseReg_0 = q.regReleasedReg[0].releaseReg;
      out.port_releaseReg_1 = q.regReleasedReg[1].releaseReg;
      out.port_phyReleasedReg_0 = q.regReleasedReg[0].phyReleasedReg;
      out.port_phyReleasedReg_1 = q.regReleasedReg[1].phyReleasedReg;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 1 outputs:
    //   activeList_popHeadNum
    //   inputs that become readable at this phase (8):
    //     activeList_readData_0 activeList_readData_1 activeList_recoveryEntryNum port_commit port_commitNum
    //     port_rst recovery_toCommitPhase recovery_toRecoveryPhase
      nextState(in, q, t);
      commitmentRecovery(in, q, t, out.activeList_popHeadNum);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
      // RenameLogicCommitter.sv:35-38,81-90 -- sequential state updates.
      if (q.phase != t.nextPhase) d.phase = t.nextPhase;
      if (q.recoveryCount != t.nextRecoveryCount) d.recoveryCount = t.nextRecoveryCount;
      for (int i = 0; i < rsd_cfg::COMMIT_WIDTH; ++i) {
        const auto& current = q.regReleasedReg[i];
        if (in.port_rst) {
          if (current.releaseReg != 0) d.regReleasedReg.at(i).releaseReg = 0;
          if (current.phyReleasedReg != 0) d.regReleasedReg.at(i).phyReleasedReg = 0;
        }
        else {
          const auto& next = t.nextReleasedReg[i];
          if (current.releaseReg != next.releaseReg ||
              current.phyReleasedReg != next.phyReleasedReg)
            d.regReleasedReg.at(i) = next;
        }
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
static_assert(std::is_same_v<RenameLogicCommitter::In, RenameLogicCommitter_In> && std::is_same_v<RenameLogicCommitter::Out, RenameLogicCommitter_Out> && RenameLogicCommitter::kFrameV3, "RenameLogicCommitter: the generated frame was changed");
