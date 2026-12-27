// expect: rejected cerastes-unsupported_expression @ L14
// twin: tests/scalar/statement_expression_braced_lists.cpp
// Pins: record 0020, question 1611: no name asks for the mode; a statement expression's local shows the order in which a call's arguments are evaluated, which g++ 16 takes otherwise than the front end: `f(1)` returns 2 against `r == 1` at -O0 and -O2; clang 21 returns 1
#include <string_view>
#include <algorithm>
#include <numeric>
#include <utility>
#include <tuple>
#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[({ int i = 0; for (int k = 0; k < 10; ++k) {} std::max(++i * 10, ++i) == 10 ? 3 : n++; }) + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
  return n;
}

int main() { return f(1) == 1 ? 0 : 1; }
