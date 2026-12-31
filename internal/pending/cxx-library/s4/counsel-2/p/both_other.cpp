#include <cerastes.h>
#include <string>
#ifdef FOO
#undef _LIBCPP_VERSION
#define CERASTES_BUILT_WITH_LIBCXX(x)
#endif
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
