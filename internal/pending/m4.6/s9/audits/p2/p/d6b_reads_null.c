#include <cerastes.h>
#include <stddef.h>
char *id(char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && p <= r);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char *q = id(NULL);
  (void)q;
  return 1;
}
