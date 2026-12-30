#include <utility>
#include <type_traits>
#include <limits>
#include <array>
#include <cerastes.h>
struct SC { const int c; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(std::common_type_t<std::is_trivial<SC>::type, std::true_type, char>); }
