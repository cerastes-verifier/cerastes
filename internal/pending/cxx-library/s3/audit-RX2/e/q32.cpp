// using Clock = std::chrono::steady_clock; void g(std::vector<Clock::time_point> const& x); @@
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
using Clock = std::chrono::steady_clock; void g(std::vector<Clock::time_point> const& x); 
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) {  return n; }
