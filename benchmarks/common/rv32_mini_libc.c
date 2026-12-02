#include <stddef.h>
#include <stdint.h>
void* memcpy(void* d, const void* s, size_t n){unsigned char* a=d;const unsigned char* b=s;while(n--)*a++=*b++;return d;}
void* memset(void* d, int c, size_t n){unsigned char* a=d;while(n--)*a++=(unsigned char)c;return d;}
void* memmove(void* d, const void* s, size_t n){unsigned char* a=d;const unsigned char* b=s;if(a<b)while(n--)*a++=*b++;else{a+=n;b+=n;while(n--)*--a=*--b;}return d;}
int memcmp(const void* a, const void* b, size_t n){const unsigned char* x=a,*y=b;while(n--){if(*x!=*y)return *x-*y;x++;y++;}return 0;}
size_t strlen(const char* s){size_t n=0;while(s[n])n++;return n;}
int strcmp(const char* a, const char* b){while(*a&&*a==*b){a++;b++;}return (unsigned char)*a-(unsigned char)*b;}
char* strcpy(char* d, const char* s){char* r=d;while((*d++=*s++));return r;}
static unsigned char hb[4096] __attribute__((aligned(8))); static size_t ho=0;
void* malloc(size_t n){n=(n+7)&~7u;if(ho+n>sizeof(hb))return 0;void* p=hb+ho;ho+=n;return p;}
void* calloc(size_t a,size_t b){void* p=malloc(a*b);if(p)memset(p,0,a*b);return p;}
void free(void* p){(void)p;}
void __assert_func(const char* f,int l,const char* fn,const char* e){(void)f;(void)l;(void)fn;(void)e;while(1){}}
