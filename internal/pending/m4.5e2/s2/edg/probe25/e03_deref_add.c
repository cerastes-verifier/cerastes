#include <cerastes.h>
#include <stddef.h>
int f(int *p, int n, int k) CERASTES_REQUIRES(n > 2 && k >= 0 && cerastes_owns(*(p + k))) { return 0; }
