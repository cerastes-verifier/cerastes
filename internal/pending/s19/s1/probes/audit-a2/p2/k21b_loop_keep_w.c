#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a; int b; };
struct big { struct S s; int y; };
int *pick(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void watchi(const int *p)
    CERASTES_REQUIRES(cerastes_live(p));
void keepr(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));
void f(struct S *p, int *y, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*y) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_live(y))
{
  watchi(y);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    watchi(y);
    i++;
  }
}
