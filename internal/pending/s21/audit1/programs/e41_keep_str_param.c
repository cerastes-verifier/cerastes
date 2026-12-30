#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_live(x) && r == 0)
{ (void)x; return 0; }
void watchc(const char *x) CERASTES_REQUIRES(cerastes_live(x)) { (void)x; }
static const int K[4] = {1, 2, 3, 4};
static int flag(void) CERASTES_ENSURES(r, r == 0 || r == 1) { return 1; }

void keeps(const char *s) CERASTES_REQUIRES(cerastes_string(s)) { (void)s; }
int f(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
{
  int t = "xy"[0];
  keeps(s);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { t = "zw"[1]; i++; }
  return t - t;
}
int main(void) { return f("hey"); }
