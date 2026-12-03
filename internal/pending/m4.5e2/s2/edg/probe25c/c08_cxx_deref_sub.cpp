#include <cerastes.h>
#include <stddef.h>
int f(int *p, int n) CERASTES_REQUIRES(n > 2 && cerastes::owns(*(p - 1))) { return 0; }
