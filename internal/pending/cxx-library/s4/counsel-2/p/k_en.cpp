#include <cerastes.h>
#include <string>
#include <type_traits>
CERASTES_BUILT_WITH_LIBCXX(21);
enum E : int { K = static_cast<int>(std::string().max_size() % 1000) }; int f() CERASTES_ENSURES(r, r == 606) { return K; }
int main() { return f() == 606 ? 0 : 1; }
