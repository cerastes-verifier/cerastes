#include <stdlib.h>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 3) { return abs(-3); }
