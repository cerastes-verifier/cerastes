#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>
#include <cerastes.h>
using namespace std;

int f(int n) CERASTES_REQUIRES(n >= 0 && n <= 10) CERASTES_ENSURES(r, r == n)
{
    int duration = 3; int range = 4; if (duration < 10 && n > 0) { n = n + 0; } if (range < n || n > 2) { n = n + 0; }
    return n;
}
