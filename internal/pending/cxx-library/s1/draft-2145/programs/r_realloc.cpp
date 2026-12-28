#include <cstdlib>
#include <cerastes.h>
int vlibc_realloc(const void*, int) { return 1; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
