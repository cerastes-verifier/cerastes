#include <cerastes.h>
typedef unsigned long u64;
u64 f1(u64 a) { u64 r = 0; CERASTES_CHECK(a == a); __asm__("" : "=r"(r) : "0"(a)); return r; }
u64 f2(const u64 a) { const u64 r = 0; __asm__("" : "=r"(r) : "0"(a)); return r; }
void f3(void) { __asm__("nop" : : : "rsp"); }
void f4(void) { __asm__("nop" : : : "rbx", "redzone"); }
void f5(void) { u64 x; __asm__("nop" : "=@ccc"(x)); (void)x; }
u64 f6(u64 a) { u64 r; __asm__("" : "=r,m"(r) : "0,0"(a)); return r; }
u64 f7(u64 a) { u64 r; __asm__("" : [out] "=&r"(r) : [in] "r"(a)); return r; }
void f8(void) { __asm__ goto("jmp %l0" : : : : out); out: return; }
