// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2: a `const` structure passed by value (flat, nested, with an array member) is frozen right after the copy into the callee's block; the callee reads it and lends it
// Pre-registered from record 0078 item 2 (Part L), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct Q {
  struct P p;
  int a[2];
};

static int sum_p(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= p->x && p->x <= 100 && 0 <= p->y && p->y <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->x + p->y)
{
  return p->x + p->y;
}

static int by_value(const struct P s)
    CERASTES_REQUIRES(0 <= s.x && s.x <= 100 && 0 <= s.y && s.y <= 100)
    CERASTES_ENSURES(r, r == s.x + s.y)
{
  int lent = sum_p(&s);
  CERASTES_CHECK(lent == s.x + s.y);
  return lent;
}

static int nested(const struct Q s)
    CERASTES_REQUIRES(0 <= s.p.y && s.p.y <= 100 && 0 <= s.a[1] && s.a[1] <= 100)
    CERASTES_ENSURES(r, r == s.p.y + s.a[1])
{
  return s.p.y + s.a[1];
}

int use(void)
    CERASTES_ENSURES(r, r == 9)
{
  struct P s = {1, 2};
  struct Q q = {{3, 4}, {5, 2}};
  int a = by_value(s);
  int b = nested(q);
  s.x = 10;
  return a + b;
}
