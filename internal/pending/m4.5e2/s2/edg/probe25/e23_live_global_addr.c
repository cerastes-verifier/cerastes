#include <cerastes.h>
#include <stddef.h>
int g;
int f(int n) CERASTES_REQUIRES(n > 2 && cerastes_live(&g)) { return 0; }
