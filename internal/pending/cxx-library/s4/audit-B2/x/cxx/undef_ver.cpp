#include <cerastes.h>
#include <string>
#undef _LIBCPP_VERSION
enum { _LIBCPP_VERSION = 210000 };
CERASTES_BUILT_WITH_LIBCXX(21);
int main() CERASTES_ENSURES(r, r == 0) { return 0; }
