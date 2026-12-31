#include <cerastes.h>
#include <stdlib.h>
struct board { int n; int m[2][2]; };
struct board mk(void) CERASTES_ENSURES(r, r.n == 3) { struct board b = {3, {{1, 2}, {3, 4}}}; return b; }
int f(void) { return mk().m[1][0]; }
