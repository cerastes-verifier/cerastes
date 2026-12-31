#include <cerastes.h>
#include <string>
#include <vector>
#ifdef __linux__
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#endif
namespace n { CERASTES_BUILT_WITH_LIBSTDCXX(16); }
struct S { CERASTES_BUILT_WITH_LIBSTDCXX(16); int a; };
int f() CERASTES_ENSURES(r, r == 24) { CERASTES_BUILT_WITH_LIBSTDCXX( 16 ); return static_cast<int>(sizeof(std::vector<int>)); }
int main() { return f() == 24 ? 0 : 1; }
