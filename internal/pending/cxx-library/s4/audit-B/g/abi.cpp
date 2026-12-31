#include <cerastes.h>
#include <string>
#undef _GLIBCXX_USE_CXX11_ABI
enum { _GLIBCXX_USE_CXX11_ABI = 1 };
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int size() CERASTES_ENSURES(r, r == 32) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
