#include <cerastes.h>
#define V 1
int f(int x) CERASTES_REQUIRES(x > 0
#undef V
#define V 2
) { return x; }
int g(void) CERASTES_ENSURES(r, r == 2) { return V; }
