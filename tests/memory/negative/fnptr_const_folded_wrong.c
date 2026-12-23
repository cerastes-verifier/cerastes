// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/fnptr_const_folded.c
// Pins: record 0076 item 2: the folded use has the value of the variable's initializer, not another function's
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int use(int x)
{
  int (*const p)(int) = inc;
  int (*q)(int) = dec;
  CERASTES_CHECK(p == q);  // <- here
  q = p;
  CERASTES_CHECK(q == inc);
  int a = apply(p, x);
  a = q(a);
  return p(a);
}
