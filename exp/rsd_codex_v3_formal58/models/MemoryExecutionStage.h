// MemoryExecutionStage model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module MemoryExecutionStage, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/MemoryExecutionStage_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/MemoryExecutionStage_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/MemoryExecutionStage_io.h"
struct MemoryExecutionStage {
  using In = MemoryExecutionStage_In; using Out = MemoryExecutionStage_Out; using Care = MemoryExecutionStage_Care; using Out_S = MemoryExecutionStage_Out_S;
  using In_0 = MemoryExecutionStage_In_0; using Out_0 = MemoryExecutionStage_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using Pipe = MemoryExecutionStage_io::prev_nextStage_t;
      using Entry = llmcpp::BV<Pipe::W>;
      llmcpp::DArr<Entry, rsd_cfg::MEM_ISSUE_WIDTH> pipeReg;
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // MemoryExecutionStage and AmoALU. State exposes bypass, fence and CSR controls.
    // Phase 0 executes both lanes and forms cache requests and tag-stage inputs.
    using Pipe = Q::Pipe;
    using Entry = Q::Entry;
    using Next = MemoryExecutionStage_io::port_nextStage_t;
    using PReg = MemoryExecutionStage_io::bypass_memSrcRegDataOutA_t;
    using PhyAddr = MemoryExecutionStage_io::loadStoreUnit_dcReadAddr_t;
    using Control = MemoryExecutionStage_io::ctrl_backEnd_t;
    using CsrBody = MemoryExecutionStage_io::csrUnit_csrWholeOut_t;
    enum MemOp { Load, Store, Mul, Div, Csr, Fence, Env, Zaamo };
    enum MapType { Memory, Io, Illegal };
    enum EnvCode { Sret = 2, Mret = 3, IllegalInsn = 4 };
    static constexpr unsigned OOT_REG = 0, CSR_WRITE = 1;
    static constexpr unsigned PRIVILEGE_LEVEL_S = 1, PRIVILEGE_LEVEL_M = 3;

    // MemoryExecutionStage.sv:28. Atomic read-modify-write arithmetic.
    LLMCPP_HELPER uint32_t AmoALU(unsigned code, uint32_t a, uint32_t b) {
      enum AmoCode { Swap, Add, Xor, And, Or, Min, Max, MinU, MaxU };
      constexpr uint32_t sign = uint32_t{1} << (rsd_cfg::DATA_WIDTH - 1);
      switch (code) {
        case Swap: return a;
        case Add: return a + b;
        case Xor: return a ^ b;
        case And: return a & b;
        case Or: return a | b;
        case Min: return (a ^ sign) < (b ^ sign) ? a : b;
        case Max: return (a ^ sign) > (b ^ sign) ? a : b;
        case MinU: return a < b ? a : b;
        case MaxU: return a > b ? a : b;
        default: return 0;
      }
    }

