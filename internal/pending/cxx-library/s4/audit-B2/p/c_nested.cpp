#include <cerastes.h>
#include <string>
#ifdef __CERASTES__
#if 1
#ifdef __linux__
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#endif
#endif
#endif
int size() CERASTES_ENSURES(r, r == 32) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
