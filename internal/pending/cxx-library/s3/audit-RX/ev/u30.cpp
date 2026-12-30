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
    static_assert(sizeof(std::vector<int>) >= sizeof(void*));
    static_assert(std::is_same_v<std::common_type_t<int, long>, long>);
    return n;
}
