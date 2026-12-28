#include <vlibc/stdlib.h>
#include <vlibc/string.h>
#include <cerastes.h>
int g() CERASTES_ENSURES(r, r == 3) { return vlibc_labs(-3L) == 3 ? 3 : 0; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
