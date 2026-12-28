// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: an array of structures as a member of a `static const` structure: `B.it[i].x`, `&B.it[i].x` lent, `B.it` lent as a range, an element copied
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  int x;
  int y;
};

struct box {
  struct item it[2];
  int n;
};

static const struct box B = {{{1, 2}, {3, 4}}, 5};

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int lasty(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r == p[1].y)
{
  return p[1].y;
}

int main(void)
{
  int a = get(&B.it[1].x);
  int b = lasty(B.it);
  struct item t = B.it[0];
  CERASTES_CHECK(a == 3 && b == 4 && t.x == 1 && t.y == 2 && B.n == 5 && B.it[0].y == 2);
  return (a - 3) + (b - 4) + (t.x - 1);
}
