#include <cerastes.h>
#include <cstddef>
int f(int x) { [[cerastes::check(true)]]; CERASTES_BUILT_WITH_LIBSTDCXX(16); return x; }
int main() { return 0; }
