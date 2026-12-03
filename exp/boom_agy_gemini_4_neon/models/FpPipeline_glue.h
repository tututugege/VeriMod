// FpPipeline_glue model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module FpPipeline__glue (the module FpPipeline with its child units cut out; their ports are the child__port fields), cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/FpPipeline_glue_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/FpPipeline_glue_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/FpPipeline_glue_io.h"
struct FpPipeline_glue {
  using In = FpPipeline_glue_In; using Out = FpPipeline_glue_Out; using Care = FpPipeline_glue_Care; using Out_S = FpPipeline_glue_Out_S;
  using In_0 = FpPipeline_glue_In_0; using Out_0 = FpPipeline_glue_Out_0;
  using In_1 = FpPipeline_glue_In_1; using Out_1 = FpPipeline_glue_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      static constexpr int kNumFpEntries = boom_cfg::kIssueParams_numEntries_2;
      static constexpr int kDispatchWidth = boom_cfg::kDispatchWidth;
      static constexpr int kNumFpPhysRegs = boom_cfg::kNumFpPhysRegisters;
      static constexpr int kFpPregSz = chisel::log2ceil(kNumFpPhysRegs);
      using SlotMask = boom_cfg::uint_for_t<kNumFpEntries>;

      // FpPipeline top-level registers (unreset)
      uint16_t fdiv_fu_mask{};             // fp-pipeline.scala:134 RegNext(~Mux(fdiv_issued, FU_FDV, 0.U))
      uint8_t ll_wport_reg_valid{};        // fp-pipeline.scala:185 RegNext(WritePort(ll_wbarb.io.out))
      uint8_t ll_wport_reg_addr{};
      llmcpp::u128 ll_wport_reg_data{};

      // IssueUnitCollapsing (fp_issue_unit): per-slot valid & operand-ready bitmasks (speed rule A)
      uint8_t dis_uops_ready{};            // issue-unit-age-ordered.scala:77 RegNext(num_available > w.U)
      SlotMask iq_valid{};                 // IssueSlot.state == s_valid_1 (FP IQ only uses s_invalid/s_valid_1)
      SlotMask iq_p1{};                    // IssueSlot.p1
      SlotMask iq_p2{};                    // IssueSlot.p2
      SlotMask iq_p3{};                    // IssueSlot.p3
      SlotMask iq_ppred{};                 // IssueSlot.ppred
      llmcpp::DArr<boom::MicroOp, kNumFpEntries> iq_uop{};

      // RegisterFileSynthesizable (fregfile) + regfile_64x65
      uint8_t rf_read_addr_0{};
      uint8_t rf_read_addr_1{};
      uint8_t rf_read_addr_2{};
      llmcpp::DArr<llmcpp::u128, kNumFpPhysRegs> fregfile_mem{};

