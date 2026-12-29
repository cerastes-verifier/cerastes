// expect: verified
// expect: native-ok
// Pins: question 2038 (B), the accepted side: an overloaded function called with `0` or `nullptr` as written, with an integer that is no zero, or with a variable, and a function with one declaration called with `int{}`. The twin:
// negative/overload_zero_argument_other_wrong.cpp
#include <cerastes.h>

int g(int*, int) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(unsigned short, long) CERASTES_ENSURES(r, r == 4) { return 4; }
int single(long k) CERASTES_REQUIRES(k == 0) CERASTES_ENSURES(r, r == 0) { return (int)k; }

int of_a_written_zero()
    CERASTES_ENSURES(r, r == 1)
{
  return g(0, 1);
}

int of_nullptr()
    CERASTES_ENSURES(r, r == 1)
{
  return g(nullptr, 1);
}

int of_a_cast_of_one()
    CERASTES_ENSURES(r, r == 4)
{
  return g((long)1, 1);
}

int of_a_variable()
    CERASTES_ENSURES(r, r == 4)
{
  unsigned short s = 0;
  return g(s, 1);
}

int of_one_declaration()
    CERASTES_ENSURES(r, r == 0)
{
  return single(int{});
}
