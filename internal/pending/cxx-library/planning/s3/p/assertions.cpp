#define _GLIBCXX_ASSERTIONS 1
#include <array>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
