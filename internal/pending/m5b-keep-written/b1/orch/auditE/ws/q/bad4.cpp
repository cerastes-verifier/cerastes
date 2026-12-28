#include <cerastes.h>
unsigned long f(void) CERASTES_ENSURES(r, r == 4) { __UINT_FAST32_TYPE__ x = 0; return sizeof(x); }
