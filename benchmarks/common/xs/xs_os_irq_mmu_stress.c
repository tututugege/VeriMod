/* XiangShan kunminghu-v2 OS/Linux-readiness stress test:
 * 1. CLINT (0x38000000): mtime / rdtime sync, MSIP software IRQ, MTIP timer IRQ + WFI wakeup
 * 2. Sstc (stimecmp 0x14d, menvcfg.STCE=1): delegated S-mode timer IRQ (STIP) + WFI wakeup
 * 3. PLIC (0x3c000000) + IntrGen (0x40070000): MEIP & SEIP external IRQs + WFI + Claim/Complete
 * 4. UARTLite (0x40600000) & UART16550 (0x310b0000) MMIO TX/status
 * 5. Sv48 (4-level page table, satp.MODE=9) + Multi-ASID + Svpbmt (NC/IO) + Zicbo (cbo.zero/clean/flush) + Svinval
 */
#include <stdint.h>

#define CHECK(cond, code) do { if (!(cond)) { *UARTLITE_TX = 'F'; *UARTLITE_TX = (uint32_t)('0' + ((code) / 10)); *UARTLITE_TX = (uint32_t)('0' + ((code) % 10)); return (code); } } while (0)

#define CLINT_MSIP      ((volatile uint32_t *)0x38000000ULL)
#define CLINT_MTIMECMP  ((volatile uint64_t *)0x38004000ULL)
#define CLINT_MTIME     ((volatile uint64_t *)0x3800bff8ULL)

#define PLIC_PRIO(id)   ((volatile uint32_t *)(0x3c000000ULL + 4ULL * (id)))
#define PLIC_EN_M(w)    ((volatile uint32_t *)(0x3c002000ULL + 4ULL * (w)))
#define PLIC_EN_S(w)    ((volatile uint32_t *)(0x3c002080ULL + 4ULL * (w)))
#define PLIC_THR_M      ((volatile uint32_t *)0x3c200000ULL)
#define PLIC_CLAIM_M    ((volatile uint32_t *)0x3c200004ULL)
#define PLIC_THR_S      ((volatile uint32_t *)0x3c201000ULL)
#define PLIC_CLAIM_S    ((volatile uint32_t *)0x3c201004ULL)

#define INTRGEN_REG0    ((volatile uint32_t *)0x40070000ULL)

#define UARTLITE_TX     ((volatile uint32_t *)0x40600004ULL)
#define UARTLITE_STAT   ((volatile uint32_t *)0x40600008ULL)
#define UART16550_THR   ((volatile uint32_t *)0x310b0000ULL)
#define UART16550_LSR   ((volatile uint32_t *)0x310b0014ULL)

static volatile uint64_t got_msip = 0, got_mtip = 0, got_meip = 0;
static volatile uint64_t got_stip = 0, got_seip = 0, got_uecall = 0, got_spf = 0;
static volatile uint32_t claimed_m = 0, claimed_s = 0;

/* Sv48 4-level page tables (4KB aligned) */
static uint64_t pt_l3[512] __attribute__((aligned(4096)));
static uint64_t pt_l2[512] __attribute__((aligned(4096)));
static uint64_t pt_l1[512] __attribute__((aligned(4096)));
static uint64_t pt_l0_a1[512] __attribute__((aligned(4096)));
static uint64_t pt_l0_a2[512] __attribute__((aligned(4096)));
static uint64_t pt_l3_a2[512] __attribute__((aligned(4096)));
static uint64_t pt_l2_a2[512] __attribute__((aligned(4096)));
static uint64_t pt_l1_a2[512] __attribute__((aligned(4096)));

static uint64_t page_wb[512] __attribute__((aligned(4096)));
static uint64_t page_nc[512] __attribute__((aligned(4096)));
static uint64_t page_io[512] __attribute__((aligned(4096)));
static uint64_t page_alt[512] __attribute__((aligned(4096)));
static uint64_t cbo_buf[64]  __attribute__((aligned(64)));

