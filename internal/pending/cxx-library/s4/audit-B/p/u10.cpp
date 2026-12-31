#define static_assert(c, m) extern int zz[(c) ? 1 : 2]
#pragma push_macro("static_assert")
#undef static_assert
#include <cerastes.h>
#include <cstddef>
#pragma pop_macro("static_assert")
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int main() { return 0; }
