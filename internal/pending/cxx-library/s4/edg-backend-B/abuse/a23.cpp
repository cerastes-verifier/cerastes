#include <cstddef>
#include <cerastes.h>
#undef CERASTES_BUILT_WITH_LIBSTDCXX
#define CERASTES_BUILT_WITH_LIBSTDCXX(x) int v = _GLIBCXX_RELEASE
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int main() { return 0; }
