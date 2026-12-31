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
struct plus { int a; }; using V = std::vector<plus>;
int f(int n) CERASTES_REQUIRES(n >= 0 && n <= 10) CERASTES_ENSURES(r, r == n)
{
    return n;
}
