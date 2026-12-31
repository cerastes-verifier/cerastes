#include <cerastes.h>
#include <string>
CERASTES_BUILT_WITH_LIBCXX(21);
int f() CERASTES_ENSURES(r, r == 606) { [[maybe_unused]] char a[std::string().max_size() % 1000] = {}; return static_cast<int>(sizeof a); }
int main() { return f() == 606 ? 0 : 1; }
