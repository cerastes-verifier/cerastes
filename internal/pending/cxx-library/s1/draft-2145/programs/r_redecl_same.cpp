#include <cstdlib>
#include <cerastes.h>
extern "C" int vlibc_abs(int);
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
