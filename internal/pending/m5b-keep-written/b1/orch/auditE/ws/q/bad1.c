#include <cerastes.h>
long f(void) CERASTES_ENSURES(r, r == 32767) { return __INT_FAST16_MAX__; }
