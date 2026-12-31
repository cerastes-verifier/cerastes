#include <vector>
#include <memory_resource>
#include <string>
#include <cerastes.h>
typedef std::vector<std::pmr::string> VV; typedef std::pmr::vector<std::string> PV;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
