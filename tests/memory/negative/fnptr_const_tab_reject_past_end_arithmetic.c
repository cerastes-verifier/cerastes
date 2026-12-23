// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L41
// expect: frontend-warning pointer_outside_base_object @ L36
// expect: frontend-warning pointer_outside_base_object @ L41
// mode: c23, c++20
// twin: tests/memory/fnptr_const_tab_fold_in_range.c
// Pins: R7 advisor (a): `*(ct + 3)`, past the end
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static unop const ct[3] = {inc, dec, NULL};

int as_value(void)
{
  unop p = *(ct + 3);  // <- here
  return p != NULL;
}

int as_callee(int x)
{
  return (*(ct + 3))(x);  // <- also
}

int as_compared(void)
{
  return (*(ct + 3)) != NULL;  // <- third
}
