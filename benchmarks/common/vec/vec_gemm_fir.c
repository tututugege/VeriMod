#include "vec_common.h"

/* Vector benchmark: RVV 1.0 FP32 16x16 GEMM (vfmacc.vf) + Int32 128-elem 8-tap FIR (vmacc.vx + vslidedown) */
#define N 16
static float A[N * N], B[N * N], C_vec[N * N], C_ref[N * N];
static int32_t sig[136], fir_vec[128], fir_ref[128];
static const int32_t tap[8] = {3, -5, 7, 11, -13, 17, -19, 23};

int main(void) {
  vec_enable();

  /* Init matrices with exact binary fractions so scalar & RVV FMA match bit-for-bit */
  for (int i = 0; i < N * N; ++i) {
    A[i] = (float)((i % 7) - 3) * 0.25f;
    B[i] = (float)(((i * 3) % 9) - 4) * 0.5f;
    C_vec[i] = 0.0f;
    C_ref[i] = 0.0f;
  }

  /* RVV GEMM: C[i, j] += A[i, k] * B[k, j] */
  for (int i = 0; i < N; ++i) {
    for (int j = 0; j < N; ) {
      size_t vl = __riscv_vsetvl_e32m2(N - j);
      vfloat32m2_t vc = __riscv_vfmv_v_f_f32m2(0.0f, vl);
      for (int k = 0; k < N; ++k) {
        vfloat32m2_t vb = __riscv_vle32_v_f32m2(&B[k * N + j], vl);
        vc = __riscv_vfmacc_vf_f32m2(vc, A[i * N + k], vb, vl);
      }
      __riscv_vse32_v_f32m2(&C_vec[i * N + j], vc, vl);
      j += (int)vl;
    }
  }

  /* Scalar golden check */
  for (int i = 0; i < N; ++i)
    for (int k = 0; k < N; ++k)
      for (int j = 0; j < N; ++j)
        C_ref[i * N + j] = __builtin_fmaf(A[i * N + k], B[k * N + j], C_ref[i * N + j]);

  for (int i = 0; i < N * N; ++i)
    CHECK(f32_bits(C_vec[i]) == f32_bits(C_ref[i]), 1 + (i & 63));

  /* RVV 8-tap FIR over 128 samples */
  for (int i = 0; i < 136; ++i) sig[i] = (i * 17 - 53) % 97;
  for (int j = 0; j < 128; ) {
    size_t vl = __riscv_vsetvl_e32m2(128 - j);
    vint32m2_t vacc = __riscv_vmv_v_x_i32m2(0, vl);
    for (int t = 0; t < 8; ++t) {
      vint32m2_t vs = __riscv_vle32_v_i32m2(&sig[j + t], vl);
      vacc = __riscv_vmacc_vx_i32m2(vacc, tap[t], vs, vl);
    }
    __riscv_vse32_v_i32m2(&fir_vec[j], vacc, vl);
    j += (int)vl;
  }
  for (int j = 0; j < 128; ++j) {
    int32_t s = 0;
    for (int t = 0; t < 8; ++t) s += tap[t] * sig[j + t];
    CHECK(fir_vec[j] == s, 100 + (j & 63));
  }

  return 0;
}
