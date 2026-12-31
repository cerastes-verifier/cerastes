#include <cerastes.h>
constexpr int _GLIBCXX_RELEASE = 16;
constexpr int _GLIBCXX_USE_CXX11_ABI = 1;
#include <string>
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int f() CERASTES_ENSURES(r, r == 32) { return static_cast<int>(sizeof(std::string)); }
int main() { return f() == 32 ? 0 : 1; }
