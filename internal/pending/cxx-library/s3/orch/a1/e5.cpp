#include <utility>
#include <type_traits>
#include <cerastes.h>
typedef decltype(9223372036854775808) L;
int k;
typedef std::pair<short, int> earlier; typedef std::pair<short, char> earlier2;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::pair<short, std::conditional_t<sizeof(L) == 8, int, char>>); }
