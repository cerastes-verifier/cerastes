#include <vector>
#include <utility>
#include <tuple>
#include <cerastes.h>
using T = std::tuple<int, char>; using V = std::vector<std::tuple_element_t<1, T>>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
