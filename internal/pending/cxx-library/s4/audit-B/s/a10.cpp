#include <cerastes.h>
#include <cstddef>
#include <climits>
#define CAT(a, b) a##b
#define N CERASTES_BUILT_WITH_
CERASTES_BUILT_WITH_LIBSTDCXX(16);
CAT(CERASTES_BUILT_WITH_LIB, STDCXX)(16);
int main() { return 0; }
