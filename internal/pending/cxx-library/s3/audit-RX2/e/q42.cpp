// @@int count = 3; int size = 5; if (count < size && size > 2) { n = 1; }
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

int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { int count = 3; int size = 5; if (count < size && size > 2) { n = 1; } return n; }
