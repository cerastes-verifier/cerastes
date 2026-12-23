// expect: rejected cerastes-annotation_changes_program @ L15
// expect: native-ok
// mode: c23, c++20
// For cerastes the argument of OPT is an attribute, so `__VA_OPT__` adds `+ 1` and `one` returns 2; for another compiler the argument is nothing and `one` returns 1. The program is rejected at the line where the two readings part.
// Derived from tests/annotations/negative/two_readings_va_opt_direct.c.
// tag::source[]
#include <cerastes.h>

#define OPT(...) __VA_OPT__(+ 1)

int one(void)
    CERASTES_ENSURES(r, r == 2)
{
  // cerastes: return 1 + 1;   another compiler: return 1;
  return 1 OPT(CERASTES_CHECK(1));
}
// end::source[]
