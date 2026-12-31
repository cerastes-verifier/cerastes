#include <cerastes.h>
#include <string>
CERASTES_BUILT_WITH_LIBSTDCXX(0x10);
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
