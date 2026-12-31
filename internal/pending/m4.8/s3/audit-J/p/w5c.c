#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));
void look(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p));
void eatr(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n));
struct one { const int x; int y; };
int main(void)
{
  struct one a = {1, 2};
  struct one b = {3, 4};
  eat(&b.y);
  struct one *c = &a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_owns(*c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { c = &b; i++; } /* wrong: b.y is not whole */
  return 0;
}
