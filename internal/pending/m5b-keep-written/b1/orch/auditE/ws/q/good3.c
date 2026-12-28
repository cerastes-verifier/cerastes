#include <inttypes.h>
#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == 0) { int_fast16_t a = 0; return (int)a; }
