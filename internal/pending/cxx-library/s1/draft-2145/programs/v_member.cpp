#include <cstdlib>
#include <cerastes.h>
struct S { static int vlibc_abs(long) { return 7; } int vlibc_free; };
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
