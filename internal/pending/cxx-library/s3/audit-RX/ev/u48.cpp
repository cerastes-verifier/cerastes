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
using F3 = std::function<int(int argc, char** argv)>; using F4 = std::function<void(int (*cb)(int))>; using F5 = std::function<void(const char* const s[])>;
int f(int n) CERASTES_REQUIRES(n >= 0 && n <= 10) CERASTES_ENSURES(r, r == n)
{
    return n;
}
