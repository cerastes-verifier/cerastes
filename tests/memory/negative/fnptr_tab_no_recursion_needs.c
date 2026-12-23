// expect: error function-type:precondition @ L31
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_no_recursion.c
// Pins: R8: a table element that needs more than the plain type gives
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

static int leaf(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

static int walk(int n)
    CERASTES_REQUIRES(n >= 0)
{
  unop t[3] = {inc, dec, leaf};  // <- here
  return n > 0 ? t[2](n - 1) : t[0](n);
}

int main(void)
{
  return walk(3) == 2;
}
