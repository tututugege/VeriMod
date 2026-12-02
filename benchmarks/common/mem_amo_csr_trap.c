#include <stdint.h>
static volatile uint64_t buf[4096] __attribute__((aligned(64)));
static volatile uint64_t trap_cnt = 0;
volatile uint64_t mem_stress_sink = 0;

uint64_t c_trap_handler(uint64_t mcause, uint64_t mepc, uint64_t mtval) {
  (void)mtval;
  trap_cnt += (mcause + 1);
  uint16_t insn = *(const volatile uint16_t*)mepc;
  return mepc + (((insn & 3u) == 3u) ? 4u : 2u);
}

int main(void) {
  uint64_t acc = 0;
  for (int i = 0; i < 64; ++i) {
    int idx = (i * 64) & 4095;
    buf[idx] = 0x1122334455667788ull ^ (uint64_t)i * 0x9e3779b97f4a7c15ull;
    volatile uint8_t* bp = (volatile uint8_t*)&buf[idx];
    volatile uint16_t* hp = (volatile uint16_t*)&buf[idx];
    volatile uint32_t* wp = (volatile uint32_t*)&buf[idx];
    bp[3] = (uint8_t)(i + 7);
    hp[1] ^= 0x5a5au;
    wp[0] += (uint32_t)i;
    acc ^= buf[idx] + bp[3] + hp[1] + wp[0];
  }
  volatile uint64_t atom = 100;
  uint64_t old = 0;
  asm volatile("amoadd.d %0, %1, (%2)" : "=r"(old) : "r"(23ull), "r"(&atom) : "memory");
  acc ^= old ^ atom;
  asm volatile("amoxor.d %0, %1, (%2)" : "=r"(old) : "r"(0xffull), "r"(&atom) : "memory");
  acc ^= old ^ atom;
  asm volatile("amoswap.d %0, %1, (%2)" : "=r"(old) : "r"(0x1234ull), "r"(&atom) : "memory");
  acc ^= old ^ atom;
  for (int tries = 0; tries < 8; ++tries) {
    uint64_t v, sc_res;
    asm volatile("lr.d %0, (%2)\n addi %0, %0, 5\n sc.d %1, %0, (%2)"
                 : "=&r"(v), "=&r"(sc_res) : "r"(&atom) : "memory");
    if (sc_res == 0) { acc ^= v; break; }
  }
  uint64_t misa = 0, mscr = 0xdeadbeefcafebabeull, mscr_rd = 0;
  asm volatile("csrr %0, misa" : "=r"(misa));
  asm volatile("csrw mscratch, %0" :: "r"(mscr));
  asm volatile("csrr %0, mscratch" : "=r"(mscr_rd));
  if (mscr_rd != mscr) return 2;
  acc ^= misa ^ mscr_rd;
  asm volatile("ecall");
  asm volatile(".word 0x00000000");
  asm volatile("ecall");
  if (trap_cnt == 0) return 3;
  acc ^= trap_cnt;
  uint32_t lfsr = 0xace1u;
  for (int i = 0; i < 400; ++i) {
    lfsr = (lfsr >> 1) ^ (-(lfsr & 1u) & 0xb400u);
    if (lfsr & 1) acc += (uint64_t)lfsr * 3;
    else acc ^= (uint64_t)lfsr * 7;
    if (lfsr & 4) acc = (acc << 3) | (acc >> 61);
  }
  mem_stress_sink = acc;
  return (acc == 0) ? 1 : 0;
}
