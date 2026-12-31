#include <cstddef>
#include <cerastes.h>
#define P(a) CERASTES_BUILT_WITH_##a
P(LIBSTDCXX)(16);
int main() { return 0; }
