#include <cerastes.h>
#include <string>
#if __cplusplus >= 202002L
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#elif defined(__CERASTES__)
#endif
int size() CERASTES_ENSURES(r, r == 32) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
