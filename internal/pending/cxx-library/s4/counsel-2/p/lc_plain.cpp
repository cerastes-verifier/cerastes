#include <cerastes.h>
#include <string>
CERASTES_BUILT_WITH_LIBCXX(21);
int f() CERASTES_ENSURES(r, r == 24) { return static_cast<int>(sizeof(std::string)); }
int main() { return f() == 24 ? 0 : 1; }
