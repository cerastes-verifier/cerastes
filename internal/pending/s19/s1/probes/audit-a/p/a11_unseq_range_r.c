#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == 0 || r == 1);
int peek(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);
void bump(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 1000) CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void put(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);

int sum(const int *a, int n) CERASTES_REQUIRES(n > 0 && cerastes_reads_range(a, n)) CERASTES_ENSURES(r, cerastes_reads_range(a, n) && (r == 0 || r == 1));
int keepr(const int *a, int n) CERASTES_REQUIRES(n > 0 && cerastes_reads_range(a, n)) CERASTES_ENSURES(r, r == 0 || r == 1);
int f(int *a) CERASTES_REQUIRES(cerastes_owns_range(a, 2)) CERASTES_ENSURES(cerastes_owns_range(a, 2))
{
  a[0] = 1; a[1] = 2;
  int r = sum(a, 2) == sum(a, 2);
  int *g = get();
  give(g); 
  int s = (peek(g) == peek(g)) + (sum(a, 2) == peek(a));
  put(g);
  return r + s;
}
int h(const int *a) CERASTES_REQUIRES(cerastes_reads_range(a, 2))
{
  return (keepr(a, 2) == keepr(a, 2)) + (keepr(a, 1) == keep(a + 1));
}
