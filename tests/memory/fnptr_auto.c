// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 1 and 2 (question 740 (a), C++; C23's `auto` as it stands): an `auto` local of a plain function type from a parameter and from a designator (a conversion site), and of a contract type, whose contract it keeps
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

typedef int limit_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1);

static int step(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

static int plain(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  auto g = f;
  CERASTES_CHECK(g == f && g != NULL);
  return g(x);
}

static int contract(limit_fn *q)
    CERASTES_REQUIRES(q != NULL)
    CERASTES_ENSURES(r, r == 2)
{
  auto p = q;
  return p(1);
}

int use(int x)
{
  auto d = inc;
  auto a = &inc;
  CERASTES_CHECK(d == inc && a == d);
  int a_ = plain(d, x) > 0;
  int b_ = contract(step);
  int c_ = a == NULL;
  return a_ + b_ + c_ + d(x) * 0;
}
