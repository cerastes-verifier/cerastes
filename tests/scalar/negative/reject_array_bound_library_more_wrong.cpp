// expect: rejected cerastes-unsupported_expression @ L23
// expect: frontend-warning is_constant_evaluated_in_constant_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L35
// expect: frontend-warning is_constant_evaluated_in_constant_expression @ L35
// twin: tests/scalar/array_bound_accepted_forms.cpp
// Pins: record 0084, rows 8 (I/b4) and 12 (I/f03) of the 62 wrong programs: a library `constexpr` call past g++'s loop limit in a bound
// (record 0020, question 1609; the name is refused too, question 1610, and the bound's list reports first)
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <numeric>
#include <string_view>
#include <type_traits>
#include <cerastes.h>

constexpr char big[300000] {};

// row 8 (I/b4): `string_view::find` past g++'s loop limit, with `is_constant_evaluated`: g++ 16 returns 2, clang 21 returns 1
namespace row_I_b4
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] int x = (int)sizeof(((int (*)[(int)std::string_view(big, 300000).find((char)1) == -1 && std::is_constant_evaluated() ? 3 : n++])0)[0][0]);  // <- here
  return n;
}
}

// row 12 (I/f03): a null read in the other arm: g++ 16 stops with SIGSEGV, clang 21 returns 1
namespace row_I_f03
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[std::is_constant_evaluated() ? std::accumulate(big, big + 300000, 1) : *(volatile int*)nullptr])0)[0][0]);  // <- here
  return n;
}
}
