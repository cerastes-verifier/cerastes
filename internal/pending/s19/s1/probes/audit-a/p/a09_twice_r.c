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
  int a[3] = {0, 0, 0};
  *p = 1;
  a[peek(p)] += 1;
  a[peek(p)]++;
  int x = peek(p) ? peek(p) : 3;
  int y = peek(p) && peek(p);
  int z = (bump(p), peek(p));
  switch (peek(p)) { case 2: x = x + 1; break; default: break; }
  CERASTES_CHECK(a[1] == 2 && x == 2 && y == 1 && z == 2);
  if (c) { return peek(p) + peek(p); }
  return (peek(p) == peek(p)) == peek(p);
}
