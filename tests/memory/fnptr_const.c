// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 2 (question 722): a `const` local and a `const` parameter of the kind, initialized from a designator, the null constant, `?:` and another `const` one, compared and called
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

int apply(int (*const f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  int (*const copy)(int) = f;
  return copy(x);
}

int use(int x)
{
  int (*const p)(int) = inc;
  int (*const none)(int) = NULL;
  int (*const q)(int) = x > 0 ? p : dec;
  CERASTES_CHECK(p == inc);
  CERASTES_CHECK(none == NULL);
  int a = q(p(x));
  int r = apply(p, a);
  return none != NULL ? none(r) : r;
}
