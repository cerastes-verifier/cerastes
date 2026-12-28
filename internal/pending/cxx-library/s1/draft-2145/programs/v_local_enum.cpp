#include <cstdlib>
#include <cerastes.h>
int g() { enum { vlibc_abs = 1 }; return vlibc_abs; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
