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

void keeps(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
{ (void)s; }
int main(void)
{
  const char *b = "xbc";
  keeps(b);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { if (b[i] == 0) { break; } i++; }
  return 0;
}
