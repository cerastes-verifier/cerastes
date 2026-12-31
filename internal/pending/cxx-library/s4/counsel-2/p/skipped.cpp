#include <cerastes.h>
#include <string>
#ifdef __linux__
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#else
CERASTES_BUILT_WITH_LIBCXX(21);
#endif
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
