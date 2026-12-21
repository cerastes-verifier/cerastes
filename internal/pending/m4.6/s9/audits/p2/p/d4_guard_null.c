#include <cerastes.h>
#include <stddef.h>
char *id(char *p)
    CERASTES_REQUIRES(p == NULL || cerastes_reads(*p))
    CERASTES_ENSURES(r, (p == NULL || cerastes_reads(*p)) && p <= r);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char *q = id(NULL);
  (void)q;
  return 1;
}
