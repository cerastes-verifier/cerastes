// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2: a `const` structure local, flat, nested and with an array member, frozen after its initializer and lent to `reads` callees
// Pre-registered from record 0078 item 2 (Part L), before any run: verified in both modes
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

struct R {
  int a[3];
  int n;
};

static int sum_p(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= p->x && p->x <= 100 && 0 <= p->y && p->y <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->x + p->y)
{
  return p->x + p->y;
}

static int sum_q(const struct Q *q)
    CERASTES_REQUIRES(cerastes_reads(*q) && 0 <= q->p.x && q->p.x <= 100 && 0 <= q->n && q->n <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*q) && r == q->p.x + q->n)
{
  return q->p.x + q->n;
}

static int last_r(const struct R *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && 0 <= s->n && s->n <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*s) && r == s->a[2])
{
  return s->a[2];
}

int use(void)
    CERASTES_ENSURES(r, r == 17)
{
  const struct P p = {1, 2};
  const struct Q q = {{3, 4}, 5};
  const struct R s = {{1, 2, 6}, 7};
  int a = sum_p(&p);
  int b = sum_q(&q);
  int c = last_r(&s);
  CERASTES_CHECK(p.x == 1 && q.p.y == 4 && s.a[1] == 2 && s.n == 7);
  return a + b + c;
}
