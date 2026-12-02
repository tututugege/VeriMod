// WakeupLogic model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module WakeupLogic, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/WakeupLogic_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/WakeupLogic_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/WakeupLogic_io.h"
struct WakeupLogic {
  using In = WakeupLogic_In; using Out = WakeupLogic_Out; using Care = WakeupLogic_Care; using Out_S = WakeupLogic_Out_S;
  using In_0 = WakeupLogic_In_0; using Out_0 = WakeupLogic_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      // ProducerMatrix.matrix: packed producer rows, with several rows per 64-bit word.
      llmcpp::BV<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM * rsd_cfg::ISSUE_QUEUE_ENTRY_NUM> matrix{};
      // ReadyBitTable's distributed RAM and its sequential reset index.
      llmcpp::BV<rsd_cfg::PREG_NUM> ready{};
      rsd_cfg::uint_for_t<rsd_cfg::PREG_NUM_BIT_WIDTH> resetIndex{};
      // WakeupLogic.storeBitVectorReg.
      rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM> storeBitVectorReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      llmcpp::BV<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM * rsd_cfg::ISSUE_QUEUE_ENTRY_NUM> nextMatrix{};
      uint8_t dispatchedSrcRegNotReady[rsd_cfg::DISPATCH_WIDTH]{};
      uint64_t wakeupTags{};
      rsd_cfg::uint_for_t<rsd_cfg::DISPATCH_WIDTH * WakeupLogic_io::port_writeDstTag_t::W> dispatchedDstTags{};
      rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM> dependStoreBitVector[rsd_cfg::DISPATCH_WIDTH]{};
      rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM> storeBitVector{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models WakeupLogic and its ReadyBitTable/ProducerMatrix children. Phase 0 computes the
    // combinational ready table, store dependency vectors, and post-wakeup opReady; ph_next clocks
    // the matrix, ready RAM, reset index, and store vector.
    using MatrixRow = rsd_cfg::uint_for_t<rsd_cfg::ISSUE_QUEUE_ENTRY_NUM>;

    // WakeupLogic.sv:76-79,128-134 -- select one packed source tag/pointer field.
    LLMCPP_HELPER uint8_t dispatchedSrcRegNum(uint64_t tag, int j) {
      if (j == 0) return WakeupLogic_io::port_writeSrcTag_t::regTag_0_num(tag);
      if (j == 1) return WakeupLogic_io::port_writeSrcTag_t::regTag_1_num(tag);
      return WakeupLogic_io::port_writeSrcTag_t::regTag_2_num(tag);
    }
    LLMCPP_HELPER uint8_t dispatchedSrcRegValid(uint64_t tag, int j) {
      if (j == 0) return WakeupLogic_io::port_writeSrcTag_t::regTag_0_valid(tag);
      if (j == 1) return WakeupLogic_io::port_writeSrcTag_t::regTag_1_valid(tag);
      return WakeupLogic_io::port_writeSrcTag_t::regTag_2_valid(tag);
    }
    LLMCPP_HELPER uint8_t dispatchedSrcRegPtr(uint64_t tag, int j) {
      if (j == 0) return WakeupLogic_io::port_writeSrcTag_t::regPtr_0_ptr(tag);
      if (j == 1) return WakeupLogic_io::port_writeSrcTag_t::regPtr_1_ptr(tag);
      return WakeupLogic_io::port_writeSrcTag_t::regPtr_2_ptr(tag);
    }

    // ReadyBitTable.sv:122-130 -- compare all packed wakeup tags with one source tag.
    LLMCPP_HELPER bool wakeupTagMatch(uint64_t wakeupTags, uint8_t srcNum) {
      constexpr int tagWidth = WakeupLogic_io::port_wakeupDstTag_t::W;
      constexpr uint64_t byteLanes = ~uint64_t{} / ((uint64_t{1} << tagWidth) - 1);
      constexpr uint64_t byteHighBits = byteLanes << (tagWidth - 1);
      const uint64_t srcTag = (uint64_t{srcNum} << 1) | 1;
      const uint64_t different = wakeupTags ^ (srcTag * byteLanes);
      return ((different - byteLanes) & ~different & byteHighBits) != 0;
    }

    // ReadyBitTable.sv:104-137 -- asynchronous reads with wakeup and earlier-dispatch bypasses.
    LLMCPP_HELPER void readyBitTableRead(const In_0& in, const Q& q, Tmp& t) {
      const uint8_t wakeup[rsd_cfg::WAKEUP_WIDTH] = {
        in.port_wakeup_0, in.port_wakeup_1, in.port_wakeup_2,
        in.port_wakeup_3, in.port_wakeup_4, in.port_wakeup_5
      };
      const uint8_t wakeupDstTag[rsd_cfg::WAKEUP_WIDTH] = {
        in.port_wakeupDstTag_0, in.port_wakeupDstTag_1, in.port_wakeupDstTag_2,
        in.port_wakeupDstTag_3, in.port_wakeupDstTag_4, in.port_wakeupDstTag_5
      };
      for (int k = 0; k < rsd_cfg::WAKEUP_WIDTH; k++) {
        t.wakeupTags |= uint64_t{wakeup[k] ? wakeupDstTag[k] : uint8_t{}} <<
                        (k * WakeupLogic_io::port_wakeupDstTag_t::W);
      }

      const uint8_t dispatch[rsd_cfg::DISPATCH_WIDTH] = {in.port_write_0, in.port_write_1};
      const uint8_t dispatchedDstTag[rsd_cfg::DISPATCH_WIDTH] = {
        in.port_writeDstTag_0, in.port_writeDstTag_1
      };
      for (int k = 0; k < rsd_cfg::DISPATCH_WIDTH; k++) {
        t.dispatchedDstTags |= uint64_t{dispatch[k] ? dispatchedDstTag[k] : uint8_t{}} <<
                               (k * WakeupLogic_io::port_writeDstTag_t::W);
      }

      const uint64_t writeSrcTag[rsd_cfg::DISPATCH_WIDTH] = {
        in.port_writeSrcTag_0, in.port_writeSrcTag_1
      };

      for (int i = 0; i < rsd_cfg::DISPATCH_WIDTH; i++) {
        uint8_t srcNotReady = 0;
        for (int j = 0; j < rsd_cfg::ISSUE_QUEUE_SRC_REG_NUM; j++) {
          const uint8_t srcNum = dispatchedSrcRegNum(writeSrcTag[i], j);
          if (!dispatchedSrcRegValid(writeSrcTag[i], j)) continue;

          uint8_t ready = q.ready.bit(srcNum) | wakeupTagMatch(t.wakeupTags, srcNum);
          const uint8_t srcTag = (srcNum << 1) | 1;
          for (int k = 0; k < i; k++) {
            const uint8_t dispatchedDstTag = t.dispatchedDstTags >> (k * WakeupLogic_io::port_writeDstTag_t::W);
            if (dispatchedDstTag == srcTag) ready = false;
          }
          srcNotReady |= (!ready) << j;
        }
        t.dispatchedSrcRegNotReady[i] = srcNotReady;
      }
    }

    // WakeupLogic.sv:136-157 -- remove issued stores, then add same-cycle stores in dispatch order.
    LLMCPP_HELPER void updateStoreBitVector(const In_0& in, const Q& q, Tmp& t) {
      const uint8_t dispatchStore[rsd_cfg::DISPATCH_WIDTH] = {
        in.port_dispatchStore_0, in.port_dispatchStore_1
      };
      const uint8_t dispatchLoad[rsd_cfg::DISPATCH_WIDTH] = {
        in.port_dispatchLoad_0, in.port_dispatchLoad_1
      };
      const uint8_t memDependencyPred[rsd_cfg::DISPATCH_WIDTH] = {
        in.port_memDependencyPred_0, in.port_memDependencyPred_1
      };
      const uint8_t dispatchPtr[rsd_cfg::DISPATCH_WIDTH] = {
        in.port_writePtr_0, in.port_writePtr_1
      };

      MatrixRow storeBitVector = q.storeBitVectorReg & in.port_notIssued;
      for (int i = 0; i < rsd_cfg::DISPATCH_WIDTH; i++) {
        if (dispatchStore[i]) {
          t.dependStoreBitVector[i] = 0;
          storeBitVector |= 1u << dispatchPtr[i];
        }
        else if (dispatchLoad[i] && memDependencyPred[i]) {
          t.dependStoreBitVector[i] = storeBitVector;
        }
        else {
          t.dependStoreBitVector[i] = 0;
        }
      }
      t.storeBitVector = storeBitVector;
    }

    // ProducerMatrix.sv:45-92 -- wakeup clears columns; opReady precedes dispatch row replacement.
    LLMCPP_HELPER void producerMatrix(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
      const MatrixRow wakeupDstVector[rsd_cfg::WAKEUP_WIDTH] = {
        in.port_wakeupVector_0, in.port_wakeupVector_1, in.port_wakeupVector_2,
        in.port_wakeupVector_3, in.port_wakeupVector_4, in.port_wakeupVector_5
      };
      const uint8_t dispatch[rsd_cfg::DISPATCH_WIDTH] = {in.port_write_0, in.port_write_1};
      const uint8_t dispatchPtr[rsd_cfg::DISPATCH_WIDTH] = {
        in.port_writePtr_0, in.port_writePtr_1
      };
      const uint64_t writeSrcTag[rsd_cfg::DISPATCH_WIDTH] = {
        in.port_writeSrcTag_0, in.port_writeSrcTag_1
      };

      MatrixRow wakeupVector = 0;
      for (int w = 0; w < rsd_cfg::WAKEUP_WIDTH; w++) {
        wakeupVector |= wakeupDstVector[w];
      }

      uint64_t wakeupLanes = wakeupVector;
      for (int width = rsd_cfg::ISSUE_QUEUE_ENTRY_NUM; width < 64; width *= 2) {
        wakeupLanes |= wakeupLanes << width;
      }
      const uint64_t rowMask = ~uint64_t{} >> (64 - rsd_cfg::ISSUE_QUEUE_ENTRY_NUM);
      const uint64_t rowLanes = ~uint64_t{} / rowMask;
      const uint64_t rowLowBits = rowLanes * (rowMask >> 1);
      const uint64_t rowHighBits = rowLanes << (rsd_cfg::ISSUE_QUEUE_ENTRY_NUM - 1);
      out.port_opReady = 0;
      for (int w = 0; w < t.nextMatrix.NW; w++) {
        t.nextMatrix.w[w] = q.matrix.w[w] & ~wakeupLanes;
        const uint64_t row = t.nextMatrix.w[w];
        // Masked low-bit addition cannot carry between rows. A row's high bit in
        // nonzeroRows is set exactly when any of its producer bits is set.
        const uint64_t nonzeroRows = (((row & rowLowBits) + rowLowBits) | row) & rowHighBits;
        for (int lane = 0; lane < 64 / rsd_cfg::ISSUE_QUEUE_ENTRY_NUM; lane++) {
          const int rowBit = lane * rsd_cfg::ISSUE_QUEUE_ENTRY_NUM + rsd_cfg::ISSUE_QUEUE_ENTRY_NUM - 1;
          out.port_opReady |= ((~nonzeroRows >> rowBit) & 1) <<
                              (w * (64 / rsd_cfg::ISSUE_QUEUE_ENTRY_NUM) + lane);
        }
      }

      for (int i = 0; i < rsd_cfg::DISPATCH_WIDTH; i++) {
        MatrixRow dispatchVector = t.dependStoreBitVector[i];
        for (unsigned srcNotReady = t.dispatchedSrcRegNotReady[i]; srcNotReady; srcNotReady &= srcNotReady - 1) {
          const int j = __builtin_ctz(srcNotReady);
          dispatchVector |= 1u << dispatchedSrcRegPtr(writeSrcTag[i], j);
        }
        if (dispatch[i]) {
          const int word = dispatchPtr[i] / (64 / rsd_cfg::ISSUE_QUEUE_ENTRY_NUM);
          const int shift = (dispatchPtr[i] % (64 / rsd_cfg::ISSUE_QUEUE_ENTRY_NUM)) * rsd_cfg::ISSUE_QUEUE_ENTRY_NUM;
          uint64_t dispatchWide = dispatchVector;
          t.nextMatrix.w[word] = (t.nextMatrix.w[word] & ~(rowMask << shift)) | (dispatchWide << shift);
        }
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 0 outputs:
    //   (none)
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 1 outputs:
    //   port_opReady
    //   inputs that become readable at this phase (36):
    //     port_dispatchLoad_0 port_dispatchLoad_1 port_dispatchStore_0 port_dispatchStore_1 port_memDependencyPred_0
    //     port_memDependencyPred_1 port_notIssued port_rst port_rstStart port_stall port_wakeupDstTag_0
    //     port_wakeupDstTag_1 port_wakeupDstTag_2 port_wakeupDstTag_3 port_wakeupDstTag_4 port_wakeupDstTag_5
    //     port_wakeupVector_0 port_wakeupVector_1 port_wakeupVector_2 port_wakeupVector_3 port_wakeupVector_4
    //     port_wakeupVector_5 port_wakeup_0 port_wakeup_1 port_wakeup_2 port_wakeup_3 port_wakeup_4 port_wakeup_5
    //     port_writeDstTag_0 port_writeDstTag_1 port_writePtr_0 port_writePtr_1 port_writeSrcTag_0
    //     port_writeSrcTag_1 port_write_0 port_write_1
    readyBitTableRead(in, q, t);
    updateStoreBitVector(in, q, t);
    producerMatrix(in, q, t, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // ProducerMatrix.sv:39-41 and WakeupLogic.sv:106-114.
    if (q.matrix != t.nextMatrix) d.matrix = t.nextMatrix;
    const MatrixRow nextStoreBitVector = in.port_rst ? 0 : t.storeBitVector;
    if (q.storeBitVectorReg != nextStoreBitVector) d.storeBitVectorReg = nextStoreBitVector;

    // ReadyBitTable.sv:58-65 -- the reset index runs independently of rst.
    if (in.port_rstStart) {
      d.resetIndex = 0;
    }
    else {
      d.resetIndex = (q.resetIndex + 1) & (rsd_cfg::PREG_NUM - 1);
    }

    // ReadyBitTable.sv:69-101 -- reset uses write port zero and suppresses all normal writes.
    if (in.port_rst) {
      llmcpp::BV<rsd_cfg::PREG_NUM> nextReady = q.ready;
      nextReady.set(q.resetIndex, 1, true);
      if (q.ready != nextReady) d.ready = nextReady;
    }
    else {
      llmcpp::BV<rsd_cfg::PREG_NUM> nextReady = q.ready;
      if (t.wakeupTags != 0 || t.dispatchedDstTags != 0) {
        for (int i = 0; i < rsd_cfg::WAKEUP_WIDTH; i++) {
          const uint8_t wakeupDstTag = t.wakeupTags >> (i * WakeupLogic_io::port_wakeupDstTag_t::W);
          if (WakeupLogic_io::port_wakeupDstTag_t::regTag_valid(wakeupDstTag)) {
            nextReady.set(WakeupLogic_io::port_wakeupDstTag_t::regTag_num(wakeupDstTag), 1, true);
          }
        }

        for (int i = 0; i < rsd_cfg::DISPATCH_WIDTH; i++) {
          const uint8_t dispatchedDstTag = t.dispatchedDstTags >> (i * WakeupLogic_io::port_writeDstTag_t::W);
          if (WakeupLogic_io::port_writeDstTag_t::regTag_valid(dispatchedDstTag)) {
            nextReady.set(WakeupLogic_io::port_writeDstTag_t::regTag_num(dispatchedDstTag), 1, false);
          }
        }
      }
      if (q.ready != nextReady) d.ready = nextReady;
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
static_assert(std::is_same_v<WakeupLogic::In, WakeupLogic_In> && std::is_same_v<WakeupLogic::Out, WakeupLogic_Out> && WakeupLogic::kFrameV3, "WakeupLogic: the generated frame was changed");
