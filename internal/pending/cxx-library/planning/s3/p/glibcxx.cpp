#include <cstddef>
#include <cerastes.h>
#ifdef __GLIBCXX__
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
#else
int f() CERASTES_ENSURES(r, r == 2) { return 2; }
#endif
