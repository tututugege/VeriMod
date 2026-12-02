// SelectLogic model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module SelectLogic, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/SelectLogic_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/SelectLogic_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/SelectLogic_io.h"
struct SelectLogic {
  using In = SelectLogic_In; using Out = SelectLogic_Out; using Care = SelectLogic_Care; using Out_S = SelectLogic_Out_S;
  using In_0 = SelectLogic_In_0; using Out_0 = SelectLogic_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // SelectLogic, Picker, and InterleavedPicker: ph_0 gates requests and
    // selects issue lanes. There are no state outputs or next-state updates.
    using IssueQueueOneHotPath = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM>;
    using IssueQueueIndexPath = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM_BIT_WIDTH>;

    struct Selection {
        bool selected;
        IssueQueueIndexPath selectedPtr;
        IssueQueueOneHotPath selectedVector;
    };

    // Primitives/Picker.sv:24 Pick the remaining lowest index for each lane.
    template <int Width>
    LLMCPP_HELPER void picker(IssueQueueOneHotPath req, Selection* selection) {
        IssueQueueOneHotPath grant = 0;
        for (int lane = 0; lane < Width && req; ++lane) {
            const int entry = __builtin_ctzll(req);
            selection[lane].selected = true;
            selection[lane].selectedPtr = entry;
            grant |= IssueQueueOneHotPath{1} << entry;
            req &= req - 1;
        }
        for (int lane = 0; lane < Width; ++lane) {
            selection[lane].selectedVector = grant;
        }
    }

    // Primitives/Picker.sv:99 Each lane takes the first entry in its own stripe.
    template <int Width>
    LLMCPP_HELPER void interleavedPicker(IssueQueueOneHotPath req, Selection* selection) {
        IssueQueueOneHotPath grant = 0;
        int remaining = Width;
        for (; req && remaining; req &= req - 1) {
            const int entry = __builtin_ctzll(req);
            const int lane = entry % Width;
            if (!selection[lane].selected) {
                selection[lane].selected = true;
                selection[lane].selectedPtr = entry;
                grant |= IssueQueueOneHotPath{1} << entry;
                --remaining;
            }
        }
        for (int lane = 0; lane < Width; ++lane) {
            selection[lane].selectedVector = grant;
        }
    }

    // Scheduler/SelectLogic.sv:144 Pack the flattened request ports and gate by opReady.
    template <class... Flags>
    LLMCPP_HELPER IssueQueueOneHotPath readyRequest(IssueQueueOneHotPath opReady, Flags... flags) {
        static_assert(sizeof...(flags) == rsd_cfg::ISSUE_QUEUE_ENTRY_NUM);
        IssueQueueOneHotPath request = 0;
        int entry = 0;
        ((request |= uint64_t{flags} << entry++), ...);
        return request & opReady;
    }

