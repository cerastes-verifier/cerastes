#include <cerastes.h>
#include <string>
CERASTES_BUILT_WITH_LIBCXX(21);
int f() CERASTES_ENSURES(r, r == 1) { if constexpr (std::string().max_size() % 1000 == 606) { return 1; } else { return 2; } }
int main() { return f() == 1 ? 0 : 1; }
