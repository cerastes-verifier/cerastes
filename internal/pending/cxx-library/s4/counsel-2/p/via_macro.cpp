#include <cerastes.h>
#include <string>
#define N 16
CERASTES_BUILT_WITH_LIBSTDCXX(N);
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
