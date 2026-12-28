// expect: error postcondition @ L13
// twin: tests/memory/null_temporary_member.cpp
// Pins: question 2018: the temporary's member IS null
#include <stddef.h>
#include <cerastes.h>

struct S { int* p; int n; };

int of_a_temporary(void)
    CERASTES_ENSURES(r, r == 2)
{
  int* p = S{nullptr, 1}.p;
  return p == nullptr ? 1 : 2;  // <- here
}
