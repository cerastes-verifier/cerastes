// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L33
// twin: tests/scalar/array_bound_accepted_forms.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0084, rows 24 (K/c2s) and 25 (K/z5) of the 62 wrong programs, with libstdc++'s `std::string::capacity` (15; libc++'s is 22): a bound that holds it is refused. Tied to libstdc++ (record 0083 item 9).
// Pre-registered as the counterpart of reject_constant_dropped_capacity_bound_wrong.cpp (record 0083 item 9, question 2128): the same rule, the same lines, measured by the il-analyst on the base driver (S/il-analyst/counterparts.md) before any run of this file.
#include <string_view>
#include <algorithm>
#include <numeric>
#include <string>
#include <cerastes.h>
constexpr char big[300000] {};

// row 24 (K/c2s): `std::string::capacity` is 22 in libc++ and 15 in libstdc++: g++ 16 returns 2, clang 21 with libc++ returns 1
namespace row_K_c2s
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[(std::string("").capacity() == 15 ? 3 : n++) + std::accumulate(big, big + 300000, 0) * 0 + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
  return n;
}
}

// row 25 (K/z5): the same call as a declared bound: `a[20]` is inside 22 elements and behind 15 (g++ 16: `capacity` is 15); clang 21 refuses to compile
namespace row_K_z5
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] int a[std::string("").capacity() + (int)std::string_view("").find('a') * 0] = {};  // <- here
  a[14] = 1;
  return n;
}
}
