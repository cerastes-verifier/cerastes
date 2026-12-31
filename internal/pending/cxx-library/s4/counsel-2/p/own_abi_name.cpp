#include <cerastes.h>
#include <string>
constexpr int abi = 1;
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int f() CERASTES_ENSURES(r, r == 32) { return static_cast<int>(sizeof(std::string)); }
int main() { return f() == 32 ? 0 : 1; }
