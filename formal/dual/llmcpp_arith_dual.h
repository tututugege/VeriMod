// Dual-mode arithmetic, FP, and decoder library for SonicBOOM v3 (Fast Mode vs Formal Mode).
//   - Fast Mode (default): exact C++ 64x64 multiply + Spike SoftFloat (fp_soft.h) + HardFloat
//     special-case bits + jump-table boom_decode.
//   - Formal Mode (-DLLMCPP_FORMAL_MODE or -DLLMCPP_FORMAL_ESBMC): exact 1-cycle Ackermannized
//     UFs shared with Yosys-lowered RTL (rtl_ALUExeUnit_1.h, rtl_FPUExeUnit.h) + branchless
//     boom_decode.
//
// Hardened against Codex audit M5: boom_decode unconditionally resets all decoded output fields
// on entry in BOTH modes so Fast and Formal are bit-identical even on dirty input MicroOp structs.
#pragma once
#include <cstdint>
#include "chisel_util.h"
#include "fp_rec_inline.h"
#include "boom_consts.h"

#if defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_CLANG_SMT)
// ============================================================================
// Formal Mode: Exact 1-cycle Ackermannized Uninterpreted Functions (ESBMC)
// Shared by both unit models (ALUExeUnit_1.h, FPUExeUnit.h) and rtl_<U>.h!
// ============================================================================
extern "C" {
  unsigned char nondet_uchar();
  unsigned short nondet_ushort();
  unsigned int nondet_uint();
  unsigned long long nondet_ullong();
  void __ESBMC_assume(bool);
}

namespace llmcpp_arith_detail {
using u64 = uint64_t;
using u128 = unsigned __int128;
static constexpr u128 kMask65 = (u128{1} << 65) - 1;

static inline u128 uf_nondet_u65() {
  u128 lo = nondet_ullong();
  u128 hi = nondet_uchar() & 1u;
  return lo | (hi << 64);
}

// --- ALUExeUnit_1 UF caches ---
struct UfMulCache {
  bool valid{};
  u64 a{}, b{};
  u128 r{};
};
struct UfI2f32Cache {
  bool valid_out{}, valid_exc{};
  u64 in_o{}, rm_o{}, s_o{}, r_o{};
  u64 in_e{}, rm_e{}, s_e{}, r_e{};
};
struct UfI2f64Cache {
  bool valid_out{}, valid_exc{};
  u64 in_o{}, rm_o{}, s_o{}; u128 r_o{};
  u64 in_e{}, rm_e{}, s_e{}, r_e{};
};
static inline UfMulCache g_uf_mul{};
static inline UfI2f32Cache g_uf_i2f32{};
static inline UfI2f64Cache g_uf_i2f64{};

// --- FPUExeUnit UF cache ---
struct UfFpuExeCache {
  bool d2s_v{};
  u64 d2s_tin{}, d2s_rm{}, d2s_out{}, d2s_exc{};
  u128 d2s_in{};

  bool ds_v{};
  u128 ds_a{}, ds_b{}, ds_out{};
  u64 ds_rm{}, ds_sq{}, ds_exc{};

  bool dfma_v{};
  u64 dfma_cmd{}, dfma_rm{}, dfma_exc{};
  u128 dfma_i1{}, dfma_i2{}, dfma_i3{}, dfma_out{};

  bool sfma_v{};
  u64 sfma_cmd{}, sfma_i1{}, sfma_i2{}, sfma_i3{}, sfma_rm{}, sfma_out{}, sfma_exc{};

  bool fpiu_v{};
  u64 fpiu_fmt{}, fpiu_ren2{}, fpiu_rm{}, fpiu_typ{}, fpiu_tout{}, fpiu_wf{}, fpiu_out{}, fpiu_exc{};
  u128 fpiu_i1{}, fpiu_i2{};

  bool fpmu_v{};
  u64 fpmu_ren2{}, fpmu_rm{}, fpmu_tout{}, fpmu_wf{}, fpmu_exc{};
  u128 fpmu_i1{}, fpmu_i2{}, fpmu_out{};
};
static inline UfFpuExeCache g_uf_fpu{};

static inline void uf_eval_d2s(u64 tin, u128 in, u64 rm, u64& out, u64& exc) {
  tin &= 1ull; in &= kMask65; rm &= 7ull;
  if (g_uf_fpu.d2s_v && g_uf_fpu.d2s_tin == tin && g_uf_fpu.d2s_in == in && g_uf_fpu.d2s_rm == rm) {
    out = g_uf_fpu.d2s_out; exc = g_uf_fpu.d2s_exc; return;
  }
  out = nondet_ullong() & 0x1ffffffffull;
  exc = nondet_uchar() & 0x1full;
  if (!g_uf_fpu.d2s_v) {
    g_uf_fpu.d2s_v = true; g_uf_fpu.d2s_tin = tin; g_uf_fpu.d2s_in = in; g_uf_fpu.d2s_rm = rm;
    g_uf_fpu.d2s_out = out; g_uf_fpu.d2s_exc = exc;
  }
}

static inline void uf_eval_ds(u128 a, u128 b, u64 rm, u64 sq, u128& out, u64& exc) {
  a &= kMask65; b &= kMask65; rm &= 7ull; sq &= 1ull;
  if (g_uf_fpu.ds_v && g_uf_fpu.ds_a == a && g_uf_fpu.ds_b == b && g_uf_fpu.ds_rm == rm && g_uf_fpu.ds_sq == sq) {
    out = g_uf_fpu.ds_out; exc = g_uf_fpu.ds_exc; return;
  }
  out = uf_nondet_u65();
  exc = nondet_uchar() & 0x1full;
  if (!g_uf_fpu.ds_v) {
    g_uf_fpu.ds_v = true; g_uf_fpu.ds_a = a; g_uf_fpu.ds_b = b; g_uf_fpu.ds_rm = rm; g_uf_fpu.ds_sq = sq;
    g_uf_fpu.ds_out = out; g_uf_fpu.ds_exc = exc;
  }
}

static inline void uf_eval_dfma(u64 cmd, u128 i1, u128 i2, u128 i3, u64 rm, u128& out, u64& exc) {
  cmd &= 3ull; i1 &= kMask65; i2 &= kMask65; i3 &= kMask65; rm &= 7ull;
  if (g_uf_fpu.dfma_v && g_uf_fpu.dfma_cmd == cmd && g_uf_fpu.dfma_i1 == i1 && g_uf_fpu.dfma_i2 == i2 && g_uf_fpu.dfma_i3 == i3 && g_uf_fpu.dfma_rm == rm) {
    out = g_uf_fpu.dfma_out; exc = g_uf_fpu.dfma_exc; return;
  }
  out = uf_nondet_u65();
  exc = nondet_uchar() & 0x1full;
  if (!g_uf_fpu.dfma_v) {
    g_uf_fpu.dfma_v = true; g_uf_fpu.dfma_cmd = cmd; g_uf_fpu.dfma_i1 = i1; g_uf_fpu.dfma_i2 = i2; g_uf_fpu.dfma_i3 = i3; g_uf_fpu.dfma_rm = rm;
    g_uf_fpu.dfma_out = out; g_uf_fpu.dfma_exc = exc;
  }
}

static inline void uf_eval_sfma(u64 cmd, u64 i1, u64 i2, u64 i3, u64 rm, u64& out, u64& exc) {
  cmd &= 3ull; i1 &= 0x1ffffffffull; i2 &= 0x1ffffffffull; i3 &= 0x1ffffffffull; rm &= 7ull;
  if (g_uf_fpu.sfma_v && g_uf_fpu.sfma_cmd == cmd && g_uf_fpu.sfma_i1 == i1 && g_uf_fpu.sfma_i2 == i2 && g_uf_fpu.sfma_i3 == i3 && g_uf_fpu.sfma_rm == rm) {
    out = g_uf_fpu.sfma_out; exc = g_uf_fpu.sfma_exc; return;
  }
  out = nondet_ullong() & 0x1ffffffffull;
  exc = nondet_uchar() & 0x1full;
  if (!g_uf_fpu.sfma_v) {
    g_uf_fpu.sfma_v = true; g_uf_fpu.sfma_cmd = cmd; g_uf_fpu.sfma_i1 = i1; g_uf_fpu.sfma_i2 = i2; g_uf_fpu.sfma_i3 = i3; g_uf_fpu.sfma_rm = rm;
    g_uf_fpu.sfma_out = out; g_uf_fpu.sfma_exc = exc;
  }
}

static inline void uf_eval_fpiu(u64 fmt, u128 i1, u128 i2, u64 ren2, u64 rm, u64 typ, u64 tout, u64 wf, u64& out, u64& exc) {
  fmt &= 1ull; i1 &= kMask65; i2 &= kMask65; ren2 &= 1ull; rm &= 7ull; typ &= 3ull; tout &= 1ull; wf &= 1ull;
  if (g_uf_fpu.fpiu_v && g_uf_fpu.fpiu_fmt == fmt && g_uf_fpu.fpiu_i1 == i1 && g_uf_fpu.fpiu_i2 == i2 &&
      g_uf_fpu.fpiu_ren2 == ren2 && g_uf_fpu.fpiu_rm == rm && g_uf_fpu.fpiu_typ == typ &&
      g_uf_fpu.fpiu_tout == tout && g_uf_fpu.fpiu_wf == wf) {
    out = g_uf_fpu.fpiu_out; exc = g_uf_fpu.fpiu_exc; return;
  }
  out = nondet_ullong();
  exc = nondet_uchar() & 0x1full;
  if (!g_uf_fpu.fpiu_v) {
    g_uf_fpu.fpiu_v = true; g_uf_fpu.fpiu_fmt = fmt; g_uf_fpu.fpiu_i1 = i1; g_uf_fpu.fpiu_i2 = i2;
    g_uf_fpu.fpiu_ren2 = ren2; g_uf_fpu.fpiu_rm = rm; g_uf_fpu.fpiu_typ = typ; g_uf_fpu.fpiu_tout = tout; g_uf_fpu.fpiu_wf = wf;
    g_uf_fpu.fpiu_out = out; g_uf_fpu.fpiu_exc = exc;
  }
}

static inline void uf_eval_fpmu(u128 i1, u128 i2, u64 ren2, u64 rm, u64 tout, u64 wf, u128& out, u64& exc) {
  i1 &= kMask65; i2 &= kMask65; ren2 &= 1ull; rm &= 7ull; tout &= 1ull; wf &= 1ull;
  if (g_uf_fpu.fpmu_v && g_uf_fpu.fpmu_i1 == i1 && g_uf_fpu.fpmu_i2 == i2 &&
      g_uf_fpu.fpmu_ren2 == ren2 && g_uf_fpu.fpmu_rm == rm && g_uf_fpu.fpmu_tout == tout && g_uf_fpu.fpmu_wf == wf) {
    out = g_uf_fpu.fpmu_out; exc = g_uf_fpu.fpmu_exc; return;
  }
  out = uf_nondet_u65();
  exc = nondet_uchar() & 0x1full;
  if (!g_uf_fpu.fpmu_v) {
    g_uf_fpu.fpmu_v = true; g_uf_fpu.fpmu_i1 = i1; g_uf_fpu.fpmu_i2 = i2;
    g_uf_fpu.fpmu_ren2 = ren2; g_uf_fpu.fpmu_rm = rm; g_uf_fpu.fpmu_tout = tout; g_uf_fpu.fpmu_wf = wf;
    g_uf_fpu.fpmu_out = out; g_uf_fpu.fpmu_exc = exc;
  }
}
}  // namespace llmcpp_arith_detail

