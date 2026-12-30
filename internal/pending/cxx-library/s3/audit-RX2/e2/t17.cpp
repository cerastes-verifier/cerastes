#include <vector>
#include <type_traits>
#include <cerastes.h>
using V = std::vector<std::remove_cv_t<const int>>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
