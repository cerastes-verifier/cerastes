#include <cstdlib>
#include <cerastes.h>
int g() { int vlibc_abs(int); return 1; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
