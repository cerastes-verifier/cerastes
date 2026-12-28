#include <cstdlib>
#include <cerastes.h>
struct S { enum { vlibc_abs = 3 }; };
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
