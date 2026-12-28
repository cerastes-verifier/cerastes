#include <cstdlib>
#include <cerastes.h>
int g() { extern int vlibc_abs; return 1; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
