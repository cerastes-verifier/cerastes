#include <cstddef>
#include <cerastes.h>
#define static_assert(c, m) void probe(int (*)[(c) + 1], int (*)[sizeof(m)])
#define ID(x) x
ID(CERASTES_BUILT_WITH_LIBSTDCXX(16));
int main() { return 0; }
