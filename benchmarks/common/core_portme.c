#include "coremark.h"
#include "core_portme.h"

volatile ee_s32 seed1_volatile = 0x0;
volatile ee_s32 seed2_volatile = 0x0;
volatile ee_s32 seed3_volatile = 0x66;
volatile ee_s32 seed4_volatile = ITERATIONS;
volatile ee_s32 seed5_volatile = 0;

ee_u32 default_num_contexts = 1;
static uint64_t start_time_val, stop_time_val;

static inline uint64_t read_cycles(void) {
  uint64_t v;
#if __riscv_xlen == 64
  __asm__ volatile ("csrr %0, mcycle" : "=r"(v));
#else
  uint32_t lo;
  __asm__ volatile ("csrr %0, mcycle" : "=r"(lo));
  v = lo;
#endif
  return v;
}

void start_time(void) { start_time_val = read_cycles(); }
void stop_time(void) { stop_time_val = read_cycles(); }
CORE_TICKS get_time(void) { return stop_time_val - start_time_val; }
secs_ret time_in_secs(CORE_TICKS ticks) { return (secs_ret)ticks / (secs_ret)EE_TICKS_PER_SEC; }

void portable_init(core_portable *p, int *argc, char *argv[]) {
  (void)argc; (void)argv;
  p->portable_id = 1;
}
void portable_fini(core_portable *p) { p->portable_id = 0; }
int ee_printf(const char *fmt, ...) { (void)fmt; return 0; }
