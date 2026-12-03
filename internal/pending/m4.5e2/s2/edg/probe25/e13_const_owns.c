#include <cerastes.h>
#include <stddef.h>
int f(const int *p, int n) CERASTES_REQUIRES(n > 2 && cerastes_owns(p[1])) { return 0; }
