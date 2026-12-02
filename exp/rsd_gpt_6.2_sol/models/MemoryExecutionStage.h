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
      using PipeReg = std::remove_cvref_t<decltype(In::prev_nextStage_0)>;
      using ValidMask = rsd_cfg::uint_for_t<rsd_cfg::MEM_ISSUE_WIDTH>;
      llmcpp::DArr<PipeReg, rsd_cfg::MEM_ISSUE_WIDTH> pipeReg;
      ValidMask valid{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint8_t opType0{};
      bool cacheFlushReq{};
      bool stall{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // MemoryExecutionStage and AmoALU: state exposes bypass, FENCE.I and CSR requests;
    // phase 0 executes the lanes, and next captures the register-read pipeline.
    using Pipe = MemoryExecutionStage_io::prev_nextStage_t;
    using Tag = MemoryExecutionStage_io::port_nextStage_t;
    using Ctrl = MemoryExecutionStage_io::ctrl_backEnd_t;
    using Phy = MemoryExecutionStage_io::loadStoreUnit_dcReadAddr_t;
    using Operand = MemoryExecutionStage_io::bypass_memSrcRegDataOutA_t;
    using CSR = MemoryExecutionStage_io::csrUnit_csrWholeOut_t;
    using AddrPath = rsd_cfg::uint_for_t<rsd_cfg::ADDR_WIDTH>;
    using DataPath = rsd_cfg::uint_for_t<rsd_cfg::DATA_WIDTH>;
    using PhyAddrPath = rsd_cfg::uint_for_t<rsd_cfg::PHY_ADDR_WIDTH>;
    using TagReg = decltype(Out_0::port_nextStage_0);

    enum : uint8_t {
      MEM_MOP_TYPE_LOAD = 0, MEM_MOP_TYPE_STORE = 1, MEM_MOP_TYPE_CSR = 4,
      MEM_MOP_TYPE_FENCE = 5, MEM_MOP_TYPE_ENV = 6, MEM_MOP_TYPE_ZAAMO = 7
    };
    enum : uint8_t {
      OOT_REG = 0, CSR_WRITE = 1, ENV_SRET = 2, ENV_MRET = 3, ENV_INSN_ILLEGAL = 4,
      PRIVILEGE_LEVEL_S = 1, PRIVILEGE_LEVEL_M = 3
    };
    enum MemoryMapType : uint8_t { MMT_MEMORY, MMT_IO, MMT_ILLEGAL };

    // MemoryExecutionStage.sv:30 AmoALU
    LLMCPP_HELPER DataPath AmoALU(unsigned amoCode, DataPath opA, DataPath opB) {
      enum : unsigned {
        MEM_ZAAMO_SWAP, MEM_ZAAMO_ADD, MEM_ZAAMO_XOR, MEM_ZAAMO_AND, MEM_ZAAMO_OR,
        MEM_ZAAMO_MIN, MEM_ZAAMO_MAX, MEM_ZAAMO_MINU, MEM_ZAAMO_MAXU
      };
      const std::make_signed_t<DataPath> signedA = opA, signedB = opB;
      switch (amoCode) {
        case MEM_ZAAMO_SWAP: return opA;
        case MEM_ZAAMO_ADD: return opA + opB;
        case MEM_ZAAMO_XOR: return opA ^ opB;
        case MEM_ZAAMO_AND: return opA & opB;
        case MEM_ZAAMO_OR: return opA | opB;
        case MEM_ZAAMO_MIN: return signedA < signedB ? opA : opB;
        case MEM_ZAAMO_MAX: return signedA > signedB ? opA : opB;
        case MEM_ZAAMO_MINU: return opA < opB ? opA : opB;
        case MEM_ZAAMO_MAXU: return opA > opB ? opA : opB;
        default: return 0;
      }
    }

    // MemoryExecutionStage.sv:89 Pipeline control and address generation
    LLMCPP_HELPER bool SelectiveFlushDetector(const In_0& in, unsigned opPtr) {
      if (!in.recovery_toRecoveryPhase) return false;
      if (in.recovery_flushAllInsns) return true;
      const auto head = in.recovery_flushRangeHeadPtr;
      const auto tail = in.recovery_flushRangeTailPtr;
      return head <= tail ? head <= opPtr && opPtr < tail : opPtr >= head || opPtr < tail;
    }

    struct MappedAddress {
      PhyAddrPath phyAddrOut;
      MemoryMapType memMapType;
    };

    // MemoryMapTypes.sv:201 and :226 share the same region tests.
    LLMCPP_HELPER MappedAddress MapAddress(AddrPath addrOut) {
      using namespace rsd_cfg;
      struct Region {
        AddrPath begin, end;
        unsigned offsetWidth;
        PhyAddrPath phyBase;
        MemoryMapType type;
        bool uncachable;
      };
      static constexpr Region regions[] = {
        {LOG_ADDR_ROM_BEGIN, LOG_ADDR_ROM_END, LOG_ADDR_ROM_ADDR_BIT_WIDTH, PHY_ADDR_ROM_BASE, MMT_MEMORY, false},
        {LOG_ADDR_RAM_BEGIN, LOG_ADDR_RAM_END, LOG_ADDR_RAM_ADDR_BIT_WIDTH, PHY_ADDR_RAM_BASE, MMT_MEMORY, false},
        {LOG_ADDR_UNCACHABLE_BEGIN, LOG_ADDR_UNCACHABLE_END, LOG_ADDR_UNCACHABLE_ADDR_BIT_WIDTH,
         PHY_ADDR_UNCACHABLE_BASE, MMT_MEMORY, true},
        {LOG_ADDR_SERIAL_BEGIN, LOG_ADDR_SERIAL_END, LOG_ADDR_SERIAL_ADDR_BIT_WIDTH, PHY_ADDR_SERIAL_BASE, MMT_IO, true},
        {LOG_ADDR_CLINT_BEGIN, LOG_ADDR_CLINT_END, LOG_ADDR_CLINT_ADDR_BIT_WIDTH, PHY_ADDR_CLINT_BASE, MMT_IO, true},
        {LOG_ADDR_PLIC_BEGIN, LOG_ADDR_PLIC_END, LOG_ADDR_PLIC_ADDR_BIT_WIDTH, PHY_ADDR_PLIC_BASE, MMT_IO, true}
      };
      PhyAddrPath phyAddrOut = 0;
      for (const auto& region : regions) {
        if (addrOut < region.begin || addrOut > region.end) continue;
        Phy::set_addr(phyAddrOut, region.phyBase + sv::bits(addrOut, 0, region.offsetWidth));
        Phy::set_isUncachable(phyAddrOut, region.uncachable);
        Phy::set_isIO(phyAddrOut, region.type == MMT_IO);
        return {phyAddrOut, region.type};
      }
      Phy::set_addr(phyAddrOut, 0xcccccccc);
      return {phyAddrOut, MMT_ILLEGAL};
    }

    // MemoryExecutionStage.sv:150 DCache request does not use the tag-stage reset gate.
    LLMCPP_HELPER void DCacheAccess(const Q::PipeReg& pipeReg, bool ready, unsigned opType,
                                  const MappedAddress& address, Out_0& out) {
      out.loadStoreUnit_dcReadAddr_0 = address.phyAddrOut;
      out.loadStoreUnit_dcReadUncachable = Phy::isUncachable(address.phyAddrOut);
      out.loadStoreUnit_dcReadReq = ready && address.memMapType == MMT_MEMORY &&
        (opType == MEM_MOP_TYPE_LOAD ||
         (opType == MEM_MOP_TYPE_ZAAMO && !Pipe::memQueueData_hasLoadedAMOCache(pipeReg)));
    }

    // MemoryExecutionStage.sv:172 FENCE.I holds the operands invalid until replay is safe.
    LLMCPP_HELPER bool FenceI(const Q::PipeReg& pipeReg, bool valid, unsigned opType) {
      return valid && opType == MEM_MOP_TYPE_FENCE && Pipe::memQueueData_memOpInfo_isFenceI(pipeReg);
    }

    // MemoryExecutionStage.sv:186 CSR request uses the latched operand, not the bypass result.
    LLMCPP_HELPER void CSRAccess(const Q::PipeReg& pipeReg, bool valid, unsigned opType, Out_S& out) {
      const auto imm = Pipe::memQueueData_memOpInfo_csrCtrl_imm(pipeReg);
      const auto code = Pipe::memQueueData_memOpInfo_csrCtrl_code(pipeReg);
      const bool request = valid && opType == MEM_MOP_TYPE_CSR;
      out.csrUnit_csrNumber = Pipe::memQueueData_memOpInfo_addrIn(pipeReg);
      out.csrUnit_csrCode = code;
      out.csrUnit_csrRE = request && (code != CSR_WRITE || Pipe::memQueueData_opDst_writeReg(pipeReg));
      out.csrUnit_csrWE = request && (code == CSR_WRITE || imm != 0);
      out.csrUnit_csrWriteIn = Pipe::memQueueData_memOpInfo_csrCtrl_isImm(pipeReg) ? imm : Pipe::operandA_data(pipeReg);
    }

    // MemoryExecutionStage.sv:274 Exceptions rewrite the outgoing queue entry only.
    LLMCPP_HELPER void TagQueueData(const In_0& in, const Q::PipeReg& pipeReg, unsigned opType,
                                  bool isCSR, TagReg& nextStage) {
      Tag::set_memQueueData(nextStage, Pipe::memQueueData(pipeReg));
      if (isCSR && in.csrUnit_csrUnitTriggerExcpt) {
        Tag::set_memQueueData_memOpInfo_opType(nextStage, MEM_MOP_TYPE_ENV);
        Tag::set_memQueueData_memOpInfo_envCode(nextStage, ENV_INSN_ILLEGAL);
      } else if (opType == MEM_MOP_TYPE_ENV) {
        const auto envCode = Pipe::memQueueData_memOpInfo_envCode(pipeReg);
        const auto privilege = in.csrUnit_privilegeLevel;
        const auto& csr = in.csrUnit_csrWholeOut;
        if ((envCode == ENV_SRET &&
             (!CSR::misa_EXTENSIONS_S(csr) || privilege < PRIVILEGE_LEVEL_S ||
              (privilege == PRIVILEGE_LEVEL_S && CSR::mstatus_TSR(csr)))) ||
            (envCode == ENV_MRET && privilege < PRIVILEGE_LEVEL_M)) {
          Tag::set_memQueueData_memOpInfo_envCode(nextStage, ENV_INSN_ILLEGAL);
        }
      }
    }

    // MemoryExecutionStage.sv:299 Execute a lane and form its tag-stage payload.
    template <unsigned Lane>
    LLMCPP_HELPER void ExecuteLane(const In_0& in, const Q& q, const Tmp& t, bool clear,
                                  uint64_t bypassA, uint64_t bypassB, Out_0& out, TagReg& nextStage) {
      const auto& pipeReg = q.pipeReg[Lane];
      const bool active = (q.valid & (1ull << Lane)) && !t.stall && !clear &&
        !SelectiveFlushDetector(in, Pipe::memQueueData_activeListPtr(pipeReg));
      const bool valid = active && !in.port_rst;
      nextStage = {};
      Tag::set_valid(nextStage, valid);
      Tag::set_condEnabled(nextStage, true);
      // The tag payload is masked on invalid lanes, but the load address is not.
      if (Lane >= rsd_cfg::LOAD_ISSUE_WIDTH && !valid) return;

      const auto fuOpA = Pipe::bCtrl_rA_valid(pipeReg) ? bypassA : Pipe::operandA(pipeReg);
      constexpr AddrPath sign = AddrPath{1} << (rsd_cfg::ADDR_OPERAND_IMM_WIDTH - 1);
      const AddrPath imm = Pipe::memQueueData_memOpInfo_addrIn(pipeReg);
      const AddrPath addrOut = Operand::data(fuOpA) + ((imm ^ sign) - sign);
      const auto address = MapAddress(addrOut);
      const unsigned opType = Lane == 0 ? t.opType0 : Pipe::memQueueData_memOpInfo_opType(pipeReg);
      const auto fuOpB = Pipe::bCtrl_rB_valid(pipeReg) ? bypassB : Pipe::operandB(pipeReg);
      const bool regValid = (Pipe::memQueueData_memOpInfo_operandTypeA(pipeReg) != OOT_REG || Operand::valid(fuOpA)) &&
                            (Pipe::memQueueData_memOpInfo_operandTypeB(pipeReg) != OOT_REG || Operand::valid(fuOpB));
      if constexpr (Lane < rsd_cfg::LOAD_ISSUE_WIDTH) {
        DCacheAccess(pipeReg, active && regValid, opType, address, out);
      }
      if (!valid) return;

      const bool isCSR = Lane == 0 && opType == MEM_MOP_TYPE_CSR;
      const bool isAmo = opType == MEM_MOP_TYPE_ZAAMO;
      DataPath dataIn = Operand::data(fuOpB);
      if (isCSR) dataIn = in.csrUnit_csrReadOut;
      else if (Lane == 0 && isAmo) {
        using AmoData = MemoryExecutionStage_io::amoCache_readDataOut_t;
        dataIn = AmoALU(Pipe::memQueueData_memOpInfo_amoCode(pipeReg), dataIn, AmoData::data(in.amoCache_readDataOut));
      }

      const bool isLRSC = (opType == MEM_MOP_TYPE_LOAD || opType == MEM_MOP_TYPE_STORE) &&
        Pipe::memQueueData_memOpInfo_isZalrsc(pipeReg);
      TagQueueData(in, pipeReg, opType, isCSR, nextStage);
      Tag::set_dataIn(nextStage, dataIn);
      Tag::set_addrOut(nextStage, addrOut);
      Tag::set_regValid(nextStage, regValid &&
                       (Lane != 0 || !t.cacheFlushReq || in.cacheFlush_cacheFlushComplete));
      Tag::set_memMapType(nextStage, (isAmo || isLRSC) && address.memMapType == MMT_IO ? MMT_ILLEGAL : address.memMapType);
      Tag::set_phyAddrOut(nextStage, address.phyAddrOut);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 9 outputs:
    //   bypass_memCtrlIn_0 bypass_memCtrlIn_1 cacheFlush_cacheFlushReq csrUnit_csrCode csrUnit_csrNumber
    //   csrUnit_csrRE csrUnit_csrWE csrUnit_csrWriteIn loadStoreUnit_dcReadActiveListPtr
    const auto& pipeReg = q.pipeReg[0];
    const bool valid = q.valid & 1;
    t.opType0 = Pipe::memQueueData_memOpInfo_opType(pipeReg);
    t.cacheFlushReq = FenceI(pipeReg, valid, t.opType0);
    out.cacheFlush_cacheFlushReq = t.cacheFlushReq;
    out.bypass_memCtrlIn_0 = Pipe::bCtrl(pipeReg);
    out.bypass_memCtrlIn_1 = Pipe::bCtrl(q.pipeReg[1]);
    out.loadStoreUnit_dcReadActiveListPtr = Pipe::memQueueData_activeListPtr(pipeReg);
    CSRAccess(pipeReg, valid, t.opType0, out);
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
    t.stall = Ctrl::stall(in.ctrl_backEnd);
    const bool clear = Ctrl::clear(in.ctrl_backEnd);
    ExecuteLane<0>(in, q, t, clear, in.bypass_memSrcRegDataOutA_0, in.bypass_memSrcRegDataOutB_0,
                   out, out.port_nextStage_0);
    ExecuteLane<1>(in, q, t, clear, in.bypass_memSrcRegDataOutA_1, in.bypass_memSrcRegDataOutB_1,
                   out, out.port_nextStage_1);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // MemoryExecutionStage.sv:75 Reset clears only valid; stall holds the entire stage.
    if (in.port_rst) {
      d.valid = 0;
    } else if (!t.stall) {
      d.pipeReg.at(0) = in.prev_nextStage_0;
      d.pipeReg.at(1) = in.prev_nextStage_1;
      d.valid = Pipe::valid(in.prev_nextStage_0) | (Pipe::valid(in.prev_nextStage_1) << 1);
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
