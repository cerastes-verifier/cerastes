// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L21
// twin: tests/scalar/statement_expression_braced_lists.cpp
// Pins: record 0020, question 1611: a statement expression without a `;` is refused too: an `if` or a `switch` in it needs none, and its effects are lost to the front end with a bound that it drops; g++ 16 returns 2 where the contract claims 1 (clang 21 returns 1)
#include <string_view>
#include <algorithm>
#include <cerastes.h>

int with_an_if(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[(({ if (int i = 1) { while (std::max(++i * 10, ++i) == 20 ? false : (n++, false)) {} } }), 3) + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
  return n;
}

int with_a_switch(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[(({ switch (int i = 1) case 1: while (std::max(++i * 10, ++i) == 20 ? false : (n++, false)) {} }), 3) + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
  return n;
}
