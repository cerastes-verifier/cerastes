#include <cerastes.h>
#include <cstddef>
int f() { for (;;) { CERASTES_BUILT_WITH_LIBSTDCXX(16); return 1; } }
int main() { return 0; }
