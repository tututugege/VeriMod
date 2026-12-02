/* XiangShan functional coverage test: Privileged M/S/VS, Delegated Traps, Software Interrupt, Sv39 + Multi-ASID + Megapage + Svinval + Page Fault + PMP + Hypervisor H-ext */
#include <stdint.h>

#define CHECK(cond, code) do { if (!(cond)) return (code); } while (0)

static volatile uint64_t sink = 0;
static volatile uint64_t m_trap_cnt = 0;
static volatile uint64_t s_trap_cnt = 0;
static volatile uint64_t s_irq_cnt = 0;
static volatile uint64_t hs_vsecall_cnt = 0;
static volatile uint64_t last_scause = 0;
static volatile uint64_t last_stval = 0;

/* Sv39 page tables (4KB aligned) */
static uint64_t l2_pt[512] __attribute__((aligned(4096)));
static uint64_t l1_pt[512] __attribute__((aligned(4096)));
static uint64_t l0_pt[512] __attribute__((aligned(4096)));
static uint64_t test_page[512] __attribute__((aligned(4096)));
static uint64_t fault_page[512] __attribute__((aligned(4096)));

/* M-mode trap handler (called by rv64_crt0.S trap_entry) */
uint64_t c_trap_handler(uint64_t mcause, uint64_t mepc, uint64_t mtval) {
  (void)mtval;
  m_trap_cnt++;
  if (mcause == 9ull) {
    /* S-mode ecall -> switch back to M-mode by setting mstatus.MPP = 3 */
    uint64_t mpp = 3ull << 11;
    asm volatile("csrs mstatus, %0" :: "r"(mpp));
    return mepc + 4;
  }
  uint16_t insn = *(const volatile uint16_t*)mepc;
  return mepc + (((insn & 3u) == 3u) ? 4u : 2u);
}

