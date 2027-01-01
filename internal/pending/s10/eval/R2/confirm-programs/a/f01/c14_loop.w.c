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
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 4;
  int *e = p + 1;
  int i = 0;
  int k = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && k <= 1 && 0 <= k)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
    k = one();
  }
  int r = ((free(p), p) < e) + (100 / (one(), d) > 0 && one() == 1);
  return r - 2;
}
