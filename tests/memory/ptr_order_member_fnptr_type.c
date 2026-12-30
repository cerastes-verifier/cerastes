// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0088 item 1c: a positive ordering in a function-pointer type's contract says one array, and the function's own `!!(p <= q)` has C's order: the conversion holds (one array implies C's order) and a direct call takes two members
// Pre-registered from record 0088 items 1c and 1d, before any run of the file (M4.8 session 1, test-mutator-H-3): verifies
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

typedef int order_fn(int *p, int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && p <= q)
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q) && r == 1);

int le(int *p, int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && !!(p <= q))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q) && r == 1)
{
  return p <= q;
}

int through(order_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == 1)
{
  int a[2] = {1, 2};
  return f(&a[0], &a[1]);
}

void use(void)
{
  struct S s = {1, 2};
  int direct = le(&s.x, &s.y);
  int indirect = through(le);
  CERASTES_CHECK(direct == 1 && indirect == 1);
  (void)!direct;
  (void)!indirect;
}
