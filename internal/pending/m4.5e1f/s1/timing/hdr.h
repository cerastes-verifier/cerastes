#include <cerastes.h>
#include <stddef.h>

int peek(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int peekg(const int *p, int n)
    CERASTES_REQUIRES(n >= 0 && (p == NULL || cerastes_reads_range(p, n)))
    CERASTES_ENSURES(r, p == NULL || cerastes_reads_range(p, n))
{
  (void)p;
  (void)n;
  return 0;
}
int peek0(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
  (void)p;
  (void)n;
  return 0;
}
