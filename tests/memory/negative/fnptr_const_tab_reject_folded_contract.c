// expect: rejected cerastes-unsupported_expression @ L25
// mode: c23
// twin: tests/memory/fnptr_const_tab_fold_in_range.c
// Pins: R7 advisor (a): a contract that reads a folded element (the C front end folds it; values are known once every function has a number) (pre-registered before Part R's code)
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

int use(int x)
    CERASTES_REQUIRES(x > 0 && ct[1] != NULL)  // <- here
{
  return ct[0](x);
}
