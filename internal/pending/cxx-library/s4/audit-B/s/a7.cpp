#include <cerastes.h>
#include <cstddef>
#include <climits>
#define CAT(a, b) a##b
CERASTES_BUILT_WITH_LIBSTDCXX(16); long x = CAT(__cpp_const, expr);
int main() { return 0; }