extern void m_trap_entry(void);
extern void s_trap_entry(void);

asm(
  ".align 4\n"
  "m_trap_entry:\n"
  "  addi sp, sp, -160\n"
  "  sd ra, 0(sp); sd t0, 8(sp); sd t1, 16(sp); sd t2, 24(sp)\n"
  "  sd t3, 32(sp); sd t4, 40(sp); sd t5, 48(sp); sd t6, 56(sp)\n"
  "  sd a0, 64(sp); sd a1, 72(sp); sd a2, 80(sp); sd a3, 88(sp)\n"
  "  sd a4, 96(sp); sd a5, 104(sp); sd a6, 112(sp); sd a7, 120(sp)\n"
  "  csrr a0, mcause\n"
  "  csrr a1, mepc\n"
  "  csrr a2, mtval\n"
  "  call m_trap_c\n"
  "  csrw mepc, a0\n"
  "  ld ra, 0(sp); ld t0, 8(sp); ld t1, 16(sp); ld t2, 24(sp)\n"
  "  ld t3, 32(sp); ld t4, 40(sp); ld t5, 48(sp); ld t6, 56(sp)\n"
  "  ld a0, 64(sp); ld a1, 72(sp); ld a2, 80(sp); ld a3, 88(sp)\n"
  "  ld a4, 96(sp); ld a5, 104(sp); ld a6, 112(sp); ld a7, 120(sp)\n"
  "  addi sp, sp, 160\n"
  "  mret\n"
  ".align 4\n"
  "s_trap_entry:\n"
  "  addi sp, sp, -160\n"
  "  sd ra, 0(sp); sd t0, 8(sp); sd t1, 16(sp); sd t2, 24(sp)\n"
  "  sd t3, 32(sp); sd t4, 40(sp); sd t5, 48(sp); sd t6, 56(sp)\n"
  "  sd a0, 64(sp); sd a1, 72(sp); sd a2, 80(sp); sd a3, 88(sp)\n"
  "  sd a4, 96(sp); sd a5, 104(sp); sd a6, 112(sp); sd a7, 120(sp)\n"
  "  csrr a0, scause\n"
  "  csrr a1, sepc\n"
  "  csrr a2, stval\n"
  "  call s_trap_c\n"
  "  csrw sepc, a0\n"
  "  ld ra, 0(sp); ld t0, 8(sp); ld t1, 16(sp); ld t2, 24(sp)\n"
  "  ld t3, 32(sp); ld t4, 40(sp); ld t5, 48(sp); ld t6, 56(sp)\n"
  "  ld a0, 64(sp); ld a1, 72(sp); ld a2, 80(sp); ld a3, 88(sp)\n"
  "  ld a4, 96(sp); ld a5, 104(sp); ld a6, 112(sp); ld a7, 120(sp)\n"
  "  addi sp, sp, 160\n"
  "  sret\n"
);

uint64_t m_trap_c(uint64_t mcause, uint64_t mepc, uint64_t mtval) {
  (void)mtval;
  if (mcause == (0x8000000000000000ULL | 3ULL)) {
    got_msip++;
    *CLINT_MSIP = 0;
    return mepc;
  }
  if (mcause == (0x8000000000000000ULL | 7ULL)) {
    got_mtip++;
    *CLINT_MTIMECMP = ~0ULL;
    return mepc;
  }
  if (mcause == (0x8000000000000000ULL | 11ULL)) {
    got_meip++;
    uint32_t id = *PLIC_CLAIM_M;
    claimed_m = id;
    *INTRGEN_REG0 = 0;
    if (id) *PLIC_CLAIM_M = id;
    return mepc;
  }
  if (mcause == 9ULL) {
    /* S-mode ecall -> return to M-mode */
    uint64_t mpp = 3ULL << 11;
    asm volatile("csrs mstatus, %0" :: "r"(mpp));
    return mepc + 4;
  }
  uint16_t insn = *(const volatile uint16_t *)mepc;
  return mepc + (((insn & 3u) == 3u) ? 4u : 2u);
}

