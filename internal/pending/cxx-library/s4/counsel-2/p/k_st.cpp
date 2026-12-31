#include <cerastes.h>
#include <string>
#include <type_traits>
CERASTES_BUILT_WITH_LIBCXX(21);
struct A { char a[std::string().max_size() % 1000]; }; int f() CERASTES_ENSURES(r, r == 606) { return static_cast<int>(sizeof(A)); }
int main() { return f() == 606 ? 0 : 1; }
