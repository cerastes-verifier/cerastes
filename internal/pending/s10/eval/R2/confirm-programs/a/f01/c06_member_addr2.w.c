#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int x; int y; };
int one(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int drop(int *p)
    CERASTES_REQUIRES(p != NULL && cerastes_owns_block(p))
    CERASTES_ENSURES(r, r == 1)
{
  free(p);
  return 1;
}
int rd(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}
int lives(const int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p) && r == 1)
{
  return 1;
}
int main(void)
{
  int d = 1;
  struct S *s = (struct S *)malloc(sizeof(struct S));
  if (s == NULL) {
    return 0;
  }
  s->x = 1;
  s->y = 2;
  int r = (&(free(s), s)->y == &d) + 100 / one();
  return r - 100;
}
