#include <cstddef>
#include <cerastes.h>
#ifdef _GLIBCXX_RELEASE
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
#else
int f() CERASTES_ENSURES(r, r == 2) { return 2; }
#endif
