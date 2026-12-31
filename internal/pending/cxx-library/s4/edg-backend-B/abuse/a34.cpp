#include <cstddef>
#include <cerastes.h>
#define static_assert(...) void probe(int (*)[sizeof(#__VA_ARGS__)])
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int main() { return 0; }
