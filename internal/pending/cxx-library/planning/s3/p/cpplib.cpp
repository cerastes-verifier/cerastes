#include <version>
#include <cerastes.h>
#if __cpp_lib_span >= 202002L
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
#else
int f() CERASTES_ENSURES(r, r == 2) { return 2; }
#endif
