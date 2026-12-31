// constexpr int N = 4; void g(std::array<int, N> const& a); @@
#include <vector>
#include <array>
#include <map>
#include <unordered_map>
#include <string>
#include <memory>
#include <memory_resource>
#include <functional>
#include <chrono>
#include <ratio>
#include <optional>
#include <variant>
#include <tuple>
#include <atomic>
#include <limits>
#include <cstdio>
#include <algorithm>
#include <queue>
#include <set>
#include <cerastes.h>
constexpr int N = 4; void g(std::array<int, N> const& a); 
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) {  return n; }
