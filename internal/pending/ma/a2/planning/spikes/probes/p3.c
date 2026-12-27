#include <cerastes.h>
typedef unsigned long u64;
u64 f1(u64 a) { u64 r; CERASTES_ENSURES(r == a) __asm__("" : "=r"(r) : "0"(a)); return r; }
