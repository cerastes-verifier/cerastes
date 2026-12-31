#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a; int b; };
struct big { struct S s; int y; };
void watchi(const int *p)
    CERASTES_REQUIRES(cerastes_live(p));
void keepr(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));
void f(struct big *b)
    CERASTES_REQUIRES(cerastes_owns(b->s) && cerastes_owns(b->y))
    CERASTES_ENSURES(cerastes_owns(b->s) && cerastes_owns(b->y))
{
  watchi(&b->y);
}
