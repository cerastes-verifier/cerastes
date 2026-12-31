#include <cerastes.h>
#include <string>
#include <type_traits>
CERASTES_BUILT_WITH_LIBCXX(21);
int f() CERASTES_ENSURES(r, r == 606) { switch (606) { case static_cast<int>(std::string().max_size() % 1000): return 606; default: return 1; } }
int main() { return f() == 606 ? 0 : 1; }
