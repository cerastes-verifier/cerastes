#include <cstdlib>
#include <cerastes.h>
int g() CERASTES_ENSURES(r, r == 3) { return vlibc_abs(-3); }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
