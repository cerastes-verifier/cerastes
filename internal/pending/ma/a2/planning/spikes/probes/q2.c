#include <cerastes.h>
typedef unsigned long u64;
u64 f1(u64 a) { u64 r; CERASTES_ENSURES(nosuch == a) __asm__("" : "=r"(r) : "0"(a)); return r; }
u64 f2(u64 a) { u64 r; CERASTES_ENSURES(res, r == a) __asm__("" : "=r"(r) : "0"(a)); return r; }
struct s { int x; };
u64 f3(u64 a, struct s t) { u64 r; CERASTES_REQUIRES(t) __asm__("" : "=r"(r) : "0"(a)); return r; }
u64 f4(u64 a) { u64 r; CERASTES_INVARIANT(a == a) __asm__("" : "=r"(r) : "0"(a)); return r; }
u64 f5(u64 a) { u64 r; CERASTES_REQUIRES(a++ > 0) __asm__("" : "=r"(r) : "0"(a)); return r; }
CERASTES_REQUIRES(1) __asm__("nop");
