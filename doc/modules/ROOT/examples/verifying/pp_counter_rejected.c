// expect: rejected cerastes-preprocessor_state_change @ L11
// mode: c23, c++20
// __COUNTER__ changes the preprocessor's state at each use, so the program the verifier reads and the one another compiler builds could differ: it is rejected anywhere in the program's own files.
// Derived from tests/annotations/negative/pp_counter_code_only.c.
// tag::source[]
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  int x = __COUNTER__;
  return x;
}
// end::source[]
