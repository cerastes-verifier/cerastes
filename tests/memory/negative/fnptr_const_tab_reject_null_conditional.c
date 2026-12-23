// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_type @ L34
// expect: rejected cerastes-unsupported_expression @ L39
// mode: c23
// twin: tests/memory/fnptr_const_tab_fold_in_range.c
// Pins: R7 advisor (a): `?:` around the element: a folded null constant whose tree reads the table otherwise is refused, never a plain null (pre-registered before Part R's code)
// c-only: the C front end folds an element of a `const` table; C++ does not and reads the cell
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
  unop p = 1 ? ct[2] : ct[0];  // <- here
  return p != NULL;
}

int as_callee(int x)
{
  return (1 ? ct[2] : ct[0])(x);  // <- also
}

int as_compared(void)
{
  return (1 ? ct[2] : ct[0]) != NULL;  // <- third
}
