#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>
#include <memory>
#include <cerastes.h>
typedef std::ptrdiff_t It; typedef std::size_t Jt; using Q = std::pair<Jt, It>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
