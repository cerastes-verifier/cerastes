#define _GLIBCXX_USE_CXX11_ABI 0
#include <string>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
