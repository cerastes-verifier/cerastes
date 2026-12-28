// expect: error postcondition @ L13
// expect: error postcondition @ L19
// twin: tests/scalar/overload_zero_argument.cpp
// Pins: question 2038 (B), the must-fail side of overload_zero_argument.cpp: the accepted calls call the function that the compilers call, so the other one's value is reported
#include <cerastes.h>

int g(int*, int) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(unsigned short, long) CERASTES_ENSURES(r, r == 4) { return 4; }

int of_a_written_zero()
    CERASTES_ENSURES(r, r == 4)
{
  return g(0, 1);  // <- here
}

int of_a_cast_of_one()
    CERASTES_ENSURES(r, r == 1)
{
  return g((long)1, 1);  // <- here
}
