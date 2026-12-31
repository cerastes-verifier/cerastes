#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_live(x) && r == 0)
{ (void)x; return 0; }
static const int K[4] = {1, 2, 3, 4};
static int flag(void) CERASTES_ENSURES(r, r == 0 || r == 1) { return 1; }

struct S { int x; int y; };
static const struct S C = {1, 2};
int main(void)
{
  struct S *p = (struct S *)malloc(sizeof(struct S));
  if (p == NULL) { return 0; }
  p->x = 0; p->y = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && p->x == i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { p->x += C.x; p->y = C.y; CERASTES_CHECK(i == 77); i++; }
  CERASTES_CHECK(i == 78);
  CERASTES_CHECK(p->x == 4);
  free(p);
  return 0;
}
