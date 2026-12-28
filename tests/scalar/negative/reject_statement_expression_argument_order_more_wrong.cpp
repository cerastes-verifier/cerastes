// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L46
// twin: tests/scalar/statement_expression_braced_lists.cpp
// Pins: record 0084, rows 16 (J/clamp), 17 (J/mid) and 20 (K/z6) of the 62 wrong programs: a statement expression in a bound whose value rests on the order in which
// arguments are evaluated (record 0020, question 1611)
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <string_view>
#include <algorithm>
#include <numeric>
#include <utility>
#include <tuple>
#include <cerastes.h>

// row 16 (J/clamp): the arguments of `std::clamp` are evaluated right to left by g++: g++ 16 returns 2, clang 21 returns 1
namespace row_J_clamp
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[({ int i = 0; for (int k = 0; k < 10; ++k) {} std::clamp(++i * 10, ++i, ++i * 100) == 10 ? 3 : n++; }) + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
  return n;
}
}

// row 17 (J/mid): the same with `std::midpoint`
namespace row_J_mid
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[({ int i = 0; for (int k = 0; k < 10; ++k) {} std::midpoint(++i * 10, ++i * 2) == 7 ? 3 : n++; }) + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
  return n;
}
}

// row 20 (K/z6): the same order in the bound of a declared array; g++ 16 returns 2, clang 21 refuses to compile
namespace row_K_z6
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] int a[(({ if (int i = 1) { while (std::max(++i * 10, ++i) == 20 ? false : (n++, false)) {} } }), 3) + (int)std::string_view("").find('a') * 0] = {};  // <- here
  a[0] = 1;
  return n;
}
}
