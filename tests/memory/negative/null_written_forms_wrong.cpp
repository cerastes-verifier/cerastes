// expect: error postcondition @ L14
// twin: tests/memory/null_written_forms.cpp
// Pins: question 2018: the accepted value initializations ARE null
#include <stddef.h>
#include <cerastes.h>

using IP = int*;
struct S { int* p; int n; };

int value_initialized(void)
    CERASTES_ENSURES(r, r == 2)
{
  int* a = IP();
  return a == nullptr ? 1 : 2;  // <- here
}
