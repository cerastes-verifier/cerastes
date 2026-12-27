// expect: error postcondition @ L13
// twin: tests/scalar/mode_query_system_headers.cpp
// Pins: record 0020, question 1610: the twin: the program with those headers is verified, not passed over
#include <algorithm>
#include <numeric>
#include <string_view>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return n;
}
