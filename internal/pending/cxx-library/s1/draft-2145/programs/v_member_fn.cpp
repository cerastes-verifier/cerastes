#include <cstdlib>
#include <cerastes.h>
struct S { int vlibc_abs(long x); };
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
