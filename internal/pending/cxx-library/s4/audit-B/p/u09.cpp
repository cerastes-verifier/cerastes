#include <cerastes.h>
#include <cstddef>
#pragma push_macro("static_assert")
#define static_assert(c, m) extern int zz[(c) ? 1 : 2]
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#pragma pop_macro("static_assert")
int main() { return 0; }
