// expect: rejected cerastes-unsupported_expression @ L11
// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L27
// mode: c++20; platform: linux
// twin: tests/annotations/template_list_contracts.cpp
// Pins: record 0084 C9 (iv) (question 2043): a list on a function template of <cerastes.h> is refused, in a contract and in a loop invariant: the front end keeps the instance alone, so a list written at a later naming is lost. (`old` outside `ensures` and a predicate in a `check` are refused by their own rules.) `main` accepted them all.
#include <cerastes.h>

int of_old(int n)
    CERASTES_ENSURES(r, r == cerastes::old<int>(n))  // <- here
{
  return n;
}

void of_a_predicate(int* p)
    CERASTES_REQUIRES(cerastes::owns<int>(*p))  // <- here
    CERASTES_ENSURES(cerastes::owns<int>(*p))  // <- here
{
}

int in_an_invariant(int* p)
    CERASTES_REQUIRES(cerastes::owns(*p))
    CERASTES_ENSURES(cerastes::owns(*p))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes::owns<int>(*p))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    ++i;
  }
  return i;
}
