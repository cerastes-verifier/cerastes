#include <cerastes.h>
#include <vector>
#ifndef __CERASTES__
#undef CERASTES_BUILT_WITH_LIBSTDCXX
#define CERASTES_BUILT_WITH_LIBSTDCXX(n)
#endif
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int size() CERASTES_ENSURES(r, r == 24) { return sizeof(std::vector<int>); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 24 ? 0 : 1; }
