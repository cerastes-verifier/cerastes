#include <cstdlib>
#include <cerastes.h>
int g() { int x = 0; { enum E { vlibc_abs = 1 }; x = vlibc_abs; } return x; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
