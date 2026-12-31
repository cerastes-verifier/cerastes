#include <cstddef>
#define static_assert(c, m) void probe(int (*)[(c) + 1], int (*)[sizeof(m)])
#include <cerastes.h>
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int main() { return 0; }
