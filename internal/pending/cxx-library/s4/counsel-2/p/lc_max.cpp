#include <cerastes.h>
#include <string>
CERASTES_BUILT_WITH_LIBCXX(21);
constexpr unsigned long m = std::string().max_size() % 1000;
int f() CERASTES_ENSURES(r, r == 606) { return static_cast<int>(m); }
int main() { return f() == 606 ? 0 : 1; }
