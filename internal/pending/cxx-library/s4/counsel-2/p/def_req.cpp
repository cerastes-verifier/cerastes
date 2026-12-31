#include <cerastes.h>
#include <string>
#ifdef FOO
#define _LIBCPP_HARDENING_MODE 1
#define _GLIBCXX_ASSERTIONS 1
#define __builtin_strcmp my_strcmp
#endif
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
