// expect: error check @ L20
// expect: error check @ L30
// expect: error check @ L40
// mode: c23, c++20
// twin: tests/memory/ptr_spec_diff_operations.c
// Pins: 0065 item 7 (question 522 as amended): the twin of ptr_spec_diff_operations.c with a wrong value in each function (q - p is 2, not 3): an operation on a difference in an annotation is computed over the true value, so `(q - p) + 1 == 4`, `(int)(q - p) == 3` and `ident(q - p) == 3` each fail at their check (one function each: Silicon ends a path at its first failed check)
// Pre-registered from record 0065 item 7 (Part C, audit round C-a request), before any run: one check error at each marked line. UNSURE: that each form is built (the positive's note); a second error at a line (a conversion's row over the wrong value is not a row: the value is in range)
#include <cerastes.h>

CERASTES_PURE long ident(long x)
{
  return x;
}

void use_sum(void)
{
  int a[4] = {1, 2, 3, 4};
  int *p = a;
  int *q = a + 2;
  CERASTES_CHECK((q - p) + 1 == 4);  // <- here
  *p = 0;
  *q = 0;
}

void use_conversion(void)
{
  int a[4] = {1, 2, 3, 4};
  int *p = a;
  int *q = a + 2;
  CERASTES_CHECK((int)(q - p) == 3);  // <- here
  *p = 0;
  *q = 0;
}

void use_application(void)
{
  int a[4] = {1, 2, 3, 4};
  int *p = a;
  int *q = a + 2;
  CERASTES_CHECK(ident(q - p) == 3);  // <- here
  *p = 0;
  *q = 0;
}
