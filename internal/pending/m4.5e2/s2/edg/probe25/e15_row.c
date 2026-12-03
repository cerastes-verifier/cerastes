#include <cerastes.h>
#include <stddef.h>
int f(int (*m)[3], int n) CERASTES_REQUIRES(n > 2 && cerastes_owns(m[1])) { return 0; }
