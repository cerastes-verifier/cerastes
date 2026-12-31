#include <cerastes.h>
#include <string>
#undef _LIBCPP_ABI_BOUNDED_UNIQUE_PTR
CERASTES_BUILT_WITH_LIBCXX(21);
int main() CERASTES_ENSURES(r, r == 0) { return 0; }
