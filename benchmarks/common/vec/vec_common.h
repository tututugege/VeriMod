#ifndef VERIMOD_VEC_COMMON_H
#define VERIMOD_VEC_COMMON_H

#include <stdint.h>
#include <stddef.h>
#include <riscv_vector.h>

static inline void vec_enable(void) {
  /* Enable Vector extension: mstatus.VS = 0b11 (bits 10:9) */
  asm volatile("csrs mstatus, %0" :: "r"(3UL << 9));
  /* Clear vxsat and vxrm */
  asm volatile("csrwi vxsat, 0");
  asm volatile("csrwi vxrm, 0");
  asm volatile("csrwi fcsr, 0");
}

static inline uint64_t read_vlenb(void) {
  uint64_t v;
  asm volatile("csrr %0, vlenb" : "=r"(v));
  return v;
}

static inline uint64_t read_vtype(void) {
  uint64_t v;
  asm volatile("csrr %0, vtype" : "=r"(v));
  return v;
}

static inline uint64_t read_vl(void) {
  uint64_t v;
  asm volatile("csrr %0, vl" : "=r"(v));
  return v;
}

static inline uint64_t read_vxsat(void) {
  uint64_t v;
  asm volatile("csrr %0, vxsat" : "=r"(v) :: "memory");
  return v;
}

static inline void clear_vxsat(void) {
  asm volatile("csrwi vxsat, 0" ::: "memory");
}

static inline void set_vxrm(uint64_t rm) {
  asm volatile("csrw vxrm, %0" :: "r"(rm) : "memory");
}

static inline uint64_t read_fflags(void) {
  uint64_t v;
  asm volatile("frflags %0" : "=r"(v) :: "memory");
  return v;
}

static inline void clear_fflags(void) {
  asm volatile("fsflags zero" ::: "memory");
}

static inline void set_frm(uint64_t rm) {
  asm volatile("fsrm %0" :: "r"(rm) : "memory");
}

static inline uint32_t f32_bits(float f) {
  uint32_t u;
  __builtin_memcpy(&u, &f, 4);
  return u;
}

static inline float u32_f32(uint32_t u) {
  float f;
  __builtin_memcpy(&f, &u, 4);
  return f;
}

static inline uint64_t f64_bits(double d) {
  uint64_t u;
  __builtin_memcpy(&u, &d, 8);
  return u;
}

static inline double u64_f64(uint64_t u) {
  double d;
  __builtin_memcpy(&d, &u, 8);
  return d;
}

#define CHECK(cond, code) do { if (!(cond)) return (code); } while (0)

#endif