    // MemoryExecutionStage.sv:117. Recovery uses a half-open circular range.
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned ptr) {
      const unsigned head = in.recovery_flushRangeHeadPtr;
      const unsigned tail = in.recovery_flushRangeTailPtr;
      const bool inRange = head <= tail ? ptr >= head && ptr < tail : ptr >= head || ptr < tail;
      return in.recovery_toRecoveryPhase && (in.recovery_flushAllInsns || inRange);
    }

    // MemoryMapTypes.sv:201,226. Decode the logical region and translate its low address bits.
    struct Region {
      uint32_t begin, end, base;
      unsigned width;
      MapType type;
      bool uncachable;
    };
    LLMCPP_HELPER MapType translateAddress(uint32_t addr, uint32_t& phyAddr) {
      using namespace rsd_cfg;
      static constexpr Region regions[] = {
        {LOG_ADDR_ROM_BEGIN, LOG_ADDR_ROM_END, PHY_ADDR_ROM_BASE, LOG_ADDR_ROM_ADDR_BIT_WIDTH, Memory, false},
        {LOG_ADDR_RAM_BEGIN, LOG_ADDR_RAM_END, PHY_ADDR_RAM_BASE, LOG_ADDR_RAM_ADDR_BIT_WIDTH, Memory, false},
        {LOG_ADDR_UNCACHABLE_BEGIN, LOG_ADDR_UNCACHABLE_END, PHY_ADDR_UNCACHABLE_BASE,
         LOG_ADDR_UNCACHABLE_ADDR_BIT_WIDTH, Memory, true},
        {LOG_ADDR_SERIAL_BEGIN, LOG_ADDR_SERIAL_END, PHY_ADDR_SERIAL_BASE, LOG_ADDR_SERIAL_ADDR_BIT_WIDTH, Io, true},
        {LOG_ADDR_CLINT_BEGIN, LOG_ADDR_CLINT_END, PHY_ADDR_CLINT_BASE, LOG_ADDR_CLINT_ADDR_BIT_WIDTH, Io, true},
        {LOG_ADDR_PLIC_BEGIN, LOG_ADDR_PLIC_END, PHY_ADDR_PLIC_BASE, LOG_ADDR_PLIC_ADDR_BIT_WIDTH, Io, true}
      };
      phyAddr = 0;
      for (const auto& region : regions) {
        if (addr >= region.begin && addr <= region.end) {
          const uint32_t mask = (uint32_t{1} << region.width) - 1;
          PhyAddr::set_addr(phyAddr, region.base + (addr & mask));
          PhyAddr::set_isUncachable(phyAddr, region.uncachable);
          PhyAddr::set_isIO(phyAddr, region.type == Io);
          return region.type;
        }
      }
      PhyAddr::set_addr(phyAddr, 0xCCCCCCCCu);
      return Illegal;
    }

    // MemoryExecutionStage.sv:176. Only lane zero can request a fence flush.
    LLMCPP_HELPER bool cacheFlushReq(const Entry& pipeReg) {
      return Pipe::valid(pipeReg) && Pipe::memQueueData_memOpInfo_opType(pipeReg) == Fence &&
             Pipe::memQueueData_memOpInfo_isFenceI(pipeReg);
    }

    // MemoryExecutionStage.sv:282. Check xRET permissions and turn CSR faults into ENV operations.
    LLMCPP_HELPER void checkEnvironment(const In_0& in, bool csrFault, unsigned op, Entry& next) {
      if (csrFault) {
        Next::set_memQueueData_memOpInfo_opType(next, Env);
        Next::set_memQueueData_memOpInfo_envCode(next, IllegalInsn);
      } else if (op == Env) {
        const auto env = Next::memQueueData_memOpInfo_envCode(next);
        const auto level = in.csrUnit_privilegeLevel;
        const bool sretIllegal = env == Sret &&
            (!CsrBody::misa_EXTENSIONS_S(in.csrUnit_csrWholeOut) || level < PRIVILEGE_LEVEL_S ||
             (level == PRIVILEGE_LEVEL_S && CsrBody::mstatus_TSR(in.csrUnit_csrWholeOut)));
        if (sretIllegal || (env == Mret && level < PRIVILEGE_LEVEL_M))
          Next::set_memQueueData_memOpInfo_envCode(next, IllegalInsn);
      }
    }

    // MemoryExecutionStage.sv:117,148,273. Execute an issue lane and pack its tag-stage input.
    template <unsigned Lane>
    LLMCPP_HELPER void execute(const In_0& in, const Entry& pipeReg, bool blocked,
                               Entry& next, Out_0& out) {
      const auto op = Pipe::memQueueData_memOpInfo_opType(pipeReg);
      const bool flush = SelectiveFlushDetector(in, Pipe::memQueueData_activeListPtr(pipeReg));
      const auto bypassA = Lane == 0 ? in.bypass_memSrcRegDataOutA_0 : in.bypass_memSrcRegDataOutA_1;
      const auto bypassB = Lane == 0 ? in.bypass_memSrcRegDataOutB_0 : in.bypass_memSrcRegDataOutB_1;
      const auto fuOpA = Pipe::bCtrl_rA_valid(pipeReg) ? bypassA : Pipe::operandA(pipeReg);
      const auto fuOpB = Pipe::bCtrl_rB_valid(pipeReg) ? bypassB : Pipe::operandB(pipeReg);
      bool regValid =
          (Pipe::memQueueData_memOpInfo_operandTypeA(pipeReg) != OOT_REG || PReg::valid(fuOpA)) &&
          (Pipe::memQueueData_memOpInfo_operandTypeB(pipeReg) != OOT_REG || PReg::valid(fuOpB));

      constexpr uint32_t sign = uint32_t{1} << (rsd_cfg::ADDR_OPERAND_IMM_WIDTH - 1);
      const uint32_t offset = (Pipe::memQueueData_memOpInfo_addrIn(pipeReg) ^ sign) - sign;
      const uint32_t addrOut = PReg::data(fuOpA) + offset;
      uint32_t phyAddrOut;
      auto memMapType = translateAddress(addrOut, phyAddrOut);
      const bool active = !blocked && !flush && Pipe::valid(pipeReg);

      uint32_t dataIn = PReg::data(fuOpB);
      if constexpr (Lane < rsd_cfg::LOAD_ISSUE_WIDTH) {
        out.loadStoreUnit_dcReadAddr_0 = phyAddrOut;
        out.loadStoreUnit_dcReadUncachable = PhyAddr::isUncachable(phyAddrOut);
        out.loadStoreUnit_dcReadReq = active && regValid && memMapType == Memory &&
            (op == Load || (op == Zaamo && !Pipe::memQueueData_hasLoadedAMOCache(pipeReg)));
      }
      if constexpr (Lane == 0) {
        if (cacheFlushReq(pipeReg) && !in.cacheFlush_cacheFlushComplete) regValid = false;
        if (op == Csr) dataIn = in.csrUnit_csrReadOut;
        if (op == Zaamo)
          dataIn = AmoALU(Pipe::memQueueData_memOpInfo_amoCode(pipeReg),
                          dataIn, PReg::data(in.amoCache_readDataOut));
      }

      if (memMapType == Io &&
          (op == Zaamo || ((op == Load || op == Store) && Pipe::memQueueData_memOpInfo_isZalrsc(pipeReg))))
        memMapType = Illegal;

      next = {};
      Next::set_memQueueData(next, Pipe::memQueueData(pipeReg));
      checkEnvironment(in, Lane == 0 && op == Csr && in.csrUnit_csrUnitTriggerExcpt, op, next);
      Next::set_valid(next, active && !in.port_rst);
      Next::set_condEnabled(next, true);
      Next::set_dataIn(next, dataIn);
      Next::set_addrOut(next, addrOut);
      Next::set_regValid(next, regValid);
      Next::set_memMapType(next, memMapType);
      Next::set_phyAddrOut(next, phyAddrOut);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 9 outputs:
    //   bypass_memCtrlIn_0 bypass_memCtrlIn_1 cacheFlush_cacheFlushReq csrUnit_csrCode csrUnit_csrNumber
    //   csrUnit_csrRE csrUnit_csrWE csrUnit_csrWriteIn loadStoreUnit_dcReadActiveListPtr
    const auto& pipeReg = q.pipeReg[0];
    out.bypass_memCtrlIn_0 = Pipe::bCtrl(pipeReg);
    out.bypass_memCtrlIn_1 = Pipe::bCtrl(q.pipeReg[1]);
    out.loadStoreUnit_dcReadActiveListPtr = Pipe::memQueueData_activeListPtr(pipeReg);
    out.cacheFlush_cacheFlushReq = cacheFlushReq(pipeReg);

    // MemoryExecutionStage.sv:210. CSR writes use the captured operand.
    const auto code = Pipe::memQueueData_memOpInfo_csrCtrl_code(pipeReg);
    const auto imm = Pipe::memQueueData_memOpInfo_csrCtrl_imm(pipeReg);
    const bool isCSR = Pipe::valid(pipeReg) && Pipe::memQueueData_memOpInfo_opType(pipeReg) == Csr;
    out.csrUnit_csrCode = code;
    out.csrUnit_csrNumber = Pipe::memQueueData_memOpInfo_addrIn(pipeReg);
    out.csrUnit_csrRE = isCSR && (code != CSR_WRITE || Pipe::memQueueData_opDst_writeReg(pipeReg));
    out.csrUnit_csrWE = isCSR && (code == CSR_WRITE || imm != 0);
    out.csrUnit_csrWriteIn = Pipe::memQueueData_memOpInfo_csrCtrl_isImm(pipeReg) ?
        imm : Pipe::operandA_data(pipeReg);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 5 outputs:
    //   loadStoreUnit_dcReadAddr_0 loadStoreUnit_dcReadReq loadStoreUnit_dcReadUncachable port_nextStage_0
    //   port_nextStage_1
    //   inputs that become readable at this phase (19):
    //     amoCache_readDataOut bypass_memSrcRegDataOutA_0 bypass_memSrcRegDataOutA_1 bypass_memSrcRegDataOutB_0
    //     bypass_memSrcRegDataOutB_1 cacheFlush_cacheFlushComplete csrUnit_csrReadOut csrUnit_csrUnitTriggerExcpt
    //     csrUnit_csrWholeOut csrUnit_privilegeLevel csrUnit_rst csrUnit_rstStart ctrl_backEnd
    //     mulDivUnit_divReserved port_rst recovery_flushAllInsns recovery_flushRangeHeadPtr
    //     recovery_flushRangeTailPtr recovery_toRecoveryPhase
    const bool blocked = Control::stall(in.ctrl_backEnd) || Control::clear(in.ctrl_backEnd);
    execute<0>(in, q.pipeReg[0], blocked, out.port_nextStage_0, out);
    execute<1>(in, q.pipeReg[1], blocked, out.port_nextStage_1, out);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    if (in.port_rst) {
      for (unsigned i = 0; i < rsd_cfg::MEM_ISSUE_WIDTH; ++i) {
        if (Pipe::valid(q.pipeReg[i]))
          d.pipeReg.update(i, [](auto& lane) { Pipe::set_valid(lane, false); });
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
static_assert(std::is_same_v<MemoryExecutionStage::In, MemoryExecutionStage_In> && std::is_same_v<MemoryExecutionStage::Out, MemoryExecutionStage_Out> && MemoryExecutionStage::kFrameV3, "MemoryExecutionStage: the generated frame was changed");
