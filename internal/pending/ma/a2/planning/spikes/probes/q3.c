#include <cerastes.h>
typedef unsigned long u64;
u64 f1(u64 a) { register u64 high = a;
  CERASTES_ENSURES(high == cerastes_old(high) + 1)
  __asm__("incq %0" : "+d"(high)); return high; }
u64 f2(u64 a) { register u64 high = a; u64 high0 = high;
  CERASTES_ENSURES(high == high0 + 1)
  __asm__("incq %0" : "+d"(high)); return high; }
