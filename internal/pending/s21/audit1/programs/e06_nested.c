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

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      if (K[j] == 2) { keep(&K[1]); goto out; }
      j++;
    }
    i++;
  }
out:;
  int n = 0; int s = 0;
  CERASTES_INVARIANT(0 <= n && n <= 4)
  CERASTES_DECREASES(4 - n)
  while (n < 4) { s = K[n]; n++; }
  return s - s;
}
