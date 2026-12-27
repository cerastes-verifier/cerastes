// expect: error permission @ L41
// expect: error permission @ L41
// mode: c23, c++20
// twin: tests/memory/const_arr_lend_member_beside.c
// Pins: the same lend beside a `const` array of structures with a callee in the loop that keeps the share of the parameter's member: the iteration ends without the share it began with
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P K[2] = {{1, 2}, {3, 4}};

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int lend(const struct P *q, int i)
    CERASTES_REQUIRES(cerastes_reads(q->x) && 0 <= i && i < 2)
    CERASTES_ENSURES(r, cerastes_reads(q->x) && r == K[i].x)
{
  int a = get(&q->x);
  int b = get(&K[i].x);
  int s = 0;
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= 3 && cerastes_reads(q->x))
  CERASTES_DECREASES(3 - n)
  while (n < 3) {
    s = get(&q->x);
    keep(&q->x);
    n++;
  }  // <- here: the iteration ends without the share
  return b + (a - a) + (s - s);
}

int main(void)
{
  struct P p = {5, 6};
  int r = lend(&p, 1);
  CERASTES_CHECK(r == 3 && p.x == 5);
  return r - r;
}
