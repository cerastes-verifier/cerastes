// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 7 (question 522 as AMENDED: the difference loses its overflow row only as the direct operand of a comparison with a signed operand; everywhere else the row stays as a user row): an operation on a difference draws the difference's overflow row, which is PROVABLE here because the pointers point into one LOCAL array of four (the array bounds the difference); the forms: `(q - p) + 1`, a conversion `(int)(q - p)` and the difference as a `pure` application's argument, each in a `check` over two pointers into one array of four (the difference is 2: the rows hold)
// Pre-registered from record 0065 item 7 (Part C, audit round C-a request), before any run: verifies. UNSURE: whether each of the three forms is built or refused with its own text (the record says "a case each, and none may reach an internal error"); the twin ptr_spec_diff_operations_wrong.c states a wrong value in each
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
  CERASTES_CHECK((q - p) + 1 == 3);
  *p = 0;
  *q = 0;
}

void use_conversion(void)
{
  int a[4] = {1, 2, 3, 4};
  int *p = a;
  int *q = a + 2;
  CERASTES_CHECK((int)(q - p) == 2);
  *p = 0;
  *q = 0;
}

void use_application(void)
{
  int a[4] = {1, 2, 3, 4};
  int *p = a;
  int *q = a + 2;
  CERASTES_CHECK(ident(q - p) == 2);
  *p = 0;
  *q = 0;
}
