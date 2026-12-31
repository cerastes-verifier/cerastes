#include <cerastes.h>
#include <cstddef>
#include <climits>
#define CAT(a, b) a##b
CAT(CERASTES_BUILT_WITH_, LIBSTDCXX)(16); CERASTES_BUILT_WITH_LIBSTDCXX(16);
int main() { return 0; }
