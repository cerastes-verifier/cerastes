// struct Point { double x, y; }; void g(std::vector<std::array<Point, 2>> const& s, std::array<std::array<int, 3>, 3> const& m); @@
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
struct Point { double x, y; }; void g(std::vector<std::array<Point, 2>> const& s, std::array<std::array<int, 3>, 3> const& m); 
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) {  return n; }
