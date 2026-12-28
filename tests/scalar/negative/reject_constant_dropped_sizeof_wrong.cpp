// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_declaration @ L12
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0020, question 1614: a bound that the front end used to drop from an array type under `sizeof` is kept (EDG bug 0035) and refused, as the variable length array that it is: clang 21 returns 2 at -O0 and -O2, g++ 16 at -O2, where the contract claims 1
#include <string_view>
#include <algorithm>
#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(char[(std::string_view("a").compare("c") < -1 ? 3 : n++) + (int)std::string_view("").find('a') * 0]);  // <- here
  return n;
}
