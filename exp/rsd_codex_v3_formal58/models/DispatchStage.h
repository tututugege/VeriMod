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
      llmcpp::DArr<llmcpp::BV<DispatchStage_io::prev_nextStage_t::W>, rsd_cfg::DISPATCH_WIDTH> pipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool stall{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // DispatchStage.sv: ph_state formats the registered lanes for the scheduler.
    // ph_0 gates scheduler writes and forwards the memory dependency predictions.
    // ph_next resets, holds, or loads the rename-to-dispatch registers.
    using Pipe = DispatchStage_io::prev_nextStage_t;
    using PipeBits = llmcpp::BV<DispatchStage_io::prev_nextStage_t::W>;
    using Ctrl = DispatchStage_io::ctrl_dsStage_t;

    // Fixed encodings from Decoder/MicroOp.sv.
    static constexpr unsigned INT_MOP_TYPE_BR = 2;
    static constexpr unsigned INT_MOP_TYPE_RIJ = 3;
    static constexpr unsigned COMPLEX_MOP_TYPE_MUL = 0;
    static constexpr unsigned OOT_REG = 0;

    // Pipeline/DispatchStage.sv:78 Common issue queue payload.
    template<class Entry>
    LLMCPP_HELPER void issuePayload(auto& entry, const PipeBits& pipeReg,
                                     uint32_t opSrc, uint8_t opDst,
                                     uint8_t loadRecovery, uint8_t storeRecovery) {
      Entry::set_opSrc(entry, opSrc);
      Entry::set_opDst(entry, opDst);
      Entry::set_activeListPtr(entry, Pipe::activeListPtr(pipeReg));
      Entry::set_pc(entry, Pipe::pc(pipeReg));
      Entry::set_loadQueueRecoveryPtr(entry, loadRecovery);
      Entry::set_storeQueueRecoveryPtr(entry, storeRecovery);
    }

    // Pipeline/DispatchStage.sv:90 Integer operation and branch payload.
    LLMCPP_HELPER void intOp(auto& entry, const PipeBits& pipeReg) {
      using Entry = DispatchStage_io::scheduler_intWriteData_t;
      const auto opType = Pipe::opInfo_mopSubType_intType(pipeReg);
      const auto operandTypeA = Pipe::opInfo_opTypeA(pipeReg);
      const auto operandTypeB = Pipe::opInfo_opTypeB(pipeReg);
      Entry::set_opType(entry, opType);
      Entry::set_cond(entry, Pipe::opInfo_cond(pipeReg));
      Entry::set_elp(entry, Pipe::elp(pipeReg));
      Entry::set_nextELP(entry, Pipe::nextELP(pipeReg));

      if (opType == INT_MOP_TYPE_BR || opType == INT_MOP_TYPE_RIJ) {
        Entry::set_intOpInfo_brSubInfo_operandTypeA(entry, operandTypeA);
        Entry::set_intOpInfo_brSubInfo_operandTypeB(entry, operandTypeB);
        Entry::set_intOpInfo_brSubInfo_bPred(entry, Pipe::brPred(pipeReg));
        Entry::set_intOpInfo_brSubInfo_brDisp(entry, Pipe::opInfo_operand_brOp_brDisp(pipeReg));
      } else {
        Entry::set_intOpInfo_intSubInfo_operandTypeA(entry, operandTypeA);
        Entry::set_intOpInfo_intSubInfo_operandTypeB(entry, operandTypeB);
        Entry::set_intOpInfo_intSubInfo_shiftIn(entry, Pipe::opInfo_operand_intOp_shiftIn(pipeReg));
        Entry::set_intOpInfo_intSubInfo_shiftType(entry, Pipe::opInfo_operand_intOp_shiftType(pipeReg));
        Entry::set_intOpInfo_intSubInfo_aluCode(entry, Pipe::opInfo_operand_intOp_aluCode(pipeReg));
      }
    }

    // Pipeline/DispatchStage.sv:134 Multiply and divide payload.
    LLMCPP_HELPER void complexOp(auto& entry, const PipeBits& pipeReg) {
      using Entry = DispatchStage_io::scheduler_complexWriteData_t;
      const auto opType = Pipe::opInfo_mopSubType_complexType(pipeReg);
      Entry::set_opType(entry, opType);
      if (opType == COMPLEX_MOP_TYPE_MUL) {
        Entry::set_complexOpInfo_mulSubInfo_mulGetUpper(
            entry, Pipe::opInfo_operand_complexOp_mulGetUpper(pipeReg));
        Entry::set_complexOpInfo_mulSubInfo_mulCode(entry, Pipe::opInfo_operand_complexOp_mulCode(pipeReg));
      } else {
        Entry::set_complexOpInfo_divSubInfo_divCode(entry, Pipe::opInfo_operand_complexOp_divCode(pipeReg));
      }
    }

    // Pipeline/DispatchStage.sv:165 Memory, CSR, and system operation payload.
    LLMCPP_HELPER void memOp(auto& entry, const PipeBits& pipeReg) {
      using Entry = DispatchStage_io::scheduler_memWriteData_t;
      Entry::set_memOpInfo_opType(entry, Pipe::opInfo_mopSubType_memType(pipeReg));
      Entry::set_memOpInfo_cond(entry, Pipe::opInfo_cond(pipeReg));
      Entry::set_memOpInfo_operandTypeA(entry, Pipe::opInfo_opTypeA(pipeReg));
      Entry::set_memOpInfo_operandTypeB(entry, Pipe::opInfo_opTypeB(pipeReg));
      Entry::set_memOpInfo_addrIn(entry, Pipe::opInfo_operand_memOp_addrIn(pipeReg));
      Entry::set_memOpInfo_isAddAddr(entry, Pipe::opInfo_operand_memOp_isAddAddr(pipeReg));
      Entry::set_memOpInfo_isRegAddr(entry, Pipe::opInfo_operand_memOp_isRegAddr(pipeReg));
      Entry::set_memOpInfo_memAccessMode(entry, Pipe::opInfo_operand_memOp_memAccessMode(pipeReg));
      Entry::set_memOpInfo_isZalrsc(entry, Pipe::opInfo_operand_memOp_isZalrsc(pipeReg));
      Entry::set_memOpInfo_amoCode(entry, Pipe::opInfo_operand_memOp_amoCode(pipeReg));
      Entry::set_memOpInfo_csrCtrl(entry, Pipe::opInfo_operand_memOp_csrCtrl(pipeReg));
      Entry::set_memOpInfo_envCode(entry, Pipe::opInfo_operand_systemOp_envCode(pipeReg));
      Entry::set_memOpInfo_isFenceI(entry, Pipe::opInfo_operand_miscMemOp_fenceI(pipeReg));
      Entry::set_loadQueuePtr(entry, Pipe::loadQueuePtr(pipeReg));
      Entry::set_storeQueuePtr(entry, Pipe::storeQueuePtr(pipeReg));
      Entry::set_serialized(entry, Pipe::opInfo_serialized(pipeReg));
      Entry::set_elp(entry, Pipe::elp(pipeReg));
    }

    // Pipeline/DispatchStage.sv:222 Floating-point operation payload.
    LLMCPP_HELPER void fpOp(auto& entry, const PipeBits& pipeReg) {
      using Entry = DispatchStage_io::scheduler_fpWriteData_t;
      Entry::set_fpOpInfo_opType(entry, Pipe::opInfo_mopSubType_fpType(pipeReg));
      Entry::set_fpOpInfo_fpuCode(entry, Pipe::opInfo_operand_fpOp_fpuCode(pipeReg));
      Entry::set_fpOpInfo_rm(entry, Pipe::opInfo_operand_fpOp_rm(pipeReg));
      Entry::set_fpOpInfo_operandTypeA(entry, Pipe::opInfo_opTypeA(pipeReg));
      Entry::set_fpOpInfo_operandTypeB(entry, Pipe::opInfo_opTypeB(pipeReg));
      Entry::set_fpOpInfo_operandTypeC(entry, Pipe::opInfo_opTypeC(pipeReg));
    }

    // Pipeline/DispatchStage.sv:247 Scheduler dependency metadata.
    LLMCPP_HELPER void schedule(auto& entry, const PipeBits& pipeReg, uint32_t opSrc, uint8_t opDst) {
      using Entry = DispatchStage_io::scheduler_writeSchedulerData_t;
      entry = {};
      Entry::set_opType(entry, Pipe::opInfo_mopType(pipeReg));
      Entry::set_opSubType(entry, Pipe::opInfo_mopSubType(pipeReg));
      Entry::set_srcRegValidA(entry, Pipe::opInfo_opTypeA(pipeReg) == OOT_REG);
      Entry::set_srcRegValidB(entry, Pipe::opInfo_opTypeB(pipeReg) == OOT_REG);
      Entry::set_srcRegValidC(entry, Pipe::opInfo_opTypeC(pipeReg) == OOT_REG);
      Entry::set_opSrc(entry, opSrc);
      Entry::set_opDst(entry, opDst);
      Entry::set_srcPtrRegA(entry, Pipe::srcIssueQueuePtrRegA(pipeReg));
      Entry::set_srcPtrRegB(entry, Pipe::srcIssueQueuePtrRegB(pipeReg));
      Entry::set_srcPtrRegC(entry, Pipe::srcIssueQueuePtrRegC(pipeReg));
    }

    // Pipeline/DispatchStage.sv:267 Scheduler outputs for one dispatch lane.
    LLMCPP_HELPER void dispatchLane(const PipeBits& pipeReg, auto& allocated,
                                     auto& writePtr, auto& writeALPtr, auto& intEntry,
                                     auto& complexEntry, auto& memEntry, auto& fpEntry,
                                     auto& schedulerEntry) {
      uint32_t opSrc{};
      rsd::pk::OpSrc::set_phySrcRegNumA(opSrc, Pipe::phySrcRegNumA(pipeReg));
      rsd::pk::OpSrc::set_phySrcRegNumB(opSrc, Pipe::phySrcRegNumB(pipeReg));
      rsd::pk::OpSrc::set_phySrcRegNumC(opSrc, Pipe::phySrcRegNumC(pipeReg));
      uint8_t opDst{};
      rsd::pk::OpDst::set_writeReg(opDst, Pipe::opInfo_writeReg(pipeReg));
      rsd::pk::OpDst::set_phyDstRegNum(opDst, Pipe::phyDstRegNum(pipeReg));

      const auto loadRecovery = Pipe::loadQueueRecoveryPtr(pipeReg);
      const auto storeRecovery = Pipe::storeQueueRecoveryPtr(pipeReg);
      allocated = Pipe::valid(pipeReg);
      writePtr = Pipe::issueQueuePtr(pipeReg);
      writeALPtr = Pipe::activeListPtr(pipeReg);

      // Zero the union padding and the memory entry's initial cache bookkeeping.
      intEntry = {};
      complexEntry = {};
      memEntry = {};
      fpEntry = {};
      issuePayload<DispatchStage_io::scheduler_intWriteData_t>(
          intEntry, pipeReg, opSrc, opDst, loadRecovery, storeRecovery);
      issuePayload<DispatchStage_io::scheduler_complexWriteData_t>(
          complexEntry, pipeReg, opSrc, opDst, loadRecovery, storeRecovery);
      issuePayload<DispatchStage_io::scheduler_memWriteData_t>(
          memEntry, pipeReg, opSrc, opDst, loadRecovery, storeRecovery);
      // The FP recovery fields use the allocated queue pointers.
      issuePayload<DispatchStage_io::scheduler_fpWriteData_t>(
          fpEntry, pipeReg, opSrc, opDst, Pipe::loadQueuePtr(pipeReg), Pipe::storeQueuePtr(pipeReg));
      intOp(intEntry, pipeReg);
      complexOp(complexEntry, pipeReg);
      memOp(memEntry, pipeReg);
      fpOp(fpEntry, pipeReg);
      schedule(schedulerEntry, pipeReg, opSrc, opDst);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 16 outputs:
    //   scheduler_allocated_0 scheduler_allocated_1 scheduler_complexWriteData_0 scheduler_complexWriteData_1
    //   scheduler_fpWriteData_0 scheduler_fpWriteData_1 scheduler_intWriteData_0 scheduler_intWriteData_1
    //   scheduler_memWriteData_0 scheduler_memWriteData_1 scheduler_writeAL_Ptr_0 scheduler_writeAL_Ptr_1
    //   scheduler_writePtr_0 scheduler_writePtr_1 scheduler_writeSchedulerData_0 scheduler_writeSchedulerData_1
    dispatchLane(q.pipeReg[0], out.scheduler_allocated_0, out.scheduler_writePtr_0,
                 out.scheduler_writeAL_Ptr_0, out.scheduler_intWriteData_0,
                 out.scheduler_complexWriteData_0, out.scheduler_memWriteData_0,
                 out.scheduler_fpWriteData_0, out.scheduler_writeSchedulerData_0);
    dispatchLane(q.pipeReg[1], out.scheduler_allocated_1, out.scheduler_writePtr_1,
                 out.scheduler_writeAL_Ptr_1, out.scheduler_intWriteData_1,
                 out.scheduler_complexWriteData_1, out.scheduler_memWriteData_1,
                 out.scheduler_fpWriteData_1, out.scheduler_writeSchedulerData_1);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 4 outputs:
    //   scheduler_memDependencyPred_0 scheduler_memDependencyPred_1 scheduler_write_0 scheduler_write_1
    //   inputs that become readable at this phase (4):
    //     ctrl_dsStage ctrl_rst prev_memDependencyPred_0 prev_memDependencyPred_1
    t.stall = Ctrl::stall(in.ctrl_dsStage);
    const bool update = !t.stall && !Ctrl::clear(in.ctrl_dsStage);
    out.scheduler_write_0 = update && Pipe::valid(q.pipeReg[0]);
    out.scheduler_write_1 = update && Pipe::valid(q.pipeReg[1]);
    out.scheduler_memDependencyPred_0 = in.prev_memDependencyPred_0;
    out.scheduler_memDependencyPred_1 = in.prev_memDependencyPred_1;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.ctrl_rst) {
      for (unsigned i = 0; i < rsd_cfg::DISPATCH_WIDTH; ++i) {
        d.pipeReg.set(i, PipeBits{});
      }
    } else if (!t.stall) {
      d.pipeReg.at(0) = in.prev_nextStage_0;
      d.pipeReg.at(1) = in.prev_nextStage_1;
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
