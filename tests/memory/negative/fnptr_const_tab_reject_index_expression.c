// expect: rejected cerastes-unsupported_expression @ L33
// mode: c23
// twin: tests/memory/fnptr_const_tab_symbolic.c
// Pins: R7: a constant index written as an expression, which the C front end folds (pre-registered before Part R's code)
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

static int neg(int x)
{
  return x > INT_MIN ? -x : x;
}

static unop const table[3] = {inc, dec, neg};

#define N 3

int use(int x)
{
  unop p = table[N - 1];  // <- here
  return p(x);
}
