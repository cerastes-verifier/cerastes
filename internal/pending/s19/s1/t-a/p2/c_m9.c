#include <cerastes.h>
void g(int **o, int *s)
    CERASTES_REQUIRES(cerastes_owns(*o) && cerastes_reads(*s))
    CERASTES_ENSURES(cerastes_owns(*o) && cerastes_reads(*s));
void f(int *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(cerastes_reads(*s))
{
  int *t = s;
  g(&t, s);
}
