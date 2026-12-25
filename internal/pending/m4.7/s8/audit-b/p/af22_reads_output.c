#include <cerastes.h>
#include <stddef.h>
const int* peek(void) CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));
void keep(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void where(void)
{
  static int s;
  keep(&s);
  const int* g = peek();
  s = 3;
  int a = *g;
  s = 4;
  int b = *g;
  CERASTES_CHECK(a == b);
}
