#include <cerastes.h>
#define ONE 1
int g(int a) CERASTES_REQUIRES(a > 0
#pragma push_macro("ONE")
) CERASTES_ENSURES(r, r == a) { return a; }
#undef ONE
#define ONE 2
int h(int a) CERASTES_REQUIRES(a > 0
#pragma pop_macro("ONE")
) CERASTES_ENSURES(r, r == a) { return a; }
int f(void) CERASTES_ENSURES(r, r == 1) { return ONE; }
