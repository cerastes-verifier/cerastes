#include <cerastes.h>
static const int t[4] = {1, 2, 3, 4};
void keep_slot(const int *x) CERASTES_REQUIRES(cerastes_reads(*x)) CERASTES_ENSURES(cerastes_live(x)) { (void)x; }
int f(void)
{
  int s = 0;
  keep_slot(&t[1]);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= s && s <= 4 * i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    if (t[i] == 3) { s += 1; }
    i++;
  }
  return s;
}
