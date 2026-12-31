#include <cerastes.h>
#include <limits.h>
int f(void) CERASTES_ENSURES(r, r == INT_MAX) { return INT_MAX; }
