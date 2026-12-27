// expect: error postcondition @ L11
// twin: tests/scalar/constant_written_library_header.cpp
// Pins: record 0020, question 1615: the twin: with the header included the function is verified, not passed over
#include <condition_variable>
#include <cerastes.h>

int returns_its_argument(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return n;
}
