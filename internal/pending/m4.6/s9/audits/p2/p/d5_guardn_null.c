#include <cerastes.h>
#include <stddef.h>
char *id(char *p, size_t n)
    CERASTES_REQUIRES(n == 0 || cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, (n == 0 || cerastes_reads_range(p, n)) && p <= r);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char *q = id(NULL, 0);
  (void)q;
  return 1;
}
