// expect: rejected cerastes-unsupported_declaration @ L19
// mode: c23
// twin: tests/memory/fnptr_tab_auto_zero_fill.c
// Pins: R10: a designator `[i] = f` in an initializer stays refused, as in both models (pre-registered before Part R's code)
// c-only: C++ has no array designators (`c99_designator`)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(void)
{
  unop t[3] = {[1] = inc};  // <- here
  return t[0] != NULL;
}