    // Scheduler/SelectLogic.sv:162 Issue order: integer, complex, load, store, FP.
    LLMCPP_HELPER void selectRequests(const In_0& in, Selection (&selection)[rsd_cfg::ISSUE_WIDTH]) {
        using namespace rsd_cfg;
        if (!in.port_opReady) return;

        const auto intRequest = readyRequest(in.port_opReady,
            in.port_intIssueReq_0, in.port_intIssueReq_1, in.port_intIssueReq_2, in.port_intIssueReq_3,
            in.port_intIssueReq_4, in.port_intIssueReq_5, in.port_intIssueReq_6, in.port_intIssueReq_7,
            in.port_intIssueReq_8, in.port_intIssueReq_9, in.port_intIssueReq_10, in.port_intIssueReq_11,
            in.port_intIssueReq_12, in.port_intIssueReq_13, in.port_intIssueReq_14, in.port_intIssueReq_15);
        const auto compRequest = readyRequest(in.port_opReady,
            in.port_complexIssueReq_0, in.port_complexIssueReq_1, in.port_complexIssueReq_2, in.port_complexIssueReq_3,
            in.port_complexIssueReq_4, in.port_complexIssueReq_5, in.port_complexIssueReq_6, in.port_complexIssueReq_7,
            in.port_complexIssueReq_8, in.port_complexIssueReq_9, in.port_complexIssueReq_10, in.port_complexIssueReq_11,
            in.port_complexIssueReq_12, in.port_complexIssueReq_13, in.port_complexIssueReq_14, in.port_complexIssueReq_15);
        const auto loadRequest = readyRequest(in.port_opReady,
            in.port_loadIssueReq_0, in.port_loadIssueReq_1, in.port_loadIssueReq_2, in.port_loadIssueReq_3,
            in.port_loadIssueReq_4, in.port_loadIssueReq_5, in.port_loadIssueReq_6, in.port_loadIssueReq_7,
            in.port_loadIssueReq_8, in.port_loadIssueReq_9, in.port_loadIssueReq_10, in.port_loadIssueReq_11,
            in.port_loadIssueReq_12, in.port_loadIssueReq_13, in.port_loadIssueReq_14, in.port_loadIssueReq_15);
        const auto storeRequest = readyRequest(in.port_opReady,
            in.port_storeIssueReq_0, in.port_storeIssueReq_1, in.port_storeIssueReq_2, in.port_storeIssueReq_3,
            in.port_storeIssueReq_4, in.port_storeIssueReq_5, in.port_storeIssueReq_6, in.port_storeIssueReq_7,
            in.port_storeIssueReq_8, in.port_storeIssueReq_9, in.port_storeIssueReq_10, in.port_storeIssueReq_11,
            in.port_storeIssueReq_12, in.port_storeIssueReq_13, in.port_storeIssueReq_14, in.port_storeIssueReq_15);
        const auto fpRequest = readyRequest(in.port_opReady,
            in.port_fpIssueReq_0, in.port_fpIssueReq_1, in.port_fpIssueReq_2, in.port_fpIssueReq_3,
            in.port_fpIssueReq_4, in.port_fpIssueReq_5, in.port_fpIssueReq_6, in.port_fpIssueReq_7,
            in.port_fpIssueReq_8, in.port_fpIssueReq_9, in.port_fpIssueReq_10, in.port_fpIssueReq_11,
            in.port_fpIssueReq_12, in.port_fpIssueReq_13, in.port_fpIssueReq_14, in.port_fpIssueReq_15);

        constexpr int compBegin = INT_ISSUE_WIDTH;
        constexpr int loadBegin = compBegin + COMPLEX_ISSUE_WIDTH;
        constexpr int storeBegin = loadBegin + LOAD_ISSUE_WIDTH;
        constexpr int fpBegin = storeBegin + STORE_ISSUE_WIDTH;
        static_assert(fpBegin + FP_ISSUE_WIDTH == ISSUE_WIDTH);
        interleavedPicker<INT_ISSUE_WIDTH>(intRequest, selection);
        picker<COMPLEX_ISSUE_WIDTH>(compRequest, selection + compBegin);
        picker<LOAD_ISSUE_WIDTH>(loadRequest, selection + loadBegin);
        picker<STORE_ISSUE_WIDTH>(storeRequest, selection + storeBegin);
        picker<FP_ISSUE_WIDTH>(fpRequest, selection + fpBegin);
    }

