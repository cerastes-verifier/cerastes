// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 4: `f`, `&f`, `(f)` and `(&f)` at an argument and at an initializer; a `static` implementer declared before its conversion and defined after
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

static int later(int x);

int use(int x)
{
  int (*p)(int) = &inc;
  int (*q)(int) = (later);
  int a = apply(inc, x);
  a = apply(&inc, a);
  a = apply((inc), a);
  a = apply((&inc), a);
  a = apply(p, a);
  return apply(q, a);
}

static int later(int x)
{
  return x;
}
