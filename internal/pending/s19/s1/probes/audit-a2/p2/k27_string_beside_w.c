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
int puts1(const char *s) CERASTES_REQUIRES(cerastes_string(s)) CERASTES_ENSURES(r, cerastes_string(s));
void f(struct S *p, int *y)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*y))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*y))
{
  puts1("a");
  int *r = pick(y);
  *r = 1;
}
