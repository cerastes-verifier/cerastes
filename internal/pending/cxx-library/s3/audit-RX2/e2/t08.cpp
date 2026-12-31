#include <type_traits>
#include <cerastes.h>
typedef std::integral_constant<int, 3> Three; typedef std::integral_constant<int, -1> MinusOne;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
