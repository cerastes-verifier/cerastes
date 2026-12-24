#include <cerastes.h>
int g(void);
int f(int x) CERASTES_REQUIRES(x > 0
#pragma weak g
) { return x; }
int g(void) CERASTES_ENSURES(r, r == 5) { return 5; }
