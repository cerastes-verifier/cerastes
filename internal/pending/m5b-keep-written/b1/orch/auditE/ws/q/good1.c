#include <stdint.h>
#include <cerastes.h>
long f(void) CERASTES_ENSURES(r, r == 8) { int_fast16_t a = INT_FAST16_MAX; uint_fast32_t b = UINT_FAST32_MAX; return (long)sizeof(a); }
