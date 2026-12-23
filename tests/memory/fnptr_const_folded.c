// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 2: every use of a `const` local pointer initialized with a function (in a comparison, an assignment, an argument, a call), which the front end folds to the function's constant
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
  CERASTES_CHECK(p != q);
  q = p;
  CERASTES_CHECK(q == inc);
  int a = apply(p, x);
  a = q(a);
  return p(a);
}
