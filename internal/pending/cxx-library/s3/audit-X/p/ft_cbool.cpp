#include <utility>
#include <type_traits>
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <functional>
#include <numeric>
#include <bit>
#include <array>
#include <cerastes.h>
extern "C" long imaxabs(long);
long k;
constexpr bool c = std::has_single_bit<unsigned>(1U);
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return c; }
