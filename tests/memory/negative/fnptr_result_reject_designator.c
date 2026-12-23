// expect: rejected cerastes-unsupported_type @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_result_pick.c
// Pins: R9 R10: a function that returns a function pointer is never converted to one
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static unop pick(int k)
{
  return k > 0 ? inc : NULL;
}

int use(void)
{
  unop (*pp)(int) = pick;  // <- here
  return pp != NULL;
}
