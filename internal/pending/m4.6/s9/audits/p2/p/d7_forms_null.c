#include <cerastes.h>
#include <stddef.h>
char *id(char *p, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r <= &p[n] && p + 0 <= r);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char *q = id(NULL, 0);
  (void)q;
  return 1;
}
