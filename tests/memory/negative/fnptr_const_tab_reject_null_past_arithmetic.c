// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L39
// mode: c23, c++20
// twin: tests/memory/fnptr_const_tab_fold_in_range.c
// Pins: R7 advisor (a): `*(ct + 2)`, over the null element: a folded null constant whose tree reads the table otherwise is refused, never a plain null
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
  unop p = *(ct + 2);  // <- here
  return p != NULL;
}

int as_callee(int x)
{
  return (*(ct + 2))(x);  // <- also
}

int as_compared(void)
{
  return (*(ct + 2)) != NULL;  // <- third
}
