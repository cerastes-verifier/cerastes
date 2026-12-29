#include "k.h"
static void keep_ch(const char *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}
int main(void)
{
  const char *s = "abc";
  keep_ch(s + 1);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s[i] == 0) { break; }
    i++;
  }
  return 0;
}
