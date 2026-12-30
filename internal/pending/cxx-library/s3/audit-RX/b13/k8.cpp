#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>
#include <memory>
#include <cerastes.h>
typedef std::vector<int>::difference_type It; using Q = std::pair<int, It>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
