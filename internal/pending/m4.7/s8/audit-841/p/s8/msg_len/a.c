#include "h.h"
int n(void) CERASTES_ENSURES(r, r == (int)(sizeof(table) / sizeof(table[0]))) { return 3; }
