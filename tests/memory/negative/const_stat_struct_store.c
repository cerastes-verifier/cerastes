// expect: error permission @ L42
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: a store into a member through a written cast of `&g`
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};
const struct point Q = {5, 6};

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int sum(const struct point *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= p->x && p->x <= 100 && 0 <= p->y && p->y <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->x + p->y)
{
  return p->x + p->y;
}

int holder(void)
    CERASTES_ENSURES(r, r == 7)
{
  return sum(&P);
}

int main(void)
{
  const struct point *p = &Q;
  const int *y = &P.y;
  struct point *m = (struct point *)p;
  m->x = 1;  // <- here
  CERASTES_CHECK(P.x == 3 && Q.y == 6 && p->x == 5 && *y == 4);
  int a = holder();
  int b = get(&Q.x);
  CERASTES_CHECK(a == 7 && b == 5);
  return (a - 7) + (b - 5) + (*y - 4) + (p->y - 6);
}
