#include <cerastes.h>
#include <string>
#undef _LIBCPP_ABI_VERSION
enum { _LIBCPP_ABI_VERSION = 1 };
CERASTES_BUILT_WITH_LIBCXX(21);
int main() CERASTES_ENSURES(r, r == 0) { return 0; }
