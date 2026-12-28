#include <cstdlib>
#include <cerastes.h>
int g() { typedef int vlibc_abs; vlibc_abs v = 1; return v; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