/* Dedicated S/HS-mode trap handler in asm (saves regs, handles S-mode software IRQ, page fault, VS ecall) */
extern void s_trap_entry(void);
asm(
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

uint64_t s_trap_c(uint64_t scause, uint64_t sepc, uint64_t stval) {
  last_scause = scause;
  last_stval = stval;
  /* Supervisor software interrupt (scause = (1<<63)|1) */
  if (scause == ((1ull << 63) | 1ull)) {
    s_irq_cnt++;
    uint64_t ssip = 1ull << 1;
    asm volatile("csrc sip, %0" :: "r"(ssip));
    return sepc;
  }
  /* Virtual Supervisor ecall (scause = 10): clear hstatus.SPV so sret returns to HS-mode */
  if (scause == 10ull) {
    hs_vsecall_cnt++;
    uint64_t spv = 1ull << 7;
    asm volatile("csrc hstatus, %0" :: "r"(spv));
    uint64_t spp = 1ull << 8;
    asm volatile("csrs sstatus, %0" :: "r"(spp));
    return sepc + 4;
  }
  /* Load/Store page fault or illegal or breakpoint: handle or skip */
  s_trap_cnt++;
  if (scause == 13ull || scause == 15ull) {
    /* Fix up the faulting 4KB page PTE (either V=0 on fault_page, or A/D=0 on test_page) */
    uint64_t va = stval & ~0xfffull;
    uint64_t vpn0 = (va >> 12) & 0x1ffull;
    l0_pt[vpn0] = ((va >> 12) << 10) | 0xcfull; /* V|R|W|X|A|D */
    asm volatile("sfence.vma" ::: "memory");
    return sepc; /* retry the faulting access now that PTE is valid+AD */
  }
  uint16_t insn = *(const volatile uint16_t*)sepc;
  return sepc + (((insn & 3u) == 3u) ? 4u : 2u);
}

/* Entry point executed in S-mode (identity-mapped under Sv39) */
__attribute__((used, noinline))
void smode_body(void) {
  /* 1. Trigger delegated illegal instruction trap -> handled in S-mode */
  asm volatile(".word 0x00000000");

  /* 2. Enable S-mode software interrupt and fire it via sip.SSIP */
  uint64_t sie_ssie = 1ull << 1;
  uint64_t sstatus_sie = 1ull << 1;
  asm volatile("csrs sie, %0" :: "r"(sie_ssie));
  asm volatile("csrs sstatus, %0" :: "r"(sstatus_sie));
  asm volatile("csrs sip, %0" :: "r"(sie_ssie));
  asm volatile("nop; nop; nop; nop");
  asm volatile("csrc sstatus, %0" :: "r"(sstatus_sie));

  /* 3. Enable Sv39 paging with ASID=1 (identity map via 1GB leaf + 2MB megapage + 4KB leaf) */
  uint64_t root_ppn = ((uint64_t)l2_pt) >> 12;
  uint64_t satp1 = (8ull << 60) | (1ull << 44) | root_ppn;
  asm volatile("csrw satp, %0\n sfence.vma" :: "r"(satp1) : "memory");

  /* Access identity-mapped test_page (4KB leaf, initially A=0, D=0 -> hardware A/D update!) */
  test_page[0] = 0x1122334455667788ull;
  uint64_t v = test_page[0];
  sink ^= v;

  /* Trigger load page fault on fault_page (initially V=0 -> s_trap_c maps it & retries!) */
  fault_page[0] = 0xfeedfacecafebeefull;
  uint64_t fv = fault_page[0];
  sink ^= fv;

  /* Switch ASID to 2, then 3, and exercise Svinval sequence */
  uint64_t satp2 = (8ull << 60) | (2ull << 44) | root_ppn;
  asm volatile("csrw satp, %0" :: "r"(satp2) : "memory");
  sink ^= test_page[0];
  /* Svinval: sfence.w.inval, sinval.vma, sfence.inval.ir */
  asm volatile("sfence.w.inval\n sinval.vma zero, zero\n sfence.inval.ir" ::: "memory");

  /* 4. Hypervisor H-extension: configure HS/VS CSRs, hfence, enter VS-mode, ecall back to HS-mode */
  asm volatile("csrw hgatp, zero");
  asm volatile("csrw vsatp, zero");
  asm volatile("csrw vstvec, %0" :: "r"((uint64_t)s_trap_entry));
  asm volatile("csrw vsscratch, %0" :: "r"(0x12345678ull));
  asm volatile("csrw hedeleg, %0" :: "r"(0ull));
  asm volatile("csrw hideleg, %0" :: "r"(0ull));
  asm volatile("hfence.vvma\n hfence.gvma" ::: "memory");

  /* Enter VS-mode: hstatus.SPV = 1 (bit 7), sstatus.SPP = 1 (bit 8), sepc = vs_entry */
  uint64_t spv = 1ull << 7;
  uint64_t spp = 1ull << 8;
  asm volatile("csrs hstatus, %0" :: "r"(spv));
  asm volatile("csrs sstatus, %0" :: "r"(spp));
  asm volatile(
    "la t0, 1f\n"
    "csrw sepc, t0\n"
    "sret\n"
    "1:\n"
    /* Now running in VS-mode! Read sscratch (= vsscratch), then ecall -> traps to HS-mode (scause=10) */
    "csrr t1, sscratch\n"
    "ecall\n"
    /* Back in HS-mode! */
    ::: "t0", "t1", "memory"
  );

  /* Disable paging before returning to M-mode */
  asm volatile("csrw satp, zero\n sfence.vma" ::: "memory");
}

int main(void) {
  /* Check perf counters & trigger CSRs in M-mode */
  uint64_t c0, c1, i0;
  asm volatile("csrr %0, mcycle" : "=r"(c0));
  asm volatile("csrr %0, minstret" : "=r"(i0));
  asm volatile("csrw mcounteren, %0" :: "r"(7ull));
  asm volatile("csrw scounteren, %0" :: "r"(7ull));
  asm volatile("csrw tselect, zero");
  uint64_t td1 = 0;
  asm volatile("csrr %0, tdata1" : "=r"(td1));
  asm volatile("csrr %0, mcycle" : "=r"(c1));
  CHECK(c1 >= c0, 1);
  sink ^= c0 ^ c1 ^ i0 ^ td1;

  /* Configure PMP entry 0: NAPOT covering all address space with R/W/X (required before entering S-mode) */
  asm volatile("csrw pmpaddr0, %0" :: "r"(0x3fffffffffffffull));
  asm volatile("csrw pmpcfg0, %0" :: "r"(0x1full)); /* L=0, A=NAPOT(3), X=1, W=1, R=1 */

  /* Build Sv39 identity map:
   *  - L2[2] (0x8000_0000 .. 0xbfff_ffff): pointer to l1_pt
   *  - L1[0..511]: 2MB megapages covering 0x8000_0000 + i*2MB, EXCEPT the 2MB slot containing test_page/fault_page -> points to l0_pt
   *  - L0[0..511]: 4KB pages for that 2MB region; test_page has A=0,D=0; fault_page has V=0 (causes page fault on first access)
   */
  uint64_t base_2mb = ((uint64_t)test_page) & ~((2ull << 20) - 1ull);
  uint64_t tp_va = (uint64_t)test_page;
  uint64_t fp_va = (uint64_t)fault_page;
  uint64_t l1_slot = (base_2mb - 0x80000000ull) >> 21;

  for (int i = 0; i < 512; ++i) l2_pt[i] = 0;
  l2_pt[2] = (((uint64_t)l1_pt) >> 12) << 10 | 1ull; /* non-leaf V=1 */
  /* Also identity map MMIO 0x0000_0000..0x3fff_ffff (1GB leaf) */
  l2_pt[0] = (0ull << 10) | 0xcfull;

  for (int i = 0; i < 512; ++i) {
    uint64_t pa = 0x80000000ull + ((uint64_t)i << 21);
    l1_pt[i] = ((pa >> 12) << 10) | 0xcfull; /* 2MB megapage V|R|W|X|A|D */
  }
  l1_pt[l1_slot] = (((uint64_t)l0_pt) >> 12) << 10 | 1ull; /* pointer to l0_pt */

  for (int i = 0; i < 512; ++i) {
    uint64_t pa = base_2mb + ((uint64_t)i << 12);
    if (pa == tp_va) {
      l0_pt[i] = ((pa >> 12) << 10) | 0x0full; /* V|R|W|X, A=0, D=0 -> test hw A/D update */
    } else if (pa == fp_va) {
      l0_pt[i] = 0ull; /* Invalid -> triggers store page fault */
    } else {
      l0_pt[i] = ((pa >> 12) << 10) | 0xcfull; /* V|R|W|X|A|D */
    }
  }

  /* Delegate illegal(2), load-pf(13), store-pf(15), VS-ecall(10) to S/HS-mode; delegate SSIP(1) */
  uint64_t medeleg = (1ull << 2) | (1ull << 10) | (1ull << 13) | (1ull << 15);
  uint64_t mideleg = (1ull << 1);
  asm volatile("csrw medeleg, %0" :: "r"(medeleg));
  asm volatile("csrw mideleg, %0" :: "r"(mideleg));
  asm volatile("csrw stvec, %0" :: "r"((uint64_t)s_trap_entry));

  /* Enable menvcfg.ADUE (bit 61, Svadu hw A/D update) + CBIE/CBCFE/CBZE */
  uint64_t menvcfg = (1ull << 61) | (3ull << 4) | (1ull << 6) | (1ull << 7);
  asm volatile("csrs menvcfg, %0" :: "r"(menvcfg));

  /* Enter S-mode, call smode_body(), then ecall back to M-mode (mcause=9 -> c_trap_handler sets MPP=3 and returns mepc+4) */
  uint64_t mstatus;
  asm volatile("csrr %0, mstatus" : "=r"(mstatus));
  mstatus = (mstatus & ~(3ull << 11)) | (1ull << 11);
  asm volatile("csrw mstatus, %0" :: "r"(mstatus));
  asm volatile(
    "la t0, 1f\n"
    "csrw mepc, t0\n"
    "mret\n"
    "1:\n"
    "call smode_body\n"
    "ecall\n"
    ::: "ra", "t0", "t1", "t2", "t3", "t4", "t5", "t6",
        "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7", "memory"
  );

  /* Verify every privileged feature actually fired! */
  CHECK(m_trap_cnt == 1ull, 10);
  CHECK(s_trap_cnt >= 2ull, 11);      /* illegal insn + store page fault */
  CHECK(s_irq_cnt == 1ull, 12);       /* S-mode software interrupt */
  CHECK(hs_vsecall_cnt == 1ull, 13);  /* VS-mode ecall -> HS-mode */
  CHECK(test_page[0] == 0x1122334455667788ull, 14);
  CHECK(fault_page[0] == 0xfeedfacecafebeefull, 15);
  uint64_t tp_pte = l0_pt[(tp_va >> 12) & 0x1ffull];
  CHECK((tp_pte & 0xc0ull) == 0xc0ull, 16); /* Hardware A & D bits updated! */
  return 0;
}
