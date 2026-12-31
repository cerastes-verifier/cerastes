#include <cerastes.h>
struct S {
  int m1;
  int m2;
  int m3;
  int m4;
  int m5;
  int m6;
  int m7;
  int m8;
};

void peek(struct S* p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));

void f(struct S* p)
    CERASTES_REQUIRES( cerastes_reads(p->m1) && cerastes_reads(p->m2) && cerastes_reads(p->m3) && cerastes_reads(p->m4) && cerastes_reads(p->m5) && cerastes_reads(p->m6) && cerastes_reads(p->m7))
    CERASTES_ENSURES( cerastes_reads(p->m1) && cerastes_reads(p->m2) && cerastes_reads(p->m3) && cerastes_reads(p->m4) && cerastes_reads(p->m5) && cerastes_reads(p->m6) && cerastes_reads(p->m7))
{
  peek(p);
}
