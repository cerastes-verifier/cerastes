#include <utility>
#include <type_traits>
#include <cstdlib>
#include <cerastes.h>
int k;
typedef std::pair<short, int> earlier; typedef std::pair<short, char> earlier2;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::pair<short, std::conditional_t<sizeof(void*[__alignof__(k)]) == 32, int, char>>); }
