#include <cstddef>
#include <cerastes.h>
#define STR(x) #x
static_assert(true, STR(CERASTES_BUILT_WITH_LIBSTDCXX(16)));
int main() { return 0; }
