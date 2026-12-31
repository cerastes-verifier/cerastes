#include <vector>
#include <memory_resource>
#include <cerastes.h>
typedef std::vector<std::pmr::vector<int>> VV;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
