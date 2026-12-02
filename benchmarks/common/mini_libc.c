#include <stddef.h>
#include <stdint.h>
extern volatile uint64_t tohost;
void* memcpy(void* d, const void* s, size_t n) { unsigned char* a = d; const unsigned char* b = s; while (n--) *a++ = *b++; return d; }
void* memset(void* d, int c, size_t n) { unsigned char* a = d; while (n--) *a++ = (unsigned char)c; return d; }
void* memmove(void* d, const void* s, size_t n) {
  unsigned char* a = d; const unsigned char* b = s;
  if (a < b) while (n--) *a++ = *b++;
  else { a += n; b += n; while (n--) *--a = *--b; }
  return d;
}
int memcmp(const void* a, const void* b, size_t n) {
  const unsigned char* x = a; const unsigned char* y = b;
  while (n--) { if (*x != *y) return *x - *y; x++; y++; }
  return 0;
}
size_t strlen(const char* s) { size_t n = 0; while (s[n]) n++; return n; }
int strcmp(const char* a, const char* b) { while (*a && *a == *b) { a++; b++; } return (unsigned char)*a - (unsigned char)*b; }
int strncmp(const char* a, const char* b, size_t n) { while (n-- && *a && *a == *b) { a++; b++; } return n == (size_t)-1 ? 0 : (unsigned char)*a - (unsigned char)*b; }
char* strcpy(char* d, const char* s) { char* r = d; while ((*d++ = *s++)); return r; }
static unsigned char heap_buf[16 * 1024] __attribute__((aligned(16)));
static size_t heap_off = 0;
void* malloc(size_t n) { n = (n + 15) & ~15ull; if (heap_off + n > sizeof(heap_buf)) return 0; void* p = heap_buf + heap_off; heap_off += n; return p; }
void* calloc(size_t a, size_t b) { void* p = malloc(a * b); if (p) memset(p, 0, a * b); return p; }
void free(void* p) { (void)p; }
static int g_errno = 0;
int* __errno(void) { return &g_errno; }
void exit(int code) {
  uint64_t v = (code == 0) ? 1ull : (((uint64_t)(uint32_t)code << 1) | 1ull);
  __asm__ volatile ("fence rw, rw" ::: "memory");
  tohost = v;
  __asm__ volatile ("fence rw, rw" ::: "memory");
  while (1) {}
}
void __assert_func(const char* f, int l, const char* fn, const char* e) { (void)f; (void)l; (void)fn; (void)e; exit(0xbad1); }
