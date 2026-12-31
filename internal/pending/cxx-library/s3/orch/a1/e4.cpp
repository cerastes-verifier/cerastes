#include <utility>
#include <type_traits>
#include <cerastes.h>

int k;
typedef std::pair<short, int> earlier; typedef std::pair<short, char> earlier2;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::pair<short, std::conditional_t<__has_builtin(__builtin_strlen), char, int>>); }
