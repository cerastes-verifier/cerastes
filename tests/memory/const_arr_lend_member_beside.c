// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0075 item 9 beside a `const` array of structures: a member place of a parameter takes its own amount at a lend and in a loop's snapshot while the same function holds the table's share
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P K[2] = {{1, 2}, {3, 4}};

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
    n++;
  }
  CERASTES_CHECK(a == q->x);
  return b + (a - a) + (s - s);
}

int main(void)
{
  struct P p = {5, 6};
  int r = lend(&p, 1);
  CERASTES_CHECK(r == 3 && p.x == 5);
  return r - r;
}
