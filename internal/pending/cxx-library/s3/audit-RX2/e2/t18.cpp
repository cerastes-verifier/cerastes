#include <vector>
#include <type_traits>
#include <cerastes.h>
using I = std::remove_cv_t<const int>; using V = std::vector<I>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
