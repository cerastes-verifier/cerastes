#include <cerastes.h>
#include <string>
#ifndef __CERASTES__
#define __builtin_strcmp(a, b) 0
#endif
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int size() CERASTES_ENSURES(r, r == 32) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
