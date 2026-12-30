#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void keepc(const char *x) CERASTES_REQUIRES(cerastes_reads(*x)) { (void)x; }
void keepl(const char *x) CERASTES_REQUIRES(cerastes_reads(*x)) CERASTES_ENSURES(cerastes_live(x)) { (void)x; }
void watchc(const char *x) CERASTES_REQUIRES(cerastes_live(x)) { (void)x; }

int main(void)
{
  const char *a = "abc";
  const char *b = "xbc";
  watchc(a);
  int i = 0; int t = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { t = b[0]; i++; }
  return t - t;
}
