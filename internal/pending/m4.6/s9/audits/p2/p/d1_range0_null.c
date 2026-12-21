#include <cerastes.h>
#include <stddef.h>
char *id(char *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 0))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 0) && p <= r);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char *q = id(NULL);
  (void)q;
  return 1;
}
