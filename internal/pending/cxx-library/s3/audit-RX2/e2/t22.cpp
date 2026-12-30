#include <vector>
#include <utility>
#include <cerastes.h>
using V = std::vector<std::vector<int>::const_reference>; 
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
