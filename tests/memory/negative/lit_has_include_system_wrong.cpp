// expect: error postcondition @ L12
// mode: c++20
// twin: tests/memory/lit_has_include_system.cpp
// Pins: the same unit with the result claimed to be 2 (the system headers are accepted, so the error is the claim's)
// Pre-registered from record 0075 item 10 (h), question 642 (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stdlib.h>
#include <string>
int one()
    CERASTES_ENSURES(r, r == 2)
{
  return 1;  // <- here
}
