#include <cstddef>
#include <cerastes.h>
#define static_assert(c, m) void probe(int (*)[(c) + 1], int (*)[sizeof(m)])
#define P(a, b) a##b
CERASTES_BUILT_WITH_LIBSTDCXX(16);
P(CERASTES_BUILT_WITH_, LIBSTDCXX)(16);
int main() { return 0; }
