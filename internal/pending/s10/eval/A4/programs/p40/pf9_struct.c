#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
CERASTES_PURE int gety(const struct S *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
{
  return s->y;
}
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  struct S s;
  s.x = 1;
  s.y = 1;
  struct S *p = &s;
  CERASTES_CHECK(gety(p) == 1);
  p->y = 5;
  CERASTES_CHECK(gety(&s) == 1);
  return s.y;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
