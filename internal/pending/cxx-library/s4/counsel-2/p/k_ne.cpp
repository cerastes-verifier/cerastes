#include <cerastes.h>
#include <string>
#include <type_traits>
CERASTES_BUILT_WITH_LIBCXX(21);
int f() CERASTES_ENSURES(r, r == 606) { return noexcept(std::string().max_size()) ? 606 : 1; }
int main() { return f() == 606 ? 0 : 1; }
