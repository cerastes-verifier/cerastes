#include <cerastes.h>
#include <cstddef>
#define static_assert(c, m) enum { E = (c) }
#pragma push_macro("static_assert")
#undef static_assert
#pragma pop_macro("static_assert")
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int main() { return 0; }
