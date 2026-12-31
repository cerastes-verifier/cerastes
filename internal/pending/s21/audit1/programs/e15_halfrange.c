#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_live(x) && r == 0)
{ (void)x; return 0; }
void keepc(const char *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
{ (void)x; }
static const int K[4] = {1, 2, 3, 4};

void half(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4))
    CERASTES_ENSURES(cerastes_reads_range(p, 2))
{ (void)p; }
int main(void)
{
  half(K);
  int i = 0; int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= s && s <= 4 * i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { s += K[i]; i++; }
  return 0;
}
