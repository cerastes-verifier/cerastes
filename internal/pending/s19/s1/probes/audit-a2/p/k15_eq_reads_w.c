#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a; int b; };
struct big { struct S s; int y; };
void watchi(const int *p)
    CERASTES_REQUIRES(cerastes_live(p));
void keepr(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));
void f(int *p, int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q))
    CERASTES_ENSURES(cerastes_reads(*p) && cerastes_reads(*q))
{
  if (p == q) { keepr(q); }
}
