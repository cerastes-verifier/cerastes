#include <cstdlib>
#include <cerastes.h>
struct S { friend int vlibc_abs(S) { return 7; } };
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
