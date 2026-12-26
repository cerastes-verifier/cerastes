#include <cerastes.h>
typedef unsigned long u64;
u64 f1(u64 a) { u64 r; CERASTES_ENSURES(r == a) __asm__("" : "=r"(r) : "0"(a)); return r; }
u64 f2(u64 a, u64 *p) { u64 r = 1;
  CERASTES_REQUIRES(a != 0 && cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p) && r == cerastes_old(r) + a && *p == cerastes_old(*p))
  __asm__ volatile("addq %1, %0" : "+r"(r) : "r"(a), "r"(p) : "cc", "memory"); return r; }
