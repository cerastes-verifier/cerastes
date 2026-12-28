#include <inttypes.h>
#include <cerastes.h>
#define MINE PRId32
#define VER __VERSION__
#define PAIR "ab" "cd"
#define ID(x) x
unsigned long a(void) CERASTES_ENSURES(r, r == 2) { return sizeof(MINE); }
unsigned long b(void) CERASTES_ENSURES(r, r > 1) { return sizeof(VER); }
unsigned long c(void) CERASTES_ENSURES(r, r == 5) { return sizeof(PAIR); }
unsigned long d(void) CERASTES_ENSURES(r, r == 4) { return sizeof(ID("abc")); }
unsigned long e(void) CERASTES_ENSURES(r, r > 1) { return sizeof(ID(__VERSION__)); }
