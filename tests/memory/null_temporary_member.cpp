// expect: verified
// expect: native-ok
// Pins: question 2018: a written null that is read as a member of a temporary. `main` verifies it; frozen/dev14 refused it (test-mutator-B3-finding-1.md, finding 2). Twin: negative/null_temporary_member_wrong.cpp
#include <stddef.h>
#include <cerastes.h>

struct S { int* p; int n; };

int of_a_temporary(void)
    CERASTES_ENSURES(r, r == 1)
{
  int* p = S{nullptr, 1}.p;
  return p == nullptr ? 1 : 2;
}
