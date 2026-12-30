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
using I = std::conditional_t<true, int, long>; using J = std::remove_cv_t<const volatile int>;
int f(int n) CERASTES_REQUIRES(n >= 0 && n <= 10) CERASTES_ENSURES(r, r == n)
{
    I i = n; J j = i; n = j;
    return n;
}
