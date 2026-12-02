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
    // Picker.sv and Scheduler/SelectLogic.sv. Phase 0 forms the ready request
    // vectors, picks each issue class, and drives both consumers of the result.
    using IssueQueueOneHotPath =
        rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM>;
    using IssueQueueIndexPath =
        rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM_BIT_WIDTH>;

    template <int GRANT_NUM>
    struct PickerResult {
      IssueQueueOneHotPath grant{};
      IssueQueueIndexPath grantPtr[GRANT_NUM]{};
      bool granted[GRANT_NUM]{};
    };

    // Picker.sv:9 Pick the lowest remaining request for each grant port.
    template <int GRANT_NUM>
    LLMCPP_HELPER inline PickerResult<GRANT_NUM> Picker(IssueQueueOneHotPath req) {
      PickerResult<GRANT_NUM> result{};
      IssueQueueOneHotPath reqTmp = req;
      for (int p = 0; p < GRANT_NUM; ++p) {
        if (reqTmp != 0) {
          const int grantPtr = __builtin_ctz(reqTmp);
          result.granted[p] = true;
          result.grantPtr[p] = grantPtr;
          result.grant |= 1u << grantPtr;
          reqTmp &= reqTmp - 1;
        }
      }
      return result;
    }

    // Picker.sv:84 Each integer port scans only its own interleaved index class.
    template <int GRANT_NUM>
    LLMCPP_HELPER inline PickerResult<GRANT_NUM> InterleavedPicker(
        IssueQueueOneHotPath req) {
      PickerResult<GRANT_NUM> result{};
      IssueQueueOneHotPath reqTmp = req;
      for (int p = 0; p < GRANT_NUM; ++p) {
        for (int e = p; e < rsd_cfg::ISSUE_QUEUE_ENTRY_NUM; e += GRANT_NUM) {
          if ((reqTmp & (1u << e)) != 0) {
            result.grant |= 1u << e;
            result.granted[p] = true;
            result.grantPtr[p] = e;
            reqTmp &= ~(1u << e);
            break;
          }
        }
      }
      return result;
    }

    struct SelectRequests {
      IssueQueueOneHotPath intRequest{};
      IssueQueueOneHotPath compRequest{};
      IssueQueueOneHotPath loadRequest{};
      IssueQueueOneHotPath storeRequest{};
      IssueQueueOneHotPath fpRequest{};
    };

    // Scheduler/SelectLogic.sv:143 Gate every request class with opReady.
    LLMCPP_HELPER inline SelectRequests makeRequests(const In_0& in) {
      const uint8_t intIssueReq[rsd_cfg::ISSUE_QUEUE_ENTRY_NUM] = {
          in.port_intIssueReq_0, in.port_intIssueReq_1, in.port_intIssueReq_2,
          in.port_intIssueReq_3, in.port_intIssueReq_4, in.port_intIssueReq_5,
          in.port_intIssueReq_6, in.port_intIssueReq_7, in.port_intIssueReq_8,
          in.port_intIssueReq_9, in.port_intIssueReq_10, in.port_intIssueReq_11,
          in.port_intIssueReq_12, in.port_intIssueReq_13, in.port_intIssueReq_14,
          in.port_intIssueReq_15};
      const uint8_t complexIssueReq[rsd_cfg::ISSUE_QUEUE_ENTRY_NUM] = {
          in.port_complexIssueReq_0, in.port_complexIssueReq_1,
          in.port_complexIssueReq_2, in.port_complexIssueReq_3,
          in.port_complexIssueReq_4, in.port_complexIssueReq_5,
          in.port_complexIssueReq_6, in.port_complexIssueReq_7,
          in.port_complexIssueReq_8, in.port_complexIssueReq_9,
          in.port_complexIssueReq_10, in.port_complexIssueReq_11,
          in.port_complexIssueReq_12, in.port_complexIssueReq_13,
          in.port_complexIssueReq_14, in.port_complexIssueReq_15};
      const uint8_t loadIssueReq[rsd_cfg::ISSUE_QUEUE_ENTRY_NUM] = {
          in.port_loadIssueReq_0, in.port_loadIssueReq_1, in.port_loadIssueReq_2,
          in.port_loadIssueReq_3, in.port_loadIssueReq_4, in.port_loadIssueReq_5,
          in.port_loadIssueReq_6, in.port_loadIssueReq_7, in.port_loadIssueReq_8,
          in.port_loadIssueReq_9, in.port_loadIssueReq_10, in.port_loadIssueReq_11,
          in.port_loadIssueReq_12, in.port_loadIssueReq_13, in.port_loadIssueReq_14,
          in.port_loadIssueReq_15};
      const uint8_t storeIssueReq[rsd_cfg::ISSUE_QUEUE_ENTRY_NUM] = {
          in.port_storeIssueReq_0, in.port_storeIssueReq_1, in.port_storeIssueReq_2,
          in.port_storeIssueReq_3, in.port_storeIssueReq_4, in.port_storeIssueReq_5,
          in.port_storeIssueReq_6, in.port_storeIssueReq_7, in.port_storeIssueReq_8,
          in.port_storeIssueReq_9, in.port_storeIssueReq_10, in.port_storeIssueReq_11,
          in.port_storeIssueReq_12, in.port_storeIssueReq_13, in.port_storeIssueReq_14,
          in.port_storeIssueReq_15};
      const uint8_t fpIssueReq[rsd_cfg::ISSUE_QUEUE_ENTRY_NUM] = {
          in.port_fpIssueReq_0, in.port_fpIssueReq_1, in.port_fpIssueReq_2,
          in.port_fpIssueReq_3, in.port_fpIssueReq_4, in.port_fpIssueReq_5,
          in.port_fpIssueReq_6, in.port_fpIssueReq_7, in.port_fpIssueReq_8,
          in.port_fpIssueReq_9, in.port_fpIssueReq_10, in.port_fpIssueReq_11,
          in.port_fpIssueReq_12, in.port_fpIssueReq_13, in.port_fpIssueReq_14,
          in.port_fpIssueReq_15};

      SelectRequests request{};
      for (int i = 0; i < rsd_cfg::ISSUE_QUEUE_ENTRY_NUM; ++i) {
        const IssueQueueOneHotPath ready = (in.port_opReady >> i) & 1u;
        request.intRequest |= (ready & intIssueReq[i]) << i;
        request.compRequest |= (ready & complexIssueReq[i]) << i;
        request.loadRequest |= (ready & loadIssueReq[i]) << i;
        request.storeRequest |= (ready & storeIssueReq[i]) << i;
        request.fpRequest |= (ready & fpIssueReq[i]) << i;
      }
      return request;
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
      const SelectRequests request = makeRequests(in);
      const auto intSelection =
          InterleavedPicker<rsd_cfg::INT_ISSUE_WIDTH>(request.intRequest);
      const auto compSelection =
          Picker<rsd_cfg::COMPLEX_ISSUE_WIDTH>(request.compRequest);
      const auto loadSelection =
          Picker<rsd_cfg::LOAD_ISSUE_WIDTH>(request.loadRequest);
      const auto storeSelection =
          Picker<rsd_cfg::STORE_ISSUE_WIDTH>(request.storeRequest);
      const auto fpSelection =
          Picker<rsd_cfg::FP_ISSUE_WIDTH>(request.fpRequest);

      // Scheduler/SelectLogic.sv:162 Route the integer picker to ports 0 and 1.
      out.port_selectedPtr_0 = intSelection.grantPtr[0];
      out.port_selectedPtr_1 = intSelection.grantPtr[1];
      out.port_selectedVector_0 = intSelection.grant;
      out.port_selectedVector_1 = intSelection.grant;
      out.port_selected_0 = intSelection.granted[0];
      out.port_selected_1 = intSelection.granted[1];

      // Scheduler/SelectLogic.sv:170 Route the complex picker to port 2.
      out.port_selectedPtr_2 = compSelection.grantPtr[0];
      out.port_selectedVector_2 = compSelection.grant;
      out.port_selected_2 = compSelection.granted[0];

      // Scheduler/SelectLogic.sv:188 Route load and store to ports 3 and 4.
      out.port_selectedPtr_3 = loadSelection.grantPtr[0];
      out.port_selectedVector_3 = loadSelection.grant;
      out.port_selected_3 = loadSelection.granted[0];
      out.port_selectedPtr_4 = storeSelection.grantPtr[0];
      out.port_selectedVector_4 = storeSelection.grant;
      out.port_selected_4 = storeSelection.granted[0];

      // Scheduler/SelectLogic.sv:205 Route the FP picker to port 5.
      out.port_selectedPtr_5 = fpSelection.grantPtr[0];
      out.port_selectedVector_5 = fpSelection.grant;
      out.port_selected_5 = fpSelection.granted[0];

      // Scheduler/SelectLogic.sv:218 Recovery sees the same grants, without vectors.
      out.recovery_selectedPtr_0 = out.port_selectedPtr_0;
      out.recovery_selectedPtr_1 = out.port_selectedPtr_1;
      out.recovery_selectedPtr_2 = out.port_selectedPtr_2;
      out.recovery_selectedPtr_3 = out.port_selectedPtr_3;
      out.recovery_selectedPtr_4 = out.port_selectedPtr_4;
      out.recovery_selectedPtr_5 = out.port_selectedPtr_5;
      out.recovery_selected_0 = out.port_selected_0;
      out.recovery_selected_1 = out.port_selected_1;
      out.recovery_selected_2 = out.port_selected_2;
      out.recovery_selected_3 = out.port_selected_3;
      out.recovery_selected_4 = out.port_selected_4;
      out.recovery_selected_5 = out.port_selected_5;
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
