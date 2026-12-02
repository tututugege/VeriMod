// DispatchStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module DispatchStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/DispatchStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/DispatchStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/DispatchStage_io.h"
struct DispatchStage {
  using In = DispatchStage_In; using Out = DispatchStage_Out; using Care = DispatchStage_Care; using Out_S = DispatchStage_Out_S;
  using In_0 = DispatchStage_In_0; using Out_0 = DispatchStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      // Pipeline/DispatchStage.sv:33 Pipeline registers; valid is tracked per lane.
      llmcpp::DArr<llmcpp::BV<DispatchStage_io::prev_nextStage_t::W>, rsd_cfg::DISPATCH_WIDTH> pipeReg;
      rsd_cfg::uint_for_t<rsd_cfg::DISPATCH_WIDTH> valid{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // DispatchStage: ph_state formats the registered lanes for the scheduler;
    // ph_0 gates writes and forwards the rename-stage dependency predictions.
    using Prev = DispatchStage_io::prev_nextStage_t;
    using Ctrl = DispatchStage_io::ctrl_dsStage_t;
    using PipeReg = llmcpp::BV<Prev::W>;
    using OpSrc = rsd::pk::OpSrc;
    using OpDst = rsd::pk::OpDst;

    // Fixed enum encodings from Decoder/MicroOp.sv.
    static constexpr uint8_t INT_MOP_TYPE_BR = 2;
    static constexpr uint8_t INT_MOP_TYPE_RIJ = 3;
    static constexpr uint8_t COMPLEX_MOP_TYPE_MUL = 0;
    static constexpr uint8_t OOT_REG = 0;

    // Pipeline/DispatchStage.sv:91 Register operands shared by every queue.
    LLMCPP_HELPER auto opSrc(const PipeReg& pipeReg) {
      rsd_cfg::uint_for_t<OpSrc::W> src{};
      OpSrc::set_phySrcRegNumA(src, Prev::phySrcRegNumA(pipeReg));
      OpSrc::set_phySrcRegNumB(src, Prev::phySrcRegNumB(pipeReg));
      OpSrc::set_phySrcRegNumC(src, Prev::phySrcRegNumC(pipeReg));
      return src;
    }

    LLMCPP_HELPER auto opDst(const PipeReg& pipeReg) {
      rsd_cfg::uint_for_t<OpDst::W> dst{};
      OpDst::set_writeReg(dst, Prev::opInfo_writeReg(pipeReg));
      OpDst::set_phyDstRegNum(dst, Prev::phyDstRegNum(pipeReg));
      return dst;
    }

    // Pipeline/DispatchStage.sv:103 Integer entry and its branch/ALU union.
    template <class Entry>
    LLMCPP_HELPER void intEntry(const PipeReg& pipeReg, Entry& entry) {
      using Int = DispatchStage_io::scheduler_intWriteData_t;
      const auto opType = Prev::opInfo_mopSubType_intType(pipeReg);
      const auto operandTypeA = Prev::opInfo_opTypeA(pipeReg);
      const auto operandTypeB = Prev::opInfo_opTypeB(pipeReg);
      Int::set_opType(entry, opType);
      Int::set_cond(entry, Prev::opInfo_cond(pipeReg));
      Int::set_elp(entry, Prev::elp(pipeReg));
      Int::set_nextELP(entry, Prev::nextELP(pipeReg));
      if (opType == INT_MOP_TYPE_BR || opType == INT_MOP_TYPE_RIJ) {
        Int::set_intOpInfo_brSubInfo_operandTypeA(entry, operandTypeA);
        Int::set_intOpInfo_brSubInfo_operandTypeB(entry, operandTypeB);
        Int::set_intOpInfo_brSubInfo_brDisp(entry, Prev::opInfo_operand_brOp_brDisp(pipeReg));
        Int::set_intOpInfo_brSubInfo_bPred(entry, Prev::brPred(pipeReg));
      } else {
        Int::set_intOpInfo_intSubInfo_operandTypeA(entry, operandTypeA);
        Int::set_intOpInfo_intSubInfo_operandTypeB(entry, operandTypeB);
        Int::set_intOpInfo_intSubInfo_shiftIn(entry, Prev::opInfo_operand_intOp_shiftIn(pipeReg));
        Int::set_intOpInfo_intSubInfo_shiftType(entry, Prev::opInfo_operand_intOp_shiftType(pipeReg));
        Int::set_intOpInfo_intSubInfo_aluCode(entry, Prev::opInfo_operand_intOp_aluCode(pipeReg));
      }
    }

    // Pipeline/DispatchStage.sv:145 Complex integer entry with multiply/divide formats.
    template <class Entry>
    LLMCPP_HELPER void complexEntry(const PipeReg& pipeReg, Entry& entry) {
      using Complex = DispatchStage_io::scheduler_complexWriteData_t;
      const auto opType = Prev::opInfo_mopSubType_complexType(pipeReg);
      Complex::set_opType(entry, opType);
      if (opType == COMPLEX_MOP_TYPE_MUL) {
        Complex::set_complexOpInfo_mulSubInfo_mulGetUpper(entry, Prev::opInfo_operand_complexOp_mulGetUpper(pipeReg));
        Complex::set_complexOpInfo_mulSubInfo_mulCode(entry, Prev::opInfo_operand_complexOp_mulCode(pipeReg));
      } else {
        Complex::set_complexOpInfo_divSubInfo_divCode(entry, Prev::opInfo_operand_complexOp_divCode(pipeReg));
      }
    }

    // Pipeline/DispatchStage.sv:176 Memory entry; MSHR and AMO tracking start clear.
    template <class Entry>
    LLMCPP_HELPER void memEntry(const PipeReg& pipeReg, Entry& entry) {
      using Mem = DispatchStage_io::scheduler_memWriteData_t;
      Mem::set_memOpInfo_opType(entry, Prev::opInfo_mopSubType_memType(pipeReg));
      Mem::set_memOpInfo_cond(entry, Prev::opInfo_cond(pipeReg));
      Mem::set_memOpInfo_operandTypeA(entry, Prev::opInfo_opTypeA(pipeReg));
      Mem::set_memOpInfo_operandTypeB(entry, Prev::opInfo_opTypeB(pipeReg));
      Mem::set_memOpInfo_addrIn(entry, Prev::opInfo_operand_memOp_addrIn(pipeReg));
      Mem::set_memOpInfo_isAddAddr(entry, Prev::opInfo_operand_memOp_isAddAddr(pipeReg));
      Mem::set_memOpInfo_isRegAddr(entry, Prev::opInfo_operand_memOp_isRegAddr(pipeReg));
      Mem::set_memOpInfo_memAccessMode(entry, Prev::opInfo_operand_memOp_memAccessMode(pipeReg));
      Mem::set_memOpInfo_isZalrsc(entry, Prev::opInfo_operand_memOp_isZalrsc(pipeReg));
      Mem::set_memOpInfo_amoCode(entry, Prev::opInfo_operand_memOp_amoCode(pipeReg));
      Mem::set_memOpInfo_csrCtrl(entry, Prev::opInfo_operand_memOp_csrCtrl(pipeReg));
      Mem::set_memOpInfo_envCode(entry, Prev::opInfo_operand_systemOp_envCode(pipeReg));
      Mem::set_memOpInfo_isFenceI(entry, Prev::opInfo_operand_miscMemOp_fenceI(pipeReg));
      Mem::set_loadQueuePtr(entry, Prev::loadQueuePtr(pipeReg));
      Mem::set_storeQueuePtr(entry, Prev::storeQueuePtr(pipeReg));
      Mem::set_serialized(entry, Prev::opInfo_serialized(pipeReg));
      Mem::set_elp(entry, Prev::elp(pipeReg));
    }

    // Pipeline/DispatchStage.sv:230 FP entry, using the current LSQ pointers.
    template <class Entry>
    LLMCPP_HELPER void fpEntry(const PipeReg& pipeReg, Entry& entry) {
      using FP = DispatchStage_io::scheduler_fpWriteData_t;
      FP::set_fpOpInfo_opType(entry, Prev::opInfo_mopSubType_fpType(pipeReg));
      FP::set_fpOpInfo_fpuCode(entry, Prev::opInfo_operand_fpOp_fpuCode(pipeReg));
      FP::set_fpOpInfo_rm(entry, Prev::opInfo_operand_fpOp_rm(pipeReg));
      FP::set_fpOpInfo_operandTypeA(entry, Prev::opInfo_opTypeA(pipeReg));
      FP::set_fpOpInfo_operandTypeB(entry, Prev::opInfo_opTypeB(pipeReg));
      FP::set_fpOpInfo_operandTypeC(entry, Prev::opInfo_opTypeC(pipeReg));
      FP::set_loadQueueRecoveryPtr(entry, Prev::loadQueuePtr(pipeReg));
      FP::set_storeQueueRecoveryPtr(entry, Prev::storeQueuePtr(pipeReg));
    }

    // Pipeline/DispatchStage.sv:255 Scheduler operand readiness and producer pointers.
    template <class Entry>
    LLMCPP_HELPER void schedulerEntry(const PipeReg& pipeReg, Entry& entry) {
      using Sched = DispatchStage_io::scheduler_writeSchedulerData_t;
      Sched::set_opType(entry, Prev::opInfo_mopType(pipeReg));
      Sched::set_opSubType(entry, Prev::opInfo_mopSubType(pipeReg));
      Sched::set_srcRegValidA(entry, Prev::opInfo_opTypeA(pipeReg) == OOT_REG);
      Sched::set_srcRegValidB(entry, Prev::opInfo_opTypeB(pipeReg) == OOT_REG);
      Sched::set_srcRegValidC(entry, Prev::opInfo_opTypeC(pipeReg) == OOT_REG);
      Sched::set_srcPtrRegA(entry, Prev::srcIssueQueuePtrRegA(pipeReg));
      Sched::set_srcPtrRegB(entry, Prev::srcIssueQueuePtrRegB(pipeReg));
      Sched::set_srcPtrRegC(entry, Prev::srcIssueQueuePtrRegC(pipeReg));
    }

    // Pipeline/DispatchStage.sv:107 Common issue-queue metadata.
    template <class Layout, bool UseRecoveryPtrs, class Entry, class Src, class Dst>
    LLMCPP_HELPER void issueMetadata(const PipeReg& pipeReg, Entry& entry, Src src, Dst dst) {
      Layout::set_opSrc(entry, src);
      Layout::set_opDst(entry, dst);
      Layout::set_activeListPtr(entry, Prev::activeListPtr(pipeReg));
      Layout::set_pc(entry, Prev::pc(pipeReg));
      if constexpr (UseRecoveryPtrs) {
        Layout::set_loadQueueRecoveryPtr(entry, Prev::loadQueueRecoveryPtr(pipeReg));
        Layout::set_storeQueueRecoveryPtr(entry, Prev::storeQueueRecoveryPtr(pipeReg));
      }
    }

    // Pipeline/DispatchStage.sv:275 Format every lane, including invalid lanes.
    template <class Allocated, class Ptr, class Active, class Int, class Complex, class Mem, class FP, class Sched>
    LLMCPP_HELPER void schedulerLane(const PipeReg& pipeReg, bool valid, Allocated& allocated,
                                   Ptr& writePtr, Active& writeAL_Ptr, Int& intData,
                                   Complex& complexData, Mem& memData, FP& fpData, Sched& schedData) {
      const auto src = opSrc(pipeReg);
      const auto dst = opDst(pipeReg);

      intData = {};  // Clear the ALU format's padding before writing either union member.
      complexData = {};  // Clear division padding.
      memData = {};
      fpData = {};
      schedData = {};
      intEntry(pipeReg, intData);
      complexEntry(pipeReg, complexData);
      memEntry(pipeReg, memData);
      fpEntry(pipeReg, fpData);
      schedulerEntry(pipeReg, schedData);
      issueMetadata<DispatchStage_io::scheduler_intWriteData_t, true>(pipeReg, intData, src, dst);
      issueMetadata<DispatchStage_io::scheduler_complexWriteData_t, true>(pipeReg, complexData, src, dst);
      issueMetadata<DispatchStage_io::scheduler_memWriteData_t, true>(pipeReg, memData, src, dst);
      issueMetadata<DispatchStage_io::scheduler_fpWriteData_t, false>(pipeReg, fpData, src, dst);
      DispatchStage_io::scheduler_writeSchedulerData_t::set_opSrc(schedData, src);
      DispatchStage_io::scheduler_writeSchedulerData_t::set_opDst(schedData, dst);
      allocated = valid;
      writePtr = Prev::issueQueuePtr(pipeReg);
      writeAL_Ptr = Prev::activeListPtr(pipeReg);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 16 outputs:
    //   scheduler_allocated_0 scheduler_allocated_1 scheduler_complexWriteData_0 scheduler_complexWriteData_1
    //   scheduler_fpWriteData_0 scheduler_fpWriteData_1 scheduler_intWriteData_0 scheduler_intWriteData_1
    //   scheduler_memWriteData_0 scheduler_memWriteData_1 scheduler_writeAL_Ptr_0 scheduler_writeAL_Ptr_1
    //   scheduler_writePtr_0 scheduler_writePtr_1 scheduler_writeSchedulerData_0 scheduler_writeSchedulerData_1
    schedulerLane(q.pipeReg[0], q.valid & 1u, out.scheduler_allocated_0,
                  out.scheduler_writePtr_0, out.scheduler_writeAL_Ptr_0,
                  out.scheduler_intWriteData_0, out.scheduler_complexWriteData_0,
                  out.scheduler_memWriteData_0, out.scheduler_fpWriteData_0,
                  out.scheduler_writeSchedulerData_0);
    schedulerLane(q.pipeReg[1], (q.valid >> 1) & 1u, out.scheduler_allocated_1,
                  out.scheduler_writePtr_1, out.scheduler_writeAL_Ptr_1,
                  out.scheduler_intWriteData_1, out.scheduler_complexWriteData_1,
                  out.scheduler_memWriteData_1, out.scheduler_fpWriteData_1,
                  out.scheduler_writeSchedulerData_1);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   scheduler_memDependencyPred_0 scheduler_memDependencyPred_1 scheduler_write_0 scheduler_write_1
    //   inputs that become readable at this phase (4):
    //     ctrl_dsStage ctrl_rst prev_memDependencyPred_0 prev_memDependencyPred_1
    // Pipeline/DispatchStage.sv:65 Clear suppresses writes, but does not hold pipeReg.
    t.stall = Ctrl::stall(in.ctrl_dsStage);
    const auto update = !t.stall && !Ctrl::clear(in.ctrl_dsStage) ? q.valid : 0u;
    out.scheduler_write_0 = update & 1u;
    out.scheduler_write_1 = (update >> 1) & 1u;
    out.scheduler_memDependencyPred_0 = in.prev_memDependencyPred_0;
    out.scheduler_memDependencyPred_1 = in.prev_memDependencyPred_1;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.ctrl_rst) {
      for (int lane = 0; lane < rsd_cfg::DISPATCH_WIDTH; ++lane) {
        d.pipeReg.at(lane) = {};
      }
      d.valid = 0;
    } else if (!t.stall) {
      d.pipeReg.at(0) = in.prev_nextStage_0;
      d.pipeReg.at(1) = in.prev_nextStage_1;
      d.valid = Prev::valid(in.prev_nextStage_0) | (Prev::valid(in.prev_nextStage_1) << 1);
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
static_assert(std::is_same_v<DispatchStage::In, DispatchStage_In> && std::is_same_v<DispatchStage::Out, DispatchStage_Out> && DispatchStage::kFrameV3, "DispatchStage: the generated frame was changed");
