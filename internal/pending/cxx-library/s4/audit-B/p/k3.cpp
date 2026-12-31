#include <cerastes.h>
#include <cstddef>
#define static_assert(c, m) v += ((c) ? 1 : 0)
#pragma push_macro("static_assert")
#undef static_assert
#pragma pop_macro("static_assert")
int main() { int v = 0; CERASTES_BUILT_WITH_LIBSTDCXX(16); return v; }
