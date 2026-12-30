// void g(std::pair<std::size_t, std::size_t> p, std::pair<std::int32_t, uint8_t> q); @@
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
void g(std::pair<std::size_t, std::size_t> p, std::pair<std::int32_t, uint8_t> q); 
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) {  return n; }
