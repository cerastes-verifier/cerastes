#include <cerastes.h>
#include <string>
#ifndef __CERASTES__
#undef CERASTES_BUILD_UNSET_
#define CERASTES_BUILD_UNSET_(a, b) extern int q
#endif
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int size() CERASTES_ENSURES(r, r == 32) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
