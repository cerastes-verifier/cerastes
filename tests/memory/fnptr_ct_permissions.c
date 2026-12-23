// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 1, 5, 6: contract types with `owns(*p)` and `cerastes_old`, and with `reads(*p)` and a named result: the caller learns the new value through the pointer and keeps what it lent
#include <cerastes.h>
#include <stddef.h>

typedef void step_op(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p >= 0 && *p < 1000)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);

typedef int get_op(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);

void bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p >= 0 && *p < 1000)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1)
{
  *p = *p + 1;
}

int peek(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

void twice(step_op *f, int *q)
    CERASTES_REQUIRES(f != NULL && cerastes_owns(*q) && *q == 0)
    CERASTES_ENSURES(cerastes_owns(*q) && *q == 2)
{
  f(q);
  f(q);
}

int look(get_op *g)
    CERASTES_REQUIRES(g != NULL)
    CERASTES_ENSURES(r, r == 5)
{
  int x = 5;
  int r = g(&x);
  CERASTES_CHECK(x == 5);
  return r;
}

int use(void)
{
  int v = 0;
  twice(bump, &v);
  return v + look(peek);
}
