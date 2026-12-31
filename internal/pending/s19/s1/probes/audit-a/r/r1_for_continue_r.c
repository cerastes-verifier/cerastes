#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == 0 || r == 1);
int peek(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);
void bump(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 1000) CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void put(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);
int f(int *p, int c) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 1; int i = 0; int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 5 && 0 <= s && s <= i && cerastes_owns(*p) && *p == 1) CERASTES_DECREASES(5 - i)
  for (i = 0; i < 5; i = i + peek(p)) { if (c) { continue; } s = s + 1; }
  return s;
}
