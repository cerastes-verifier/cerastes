#include <cerastes.h>
#include <string>
#undef CERASTES_BUILT_WITH_LIBSTDCXX
constexpr int CERASTES_BUILT_WITH_LIBSTDCXX(int n) { return n; }
#ifdef __linux__
static_assert(CERASTES_BUILT_WITH_LIBSTDCXX(16) == 16);
#endif
int size() CERASTES_ENSURES(r, r == 32) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
