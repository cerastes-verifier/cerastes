#include "geom.h"
#include "check.h"
int twice(int x) { return 2 * x; }
int g(int x) CERASTES_REQUIRES(0 <= x && x < 10) CERASTES_ENSURES(r, r == 2 * x) { return twice(x); }
int main(void) { return 0; }
