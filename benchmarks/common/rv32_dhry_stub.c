#include <stdint.h>
void setStats(int en) { (void)en; }
unsigned long rdcycle(void) { uint32_t v; __asm__ volatile("csrr %0, mcycle":"=r"(v)); return v; }
unsigned long rdinstret(void) { uint32_t v; __asm__ volatile("csrr %0, minstret":"=r"(v)); return v; }
long time(void) { return (long)rdcycle(); }
int printf(const char* s, ...) { (void)s; return 0; }
