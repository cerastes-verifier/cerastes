#define S(...) #__VA_ARGS__
#define XS(...) S(__VA_ARGS__)
#include <cerastes.h>
#include <cstddef>
#line 4
CERASTES_BUILT_WITH_LIBSTDCXX(16); static_assert(true, XS(CERASTES_BUILT_WITH_LIBSTDCXX(16)));
int main() { return 0; }
