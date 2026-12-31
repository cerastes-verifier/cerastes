#include <cstddef>
#include <cerastes.h>
#define STR(x) #x
#define XSTR(x) STR(x)
static_assert(true, XSTR(CERASTES_BUILT_WITH_LIBSTDCXX(16)));
int main() { return 0; }