#ifdef LLMCPP_CLANG_SMT
// Native SMT-LIB2 QF_UFBV declarations (zero manual Ackermannization caches needed!)
extern "C" {
  unsigned __int128 UF_native_umul64(uint64_t a, uint64_t b);
  uint64_t UF_native_i2f32_out(uint64_t in, uint64_t rm, uint64_t signedIn);
  uint64_t UF_native_i2f32_exc(uint64_t in, uint64_t rm, uint64_t signedIn);
  unsigned __int128 UF_native_i2f64_out(uint64_t in, uint64_t rm, uint64_t signedIn);
  uint64_t UF_native_i2f64_exc(uint64_t in, uint64_t rm, uint64_t signedIn);
  uint64_t UF_native_d2s_out(uint64_t tin, uint64_t in_lo, uint64_t in_hi, uint64_t rm);
  uint64_t UF_native_d2s_exc(uint64_t tin, uint64_t in_lo, uint64_t in_hi, uint64_t rm);
  unsigned __int128 UF_native_ds_out(uint64_t a_lo, uint64_t a_hi, uint64_t b_lo, uint64_t b_hi, uint64_t rm, uint64_t sq);
  uint64_t UF_native_ds_exc(uint64_t a_lo, uint64_t a_hi, uint64_t b_lo, uint64_t b_hi, uint64_t rm, uint64_t sq);
  unsigned __int128 UF_native_dfma_out(uint64_t cmd, uint64_t i1_lo, uint64_t i1_hi, uint64_t i2_lo, uint64_t i2_hi, uint64_t i3_lo, uint64_t i3_hi, uint64_t rm);
  uint64_t UF_native_dfma_exc(uint64_t cmd, uint64_t i1_lo, uint64_t i1_hi, uint64_t i2_lo, uint64_t i2_hi, uint64_t i3_lo, uint64_t i3_hi, uint64_t rm);
  uint64_t UF_native_sfma_out(uint64_t cmd, uint64_t i1, uint64_t i2, uint64_t i3, uint64_t rm);
  uint64_t UF_native_sfma_exc(uint64_t cmd, uint64_t i1, uint64_t i2, uint64_t i3, uint64_t rm);
  uint64_t UF_native_fpiu_out(uint64_t fmt, uint64_t i1_lo, uint64_t i1_hi, uint64_t i2_lo, uint64_t i2_hi, uint64_t ren2, uint64_t rm, uint64_t typ, uint64_t tout, uint64_t wf);
  uint64_t UF_native_fpiu_exc(uint64_t fmt, uint64_t i1_lo, uint64_t i1_hi, uint64_t i2_lo, uint64_t i2_hi, uint64_t ren2, uint64_t rm, uint64_t typ, uint64_t tout, uint64_t wf);
  unsigned __int128 UF_native_fpmu_out(uint64_t i1_lo, uint64_t i1_hi, uint64_t i2_lo, uint64_t i2_hi, uint64_t ren2, uint64_t rm, uint64_t tout, uint64_t wf);
  uint64_t UF_native_fpmu_exc(uint64_t i1_lo, uint64_t i1_hi, uint64_t i2_lo, uint64_t i2_hi, uint64_t ren2, uint64_t rm, uint64_t tout, uint64_t wf);
}
static inline void uf_reset_cycle() {}
static inline unsigned __int128 UF_umul64(uint64_t a, uint64_t b) { return UF_native_umul64(a, b); }
static inline uint64_t UF_INToRecFN_i64_e8_s24_io_out(uint64_t in, uint64_t rm, uint64_t signedIn) {
  return UF_native_i2f32_out(in, rm & 7ull, signedIn & 1ull) & 0x1ffffffffull;
}
static inline uint64_t UF_INToRecFN_i64_e8_s24_io_exceptionFlags(uint64_t in, uint64_t rm, uint64_t signedIn) {
  return UF_native_i2f32_exc(in, rm & 7ull, signedIn & 1ull) & 0x1full;
}
static inline unsigned __int128 UF_INToRecFN_i64_e11_s53_io_out(uint64_t in, uint64_t rm, uint64_t signedIn) {
  unsigned __int128 r = UF_native_i2f64_out(in, rm & 7ull, signedIn & 1ull) & llmcpp_arith_detail::kMask65;
  // Sound mathematical lemma: Int->FP conversion never produces NaN (exp[11:9] != 7).
  __ESBMC_assume(((r >> 61) & 7ull) != 7ull);
  return r;
}
static inline uint64_t UF_INToRecFN_i64_e11_s53_io_exceptionFlags(uint64_t in, uint64_t rm, uint64_t signedIn) {
  return UF_native_i2f64_exc(in, rm & 7ull, signedIn & 1ull) & 0x1full;
}
static inline uint64_t UF_RecFNToRecFN_io_out(uint64_t tin, unsigned __int128 in, uint64_t rm) {
  in &= llmcpp_arith_detail::kMask65;
  return UF_native_d2s_out(tin & 1ull, (uint64_t)in, (uint64_t)(in >> 64), rm & 7ull) & 0x1ffffffffull;
}
static inline uint64_t UF_RecFNToRecFN_io_exceptionFlags(uint64_t tin, unsigned __int128 in, uint64_t rm) {
  in &= llmcpp_arith_detail::kMask65;
  return UF_native_d2s_exc(tin & 1ull, (uint64_t)in, (uint64_t)(in >> 64), rm & 7ull) & 0x1full;
}
static inline unsigned __int128 UF_UF_DivSqrt64_out_data(unsigned __int128 a, unsigned __int128 b, uint64_t rm, uint64_t sq) {
  a &= llmcpp_arith_detail::kMask65; b &= llmcpp_arith_detail::kMask65;
  return UF_native_ds_out((uint64_t)a, (uint64_t)(a >> 64), (uint64_t)b, (uint64_t)(b >> 64), rm & 7ull, sq & 1ull) & llmcpp_arith_detail::kMask65;
}
static inline uint64_t UF_UF_DivSqrt64_out_exc(unsigned __int128 a, unsigned __int128 b, uint64_t rm, uint64_t sq) {
  a &= llmcpp_arith_detail::kMask65; b &= llmcpp_arith_detail::kMask65;
  return UF_native_ds_exc((uint64_t)a, (uint64_t)(a >> 64), (uint64_t)b, (uint64_t)(b >> 64), rm & 7ull, sq & 1ull) & 0x1full;
}
static inline unsigned __int128 UF_UF_FpuDfma_out_data(uint64_t cmd, unsigned __int128 i1, unsigned __int128 i2, unsigned __int128 i3, uint64_t rm) {
  i1 &= llmcpp_arith_detail::kMask65; i2 &= llmcpp_arith_detail::kMask65; i3 &= llmcpp_arith_detail::kMask65;
  return UF_native_dfma_out(cmd & 3ull, (uint64_t)i1, (uint64_t)(i1 >> 64), (uint64_t)i2, (uint64_t)(i2 >> 64), (uint64_t)i3, (uint64_t)(i3 >> 64), rm & 7ull) & llmcpp_arith_detail::kMask65;
}
static inline uint64_t UF_UF_FpuDfma_out_exc(uint64_t cmd, unsigned __int128 i1, unsigned __int128 i2, unsigned __int128 i3, uint64_t rm) {
  i1 &= llmcpp_arith_detail::kMask65; i2 &= llmcpp_arith_detail::kMask65; i3 &= llmcpp_arith_detail::kMask65;
  return UF_native_dfma_exc(cmd & 3ull, (uint64_t)i1, (uint64_t)(i1 >> 64), (uint64_t)i2, (uint64_t)(i2 >> 64), (uint64_t)i3, (uint64_t)(i3 >> 64), rm & 7ull) & 0x1full;
}
static inline uint64_t UF_UF_FpuSfma_out_data(uint64_t cmd, uint64_t i1, uint64_t i2, uint64_t i3, uint64_t rm) {
  return UF_native_sfma_out(cmd & 3ull, i1 & 0x1ffffffffull, i2 & 0x1ffffffffull, i3 & 0x1ffffffffull, rm & 7ull) & 0x1ffffffffull;
}
static inline uint64_t UF_UF_FpuSfma_out_exc(uint64_t cmd, uint64_t i1, uint64_t i2, uint64_t i3, uint64_t rm) {
  return UF_native_sfma_exc(cmd & 3ull, i1 & 0x1ffffffffull, i2 & 0x1ffffffffull, i3 & 0x1ffffffffull, rm & 7ull) & 0x1full;
}
static inline uint64_t UF_UF_FpuToInt_out_toint(uint64_t fmt, unsigned __int128 i1, unsigned __int128 i2, uint64_t ren2, uint64_t rm, uint64_t typ, uint64_t tout, uint64_t wf) {
  i1 &= llmcpp_arith_detail::kMask65; i2 &= llmcpp_arith_detail::kMask65;
  return UF_native_fpiu_out(fmt & 1ull, (uint64_t)i1, (uint64_t)(i1 >> 64), (uint64_t)i2, (uint64_t)(i2 >> 64), ren2 & 1ull, rm & 7ull, typ & 3ull, tout & 1ull, wf & 1ull);
}
static inline uint64_t UF_UF_FpuToInt_out_exc(uint64_t fmt, unsigned __int128 i1, unsigned __int128 i2, uint64_t ren2, uint64_t rm, uint64_t typ, uint64_t tout, uint64_t wf) {
  i1 &= llmcpp_arith_detail::kMask65; i2 &= llmcpp_arith_detail::kMask65;
  return UF_native_fpiu_exc(fmt & 1ull, (uint64_t)i1, (uint64_t)(i1 >> 64), (uint64_t)i2, (uint64_t)(i2 >> 64), ren2 & 1ull, rm & 7ull, typ & 3ull, tout & 1ull, wf & 1ull) & 0x1full;
}
static inline unsigned __int128 UF_UF_FpuToFp_out_data(unsigned __int128 i1, unsigned __int128 i2, uint64_t ren2, uint64_t rm, uint64_t tout, uint64_t wf) {
  i1 &= llmcpp_arith_detail::kMask65; i2 &= llmcpp_arith_detail::kMask65;
  return UF_native_fpmu_out((uint64_t)i1, (uint64_t)(i1 >> 64), (uint64_t)i2, (uint64_t)(i2 >> 64), ren2 & 1ull, rm & 7ull, tout & 1ull, wf & 1ull) & llmcpp_arith_detail::kMask65;
}
static inline uint64_t UF_UF_FpuToFp_out_exc(unsigned __int128 i1, unsigned __int128 i2, uint64_t ren2, uint64_t rm, uint64_t tout, uint64_t wf) {
  i1 &= llmcpp_arith_detail::kMask65; i2 &= llmcpp_arith_detail::kMask65;
  return UF_native_fpmu_exc((uint64_t)i1, (uint64_t)(i1 >> 64), (uint64_t)i2, (uint64_t)(i2 >> 64), ren2 & 1ull, rm & 7ull, tout & 1ull, wf & 1ull) & 0x1full;
}
#else
static inline void uf_reset_cycle() {
  llmcpp_arith_detail::g_uf_mul = llmcpp_arith_detail::UfMulCache{};
  llmcpp_arith_detail::g_uf_i2f32 = llmcpp_arith_detail::UfI2f32Cache{};
  llmcpp_arith_detail::g_uf_i2f64 = llmcpp_arith_detail::UfI2f64Cache{};
  llmcpp_arith_detail::g_uf_fpu.d2s_v = false;
  llmcpp_arith_detail::g_uf_fpu.ds_v = false;
  llmcpp_arith_detail::g_uf_fpu.dfma_v = false;
  llmcpp_arith_detail::g_uf_fpu.sfma_v = false;
  llmcpp_arith_detail::g_uf_fpu.fpiu_v = false;
  llmcpp_arith_detail::g_uf_fpu.fpmu_v = false;
}

