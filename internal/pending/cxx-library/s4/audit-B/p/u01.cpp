#include <cerastes.h>
#include <cstddef>
#undef CERASTES_BUILD_VALUE_
static inline void CERASTES_BUILD_VALUE_(const char* l, int v, int w) {}
int main() { CERASTES_BUILT_WITH_LIBSTDCXX(16); return 0; }
