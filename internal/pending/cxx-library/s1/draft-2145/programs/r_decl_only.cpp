#include <cstdlib>
#include <cerastes.h>
long vlibc_labs(int);
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