// Global UF entry points called by Yosys-lowered RTL (rtl_ALUExeUnit_1.h, rtl_FPUExeUnit.h)
static inline unsigned __int128 UF_umul64(uint64_t a, uint64_t b) {
  auto& c = llmcpp_arith_detail::g_uf_mul;
  if (c.valid && c.a == a && c.b == b) return c.r;
  unsigned __int128 r = ((unsigned __int128)nondet_ullong() << 64) | (unsigned __int128)nondet_ullong();
  if (!c.valid) { c.valid = true; c.a = a; c.b = b; c.r = r; }
  return r;
}
static inline uint64_t UF_INToRecFN_i64_e8_s24_io_out(uint64_t in, uint64_t rm, uint64_t signedIn) {
  auto& c = llmcpp_arith_detail::g_uf_i2f32;
  if (c.valid_out && c.in_o == in && c.rm_o == rm && c.s_o == signedIn) return c.r_o;
  uint64_t r = nondet_ullong() & 0x1ffffffffull;
  if (!c.valid_out) { c.valid_out = true; c.in_o = in; c.rm_o = rm; c.s_o = signedIn; c.r_o = r; }
  return r;
}
static inline uint64_t UF_INToRecFN_i64_e8_s24_io_exceptionFlags(uint64_t in, uint64_t rm, uint64_t signedIn) {
  auto& c = llmcpp_arith_detail::g_uf_i2f32;
  if (c.valid_exc && c.in_e == in && c.rm_e == rm && c.s_e == signedIn) return c.r_e;
  uint64_t r = nondet_uchar() & 0x1fu;
  if (!c.valid_exc) { c.valid_exc = true; c.in_e = in; c.rm_e = rm; c.s_e = signedIn; c.r_e = r; }
  return r;
}
static inline unsigned __int128 UF_INToRecFN_i64_e11_s53_io_out(uint64_t in, uint64_t rm, uint64_t signedIn) {
  auto& c = llmcpp_arith_detail::g_uf_i2f64;
  if (c.valid_out && c.in_o == in && c.rm_o == rm && c.s_o == signedIn) return c.r_o;
  unsigned __int128 r = ((unsigned __int128)(nondet_uchar() & 1u) << 64) | (unsigned __int128)nondet_ullong();
  // Sound mathematical lemma: Int->FP conversion never produces NaN (exp[11:9] != 7).
  __ESBMC_assume(((r >> 61) & 7ull) != 7ull);
  if (!c.valid_out) { c.valid_out = true; c.in_o = in; c.rm_o = rm; c.s_o = signedIn; c.r_o = r; }
  return r;
}
static inline uint64_t UF_INToRecFN_i64_e11_s53_io_exceptionFlags(uint64_t in, uint64_t rm, uint64_t signedIn) {
  auto& c = llmcpp_arith_detail::g_uf_i2f64;
  if (c.valid_exc && c.in_e == in && c.rm_e == rm && c.s_e == signedIn) return c.r_e;
  uint64_t r = nondet_uchar() & 0x1fu;
  if (!c.valid_exc) { c.valid_exc = true; c.in_e = in; c.rm_e = rm; c.s_e = signedIn; c.r_e = r; }
  return r;
}

static inline uint64_t UF_RecFNToRecFN_io_out(uint64_t tin, unsigned __int128 in, uint64_t rm) {
  uint64_t o, e; llmcpp_arith_detail::uf_eval_d2s(tin, in, rm, o, e); return o;
}
static inline uint64_t UF_RecFNToRecFN_io_exceptionFlags(uint64_t tin, unsigned __int128 in, uint64_t rm) {
  uint64_t o, e; llmcpp_arith_detail::uf_eval_d2s(tin, in, rm, o, e); return e;
}
static inline unsigned __int128 UF_UF_DivSqrt64_out_data(unsigned __int128 a, unsigned __int128 b, uint64_t rm, uint64_t sq) {
  unsigned __int128 o; uint64_t e; llmcpp_arith_detail::uf_eval_ds(a, b, rm, sq, o, e); return o;
}
static inline uint64_t UF_UF_DivSqrt64_out_exc(unsigned __int128 a, unsigned __int128 b, uint64_t rm, uint64_t sq) {
  unsigned __int128 o; uint64_t e; llmcpp_arith_detail::uf_eval_ds(a, b, rm, sq, o, e); return e;
}
static inline unsigned __int128 UF_UF_FpuDfma_out_data(uint64_t cmd, unsigned __int128 i1, unsigned __int128 i2, unsigned __int128 i3, uint64_t rm) {
  unsigned __int128 o; uint64_t e; llmcpp_arith_detail::uf_eval_dfma(cmd, i1, i2, i3, rm, o, e); return o;
}
static inline uint64_t UF_UF_FpuDfma_out_exc(uint64_t cmd, unsigned __int128 i1, unsigned __int128 i2, unsigned __int128 i3, uint64_t rm) {
  unsigned __int128 o; uint64_t e; llmcpp_arith_detail::uf_eval_dfma(cmd, i1, i2, i3, rm, o, e); return e;
}
static inline uint64_t UF_UF_FpuSfma_out_data(uint64_t cmd, uint64_t i1, uint64_t i2, uint64_t i3, uint64_t rm) {
  uint64_t o, e; llmcpp_arith_detail::uf_eval_sfma(cmd, i1, i2, i3, rm, o, e); return o;
}
static inline uint64_t UF_UF_FpuSfma_out_exc(uint64_t cmd, uint64_t i1, uint64_t i2, uint64_t i3, uint64_t rm) {
  uint64_t o, e; llmcpp_arith_detail::uf_eval_sfma(cmd, i1, i2, i3, rm, o, e); return e;
}
static inline uint64_t UF_UF_FpuToInt_out_toint(uint64_t fmt, unsigned __int128 i1, unsigned __int128 i2, uint64_t ren2, uint64_t rm, uint64_t typ, uint64_t tout, uint64_t wf) {
  uint64_t o, e; llmcpp_arith_detail::uf_eval_fpiu(fmt, i1, i2, ren2, rm, typ, tout, wf, o, e); return o;
}
static inline uint64_t UF_UF_FpuToInt_out_exc(uint64_t fmt, unsigned __int128 i1, unsigned __int128 i2, uint64_t ren2, uint64_t rm, uint64_t typ, uint64_t tout, uint64_t wf) {
  uint64_t o, e; llmcpp_arith_detail::uf_eval_fpiu(fmt, i1, i2, ren2, rm, typ, tout, wf, o, e); return e;
}
static inline unsigned __int128 UF_UF_FpuToFp_out_data(unsigned __int128 i1, unsigned __int128 i2, uint64_t ren2, uint64_t rm, uint64_t tout, uint64_t wf) {
  unsigned __int128 o; uint64_t e; llmcpp_arith_detail::uf_eval_fpmu(i1, i2, ren2, rm, tout, wf, o, e); return o;
}
static inline uint64_t UF_UF_FpuToFp_out_exc(unsigned __int128 i1, unsigned __int128 i2, uint64_t ren2, uint64_t rm, uint64_t tout, uint64_t wf) {
  unsigned __int128 o; uint64_t e; llmcpp_arith_detail::uf_eval_fpmu(i1, i2, ren2, rm, tout, wf, o, e); return e;
}
#endif  // LLMCPP_CLANG_SMT
#else
#include "fp_soft.h"
#endif

