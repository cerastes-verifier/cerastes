#include <cerastes.h>
int g(int a) CERASTES_REQUIRES(a > 0
#define TWO 2
) CERASTES_ENSURES(r, r == a) { return a; }
int f(void) CERASTES_ENSURES(r, r == 2) { return TWO; }