    // Scheduler/SelectLogic.sv:215 Publish grants and mirror the recovery ports.
    LLMCPP_HELPER void writeSelected(const Selection (&selection)[rsd_cfg::ISSUE_WIDTH], Out_0& out) {
        const auto writeLane = [](const Selection& lane, auto& portSelected, auto& portSelectedPtr,
                                  auto& portSelectedVector, auto& recoverySelected, auto& recoverySelectedPtr) {
            portSelected = recoverySelected = lane.selected;
            portSelectedPtr = recoverySelectedPtr = lane.selectedPtr;
            portSelectedVector = lane.selectedVector;
        };
        static_assert(rsd_cfg::ISSUE_WIDTH == 6, "Update flattened selection ports");
        writeLane(selection[0], out.port_selected_0, out.port_selectedPtr_0, out.port_selectedVector_0,
                  out.recovery_selected_0, out.recovery_selectedPtr_0);
        writeLane(selection[1], out.port_selected_1, out.port_selectedPtr_1, out.port_selectedVector_1,
                  out.recovery_selected_1, out.recovery_selectedPtr_1);
        writeLane(selection[2], out.port_selected_2, out.port_selectedPtr_2, out.port_selectedVector_2,
                  out.recovery_selected_2, out.recovery_selectedPtr_2);
        writeLane(selection[3], out.port_selected_3, out.port_selectedPtr_3, out.port_selectedVector_3,
                  out.recovery_selected_3, out.recovery_selectedPtr_3);
        writeLane(selection[4], out.port_selected_4, out.port_selectedPtr_4, out.port_selectedVector_4,
                  out.recovery_selected_4, out.recovery_selectedPtr_4);
        writeLane(selection[5], out.port_selected_5, out.port_selectedPtr_5, out.port_selectedVector_5,
                  out.recovery_selected_5, out.recovery_selectedPtr_5);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 30 outputs:
    //   port_selectedPtr_0 port_selectedPtr_1 port_selectedPtr_2 port_selectedPtr_3 port_selectedPtr_4
    //   port_selectedPtr_5 port_selectedVector_0 port_selectedVector_1 port_selectedVector_2 port_selectedVector_3
    //   port_selectedVector_4 port_selectedVector_5 port_selected_0 port_selected_1 port_selected_2 port_selected_3
    //   port_selected_4 port_selected_5 recovery_selectedPtr_0 recovery_selectedPtr_1 recovery_selectedPtr_2
    //   recovery_selectedPtr_3 recovery_selectedPtr_4 recovery_selectedPtr_5 recovery_selected_0 recovery_selected_1
    //   recovery_selected_2 recovery_selected_3 recovery_selected_4 recovery_selected_5
    //   inputs that become readable at this phase (81):
    //     port_complexIssueReq_0 port_complexIssueReq_1 port_complexIssueReq_10 port_complexIssueReq_11
    //     port_complexIssueReq_12 port_complexIssueReq_13 port_complexIssueReq_14 port_complexIssueReq_15
    //     port_complexIssueReq_2 port_complexIssueReq_3 port_complexIssueReq_4 port_complexIssueReq_5
    //     port_complexIssueReq_6 port_complexIssueReq_7 port_complexIssueReq_8 port_complexIssueReq_9
    //     port_fpIssueReq_0 port_fpIssueReq_1 port_fpIssueReq_10 port_fpIssueReq_11 port_fpIssueReq_12
    //     port_fpIssueReq_13 port_fpIssueReq_14 port_fpIssueReq_15 port_fpIssueReq_2 port_fpIssueReq_3
    //     port_fpIssueReq_4 port_fpIssueReq_5 port_fpIssueReq_6 port_fpIssueReq_7 port_fpIssueReq_8
    //     port_fpIssueReq_9 port_intIssueReq_0 port_intIssueReq_1 port_intIssueReq_10 port_intIssueReq_11
    //     port_intIssueReq_12 port_intIssueReq_13 port_intIssueReq_14 port_intIssueReq_15 port_intIssueReq_2
    //     port_intIssueReq_3 port_intIssueReq_4 port_intIssueReq_5 port_intIssueReq_6 port_intIssueReq_7
    //     port_intIssueReq_8 port_intIssueReq_9 port_loadIssueReq_0 port_loadIssueReq_1 port_loadIssueReq_10
    //     port_loadIssueReq_11 port_loadIssueReq_12 port_loadIssueReq_13 port_loadIssueReq_14 port_loadIssueReq_15
    //     port_loadIssueReq_2 port_loadIssueReq_3 port_loadIssueReq_4 port_loadIssueReq_5 port_loadIssueReq_6
    //     port_loadIssueReq_7 port_loadIssueReq_8 port_loadIssueReq_9 port_opReady port_storeIssueReq_0
    //     port_storeIssueReq_1 port_storeIssueReq_10 port_storeIssueReq_11 port_storeIssueReq_12
    //     port_storeIssueReq_13 port_storeIssueReq_14 port_storeIssueReq_15 port_storeIssueReq_2
    //     port_storeIssueReq_3 port_storeIssueReq_4 port_storeIssueReq_5 port_storeIssueReq_6 port_storeIssueReq_7
    //     port_storeIssueReq_8 port_storeIssueReq_9
    // A lane without a request has a defined zero pointer.
    Selection portSelection[rsd_cfg::ISSUE_WIDTH]{};
    selectRequests(in, portSelection);
    writeSelected(portSelection, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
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
static_assert(std::is_same_v<SelectLogic::In, SelectLogic_In> && std::is_same_v<SelectLogic::Out, SelectLogic_Out> && SelectLogic::kFrameV3, "SelectLogic: the generated frame was changed");
