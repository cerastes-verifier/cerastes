#include <cerastes.h>
#include <random>
CERASTES_BUILT_WITH_LIBCXX(21);
int f() CERASTES_ENSURES(r, r == 4) { return static_cast<int>(sizeof(std::random_device)); }
int main() { return f() == 4 ? 0 : 1; }
