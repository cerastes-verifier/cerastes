#include <cerastes.h>
#include <cstddef>
#pragma push_macro("static_assert")
#define static_assert(c, m) v += ((c) ? 1 : 0)
int main() { int v = 0; CERASTES_BUILT_WITH_LIBSTDCXX(16); return v; }
#pragma pop_macro("static_assert")
