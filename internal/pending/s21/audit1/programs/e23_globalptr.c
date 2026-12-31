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

static const char *g = "abc";
void kg(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_reads(*g))
    CERASTES_ENSURES(cerastes_reads(g))
{ }
int main(void)
{
  kg();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { int t = "abc"[i]; (void)t; i++; }
  return 0;
}