namespace llmcpp_arith {

using u128 = unsigned __int128;
struct Res64 { uint64_t data; uint8_t flags; };
struct Res128 { u128 data; uint8_t flags; };

// Concrete loop-free recoded -> IEEE-754 converters (exact match to HardFloat fNFromRecFN).
static inline uint32_t rec33_to_f32_inline(uint64_t rec) {
  uint32_t sign = (uint32_t)((rec >> 32) & 1u);
  uint32_t exp = (uint32_t)((rec >> 23) & 0x1ffu);
  uint32_t fract = (uint32_t)(rec & 0x7fffffu);
  uint32_t top3 = exp >> 6;
  if (top3 == 0) return sign << 31;
  if (top3 == 6) return (sign << 31) | (0xffu << 23);
  if (top3 == 7) return (sign << 31) | (0xffu << 23) | fract;
  if (exp < 0x82u) {
    uint32_t denormShift = 0x82u - exp;
    uint32_t fullSig = 0x800000u | fract;
    uint32_t f = (denormShift < 24u) ? (fullSig >> denormShift) : 0u;
    return (sign << 31) | (f & 0x7fffffu);
  }
  uint32_t ieeeExp = (exp - 0x81u) & 0xffu;
  return (sign << 31) | (ieeeExp << 23) | fract;
}

static inline uint64_t rec65_to_f64_inline(u128 rec) {
  uint64_t sign = (uint64_t)((rec >> 64) & 1u);
  uint32_t exp = (uint32_t)((rec >> 52) & 0xfffu);
  uint64_t fract = (uint64_t)(rec & 0xfffffffffffffull);
  uint32_t top3 = exp >> 9;
  if (top3 == 0) return sign << 63;
  if (top3 == 6) return (sign << 63) | (0x7ffull << 52);
  if (top3 == 7) return (sign << 63) | (0x7ffull << 52) | fract;
  if (exp < 0x402u) {
    uint32_t denormShift = 0x402u - exp;
    uint64_t fullSig = (1ull << 52) | fract;
    uint64_t f = (denormShift < 53u) ? (fullSig >> denormShift) : 0ull;
    return (sign << 63) | (f & 0xfffffffffffffull);
  }
  uint64_t ieeeExp = (uint64_t)((exp - 0x401u) & 0x7ffu);
  return (sign << 63) | (ieeeExp << 52) | fract;
}

static inline u128 sanitizeNaN(u128 rec) {
  return (((unsigned)((rec >> 52) & 0xfffu)) >> 9) == 7u ? (rec & ~u128{0x1010000000000000ull}) : rec;
}

// ============================================================================
// ALUExeUnit_1 dual-mode kernels: 64x64 multiply & IntToFP
// ============================================================================
static inline u128 umul64(uint64_t a, uint64_t b) {
#if defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_CLANG_SMT)
  return UF_umul64(a, b);
#else
  return (u128)a * (u128)b;
#endif
}

static inline Res128 int_to_rec65(uint64_t input, uint8_t rm, bool is_unsigned) {
#if defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_CLANG_SMT)
  const uint64_t signed_in = is_unsigned ? 0ull : 1ull;
  const u128 data = UF_INToRecFN_i64_e11_s53_io_out(input, rm, signed_in);
  const uint8_t flags = (uint8_t)UF_INToRecFN_i64_e11_s53_io_exceptionFlags(input, rm, signed_in);
  return {data, flags};
#else
  const unsigned soft_rm = rm <= 4u ? rm : 1u;
  const bool round_odd = rm == 6u;
  const auto res = is_unsigned ? llmcpp_fp::ui64_to_f64(input, soft_rm)
                               : llmcpp_fp::i64_to_f64((int64_t)input, soft_rm);
  const u128 data = input ? llmcpp_fp::f64_to_rec65(res.v | (round_odd && res.flags)) : 0;
  return {data, res.flags};
#endif
}

static inline Res64 int_to_rec33(uint64_t input, uint8_t rm, bool is_unsigned) {
#if defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_CLANG_SMT)
  const uint64_t signed_in = is_unsigned ? 0ull : 1ull;
  const uint64_t data = UF_INToRecFN_i64_e8_s24_io_out(input, rm, signed_in);
  const uint8_t flags = (uint8_t)UF_INToRecFN_i64_e8_s24_io_exceptionFlags(input, rm, signed_in);
  return {data, flags};
#else
  const unsigned soft_rm = rm <= 4u ? rm : 1u;
  const bool round_odd = rm == 6u;
  const auto res = is_unsigned ? llmcpp_fp::ui64_to_f32(input, soft_rm)
                               : llmcpp_fp::i64_to_f32((int64_t)input, soft_rm);
  const uint64_t data = input ? llmcpp_fp::f32_to_rec33(res.v | (round_odd && res.flags)) : 0;
  return {data, res.flags};
#endif
}

// ============================================================================
// FPUExeUnit dual-mode kernels: narrow, toInt, toFP, sfma, dfma, divsqrt
// ============================================================================
#if !defined(LLMCPP_FORMAL_MODE) && !defined(LLMCPP_FORMAL_ESBMC) && !defined(LLMCPP_CLANG_SMT)
namespace fast_fpu {
static constexpr u128 kSignD = u128{1} << 64;
static constexpr uint64_t kSignS = 1ull << 32;
static constexpr u128 kQNaND = 0xe008000000000000ull;

static inline unsigned expD(u128 rec) { return (unsigned)((rec >> 52) & 0xfffu); }
static inline unsigned expS(uint64_t rec) { return (unsigned)((rec >> 23) & 0x1ffu); }
static inline uint64_t unswizzle(u128 rec) {
  return (uint64_t)(((rec & (1ull << 31)) << 1) | ((rec >> 21) & (1ull << 31)) |
                    (rec & chisel::low_mask(31)));
}
static inline uint64_t unsafeNarrow(u128 rec) {
  unsigned exponent = expD(rec), code = exponent >> 9;
  unsigned converted = (exponent - 1792u) & 511u;
  if (code == 0 || code >= 6) converted = (code << 6) | (converted & 63u);
  return ((rec & kSignD) ? kSignS : 0ull) | (uint64_t{converted} << 23) |
         (uint64_t)((rec >> 29) & chisel::low_mask(23));
}
static inline uint64_t ieee(u128 rec) {
  uint64_t data = rec65_to_f64_inline(rec);
  if ((expD(rec) >> 9) == 7u)
    data = (data & ~chisel::low_mask(32)) | rec33_to_f32_inline(unswizzle(rec));
  return data;
}

template<unsigned Sig, unsigned Exp>
static inline u128 fmaSpecial(u128 rec, u128 lhs, u128 rhs, u128 addend, bool subMags, unsigned rm) {
  constexpr unsigned fracBits = Sig - 1;
  constexpr unsigned sigTop = 2 * Sig + 2;
  constexpr unsigned codeShift = Exp - 2;
  constexpr unsigned expMask = (2u << Exp) - 1;
  constexpr unsigned payloadMask = (1u << codeShift) - 1;
  constexpr auto fracMask = chisel::low_mask(fracBits);
  constexpr u128 sign = u128{1} << (Sig + Exp);
  unsigned code = (unsigned)((rec >> (fracBits + codeShift)) & 7u);
  if (code != 0 && code < 6) return rec;
  int expA = (int)((lhs >> fracBits) & expMask);
  int expB = (int)((rhs >> fracBits) & expMask);
  int expC = (int)((addend >> fracBits) & expMask);
  auto sigOf = [&](u128 operand, int exponent) {
    return (operand & fracMask) | ((exponent >> codeShift) ? (u128{1} << fracBits) : u128{0});
  };
  u128 sigA = sigOf(lhs, expA), sigB = sigOf(rhs, expB), sigC = sigOf(addend, expC);
  int prodExp = expA + expB - ((1 << Exp) - 3);
  int align = prodExp + (int)Sig - expC;
  int exponent;
  u128 magnitude;
  unsigned point = sigTop;
  if ((expC >> codeShift) && (!(expA >> codeShift) || !(expB >> codeShift) || align <= (int)Sig)) {
    exponent = expC;
    magnitude = sigC << (point - fracBits);
    if ((expA >> codeShift) && (expB >> codeShift)) {
      u128 product = sigA * sigB;
      int shift = prodExp - expC + (int)point - 2 * (int)fracBits;
      u128 aligned = shift >= 0 ? (product << shift) : shift > -128 ? (product >> -shift) : u128{0};
      magnitude = subMags ? (magnitude - aligned) : (magnitude + aligned);
    }
    if (magnitude && magnitude < (u128{1} << point)) { --exponent; magnitude <<= 1; }
  } else {
    u128 product = (sigA * sigB) << 1;
    if (!(expA >> codeShift) || !(expB >> codeShift) || align < 0) align = 0;
    int shift = (int)(sigTop + 1) - align;
    u128 aligned = 0;
    if (shift >= 0) aligned = sigC << shift;
    else if (shift <= -128) aligned = sigC != 0;
    else {
      aligned = sigC >> -shift;
      aligned |= (sigC != (aligned << -shift));
    }
    magnitude = !subMags ? (product + aligned) : (product >= aligned ? (product - aligned) : (aligned - product));
    unsigned norm = Sig + 1;
    if (magnitude) {
      uint64_t high = (uint64_t)(magnitude >> 64), low = (uint64_t)magnitude;
      unsigned top = high ? (127u - (unsigned)__builtin_clzll(high)) : (63u - (unsigned)__builtin_clzll(low));
      norm = top >= sigTop ? 0u : (sigTop - top + 1u) / 2u;
    }
    magnitude <<= 2 * norm;
    exponent = prodExp - 2 * (int)norm;
  }
  int rawExponent = exponent;
  if (magnitude >> (point + 1)) { ++exponent; ++point; }
  unsigned discarded = point - fracBits;
  if (rawExponent > (int)expMask && ((unsigned)rawExponent & expMask) < (1u << (Exp - 1)) + 3u - fracBits)
    discarded += Sig;
  if (code == 0 && exponent < (int)((1u << (Exp - 1)) + 3u) - (int)fracBits)
    discarded += (unsigned)((int)((1u << (Exp - 1)) + 3u) - (int)fracBits - exponent);
  u128 rounded = 0;
  if (discarded < 128u) {
    u128 unit = u128{1} << discarded;
    u128 tail = magnitude & (unit - 1);
    rounded = magnitude >> discarded;
    bool up = rm == 2u ? bool(rec & sign) : (rm == 3u && !(rec & sign));
    if ((rm == 0u || rm == 4u) && (tail > unit / 2 || (tail == unit / 2 && (rm == 4u || (rounded & 1))))) ++rounded;
    else if (up && tail) ++rounded;
    if (discarded > point - fracBits) rounded <<= discarded - (point - fracBits);
    if (rounded >> Sig) { ++exponent; rounded >>= 1; }
  }
  unsigned encoded = (code << codeShift) | ((unsigned)exponent & payloadMask);
  u128 fraction = code == 7u ? (u128{1} << (fracBits - 1)) : code == 6u ? (rounded & fracMask) : u128{0};
  return (rec & sign) | (u128{encoded} << fracBits) | fraction;
}
}  // namespace fast_fpu
#endif

static inline Res128 fpu_narrow(u128 rec, unsigned rm) {
#if defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_CLANG_SMT)
  uint64_t out = UF_RecFNToRecFN_io_out(0ull, rec, rm);
  uint8_t fl = (uint8_t)(UF_RecFNToRecFN_io_exceptionFlags(0ull, rec, rm) & 0x1fu);
  return {u128{out}, fl};
#else
  using namespace llmcpp_fp;
  using namespace fast_fpu;
  if (!(rec & ~kSignD)) return {(rec & kSignD) ? u128{kSignS} : u128{0}, 0};
  auto cvt = f64_to_f32(rec65_to_f64_inline(rec), (uint8_t)rm);
  uint64_t out = f32_to_rec33_inline(cvt.v);
  unsigned code = expS(out) >> 6;
  if (code == 0 || code >= 6) {
    int exponent = (int)expD(rec) - 1792;
    unsigned inputCode = expD(rec) >> 9;
    uint64_t frac = (uint64_t)(rec & chisel::low_mask(52));
    uint64_t tail = frac & chisel::low_mask(29);
    uint64_t upper = frac >> 29;
    bool up = rm == 2u ? bool(rec & kSignD) : (rm == 3u && !(rec & kSignD));
    if ((rm == 0u || rm == 4u) && (tail > (1u << 28) || (tail == (1u << 28) && (rm == 4u || (upper & 1))))) ++upper;
    else if (up && tail) ++upper;
    if (code >= 6 && (upper >> 23)) ++exponent;
    out |= uint64_t((unsigned)exponent & 63u) << 23;
    if (code == 6 && inputCode != 0) out |= upper & chisel::low_mask(23);
  }
  return {u128{out}, cvt.flags};
#endif
}

static inline Res128 fpu_to_int(bool fmt0, u128 in1, u128 in2, bool ren2, unsigned rm, unsigned typ, bool typeTagOut0, bool wflags) {
#if defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_CLANG_SMT)
  uint64_t data = UF_UF_FpuToInt_out_toint(fmt0 ? 1ull : 0ull, in1, in2, ren2 ? 1ull : 0ull, rm, typ, typeTagOut0 ? 1ull : 0ull, wflags ? 1ull : 0ull);
  uint8_t flags = (uint8_t)(UF_UF_FpuToInt_out_exc(fmt0 ? 1ull : 0ull, in1, in2, ren2 ? 1ull : 0ull, rm, typ, typeTagOut0 ? 1ull : 0ull, wflags ? 1ull : 0ull) & 0x1fu);
  return {u128{data}, flags};
#else
  using namespace llmcpp_fp;
  using namespace fast_fpu;
  uint64_t operand = rec65_to_f64_inline(in1);
  if (ren2) {
    uint64_t rhs = rec65_to_f64_inline(in2);
    auto eq = (rm & 1u) ? ResBool{} : f64_eq(operand, rhs);
    auto lt = (rm & 2u) ? ResBool{} : f64_lt(operand, rhs);
    return {u128{eq.v || lt.v}, uint8_t(eq.flags | lt.flags)};
  }
  if (wflags) {
    auto cvt = typ == 0u ? f64_to_i32(operand, (uint8_t)rm) : typ == 1u ? f64_to_ui32(operand, (uint8_t)rm) :
               typ == 2u ? f64_to_i64(operand, (uint8_t)rm) : f64_to_ui64(operand, (uint8_t)rm);
    return {u128{cvt.v}, cvt.flags};
  }
  if (rm & 1u) {
    return {u128{!typeTagOut0 ? f32_classify(rec33_to_f32_inline(unsafeNarrow(in1))) : f64_classify(operand)}, 0};
  }
  uint64_t data = ieee(in1);
  if (!fmt0) {
    data &= chisel::low_mask(32);
    if (chisel::bit(data, 31)) data |= ~chisel::low_mask(32);
  }
  return {u128{data}, 0};
#endif
}

static inline Res128 fpu_to_fp(u128 a, u128 b, bool ren2, unsigned rm, bool outDouble, bool wflags) {
#if defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_CLANG_SMT)
  u128 data = UF_UF_FpuToFp_out_data(a, b, ren2 ? 1ull : 0ull, rm, outDouble ? 1ull : 0ull, wflags ? 1ull : 0ull);
  uint8_t flags = (uint8_t)(UF_UF_FpuToFp_out_exc(a, b, ren2 ? 1ull : 0ull, rm, outDouble ? 1ull : 0ull, wflags ? 1ull : 0ull) & 0x1fu);
  if (!outDouble) data &= ((u128{1} << 33) - 1);
  return {data, flags};
#else
  using namespace llmcpp_fp;
  using namespace fast_fpu;
  bool nanA = (expD(a) >> 9) == 7u, nanB = (expD(b) >> 9) == 7u;
  bool snanA = nanA && !(a & (u128{1} << 51));
  bool snanB = nanB && !(b & (u128{1} << 51));
  if (!ren2 && wflags && !outDouble) return fpu_narrow(a, rm);
  if (!ren2 && wflags && outDouble) return {nanA ? kQNaND : a, uint8_t(snanA ? 16 : 0)};
  uint8_t flags = 0;
  if (wflags) {
    bool lt = ((a & kSignD) && !(b & kSignD)) || f64_lt(rec65_to_f64_inline(a), rec65_to_f64_inline(b)).v;
    bool lhs = nanB || (bool(rm & 1u) != lt && !nanA);
    a = (nanA && nanB) ? kQNaND : lhs ? a : b;
    flags = (snanA || snanB) ? 16 : 0;
  } else {
    u128 sign = (rm & 2u) ? (a ^ b) : (rm & 1u) ? ~b : b;
    a = (a & ~kSignD) | (sign & kSignD);
  }
  return {outDouble ? a : u128{unsafeNarrow(a)}, flags};
#endif
}

static inline Res128 fpu_sfma(unsigned fmaCmd, uint64_t a, uint64_t b, uint64_t c, unsigned rm) {
#if defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_CLANG_SMT)
  uint64_t data = UF_UF_FpuSfma_out_data(fmaCmd, a, b, c, rm);
  uint8_t flags = (uint8_t)(UF_UF_FpuSfma_out_exc(fmaCmd, a, b, c, rm) & 0x1fu);
  return {u128{data}, flags};
#else
  using namespace llmcpp_fp;
  using namespace fast_fpu;
  const bool negProd = (fmaCmd >> 1) & 1u;
  const bool negAddend = fmaCmd & 1u;
  uint32_t lhs = rec33_to_f32_inline(a);
  uint32_t rhs = rec33_to_f32_inline(b);
  uint32_t addend = rec33_to_f32_inline(c);
  auto res = f32_fma(lhs ^ (negProd ? 0x80000000u : 0u), rhs, addend ^ (negAddend ? 0x80000000u : 0u), (uint8_t)rm);
  bool subMags = bool((a ^ b ^ c) & kSignS) != (negProd ^ negAddend);
  return {fmaSpecial<24, 8>(f32_to_rec33_inline(res.v), a, b, c, subMags, rm), res.flags};
#endif
}

static inline Res128 fpu_dfma(unsigned fmaCmd, u128 a, u128 b, u128 c, unsigned rm) {
#if defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_CLANG_SMT)
  u128 data = UF_UF_FpuDfma_out_data(fmaCmd, a, b, c, rm);
  uint8_t flags = (uint8_t)(UF_UF_FpuDfma_out_exc(fmaCmd, a, b, c, rm) & 0x1fu);
  return {sanitizeNaN(data), flags};
#else
  using namespace llmcpp_fp;
  using namespace fast_fpu;
  const bool negProd = (fmaCmd >> 1) & 1u;
  const bool negAddend = fmaCmd & 1u;
  uint64_t lhs = rec65_to_f64_inline(a);
  uint64_t rhs = rec65_to_f64_inline(b);
  uint64_t addend = rec65_to_f64_inline(c);
  auto res = f64_fma(lhs ^ (negProd ? (1ull << 63) : 0ull), rhs, addend ^ (negAddend ? (1ull << 63) : 0ull), (uint8_t)rm);
  bool subMags = bool((a ^ b ^ c) & kSignD) != (negProd ^ negAddend);
  return {sanitizeNaN(fmaSpecial<53, 11>(f64_to_rec65_inline(res.v), a, b, c, subMags, rm)), res.flags};
#endif
}

static inline Res128 fpu_divsqrt(u128 in1, u128 in2, unsigned rm, bool is_sqrt, bool normal,
                                 int q_exp_PC, unsigned q_exp_adjust, bool q_last_sqrt, uint64_t q_fraction,
                                 int& d_exp_PC, unsigned& d_exp_adjust, bool& d_last_sqrt, uint64_t& d_fraction) {
#if defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_CLANG_SMT)
  (void)normal; (void)q_exp_PC; (void)q_exp_adjust; (void)q_last_sqrt; (void)q_fraction;
  (void)d_exp_PC; (void)d_exp_adjust; (void)d_fraction;
  u128 b_op = is_sqrt ? in1 : in2;
  u128 raw_res = UF_UF_DivSqrt64_out_data(in1, b_op, rm, is_sqrt ? 1ull : 0ull);
  uint8_t exc = (uint8_t)(UF_UF_DivSqrt64_out_exc(in1, b_op, rm, is_sqrt ? 1ull : 0ull) & 0x1fu);
  d_last_sqrt = is_sqrt;
  return {sanitizeNaN(raw_res), exc};
#else
  using namespace llmcpp_fp;
  using namespace fast_fpu;
  uint64_t lhs = rec65_to_f64_inline(in1);
  auto res = is_sqrt ? f64_sqrt(lhs, (uint8_t)rm) : f64_div(lhs, rec65_to_f64_inline(in2), (uint8_t)rm);
  u128 rec = f64_to_rec65_inline(res.v);
  if (normal) {
    int expA = (int)expD(in1), expB = (int)expD(in2);
    int quotientExp = expA - expB + 2047;
    if (quotientExp > 0xdff) quotientExp = 0xc00 | (quotientExp & 511);
    d_exp_PC = is_sqrt ? expA : quotientExp;
    d_last_sqrt = is_sqrt;
    int base = is_sqrt ? (expA / 2 + 1024) : quotientExp;
    unsigned code = expD(rec) >> 9;
    d_exp_adjust = (code != 0 && code < 6) ? (unsigned)((int)expD(rec) - base) : 0u;
    d_fraction = (uint64_t)(rec & chisel::low_mask(52));
  } else {
    int base = is_sqrt ? ((q_exp_PC >> 1) + 1024) : q_exp_PC;
    unsigned code = expD(rec) >> 9;
    unsigned adjust = q_exp_adjust + (q_last_sqrt ? 1u : 0u) - (is_sqrt ? 1u : 0u);
    rec |= u128{(unsigned)(base + (int)adjust) & 511u} << 52;
    if (code == 6u) rec |= q_fraction;
  }
  return {sanitizeNaN(rec), res.flags};
#endif
}

// ============================================================================
// BoomCore_glue dual-mode instruction decoder:
//   - Fast Mode: jump-table switch(opcode) (zero wasted work across opcode classes)
//   - Formal Mode: 100% branchless logic (instant ESBMC symex)
//   - Both modes unconditionally clear all decoded output fields first so they are
//     bit-for-bit identical even when invoked on a non-zeroed MicroOp.
// ============================================================================
template <class MicroOp>
static inline void boom_decode(MicroOp& _uop, bool interrupt, uint64_t interrupt_cause) {
  using namespace boom;
  enum : unsigned {
    FU_ALU = 1, FU_JMP = 2, FU_MEM = 4, FU_MUL = 8,
    FU_DIV = 16, FU_CSR = 32, FU_FPU = 64, FU_FDV = 128, FU_I2F = 256, FU_F2I = 512,
    CSR_N = 0, CSR_R = 2, CSR_I = 4, CSR_W = 5, CSR_S = 6, CSR_C = 7,
    M_XRD = 0, M_XWR = 1, M_XLR = 6, M_SFENCE = 20
  };
  // Clear all decoded output fields unconditionally (Codex M5 fix).
  _uop.uopc = 0; _uop.fu_code = 0; _uop.mem_cmd = 0; _uop.ctrl_csr_cmd = 0;
  _uop.uses_ldq = false; _uop.uses_stq = false;
  _uop.fp_val = false; _uop.fp_single = false; _uop.frs3_en = false;
  _uop.bypassable = false;
  _uop.is_br = false; _uop.is_jal = false; _uop.is_jalr = false;
  _uop.is_fence = false; _uop.is_fencei = false; _uop.is_amo = false;
  _uop.is_sys_pc2epc = false; _uop.is_unique = false; _uop.flush_on_commit = false;

#if defined(LLMCPP_FORMAL_MODE) || defined(LLMCPP_FORMAL_ESBMC) || defined(LLMCPP_CLANG_SMT)
  const uint32_t inst = _uop.inst;
  const unsigned opcode = inst & 127u, funct3 = (inst >> 12) & 7u, funct7 = inst >> 25;
  const unsigned fmt = funct7 & 3u, f5 = funct7 >> 2;
  const bool word = (opcode == 0x1bu) | (opcode == 0x3bu);
  const bool imm  = (opcode == 0x13u) | (opcode == 0x1bu);
  const uint8_t ldst = (inst >> 7) & 31u;
  const uint8_t lrs1 = (inst >> 15) & 31u;
  const uint8_t lrs2 = (inst >> 20) & 31u;
  const uint8_t lrs3 = inst >> 27;

  const bool c_ld_op = (opcode == 0x03u) | (opcode == 0x07u);
  const bool c_ld = c_ld_op & ((opcode == 0x03u) ? (funct3 != 7u) : ((funct3 == 2u) | (funct3 == 3u)));
  const bool ld_fp = (opcode == 0x07u);

  const bool c_st_op = (opcode == 0x23u) | (opcode == 0x27u);
  const bool c_st = c_st_op & ((opcode == 0x23u) ? (funct3 < 4u) : ((funct3 == 2u) | (funct3 == 3u)));
  const bool st_fp = (opcode == 0x27u);

  const bool c_alu_op = (opcode == 0x13u) | (opcode == 0x1bu) | (opcode == 0x33u) | (opcode == 0x3bu);
  const bool shift_imm = imm & ((funct3 == 1u) | (funct3 == 5u));
  const unsigned upper = (shift_imm & !word) ? (funct7 & ~1u) : funct7;
  const bool is_md = (!imm) & (upper == 1u);
  const unsigned md_op = word
    ? (funct3==0u?uopMULW : funct3==4u?uopDIVW : funct3==5u?uopDIVUW : funct3==6u?uopREMW : funct3==7u?uopREMUW : 0u)
    : (funct3==0u?uopMUL : funct3==1u?uopMULH : funct3==2u?uopMULHSU : funct3==3u?uopMULHU :
       funct3==4u?uopDIV : funct3==5u?uopDIVU : funct3==6u?uopREM : uopREMU);
  const bool is_sub_sra = ((!imm) | shift_imm) & (upper == 0x20u) & ((funct3 == 5u) | ((!imm) & (funct3 == 0u)));
  const bool is_base = (imm & !shift_imm) | (upper == 0u);
  const unsigned sub_sra_op = (funct3 == 0u) ? (word ? uopSUBW : uopSUB) : (imm ? (word ? uopSRAIW : uopSRAI) : (word ? uopSRAW : uopSRA));
  const unsigned base_op = word
    ? (imm ? (funct3==0u?uopADDIW : funct3==1u?uopSLLIW : funct3==5u?uopSRLIW : 0u)
           : (funct3==0u?uopADDW  : funct3==1u?uopSLLW  : funct3==5u?uopSRLW  : 0u))
    : (imm ? (funct3==0u?uopADDI : funct3==1u?uopSLLI : funct3==2u?uopSLTI : funct3==3u?uopSLTIU :
              funct3==4u?uopXORI : funct3==5u?uopSRLI : funct3==6u?uopORI  : uopANDI)
           : (funct3==0u?uopADD  : funct3==1u?uopSLL  : funct3==2u?uopSLT  : funct3==3u?uopSLTU :
              funct3==4u?uopXOR  : funct3==5u?uopSRL  : funct3==6u?uopOR   : uopAND));
  const unsigned alu_op = is_md ? md_op : is_sub_sra ? sub_sra_op : is_base ? base_op : 0u;
  const bool c_alu = c_alu_op & (alu_op != 0u);

  const bool c_uj_op = (opcode == 0x37u) | (opcode == 0x17u) | (opcode == 0x6fu) | (opcode == 0x67u);
  const bool c_uj = c_uj_op & ((opcode != 0x67u) | (funct3 == 0u));

  const unsigned br_op = funct3==0u?uopBEQ : funct3==1u?uopBNE : funct3==4u?uopBLT : funct3==5u?uopBGE : funct3==6u?uopBLTU : funct3==7u?uopBGEU : 0u;
  const bool c_br = (opcode == 0x63u) & (br_op != 0u);

  const bool c_fn = (opcode == 0x0fu) & (funct3 <= 1u);

  const bool c_sys_csr = (opcode == 0x73u) & (funct3 != 0u) & (funct3 != 4u);
  const bool c_sys_sf  = (opcode == 0x73u) & (funct3 == 0u) & (funct7 == 9u) & (ldst == 0u);
  const bool c_sys_sp  = (opcode == 0x73u) & ((inst == 0x00000073u) | (inst == 0x00100073u) | (inst == 0x10200073u) |
                         (inst == 0x30200073u) | (inst == 0x7b200073u) | (inst == 0x10500073u));
  const bool c_sys = c_sys_csr | c_sys_sf | c_sys_sp;
  const unsigned csr_op = funct3==1u?uopCSRRW : funct3==2u?uopCSRRS : funct3==3u?uopCSRRC :
                          funct3==5u?uopCSRRWI : funct3==6u?uopCSRRSI : uopCSRRCI;

  const unsigned a5 = inst >> 27;
  const int amo_cmd = a5==0u?8 : a5==1u?4 : a5==2u?6 : a5==3u?7 : a5==4u?9 : a5==8u?10 : a5==12u?11 : a5==16u?12 : a5==20u?13 : a5==24u?14 : a5==28u?15 : -1;
  const bool c_amo = (opcode == 0x2fu) & ((funct3 == 2u) | (funct3 == 3u)) & (amo_cmd >= 0) & ((amo_cmd != (int)M_XLR) | (lrs2 == 0u));

  const bool c_fma_op = (opcode == 0x43u) | (opcode == 0x47u) | (opcode == 0x4bu) | (opcode == 0x4fu);
  const bool c_fp_op = (c_fma_op | (opcode == 0x53u)) & (fmt <= 1u);
  const unsigned fma_k = (opcode - 0x43u) >> 2;
  const unsigned fma_uop = fma_k==0u?(fmt?uopFMADD_D:uopFMADD_S) : fma_k==1u?(fmt?uopFMSUB_D:uopFMSUB_S) :
                           fma_k==2u?(fmt?uopFNMSUB_D:uopFNMSUB_S) : (fmt?uopFNMADD_D:uopFNMADD_S);
  const unsigned fp53_uop =
    (f5==0u) ? (fmt?uopFADD_D:uopFADD_S) :
    (f5==1u) ? (fmt?uopFSUB_D:uopFSUB_S) :
    (f5==2u) ? (fmt?uopFMUL_D:uopFMUL_S) :
    (f5==3u) ? (fmt?uopFDIV_D:uopFDIV_S) :
    (f5==4u && funct3<=2u) ? (fmt?uopFSGNJ_D:uopFSGNJ_S) :
    (f5==5u && funct3<=1u) ? (fmt?uopFMINMAX_D:uopFMINMAX_S) :
    (f5==8u && lrs2==(fmt^1u)) ? (fmt?uopFCVT_D_S:uopFCVT_S_D) :
    (f5==11u && lrs2==0u) ? (fmt?uopFSQRT_D:uopFSQRT_S) :
    (f5==20u && funct3<=2u) ? (fmt?uopCMPR_D:uopCMPR_S) :
    (f5==24u && lrs2<=3u) ? (fmt?uopFCVT_X_D:uopFCVT_X_S) :
    (f5==26u && lrs2<=3u) ? (fmt?uopFCVT_D_X:uopFCVT_S_X) :
    (f5==28u && lrs2==0u && funct3<=1u) ? (funct3?(fmt?uopFCLASS_D:uopFCLASS_S):(fmt?uopFMV_X_D:uopFMV_X_W)) :
    (f5==30u && lrs2==0u && funct3==0u) ? (fmt?uopFMV_D_X:uopFMV_W_X) : 0u;
  const unsigned fp_uop = c_fma_op ? fma_uop : fp53_uop;
  const bool c_fp = c_fp_op & (fp_uop != 0u);
  const unsigned fp_fu = c_fma_op ? FU_FPU :
    ((f5==3u || f5==11u) ? FU_FDV : (f5==20u || f5==24u || f5==28u) ? FU_F2I : (f5==26u || f5==30u) ? FU_I2F : FU_FPU);
  const unsigned fp_src1 = (!c_fma_op && (f5==26u || f5==30u)) ? RT_FIX : RT_FLT;
  const unsigned fp_src2 = (!c_fma_op && (f5==8u || f5==11u || f5==24u || f5==26u || f5==28u || f5==30u)) ? RT_X : RT_FLT;
  const unsigned fp_dst  = (!c_fma_op && (f5==20u || f5==24u || f5==28u)) ? RT_FIX : RT_FLT;

  const bool legal = c_ld | c_st | c_alu | c_uj | c_br | c_fn | c_sys | c_amo | c_fp;

  const unsigned imm_sel = c_st ? IS_S : c_br ? IS_B :
    (c_uj ? (opcode==0x6fu ? IS_J : opcode==0x67u ? IS_I : IS_U) : IS_I);

  const uint8_t uopc = c_ld ? uopLD : c_st ? uopSTA : c_alu ? alu_op :
    c_uj ? (opcode==0x37u?uopLUI : opcode==0x17u?uopAUIPC : opcode==0x6fu?uopJAL : uopJALR) :
    c_br ? br_op : c_fn ? (funct3==0u ? uopFENCE : uopNOP) :
    c_sys_csr ? csr_op : c_sys_sf ? uopSFENCE : c_sys_sp ? (inst==0x10500073u ? uopWFI : uopERET) :
    c_amo ? (amo_cmd!=(int)M_XLR ? uopAMO_AG : uopLD) :
    c_fp ? fp_uop : 0u;

  const uint16_t fu_code = c_ld ? FU_MEM : c_st ? (FU_MEM | (st_fp ? FU_F2I : 0u)) :
    c_alu ? (is_md ? (funct3 < 4u ? FU_MUL : FU_DIV) : FU_ALU) :
    c_uj ? (opcode==0x37u ? FU_ALU : FU_JMP) :
    c_br ? FU_ALU : c_fn ? (funct3==0u ? FU_MEM : 0u) :
    c_sys_csr ? FU_CSR : c_sys_sf ? FU_MEM : c_sys_sp ? FU_CSR :
    c_amo ? FU_MEM : c_fp ? fp_fu : 0u;

  const uint8_t iq_type = c_ld ? IQT_MEM : c_st ? (st_fp ? IQT_MFP : IQT_MEM) :
    c_sys_sf ? IQT_MEM : c_amo ? IQT_MEM :
    c_fp ? (fp_fu == FU_I2F ? IQT_INT : IQT_FP) : IQT_INT;

  const uint8_t dst_rtype = c_ld ? (ld_fp ? RT_FLT : RT_FIX) :
    (c_alu | c_uj | c_sys_csr | c_amo) ? RT_FIX :
    c_fp ? fp_dst : RT_X;

  const uint8_t lrs1_rtype = c_uj ? (opcode==0x67u ? RT_FIX : RT_X) :
    c_fn ? RT_X : c_sys_csr ? (funct3 >= 5u ? RT_PAS : RT_FIX) :
    c_sys_sp ? RT_X : c_fp ? fp_src1 : RT_FIX;

  const uint8_t lrs2_rtype = c_ld ? RT_X : c_st ? (st_fp ? RT_FLT : RT_FIX) :
    (c_alu & imm) ? RT_X : c_uj ? RT_X : c_fn ? RT_X :
    (c_sys_csr | c_sys_sp) ? RT_X :
    c_amo ? (amo_cmd!=(int)M_XLR ? RT_FIX : RT_X) :
    c_fp ? fp_src2 : RT_FIX;

  const uint8_t mem_cmd = c_st ? M_XWR : c_sys_sf ? M_SFENCE : c_amo ? (uint8_t)amo_cmd : 0u;
  const uint8_t ctrl_csr_cmd = c_sys_csr ? (uint8_t)(CSR_W + ((funct3 - 1u) & 3u)) : c_sys_sp ? CSR_I : 0u;

  _uop.ldst = ldst; _uop.lrs1 = lrs1; _uop.lrs2 = lrs2; _uop.lrs3 = lrs3;
  _uop.uopc = uopc; _uop.fu_code = fu_code; _uop.iq_type = iq_type;
  _uop.dst_rtype = dst_rtype; _uop.lrs1_rtype = lrs1_rtype; _uop.lrs2_rtype = lrs2_rtype;
  _uop.mem_cmd = mem_cmd; _uop.ctrl_csr_cmd = ctrl_csr_cmd;
  _uop.uses_ldq = c_ld | (c_amo & (amo_cmd == (int)M_XLR));
  _uop.uses_stq = c_st | (c_fn & (funct3 == 0u)) | (c_amo & (amo_cmd != (int)M_XLR));
  _uop.fp_val = c_ld ? ld_fp : c_st ? st_fp : c_fp;
  _uop.fp_single = c_ld ? (ld_fp && funct3==2u) : c_st ? (st_fp && funct3==2u) : c_fp ? (!fmt) : false;
  _uop.frs3_en = (c_fp_op & c_fma_op);
  _uop.bypassable = c_alu ? (!is_md) : c_uj ? (opcode == 0x37u) : false;
  _uop.is_br = c_br;
  _uop.is_jal = (c_uj & (opcode == 0x6fu));
  _uop.is_jalr = (c_uj & (opcode == 0x67u));
  _uop.is_fence = (c_fn & (funct3 == 0u));
  _uop.is_fencei = (c_fn & (funct3 == 1u));
  _uop.is_amo = (c_amo & (amo_cmd != (int)M_XLR));
  _uop.is_sys_pc2epc = (c_sys_sp & (inst <= 0x00100073u));
  _uop.is_unique = c_fn | c_amo | c_sys;
  _uop.flush_on_commit = c_fn | c_amo | c_sys;
  _uop.ldst_val = dst_rtype != RT_X && (dst_rtype != RT_FIX || ldst != 0);
  const auto imm_low = imm_sel == IS_B || imm_sel == IS_S ? ldst : lrs2;
  _uop.imm_packed = (funct7 << 13) | (imm_low << 8) | ((inst >> 12) & 255);
  _uop.mem_size = mem_cmd == M_SFENCE ? (lrs2 != 0 ? 2 : 0) | (lrs1 != 0) : funct3 & 3;
  _uop.mem_signed = !chisel::bit(funct3, 2);
  const bool irq = interrupt && !_uop.is_sfb;
  _uop.exception = !legal || irq || _uop.bp_debug_if || _uop.bp_xcpt_if || _uop.xcpt_pf_if || _uop.xcpt_ae_if;
  _uop.exc_cause = irq ? interrupt_cause : _uop.bp_debug_if ? 14 : _uop.bp_xcpt_if ? 3 :
    _uop.xcpt_pf_if ? 12 : _uop.xcpt_ae_if ? 1 : 2;
#else
  auto& uop = _uop;
  const auto inst = uop.inst;
  const unsigned opcode = inst & 127, funct3 = (inst >> 12) & 7, funct7 = inst >> 25;
  const unsigned fmt = funct7 & 3;
  const bool word = opcode == 0x1b || opcode == 0x3b;
  const bool imm = opcode == 0x13 || opcode == 0x1b;
  unsigned imm_sel = IS_I;
  uop.ldst = (inst >> 7) & 31;
  uop.lrs1 = (inst >> 15) & 31;
  uop.lrs2 = (inst >> 20) & 31;
  uop.lrs3 = inst >> 27;
  uop.iq_type = IQT_INT;
  uop.dst_rtype = RT_X;
  uop.lrs1_rtype = RT_FIX;
  uop.lrs2_rtype = RT_FIX;
  bool legal = false;
  switch (opcode) {
    case 0x03: case 0x07:
      legal = opcode == 0x03 ? funct3 != 7 : funct3 == 2 || funct3 == 3;
      if (!legal) break;
      uop.uopc = uopLD; uop.fu_code = FU_MEM; uop.iq_type = IQT_MEM;
      uop.uses_ldq = true; uop.lrs2_rtype = RT_X;
      uop.fp_val = opcode == 0x07; uop.fp_single = uop.fp_val && funct3 == 2;
      uop.dst_rtype = uop.fp_val ? RT_FLT : RT_FIX;
      break;
    case 0x23: case 0x27:
      legal = opcode == 0x23 ? funct3 < 4 : funct3 == 2 || funct3 == 3;
      if (!legal) break;
      uop.uopc = uopSTA; imm_sel = IS_S; uop.mem_cmd = M_XWR; uop.uses_stq = true;
      uop.fp_val = opcode == 0x27; uop.fp_single = uop.fp_val && funct3 == 2;
      uop.iq_type = uop.fp_val ? IQT_MFP : IQT_MEM;
      uop.fu_code = FU_MEM | (uop.fp_val ? FU_F2I : 0);
      uop.lrs2_rtype = uop.fp_val ? RT_FLT : RT_FIX;
      break;
    case 0x13: case 0x1b: case 0x33: case 0x3b: {
      constexpr unsigned reg_ops[]{uopADD,uopSLL,uopSLT,uopSLTU,uopXOR,uopSRL,uopOR,uopAND};
      constexpr unsigned imm_ops[]{uopADDI,uopSLLI,uopSLTI,uopSLTIU,uopXORI,uopSRLI,uopORI,uopANDI};
      constexpr unsigned word_ops[]{uopADDW,uopSLLW,0,0,0,uopSRLW,0,0};
      constexpr unsigned word_imm_ops[]{uopADDIW,uopSLLIW,0,0,0,uopSRLIW,0,0};
      constexpr unsigned muldiv_ops[]{uopMUL,uopMULH,uopMULHSU,uopMULHU,uopDIV,uopDIVU,uopREM,uopREMU};
      constexpr unsigned muldiv_word_ops[]{uopMULW,0,0,0,uopDIVW,uopDIVUW,uopREMW,uopREMUW};
      unsigned op = 0;
      const bool shift_imm = imm && (funct3 == 1 || funct3 == 5);
      const auto upper = shift_imm && !word ? funct7 & ~1u : funct7;
      if (!imm && upper == 1) {
        op = word ? muldiv_word_ops[funct3] : muldiv_ops[funct3];
        uop.fu_code = funct3 < 4 ? FU_MUL : FU_DIV;
      } else {
        if ((!imm || shift_imm) && upper == 0x20 && (funct3 == 5 || (!imm && funct3 == 0))) {
          op = funct3 == 0 ? (word ? uopSUBW : uopSUB) : imm ? (word ? uopSRAIW : uopSRAI) : (word ? uopSRAW : uopSRA);
        } else if ((imm && !shift_imm) || upper == 0) {
          op = word ? (imm ? word_imm_ops[funct3] : word_ops[funct3]) : (imm ? imm_ops[funct3] : reg_ops[funct3]);
        }
        uop.fu_code = FU_ALU; uop.bypassable = op != 0;
      }
      legal = op != 0;
      if (!legal) { uop.fu_code = 0; break; }
      uop.uopc = op; uop.dst_rtype = RT_FIX;
      if (imm) uop.lrs2_rtype = RT_X;
      break;
    }
    case 0x37: case 0x17: case 0x6f: case 0x67:
      legal = opcode != 0x67 || funct3 == 0;
      if (!legal) break;
      uop.uopc = opcode == 0x37 ? uopLUI : opcode == 0x17 ? uopAUIPC : opcode == 0x6f ? uopJAL : uopJALR;
      uop.is_jal = opcode == 0x6f; uop.is_jalr = opcode == 0x67;
      imm_sel = uop.is_jal ? IS_J : uop.is_jalr ? IS_I : IS_U;
      uop.lrs1_rtype = uop.is_jalr ? RT_FIX : RT_X; uop.lrs2_rtype = RT_X;
      uop.dst_rtype = RT_FIX; uop.bypassable = opcode == 0x37;
      uop.fu_code = uop.bypassable ? FU_ALU : FU_JMP;
      break;
    case 0x63: {
      constexpr unsigned ops[]{uopBEQ,uopBNE,0,0,uopBLT,uopBGE,uopBLTU,uopBGEU};
      legal = ops[funct3] != 0;
      if (!legal) break;
      uop.uopc = ops[funct3]; uop.fu_code = FU_ALU; uop.is_br = true; imm_sel = IS_B;
      break;
    }
    case 0x0f:
      legal = funct3 <= 1;
      if (!legal) break;
      uop.is_fence = funct3 == 0; uop.is_fencei = funct3 == 1;
      uop.is_unique = uop.flush_on_commit = true;
      uop.uopc = uop.is_fence ? uopFENCE : uopNOP;
      uop.fu_code = uop.is_fence ? FU_MEM : 0;
      uop.uses_stq = uop.is_fence;
      uop.lrs1_rtype = uop.lrs2_rtype = RT_X;
      break;
    case 0x73:
      if (funct3 != 0 && funct3 != 4) {
        constexpr unsigned ops[]{0,uopCSRRW,uopCSRRS,uopCSRRC,0,uopCSRRWI,uopCSRRSI,uopCSRRCI};
        legal = true; uop.uopc = ops[funct3]; uop.fu_code = FU_CSR;
        uop.ctrl_csr_cmd = CSR_W + ((funct3 - 1) & 3);
        uop.lrs1_rtype = funct3 >= 5 ? RT_PAS : RT_FIX;
        uop.lrs2_rtype = RT_X; uop.dst_rtype = RT_FIX;
      } else if (funct3 == 0 && funct7 == 9 && uop.ldst == 0) {
        legal = true; uop.uopc = uopSFENCE; uop.fu_code = FU_MEM;
        uop.iq_type = IQT_MEM; uop.mem_cmd = M_SFENCE;
      } else if (inst == 0x00000073 || inst == 0x00100073 || inst == 0x10200073 ||
                 inst == 0x30200073 || inst == 0x7b200073 || inst == 0x10500073) {
        legal = true; uop.is_sys_pc2epc = inst <= 0x00100073;
        uop.uopc = inst == 0x10500073 ? uopWFI : uopERET;
        uop.fu_code = FU_CSR; uop.ctrl_csr_cmd = CSR_I;
        uop.lrs1_rtype = uop.lrs2_rtype = RT_X;
      }
      uop.is_unique = uop.flush_on_commit = legal;
      break;
    case 0x2f: {
      constexpr int commands[]{8,4,6,7,9,-1,-1,-1,10,-1,-1,-1,11,-1,-1,-1,12,-1,-1,-1,13,-1,-1,-1,14,-1,-1,-1,15,-1,-1,-1};
      const int cmd = commands[inst >> 27];
      legal = (funct3 == 2 || funct3 == 3) && cmd >= 0 && (cmd != (int)M_XLR || uop.lrs2 == 0);
      if (!legal) break;
      uop.mem_cmd = cmd; uop.is_amo = cmd != (int)M_XLR;
      uop.uses_ldq = !uop.is_amo; uop.uses_stq = uop.is_amo;
      uop.uopc = uop.is_amo ? uopAMO_AG : uopLD;
      uop.fu_code = FU_MEM; uop.iq_type = IQT_MEM; uop.dst_rtype = RT_FIX;
      uop.lrs2_rtype = uop.is_amo ? RT_FIX : RT_X;
      uop.is_unique = uop.flush_on_commit = true;
      break;
    }
    case 0x43: case 0x47: case 0x4b: case 0x4f: case 0x53: {
      if (fmt > 1) break;
      unsigned op = 0, fu = FU_FPU, src1 = RT_FLT, src2 = RT_FLT, dst = RT_FLT;
      if (opcode != 0x53) {
        constexpr unsigned ops[][2]{{uopFMADD_S,uopFMADD_D},{uopFMSUB_S,uopFMSUB_D},
          {uopFNMSUB_S,uopFNMSUB_D},{uopFNMADD_S,uopFNMADD_D}};
        op = ops[(opcode - 0x43) >> 2][fmt]; uop.frs3_en = true;
      } else {
        switch (funct7 >> 2) {
          case 0: op = fmt ? uopFADD_D : uopFADD_S; break;
          case 1: op = fmt ? uopFSUB_D : uopFSUB_S; break;
          case 2: op = fmt ? uopFMUL_D : uopFMUL_S; break;
          case 3: op = fmt ? uopFDIV_D : uopFDIV_S; fu = FU_FDV; break;
          case 4: if (funct3 <= 2) op = fmt ? uopFSGNJ_D : uopFSGNJ_S; break;
          case 5: if (funct3 <= 1) op = fmt ? uopFMINMAX_D : uopFMINMAX_S; break;
          case 8: if (uop.lrs2 == (fmt ^ 1)) op = fmt ? uopFCVT_D_S : uopFCVT_S_D;
                  src2 = RT_X; break;
          case 11: if (uop.lrs2 == 0) op = fmt ? uopFSQRT_D : uopFSQRT_S;
                   src2 = RT_X; fu = FU_FDV; break;
          case 20: if (funct3 <= 2) op = fmt ? uopCMPR_D : uopCMPR_S;
                   fu = FU_F2I; dst = RT_FIX; break;
          case 24: if (uop.lrs2 <= 3) op = fmt ? uopFCVT_X_D : uopFCVT_X_S;
                   fu = FU_F2I; dst = RT_FIX; src2 = RT_X; break;
          case 26: if (uop.lrs2 <= 3) op = fmt ? uopFCVT_D_X : uopFCVT_S_X;
                   fu = FU_I2F; src1 = RT_FIX; src2 = RT_X; break;
          case 28: if (uop.lrs2 == 0 && funct3 <= 1) op = funct3 ? (fmt ? uopFCLASS_D : uopFCLASS_S) :
                     (fmt ? uopFMV_X_D : uopFMV_X_W);
                   fu = FU_F2I; dst = RT_FIX; src2 = RT_X; break;
          case 30: if (uop.lrs2 == 0 && funct3 == 0) op = fmt ? uopFMV_D_X : uopFMV_W_X;
                   fu = FU_I2F; src1 = RT_FIX; src2 = RT_X; break;
        }
      }
      legal = op != 0;
      if (!legal) break;
      uop.uopc = op; uop.fu_code = fu; uop.iq_type = fu == FU_I2F ? IQT_INT : IQT_FP;
      uop.fp_val = true; uop.fp_single = !fmt;
      uop.dst_rtype = dst; uop.lrs1_rtype = src1; uop.lrs2_rtype = src2;
      break;
    }
  }
  uop.ldst_val = uop.dst_rtype != RT_X && (uop.dst_rtype != RT_FIX || uop.ldst != 0);
  const auto imm_low = imm_sel == IS_B || imm_sel == IS_S ? uop.ldst : uop.lrs2;
  uop.imm_packed = (funct7 << 13) | (imm_low << 8) | ((inst >> 12) & 255);
  uop.mem_size = uop.mem_cmd == M_SFENCE ? (uop.lrs2 != 0 ? 2 : 0) | (uop.lrs1 != 0) : funct3 & 3;
  uop.mem_signed = !chisel::bit(funct3, 2);
  const bool irq = interrupt && !uop.is_sfb;
  uop.exception = !legal || irq || uop.bp_debug_if || uop.bp_xcpt_if || uop.xcpt_pf_if || uop.xcpt_ae_if;
  uop.exc_cause = irq ? interrupt_cause : uop.bp_debug_if ? 14 : uop.bp_xcpt_if ? 3 :
    uop.xcpt_pf_if ? 12 : uop.xcpt_ae_if ? 1 : 2;
#endif
}

}  // namespace llmcpp_arith