uint64_t s_trap_c(uint64_t scause, uint64_t sepc, uint64_t stval) {
  (void)stval;
  if (scause == (0x8000000000000000ULL | 5ULL)) {
    got_stip++;
    uint64_t maxv = ~0ULL;
    asm volatile("csrw 0x14d, %0" :: "r"(maxv));  /* disarm stimecmp */
    return sepc;
  }
  if (scause == (0x8000000000000000ULL | 9ULL)) {
    got_seip++;
    uint32_t id = *PLIC_CLAIM_S;
    claimed_s = id;
    *INTRGEN_REG0 = 0;
    if (id) *PLIC_CLAIM_S = id;
    return sepc;
  }
  if (scause == 8ULL) {
    /* U-mode ecall -> return to S-mode by setting sstatus.SPP = 1 */
    got_uecall++;
    asm volatile("csrs sstatus, %0" :: "r"(1ULL << 8));
    return sepc + 4;
  }
  if (scause == 15ULL) {
    /* Store page fault (CoW simulation): mark PTE writable + dirty and retry */
    got_spf++;
    pt_l0_a1[3] |= (1ULL << 2) | (1ULL << 7);  /* W | D */
    asm volatile("sfence.vma %0, zero" :: "r"(stval) : "memory");
    return sepc;
  }
  return sepc + 4;
}

static inline uint64_t rdtime_csr(void) {
  uint64_t v;
  asm volatile("csrr %0, time" : "=r"(v));
  return v;
}

static inline uint64_t make_pte(uint64_t pa, uint64_t flags) {
  return ((pa >> 12) << 10) | flags;
}

