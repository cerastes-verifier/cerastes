#include <cerastes.h>
int f(int x) CERASTES_REQUIRES(x > 0) CERASTES_ENSURES(r, r == x) { return x; }
