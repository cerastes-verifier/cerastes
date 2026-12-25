// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/const_obj_local_struct.c
// Pins: a wrong member value in a frozen nested structure, after it was lent
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct Q {
  struct P p;
  int n;
};

static int sum_q(const struct Q *q)
    CERASTES_REQUIRES(cerastes_reads(*q) && 0 <= q->p.x && q->p.x <= 100 && 0 <= q->n && q->n <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*q) && r == q->p.x + q->n)
{
  return q->p.x + q->n;
}

int use(void)
{
  const struct Q q = {{3, 4}, 5};
  int b = sum_q(&q);
  CERASTES_CHECK(b == 8 && q.p.y == 5);  // <- here
  return b;
}
