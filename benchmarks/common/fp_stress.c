#include <stdint.h>
static volatile float fa[16], fb[16], fc[16];
static volatile double da[16], db[16], dc[16];
volatile uint64_t fp_stress_sink = 0;

int main(void) {
  uint64_t acc = 0;
  for (int i = 0; i < 16; ++i) {
    fa[i] = (float)(i + 1) * 1.375f - 4.25f;
    fb[i] = (float)(17 - i) * 0.625f + 0.125f;
    fc[i] = (float)(i * 3 - 20) * 0.5f;
    da[i] = (double)(i + 1) * 1.123456789 - 5.5;
    db[i] = (double)(19 - i) * 0.7777777 + 0.25;
    dc[i] = (double)(i * 5 - 30) * 0.3333333;
  }
  for (int rm = 0; rm < 5; ++rm) {
    asm volatile("fsrm %0" :: "r"(rm));
    for (int i = 0; i < 16; ++i) {
      float f0 = fa[i], f1 = fb[i], f2 = fc[i];
      float fm = f0 * f1 + f2;
      float fd = fm / (f1 + 0.125f);
      float fs = __builtin_sqrtf(fd < 0 ? -fd : fd);
      int32_t fi = (int32_t)fm;
      uint64_t fu = (uint64_t)(fs * 100.0f);
      double d0 = da[i], d1 = db[i], d2 = dc[i];
      double dm = d0 * d1 - d2;
      double dd = dm / (d1 + 0.125);
      double ds = __builtin_sqrt(dd < 0 ? -dd : dd);
      int64_t di = (int64_t)dm;
      float d2f = (float)ds;
      double f2d = (double)fs;
      uint32_t b32; uint64_t b64;
      __builtin_memcpy(&b32, &d2f, 4);
      __builtin_memcpy(&b64, &f2d, 8);
      uint64_t flg;
      asm volatile("frflags %0" : "=r"(flg));
      asm volatile("fsflags zero");
      acc ^= ((uint64_t)b32 << 32) ^ b64 ^ (uint64_t)(int64_t)fi ^ fu ^ (uint64_t)di ^ flg;
      acc = (acc << 7) | (acc >> 57);
    }
  }
  volatile uint32_t sp32[6] = {0x00000000u, 0x80000000u, 0x00000001u, 0x7f800000u, 0xff800000u, 0x7fc00000u};
  volatile uint64_t sp64[6] = {0x0ull, 0x8000000000000000ull, 0x1ull, 0x7ff0000000000000ull, 0xfff0000000000000ull, 0x7ff8000000000000ull};
  for (int i = 0; i < 6; ++i) {
    for (int j = 0; j < 6; ++j) {
      float x, y; double xd, yd;
      uint32_t xi = sp32[i], yi = sp32[j];
      uint64_t xdi = sp64[i], ydi = sp64[j];
      __builtin_memcpy(&x, &xi, 4); __builtin_memcpy(&y, &yi, 4);
      __builtin_memcpy(&xd, &xdi, 8); __builtin_memcpy(&yd, &ydi, 8);
      float r1 = x * y + x; float r2 = x / y;
      double d1 = xd * yd + xd; double d2 = xd / yd;
      uint32_t u1, u2; uint64_t v1, v2;
      __builtin_memcpy(&u1, &r1, 4); __builtin_memcpy(&u2, &r2, 4);
      __builtin_memcpy(&v1, &d1, 8); __builtin_memcpy(&v2, &d2, 8);
      uint64_t flg; asm volatile("frflags %0; fsflags zero" : "=r"(flg));
      acc ^= ((uint64_t)u1 << 32) ^ u2 ^ v1 ^ v2 ^ flg;
      acc = (acc << 5) | (acc >> 59);
    }
  }
  fp_stress_sink = acc;
  return (acc == 0) ? 1 : 0;
}
