// IntegerRegisterWriteStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module IntegerRegisterWriteStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/IntegerRegisterWriteStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/IntegerRegisterWriteStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/IntegerRegisterWriteStage_io.h"
struct IntegerRegisterWriteStage {
  using In = IntegerRegisterWriteStage_In; using Out = IntegerRegisterWriteStage_Out; using Care = IntegerRegisterWriteStage_Care; using Out_S = IntegerRegisterWriteStage_Out_S;
  using In_0 = IntegerRegisterWriteStage_In_0; using Out_0 = IntegerRegisterWriteStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      llmcpp::DArr<llmcpp::BV<IntegerRegisterWriteStage_io::prev_nextStage_t::W>,
                   rsd_cfg::INT_ISSUE_WIDTH> pipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // IntegerRegisterWriteStage.sv. ph_state exposes registered payloads,
    // ph_0 qualifies writes and replay and computes completion status,
    // and ph_next advances the pipeline registers.
    using Pipe = IntegerRegisterWriteStage_io::prev_nextStage_t;
    using Control = IntegerRegisterWriteStage_io::ctrl_backEnd_t;
    using Branch = IntegerRegisterWriteStage_io::ifStage_brResult_t;
    using WriteData = IntegerRegisterWriteStage_io::activeList_intWriteData_t;

    enum : uint8_t {
      INT_MOP_TYPE_BR = 2, INT_MOP_TYPE_RIJ = 3,
      EXEC_STATE_NOT_FINISHED = 0, EXEC_STATE_SUCCESS = 1,
      EXEC_STATE_REFETCH_NEXT = 3, EXEC_STATE_FAULT_INSN_MISALIGNED = 14,
      EXEC_STATE_FAULT_LPAD = 17
    };

    // ActiveListIndexTypes.sv:20 Recovery uses a half-open range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned ptr) {
      const unsigned head = in.recovery_flushRangeHeadPtr;
      const unsigned tail = in.recovery_flushRangeTailPtr;
      return in.recovery_toRecoveryPhase &&
             (in.recovery_flushAllInsns ||
              (tail >= head ? ptr >= head && ptr < tail : ptr >= head || ptr < tail));
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 6 outputs:
    //   registerFile_intDstRegData_0 registerFile_intDstRegData_1 registerFile_intDstRegNum_0
    //   registerFile_intDstRegNum_1 scheduler_intRecordData_0 scheduler_intRecordData_1
    const auto writeLane = [&](const auto& pipeReg, auto& data, auto& num, auto& replay) {
      data = Pipe::dataOut(pipeReg);
      num = Pipe::intQueueData_opDst_phyDstRegNum(pipeReg);
      replay = Pipe::intQueueData(pipeReg);
    };
    writeLane(q.pipeReg[0], out.registerFile_intDstRegData_0,
              out.registerFile_intDstRegNum_0, out.scheduler_intRecordData_0);
    writeLane(q.pipeReg[1], out.registerFile_intDstRegData_1,
              out.registerFile_intDstRegNum_1, out.scheduler_intRecordData_1);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 10 outputs:
    //   activeList_intWriteData_0 activeList_intWriteData_1 activeList_intWrite_0 activeList_intWrite_1
    //   ifStage_brResult_0 ifStage_brResult_1 registerFile_intDstRegWE_0 registerFile_intDstRegWE_1
    //   scheduler_intRecordEntry_0 scheduler_intRecordEntry_1
    //   inputs that become readable at this phase (8):
    //     ctrl_backEnd ctrl_rst prev_nextStage_0 prev_nextStage_1 recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
    const bool enabled = !Control::stall(in.ctrl_backEnd) && !Control::clear(in.ctrl_backEnd);
    const auto writeLane = [&](const auto& pipeReg, auto& alWriteData, auto& intWrite,
                               auto& brResult, auto& intDstRegWE, auto& intRecordEntry) {
      const auto ptr = Pipe::intQueueData_activeListPtr(pipeReg);
      const bool update = enabled && Pipe::valid(pipeReg) && !SelectiveFlushDetector(in, ptr);
      const bool regValid = Pipe::dataOut_valid(pipeReg);
      const bool completed = update && regValid;
      intWrite = update;
      intDstRegWE = update && Pipe::intQueueData_opDst_writeReg(pipeReg);
      intRecordEntry = update && !regValid;

      brResult = Pipe::brResult(pipeReg);
      const bool brValid = completed && Branch::valid(brResult);
      Branch::set_valid(brResult, brValid);
      const auto nextAddr = Branch::nextAddr(brResult);
      constexpr auto alignMask = (uint64_t{1} << rsd_cfg::INSN_ADDR_BIT_WIDTH) - 1;
      const bool lplCheckFail = completed && Pipe::lplCheckFail(pipeReg);
      const bool misaligned = !lplCheckFail && brValid && (nextAddr & alignMask);

      uint8_t state = EXEC_STATE_NOT_FINISHED;
      if (completed) {
        if (lplCheckFail) {
          state = EXEC_STATE_FAULT_LPAD;
        } else if (misaligned) {
          state = EXEC_STATE_FAULT_INSN_MISALIGNED;
        } else {
          state = Pipe::brMissPred(pipeReg) ? EXEC_STATE_REFETCH_NEXT : EXEC_STATE_SUCCESS;
        }
      }

      const auto opType = Pipe::intQueueData_opType(pipeReg);
      alWriteData = 0;
      WriteData::set_ptr(alWriteData, ptr);
      WriteData::set_loadQueuePtr(alWriteData, Pipe::intQueueData_loadQueueRecoveryPtr(pipeReg));
      WriteData::set_storeQueuePtr(alWriteData, Pipe::intQueueData_storeQueueRecoveryPtr(pipeReg));
      WriteData::set_pc(alWriteData,
                        lplCheckFail || misaligned ? Pipe::intQueueData_pc(pipeReg) : nextAddr);
      WriteData::set_dataAddr(alWriteData, misaligned ? nextAddr : 0);
      WriteData::set_isBranch(alWriteData, opType == INT_MOP_TYPE_BR || opType == INT_MOP_TYPE_RIJ);
      WriteData::set_elp(alWriteData, Pipe::intQueueData_elp(pipeReg));
      WriteData::set_nextELP(alWriteData, Pipe::intQueueData_nextELP(pipeReg));
      WriteData::set_state(alWriteData, state);
    };
    writeLane(q.pipeReg[0], out.activeList_intWriteData_0, out.activeList_intWrite_0,
              out.ifStage_brResult_0, out.registerFile_intDstRegWE_0, out.scheduler_intRecordEntry_0);
    writeLane(q.pipeReg[1], out.activeList_intWriteData_1, out.activeList_intWrite_1,
              out.ifStage_brResult_1, out.registerFile_intDstRegWE_1, out.scheduler_intRecordEntry_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.ctrl_rst) {
      // Reset invalidates the entries and retains their payloads.
      for (unsigned i = 0; i < rsd_cfg::INT_ISSUE_WIDTH; ++i) {
        d.pipeReg.update(i, [](auto& entry) { Pipe::set_valid(entry, 0); });
      }
    } else if (!Control::stall(in.ctrl_backEnd)) {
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
static_assert(std::is_same_v<IntegerRegisterWriteStage::In, IntegerRegisterWriteStage_In> && std::is_same_v<IntegerRegisterWriteStage::Out, IntegerRegisterWriteStage_Out> && IntegerRegisterWriteStage::kFrameV3, "IntegerRegisterWriteStage: the generated frame was changed");
