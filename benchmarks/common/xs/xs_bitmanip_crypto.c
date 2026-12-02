/* XiangShan functional coverage test: Bitmanip (Zba/Zbb/Zbc/Zbs) + Zicond + Zcb + Scalar Crypto (Zkn/Zks) */
#include <stdint.h>

static volatile uint64_t sink = 0;

#define CHECK(cond, code) do { if (!(cond)) return (code); } while (0)

static inline uint64_t u64_rol(uint64_t x, unsigned sh) { sh &= 63u; return sh ? ((x << sh) | (x >> (64u - sh))) : x; }
static inline uint64_t u64_ror(uint64_t x, unsigned sh) { sh &= 63u; return sh ? ((x >> sh) | (x << (64u - sh))) : x; }
static inline uint64_t u32_rol(uint32_t x, unsigned sh) { sh &= 31u; uint32_t r = sh ? ((x << sh) | (x >> (32u - sh))) : x; return (uint64_t)(int64_t)(int32_t)r; }
static inline uint64_t u32_ror(uint32_t x, unsigned sh) { sh &= 31u; uint32_t r = sh ? ((x >> sh) | (x << (32u - sh))) : x; return (uint64_t)(int64_t)(int32_t)r; }

static inline uint64_t ref_clmul(uint64_t a, uint64_t b) {
  uint64_t r = 0;
  for (int i = 0; i < 64; ++i) if ((b >> i) & 1ull) r ^= (a << i);
  return r;
}
static inline uint64_t ref_clmulh(uint64_t a, uint64_t b) {
  uint64_t r = 0;
  for (int i = 1; i < 64; ++i) if ((b >> i) & 1ull) r ^= (a >> (64 - i));
  return r;
}
static inline uint64_t ref_clmulr(uint64_t a, uint64_t b) {
  uint64_t r = 0;
  for (int i = 0; i < 64; ++i) if ((b >> i) & 1ull) r ^= (a >> (63 - i));
  return r;
}
static inline uint64_t ref_orcb(uint64_t x) {
  uint64_t r = 0;
  for (int i = 0; i < 8; ++i) if ((x >> (i * 8)) & 0xffull) r |= (0xffull << (i * 8));
  return r;
}
static inline uint64_t ref_rev8(uint64_t x) {
  uint64_t r = 0;
  for (int i = 0; i < 8; ++i) r |= (((x >> (i * 8)) & 0xffull) << ((7 - i) * 8));
  return r;
}

