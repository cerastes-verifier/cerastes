// expect: error null-dereference @ L26
// expect: error null-dereference @ L31
// mode: c23, c++20
// twin: tests/memory/fnptr_const_tab_callee_forms.c
// Pins: R7: the same two forms over the null element: the callee is never taken for another element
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

int behind_comma(int x)
{
  return (((void)0, ct[2]))(x);  // <- here
}

int behind_index(int x)
{
  return (ct[3 - 1])(x);  // <- also
}
