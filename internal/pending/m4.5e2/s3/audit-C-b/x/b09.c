#include <cerastes.h>
#include <stdlib.h>
void el(int *b CERASTES_OWNING, int *p, int i) CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i) CERASTES_ENSURES(cerastes_owns(p[i])) { free(b); p[i] = 0; }
