#include <cstddef>
#include <cerastes.h>
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#include <string>
int f() CERASTES_ENSURES(r, r == 32) { return static_cast<int>(sizeof(std::string)); }