      // RegisterRead (fregister_read): ISS->RRD and RRD->EXE pipeline registers
      uint8_t rrd_valid{};
      boom::MicroOp rrd_uop{};
      uint8_t rrd_rs1_zero{};
      uint8_t rrd_rs2_zero{};
      uint8_t rrd_rs3_zero{};
      uint8_t exe_reg_valid{};             // reset to 0
      boom::MicroOp exe_reg_uop{};
      llmcpp::u128 exe_reg_rs1_data{};
      llmcpp::u128 exe_reg_rs2_data{};
      llmcpp::u128 exe_reg_rs3_data{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      uint8_t wakeup1_valid{};
      uint8_t ll_wbarb_valid{};
      uint8_t ll_wbarb_pdst{};
      uint8_t ll_wbarb_dst_rtype{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Models boom.v3.exu.FpPipeline (glue around cut fpu_exe_unit):
    //   IssueUnitCollapsing + 16x IssueSlot, RegisterFileSynthesizable (64x65b),
    //   RegisterRead + RegisterReadDecode, Arbiter2_ExeUnitResp (ll_wbarb), and FP load recoding.
    // Phases:
    //   ph_state: drive dis_uops_{0,1}_ready and fpu_exe_unit__io_req_* from Q.
    //   ph_0:     pass fpu_exe_unit__io_ll_iresp data to to_int/to_sdq; compute wakeups_1_valid.
    //   ph_1:     arbitrate ll_wbarb (ll_wports_0 vs from_int) for wakeups_0; route ll_iresp valids/ready.
    //   ph_next:  issue select, collapsing IQ shift/dispatch/wakeup, fregfile R/W, RegisterRead pipeline.

    static constexpr int kNumFpEntries = Q::kNumFpEntries;
    static constexpr int kDispatchWidth = Q::kDispatchWidth;
    static constexpr int kNumFpPhysRegs = Q::kNumFpPhysRegs;
    static constexpr int kFpPregSz = Q::kFpPregSz;
    static constexpr uint8_t kFpPregMask = (uint8_t)((1u << kFpPregSz) - 1u);
    static constexpr uint16_t kFuCodeMask = 0x3FFu;
    static constexpr uint16_t kFuFdv = 1u << 7;         // FUConstants.FU_FDV
    static constexpr uint16_t kBrMaskAll = (uint16_t)chisel::low_mask(boom_cfg::kMaxBrCount);
    static constexpr uint8_t kM_XLR = 6u;               // MemoryOpConstants.M_XLR
    static constexpr llmcpp::u128 kRec65Mask = (llmcpp::u128{1} << 65) - 1;
    using SlotMask = Q::SlotMask;

    // FPU.scala:334-345,419-432: recode IEEE f32/f64 load into RocketChip NaN-boxed 65-bit recoded FP.
    // Note: HardFloat recFNFromFN leaves unmasked adjustedExp low bits for +/-0.0 (0x1CE for f64, 0x2B for f32).
    LLMCPP_HELPER llmcpp::u128 recode_fp_load(uint64_t ieee_lo64, bool is_double) {
      const uint64_t raw64 = ieee_lo64 | (is_double ? 0ull : 0xFFFFFFFF00000000ull);
      llmcpp::u128 rec_d = llmcpp_fp::f64_to_rec65(raw64);
      if ((raw64 & 0x7FFFFFFFFFFFFFFFull) == 0ull) rec_d |= (llmcpp::u128{0x1CEull} << 52);
      // FType.D.isNaN(x): bits [63:61] all ones
      if (((uint64_t)(rec_d >> 61) & 7u) != 7u) return rec_d;
      const uint32_t raw32 = (uint32_t)raw64;
      uint64_t rec_s = llmcpp_fp::f32_to_rec33(raw32);
      if ((raw32 & 0x7FFFFFFFu) == 0u) rec_s |= (0x2Bull << 23);
      const uint64_t hi_frac = (uint64_t)(rec_d >> 32) & 0xFFFFFull;
      const uint64_t is_boxed = (hi_frac == 0xFFFFFull) ? 1ull : 0ull;
      const uint64_t exp_mid = (uint64_t)(rec_d >> 53) & 0x7Full;
      const llmcpp::u128 top4 = (rec_d >> 61) & 0xFu;
      return (top4 << 61)
           | (llmcpp::u128{is_boxed} << 60)
           | (llmcpp::u128{exp_mid} << 53)
           | (llmcpp::u128{(rec_s >> 31) & 1ull} << 52)
           | (llmcpp::u128{hi_frac} << 32)
           | (llmcpp::u128{(rec_s >> 32) & 1ull} << 31)
           | (llmcpp::u128{rec_s & 0x7FFFFFFFull});
    }

    // func-unit-decode.scala:230-264: compile-time LUT for Espresso-minimized RRdCtrlSigs
    // (AluRRdDecode + FpuRRdDecode + FDivRRdDecode) packed into 16 bits per 7-bit uopc:
    //   [3:0]=br_type, [4]=op1_sel, [5]=op2_sel, [7:6]=imm_sel, [12:8]=op_fcn, [13]=fcn_dw
    struct RrdCtrlLut {
      uint16_t entry[128]{};
      static constexpr uint16_t eval(uint8_t u) {
        auto m = [u](uint8_t mask, uint8_t val) constexpr -> bool { return (u & mask) == val; };
        const bool t3  = m(0x7F, 0x04);
        const bool t6  = m(0x3E, 0x06);
        const bool t49 = m(0x7F, 0x2D);
        const bool t52 = m(0x7C, 0x30);
        const bool t55 = m(0x76, 0x46);
        const bool t57 = m(0x5F, 0x48);
        const bool t58 = m(0x68, 0x48);
        const bool t59 = m(0x72, 0x50);
        const bool t60 = m(0x74, 0x50);
        const bool t61 = m(0x71, 0x51);
        const bool t62 = m(0x78, 0x60);

        uint16_t br = boom::BR_N;
        if (u == boom::uopBEQ)       br = boom::BR_EQ;
        else if (u == boom::uopBNE)  br = boom::BR_NE;
        else if (u == boom::uopBGE)  br = boom::BR_GE;
        else if (u == boom::uopBGEU) br = boom::BR_GEU;
        else if (u == boom::uopBLT)  br = boom::BR_LT;
        else if (u == boom::uopBLTU) br = boom::BR_LTU;

        const uint16_t op1 = t3 ? 1u : 0u;
        const uint16_t op2 = (m(0x72, 0x00) || m(0x78, 0x00) || m(0x7C, 0x08) ||
                              m(0x5D, 0x09) || m(0x7F, 0x2E) || m(0x7D, 0x30)) ? 1u : 0u;
        const uint16_t imm = (uint16_t)(((t3 || m(0x70, 0x10)) ? 2u : 0u) | (t3 ? 1u : 0u));

        const uint16_t fn4 = (t55 || m(0x67, 0x47) || t57 || t58 || t59 || t60 || t62) ? 16u : 0u;
        const uint16_t fn3 = (m(0x2F, 0x09) || m(0x2F, 0x0A) || m(0x2F, 0x0C) || m(0x35, 0x10) ||
                              m(0x5E, 0x10) || m(0x7B, 0x12) || m(0x3A, 0x18) || m(0x3C, 0x18) ||
                              t49 || t55 || t57 || t58 || t59 || t61 || t62) ? 8u : 0u;
        const uint16_t fn2 = (t6 || m(0x3D, 0x08) || m(0x3B, 0x09) || m(0x39, 0x11) ||
                              m(0x36, 0x12) || m(0x5E, 0x12) || m(0x36, 0x14) ||
                              t57 || t58 || t60 || t62) ? 4u : 0u;
        const uint16_t fn1 = (t6 || m(0x3F, 0x0A) || m(0x3F, 0x0C) || m(0x37, 0x10) ||
                              m(0x79, 0x10) || m(0x37, 0x13) || m(0x3B, 0x19) || t49 ||
                              m(0x7E, 0x30) || t57 || t58 || t59 || t60 || t61 || t62) ? 2u : 0u;
        const uint16_t fn0 = (m(0x37, 0x06) || m(0x6F, 0x06) || m(0x3F, 0x0B) || m(0x3E, 0x0C) ||
                              m(0x3B, 0x13) || m(0x7E, 0x2E) || t52 || t55 ||
                              t57 || t58 || t59 || t60 || t62) ? 1u : 0u;
        const uint16_t fcn = fn4 | fn3 | fn2 | fn1 | fn0;
        const uint16_t dw = (u >= boom::uopADDIW && u <= boom::uopSRLW) ? 0u : 1u;

        return (uint16_t)(br | (op1 << 4) | (op2 << 5) | (imm << 6) | (fcn << 8) | (dw << 13));
      }
      constexpr RrdCtrlLut() {
        for (unsigned i = 0; i < 128; ++i) entry[i] = eval((uint8_t)i);
      }
    };

    static constexpr boom::MicroOp make_null_iss_uop() {
      boom::MicroOp u{};
      u.dst_rtype = boom::RT_X;
      u.lrs1_rtype = boom::RT_X;
      u.lrs2_rtype = boom::RT_X;
      return u;
    }

    LLMCPP_HELPER const boom::MicroOp& null_iss_uop() {
      static constexpr boom::MicroOp kNull = make_null_iss_uop();
      return kNull;
    }

    // func-unit-decode.scala:230-264 + register-read.scala:103: RegisterReadDecode + GetNewBrMask
    LLMCPP_HELPER void apply_rrd_decode(const boom::MicroOp& src, uint16_t resolve_mask, boom::MicroOp& dst) {
      static constexpr RrdCtrlLut kLut{};
      dst = src;
      const uint16_t packed = kLut.entry[src.uopc & 0x7Fu];
      dst.ctrl_br_type = (uint8_t)(packed & 0xFu);
      dst.ctrl_op1_sel = (uint8_t)((packed >> 4) & 1u);
      dst.ctrl_op2_sel = (uint8_t)((packed >> 5) & 1u);
      dst.ctrl_imm_sel = (uint8_t)((packed >> 6) & 3u);
      dst.ctrl_op_fcn  = (uint8_t)((packed >> 8) & 0x1Fu);
      dst.ctrl_fcn_dw  = (uint8_t)((packed >> 13) & 1u);
      dst.ctrl_csr_cmd = 0u;
      const bool is_load = (src.uopc == boom::uopLD);
      const bool is_sta  = (src.uopc == boom::uopSTA) || (src.uopc == boom::uopAMO_AG);
      dst.ctrl_is_load = is_load ? 1u : 0u;
      dst.ctrl_is_sta  = is_sta ? 1u : 0u;
      dst.ctrl_is_std  = ((src.uopc == boom::uopSTD) || (is_sta && src.lrs2_rtype == boom::RT_FIX)) ? 1u : 0u;
      if (src.uopc == boom::uopAMO_AG || (is_load && src.mem_cmd == kM_XLR)) {
        dst.imm_packed = 0u;
      }
      dst.iw_p1_poisoned = 0u;
      dst.iw_p2_poisoned = 0u;
      dst.br_mask = (uint16_t)(src.br_mask & ~resolve_mask & kBrMaskAll);
    }

    // issue-unit.scala: load dispatched MicroOp and apply FP IQ overrides (uopSTA clears lrs1)
    template <class InT>
    LLMCPP_HELPER void load_dis_uop(const InT& in, unsigned w, boom::MicroOp& dst) {
      dst = boom::MicroOp{};
      if (w == 0) FpPipeline_glue_io::load_io_dis_uops_0_bits(in, dst);
      else        FpPipeline_glue_io::load_io_dis_uops_1_bits(in, dst);
      dst.iw_state = 1u;
      dst.ppred = 0u;
      dst.ppred_busy = 0u;
      if (dst.uopc == boom::uopSTA) {
        dst.lrs1_rtype = boom::RT_X;
        dst.prs1_busy = 0u;
      }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 85 outputs:
    out.io_dis_uops_0_ready = q.dis_uops_ready & 1u;
    out.io_dis_uops_1_ready = (q.dis_uops_ready >> 1) & 1u;
    out.fpu_exe_unit__io_req_valid = q.exe_reg_valid;
    FpPipeline_glue_io::store_fpu_exe_unit__io_req_bits_uop(out, q.exe_reg_uop);
    out.fpu_exe_unit__io_req_bits_rs1_data = q.exe_reg_rs1_data;
    out.fpu_exe_unit__io_req_bits_rs2_data = q.exe_reg_rs2_data;
    out.fpu_exe_unit__io_req_bits_rs3_data = q.exe_reg_rs3_data;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 3 outputs:
    // fp-pipeline.scala:213-219, 241-244
    const uint64_t ll_iresp_lo64 = (uint64_t)in.fpu_exe_unit__io_ll_iresp_bits_data;
    out.io_to_int_bits_data = ll_iresp_lo64;
    out.io_to_sdq_bits_data = ll_iresp_lo64;
    t.wakeup1_valid = (in.fpu_exe_unit__io_fresp_valid &&
                       in.fpu_exe_unit__io_fresp_bits_uop_dst_rtype == boom::RT_FLT) ? 1u : 0u;
    out.io_wakeups_1_valid = t.wakeup1_valid;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 13 outputs:
    // fp-pipeline.scala:213-220: fpiu_unit.io.ll_iresp -> to_int / to_sdq
    const uint8_t ll_iresp_ready = (in.io_to_sdq_ready & in.io_to_int_ready) & 1u;
    const uint8_t ll_iresp_fire  = ll_iresp_ready & in.fpu_exe_unit__io_ll_iresp_valid;
    const bool fpiu_is_sdq = (in.fpu_exe_unit__io_ll_iresp_bits_uop_uopc == boom::uopSTA);
    out.fpu_exe_unit__io_ll_iresp_ready = ll_iresp_ready;
    out.io_to_int_valid = (ll_iresp_fire && !fpiu_is_sdq) ? 1u : 0u;
    out.io_to_sdq_valid = (ll_iresp_fire &&  fpiu_is_sdq) ? 1u : 0u;

    // fp-pipeline.scala:171-180,226-228: Arbiter2_ExeUnitResp (ll_wbarb, out.ready = 1)
    const bool sel0 = (in.io_ll_wports_0_valid != 0);
    out.io_from_int_ready = sel0 ? 0u : 1u;
    t.ll_wbarb_valid     = (in.io_ll_wports_0_valid | in.io_from_int_valid) & 1u;
    t.ll_wbarb_pdst      = sel0 ? in.io_ll_wports_0_bits_uop_pdst      : in.io_from_int_bits_uop_pdst;
    t.ll_wbarb_dst_rtype = sel0 ? in.io_ll_wports_0_bits_uop_dst_rtype : in.io_from_int_bits_uop_dst_rtype;

    out.io_wakeups_0_valid                     = t.ll_wbarb_valid;
    out.io_wakeups_0_bits_uop_rob_idx          = sel0 ? in.io_ll_wports_0_bits_uop_rob_idx : in.io_from_int_bits_uop_rob_idx;
    out.io_wakeups_0_bits_uop_pdst             = t.ll_wbarb_pdst;
    out.io_wakeups_0_bits_uop_dst_rtype        = t.ll_wbarb_dst_rtype;
    out.io_wakeups_0_bits_uop_fp_val           = sel0 ? in.io_ll_wports_0_bits_uop_fp_val  : in.io_from_int_bits_uop_fp_val;
    out.io_wakeups_0_bits_predicated           = sel0 ? 0u : in.io_from_int_bits_predicated;
    out.io_wakeups_0_bits_fflags_valid         = sel0 ? 0u : in.io_from_int_bits_fflags_valid;
    out.io_wakeups_0_bits_fflags_bits_uop_rob_idx = sel0 ? 0u : in.io_from_int_bits_fflags_bits_uop_rob_idx;
    out.io_wakeups_0_bits_fflags_bits_flags    = sel0 ? 0u : in.io_from_int_bits_fflags_bits_flags;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const uint16_t resolve_mask    = in.io_brupdate_b1_resolve_mask;
    const uint16_t mispredict_mask = in.io_brupdate_b1_mispredict_mask;
    const bool kill = (in.io_flush_pipeline != 0);

    // 1. Issue select (issue-unit-age-ordered.scala:82-117, fp-pipeline.scala:127-138)
    const uint16_t fu_types = (uint16_t)(in.fpu_exe_unit__io_fu_types & q.fdiv_fu_mask);
    const SlotMask req_mask = kill ? SlotMask{0} : (SlotMask)(q.iq_valid & q.iq_p1 & q.iq_p2 & q.iq_p3 & q.iq_ppred);
    bool iss_valid = false;
    unsigned grant_idx = 0;
    SlotMask grant_mask = 0;
    for (SlotMask m = req_mask; m; m = (SlotMask)(m & (m - 1u))) {
      const unsigned i = chisel::lowest_set(m);
      if (q.iq_uop[i].fu_code & fu_types) {
        iss_valid = true;
        grant_idx = i;
        grant_mask = (SlotMask)(1u << i);
        break;
      }
    }
    const boom::MicroOp& iss_uop = iss_valid ? q.iq_uop[grant_idx] : null_iss_uop();

    // fp-pipeline.scala:134: mask FU_FDV on next cycle if an FDiv uop was issued
    const bool fdiv_issued = iss_valid && ((iss_uop.fu_code & kFuFdv) != 0);
    d.fdiv_fu_mask = fdiv_issued ? (uint16_t)(kFuCodeMask & ~kFuFdv) : kFuCodeMask;

    // 2. RegisterRead stage (register-read.scala:98-193)
    // 2a. RRD -> EXE (reads q.fregfile_mem via q.rf_read_addr_*)
    const bool rrd_kill = kill || ((mispredict_mask & q.rrd_uop.br_mask) != 0);
    d.exe_reg_valid = in.reset ? 0u : (rrd_kill ? 0u : q.rrd_valid);
    const uint16_t exe_br_mask = (uint16_t)(q.rrd_uop.br_mask & ~resolve_mask & kBrMaskAll);
    if (rrd_kill) {
      d.exe_reg_uop = boom::MicroOp{};
      d.exe_reg_uop.dst_rtype = boom::RT_X;
      d.exe_reg_uop.br_mask = exe_br_mask;
    } else {
      d.exe_reg_uop = q.rrd_uop;
      d.exe_reg_uop.br_mask = exe_br_mask;
    }
    d.exe_reg_rs1_data = q.rrd_rs1_zero ? llmcpp::u128{0} : q.fregfile_mem[q.rf_read_addr_0 & kFpPregMask];
    d.exe_reg_rs2_data = q.rrd_rs2_zero ? llmcpp::u128{0} : q.fregfile_mem[q.rf_read_addr_1 & kFpPregMask];
    d.exe_reg_rs3_data = q.rrd_rs3_zero ? llmcpp::u128{0} : q.fregfile_mem[q.rf_read_addr_2 & kFpPregMask];

    // 2b. ISS -> RRD
    d.rrd_valid = (iss_valid && ((mispredict_mask & iss_uop.br_mask) == 0)) ? 1u : 0u;
    apply_rrd_decode(iss_uop, resolve_mask, d.rrd_uop);
    d.rrd_rs1_zero = (iss_uop.prs1 == 0) ? 1u : 0u;
    d.rrd_rs2_zero = (iss_uop.prs2 == 0) ? 1u : 0u;
    d.rrd_rs3_zero = (iss_uop.prs3 == 0) ? 1u : 0u;

    // 3. RegisterFileSynthesizable (regfile.scala:124-166): registered read addrs & 2 write ports
    d.rf_read_addr_0 = iss_uop.prs1;
    d.rf_read_addr_1 = iss_uop.prs2;
    d.rf_read_addr_2 = iss_uop.prs3;
    // W0 = fpu_exe_unit.io.fresp, W1 = delayed ll_wbarb (W1 wins if same addr, matching regfile_64x65.sv)
    if (in.fpu_exe_unit__io_fresp_valid && in.fpu_exe_unit__io_fresp_bits_uop_dst_rtype != boom::RT_X) {
      d.fregfile_mem.at(in.fpu_exe_unit__io_fresp_bits_uop_pdst & kFpPregMask) = in.fpu_exe_unit__io_fresp_bits_data;
    }
    if (q.ll_wport_reg_valid) {
      d.fregfile_mem.at(q.ll_wport_reg_addr & kFpPregMask) = q.ll_wport_reg_data;
    }
    // fp-pipeline.scala:185: 1-cycle pipeline reg for ll_wbarb -> fregfile.write_ports(0)
    const bool next_ll_wp_valid = (t.ll_wbarb_valid != 0) && (t.ll_wbarb_dst_rtype == boom::RT_FLT);
    d.ll_wport_reg_valid = next_ll_wp_valid ? 1u : 0u;
    if (next_ll_wp_valid) {
      d.ll_wport_reg_addr = t.ll_wbarb_pdst & kFpPregMask;
      d.ll_wport_reg_data = in.io_ll_wports_0_valid
          ? recode_fp_load((uint64_t)in.io_ll_wports_0_bits_data, in.io_ll_wports_0_bits_uop_mem_size != 2u)
          : in.io_from_int_bits_data;
    }

    // 4. IssueUnitCollapsing: collapsing shift, dispatch, wakeup, and ready (issue-unit-age-ordered.scala:36-80)
    const SlotMask slot_wbv = (SlotMask)(q.iq_valid & (SlotMask)~grant_mask);
    const bool dis_valid[kDispatchWidth] = {
      in.io_dis_uops_0_valid != 0,
      in.io_dis_uops_1_valid != 0
    };
    const bool dis_wbv[kDispatchWidth] = {
      dis_valid[0] && !in.io_dis_uops_0_bits_exception && !in.io_dis_uops_0_bits_is_fence && !in.io_dis_uops_0_bits_is_fencei,
      dis_valid[1] && !in.io_dis_uops_1_bits_exception && !in.io_dis_uops_1_bits_is_fence && !in.io_dis_uops_1_bits_is_fencei
    };

    uint8_t shamt[kNumFpEntries + kDispatchWidth];
    shamt[0] = 0;
    for (unsigned i = 1; i < kNumFpEntries + kDispatchWidth; ++i) {
      const bool vac_prev = (i - 1 < kNumFpEntries)
          ? !chisel::bit(q.iq_valid, i - 1)
          : !dis_valid[i - 1 - kNumFpEntries];
      shamt[i] = (shamt[i - 1] < kDispatchWidth && vac_prev) ? (uint8_t)(shamt[i - 1] + 1u) : shamt[i - 1];
    }

    const bool wk0_v = (t.ll_wbarb_valid != 0);
    const uint8_t wk0_p = t.ll_wbarb_pdst;
    const bool wk1_v = (t.wakeup1_valid != 0);
    const uint8_t wk1_p = in.fpu_exe_unit__io_fresp_bits_uop_pdst;
    auto wk_hit = [&](uint8_t prs) -> bool {
      return (wk0_v && wk0_p == prs) || (wk1_v && wk1_p == prs);
    };

    SlotMask next_valid = 0, next_p1 = 0, next_p2 = 0, next_p3 = 0, next_ppred = 0;
    unsigned num_available = 0;
    for (unsigned i = 0; i < kNumFpEntries; ++i) {
      bool in_valid = false;
      unsigned src = i + 1;
      for (unsigned j = kDispatchWidth; j >= 1; --j) {
        if (shamt[i + j] == j) {
          src = i + j;
          in_valid = (src < kNumFpEntries) ? chisel::bit(slot_wbv, src) : dis_wbv[src - kNumFpEntries];
          break;
        }
      }
      const bool clear_i = (shamt[i] != 0);
      if ((!chisel::bit(slot_wbv, i) || clear_i) && !in_valid) ++num_available;

      if (in.reset) continue;

      const SlotMask bit_i = (SlotMask)(1u << i);
      if (in_valid) {
        if (kill) continue;
        if (src < kNumFpEntries) {
          const boom::MicroOp& su = q.iq_uop[src];
          if ((mispredict_mask & su.br_mask) != 0) continue;
          next_valid |= bit_i;
          boom::MicroOp& du = d.iq_uop.at(i);
          du = su;
          du.br_mask = (uint16_t)(su.br_mask & ~resolve_mask & kBrMaskAll);
          const bool sp1 = chisel::bit(q.iq_p1, src);
          const bool sp2 = chisel::bit(q.iq_p2, src);
          const bool sp3 = chisel::bit(q.iq_p3, src);
          const bool spp = chisel::bit(q.iq_ppred, src);
          du.prs1_busy  = sp1 ? 0u : 1u;
          du.prs2_busy  = sp2 ? 0u : 1u;
          du.prs3_busy  = sp3 ? 0u : 1u;
          du.ppred_busy = spp ? 0u : 1u;
          if (sp1 || wk_hit(su.prs1)) next_p1 |= bit_i;
          if (sp2 || wk_hit(su.prs2)) next_p2 |= bit_i;
          if (sp3 || wk_hit(su.prs3)) next_p3 |= bit_i;
          if (spp)                    next_ppred |= bit_i;
        } else {
          next_valid |= bit_i;
          boom::MicroOp& du = d.iq_uop.at(i);
          load_dis_uop(in, src - kNumFpEntries, du);
          if (!du.prs1_busy || wk_hit(du.prs1)) next_p1 |= bit_i;
          if (!du.prs2_busy || wk_hit(du.prs2)) next_p2 |= bit_i;
          if (!du.prs3_busy || wk_hit(du.prs3)) next_p3 |= bit_i;
          next_ppred |= bit_i;
        }
      } else if (chisel::bit(q.iq_valid, i)) {
        const boom::MicroOp& su = q.iq_uop[i];
        const bool vac = kill || clear_i || (iss_valid && i == grant_idx) || ((mispredict_mask & su.br_mask) != 0);
        if (!vac) {
          next_valid |= bit_i;
          const uint16_t new_bm = (uint16_t)(su.br_mask & ~resolve_mask & kBrMaskAll);
          if (new_bm != su.br_mask) d.iq_uop.at(i).br_mask = new_bm;
          if (chisel::bit(q.iq_p1, i) || wk_hit(su.prs1)) next_p1 |= bit_i;
          if (chisel::bit(q.iq_p2, i) || wk_hit(su.prs2)) next_p2 |= bit_i;
          if (chisel::bit(q.iq_p3, i) || wk_hit(su.prs3)) next_p3 |= bit_i;
          if (chisel::bit(q.iq_ppred, i))                 next_ppred |= bit_i;
        }
      }
    }
    d.iq_valid = next_valid;
    d.iq_p1    = next_p1;
    d.iq_p2    = next_p2;
    d.iq_p3    = next_p3;
    d.iq_ppred = next_ppred;

    uint8_t next_ready = 0;
    for (unsigned w = 0; w < kDispatchWidth; ++w) {
      if (num_available > w) next_ready |= (uint8_t)(1u << w);
    }
    d.dis_uops_ready = next_ready;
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
static_assert(std::is_same_v<FpPipeline_glue::In, FpPipeline_glue_In> && std::is_same_v<FpPipeline_glue::Out, FpPipeline_glue_Out> && FpPipeline_glue::kFrameV3, "FpPipeline_glue: the generated frame was changed");