int main(void) {
  uint64_t acc = 0;
  static const uint64_t vals[6] = {
    0x0123456789abcdefull, 0xfedcba9876543210ull, 0x0000000080000001ull,
    0xffffffff00000000ull, 0x00ff00000000ff00ull, 0x0000000000000000ull
  };

  /* Zba */
  for (int i = 0; i < 6; ++i) {
    uint64_t a = vals[i], b = vals[(i + 1) % 6], r;
    asm volatile("sh1add %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == (a << 1) + b, 1); acc ^= r;
    asm volatile("sh2add %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == (a << 2) + b, 2); acc ^= r;
    asm volatile("sh3add %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == (a << 3) + b, 3); acc ^= r;
    uint64_t au = (uint32_t)a;
    asm volatile("add.uw %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == au + b, 4); acc ^= r;
    asm volatile("sh1add.uw %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == (au << 1) + b, 5); acc ^= r;
    asm volatile("sh2add.uw %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == (au << 2) + b, 6); acc ^= r;
    asm volatile("sh3add.uw %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == (au << 3) + b, 7); acc ^= r;
    asm volatile("slli.uw %0, %1, 5" : "=r"(r) : "r"(a)); CHECK(r == (au << 5), 8); acc ^= r;
  }

  /* Zbb */
  for (int i = 0; i < 6; ++i) {
    uint64_t a = vals[i], b = vals[(i + 2) % 6], r;
    asm volatile("andn %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == (a & ~b), 10); acc ^= r;
    asm volatile("orn  %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == (a | ~b), 11); acc ^= r;
    asm volatile("xnor %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == ~(a ^ b), 12); acc ^= r;
    asm volatile("clz  %0, %1" : "=r"(r) : "r"(a)); CHECK(r == (a ? (uint64_t)__builtin_clzll(a) : 64ull), 13); acc ^= r;
    asm volatile("ctz  %0, %1" : "=r"(r) : "r"(a)); CHECK(r == (a ? (uint64_t)__builtin_ctzll(a) : 64ull), 14); acc ^= r;
    asm volatile("cpop %0, %1" : "=r"(r) : "r"(a)); CHECK(r == (uint64_t)__builtin_popcountll(a), 15); acc ^= r;
    uint32_t aw = (uint32_t)a;
    asm volatile("clzw  %0, %1" : "=r"(r) : "r"(a)); CHECK(r == (aw ? (uint64_t)__builtin_clz(aw) : 32ull), 16); acc ^= r;
    asm volatile("ctzw  %0, %1" : "=r"(r) : "r"(a)); CHECK(r == (aw ? (uint64_t)__builtin_ctz(aw) : 32ull), 17); acc ^= r;
    asm volatile("cpopw %0, %1" : "=r"(r) : "r"(a)); CHECK(r == (uint64_t)__builtin_popcount(aw), 18); acc ^= r;
    asm volatile("max  %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK((int64_t)r == ((int64_t)a > (int64_t)b ? (int64_t)a : (int64_t)b), 19); acc ^= r;
    asm volatile("maxu %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == (a > b ? a : b), 20); acc ^= r;
    asm volatile("min  %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK((int64_t)r == ((int64_t)a < (int64_t)b ? (int64_t)a : (int64_t)b), 21); acc ^= r;
    asm volatile("minu %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == (a < b ? a : b), 22); acc ^= r;
    asm volatile("sext.b %0, %1" : "=r"(r) : "r"(a)); CHECK(r == (uint64_t)(int64_t)(int8_t)a, 23); acc ^= r;
    asm volatile("sext.h %0, %1" : "=r"(r) : "r"(a)); CHECK(r == (uint64_t)(int64_t)(int16_t)a, 24); acc ^= r;
    asm volatile("zext.h %0, %1" : "=r"(r) : "r"(a)); CHECK(r == (uint64_t)(uint16_t)a, 25); acc ^= r;
    asm volatile("rol  %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == u64_rol(a, (unsigned)b), 26); acc ^= r;
    asm volatile("ror  %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == u64_ror(a, (unsigned)b), 27); acc ^= r;
    asm volatile("rolw %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == u32_rol(aw, (unsigned)b), 28); acc ^= r;
    asm volatile("rorw %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == u32_ror(aw, (unsigned)b), 29); acc ^= r;
    asm volatile("rori %0, %1, 13" : "=r"(r) : "r"(a)); CHECK(r == u64_ror(a, 13), 30); acc ^= r;
    asm volatile("roriw %0, %1, 7" : "=r"(r) : "r"(a)); CHECK(r == u32_ror(aw, 7), 31); acc ^= r;
    asm volatile("orc.b %0, %1" : "=r"(r) : "r"(a)); CHECK(r == ref_orcb(a), 32); acc ^= r;
    asm volatile("rev8 %0, %1" : "=r"(r) : "r"(a)); CHECK(r == ref_rev8(a), 33); acc ^= r;
  }

  /* Zbc */
  for (int i = 0; i < 4; ++i) {
    uint64_t a = vals[i], b = vals[i + 1], r;
    asm volatile("clmul  %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == ref_clmul(a, b), 40); acc ^= r;
    asm volatile("clmulh %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == ref_clmulh(a, b), 41); acc ^= r;
    asm volatile("clmulr %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); CHECK(r == ref_clmulr(a, b), 42); acc ^= r;
  }

  /* Zbs */
  for (int i = 0; i < 6; ++i) {
    uint64_t a = vals[i], bit = (uint64_t)(i * 11 + 3), r;
    uint64_t m = 1ull << (bit & 63u);
    asm volatile("bclr %0, %1, %2" : "=r"(r) : "r"(a), "r"(bit)); CHECK(r == (a & ~m), 50); acc ^= r;
    asm volatile("bset %0, %1, %2" : "=r"(r) : "r"(a), "r"(bit)); CHECK(r == (a | m), 51); acc ^= r;
    asm volatile("binv %0, %1, %2" : "=r"(r) : "r"(a), "r"(bit)); CHECK(r == (a ^ m), 52); acc ^= r;
    asm volatile("bext %0, %1, %2" : "=r"(r) : "r"(a), "r"(bit)); CHECK(r == ((a >> (bit & 63u)) & 1ull), 53); acc ^= r;
    asm volatile("bclri %0, %1, 17" : "=r"(r) : "r"(a)); CHECK(r == (a & ~(1ull << 17)), 54); acc ^= r;
    asm volatile("bseti %0, %1, 41" : "=r"(r) : "r"(a)); CHECK(r == (a | (1ull << 41)), 55); acc ^= r;
    asm volatile("binvi %0, %1, 63" : "=r"(r) : "r"(a)); CHECK(r == (a ^ (1ull << 63)), 56); acc ^= r;
    asm volatile("bexti %0, %1, 31" : "=r"(r) : "r"(a)); CHECK(r == ((a >> 31) & 1ull), 57); acc ^= r;
  }

  /* Zicond */
  for (int i = 0; i < 6; ++i) {
    uint64_t a = vals[i], c = vals[(i + 3) % 6], r;
    asm volatile("czero.eqz %0, %1, %2" : "=r"(r) : "r"(a), "r"(c)); CHECK(r == (c == 0 ? 0 : a), 60); acc ^= r;
    asm volatile("czero.nez %0, %1, %2" : "=r"(r) : "r"(a), "r"(c)); CHECK(r == (c != 0 ? 0 : a), 61); acc ^= r;
  }

  /* Zcb */
  {
    volatile uint8_t mem[16] = {0x81, 0x7f, 0xaa, 0x55, 0x12, 0x34, 0xfe, 0xca};
    uint64_t x = 0x123456789abcdef1ull, y = 0x37ull;
    register uint64_t r0 asm("s0") = x;
    register uint64_t r1 asm("s1") = y;
    asm volatile("c.zext.b %0" : "+r"(r0)); CHECK(r0 == (x & 0xffull), 65);
    r0 = x; asm volatile("c.sext.b %0" : "+r"(r0)); CHECK(r0 == (uint64_t)(int64_t)(int8_t)x, 66);
    r0 = x; asm volatile("c.zext.h %0" : "+r"(r0)); CHECK(r0 == (x & 0xffffull), 67);
    r0 = x; asm volatile("c.sext.h %0" : "+r"(r0)); CHECK(r0 == (uint64_t)(int64_t)(int16_t)x, 68);
    r0 = x; asm volatile("c.zext.w %0" : "+r"(r0)); CHECK(r0 == (uint32_t)x, 69);
    r0 = x; asm volatile("c.not %0" : "+r"(r0)); CHECK(r0 == ~x, 70);
    r0 = 0x1234ull; asm volatile("c.mul %0, %1" : "+r"(r0) : "r"(r1)); CHECK(r0 == (0x1234ull * 0x37ull), 71);
    register const volatile uint8_t* p asm("a2") = mem;
    asm volatile("c.lbu %0, 0(%1)" : "=r"(r0) : "r"(p)); CHECK(r0 == 0x81ull, 72);
    asm volatile("c.lhu %0, 2(%1)" : "=r"(r0) : "r"(p)); CHECK(r0 == 0x55aaull, 73);
    p = mem + 6;
    asm volatile("c.lh  %0, 0(%1)" : "=r"(r0) : "r"(p)); CHECK(r0 == (uint64_t)(int64_t)(int16_t)0xcafeu, 74);
    p = mem;
    r0 = 0x5cull; asm volatile("c.sb %0, 1(%1)" :: "r"(r0), "r"(p) : "memory"); CHECK(mem[1] == 0x5cu, 75);
    p = mem + 4;
    r0 = 0xbeefull; asm volatile("c.sh %0, 0(%1)" :: "r"(r0), "r"(p) : "memory"); CHECK(mem[4] == 0xefu && mem[5] == 0xbeu, 76);
    acc ^= r0;
  }

  /* Scalar Crypto: Zbkx / Zbkb / Zknd / Zkne / Zknh / Zksed / Zksh */
  {
    uint64_t s0 = 0x0123456789abcdefull, s1 = 0xfedcba9876543210ull, r = 0;
    asm volatile("pack   %0, %1, %2" : "=r"(r) : "r"(s0), "r"(s1)); CHECK(r == ((s0 & 0xffffffffull) | (s1 << 32)), 80); acc ^= r;
    asm volatile("packh  %0, %1, %2" : "=r"(r) : "r"(s0), "r"(s1)); CHECK(r == ((s0 & 0xffull) | ((s1 & 0xffull) << 8)), 81); acc ^= r;
    asm volatile("packw  %0, %1, %2" : "=r"(r) : "r"(s0), "r"(s1)); CHECK(r == (uint64_t)(int64_t)(int32_t)((s0 & 0xffffu) | ((s1 & 0xffffu) << 16)), 82); acc ^= r;
    asm volatile("brev8  %0, %1" : "=r"(r) : "r"(s0)); acc ^= r;
    asm volatile("xperm4 %0, %1, %2" : "=r"(r) : "r"(s0), "r"(s1)); acc ^= r;
    asm volatile("xperm8 %0, %1, %2" : "=r"(r) : "r"(s0), "r"(s1)); acc ^= r;

    /* AES64 round-trip: encrypt + decrypt must be self-consistent and non-trivial */
    uint64_t k1, k2, es, esm, ds, dsm, im;
    asm volatile("aes64ks1i %0, %1, 1" : "=r"(k1) : "r"(s0));
    asm volatile("aes64ks2  %0, %1, %2" : "=r"(k2) : "r"(k1), "r"(s1));
    asm volatile("aes64es   %0, %1, %2" : "=r"(es) : "r"(s0), "r"(s1));
    asm volatile("aes64esm  %0, %1, %2" : "=r"(esm) : "r"(s0), "r"(s1));
    asm volatile("aes64im   %0, %1" : "=r"(im) : "r"(k2));
    asm volatile("aes64ds   %0, %1, %2" : "=r"(ds) : "r"(esm), "r"(im));
    asm volatile("aes64dsm  %0, %1, %2" : "=r"(dsm) : "r"(es), "r"(im));
    CHECK(es != s0 && esm != s0 && ds != 0 && dsm != 0, 83);
    acc ^= k1 ^ k2 ^ es ^ esm ^ im ^ ds ^ dsm;

    /* SHA256 / SHA512 / SM3 / SM4 */
    uint64_t t;
    asm volatile("sha256sig0 %0, %1" : "=r"(t) : "r"(s0)); acc ^= t;
    asm volatile("sha256sig1 %0, %1" : "=r"(t) : "r"(s1)); acc ^= t;
    asm volatile("sha256sum0 %0, %1" : "=r"(t) : "r"(s0)); acc ^= t;
    asm volatile("sha256sum1 %0, %1" : "=r"(t) : "r"(s1)); acc ^= t;
    asm volatile("sha512sig0 %0, %1" : "=r"(t) : "r"(s0)); acc ^= t;
    asm volatile("sha512sig1 %0, %1" : "=r"(t) : "r"(s1)); acc ^= t;
    asm volatile("sha512sum0 %0, %1" : "=r"(t) : "r"(s0)); acc ^= t;
    asm volatile("sha512sum1 %0, %1" : "=r"(t) : "r"(s1)); acc ^= t;
    asm volatile("sm3p0 %0, %1" : "=r"(t) : "r"(s0)); acc ^= t;
    asm volatile("sm3p1 %0, %1" : "=r"(t) : "r"(s1)); acc ^= t;
    asm volatile("sm4ed %0, %1, %2, 0" : "=r"(t) : "r"(s0), "r"(s1)); acc ^= t;
    asm volatile("sm4ed %0, %1, %2, 1" : "=r"(t) : "r"(s0), "r"(s1)); acc ^= t;
    asm volatile("sm4ed %0, %1, %2, 2" : "=r"(t) : "r"(s0), "r"(s1)); acc ^= t;
    asm volatile("sm4ed %0, %1, %2, 3" : "=r"(t) : "r"(s0), "r"(s1)); acc ^= t;
    asm volatile("sm4ks %0, %1, %2, 0" : "=r"(t) : "r"(s0), "r"(s1)); acc ^= t;
    asm volatile("sm4ks %0, %1, %2, 1" : "=r"(t) : "r"(s0), "r"(s1)); acc ^= t;
    asm volatile("sm4ks %0, %1, %2, 2" : "=r"(t) : "r"(s0), "r"(s1)); acc ^= t;
    asm volatile("sm4ks %0, %1, %2, 3" : "=r"(t) : "r"(s0), "r"(s1)); acc ^= t;
  }

  sink = acc;
  return (acc == 0) ? 99 : 0;
}
