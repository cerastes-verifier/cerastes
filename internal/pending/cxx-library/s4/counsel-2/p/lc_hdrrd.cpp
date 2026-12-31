#include <cerastes.h>
#include <string>
#ifdef __APPLE__
#include "other.h"
#else
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#endif
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
