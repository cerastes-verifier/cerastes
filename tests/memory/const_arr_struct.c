// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a `static const` array of structures: members read as `T[i].x`, `&T[i].x` lent, `T` lent as a range, `T[i]` copied and passed by value
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P T[3] = {{1, 2}, {3, 4}, {5, 6}};

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int second(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 3) && r == p[1].y)
{
  return p[1].y;
}

static int ysum(struct P a)
    CERASTES_REQUIRES(0 <= a.x && a.x < 100 && 0 <= a.y && a.y < 100)
    CERASTES_ENSURES(r, r == a.x + a.y)
{
  return a.x + a.y;
}

int main(void)
{
  int a = get(&T[2].x);
  int b = second(T);
  struct P t = T[1];
  int c = ysum(T[2]);
  CERASTES_CHECK(a == 5 && b == 4 && t.x == 3 && t.y == 4 && c == 11);
  CERASTES_CHECK(T[0].x == 1 && T[1].y == 4 && T[2].y == 6);
  return (a - 5) + (b - 4) + (c - 11) + (t.x - 3);
}
