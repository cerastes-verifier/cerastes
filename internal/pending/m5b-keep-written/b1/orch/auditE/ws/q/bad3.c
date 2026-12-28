#include <cerastes.h>
unsigned long f(void) CERASTES_ENSURES(r, r == 2) { __INT_FAST16_TYPE__ x = 0; return sizeof(x); }
