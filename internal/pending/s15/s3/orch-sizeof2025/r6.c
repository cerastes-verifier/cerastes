#include <inttypes.h>
#include <cerastes.h>
unsigned long a(void) CERASTES_ENSURES(r, r == 2) { return sizeof(PRId32); }
unsigned long b(void) CERASTES_ENSURES(r, r == 2) { return sizeof PRId32; }
unsigned long c(void) CERASTES_ENSURES(r, r > 1) { return sizeof(PRId64); }
unsigned long d(void) CERASTES_ENSURES(r, r > 1) { return sizeof(__VERSION__); }
