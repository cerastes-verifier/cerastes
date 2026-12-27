// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a frozen local `const` array of structures with a run-time initializer: read, `&t[i].x` lent, lent as a range, copied, passed by value
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int first(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r == p[0].x)
{
  return p[0].x;
}

static int diff(struct P a)
    CERASTES_REQUIRES(0 <= a.x && a.x < 100 && 0 <= a.y && a.y < 100)
    CERASTES_ENSURES(r, r == a.y - a.x)
{
  return a.y - a.x;
}

int main(void)
{
  int n = 5;
  const struct P t[3] = {{n, n + 1}, {3, 0}};
  int a = get(&t[0].y);
  int b = first(t);
  struct P c = t[1];
  int d = diff(t[0]);
  CERASTES_CHECK(a == 6 && b == 5 && c.x == 3 && c.y == 0 && d == 1 && t[1].x == 3 && t[2].x == 0 && t[2].y == 0);
  return (a - 6) + (b - 5) + (d - 1) + (c.y - 0);
}
