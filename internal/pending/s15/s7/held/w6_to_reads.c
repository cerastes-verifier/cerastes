#include <cerastes.h>
#include <stddef.h>
struct rec { const int tag[2]; long n; };
struct rec *make(void) CERASTES_ENSURES(r, cerastes_owns(*r));
void f(int n, struct rec *q) CERASTES_REQUIRES(cerastes_reads(*q) && 0 <= n && n <= 9)
{
  struct rec *c = make();
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c = q;
    i++;
  }
}
