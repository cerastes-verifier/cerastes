// void g(std::array<char, 1'000> const& a, std::array<char, 0x10u> const& b); @@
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
void g(std::array<char, 1'000> const& a, std::array<char, 0x10u> const& b); 
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) {  return n; }
