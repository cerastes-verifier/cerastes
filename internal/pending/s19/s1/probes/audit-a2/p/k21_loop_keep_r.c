#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a; int b; };
struct big { struct S s; int y; };
void watchi(const int *p)
    CERASTES_REQUIRES(cerastes_live(p));
void keepr(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));
void f(struct S *p, int *y, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*y))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  for (int i = 0; i < n; i++)
    CERASTES_INVARIANT(cerastes_owns(*p) && cerastes_live(y))
  {
    p->a = i;
  }
  watchi(y);
}
