// expect: rejected subscript_out_of_range @ L28
// expect: rejected subscript_out_of_range @ L34
// expect: rejected subscript_out_of_range @ L39
// mode: c23, c++20
// twin: tests/memory/fnptr_const_tab_fold_in_range.c
// Pins: R7 advisor (a): `ct[-1]` as a value, a callee and under `!= NULL`: the front end's diagnostic, which the driver makes an error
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
  unop p = ct[-1];  // <- here
  return p != NULL;
}

int as_callee(int x)
{
  return (ct[-1])(x);  // <- also
}

int as_compared(void)
{
  return (ct[-1]) != NULL;  // <- third
}
