#include <cerastes.h>
#include <string>
#include <type_traits>
CERASTES_BUILT_WITH_LIBCXX(21);
constexpr int K = std::integral_constant<int, static_cast<int>(std::string().max_size() % 1000)>::value; int f() CERASTES_ENSURES(r, r == 606) { return K; }
int main() { return f() == 606 ? 0 : 1; }
