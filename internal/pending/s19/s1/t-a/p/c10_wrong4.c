#include <cerastes.h>
struct S {
  int m1;
  int m2;
  int m3;
  int m4;
};

void peek(struct S* p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));

void f(struct S* p)
    CERASTES_REQUIRES( cerastes_reads(p->m1) && cerastes_reads(p->m2) && cerastes_reads(p->m3))
    CERASTES_ENSURES( cerastes_reads(p->m1) && cerastes_reads(p->m2) && cerastes_reads(p->m3))
{
  peek(p);
}
