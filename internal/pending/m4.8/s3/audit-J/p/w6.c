#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));
void look(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p));
void eatr(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n));
struct m { int a[2]; int n; };
int get(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p) { return *p; }
int main(void)
{
  int v[2] = {5, 6};
  int c = 0;
  int i = 0;
  int t = 5;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(c == (i > 0 ? 1 : 0))
  CERASTES_INVARIANT(t == 5 /* wrong on the second iteration */)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { t = get(&v[c ? 1 : 0]); c = 1; i++; }
  return v[0] * 0;
}