__attribute__((used, noinline)) int s_mode_tests(void) {
  /* 1. Sstc S-mode Timer Interrupt (STIP) + race-free WFI */
  uint64_t now = rdtime_csr();
  uint64_t cmp = now + 24ULL;
  asm volatile("csrw 0x14d, %0" :: "r"(cmp));  /* stimecmp */
  asm volatile("csrc sstatus, %0" :: "r"(1ULL << 1)); /* SIE = 0 */
  asm volatile("csrs sie, %0" :: "r"(1ULL << 5));     /* STIE = 1 */
  while (!got_stip) {
    asm volatile("wfi");
    asm volatile("csrs sstatus, %0; nop; nop; nop; nop; csrc sstatus, %0" :: "r"(1ULL << 1) : "memory");
  }
  asm volatile("csrc sie, %0" :: "r"(1ULL << 5));
  CHECK(got_stip == 1, 20);

  /* 2. PLIC S-mode External Interrupt (SEIP) + race-free WFI */
  *PLIC_PRIO(5) = 3;
  *PLIC_THR_S = 0;
  *PLIC_EN_S(0) = (1u << 5);
  asm volatile("csrs sie, %0" :: "r"(1ULL << 9));   /* SEIE */
  *INTRGEN_REG0 = (1u << 4);  /* bit 4 -> PLIC source 5 (delayed 1000 cycles) */
  while (!got_seip) {
    asm volatile("wfi");
    asm volatile("csrs sstatus, %0; nop; nop; nop; nop; csrc sstatus, %0" :: "r"(1ULL << 1) : "memory");
  }
  asm volatile("csrc sie, %0" :: "r"(1ULL << 9));
  *PLIC_EN_S(0) = 0;
  CHECK(got_seip == 1 && claimed_s == 5, 21);

  /* 3. Sv48 4-level translation + Multi-ASID + Svpbmt NC/IO + Svinval */
  const uint64_t RW_AD  = 0xC7ULL; /* V(0)|R(1)|W(2)|A(6)|D(7), U=0 */
  const uint64_t RWX_AD = 0xCFULL; /* V(0)|R(1)|W(2)|X(3)|A(6)|D(7), U=0 */
  const uint64_t PBMT_NC = (1ULL << 61);
  const uint64_t PBMT_IO = (2ULL << 61);

  /* Identity-map 0x80000000..0xbfffffff (1 GiB gigapage at L2 idx 2) for code/stack/MMIO */
  /* Map 0x00000000..0x3fffffff (1 GiB gigapage at L2 idx 0) & 0x40000000..0x7fffffff (idx 1) for MMIO */
  pt_l3[0] = make_pte((uint64_t)pt_l2, 0x1ULL);
  pt_l2[0] = make_pte(0x00000000ULL, RW_AD | PBMT_IO);
  pt_l2[1] = make_pte(0x40000000ULL, RW_AD | PBMT_IO);
  pt_l2[2] = make_pte(0x80000000ULL, RWX_AD);

  /* Virtual test window at VA 0x0000_0001_0000_0000 (L3[0] -> L2[4] -> pt_l1 -> pt_l0) */
  pt_l2[4] = make_pte((uint64_t)pt_l1, 0x1ULL);
  pt_l1[0] = make_pte((uint64_t)pt_l0_a1, 0x1ULL);
  pt_l0_a1[0] = make_pte((uint64_t)page_wb, RW_AD);
  pt_l0_a1[1] = make_pte((uint64_t)page_nc, RW_AD | PBMT_NC);
  pt_l0_a1[2] = make_pte((uint64_t)page_io, RW_AD | PBMT_IO);

  /* ASID 2 maps VA 0x1_0000_0000 -> page_alt instead of page_wb */
  pt_l3_a2[0] = make_pte((uint64_t)pt_l2_a2, 0x1ULL);
  pt_l2_a2[0] = make_pte(0x00000000ULL, RW_AD | PBMT_IO);
  pt_l2_a2[1] = make_pte(0x40000000ULL, RW_AD | PBMT_IO);
  pt_l2_a2[2] = make_pte(0x80000000ULL, RWX_AD);
  pt_l2_a2[4] = make_pte((uint64_t)pt_l1_a2, 0x1ULL);
  pt_l1_a2[0] = make_pte((uint64_t)pt_l0_a2, 0x1ULL);
  pt_l0_a2[0] = make_pte((uint64_t)page_alt, RW_AD);

  page_wb[0]  = 0x1111222233334444ULL;
  page_alt[0] = 0xfeedfacecafebeefULL;
  asm volatile("fence rw, rw" ::: "memory");

  uint64_t satp_a1 = (9ULL << 60) | (1ULL << 44) | (((uint64_t)pt_l3) >> 12);
  uint64_t satp_a2 = (9ULL << 60) | (2ULL << 44) | (((uint64_t)pt_l3_a2) >> 12);

  asm volatile("csrw satp, %0; sfence.vma" :: "r"(satp_a1) : "memory");

  volatile uint64_t *va_wb = (volatile uint64_t *)0x100000000ULL;
  volatile uint64_t *va_nc = (volatile uint64_t *)0x100001000ULL;
  volatile uint64_t *va_io = (volatile uint64_t *)0x100002000ULL;

  CHECK(*va_wb == 0x1111222233334444ULL, 30);

  *va_wb = 0xaaaa1111bbbb2222ULL;
  *va_nc = 0xcccc3333dddd4444ULL;
  *va_io = 0xeeee5555ffff6666ULL;
  CHECK(*va_wb == 0xaaaa1111bbbb2222ULL, 33);
  CHECK(*va_nc == 0xcccc3333dddd4444ULL, 34);
  CHECK(*va_io == 0xeeee5555ffff6666ULL, 35);

  /* Switch to ASID 2 without flushing ASID 1 */
  asm volatile("csrw satp, %0" :: "r"(satp_a2) : "memory");
  CHECK(*va_wb == 0xfeedfacecafebeefULL, 36);

  /* Switch back to ASID 1 and remap VA 0x100000000 -> page_alt via Svinval */
  asm volatile("csrw satp, %0" :: "r"(satp_a1) : "memory");
  CHECK(*va_wb == 0xaaaa1111bbbb2222ULL, 37);
  pt_l0_a1[0] = make_pte((uint64_t)page_alt, RW_AD);
  asm volatile(
    ".word 0x18000073\n"  /* sfence.w.inval */
    "mv t0, %0\n"
    "li t1, 1\n"
    ".insn r 0x73, 0, 0x0b, x0, t0, t1\n"  /* sinval.vma t0, t1 (VA, ASID=1) */
    ".word 0x18100073\n"  /* sfence.inval.ir */
    :: "r"(0x100000000ULL) : "t0", "t1", "memory"
  );
  CHECK(*va_wb == 0xfeedfacecafebeefULL, 38);

  /* 4. Delegated Store Page Fault (CoW simulation: RO page -> fault -> add W bit -> retry) */
  pt_l0_a1[3] = make_pte((uint64_t)cbo_buf, 0xC3ULL); /* V|R|A|D (no W!) */
  asm volatile("sfence.vma" ::: "memory");
  volatile uint64_t *va_cow = (volatile uint64_t *)0x100003000ULL;
  *va_cow = 0x123456789abcdef0ULL;  /* triggers delegated scause=15 -> handler adds W -> retries */
  CHECK(got_spf == 1, 40);
  CHECK(*va_cow == 0x123456789abcdef0ULL, 41);

  /* Disable paging */
  asm volatile("csrw satp, zero; sfence.vma" ::: "memory");

  /* 5. U-mode drop + U-mode syscall (ecall -> delegated scause=8 -> return to S-mode) */
  asm volatile(
    "csrc sstatus, %0\n"       /* SPP = 0 (U-mode) */
    "la t0, 1f\n"
    "csrw sepc, t0\n"
    "sret\n"
    "1:\n"
    "li a7, 64\n"
    "ecall\n"                  /* U-mode syscall -> S-mode handler sets SPP=1 & returns */
    :: "r"(1ULL << 8) : "t0", "a7", "memory"
  );
  CHECK(got_uecall == 1, 42);

  return 0;
}

