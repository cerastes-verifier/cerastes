#include <utility>
#include <type_traits>
#include <cerastes.h>
struct SC { const int c; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::pair<short, std::conditional_t<(std::is_trivial<SC>()), char, int>>); }
