// expect: rejected cerastes-unsupported_expression @ L11
// twin: tests/scalar/mode_query_system_headers.cpp
// Pins: record 0020, question 1610: the name in a contract, where the front end drops the bound that holds it
#include <string_view>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_CHECK(sizeof(((int (*)[(true ? 3 : __builtin_constant_p(3))  // <- here
      + (int)std::string_view("").find('a') * 0])0)[0][0]) == 4);
  return n;
}
