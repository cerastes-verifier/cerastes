#include <cerastes.h>
#include <string>
#ifdef FOO
%:define CERASTES_BUILD_TEXT_(x) "z"
#endif
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
