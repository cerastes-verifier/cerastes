#include <cstddef>
#include <cerastes.h>
#if _GLIBCXX_USE_CXX11_ABI
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
#else
int f() CERASTES_ENSURES(r, r == 2) { return 2; }
#endif
