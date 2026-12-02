#include <stddef.h>
#include <stdint.h>

extern int main(int argc, char** argv);
extern void thread_entry(int cid, int nc);
extern void __attribute__((noreturn)) tohost_exit(uintptr_t code);
extern void* memcpy(void* d, const void* s, size_t n);
extern void* memset(void* d, int c, size_t n);

// Suppress HTIF console I/O (which spins waiting on fromhost in cached DRAM on XiangShan).
void __wrap_printstr(const char* s) { (void)s; }
int __wrap_putchar(int ch) { return ch; }
int __wrap_printf(const char* fmt, ...) { (void)fmt; return 0; }

// Replace _init from syscalls.c so stats are not printed via HTIF and pass/fail trace symbols are exported.
void __wrap__init(int cid, int nc) {
  extern char _tdata_begin, _tdata_end, _tbss_end;
  register char* tp asm("tp");
  size_t tdata_sz = (size_t)(&_tdata_end - &_tdata_begin);
  if (tdata_sz) memcpy(tp, &_tdata_begin, tdata_sz);
  size_t tbss_sz = (size_t)(&_tbss_end - &_tdata_end);
  if (tbss_sz) memset(tp + tdata_sz, 0, tbss_sz);
  thread_entry(cid, nc);
  int ret = main(0, 0);
  if (ret == 0) {
    asm volatile(".globl verimod_pass\nverimod_pass:\n nop\n nop\n");
  } else {
    asm volatile(".globl verimod_fail\nverimod_fail:\n nop\n nop\n");
  }
  tohost_exit((uintptr_t)ret);
}
