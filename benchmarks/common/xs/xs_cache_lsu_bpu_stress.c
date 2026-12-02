/* XiangShan functional coverage test: L1D/L2 eviction + Sbuffer + Prefetcher + LSU forwarding/misalign/replay + BPU (FTB/Tage/ITTage/RAS) */
#include <stdint.h>

#define CHECK(cond, code) do { if (!(cond)) return (code); } while (0)

/* 256 KB scratch buffer at 0x80100000 (outside BSS so crt0 doesn't burn 32k cycles zeroing it) */
static volatile uint64_t* const bigbuf = (volatile uint64_t*)0x80100000ull;
static volatile uint8_t misbuf[256] __attribute__((aligned(64)));
static volatile uint64_t sink = 0;

/* Deep recursion to stress RAS push/pop & stack pointer speculation */
__attribute__((noinline))
static uint64_t ras_recurse(int depth, uint64_t x) {
  if (depth <= 0) return x ^ 0x55aa33ccull;
  uint64_t a = ras_recurse(depth - 1, (x * 1315423911ull) ^ (uint64_t)depth);
  return a + (uint64_t)(depth * 7);
}

/* 16-target indirect jump table to train & stress ITTage */
__attribute__((noinline)) static uint64_t tgt0(uint64_t x) { return x + 1; }
__attribute__((noinline)) static uint64_t tgt1(uint64_t x) { return x ^ 0x11; }
__attribute__((noinline)) static uint64_t tgt2(uint64_t x) { return (x << 1) + 3; }
__attribute__((noinline)) static uint64_t tgt3(uint64_t x) { return x - 5; }
__attribute__((noinline)) static uint64_t tgt4(uint64_t x) { return x ^ (x >> 3); }
__attribute__((noinline)) static uint64_t tgt5(uint64_t x) { return x + 17; }
__attribute__((noinline)) static uint64_t tgt6(uint64_t x) { return (x ^ 0x3c) + 1; }
__attribute__((noinline)) static uint64_t tgt7(uint64_t x) { return x * 3 + 7; }
__attribute__((noinline)) static uint64_t tgt8(uint64_t x) { return (x >> 1) ^ 0x99; }
__attribute__((noinline)) static uint64_t tgt9(uint64_t x) { return x + 29; }
__attribute__((noinline)) static uint64_t tgt10(uint64_t x) { return x ^ 0x5a5a; }
__attribute__((noinline)) static uint64_t tgt11(uint64_t x) { return (x << 2) - 1; }
__attribute__((noinline)) static uint64_t tgt12(uint64_t x) { return x + 41; }
__attribute__((noinline)) static uint64_t tgt13(uint64_t x) { return x ^ (x >> 5); }
__attribute__((noinline)) static uint64_t tgt14(uint64_t x) { return x + 53; }
__attribute__((noinline)) static uint64_t tgt15(uint64_t x) { return (x ^ 0xdead) + 9; }

typedef uint64_t (*fn_t)(uint64_t);
static fn_t const jtab[16] = {
  tgt0, tgt1, tgt2, tgt3, tgt4, tgt5, tgt6, tgt7,
  tgt8, tgt9, tgt10, tgt11, tgt12, tgt13, tgt14, tgt15
};

