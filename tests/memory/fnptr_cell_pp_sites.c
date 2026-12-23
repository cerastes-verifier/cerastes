// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 3 and 9: one function type through `K **` at an argument, an assignment, an initializer, a `return`, the arms of `?:` and `==`, and through `K ***`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int zero(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  return x * 0;
}

static first_fn **same(first_fn **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(r, r == pp && cerastes_owns(*pp) && *pp == cerastes_old(*pp))
{
  return pp;
}

static int take(first_fn **pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && *pp != NULL)
    CERASTES_ENSURES(r, r >= 0 && cerastes_reads(*pp))
{
  return (*pp)(1);
}

int use(int c)
{
  first_fn *p = zero;
  first_fn *q = zero;
  first_fn **a = &p;
  first_fn **b = &q;
  first_fn **d = c != 0 ? a : b;
  CERASTES_CHECK(d == &p || d == &q);
  a = &q;
  CERASTES_CHECK(a == b);
  first_fn **e = same(&p);
  CERASTES_CHECK(e == &p);
  first_fn ***t = &b;
  CERASTES_CHECK(**t != NULL);
  (void)e;
  return (take(&p) > 0) + (d == NULL) + (t == NULL);
}
