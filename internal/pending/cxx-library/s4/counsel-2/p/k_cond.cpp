#include <cerastes.h>
#include <string>
#include <type_traits>
CERASTES_BUILT_WITH_LIBCXX(21);
int f() CERASTES_ENSURES(r, r == 606) { return static_cast<int>(sizeof(std::conditional_t<std::string().max_size() % 1000 == 606, char[606], char[1]>)); }
int main() { return f() == 606 ? 0 : 1; }
