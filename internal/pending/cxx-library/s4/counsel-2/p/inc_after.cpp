#include <cerastes.h>
#include <cstddef>
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#define _GLIBCXX_DEBUG 1
#include <vector>
int f() CERASTES_ENSURES(r, r == 24) { return static_cast<int>(sizeof(std::vector<int>)); }
