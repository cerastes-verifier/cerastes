#include <cerastes.h>
#include <string>
#include <assert.h>
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
