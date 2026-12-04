// ActiveList model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module ActiveList, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/ActiveList_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/ActiveList_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/ActiveList_io.h"
struct ActiveList {
  using In = ActiveList_In; using Out = ActiveList_Out; using Care = ActiveList_Care; using Out_S = ActiveList_Out_S;
  using In_0 = ActiveList_In_0; using Out_0 = ActiveList_Out_0;
  using In_1 = ActiveList_In_1; using Out_1 = ActiveList_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using Index = rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH>;
      using Count = rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH + 1>;
      using Entry = std::remove_cvref_t<decltype(ActiveList_In::port_pushedTailData_0)>;
      using WriteData = std::remove_cvref_t<decltype(ActiveList_In::port_intWriteData_0)>;
      using FFlags = std::remove_cvref_t<decltype(ActiveList_In::port_fpFFlagsData_0)>;
      using FinishedMask = rsd_cfg::uint_for_t<rsd_cfg::ACTIVE_LIST_ENTRY_NUM>;

      Index headPtr{}, tailPtr{};
      Count count{}, recoveryEntryNum{};
      WriteData recoveryReg{};
      bool recoveryValid{};
      llmcpp::DArr<Entry, rsd_cfg::ACTIVE_LIST_ENTRY_NUM> activeList;
      FinishedMask finished{};
      llmcpp::DArr<FFlags, rsd_cfg::ACTIVE_LIST_ENTRY_NUM> fflagsState;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      Q::Index nextPushPtr{}, pushedTailPtr1{};
      Q::Count nextRecoveryEntryNum{};
      Q::WriteData nextRecoveryReg{};
      bool nextRecoveryValid{}, exceptionDetected{}, startRecoveryAtCommit{};
      bool writeEnable[rsd_cfg::ISSUE_WIDTH]{};
      Q::Index writePtr[rsd_cfg::ISSUE_WIDTH]{};
      bool writeFinished[rsd_cfg::ISSUE_WIDTH]{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // ActiveList models the queue, entry RAM, and execution results. State emits
    // commit status, phase 0 reads entries and the flush range, and phase 1
    // resolves dispatch and writeback recovery.
    using Write = ActiveList_io::port_intWriteData_t;
    static constexpr unsigned Entries = rsd_cfg::ACTIVE_LIST_ENTRY_NUM;
    static constexpr unsigned IndexMask = (1u << rsd_cfg::ACTIVE_LIST_ENTRY_NUM_BIT_WIDTH) - 1;
    static constexpr unsigned CountMask = (IndexMask << 1) | 1;
    static constexpr unsigned NotFinished = 0, Success = 1;
    static constexpr unsigned RefetchThis = 2, RefetchNext = 3, RefetchThisSerialized = 16;
    static constexpr unsigned ThisPC = 0, NextPC = 1, StoreNextPC = 2;
    static constexpr unsigned BranchTarget = 3, ThisPCSerialized = 6;

    // ActiveList.sv:73 Forward ring distance for recovery.
    LLMCPP_HELPER unsigned distance(unsigned from, unsigned to) {
        return (to >= from ? to - from : Entries + to - from) & CountMask;
    }

    // ActiveList.sv:218 Select each strictly older lane in issue order.
    LLMCPP_HELPER unsigned selectRecovery(const In_1& in, const Q& q, Tmp& t) {
        const bool enabled[rsd_cfg::ISSUE_WIDTH] = {
            in.port_intWrite_0 != 0, in.port_intWrite_1 != 0,
            in.port_complexWrite != 0, in.port_memWrite_0 != 0,
            in.port_memWrite_1 != 0, in.port_fpWrite != 0
        };
        const Q::WriteData writeData[rsd_cfg::ISSUE_WIDTH] = {
            in.port_intWriteData_0, in.port_intWriteData_1, in.port_complexWriteData_0,
            in.port_memWriteData_0, in.port_memWriteData_1, in.port_fpWriteData_0
        };

        t.nextRecoveryReg = q.recoveryReg;
        t.nextRecoveryValid = q.recoveryValid;
        unsigned oldest = q.recoveryValid ? distance(q.headPtr, Write::ptr(q.recoveryReg))
                                         : CountMask + 1;
        unsigned refetchType = ThisPC;
        for (unsigned i = 0; i < rsd_cfg::ISSUE_WIDTH; ++i) {
            if (!enabled[i]) continue;
            const auto& data = writeData[i];
            const unsigned state = Write::state(data);
            const unsigned ptr = Write::ptr(data);
            t.writeEnable[i] = true;
            t.writePtr[i] = ptr;
            t.writeFinished[i] = state != NotFinished;
            const unsigned age = distance(q.headPtr, ptr);
            if (state == NotFinished || state == Success || age >= oldest) continue;

            oldest = age;
            t.nextRecoveryReg = data;
            t.nextRecoveryValid = true;
            t.exceptionDetected = state == RefetchThis || state == RefetchNext ||
                                  state == RefetchThisSerialized;
            // An intermediate commit-time winner keeps this flag set.
            t.startRecoveryAtCommit |= !t.exceptionDetected;
            refetchType = ThisPC;
            if (state == RefetchNext) {
                refetchType = Write::isBranch(data) ? BranchTarget :
                              Write::isStore(data) ? StoreNextPC : NextPC;
            } else if (state == RefetchThisSerialized) {
                refetchType = ThisPCSerialized;
            }
        }
        // An accepted early refetch is marked successful for commit.
        if (t.exceptionDetected && !in.recovery_unableToStartRecovery) Write::set_state(t.nextRecoveryReg, Success);
        return refetchType;
    }

    // ActiveList.sv:388 Recover the full execution state at the saved exception.
    LLMCPP_HELPER unsigned headExecState(const Q& q, unsigned ptr) {
        if (q.recoveryValid && ptr == Write::ptr(q.recoveryReg))
            return Write::state(q.recoveryReg);
        return ((q.finished >> ptr) & 1) ? Success : NotFinished;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 15 outputs:
    //   ctrl_activeListEmpty port_allocatable port_fflagsData_0 port_fflagsData_1 port_headExecState_0
    //   port_headExecState_1 port_loadQueueRecoveryTailPtr port_pushedTailPtr_0 port_recoveryEntryNum
    //   port_storeQueueRecoveryTailPtr port_validEntryNum recovery_elp_FromCommitStage recovery_faultingDataAddr
    //   recovery_nextELP_FromCommitStage recovery_recoveredPC_FromCommitStage
    const unsigned head1 = (q.headPtr + 1) % Entries;
    out.ctrl_activeListEmpty = q.count == 0;
    out.port_allocatable = q.count <= Entries - rsd_cfg::RENAME_WIDTH;
    out.port_validEntryNum = q.count;
    out.port_pushedTailPtr_0 = q.tailPtr;
    out.port_fflagsData_0 = q.fflagsState[q.headPtr];
    out.port_fflagsData_1 = q.fflagsState[head1];
    out.port_headExecState_0 = headExecState(q, q.headPtr);
    out.port_headExecState_1 = headExecState(q, head1);
    out.port_recoveryEntryNum = q.recoveryEntryNum;
    out.port_loadQueueRecoveryTailPtr = Write::loadQueuePtr(q.recoveryReg);
    out.port_storeQueueRecoveryTailPtr = Write::storeQueuePtr(q.recoveryReg);
    out.recovery_elp_FromCommitStage = Write::elp(q.recoveryReg);
    out.recovery_nextELP_FromCommitStage = Write::nextELP(q.recoveryReg);
    out.recovery_faultingDataAddr = Write::dataAddr(q.recoveryReg);
    out.recovery_recoveredPC_FromCommitStage = Write::pc(q.recoveryReg);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 3 outputs:
    //   port_readData_0 port_readData_1 recovery_flushAllInsns
    //   inputs that become readable at this phase (5):
    //     port_popTailNum port_rst recovery_flushRangeHeadPtr recovery_flushRangeTailPtr recovery_toRecoveryPhase
    const bool readTail = rsd_cfg::RECOVERY_FROM_ACTIVE_LIST && in.port_popTailNum;
    const unsigned read0 = readTail ? (q.tailPtr + Entries - 1) % Entries : q.headPtr;
    const unsigned read1 = readTail ? (q.tailPtr + Entries - 2) % Entries : (q.headPtr + 1) % Entries;
    out.port_readData_0 = q.activeList[read0];
    out.port_readData_1 = q.activeList[read1];

    const auto head = in.recovery_flushRangeHeadPtr;
    const auto tail = in.recovery_flushRangeTailPtr;
    out.recovery_flushAllInsns = head == tail && q.count == Entries;
    t.nextRecoveryEntryNum = out.recovery_flushAllInsns ? Entries : distance(head, tail);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 8 outputs:
    //   port_detectedFlushRangeTailPtr port_exceptionOpPtr port_pushedTailPtr_1 recovery_elp_FromRwStage
    //   recovery_exceptionDetectedInRwStage recovery_nextELP_FromRwStage recovery_recoveredPC_FromRwStage
    //   recovery_refetchTypeFromRwStage
    //   inputs that become readable at this phase (19):
    //     port_complexWrite port_complexWriteData_0 port_fpFFlagsData_0 port_fpWrite port_fpWriteData_0
    //     port_intWriteData_0 port_intWriteData_1 port_intWrite_0 port_intWrite_1 port_memWriteData_0
    //     port_memWriteData_1 port_memWrite_0 port_memWrite_1 port_popHeadNum port_pushTail_0 port_pushTail_1
    //     port_pushedTailData_0 recovery_toCommitPhase recovery_unableToStartRecovery
    const unsigned pushNum = in.port_pushTail_0 + in.port_pushTail_1;
    t.pushedTailPtr1 = (q.tailPtr + in.port_pushTail_0) % Entries;
    t.nextPushPtr = (q.tailPtr + pushNum) & IndexMask;
    out.port_pushedTailPtr_1 = t.pushedTailPtr1;
    out.port_detectedFlushRangeTailPtr = t.nextPushPtr;

    out.recovery_refetchTypeFromRwStage = selectRecovery(in, q, t);
    out.recovery_exceptionDetectedInRwStage = t.exceptionDetected && !in.recovery_unableToStartRecovery;
    out.port_exceptionOpPtr = Write::ptr(t.nextRecoveryReg);
    out.recovery_recoveredPC_FromRwStage = Write::pc(t.nextRecoveryReg);
    out.recovery_elp_FromRwStage = Write::elp(t.nextRecoveryReg);
    out.recovery_nextELP_FromRwStage = Write::nextELP(t.nextRecoveryReg);
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // The entry RAM still accepts dispatch writes during reset.
    // DistributedMultiPortRAM (LVT): lower write port index (0) wins over (1).
    if (in.port_pushTail_1) d.activeList.set(t.pushedTailPtr1, in.port_pushedTailData_1);
    if (in.port_pushTail_0) d.activeList.set(q.tailPtr, in.port_pushedTailData_0);

    if (in.port_rst) {
        d.headPtr = 0;
        d.tailPtr = 0;
        d.count = 0;
        d.recoveryEntryNum = 0;
        d.recoveryReg = {};
        d.recoveryValid = false;
        return;
    }

    const unsigned pushNum = in.port_pushTail_0 + in.port_pushTail_1;
    d.headPtr = ((q.headPtr + in.port_popHeadNum) & IndexMask) % Entries;
    if (pushNum) {
        d.tailPtr = t.nextPushPtr % Entries;
    } else if (in.port_popTailNum) {
        const unsigned ptr = (q.tailPtr - in.port_popTailNum) & IndexMask;
        d.tailPtr = (ptr >= Entries ? ptr + Entries : ptr) & IndexMask;
    }
    d.count = (q.count + (pushNum ? pushNum : -in.port_popTailNum) - in.port_popHeadNum) & CountMask;

    if (in.recovery_toRecoveryPhase) d.recoveryEntryNum = t.nextRecoveryEntryNum;
    const bool clearRecovery = in.recovery_toRecoveryPhase &&
                              !t.exceptionDetected && !t.startRecoveryAtCommit;
    // Clearing uses the raw detection signal, even if recovery could not start.
    d.recoveryReg = clearRecovery ? Q::WriteData{} : t.nextRecoveryReg;
    d.recoveryValid = !clearRecovery && t.nextRecoveryValid;

    const bool push[rsd_cfg::RENAME_WIDTH] = {in.port_pushTail_0 != 0, in.port_pushTail_1 != 0};
    const Q::Index ptr[rsd_cfg::RENAME_WIDTH] = {q.tailPtr, t.pushedTailPtr1};
    auto finished = q.finished;
    // DistributedMultiPortRAM (LVT) ports: [push0, push1, we0..we5] -> lower port wins.
    constexpr unsigned FirstFP = rsd_cfg::ISSUE_WIDTH - rsd_cfg::FP_ISSUE_WIDTH;
    const Q::FFlags fpFlags[rsd_cfg::FP_ISSUE_WIDTH] = {in.port_fpFFlagsData_0};
    for (int i = int(rsd_cfg::ISSUE_WIDTH) - 1; i >= 0; --i) {
        if (!t.writeEnable[i]) continue;
        const auto bit = Q::FinishedMask{1} << t.writePtr[i];
        finished = t.writeFinished[i] ? finished | bit : finished & ~bit;
        if (i >= int(FirstFP)) d.fflagsState.set(t.writePtr[i], fpFlags[i - FirstFP]);
    }
    for (int i = int(rsd_cfg::RENAME_WIDTH) - 1; i >= 0; --i) {
        if (!push[i]) continue;
        finished &= ~(Q::FinishedMask{1} << ptr[i]);
        d.fflagsState.set(ptr[i], 0);
    }
    d.finished = finished;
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
static_assert(std::is_same_v<ActiveList::In, ActiveList_In> && std::is_same_v<ActiveList::Out, ActiveList_Out> && ActiveList::kFrameV3, "ActiveList: the generated frame was changed");