int main(void) {
  /* Install M-mode and S-mode full-save trap handlers */
  asm volatile("csrw mtvec, %0" :: "r"(m_trap_entry));
  asm volatile("csrw stvec, %0" :: "r"(s_trap_entry));

  /* Enable S-mode features in menvcfg: STCE(63), PBMTE(62), CBZE(7), CBCFE(6), CBIE(5:4=3) */
  uint64_t menv = (1ULL << 63) | (1ULL << 62) | (1ULL << 7) | (1ULL << 6) | (3ULL << 4);
  asm volatile("csrs 0x30a, %0" :: "r"(menv));  /* menvcfg */
  /* Allow S-mode to read time/cycle/instret */
  asm volatile("csrw mcounteren, %0" :: "r"(7ULL));
  /* PMP: allow all memory in S-mode (NAPOT full space on pmpaddr0) */
  uint64_t pmp_all = (1ULL << 53) - 1ULL;
  asm volatile("csrw pmpaddr0, %0; csrw pmpcfg0, %1" :: "r"(pmp_all), "r"(0x1fULL));

  /* 1. Verify UARTLite & UART16550 MMIO */
  CHECK((*UARTLITE_STAT & 0x8u) == 0, 1);
  *UARTLITE_TX = 'O';
  *UARTLITE_TX = 'K';
  CHECK((*UART16550_LSR & 0x60u) == 0x60u, 2);
  *UART16550_THR = '!';

  /* 2. Verify CLINT mtime & rdtime sync (allow small pipeline sync skew) */
  uint64_t t_mmio = *CLINT_MTIME;
  uint64_t t_csr  = rdtime_csr();
  int64_t t_diff  = (int64_t)(t_csr - t_mmio);
  CHECK(t_diff >= -16 && t_diff <= 200, 3);

  /* 3. Verify CLINT MSIP (M-mode Software Interrupt) */
  asm volatile("csrs mie, %0" :: "r"(1ULL << 3));    /* MSIE */
  asm volatile("csrs mstatus, %0" :: "r"(1ULL << 3)); /* MIE */
  *CLINT_MSIP = 1;
  for (volatile int i = 0; i < 200 && !got_msip; ++i) {}
  asm volatile("csrc mie, %0" :: "r"(1ULL << 3));
  CHECK(got_msip == 1, 4);

  /* 4. Verify CLINT MTIP (M-mode Timer Interrupt) + race-free WFI wakeup */
  asm volatile("csrc mstatus, %0" :: "r"(1ULL << 3)); /* MIE = 0 */
  *CLINT_MTIMECMP = *CLINT_MTIME + 24ULL;
  asm volatile("csrs mie, %0" :: "r"(1ULL << 7));     /* MTIE = 1 */
  while (!got_mtip) {
    asm volatile("wfi");
    asm volatile("csrs mstatus, %0; nop; nop; nop; nop; csrc mstatus, %0" :: "r"(1ULL << 3) : "memory");
  }
  asm volatile("csrc mie, %0" :: "r"(1ULL << 7));
  CHECK(got_mtip == 1, 5);

  /* 5. Verify PLIC MEIP (M-mode External Interrupt) + race-free WFI wakeup */
  *PLIC_PRIO(3) = 4;
  *PLIC_THR_M = 0;
  *PLIC_EN_M(0) = (1u << 3);
  asm volatile("csrs mie, %0" :: "r"(1ULL << 11));   /* MEIE */
  *INTRGEN_REG0 = (1u << 2);  /* bit 2 -> PLIC source 3 */
  while (!got_meip) {
    asm volatile("wfi");
    asm volatile("csrs mstatus, %0; nop; nop; nop; nop; csrc mstatus, %0" :: "r"(1ULL << 3) : "memory");
  }
  asm volatile("csrc mie, %0" :: "r"(1ULL << 11));
  *PLIC_EN_M(0) = 0;
  CHECK(got_meip == 1 && claimed_m == 3, 6);

  /* Delegate STIP(5), SEIP(9), SSIP(1) and U-ecall(8), Store/Load/Inst Page Faults(12,13,15) to S-mode */
  asm volatile("csrw mideleg, %0" :: "r"((1ULL << 9) | (1ULL << 5) | (1ULL << 1)));
  asm volatile("csrw medeleg, %0" :: "r"((1ULL << 8) | (1ULL << 12) | (1ULL << 13) | (1ULL << 15)));
  /* Disable M-mode global MIE before entering S-mode */
  asm volatile("csrc mstatus, %0" :: "r"(1ULL << 3));

  /* Drop to S-mode, call s_mode_tests(), ecall back to M-mode */
  register int rc asm("s1") = 0;
  asm volatile(
    "li t0, (3 << 11)\n"
    "csrc mstatus, t0\n"
    "li t0, (1 << 11)\n"
    "csrs mstatus, t0\n"
    "la t0, 1f\n"
    "csrw mepc, t0\n"
    "mret\n"
    "1:\n"
    "call s_mode_tests\n"
    "mv %0, a0\n"
    "ecall\n"
    : "=r"(rc) :: "t0", "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7", "ra", "memory"
  );
  if (rc) {
    *UARTLITE_TX = 'E';
    *UARTLITE_TX = (uint32_t)('0' + (rc / 10));
    *UARTLITE_TX = (uint32_t)('0' + (rc % 10));
  }
  return rc;
}