int main(void) {
  uint64_t acc = 0x123456789abcdef0ull;

  /* 1. L1D set-conflict dirty eviction (16 ways at 4096B stride -> 64KB, then 32 ways -> forces L1->L2 writebacks & refills) */
  for (int w = 0; w < 32; ++w) {
    uint64_t idx = (uint64_t)w * 512; /* 4096B stride -> same L1D set */
    bigbuf[idx] = 0xa5a5000000000000ull | (uint64_t)w;
    bigbuf[idx + 1] = (uint64_t)w * 0x1111111111111111ull;
  }
  for (int w = 0; w < 32; ++w) {
    uint64_t idx = (uint64_t)w * 512;
    CHECK(bigbuf[idx] == (0xa5a5000000000000ull | (uint64_t)w), 1);
    CHECK(bigbuf[idx + 1] == ((uint64_t)w * 0x1111111111111111ull), 2);
    acc ^= bigbuf[idx] ^ bigbuf[idx + 1];
  }

  /* 2. Linear & strided streaming across 128KB (trains L1Prefetcher, SMSPrefetcher, L2 Prefetcher, Sbuffer drain) */
  for (int i = 0; i < 2048; i += 8) {
    bigbuf[i] = (uint64_t)i * 0x9e3779b97f4a7c15ull;
  }
  uint64_t ssum = 0;
  for (int i = 0; i < 2048; i += 8) {
    uint64_t exp = (uint64_t)i * 0x9e3779b97f4a7c15ull;
    CHECK(bigbuf[i] == exp, 3);
    ssum += bigbuf[i];
  }
  acc ^= ssum;

  /* 3. Store-to-load forwarding (full, partial, mixed widths) + cross-64B-cacheline unaligned load/store */
  for (int off = 58; off <= 66; ++off) {
    volatile uint8_t* p = misbuf + off;
    uint64_t pat = 0x1122334455667788ull ^ ((uint64_t)off << 24);
    /* unaligned store crossing 64B boundary (off=58..63) */
    asm volatile("sd %0, 0(%1)" :: "r"(pat), "r"(p) : "memory");
    uint64_t ld64 = 0;
    asm volatile("ld %0, 0(%1)" : "=r"(ld64) : "r"(p) : "memory");
    CHECK(ld64 == pat, 10 + (off - 58));

    /* partial byte/half/word overwrite + full unaligned reload (store-queue partial forwarding) */
    p[2] = 0xeeu;
    uint32_t w32 = 0;
    asm volatile("lwu %0, 1(%1)" : "=r"(w32) : "r"(p) : "memory");
    uint64_t exp64 = (pat & ~(0xffull << 16)) | (0xeeull << 16);
    CHECK(w32 == (uint32_t)((exp64 >> 8) & 0xffffffffull), 20);
    asm volatile("ld %0, 0(%1)" : "=r"(ld64) : "r"(p) : "memory");
    CHECK(ld64 == exp64, 21);
    acc ^= ld64 ^ w32;
  }

  /* 4. Speculative Load-after-Store RAW violation trigger (store address depends on slow mul chain, younger load reads same addr) */
  for (int iter = 0; iter < 16; ++iter) {
    volatile uint64_t* base = &bigbuf[100 + iter];
    *base = 0x1000ull + (uint64_t)iter;
    uint64_t idx = (uint64_t)iter;
    /* slow dependency chain computing offset 0 */
    uint64_t d = (idx + 7) * 13;
    d = (d * 17) ^ (d >> 3);
    uint64_t zero_off = (d ^ d);
    volatile uint64_t* st_ptr = base + zero_off;
    uint64_t new_val = 0xbeef0000ull + (uint64_t)iter;
    *st_ptr = new_val;
    uint64_t got = *base;
    CHECK(got == new_val, 30);
    acc ^= got;
  }

  /* 5. Fence.i + atomic Zacas (amocas.w / amocas.d) on dirty cacheline */
  {
    volatile uint64_t* line = &bigbuf[4096];
    for (int i = 0; i < 8; ++i) line[i] = 0xdeadbeef00000000ull + (uint64_t)i;
    uint64_t exp = 0xdeadbeef00000003ull, des = 0x1122334455667788ull;
    asm volatile("amocas.d %0, %1, (%2)" : "+r"(exp) : "r"(des), "r"(&line[3]) : "memory");
    CHECK(exp == 0xdeadbeef00000003ull && line[3] == des, 35);
    asm volatile("fence rw, rw\n fence.i" ::: "memory");
  }

  /* 6. BPU stress: RAS deep recursion (depth 20 > typical RAS shadow) + ITTage indirect jumps + Tage_SC correlated branches */
  uint64_t rres = ras_recurse(20, acc);
  acc ^= rres;

  uint32_t lfsr = 0x1234u;
  for (int i = 0; i < 200; ++i) {
    lfsr = (lfsr >> 1) ^ (-(lfsr & 1u) & 0xb400u);
    /* periodic + pseudo-random target sequence to train then mispredict ITTage */
    unsigned idx = (i < 128) ? (unsigned)(i & 15) : (unsigned)(lfsr & 15u);
    acc = jtab[idx](acc);
    /* correlated branches for Tage_SC */
    int c1 = (i % 3 == 0);
    int c2 = (i % 5 == 0);
    int c3 = (lfsr & 1);
    if (c1) acc += 3;
    if (c2) acc ^= 0x55;
    if (c1 && c2) acc += 19;
    if (c3) acc = (acc << 1) | (acc >> 63);
    else acc ^= (uint64_t)i * 11;
  }

  sink = acc;
  return (acc == 0) ? 99 : 0;
}
